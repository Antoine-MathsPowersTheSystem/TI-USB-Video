# TI-USB-Video

Lecture de vidéo en temps réel sur une **TI-84 Plus** (Z80, écran 96 × 64),
envoyée depuis un PC Linux par le câble USB, **jusqu'à 60 images/s en 4 niveaux
de gris** et plus de 250 images/s en noir et blanc.

![Aperçu de la vidéo de test (billard)](pc/apercu.gif)

Le PC fait tout le calcul : il prépare des images déjà rangées comme l'écran
les attend (et, en gris, les 3 sous-images). La calculatrice ne fait que
recevoir et recopier vers l'écran. Les programmes Z80 restent donc petits
(moins de 1,2 Ko) et sans test d'erreur.

## Matériel testé

- TI-84 Plus monochrome, OS 2.55MP, code au dos `P-0310N`
  (contrôleur LCD probablement Novatek NT7564H).
- Ubuntu 26.04, Python 3.15, PyUSB 1.3. La TI apparaît comme `0451:e003`.

Non testé : TI-83 Plus (pas d'USB), TI-84 Plus SE, TI-84 Plus CE (autre processeur,
autre écran : ne fonctionne pas). Les TI-84 Plus récentes (Kinpo, après 2018)
ont un contrôleur LCD différent : MONO et GRIS devraient fonctionner, les
variantes R sont à vérifier avec CALIB.

## Les programmes

| Programme | Image reçue | Principe | Taille |
|---|---|---|---|
| **MONO** | 768 o (noir et blanc) | double tampon, image affichée dès qu'elle est complète | 659 o |
| **GRIS** | 2304 o (3 sous-images) | triple tampon, sous-images cadencées par le timer à quartz | 902 o |
| MONOR, GRISR | idem | sans attente du LCD : délai matériel (port 2A) mesuré au démarrage | 853 / 1096 o |
| CALIB | — | mesure seule du délai LCD minimal | 725 o |
| MONOX, GRISX | idem | diagnostic : attentes limitées + rapport des ports à la sortie | 910 / 1166 o |

Les tampons d'images ne sont pas dans les programmes : MONO utilise deux zones
de RAM de l'OS (saveSScreen, appBackUpScreen), GRIS prend 6,9 Ko dans la RAM
libre (il affiche `RAM: 7 Ko requis` s'il n'y en a pas assez : archiver des
variables).

## Mesures (TI-84 Plus ci-dessus, PyUSB synchrone)

| | 60 i/s demandées | cadence maximale |
|---|---|---|
| MONO | 59,6 i/s, aucun retard | 251,9 i/s |
| GRIS | ~56 i/s (images sautées) | 56,6 i/s |
| **GRISR** | **60,0 i/s**, aucune image sautée | **66,6 i/s** |

CALIB mesure sur cette calculatrice DMIN = 3, le minimum que le matériel
autorise : l'écran suit des écritures sans test d'occupation au délai
matériel le plus court.

## Installation

Outils : [z88dk](https://github.com/z88dk/z88dk) (`z88dk-z80asm`, `z88dk-appmake`
dans le `PATH`), `make`, Python ≥ 3.10, et TILP (ou TI Connect) pour transférer
les `.8xp`.

```sh
pip install -r pc/requirements.txt
```

Accès à la TI sans être root (règle udev, puis débrancher/rebrancher) :

```sh
echo 'SUBSYSTEM=="usb", ATTRS{idVendor}=="0451", ATTRS{idProduct}=="e003", MODE="0666"' \
  | sudo tee /etc/udev/rules.d/99-ti84.rules
sudo udevadm control --reload-rules
```

## Compiler

```sh
make            # build/MONO.8xp, build/GRIS.8xp
make rapide     # MONOR, GRISR, CALIB
make diag       # MONOX, GRISX
make tailles    # tout compiler et afficher les tailles
make video      # pc/billard.bin (gris) et pc/billard_nb.bin (noir et blanc)
make test       # vérifie le format des images, sans calculatrice
```

## Utiliser

1. Transférer le programme sur la TI (TILP), puis le lancer :
   `Asm(prgmGRISR)` (catalogue `2nde` `0` pour `Asm(`).
2. Sur le PC :

```sh
cd pc
python3 envoi.py billard.bin --fps 60            # GRIS / GRISR / GRISX
python3 envoi.py --mono billard_nb.bin --fps 60  # MONO / MONOR / MONOX
python3 envoi.py billard.bin --fps 0             # aussi vite que la TI suit
python3 envoi.py billard.bin --essai             # sans calculatrice
```

`envoi.py` affiche la cadence obtenue, les temps d'écriture USB et le nombre
d'images en retard ou sautées. Par défaut il saute les images en retard pour
que la vidéo garde sa durée (`--sans-saut` pour tout envoyer).

Touches sur la TI :

| Touche | Effet |
|---|---|
| [→] / [←] | délai LCD d ± 1 |
| [↑] / [↓] (GRIS) | période N d'une sous-image ± 1 (N/32768 s) |
| [+] / [−] (GRIS) | N ± 10 |
| [clear] | quitter ; affiche `D=`, `N=` (et `DMIN=` pour les variantes R) |

Après une erreur côté PC, relancer le programme sur la TI : sinon les images
arrivent décalées.

