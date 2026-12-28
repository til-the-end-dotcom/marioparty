// The board of the Minigame Stadium: spectators next to the track and the coin bonus at the start space.

#include "common.h"
#include "spaces.h"
#include "311EC0.h"

void minigameStadiumStart_StartNokoInit(void);
void minigameStadiumStart_NokoInit(void);
void minigameStadiumStart_ToadInit(void);
void minigameStadiumStart_BoardInit(void);
extern Object *minigameStadiumStart_StartNokoModel;
void minigameStadiumStart_StartNokoCreate(void);
void minigameStadiumStart_LookMain(void);
extern Object *minigameStadiumStart_NokoModel;
void minigameStadiumStart_NokoCreate(void);

extern Object *minigameStadiumStart_KinopioModels[];
// First Toad. The others are copies that share its data.
extern Object *minigameStadiumStart_KinopioModel;
void minigameStadiumStart_JumpMain(void);
void minigameStadiumStart_ToadCreate(s16 index);
void sMBWinInputExec(s32 winId, s32 playerNo);
void minigameStadiumStart_StartBonusExec(void);
void minigameStadiumStart_LapEvent(void);
void minigameStadiumStart_StartStopEvent(void);

// Probably frames to wait, speed and gravity for three kinds of jump
// Frames until the next jump, speed and gravity of three kinds of jump.
s16 minigameStadiumStart_JumpWaitTbl[] = {10, 14, 20};
f32 minigameStadiumStart_JumpSpeedTbl[] = {20.0f, 11.0f, 20.0f};
f32 minigameStadiumStart_JumpGravityTbl[] = {-4.0f, -3.0f, -2.0f};

// The spaces on which the objects stand
// The spaces on which the Toads stand.
s16 minigameStadiumStart_KinopioMasuTbl[] = {42, 40, 44, 43, 46, 47, 31};

EventListEntry minigameStadiumStart_StartEventTbl[] = {
    {1, 1, minigameStadiumStart_LapEvent},
    {1, 2, minigameStadiumStart_StartStopEvent},
    {0, 0, NULL},
};

EventTableEntry minigameStadiumStart_EventTbl[] = {
    {50, minigameStadiumStart_StartEventTbl},
    {-1, NULL},
};

// Event 0: a new game. Sets the board number of the stadium (9) and goes to the overlay that starts a board.
void minigameStadiumStart_Init(void) {
    GwSystem.curBoardIndex = 9;
    SetBoardFeatureFlag(FLAG_STADIUM);
    omInitObjMan(0xA, 0);
    omOvlGotoEx(0x35, 0, 0x92);
}

// Event 1: puts all four players on the start space.
void minigameStadiumStart_PlayerPosInit(void) {
    omInitObjMan(0xA, 0);
    SetPlayerOntoChain(0, 0, 0);
    SetPlayerOntoChain(1, 0, 0);
    SetPlayerOntoChain(2, 0, 0);
    SetPlayerOntoChain(3, 0, 0);
    omOvlReturnEx(1);
}

// Sets up what a new board and the return from a minigame have in common: light, players and spectators.
void minigameStadiumStart_BoardInit(void) {
    GW_PLAYER *player;
    Object *playerObj;
    Object *model;
    s32 i;

    omInitObjMan(0x50, 0x28);
    omSysObjInit();
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 300.0f);
    MBDInit(0x63, 0x53, 0x67, 0);
    MBPlayerModelDefaultCreate(0);
    MBPlayerModelDefaultCreate(1);
    MBPlayerModelDefaultCreate(2);
    MBPlayerModelDefaultCreate(3);
    for (i = 0; i < 4; i++) {
        player = GetPlayerStruct(i);
        playerObj = player->player_obj;
        MBModelTempAllocFree(playerObj);
        model = player->player_obj;
        model->flags |= 2;
    }
    minigameStadiumStart_StartNokoInit();
    minigameStadiumStart_NokoInit();
    minigameStadiumStart_ToadInit();
}

// Event 2: the first turn of the board.
void minigameStadiumStart_OvlEntry1(void) {
    PlayMusic(0x31);
    InitCameras(2);
    minigameStadiumStart_BoardInit();
    EventTableHydrate(minigameStadiumStart_EventTbl);
    MBStart(0);
}

// Event 3: back on the board after a minigame.
void minigameStadiumStart_OvlEntry2(void) {
    InitCameras(1);
    minigameStadiumStart_BoardInit();
    MBStart(1);
}

// Process of a spectator who only turns towards the current player.
void minigameStadiumStart_LookMain(void) {
    Vec3f *dir;
    void *obj;

    obj = HuPrcCurrentGet()->user_data;
    dir = obj + 0x18;
    while (1) {
        HuPrcVSleep();
        HuVecSubtract(dir, &GetPlayerStruct(-1)->player_obj->coords, obj + 0xC);
        MBVecNormalize(dir);
    }
}

// Process of a spectator who turns towards the current player and jumps again and again.
void minigameStadiumStart_JumpMain(void) {
    Object *obj = HuPrcCurrentGet()->user_data;
    s32 wait = 0;
    s32 jumpNo;
    u8 randWait;

    while (TRUE) {
        HuPrcVSleep();
        if (wait == 0) {
            jumpNo = rand8() % 3;
            randWait = rand8() % 30;
            wait = randWait + minigameStadiumStart_JumpWaitTbl[jumpNo];
            obj->velY = minigameStadiumStart_JumpSpeedTbl[jumpNo];
            obj->gravity = minigameStadiumStart_JumpGravityTbl[jumpNo];
        }
        wait--;
        HuVecSubtract(&obj->rot, &GetPlayerStruct(-1)->player_obj->coords, &obj->coords);
        MBVecNormalize(&obj->rot);
    }
}

