// Board scene on Mario's Rainbow Castle: Toad sells a star for 20 coins, or Bowser sells a fake one for 40. boardWork[0] tells who is in front,
// 0: Toad, 1: Bowser. Afterwards the platform turns round.
#include "common.h"
#include "293A70.h"

void bowserVisitMarioBoard_StarGive(void);
void MBStatusFaceReset(s32, s32);

Object *bowserVisitMarioBoard_StarModel = NULL;
Object *bowserVisitMarioBoard_FakeStarModel = NULL;
s32 bowserVisitMarioBoard_IsMapRequested = 0; // the player wants to see the map first
s32 bowserVisitMarioBoard_StarTrail = 0; // the sparkles behind the star
Vec3f bowserVisitMarioBoard_PlatformPos = {-225.0f, -45.5f, 350.0f};
Vec3f bowserVisitMarioBoard_CenterPos = {-225.0f, -45.5f, 350.0f}; // Toad and Bowser stand 200 units away from this point
Vec3f bowserVisitMarioBoard_PlayerPos = {175.0f, -75.0f, 750.0f};
s32 bowserVisitMarioBoard_StarMesNo = 0x141; // first of the 6 messages after the purchase

s32 bowserVisitMarioBoard_BowserMotions[] = {2, 0xA006A, 0xA0068};
s32 bowserVisitMarioBoard_ToadMotions[] = {2, 0x70003, 0x70000};
s32 bowserVisitMarioBoard_MotionsMario[] = {3, 0x1000F, 0x1003E, 0x10095}; // motion files: how many, then their numbers
s32 bowserVisitMarioBoard_MotionsLuigi[] = {3, 0x2000F, 0x2003E, 0x20095};
s32 bowserVisitMarioBoard_MotionsPeach[] = {3, 0x6000F, 0x6003E, 0x60095};
s32 bowserVisitMarioBoard_MotionsYoshi[] = {3, 0x3000F, 0x3003E, 0x30095};
s32 bowserVisitMarioBoard_MotionsWario[] = {3, 0x4000F, 0x4003E, 0x40095};
s32 bowserVisitMarioBoard_MotionsDK[] = {3, 0x5000F, 0x5003E, 0x50095};

s32 *bowserVisitMarioBoard_PlayerMotions[] = { // the motion files of each character
    bowserVisitMarioBoard_MotionsMario,
    bowserVisitMarioBoard_MotionsLuigi,
    bowserVisitMarioBoard_MotionsPeach,
    bowserVisitMarioBoard_MotionsYoshi,
    bowserVisitMarioBoard_MotionsWario,
    bowserVisitMarioBoard_MotionsDK,
};

void sMBWinInputExec(s32 winId, s32 playerNo);
void bowserVisitMarioBoard_StarSell(void);
void bowserVisitMarioBoard_ToadMain(void);
void bowserVisitMarioBoard_BowserMain(void);
void bowserVisitMarioBoard_PlatformAngleSet(f32 angle);
extern Object *bowserVisitMarioBoard_BowserModel;
void bowserVisitMarioBoard_BackKill(void);
void bowserVisitMarioBoard_ModelKill(void);

extern Object *bowserVisitMarioBoard_PlayerModel;
extern void *bowserVisitMarioBoard_PlayerStandModel; // model 0x12 at the place of the player

void bowserVisitMarioBoard_Main(void);
void bowserVisitMarioBoard_ExitCheck(omObjData *obj);
void bowserVisitMarioBoard_ModelInit(void);
void bowserVisitMarioBoard_BackInit(void);

// Overlay entry: sets up the scene.
void bowserVisitMarioBoard_OvlEntry(void) {
    s32 wipeTime;

    bowserVisitMarioBoard_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(0x32, 0x32);
    bowserVisitMarioBoard_BackInit();
    bowserVisitMarioBoard_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(bowserVisitMarioBoard_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, bowserVisitMarioBoard_ExitCheck);
    if (GwCommon.boardWork[0] != 0) {
        PlayMusic(0x12);
    }
    wipeTime = 8;
    if (omovlevtno != 0) {
        SetFadeInTypeAndTime(6, wipeTime);
    } else {
        if (GwCommon.boardWork[0] != 0) {
            SetFadeInTypeAndTime(3, 0x10);
        } else {
            SetFadeInTypeAndTime(2, 0x10);
        }
    }
}

