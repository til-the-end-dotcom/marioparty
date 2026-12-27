#include "common.h"
#include "3005B0.h"

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_79_MinigameIslandMenu/3005B0", func_800F65E0_MinigameIslandMenu);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_79_MinigameIslandMenu/3005B0", func_800F6800_MinigameIslandMenu);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_79_MinigameIslandMenu/3005B0", func_800F6844_MinigameIslandMenu);

void func_800F6A7C_MinigameIslandMenu(void) {
    if (D_800F74D0_MinigameIslandMenu != 0) {
        MBCharFilmKill(D_800F74D0_MinigameIslandMenu);
        HuWinKill(D_800F74CE_MinigameIslandMenu);
    }
}

s32 func_800F6AB4_MinigameIslandMenu(void) {
    s32 i;
    s32 var_s1 = 0;
    
    for (i = 7; i < 57; i++) {
        var_s1 += island_FlagCheck(i) != 0;   
    }
    
    return var_s1;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_79_MinigameIslandMenu/3005B0", func_800F6B00_MinigameIslandMenu);

void func_800F6D18_MinigameIslandMenu(s16 arg0) {
    s16 thing = 1 << GwPlayer[0].port;
    HuWinPadMaskSet(arg0, thing);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_79_MinigameIslandMenu/3005B0", func_800F6D4C_MinigameIslandMenu);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_79_MinigameIslandMenu/3005B0", func_800F7174_MinigameIslandMenu);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_79_MinigameIslandMenu/3005B0", func_800F71F4_MinigameIslandMenu);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_79_MinigameIslandMenu/3005B0", func_800F7238_MinigameIslandMenu);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_79_MinigameIslandMenu/3005B0", func_800F7318_MinigameIslandMenu);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_79_MinigameIslandMenu/3005B0", func_800F735C_MinigameIslandMenu);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_79_MinigameIslandMenu/3005B0", func_800F7410_MinigameIslandMenu);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_79_MinigameIslandMenu/3005B0", D_800F74E0_MinigameIslandMenu);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_79_MinigameIslandMenu/3005B0", D_800F74E4_MinigameIslandMenu);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_79_MinigameIslandMenu/3005B0", D_800F74E8_MinigameIslandMenu);
