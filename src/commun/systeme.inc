; ============================================================
; systeme.inc - entree et sortie du programme, rapport de diagnostic
;
; Le programme commence par :   ld (spInitial), sp
;                               call EntrerVideo
; et sort par jp Quitter (depuis n'importe ou : la pile est retablie).
; ============================================================

; EntrerVideo : 15 MHz, indicateur et APD coupes, ecran efface, puis
; interruptions coupees, delai LCD applique, LCD initialise.
EntrerVideo:
    ld   a, 1
    out  (PORT_VITESSE), a
    bcall(_RunIndicOff)
    res  apdAble, (iy+apdFlags)
    bcall(_ClrLCDFull)
    di
    call AppliquerDelai
    jp   InitLcd

; ------------------------------------------------------------
; Quitter : retablit l'OS (timer, delai LCD, interruptions, APD) puis
; affiche les reglages (ou le rapport DIAG).
; ------------------------------------------------------------
Quitter:
    ld   sp, (spInitial)
IFDEF DIAG
    in   a, (4)
    ld   (v04), a
    in   a, (T1_BOUCLE)
    ld   (v31), a
    in   a, (LCD_CMD)
    ld   (v10), a
    ld   a, USB_PIPE_RX
    out  (USB_PIPE_SELECT), a
    in   a, (USB_RX_CSR)
    ld   (v94), a
    in   a, (USB_RX_COUNT)
    ld   (v96), a
ENDIF
    xor  a                      ; timer 1 arrete (sans effet pour MONO)
    out  (T1_ONOFF), a
    out  (T1_BOUCLE), a
    ld   a, DELAI_OS            ; delai LCD de l'OS AVANT tout bcall
    out  (PORT_DELAI_V1), a
    call RemettreUsbOS          ; variables USB de l'OS, une seule fois
    ei
    set  apdAble, (iy+apdFlags)
    bcall(_ClrLCDFull)
    bcall(_ClrScrnFull)
    ld   hl, 0
    ld   (curRow), hl
IFDEF DIAG
    ld   hl, txtCode
    ld   a, (codePanne)
    call Val8
    bcall(_NewLine)
    ld   hl, txtImg
    ld   de, (nbImages)
    call Val16
    bcall(_NewLine)
    ld   hl, txtPaq
    ld   de, (nbPaquets)
    call Val16
    bcall(_NewLine)
    ld   hl, txt04
    ld   a, (v04)
    call Val8
    ld   hl, txt31
    ld   a, (v31)
    call Val8
    ld   hl, txt10
    ld   a, (v10)
    call Val8
    ld   hl, txtCol
    ld   a, (colonne)
    call Val8
    ld   hl, txt94
    ld   a, (v94)
    call Val8
    ld   hl, txt96
    ld   a, (v96)
    call Val8
ENDIF
    ld   hl, txtDelai
    ld   a, (delaiLcd)
    call Val8
IFDEF AVEC_TIMER
    ld   hl, txtPeriode
    ld   a, (periode)
    call Val8
ENDIF
IFDEF AVEC_CALIB
    bcall(_NewLine)
    ld   hl, txtDMin            ; limite mesuree (D_MAX+1 = aucune)
    ld   a, (dMin)
    call Val8
ENDIF
    ret

; Val8 : texte (HL) puis A en decimal (5 caracteres)
Val8:
    push af
    bcall(_PutS)
    pop  af
    ld   l, a
    ld   h, 0
    bcall(_DispHL)
    ret

IFDEF DIAG
; Val16 : texte (HL) puis DE en decimal
Val16:
    push de
    bcall(_PutS)
    pop  hl
    bcall(_DispHL)
    ret

; Panne : A = code (1 LCD occupe avant une donnee, 2 avant une commande,
; 3 timer jamais arrive a echeance) ; sortie immediate avec rapport.
Panne:
    ld   (codePanne), a
    jp   Quitter

txtCode:   defb "CODE:", 0
txtImg:    defb "IMAGES:", 0
txtPaq:    defb "PAQUETS:", 0
txt04:     defb "P04", 0
txt31:     defb "P31", 0
txt10:     defb "P10", 0
txtCol:    defb "COL", 0
txt94:     defb "P94", 0
txt96:     defb "P96", 0
codePanne: defb 0
nbImages:  defw 0
nbPaquets: defw 0
v04:       defb 0
v31:       defb 0
v10:       defb 0
v94:       defb 0
v96:       defb 0
ENDIF

txtDelai:   defb "D=", 0         ; une ligne de 15 caracteres : "D=    3 N=  140"
txtPeriode: defb " N=", 0
spInitial:  defw 0
IFDEF AVEC_CALIB
txtDMin:    defb "DMIN=", 0
ENDIF
