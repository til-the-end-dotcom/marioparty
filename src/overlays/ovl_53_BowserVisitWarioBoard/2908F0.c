// Board scene on Wario's Battle Canyon: Bowser takes 20 coins and blows the player away with the "Bowser Cannon".
#include "common.h"
#include "2908F0.h"

extern Vec3f bowserVisitWarioBoard_BowserPos;
extern Vec3f bowserVisitWarioBoard_PlayerPos;
extern s32 bowserVisitWarioBoard_BowserMotions[];
extern s32 bowserVisitWarioBoard_PlayerMotions[];
extern Object* bowserVisitWarioBoard_BowserModel;
extern Object* bowserVisitWarioBoard_PlayerModel;

extern s32 bowserVisitWarioBoard_MotionsMario[];
extern s32 bowserVisitWarioBoard_MotionsLuigi[];
extern s32 bowserVisitWarioBoard_MotionsPeach[];
extern s32 bowserVisitWarioBoard_MotionsYoshi[];
extern s32 bowserVisitWarioBoard_MotionsWario[];
extern s32 bowserVisitWarioBoard_MotionsDK[];

Vec3f bowserVisitWarioBoard_BowserPos = { -115.0f, 0.0f, 1120.0f };
Vec3f bowserVisitWarioBoard_PlayerPos = { 115.0f, 0.0f, 1520.0f };
Vec3f bowserVisitWarioBoard_PlayerFlyPos = { 500.0f, 0.0f, 1520.0f };
Vec3f bowserVisitWarioBoard_PlayerLookPos = { 345.0f, 0.0f, 1920.0f }; // the player turns to this point, away from Bowser
s32 bowserVisitWarioBoard_MotionsMario[] = { 4, 0x10000, 0x10001, 0x10049, 0x1003E }; // motion files: how many, then their numbers
s32 bowserVisitWarioBoard_MotionsLuigi[] = { 4, 0x20000, 0x20001, 0x20049, 0x2003E };
s32 bowserVisitWarioBoard_MotionsPeach[] = { 4, 0x60000, 0x60001, 0x60049, 0x6003E };
s32 bowserVisitWarioBoard_MotionsYoshi[] = { 4, 0x30000, 0x30001, 0x30049, 0x3003E };
s32 bowserVisitWarioBoard_MotionsWario[] = { 4, 0x40000, 0x40001, 0x40049, 0x4003E };
s32 bowserVisitWarioBoard_MotionsDK[] = { 4, 0x50000, 0x50001, 0x50049, 0x5003E };

s32 bowserVisitWarioBoard_PlayerMotions[] = { // the motion files of each character
    (s32) bowserVisitWarioBoard_MotionsMario, (s32) bowserVisitWarioBoard_MotionsLuigi,
    (s32) bowserVisitWarioBoard_MotionsPeach, (s32) bowserVisitWarioBoard_MotionsYoshi,
    (s32) bowserVisitWarioBoard_MotionsWario, (s32) bowserVisitWarioBoard_MotionsDK,
};

s32 bowserVisitWarioBoard_BowserMotions[] = { 3, 0xA0068, 0xA006B, 0xA006A };

// Overlay entry: sets up the scene.
void bowserVisitWarioBoard_OvlEntry(void) {
    bowserVisitWarioBoard_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    bowserVisitWarioBoard_BackInit();
    bowserVisitWarioBoard_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(bowserVisitWarioBoard_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, bowserVisitWarioBoard_ExitCheck);
    PlayMusic(0x12);
    SetFadeInTypeAndTime(3, 0x10);
}

