// Board scene on Peach's Birthday Cake: the Flower Lottery. For 10 coins the player picks one of up to four seeds,
// and the seed decides which way the player goes.
#include "common.h"
#include "2888A0.h"

void MBSprSlotInit(void);
void HuWinChoiceDisable(s32, s16);
void sMBWinInputExec(s32 winId, s32 playerNo);
s32 MBSprSlotCreate(s32 dataNum, u16 prio, s16 x, s16 y);

extern s32 flowerLotteryPeachBoard_MotionsMario[];
extern s32 flowerLotteryPeachBoard_MotionsLuigi[];
extern s32 flowerLotteryPeachBoard_MotionsPeach[];
extern s32 flowerLotteryPeachBoard_MotionsYoshi[];
extern s32 flowerLotteryPeachBoard_MotionsWario[];
extern s32 flowerLotteryPeachBoard_MotionsDK[];

Object *flowerLotteryPeachBoard_FlowerModel = NULL; // what grows from the seed, one model for won and one for lost
Object *flowerLotteryPeachBoard_SeedModels[4] = { 0 };

Vec3f flowerLotteryPeachBoard_SeedPosTbl[] = {
    { -250.0f, 300.0f, 1000.0f },
    { -200.0f, 300.0f, 1000.0f },
    { -150.0f, 300.0f, 1000.0f },
    { -100.0f, 300.0f, 1000.0f },
};

Vec3f flowerLotteryPeachBoard_SeedThrowPos = { -175.0f, -100.0f, 1000.0f }; // the picked seed moves here before it is thrown
Vec3f flowerLotteryPeachBoard_GoombaPos = { -175.0f, 0.0f, 935.0f };

// 0: where the Goomba steps aside to, 1: where the flower starts below the ground, 2: where it ends
Vec3f flowerLotteryPeachBoard_FlowerPosTbl[] = {
    { 295.0f, 0.0f, 785.0f },
    { -200.0f, -235.0f, 1310.0f },
    { -100.0f, 0.0f, 1310.0f },
};

Vec3f flowerLotteryPeachBoard_PlayerPos = { 115.0f, 0.0f, 1520.0f };
s32 flowerLotteryPeachBoard_MotionsMario[] = { 2, 0x1003A, 0x1003F }; // motion files: how many, then their numbers
s32 flowerLotteryPeachBoard_MotionsLuigi[] = { 2, 0x2003A, 0x2003F };
s32 flowerLotteryPeachBoard_MotionsPeach[] = { 2, 0x6003A, 0x6003F };
s32 flowerLotteryPeachBoard_MotionsYoshi[] = { 2, 0x3003A, 0x3003F };
s32 flowerLotteryPeachBoard_MotionsWario[] = { 2, 0x4003A, 0x4003F };
s32 flowerLotteryPeachBoard_MotionsDK[] = { 2, 0x5003A, 0x5003F };

s32 flowerLotteryPeachBoard_PlayerMotions[] = { // the motion files of each character
    (s32) flowerLotteryPeachBoard_MotionsMario, (s32) flowerLotteryPeachBoard_MotionsLuigi,
    (s32) flowerLotteryPeachBoard_MotionsPeach, (s32) flowerLotteryPeachBoard_MotionsYoshi,
    (s32) flowerLotteryPeachBoard_MotionsWario, (s32) flowerLotteryPeachBoard_MotionsDK,
};

u8 flowerLotteryPeachBoard_SeedWorkNo[] = { 20, 21, 22, 23 }; // number of the boardWork entry of each seed
s32 flowerLotteryPeachBoard_WinMotions[] = { 1, 0xA00A7 };
s32 flowerLotteryPeachBoard_LoseMotions[] = { 1, 0xA00A9 };

