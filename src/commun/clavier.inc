; ============================================================
; clavier.inc - lecture directe du clavier (port 01) et touches de reglage
;
; TraiterTouches : a appeler regulierement. Reagit aux touches qui VIENNENT
; d'etre enfoncees :
;   [clear]            -> Quitter
;   [droite]/[gauche]  -> delai LCD d +/- 1 (D_MIN..D_MAX)
;   GRIS seulement (AVEC_TIMER) :
;   [haut]/[bas]       -> periode N +/- 1, [+]/[-] -> +/- 10 (1..255)
; Detruit A, BC, HL.
; ============================================================
TraiterTouches:
    call LireTouches
    ld   c, a
    ld   a, (touchesAvant)
    cpl
    and  c
    ld   b, a                   ; B = touches qui viennent d'etre enfoncees
    ld   a, c
    ld   (touchesAvant), a
    ld   a, b
    or   a
    ret  z                      ; cas courant : rien

    bit  T_CLEAR, b
    jp   nz, Quitter

IFDEF AVEC_TIMER
    ld   a, (periode)
    bit  T_HAUT, b
    jr   z, TT1
    inc  a
    jr   nz, TT1
    dec  a                      ; reste a 255
TT1:
    bit  T_PLUS, b
    jr   z, TT2
    add  a, 10
    jr   nc, TT2
    ld   a, 255
TT2:
    bit  T_BAS, b
    jr   z, TT3
    dec  a
    jr   nz, TT3
    inc  a                      ; jamais 0
TT3:
    bit  T_MOINS, b
    jr   z, TT4
    sub  10
    jr   z, TT3min
    jr   nc, TT4
TT3min:
    ld   a, 1
TT4:
    ld   hl, periode
    cp   (hl)
    jr   z, TT5
    ld   (hl), a
    out  (T1_COMPTEUR), a
TT5:
ENDIF

    ld   a, (delaiLcd)
    bit  T_DROITE, b
    jr   z, TT6
    cp   D_MAX
    jr   nc, TT6
    inc  a
TT6:
    bit  T_GAUCHE, b
    jr   z, TT7
    cp   D_MIN+1
    jr   c, TT7
    dec  a
TT7:
    ld   (delaiLcd), a
    jp   AppliquerDelai

; ------------------------------------------------------------
; LireTouches : A = touches enfoncees (bit a 1)
;   bits 0-3 : bas, gauche, droite, haut (groupe FE)
;   bits 4-5 : [+], [-] (groupe FD, bits 1-2) ; bit 6 : [clear] (FD, bit 6)
; Delai apres selection d'un groupe : 4 x ex (sp),hl (WikiTI port 01).
; ------------------------------------------------------------
LireTouches:
    ld   a, $FF
    out  (1), a
    ld   a, $FE
    out  (1), a
    ex   (sp), hl
    ex   (sp), hl
    ex   (sp), hl
    ex   (sp), hl
    in   a, (1)
    cpl
    and  $0F
    ld   b, a
    ld   a, $FF
    out  (1), a
    ld   a, $FD
    out  (1), a
    ex   (sp), hl
    ex   (sp), hl
    ex   (sp), hl
    ex   (sp), hl
    in   a, (1)
    cpl
    ld   c, a
    and  $06
    add  a, a
    add  a, a
    add  a, a
    or   b
    ld   b, a
    ld   a, c
    and  $40
    or   b
    ld   b, a
    ld   a, $FF
    out  (1), a
    ld   a, b
    ret

touchesAvant: defb $FF          ; $FF : rien ne compte au premier passage
