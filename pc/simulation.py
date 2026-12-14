#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Simulation de billard idealiste pour l'ecran TI-84 Plus (96 x 64).
Generateur de videos de test du projet TI-USB-Video.

Modele physique
---------------
Une bille circulaire se deplace a vitesse constante entre des parois
rectangulaires. Les rebonds sont speculaires et sans perte de vitesse.
Ils sont calcules analytiquement par depliement (onde triangulaire) :
aucune integration numerique ni detection iterative de collision.

Le rectangle est celui des pixels : x dans [0, 95], y dans [0, 63].
Le centre de la bille reste a une distance rayon des bords, afin que
son disque ne sorte jamais de l'ecran.

Formats binaires
----------------
Par defaut : S3, 2304 octets par image (3 sous-images de 768 octets),
  lu par GRIS.8xp.
  Chaque pixel de niveau v (0..3) est allume v fois sur 3.
  La repartition spatiale utilise (x + y + k) % 3 == 2.

--g4 : 1536 octets/image, deux plans S/C entrelaces (ancien format,
       non lu par les programmes actuels).
--nb : 768 octets/image, noir et blanc, lu par MONO.8xp.
--gris N : N niveaux par modulation temporelle sigma-delta,
          768 octets/image (N >= 2), lu par MONO.8xp.

Les octets sont ranges par colonne : 8 pixels verticaux par octet,
bit 7 pour le pixel du haut.

Exemples
--------
python3.15 simulation.py
python3.15 simulation.py --rayon 4 --vitesse 20 --angle 37 --duree 8
python3.15 simulation.py --format g4 --gif apercu.gif
python3.15 simulation.py --gris 4 --fps 90 --seed 123 --gif apercu.gif
python3.15 simulation.py --trace --avance 0.08 --gif trajectoire.gif
"""

from __future__ import annotations

import argparse
import math
from pathlib import Path
from typing import Final

import numpy as np


# ---------------------------------------------------------------------------
# Constantes de l'ecran
# ---------------------------------------------------------------------------

LARGEUR: Final[int] = 96
HAUTEUR: Final[int] = 64
OCTETS_IMAGE: Final[int] = LARGEUR * HAUTEUR // 8
SUR_ECHANTILLONNAGE: Final[int] = 4

YY, XX = np.mgrid[0:HAUTEUR, 0:LARGEUR]
DEC = (np.arange(SUR_ECHANTILLONNAGE, dtype=np.float64) + 0.5) / SUR_ECHANTILLONNAGE - 0.5


# ---------------------------------------------------------------------------
# Physique : mouvement rectiligne uniforme et rebonds speculaires
# ---------------------------------------------------------------------------

def replier(u: np.ndarray | float, borne_min: float, borne_max: float):
    """Replie une coordonnee libre dans [borne_min, borne_max].

    Le depliement transforme les rebonds successifs en mouvement rectiligne
    uniforme. La formule reste valide meme apres un tres grand nombre
    de rebonds et ne cumule pas d'erreur d'integration.
    """
    longueur = borne_max - borne_min
    if longueur <= 0:
        raise ValueError("Les bornes de rebond doivent definir un intervalle positif.")

    phase = np.mod(np.asarray(u) - borne_min, 2.0 * longueur)
    resultat = borne_min + longueur - np.abs(phase - longueur)
    return float(resultat) if np.ndim(resultat) == 0 else resultat


def positions(
    t: np.ndarray | float,
    x0: float,
    y0: float,
    vx: float,
    vy: float,
    rayon: float,
):
    """Position du centre a t, avec rebonds speculaires exacts."""
    xmin, xmax = rayon, LARGEUR - 1.0 - rayon
    ymin, ymax = rayon, HAUTEUR - 1.0 - rayon

    x = replier(x0 + vx * np.asarray(t), xmin, xmax)
    y = replier(y0 + vy * np.asarray(t), ymin, ymax)
    return x, y


def vitesse_cartesienne(vitesse: float, angle_deg: float) -> tuple[float, float]:
    """Convertit vitesse et angle (sens trigo, axe x vers la droite) en vx, vy."""
    angle = math.radians(angle_deg)
    return vitesse * math.cos(angle), vitesse * math.sin(angle)


def position_initiale(args: argparse.Namespace) -> tuple[float, float]:
    """Position initiale par defaut : centre de l'ecran."""
    x = LARGEUR / 2 if args.x0 is None else args.x0
    y = HAUTEUR / 2 if args.y0 is None else args.y0
    return x, y


