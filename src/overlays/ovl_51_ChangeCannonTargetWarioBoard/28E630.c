#include "common.h"
#include "engine/process.h"

void func_800F66B4_ChangeCannonTargetWarioBoard(void);
void func_800F69D8_ChangeCannonTargetWarioBoard(s32);
void func_800F6B30_ChangeCannonTargetWarioBoard(void);
void func_800F6994_ChangeCannonTargetWarioBoard(omObjData*);
void func_800F6B04_ChangeCannonTargetWarioBoard(void);
void func_800F6BD0_ChangeCannonTargetWarioBoard(void);
void func_800F69D8_ChangeCannonTargetWarioBoard(s32);
void func_800F6B04_ChangeCannonTargetWarioBoard(void);
void sMBWinInputExec(s32, u8);
void func_800F6948_ChangeCannonTargetWarioBoard(void);

extern u8 D_800F6C50_ChangeCannonTargetWarioBoard;
extern Vec3f D_800F6C24_ChangeCannonTargetWarioBoard[];
extern s32 D_800F6C3C_ChangeCannonTargetWarioBoard[];
extern s32 D_800F6C44_ChangeCannonTargetWarioBoard[];
extern u8 D_800F6C50_ChangeCannonTargetWarioBoard;
extern void* D_800F6C54_ChangeCannonTargetWarioBoard;
extern void* D_800F6C58_ChangeCannonTargetWarioBoard;

void func_800F65E0_ChangeCannonTargetWarioBoard(void) {
    D_800F6C50_ChangeCannonTargetWarioBoard = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    func_800F6B30_ChangeCannonTargetWarioBoard();
    func_800F69D8_ChangeCannonTargetWarioBoard(1);
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(func_800F66B4_ChangeCannonTargetWarioBoard, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &func_800F6994_ChangeCannonTargetWarioBoard);
    SetFadeInTypeAndTime(4, 16);
}


void func_800F66B4_ChangeCannonTargetWarioBoard(void) {
    s32 windowID;
    s32 i;
    s32 j;

    MBMusicFadeDown();
    HuPrcSleep(16);
    PlaySound(0xBF);
    HuPrcSleep(0xA);
    windowID = CreateTextWindow(100, 80, 13, 3);
    LoadStringIntoWindow(windowID, (void* )0x1C4, -1, -1);
    HuWinMesSpeedSet(windowID, 0);
    ShowTextWindow(windowID);
    sMBWinInputExec(windowID, D_800F6C50_ChangeCannonTargetWarioBoard);
    HideTextWindow(windowID);
    PlaySound(0xC4);
    MBTweenTurnCreate(0, &D_800F6C24_ChangeCannonTargetWarioBoard[D_800F6C44_ChangeCannonTargetWarioBoard[GwCommon.boardWork[15]]], 0x1E, D_800F6C58_ChangeCannonTargetWarioBoard);
    
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            MBPlayerVibrateSet(j, 1);
        }
        HuPrcSleep(9);
    }
    
    PlaySound(0xC5);
    HuPrcSleep(30);
    InitFadeOut(0, 4);
    HuPrcSleep(6);
    func_800F6B04_ChangeCannonTargetWarioBoard();
    MBBackKill();
    LoadBackgroundIndex(0x20);
    func_800F69D8_ChangeCannonTargetWarioBoard(0);
    SetFadeInTypeAndTime(0, 4);
    HuPrcSleep(4);
    windowID = CreateTextWindow(0x64, 0x50, 0xC, 3);
    LoadStringIntoWindow(windowID, (void* )0x1C5, -1, -1);
    HuWinMesSpeedSet(windowID, 0);
    ShowTextWindow(windowID);
    sMBWinInputExec(windowID, D_800F6C50_ChangeCannonTargetWarioBoard);
    HideTextWindow(windowID);
    PlaySound(0xC4);
    MBTweenTurnCreate(0, &D_800F6C24_ChangeCannonTargetWarioBoard[D_800F6C3C_ChangeCannonTargetWarioBoard[GwCommon.boardWork[15]]], 30, D_800F6C58_ChangeCannonTargetWarioBoard);
    
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            MBPlayerVibrateSet(j, 1);
        }
        HuPrcSleep(9);
    }
    
    PlaySound(0xC5);
    HuPrcSleep(30);
    omSysExitReq = 1;
    while(1) {
        HuPrcVSleep();
    }
}

void func_800F6948_ChangeCannonTargetWarioBoard(void) {
    if (WipeStatGet() == 0) {
        func_800F6BD0_ChangeCannonTargetWarioBoard();
        func_800F6B04_ChangeCannonTargetWarioBoard();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

void func_800F6994_ChangeCannonTargetWarioBoard(omObjData* arg0) {
    if (omSysExitReq != 0) {
        InitFadeOut(4, 16);
        arg0->func_ptr = &func_800F6948_ChangeCannonTargetWarioBoard;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_51_ChangeCannonTargetWarioBoard/28E630", func_800F69D8_ChangeCannonTargetWarioBoard); //https://decomp.me/scratch/XixHe

void func_800F6B04_ChangeCannonTargetWarioBoard(void) {
    MBModelKill(D_800F6C54_ChangeCannonTargetWarioBoard);
    MBModelKill(D_800F6C58_ChangeCannonTargetWarioBoard);
}

void func_800F6B30_ChangeCannonTargetWarioBoard(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(0x1D);
}

void func_800F6BD0_ChangeCannonTargetWarioBoard(void) {
    MBBackKill();
    MBBackClose();
}
