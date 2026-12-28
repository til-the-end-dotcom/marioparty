// Board scene on Luigi's Engine Room: Bowser shows a machine that makes coins. The player gets 1 coin from it and pays 20 for that.
#include "common.h"
#include "291360.h"

void bowserVisitLuigiBoard_ModelKill();
void bowserVisitLuigiBoard_BackKill();

extern Vec3f bowserVisitLuigiBoard_MachinePos;
extern Vec3f bowserVisitLuigiBoard_BowserPos;
extern Vec3f bowserVisitLuigiBoard_PlayerPos;
extern s32 bowserVisitLuigiBoard_BowserMotions[];
extern s32 bowserVisitLuigiBoard_PlayerMotions[];
extern Object *bowserVisitLuigiBoard_PlayerModel;
extern Process *bowserVisitLuigiBoard_Process;

void HuAudFadeCreate(void);
void bowserVisitLuigiBoard_Main(void);
void bowserVisitLuigiBoard_ExitCheck(omObjData* obj);

void bowserVisitLuigiBoard_BackInit(void);

void bowserVisitLuigiBoard_ModelInit(void);
void sMBWinInputExec(s32 winId, s32 playerNo);
void HuAudFXFadeOut(s16 arg0, s16 arg1);

extern s32 bowserVisitLuigiBoard_MotionsMario[];
extern s32 bowserVisitLuigiBoard_MotionsLuigi[];
extern s32 bowserVisitLuigiBoard_MotionsPeach[];
extern s32 bowserVisitLuigiBoard_MotionsYoshi[];
extern s32 bowserVisitLuigiBoard_MotionsWario[];
extern s32 bowserVisitLuigiBoard_MotionsDK[];

Object *bowserVisitLuigiBoard_CoinModel = NULL;
s16 bowserVisitLuigiBoard_MachineSeNo = -1; // the running sound of the machine
Process *bowserVisitLuigiBoard_Process = NULL; // never set
Vec3f bowserVisitLuigiBoard_MachinePos = { 135.0f, 0.0f, 995.0f };
Vec3f bowserVisitLuigiBoard_BowserPos = { -115.0f, 0.0f, 1120.0f };
Vec3f bowserVisitLuigiBoard_PlayerPos = { 115.0f, 0.0f, 1520.0f };
Vec3f bowserVisitLuigiBoard_CoinPos = { 135.0f, 183.40549f, 1037.5f }; // where the coin comes out of the machine
Vec3f bowserVisitLuigiBoard_CoinMove = { -4.0f, 0.0f, 10.0f }; // how far the coin moves in one frame
s32 bowserVisitLuigiBoard_BowserMotions[] = { 3, 0xA0068, 0xA006D, 0xA006A };
// motion files: how many, then their numbers
s32 bowserVisitLuigiBoard_MotionsMario[] = { 5, 0x1003E, 0x10095, 0x10000, 0x10027, 0x10001 };
s32 bowserVisitLuigiBoard_MotionsLuigi[] = { 5, 0x2003E, 0x20095, 0x20000, 0x20027, 0x20001 };
s32 bowserVisitLuigiBoard_MotionsPeach[] = { 5, 0x6003E, 0x60095, 0x60000, 0x60027, 0x60001 };
s32 bowserVisitLuigiBoard_MotionsYoshi[] = { 5, 0x3003E, 0x30095, 0x30000, 0x30027, 0x30001 };
s32 bowserVisitLuigiBoard_MotionsWario[] = { 5, 0x4003E, 0x40095, 0x40000, 0x40027, 0x40001 };
s32 bowserVisitLuigiBoard_MotionsDK[] = { 5, 0x5003E, 0x50095, 0x50000, 0x50027, 0x50001 };