# ---------------------------------------------------------------------------
# Encodage TI : image booleenne (64, 96) <-> 768 octets
# ---------------------------------------------------------------------------

def image_vers_octets(img: np.ndarray) -> bytes:
    """Encode une image (64, 96), rangee par colonnes, bit 7 en haut."""
    if img.shape != (HAUTEUR, LARGEUR):
        raise ValueError(f"Image attendue : {(HAUTEUR, LARGEUR)}, obtenu : {img.shape}")
    rangees = np.packbits(np.asarray(img, dtype=np.uint8), axis=1, bitorder="big")
    # (64, 12) -> (12, 64) : blocs horizontaux, lignes successives.
    return rangees.T.tobytes()


def octets_vers_image(octets: bytes | bytearray | memoryview) -> np.ndarray:
    """Decode 768 octets en image booleenne (64, 96)."""
    if len(octets) != OCTETS_IMAGE:
        raise ValueError(f"Une image doit contenir {OCTETS_IMAGE} octets.")
    colonnes = np.frombuffer(octets, dtype=np.uint8).reshape(LARGEUR // 8, HAUTEUR)
    bits = np.unpackbits(colonnes.T, axis=1, bitorder="big")
    return bits.astype(bool)


# ---------------------------------------------------------------------------
# Rendu : couverture sous-pixel du disque
# ---------------------------------------------------------------------------

def _zone_disque(cx: float, cy: float, rayon: float):
    """Indices de la boite englobante du disque, avec marge sous-pixel."""
    marge = rayon + 1.0
    x0 = max(0, int(math.floor(cx - marge)))
    x1 = min(LARGEUR, int(math.ceil(cx + marge)) + 1)
    y0 = max(0, int(math.floor(cy - marge)))
    y1 = min(HAUTEUR, int(math.ceil(cy + marge)) + 1)
    return slice(y0, y1), slice(x0, x1)


def couverture(
    cx: float,
    cy: float,
    rayon: float,
    *,
    direction: tuple[float, float] | None = None,
    origine: tuple[float, float] | None = None,
) -> np.ndarray:
    """Fraction sous-pixel couverte par un disque de rayon reel.

    Le calcul est limite a la boite englobante du disque. Le disque utilise
    son rayon geometrique rayon (sans ajouter artificiellement 0.5 pixel).

    Si direction et origine sont fournis, seuls les sous-pixels situes dans
    le demi-plan avant (produit scalaire positif) sont retenus. Cela sert au
    pre-allumage directionnel.
    """
    resultat = np.zeros((HAUTEUR, LARGEUR), dtype=np.float32)
    if rayon == 0:
        ix = int(np.clip(np.rint(cx), 0, LARGEUR - 1))
        iy = int(np.clip(np.rint(cy), 0, HAUTEUR - 1))
        if direction is None or origine is None:
            resultat[iy, ix] = 1.0
        else:
            dx, dy = direction
            ox, oy = origine
            if (ix - ox) * dx + (iy - oy) * dy > 0.0:
                resultat[iy, ix] = 1.0
        return resultat

    sy, sx = _zone_disque(cx, cy, rayon)

    px = XX[sy, sx].astype(np.float64)[..., None, None] + DEC[None, None, None, :]
    py = YY[sy, sx].astype(np.float64)[..., None, None] + DEC[None, None, :, None]

    dedans = (px - cx) ** 2 + (py - cy) ** 2 <= rayon * rayon

    if direction is not None and origine is not None:
        dx, dy = direction
        ox, oy = origine
        devant = (px - ox) * dx + (py - oy) * dy > 0.0
        dedans &= devant

    resultat[sy, sx] = dedans.mean(axis=(2, 3), dtype=np.float64)
    return resultat


def couverture_avec_avance(
    t: float,
    args: argparse.Namespace,
    x0: float,
    y0: float,
    vx: float,
    vy: float,
) -> np.ndarray:
    """Couverture actuelle + pre-allumage limite a la partie avant."""
    x, y = positions(t, x0, y0, vx, vy, args.rayon)
    courant = couverture(x, y, args.rayon)

    if args.avance <= 0 or args.vitesse == 0:
        return courant

    xa, ya = positions(t + args.avance, x0, y0, vx, vy, args.rayon)
    dx, dy = xa - x, ya - y
    norme = math.hypot(dx, dy)

    # Si l'avance correspond exactement a un retour au meme point, il n'y
    # a pas de direction future exploitable pour le pre-allumage.
    if norme < 1e-12:
        return courant

    future_avant = couverture(
        xa, ya, args.rayon,
        direction=(dx / norme, dy / norme),
        origine=(x, y),
    )
    return np.maximum(courant, future_avant)


def disque(cx: float, cy: float, rayon: int) -> np.ndarray:
    """Masque binaire d'un disque, pour les modes noir et blanc."""
    return couverture(cx, cy, float(rayon)) >= 0.5


# ---------------------------------------------------------------------------
# Formats gris TI
# ---------------------------------------------------------------------------

def image_vers_octets_g4(niveaux: np.ndarray) -> bytes:
    """Niveaux 0..3 -> 1536 octets, plans sombre/clair entrelaces."""
    niveaux = np.asarray(niveaux, dtype=np.uint8)
    sombre = image_vers_octets(niveaux >= 2)
    clair = image_vers_octets((niveaux & 1) != 0)
    sortie = bytearray(2 * OCTETS_IMAGE)
    sortie[0::2] = sombre
    sortie[1::2] = clair
    return bytes(sortie)


def octets_g4_vers_niveaux(octets: bytes) -> np.ndarray:
    """Inverse de image_vers_octets_g4."""
    if len(octets) != 2 * OCTETS_IMAGE:
        raise ValueError("Une image G4 doit contenir 1536 octets.")
    sombre = octets_vers_image(octets[0::2])
    clair = octets_vers_image(octets[1::2])
    return 2 * sombre.astype(np.uint8) + clair.astype(np.uint8)


def niveaux_vers_s3(niveaux: np.ndarray) -> bytes:
    """Niveaux 0..3 -> trois sous-images spatialement entrelacees."""
    niveaux = np.asarray(niveaux, dtype=np.uint8)
    if niveaux.shape != (HAUTEUR, LARGEUR):
        raise ValueError("Dimensions incorrectes pour le format S3.")
    sombre = niveaux >> 1
    clair = niveaux & 1
    sortie = bytearray(3 * OCTETS_IMAGE)
    for k in range(3):
        montre_clair = (XX + YY + k) % 3 == 2
        image = np.where(montre_clair, clair, sombre).astype(bool)
        debut = k * OCTETS_IMAGE
        sortie[debut:debut + OCTETS_IMAGE] = image_vers_octets(image)
    return bytes(sortie)


def s3_vers_niveaux(octets: bytes) -> np.ndarray:
    """Reconstruit les niveaux en sommant les trois sous-images."""
    if len(octets) != 3 * OCTETS_IMAGE:
        raise ValueError("Une image S3 doit contenir 2304 octets.")
    total = np.zeros((HAUTEUR, LARGEUR), dtype=np.uint8)
    for k in range(3):
        debut = k * OCTETS_IMAGE
        total += octets_vers_image(octets[debut:debut + OCTETS_IMAGE])
    return total


# ---------------------------------------------------------------------------
# Boucle de simulation
# ---------------------------------------------------------------------------

def parametres_mouvement(args: argparse.Namespace):
    x0, y0 = position_initiale(args)
    vx, vy = vitesse_cartesienne(args.vitesse, args.angle)
    return x0, y0, vx, vy


def simuler_nb(args: argparse.Namespace) -> bytes:
    """Noir et blanc, avec trace optionnelle."""
    nb_images = round(args.duree * args.fps)
    x0, y0, vx, vy = parametres_mouvement(args)
    flux = bytearray()
    trace = np.zeros((HAUTEUR, LARGEUR), dtype=bool)
    precedent = 0.0

    for k in range(nb_images):
        t = k / args.fps

        if args.trace:
            # Echantillonne la trajectoire a <= 0.5 pixel entre deux points.
            distance = args.vitesse * (t - precedent)
            n = max(1, math.ceil(distance * 2))
            ts = np.linspace(precedent, t, n + 1)
            xs, ys = positions(ts, x0, y0, vx, vy, args.rayon)
            ix = np.clip(np.rint(xs).astype(int), 0, LARGEUR - 1)
            iy = np.clip(np.rint(ys).astype(int), 0, HAUTEUR - 1)
            trace[iy, ix] = True

        x, y = positions(t, x0, y0, vx, vy, args.rayon)
        bille = disque(x, y, args.rayon)
        if args.avance > 0:
            # Le mode NB utilise le meme pre-allumage directionnel que les gris.
            couverture_totale = couverture_avec_avance(t, args, x0, y0, vx, vy)
            bille = couverture_totale >= 0.5

        image = trace | bille if args.trace else bille
        flux.extend(image_vers_octets(image))
        precedent = t

    return bytes(flux)


def simuler_g4(args: argparse.Namespace) -> bytes:
    """Quatre niveaux de gris, deux plans par image."""
    nb_images = round(args.duree * args.fps)
    x0, y0, vx, vy = parametres_mouvement(args)
    flux = bytearray()

    for k in range(nb_images):
        t = k / args.fps
        c = couverture_avec_avance(t, args, x0, y0, vx, vy)
        niveaux = np.rint(3.0 * c).astype(np.uint8)
        flux.extend(image_vers_octets_g4(niveaux))

    return bytes(flux)


def simuler_s3(args: argparse.Namespace) -> bytes:
    """Format par defaut : trois sous-images par image logique."""
    nb_images = round(args.duree * args.fps)
    x0, y0, vx, vy = parametres_mouvement(args)
    flux = bytearray()

    for k in range(nb_images):
        t = k / args.fps
        c = couverture_avec_avance(t, args, x0, y0, vx, vy)
        niveaux = np.rint(3.0 * c).astype(np.uint8)
        flux.extend(niveaux_vers_s3(niveaux))

    return bytes(flux)


def simuler_sigma_delta(args: argparse.Namespace) -> bytes:
    """N niveaux par modulation sigma-delta, un plan binaire par image."""
    nb_images = round(args.duree * args.fps)
    x0, y0, vx, vy = parametres_mouvement(args)
    rng = np.random.default_rng(args.seed)
    accumulateur = rng.random((HAUTEUR, LARGEUR), dtype=np.float32)
    flux = bytearray()
    denominateur = args.gris - 1

    for k in range(nb_images):
        t = k / args.fps
        c = couverture_avec_avance(t, args, x0, y0, vx, vy)
        intensite = np.rint(c * denominateur) / denominateur
        accumulateur += intensite.astype(np.float32)
        allume = accumulateur >= 1.0
        accumulateur -= allume.astype(np.float32)
        flux.extend(image_vers_octets(allume))

    return bytes(flux)


# ---------------------------------------------------------------------------
# Apercus GIF
# ---------------------------------------------------------------------------

def _gif_images(flux: bytes, format_image: str):
    """Produit les images en niveaux de gris sans charger tout le GIF d'un coup."""
    if format_image == "nb":
        taille = OCTETS_IMAGE
        for i in range(0, len(flux), taille):
            yield octets_vers_image(flux[i:i + taille]).astype(np.float32)
    elif format_image == "g4":
        taille = 2 * OCTETS_IMAGE
        for i in range(0, len(flux), taille):
            niveaux = octets_g4_vers_niveaux(flux[i:i + taille])
            yield niveaux.astype(np.float32) / 3.0
    elif format_image == "s3":
        taille = 3 * OCTETS_IMAGE
        for i in range(0, len(flux), taille):
            niveaux = s3_vers_niveaux(flux[i:i + taille])
            yield niveaux.astype(np.float32) / 3.0
    elif format_image == "sigma":
        taille = OCTETS_IMAGE
        for i in range(0, len(flux), taille):
            yield octets_vers_image(flux[i:i + taille]).astype(np.float32)
    else:
        raise ValueError(f"Format GIF inconnu : {format_image}")


def ecrire_gif(
    flux: bytes,
    chemin: str | Path,
    fps: float,
    format_image: str,
    echelle: int = 4,
    moyenne: int = 1,
) -> None:
    """Ecrit un GIF d'apercu ; moyenne simule grossierement la remanence LCD."""
    try:
        from PIL import Image
    except ImportError as exc:
        raise SystemExit("Pillow est necessaire pour --gif : python -m pip install Pillow") from exc

    if not flux:
        raise ValueError("Impossible de creer un GIF : la simulation ne contient aucune image.")

    images = []
    bloc: list[np.ndarray] = []
    for frame in _gif_images(flux, format_image):
        bloc.append(frame)
        if len(bloc) == moyenne:
            niveau = np.mean(bloc, axis=0)
            gris = np.clip(200.0 - 170.0 * niveau, 0, 255).astype(np.uint8)
            im = Image.fromarray(gris).resize(
                (LARGEUR * echelle, HAUTEUR * echelle),
                Image.Resampling.NEAREST,
            )
            images.append(im)
            bloc.clear()

    if bloc:
        niveau = np.mean(bloc, axis=0)
        gris = np.clip(200.0 - 170.0 * niveau, 0, 255).astype(np.uint8)
        images.append(
            Image.fromarray(gris).resize(
                (LARGEUR * echelle, HAUTEUR * echelle),
                Image.Resampling.NEAREST,
            )
        )

    images[0].save(
        chemin,
        save_all=True,
        append_images=images[1:],
        duration=max(1, round(1000 * moyenne / fps)),
        loop=0,
        optimize=False,
    )


# ---------------------------------------------------------------------------
# Validation et interface en ligne de commande
# ---------------------------------------------------------------------------

def construire_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        description="Billard idealiste sur un ecran TI-84 Plus (96 x 64).",
        formatter_class=argparse.ArgumentDefaultsHelpFormatter,
    )
    parser.add_argument("-o", "--sortie", type=Path, default=Path("billard.bin"))
    parser.add_argument("--fps", type=float, default=25.0, help="Images logiques par seconde.")
    parser.add_argument("--duree", type=float, default=5.0, help="Duree en secondes.")
    parser.add_argument("--rayon", type=int, default=2, help="Rayon de la bille en pixels (0 = point).")
    parser.add_argument("--vitesse", type=float, default=60.0, help="Vitesse constante en pixels/seconde.")
    parser.add_argument("--angle", type=float, default=37.0, help="Angle en degres, axe x vers la droite.")
    parser.add_argument("--x0", type=float, help="Abscisse initiale du centre.")
    parser.add_argument("--y0", type=float, help="Ordonnee initiale du centre.")
    parser.add_argument("--trace", action="store_true", help="Afficher la trajectoire deja parcourue.")
    parser.add_argument("--avance", type=float, default=0.0, help="Pre-allumage directionnel en secondes.")
    parser.add_argument("--seed", type=int, default=0, help="Graine du bruit initial sigma-delta.")

    formats = parser.add_mutually_exclusive_group()
    formats.add_argument("--nb", action="store_true", help="Format noir et blanc, 768 octets/image.")
    formats.add_argument("--g4", action="store_true", help="Format quatre gris, 1536 octets/image.")
    formats.add_argument("--gris", type=int, metavar="N",
                         help="N niveaux par sigma-delta (N >= 2), 768 octets/image.")

    parser.add_argument("--gif", type=Path, help="Ecrire un apercu GIF (necessite Pillow).")
    parser.add_argument("--echelle", type=int, default=4, help="Facteur d'agrandissement du GIF.")
    parser.add_argument("--moyenne-gif", type=int, default=1,
                        help="Nombre d'images regroupees pour simuler la remanence LCD.")
    return parser


