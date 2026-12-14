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

Temps : toutes les mesures sont des entiers en nanosecondes, lus sur
l'horloge monotone du noyau (time.perf_counter_ns, CLOCK_MONOTONIC sous
Linux) : c'est le temps reel ecoule, pas le temps de calcul du processus.
La cadence est une fraction exacte (Fraction) : les echeances sont des
entiers calcules sans derive, meme pour 29,97 i/s. Conversion en ms ou en s
seulement a l'affichage. time.process_time_ns ne sert qu'a indiquer le
temps processeur consomme par Python.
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
from fractions import Fraction
from pathlib import Path

import usb.core  # type: ignore[import-untyped]
import usb.util  # type: ignore[import-untyped]

VID, PID = 0x0451, 0xE003
EP_OUT = 0x02
TIMEOUT_MS = 2000
NS_PAR_S = 1_000_000_000
NS_PAR_MS = 1_000_000
MARGE_SOMMEIL_NS = 1_000_000  # on dort jusqu'a 1 ms de l'echeance, puis attente active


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
        sys.exit(
            f"{chemin} : {len(donnees)} octets, pas un multiple de {taille} "
            f"(fichier genere pour une autre version ?)."
        )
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
    ep = usb.util.find_descriptor(
        interface, custom_match=lambda e: e.bEndpointAddress == EP_OUT
    )
    if ep is None:
        sys.exit(f"Endpoint USB OUT {EP_OUT:#04x} introuvable.")
    try:
        yield ep
    finally:
        usb.util.dispose_resources(dev)


class FausseCalculatrice:
    """--essai : imite une ecriture de ~11 ms (mesure en reception seule, 36 paquets)."""

    def __init__(self, duree_ns: int = 11 * NS_PAR_MS) -> None:
        self.duree_ns = duree_ns

    def write(self, image: array, timeout: int) -> int:
        time.sleep(self.duree_ns / NS_PAR_S)
        return len(image)


# ------------------------------------------------------------
# Cadence et mesures
# ------------------------------------------------------------
def attendre_jusqua(echeance_ns: int) -> None:
    """Dort jusqu'a MARGE_SOMMEIL_NS de l'echeance, puis attente active."""
    if (reste := echeance_ns - time.perf_counter_ns()) > MARGE_SOMMEIL_NS:
        time.sleep((reste - MARGE_SOMMEIL_NS) / NS_PAR_S)
    while time.perf_counter_ns() < echeance_ns:
        pass


def ms(ns: int) -> float:
    """Conversion pour l'affichage seulement."""
    return ns / NS_PAR_MS


@dataclass
class Mesures:
    ecritures_ns: list[int] = field(default_factory=list)  # duree de chaque ep.write
    ecarts_ns: list[int] = field(default_factory=list)  # depart reel - echeance
    en_retard: int = 0
    sautees: int = 0

    def rapport(self, total_ns: int, cpu_ns: int, cadencee: bool) -> str:
        n = len(self.ecritures_ns)
        if n == 0 or total_ns <= 0:
            return "Aucune image envoyee."
        e = sorted(self.ecritures_ns)
        lignes = [
            f"{n} images en {total_ns / NS_PAR_S:.3f} s -> {n * NS_PAR_S / total_ns:.1f} i/s",
            f"ecriture USB par image : min/med/p95/max = {ms(e[0]):.3f}"
            f"/{ms(statistics.median_low(e)):.3f}/{ms(e[int(0.95 * (n - 1))]):.3f}"
            f"/{ms(e[-1]):.3f} ms",
        ]
        if cadencee:
            a = sorted(self.ecarts_ns)
            lignes += [
                f"depart / echeance : med/p95/max = {ms(statistics.median_low(a)):.3f}"
                f"/{ms(a[int(0.95 * (n - 1))]):.3f}/{ms(a[-1]):.3f} ms",
                f"images en retard : {self.en_retard}, sautees : {self.sautees}",
            ]
        lignes.append(
            f"temps processeur Python : {cpu_ns / NS_PAR_S:.3f} s "
            f"({100 * cpu_ns / total_ns:.0f} % du temps reel)"
        )
        return "\n".join(lignes)


