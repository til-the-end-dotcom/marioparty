// Board scene on DK's Jungle Adventure: Bowser sells the gold-plated Bowser Statue for 10 coins.
// Overlay 0x49 is the same scene with a cake.
#include "engine/process.h"
#include "285B70.h"

Vec3f bowserVisitDKBoard_BowserPos = {-115.0f, 0.0f, 1120.0f};
// 0: where the statue appears, 1: where it stops
Vec3f bowserVisitDKBoard_StatuePosTbl[] = {{30.0f, 350.0f, 1475.0f},{30.0f, 65.0f, 1475.0f}};
Vec3f bowserVisitDKBoard_PlayerPos = {115.0f, 0.0f, 1520.0f};

s32 bowserVisitDKBoard_BowserMotions[] = { 0x00000003, 0x000A0068, 0x000A006A, 0x000A006C };
s32 bowserVisitDKBoard_MotionsMario[] =  { 0x00000002, 0x0001003C, 0x0001003E }; // motion files: how many, then their numbers
s32 bowserVisitDKBoard_MotionsLuigi[] = { 0x00000002, 0x0002003C, 0x0002003E };
s32 bowserVisitDKBoard_MotionsPeach[] = { 0x00000002, 0x0006003C, 0x0006003E };
s32 bowserVisitDKBoard_MotionsYoshi[] = { 0x00000002, 0x0003003C, 0x0003003E };
s32 bowserVisitDKBoard_MotionsWario[] = { 0x00000002, 0x0004003C, 0x0004003E };
s32 bowserVisitDKBoard_MotionsDK[] = { 0x00000002, 0x0005003C, 0x0005003E };

s32* bowserVisitDKBoard_PlayerMotions[] = { // the motion files of each character
    bowserVisitDKBoard_MotionsMario, bowserVisitDKBoard_MotionsLuigi,
    bowserVisitDKBoard_MotionsPeach, bowserVisitDKBoard_MotionsYoshi,
    bowserVisitDKBoard_MotionsWario, bowserVisitDKBoard_MotionsDK
};

//bss
extern u8 bowserVisitDKBoard_PlayerNo; // the player of this scene
extern Object* bowserVisitDKBoard_BowserModel;
extern Object* bowserVisitDKBoard_StatueModel;
extern Object* bowserVisitDKBoard_PlayerModel;
extern omObjData* bowserVisitDKBoard_StatueObj; // turns the statue

// Overlay entry: sets up the scene.
void bowserVisitDKBoard_OvlEntry(void) {
    bowserVisitDKBoard_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    bowserVisitDKBoard_BackInit();
    bowserVisitDKBoard_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(bowserVisitDKBoard_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &bowserVisitDKBoard_ExitCheck);
    PlayMusic(0x12);
    SetFadeInTypeAndTime(3, 0x10);
}

