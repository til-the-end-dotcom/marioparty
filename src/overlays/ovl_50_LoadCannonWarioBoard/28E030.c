// Board scene on Wario's Battle Canyon: a Bob-omb pushes the player into the cannon.
#include "engine/process.h"
#include "28E030.h"

Vec3f loadCannonWarioBoard_BobOmbPos = {-80.0f, 0.0f, 1310.0f};
Vec3f loadCannonWarioBoard_PlayerPos = {80.0f, 0.0f, 1520.0f};
Vec3f loadCannonWarioBoard_BobOmbPushPos = {35.0f, 0.0f, 1450.0f};
Vec3f loadCannonWarioBoard_PlayerPushPos = {120.0f, 0.0f, 1575.0f};
Vec3f loadCannonWarioBoard_BobOmbPushPos2 = {55.0f, 0.0f, 1475.0f};
Vec3f loadCannonWarioBoard_PlayerPushPos2 = {100.0f, 0.0f, 1555.0f}; // the second push. The Bob-omb goes on to this point too
Vec3f loadCannonWarioBoard_PlayerLeavePos = {400.0f, 0.0f, 1940.0f};

s32 loadCannonWarioBoard_MotionsMario[] = {0x00000002, 0x00010000, 0x00010063}; // motion files: how many, then their numbers
s32 loadCannonWarioBoard_MotionsLuigi[] = {0x00000002, 0x00020000, 0x00020063};
s32 loadCannonWarioBoard_MotionsPeach[] = {0x00000002, 0x00060000, 0x00060063};
s32 loadCannonWarioBoard_MotionsYoshi[] = {0x00000002, 0x00030000, 0x00030063};
s32 loadCannonWarioBoard_MotionsWario[] = {0x00000002, 0x00040000, 0x00040063};
s32 loadCannonWarioBoard_MotionsDK[] = {0x00000002, 0x00050000, 0x00050063};

// the motion files of each character
s32* loadCannonWarioBoard_PlayerMotions[] = {loadCannonWarioBoard_MotionsMario, loadCannonWarioBoard_MotionsLuigi, loadCannonWarioBoard_MotionsPeach, loadCannonWarioBoard_MotionsYoshi, loadCannonWarioBoard_MotionsWario, loadCannonWarioBoard_MotionsDK};

// Overlay entry: sets up the scene.
void loadCannonWarioBoard_OvlEntry(void) {
    loadCannonWarioBoard_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(0x32, 0xA);
    loadCannonWarioBoard_BackInit();
    loadCannonWarioBoard_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(&loadCannonWarioBoard_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &loadCannonWarioBoard_ExitCheck);
    SetFadeInTypeAndTime(1, 16);
}

// The scene itself: the Bob-omb pushes the player twice, and the second push sends the player off to the side.
void loadCannonWarioBoard_Main(void) {
    s32 win;

    MBMusicFadeDown();
    HuPrcSleep(16);
    PlaySound(0xBF);
    HuPrcSleep(10);
    win = CreateTextWindow(100, 80, 10, 4);

    LoadStringIntoWindow(win, (void* )0x1CC, -1, -1);
    HuWinMesSpeedSet(win, 0);
    ShowTextWindow(win);
    sMBWinInputExec(win, loadCannonWarioBoard_PlayerNo);
    HideTextWindow(win);
    MBTweenMoveCreate(0, &loadCannonWarioBoard_BobOmbPushPos, 20, loadCannonWarioBoard_BobOmbModel);
    HuPrcSleep(20);
    PlaySound(0xC2);
    PlaySound(0x145);
    MBPlayerVibrateSet(loadCannonWarioBoard_PlayerNo, 1);
    MBMotionShiftSetQuick(loadCannonWarioBoard_PlayerModel, 1, 2);
    MBTweenMoveCreate(0, &loadCannonWarioBoard_PlayerPushPos, 5, loadCannonWarioBoard_PlayerModel);
    HuPrcSleep(20);
    MBTweenMoveCreate(0, &loadCannonWarioBoard_BobOmbPushPos2, 5, loadCannonWarioBoard_BobOmbModel);
    MBTweenMoveCreate(0, &loadCannonWarioBoard_PlayerPushPos2, 5, loadCannonWarioBoard_PlayerModel);
    HuPrcSleep(4);
    PlaySound(0xC2);
    PlaySound(0x145);
    MBPlayerVibrateSet(loadCannonWarioBoard_PlayerNo, 1);
    MBTweenMoveCreate(0, &loadCannonWarioBoard_PlayerLeavePos, 20, loadCannonWarioBoard_PlayerModel);
    HuPrcSleep(5);
    MBTweenMoveCreate(0, &loadCannonWarioBoard_PlayerPushPos2, 20, loadCannonWarioBoard_BobOmbModel);
    HuPrcSleep(5);
    InitFadeOut(1, 8);
    HuPrcSleep(20);
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();        
    }
}

// Closes the scene after the fade out and returns to the board.
void loadCannonWarioBoard_ExitWait(void) {
    if (WipeStatGet() == 0) {
        loadCannonWarioBoard_BackKill();
        loadCannonWarioBoard_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Waits for the end of the scene. The fade out has already started then.
void loadCannonWarioBoard_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        obj->func_ptr = &loadCannonWarioBoard_ExitWait;
    }
}

// Creates the models of the scene.
void loadCannonWarioBoard_ModelInit(void) {
    s32 models[2] = { 0xE, 0xF };

    MBModelInit();
    // boardWork[0] tells which of the two armies this is
    loadCannonWarioBoard_BobOmbModel = MBModelCreate(models[GwCommon.boardWork[0]], NULL);
    loadCannonWarioBoard_BobOmbModel->coords.x = loadCannonWarioBoard_BobOmbPos.x;
    loadCannonWarioBoard_BobOmbModel->coords.y = loadCannonWarioBoard_BobOmbPos.y;
    loadCannonWarioBoard_BobOmbModel->coords.z = loadCannonWarioBoard_BobOmbPos.z;
    loadCannonWarioBoard_PlayerModel = MBModelCreate(MBPlayerModelNoGet(loadCannonWarioBoard_PlayerNo), loadCannonWarioBoard_PlayerMotions[GwPlayer[loadCannonWarioBoard_PlayerNo].character]);
    loadCannonWarioBoard_PlayerModel->coords.x = loadCannonWarioBoard_PlayerPos.x;
    loadCannonWarioBoard_PlayerModel->coords.y = loadCannonWarioBoard_PlayerPos.y;
    loadCannonWarioBoard_PlayerModel->coords.z = loadCannonWarioBoard_PlayerPos.z;
    MBVecDirGet(&loadCannonWarioBoard_PlayerModel->coords, &loadCannonWarioBoard_BobOmbModel->coords, &loadCannonWarioBoard_PlayerModel->rot);
    MBVecDirGet(&loadCannonWarioBoard_BobOmbModel->coords, &loadCannonWarioBoard_PlayerModel->coords, &loadCannonWarioBoard_BobOmbModel->rot);
}

// Removes the models of the scene.
void loadCannonWarioBoard_ModelKill(void) {
    MBModelKill(loadCannonWarioBoard_PlayerModel);
    MBModelKill(loadCannonWarioBoard_BobOmbModel);
}

// Sets up the camera and loads the background picture.
void loadCannonWarioBoard_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(29);
}

// Removes the background picture.
void loadCannonWarioBoard_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
