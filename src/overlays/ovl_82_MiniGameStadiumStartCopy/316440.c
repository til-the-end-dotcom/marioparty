// Start of a game in Mini-Game Stadium: the players jump out of a Warp Pipe, Koopa Troopa greets them, the roulette
// decides the order of play and everybody gets ten coins.

#include "PR/os.h"
#include "316440.h"

typedef struct StartPos {
/* 0x00 */ f32 x;
/* 0x04 */ f32 y;
/* 0x08 */ f32 z;
} StartPos;

void *miniGameStadiumStartCopy_NokoModel = NULL;
// The status windows of the players exist.
s32 miniGameStadiumStartCopy_StatusF = 0;
// The dice exist.
s32 miniGameStadiumStartCopy_DiceF = 0;
Vec3f miniGameStadiumStartCopy_PipePos = { 0.0f, 0.0f, 2040.0f };
// This and the next two tables are the x, y and z of four points, one every three values.
f32 miniGameStadiumStartCopy_LandPosX[] = { -105.0f };
f32 miniGameStadiumStartCopy_LandPosY[] = { 0.0f };
f32 miniGameStadiumStartCopy_LandPosZ[] = { 2360.0f, 10.0f, 0.0f, 1725.0f, 205.0f, 0.0f, 1875.0f, 315.0f, 0.0f, 2300.0f };

Vec3f miniGameStadiumStartCopy_GreetPosTbl[] = {
    { -130.0f, 0.0f, 2175.0f },
    { -35.0f, 0.0f, 1930.0f },
    { 125.0f, 0.0f, 2045.0f },
    { 220.0f, 0.0f, 2230.0f }
};

Vec3f miniGameStadiumStartCopy_PlayerPosTbl[] = {
    { -190.0f, 0.0f, 2120.0f },
    { -15.0f, 0.0f, 2120.0f },
    { 160.0f, 0.0f, 2120.0f },
    { 335.0f, 0.0f, 2120.0f }
};

StartPos miniGameStadiumStartCopy_NokoStartPos = { -590.0f, 0.0f, 2040.0f };
Vec3f miniGameStadiumStartCopy_NokoPos = { -345.0f, 0.0f, 2040.0f };
s32 miniGameStadiumStartCopy_MarioMotTbl[] = { 8, 0x1001E, 0x1001C, 0x10000, 0x10001, 0x10003, 0xA008B, 0x1003B, 0x10039 };
s32 miniGameStadiumStartCopy_LuigiMotTbl[] = { 8, 0x2001E, 0x2001C, 0x20000, 0x20001, 0x20003, 0xA008C, 0x2003B, 0x20039 };
s32 miniGameStadiumStartCopy_PeachMotTbl[] = { 8, 0x6001E, 0x6001C, 0x60000, 0x60001, 0x60003, 0xA008D, 0x6003B, 0x60039 };
s32 miniGameStadiumStartCopy_YoshiMotTbl[] = { 8, 0x3001E, 0x3001C, 0x30000, 0x30001, 0x30003, 0xA008E, 0x3003B, 0x30039 };
s32 miniGameStadiumStartCopy_WarioMotTbl[] = { 8, 0x4001E, 0x4001C, 0x40000, 0x40001, 0x40003, 0xA008F, 0x4003B, 0x40039 };
s32 miniGameStadiumStartCopy_DonkeyMotTbl[] = { 8, 0x5001E, 0x5001C, 0x50000, 0x50001, 0x50003, 0xA0090, 0x5003B, 0x50039 };

s32 miniGameStadiumStartCopy_PlayerMotTbl[] = {
    (s32) miniGameStadiumStartCopy_MarioMotTbl,
    (s32) miniGameStadiumStartCopy_LuigiMotTbl,
    (s32) miniGameStadiumStartCopy_PeachMotTbl,
    (s32) miniGameStadiumStartCopy_YoshiMotTbl,
    (s32) miniGameStadiumStartCopy_WarioMotTbl,
    (s32) miniGameStadiumStartCopy_DonkeyMotTbl
};

