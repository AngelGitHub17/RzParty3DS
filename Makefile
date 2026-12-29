.SUFFIXES:
VERSION := $(shell cat version.txt)
-include $(DEVKITARM)/3ds_rules
PORTLIBS := $(DEVKITPRO)/portlibs/3ds
TITRE := RzParty 3DS
SOUS := Version $(VERSION) - Le jeu de fête entre copains
AUTEUR := DidiKaria - NounoursCorp
B := build$(SUF)
ARCH := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
CF := -std=gnu11 -O2 -Wall -mword-relocations -ffunction-sections -fdata-sections $(ARCH) -D__3DS__ -I$(CTRULIB)/include -I$(PORTLIBS)/include -DVERSION='"$(VERSION)"' $(DEF)
SRC := $(wildcard source/*.c)
OBJ := $(SRC:source/%.c=$(B)/%.o)
ROM := romfs/scene.shbin romfs/texte.bcfnt romfs/titre.bcfnt
MOTEUR := $(addprefix source/,moteur.c jeux2.c modes.c modes2.c plateau.c voyage.c ile.c kermesse.c soiree.c questions.c donnees.c)
.PHONY: all donnees test
all: $(B)/jeu.3dsx
donnees: ; python3 outils/sons.py
test:
	gcc -std=gnu11 -O2 -Wall -Wno-misleading-indentation -Wno-format-truncation tests/test.c $(MOTEUR) -lm -o /tmp/rzparty-test && /tmp/rzparty-test
	gcc -std=gnu11 -O2 -Wall -Wno-misleading-indentation tests/succes.c source/succes.c $(MOTEUR) -lm -o /tmp/rzparty-succes && /tmp/rzparty-succes $(SITE_SUCCES)
	gcc -std=gnu11 -O2 -Wall -Wno-misleading-indentation -Wno-format-truncation tests/modes.c $(MOTEUR) -lm -o /tmp/rzparty-modes && /tmp/rzparty-modes
	gcc -std=gnu11 -O2 -Wall -Wno-misleading-indentation -Wno-format-truncation tests/partage.c source/partage.c $(MOTEUR) -lm -o /tmp/rzparty-partage && /tmp/rzparty-partage 12 && /tmp/rzparty-partage 35
$(B): ; mkdir -p $@
romfs/scene.shbin: source/scene.v.pica ; picasso -o $@ $<
romfs/texte.bcfnt: gfx/fredoka.ttf ; mkbcfnt -s 17 -o $@ $<
romfs/titre.bcfnt: gfx/fredoka-gras.ttf ; mkbcfnt -s 32 -o $@ $<
$(B)/%.o: source/%.c $(wildcard source/*.h) version.txt | $(B) ; arm-none-eabi-gcc $(CF) -c $< -o $@
$(B)/jeu.elf: $(OBJ) ; arm-none-eabi-gcc -specs=3dsx.specs $(ARCH) -Wl,--gc-sections $^ -L$(CTRULIB)/lib -L$(PORTLIBS)/lib -lmbedtls -lmbedx509 -lmbedcrypto -lcitro2d -lcitro3d -lctru -lm -o $@
$(B)/jeu.smdh: gfx/icone.png version.txt | $(B) ; smdhtool --create "$(TITRE)" "$(SOUS)" "$(AUTEUR)" $< $@
$(B)/jeu.3dsx: $(B)/jeu.elf $(B)/jeu.smdh $(ROM) $(wildcard romfs/*) ; 3dsxtool $(B)/jeu.elf $@ --smdh=$(B)/jeu.smdh --romfs=romfs
