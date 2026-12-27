// Board introduction: Eternal Star, where Bowser interrupts the greeting, and the first map, which Toad explains.

#include "common.h"
#include "2A76E0.h"

Vec3f boardIntro_EternalStarCameraPos[] = {
    { -1033.0f, 0.0f, -1058.0f },
    { 1114.0f, 0.0f, -796.0f },
    { 886.0f, 0.0f, 1067.0f }
};

Vec3f boardIntro_KoopaPosTbl[3] = {
    { 525.0f, 185.0f, -3100.0f },
    { 200.0f, 215.0f, -3350.0f },
    { -400.0f, 20.0f, 1475.0f }
};

Vec3f boardIntro_EternalStarNokoPos1 = { -370.0f, 180.0f, 1125.0f };
Vec3f boardIntro_EternalStarNokoPos2 = { -145.0f, 0.0f, 1390.0f };
Vec3f boardIntro_NokoFlyPos = { 865.0f, 180.0f, 820.0f };
Vec3f boardIntro_MeteorGoal = { -1605.0f, 180.0f, 5930.0f };

Vec3f boardIntro_PlayerFleePosTbl[] = {
    { -25.0f, 0.0f, 2160.0f },
    { 160.0f, 0.0f, 1665.0f },
    { 270.0f, 0.0f, 1865.0f },
    { 375.0f, 0.0f, 2035.0f }
};

Vec3f boardIntro_MiniKoopaStartPos = { 752.0f, 0.0f, 1443.0f };
Vec3f boardIntro_MiniKoopaPos = { -145.0f, 0.0f, 1390.0f };
s32 boardIntro_KoopaMotTbl[] = { 3, 0xA0068, 0xA006B, 0xA006E };
s32 boardIntro_MiniKoopaMotTbl[] = { 1, 0xA00EC, 0, 0 };
s16 boardIntro_EternalStarName[] = { -27502, -27459, -22051, -8060, 0, 0 };
s16 boardIntro_KoopaBoardName[] = { -10033, -5503, -22122, -25728, -17152, 0 };
s16 boardIntro_MarioBoardName[] = { -4104, -10839, -22884, -32599, -25413, 0 };
s16 boardIntro_LuigiBoardName[] = { -1582, -31524, -32599, -26730, -16996, -24064 };
s16 boardIntro_WarioBoardName[] = { -776, -10839, -24899, -25472, -29037, 0 };
s16 boardIntro_YoshiBoardName[] = { -2353, -9084, -22116, -20736 };
s16 boardIntro_PeachBoardName[] = { -5247, -31519, -22055, -31529, 0, 0 };
s16 boardIntro_DonkeyBoardName[] = { -7040, -553, -31575, -9088, -13059, -10112, -1792 };

extern Object *boardIntro_DemoObj[4];
extern void *mbCharNameMesTbl[];
void boardIntro_WinKill(void);
void boardIntro_WinCreate(void);
s32 MBDiceRollValueGet(s32 playerNo);
void MBDiceNumberObjKill(s32 playerNo);
void boardIntro_PlayerSort(void);
extern s32 boardIntro_StatusF;
void HidePlayerHUDVisibility(s32 playerNo, s32 layout);
s32 MBCameraPosMoveFast(Vec3f *, Vec3f *);

