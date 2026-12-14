; ============================================================
; timer.inc - timer a quartz 1 (GRIS) : 32768 Hz, mode boucle, sans
; interruption, echeance lue au port 04 bit 5.
; Le programme doit definir Recevoir (appelee pendant l'attente).
; ============================================================

; DemarrerTimer : periode N = (periode) ticks de 1/32768 s
DemarrerTimer:
    ld   a, T1_32768HZ
    out  (T1_ONOFF), a
    ld   a, 1                   ; boucle, pas d'interruption
    out  (T1_BOUCLE), a
    ld   a, (periode)
    out  (T1_COMPTEUR), a
    ret

; AttendreTimer : attend l'echeance en lisant l'USB tant qu'il reste au
; moins MARGE ticks, puis acquitte. Conserve HL.
; Version DIAG : limite d'environ 0,15 s, puis Panne (code 3).
AttendreTimer:
IFDEF DIAG
    ld   de, 0
ENDIF
ATBoucle:
    in   a, (4)
    bit  T1_EXPIRE, a
    jr   nz, ATFini
IFDEF DIAG
    dec  de
    ld   a, d
    or   e
    ld   a, 3
    jp   z, Panne
ENDIF
    in   a, (T1_COMPTEUR)       ; ticks restants
    cp   MARGE
    jr   c, ATBoucle
    push hl
IFDEF DIAG
    push de
ENDIF
    call Recevoir
IFDEF DIAG
    pop  de
ENDIF
    pop  hl
    jr   ATBoucle
ATFini:
    ld   a, 1                   ; acquitte, garde le mode boucle
    out  (T1_BOUCLE), a
    ret

periode: defb N_DEFAUT