// Lets the player choose in the window and returns the number of the choice. For a computer player the key presses are made here.
s32 bowserVisitMarioBoard_ChoiceGet(s32 winId) {
    s16 input[4];
    s32 isCom = 0;
    u8 padBits[] = {1, 2, 4, 8};
    s32 i;
    
    for (i = 0; i < 4; i++) {
        if (i == bowserVisitMarioBoard_PlayerNo) {
            if (GwPlayer[i].flags & 1) {
                isCom = 1;
                input[GwPlayer[i].port] = -0x8000;
            } else {
                HuWinPadMaskSet(winId, padBits[GwPlayer[i].port]);
                input[GwPlayer[i].port] = -1;
            }
        } else {
            input[GwPlayer[i].port] = -0;
        }
    }
    if (isCom != 0) {
        HuWinAttrChange(winId, 2, 2);
        HuWinComKeyWait(input[0], input[1], input[2], input[3], MBWinComWaitGet());
    } else {
        HuWinComKeyGet(input[0], input[1], input[2], input[3]);
    }
    return HuWinChoiceWait(winId, 0, 1);
}

// The star flies from Toad to the player in 37 frames, and the player gets it.
void bowserVisitMarioBoard_StarGive(void) {
    Object *model;
    s32 i;

    MBMusicPauseFadeDown();
    PlaySound(0x44);
    PlaySound(0x6D);
    model = bowserVisitMarioBoard_StarModel = MBModelCreate(0x40, NULL);
    model->coords.x = bowserVisitMarioBoard_ToadModel->posX;
    model->coords.y = bowserVisitMarioBoard_ToadModel->posY + 200.0f;
    model->coords.z = bowserVisitMarioBoard_ToadModel->posZ;
    model->xScale = 0.5f;
    model->yScale = 0.5f;
    model->zScale = 0.5f;
    bowserVisitMarioBoard_StarTrail = (s32) MBTrailCreate(model, 0);
    for (i = 0; i <= 180; i += 5) {
        bowserVisitMarioBoard_StarModel->coords.x = (bowserVisitMarioBoard_PlayerPos.x - bowserVisitMarioBoard_ToadModel->posX) * i / 180.0f + bowserVisitMarioBoard_ToadModel->posX;
        bowserVisitMarioBoard_StarModel->coords.y = bowserVisitMarioBoard_ToadModel->posY + 200.0f + sinf(i * (M_PI / 180)) * 100.0f;
        bowserVisitMarioBoard_StarModel->coords.z = (bowserVisitMarioBoard_PlayerPos.z - bowserVisitMarioBoard_ToadModel->posZ) * i / 180.0f + bowserVisitMarioBoard_ToadModel->posZ;
        bowserVisitMarioBoard_StarModel->rot.x = sinf(i * 10 * (M_PI / 180));
        bowserVisitMarioBoard_StarModel->rot.z = cosf(i * 10 * (M_PI / 180));
        HuPrcVSleep();
    }
    PlaySound(0x474);
    MBStatusFaceReset(bowserVisitMarioBoard_PlayerNo, 1);
    MBPlayerVibrateSet(bowserVisitMarioBoard_PlayerNo, 4);
    MBModelKill(bowserVisitMarioBoard_StarModel);
    bowserVisitMarioBoard_StarModel = NULL;
    MBTrailStop((void *) bowserVisitMarioBoard_StarTrail);
    bowserVisitMarioBoard_StarTrail = 0;
    HuCharFaceMotionLink(*bowserVisitMarioBoard_PlayerModel->omObj1->model, GwPlayer[bowserVisitMarioBoard_PlayerNo].character, 0x81);
    MBVecDirGet(&bowserVisitMarioBoard_PlayerModel->coords, &Hu3DCameraCur->pos, &bowserVisitMarioBoard_PlayerModel->rot);
    MBMotionSet(bowserVisitMarioBoard_PlayerModel, 0, 0);
    GwPlayer[bowserVisitMarioBoard_PlayerNo].stars++;
    HuPrcSleep(36);
    CharFXPlay(0x443, GwPlayer[bowserVisitMarioBoard_PlayerNo].character);
    HuPrcSleep(48);
    MBMusicPauseFadeUp();
}

