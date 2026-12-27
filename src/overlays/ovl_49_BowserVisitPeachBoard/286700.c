// Board scene on Peach's Birthday Cake: Bowser sells a Bowser Cake for 20 coins.
// Overlay 0x48 is the same scene with a statue.
#include "engine/process.h"
#include "286700.h"

Vec3f bowserVisitPeachBoard_BowserPos = {-115.0f, 0.0f, 1120.0f};
// 0: where the cake appears, 1: where it stops
Vec3f bowserVisitPeachBoard_CakePosTbl[2] = {{30.0f, 350.0f, 1475.0f}, {30.0f, 120.0f, 1475.0f}};
Vec3f bowserVisitPeachBoard_PlayerPos = {115.0f, 0.0f, 1520.0f};

s32 bowserVisitPeachBoard_BowserMotions[] = {0x00000003, 0x000A0068, 0x000A006A, 0x000A006C};
s32 bowserVisitPeachBoard_MotionsMario[] = {0x00000002, 0x0001003C, 0x0001003E}; // motion files: how many, then their numbers
s32 bowserVisitPeachBoard_MotionsLuigi[] = {0x00000002, 0x0002003C, 0x0002003E};
s32 bowserVisitPeachBoard_MotionsPeach[] = {0x00000002, 0x0006003C, 0x0006003E};
s32 bowserVisitPeachBoard_MotionsYoshi[] = {0x00000002, 0x0003003C, 0x0003003E};
s32 bowserVisitPeachBoard_MotionsWario[] = {0x00000002, 0x0004003C, 0x0004003E};
s32 bowserVisitPeachBoard_MotionsDK[] = {0x00000002, 0x00050010, 0x00050010};
// the motion files of each character
s32* bowserVisitPeachBoard_PlayerMotions[] = {bowserVisitPeachBoard_MotionsMario, bowserVisitPeachBoard_MotionsLuigi, bowserVisitPeachBoard_MotionsPeach, bowserVisitPeachBoard_MotionsYoshi, bowserVisitPeachBoard_MotionsWario, bowserVisitPeachBoard_MotionsDK};

// Overlay entry: sets up the scene.
void bowserVisitPeachBoard_OvlEntry(void) {
    bowserVisitPeachBoard_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    bowserVisitPeachBoard_BackInit();
    bowserVisitPeachBoard_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(bowserVisitPeachBoard_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &bowserVisitPeachBoard_ExitCheck);
    PlayMusic(18);
    SetFadeInTypeAndTime(3, 16);
}