// Shows the map of Eternal Star and loads the figures for the scene after it.
void boardIntro_MapEternalStar(void) {
    LoadBackgroundIndex(0x44);
    HuPrcSleep(2);
    MBCameraPos3DSet(&boardIntro_EternalStarCameraPos[0]);
    PlayMusic(0x3A);
    SetFadeInTypeAndTime(2, 16);
    HuPrcSleep(16);
    MBBackThreadPriSet();
    HuPrcSleep(30);
    HuPrcSleep(MBCameraPosMoveFast(&boardIntro_EternalStarCameraPos[0], &boardIntro_EternalStarCameraPos[1]) + 20);
    HuPrcSleep(MBCameraPosMoveFast(&boardIntro_EternalStarCameraPos[1], &boardIntro_EternalStarCameraPos[2]) + 30);
    HuAudSeqFadeOut(40);
    InitFadeOut(2, 20);
    HuPrcSleep(20);
    MBBackKill();
    boardIntro_DemoObj[0] = MBModelCreate(6, boardIntro_KoopaMotTbl);
    boardIntro_DemoObj[1] = MBModelCreate(6, boardIntro_KoopaMotTbl);
    boardIntro_DemoObj[0]->coords.x = boardIntro_DemoObj[1]->coords.x = boardIntro_KoopaPosTbl[0].x;
    boardIntro_DemoObj[0]->coords.y = boardIntro_DemoObj[1]->coords.y = boardIntro_KoopaPosTbl[0].y;
    boardIntro_DemoObj[0]->coords.z = boardIntro_DemoObj[1]->coords.z = boardIntro_KoopaPosTbl[0].z;
    boardIntro_DemoObj[0]->rot.x = boardIntro_DemoObj[1]->rot.x = -1.0f;
    boardIntro_DemoObj[0]->rot.y = boardIntro_DemoObj[1]->rot.x = 0.0f;
    boardIntro_DemoObj[0]->rot.z = boardIntro_DemoObj[1]->rot.x = 0.0f;
    boardIntro_DemoObj[0]->xScale = boardIntro_DemoObj[0]->yScale = boardIntro_DemoObj[0]->zScale = 1.5f;
    boardIntro_DemoObj[1]->xScale = boardIntro_DemoObj[1]->yScale = boardIntro_DemoObj[1]->zScale = 1.5f;
    MBModelDispOff(boardIntro_DemoObj[1]);
    boardIntro_DemoObj[2] = MBModelCreate(0x78, boardIntro_MiniKoopaMotTbl);
    HuVecCopyXYZ(&boardIntro_DemoObj[2]->coords, boardIntro_MiniKoopaStartPos.x, boardIntro_MiniKoopaStartPos.y, boardIntro_MiniKoopaStartPos.z);
}

// Fades between the two models of Bowser, then hides them.
void boardIntro_KoopaFadeOut(void) {
    s32 effect;
    s32 alpha;

    effect = LoadFormFile(0xA015F, 0x2B9) & 0xFFFF;
    Hu3DModelPosSet(effect, boardIntro_DemoObj[0]->coords.x, boardIntro_DemoObj[0]->coords.y, boardIntro_DemoObj[0]->coords.z);
    Hu3DModelScaleSet(effect, 3.0f, 3.0f, 3.0f);
    alpha = 0;
    do {
        Hu3DModelTPLvlSet(*boardIntro_DemoObj[0]->omObj1->model, alpha & 0xFF);
        Hu3DModelTPLvlSet(*boardIntro_DemoObj[0]->omObj2->model, ~alpha & 0xFF);
        alpha += 8;
        HuPrcVSleep();
    } while (alpha < 0x100);
    MBModelDispOff(boardIntro_DemoObj[0]);
    Hu3DModelKill(effect);
}

// Shows Bowser and fades between the two models.
void boardIntro_KoopaFadeIn(void) {
    s32 effect;
    s32 alpha;

    effect = LoadFormFile(0xA015F, 0x2B9) & 0xFFFF;
    Hu3DModelPosSet(effect, boardIntro_DemoObj[0]->coords.x, boardIntro_DemoObj[0]->coords.y, boardIntro_DemoObj[0]->coords.z);
    Hu3DModelScaleSet(effect, 3.0f, 3.0f, 3.0f);
    alpha = 0xFF;
    MBModelDispOn(boardIntro_DemoObj[0]);
    do {
        Hu3DModelTPLvlSet(*boardIntro_DemoObj[0]->omObj1->model, alpha & 0xFF);
        Hu3DModelTPLvlSet(*boardIntro_DemoObj[0]->omObj2->model, ~alpha & 0xFF);
        alpha -= 8;
        HuPrcVSleep();
    } while (alpha >= 0);
    Hu3DModelTPLvlSet(*boardIntro_DemoObj[0]->omObj1->model, 0);
    Hu3DModelTPLvlSet(*boardIntro_DemoObj[0]->omObj2->model, 0xFF);
    Hu3DModelKill(effect);
}