// Toad's part: too many stars, too few coins, or the sale.
void bowserVisitMarioBoard_ToadMain(void) {
    s16 winId;
    s16 win;
    void *mesNo;

    if (GwPlayer[bowserVisitMarioBoard_PlayerNo].stars >= 0x63) {
        PlaySound(0x467);
        win = CreateTextWindow(0x78, 0x3C, 0xD, 5);
        winId = win;
        mesNo = (void *)0x11D;
        LoadStringIntoWindow(winId, mesNo, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, bowserVisitMarioBoard_PlayerNo);
        HideTextWindow(win);
        return;
    }
    if (GwPlayer[bowserVisitMarioBoard_PlayerNo].coins < 0x14) {
        PlaySound(0x467);
        win = CreateTextWindow(0x78, 0x3C, 0xB, 5);
        winId = win;
        mesNo = (void *)0x118;
        LoadStringIntoWindow(winId, mesNo, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, bowserVisitMarioBoard_PlayerNo);
        HideTextWindow(win);
        return;
    }
    if (omovlevtno == 0) {
        PlaySound(0x465);
        MBMotionSet((Object *) bowserVisitMarioBoard_ToadModel, 0, 0);
        MBModelVelYZSet((Object *) bowserVisitMarioBoard_ToadModel, 40.0f, -5.0f);
        MBModelJumpWait((Object *) bowserVisitMarioBoard_ToadModel);
        MBMotionSet((Object *) bowserVisitMarioBoard_ToadModel, 1, 2);
    }
    bowserVisitMarioBoard_StarSell();
}

s32 MBStarMoveOvlCall(void);

// Asks the player, takes 20 coins and gives the star.
void bowserVisitMarioBoard_StarSell(void) {
    s16 winId;
    s32 choice;
    s32 stars;
    s32 i;
    s32 message;

    winId = CreateTextWindow(0x78, 0x3C, 0xD, 7);
    LoadStringIntoWindow(winId, (void *) 0x119, -1, -1);
    HuWinMesSpeedSet(winId, 0);
    ShowTextWindow(winId);
    while (HuWinStatGet(winId) != 0) {
        HuPrcVSleep();
    }
    choice = bowserVisitMarioBoard_ChoiceGet(winId);
    HideTextWindow(winId);
    // 0: buy the star, 1: no, 2: see the map
    if (choice == 2) {
        bowserVisitMarioBoard_IsMapRequested = 1;
    } else if (choice == 0) {
        MBCoinTakeCreate(bowserVisitMarioBoard_PlayerNo, -20);
        MBStarMoveOvlCall();
        winId = CreateTextWindow(0x78, 0x64, 0xD, 1);
        LoadStringIntoWindow(winId, (void *) 0x11B, -1, -1);
        HuWinMesSpeedSet(winId, 0);
        ShowTextWindow(winId);
        sMBWinInputExec(winId, bowserVisitMarioBoard_PlayerNo);
        HideTextWindow(winId);
        bowserVisitMarioBoard_StarGive();
        MBStatusFaceReset(bowserVisitMarioBoard_PlayerNo, 1);
        winId = CreateTextWindow(0x78, 0x3C, 0xD, 5);
        for (i = 0, stars = 0; i < 4; i++) {
            stars += GwPlayer[i].stars;
        }
        message = bowserVisitMarioBoard_StarMesNo + (stars - 1) % 6;
        if (message != 0) {
            LoadStringIntoWindow(winId, (void *) message, -1, -1);
        }
        HuWinMesSpeedSet(winId, 0);
        ShowTextWindow(winId);
        sMBWinInputExec(winId, bowserVisitMarioBoard_PlayerNo);
        HideTextWindow(winId);
    } else {
        winId = CreateTextWindow(0x78, 0x64, 0xA, 1);
        LoadStringIntoWindow(winId, (void *) 0x11A, -1, -1);
        HuWinMesSpeedSet(winId, 0);
        ShowTextWindow(winId);
        sMBWinInputExec(winId, bowserVisitMarioBoard_PlayerNo);
        HideTextWindow(winId);
    }
}