// Creates the Koopa Troopa at the start space.
void minigameStadiumStart_StartNokoCreate(void) {
    Object *model;

    if (minigameStadiumStart_StartNokoModel == 0) {
        model = MBModelCreate(0x89, NULL);
        MBModelTempAllocFree(model);
        minigameStadiumStart_StartNokoModel = model;
        model->flags |= 2;
        HuVecCopy3F(&model->coords, &BoardSpaceGet(0x1D)->coords);
        MBMapFullIconAdd(9, model, 0, 2);
    }
}

void minigameStadiumStart_StartNokoInit(void) {
    minigameStadiumStart_StartNokoModel = 0;
    minigameStadiumStart_StartNokoCreate();
}

// Creates a second Koopa Troopa that only watches.
void minigameStadiumStart_NokoCreate(void) {
    Object *model;

    if (minigameStadiumStart_NokoModel == 0) {
        model = MBModelCreate(0x39, NULL);
        MBModelTempAllocFree(model);
        minigameStadiumStart_NokoModel = model;
        model->flags |= 2;
        HuVecCopy3F(&model->coords, &BoardSpaceGet(0x2D)->coords);
        omAddPrcObj(minigameStadiumStart_LookMain, 0x4800, 0, 0)->user_data = model;
    }
}

void minigameStadiumStart_NokoInit(void) {
    minigameStadiumStart_NokoModel = 0;
    minigameStadiumStart_NokoCreate();
}

// Creates one of the Toads. Those with an odd number jump.
void minigameStadiumStart_ToadCreate(s16 no) {
    Object *model;

    if (minigameStadiumStart_KinopioModels[no] == NULL) {
        if (minigameStadiumStart_KinopioModel == NULL) {
            model = MBModelCreate(7, NULL);
            MBModelTempAllocFree(model);
            minigameStadiumStart_KinopioModel = model;
        } else {
            model = MBModelParamCreate(minigameStadiumStart_KinopioModel);
        }
        minigameStadiumStart_KinopioModels[no] = model;
        model->flags |= 2;
        HuVecCopy3F(&model->coords, &BoardSpaceGet(minigameStadiumStart_KinopioMasuTbl[no])->coords);
        omAddPrcObj((no & 1) ? minigameStadiumStart_JumpMain : minigameStadiumStart_LookMain, 0x4800, 0, 0)->user_data = model;
    }
}

void minigameStadiumStart_ToadInit(void) {
    s32 i;

    minigameStadiumStart_KinopioModel = NULL;
    for (i = 0; i < 7; i++) {
        minigameStadiumStart_KinopioModels[i] = NULL;
        minigameStadiumStart_ToadCreate(i);
    }
}

// At the end of the track: go back to its first space.
void minigameStadiumStart_LapEvent(void) {
    SetNextChainAndSpace(-1, 0, 3);
}

// Gives the player the bonus for passing the start: 10 coins, or 20 in the last turns.
void minigameStadiumStart_StartBonusExec(void) {
    s16 playerNo;
    s16 win20;
    s16 win10;
    s16 win;
    s16 coinNum;

    playerNo = GetCurrentPlayerIndex();
    MBDiceNumberKill(playerNo);
    SetPlayerAnimation(-1, -1, 2);
    // Board flag 0x42: the last turns have begun.
    if (_CheckFlag(FLAG_LAST_TURNS) == 0) {
        win10 = CreateTextWindow(0x48, 0x3C, 0x10, 3);
        win = win10;
        LoadStringIntoWindow(win10, (void *)0x239, -1, -1);
        coinNum = 0xA;
    } else {
        win20 = CreateTextWindow(0x41, 0x3C, 0x11, 3);
        win = win20;
        LoadStringIntoWindow(win20, (void *)0x23A, -1, -1);
        coinNum = 0x14;
    }
    HuWinMesSpeedSet(win, 0);
    ShowTextWindow(win);
    PlaySound(0x432);
    sMBWinInputExec(win, playerNo);
    HideTextWindow(win);
    MBCoinTakeCreate(playerNo, coinNum);
    ShowPlayerCoinChange(playerNo, coinNum);
    HuPrcSleep(0x1E);
    MBDiceNumberDisp(playerNo);
}

// Player goes past the start space.
void minigameStadiumStart_StartPassEvent(void) {
    GwCommon.boardWork[0x1F] = GwCommon.boardWork[0x1F] + 1;
    if ((_CheckFlag(FLAG_LAST_TURNS) == 0) && ((((GwCommon.boardWork[0x1F] % 10) << 0x10) == 0) || (_CheckFlag(FLAG_KOOPA_BONUS_GIVEN) == 0))) {
        if (_CheckFlag(FLAG_KOOPA_BONUS_GIVEN) != 0) {
            MBPlayerVibrate(-1, 1);
        }
        SetBoardFeatureFlag(FLAG_KOOPA_BONUS_GIVEN);
        MBExitOvlSet(0x5F, 0, 1);
        return;
    }
    minigameStadiumStart_StartBonusExec();
}

// Player lands on the start space.
void minigameStadiumStart_StartStopEvent(void) {
    MBPlayerTurnMasu(-1, 8, 0x1D);
    GwCommon.boardWork[0x1F] = GwCommon.boardWork[0x1F] + 1;
    if (_CheckFlag(FLAG_KOOPA_BONUS_GIVEN) == 0) {
        SetBoardFeatureFlag(FLAG_KOOPA_BONUS_GIVEN);
        MBExitOvlSet(0x5F, 0, 1);
    } else {
        minigameStadiumStart_StartBonusExec();
    }
    EndProcess(NULL);
}