void boardIntro_KoopaWarp(void);

// Bowser hits Koopa Troopa out of the picture and presents Baby Bowser, who takes over.
void boardIntro_KoopaTalkExec(void) {
    s32 window;
    s32 i;
    s32 j;
    f32 angle;

    MBMotionShiftSetQuick(boardIntro_DemoObj[1], 1, 0);
    HuPrcSleep(15);
    PlaySound(0x6C);
    HuPrcSleep(5);
    PlaySound(0xD0);
    MBTweenMoveCreate(0, &boardIntro_NokoFlyPos, 20, boardIntro_NokoObj);
    for (i = 0; i < 4; i++) {
        MBTweenMoveCreate(i, &boardIntro_PlayerFleePosTbl[i], 20, NULL);
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 3, 0);
    }
    for (i = 0; i < 20; i++) {
        boardIntro_NokoObj->rot.x = sinf(angle = i * 100 * 0.017453292519943295);
        boardIntro_NokoObj->rot.z = cosf(angle);
        for (j = 0; j < 4; j++) {
            MBVecDirGet(&GwPlayer[j].player_obj->coords, &boardIntro_DemoObj[0]->coords, &GwPlayer[j].player_obj->rot);
        }
        HuPrcVSleep();
    }
    MBCameraProcKill();
    MBModelKill(boardIntro_NokoObj);
    boardIntro_NokoObj = NULL;
    MBMotionShiftSetQuick(boardIntro_DemoObj[1], 0, 2);
    for (i = 0; i < 4; i++) {
        MBTweenTurnCreate(i, &boardIntro_DemoObj[0]->coords, 10, NULL);
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 2, 2);
    }
    HuPrcSleep(10);
    PlayMusic(18);
    window = CreateTextWindow(30, 42, 19, 4);
    LoadStringIntoWindow(window, (void *) 0x245, -1, -1);
    HuWinMesSpeedSet(window, 0);
    ShowTextWindow(window);
    PlaySound(0x46A);
    WaitForTextConfirmation(window);
    HideTextWindow(window);
    MBVecDirGet(&boardIntro_DemoObj[2]->coords, &boardIntro_MiniKoopaPos, &boardIntro_DemoObj[2]->rot);
    MBTweenMoveCreate(0, &boardIntro_MiniKoopaPos, 30, boardIntro_DemoObj[2]);
    MBMotionShiftSetQuick(boardIntro_DemoObj[2], 0, 2);
    HuPrcSleep(30);
    MBMotionShiftSetQuick(boardIntro_DemoObj[2], -1, 2);
    MBTweenTurnCreate(0, &GwPlayer[0].player_obj->coords, 10, boardIntro_DemoObj[2]);
    HuPrcSleep(10);
    window = CreateTextWindow(30, 42, 19, 4);
    LoadStringIntoWindow(window, (void *) 0x246, -1, -1);
    HuWinMesSpeedSet(window, 0);
    ShowTextWindow(window);
    PlaySound(0x46C);
    WaitForTextConfirmation(window);
    HideTextWindow(window);
    boardIntro_KoopaWarp();
    MBTweenTurnCreate(0, &boardIntro_KoopaPosTbl[2], 10, boardIntro_DemoObj[2]);
    MBMotionShiftSetQuick(boardIntro_DemoObj[2], 0, 2);
    HuPrcSleep(10);
    MBTweenMoveCreate(0, &boardIntro_KoopaPosTbl[2], 10, boardIntro_DemoObj[2]);
    HuPrcSleep(10);
    MBMotionShiftSetQuick(boardIntro_DemoObj[2], -1, 2);
    MBTweenTurnCreate(0, &GwPlayer[0].player_obj->coords, 10, boardIntro_DemoObj[2]);
    HuPrcSleep(10);
    window = CreateTextWindow(30, 42, 19, 4);
    LoadStringIntoWindow(window, (void *) 0x247, -1, -1);
    HuWinMesSpeedSet(window, 0);
    ShowTextWindow(window);
    PlaySound(0xF0);
    WaitForTextConfirmation(window);
    HideTextWindow(window);
}

