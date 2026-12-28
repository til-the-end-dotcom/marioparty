#include "engine/process.h"
#include "28E030.h"

Vec3f D_800F6B20_LoadCannonWarioBoard = {-80.0f, 0.0f, 1310.0f};
Vec3f D_800F6B2C_LoadCannonWarioBoard = {80.0f, 0.0f, 1520.0f};
Vec3f D_800F6B38_LoadCannonWarioBoard = {35.0f, 0.0f, 1450.0f};
Vec3f D_800F6B44_LoadCannonWarioBoard = {120.0f, 0.0f, 1575.0f};
Vec3f D_800F6B50_LoadCannonWarioBoard = {55.0f, 0.0f, 1475.0f};
Vec3f D_800F6B5C_LoadCannonWarioBoard = {100.0f, 0.0f, 1555.0f};
Vec3f D_800F6B68_LoadCannonWarioBoard = {400.0f, 0.0f, 1940.0f};

s32 D_800F6B74_LoadCannonWarioBoard[] = {0x00000002, 0x00010000, 0x00010063};
s32 D_800F6B80_LoadCannonWarioBoard[] = {0x00000002, 0x00020000, 0x00020063};
s32 D_800F6B8C_LoadCannonWarioBoard[] = {0x00000002, 0x00060000, 0x00060063};
s32 D_800F6B98_LoadCannonWarioBoard[] = {0x00000002, 0x00030000, 0x00030063};
s32 D_800F6BA4_LoadCannonWarioBoard[] = {0x00000002, 0x00040000, 0x00040063};
s32 D_800F6BB0_LoadCannonWarioBoard[] = {0x00000002, 0x00050000, 0x00050063};

s32* D_800F6BBC_LoadCannonWarioBoard[] = {D_800F6B74_LoadCannonWarioBoard, D_800F6B80_LoadCannonWarioBoard, D_800F6B8C_LoadCannonWarioBoard, D_800F6B98_LoadCannonWarioBoard, D_800F6BA4_LoadCannonWarioBoard, D_800F6BB0_LoadCannonWarioBoard};

void func_800F65E0_LoadCannonWarioBoard(void) {
    D_800F6BE0_LoadCannonWarioBoard = GwSystem.curPlayerIndex;
    omInitObjMan(0x32, 0xA);
    func_800F6A54_LoadCannonWarioBoard();
    func_800F6918_LoadCannonWarioBoard();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(&func_800F66B4_LoadCannonWarioBoard, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &func_800F68F4_LoadCannonWarioBoard);
    SetFadeInTypeAndTime(1, 16);
}


void func_800F66B4_LoadCannonWarioBoard(void) {
    s32 temp_s1;

    MBMusicFadeDown();
    HuPrcSleep(16);
    PlaySound(0xBF);
    HuPrcSleep(10);
    temp_s1 = CreateTextWindow(100, 80, 10, 4);

    LoadStringIntoWindow(temp_s1, (void* )0x1CC, -1, -1);
    HuWinMesSpeedSet(temp_s1, 0);
    ShowTextWindow(temp_s1);
    sMBWinInputExec(temp_s1, D_800F6BE0_LoadCannonWarioBoard);
    HideTextWindow(temp_s1);
    MBTweenMoveCreate(0, &D_800F6B38_LoadCannonWarioBoard, 20, D_800F6BE4_LoadCannonWarioBoard);
    HuPrcSleep(20);
    PlaySound(0xC2);
    PlaySound(0x145);
    MBPlayerVibrateSet(D_800F6BE0_LoadCannonWarioBoard, 1);
    MBMotionShiftSetQuick(D_800F6BE8_LoadCannonWarioBoard, 1, 2);
    MBTweenMoveCreate(0, &D_800F6B44_LoadCannonWarioBoard, 5, D_800F6BE8_LoadCannonWarioBoard);
    HuPrcSleep(20);
    MBTweenMoveCreate(0, &D_800F6B50_LoadCannonWarioBoard, 5, D_800F6BE4_LoadCannonWarioBoard);
    MBTweenMoveCreate(0, &D_800F6B5C_LoadCannonWarioBoard, 5, D_800F6BE8_LoadCannonWarioBoard);
    HuPrcSleep(4);
    PlaySound(0xC2);
    PlaySound(0x145);
    MBPlayerVibrateSet(D_800F6BE0_LoadCannonWarioBoard, 1);
    MBTweenMoveCreate(0, &D_800F6B68_LoadCannonWarioBoard, 20, D_800F6BE8_LoadCannonWarioBoard);
    HuPrcSleep(5);
    MBTweenMoveCreate(0, &D_800F6B5C_LoadCannonWarioBoard, 20, D_800F6BE4_LoadCannonWarioBoard);
    HuPrcSleep(5);
    InitFadeOut(1, 8);
    HuPrcSleep(20);
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();        
    }
}

void func_800F68A8_LoadCannonWarioBoard(void) {
    if (WipeStatGet() == 0) {
        func_800F6AF4_LoadCannonWarioBoard();
        func_800F6A28_LoadCannonWarioBoard();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

void func_800F68F4_LoadCannonWarioBoard(omObjData* arg0) {
    if (omSysExitReq != 0) {
        arg0->func_ptr = &func_800F68A8_LoadCannonWarioBoard;
    }
}

void func_800F6918_LoadCannonWarioBoard(void) {
    s32 sp18[2] = { 0xE, 0xF };

    MBModelInit();
    D_800F6BE4_LoadCannonWarioBoard = MBModelCreate(sp18[GwCommon.boardWork[0]], NULL);
    D_800F6BE4_LoadCannonWarioBoard->coords.x = D_800F6B20_LoadCannonWarioBoard.x;
    D_800F6BE4_LoadCannonWarioBoard->coords.y = D_800F6B20_LoadCannonWarioBoard.y;
    D_800F6BE4_LoadCannonWarioBoard->coords.z = D_800F6B20_LoadCannonWarioBoard.z;
    D_800F6BE8_LoadCannonWarioBoard = MBModelCreate(MBPlayerModelNoGet(D_800F6BE0_LoadCannonWarioBoard), D_800F6BBC_LoadCannonWarioBoard[GwPlayer[D_800F6BE0_LoadCannonWarioBoard].character]);
    D_800F6BE8_LoadCannonWarioBoard->coords.x = D_800F6B2C_LoadCannonWarioBoard.x;
    D_800F6BE8_LoadCannonWarioBoard->coords.y = D_800F6B2C_LoadCannonWarioBoard.y;
    D_800F6BE8_LoadCannonWarioBoard->coords.z = D_800F6B2C_LoadCannonWarioBoard.z;
    MBVecDirGet(&D_800F6BE8_LoadCannonWarioBoard->coords, &D_800F6BE4_LoadCannonWarioBoard->coords, &D_800F6BE8_LoadCannonWarioBoard->rot);
    MBVecDirGet(&D_800F6BE4_LoadCannonWarioBoard->coords, &D_800F6BE8_LoadCannonWarioBoard->coords, &D_800F6BE4_LoadCannonWarioBoard->rot);
}

void func_800F6A28_LoadCannonWarioBoard(void) {
    MBModelKill(D_800F6BE8_LoadCannonWarioBoard);
    MBModelKill(D_800F6BE4_LoadCannonWarioBoard);
}

void func_800F6A54_LoadCannonWarioBoard(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(29);
}

void func_800F6AF4_LoadCannonWarioBoard(void) {
    MBBackKill();
    MBBackClose();
}