s32 miniGameStadiumStartCopy_NokoMotTbl[] = { 3, 0xA0072, 0xA0073, 0xA0074 };

typedef struct JumpObj {
/* 0x00 */ char pad_00[0x1C];
/* 0x1C */ f32 posY;
/* 0x20 */ char pad_20[0x14];
/* 0x34 */ f32 speedY;
/* 0x38 */ char pad_38[0x14];
/* 0x4C */ u8 playerNo;
/* 0x4D */ u8 time;
} JumpObj;

void MBPlayerModelCreate(s16 index, void *param_2);
s32 MBDiceRollValueGet(s32 playerNo);

// Sets up the scene.
void miniGameStadiumStartCopy_OvlEntry(void) {
    omInitObjMan(50, 10);
    miniGameStadiumStartCopy_BackInit();
    miniGameStadiumStartCopy_ObjInit();
    HuWinInit();
    omAddPrcObj(&miniGameStadiumStartCopy_Main, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, &miniGameStadiumStartCopy_ExitWatch);
}

// Swaps the data of two players.
void miniGameStadiumStartCopy_PlayerSwap(s32 playerNo1, s32 playerNo2) {
    GW_PLAYER* buf;
    GW_PLAYER* player1;
    void* player2;

    player1 = GetPlayerStruct(playerNo1);
    player2 = GetPlayerStruct(playerNo2);
    buf = HuMemDirectMalloc(sizeof(GW_PLAYER));
    bcopy(player1, buf, sizeof(GW_PLAYER));
    bcopy(player2, player1, sizeof(GW_PLAYER));
    bcopy(buf, player2, sizeof(GW_PLAYER));
    HuMemDirectFree(buf);
}

// Sorts the players by their turn.
void miniGameStadiumStartCopy_PlayerSort(void) {
    s32 i;
    s32 j;

    for (i = 3; i > 0; i--) {
        for (j = 0; j < i; j++) {
            if (GwPlayer[j].player_index > GwPlayer[j + 1].player_index) {
                miniGameStadiumStartCopy_PlayerSwap(j, j + 1);
            }
        }
    }
}

// Koopa Troopa walks in.
void miniGameStadiumStartCopy_NokoEnter(void) {
    Object *model;
    s32 i;

    model = MBModelCreate(0x83, miniGameStadiumStartCopy_NokoMotTbl);
    miniGameStadiumStartCopy_NokoModel = model;
    HuVecCopyXYZ(&model->coords, miniGameStadiumStartCopy_NokoStartPos.x, miniGameStadiumStartCopy_NokoStartPos.y, miniGameStadiumStartCopy_NokoStartPos.z);
    MBVecDirGet(miniGameStadiumStartCopy_NokoModel + 0xC, &GwPlayer->player_obj->coords, miniGameStadiumStartCopy_NokoModel + 0x18);
    MBMotionSet(miniGameStadiumStartCopy_NokoModel, 2, 2);
    MBTweenMoveCreate(0, &miniGameStadiumStartCopy_NokoPos, 0xA, miniGameStadiumStartCopy_NokoModel);
    HuPrcSleep(0xA);
    MBMotionShiftSetQuick(miniGameStadiumStartCopy_NokoModel, 0, 2);
    for (i = 0; i < 4; i++) {
        MBTweenTurnCreate(i, &miniGameStadiumStartCopy_NokoPos, 0xA, NULL);
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 3, 2);
    }
    HuPrcSleep(0xA);
}