// Bowser vanishes and comes back at another place.
void boardIntro_KoopaWarp(void) {
    MBModelDispOff(boardIntro_DemoObj[1]);
    MBModelDispOn(boardIntro_DemoObj[0]);
    PlaySound(0x47);
    boardIntro_KoopaFadeOut();
    boardIntro_DemoObj[0]->coords.x = boardIntro_DemoObj[1]->coords.x = boardIntro_KoopaPosTbl[1].x;
    boardIntro_DemoObj[0]->coords.y = boardIntro_DemoObj[1]->coords.y = boardIntro_KoopaPosTbl[1].y;
    boardIntro_DemoObj[0]->coords.z = boardIntro_DemoObj[1]->coords.z = boardIntro_KoopaPosTbl[1].z;
    boardIntro_DemoObj[0]->rot.x = boardIntro_DemoObj[1]->rot.x = 1.0f;
    boardIntro_DemoObj[0]->rot.y = boardIntro_DemoObj[1]->rot.y = 0.0f;
    boardIntro_DemoObj[0]->rot.z = boardIntro_DemoObj[1]->rot.z = 0.0f;
    boardIntro_KoopaFadeIn();
    MBModelDispOff(boardIntro_DemoObj[0]);
    MBModelDispOn(boardIntro_DemoObj[1]);
    MBMotionShiftSetQuick(boardIntro_DemoObj[1], 2, 2);
    MBTweenMoveCreate(0, &boardIntro_KoopaPosTbl[0], 20, boardIntro_DemoObj[0]);
    MBTweenMoveCreate(0, &boardIntro_KoopaPosTbl[0], 20, boardIntro_DemoObj[1]);
    HuPrcSleep(20);
    MBTweenTurnCreate(0, &GwPlayer[0].player_obj->coords, 10, boardIntro_DemoObj[0]);
    MBTweenTurnCreate(0, &GwPlayer[0].player_obj->coords, 10, boardIntro_DemoObj[1]);
    HuPrcSleep(10);
    MBMotionShiftSetQuick(boardIntro_DemoObj[1], 0, 2);
    HuPrcSleep(20);
}

// Koopa Troopa rides in on a meteor.
void boardIntro_GreetEternalStar(void) {
    Object *meteor;
    s32 i;
    s32 j;
    s32 k;

    boardIntro_NokoObj = MBModelCreate(8, NULL);
    boardIntro_NokoObj->coords.x = boardIntro_NokoStartPosTbl[D_801102B0].x;
    boardIntro_NokoObj->coords.y = boardIntro_NokoStartPosTbl[D_801102B0].y;
    boardIntro_NokoObj->coords.z = boardIntro_NokoStartPosTbl[D_801102B0].z;
    MBVecDirGet(&boardIntro_NokoObj->coords, &Hu3DCameraCur->pos, &boardIntro_NokoObj->rot);
    MBFlagCreate(*boardIntro_NokoObj->omObj1->model);
    meteor = MBModelCreate(0x41, NULL);
    meteor->coords.x = boardIntro_NokoStartPosTbl[D_801102B0].x;
    meteor->coords.y = boardIntro_NokoStartPosTbl[D_801102B0].y;
    meteor->coords.z = boardIntro_NokoStartPosTbl[D_801102B0].z;
    MBVecDirGet(&meteor->coords, &Hu3DCameraCur->pos, &boardIntro_NokoObj->rot);
    MBTweenMoveCreate(0, &boardIntro_EternalStarNokoPos1, 0x28, boardIntro_NokoObj);
    MBTweenMoveCreate(0, &boardIntro_MeteorGoal, 0x50, meteor);
    HuPrcSleep(0x27);
    MBModelVelYZSet(boardIntro_NokoObj, 15.0f, -2.0f);
    boardIntro_NokoObj->height = boardIntro_NokoObj->coords.y;
    boardIntro_NokoObj->coords.y = 0.0f;
    MBTweenMoveCreate(0, &boardIntro_EternalStarNokoPos2, 0x14, boardIntro_NokoObj);
    MBModelJumpWait(boardIntro_NokoObj);
    for (i = 0; i < 4; i++) {
        MBTweenTurnCreate(i, &boardIntro_EternalStarNokoPos2, 0xA, NULL);
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 3, 2);
    }
    MBTweenTurnCreate(0, &GwPlayer->player_obj->coords, 0xA, boardIntro_NokoObj);
    HuPrcSleep(0xA);

    for (j = 0; j < 4; j++) {
        MBMotionShiftSetQuick(GwPlayer[j].player_obj, 2, 2);
    }
    HuPrcSleep(0xA);
    MBModelKill(meteor);
    for (k = 0; k < 4; k++) {
        MBMotionShiftSetQuick(GwPlayer[k].player_obj, 3, 2);
    }
}

