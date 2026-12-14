#!/usr/bin/env python3
"""Banc d'essai USB : PyUSB contre python-libusb1 (usb1).

A utiliser avec un programme TI qui recoit sans afficher (BILLNN.8xp de
l'historique du projet, non inclus dans ce depot) : la TI ne fait presque
rien, ce qu'on mesure est donc le cote PC + le lien USB. Ce banc a conduit
au choix de PyUSB synchrone, une ecriture par image (voir README).
Avec MONO a la place, on mesure aussi l'affichage.

Modes mesures (le meme flux d'images de 768 octets pour tous) :
  pyusb        PyUSB, une ecriture synchrone par image
  usb1         libusb1, une ecriture synchrone par image (bulkWrite)
  usb1-async2  libusb1, transferts asynchrones, 2 images en vol
  usb1-async4  libusb1, transferts asynchrones, 4 images en vol
  pyusb-bloc   PyUSB, TOUT le flux en une seule ecriture (plafond du lien)
  usb1-bloc    libusb1, idem

Pour chaque mode : images/s, debit, et la distribution des intervalles
entre deux fins d'image (mediane, 95e centile, max), sauf pour les modes
"bloc" (un seul chronometre).

    Asm(prgmBILLNN) sur la TI, puis :
    python3 bench_usb.py                     # tous les modes, 600 images
    python3 bench_usb.py -n 1500 --modes usb1 usb1-async4
"""

import argparse
import statistics
import sys
import time

import usb.core  # type: ignore[import-untyped]
import usb.util  # type: ignore[import-untyped]
import usb1  # type: ignore[import-untyped]

VID, PID = 0x0451, 0xE003
EP_OUT = 0x02
OCTETS_IMAGE = 768
TIMEOUT_MS = 2000
ECHAUFFEMENT = 10  # premieres images ignorees dans les statistiques


# ------------------------------------------------------------
# Donnees
# ------------------------------------------------------------
def charger_images(chemin, n):
    """n images de 768 octets, prises en boucle dans le fichier."""
    with open(chemin, "rb") as f:
        d = f.read()
    if not d or len(d) % OCTETS_IMAGE:
        sys.exit(f"{chemin} : taille {len(d)}, pas un multiple de {OCTETS_IMAGE}.")
    base = [d[i : i + OCTETS_IMAGE] for i in range(0, len(d), OCTETS_IMAGE)]
    return [base[k % len(base)] for k in range(n)]


# ------------------------------------------------------------
# PyUSB
# ------------------------------------------------------------
def ouvrir_pyusb():
    dev = usb.core.find(idVendor=VID, idProduct=PID)
    if dev is None:
        sys.exit("Calculatrice introuvable (0451:e003).")
    # Ne PAS reconfigurer une calculatrice deja configuree : SET_CONFIGURATION
    # est une requete de controle (endpoint 0) a laquelle repond l'OS de la TI
    # sous interruption. Nos programmes tournent sans interruptions : la requete echoue
    # au bout de 5 s et Linux refuse ensuite toutes les ecritures (Errno 5).
    # Le noyau configure deja la TI a l'enumeration (bConfigurationValue = 1).
    try:
        deja_configuree = dev.get_active_configuration() is not None
    except usb.core.USBError:
        deja_configuree = False
    if not deja_configuree:
        dev.set_configuration()
    intf = dev.get_active_configuration()[(0, 0)]
    ep = usb.util.find_descriptor(intf, custom_match=lambda e: e.bEndpointAddress == EP_OUT)
    return dev, ep


def mode_pyusb(images):
    dev, ep = ouvrir_pyusb()
    try:
        fins = []
        for im in images:
            ep.write(im, timeout=TIMEOUT_MS)
            fins.append(time.perf_counter())
        return fins
    finally:
        usb.util.dispose_resources(dev)


def mode_pyusb_bloc(images):
    dev, ep = ouvrir_pyusb()
    try:
        flux = b"".join(images)
        t0 = time.perf_counter()
        ep.write(flux, timeout=TIMEOUT_MS + 20 * len(images))
        return [t0, time.perf_counter()]
    finally:
        usb.util.dispose_resources(dev)


# ------------------------------------------------------------
# python-libusb1
# ------------------------------------------------------------
class Usb1:
    """Ouvre la TI avec libusb1 et reclame l'interface 0 (fermeture auto)."""

    def __enter__(self):
        self.ctx = usb1.USBContext()
        self.h = self.ctx.openByVendorIDAndProductID(VID, PID)
        if self.h is None:
            self.ctx.close()
            sys.exit("Calculatrice introuvable (0451:e003).")
        self.h.claimInterface(0)
        return self

    def __exit__(self, *exc):
        try:
            self.h.releaseInterface(0)
        finally:
            self.h.close()
            self.ctx.close()


