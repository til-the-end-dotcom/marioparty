### Build Options ###

BASEROM      := baserom.us.z64
TARGET       := marioparty
COMPARE      ?= 1
NON_MATCHING ?= 0
CHECK        ?= 1
VERBOSE      ?= 0

# Patches
# PATCHES_ASFLAGS := --defsym MP_SAVETYPE_PATCH=1

# Fail early if baserom does not exist
ifeq ($(wildcard $(BASEROM)),)
$(error Baserom `$(BASEROM)' not found.)
endif

# NON_MATCHING=1 implies COMPARE=0
ifeq ($(NON_MATCHING),1)
override COMPARE=0
endif

ifeq ($(VERBOSE),0)
V := @
endif

ifeq ($(OS),Windows_NT)
  DETECTED_OS=windows
else
  UNAME_S := $(shell uname -s)
  ifeq ($(UNAME_S),Linux)
    DETECTED_OS=linux
  endif
  ifeq ($(UNAME_S),Darwin)
    DETECTED_OS=macos
    MAKE=gmake
    CPPFLAGS += -xc++
  endif
endif


### Output ###

BUILD_DIR := build
ROM       := $(BUILD_DIR)/$(TARGET).z64
ELF       := $(BUILD_DIR)/$(TARGET).elf
LD_SCRIPT := $(TARGET).ld
LD_MAP    := $(BUILD_DIR)/$(TARGET).map


### Tools ###

PYTHON     := venv/bin/python3  # Ensure we're using the Python from the virtual environment
N64CKSUM   := $(PYTHON) tools/n64cksum.py
SPLAT_YAML := marioparty.yaml
SPLAT      := $(PYTHON) -m splat split $(SPLAT_YAML)  # Use splat from the virtual environment
EMULATOR   := mupen64plus
DIFF       := diff

CROSS    := mips-linux-gnu-
AS       := $(CROSS)as
LD       := $(CROSS)ld
OBJCOPY  := $(CROSS)objcopy
STRIP    := $(CROSS)strip

CC       := tools/gcc_2.7.2/$(DETECTED_OS)/gcc
CC_HOST  := gcc
CPP      := cpp -P

PRINT := printf '
 ENDCOLOR := \033[0m
 WHITE     := \033[0m
 ENDWHITE  := $(ENDCOLOR)
 GREEN     := \033[0;32m
 ENDGREEN  := $(ENDCOLOR)
 BLUE      := \033[0;34m
 ENDBLUE   := $(ENDCOLOR)
 YELLOW    := \033[0;33m
 ENDYELLOW := $(ENDCOLOR)
 PURPLE    := \033[0;35m
 ENDPURPLE := $(ENDCOLOR)
ENDLINE := \n'

### Compiler Options ###

ASFLAGS        := -G 0 -I include -mips3 -mabi=32
VR4300MULFlag := -Wa,--vr4300mul-off
CFLAGS         := -G0 -mips3 -mgp32 -mfp32 $(VR4300MULFlag) -D_LANGUAGE_C
CPPFLAGS     := -I include -I $(BUILD_DIR)/include -I src -DF3DEX_GBI_2 -D_LANGUAGE_C
LDFLAGS        := -T undefined_syms.txt -T undefined_funcs_auto.txt -T undefined_syms_auto.txt -T $(LD_SCRIPT) -Map $(LD_MAP) --no-check-sections
CHECK_WARNINGS := -Wall -Wextra -Wunused-but-set-variable -Wno-format-security -Wno-unused-parameter -Wno-sign-compare -Wno-unused-variable -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast -m32
CFLAGS_CHECK   := -fsyntax-only -fsigned-char -nostdinc -fno-builtin -D CC_CHECK -D _LANGUAGE_C -std=gnu90 $(CHECK_WARNINGS)

ifneq ($(CHECK),1)
CFLAGS_CHECK += -w
endif

OPTFLAGS := -O1

### Sources ###

# Object files
OBJECTS := $(shell grep -E 'build.+\.o' marioparty.ld -o)
DEPENDS := $(OBJECTS:=.d) 

### Targets ###

#leave the mul fix on
build/src/overlays/ovl_23_CraneGame/%.o: CFLAGS = -G0 -mips3 -mgp32 -mfp32 -D_LANGUAGE_C

#build/src/libultra/os/%.o: CFLAGS := -O2 $(CFLAGSCOMMON)
#build/src/libultra/libc/%.o: CFLAGS := -O2 $(CFLAGSCOMMON)
#build/src/lib/%.o: CFLAGS := -O2 $(CFLAGSCOMMON)

all: $(ROM)

-include $(DEPENDS)

clean:
	$(V)rm -rf build

distclean: clean
	$(V)rm -rf asm
	$(V)rm -rf assets
	$(V)rm -f *auto.txt
	$(V)rm -f marioparty.ld
	$(V)rm -f include/ld_addrs.h

setup: distclean split

split:
	$(V)$(SPLAT)
	$(V)$(PYTHON) tools/extract_textures.py

test: $(ROM)
	$(V)$(EMULATOR) $<

# Flags for individual files. TODO: move these to a common directory and make this a directory thing instead
build/src/lib/%.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/lib/%.c.o: CFLAGS = -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C -DF3DEX_GBI
build/src/lib/%.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2

# Special flags since these functions have a mono sound patch.
build/src/lib/2.0I/audio/synsetpan.c.o: OPTFLAGS = -O0
build/src/lib/2.0I/audio/synstartvoiceparam.c.o: OPTFLAGS = -O0

# mul nops included in the following *.c (Maybe only one func uses --vr4300mul-off)
build/src/3AC60.c.o: CFLAGS = -G0 -mips3 -mgp32 -mfp32 -D_LANGUAGE_C
build/src/48D90.c.o: CFLAGS = -G0 -mips3 -mgp32 -mfp32 -D_LANGUAGE_C
build/src/B980.c.o:  CFLAGS = -G0 -mips3 -mgp32 -mfp32 -D_LANGUAGE_C

# -O3 static inlines
build/src/7CD60.c.o: OPTFLAGS = -O3

build/src/ABCD0.c.o: OPTFLAGS = -O0
build/src/ACA90.c.o: OPTFLAGS = -O0
build/src/ACCB0.c.o: OPTFLAGS = -O0
build/src/ACF80.c.o: OPTFLAGS = -O0
build/src/AD380.c.o: OPTFLAGS = -O0
build/src/AD740.c.o: OPTFLAGS = -O0
build/src/ADA70.c.o: OPTFLAGS = -O0
build/src/ADBD0.c.o: OPTFLAGS = -O0
build/src/ADF70.c.o: OPTFLAGS = -O0
build/src/AE150.c.o: OPTFLAGS = -O0
build/src/AE630.c.o: OPTFLAGS = -O0
build/src/AE820.c.o: OPTFLAGS = -O0
build/src/AED10.c.o: OPTFLAGS = -O0
build/src/AEF30.c.o: OPTFLAGS = -O0
build/src/AF450.c.o: OPTFLAGS = -O0
build/src/AF6C0.c.o: OPTFLAGS = -O0
build/src/AF960.c.o: OPTFLAGS = -O0
build/src/AFBD0.c.o: OPTFLAGS = -O0
build/src/AFE60.c.o: OPTFLAGS = -O0
build/src/AFF70.c.o: OPTFLAGS = -O0
build/src/B07B0.c.o: OPTFLAGS = -O0
build/src/B0BA0.c.o: OPTFLAGS = -O0
build/src/B0FC0.c.o: OPTFLAGS = -O0
build/src/B1930.c.o: OPTFLAGS = -O0
build/src/B1B60.c.o: OPTFLAGS = -O0
build/src/B1DC0.c.o: OPTFLAGS = -O0
build/src/B1FD0.c.o: OPTFLAGS = -O0
build/src/B22E0.c.o: OPTFLAGS = -O0
build/src/B2310.c.o: OPTFLAGS = -O0
build/src/89EA0.c.o: OPTFLAGS = -O0
build/src/A2080.c.o: OPTFLAGS = -O0
build/src/A21C0.c.o: OPTFLAGS = -O0
build/src/A3370.c.o: OPTFLAGS = -O0
build/src/A27D0.c.o: OPTFLAGS = -O0
build/src/AD5D0.c.o: OPTFLAGS = -O0
build/src/AD940.c.o: OPTFLAGS = -O0
build/src/A1D90.c.o: OPTFLAGS = -O0
build/src/A1E00.c.o: OPTFLAGS = -O0
build/src/95F40.c.o: OPTFLAGS = -O2
# these files set up a frame pointer in every function: not optimised
O0_OBJECTS := $(patsubst %,build/src/%.c.o,9CCA0 9CD00 9CD60 9CE40 9D2E0 9D370 9D920 9D9B0 9E440 9E520 9E6D0 9E750 9E910 9E990 9EBF0 9EC60 \
    9EF60 9F3E0 9F4F0 9F750 9FED0 A0130 A05B0 A0940 A0E70 A0FB0 A1330 A1490 A1500 A1570 A15D0 A1620 \
    A19A0 A1A80 A1B00 A1C10 A1E50 A2260 A23A0 A24F0 A29F0 A2A40 A2A90 A2AF0 A2E80 A2EE0 A30C0 A3110 \
    A3320 A3600 A3650 A3B10 A3FB0 A42C0 A4770 A4B40 A4CD0 A50B0 A5250 A5370 A5620 A57B0 A58C0 A5A20 \
    A5B30 A5CA0 A5EC0 A62D0 A6930 A6BD0 A7090 A7380 A7C30 A8190 A8450 A8D50 A9C10 AA510 AA7F0 AB3D0 \
    ABFB0 ACA30 ACC50 ACF10 AD210)
$(O0_OBJECTS): OPTFLAGS = -O0

# These files of the main code need the multiply fix of the assembler, no .size directives and no blank lines behind calls.
MAIN_MUL_OBJECTS := \
    $(BUILD_DIR)/src/B980.c.o \
    $(BUILD_DIR)/src/156F0.c.o \
    $(BUILD_DIR)/src/1130.c.o \
    $(BUILD_DIR)/src/1A2A0.c.o \
    $(BUILD_DIR)/src/1B800.c.o \
    $(BUILD_DIR)/src/23C40.c.o \
    $(BUILD_DIR)/src/24740.c.o \
    $(BUILD_DIR)/src/29C90.c.o \
    $(BUILD_DIR)/src/2C0C0.c.o \
    $(BUILD_DIR)/src/34D80.c.o \
    $(BUILD_DIR)/src/3DEB0.c.o \
    $(BUILD_DIR)/src/59E80.c.o \
    $(BUILD_DIR)/src/69010.c.o \
    $(BUILD_DIR)/src/6C470.c.o \
    $(BUILD_DIR)/src/6D4E0.c.o \
    $(BUILD_DIR)/src/72D90.c.o \
    $(BUILD_DIR)/src/99E0.c.o \
    $(BUILD_DIR)/src/engine/math.c.o
$(MAIN_MUL_OBJECTS): CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_LANGUAGE_C
$(MAIN_MUL_OBJECTS): $(BUILD_DIR)/%.c.o: %.c
	@$(PRINT)$(GREEN)Compiling C file: $(ENDGREEN)$(BLUE)$<$(ENDBLUE)$(ENDLINE)
	@mkdir -p $(shell dirname $@)
	@$(CC_HOST) $(CFLAGS_CHECK) $(CPPFLAGS) -MMD -MP -MT $@ -MF $@.d $<
	$(V)export COMPILER_PATH=tools/gcc_2.7.2/$(DETECTED_OS) && $(CC) $(OPTFLAGS) $(CFLAGS) $(CPPFLAGS) -S -o $(@:.o=.s) $<
	$(V)$(PYTHON) tools/strip_nop.py --quiet $(@:.o=.s)
	$(V)export COMPILER_PATH=tools/gcc_2.7.2/$(DETECTED_OS) && $(CC) $(OPTFLAGS) $(CFLAGS) $(CPPFLAGS) -c -o $@ $(@:.o=.s)
	@$(STRIP) $@ -N dummy-symbol-name

# These minigame and overlay files need the multiply fix of the assembler, no .size directives and no blank lines behind calls.
MINIGAME_OBJECTS := \
    $(BUILD_DIR)/src/overlays/ovl_00_MemoryMatch/CDA50.c.o \
    $(BUILD_DIR)/src/overlays/ovl_00_MemoryMatch/D10C0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_00_MemoryMatch/D27D0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_01_ChanceTime/D51E0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_01_ChanceTime/DAF90.c.o \
    $(BUILD_DIR)/src/overlays/ovl_01_ChanceTime/DD760.c.o \
    $(BUILD_DIR)/src/overlays/ovl_01_ChanceTime/DE6A0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_02_SlotMachine/E02F0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_02_SlotMachine/E13F0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_02_SlotMachine/E5DA0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_03_BuriedTreasure/E8F60.c.o \
    $(BUILD_DIR)/src/overlays/ovl_03_BuriedTreasure/EB0E0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_04_TreasureDivers/EE9A0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_04_TreasureDivers/F2800.c.o \
    $(BUILD_DIR)/src/overlays/ovl_04_TreasureDivers/F4420.c.o \
    $(BUILD_DIR)/src/overlays/ovl_05_ShellGame/F6AB0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_05_ShellGame/FD460.c.o \
    $(BUILD_DIR)/src/overlays/ovl_06_UnusedMinigame0/103D80.c.o \
    $(BUILD_DIR)/src/overlays/ovl_06_UnusedMinigame0/105EA0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_06_UnusedMinigame0/FF570.c.o \
    $(BUILD_DIR)/src/overlays/ovl_07_HotBobOmb/10CD10.c.o \
    $(BUILD_DIR)/src/overlays/ovl_07_HotBobOmb/10CF70.c.o \
    $(BUILD_DIR)/src/overlays/ovl_07_HotBobOmb/10F6D0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_08_UnusedMinigame1/110F90.c.o \
    $(BUILD_DIR)/src/overlays/ovl_08_UnusedMinigame1/111890.c.o \
    $(BUILD_DIR)/src/overlays/ovl_08_UnusedMinigame1/1127C0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_08_UnusedMinigame1/113730.c.o \
    $(BUILD_DIR)/src/overlays/ovl_09_PipeMaze/113DC0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_0A_GhostGuess/117210.c.o \
    $(BUILD_DIR)/src/overlays/ovl_0A_GhostGuess/11BFE0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_0B_MusicalMushroom/11C810.c.o \
    $(BUILD_DIR)/src/overlays/ovl_0B_MusicalMushroom/11F890.c.o \
    $(BUILD_DIR)/src/overlays/ovl_0D_CrazyCutter/1250D0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_0D_CrazyCutter/12AFE0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_0E_FaceLift/12BC20.c.o \
    $(BUILD_DIR)/src/overlays/ovl_0F_WhackAPlant/131FA0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_10_BashNCash/137050.c.o \
    $(BUILD_DIR)/src/overlays/ovl_11_BowlOver/13EFB0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_11_BowlOver/142EA0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_12_GroundPound/146B60.c.o \
    $(BUILD_DIR)/src/overlays/ovl_12_GroundPound/148840.c.o \
    $(BUILD_DIR)/src/overlays/ovl_13_BalloonBurst/149E80.c.o \
    $(BUILD_DIR)/src/overlays/ovl_14_CoinBlockBlitz/14E940.c.o \
    $(BUILD_DIR)/src/overlays/ovl_14_CoinBlockBlitz/150E30.c.o \
    $(BUILD_DIR)/src/overlays/ovl_15_CoinBlockBash/152BE0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_15_CoinBlockBash/15AC50.c.o \
    $(BUILD_DIR)/src/overlays/ovl_16_SkateBoardSkamper/15EAF0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_17_BoxMountainMayhem/166220.c.o \
    $(BUILD_DIR)/src/overlays/ovl_17_BoxMountainMayhem/166D50.c.o \
    $(BUILD_DIR)/src/overlays/ovl_17_BoxMountainMayhem/167F90.c.o \
    $(BUILD_DIR)/src/overlays/ovl_17_BoxMountainMayhem/168CA0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_18_PlatformPeril/16BD20.c.o \
    $(BUILD_DIR)/src/overlays/ovl_18_PlatformPeril/16C6A0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_18_PlatformPeril/170470.c.o \
    $(BUILD_DIR)/src/overlays/ovl_18_PlatformPeril/172490.c.o \
    $(BUILD_DIR)/src/overlays/ovl_19_TeeteringTowers/1738E0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_19_TeeteringTowers/173FA0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_19_TeeteringTowers/176130.c.o \
    $(BUILD_DIR)/src/overlays/ovl_1A_MushroomMixup/1784E0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_1A_MushroomMixup/17BDC0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_1B_HammerDrop/17E710.c.o \
    $(BUILD_DIR)/src/overlays/ovl_1C_GrabBag/1837D0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_1C_GrabBag/184450.c.o \
    $(BUILD_DIR)/src/overlays/ovl_1C_GrabBag/184870.c.o \
    $(BUILD_DIR)/src/overlays/ovl_1D_BobsledRun/188410.c.o \
    $(BUILD_DIR)/src/overlays/ovl_1E_BumperBalls/191700.c.o \
    $(BUILD_DIR)/src/overlays/ovl_1E_BumperBalls/196300.c.o \
    $(BUILD_DIR)/src/overlays/ovl_1F_TightropeTreachery/197E20.c.o \
    $(BUILD_DIR)/src/overlays/ovl_1F_TightropeTreachery/19A360.c.o \
    $(BUILD_DIR)/src/overlays/ovl_1F_TightropeTreachery/19ACC0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_1F_TightropeTreachery/19D510.c.o \
    $(BUILD_DIR)/src/overlays/ovl_20_KnockBlockTower/19FEE0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_20_KnockBlockTower/1A2E40.c.o \
    $(BUILD_DIR)/src/overlays/ovl_20_KnockBlockTower/1A42B0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_21_TipsyTourney/1A4EB0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_22_BombsAway/1AA2A0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_22_BombsAway/1AF980.c.o \
    $(BUILD_DIR)/src/overlays/ovl_22_BombsAway/1B02A0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_23_CraneGame/1B3E00.c.o \
    $(BUILD_DIR)/src/overlays/ovl_23_CraneGame/1B9050.c.o \
    $(BUILD_DIR)/src/overlays/ovl_23_CraneGame/1BAA60.c.o \
    $(BUILD_DIR)/src/overlays/ovl_24_FlowerShower/1BD640.c.o \
    $(BUILD_DIR)/src/overlays/ovl_25_SlotCarDerby/1C1EB0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_25_SlotCarDerby/1C77B0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_26_MarioBandstand/1CCCF0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_26_MarioBandstand/1CD680.c.o \
    $(BUILD_DIR)/src/overlays/ovl_26_MarioBandstand/1CE8D0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_26_MarioBandstand/1D3040.c.o \
    $(BUILD_DIR)/src/overlays/ovl_27_DesertDash/1D3990.c.o \
    $(BUILD_DIR)/src/overlays/ovl_27_DesertDash/1D6E30.c.o \
    $(BUILD_DIR)/src/overlays/ovl_28_ShyGuySays/1D9690.c.o \
    $(BUILD_DIR)/src/overlays/ovl_29_LimboDance/1E0A30.c.o \
    $(BUILD_DIR)/src/overlays/ovl_29_LimboDance/1E4480.c.o \
    $(BUILD_DIR)/src/overlays/ovl_2A_Bombsketball/1E9440.c.o \
    $(BUILD_DIR)/src/overlays/ovl_2B_CastAways/1F0DA0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_2B_CastAways/1F5700.c.o \
    $(BUILD_DIR)/src/overlays/ovl_2C_KeyPaWay/1F62C0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_2C_KeyPaWay/1FDF10.c.o \
    $(BUILD_DIR)/src/overlays/ovl_2D_RunningOfTheBulb/1FF1E0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_2E_HotRopeJump/207040.c.o \
    $(BUILD_DIR)/src/overlays/ovl_2F_HandcarHavoc/20F570.c.o \
    $(BUILD_DIR)/src/overlays/ovl_2F_HandcarHavoc/216140.c.o \
    $(BUILD_DIR)/src/overlays/ovl_30_DeepSeaDivers/218510.c.o \
    $(BUILD_DIR)/src/overlays/ovl_30_DeepSeaDivers/21D790.c.o \
    $(BUILD_DIR)/src/overlays/ovl_30_DeepSeaDivers/21FAD0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_30_DeepSeaDivers/220930.c.o \
    $(BUILD_DIR)/src/overlays/ovl_31_PiranhasPursuit/222320.c.o \
    $(BUILD_DIR)/src/overlays/ovl_31_PiranhasPursuit/225DF0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_32_TugOWar/22D5F0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_32_TugOWar/231180.c.o \
    $(BUILD_DIR)/src/overlays/ovl_33_PaddleBattle/2341E0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_33_PaddleBattle/234F80.c.o \
    $(BUILD_DIR)/src/overlays/ovl_34_BumperBallMaze/23CF40.c.o \
    $(BUILD_DIR)/src/overlays/ovl_34_BumperBallMaze/240010.c.o \
    $(BUILD_DIR)/src/overlays/ovl_36_DKsJungleAdventure/2418D0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_37_PeachsBirthdayCake/2455F0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_38_YoshisTropicalIsland/246DF0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_38_YoshisTropicalIsland/246E20.c.o \
    $(BUILD_DIR)/src/overlays/ovl_39_WariosBattleCanyon/248F00.c.o \
    $(BUILD_DIR)/src/overlays/ovl_39_WariosBattleCanyon/248F30.c.o \
    $(BUILD_DIR)/src/overlays/ovl_3A_LuigisEngineRoom/24C390.c.o \
    $(BUILD_DIR)/src/overlays/ovl_3A_LuigisEngineRoom/24C3C0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_3B_MariosRainbowCastle/24FAB0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_3C_BowsersMagmaMountain/251900.c.o \
    $(BUILD_DIR)/src/overlays/ovl_3E_FirstMap/257020.c.o \
    $(BUILD_DIR)/src/overlays/ovl_3F_Last5Turns/2592A0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_40_ResultsScene/259EB0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_41_YoshisTropicalIslandEndingScene/25FC70.c.o \
    $(BUILD_DIR)/src/overlays/ovl_41_YoshisTropicalIslandEndingScene/2603D0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_41_YoshisTropicalIslandEndingScene/262590.c.o \
    $(BUILD_DIR)/src/overlays/ovl_41_YoshisTropicalIslandEndingScene/266C80.c.o \
    $(BUILD_DIR)/src/overlays/ovl_41_YoshisTropicalIslandEndingScene/26BA10.c.o \
    $(BUILD_DIR)/src/overlays/ovl_41_YoshisTropicalIslandEndingScene/275330.c.o \
    $(BUILD_DIR)/src/overlays/ovl_42_UnknownEndGameBonuses0/278ED0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_43_UnknownEndGameBonuses1/27CB30.c.o \
    $(BUILD_DIR)/src/overlays/ovl_44_UnknownStarPurchaseScene0/280C80.c.o \
    $(BUILD_DIR)/src/overlays/ovl_45_UnknownBowserScene0/281D40.c.o \
    $(BUILD_DIR)/src/overlays/ovl_4F_BowserVisitYoshiBoard/28CFF0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_52_FlyGuyWarioBoard/28ECA0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_53_BowserVisitWarioBoard/2908F0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_54_BowserVisitLuigiBoard/291360.c.o \
    $(BUILD_DIR)/src/overlays/ovl_57_BowserVisitMarioBoard/293A70.c.o \
    $(BUILD_DIR)/src/overlays/ovl_59_BowserVisitMagmaMountain/295450.c.o \
    $(BUILD_DIR)/src/overlays/ovl_61_OpeningScene/29B410.c.o \
    $(BUILD_DIR)/src/overlays/ovl_41_YoshisTropicalIslandEndingScene/2721F0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_62_BoardIntro/2A2500.c.o \
    $(BUILD_DIR)/src/overlays/ovl_62_BoardIntro/2A5E50.c.o \
    $(BUILD_DIR)/src/overlays/ovl_62_BoardIntro/2A6500.c.o \
    $(BUILD_DIR)/src/overlays/ovl_62_BoardIntro/2A76E0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_63_StaffScene/2A9CA0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_63_StaffScene/2AD300.c.o \
    $(BUILD_DIR)/src/overlays/ovl_64_ResultsEternalStar2/2B1670.c.o \
    $(BUILD_DIR)/src/overlays/ovl_65_UnknownBooStealScene/2B74A0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_66_LogosSequence/2BA4F0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_67_LogosSequenceCopy/2BAA10.c.o \
    $(BUILD_DIR)/src/overlays/ovl_69_GameModeOverworld/2BB5F0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_6B_MinigameHouse/2CAA00.c.o \
    $(BUILD_DIR)/src/overlays/ovl_6F_MinigameInstructions/2DB2D0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_6F_MinigameInstructions/2DF200.c.o \
    $(BUILD_DIR)/src/overlays/ovl_6F_MinigameInstructions/2E8220.c.o \
    $(BUILD_DIR)/src/overlays/ovl_70_TestingRoom/2F40C0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_72_MinigameIslandMap1/2F7080.c.o \
    $(BUILD_DIR)/src/overlays/ovl_72_MinigameIslandMap1/2F70B0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_73_MinigameIslandMap2/2F9040.c.o \
    $(BUILD_DIR)/src/overlays/ovl_73_MinigameIslandMap2/2F9070.c.o \
    $(BUILD_DIR)/src/overlays/ovl_74_MinigameIslandMap3/2F9710.c.o \
    $(BUILD_DIR)/src/overlays/ovl_77_MinigameIslandFinish/2FADB0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_78_MinigameIslandStart/2FD940.c.o \
    $(BUILD_DIR)/src/overlays/ovl_79_MinigameIslandMenu/3005B0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_7B_MinigameStadiumMinigameResultsScreen/303E70.c.o \
    $(BUILD_DIR)/src/overlays/ovl_7C_UnknownResultsScreen/308A50.c.o \
    $(BUILD_DIR)/src/overlays/ovl_7D_MinigameIslandMISS/30C540.c.o \
    $(BUILD_DIR)/src/overlays/ovl_7A_DebugRandomPlay/3014C0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_41_YoshisTropicalIslandEndingScene/26E620.c.o \
    $(BUILD_DIR)/src/overlays/ovl_41_YoshisTropicalIslandEndingScene/2643A0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_47_WhompTollDKBoard/285230.c.o \
    $(BUILD_DIR)/src/overlays/ovl_7E_DebugSequentialPlay/30F1B0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_7F_MinigameStadiumStart/311EC0.c.o \
    $(BUILD_DIR)/src/overlays/ovl_80_MinigameStadiumResults/312850.c.o \
    $(BUILD_DIR)/src/overlays/ovl_81_PressStartScreen/314950.c.o \
    $(BUILD_DIR)/src/overlays/ovl_82_MiniGameStadiumStartCopy/316440.c.o \
    $(BUILD_DIR)/src/overlays/ovl_83_DebugMinigameMenu/317980.c.o
$(MINIGAME_OBJECTS): CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_LANGUAGE_C
# The rodata of most of these files is filled up to 16 bytes. In these the next file follows directly.
$(MINIGAME_OBJECTS): RODATA_PAD = 16
$(BUILD_DIR)/src/overlays/ovl_18_PlatformPeril/16BD20.c.o \
$(BUILD_DIR)/src/overlays/ovl_18_PlatformPeril/16C6A0.c.o \
$(BUILD_DIR)/src/overlays/ovl_1A_MushroomMixup/1784E0.c.o \
$(BUILD_DIR)/src/overlays/ovl_1A_MushroomMixup/17BDC0.c.o: RODATA_PAD = 4
$(MINIGAME_OBJECTS): $(BUILD_DIR)/%.c.o: %.c
	@$(PRINT)$(GREEN)Compiling C file: $(ENDGREEN)$(BLUE)$<$(ENDBLUE)$(ENDLINE)
	@mkdir -p $(shell dirname $@)
	@$(CC_HOST) $(CFLAGS_CHECK) $(CPPFLAGS) -MMD -MP -MT $@ -MF $@.d $<
	$(V)export COMPILER_PATH=tools/gcc_2.7.2/$(DETECTED_OS) && $(CC) $(OPTFLAGS) $(CFLAGS) $(CPPFLAGS) -S -o $(@:.o=.s) $<
	$(V)$(PYTHON) tools/strip_nop.py --quiet $(@:.o=.s)
	$(V)printf '\t.section .rodata\n\t.balign $(RODATA_PAD)\n' >> $(@:.o=.s)
	$(V)export COMPILER_PATH=tools/gcc_2.7.2/$(DETECTED_OS) && $(CC) $(OPTFLAGS) $(CFLAGS) $(CPPFLAGS) -c -o $@ $(@:.o=.s)
	@$(STRIP) $@ -N dummy-symbol-name

build/src/95C00.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/95C00.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/95C00.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/95CC0.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/95CC0.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/95CC0.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/95CE0.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/95CE0.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/95CE0.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/95E50.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/95E50.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/95E50.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/95F40.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/95F40.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/95F40.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/96AA0.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/96AA0.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/96AA0.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/972D0.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/972D0.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/972D0.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/98B20.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/98B20.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/98B20.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/99680.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/99680.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/99680.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/99AA0.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/99AA0.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/99AA0.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/99880.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/99880.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/99880.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/99B90.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/99B90.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/99B90.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/99F50.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/99F50.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/99F50.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/9A0C0.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/9A0C0.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/9A0C0.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/9A230.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/9A230.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/9A230.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/9AB60.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/9AB60.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/9AB60.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/9ABB0.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/9ABB0.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/9ABB0.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/9AC00.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/9AC00.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/9AC00.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/9AC50.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/9AC50.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/9AC50.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/9ACE0.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/9ACE0.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/9ACE0.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/9AD00.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/9AD00.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/9AD00.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/9AD20.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/9AD20.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/9AD20.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/9AF70.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/9AF70.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/9AF70.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/9B9F0.c.o: OPTFLAGS = -O3 -funsigned-char
build/src/9B9F0.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/9B9F0.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/9BBD0.c.o: OPTFLAGS = -O1 -funsigned-char
build/src/9BBD0.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/9BBD0.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/9BD50.c.o: OPTFLAGS = -O1 -funsigned-char
build/src/9BD50.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/9BD50.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/9C190.c.o: OPTFLAGS = -O1 -funsigned-char
build/src/9C190.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/9C190.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/9C370.c.o: OPTFLAGS = -O1 -funsigned-char
build/src/9C370.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/9C370.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/9C440.c.o: OPTFLAGS = -O1 -funsigned-char -ffast-math
build/src/9C440.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/9C440.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
# square roots: the bare instruction, without the check for NaN
build/src/B2340.c.o build/src/B2350.c.o: OPTFLAGS = -O1 -ffast-math
build/src/9C560.c.o: OPTFLAGS = -O1 -funsigned-char
build/src/9C560.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/9C560.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2
build/src/9C630.c.o: OPTFLAGS = -O1 -funsigned-char
build/src/9C630.c.o: CFLAGS = -finhibit-size-directive -G0 -mips3 -mgp32 -mfp32 -D_MIPS_SZLONG=32 -D_LANGUAGE_C
build/src/9C630.c.o: CPPFLAGS = -I include -I include/PR -I include/gcc -I $(BUILD_DIR)/include -I src -DNDEBUG -D_MIPS_SZLONG=32 -DF3DEX_GBI_2

# Compile .c files with kmc gcc (use strip to fix objects so that they can be linked with modern gnu ld) 
$(BUILD_DIR)/src/%.c.o: src/%.c
	@$(PRINT)$(GREEN)Compiling C file: $(ENDGREEN)$(BLUE)$<$(ENDBLUE)$(ENDLINE)
	@mkdir -p $(shell dirname $@)
	@$(CC_HOST) $(CFLAGS_CHECK) $(CPPFLAGS) -MMD -MP -MT $@ -MF $@.d $<
	$(V)export COMPILER_PATH=tools/gcc_2.7.2/$(DETECTED_OS) && $(CC) $(OPTFLAGS) $(CFLAGS) $(CPPFLAGS) -c -o $@ $<
	@$(STRIP) $@ -N dummy-symbol-name

# libleo and driverom: IDO 5.3 with -mips2 (branch-likely instructions), as in Mario Party 2
# The compiler goes to tools/ido_recomp/linux/5.3 (static recompilation, https://github.com/decompals/ido-static-recomp).
IDO_CC := tools/ido_recomp/linux/5.3/cc
LEO_OBJECTS := $(patsubst %,$(BUILD_DIR)/src/%.c.o,80770 80BE0 815D0 81F20 821F0 82440 82590 82680 828C0 82AF0 83260 833C0 83490 83960 84A60 850F0 85250 85340 853E0 85570 85730 857D0 85B70 85CA0)
$(LEO_OBJECTS): $(BUILD_DIR)/%.c.o: %.c
	@$(PRINT)$(GREEN)Compiling C file: $(ENDGREEN)$(BLUE)$<$(ENDBLUE)$(ENDLINE)
	@mkdir -p $(dir $@)
	@$(CC_HOST) $(CFLAGS_CHECK) $(CPPFLAGS) -MMD -MP -MT $@ -MF $@.d $<
	$(V)$(IDO_CC) -O2 -G0 -mips2 -non_shared -Xcpluscomm -Wab,-r4300_mul $(CPPFLAGS) -c -o $@ $<

# Assemble .s files with modern gnu as
$(BUILD_DIR)/asm/%.s.o: asm/%.s
	@$(PRINT)$(GREEN)Assembling asm file: $(ENDGREEN)$(BLUE)$<$(ENDBLUE)$(ENDLINE)
	@mkdir -p $(shell dirname $@)
	$(V)$(AS) $(ASFLAGS) -o $@ $<

# Create .o files from .bin files.
$(BUILD_DIR)/%.bin.o: %.bin
	@$(PRINT)$(GREEN)objcopying binary file: $(ENDGREEN)$(BLUE)$<$(ENDBLUE)$(ENDLINE)
	@mkdir -p $(shell dirname $@)
	$(V)$(LD) -r -b binary -o $@ $<

# Link the .o files into the .elf
$(BUILD_DIR)/$(TARGET).elf: $(OBJECTS)
	@$(PRINT)$(GREEN)Linking elf file: $(ENDGREEN)$(BLUE)$@$(ENDBLUE)$(ENDLINE)
	$(V)$(LD) $(LDFLAGS) -o $@

# Convert the .elf to the final rom
$(ROM): $(BUILD_DIR)/$(TARGET).elf
	@$(PRINT)$(GREEN)Creating z64: $(ENDGREEN)$(BLUE)$@$(ENDBLUE)$(ENDLINE)
	$(V)$(OBJCOPY) $< $@ -O binary
	$(V)$(PYTHON) tools/leo_boot.py $@
	$(V)$(N64CKSUM) $@
ifeq ($(COMPARE),1)
	@$(DIFF) $(BASEROM) $(ROM) && printf "OK\n" || (echo 'The build succeeded, but did not match the base ROM. This is expected if you are making changes to the game. To skip this check, use "make COMPARE=0".' && false)
endif

### Make Settings ###

.PHONY: all clean distclean test setup split

# Remove built-in implicit rules to improve performance
MAKEFLAGS += --no-builtin-rules

# Print target for debugging
print-% : ; $(info $* is a $(flavor $*) variable set to [$($*)]) @true