s32 bowserVisitLuigiBoard_PlayerMotions[] = { // the motion files of each character
    (s32) bowserVisitLuigiBoard_MotionsMario, (s32) bowserVisitLuigiBoard_MotionsLuigi,
    (s32) bowserVisitLuigiBoard_MotionsPeach, (s32) bowserVisitLuigiBoard_MotionsYoshi,
    (s32) bowserVisitLuigiBoard_MotionsWario, (s32) bowserVisitLuigiBoard_MotionsDK,
};

// Overlay entry: sets up the scene.
void bowserVisitLuigiBoard_OvlEntry(void) {
    bowserVisitLuigiBoard_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    HuAudFadeCreate();
    bowserVisitLuigiBoard_BackInit();
    bowserVisitLuigiBoard_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(bowserVisitLuigiBoard_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, bowserVisitLuigiBoard_ExitCheck);
    PlayMusic(0x12);
    SetFadeInTypeAndTime(3, 0x10);
}

// The scene itself: the machine makes a coin, the player picks it up, and Bowser takes 20 coins, or all when the player has fewer.
void bowserVisitLuigiBoard_Main(void) {
    char text[8];
    Vec3f pos;
    s32 window;
    f32 angle;
    f32 rot;

    HuPrcSleep(16);
    bowserVisitLuigiBoard_MachineSeNo = PlaySound(0xD7);
    PlaySound(0x46A);
    HuPrcSleep(10);
    if (GwPlayer[bowserVisitLuigiBoard_PlayerNo].coins == 0) {
        window = CreateTextWindow(40, 40, 20, 3);
        LoadStringIntoWindow(window, (void *) 0x1DE, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        sMBWinInputExec(window, bowserVisitLuigiBoard_PlayerNo);
        HideTextWindow(window);
        HuAudFXFadeOut(bowserVisitLuigiBoard_MachineSeNo, 32);
    } else if (GwPlayer[bowserVisitLuigiBoard_PlayerNo].coins < 20) {
        window = CreateTextWindow(50, 40, 17, 3);
        sprintf(text, "%d", GwPlayer[bowserVisitLuigiBoard_PlayerNo].coins);
        HuWinInsertMesSet(window, text, 0);
        LoadStringIntoWindow(window, (void *) 0x1DC, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        sMBWinInputExec(window, bowserVisitLuigiBoard_PlayerNo);
        PlaySound(0x469);
        LoadStringIntoWindow(window, (void *) 0x1DD, -1, -1);
        sMBWinInputExec(window, bowserVisitLuigiBoard_PlayerNo);
        HideTextWindow(window);
        MBMotionShiftSetQuick(bowserVisitLuigiBoard_BowserModel, 2, 2);
        MBMotionShiftSetQuick(bowserVisitLuigiBoard_PlayerModel, 0, 0);
        MBCoinTakeCreate(bowserVisitLuigiBoard_PlayerNo, -GwPlayer[bowserVisitLuigiBoard_PlayerNo].coins);
        MBPlayerVibrateSet(bowserVisitLuigiBoard_PlayerNo, 5);
        CharFXPlayPlayer(0x44A, bowserVisitLuigiBoard_PlayerNo);
        HuPrcSleep(50);
        HuAudFXFadeOut(bowserVisitLuigiBoard_MachineSeNo, 32);
    } else {
        window = CreateTextWindow(50, 40, 20, 4);
        LoadStringIntoWindow(window, (void *) 0x1D9, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        sMBWinInputExec(window, bowserVisitLuigiBoard_PlayerNo);
        HideTextWindow(window);
        MBMotionShiftSetQuick(bowserVisitLuigiBoard_BowserModel, 1, 0);
        HuPrcSleep(10);
        PlaySound(0xDB);
        HuPrcSleep(10);
        Hu3DMotionAttrChange(*bowserVisitLuigiBoard_MachineModel->omObj1->model, 2, 1);
        HuPrcSleep(20);
        bowserVisitLuigiBoard_CoinModel = MBModelCreate(61, NULL);
        bowserVisitLuigiBoard_CoinModel->coords.x = bowserVisitLuigiBoard_CoinPos.x;
        bowserVisitLuigiBoard_CoinModel->height = bowserVisitLuigiBoard_CoinPos.y;
        bowserVisitLuigiBoard_CoinModel->coords.y = 0.0f;
        bowserVisitLuigiBoard_CoinModel->coords.z = bowserVisitLuigiBoard_CoinPos.z;
        MBModelVelYZSet(bowserVisitLuigiBoard_CoinModel, 15.0f, -1.0f);
        angle = -40.0f;
        PlaySound(0x108);
        while (MBModelJumpCheck(bowserVisitLuigiBoard_CoinModel) != 0) {
            bowserVisitLuigiBoard_CoinModel->coords.x += bowserVisitLuigiBoard_CoinMove.x;
            bowserVisitLuigiBoard_CoinModel->coords.z += bowserVisitLuigiBoard_CoinMove.z;
            rot = angle * (M_PI / 180);
            bowserVisitLuigiBoard_CoinModel->rot.x = sinf(rot);
            bowserVisitLuigiBoard_CoinModel->rot.z = cosf(rot);
            angle += 30.0f;
            HuPrcVSleep();
        }
        PlaySound(0x108);
        bowserVisitLuigiBoard_CoinModel->omObj1->rot.x = 90.0f;
        MBMotionShiftSetQuick(bowserVisitLuigiBoard_BowserModel, 2, 0);
        MBMotionShiftSetQuick(bowserVisitLuigiBoard_PlayerModel, 1, 0);
        HuPrcSleep(50);
        MBMotionSet(bowserVisitLuigiBoard_BowserModel, 0, 2);
        window = CreateTextWindow(80, 40, 12, 3);
        LoadStringIntoWindow(window, (void *) 0x1DA, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        sMBWinInputExec(window, bowserVisitLuigiBoard_PlayerNo);
        HideTextWindow(window);
        MBMotionShiftSetQuick(bowserVisitLuigiBoard_PlayerModel, 4, 2);
        pos.x = bowserVisitLuigiBoard_CoinModel->coords.x + 25.0f;
        pos.y = bowserVisitLuigiBoard_CoinModel->coords.y;
        pos.z = bowserVisitLuigiBoard_CoinModel->coords.z + 25.0f;
        MBTweenMoveCreate(0, &pos, 20, bowserVisitLuigiBoard_PlayerModel);
        HuPrcSleep(20);
        MBMotionShiftSet(bowserVisitLuigiBoard_PlayerModel, 3, 0, 20, 0);
        HmfModelData[*bowserVisitLuigiBoard_PlayerModel->omObj1->model].motionSpeed = 0.5f;
        HuPrcSleep(20);
        MBModelKill(bowserVisitLuigiBoard_CoinModel);
        bowserVisitLuigiBoard_CoinModel = NULL;
        MBMotionShiftSet(bowserVisitLuigiBoard_PlayerModel, 2, 0, 20, 2);
        MBCoinTakeCreate(bowserVisitLuigiBoard_PlayerNo, 1);
        HuPrcSleep(20);
        window = CreateTextWindow(60, 40, 16, 3);
        LoadStringIntoWindow(window, (void *) 0x1DB, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        sMBWinInputExec(window, bowserVisitLuigiBoard_PlayerNo);
        PlaySound(0x469);
        HideTextWindow(window);
        MBMotionSet(bowserVisitLuigiBoard_BowserModel, 2, 2);
        MBMotionShiftSetQuick(bowserVisitLuigiBoard_PlayerModel, 0, 0);
        MBCoinTakeCreate(bowserVisitLuigiBoard_PlayerNo, -20);
        MBPlayerVibrateSet(bowserVisitLuigiBoard_PlayerNo, 5);
        CharFXPlayPlayer(0x44A, bowserVisitLuigiBoard_PlayerNo);
        HuPrcSleep(50);
    }
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Closes the scene after the fade out and returns to the board.
void bowserVisitLuigiBoard_ExitWait(void) {
    if (WipeStatGet() == 0) {
        bowserVisitLuigiBoard_BackKill();
        bowserVisitLuigiBoard_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Starts the fade out when the scene has ended.
void bowserVisitLuigiBoard_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(3, 0x10);
        HuAudSeqFadeOut(0x20);
        obj->func_ptr = &bowserVisitLuigiBoard_ExitWait;
    }
}

// Creates the models of the scene.
void bowserVisitLuigiBoard_ModelInit(void) {
    Object *model;
    Object *model2;
    Object *model3;

    MBModelInit();
    MBMotionEndShiftInit();
    model = MBModelCreate(6, bowserVisitLuigiBoard_BowserMotions);
    bowserVisitLuigiBoard_BowserModel = model;
    model->coords.x = bowserVisitLuigiBoard_BowserPos.x;
    model->coords.y = bowserVisitLuigiBoard_BowserPos.y;
    model->coords.z = bowserVisitLuigiBoard_BowserPos.z;
    model->zScale = 1.5f;
    model->yScale = 1.5f;
    model->xScale = 1.5f;
    Hu3DModelTaskModeSet(*model->omObj1->model, 0);
    Hu3DModelAttrChange(*bowserVisitLuigiBoard_BowserModel->omObj2->model, 0x180, 0x80);
    Hu3DModelRemakeStatic(*bowserVisitLuigiBoard_BowserModel->omObj2->model);
    model2 = MBModelCreate(0x3C, NULL);
    bowserVisitLuigiBoard_MachineModel = model2;
    model2->coords.x = bowserVisitLuigiBoard_MachinePos.x;
    model2->coords.y = bowserVisitLuigiBoard_MachinePos.y;
    model2->coords.z = bowserVisitLuigiBoard_MachinePos.z;
    HmfModelData[*model2->omObj1->model].motionSpeed = 0.5f;
    Hu3DModelTaskModeSet(*model2->omObj1->model, 0);
    model3 = MBModelCreate(MBPlayerModelNoGet(bowserVisitLuigiBoard_PlayerNo) & 0xFF, (void *) bowserVisitLuigiBoard_PlayerMotions[GwPlayer[bowserVisitLuigiBoard_PlayerNo].character]);
    bowserVisitLuigiBoard_PlayerModel = model3;
    model3->coords.x = bowserVisitLuigiBoard_PlayerPos.x;
    model3->coords.y = bowserVisitLuigiBoard_PlayerPos.y;
    model3->coords.z = bowserVisitLuigiBoard_PlayerPos.z;
    HuCharFaceMotionLoad(*model3->omObj1->model, GwPlayer[bowserVisitLuigiBoard_PlayerNo].character, 0x80);
    MBVecDirGet(&bowserVisitLuigiBoard_PlayerModel->coords, &bowserVisitLuigiBoard_BowserModel->coords, &bowserVisitLuigiBoard_PlayerModel->rot);
    MBVecDirGet(&bowserVisitLuigiBoard_BowserModel->coords, &bowserVisitLuigiBoard_PlayerModel->coords, &bowserVisitLuigiBoard_BowserModel->rot);
}

// Removes the models of the scene.
void bowserVisitLuigiBoard_ModelKill(void) {
    MBModelKill(bowserVisitLuigiBoard_MachineModel);
    MBModelKill(bowserVisitLuigiBoard_PlayerModel);
    MBModelKill(bowserVisitLuigiBoard_BowserModel);
    if (bowserVisitLuigiBoard_CoinModel != NULL) {
        MBModelKill(bowserVisitLuigiBoard_CoinModel);
    }
    if (bowserVisitLuigiBoard_Process != NULL) {
        EndProcess(bowserVisitLuigiBoard_Process);
    }
    MBMotionEndShiftClose();
}

// Sets up the camera and loads the background picture.
void bowserVisitLuigiBoard_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
    LoadBackgroundIndex(0x29);
}

// Removes the background picture.
void bowserVisitLuigiBoard_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
