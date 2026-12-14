#!/usr/bin/env python3
"""Envoie une video (simulation.py) a GRIS.8xp ou MONO.8xp.

GRIS : 2304 octets par image (3 sous-images LCD), 36 paquets de 64.
MONO : 768 octets par image (option --mono), 12 paquets.
Une ecriture USB synchrone PyUSB par image. C'est la TI qui cadence les
sous-images (timer a quartz) : --fps regle seulement la cadence des VRAIES
images. Si la TI n'a pas fini l'image precedente, ep.write attend (controle
de flux USB) : le PC ne peut pas la noyer.

Lancer d'abord Asm(prgmGRIS) (ou Asm(prgmMONO)) sur la calculatrice.

    python3 envoi.py billard.bin               # GRIS, 25 images/s
    python3 envoi.py --mono billard_nb.bin     # MONO
    python3 envoi.py billard.bin --fps 0       # aussi vite que la TI suit
    python3 envoi.py billard.bin --boucles 5
    python3 envoi.py billard.bin --essai       # sans calculatrice : teste la cadence
    python3 envoi.py billard.bin --sans-saut   # tout envoyer, meme en retard

Memes commandes pour MONOR/GRISR (delai LCD mesure) et MONOX/GRISX (diagnostic).

Temps reel : si l'envoi prend plus d'une periode de retard, les images en
retard sont SAUTEES (comme un lecteur video), pour que la video garde sa
duree. --sans-saut envoie toutes les images, quitte a ralentir.
"""

from __future__ import annotations

import argparse
import statistics
import sys
import time
from array import array
from collections.abc import Iterator
from contextlib import contextmanager
from dataclasses import dataclass, field
from pathlib import Path

import usb.core  # type: ignore[import-untyped]
import usb.util  # type: ignore[import-untyped]

VID, PID = 0x0451, 0xE003
EP_OUT = 0x02
TIMEOUT_MS = 2000
MARGE_SOMMEIL_S = 0.001  # on dort jusqu'a 1 ms de l'echeance, puis attente active


# ------------------------------------------------------------
# Donnees
# ------------------------------------------------------------
def charger_images(chemin: Path, taille: int) -> list[array]:
    """Decoupe le fichier en images, chacune deja convertie en array('B').

    PyUSB transmet un array('B') tel quel (usb._interop.as_array) : la
    conversion est faite une seule fois ici, et non a chaque ecriture.
    memoryview evite la copie intermediaire des tranches.
    """
    donnees = chemin.read_bytes()
    if not donnees or len(donnees) % taille:
        sys.exit(f"{chemin} : {len(donnees)} octets, pas un multiple de {taille} "
                 f"(fichier genere pour une autre version ?).")
    vue = memoryview(donnees)
    return [array("B", vue[i : i + taille]) for i in range(0, len(donnees), taille)]


# ------------------------------------------------------------
# USB
# ------------------------------------------------------------
@contextmanager
def calculatrice() -> Iterator[usb.core.Endpoint]:
    """Ouvre la TI, donne l'endpoint OUT 0x02, libere tout en sortie."""
    dev = usb.core.find(idVendor=VID, idProduct=PID)
    if dev is None:
        sys.exit("Calculatrice introuvable (0451:e003).")
    # Ne PAS reconfigurer une calculatrice deja configuree : SET_CONFIGURATION
    # est une requete de controle (endpoint 0) a laquelle seule repond la
    # routine d'interruption de l'OS. GRIS et MONO tournent sans interruptions : la
    # requete echouerait au bout de 5 s, puis Linux refuserait toutes les
    # ecritures (Errno 5). Le noyau configure deja la TI a l'enumeration.
    try:
        configuree = dev.get_active_configuration() is not None
    except usb.core.USBError:
        configuree = False
    if not configuree:
        dev.set_configuration()
    interface = dev.get_active_configuration()[(0, 0)]
    ep = usb.util.find_descriptor(interface, custom_match=lambda e: e.bEndpointAddress == EP_OUT)
    if ep is None:
        sys.exit(f"Endpoint USB OUT {EP_OUT:#04x} introuvable.")
    try:
        yield ep
    finally:
        usb.util.dispose_resources(dev)


class FausseCalculatrice:
    """--essai : imite une ecriture de ~11 ms (mesure en reception seule, 36 paquets)."""

    def __init__(self, duree_s: float = 0.011) -> None:
        self.duree_s = duree_s

    def write(self, image: array, timeout: int) -> int:
        time.sleep(self.duree_s)
        return len(image)