// Bowser vanishes in the distance and appears behind the players.
void boardIntro_KoopaEnterProc(void) {
    MBMotionShiftSetQuick(boardIntro_DemoObj[0], 2, 2);
    MBTweenMoveCreate(0, &boardIntro_KoopaPosTbl[1], 20, boardIntro_DemoObj[0]);
    MBTweenMoveCreate(0, &boardIntro_KoopaPosTbl[1], 20, boardIntro_DemoObj[1]);
    HuPrcSleep(20);
    MBMotionShiftSetQuick(boardIntro_DemoObj[0], 0, 2);
    HmfModelObjAttrSet(*boardIntro_DemoObj[0]->omObj1->model, 0, 0x8000);
    HmfModelObjAttrSet(*boardIntro_DemoObj[0]->omObj2->model, 0, 0x8000);
    Hu3DModelColorChangeInit(*boardIntro_DemoObj[0]->omObj1->model);
    Hu3DModelColorChangeInit(*boardIntro_DemoObj[0]->omObj2->model);
    boardIntro_KoopaFadeOut();
    boardIntro_DemoObj[0]->coords.x = boardIntro_DemoObj[1]->coords.x = boardIntro_KoopaPosTbl[2].x;
    boardIntro_DemoObj[0]->coords.y = boardIntro_DemoObj[1]->coords.y = boardIntro_KoopaPosTbl[2].y;
    boardIntro_DemoObj[0]->coords.z = boardIntro_DemoObj[1]->coords.z = boardIntro_KoopaPosTbl[2].z;
    MBVecDirGet(&boardIntro_DemoObj[0]->coords, &GwPlayer[0].player_obj->coords, &boardIntro_DemoObj[0]->rot);
    MBVecDirGet(&boardIntro_DemoObj[1]->coords, &GwPlayer[0].player_obj->coords, &boardIntro_DemoObj[1]->rot);
    PlaySound(0x47);
    boardIntro_KoopaFadeIn();
    MBModelDispOff(boardIntro_DemoObj[0]);
    MBModelDispOn(boardIntro_DemoObj[1]);
    boardIntro_KoopaProc = 0;
    EndProcess(NULL);
}

void boardIntro_WinCreate(void) {
    boardIntro_WinNo = HuWinStyledCreate(0x50, 0xB6, 3);
}

void boardIntro_WinKill(void) {
    HuWinStyledClose(boardIntro_WinNo, 1);
    HuWinStyledKill(boardIntro_WinNo);
}

// Toad says the first words.
void boardIntro_GreetKinopio(void) {
    s32 messages[2];
    u32 i;

    messages[0] = 0x210;
    messages[1] = 0x211;
    boardIntro_WinCreate();
    LoadStringIntoWindow(boardIntro_WinNo, (void *) messages[0], -1, -1);
    HuWinMesSpeedSet(boardIntro_WinNo, 0);
    HuWinStyledOpen(boardIntro_WinNo, 1);
    for (i = 0; i < 2; i++) {
        MBDlgWinChoiceWait(boardIntro_WinNo);
        if (i == 1) {
            break;
        }
        HuWinMesClear(boardIntro_WinNo);
        LoadStringIntoWindow(boardIntro_WinNo, (void *) messages[i + 1], -1, -1);
        HuWinMesSpeedSet(boardIntro_WinNo, 0);
    }
    boardIntro_WinKill();
}

