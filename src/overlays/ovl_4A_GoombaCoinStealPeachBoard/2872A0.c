#include "common.h"
#include "2872A0.h"

void func_800F65E0_GoombaCoinStealPeachBoard(void) {
    D_800F7BE0_GoombaCoinStealPeachBoard = GwSystem.curPlayerIndex;
    omInitObjMan(0x32, 0xA);
    func_800F7A00_GoombaCoinStealPeachBoard();
    func_800F77D0_GoombaCoinStealPeachBoard();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(&func_800F6CB0_GoombaCoinStealPeachBoard, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &func_800F7688_GoombaCoinStealPeachBoard);
    if (omovlevtno != 0) {
        SetFadeInTypeAndTime(6, 8);
    } else {
        SetFadeInTypeAndTime(1, 16);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_GoombaCoinStealPeachBoard/2872A0", func_800F66D0_GoombaCoinStealPeachBoard);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_GoombaCoinStealPeachBoard/2872A0", func_800F68B8_GoombaCoinStealPeachBoard);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_GoombaCoinStealPeachBoard/2872A0", func_800F6AE0_GoombaCoinStealPeachBoard);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_GoombaCoinStealPeachBoard/2872A0", func_800F6BC4_GoombaCoinStealPeachBoard);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_4A_GoombaCoinStealPeachBoard/2872A0", D_800F7BD0_GoombaCoinStealPeachBoard);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_4A_GoombaCoinStealPeachBoard/2872A0", func_800F6CB0_GoombaCoinStealPeachBoard); //large

void func_800F7610_GoombaCoinStealPeachBoard(void) {
    if (WipeStatGet() == 0) {
        func_800F7AA8_GoombaCoinStealPeachBoard();
        func_800F7928_GoombaCoinStealPeachBoard();
        MBStatusClose();
        HuWinAllKill();
        if (D_800F7B00_GoombaCoinStealPeachBoard == 0) {
            omOvlReturnEx(1);
            return;
        }
        MBEventEnd();
        MBEventReturnCall(0x4A, 1);
    }
}

void func_800F7688_GoombaCoinStealPeachBoard(omObjData* arg0) {
    if (omSysExitReq != 0) {
        if (D_800F7B00_GoombaCoinStealPeachBoard != 0) {
            InitFadeOut(6, 8);
        } else {
            InitFadeOut(1, 16);
        }
        arg0->func_ptr = &func_800F7610_GoombaCoinStealPeachBoard;
    }
}


void func_800F76E8_GoombaCoinStealPeachBoard(void) {
    void* temp_s0;

    D_800F7BEC_GoombaCoinStealPeachBoard = SprCreate(1, 5);
    temp_s0 = DataRead(0xA0101);
    D_800F7BF0_GoombaCoinStealPeachBoard = SprAnimRead(temp_s0);
    DataClose(temp_s0);
    SprAnimSet(D_800F7BEE_GoombaCoinStealPeachBoard[0], 0, D_800F7BF2_GoombaCoinStealPeachBoard, 0);
    SprPrioSet(D_800F7BEE_GoombaCoinStealPeachBoard[0], 0, 0x47F4);
    SprAttrSet(D_800F7BEE_GoombaCoinStealPeachBoard[0], 0, 0x1000);
    SprPosSet(D_800F7BEE_GoombaCoinStealPeachBoard[0], 0, 0xA0, 0x78);
}

void func_800F77A4_GoombaCoinStealPeachBoard(void) {
    SprKill(D_800F7BEE_GoombaCoinStealPeachBoard[0]);
    SprAnimKill(D_800F7BF2_GoombaCoinStealPeachBoard);
}

void func_800F77D0_GoombaCoinStealPeachBoard(void) {
    MBModelInit();
    MBMotionEndShiftInit();
    MBSprSlotInit();
    D_800F7BE4_GoombaCoinStealPeachBoard = MBModelCreate(0xB, NULL);

    if (omovlevtno == 0) {
        D_800F7BE4_GoombaCoinStealPeachBoard->coords.x = D_800F7B04_GoombaCoinStealPeachBoard.x;
        D_800F7BE4_GoombaCoinStealPeachBoard->coords.y = D_800F7B04_GoombaCoinStealPeachBoard.y;
        D_800F7BE4_GoombaCoinStealPeachBoard->coords.z = D_800F7B04_GoombaCoinStealPeachBoard.z;
    } else {
        D_800F7BE4_GoombaCoinStealPeachBoard->coords.x = -55.0f;
        D_800F7BE4_GoombaCoinStealPeachBoard->coords.y = D_800F7B04_GoombaCoinStealPeachBoard.y;
        D_800F7BE4_GoombaCoinStealPeachBoard->coords.z = D_800F7B04_GoombaCoinStealPeachBoard.z;
    }

    D_800F7BE8_GoombaCoinStealPeachBoard = MBModelCreate(MBPlayerModelNoGet(D_800F7BE0_GoombaCoinStealPeachBoard), D_800F7B88_GoombaCoinStealPeachBoard[GwPlayer[D_800F7BE0_GoombaCoinStealPeachBoard].character]);
    D_800F7BE8_GoombaCoinStealPeachBoard->coords.x = D_800F7B1C_GoombaCoinStealPeachBoard.x;
    D_800F7BE8_GoombaCoinStealPeachBoard->coords.y = D_800F7B1C_GoombaCoinStealPeachBoard.y;
    D_800F7BE8_GoombaCoinStealPeachBoard->coords.z = D_800F7B1C_GoombaCoinStealPeachBoard.z;
    MBVecDirGet(&D_800F7BE8_GoombaCoinStealPeachBoard->coords, &D_800F7BE4_GoombaCoinStealPeachBoard->coords, &D_800F7BE8_GoombaCoinStealPeachBoard->rot);

    if (omovlevtno != 0) {
        MBTweenTurnCreate(0, &D_800F7BE8_GoombaCoinStealPeachBoard->coords, 1, D_800F7BE4_GoombaCoinStealPeachBoard);
    }
}

void func_800F7928_GoombaCoinStealPeachBoard(void) {
    s32 i;
    
    MBModelKill(D_800F7BE4_GoombaCoinStealPeachBoard);
    
    if (D_800F7AE0_GoombaCoinStealPeachBoard != NULL) {
        MBModelKill(D_800F7AE0_GoombaCoinStealPeachBoard);
    }
    
    if (D_800F7AE4_GoombaCoinStealPeachBoard != NULL) {
        MBModelKill(D_800F7AE4_GoombaCoinStealPeachBoard);
    }
    
    for (i = 0; i < 3; i++) {
        if (D_800F7AE8_GoombaCoinStealPeachBoard[i] != NULL) {
            MBModelKill(D_800F7AE8_GoombaCoinStealPeachBoard[i]);
        }
        
        if (D_800F7AF4_GoombaCoinStealPeachBoard[i] != 0) {
            omDelObj(D_800F7AF4_GoombaCoinStealPeachBoard[i]);
        }
    }

    MBModelKill(D_800F7BE8_GoombaCoinStealPeachBoard);
    MBMotionEndShiftClose();
    MBSprSlotKillAll();
}

void func_800F7A00_GoombaCoinStealPeachBoard(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(9);
    func_800F76E8_GoombaCoinStealPeachBoard();
}

void func_800F7AA8_GoombaCoinStealPeachBoard(void) {
    MBBackKill();
    MBBackClose();
    func_800F77A4_GoombaCoinStealPeachBoard();
}
