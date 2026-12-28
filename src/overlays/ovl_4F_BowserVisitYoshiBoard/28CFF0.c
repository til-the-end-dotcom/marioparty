// Board scene on Yoshi's Tropical Island: Bowser puts a "Bowser Tube" on the player, which bursts, and takes 30 coins for it.
#include "common.h"
#include "28CFF0.h"

void bowserVisitYoshiBoard_ModelKill();
void bowserVisitYoshiBoard_BackKill();

extern s32 bowserVisitYoshiBoard_BowserMotions[];
extern s32 bowserVisitYoshiBoard_PlayerMotions[];

void sMBWinInputExec(s32 winId, s32 playerNo);

extern s32 bowserVisitYoshiBoard_MotionsMario[];
extern s32 bowserVisitYoshiBoard_MotionsLuigi[];
extern s32 bowserVisitYoshiBoard_MotionsPeach[];
extern s32 bowserVisitYoshiBoard_MotionsYoshi[];
extern s32 bowserVisitYoshiBoard_MotionsWario[];
extern s32 bowserVisitYoshiBoard_MotionsDK[];

Vec3f bowserVisitYoshiBoard_BowserPos = { -115.0f, 0.0f, 1120.0f };

Vec3f bowserVisitYoshiBoard_TubePosTbl[] = { // 0: where the tube appears, 1: around the player, 2: where it waits
    { 115.0f, 400.0f, 1520.0f },
    { 115.0f, 60.0f, 1520.0f },
    { 115.0f, 210.0f, 1520.0f },
};

Vec3f bowserVisitYoshiBoard_PlayerPos = { 115.0f, 0.0f, 1520.0f };
s32 bowserVisitYoshiBoard_BowserMotions[] = { 3, 0xA0068, 0xA006A, 0xA006C };
s32 bowserVisitYoshiBoard_MotionsMario[] = { 3, 0x1003C, 0x1003E, 0x1000B }; // motion files: how many, then their numbers
s32 bowserVisitYoshiBoard_MotionsLuigi[] = { 3, 0x2003C, 0x2003E, 0x2000B };
s32 bowserVisitYoshiBoard_MotionsPeach[] = { 3, 0x6003C, 0x6003E, 0x6000B };
s32 bowserVisitYoshiBoard_MotionsYoshi[] = { 3, 0x3003C, 0x3003E, 0x3000B };
s32 bowserVisitYoshiBoard_MotionsWario[] = { 3, 0x4003C, 0x4003E, 0x4000B };
s32 bowserVisitYoshiBoard_MotionsDK[] = { 3, 0x5003C, 0x5003E, 0x5000B };

s32 bowserVisitYoshiBoard_PlayerMotions[] = { // the motion files of each character
    (s32) bowserVisitYoshiBoard_MotionsMario, (s32) bowserVisitYoshiBoard_MotionsLuigi,
    (s32) bowserVisitYoshiBoard_MotionsPeach, (s32) bowserVisitYoshiBoard_MotionsYoshi,
    (s32) bowserVisitYoshiBoard_MotionsWario, (s32) bowserVisitYoshiBoard_MotionsDK,
};

f32 bowserVisitYoshiBoard_ExplodeSwing = 1.0f;
f32 bowserVisitYoshiBoard_ExplodeShrink = 0.0f; // 0 to 1, the pieces are gone at 1
f32 bowserVisitYoshiBoard_ExplodeSpread = 1.0f; // how far the pieces have flown

// Overlay entry: sets up the scene.
void bowserVisitYoshiBoard_OvlEntry(void) {
    bowserVisitYoshiBoard_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(0x32, 0xA);
    bowserVisitYoshiBoard_BackInit();
    bowserVisitYoshiBoard_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(bowserVisitYoshiBoard_Main, 0x300U, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &bowserVisitYoshiBoard_ExitCheck);
    PlayMusic(0x12);
    SetFadeInTypeAndTime(3, 0x10);
}

