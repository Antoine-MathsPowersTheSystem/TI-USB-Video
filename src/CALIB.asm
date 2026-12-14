include "ti83plus_z88dk.inc"
include "commun/constantes.inc"

; ============================================================
; CALIB - mesure le plus petit delai LCD (port 2A) que le controleur
; supporte avec des ecritures OUTI sans test d'occupation, puis affiche :
;   D=     x    delai conseille (minimum + MARGE_D)
;   DMIN=  y    minimum mesure (64 = aucun delai ne convient)
; Rien a envoyer par USB. Methode : voir commun/calib.inc.
; ============================================================

org userMem

    ld   (spInitial), sp
    call EntrerVideo
    call Calibrer
    add  a, MARGE_D
    cp   D_MAX+1
    jr   c, COk
    ld   a, D_MAX
COk:
    ld   (delaiLcd), a
    jp   Quitter

Recevoir:                       ; exigee par lcd.inc, inutile ici
    ret

include "commun/usb.inc"
include "commun/lcd.inc"
include "commun/calib.inc"
include "commun/systeme.inc"
