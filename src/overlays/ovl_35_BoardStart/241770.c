#include "common.h"

void func_800F66AC_BoardStart(void);

void func_800F6610_BoardStart(void) {
    if (_CheckFlag(0) != 0) {
        SetBoardFeatureFlag(0x41);
    } else {
        ClearBoardFeatureFlag(0x41);
    }
    omInitObjMan(0xA, 0);
    MBOvlCallInit();
    omOvlGotoEx(0x35, 1, 0x92);
    omOvlHisChg(0, 0x35, 1, 0x92);
}

void func_800F6684_BoardStart(void) {
    omInitObjMan(10, 0);
    MBOvlCallExec();
}

void func_800F66AC_BoardStart(void) {
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

void func_800F66D8_BoardStart(void) {
    omInitObjMan(10, 10);
    omSysObjInit();
    omAddPrcObj(&func_800F66AC_BoardStart, 0x1005, 0, 0);
}