// Blows up the tube in 20 frames, then removes it.
void bowserVisitYoshiBoard_TubeBurstMain(Object* obj) {
    Hu3DExplodeSpinAngle = bowserVisitYoshiBoard_ExplodeSwing;
    
    HmfModelObjAttrSet(*bowserVisitYoshiBoard_TubeModel->omObj1->model, 0x22000, 0x20000);
    Hu3DModelExplodeSet(*bowserVisitYoshiBoard_TubeModel->omObj1->model, bowserVisitYoshiBoard_ExplodeShrink, bowserVisitYoshiBoard_ExplodeSpread, 2);
    
    if (HmfPauseF == 0) {
        bowserVisitYoshiBoard_ExplodeSwing += 39.0f;
        bowserVisitYoshiBoard_ExplodeShrink = bowserVisitYoshiBoard_ExplodeShrink + 0.05f;
        bowserVisitYoshiBoard_ExplodeSpread = ((10.0f - bowserVisitYoshiBoard_ExplodeSpread) / 30.0f) + bowserVisitYoshiBoard_ExplodeSpread;
        if (bowserVisitYoshiBoard_ExplodeShrink > 1.0f) {
            MBModelDispOff(bowserVisitYoshiBoard_TubeModel);
            omDelObj(obj);
        }
    }
}