# ------------------------------------------------------------
# Cadence et mesures
# ------------------------------------------------------------
def attendre_jusqua(echeance: float) -> None:
    """Dort jusqu'a MARGE_SOMMEIL_S de l'echeance, puis attente active."""
    if (reste := echeance - time.perf_counter()) > MARGE_SOMMEIL_S:
        time.sleep(reste - MARGE_SOMMEIL_S)
    while time.perf_counter() < echeance:
        pass


@dataclass
class Mesures:
    ecritures_ms: list[float] = field(default_factory=list)  # duree de chaque ep.write
    ecarts_ms: list[float] = field(default_factory=list)     # depart reel - echeance
    en_retard: int = 0
    sautees: int = 0

    def rapport(self, total_s: float, cadencee: bool) -> str:
        n = len(self.ecritures_ms)
        if n == 0:
            return "Aucune image envoyee."
        e = sorted(self.ecritures_ms)
        lignes = [
            f"{n} images en {total_s:.2f} s -> {n / total_s:.1f} i/s",
            f"ecriture USB par image : min/med/p95/max = {e[0]:.1f}/{statistics.median(e):.1f}"
            f"/{e[int(0.95 * (n - 1))]:.1f}/{e[-1]:.1f} ms",
        ]
        if cadencee:
            a = sorted(self.ecarts_ms)
            lignes += [
                f"depart / echeance : med/p95/max = {statistics.median(a):.2f}"
                f"/{a[int(0.95 * (n - 1))]:.2f}/{a[-1]:.2f} ms",
                f"images en retard : {self.en_retard}, sautees : {self.sautees}",
            ]
        return "\n".join(lignes)


def envoyer(ep, images: list[array], total: int, fps: float, sauter: bool,
            mesures: Mesures) -> None:
    """Envoie total images (images rejouees en boucle) a la cadence fps."""
    periode = 1 / fps if fps > 0 else 0.0
    debut = time.perf_counter()
    k = 0
    while k < total:
        if periode:
            echeance = debut + k * periode
            maintenant = time.perf_counter()
            if maintenant > echeance + periode / 2:
                mesures.en_retard += 1
                if sauter and maintenant > echeance + periode:
                    attendue = min(int((maintenant - debut) / periode), total - 1)
                    mesures.sautees += attendue - k
                    k = attendue
                    echeance = debut + k * periode
            attendre_jusqua(echeance)
            mesures.ecarts_ms.append((time.perf_counter() - echeance) * 1000)
        t0 = time.perf_counter()
        ep.write(images[k % len(images)], timeout=TIMEOUT_MS)
        mesures.ecritures_ms.append((time.perf_counter() - t0) * 1000)
        k += 1


# ------------------------------------------------------------
def main() -> None:
    p = argparse.ArgumentParser(description="Envoi d'une video a GRIS ou MONO")
    p.add_argument("fichier", type=Path)
    p.add_argument("--fps", type=float, default=25, help="0 = aussi vite que possible")
    p.add_argument("--boucles", type=int, default=1)
    p.add_argument("--mono", action="store_true", help="MONO.8xp : images de 768 octets")
    p.add_argument("--octets", type=int, default=None,
                   help="taille d'une image (defaut : 2304 pour GRIS, 768 avec --mono)")
    p.add_argument("--essai", type=float, nargs="?", const=11.0, default=None, metavar="MS",
                   help="sans calculatrice : fausse ecriture de MS ms (11 par defaut)")
    p.add_argument("--sans-saut", action="store_true",
                   help="ne jamais sauter d'image en retard (la video ralentit)")
    args = p.parse_args()

    if args.octets is None:
        args.octets = 768 if args.mono else 2304
    images = charger_images(args.fichier, args.octets)
    total_images = len(images) * args.boucles
    print(f"{total_images} images de {args.octets} octets, cadence demandee : "
          + (f"{args.fps:g} i/s" if args.fps > 0 else "maximale")
          + (f" - ESSAI sans calculatrice ({args.essai:g} ms/ecriture)" if args.essai is not None else ""))

    mesures = Mesures()
    debut = time.perf_counter()
    try:
        if args.essai is not None:
            envoyer(FausseCalculatrice(args.essai / 1000), images, total_images, args.fps, not args.sans_saut, mesures)
        else:
            with calculatrice() as ep:
                envoyer(ep, images, total_images, args.fps, not args.sans_saut, mesures)
    except KeyboardInterrupt:
        print("\nInterrompu.")
    except usb.core.USBError as erreur:
        print(f"\nErreur USB a l'image {len(mesures.ecritures_ms) + 1} : {erreur}")
        print("Le programme est-il lance sur la TI ? Apres une erreur, le relancer (images decalees).")
    print(mesures.rapport(time.perf_counter() - debut, args.fps > 0))


if __name__ == "__main__":
    main()
