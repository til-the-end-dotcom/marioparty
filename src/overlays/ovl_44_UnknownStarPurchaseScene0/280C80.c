// Board scene of all boards: Toad sells a star for 20 coins.
#include "common.h"
#include "280C80.h"

void unknownStarPurchaseScene0_BackKill(void);
void unknownStarPurchaseScene0_ModelKill(void);
extern s32 unknownStarPurchaseScene0_ToadMotions[];

extern s32 unknownStarPurchaseScene0_PlayerMotions[];
extern Object *unknownStarPurchaseScene0_ToadModel;
extern Object *unknownStarPurchaseScene0_PlayerModel;
extern s32 unknownStarPurchaseScene0_BackNoTbl[];

void unknownStarPurchaseScene0_Main(void);
void unknownStarPurchaseScene0_ExitCheck(omObjData *obj);

void unknownStarPurchaseScene0_BackInit(void);

void unknownStarPurchaseScene0_ModelInit(void);

extern s32 unknownStarPurchaseScene0_MotionsMario[];
extern s32 unknownStarPurchaseScene0_MotionsLuigi[];
extern s32 unknownStarPurchaseScene0_MotionsPeach[];
extern s32 unknownStarPurchaseScene0_MotionsYoshi[];
extern s32 unknownStarPurchaseScene0_MotionsWario[];
extern s32 unknownStarPurchaseScene0_MotionsDK[];

s32 unknownStarPurchaseScene0_IsMapRequested = 0; // the player wants to see the map first
s32 unknownStarPurchaseScene0_StarTrail = 0; // the sparkles behind the star
s32 unknownStarPurchaseScene0_IsMusicStopped = 0; // the music fades out at the end of the scene
s32 unknownStarPurchaseScene0_BackNoTbl[] = { 2, 11, 20, 29, 41, 49, 58, 71 }; // background picture of each board

Vec3f unknownStarPurchaseScene0_ToadPosTbl[] = { // place of Toad on each board
    { -80.0f, 0.0f, 1310.0f },
    { -80.0f, 0.0f, 1310.0f },
    { -80.0f, 0.0f, 1310.0f },
    { -80.0f, 0.0f, 1310.0f },
    { -80.0f, 0.0f, 1310.0f },
    { -80.0f, 0.0f, 1310.0f },
    { -80.0f, 0.0f, 1310.0f },
    { -80.0f, 0.0f, 1310.0f },
};

Vec3f unknownStarPurchaseScene0_PlayerPosTbl[] = { // place of the player on each board
    { 80.0f, 0.0f, 1520.0f },
    { 80.0f, 0.0f, 1520.0f },
    { 80.0f, 0.0f, 1520.0f },
    { 80.0f, 0.0f, 1520.0f },
    { 80.0f, 0.0f, 1520.0f },
    { 80.0f, 0.0f, 1520.0f },
    { 80.0f, 0.0f, 1520.0f },
    { 80.0f, 0.0f, 1520.0f },
};

// first of the 6 messages after the purchase, for each board
s32 unknownStarPurchaseScene0_StarMesTbl[] = { 286, 293, 300, 307, 314, 321, 328, 335 };
s32 unknownStarPurchaseScene0_MotionsMario[] = { 1, 0x1000F }; // motion files: how many, then their numbers
s32 unknownStarPurchaseScene0_MotionsLuigi[] = { 1, 0x2000F };
s32 unknownStarPurchaseScene0_MotionsPeach[] = { 1, 0x6000F };
s32 unknownStarPurchaseScene0_MotionsYoshi[] = { 1, 0x3000F };
s32 unknownStarPurchaseScene0_MotionsWario[] = { 1, 0x4000F };
s32 unknownStarPurchaseScene0_MotionsDK[] = { 1, 0x5000F };

s32 unknownStarPurchaseScene0_PlayerMotions[] = { // the motion files of each character
    (s32) unknownStarPurchaseScene0_MotionsMario, (s32) unknownStarPurchaseScene0_MotionsLuigi,
    (s32) unknownStarPurchaseScene0_MotionsPeach, (s32) unknownStarPurchaseScene0_MotionsYoshi,
    (s32) unknownStarPurchaseScene0_MotionsWario, (s32) unknownStarPurchaseScene0_MotionsDK,
};

s32 unknownStarPurchaseScene0_ToadMotions[] = { 2, 0x70003, 0x70000 };

// Overlay entry: sets up the scene.
void unknownStarPurchaseScene0_OvlEntry(void) {
    unknownStarPurchaseScene0_BoardNo = GwSystem.curBoardIndex;
    unknownStarPurchaseScene0_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(50, 50);
    unknownStarPurchaseScene0_BackInit();
    unknownStarPurchaseScene0_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(unknownStarPurchaseScene0_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, unknownStarPurchaseScene0_ExitCheck);
    if (omovlevtno != 0) {
        SetFadeInTypeAndTime(6, 8);
    } else {
        SetFadeInTypeAndTime(2, 0x10);
    }
}

