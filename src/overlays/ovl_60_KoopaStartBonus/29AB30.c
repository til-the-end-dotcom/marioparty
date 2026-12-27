// Board scene of all boards: Koopa Troopa drops in, gives a bonus of 20 coins and walks away.
#include "engine/process.h"
#include "29AB30.h"

extern s32 koopaStartBonus_KoopaMotions[];
extern s32 koopaStartBonus_BackNoTbl[];
extern Vec3f koopaStartBonus_KoopaPosTbl[];
extern Vec3f koopaStartBonus_PlayerPosTbl[];
extern s32* koopaStartBonus_PlayerMotions[];

void sMBWinInputExec(s32 winId, s32 playerNo);

// Overlay entry: sets up the scene.
void koopaStartBonus_OvlEntry(void) {
    koopaStartBonus_BoardNo = GwSystem.curBoardIndex;
    koopaStartBonus_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(0x32, 0xA);
    koopaStartBonus_BackInit();
    koopaStartBonus_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(&koopaStartBonus_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &koopaStartBonus_ExitCheck);
    SetFadeInTypeAndTime(1, 0x10);
}

// The scene itself.
void koopaStartBonus_Main(void) {
    s16 winId;

    MBMusicFadeDown();
    HuPrcSleep(26);
    MBModelVelYZSet(koopaStartBonus_KoopaModel, 0, -3.0f);
    MBModelJumpWait(koopaStartBonus_KoopaModel);
    PlaySound(117);
    HuPrcSleep(10);
    winId = CreateTextWindow(80, 60, 12, 3);
    LoadStringIntoWindow(winId, (void*)382, -1, -1);
    HuWinMesSpeedSet(winId, 0);
    ShowTextWindow(winId);
    PlaySound(0x432);
    sMBWinInputExec(winId, koopaStartBonus_PlayerNo);
    HideTextWindow(winId);
    MBVecDirGet(&koopaStartBonus_PlayerModel->coords , &Hu3DCameraCur->pos, &koopaStartBonus_PlayerModel->rot );
    MBMotionShiftSetQuick(koopaStartBonus_PlayerModel, 0, 0);
    CharFXPlay(0x451, GwPlayer[koopaStartBonus_PlayerNo].character);
    MBCoinTakeCreate(koopaStartBonus_PlayerNo, 20);
    HuPrcSleep(40);
    MBMotionSet(koopaStartBonus_PlayerModel, 1, 2);
    MBTweenTurnCreate(0, &koopaStartBonus_KoopaModel->coords, 10, koopaStartBonus_PlayerModel);
    HuPrcSleep(10);
    MBMotionShiftSetQuick(koopaStartBonus_PlayerModel, -1, 2);
    winId = CreateTextWindow(100, 60, 14, 3);
    LoadStringIntoWindow(winId, (void*)383, -1, -1);
    HuWinMesSpeedSet(winId, 0);
    ShowTextWindow(winId);
    PlaySound(0x432);
    sMBWinInputExec(winId, koopaStartBonus_PlayerNo);
    HideTextWindow(winId);
    MBMotionShiftSetQuick(koopaStartBonus_KoopaModel, 2, 2);
    MBTweenTurnCreate(0, &koopaStartBonus_KoopaLeavePos, 10, koopaStartBonus_KoopaModel);
    PlaySound(85);
    HuPrcSleep(10);
    MBTweenMoveCreate(0, &koopaStartBonus_KoopaLeavePos, 20, koopaStartBonus_KoopaModel);
    PlaySound(85);
    HuPrcSleep(20);
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Closes the scene after the fade out and returns to the board.
void koopaStartBonus_ExitWait(void) {
    if (WipeStatGet() == 0) {
        koopaStartBonus_BackKill();
        koopaStartBonus_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Starts the fade out when the scene has ended.
void koopaStartBonus_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(1, 16);
        obj->func_ptr = &koopaStartBonus_ExitWait;
    }
}

// Creates the models of the scene.
void koopaStartBonus_ModelInit(void) {
    MBModelInit();
    koopaStartBonus_KoopaModel = MBModelCreate(8, &koopaStartBonus_KoopaMotions);
    koopaStartBonus_KoopaModel->coords.x = koopaStartBonus_KoopaPosTbl[koopaStartBonus_BoardNo].x;
    koopaStartBonus_KoopaModel->coords.y = koopaStartBonus_KoopaPosTbl[koopaStartBonus_BoardNo].y;
    koopaStartBonus_KoopaModel->coords.z = koopaStartBonus_KoopaPosTbl[koopaStartBonus_BoardNo].z;
    koopaStartBonus_KoopaModel->height = 1000.0f;
    MBFlagCreate(*koopaStartBonus_KoopaModel->omObj1->model);
    koopaStartBonus_PlayerModel = MBModelCreate(MBPlayerModelNoGet(koopaStartBonus_PlayerNo), koopaStartBonus_PlayerMotions[GwPlayer[koopaStartBonus_PlayerNo].character]);
    koopaStartBonus_PlayerModel->coords.x = koopaStartBonus_PlayerPosTbl[koopaStartBonus_BoardNo].x;
    koopaStartBonus_PlayerModel->coords.y = koopaStartBonus_PlayerPosTbl[koopaStartBonus_BoardNo].y;
    koopaStartBonus_PlayerModel->coords.z = koopaStartBonus_PlayerPosTbl[koopaStartBonus_BoardNo].z;
    HuCharFaceMotionLoad(*koopaStartBonus_PlayerModel->omObj1->model, GwPlayer[koopaStartBonus_PlayerNo].character, 0x80);
    MBVecDirGet(&koopaStartBonus_KoopaModel->coords, &koopaStartBonus_PlayerModel->coords, &koopaStartBonus_KoopaModel->rot);
    MBVecDirGet(&koopaStartBonus_PlayerModel->coords, &koopaStartBonus_KoopaModel->coords, &koopaStartBonus_PlayerModel->rot);
}

// Removes the models of the scene.
void koopaStartBonus_ModelKill(void) {
    MBModelKill((Object*) koopaStartBonus_KoopaModel);
    MBModelKill((Object*) koopaStartBonus_PlayerModel);
    MBCameraProcKill();
}

// Sets up the camera and loads the background picture.
void koopaStartBonus_BackInit(void) {
    s32 backNo;

    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    switch (koopaStartBonus_BoardNo) {
    case 1:
        if (GwPlayer[koopaStartBonus_PlayerNo].cur_chain == 2) {
            backNo = 12;
        } else {
            backNo = 9;
        }
        break;
    case 3:
        switch (GwPlayer[koopaStartBonus_PlayerNo].cur_chain) {
        case 2:
            backNo = 29;
            break;
        case 3:
            backNo = 33;
            break;
        case 8:
            backNo = 31;
            break;
        case 1:
            backNo = 32;
            break;
        case 0:
        default:
            backNo = 30;
            break;
        }
        break;
    default:
        backNo = koopaStartBonus_BackNoTbl[koopaStartBonus_BoardNo];
    }
    LoadBackgroundIndex(backNo);
}

// Removes the background picture.
void koopaStartBonus_BackKill(void) {
    MBBackKill();
    MBBackClose();
}

// background picture of each board
s32 koopaStartBonus_BackNoTbl[] = {0x00000002, 0x00000009, 0x00000014, 0x0000001D, 0x00000029, 0x00000031, 0x0000003A, 0x00000047};

Vec3f koopaStartBonus_KoopaPosTbl[] = { // place of Koopa on each board
    {-80.0f, 0.0f, 1310.0f},
    {-80.0f, 0.0f, 1310.0f},
    {-80.0f, 0.0f, 1310.0f},
    {-80.0f, 0.0f, 1310.0f},
    {-80.0f, 0.0f, 1310.0f},
    {-80.0f, 0.0f, 1310.0f},
    {-80.0f, 0.0f, 1310.0f},
    {-80.0f, 0.0f, 1310.0f}
};

Vec3f koopaStartBonus_PlayerPosTbl[] = { // place of the player on each board
    {80.0f, 0.0f, 1520.0f},
    {80.0f, 0.0f, 1520.0f},
    {80.0f, 0.0f, 1520.0f},
    {80.0f, 0.0f, 1520.0f},
    {80.0f, 0.0f, 1520.0f},
    {80.0f, 0.0f, 1520.0f},
    {80.0f, 0.0f, 1520.0f},
    {80.0f, 0.0f, 1520.0f},
};

Vec3f koopaStartBonus_KoopaLeavePos = {-500.0f, 0.0f, 1310.0f};

s32 koopaStartBonus_MotionsMario[] = { 0x00000002, 0x00010039, 0x00010001 }; // motion files: how many, then their numbers
s32 koopaStartBonus_MotionsLuigi[] = { 0x00000002, 0x00020039, 0x00020001 };
s32 koopaStartBonus_MotionsPeach[] = { 0x00000002, 0x00060039, 0x00060001 };
s32 koopaStartBonus_MotionsYoshi[] = { 0x00000002, 0x00030039, 0x00030001 };
s32 koopaStartBonus_MotionsWario[] = { 0x00000002, 0x00040039, 0x00040001 };
s32 koopaStartBonus_MotionsDK[] = { 0x00000002, 0x00050039, 0x00050001 };

// the motion files of each character
s32* koopaStartBonus_PlayerMotions[] = { koopaStartBonus_MotionsMario, koopaStartBonus_MotionsLuigi, koopaStartBonus_MotionsPeach, koopaStartBonus_MotionsYoshi, koopaStartBonus_MotionsWario, koopaStartBonus_MotionsDK };

s32 koopaStartBonus_KoopaMotions[] = { 0x00000003, 0x000A0072, 0x000A0073, 0x000A0074, 0x00000000 };