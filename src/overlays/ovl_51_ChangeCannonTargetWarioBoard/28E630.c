// Board scene on Wario's Battle Canyon: both armies turn their cannons to a new target.
#include "common.h"
#include "engine/process.h"
#include "28E630.h"

void changeCannonTargetWarioBoard_Main(void);
void changeCannonTargetWarioBoard_ModelInit(s32 armyNo);
void changeCannonTargetWarioBoard_BackInit(void);
void changeCannonTargetWarioBoard_ExitCheck(omObjData*);
void changeCannonTargetWarioBoard_ModelKill(void);
void changeCannonTargetWarioBoard_BackKill(void);
void sMBWinInputExec(s32 winId, s32 playerNo);
void changeCannonTargetWarioBoard_ExitWait(void);

extern u8 changeCannonTargetWarioBoard_PlayerNo; // the player of this scene
extern Vec3f changeCannonTargetWarioBoard_AimPosTbl[];
extern s32 changeCannonTargetWarioBoard_AimNoTbl[][2];
extern s32 changeCannonTargetWarioBoard_AimNoTbl2[];

Vec3f changeCannonTargetWarioBoard_BobOmbPos = { 0.0f, 0.0f, 1310.0f };

Vec3f changeCannonTargetWarioBoard_CannonPosTbl[] = { // place of the cannon of each army
    { 200.0f, 0.0f, 1050.0f },
    { -200.0f, 0.0f, 1050.0f },
};

Vec3f changeCannonTargetWarioBoard_AimPosTbl[] = { // the two points that a cannon can aim at
    { 0.0f, 0.0f, 800.0f },
    { 0.0f, 0.0f, 1300.0f },
};

s32 changeCannonTargetWarioBoard_AimNoTbl[][2] = { // which point army 0 aims at, by boardWork[15]
    { 0, 1 },
};

s32 changeCannonTargetWarioBoard_AimNoTbl2[] = { 1, 0, 0 }; // the same for army 1

// Overlay entry: sets up the scene.
void changeCannonTargetWarioBoard_OvlEntry(void) {
    changeCannonTargetWarioBoard_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    changeCannonTargetWarioBoard_BackInit();
    changeCannonTargetWarioBoard_ModelInit(1);
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(changeCannonTargetWarioBoard_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &changeCannonTargetWarioBoard_ExitCheck);
    SetFadeInTypeAndTime(4, 16);
}

// The scene itself: first one army turns its cannon, then the picture changes and the other one does the same.
void changeCannonTargetWarioBoard_Main(void) {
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
    sMBWinInputExec(windowID, changeCannonTargetWarioBoard_PlayerNo);
    HideTextWindow(windowID);
    PlaySound(0xC4);
    // boardWork[15] tells which way the cannons point now
    MBTweenTurnCreate(0, &changeCannonTargetWarioBoard_AimPosTbl[changeCannonTargetWarioBoard_AimNoTbl2[GwCommon.boardWork[15]]], 0x1E, changeCannonTargetWarioBoard_CannonModel);
    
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
    changeCannonTargetWarioBoard_ModelKill();
    MBBackKill();
    LoadBackgroundIndex(0x20);
    changeCannonTargetWarioBoard_ModelInit(0);
    SetFadeInTypeAndTime(0, 4);
    HuPrcSleep(4);
    windowID = CreateTextWindow(0x64, 0x50, 0xC, 3);
    LoadStringIntoWindow(windowID, (void* )0x1C5, -1, -1);
    HuWinMesSpeedSet(windowID, 0);
    ShowTextWindow(windowID);
    sMBWinInputExec(windowID, changeCannonTargetWarioBoard_PlayerNo);
    HideTextWindow(windowID);
    PlaySound(0xC4);
    MBTweenTurnCreate(0, &changeCannonTargetWarioBoard_AimPosTbl[changeCannonTargetWarioBoard_AimNoTbl[0][GwCommon.boardWork[15]]], 30, changeCannonTargetWarioBoard_CannonModel);
    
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

// Closes the scene after the fade out and returns to the board.
void changeCannonTargetWarioBoard_ExitWait(void) {
    if (WipeStatGet() == 0) {
        changeCannonTargetWarioBoard_BackKill();
        changeCannonTargetWarioBoard_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Starts the fade out when the scene has ended.
void changeCannonTargetWarioBoard_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(4, 16);
        obj->func_ptr = &changeCannonTargetWarioBoard_ExitWait;
    }
}

// Creates the cannon and the Bob-omb of one army, 0 or 1.
void changeCannonTargetWarioBoard_ModelInit(s32 armyNo) {
    s32 models[2];

    models[0] = 0xE;
    models[1] = 0xF;
    MBModelInit();
    changeCannonTargetWarioBoard_CannonModel = MBModelCreate(0x2E, NULL);
    changeCannonTargetWarioBoard_CannonModel->coords.x = changeCannonTargetWarioBoard_CannonPosTbl[armyNo].x;
    changeCannonTargetWarioBoard_CannonModel->coords.y = changeCannonTargetWarioBoard_CannonPosTbl[armyNo].y;
    changeCannonTargetWarioBoard_CannonModel->coords.z = changeCannonTargetWarioBoard_CannonPosTbl[armyNo].z;
    changeCannonTargetWarioBoard_BobOmbModel = MBModelCreate(models[armyNo], NULL);
    changeCannonTargetWarioBoard_BobOmbModel->coords.x = changeCannonTargetWarioBoard_BobOmbPos.x;
    changeCannonTargetWarioBoard_BobOmbModel->coords.y = changeCannonTargetWarioBoard_BobOmbPos.y;
    changeCannonTargetWarioBoard_BobOmbModel->coords.z = changeCannonTargetWarioBoard_BobOmbPos.z;
    MBVecDirGet(&changeCannonTargetWarioBoard_BobOmbModel->coords, &Hu3DCameraCur->pos, &changeCannonTargetWarioBoard_BobOmbModel->rot);
    MBVecDirGet(&changeCannonTargetWarioBoard_CannonModel->coords, &changeCannonTargetWarioBoard_AimPosTbl[changeCannonTargetWarioBoard_AimNoTbl[armyNo][(GwCommon.boardWork[15] + 1) & 1]], &changeCannonTargetWarioBoard_CannonModel->rot);
}

// Removes the models of the scene.
void changeCannonTargetWarioBoard_ModelKill(void) {
    MBModelKill(changeCannonTargetWarioBoard_BobOmbModel);
    MBModelKill(changeCannonTargetWarioBoard_CannonModel);
}

// Sets up the camera and loads the background picture.
void changeCannonTargetWarioBoard_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(0x1D);
}

// Removes the background picture.
void changeCannonTargetWarioBoard_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
