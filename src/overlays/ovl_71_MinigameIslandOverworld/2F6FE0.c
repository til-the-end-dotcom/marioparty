#include "common.h"

void island_OvlCallInit(void);
void island_OvlCallExec(void);

void func_800F6610_MinigameIslandOverworld(void) {
    GwSystem.curBoardIndex = 0xA;
    omInitObjMan(0xA, 0);
    island_OvlCallInit();
    omOvlGotoEx(0x71, 1, 0x92);
    omOvlHisChg(0, 0x71, 1, 0x92);
}

void func_800F6668_MinigameIslandOverworld(void) {
    omInitObjMan(0xA, 0);
    island_OvlCallExec();
}