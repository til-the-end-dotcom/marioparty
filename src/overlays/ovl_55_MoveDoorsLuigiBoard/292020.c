#include "engine/process.h"
#include "292020.h"

void func_800F65E0_MoveDoorsLuigiBoard(void) {
    D_800F7820_MoveDoorsLuigiBoard = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    func_800F765C_MoveDoorsLuigiBoard();
    func_800F7528_MoveDoorsLuigiBoard();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(func_800F7198_MoveDoorsLuigiBoard, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &func_800F74C8_MoveDoorsLuigiBoard);

    if (omovlevtno != 0) {
        SetFadeInTypeAndTime(6, 8);
    } else {
        SetFadeInTypeAndTime(1, 16);
    }
}


INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_MoveDoorsLuigiBoard/292020", func_800F66D0_MoveDoorsLuigiBoard);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_55_MoveDoorsLuigiBoard/292020", func_800F6F14_MoveDoorsLuigiBoard);

void func_800F7198_MoveDoorsLuigiBoard(void) {
    s8 sp10[3];
    s32 temp_v0;
    s32 temp_s0;

    if (omovlevtno == 0) {
        MBMusicFadeDown();
        HuPrcSleep(0x10);
        PlaySound(0xDA);
        HuPrcSleep(10);
    } else {
        HuPrcSleep(8);
    }
    
    temp_v0 = CreateTextWindow(0x3C, 0x28, 0x11, 7);
    
    if (GwPlayer[D_800F7820_MoveDoorsLuigiBoard].coins < 0x14) {
        HuWinInsertMesSet(temp_v0, &D_800F7810_MoveDoorsLuigiBoard, 0);
        sp10[0] = 0;
    } else {
        HuWinInsertMesSet(temp_v0, &D_800F7814_MoveDoorsLuigiBoard, 0);
        sp10[0] = 1;
    }
    sp10[2] = 1;
    sp10[1] = 1;
    LoadStringIntoWindow(temp_v0, (void* )0x1D5, -1, -1);
    HuWinMesSpeedSet(temp_v0, 0);
    ShowTextWindow(temp_v0);

    while (HuWinStatGet(temp_v0) != 0) {
        HuPrcVSleep();
    }
    
    temp_s0 = func_800F6F14_MoveDoorsLuigiBoard(temp_v0, sp10);
    
    HideTextWindow(temp_v0);
    if (temp_s0 == 2) {
        D_800F7720_MoveDoorsLuigiBoard = 1;
    } else if (temp_s0 == 1) {
        temp_v0 = CreateTextWindow(80, 60, 15, 3);
        LoadStringIntoWindow(temp_v0, (void* )0x1D7, -1, -1);
        HuWinMesSpeedSet(temp_v0, 0);
        ShowTextWindow(temp_v0);
        sMBWinInputExec(temp_v0, D_800F7820_MoveDoorsLuigiBoard);
        HideTextWindow(temp_v0);
        GwCommon.boardWork[1] = 0;
    } else {
        MBCoinTakeCreate(D_800F7820_MoveDoorsLuigiBoard, -0x14);
        HuPrcSleep(30);
        GwCommon.boardWork[1] = 1;
        temp_v0 = CreateTextWindow(0x50, 0x3C, 0xD, 3);
        LoadStringIntoWindow(temp_v0, (void* )0x1D6, -1, -1);
        HuWinMesSpeedSet(temp_v0, 0);
        ShowTextWindow(temp_v0);
        sMBWinInputExec(temp_v0, D_800F7820_MoveDoorsLuigiBoard);
        HideTextWindow(temp_v0);
        MBMotionShiftSetQuick(D_800F7824_MoveDoorsLuigiBoard, 0, 0);
        MBPlayerVibrateSet(D_800F7820_MoveDoorsLuigiBoard, 1);
        PlaySound(0xE1);
        HuPrcSleep(15);
    }
    
    omSysExitReq = 1;
    
    while (1) {
        HuPrcVSleep();
    }
}

void func_800F744C_MoveDoorsLuigiBoard(void) {
    if (WipeStatGet() == 0) {
        func_800F76FC_MoveDoorsLuigiBoard();
        func_800F7630_MoveDoorsLuigiBoard();
        MBStatusClose();
        HuWinAllKill();
        if (D_800F7720_MoveDoorsLuigiBoard == 0) {
            omOvlReturnEx(1);
            return;
        }
        MBEventEnd();
        MBEventReturnCall(85, D_800F7720_MoveDoorsLuigiBoard);
    }
}

void func_800F74C8_MoveDoorsLuigiBoard(omObjData* arg0) {
    if (omSysExitReq != 0) {
        if (D_800F7720_MoveDoorsLuigiBoard != 0) {
            InitFadeOut(6, 8);
        } else {
            InitFadeOut(1, 16);
        }
        arg0->func_ptr = &func_800F744C_MoveDoorsLuigiBoard;
    }
}

void func_800F7528_MoveDoorsLuigiBoard(void) {
    MBModelInit();
    D_800F7824_MoveDoorsLuigiBoard = MBModelCreate(0x11, D_800F773C_MoveDoorsLuigiBoard);
    D_800F7824_MoveDoorsLuigiBoard->coords.x = D_800F7724_MoveDoorsLuigiBoard.x;
    D_800F7824_MoveDoorsLuigiBoard->coords.y = D_800F7724_MoveDoorsLuigiBoard.y;
    D_800F7824_MoveDoorsLuigiBoard->coords.z = D_800F7724_MoveDoorsLuigiBoard.z;
    MBMotionSet(D_800F7824_MoveDoorsLuigiBoard, 1, 2);
    D_800F7828_MoveDoorsLuigiBoard = MBModelCreate(MBPlayerModelNoGet(D_800F7820_MoveDoorsLuigiBoard), mbPlayerMotTbl[GwPlayer[D_800F7820_MoveDoorsLuigiBoard].character]);
    D_800F7828_MoveDoorsLuigiBoard->coords.x = D_800F7730_MoveDoorsLuigiBoard.x;
    D_800F7828_MoveDoorsLuigiBoard->coords.y = D_800F7730_MoveDoorsLuigiBoard.y;
    D_800F7828_MoveDoorsLuigiBoard->coords.z = D_800F7730_MoveDoorsLuigiBoard.z;
    MBVecDirGet(&D_800F7828_MoveDoorsLuigiBoard->coords, &D_800F7824_MoveDoorsLuigiBoard->coords, &D_800F7828_MoveDoorsLuigiBoard->rot);
    MBVecDirGet(&D_800F7824_MoveDoorsLuigiBoard->coords, &D_800F7828_MoveDoorsLuigiBoard->coords, &D_800F7824_MoveDoorsLuigiBoard->rot);
}

void func_800F7630_MoveDoorsLuigiBoard(void) {
    MBModelKill(D_800F7828_MoveDoorsLuigiBoard);
    MBModelKill(D_800F7824_MoveDoorsLuigiBoard);
}

void func_800F765C_MoveDoorsLuigiBoard(void) {
    omCameraInit(1);
    ScissorSet(0U, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0U, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(41);
}

void func_800F76FC_MoveDoorsLuigiBoard(void) {
    MBBackKill();
    MBBackClose();
}
