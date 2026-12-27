// Board scene of all boards: Koopa Troopa gives 10 coins for passing the start, and a larger prize to every tenth passer.
// boardWork[31] counts how often the start was passed.
#include "engine/process.h"
#include "29A400.h"

u8 koopaVisitEternalStar_CoinTbl[] = {10, 20, 30, 40, 50}; // coins for a normal passer and the 10th, 20th, 30th and 40th
s32 koopaVisitEternalStar_BackNoTbl[] = { // background picture of each board
    2, 9, 20, 29, 41, 49, 58, 71, 71, 101, 71
};

Vec3f koopaVisitEternalStar_KoopaPos = {-80.0f, 0.0f, 1310.0f};
Vec3f koopaVisitEternalStar_PlayerPos = {80.0f, 0.0f, 1520.0f};

s32 koopaVisitEternalStar_MotionsMario[] = { // motion files: how many, then their numbers
    0x00000001, 0x00010039,
};

s32 koopaVisitEternalStar_MotionsLuigi[] = {
    0x00000001, 0x00020039
};

s32 koopaVisitEternalStar_MotionsPeach[] = {
    0x00000001, 0x00060039
};

s32 koopaVisitEternalStar_MotionsYoshi[] = {
    0x00000001, 0x00030039,
};

s32 koopaVisitEternalStar_MotionsWario[] = {
    0x00000001, 0x00040039
};

s32 koopaVisitEternalStar_MotionsDK[] = {
    0x00000001, 0x00050039
};

s32* koopaVisitEternalStar_PlayerMotions[] = { // the motion files of each character
    koopaVisitEternalStar_MotionsMario,
    koopaVisitEternalStar_MotionsLuigi,
    koopaVisitEternalStar_MotionsPeach,
    koopaVisitEternalStar_MotionsYoshi,
    koopaVisitEternalStar_MotionsWario,
    koopaVisitEternalStar_MotionsDK
};

void sMBWinInputExec(s32 winId, s32 playerNo);

// Overlay entry: sets up the scene.
void koopaVisitEternalStar_OvlEntry(void) {
    koopaVisitEternalStar_BoardNo = GwSystem.curBoardIndex;
    koopaVisitEternalStar_PlayerNo = GwSystem.curPlayerIndex;
    if (GwCommon.boardWork[31] % 10 == 0) {
        koopaVisitEternalStar_PrizeNo = GwCommon.boardWork[31] / 10;
        if (koopaVisitEternalStar_PrizeNo >= 5) {
            koopaVisitEternalStar_PrizeNo = 4;
        }
    } else {
        koopaVisitEternalStar_PrizeNo = 0;
    }
    omInitObjMan(0x32, 0xA);
    koopaVisitEternalStar_BackInit();
    koopaVisitEternalStar_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(&koopaVisitEternalStar_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &koopaVisitEternalStar_ExitCheck);
    SetFadeInTypeAndTime(1, 0x10);
}

// The scene itself: Koopa gives the coins.
void koopaVisitEternalStar_Main(void) {
    char countText[8];
    char coinText[8];
    s16 win;
    
    MBMusicFadeDown();
    HuPrcSleep(0x1A);
    if (GwCommon.boardWork[31] % 10 == 0) {
        win = CreateTextWindow(0x32, 0x32, 0xF, 4);
        sprintf(countText, "%d", GwCommon.boardWork[31]);
        sprintf(coinText, "%d", koopaVisitEternalStar_CoinTbl[koopaVisitEternalStar_PrizeNo]);
        HuWinInsertMesSet(win, countText, 0);
        HuWinInsertMesSet(win, coinText, 1);
        LoadStringIntoWindow(win, (void*)0x17A, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x432);
        sMBWinInputExec(win, koopaVisitEternalStar_PlayerNo);
        HideTextWindow(win);
    } else {
        win = CreateTextWindow(0x50, 0x3C, 0xC, 3);
        LoadStringIntoWindow(win, (void*)0x239, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x432);
        sMBWinInputExec(win, koopaVisitEternalStar_PlayerNo);
        HideTextWindow(win);
    }
    
    MBVecDirGet(&koopaVisitEternalStar_PlayerModel->coords, &Hu3DCameraCur->pos, &koopaVisitEternalStar_PlayerModel->rot);
    MBMotionShiftSetQuick(koopaVisitEternalStar_PlayerModel, 0, 0);
    CharFXPlay(0x451, GwPlayer[koopaVisitEternalStar_PlayerNo].character);
    MBCoinTakeCreate(koopaVisitEternalStar_PlayerNo, koopaVisitEternalStar_CoinTbl[koopaVisitEternalStar_PrizeNo]);
    HuPrcSleep(0x28);
    omSysExitReq = 1;
    
    while (1) {
       HuPrcVSleep(); 
    }
}

