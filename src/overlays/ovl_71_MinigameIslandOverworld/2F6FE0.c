// Calls the overlays of Minigame Island: the maps, the minigames and the menu.

#include "common.h"

void island_OvlCallInit(void);
void island_OvlCallExec(void);

// Event 0: first call. Sets the board number of the island (10) and restarts this overlay with event 1.
void minigameIslandOverworld_Init(void) {
    GwSystem.curBoardIndex = 0xA;
    omInitObjMan(0xA, 0);
    island_OvlCallInit();
    omOvlGotoEx(0x71, 1, 0x92);
    omOvlHisChg(0, 0x71, 1, 0x92);
}

// Event 1: also runs when an island overlay returns, and calls the next one.
void minigameIslandOverworld_CallExec(void) {
    omInitObjMan(0xA, 0);
    island_OvlCallExec();
}