// Lets the player choose in the window and returns the number of the choice. For a computer player the key presses are made here.
s32 unknownStarPurchaseScene0_ChoiceGet(s32 winId) {
    s16 input[4];
    s32 isCom = 0;
    u8 padBits[] = {1, 2, 4, 8};
    s32 i;
    
    for (i = 0; i < 4; i++) {
        if (i == unknownStarPurchaseScene0_PlayerNo) {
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

void MBStatusFaceReset(s32, s32);

// The star flies from Toad to the player in 37 frames, and the player gets it.
void unknownStarPurchaseScene0_StarGive(void) {
    s32 i;
    f32 angle;

    MBMusicPauseFadeDown();
    PlaySound(0x44);
    PlaySound(0x6D);
    unknownStarPurchaseScene0_StarModel = MBModelCreate(0x40, NULL);
    HuVecCopyXYZ(&unknownStarPurchaseScene0_StarModel->coords, unknownStarPurchaseScene0_ToadPosTbl[unknownStarPurchaseScene0_BoardNo].x, unknownStarPurchaseScene0_ToadPosTbl[unknownStarPurchaseScene0_BoardNo].y + 200.0f, unknownStarPurchaseScene0_ToadPosTbl[unknownStarPurchaseScene0_BoardNo].z);
    HuVecCopyXYZ(&unknownStarPurchaseScene0_StarModel->xScale, 0.5f, 0.5f, 0.5f);
    unknownStarPurchaseScene0_StarTrail = (s32) MBTrailCreate(unknownStarPurchaseScene0_StarModel, 0);
    for (i = 0; i < 181; i += 5) {
        HuVecCopyXYZ(&unknownStarPurchaseScene0_StarModel->coords,
            (unknownStarPurchaseScene0_PlayerPosTbl[unknownStarPurchaseScene0_BoardNo].x - unknownStarPurchaseScene0_ToadPosTbl[unknownStarPurchaseScene0_BoardNo].x) * i / 180.0f + unknownStarPurchaseScene0_ToadPosTbl[unknownStarPurchaseScene0_BoardNo].x,
            unknownStarPurchaseScene0_ToadPosTbl[unknownStarPurchaseScene0_BoardNo].y + 200.0f + sinf(i * (M_PI / 180)) * 100.0f,
            unknownStarPurchaseScene0_ToadPosTbl[unknownStarPurchaseScene0_BoardNo].z + (unknownStarPurchaseScene0_PlayerPosTbl[unknownStarPurchaseScene0_BoardNo].z - unknownStarPurchaseScene0_ToadPosTbl[unknownStarPurchaseScene0_BoardNo].z) * i / 180.0);
        unknownStarPurchaseScene0_StarModel->rot.x = sinf(angle = i * 10 * (M_PI / 180));
        unknownStarPurchaseScene0_StarModel->rot.z = cosf(angle);
        HuPrcVSleep();
    }
    // The star has arrived
    PlaySound(0x474);
    MBStatusFaceReset(unknownStarPurchaseScene0_PlayerNo, 1);
    MBPlayerVibrateSet(unknownStarPurchaseScene0_PlayerNo, 4);
    MBModelKill(unknownStarPurchaseScene0_StarModel);
    unknownStarPurchaseScene0_StarModel = NULL;
    MBTrailStop((void *) unknownStarPurchaseScene0_StarTrail);
    unknownStarPurchaseScene0_StarTrail = 0;
    HuCharFaceMotionLink(*unknownStarPurchaseScene0_PlayerModel->omObj1->model, GwPlayer[unknownStarPurchaseScene0_PlayerNo].character, 0x81);
    MBVecDirGet(&unknownStarPurchaseScene0_PlayerModel->coords, &Hu3DCameraCur->pos, &unknownStarPurchaseScene0_PlayerModel->rot);
    MBMotionSet(unknownStarPurchaseScene0_PlayerModel, 0, 0);
    GwPlayer[unknownStarPurchaseScene0_PlayerNo].stars++;
    HuPrcSleep(36);
    CharFXPlay(0x443, GwPlayer[unknownStarPurchaseScene0_PlayerNo].character);
    HuPrcSleep(48);
    MBMusicPauseFadeUp();
    // On boards 1 and 2 the music goes on after the scene
    if (unknownStarPurchaseScene0_BoardNo != 1 && unknownStarPurchaseScene0_BoardNo != 2) {
        unknownStarPurchaseScene0_IsMusicStopped = 1;
    }
}

s32 MBStarMoveOvlCall(void);
void sMBWinInputExec(s32 winId, s32 playerNo);

// The scene itself: Toad offers the star, takes 20 coins and gives it, or says why there is no star.
void unknownStarPurchaseScene0_Main(void) {
    s16 win;
    s32 choice;
    s32 message;
    s32 i;
    s32 total;

    if (omovlevtno != 0) {
        HuPrcSleep(8);
    } else {
        MBMusicFadeDown();
        HuPrcSleep(16);
        if (GwPlayer[unknownStarPurchaseScene0_PlayerNo].stars >= 99) {
            PlaySound(0x467);
        } else if (GwPlayer[unknownStarPurchaseScene0_PlayerNo].coins < 20) {
            PlaySound(0x467);
        } else {
            PlaySound(0x465);
        }
    }
    if (GwPlayer[unknownStarPurchaseScene0_PlayerNo].stars >= 99) {
        win = CreateTextWindow(0x78, 0x3C, 13, 5);
        LoadStringIntoWindow(win, (void *) 0x11D, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, unknownStarPurchaseScene0_PlayerNo);
        HideTextWindow(win);
    } else if (GwPlayer[unknownStarPurchaseScene0_PlayerNo].coins < 20) {
        win = CreateTextWindow(0x78, 0x3C, 11, 5);
        LoadStringIntoWindow(win, (void *) 0x118, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, unknownStarPurchaseScene0_PlayerNo);
        HideTextWindow(win);
    } else {
        if (omovlevtno == 0) {
            MBMotionSet(unknownStarPurchaseScene0_ToadModel, 0, 0);
            MBModelVelYZSet(unknownStarPurchaseScene0_ToadModel, 40.0f, -5.0f);
            MBModelJumpWait(unknownStarPurchaseScene0_ToadModel);
            MBMotionSet(unknownStarPurchaseScene0_ToadModel, 1, 2);
        }
        win = CreateTextWindow(0x78, 0x3C, 12, 7);
        LoadStringIntoWindow(win, (void *) 0x119, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        while (HuWinStatGet(win) != 0) {
            HuPrcVSleep();
        }
        choice = unknownStarPurchaseScene0_ChoiceGet(win);
        HideTextWindow(win);
        // 0: buy the star, 1: no, 2: see the map
        if (choice == 2) {
            unknownStarPurchaseScene0_IsMapRequested = 1;
        } else if (choice == 0) {
            MBCoinTakeCreate(unknownStarPurchaseScene0_PlayerNo, -20);
            MBStarMoveOvlCall();
            win = CreateTextWindow(0x78, 0x64, 13, 1);
            LoadStringIntoWindow(win, (void *) 0x11B, -1, -1);
            HuWinMesSpeedSet(win, 0);
            ShowTextWindow(win);
            sMBWinInputExec(win, unknownStarPurchaseScene0_PlayerNo);
            HideTextWindow(win);
            unknownStarPurchaseScene0_StarGive();
            MBStatusFaceReset(unknownStarPurchaseScene0_PlayerNo, 1);
            win = CreateTextWindow(0x78, 0x3C, 13, 5);
            // The text after the purchase depends on how many stars all players have together (6 texts for each board)
            for (i = 0, total = 0; i < 4; i++) {
                total += GwPlayer[i].stars;
            }
            message = unknownStarPurchaseScene0_StarMesTbl[unknownStarPurchaseScene0_BoardNo] + (total - 1) % 6;
            if (message != 0) {
                LoadStringIntoWindow(win, (void *) message, -1, -1);
            }
            HuWinMesSpeedSet(win, 0);
            ShowTextWindow(win);
            sMBWinInputExec(win, unknownStarPurchaseScene0_PlayerNo);
            HideTextWindow(win);
        } else {
            win = CreateTextWindow(0x78, 0x64, 9, 1);
            LoadStringIntoWindow(win, (void *) 0x11A, -1, -1);
            HuWinMesSpeedSet(win, 0);
            ShowTextWindow(win);
            sMBWinInputExec(win, unknownStarPurchaseScene0_PlayerNo);
            HideTextWindow(win);
        }
    }
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Closes the scene after the fade out. Returns to the board, or shows the map and starts the scene again.
void unknownStarPurchaseScene0_ExitWait(void) {
    if (WipeStatGet() == 0) {
        unknownStarPurchaseScene0_BackKill();
        unknownStarPurchaseScene0_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        if (unknownStarPurchaseScene0_StarModel != NULL) {
            MBModelKill(unknownStarPurchaseScene0_StarModel);
        }
        if (unknownStarPurchaseScene0_IsMapRequested == 0) {
            omOvlReturnEx(1);
            return;
        }
        MBEventEnd();
        MBEventReturnCall(0x44, unknownStarPurchaseScene0_IsMapRequested);
    }
}

// Starts the fade out when the scene has ended.
void unknownStarPurchaseScene0_ExitCheck(omObjData *obj) {
    s32 wipeType;

    if (omSysExitReq != 0) {
        wipeType = 6;
        if (unknownStarPurchaseScene0_IsMapRequested != 0) {
            InitFadeOut(wipeType, 8);
        } else {
            wipeType = 2;
            if (unknownStarPurchaseScene0_IsMusicStopped != 0) {
                HuAudSeqFadeOut(0x20);
                wipeType = 2;
            }
            InitFadeOut(wipeType, 0x10);
        }
        obj->func_ptr = unknownStarPurchaseScene0_ExitWait;
    }
}

// Creates the models of the scene.
void unknownStarPurchaseScene0_ModelInit(void) {
    Vec3f middlePos;
    Object *model;
    Object *model2;

    MBModelInit();
    unknownStarPurchaseScene0_ToadModel = model = MBModelCreate(7, unknownStarPurchaseScene0_ToadMotions);
    model->coords.x = unknownStarPurchaseScene0_ToadPosTbl[unknownStarPurchaseScene0_BoardNo].x;
    model->coords.y = unknownStarPurchaseScene0_ToadPosTbl[unknownStarPurchaseScene0_BoardNo].y;
    model->coords.z = unknownStarPurchaseScene0_ToadPosTbl[unknownStarPurchaseScene0_BoardNo].z;
    model2 = MBModelCreate(MBPlayerModelNoGet(unknownStarPurchaseScene0_PlayerNo) & 0xFF, (void *) unknownStarPurchaseScene0_PlayerMotions[GwPlayer[unknownStarPurchaseScene0_PlayerNo].character]);
    unknownStarPurchaseScene0_PlayerModel = model2;
    model2->coords.x = unknownStarPurchaseScene0_PlayerPosTbl[unknownStarPurchaseScene0_BoardNo].x;
    model2->coords.y = unknownStarPurchaseScene0_PlayerPosTbl[unknownStarPurchaseScene0_BoardNo].y;
    model2->coords.z = unknownStarPurchaseScene0_PlayerPosTbl[unknownStarPurchaseScene0_BoardNo].z;
    HuCharFaceMotionLoad(*model2->omObj1->model, GwPlayer[unknownStarPurchaseScene0_PlayerNo].character, 0x80);
    // Toad looks at the point half way between the camera and the player
    middlePos.x = (Hu3DCameraCur->pos.x + *(f32 *) (&unknownStarPurchaseScene0_PlayerModel->coords)) / 2.0f;
    middlePos.y = (Hu3DCameraCur->pos.y + unknownStarPurchaseScene0_PlayerModel->coords.y) / 2.0f;
    middlePos.z = (Hu3DCameraCur->pos.z + unknownStarPurchaseScene0_PlayerModel->coords.z) / 2.0f;
    MBVecDirGet(&unknownStarPurchaseScene0_ToadModel->coords, (Vec3f *) &middlePos, &unknownStarPurchaseScene0_ToadModel->rot);
    MBVecDirGet(&unknownStarPurchaseScene0_PlayerModel->coords, &unknownStarPurchaseScene0_ToadModel->coords, &unknownStarPurchaseScene0_PlayerModel->rot);
}

// Removes the models of the scene.
void unknownStarPurchaseScene0_ModelKill(void) {
    MBModelKill(unknownStarPurchaseScene0_ToadModel);
    MBModelKill(unknownStarPurchaseScene0_PlayerModel);
    if (unknownStarPurchaseScene0_StarTrail != NULL) {
        MBTrailStop(unknownStarPurchaseScene0_StarTrail);
    }
}

// Sets up the camera and loads the background picture.
void unknownStarPurchaseScene0_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
    switch (unknownStarPurchaseScene0_BoardNo) {
        case 2:
            if (GwCommon.boardWork[5] == 0) {
                LoadBackgroundIndex(0x16);
            } else {
                LoadBackgroundIndex(0x17);
            }
            break;
        case 3:
            switch (GwPlayer[unknownStarPurchaseScene0_PlayerNo].cur_chain) {
                case 2:
                    LoadBackgroundIndex(0x1D);
                    break;
                case 3:
                    LoadBackgroundIndex(0x21);
                    break;
                case 8:
                    LoadBackgroundIndex(0x1F);
                    break;
                case 1:
                    LoadBackgroundIndex(0x20);
                    break;
                case 0:
                default:
                    LoadBackgroundIndex(0x1E);
                    break;
            }
            break;
        default:
            LoadBackgroundIndex(unknownStarPurchaseScene0_BackNoTbl[unknownStarPurchaseScene0_BoardNo]);
            break;
    }
}

// Removes the background picture.
void unknownStarPurchaseScene0_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