def valider(args: argparse.Namespace, parser: argparse.ArgumentParser) -> None:
    def erreur(message: str) -> None:
        parser.error(message)

    if not math.isfinite(args.fps) or args.fps <= 0:
        erreur("--fps doit etre un nombre fini strictement positif.")
    if not math.isfinite(args.duree) or args.duree <= 0:
        erreur("--duree doit etre un nombre fini strictement positif.")
    if not math.isfinite(args.vitesse) or args.vitesse < 0:
        erreur("--vitesse doit etre finie et positive ou nulle.")
    if not math.isfinite(args.angle):
        erreur("--angle doit etre fini.")
    if args.rayon < 0 or args.rayon > min((LARGEUR - 1) // 2, (HAUTEUR - 1) // 2):
        erreur(f"--rayon doit etre compris entre 0 et {(HAUTEUR - 1) // 2}.")
    if not math.isfinite(args.avance) or args.avance < 0:
        erreur("--avance doit etre finie et positive ou nulle.")
    if args.gris is not None and args.gris < 2:
        erreur("--gris doit etre superieur ou egal a 2.")
    if args.echelle < 1:
        erreur("--echelle doit etre superieure ou egale a 1.")
    if args.moyenne_gif < 1:
        erreur("--moyenne-gif doit etre superieur ou egal a 1.")

    xmin, xmax = args.rayon, LARGEUR - 1 - args.rayon
    ymin, ymax = args.rayon, HAUTEUR - 1 - args.rayon
    x0, y0 = position_initiale(args)
    if not (xmin <= x0 <= xmax):
        erreur(f"x0 doit etre dans [{xmin}, {xmax}] pour ce rayon.")
    if not (ymin <= y0 <= ymax):
        erreur(f"y0 doit etre dans [{ymin}, {ymax}] pour ce rayon.")

    nb_images = round(args.duree * args.fps)
    if nb_images < 1:
        erreur("La duree et la cadence produisent moins d'une image.")
    if nb_images > 10_000_000:
        erreur("Nombre d'images excessif (plus de 10 millions).")


def main() -> None:
    parser = construire_parser()
    args = parser.parse_args()
    valider(args, parser)

    if args.nb:
        format_image = "nb"
        flux = simuler_nb(args)
        taille_image = OCTETS_IMAGE
    elif args.g4:
        format_image = "g4"
        flux = simuler_g4(args)
        taille_image = 2 * OCTETS_IMAGE
    elif args.gris is not None:
        format_image = "sigma"
        flux = simuler_sigma_delta(args)
        taille_image = OCTETS_IMAGE
    else:
        format_image = "s3"
        flux = simuler_s3(args)
        taille_image = 3 * OCTETS_IMAGE

    args.sortie.parent.mkdir(parents=True, exist_ok=True)
    args.sortie.write_bytes(flux)

    nb_images = len(flux) // taille_image
    duree_reelle = nb_images / args.fps
    noms = {
        "s3": "S3 / GRIS",
        "g4": "G4 (ancien format)",
        "nb": "noir et blanc / MONO",
        "sigma": f"sigma-delta ({args.gris} niveaux) / MONO",
    }
    print(
        f"{args.sortie} : {nb_images} images de {taille_image} octets, "
        f"{len(flux)} octets ({duree_reelle:.2f} s a {args.fps:g} i/s) "
        f"- {noms[format_image]}"
    )

    if args.gif:
        moyenne = args.moyenne_gif
        if format_image == "sigma" and moyenne == 1:
            moyenne = max(1, round(args.fps / 30))
        ecrire_gif(
            flux,
            args.gif,
            args.fps,
            format_image,
            echelle=args.echelle,
            moyenne=moyenne,
        )
        print(f"Apercu GIF : {args.gif}")


if __name__ == "__main__":
    main()
