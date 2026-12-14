#!/usr/bin/env python3
"""Verifie, sans calculatrice, que le format produit par simulation.py et
l'algorithme d'affichage de l'ancien BILL11.asm (format g4, historique du
projet) donnent bien les bons gris, et que le format S3 lu par GRIS.8xp
(3 sous-images calculees par le PC) produit exactement le meme affichage.

On rejoue EXACTEMENT ce que fait l'ASM (memes masques, meme rotation des
registres D/E/C, meme increment de s0 par colonne) pour les 3 sous-images,
on reconstruit ce que le LCD affiche, puis on verifie que chaque pixel est
allume 2*S + C fois sur 3, et que des pixels voisins n'ont pas la meme phase.

    python3 test_format.py
"""

import numpy as np

import simulation as S

TAB_MASQUES = [0xDB, 0xB6, 0x6D, 0xDB, 0xB6, 0x6D]  # = tabMasques de l'ancien BILL11.asm


def masque_attendu(s):
    """M[s] : bit (7 - i) a 1 si (s + i) mod 3 != 2."""
    return sum(1 << (7 - i) for i in range(8) if (s + i) % 3 != 2)


def sous_image_asm(tampon, phase):
    """Rejoue Afficher : renvoie l'image (64, 96) envoyee au LCD."""
    lcd = np.zeros((64, 12), dtype=np.uint8)
    hl, s0 = 0, phase
    for col in range(12):
        d, e, c = TAB_MASQUES[s0], TAB_MASQUES[s0 + 1], TAB_MASQUES[s0 + 2]
        for rang in range(64):
            a = tampon[hl]          # S
            a ^= tampon[hl + 1]     # S xor C
            a &= d
            a ^= tampon[hl + 1]     # -> S ou C
            hl += 2
            lcd[rang, col] = a      # le LCD descend d'une rangee
            d, e, c = e, c, d       # rotation des masques
        s0 = (s0 + 2) % 3
    return np.unpackbits(lcd, axis=1).astype(int)


def main():
    assert [masque_attendu(s) for s in range(3)] == TAB_MASQUES[:3], "table de masques"

    rng = np.random.default_rng(1)
    niveaux = rng.integers(0, 4, size=(64, 96)).astype(np.uint8)
    tampon = S.image_vers_octets_g4(niveaux)
    assert len(tampon) == 1536
    assert (S.octets_g4_vers_niveaux(tampon) == niveaux).all(), "aller-retour du format"

    images = [sous_image_asm(tampon, k) for k in range(3)]
    somme = sum(images)
    assert (somme == niveaux).all(), "chaque pixel doit etre allume v fois sur 3"

    # Phase du pixel = sous-image ou il montre C : doit dependre de (x + y) mod 3
    yy, xx = np.mgrid[0:64, 0:96]
    for k in range(3):
        montre_c = (xx + yy + k) % 3 == 2
        attendu = np.where(montre_c, niveaux & 1, niveaux >> 1)
        assert (images[k] == attendu).all(), f"sous-image {k}"

    # Gris moyen uniforme : a chaque sous-image, 1/3 des pixels v=1 allumes
    gris_clair = np.full((64, 96), 1, dtype=np.uint8)
    t = S.image_vers_octets_g4(gris_clair)
    for k in range(3):
        frac = sous_image_asm(t, k).mean()
        assert abs(frac - 1 / 3) < 0.01, f"repartition gris clair sous-image {k}: {frac}"

    # S3 (GRIS) : les 3 sous-images calculees par le PC == ce que calculait BILL11
    s3 = S.niveaux_vers_s3(niveaux)
    assert len(s3) == 2304
    for k in range(3):
        assert (S.octets_vers_image(s3[k * 768:(k + 1) * 768]).astype(int)
                == sous_image_asm(tampon, k)).all(), f"s3 sous-image {k}"
    assert (S.s3_vers_niveaux(s3) == niveaux).all(), "s3 aller-retour"

    print("OK : format, masques, rotation, 4 niveaux et format s3 (GRIS) verifies "
          "(chaque pixel allume 2S + C fois sur 3, phases reparties en diagonale).")


if __name__ == "__main__":
    main()