// The fake star comes to the player and is dropped.
void bowserVisitMarioBoard_FakeStarGive(void) {
    s32 i;

    MBMusicPauseFadeDown();
    PlaySound(0x44);
    bowserVisitMarioBoard_FakeStarModel = MBModelCreate(0x15, NULL);
    bowserVisitMarioBoard_FakeStarModel->coords.x = bowserVisitMarioBoard_BowserModel->coords.x;
    bowserVisitMarioBoard_FakeStarModel->coords.y = bowserVisitMarioBoard_BowserModel->coords.y + 200.0f;
    bowserVisitMarioBoard_FakeStarModel->coords.z = bowserVisitMarioBoard_BowserModel->coords.z;
    bowserVisitMarioBoard_FakeStarModel->omObj1->rot.x = 90.0f;
    bowserVisitMarioBoard_FakeStarModel->xScale = bowserVisitMarioBoard_FakeStarModel->yScale = bowserVisitMarioBoard_FakeStarModel->zScale = 0.5f;
    bowserVisitMarioBoard_StarTrail = MBTrailCreate(bowserVisitMarioBoard_FakeStarModel, 0);
    for (i = 72; i < 181; i += 3) {
        bowserVisitMarioBoard_FakeStarModel->coords.x = (bowserVisitMarioBoard_PlayerPos.x - bowserVisitMarioBoard_BowserModel->coords.x) * i / 180.0f + bowserVisitMarioBoard_BowserModel->coords.x;
        bowserVisitMarioBoard_FakeStarModel->coords.y = bowserVisitMarioBoard_BowserModel->coords.y + 200.0f + sinf(i * (M_PI / 180)) * 100.0f;
        bowserVisitMarioBoard_FakeStarModel->coords.z = (bowserVisitMarioBoard_PlayerPos.z - bowserVisitMarioBoard_BowserModel->coords.z) * i / 180.0f + bowserVisitMarioBoard_BowserModel->coords.z;
        bowserVisitMarioBoard_FakeStarModel->rot.x = sinf((i * 10) * (M_PI / 180));
        bowserVisitMarioBoard_FakeStarModel->rot.z = cosf((i * 10) * (M_PI / 180));
        HuPrcVSleep();
    }
    PlaySound(0x476);
    bowserVisitMarioBoard_FakeStarModel->rot.x = 0.0f;
    bowserVisitMarioBoard_FakeStarModel->rot.z = 1.0f;
    MBTrailStop((void *) bowserVisitMarioBoard_StarTrail);
    bowserVisitMarioBoard_StarTrail = 0;
    MBMotionShiftSetQuick(bowserVisitMarioBoard_PlayerModel, 2, 0);
    HuPrcSleep(70);
    MBMusicPauseFadeUp();
}

// Bowser's part: gives the fake star and takes 40 coins, or takes all coins when the player has fewer.
void bowserVisitMarioBoard_BowserMain(void) {
    s16 win;
    s16 win2;
    s16 win3;
    s16 win4;
    s16 win5;
    s32 payment;

    if (GwPlayer[bowserVisitMarioBoard_PlayerNo].coins == 0) {
        win = CreateTextWindow(0x3C, 0x3C, 0x13, 3);
        LoadStringIntoWindow(win, (void *)0x1E5, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, bowserVisitMarioBoard_PlayerNo);
        HideTextWindow(win);
        return;
    }
    if (GwPlayer[bowserVisitMarioBoard_PlayerNo].coins < 0x28) {
        win2 = CreateTextWindow(0x3C, 0x3C, 0x13, 2);
        LoadStringIntoWindow(win2, (void *)0x1E3, -1, -1);
        HuWinMesSpeedSet(win2, 0);
        ShowTextWindow(win2);
        sMBWinInputExec(win2, bowserVisitMarioBoard_PlayerNo);
        HideTextWindow(win2);
        win3 = CreateTextWindow(0x3C, 0x3C, 0x11, 2);
        LoadStringIntoWindow(win3, (void *)0x1E4, -1, -1);
        HuWinMesSpeedSet(win3, 0);
        ShowTextWindow(win3);
        PlaySound(0x469);
        sMBWinInputExec(win3, bowserVisitMarioBoard_PlayerNo);
        HideTextWindow(win3);
        payment = -GwPlayer[bowserVisitMarioBoard_PlayerNo].coins;
    } else {
        win4 = CreateTextWindow(0x3C, 0x3C, 0x13, 3);
        LoadStringIntoWindow(win4, (void *)0x1E1, -1, -1);
        HuWinMesSpeedSet(win4, 0);
        ShowTextWindow(win4);
        sMBWinInputExec(win4, bowserVisitMarioBoard_PlayerNo);
        HideTextWindow(win4);
        bowserVisitMarioBoard_FakeStarGive();
        win5 = CreateTextWindow(0x1E, 0x3C, 0x12, 2);
        LoadStringIntoWindow(win5, (void *)0x1E2, -1, -1);
        HuWinMesSpeedSet(win5, 0);
        ShowTextWindow(win5);
        PlaySound(0x469);
        sMBWinInputExec(win5, bowserVisitMarioBoard_PlayerNo);
        HideTextWindow(win5);
        payment = -0x28;
    }
    MBMotionSet(bowserVisitMarioBoard_BowserModel, 0, 0);
    MBMotionShiftSetQuick(bowserVisitMarioBoard_PlayerModel, 1, 0);
    MBCoinTakeCreate(bowserVisitMarioBoard_PlayerNo, payment);
    MBPlayerVibrateSet(bowserVisitMarioBoard_PlayerNo, 5);
    CharFXPlayPlayer(0x44A, bowserVisitMarioBoard_PlayerNo);
    HuPrcSleep(0x2D);
    MBMotionSet(bowserVisitMarioBoard_BowserModel, 1, 2);
}