// The scene itself: the tube comes down on the player and grows, bursts, and Bowser takes 30 coins, or all when the player has fewer.
void bowserVisitYoshiBoard_Main(void) {
    s32 window;
    f32 height;
    f32 time;
    f32 angle;
    s32 i;

    HuPrcSleep(16);
    PlaySound(0x46A);
    HuPrcSleep(10);
    if (GwPlayer[bowserVisitYoshiBoard_PlayerNo].coins == 0) {
        window = CreateTextWindow(60, 40, 14, 3);
        LoadStringIntoWindow(window, (void *) 0x1C1, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        sMBWinInputExec(window, bowserVisitYoshiBoard_PlayerNo);
        HideTextWindow(window);
        window = CreateTextWindow(60, 40, 12, 3);
        LoadStringIntoWindow(window, (void *) 0x1C2, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        sMBWinInputExec(window, bowserVisitYoshiBoard_PlayerNo);
        PlaySound(0x46A);
        HideTextWindow(window);
    } else if (GwPlayer[bowserVisitYoshiBoard_PlayerNo].coins < 30) {
        window = CreateTextWindow(60, 40, 14, 3);
        LoadStringIntoWindow(window, (void *) 0x1BC, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        sMBWinInputExec(window, bowserVisitYoshiBoard_PlayerNo);
        HideTextWindow(window);
        window = CreateTextWindow(40, 40, 18, 3);
        LoadStringIntoWindow(window, (void *) 0x1BD, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        sMBWinInputExec(window, bowserVisitYoshiBoard_PlayerNo);
        HideTextWindow(window);
        MBMotionSet(bowserVisitYoshiBoard_BowserModel, 1, 0);
        MBMotionEndShiftSet(bowserVisitYoshiBoard_BowserModel, 0, 2);
        MBMotionSet(bowserVisitYoshiBoard_PlayerModel, 1, 0);
        MBCoinTakeCreate(bowserVisitYoshiBoard_PlayerNo, -GwPlayer[bowserVisitYoshiBoard_PlayerNo].coins);
        MBPlayerVibrateSet(bowserVisitYoshiBoard_PlayerNo, 5);
        CharFXPlayPlayer(0x44A, bowserVisitYoshiBoard_PlayerNo);
        HuPrcSleep(30);
        window = CreateTextWindow(100, 40, 11, 2);
        LoadStringIntoWindow(window, (void *) 0x1BE, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        sMBWinInputExec(window, bowserVisitYoshiBoard_PlayerNo);
        PlaySound(0x469);
        HideTextWindow(window);
    } else {
        window = CreateTextWindow(80, 40, 14, 3);
        LoadStringIntoWindow(window, (void *) 0x1B9, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        sMBWinInputExec(window, bowserVisitYoshiBoard_PlayerNo);
        HideTextWindow(window);
        MBMotionShiftSetQuick(bowserVisitYoshiBoard_BowserModel, 2, 0);
        MBMotionEndShiftSet(bowserVisitYoshiBoard_BowserModel, 0, 2);
        HuPrcSleep(20);
        bowserVisitYoshiBoard_TubeModel->flags &= ~1;
        for (height = bowserVisitYoshiBoard_TubePosTbl[0].y; height >= bowserVisitYoshiBoard_TubePosTbl[2].y; height -= 2.0f) {
            bowserVisitYoshiBoard_TubeModel->height = height;
            HuPrcVSleep();
        }
        window = CreateTextWindow(80, 40, 13, 3);
        LoadStringIntoWindow(window, (void *) 0x1BF, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        sMBWinInputExec(window, bowserVisitYoshiBoard_PlayerNo);
        HideTextWindow(window);
        for (i = 0; i <= 90; i += 3) {
            bowserVisitYoshiBoard_TubeModel->omObj1->rot.x = i;
            HuPrcVSleep();
        }
        PlaySound(0xBA);
        time = 0.0f;
        for (; height >= bowserVisitYoshiBoard_TubePosTbl[1].y; height -= 2.0f) {
            bowserVisitYoshiBoard_TubeModel->height = height;
            HuPrcVSleep();
            angle = time * (M_PI / 180);
            HuVecCopyXYZ(&bowserVisitYoshiBoard_TubeModel->xScale, sinf(angle) * 4.0f + 1.0f, sinf(angle) * 4.0f + 1.0f, sinf(angle) * 4.0f + 1.0f);
            // The tube grows at a different speed for the large characters
            switch (GwPlayer[bowserVisitYoshiBoard_PlayerNo].character) {
                case 0:
                case 1:
                case 2:
                case 3:
                    time += 2.3f;
                    break;
                case 4:
                    time += 2.1f;
                    break;
                case 5:
                    time += 2.0f;
                    break;
            }
        }
        bowserVisitYoshiBoard_TubeModel->height = bowserVisitYoshiBoard_TubePosTbl[1].y;
        bowserVisitYoshiBoard_TubeObj->work[0] = 1;
        MBMotionShiftSetQuick(bowserVisitYoshiBoard_PlayerModel, 2, 2);
        bowserVisitYoshiBoard_TubeModel->flags |= 1;
        MBPlayerVibrateSet(bowserVisitYoshiBoard_PlayerNo, 5);
        PlaySound(0xBB);
        HmfModelObjAttrSet(*bowserVisitYoshiBoard_TubeModel->omObj1->model, 0x20000, 0x20000);
        Hu3DModelRemakeStatic(*bowserVisitYoshiBoard_TubeModel->omObj1->model);
        Hu3DModelVtxBufferCopy(*bowserVisitYoshiBoard_TubeModel->omObj1->model);
        omSetStatBit(omAddObj(0x1000, 0, 0, -1, bowserVisitYoshiBoard_TubeBurstMain), 0xA0);
        HuPrcSleep(5);
        MBMotionSet(bowserVisitYoshiBoard_BowserModel, 1, 0);
        MBMotionEndShiftSet(bowserVisitYoshiBoard_BowserModel, 0, 2);
        HuPrcSleep(40);
        window = CreateTextWindow(40, 40, 17, 3);
        LoadStringIntoWindow(window, (void *) 0x1C0, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        sMBWinInputExec(window, bowserVisitYoshiBoard_PlayerNo);
        PlaySound(0x469);
        HideTextWindow(window);
        MBMotionSet(bowserVisitYoshiBoard_BowserModel, 1, 0);
        MBMotionEndShiftSet(bowserVisitYoshiBoard_BowserModel, 0, 2);
        MBMotionShiftSetQuick(bowserVisitYoshiBoard_PlayerModel, 0, 0);
        MBCoinTakeCreate(bowserVisitYoshiBoard_PlayerNo, -30);
        MBPlayerVibrateSet(bowserVisitYoshiBoard_PlayerNo, 5);
        CharFXPlayPlayer(0x44A, bowserVisitYoshiBoard_PlayerNo);
        HuPrcSleep(30);
        HuPrcSleep(20);
    }
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Turns the tube. After work[0] was set it stops facing the camera and floats up and down.
void bowserVisitYoshiBoard_TubeMain(omObjData *obj) {
    Object *tube;
    Object *tube2;
    Object *tube3;
    f32 angle2;
    f32 angle;

    tube = bowserVisitYoshiBoard_TubeModel;
    tube->rot.x = sinf((obj->rot.x * (M_PI / 180)));
    tube2 = bowserVisitYoshiBoard_TubeModel;
    tube2->rot.z = cosf((obj->rot.x * (M_PI / 180)));
    if ((obj->work[0] == 0) || !(obj->rot.x < -310.0f)) {
        angle = obj->rot.x - 5.0f;
        obj->rot.x = angle;
        if (angle <= -360.0f) {
            obj->rot.x = angle + 360.0f;
        }
    } else {
        tube3 = bowserVisitYoshiBoard_TubeModel;
        tube3->height = (sinf((obj->rot.y * (M_PI / 180))) * 4.0f) + bowserVisitYoshiBoard_TubePosTbl[1].y;
        angle2 = obj->rot.y + 5.0f;
        obj->rot.y = angle2;
        if (angle2 >= 360.0f) {
            obj->rot.y = angle2 - 360.0f;
        }
    }
}

// Closes the scene after the fade out and returns to the board.
void bowserVisitYoshiBoard_ExitWait(void) {
    if (WipeStatGet() == 0) {
        bowserVisitYoshiBoard_BackKill();
        bowserVisitYoshiBoard_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Starts the fade out when the scene has ended.
void bowserVisitYoshiBoard_ExitCheck(omObjData *obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(3, 16);
        HuAudSeqFadeOut(0x20);
        obj->func_ptr = bowserVisitYoshiBoard_ExitWait;
    }
}

// Creates the models of the scene.
void bowserVisitYoshiBoard_ModelInit(void) {
    Object *model;
    Object *model2;
    Object *model3;
    omObjData *obj;

    MBModelInit();
    MBMotionEndShiftInit();
    model = MBModelCreate(6, bowserVisitYoshiBoard_BowserMotions);
    bowserVisitYoshiBoard_BowserModel = model;
    model->coords.x = bowserVisitYoshiBoard_BowserPos.x;
    model->coords.y = bowserVisitYoshiBoard_BowserPos.y;
    model->coords.z = bowserVisitYoshiBoard_BowserPos.z;
    model->zScale = 1.5f;
    model->yScale = 1.5f;
    model->xScale = 1.5f;
    model2 = MBModelCreate(0x6E, NULL);
    bowserVisitYoshiBoard_TubeModel = model2;
    model2->coords.x = bowserVisitYoshiBoard_TubePosTbl[0].x;
    model2->coords.y = 0.0f;
    model2->height = bowserVisitYoshiBoard_TubePosTbl[0].y;
    model2->coords.z = bowserVisitYoshiBoard_TubePosTbl[0].z;
    model2->flags |= 1;
    obj = omAddObj(0x1000, 0, 0, -1, bowserVisitYoshiBoard_TubeMain);
    bowserVisitYoshiBoard_TubeObj = obj;
    obj->rot.x = -12.0f;
    obj->rot.y = 0.0f;
    obj->work[0] = 0;
    model3 = MBModelCreate(MBPlayerModelNoGet(bowserVisitYoshiBoard_PlayerNo) & 0xFF, (void *) bowserVisitYoshiBoard_PlayerMotions[GwPlayer[bowserVisitYoshiBoard_PlayerNo].character]);
    bowserVisitYoshiBoard_PlayerModel = model3;
    model3->coords.x = bowserVisitYoshiBoard_PlayerPos.x;
    model3->coords.y = bowserVisitYoshiBoard_PlayerPos.y;
    model3->coords.z = bowserVisitYoshiBoard_PlayerPos.z;
    MBVecDirGet(&model3->coords, &bowserVisitYoshiBoard_BowserModel->coords, &model3->rot);
    MBVecDirGet(&bowserVisitYoshiBoard_BowserModel->coords, &bowserVisitYoshiBoard_PlayerModel->coords, &bowserVisitYoshiBoard_BowserModel->rot);
}

// Removes the models of the scene.
void bowserVisitYoshiBoard_ModelKill(void) {
    omDelObj(bowserVisitYoshiBoard_TubeObj);
    MBModelKill(bowserVisitYoshiBoard_PlayerModel);
    MBModelKill(bowserVisitYoshiBoard_BowserModel);
    MBModelKill(bowserVisitYoshiBoard_TubeModel);
    MBMotionEndShiftClose();
}

// Sets up the camera and loads the background picture.
void bowserVisitYoshiBoard_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
    if (GwCommon.boardWork[5] != 0) {
        LoadBackgroundIndex(0x16);
    } else {
        LoadBackgroundIndex(0x17);
    }
}

// Removes the background picture.
void bowserVisitYoshiBoard_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
