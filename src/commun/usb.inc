; ============================================================
; usb.inc - reception directe d'un paquet (sans l'OS, interruptions coupees)
;
; LirePaquetSiPret
;   Entree : HL = destination
;   Sortie : CF = 1 si un paquet a ete pris (HL avance de sa taille),
;            CF = 0 si aucun paquet n'attendait (HL inchange).
;   Detruit : A, B, C.
; Test "paquet pret" = bit 0 du port 94 (RxPktRdy), comme l'OS. Un paquet
; dont le compteur (port 96) vaut 0 est quand meme libere : le tester par
; le compteur bloquait la reception (observe en diagnostic : P94 = 3, P96 = 0).
;
; Optimisations (WikiTI, Z80 Optimization : boucles deroulees) :
;   - paquet plein de 64 octets : 4 x 16 INI (16 cycles par octet + 12 par
;     bloc de 16 = 1072 cycles) au lieu d'INIR (21 cycles par octet, 1339) ;
;   - plus de mise a jour des variables USB de l'OS a chaque paquet
;     (drapeaux (iy+41), compteur 9C27h, port 5B) : interruptions coupees,
;     l'OS ne les lit pas. RemettreUsbOS les remet une seule fois en sortie.
;   Gain : ~350 cycles par paquet, ~0,8 ms de TI par image en gris (36 paquets).
; ============================================================
LirePaquetSiPret:
    ld   a, USB_PIPE_RX
    out  (USB_PIPE_SELECT), a
    in   a, (USB_RX_CSR)
    rra                         ; bit 0 -> retenue
    ret  nc
IFDEF DIAG
    push hl
    ld   hl, (nbPaquets)
    inc  hl
    ld   (nbPaquets), hl
    pop  hl
ENDIF
    in   a, (USB_RX_COUNT)
    ld   c, USB_RX_FIFO
    cp   USB_PAQUET_MAX
    jr   nz, LPAutreTaille
    ld   b, a                   ; 64 octets : 4 blocs de 16 INI
IFDEF LECTURE_LENTE
    inir
ELSE
LPBloc:
    REPT 16
    ini                         ; (HL) <- port C, HL+1, B-1 ; Z quand B = 0
    ENDR
    jr   nz, LPBloc
ENDIF
    jr   LPLiberer
LPAutreTaille:                  ; paquet vide ou court (rare)
    jr   nc, LPLiberer          ; > 64 : impossible en full speed, on libere
    or   a
    jr   z, LPLiberer           ; paquet vide
    ld   b, a
    inir
LPLiberer:
    in   a, (USB_RX_CSR)        ; paquet lu : on le libere
    and  $FE
    out  (USB_RX_CSR), a
    ld   a, $A1
    out  (USB_PORT_8B), a
    scf
    ret

; RemettreUsbOS : a appeler une fois avant de rendre la main a l'OS
; (remplace les mises a jour faites autrefois a chaque paquet).
RemettreUsbOS:
    xor  a
    ld   (USB_WAITING_CNT), a
    res  dataReady, (iy+USBflags2)
    res  0, (iy+USBflags2)
    inc  a
    out  (USB_INT_ENABLE), a
    ret
