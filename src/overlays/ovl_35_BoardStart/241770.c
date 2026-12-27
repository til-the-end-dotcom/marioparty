// Start of a board game. Every game goes through this overlay before the overlay of its board.

#include "common.h"

void boardStart_ReturnProc(void);

// Remember flag 0 in the board flag 0x41, set up the list of overlays, and go on with event 1.
void boardStart_StartOvl(void) {
    if (_CheckFlag(FLAG_BOARD_SAVED) != 0) {
        SetBoardFeatureFlag(FLAG_BOARD_LOADED);
    } else {
        ClearBoardFeatureFlag(FLAG_BOARD_LOADED);
    }
    omInitObjMan(0xA, 0);
    MBOvlCallInit();
    omOvlGotoEx(0x35, 1, 0x92);
    omOvlHisChg(0, 0x35, 1, 0x92);
}

// Run the overlay that is next in the list.
void boardStart_ExecOvl(void) {
    omInitObjMan(10, 0);
    MBOvlCallExec();
}

// Goes back to the overlay before.
void boardStart_ReturnProc(void) {
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// Set up the objects and go back.
void boardStart_ReturnOvl(void) {
    omInitObjMan(10, 10);
    omSysObjInit();
    omAddPrcObj(&boardStart_ReturnProc, 0x1005, 0, 0);
}
