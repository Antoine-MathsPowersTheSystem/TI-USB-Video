; ============================================================
; lcd.inc - initialisation, delai ASIC, copie d'une image de 768 octets
;
; Le programme doit definir Recevoir (appelee entre deux colonnes, peut
; detruire A, BC, DE).
; ============================================================

; InitLcd : mots de 8 pixels, la rangee avance apres chaque donnee
InitLcd:
    call AttLcdCmd
    ld   a, LCD_8BITS
    out  (LCD_CMD), a
    call AttLcdCmd
    ld   a, LCD_DESCEND
    out  (LCD_CMD), a
    ret

; AppliquerDelai : port 2A = (delaiLcd << 2) | 3 (attentes memoire gardees)
AppliquerDelai:
    ld   a, (delaiLcd)
    add  a, a
    add  a, a
    or   3
    out  (PORT_DELAI_V1), a
    ret

; ------------------------------------------------------------
; Afficher768 : envoie au LCD l'image de 768 octets pointee par HL, rangee
; par colonne (colonne 0 rangees 0..63, ..., colonne 11).
; Sortie : HL = HL + 768. Appelle Recevoir apres chaque colonne.
; Par colonne : 4 blocs de 16 x (test d'occupation + OUTI). OUTI decremente
; B : le compteur de blocs est donc dans E.
; ------------------------------------------------------------
Afficher768:
    ld   a, LCD_COLONNE_0
    ld   (colonne), a
A768Colonne:
    call AttLcdCmd
    ld   a, (colonne)
    out  (LCD_CMD), a
    call AttLcdCmd
    ld   a, LCD_RANGEE_0
    out  (LCD_CMD), a
    ld   c, LCD_DATA
    ld   e, 4
A768Bloc:
    REPT 16
IFNDEF SANS_ATTENTE_LCD
    in   a, (LCD_CMD)           ; LCD libre ?
    rla
IFDEF DIAG
    call c, AttLcdDonnee
ELSE
    jr   c, ASMPC-3
ENDIF
ENDIF
    outi                        ; 16 + d cycles
    ENDR
    dec  e
    jp   nz, A768Bloc           ; jp : 10 cycles quand le saut a lieu (jr : 12)

    push hl
    call Recevoir
    pop  hl

    ld   a, (colonne)
    inc  a
    ld   (colonne), a
    cp   LCD_COLONNE_FIN
    jp   nz, A768Colonne
    ret

; ------------------------------------------------------------
; AttLcdCmd : attend que le LCD soit libre avant une commande.
; Version DIAG : limite d'environ 0,15 s, puis Panne (code 2).
; Conserve BC et HL.
; ------------------------------------------------------------
IFDEF DIAG
AttLcdCmd:
    ld   a, 2
    jr   AttLcd
AttLcdDonnee:
    ld   a, 1
AttLcd:
    ld   (codeAtt), a
    push de
    ld   de, 0
AttLcdBoucle:
    in   a, (LCD_CMD)
    rla
    jr   nc, AttLcdOk
    dec  de
    ld   a, d
    or   e
    jr   nz, AttLcdBoucle
    ld   a, (codeAtt)
    jp   Panne
AttLcdOk:
    pop  de
    ret
codeAtt: defb 0
ELSE
AttLcdCmd:
    in   a, (LCD_CMD)
    rla
    jr   c, AttLcdCmd
    ret
ENDIF

colonne:  defb 0
delaiLcd: defb D_DEFAUT