// Jump of a player out of the pipe. At the highest point the player is moved to the landing point.
void miniGameStadiumStartCopy_JumpMain(JumpObj *obj) {
    f32 posY;
    f32 speedY;
    u8 playerNo;
    u8 playerNo2;
    u8 playerNo3;

    obj->time = obj->time + 1;
    if (obj->time == 0x28) {
        MBMotionSet(GwPlayer[obj->playerNo].player_obj, 1, 0);
    }
    posY = obj->posY + obj->speedY;
    obj->posY = posY;
    GwPlayer[obj->playerNo].player_obj->height = posY;
    speedY = obj->speedY;
    if (speedY > 0.0f) {
        obj->speedY = speedY - 4.0f;
    } else {
        obj->speedY = obj->speedY - 1.5f;
    }
    if (obj->speedY <= 0.0f) {
        playerNo2 = obj->playerNo;
        GwPlayer[playerNo2].player_obj->coords.x = miniGameStadiumStartCopy_LandPosX[playerNo2 * 3];
        playerNo3 = obj->playerNo;
        GwPlayer[playerNo3].player_obj->coords.z = miniGameStadiumStartCopy_LandPosZ[playerNo3 * 3];
    }
    playerNo = obj->playerNo;
    if (obj->posY < miniGameStadiumStartCopy_LandPosY[playerNo * 3]) {
        GwPlayer[playerNo].player_obj->height = miniGameStadiumStartCopy_LandPosY[playerNo * 3];
        omDelObj(obj);
    }
}

// The pipe grows, the four players jump out and it disappears.
void miniGameStadiumStartCopy_PipeMain(void) {
    Object *model;
    omObjData *obj;
    s32 i;

    LoadBackgroundIndex(0x64);
    model = MBModelCreate(0x87, NULL);
    HuVecCopyXYZ(&model->coords, miniGameStadiumStartCopy_PipePos.x, miniGameStadiumStartCopy_PipePos.y, miniGameStadiumStartCopy_PipePos.z + 50.0f);
    HuVecCopyXYZ(&model->xScale, 0.0f, 0.0f, 0.0f);
    SetFadeInTypeAndTime(2, 16);
    HuPrcSleep(16);
    PlaySound(0x40);
    for (i = 0; i < 90; i += 10) {
        model->xScale = model->zScale = 1.2f;
        model->yScale = sinf(i * 0.017453292519943295) * 1.2f;
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        MBPlayerModelCreate(i, miniGameStadiumStartCopy_PlayerMotTbl[GwPlayer[i].character]);
        HuCharFaceMotionLoad(*GwPlayer[i].player_obj->omObj1->model, GwPlayer[i].character, 0);
        HuVecCopyXYZ(&GwPlayer[i].player_obj->coords, miniGameStadiumStartCopy_PipePos.x, miniGameStadiumStartCopy_PipePos.y, miniGameStadiumStartCopy_PipePos.z);
        GwPlayer[i].flags |= 2;
        MBVecDirGet(&GwPlayer[i].player_obj->coords, &Hu3DCameraCur->pos, &GwPlayer[i].player_obj->rot);
        MBMotionSet(GwPlayer[i].player_obj, 0, 0);
        MBModelDispOff(GwPlayer[i].player_obj);
        Hu3DMotionAttrChange(*GwPlayer[i].player_obj->omObj1->model, 2, 1);
    }
    for (i = 0; i < 4; i++) {
        obj = omAddObj(0x1000, 0, 0, -1, miniGameStadiumStartCopy_JumpMain);
        obj->work[0] = i;
        obj->work[1] = 0;
        obj->trans.y = miniGameStadiumStartCopy_PipePos.y;
        obj->scale.y = 80.0f;
        MBModelDispOn(GwPlayer[i].player_obj);
        PlaySound(0x42);
        HuPrcSleep(5);
    }
    PlaySound(0x41);
    for (i = 90; i >= 0; i -= 10) {
        model->yScale = sinf(i * 0.017453292519943295) * 1.2f;
        HuPrcVSleep();
    }
    MBModelKill(model);
    HuPrcSleep(20);
    for (i = 0; i < 4; i++) {
        MBPlayerVibrateSet(i, 1);
        HuPrcSleep(5);
    }
    for (i = 0; i < 4; i++) {
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 2, 2);
    }
}