// Closes the scene after the fade out and returns to the board.
void koopaVisitEternalStar_ExitWait(void) {
    if (WipeStatGet() == 0) {
        koopaVisitEternalStar_BackKill();
        koopaVisitEternalStar_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Starts the fade out when the scene has ended.
void koopaVisitEternalStar_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(1, 0x10);
        obj->func_ptr = &koopaVisitEternalStar_ExitWait;
    }
}

// Creates the models of the scene.
void koopaVisitEternalStar_ModelInit(void) {
    MBModelInit();
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        koopaVisitEternalStar_KoopaModel = MBModelCreate(8, NULL);
        MBFlagCreate(*koopaVisitEternalStar_KoopaModel->omObj1->model);
    } else {
        koopaVisitEternalStar_KoopaModel = MBModelCreate(0x83, NULL);
    }

    koopaVisitEternalStar_KoopaModel->coords.x = koopaVisitEternalStar_KoopaPos.x;
    koopaVisitEternalStar_KoopaModel->coords.y = koopaVisitEternalStar_KoopaPos.y;
    koopaVisitEternalStar_KoopaModel->coords.z = koopaVisitEternalStar_KoopaPos.z;
    koopaVisitEternalStar_PlayerModel = MBModelCreate(MBPlayerModelNoGet(koopaVisitEternalStar_PlayerNo), koopaVisitEternalStar_PlayerMotions[GwPlayer[koopaVisitEternalStar_PlayerNo].character]);
    koopaVisitEternalStar_PlayerModel->coords.x = koopaVisitEternalStar_PlayerPos.x;
    koopaVisitEternalStar_PlayerModel->coords.y = koopaVisitEternalStar_PlayerPos.y;
    koopaVisitEternalStar_PlayerModel->coords.z = koopaVisitEternalStar_PlayerPos.z;
    HuCharFaceMotionLoad(*koopaVisitEternalStar_PlayerModel->omObj1->model, GwPlayer[koopaVisitEternalStar_PlayerNo].character, 0x80);
    MBVecDirGet(&koopaVisitEternalStar_KoopaModel->coords, &koopaVisitEternalStar_PlayerModel->coords, &koopaVisitEternalStar_KoopaModel->rot);
    MBVecDirGet(&koopaVisitEternalStar_PlayerModel->coords, &koopaVisitEternalStar_KoopaModel->coords, &koopaVisitEternalStar_PlayerModel->rot);
}

// Removes the models of the scene.
void koopaVisitEternalStar_ModelKill(void) {
    MBModelKill(koopaVisitEternalStar_KoopaModel);
    MBModelKill(koopaVisitEternalStar_PlayerModel);
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        MBCameraProcKill();
    }
}

// Sets up the camera and loads the background picture.
void koopaVisitEternalStar_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(koopaVisitEternalStar_BackNoTbl[koopaVisitEternalStar_BoardNo]);
}

// Removes the background picture.
void koopaVisitEternalStar_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