// Turns the platform to an angle in degrees and puts the two on opposite sides of it.
void bowserVisitMarioBoard_PlatformAngleSet(f32 angle) {
    if (GwCommon.boardWork[0] != 0) {
        bowserVisitMarioBoard_BowserModel->coords.x = bowserVisitMarioBoard_CenterPos.x + sinf(angle * (M_PI / 180)) * 200.0f;
        bowserVisitMarioBoard_BowserModel->coords.z = bowserVisitMarioBoard_CenterPos.z + cosf(angle * (M_PI / 180)) * 200.0f;
        bowserVisitMarioBoard_BowserModel->rot.x = sinf(angle * (M_PI / 180));
        bowserVisitMarioBoard_BowserModel->rot.z = cosf(angle * (M_PI / 180));
        bowserVisitMarioBoard_PlatformModel->dirX = sinf(angle * (M_PI / 180));
        bowserVisitMarioBoard_PlatformModel->dirZ = cosf(angle * (M_PI / 180));
        bowserVisitMarioBoard_ToadModel->posX = bowserVisitMarioBoard_CenterPos.x - sinf(angle * (M_PI / 180)) * 200.0f;
        bowserVisitMarioBoard_ToadModel->posZ = bowserVisitMarioBoard_CenterPos.z - cosf(angle * (M_PI / 180)) * 200.0f;
        bowserVisitMarioBoard_ToadModel->dirX = -sinf(angle * (M_PI / 180));
        bowserVisitMarioBoard_ToadModel->dirZ = -cosf(angle * (M_PI / 180));
    } else {
        bowserVisitMarioBoard_ToadModel->posX = bowserVisitMarioBoard_CenterPos.x + sinf(angle * (M_PI / 180)) * 200.0f;
        bowserVisitMarioBoard_ToadModel->posZ = bowserVisitMarioBoard_CenterPos.z + cosf(angle * (M_PI / 180)) * 200.0f;
        bowserVisitMarioBoard_ToadModel->dirX = sinf(angle * (M_PI / 180));
        bowserVisitMarioBoard_ToadModel->dirZ = cosf(angle * (M_PI / 180));
        bowserVisitMarioBoard_PlatformModel->dirX = sinf(angle * (M_PI / 180));
        bowserVisitMarioBoard_PlatformModel->dirZ = cosf(angle * (M_PI / 180));
        bowserVisitMarioBoard_BowserModel->coords.x = bowserVisitMarioBoard_CenterPos.x - sinf(angle * (M_PI / 180)) * 200.0f;
        bowserVisitMarioBoard_BowserModel->coords.z = bowserVisitMarioBoard_CenterPos.z - cosf(angle * (M_PI / 180)) * 200.0f;
        bowserVisitMarioBoard_BowserModel->rot.x = -sinf(angle * (M_PI / 180));
        bowserVisitMarioBoard_BowserModel->rot.z = -cosf(angle * (M_PI / 180));
    }
}