// The players go to their places, then Koopa Troopa says the first words.
void miniGameStadiumStartCopy_GreetMain(void) {
    s32 i;
    s32 j;
    s32 win;

    for (i = 0; i < 4; i++) {
        MBTweenMoveCreate(i, &miniGameStadiumStartCopy_GreetPosTbl[i], 20, NULL);
    }
    for (j = 0; j < 20; j++) {
        for (i = 0; i < 4; i++) {
            MBVecDirGet(&GwPlayer[i].player_obj->coords, &((Object *) miniGameStadiumStartCopy_NokoModel)->coords, &GwPlayer[i].player_obj->rot);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 2, 2);
    }
    win = CreateTextWindow(0x1E, 0x2A, 0x11, 3);
    LoadStringIntoWindow(win, (void *) 0x500, -1, -1);
    HuWinMesSpeedSet(win, 0);
    ShowTextWindow(win);
    PlaySound(0x432);
    WaitForTextConfirmation(win);
    HideTextWindow(win);
}

void MBDiceValueClear(void);
void MBDiceBlockCreate(s32 playerNo);
void MBDiceNumberSprCreate(s32 arg0);
void MBDiceTurnOrderSet(void);
void MBDiceNumberObjKill(s32 playerNo);
void HidePlayerHUDVisibility(s32 playerNo, s32 layout);
void MBCoinTakeCreateSound(s32 playerIndex, s32 coinAmount, s32 soundF);

// Roulette for the order of play, and the ten coins.
void miniGameStadiumStartCopy_OrderMain(void) {
    s32 wait[4];
    u8 state[4];
    u8 count[4];
    u8 order[4];
    MoveTimes times = {20, 30, 25, 20};
    s32 win;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        MBTweenMoveCreate(i, &miniGameStadiumStartCopy_PlayerPosTbl[i], ((s32 *) &times)[i], NULL);
        MBTweenTurnCreate(i, Hu3DCameraCur, ((s32 *) &times)[i], NULL);
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 3, 2);
    }
    for (i = 0; i < 31; i++) {
        for (j = 0; j < 4; j++) {
            if (((s32 *) &times)[j] == i) {
                MBMotionShiftSetQuick(GwPlayer[j].player_obj, 2, 2);
            }
        }
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    miniGameStadiumStartCopy_DiceF = 1;
    MBDiceInit();
    MBDiceValueClear();
    for (i = 0; i < 4; i++) {
        MBDiceBlockCreate(i);
        MBDiceNumberSprCreate(i);
    }
    MBDiceTurnOrderSet();
    HuPrcSleep(20);
    win = CreateTextWindow(70, 30, 16, 2);
    LoadStringIntoWindow(win, (void *) 0x501, -1, -1);
    HuWinMesSpeedSet(win, 0);
    ShowTextWindow(win);
    PlaySound(0x437);
    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        state[i] = 1;
        count[i] = 0;
        wait[i] = (rand8() % 30) + 5;
    }
    while (1) {
        for (i = 0; i < 4; i++) {
            wait[i]--;
            if (state[i] == 1) {
                if ((GwPlayer[i].flags & 1) ? wait[i] <= 0 : ContBtnTrg[GwPlayer[i].port] & 0x8000) {
                    state[i] = 2;
                    MBMotionSet(GwPlayer[i].player_obj, 5, 0);
                    MBMotionEndShiftSet(GwPlayer[i].player_obj, 2, 2);
                }
            } else if (state[i] == 2) {
                count[i]++;
                if (count[i] == 5) {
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
    HideTextWindow(win);
    HuPrcSleep(5);
    for (i = 0; i < 4; i++) {
        state[i] = MBDiceRollValueGet(i);
        order[i] = i;
    }
    for (i = 0; i < 4; i++) {
        for (j = i; j < 4; j++) {
            // Sorts the players by their number.
            if (state[i] < state[j]) {
                wait[0] = state[i];
                state[i] = state[j];
                state[j] = wait[0];
                wait[0] = order[i];
                order[i] = order[j];
                order[j] = wait[0];
            }
        }
    }
    for (i = 0; i < 4; i++) {
        GwPlayer[order[i]].player_index = i;
        MBDiceNumberObjKill(i);
    }
    miniGameStadiumStartCopy_PlayerSort();
    MBStatusInit();
    miniGameStadiumStartCopy_StatusF = 1;
    for (i = 0; i < 4; i++) {
        HidePlayerHUDVisibility(i, 1);
    }
    HuPrcSleep(5);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            win = CreateTextWindow(30, 70, 13, 2);
        } else {
            win = CreateTextWindow(30, 70, 8, 1);
        }
        HuWinInsertMesSet(win, (void *) mbCharNameMesTbl[GwPlayer[i].character], i);
        LoadStringIntoWindow(win, (void *) (i + 0x502), -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x437);
        WaitForTextConfirmation(win);
        HideTextWindow(win);
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 6, 0);
        MBMotionEndShiftSet(GwPlayer[i].player_obj, 2, 2);
        CharFXPlay(0x451, GwPlayer[i].character);
        MBDiceNumberKill(order[i]);
        MBStatusDispMoveSet(i + 10);
        while (MBStatusMoveCheck() != 0) {
            HuPrcVSleep();
        }
        MBPlayerVibrateSet(i, 4);
        HuPrcSleep(20);
    }
    win = CreateTextWindow(30, 70, 17, 2);
    LoadStringIntoWindow(win, (void *) 0x506, -1, -1);
    HuWinMesSpeedSet(win, 0);
    ShowTextWindow(win);
    PlaySound(0x432);
    WaitForTextConfirmation(win);
    HideTextWindow(win);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            MBCoinTakeCreate(i, 10);
        } else {
            MBCoinTakeCreateSound(i, 10, 0);
        }
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 7, 0);
        MBMotionEndShiftSet(GwPlayer[i].player_obj, 2, 2);
    }
    HuPrcSleep(30);
    win = CreateTextWindow(30, 70, 14, 3);
    LoadStringIntoWindow(win, (void *) 0x507, -1, -1);
    HuWinMesSpeedSet(win, 0);
    ShowTextWindow(win);
    PlaySound(0x432);
    WaitForTextConfirmation(win);
    HideTextWindow(win);
    MBDiceKillAll();
    miniGameStadiumStartCopy_DiceF = 0;
}