def envoyer(
    ep, images: list[array], total: int, fps: Fraction, sauter: bool, mesures: Mesures
) -> None:
    """Envoie total images (images rejouees en boucle) a la cadence fps.

    fps = p/q images par seconde : l'image k part a debut + k*q*1e9 // p ns
    (entier exact, aucune derive). Retard compare a la periode q*1e9/p sans
    division : retard * p > q * 1e9.
    """
    p, q = fps.numerator, fps.denominator
    unite = q * NS_PAR_S  # = periode_ns * p
    debut = time.perf_counter_ns()
    k = 0
    while k < total:
        if p:
            echeance = debut + k * unite // p
            retard = time.perf_counter_ns() - echeance
            if 2 * retard * p > unite:  # plus d'une demi-periode
                mesures.en_retard += 1
                if sauter and retard * p > unite:  # plus d'une periode : sauter
                    attendue = min((echeance + retard - debut) * p // unite, total - 1)
                    mesures.sautees += attendue - k
                    k = attendue
                    echeance = debut + k * unite // p
            attendre_jusqua(echeance)
            mesures.ecarts_ns.append(time.perf_counter_ns() - echeance)
        t0 = time.perf_counter_ns()
        ep.write(images[k % len(images)], timeout=TIMEOUT_MS)
        mesures.ecritures_ns.append(time.perf_counter_ns() - t0)
        k += 1


# ------------------------------------------------------------
def main() -> None:
    p = argparse.ArgumentParser(description="Envoi d'une video a GRIS ou MONO")
    p.add_argument("fichier", type=Path)
    p.add_argument("--fps", type=float, default=25, help="0 = aussi vite que possible")
    p.add_argument("--boucles", type=int, default=1)
    p.add_argument(
        "--mono", action="store_true", help="MONO.8xp : images de 768 octets"
    )
    p.add_argument(
        "--octets",
        type=int,
        default=None,
        help="taille d'une image (defaut : 2304 pour GRIS, 768 avec --mono)",
    )
    p.add_argument(
        "--essai",
        type=float,
        nargs="?",
        const=11.0,
        default=None,
        metavar="MS",
        help="sans calculatrice : fausse ecriture de MS ms (11 par defaut)",
    )
    p.add_argument(
        "--sans-saut",
        action="store_true",
        help="ne jamais sauter d'image en retard (la video ralentit)",
    )
    args = p.parse_args()

    if args.octets is None:
        args.octets = 768 if args.mono else 2304
    images = charger_images(args.fichier, args.octets)
    total_images = len(images) * args.boucles
    print(
        f"{total_images} images de {args.octets} octets, cadence demandee : "
        + (f"{args.fps:g} i/s" if args.fps > 0 else "maximale")
        + (
            f" - ESSAI sans calculatrice ({args.essai:g} ms/ecriture)"
            if args.essai is not None
            else ""
        )
    )

    # cadence exacte : 25 -> 25/1, 29.97 -> 2997/100 (0 = sans cadence)
    fps = Fraction(args.fps).limit_denominator(1000) if args.fps > 0 else Fraction(0)
    mesures = Mesures()
    debut = time.perf_counter_ns()
    cpu_debut = time.process_time_ns()
    try:
        if args.essai is not None:
            envoyer(
                FausseCalculatrice(round(args.essai * NS_PAR_MS)),
                images,
                total_images,
                fps,
                not args.sans_saut,
                mesures,
            )
        else:
            with calculatrice() as ep:
                envoyer(ep, images, total_images, fps, not args.sans_saut, mesures)
    except KeyboardInterrupt:
        print("\nInterrompu.")
    except usb.core.USBError as erreur:
        print(f"\nErreur USB a l'image {len(mesures.ecritures_ns) + 1} : {erreur}")
        print(
            "Le programme est-il lance sur la TI ? Apres une erreur, le relancer (images decalees)."
        )
    print(
        mesures.rapport(
            time.perf_counter_ns() - debut,
            time.process_time_ns() - cpu_debut,
            args.fps > 0,
        )
    )


if __name__ == "__main__":
    main()