// The scene itself: Bowser shows the statue, lets it come down in front of the player and takes 10 coins, or all when the player has fewer.
void bowserVisitDKBoard_Main(void) {
    f32 height;
    s32 win;

    HuPrcSleep(0x10);
    PlaySound(0x46A);
    HuPrcSleep(0xA);
    if (GwPlayer[bowserVisitDKBoard_PlayerNo].coins == 0) {
        win = CreateTextWindow(0x28, 0x28, 0x10, 2);
        LoadStringIntoWindow(win, (void* )0x192, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, bowserVisitDKBoard_PlayerNo);
        HideTextWindow(win);
        win = CreateTextWindow(0x28, 0x28, 0x13, 3);
        LoadStringIntoWindow(win, (void* )0x193, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x46A);
        sMBWinInputExec(win, bowserVisitDKBoard_PlayerNo);
        HideTextWindow(win);
    } else if (!(GwPlayer[bowserVisitDKBoard_PlayerNo].coins >= 0xA)) {
        win = CreateTextWindow(0x28, 0x28, 0x10, 2);
        LoadStringIntoWindow(win, (void* )0x18F, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, bowserVisitDKBoard_PlayerNo);
        HideTextWindow(win);
        win = CreateTextWindow(0x28, 0x28, 0x12, 3);
        LoadStringIntoWindow(win, (void* )0x190, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow( win);
        sMBWinInputExec(win, bowserVisitDKBoard_PlayerNo);
        HideTextWindow(win);
        MBMotionSet(bowserVisitDKBoard_BowserModel, 1, 0);
        MBMotionEndShiftSet(bowserVisitDKBoard_BowserModel, 0, 2);
        MBMotionSet(bowserVisitDKBoard_PlayerModel, 1, 0);
        MBCoinTakeCreate(bowserVisitDKBoard_PlayerNo, -GwPlayer[bowserVisitDKBoard_PlayerNo].coins);
        MBPlayerVibrateSet(bowserVisitDKBoard_PlayerNo, 5);
        CharFXPlayPlayer(0x44A, bowserVisitDKBoard_PlayerNo);
        HuPrcSleep(0x1E);
        win = CreateTextWindow(0x28, 0x28, 0x10, 2);
        LoadStringIntoWindow(win, (void* )0x191, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x469);
        sMBWinInputExec(win, bowserVisitDKBoard_PlayerNo);
        HideTextWindow(win);
    } else {
        win = CreateTextWindow(0x37, 0x28, 0x10, 2);
        LoadStringIntoWindow(win, (void* )0x18C, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, bowserVisitDKBoard_PlayerNo);
        HideTextWindow(win);
        MBMotionShiftSetQuick(bowserVisitDKBoard_BowserModel, 2, 0);
        MBMotionEndShiftSet(bowserVisitDKBoard_BowserModel, 0, 2);
        HuPrcSleep(0x14);
        height = bowserVisitDKBoard_StatuePosTbl[0].y;

        while (bowserVisitDKBoard_StatuePosTbl[1].y <= height) {
            bowserVisitDKBoard_StatueModel->height = height;
            HuPrcVSleep();
            height -= 2.0f;
        }

        bowserVisitDKBoard_StatueModel->height = bowserVisitDKBoard_StatuePosTbl[1].y;
        bowserVisitDKBoard_StatueObj->work[0] = 1;
        HuPrcVSleep();
        MBMotionSet(bowserVisitDKBoard_BowserModel, 1, 0);
        MBMotionEndShiftSet(bowserVisitDKBoard_BowserModel, 0, 2);
        HuPrcSleep(0x28);
        win = CreateTextWindow(0x28, 0x28, 0x12, 3);
        LoadStringIntoWindow(win, (void* )0x18D, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, bowserVisitDKBoard_PlayerNo);
        HideTextWindow(win);
        MBMotionSet(bowserVisitDKBoard_BowserModel, 1, 0);
        MBMotionEndShiftSet(bowserVisitDKBoard_BowserModel, 0, 2);
        MBMotionSet(bowserVisitDKBoard_PlayerModel, 0, 0);
        MBCoinTakeCreate(bowserVisitDKBoard_PlayerNo, -0xA);
        MBPlayerVibrateSet(bowserVisitDKBoard_PlayerNo, 5);
        CharFXPlayPlayer(0x44A, bowserVisitDKBoard_PlayerNo);
        HuPrcSleep(0x1E);
        win = CreateTextWindow(0x50, 0x28, 0xF, 3);
        LoadStringIntoWindow(win, (void* )0x18E, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x469);
        sMBWinInputExec(win, bowserVisitDKBoard_PlayerNo);
        HideTextWindow(win);
    }

    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Turns the statue. After work[0] was set it stops facing the camera and floats up and down.
void bowserVisitDKBoard_StatueMain(omObjData* obj) {
    Object* model;
    Object* model2;
    Object* model3;

    model = bowserVisitDKBoard_StatueModel;
    model->rot.x = sinf(obj->rot.x * (M_PI/180));
    model2 = bowserVisitDKBoard_StatueModel;
    model2->rot.z = cosf(obj->rot.x * (M_PI/180));
    if ((obj->work[0] == 0) || !(obj->rot.x < -310.0f)) {
        obj->rot.x = obj->rot.x - 5.0f;
        if (obj->rot.x <= -360.0f) {
            obj->rot.x = obj->rot.x + 360.0f;
        }
    } else {
        model3 = bowserVisitDKBoard_StatueModel;
        model3->height = ((sinf(obj->rot.y * (M_PI/180))) * 4.0f) + bowserVisitDKBoard_StatuePosTbl[1].y;
        obj->rot.y = obj->rot.y + 5.0f;
        if (obj->rot.y >= 360.0f) {
            obj->rot.y -= 360.0f;
        }
    }
}

// Closes the scene after the fade out and returns to the board.
void bowserVisitDKBoard_ExitWait(void) {
    if (WipeStatGet() == 0) {
        bowserVisitDKBoard_BackKill();
        bowserVisitDKBoard_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Starts the fade out when the scene has ended.
void bowserVisitDKBoard_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(3, 0x10);
        HuAudSeqFadeOut(0x20);
        obj->func_ptr = &bowserVisitDKBoard_ExitWait;
    }
}

// Creates the models of the scene.
void bowserVisitDKBoard_ModelInit(void) {
    MBModelInit();
    MBMotionEndShiftInit();
    bowserVisitDKBoard_BowserModel = MBModelCreate(6, bowserVisitDKBoard_BowserMotions);
    bowserVisitDKBoard_BowserModel->coords.x = bowserVisitDKBoard_BowserPos.x;
    bowserVisitDKBoard_BowserModel->coords.y = bowserVisitDKBoard_BowserPos.y;
    bowserVisitDKBoard_BowserModel->coords.z = bowserVisitDKBoard_BowserPos.z;
    bowserVisitDKBoard_BowserModel->zScale = 1.5f;
    bowserVisitDKBoard_BowserModel->yScale = 1.5f;
    bowserVisitDKBoard_BowserModel->xScale = 1.5f;
    bowserVisitDKBoard_StatueModel = MBModelCreate(0x28, NULL);
    bowserVisitDKBoard_StatueModel->coords.x = bowserVisitDKBoard_StatuePosTbl[0].x;
    bowserVisitDKBoard_StatueModel->coords.y = 0.0f;
    bowserVisitDKBoard_StatueModel->height = bowserVisitDKBoard_StatuePosTbl[0].y;
    bowserVisitDKBoard_StatueModel->coords.z = bowserVisitDKBoard_StatuePosTbl[0].z;
    bowserVisitDKBoard_StatueObj = omAddObj(0x1000, 0, 0, -1, &bowserVisitDKBoard_StatueMain);
    bowserVisitDKBoard_StatueObj->rot.x = -12.0f;
    bowserVisitDKBoard_StatueObj->rot.y = 0.0f;
    bowserVisitDKBoard_StatueObj->work[0] = 0;
    bowserVisitDKBoard_PlayerModel = MBModelCreate(MBPlayerModelNoGet(bowserVisitDKBoard_PlayerNo), bowserVisitDKBoard_PlayerMotions[GwPlayer[bowserVisitDKBoard_PlayerNo].character]);
    bowserVisitDKBoard_PlayerModel->coords.x = bowserVisitDKBoard_PlayerPos.x;
    bowserVisitDKBoard_PlayerModel->coords.y = bowserVisitDKBoard_PlayerPos.y;
    bowserVisitDKBoard_PlayerModel->coords.z = bowserVisitDKBoard_PlayerPos.z;
    MBVecDirGet(&bowserVisitDKBoard_PlayerModel->coords, &bowserVisitDKBoard_BowserModel->coords, &bowserVisitDKBoard_PlayerModel->rot);
    MBVecDirGet(&bowserVisitDKBoard_BowserModel->coords, &bowserVisitDKBoard_PlayerModel->coords, &bowserVisitDKBoard_BowserModel->rot);
}

// Removes the models of the scene.
void bowserVisitDKBoard_ModelKill(void) {
    omDelObj(bowserVisitDKBoard_StatueObj);
    MBModelKill(bowserVisitDKBoard_PlayerModel);
    MBModelKill(bowserVisitDKBoard_BowserModel);
    MBModelKill(bowserVisitDKBoard_StatueModel);
    MBMotionEndShiftClose();
}

// Sets up the camera and loads the background picture.
void bowserVisitDKBoard_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0U, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0U, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(2);
}

// Removes the background picture.
void bowserVisitDKBoard_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
