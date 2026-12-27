// Board scene of all boards: Bowser was called, drops in and takes 20 coins for coming.
#include "common.h"
#include "281D40.h"

void unknownBowserScene0_ModelKill();
void unknownBowserScene0_BackKill();

extern Vec3f unknownBowserScene0_BowserPos;
extern Vec3f unknownBowserScene0_PlayerPos;
extern s32 unknownBowserScene0_BowserMotions[];
extern s32 unknownBowserScene0_PlayerMotions[];
extern Object *unknownBowserScene0_BowserModel;
extern Object *unknownBowserScene0_PlayerModel;
extern s32 unknownBowserScene0_BackNoTbl[];
extern u8 unknownBowserScene0_BoardNo;

void unknownBowserScene0_Main(void);
void unknownBowserScene0_ExitCheck(omObjData* obj);

void unknownBowserScene0_BackInit(void);

void unknownBowserScene0_ModelInit(void);
void sMBWinInputExec(s32 winId, s32 playerNo);

extern s32 unknownBowserScene0_MotionsMario[];
extern s32 unknownBowserScene0_MotionsLuigi[];
extern s32 unknownBowserScene0_MotionsPeach[];
extern s32 unknownBowserScene0_MotionsYoshi[];
extern s32 unknownBowserScene0_MotionsWario[];
extern s32 unknownBowserScene0_MotionsDK[];

s32 unknownBowserScene0_EffModel = -1; // effect at the player (file 0x1D), -1: none
s32 unknownBowserScene0_EffModel2 = -1; // effect at the player (file 0x1E), -1: none
s32 unknownBowserScene0_BackNoTbl[] = { 2, 9, 20, 29, 41, 49, 58, 71 }; // background picture of each board
Vec3f unknownBowserScene0_BowserPos = { -115.0f, 0.0f, 1120.0f };
Vec3f unknownBowserScene0_PlayerPos = { 115.0f, 0.0f, 1520.0f };
s32 unknownBowserScene0_BowserMotions[] = { 3, 0xA0068, 0xA006A, 0xA006C };
// motion files: how many, then their numbers
s32 unknownBowserScene0_MotionsMario[] = { 5, 0x1003E, 0xA0091, 0x1000A, 0x1001C, 0x10095 };
s32 unknownBowserScene0_MotionsLuigi[] = { 5, 0x2003E, 0xA0092, 0x2000A, 0x2001C, 0x20095 };
s32 unknownBowserScene0_MotionsPeach[] = { 5, 0x6003E, 0xA0093, 0x6000A, 0x6001C, 0x60095 };
s32 unknownBowserScene0_MotionsYoshi[] = { 5, 0x3003E, 0xA0094, 0x3000A, 0x3001C, 0x30095 };
s32 unknownBowserScene0_MotionsWario[] = { 5, 0x4003E, 0xA0095, 0x4000A, 0x4001C, 0x40095 };
s32 unknownBowserScene0_MotionsDK[] = { 5, 0x5003E, 0xA0096, 0x5000A, 0x5001C, 0x50095 };

s32 unknownBowserScene0_PlayerMotions[] = { // the motion files of each character
    (s32) unknownBowserScene0_MotionsMario, (s32) unknownBowserScene0_MotionsLuigi,
    (s32) unknownBowserScene0_MotionsPeach, (s32) unknownBowserScene0_MotionsYoshi,
    (s32) unknownBowserScene0_MotionsWario, (s32) unknownBowserScene0_MotionsDK, 0, 0,
};

// Overlay entry: sets up the scene.
void unknownBowserScene0_OvlEntry(void) {
    unknownBowserScene0_BoardNo = GwSystem.curBoardIndex;
    unknownBowserScene0_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    unknownBowserScene0_BackInit();
    unknownBowserScene0_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(unknownBowserScene0_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, unknownBowserScene0_ExitCheck);
    PlayMusic(0x12);
    SetFadeInTypeAndTime(3, 0x10);
}

