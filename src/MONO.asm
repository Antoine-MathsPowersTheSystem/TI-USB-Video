include "ti83plus_z88dk.inc"
include "commun/constantes.inc"

; ============================================================
; MONO - lecteur video USB noir et blanc, TI-84 Plus (Z80, OS 2.55MP)
;
; FORMAT : 768 octets par image (12 paquets de 64), rangee par colonne
;   (colonne 0 rangees 0..63, ..., colonne 11 ; bit 7 = pixel de gauche).
;   Produit par : python3 simulation.py --nb
;
; FONCTIONNEMENT : double tampon dans la RAM de l'OS (saveSScreen et
;   appBackUpScreen, aucun octet dans le programme). Chaque image est
;   affichee des qu'elle est complete ; pendant l'affichage, l'image
;   suivante arrive dans l'autre tampon (lecture USB entre deux colonnes).
;   Pas de timer : la cadence est celle du PC.
;
; TOUCHES : [droite]/[gauche] delai LCD d +/- 1, [clear] quitte et
;   affiche d. Options : -DSANS_ATTENTE_LCD, -DDIAG, -DLECTURE_LENTE,
;   -DAVEC_CALIB (MONOR : delai LCD mesure au demarrage, voir calib.inc).
; ============================================================

defc TAMPON_A = saveSScreen
defc TAMPON_B = appBackUpScreen

org userMem

    ld   (spInitial), sp
    call EntrerVideo
IFDEF AVEC_CALIB
    call Calibrer               ; mesure du delai LCD minimal (port 2A)
    add  a, MARGE_D             ; + marge
    cp   D_MAX+1
    jr   c, DelaiOk
    ld   a, D_MAX
DelaiOk:
    ld   (delaiLcd), a
    call AppliquerDelai
ENDIF
    ld   hl, TAMPON_A
    ld   (recep), hl
    ld   (ptrRecep), hl
    ld   hl, TAMPON_B
    ld   (autre), hl
    xor  a
    ld   (recepPlein), a

Boucle:
    call Recevoir
    ld   a, (recepPlein)
    or   a
    jr   z, MTouches
    ld   hl, (recep)            ; image complete : on l'affiche, et la
    ld   de, (autre)            ; reception repart dans l'autre tampon
    ld   (recep), de
    ld   (ptrRecep), de
    ld   (autre), hl
    xor  a
    ld   (recepPlein), a
    call Afficher768
IFDEF DIAG
    ld   hl, (nbImages)
    inc  hl
    ld   (nbImages), hl
ENDIF
MTouches:
    call TraiterTouches
    jr   Boucle

; ------------------------------------------------------------
; Recevoir : lit au plus 2 paquets dans le tampon de reception ; marque
; recepPlein quand l'image est complete. Detruit A, BC, DE, HL.
; ------------------------------------------------------------
Recevoir:
    ld   a, (recepPlein)
    or   a
    ret  nz
    ld   d, 2
MRBoucle:
    ld   hl, (ptrRecep)
    call LirePaquetSiPret
    ret  nc
    ld   (ptrRecep), hl
    ld   bc, (recep)            ; plein si ptr - recep >= 768
    or   a
    sbc  hl, bc
    ld   bc, OCTETS_SOUS
    or   a
    sbc  hl, bc
    jr   c, MRSuite
    ld   a, 1
    ld   (recepPlein), a
    ret
MRSuite:
    dec  d
    jr   nz, MRBoucle
    ret

include "commun/usb.inc"
include "commun/lcd.inc"
include "commun/clavier.inc"
include "commun/systeme.inc"
IFDEF AVEC_CALIB
include "commun/calib.inc"
ENDIF

recep:      defw 0
autre:      defw 0
ptrRecep:   defw 0
recepPlein: defb 0