// boardWork[18]: seeds that are left, [19]: the winning seed, [20] to [23]: who took each seed (-1: nobody),
// [24]: result for the board, 1: won
// Overlay entry: sets up the scene.
void flowerLotteryPeachBoard_OvlEntry(void) {
    flowerLotteryPeachBoard_PlayerNo = GwSystem.curPlayerIndex;
    // Starts a new round of four seeds when fewer than 1 or more than 3 are left
    if (((u16)GwCommon.boardWork[18] - 1) >= 3U) {
        GwCommon.boardWork[18] = 4U;
        GwCommon.boardWork[19] = rand8() & 3 & 0xFF;
        GwCommon.boardWork[20] = GwCommon.boardWork[21] = GwCommon.boardWork[22] = GwCommon.boardWork[23] = -1;
    }
    omInitObjMan(50, 10);
    flowerLotteryPeachBoard_BackInit();
    flowerLotteryPeachBoard_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(flowerLotteryPeachBoard_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &flowerLotteryPeachBoard_ExitCheck);
    SetFadeInTypeAndTime(1, 0x10);
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, 100.0f, 100.0f, 300.0f);
}

// Lets the player pick one of the seeds that are left. A computer player picks at random.
s32 flowerLotteryPeachBoard_SeedChoiceGet(s32 winId, u8 *isLeft) {
    s16 input[4];
    s32 isCpu = 0;
    u8 buttons[4] = {1, 2, 4, 8};
    s32 repeat = 8;
    s32 count;
    s32 pick;
    s32 i;
    s32 noInput;

    for (i = 0; i < 4; i++) {
        if (i == flowerLotteryPeachBoard_PlayerNo) {
            if (GwPlayer[i].flags & 1) {
                isCpu = 1;
                input[GwPlayer[i].port] = D_JPAD;
            } else {
                HuWinPadMaskSet(winId, buttons[GwPlayer[i].port]);
                noInput = -1;
                input[(GwPlayer + i)->port] = noInput;
            }
        } else {
            input[GwPlayer[i].port] = 0;
        }
    }
    if (isCpu != 0) {
        count = 0;
        pick = rand8() % flowerLotteryPeachBoard_SeedLeftNum;
        HuWinAttrChange(winId, 2, 2);
        for (i = 0; i < 4; i++) {
            if (isLeft[i] != 0) {
                if (pick == 0) {
                    input[GwPlayer[flowerLotteryPeachBoard_PlayerNo].port] = A_BUTTON;
                    if (i == 0) {
                        repeat = 16;
                    }
                }
                pick--;
            }
            if (count == 0) {
                HuWinComKeyWait(input[0], input[1], input[2], input[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(input[0], input[1], input[2], input[3], repeat);
            }
            count++;
            if ((isLeft[i] != 0) & (pick == -1)) {
                break;
            }
        }
    } else {
        HuWinComKeyGet(input[0], input[1], input[2], input[3]);
    }
    for (i = 0; i < 4; i++) {
        if (isLeft[i] == 0) {
            HuWinChoiceDisable(winId, i);
        }
    }
    i = 0;
    do {
        i = HuWinChoiceWait(winId, i, 1);
    } while (isLeft[i] == 0);
    return i;
}

// The scene itself: the Goomba takes the coins, the player picks a seed, and the Goomba plants it.
void flowerLotteryPeachBoard_Main(void) {
    char text[8];
    u8 isLeft[4];
    s32 window;
    s32 cost;
    s32 pick;
    s32 i;

    MBMusicFadeDown();
    HuPrcSleep(26);
    if (GwPlayer[flowerLotteryPeachBoard_PlayerNo].coins == 0) {
        window = CreateTextWindow(35, 60, 20, 3);
        LoadStringIntoWindow(window, (void *) 0x1AE, -1, -1);
        // Players with fewer than 10 coins pay what they have
        cost = 0;
    } else if (GwPlayer[flowerLotteryPeachBoard_PlayerNo].coins < 10) {
        window = CreateTextWindow(35, 60, 20, 3);
        cost = GwPlayer[flowerLotteryPeachBoard_PlayerNo].coins;
        sprintf(text, "%d", cost);
        HuWinInsertMesSet(window, text, 0);
        LoadStringIntoWindow(window, (void *) 0x1AD, -1, -1);
    } else {
        window = CreateTextWindow(35, 60, 20, 3);
        LoadStringIntoWindow(window, (void *) 0x1A7, -1, -1);
        cost = 10;
    }
    HuWinMesSpeedSet(window, 0);
    ShowTextWindow(window);
    PlaySound(0x435);
    sMBWinInputExec(window, flowerLotteryPeachBoard_PlayerNo);
    HideTextWindow(window);
    if (cost != 0) {
        MBCoinTakeCreate(flowerLotteryPeachBoard_PlayerNo, -cost);
        HuPrcSleep(30);
    }
    window = CreateTextWindow(140, 40, 11, 7);
    flowerLotteryPeachBoard_SeedLeftNum = 0;
    for (i = 0; i < 4; i++) {
        if (GwCommon.boardWork[flowerLotteryPeachBoard_SeedWorkNo[i]] == -1) {
            isLeft[i] = 1;
            flowerLotteryPeachBoard_SeedLeftNum++;
        } else {
            isLeft[i] = 0;
            HuWinInsertMesSet(window, "\001", i + 1);
        }
    }
    LoadStringIntoWindow(window, (void *) 0x1A8, -1, -1);
    HuWinMesSpeedSet(window, 0);
    ShowTextWindow(window);
    PlaySound(0x435);
    while (HuWinStatGet(window) != 0) {
        HuPrcVSleep();
    }
    pick = flowerLotteryPeachBoard_SeedChoiceGet(window, isLeft);
    HideTextWindow(window);
    GwCommon.boardWork[flowerLotteryPeachBoard_SeedWorkNo[pick]] = flowerLotteryPeachBoard_PlayerNo;
    GwCommon.boardWork[18]--;
    for (i = 0; i < 4; i++) {
        if (pick != i) {
            MBModelDispOff(flowerLotteryPeachBoard_SeedModels[i]);
        }
    }
    MBTweenMoveCreate(0, &flowerLotteryPeachBoard_SeedThrowPos, 10, flowerLotteryPeachBoard_SeedModels[pick]);
    HuPrcSleep(10);
    PlaySound(0xA6);
    MBModelVelYZSet(flowerLotteryPeachBoard_GoombaModel, 40.0f, -5.0f);
    HuPrcSleep(2);
    MBModelVelYZSet(flowerLotteryPeachBoard_SeedModels[pick], 20.0f, -5.0f);
    PlaySound(0xA7);
    for (i = 0; i < 10; i++) {
        flowerLotteryPeachBoard_SeedModels[pick]->coords.x += 10.0f;
        flowerLotteryPeachBoard_SeedModels[pick]->coords.z += 5.0f;
        HuPrcVSleep();
    }
    MBModelJumpWait(flowerLotteryPeachBoard_GoombaModel);
    MBModelJumpWait(flowerLotteryPeachBoard_SeedModels[pick]);
    window = CreateTextWindow(100, 60, 13, 2);
    LoadStringIntoWindow(window, (void *) 0x1A9, -1, -1);
    HuWinMesSpeedSet(window, 0);
    ShowTextWindow(window);
    PlaySound(0x435);
    sMBWinInputExec(window, flowerLotteryPeachBoard_PlayerNo);
    HideTextWindow(window);
    MBTweenMoveCreate(0, &flowerLotteryPeachBoard_FlowerPosTbl[0], 10, flowerLotteryPeachBoard_GoombaModel);
    MBTweenTurnCreate(0, &flowerLotteryPeachBoard_FlowerPosTbl[0], 5, flowerLotteryPeachBoard_GoombaModel);
    HuPrcSleep(10);
    MBTweenTurnCreate(0, &flowerLotteryPeachBoard_FlowerPosTbl[2], 5, flowerLotteryPeachBoard_GoombaModel);
    HuPrcSleep(5);
    if (GwCommon.boardWork[19] == pick) {
        flowerLotteryPeachBoard_FlowerModel = MBModelCreate(0x82, flowerLotteryPeachBoard_WinMotions);
        PlaySound(0x98);
    } else {
        flowerLotteryPeachBoard_FlowerModel = MBModelCreate(0x81, flowerLotteryPeachBoard_LoseMotions);
        PlaySound(0x9B);
    }
    Hu3DMotionAttrChange(*flowerLotteryPeachBoard_FlowerModel->omObj1->model, 0, 1);
    HuVecCopyXYZ(&flowerLotteryPeachBoard_FlowerModel->coords, flowerLotteryPeachBoard_FlowerPosTbl[2].x, flowerLotteryPeachBoard_FlowerPosTbl[2].y, flowerLotteryPeachBoard_FlowerPosTbl[2].z);
    MBVecDirGet(&flowerLotteryPeachBoard_FlowerModel->coords, &flowerLotteryPeachBoard_PlayerModel->coords, &flowerLotteryPeachBoard_FlowerModel->rot);
    HuVecCopyXYZ(&flowerLotteryPeachBoard_FlowerModel->coords, flowerLotteryPeachBoard_FlowerPosTbl[1].x, flowerLotteryPeachBoard_FlowerPosTbl[1].y, flowerLotteryPeachBoard_FlowerPosTbl[1].z);
    MBTweenMoveCreate(0, &flowerLotteryPeachBoard_FlowerPosTbl[2], 20, flowerLotteryPeachBoard_FlowerModel);
    flowerLotteryPeachBoard_SprSlotNo = MBSprSlotCreate(0xA013C, 0x47FE, 100, 128);
    Hu3DMotionAttrChange(*flowerLotteryPeachBoard_FlowerModel->omObj1->model, 3, 0);
    MBModelMotionWait(flowerLotteryPeachBoard_FlowerModel);
    MBMotionShiftSetQuick(flowerLotteryPeachBoard_FlowerModel, 0, 2);
    MBPlayerVibrateSet(flowerLotteryPeachBoard_PlayerNo, 1);
    HuPrcSleep(30);
    if (GwCommon.boardWork[19] == pick) {
        HuPrcSleep(5);
        MBMotionShiftSetQuick(flowerLotteryPeachBoard_PlayerModel, 1, 0);
        CharFXPlay(0x44A, GwPlayer[flowerLotteryPeachBoard_PlayerNo].character);
        PlaySound(0xA6);
        MBModelVelYZSet(flowerLotteryPeachBoard_GoombaModel, 40.0f, -5.0f);
        HuPrcSleep(20);
        if (_CheckFlag(FLAG_ITEM_USE_BOWSER) == 0) {
            window = CreateTextWindow(40, 60, 19, 4);
            LoadStringIntoWindow(window, (void *) 0x1AA, -1, -1);
        } else {
            window = CreateTextWindow(70, 60, 17, 4);
            LoadStringIntoWindow(window, (void *) 0x1AB, -1, -1);
        }
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x435);
        sMBWinInputExec(window, flowerLotteryPeachBoard_PlayerNo);
        HideTextWindow(window);
        GwCommon.boardWork[24] = 1;
    } else {
        MBMotionShiftSetQuick(flowerLotteryPeachBoard_PlayerModel, 0, 0);
        MBMotionEndShiftSet(flowerLotteryPeachBoard_PlayerModel, -1, 2);
        CharFXPlay(0x451, GwPlayer[flowerLotteryPeachBoard_PlayerNo].character);
        HuPrcSleep(20);
        window = CreateTextWindow(50, 60, 16, 4);
        LoadStringIntoWindow(window, (void *) 0x1AC, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0x435);
        sMBWinInputExec(window, flowerLotteryPeachBoard_PlayerNo);
        HideTextWindow(window);
        GwCommon.boardWork[24] = 0;
    }
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Closes the scene after the fade out and returns to the board.
void flowerLotteryPeachBoard_ExitWait(void) {
    if (WipeStatGet() == 0) {
        flowerLotteryPeachBoard_BackKill();
        flowerLotteryPeachBoard_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Starts the fade out when the scene has ended.
void flowerLotteryPeachBoard_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(1, 0x10);
        obj->func_ptr = &flowerLotteryPeachBoard_ExitWait;
    }
}

// Creates the sprite in the middle of the screen (picture file 0xA0101).
void flowerLotteryPeachBoard_SprInit(void) {
    void* data;

    flowerLotteryPeachBoard_SprGroup = SprCreate(1, 5);
    data = DataRead(0xA0101);
    flowerLotteryPeachBoard_SprAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(flowerLotteryPeachBoard_SprGroupNo[0], 0, flowerLotteryPeachBoard_SprAnimNo, 0);
    SprPrioSet(flowerLotteryPeachBoard_SprGroupNo[0], 0, 0x47F4);
    SprAttrSet(flowerLotteryPeachBoard_SprGroupNo[0], 0, 0x1000U);
    SprPosSet(flowerLotteryPeachBoard_SprGroupNo[0], 0, 0xA0, 0x78);
}

// Removes the sprite.
void flowerLotteryPeachBoard_SprClose(void) {
    SprKill( flowerLotteryPeachBoard_SprGroupNo[0]);
    SprAnimKill(flowerLotteryPeachBoard_SprAnimNo);
}

// Creates the models of the scene.
void flowerLotteryPeachBoard_ModelInit(void) {
    s16 models[4] = { 0x7E, 0x7C, 0x7D, 0x7F };
    s32 i;

    MBModelInit();
    MBMotionEndShiftInit();
    MBSprSlotInit();
    flowerLotteryPeachBoard_GoombaModel = MBModelCreate(0xB, NULL);
    HuVecCopyXYZ(&flowerLotteryPeachBoard_GoombaModel->coords, flowerLotteryPeachBoard_GoombaPos.x, flowerLotteryPeachBoard_GoombaPos.y, flowerLotteryPeachBoard_GoombaPos.z);
    flowerLotteryPeachBoard_PlayerModel = MBModelCreate(MBPlayerModelNoGet(flowerLotteryPeachBoard_PlayerNo), (void *) flowerLotteryPeachBoard_PlayerMotions[GwPlayer[flowerLotteryPeachBoard_PlayerNo].character]);
    HuVecCopyXYZ(&flowerLotteryPeachBoard_PlayerModel->coords, flowerLotteryPeachBoard_PlayerPos.x, flowerLotteryPeachBoard_PlayerPos.y, flowerLotteryPeachBoard_PlayerPos.z);
    MBVecDirGet(&flowerLotteryPeachBoard_PlayerModel->coords, &flowerLotteryPeachBoard_GoombaModel->coords, &flowerLotteryPeachBoard_PlayerModel->rot);
    MBVecDirGet(&flowerLotteryPeachBoard_GoombaModel->coords, &flowerLotteryPeachBoard_PlayerModel->coords, &flowerLotteryPeachBoard_GoombaModel->rot);
    for (i = 0; i < 4; i++) {
        flowerLotteryPeachBoard_SeedModels[i] = MBModelCreate(models[i], NULL);
        HuVecCopyXYZ(&flowerLotteryPeachBoard_SeedModels[i]->coords, flowerLotteryPeachBoard_SeedPosTbl[i].x, -100.0f, flowerLotteryPeachBoard_SeedPosTbl[i].z);
        flowerLotteryPeachBoard_SeedModels[i]->height = flowerLotteryPeachBoard_SeedPosTbl[i].y;
        if (GwCommon.boardWork[flowerLotteryPeachBoard_SeedWorkNo[i]] != -1) {
            MBModelDispOff(flowerLotteryPeachBoard_SeedModels[i]);
        }
    }
}

// Removes the models of the scene.
void flowerLotteryPeachBoard_ModelKill(void) {
    s32 i;

    MBModelKill(flowerLotteryPeachBoard_PlayerModel);
    MBModelKill(flowerLotteryPeachBoard_GoombaModel);
    
    if (flowerLotteryPeachBoard_FlowerModel != NULL) {
        MBModelKill(flowerLotteryPeachBoard_FlowerModel);
    }
    
    for (i = 0; i < 4; i++) {
        if (flowerLotteryPeachBoard_SeedModels[i] != NULL) {
            MBModelKill(flowerLotteryPeachBoard_SeedModels[i]);
        }
    }
    MBMotionEndShiftClose();
    MBSprSlotKillAll();
}

// Sets up the camera and loads the background picture.
void flowerLotteryPeachBoard_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(9);
    flowerLotteryPeachBoard_SprInit();
}

// Removes the background picture.
void flowerLotteryPeachBoard_BackKill(void) {
    MBBackKill();
    MBBackClose();
    flowerLotteryPeachBoard_SprClose();
}