// The scene itself: Bowser lands, the shock throws the player into the air, and Bowser takes his fee.
void unknownBowserScene0_Main(void) {
    s32 window;
    s32 coins;

    coins = 0;
    HuPrcSleep(26);
    MBModelVelYZSet(unknownBowserScene0_BowserModel, 0.0f, -3.0f);
    MBModelJumpWait(unknownBowserScene0_BowserModel);
    PlaySound(0x73);
    MBModelVelYZSet(unknownBowserScene0_PlayerModel, 20.0f, -2.0f);
    MBMotionShiftSetQuick(unknownBowserScene0_PlayerModel, 2, 0);
    MBModelJumpWait(unknownBowserScene0_PlayerModel);
    PlaySound(0x9E);
    unknownBowserScene0_EffModel2 = LoadFormFile(0x1E, 0x6B9);
    Hu3DModelPosSet(unknownBowserScene0_EffModel2, unknownBowserScene0_PlayerModel->coords.x, unknownBowserScene0_PlayerModel->coords.y, unknownBowserScene0_PlayerModel->coords.z);
    Hu3DModelScaleSet(unknownBowserScene0_EffModel2, 0.5f, 0.5f, 0.5f);
    unknownBowserScene0_EffModel = LoadFormFile(0x1D, 0x6B9);
    Hu3DModelPosSet(unknownBowserScene0_EffModel, unknownBowserScene0_PlayerModel->coords.x, unknownBowserScene0_PlayerModel->coords.y, unknownBowserScene0_PlayerModel->coords.z);
    HuPrcSleep(5);
    MBMotionShiftSetQuick(unknownBowserScene0_PlayerModel, 3, 0);
    HuPrcSleep(10);
    MBMotionEndShiftSet(unknownBowserScene0_PlayerModel, -1, 2);
    HuPrcSleep(10);
    Hu3DModelKill(unknownBowserScene0_EffModel);
    unknownBowserScene0_EffModel = -1;
    Hu3DModelKill(unknownBowserScene0_EffModel2);
    unknownBowserScene0_EffModel2 = -1;
    if (GwPlayer[unknownBowserScene0_PlayerNo].coins == 0) {
        window = CreateTextWindow(50, 60, 15, 2);
        LoadStringIntoWindow(window, (void *) 0x185, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x4D);
        sMBWinInputExec(window, unknownBowserScene0_PlayerNo);
        HideTextWindow(window);
    } else if (GwPlayer[unknownBowserScene0_PlayerNo].coins < 20) {
        window = CreateTextWindow(60, 60, 15, 2);
        LoadStringIntoWindow(window, (void *) 0x184, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x4D);
        sMBWinInputExec(window, unknownBowserScene0_PlayerNo);
        HideTextWindow(window);
        coins = -GwPlayer[unknownBowserScene0_PlayerNo].coins;
    } else {
        window = CreateTextWindow(60, 60, 15, 2);
        LoadStringIntoWindow(window, (void *) 0x182, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x4D);
        sMBWinInputExec(window, unknownBowserScene0_PlayerNo);
        HideTextWindow(window);
        coins = -20;
    }
    // A player without any coins gets 1 coin from Bowser
    if (coins != 0) {
        MBMotionShiftSetQuick(unknownBowserScene0_PlayerModel, 0, 0);
        MBCoinTakeCreate(unknownBowserScene0_PlayerNo, coins);
        MBPlayerVibrateSet(unknownBowserScene0_PlayerNo, 5);
        CharFXPlayPlayer(0x44A, unknownBowserScene0_PlayerNo);
    } else {
        MBMotionShiftSetQuick(unknownBowserScene0_PlayerModel, 4, 0);
        MBCoinTakeCreate(unknownBowserScene0_PlayerNo, 1);
    }
    HuPrcSleep(40);
    window = CreateTextWindow(60, 60, 15, 2);
    LoadStringIntoWindow(window, (void *) 0x183, -1, -1);
    HuWinMesSpeedSet(window, 0);
    ShowTextWindow(window);
    PlaySound(0x4C);
    sMBWinInputExec(window, unknownBowserScene0_PlayerNo);
    HideTextWindow(window);
    MBMotionShiftSetQuick(unknownBowserScene0_BowserModel, 2, 0);
    HuPrcSleep(17);
    MBModelVelYZSet(unknownBowserScene0_BowserModel, 30.0f, -0.05f);
    PlaySound(0x71);
    HuPrcSleep(3);
    Hu3DMotionAttrChange(*((omObjData *) unknownBowserScene0_BowserModel->omObj1)->model, 0, 1);
    if (GwPlayer[unknownBowserScene0_PlayerNo].character != 5) {
        MBMotionShiftSetQuick(unknownBowserScene0_PlayerModel, 1, 0);
    }
    HuPrcSleep(15);
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Closes the scene after the fade out and returns to the board.
void unknownBowserScene0_ExitWait(void) {
    if (WipeStatGet() == 0) {
        unknownBowserScene0_BackKill();
        unknownBowserScene0_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Starts the fade out when the scene has ended.
void unknownBowserScene0_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(3, 0x10);
        HuAudSeqFadeOut(0x20);
        obj->func_ptr = &unknownBowserScene0_ExitWait;
    }
}

// Creates the models of the scene.
void unknownBowserScene0_ModelInit(void) {
    Object *model;
    Object *model2;

    MBModelInit();
    MBMotionEndShiftInit();
    model = MBModelCreate(6, unknownBowserScene0_BowserMotions);
    unknownBowserScene0_BowserModel = model;
    model->coords.x = unknownBowserScene0_BowserPos.x;
    model->coords.y = unknownBowserScene0_BowserPos.y;
    model->coords.z = unknownBowserScene0_BowserPos.z;
    model->height = 1000.0f;
    model->zScale = 1.5f;
    model->yScale = 1.5f;
    model->xScale = 1.5f;
    model2 = MBModelCreate(MBPlayerModelNoGet(unknownBowserScene0_PlayerNo) & 0xFF, (void *) unknownBowserScene0_PlayerMotions[GwPlayer[unknownBowserScene0_PlayerNo].character]);
    unknownBowserScene0_PlayerModel = model2;
    model2->coords.x = unknownBowserScene0_PlayerPos.x;
    model2->coords.y = unknownBowserScene0_PlayerPos.y;
    model2->coords.z = unknownBowserScene0_PlayerPos.z;
    MBVecDirGet(&model2->coords, &unknownBowserScene0_BowserModel->coords, &model2->rot);
    MBVecDirGet(&unknownBowserScene0_BowserModel->coords, &unknownBowserScene0_PlayerModel->coords, &unknownBowserScene0_BowserModel->rot);
}

// Removes the models of the scene.
void unknownBowserScene0_ModelKill(void) {
    MBModelKill(unknownBowserScene0_PlayerModel);
    MBModelKill(unknownBowserScene0_BowserModel);
    if (unknownBowserScene0_EffModel != -1) {
        Hu3DModelKill(unknownBowserScene0_EffModel);
    }
    if (unknownBowserScene0_EffModel2 != -1) {
        Hu3DModelKill(unknownBowserScene0_EffModel2);
    }
    MBMotionEndShiftClose();
}

// Sets up the camera and loads the background picture.
void unknownBowserScene0_BackInit(void) {
    s32 index;

    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
    switch (unknownBowserScene0_BoardNo) {
        case 1:
            if (GwPlayer[unknownBowserScene0_PlayerNo].cur_chain == 2) {
                index = 12;
            } else {
                index = 9;
            }
            break;
        case 3:
            switch (GwPlayer[unknownBowserScene0_PlayerNo].cur_chain) {
                case 2:
                    index = 0x1D;
                    break;
                case 3:
                    index = 0x21;
                    break;
                case 8:
                    index = 0x1F;
                    break;
                case 1:
                    index = 0x20;
                    break;
                case 0:
                default:
                    index = 0x1E;
                    break;
            }
            break;
        default:
            index = unknownBowserScene0_BackNoTbl[unknownBowserScene0_BoardNo];
            break;
    }
    LoadBackgroundIndex(index);
}

// Removes the background picture.
void unknownBowserScene0_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