// The turn order on the first map. The numbers depend on the character, so Mario is always first.
void boardIntro_FirstTurnOrderExec(void) {
    s32 timer[4];
    u8 state[4];
    u8 hits[4];
    u8 order[4];
    s32 i;
    s32 j;
    s32 dice;

    boardIntro_WinCreate();
    LoadStringIntoWindow(boardIntro_WinNo, 530, -1, -1);
    HuWinMesSpeedSet(boardIntro_WinNo, 0);
    HuWinStyledOpen(boardIntro_WinNo, 1);
    MBDlgWinChoiceWait(boardIntro_WinNo);
    HuWinMesClear(boardIntro_WinNo);
    LoadStringIntoWindow(boardIntro_WinNo, 531, -1, -1);
    HuWinMesSpeedSet(boardIntro_WinNo, 0);
    MBDlgWinChoiceWait(boardIntro_WinNo);
    boardIntro_WinKill();
    for (i = 0; i < 4; i++) {
        switch (GwPlayer[i].character) {
            case 0:
                dice = 10;
                break;
            case 1:
                dice = (rand8() & 3) + 6;
                break;
            case 2:
                dice = (rand8() & 3) + 2;
                break;
            case 3:
                dice = 1;
                break;
            default:
                dice = 5;
                break;
        }
        MBDiceRollValueForce(i, dice);
    }
    for (i = 0; i < 4; i++) {
        state[i] = 1;
        hits[i] = 0;
        timer[i] = rand8() % 30 + 5;
    }
    while (TRUE) {
        for (i = 0; i < 4; i++) {
            timer[i]--;
            if (state[i] == 1) {
                if ((GwPlayer[i].flags & 1) ? (timer[i] <= 0) : (ContBtnTrg[GwPlayer[i].port] & 0x8000)) {
                    state[i] = 2;
                    MBMotionSet(GwPlayer[i].player_obj, 5, 0);
                    MBMotionEndShiftSet(GwPlayer[i].player_obj, 2, 2);
                }
            } else if (state[i] == 2) {
                hits[i]++;
                if (hits[i] == 5) {
                    MBDiceBlockHit(i);
                    state[i] = 0;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (state[i] != 0) {
                break;
            }
        }
        if (i == 4) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    for (i = 0; i < 4; i++) {
        state[i] = MBDiceRollValueGet(i);
        order[i] = i;
    }
    for (i = 0; i < 4; i++) {
        for (j = i; j < 4; j++) {
            if (state[i] < state[j]) {
                timer[0] = state[i];
                state[i] = state[j];
                state[j] = timer[0];
                timer[0] = order[i];
                order[i] = order[j];
                order[j] = timer[0];
            }
        }
    }
    for (i = 0; i < 4; i++) {
        GwPlayer[order[i]].player_index = i;
        MBDiceNumberObjKill(i);
    }
    boardIntro_PlayerSort();
    MBStatusInit();
    boardIntro_StatusF = 1;
    for (i = 0; i < 4; i++) {
        HidePlayerHUDVisibility(i, 1);
    }
    HuPrcSleep(5);
    for (i = 0; i < 4; i++) {
        boardIntro_WinCreate();
        HuWinInsertMesSet(boardIntro_WinNo, mbCharNameMesTbl[GwPlayer[i].character], i);
        LoadStringIntoWindow(boardIntro_WinNo, i + 585, -1, -1);
        HuWinMesSpeedSet(boardIntro_WinNo, 0);
        HuWinStyledOpen(boardIntro_WinNo, 1);
        MBDlgWinChoiceWait(boardIntro_WinNo);
        boardIntro_WinKill();
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 6, 0);
        MBMotionEndShiftSet(GwPlayer[i].player_obj, 2, 2);
        CharFXPlay(1105, GwPlayer[i].character);
        MBDiceNumberKill(order[i]);
        MBStatusDispMoveSet(i + 10);
        while (MBStatusMoveCheck() != 0) {
            HuPrcVSleep();
        }
        HuPrcSleep(20);
    }
    MBDiceKillAll();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_62_BoardIntro/2A76E0", func_800FCD2C_BoardIntro);
