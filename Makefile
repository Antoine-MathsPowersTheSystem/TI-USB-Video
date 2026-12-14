# ============================================================
# TI-USB-Video - lecteurs video USB pour TI-84 Plus
#   make            build/MONO.8xp (noir et blanc) et build/GRIS.8xp (4 gris)
#   make rapide     MONOR, GRISR : sans test d'occupation du LCD ; le delai
#                   (port 2A) est MESURE au demarrage (calib.inc) puis
#                   reglable en direct. CALIB : la mesure seule.
#   make diag       MONOX, GRISX : attentes limitees + rapport a la sortie
#   make video      pc/billard.bin (gris) et pc/billard_nb.bin (noir et blanc)
#   make test       verification du format (sans TI)
#   make tailles    taille de chaque programme
# Pas de -opt-speed : il change les jr en jp, plus lents quand le saut
# n'est pas pris (le cas normal des boucles d'attente).
# ============================================================
ZASM     ?= z88dk-z80asm
ZAPPMAKE ?= z88dk-appmake
OPTS     := -b -m4=ti83plus -mti83plus -Iinc -Isrc
COMMUN   := $(wildcard src/commun/*.inc) inc/ti83plus_z88dk.inc

all: build/MONO.8xp build/GRIS.8xp
rapide: build/MONOR.8xp build/GRISR.8xp build/CALIB.8xp
diag: build/MONOX.8xp build/GRISX.8xp

# $(1) = nom du programme sur la TI, $(2) = source, $(3) = options
define PROGRAMME
build/$(1).8xp: src/$(2).asm $(COMMUN)
	@mkdir -p build/$(1)
	$(ZASM) $(OPTS) -m $(3) -Obuild/$(1) src/$(2).asm
	$(ZAPPMAKE) +ti8x -b build/$(1)/src/$(2).bin -o build/$(1).8xp
endef

$(eval $(call PROGRAMME,MONO,MONO,))
$(eval $(call PROGRAMME,GRIS,GRIS,))
$(eval $(call PROGRAMME,MONOR,MONO,-DSANS_ATTENTE_LCD -DAVEC_CALIB))
$(eval $(call PROGRAMME,GRISR,GRIS,-DSANS_ATTENTE_LCD -DAVEC_CALIB))
$(eval $(call PROGRAMME,CALIB,CALIB,-DAVEC_CALIB))
$(eval $(call PROGRAMME,MONOX,MONO,-DDIAG))
$(eval $(call PROGRAMME,GRISX,GRIS,-DDIAG))

video:
	cd pc && python3 simulation.py -o billard.bin --gif apercu.gif
	cd pc && python3 simulation.py --nb -o billard_nb.bin

test:
	cd pc && python3 test_format.py

tailles: all rapide diag
	@ls -l build/*.8xp | awk '{printf "%-20s %6d octets\n", $$9, $$5}'

clean:
	rm -rf build

.PHONY: all rapide diag video test tailles clean