### Fabriquer une vidéo

`pc/simulation.py` produit la vidéo de test (une bille de billard) :

```sh
python3 simulation.py -o lent.bin --fps 60 --duree 60 --vitesse 20
python3 simulation.py --nb -o billard_nb.bin
python3 simulation.py --avance 0.08 --gif apercu.gif   # pré-allumage de l'avant de la bille
python3 simulation.py --help
```

Pour une autre source (vidéo, animation), il suffit d'écrire un fichier
d'images mises bout à bout, au format décrit ci-dessous.

## Formats

Une image noir et blanc fait **768 octets rangés par colonne** : octets de la
colonne 0 (pixels x = 0..7) pour les rangées 0 à 63, puis colonne 1, …,
colonne 11. Dans chaque octet, le bit 7 est le pixel de gauche. C'est l'ordre
dans lequel le contrôleur LCD reçoit les données, d'où une copie sans calcul.

En gris (GRIS), une image est faite de **3 sous-images** de ce type
(2304 octets), affichées l'une après l'autre. Un pixel de niveau v (0 à 3) est
allumé dans v sous-images sur 3 ; le choix des sous-images suit
(x + y + k) mod 3 pour éviter le scintillement par zones.

## Fonctionnement

- **USB** : la TI tourne interruptions coupées et interroge directement le
  contrôleur USB (Mentor HDRC) : paquet prêt = port 94 bit 0, données port A2,
  64 octets par paquet. Le PC envoie chaque image en une seule écriture
  bulk synchrone ; le contrôle de flux USB l'empêche de déborder la TI.
- **Recouvrement** : la TI lit l'USB entre deux colonnes pendant qu'elle
  remplit l'écran, et pendant l'attente du timer (GRIS). Les tampons multiples
  permettent de recevoir l'image suivante pendant l'affichage de l'actuelle.
- **Écran** : copie par `outi`, avec test d'occupation (MONO, GRIS) ou avec un
  délai fixe imposé par le matériel (port 2A) dans les variantes R. Ce délai
  est calibré au démarrage : la TI écrit une image test sans attente, la relit
  et cherche le plus petit délai sans erreur (`src/commun/calib.inc`).
- **Gris** : le timer à quartz 1 (32 768 Hz) cadence les sous-images sans gigue,
  à 234 Hz par défaut (N = 140).

```
src/commun/constantes.inc  ports et constantes
src/commun/usb.inc         réception d'un paquet USB
src/commun/lcd.inc         initialisation du LCD, délai (port 2A), copie de 768 octets
src/commun/calib.inc       mesure du délai LCD minimal (variantes R, CALIB)
src/commun/timer.inc       timer à quartz 1 (GRIS)
src/commun/clavier.inc     touches de réglage
src/commun/systeme.inc     entrée/sortie, rapport de diagnostic
src/MONO.asm, src/GRIS.asm, src/CALIB.asm
pc/simulation.py           vidéo de test
pc/envoi.py                envoi d'une vidéo
pc/test_format.py          vérification du format (make test)
pc/bench_usb.py            banc d'essai PyUSB / python-libusb1
```

Chaque programme définit `Recevoir`, que la base commune appelle entre deux
colonnes et pendant l'attente du timer.

## Historique

Le projet a commencé par un programme qui attendait une interruption de l'OS
par paquet USB (9 images/s), puis est passé à l'interrogation directe du
contrôleur USB (200 images/s en réception seule), aux gris calculés par le PC,
au triple tampon et au réglage matériel du délai LCD. Les principales leçons :

- `halt` attend l'interruption de l'OS (107,79 Hz) : 1 paquet toutes les 9,28 ms.
  Interroger le contrôleur USB en boucle est 20 fois plus rapide.
- Il faut tester le bit 0 du port 94 (paquet prêt), pas le compteur du port 96 :
  le compteur peut valoir 0 alors qu'un paquet attend, et la réception se bloque.
- Interruptions coupées, le PC ne doit envoyer aucune requête de contrôle USB
  (`set_configuration`) : seule la routine de l'OS y répond, et l'échec fait
  ensuite refuser toutes les écritures par Linux (Errno 5).
- Côté PC, PyUSB synchrone (une écriture par image) est plus rapide que
  python-libusb1, synchrone ou asynchrone (voir `bench_usb.py`).
- L'option `-opt-speed` de z80asm remplace les `jr` par des `jp`, plus lents
  quand le saut n'est pas pris : elle n'est pas utilisée.

## Références

- WikiTI, ports du TI-83 Plus / TI-84 Plus : <https://wikiti.brandonw.net/index.php/83Plus:Ports>
- siraben, *ti84p-re* : rétro-ingénierie de l'OS 2.55MP de la TI-84 Plus
  (routines USB et LCD de l'OS) : <https://siraben.github.io/ti84p-re/>
  (sources : <https://github.com/siraben/ti84p-re>).
- Fiches des contrôleurs LCD Toshiba T6A04 / T6K04.

## Licence

Code du projet sous licence [MIT](LICENSE).

Exception : `inc/ti83plus_z88dk.inc` est une adaptation pour z88dk du fichier
`ti83plus.inc` du SDK de Texas Instruments (© 1999, 2001 Texas Instruments) ;
il n'est pas couvert par la licence MIT et reste soumis aux conditions de TI.