// The scene itself: Bowser shows the cake, lets it come down in front of the player and takes 20 coins, or all when the player has fewer.
void bowserVisitPeachBoard_Main(void) {
    f32 height;
    s32 win;

    HuPrcSleep(0x10);
    PlaySound(0x46A);
    HuPrcSleep(0xA);
    if (GwPlayer[bowserVisitPeachBoard_PlayerNo].coins == 0) {
        win = CreateTextWindow(0x3C, 0x28, 0x10, 3);
        LoadStringIntoWindow(win, (void* )0x1A0, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, bowserVisitPeachBoard_PlayerNo);
        HideTextWindow(win);
        win = CreateTextWindow(0x3C, 0x28, 0x0F, 3);
        LoadStringIntoWindow(win, (void* )0x1A1, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x46A);
        sMBWinInputExec(win, bowserVisitPeachBoard_PlayerNo);
        HideTextWindow(win);
    } else if (!(GwPlayer[bowserVisitPeachBoard_PlayerNo].coins >= 20)) {
        win = CreateTextWindow(0x37, 0x28, 0x10, 3);
        LoadStringIntoWindow(win, (void* )0x19D, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, bowserVisitPeachBoard_PlayerNo);
        HideTextWindow(win);
        win = CreateTextWindow(0x37, 0x28, 0x10, 3);
        LoadStringIntoWindow(win, (void* )0x19E, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow( win);
        sMBWinInputExec(win, bowserVisitPeachBoard_PlayerNo);
        HideTextWindow(win);
        MBMotionSet(bowserVisitPeachBoard_BowserModel, 1, 0);
        MBMotionEndShiftSet(bowserVisitPeachBoard_BowserModel, 0, 2);
        MBMotionSet(bowserVisitPeachBoard_PlayerModel, 1, 0);
        MBCoinTakeCreate(bowserVisitPeachBoard_PlayerNo, -GwPlayer[bowserVisitPeachBoard_PlayerNo].coins);
        MBPlayerVibrateSet(bowserVisitPeachBoard_PlayerNo, 5);
        CharFXPlayPlayer(0x44A, bowserVisitPeachBoard_PlayerNo);
        HuPrcSleep(0x1E);
        win = CreateTextWindow(0x64, 0x28, 0x0B, 2);
        LoadStringIntoWindow(win, (void* )0x19F, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x469);
        sMBWinInputExec(win, bowserVisitPeachBoard_PlayerNo);
        HideTextWindow(win);
    } else {
        win = CreateTextWindow(0x37, 0x28, 0x10, 3);
        LoadStringIntoWindow(win, (void* )0x19A, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, bowserVisitPeachBoard_PlayerNo);
        HideTextWindow(win);
        MBMotionShiftSetQuick(bowserVisitPeachBoard_BowserModel, 2, 0);
        MBMotionEndShiftSet(bowserVisitPeachBoard_BowserModel, 0, 2);
        HuPrcSleep(0x14);
        height = bowserVisitPeachBoard_CakePosTbl[0].y;

        while (bowserVisitPeachBoard_CakePosTbl[1].y <= height) {
            bowserVisitPeachBoard_CakeModel->height = height;
            HuPrcVSleep();
            height -= 2.0f;
        }

        bowserVisitPeachBoard_CakeModel->height = bowserVisitPeachBoard_CakePosTbl[1].y;
        bowserVisitPeachBoard_CakeObj->work[0] = 1;
        HuPrcVSleep();
        MBMotionSet(bowserVisitPeachBoard_BowserModel, 1, 0);
        MBMotionEndShiftSet(bowserVisitPeachBoard_BowserModel, 0, 2);
        HuPrcSleep(0x28);
        win = CreateTextWindow(0x37, 0x28, 0x11, 3);
        LoadStringIntoWindow(win, (void* )0x19B, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, bowserVisitPeachBoard_PlayerNo);
        HideTextWindow(win);
        MBMotionSet(bowserVisitPeachBoard_BowserModel, 1, 0);
        MBMotionEndShiftSet(bowserVisitPeachBoard_BowserModel, 0, 2);
        MBMotionSet(bowserVisitPeachBoard_PlayerModel, 0, 0);
        MBCoinTakeCreate(bowserVisitPeachBoard_PlayerNo, -20);
        MBPlayerVibrateSet(bowserVisitPeachBoard_PlayerNo, 5);
        CharFXPlayPlayer(0x44A, bowserVisitPeachBoard_PlayerNo);
        HuPrcSleep(0x1E);
        win = CreateTextWindow(0x46, 0x28, 0x10, 3);
        LoadStringIntoWindow(win, (void* )0x19C, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x469);
        sMBWinInputExec(win, bowserVisitPeachBoard_PlayerNo);
        HideTextWindow(win);
    }

    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Turns the cake. After work[0] was set it stops facing the camera and floats up and down.
void bowserVisitPeachBoard_CakeMain(omObjData* obj) {
    Object* model;
    Object* model2;
    Object* model3;

    model = bowserVisitPeachBoard_CakeModel;
    model->rot.x = sinf(obj->rot.x * (M_PI/180));
    model2 = bowserVisitPeachBoard_CakeModel;
    model2->rot.z = cosf(obj->rot.x * (M_PI/180));
    if ((obj->work[0] == 0) || !(obj->rot.x < -310.0f)) {
        obj->rot.x = obj->rot.x - 5.0f;
        if (obj->rot.x <= -360.0f) {
            obj->rot.x = obj->rot.x + 360.0f;
        }
    } else {
        model3 = bowserVisitPeachBoard_CakeModel;
        model3->height = ((sinf(obj->rot.y * (M_PI/180))) * 4.0f) + bowserVisitPeachBoard_CakePosTbl[1].y;
        obj->rot.y = obj->rot.y + 5.0f;
        if (obj->rot.y >= 360.0f) {
            obj->rot.y -= 360.0f;
        }
    }
}

// Closes the scene after the fade out and returns to the board.
void bowserVisitPeachBoard_ExitWait(void) {
    if (WipeStatGet() == 0) {
        bowserVisitPeachBoard_BackKill();
        bowserVisitPeachBoard_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Starts the fade out when the scene has ended.
void bowserVisitPeachBoard_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(3, 16);
        HuAudSeqFadeOut(32);
        obj->func_ptr = &bowserVisitPeachBoard_ExitWait;
    }
}

// Creates the models of the scene.
void bowserVisitPeachBoard_ModelInit(void) {
    MBModelInit();
    MBMotionEndShiftInit();
    bowserVisitPeachBoard_BowserModel = MBModelCreate(6, &bowserVisitPeachBoard_BowserMotions);
    bowserVisitPeachBoard_BowserModel->coords.x = bowserVisitPeachBoard_BowserPos.x;
    bowserVisitPeachBoard_BowserModel->coords.y = bowserVisitPeachBoard_BowserPos.y;
    bowserVisitPeachBoard_BowserModel->coords.z = bowserVisitPeachBoard_BowserPos.z;
    bowserVisitPeachBoard_BowserModel->zScale = 1.5f;
    bowserVisitPeachBoard_BowserModel->yScale = 1.5f;
    bowserVisitPeachBoard_BowserModel->xScale = 1.5f;
    bowserVisitPeachBoard_CakeModel = MBModelCreate(0x80, NULL);
    bowserVisitPeachBoard_CakeModel->coords.x = bowserVisitPeachBoard_CakePosTbl[0].x;
    bowserVisitPeachBoard_CakeModel->coords.y = 0.0f;
    bowserVisitPeachBoard_CakeModel->height = bowserVisitPeachBoard_CakePosTbl[0].y;
    bowserVisitPeachBoard_CakeModel->coords.z = bowserVisitPeachBoard_CakePosTbl[0].z;
    bowserVisitPeachBoard_CakeObj = omAddObj(0x1000, 0, 0, -1, &bowserVisitPeachBoard_CakeMain);
    bowserVisitPeachBoard_CakeObj->rot.x = -12.0f;
    bowserVisitPeachBoard_CakeObj->rot.y = 0.0f;
    bowserVisitPeachBoard_CakeObj->work[0] = 0;
    bowserVisitPeachBoard_CakeModel->flags |= 1;
    bowserVisitPeachBoard_PlayerModel = MBModelCreate(MBPlayerModelNoGet(bowserVisitPeachBoard_PlayerNo), bowserVisitPeachBoard_PlayerMotions[GwPlayer[bowserVisitPeachBoard_PlayerNo].character]);
    bowserVisitPeachBoard_PlayerModel->coords.x = bowserVisitPeachBoard_PlayerPos.x;
    bowserVisitPeachBoard_PlayerModel->coords.y = bowserVisitPeachBoard_PlayerPos.y;
    bowserVisitPeachBoard_PlayerModel->coords.z = bowserVisitPeachBoard_PlayerPos.z;
    MBVecDirGet(&bowserVisitPeachBoard_PlayerModel->coords, &bowserVisitPeachBoard_BowserModel->coords, &bowserVisitPeachBoard_PlayerModel->rot);
    MBVecDirGet(&bowserVisitPeachBoard_BowserModel->coords, &bowserVisitPeachBoard_PlayerModel->coords, &bowserVisitPeachBoard_BowserModel->rot);
}

// Removes the models of the scene.
void bowserVisitPeachBoard_ModelKill(void) {
    omDelObj(bowserVisitPeachBoard_CakeObj);
    MBModelKill(bowserVisitPeachBoard_PlayerModel);
    MBModelKill(bowserVisitPeachBoard_BowserModel);
    MBModelKill(bowserVisitPeachBoard_CakeModel);
    MBMotionEndShiftClose();
}

// Sets up the camera and loads the background picture.
void bowserVisitPeachBoard_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0U, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0U, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(10);
}

// Removes the background picture.
void bowserVisitPeachBoard_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