def mode_usb1(images):
    with Usb1() as u:
        fins = []
        for im in images:
            u.h.bulkWrite(EP_OUT, im, timeout=TIMEOUT_MS)
            fins.append(time.perf_counter())
        return fins


def mode_usb1_bloc(images):
    with Usb1() as u:
        flux = b"".join(images)
        t0 = time.perf_counter()
        u.h.bulkWrite(EP_OUT, flux, timeout=TIMEOUT_MS + 20 * len(images))
        return [t0, time.perf_counter()]


def mode_usb1_async(images, en_vol):
    """`en_vol` transferts soumis d'avance ; chaque fin relance l'image suivante.

    L'ordre est garanti : libusb execute les transferts d'un meme endpoint
    dans l'ordre de soumission.
    """
    with Usb1() as u:
        suivantes = iter(images)
        fins, erreurs = [], []
        actifs = [0]

        def rappel(tr):
            if tr.getStatus() != usb1.TRANSFER_COMPLETED:
                erreurs.append(tr.getStatus())
                actifs[0] -= 1
                return
            fins.append(time.perf_counter())
            im = next(suivantes, None)
            if im is None or erreurs:
                actifs[0] -= 1
                return
            tr.setBulk(EP_OUT, im, callback=rappel, timeout=TIMEOUT_MS)
            tr.submit()

        transferts = []
        for _ in range(en_vol):
            im = next(suivantes, None)
            if im is None:
                break
            tr = u.h.getTransfer()
            tr.setBulk(EP_OUT, im, callback=rappel, timeout=TIMEOUT_MS)
            transferts.append(tr)
        for tr in transferts:
            tr.submit()
            actifs[0] += 1
        while actifs[0] > 0:
            u.ctx.handleEvents()
        if erreurs:
            print(f"  erreurs de transfert : {erreurs[:5]}")
        return fins


# ------------------------------------------------------------
# Statistiques
# ------------------------------------------------------------
def resumer(nom, fins, n_images, debut):
    if len(fins) == 2 and n_images > 2:  # mode "bloc"
        duree = fins[1] - fins[0]
        return dict(nom=nom, ips=n_images / duree, ko=n_images * OCTETS_IMAGE / duree / 1000,
                    med=None, p95=None, mx=None)
    fins = [debut] + fins
    inter = [(b - a) * 1000 for a, b in zip(fins, fins[1:])][ECHAUFFEMENT:]
    duree = fins[-1] - fins[ECHAUFFEMENT]
    n = len(inter)
    inter_tri = sorted(inter)
    return dict(nom=nom, ips=n / duree, ko=n * OCTETS_IMAGE / duree / 1000,
                med=statistics.median(inter), p95=inter_tri[int(0.95 * (n - 1))],
                mx=inter_tri[-1])


MODES = {
    "pyusb": mode_pyusb,
    "usb1": mode_usb1,
    "usb1-async2": lambda im: mode_usb1_async(im, 2),
    "usb1-async4": lambda im: mode_usb1_async(im, 4),
    "pyusb-bloc": mode_pyusb_bloc,
    "usb1-bloc": mode_usb1_bloc,
}


def main():
    p = argparse.ArgumentParser(description="PyUSB contre python-libusb1 (avec BILLNN)")
    p.add_argument("fichier", nargs="?", default="billard.bin")
    p.add_argument("-n", type=int, default=600, help="images par mode")
    p.add_argument("--modes", nargs="+", default=list(MODES), choices=list(MODES))
    args = p.parse_args()

    images = charger_images(args.fichier, args.n)
    print(f"{args.n} images de {OCTETS_IMAGE} octets par mode "
          f"(les {ECHAUFFEMENT} premieres ignorees) - BILLNN doit tourner sur la TI\n")
    resultats = []
    for nom in args.modes:
        time.sleep(0.5)  # laisse la TI vider son FIFO entre deux modes
        debut = time.perf_counter()
        try:
            fins = MODES[nom](images)
        except (usb.core.USBError, usb1.USBError) as e:
            print(f"{nom:12s} ERREUR : {e}")
            continue
        r = resumer(nom, fins, args.n, debut)
        resultats.append(r)
        print(f"{nom:12s} termine")

    print(f"\n{'mode':12s} {'i/s':>7s} {'Ko/s':>7s} {'med ms':>7s} {'p95 ms':>7s} {'max ms':>7s}")
    for r in resultats:
        f = lambda v: f"{v:7.2f}" if v is not None else "      -"
        print(f"{r['nom']:12s} {r['ips']:7.1f} {r['ko']:7.1f} {f(r['med'])} {f(r['p95'])} {f(r['mx'])}")


if __name__ == "__main__":
    main()