// The scene itself: the part of the one in front, then half a turn of the platform.
void bowserVisitMarioBoard_Main(void) {
    f32 scale;
    f32 angle;
    s32 waitTime;

    waitTime = 8;
    if (omovlevtno == 0) {
        if (GwCommon.boardWork[0] == 0) {
            MBMusicFadeDown();
            waitTime = 0x1A;
        } else {
            HuPrcSleep(0x10);
            PlaySound(0x46A);
            waitTime = 0xA;
        }
    }
    HuPrcSleep(waitTime);
    if (GwCommon.boardWork[0] == 0) {
        bowserVisitMarioBoard_ToadMain();
        if (bowserVisitMarioBoard_StarModel != NULL) {
            MBModelKill(bowserVisitMarioBoard_StarModel);
        }
        bowserVisitMarioBoard_StarModel = NULL;
    } else {
        bowserVisitMarioBoard_BowserMain();
        if (bowserVisitMarioBoard_FakeStarModel != NULL) {
            // The fake star shrinks and vanishes
            scale = 0.5f;
            do {
                bowserVisitMarioBoard_FakeStarModel->zScale = scale;
                bowserVisitMarioBoard_FakeStarModel->yScale = scale;
                bowserVisitMarioBoard_FakeStarModel->xScale = scale;
                bowserVisitMarioBoard_FakeStarModel->coords.y = bowserVisitMarioBoard_FakeStarModel->coords.y - 20.0f;
                HuPrcVSleep();
                scale -= 0.1f;
            } while (scale > 0.0f);
            MBModelKill(bowserVisitMarioBoard_FakeStarModel);
            bowserVisitMarioBoard_FakeStarModel = NULL;
            MBPlayerVibrateSet(bowserVisitMarioBoard_PlayerNo, 5);
        }
    }
    HuPrcSleep(5);
    if (bowserVisitMarioBoard_IsMapRequested == 0) {
        MBModelDispOn(bowserVisitMarioBoard_BowserModel);
        MBModelDispOn((Object *) bowserVisitMarioBoard_ToadModel);
        if (GwCommon.boardWork[0] != 0) {
            HuAudSeqFadeOut(0x28);
        }
        PlaySound(0xE2);
        angle = 45.0f;
        do {
            bowserVisitMarioBoard_PlatformAngleSet(angle);
            HuPrcVSleep();
            angle -= 5.0f;
        } while (angle >= -135.0f);
        PlaySound(0xE4);
        GwCommon.boardWork[0] = (GwCommon.boardWork[0] + 1) & 1;
        HuPrcSleep(0xA);
    }
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Closes the scene after the fade out. Returns to the board, or shows the map and starts the scene again.
void bowserVisitMarioBoard_ExitWait(void) {
    if (WipeStatGet() == 0) {
        bowserVisitMarioBoard_BackKill();
        bowserVisitMarioBoard_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        if (bowserVisitMarioBoard_IsMapRequested == 0) {
            omOvlReturnEx(1);
            return;
        }
        MBEventEnd();
        MBEventReturnCall(0x57, bowserVisitMarioBoard_IsMapRequested);
    }
}

// Starts the fade out when the scene has ended.
void bowserVisitMarioBoard_ExitCheck(omObjData *obj) {
    s32 wipeTime;

    if (omSysExitReq != 0) {
        wipeTime = 8;
        if (bowserVisitMarioBoard_IsMapRequested != 0) {
            InitFadeOut(6, wipeTime);
        } else {
            if (GwCommon.boardWork[0] != 0) {
                InitFadeOut(3, 0x10);
            } else {
                InitFadeOut(2, 0x10);
            }
        }
        obj->func_ptr = bowserVisitMarioBoard_ExitWait;
    }
}

// Creates the models of the scene.
void bowserVisitMarioBoard_ModelInit(void) {
    Object *model;
    Object *model2;
    Object *model3;
    Object *model4;
    Object *var_a0;

    MBModelInit();
    model = MBModelCreate(0x14, NULL);
    bowserVisitMarioBoard_PlatformModel = model;
    model->coords.x = bowserVisitMarioBoard_PlatformPos.x;
    model->coords.y = bowserVisitMarioBoard_PlatformPos.y;
    model->coords.z = bowserVisitMarioBoard_PlatformPos.z;
    model->zScale = 1.5f;
    model->yScale = 1.5f;
    model->xScale = 1.5f;
    Hu3DModelTaskModeSet(*model->omObj1->model, 0);
    model2 = MBModelCreate(MBPlayerModelNoGet(bowserVisitMarioBoard_PlayerNo) & 0xFF, bowserVisitMarioBoard_PlayerMotions[GwPlayer[bowserVisitMarioBoard_PlayerNo].character]);
    bowserVisitMarioBoard_PlayerModel = model2;
    HuCharFaceMotionLoad(*model2->omObj1->model, GwPlayer[bowserVisitMarioBoard_PlayerNo].character, 0x80);
    *(f32 *) ((u8 *) &bowserVisitMarioBoard_PlayerModel->coords) = bowserVisitMarioBoard_PlayerPos.x;
    bowserVisitMarioBoard_PlayerModel->coords.y = bowserVisitMarioBoard_PlayerPos.y;
    bowserVisitMarioBoard_PlayerModel->coords.z = bowserVisitMarioBoard_PlayerPos.z;
    model3 = MBModelCreate(0x12, NULL);
    bowserVisitMarioBoard_PlayerStandModel = model3;
    model3->coords.x = bowserVisitMarioBoard_PlayerPos.x;
    model3->coords.y = bowserVisitMarioBoard_PlayerPos.y;
    model3->coords.z = bowserVisitMarioBoard_PlayerPos.z;
    model4 = MBModelCreate(0x6C, bowserVisitMarioBoard_BowserMotions);
    bowserVisitMarioBoard_BowserModel = model4;
    model4->coords.x = bowserVisitMarioBoard_CenterPos.x;
    model4->coords.y = bowserVisitMarioBoard_CenterPos.y;
    model4->coords.z = bowserVisitMarioBoard_CenterPos.z + 200.0f;
    model4->zScale = 1.5f;
    model4->yScale = 1.5f;
    model4->xScale = 1.5f;
    Hu3DModelTaskModeSet(*model4->omObj1->model, 0);
    var_a0 = MBModelCreate(7, bowserVisitMarioBoard_ToadMotions);
    bowserVisitMarioBoard_ToadModel = var_a0;
    var_a0->coords.x = bowserVisitMarioBoard_CenterPos.x;
    var_a0->coords.y = bowserVisitMarioBoard_CenterPos.y;
    var_a0->coords.z = bowserVisitMarioBoard_CenterPos.z + 200.0f;
    if (GwCommon.boardWork[0] == 0) {
        var_a0 = bowserVisitMarioBoard_BowserModel;
    }
    MBModelDispOff(var_a0);
    Hu3DModelAttrChange(*bowserVisitMarioBoard_BowserModel->omObj2->model, 0x180, 0x80);
    Hu3DModelAttrChange(**(s16 **) ((u8 *) (*(void **) ((u8 *) bowserVisitMarioBoard_ToadModel + 0x40)) + 0x40), 0x180, 0x80);
    Hu3DModelRemakeStatic(*bowserVisitMarioBoard_BowserModel->omObj2->model);
    Hu3DModelRemakeStatic(**(s16 **) ((u8 *) (*(void **) ((u8 *) bowserVisitMarioBoard_ToadModel + 0x40)) + 0x40));
    bowserVisitMarioBoard_PlatformAngleSet(45.0f);
    MBVecDirGet(&bowserVisitMarioBoard_PlayerModel->coords, &bowserVisitMarioBoard_BowserModel->coords, &bowserVisitMarioBoard_PlayerModel->rot);
    MBVecDirGet(bowserVisitMarioBoard_PlayerStandModel + 0xC, &bowserVisitMarioBoard_BowserModel->coords, bowserVisitMarioBoard_PlayerStandModel + 0x18);
}

// Removes the models of the scene.
void bowserVisitMarioBoard_ModelKill(void) {
    MBModelKill(bowserVisitMarioBoard_BowserModel);
    MBModelKill(bowserVisitMarioBoard_ToadModel);
    MBModelKill(bowserVisitMarioBoard_PlatformModel);
    MBModelKill(bowserVisitMarioBoard_PlayerModel);
    MBModelKill(bowserVisitMarioBoard_PlayerStandModel);
    if (bowserVisitMarioBoard_StarModel != NULL) {
        MBModelKill(bowserVisitMarioBoard_StarModel);
    }
    if (bowserVisitMarioBoard_FakeStarModel != NULL) {
        MBModelKill(bowserVisitMarioBoard_FakeStarModel);
    }
    if (bowserVisitMarioBoard_StarTrail != NULL) {
        MBTrailStop(bowserVisitMarioBoard_StarTrail);
    }
}

// Sets up the camera and loads the background picture.
void bowserVisitMarioBoard_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
    LoadBackgroundIndex(0x32);
}

// Removes the background picture.
void bowserVisitMarioBoard_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
