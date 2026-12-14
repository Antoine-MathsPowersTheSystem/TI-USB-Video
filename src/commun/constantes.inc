; ============================================================
; constantes.inc - ports et constantes communs a MONO et GRIS
; Sources : ti84p-re.pdf (OS 2.55MP), WikiTI (ports), mesures du projet.
; ============================================================

; --- USB (controleur Mentor HDRC), pipe 2 = endpoint OUT 0x02 ---
defc USB_PIPE_SELECT = $8E      ; choix du pipe courant
defc USB_RX_CSR      = $94      ; bit 0 = paquet pret (RxPktRdy)
defc USB_RX_COUNT    = $96      ; octets du paquet
defc USB_RX_FIFO     = $A2      ; donnees du pipe 2
defc USB_PORT_8B     = $8B
defc USB_INT_ENABLE  = $5B
defc USB_WAITING_CNT = $9C27
defc USB_PIPE_RX     = 2
defc USB_PAQUET_MAX  = 64
defc USBflags2       = $41
defc dataReady       = 5

; --- LCD (ports 10/11) ---------------------------------------
defc LCD_CMD         = $10      ; commande / etat (bit 7 = occupe)
defc LCD_DATA        = $11
defc LCD_8BITS       = $01
defc LCD_DESCEND     = $05      ; rangee suivante apres chaque donnee
defc LCD_RANGEE_0    = $80
defc LCD_COLONNE_0   = $20
defc LCD_COLONNE_FIN = $2C

; --- ASIC : vitesse et delai LCD -----------------------------
defc PORT_VITESSE    = $20      ; 1 = 15 MHz, registre de delai actif = 2A
defc PORT_DELAI_V1   = $2A      ; (d << 2) | 3 : +d cycles par acces LCD
defc DELAI_OS        = $27      ; valeur de l'OS 2.55MP (d = 9)
defc D_MIN           = 3        ; en dessous, le LCD ne repond plus
defc D_MAX           = 63
IFDEF SANS_ATTENTE_LCD
defc D_DEFAUT        = 48       ; espacement fixe prudent, a baisser ([gauche])
ELSE
defc D_DEFAUT        = 3
ENDIF

; --- Timer a quartz 1 (GRIS) ---------------------------------
defc T1_ONOFF        = $30
defc T1_BOUCLE       = $31
defc T1_COMPTEUR     = $32
defc T1_32768HZ      = $44
defc T1_EXPIRE       = 5        ; port 04, bit 5
defc MARGE           = 5        ; ticks minimum pour lire un paquet en attente

; --- Clavier (bits renvoyes par LireTouches) -----------------
defc T_BAS = 0
defc T_GAUCHE = 1
defc T_DROITE = 2
defc T_HAUT = 3
defc T_PLUS = 4
defc T_MOINS = 5
defc T_CLEAR = 6

defc OCTETS_SOUS     = 768      ; une image LCD 96 x 64, rangee par colonne
