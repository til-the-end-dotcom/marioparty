#include "common.h"
#include "285230.h"

extern u8 D_800F6F20_WhompTollDKBoard;
extern s16 D_800F6EE2_WhompTollDKBoard;

void func_800F65E0_WhompTollDKBoard(void) {
    D_800F6F20_WhompTollDKBoard = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    func_800F6E14_WhompTollDKBoard();
    func_800F6D1C_WhompTollDKBoard();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(&func_800F6924_WhompTollDKBoard, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &func_800F6CBC_WhompTollDKBoard);
    if (omovlevtno != 0) {
        SetFadeInTypeAndTime(6, 8);
    } else {
        SetFadeInTypeAndTime(1, 16);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_WhompTollDKBoard/285230", func_800F66D0_WhompTollDKBoard);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_47_WhompTollDKBoard/285230", func_800F6924_WhompTollDKBoard);

void func_800F6C40_WhompTollDKBoard(omObjData* obj) {
    if (WipeStatGet() == 0) {
        func_800F6EB4_WhompTollDKBoard();
        func_800F6DE8_WhompTollDKBoard();
        MBStatusClose();
        HuWinAllKill();
        if (D_800F6EE0_WhompTollDKBoard == 0) {
            omOvlReturnEx(1);
            return;
        }
        MBEventEnd();
        MBEventReturnCall(0x47, D_800F6EE2_WhompTollDKBoard);
    }
}

void func_800F6CBC_WhompTollDKBoard(omObjData* obj) {
    if (omSysExitReq != 0) {
        if (D_800F6EE0_WhompTollDKBoard != 0) {
            InitFadeOut(6, 8);
        } else {
            InitFadeOut (1, 16);
        }
        obj->func_ptr = &func_800F6C40_WhompTollDKBoard;
    }
}

void func_800F6D1C_WhompTollDKBoard(void) {
    MBModelInit();
    D_800F6F24_WhompTollDKBoard = MBModelCreate(10, &D_800F6F08_WhompTollDKBoard);
    D_800F6F24_WhompTollDKBoard->coords.x = D_800F6EE4_WhompTollDKBoard.x;
    D_800F6F24_WhompTollDKBoard->coords.y = D_800F6EE4_WhompTollDKBoard.y;
    D_800F6F24_WhompTollDKBoard->coords.z = D_800F6EE4_WhompTollDKBoard.z;
    D_800F6F28_WhompTollDKBoard = MBModelCreate(MBPlayerModelNoGet(D_800F6F20_WhompTollDKBoard), NULL);
    D_800F6F28_WhompTollDKBoard->coords.x = D_800F6EFC_WhompTollDKBoard.x;
    D_800F6F28_WhompTollDKBoard->coords.y = D_800F6EFC_WhompTollDKBoard.y;
    D_800F6F28_WhompTollDKBoard->coords.z = D_800F6EFC_WhompTollDKBoard.z;
    MBVecDirGet(&D_800F6F28_WhompTollDKBoard->coords, &D_800F6F24_WhompTollDKBoard->coords, &D_800F6F28_WhompTollDKBoard->rot);
    MBVecDirGet(&D_800F6F24_WhompTollDKBoard->coords, &D_800F6F28_WhompTollDKBoard->coords, &D_800F6F24_WhompTollDKBoard->rot);
}

void func_800F6DE8_WhompTollDKBoard(void) {
    MBModelKill(D_800F6F28_WhompTollDKBoard);
    MBModelKill(D_800F6F24_WhompTollDKBoard);
}

void func_800F6E14_WhompTollDKBoard(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(2);
}

void func_800F6EB4_WhompTollDKBoard(void) {
    MBBackKill();
    MBBackClose();
}
