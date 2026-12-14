; ============================================================
; calib.inc - mesure du plus petit delai LCD utilisable (port 2A)
;
; Pour d = D_MAX, D_MAX-1, ..., D_MIN :
;   1. ecrit une image test de 768 octets par OUTI SANS test d'occupation,
;      avec 2A = (d << 2) | 3 (espacement fixe par le materiel) ;
;   2. la relit lentement (delai de l'OS + test d'occupation, lecture
;      factice apres chaque commande d'adresse) ;
;   3. compare octet par octet.
; On s'arrete au premier echec : dMin = dernier d sans erreur. Ce qu'on
; relit dans le controleur est exactement ce qui s'affiche.
;
; Calibrer : sortie A = dMin (D_MAX+1 si meme D_MAX echoue), aussi dans
;            (dMin). Ecran efface a la fin. Detruit tout.
; Utilise appBackUpScreen (768 octets) comme image test.
; ============================================================
defc TAMPON_TEST = appBackUpScreen
defc MARGE_D     = 2            ; crans ajoutes a dMin pour l'usage normal

Calibrer:
    ld   a, D_MAX+1
    ld   (dMin), a
    ld   a, D_MAX
CalBoucle:
    ld   (dTest), a
    call EssaiDelai             ; CF = 1 : echec
    jr   c, CalFin
    ld   a, (dTest)
    ld   (dMin), a
    cp   D_MIN
    jr   z, CalFin
    dec  a
    jr   CalBoucle
CalFin:
    xor  a                      ; ecran blanc
    call RemplirTest
    ld   a, (dMin)
    cp   D_MAX+1
    jr   c, CalEcrire
    ld   a, D_MAX
CalEcrire:
    ld   (delaiLcd), a
    call AppliquerDelai
    call EcrireTest
    ld   a, (dMin)
    ret

; EssaiDelai : A = d a tester. CF = 0 si l'image relue est identique.
EssaiDelai:
    call RemplirTest            ; motif qui depend de d (A)
    ld   a, (dTest)
    ld   (delaiLcd), a
    call AppliquerDelai
    call EcrireTest
    ld   a, DELAI_OS            ; relecture lente et sure
    out  (PORT_DELAI_V1), a
    ld   hl, TAMPON_TEST
    ld   a, LCD_COLONNE_0
    ld   (colonne), a
EDColonne:
    call AttLcdCmd
    ld   a, (colonne)
    out  (LCD_CMD), a
    call AttLcdCmd
    ld   a, LCD_RANGEE_0
    out  (LCD_CMD), a
    call AttLcdCmd
    in   a, (LCD_DATA)          ; lecture factice (le controleur a un octet de retard)
    ld   b, 64
EDOctet:
    call AttLcdCmd
    in   a, (LCD_DATA)
    cp   (hl)
    jr   nz, EDEchec
    inc  hl
    djnz EDOctet
    ld   a, (colonne)
    inc  a
    ld   (colonne), a
    cp   LCD_COLONNE_FIN
    jr   nz, EDColonne
    or   a                      ; CF = 0 : identique
    ret
EDEchec:
    scf
    ret

; RemplirTest : TAMPON_TEST[i] = suite x <- 5x + 1 (mod 256), depart A.
; Les 256 valeurs d'octet y passent toutes. A = 0 : image blanche.
RemplirTest:
    ld   hl, TAMPON_TEST
    ld   de, OCTETS_SOUS
    or   a
    jr   nz, RTSuite
RTZero:
    ld   (hl), a
    inc  hl
    dec  de
    ld   c, a
    ld   a, d
    or   e
    ld   a, c
    jr   nz, RTZero
    ret
RTSuite:
    ld   (hl), a
    inc  hl
    ld   c, a                   ; a = 5a + 1
    add  a, a
    add  a, a
    add  a, c
    inc  a
    dec  de
    ld   c, a
    ld   a, d
    or   e
    ld   a, c
    jr   nz, RTSuite
    ret

; EcrireTest : TAMPON_TEST -> LCD par OUTI sans test d'occupation
EcrireTest:
    ld   hl, TAMPON_TEST
    ld   a, LCD_COLONNE_0
    ld   (colonne), a
ETColonne:
    call AttLcdCmd
    ld   a, (colonne)
    out  (LCD_CMD), a
    call AttLcdCmd
    ld   a, LCD_RANGEE_0
    out  (LCD_CMD), a
    ld   c, LCD_DATA
    ld   e, 4
ETBloc:
    REPT 16
    outi
    ENDR
    dec  e
    jr   nz, ETBloc
    ld   a, (colonne)
    inc  a
    ld   (colonne), a
    cp   LCD_COLONNE_FIN
    jr   nz, ETColonne
    ret

dTest: defb 0
dMin:  defb 0