// The scene itself: Bowser takes the coins, makes the player look away and sends the player flying.
void bowserVisitWarioBoard_Main(void) {
    char text[8];
    s32 window;
    s32 i;

    HuPrcSleep(16);
    PlaySound(0x46A);
    HuPrcSleep(10);
    if (GwPlayer[bowserVisitWarioBoard_PlayerNo].coins == 0) {
        window = CreateTextWindow(60, 40, 17, 4);
        LoadStringIntoWindow(window, (void *) 0x1D1, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        sMBWinInputExec(window, bowserVisitWarioBoard_PlayerNo);
        HideTextWindow(window);
    } else {
        if (GwPlayer[bowserVisitWarioBoard_PlayerNo].coins < 20) {
            window = CreateTextWindow(60, 40, 17, 4);
            sprintf(text, "%d", GwPlayer[bowserVisitWarioBoard_PlayerNo].coins);
            HuWinInsertMesSet(window, text, 0);
            LoadStringIntoWindow(window, (void *) 0x1D0, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            sMBWinInputExec(window, bowserVisitWarioBoard_PlayerNo);
            HideTextWindow(window);
            MBMotionShiftSetQuick(bowserVisitWarioBoard_PlayerModel, 3, 0);
            MBCoinTakeCreate(bowserVisitWarioBoard_PlayerNo, -GwPlayer[bowserVisitWarioBoard_PlayerNo].coins);
        } else {
            window = CreateTextWindow(60, 40, 17, 4);
            LoadStringIntoWindow(window, (void *) 0x1CF, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            sMBWinInputExec(window, bowserVisitWarioBoard_PlayerNo);
            HideTextWindow(window);
            MBMotionShiftSetQuick(bowserVisitWarioBoard_PlayerModel, 3, 0);
            MBCoinTakeCreate(bowserVisitWarioBoard_PlayerNo, -20);
        }
        MBPlayerVibrateSet(bowserVisitWarioBoard_PlayerNo, 5);
        HuPrcSleep(30);
    }
    window = CreateTextWindow(60, 60, 18, 2);
    LoadStringIntoWindow(window, (void *) 0x1D2, -1, -1);
    HuWinMesSpeedSet(window, 0);
    ShowTextWindow(window);
    sMBWinInputExec(window, bowserVisitWarioBoard_PlayerNo);
    HideTextWindow(window);
    MBMotionShiftSetQuick(bowserVisitWarioBoard_PlayerModel, 1, 0);
    MBTweenTurnCreate(0, &bowserVisitWarioBoard_PlayerLookPos, 20, bowserVisitWarioBoard_PlayerModel);
    HuPrcSleep(20);
    MBMotionShiftSetQuick(bowserVisitWarioBoard_PlayerModel, 0, 2);
    window = CreateTextWindow(80, 60, 16, 2);
    LoadStringIntoWindow(window, (void *) 0x1D3, -1, -1);
    HuWinMesSpeedSet(window, 0);
    ShowTextWindow(window);
    sMBWinInputExec(window, bowserVisitWarioBoard_PlayerNo);
    HideTextWindow(window);
    MBMotionShiftSetQuick(bowserVisitWarioBoard_BowserModel, 1, 0);
    MBMotionEndShiftSet(bowserVisitWarioBoard_BowserModel, 2, 2);
    HuPrcSleep(15);
    PlaySound(0x6C);
    HuPrcSleep(5);
    PlaySound(0xD0);
    CharFXPlay(0x45F, GwPlayer[bowserVisitWarioBoard_PlayerNo].character);
    MBPlayerVibrateSet(bowserVisitWarioBoard_PlayerNo, 6);
    MBTweenMoveCreate(0, &bowserVisitWarioBoard_PlayerFlyPos, 20, bowserVisitWarioBoard_PlayerModel);
    MBModelVelYZSet(bowserVisitWarioBoard_PlayerModel, 20.0f, -0.05f);
    MBMotionSet(bowserVisitWarioBoard_PlayerModel, 2, 2);
    for (i = 0; i < 10; i++) {
        // The effect starts lower for Peach and Mario
        if (GwPlayer[bowserVisitWarioBoard_PlayerNo].character == 2 || GwPlayer[bowserVisitWarioBoard_PlayerNo].character == 0) {
            MBEffSlotStart(bowserVisitWarioBoard_FlyEffNo, bowserVisitWarioBoard_PlayerModel->coords.x, bowserVisitWarioBoard_PlayerModel->coords.y + bowserVisitWarioBoard_PlayerModel->height - 50.0f, bowserVisitWarioBoard_PlayerModel->coords.z, 1);
        } else {
            MBEffSlotStart(bowserVisitWarioBoard_FlyEffNo, bowserVisitWarioBoard_PlayerModel->coords.x, bowserVisitWarioBoard_PlayerModel->coords.y + bowserVisitWarioBoard_PlayerModel->height, bowserVisitWarioBoard_PlayerModel->coords.z, 1);
        }
        HuPrcSleep(1);
    }
    HuPrcSleep(10);
    window = CreateTextWindow(60, 60, 17, 2);
    LoadStringIntoWindow(window, (void *) 0x1D4, -1, -1);
    HuWinMesSpeedSet(window, 0);
    ShowTextWindow(window);
    sMBWinInputExec(window, bowserVisitWarioBoard_PlayerNo);
    PlaySound(0x469);
    HideTextWindow(window);
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Closes the scene after the fade out and returns to the board.
void bowserVisitWarioBoard_ExitWait(void) {
    if (WipeStatGet() == 0) {
        bowserVisitWarioBoard_BackKill();
        bowserVisitWarioBoard_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Starts the fade out when the scene has ended.
void bowserVisitWarioBoard_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(3, 0x10);
        HuAudSeqFadeOut(0x20);
        obj->func_ptr = &bowserVisitWarioBoard_ExitWait;
    }
}

// Creates the models of the scene.
void bowserVisitWarioBoard_ModelInit(void) {
    Object *model;
    Object *model2;
    s32 effNo;

    MBModelInit();
    MBMotionEndShiftInit();
    MBEffSlotInit();
    effNo = MBEffSlotCreate(0x26, 0x10);
    bowserVisitWarioBoard_FlyEffNo = effNo;
    MBEffSlotScaleSet(effNo, 2.0f, 2.0f, 2.0f);
    model = MBModelCreate(6, bowserVisitWarioBoard_BowserMotions);
    bowserVisitWarioBoard_BowserModel = model;
    model->coords.x = bowserVisitWarioBoard_BowserPos.x;
    model->coords.y = bowserVisitWarioBoard_BowserPos.y;
    model->coords.z = bowserVisitWarioBoard_BowserPos.z;
    model->zScale = 1.5f;
    model->yScale = 1.5f;
    model->xScale = 1.5f;
    model2 = MBModelCreate(MBPlayerModelNoGet(bowserVisitWarioBoard_PlayerNo) & 0xFF, (void *) bowserVisitWarioBoard_PlayerMotions[GwPlayer[bowserVisitWarioBoard_PlayerNo].character]);
    bowserVisitWarioBoard_PlayerModel = model2;
    model2->coords.x = bowserVisitWarioBoard_PlayerPos.x;
    model2->coords.y = bowserVisitWarioBoard_PlayerPos.y;
    model2->coords.z = bowserVisitWarioBoard_PlayerPos.z;
    HuCharFaceMotionLoad(*model2->omObj1->model, GwPlayer[bowserVisitWarioBoard_PlayerNo].character, 0x80);
    MBVecDirGet(&bowserVisitWarioBoard_PlayerModel->coords, &bowserVisitWarioBoard_BowserModel->coords, &bowserVisitWarioBoard_PlayerModel->rot);
    MBVecDirGet(&bowserVisitWarioBoard_BowserModel->coords, &bowserVisitWarioBoard_PlayerModel->coords, &bowserVisitWarioBoard_BowserModel->rot);
}

// Removes the models of the scene.
void bowserVisitWarioBoard_ModelKill(void) {
    MBModelKill(bowserVisitWarioBoard_PlayerModel);
    MBModelKill(bowserVisitWarioBoard_BowserModel);
    MBMotionEndShiftClose();
}

// Sets up the camera and loads the background picture.
void bowserVisitWarioBoard_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
    LoadBackgroundIndex(0x1E);
}

// Removes the background picture.
void bowserVisitWarioBoard_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