// Process of the whole scene.
void miniGameStadiumStartCopy_Main(void) {
    miniGameStadiumStartCopy_PipeMain();
    PlayMusic(17);
    miniGameStadiumStartCopy_NokoEnter();
    miniGameStadiumStartCopy_GreetMain();
    miniGameStadiumStartCopy_OrderMain();
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

void miniGameStadiumStartCopy_ObjKill(void);
void miniGameStadiumStartCopy_BackKill();

// Frees everything and goes on when the fade is over.
void miniGameStadiumStartCopy_ExitMain(void) {
    if (WipeStatGet() == 0) {
        miniGameStadiumStartCopy_BackKill();
        miniGameStadiumStartCopy_ObjKill();
        HuWinAllKill();
        if (miniGameStadiumStartCopy_StatusF != 0) {
            MBStatusClose();
        }
        omOvlReturnEx(1);
    }
}

void miniGameStadiumStartCopy_ExitWatch(omObjData *obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(2, 20);
        HuAudSeqFadeOut(30);
        obj->func_ptr = miniGameStadiumStartCopy_ExitMain;
    }
}

// Sets up the systems of the board and loads the characters.
void miniGameStadiumStartCopy_ObjInit(void) {
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
}

// Frees all models and objects.
void miniGameStadiumStartCopy_ObjKill(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBPlayerModelKill(i);
    }
    if (miniGameStadiumStartCopy_NokoModel != NULL) {
        MBModelKill(miniGameStadiumStartCopy_NokoModel);
    }
    if (miniGameStadiumStartCopy_DiceF != 0) {
        MBDiceKillAll();
    }
    MBMotionEndShiftClose();
}

void miniGameStadiumStartCopy_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
}

void miniGameStadiumStartCopy_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
