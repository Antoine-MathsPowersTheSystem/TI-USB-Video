# BILLARD — lecteurs vidéo USB pour TI-84 Plus (Z80, OS 2.55MP)

Deux programmes, une base commune :

| Programme | Format reçu | Principe | Taille .8xp |
|---|---|---|---|
| **MONO** | 768 o/image (noir et blanc) | double tampon, image affichée dès qu'elle est complète | ~620 o |
| **GRIS** | 2304 o/image (3 sous-images LCD) | triple tampon, sous-images calées sur le timer à quartz | ~860 o |

Les tampons ne sont **pas** dans les programmes : MONO utilise saveSScreen et
appBackUpScreen, GRIS prend 6,9 Ko dans la RAM libre de l'OS (entre FPS et OPS).

```
src/commun/constantes.inc  ports et constantes
src/commun/usb.inc         LirePaquetSiPret (port 94 bit 0, port 96, A2, libération)
src/commun/lcd.inc         InitLcd, délai ASIC (port 2A), Afficher768 (outi)
src/commun/timer.inc       timer à quartz 1 (GRIS)
src/commun/clavier.inc     port 01, touches de réglage
src/commun/systeme.inc     entrée/sortie, rapport de diagnostic
src/MONO.asm, src/GRIS.asm
pc/simulation.py  (--nb pour MONO), pc/envoi.py (--mono pour MONO)
```

Chaque programme définit `Recevoir`, appelée par la base commune entre deux
colonnes affichées et pendant l'attente du timer.

## Compiler
    make            MONO, GRIS
    make rapide     MONOR, GRISR (sans test d'occupation du LCD : délai d via le port 2A)
    make diag       MONOX, GRISX (attentes limitées + rapport CODE/IMAGES/PAQUETS/ports)
    make tailles    tout compiler et afficher les tailles
    make video      pc/billard.bin (gris) et pc/billard_nb.bin (noir et blanc)

## Utiliser
    Asm(prgmGRIS)   puis  python3 envoi.py billard.bin
    Asm(prgmMONO)   puis  python3 envoi.py --mono billard_nb.bin

Touches : [droite]/[gauche] délai LCD d ±1 ; GRIS : [haut]/[bas] période N ±1,
[+]/[-] ±10 ; [clear] quitte et affiche `D=` (et `N=`).
Après une erreur côté PC, relancer le programme sur la TI (images décalées).
