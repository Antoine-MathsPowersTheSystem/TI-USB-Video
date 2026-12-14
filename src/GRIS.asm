include "ti83plus_z88dk.inc"
include "commun/constantes.inc"

; ============================================================
; GRIS - lecteur video USB en 4 niveaux de gris, TI-84 Plus (Z80, OS 2.55MP)
;
; FORMAT : 2304 octets par image (36 paquets) = 3 sous-images de 768
;   octets pretes pour le LCD, chacune rangee par colonne. Le PC fabrique
;   les gris (simulation.py, format par defaut) ; la TI ne calcule rien.
;
; FONCTIONNEMENT :
;   - cycle = les 3 sous-images de l'image AVANT, chacune calee sur le
;     timer a quartz 1 (periode N/32768 s, sans gigue) ;
;   - TRIPLE TAMPON : AVANT (affiche), PRET (complete, attend la fin du
;     cycle), RECEPTION (en cours d'arrivee) ;
;   - les 3 tampons (6912 octets) sont pris dans la RAM libre de l'OS,
;     entre (FPS) et (OPS) : aucun octet dans le programme ;
;   - USB lu entre deux colonnes et pendant l'attente du timer.
;
; TOUCHES : [haut]/[bas] N +/- 1, [+]/[-] N +/- 10, [droite]/[gauche]
;   delai LCD d +/- 1, [clear] quitte et affiche d et N.
;   Options : -DSANS_ATTENTE_LCD, -DDIAG, -DLECTURE_LENTE,
;   -DAVEC_CALIB (GRISR : delai LCD mesure au demarrage, voir calib.inc).
; ============================================================

defc AVEC_TIMER      = 1
defc N_DEFAUT        = 140      ; 140/32768 s = 4,3 ms par sous-image
defc OCTETS_IMAGE    = 3*OCTETS_SOUS
defc MEMOIRE_REQUISE = 3*OCTETS_IMAGE

org userMem

    ld   (spInitial), sp

    ; --- 3 tampons dans la RAM libre, entre (FPS) et (OPS) ---
    ld   hl, (OPS)
    ld   de, (FPS)
    or   a
    sbc  hl, de                 ; HL = RAM libre
    ld   bc, MEMOIRE_REQUISE+64 ; petite marge
    or   a
    sbc  hl, bc
    jp   c, PasAssezDeMemoire
    ld   hl, (FPS)
    ld   (avant), hl
    ld   bc, OCTETS_IMAGE
    add  hl, bc
    ld   (recep), hl
    ld   (ptrRecep), hl
    add  hl, bc
    ld   (libre), hl
    ld   hl, (avant)            ; ecran blanc au depart
    ld   d, h
    ld   e, l
    inc  de
    ld   bc, MEMOIRE_REQUISE-1
    ld   (hl), 0
    ldir
    xor  a
    ld   (pretValide), a
    ld   (recepPlein), a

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
    call DemarrerTimer

; ------------------------------------------------------------
Cycle:
IFDEF DIAG
    ld   hl, (nbImages)         ; ici : nombre de cycles
    inc  hl
    ld   (nbImages), hl
ENDIF
    ld   hl, (avant)
    call Afficher768            ; sous-image 0 (HL avance de 768)
    call AttendreTimer
    call Afficher768            ; sous-image 1
    call AttendreTimer
    call Afficher768            ; sous-image 2
    call AttendreTimer

    ; fin de cycle : l'image PRETE devient l'image AVANT
    ld   a, (pretValide)
    or   a
    jr   z, GTouches
    ld   hl, (avant)            ; HL = ancien AVANT, qui se libere
    ld   de, (pret)
    ld   (avant), de
    xor  a
    ld   (pretValide), a
    ld   a, (recepPlein)        ; une 2e image complete attendait ?
    or   a
    jr   z, GLibre
    ld   de, (recep)            ; elle devient PRETE...
    ld   (pret), de
    ld   a, 1
    ld   (pretValide), a
    xor  a
    ld   (recepPlein), a
    ld   (recep), hl            ; ...et la reception repart dans l'ancien AVANT
    ld   (ptrRecep), hl
    jr   GTouches
GLibre:
    ld   (libre), hl
GTouches:
    call TraiterTouches
    jr   Cycle

PasAssezDeMemoire:
    ld   hl, txtMemoire
    bcall(_PutS)
    bcall(_NewLine)
    ret

; ------------------------------------------------------------
; Recevoir : lit au plus 2 paquets. Image complete : RECEPTION -> PRET
; (et LIBRE -> RECEPTION) si PRET est vide, sinon recepPlein (on s'arrete
; jusqu'a la fin du cycle). Detruit A, BC, DE, HL.
; ------------------------------------------------------------
Recevoir:
    ld   a, (recepPlein)
    or   a
    ret  nz
    ld   d, 2
GRBoucle:
    ld   hl, (ptrRecep)
    call LirePaquetSiPret
    ret  nc
    ld   (ptrRecep), hl
    ld   bc, (recep)            ; complete si ptr - recep >= 2304
    or   a
    sbc  hl, bc
    ld   bc, OCTETS_IMAGE
    or   a
    sbc  hl, bc
    jr   c, GRSuite
    ld   a, (pretValide)
    or   a
    jr   nz, GRPlein
    ld   hl, (recep)
    ld   (pret), hl
    ld   a, 1
    ld   (pretValide), a
    ld   hl, (libre)
    ld   (recep), hl
    ld   (ptrRecep), hl
    jr   GRSuite
GRPlein:
    ld   a, 1
    ld   (recepPlein), a
    ret
GRSuite:
    dec  d
    jr   nz, GRBoucle
    ret

include "commun/usb.inc"
include "commun/lcd.inc"
include "commun/timer.inc"
include "commun/clavier.inc"
include "commun/systeme.inc"
IFDEF AVEC_CALIB
include "commun/calib.inc"
ENDIF

txtMemoire: defb "RAM: 7 Ko requis", 0
avant:      defw 0
pret:       defw 0
recep:      defw 0
libre:      defw 0
ptrRecep:   defw 0
pretValide: defb 0
recepPlein: defb 0
