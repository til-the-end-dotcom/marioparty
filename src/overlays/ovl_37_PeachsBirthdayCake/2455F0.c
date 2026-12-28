// Peach's Birthday Cake (second board): the star, the Goomba with the flower lottery, and the Piranha Plants.

#include "common.h"
#include "spaces.h"
#include "2455F0.h"

void mb2_PlantInit(void);
void mb2_PlantOwnerInit(void);
void mb2_ToadInit(void);
void mb2_KoopaTroopaInit(void);
void mb2_BowserInit(void);
void mb2_GoombaInit(void);
void mb2_BoardInit(void);
extern Object *mb2_KoopaTroopaObj;
void mb2_KoopaTroopaCreate(void);
extern Object *mb2_ToadObj;
void mb2_ToadCreate(void);
extern Object *mb2_GoombaObj;
void mb2_GoombaCreate(void);
extern Object *mb2_BowserObj;
void mb2_BowserCreate(void);
extern Object *mb2_PlantBaseObj;
void sMBWinInputExec(s32 winId, s32 playerNo);
void mb2_KoopaTroopaCoin(void);
void mb2_KoopaTroopaPass(void);
void mb2_NextStarProc(void);

void mb2_PlantOwnerCreate(s16 no);

void mb2_LotteryPass(void);
void mb2_LotteryLink(void);
void mb2_BowserPass(void);
void mb2_Link1Masu1(void);
void mb2_KoopaTroopaProc(void);
void mb2_StarMasuPass(void);
void mb2_PlantProc(void);
void mb2_ChancePass(void);

Vec4f mb2_NextStarScissor = { 0.0f, 0.0f, 320.0f, 240.0f };
s16 mb2_GuideMotTbl[] = { 0, 1, 7, 3 };
s16 mb2_PlantMasuTbl[] = { 70, 71, 72, 73, 74, 75, 59, 60, 61, 62, 63, 64, 65, 66 };
s16 mb2_PlantMotTimeTbl[] = { 0, 60, 100, 20, 40, 10, 50, 110, 30, 50, 20, 70, 90, 10, 45 };
s16 mb2_PlantOwnerFileTbl[] = { 29, 30, 31, 32, 33, 34 };

Vec3f mb2_PlantOwnerOfsTbl[] = {
    { -80.0f, 0.0f, 70.0f },
    { -80.0f, 0.0f, 70.0f },
    { -80.0f, 0.0f, 70.0f },
    { -80.0f, 0.0f, 70.0f },
    { -80.0f, 0.0f, 70.0f },
    { -80.0f, 0.0f, 70.0f },
    { 80.0f, 0.0f, 70.0f },
    { 80.0f, 0.0f, 70.0f },
    { 70.0f, 0.0f, 70.0f },
    { 80.0f, 0.0f, 70.0f },
    { 80.0f, 0.0f, 70.0f },
    { 80.0f, 0.0f, 70.0f },
    { 80.0f, 0.0f, 70.0f },
    { 80.0f, 0.0f, 70.0f }
};

f32 mb2_PlantOwnerRotTbl[] = {
    15.0f, 6.0f, 10.0f, 15.0f, 10.0f, 13.0f, -10.0f, -15.0f, -10.0f, -15.0f, -10.0f, -10.0f, 10.0f,
    -10.0f
};

EventListEntry mb2_LotteryPassEventList[] = {
    { 1, 1, mb2_LotteryPass },
    { 2, 1, mb2_LotteryLink },
    { 0, 0, NULL }
};

EventListEntry mb2_BowserPassEventList[] = {
    { 1, 1, mb2_BowserPass },
    { 0, 0, NULL }
};

EventListEntry mb2_Link1Masu1EventList[] = {
    { 1, 1, mb2_Link1Masu1 },
    { 0, 0, NULL }
};

EventListEntry mb2_Link1Masu1EventList2[] = {
    { 1, 1, mb2_Link1Masu1 },
    { 1, 2, mb2_KoopaTroopaProc },
    { 0, 0, NULL }
};

EventListEntry mb2_StarMasuPassEventList[] = {
    { 1, 1, mb2_StarMasuPass },
    { 0, 0, NULL }
};

EventListEntry mb2_PlantEventList[] = {
    { 3, 2, mb2_PlantProc },
    { 0, 0, NULL }
};

EventListEntry mb2_ChancePassEventList[] = {
    { 3, 1, mb2_ChancePass },
    { 0, 0, NULL }
};

EventTableEntry mb2_MasuEventTbl[] = {
    { 84, mb2_Link1Masu1EventList },
    { 80, mb2_StarMasuPassEventList },
    { 81, mb2_LotteryPassEventList },
    { 22, mb2_PlantEventList },
    { 33, mb2_PlantEventList },
    { 55, mb2_PlantEventList },
    { 56, mb2_PlantEventList },
    { 2, mb2_PlantEventList },
    { 3, mb2_PlantEventList },
    { 6, mb2_PlantEventList },
    { 7, mb2_PlantEventList },
    { 12, mb2_PlantEventList },
    { 13, mb2_PlantEventList },
    { 14, mb2_PlantEventList },
    { 15, mb2_PlantEventList },
    { 18, mb2_PlantEventList },
    { 19, mb2_PlantEventList },
    { 31, mb2_ChancePassEventList },
    { 51, mb2_ChancePassEventList },
    { -1, NULL }
};

EventTableEntry mb2_KoopaTroopaEventTbl[] = { { 84, mb2_Link1Masu1EventList2 }, { -1, NULL } };
EventTableEntry mb2_BowserEventTbl[] = { { 85, mb2_BowserPassEventList }, { -1, NULL } };

// A star appears at its place, spins, shrinks and sinks.
void mb2_StarMarkProc(void) {
    Object* obj;
    f32 scale;
    f32 rotY;
    s32 i;
    void* space;
    void* trail;

    space = HuPrcCurrentGet()->user_data;
    PlaySound(0x6D);
    obj = MBModelCreate(0x40, NULL);
    obj->flags |= 4;
    MBModelCameraFace(obj);
    HuVecCopy3F(&obj->coords, space + 4);
    obj->height = 500.0f;
    trail = MBTrailCreate(obj, 0);
    scale = 0.0f;
    for(i = 0; i < 6; i++) {
        HuVecCopyXYZ(&obj->xScale, scale, scale, scale);
        scale += 0.4f;
        HuPrcVSleep();
    }
    for(i = 0; i < 3; i++) {
        HuVecCopyXYZ(&obj->xScale, scale, scale, scale);
        scale -= 0.4f;
        HuPrcVSleep();
    }
    HuPrcSleep(0x1E);
    PlaySound(0x44);
    rotY = 0.0f;
    while (TRUE) {
        HuMtxRotYF(HmfModelData[*obj->omObj1->model].mtx[0], rotY);
        rotY += 20.0f;
        scale -= 0.02f;
        if (scale < 0.0f) {
            break;
        }
        HuVecCopyXYZ(&obj->xScale, scale, scale, scale);
        obj->height -= 6.0f;
        HuPrcVSleep();
    }
    MBTrailStop(trail);
    HuPrcSleep(0x1E);
    MBModelKill(obj);
    EndProcess(NULL);
}

// Lets the guide jump once.
void mb2_GuideJump(MBGuide* guide) {
    Object* obj;

    obj = guide->obj;
    obj->velY = 20.0f;
    obj->gravity = -3.0f;

    MBMotionSet(guide->obj, 0, 0);
    HuPrcSleep(3);

    while (MBMotionCheck(guide->obj) == 0) {
        HuPrcVSleep();
    }

    MBMotionSet(guide->obj, -1, 2);
}

// The guide shows where the star is, then back to the overlay before.
void mb2_NextStarProc(void) {
    MBGuide *guide;
    void *space;

    PlayMusic(0x2B);
    guide = MBGuideCreate(mb2_GuideMotTbl);
    SetFadeInTypeAndTime(2, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    MBBackThreadPriSet();
    MBCameraScrollDivSet(3.0f);
    mb2_GuideJump(guide);
    LoadStringIntoWindow(guide->winId, (void *)0x4E6, -1, -1);
    HuWinStyledOpen(guide->winId, 1);
    PlaySound(0x465);
    WaitForTextConfirmation(guide->winId);
    HuWinStyledClose(guide->winId, 1);
    HuWinMesClear(guide->winId);
    space = BoardSpaceGet(0x44);
    MBCameraPos3DSet(space + 4);
    MBCameraSpeedSet(5.0f);
    HuPrcSleep(5);
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    omAddPrcObj(mb2_StarMarkProc, 0x4800, 0, 0)->user_data = space;
    HuPrcSleep(0x1E);
    LoadStringIntoWindow(guide->winId, (void *)0x4E7, -1, -1);
    HuWinStyledOpen(guide->winId, 1);
    WaitForTextConfirmation(guide->winId);
    HuWinStyledClose(guide->winId, 1);
    HuAudSeqFadeOut(0x5A);
    HuPrcSleep(0x1E);
    InitFadeOut(2, 0x10);
    HuPrcSleep(0x11);
    MBGuideKill(guide);
    MBDExit();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// Event 0: set the board, then the start of a board game.
void mb2_StartOvl(void) {
    GwSystem.curBoardIndex = 1;
    omInitObjMan(0xA, 0);
    omOvlGotoEx(0x35, 0, 0x92);
}

// Event 1: set up a new game on this board. Nobody owns a Piranha Plant yet.
void mb2_SaveInitOvl(void) {
    omInitObjMan(0xA, 0);
    SetPlayerOntoChain(0, 1, 0);
    SetPlayerOntoChain(1, 1, 0);
    SetPlayerOntoChain(2, 1, 0);
    SetPlayerOntoChain(3, 1, 0);
    GwCommon.boardWork[0] = -1;
    GwCommon.boardWork[1] = -1;
    GwCommon.boardWork[2] = -1;
    GwCommon.boardWork[3] = -1;
    GwCommon.boardWork[4] = -1;
    GwCommon.boardWork[5] = -1;
    GwCommon.boardWork[6] = -1;
    GwCommon.boardWork[7] = -1;
    GwCommon.boardWork[8] = -1;
    GwCommon.boardWork[9] = -1;
    GwCommon.boardWork[10] = -1;
    GwCommon.boardWork[11] = -1;
    GwCommon.boardWork[12] = -1;
    GwCommon.boardWork[13] = -1;
    GwCommon.boardWork[18] = 4;
    GwCommon.boardWork[24] = 0;
    GwCommon.boardWork[15] = 5;
    GwCommon.boardWork[17] = 0;
    omOvlReturnEx(1);
}

// Load the board, the players and all figures.
void mb2_BoardInit(void) {
    GW_PLAYER *player;
    Object *obj;
    Object *obj2;
    s32 i;

    omInitObjMan(0x50, 0x28);
    omSysObjInit();
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 300.0f);
    MBDInit(7, 0x46, 0xE, 0);
    MBPlayerModelDefaultCreate(0);
    MBPlayerModelDefaultCreate(1);
    MBPlayerModelDefaultCreate(2);
    MBPlayerModelDefaultCreate(3);
    for (i = 0; i < 4; i++) {
        player = GetPlayerStruct(i);
        obj = player->player_obj;
        MBModelTempAllocFree(obj);
        obj2 = player->player_obj;
        obj2->flags |= 2;
    }
    mb2_ToadInit();
    mb2_PlantInit();
    mb2_PlantOwnerInit();
    if (_CheckFlag(FLAG_ITEM_USE_KOOPA) == 0) {
        mb2_KoopaTroopaInit();
    }
    if (_CheckFlag(FLAG_ITEM_USE_BOWSER) == 0) {
        mb2_BowserInit();
    }
    mb2_GoombaInit();
}

// Event 2: the board at the start of a turn.
void mb2_MainOvl(void) {
    PlayMusic(9);
    InitCameras(2);
    mb2_BoardInit();
    EventTableHydrate(mb2_MasuEventTbl);
    if (_CheckFlag(FLAG_ITEM_USE_KOOPA) == 0) {
        EventTableHydrate(mb2_KoopaTroopaEventTbl);
    }
    if (_CheckFlag(FLAG_ITEM_USE_BOWSER) == 0) {
        EventTableHydrate(mb2_BowserEventTbl);
    }
    MBStart(0);
}

// Event 3: the turn goes on after another overlay.
void mb2_ReturnOvl(void) {
    InitCameras(1);
    mb2_BoardInit();
    MBStart(1);
}

// Make Koopa Troopa's model.
void mb2_KoopaTroopaCreate(void) {
    Object *object;

    if (mb2_KoopaTroopaObj == 0) {
        object = MBModelCreate(0x39, NULL);
        MBModelTempAllocFree(object);
        mb2_KoopaTroopaObj = object;
        object->flags |= 2;
        HuVecCopy3F(&object->coords, &BoardSpaceGet(0x3A)->coords);
        MBMapFullIconAdd(9, object, 0, 0);
    }
}

// Set up Koopa Troopa.
void mb2_KoopaTroopaInit(void) {
    mb2_KoopaTroopaObj = 0;
    mb2_KoopaTroopaCreate();
}

// Make Toad with the star.
void mb2_ToadCreate(void) {
    Object *object;

    if (mb2_ToadObj == 0) {
        object = MBModelCreate(0x3A, NULL);
        MBModelTempAllocFree(object);
        object->flags |= 2;
        mb2_ToadObj = object;
        MBModelCameraFace(object);
        HuVecCopy3F(&object->coords, &BoardSpaceGet(0x44)->coords);
        MBMapFullIconAdd(6, object, 0, 0);
    }
}

// Set up Toad.
void mb2_ToadInit(void) {
    mb2_ToadObj = 0;
    mb2_ToadCreate();
}

// Make the Goomba of the flower lottery.
void mb2_GoombaCreate(void) {
    Object *object;

    if (mb2_GoombaObj == 0) {
        object = MBModelCreate(0xB, NULL);
        MBModelTempAllocFree(object);
        object->flags |= 2;
        mb2_GoombaObj = object;
        HuVecCopy3F(&object->coords, &BoardSpaceGet(0x45)->coords);
    }
}

// Set up the Goomba.
void mb2_GoombaInit(void) {
    mb2_GoombaObj = 0;
    mb2_GoombaCreate();
}

// Make Bowser's model.
void mb2_BowserCreate(void) {
    Object *object;

    if (mb2_BowserObj == 0) {
        object = MBModelCreate(0x3B, NULL);
        MBModelTempAllocFree(object);
        mb2_BowserObj = object;
        object->flags |= 2;
        HuVecCopy3F(&object->coords, &BoardSpaceGet(0x43)->coords);
        MBMapFullIconAdd(7, object, 0, 0);
    }
}

// Set up Bowser.
void mb2_BowserInit(void) {
    mb2_BowserObj = 0;
    mb2_BowserCreate();
}

// Make the Piranha Plant of a happening space.
void mb2_PlantCreate(s16 no) {
    Object *object;

    if (mb2_PlantObj[no] == 0) {
        mb2_PlantObjNum += 2;
        if (mb2_PlantBaseObj == NULL) {
            object = MBModelCreate(0x23, NULL);
            MBModelTempAllocFree(object);
            mb2_PlantBaseObj = object;
        } else {
            object = MBModelParamCreate(mb2_PlantBaseObj);
        }
        object->flags |= 2;
        mb2_PlantObj[no] = object;
        HuVecCopyXYZ(&object->xScale, 0.8f, 0.8f, 0.8f);
        HuVecCopy3F(&object->coords, &BoardSpaceGet(mb2_PlantMasuTbl[no])->coords);
        Hu3DMotionTimeSet(*object->omObj1->model, mb2_PlantMotTimeTbl[no]);
    }
}

// Set up the Piranha Plants that were bought.
void mb2_PlantInit(void) {
    s32 i;

    mb2_PlantObjNum = 0;
    mb2_PlantBaseObj = NULL;
    for (i = 0; i < 14; i++) {
        mb2_PlantObj[i] = NULL;
        if (GwCommon.boardWork[i] != -1) {
            mb2_PlantCreate(i);
        }
    }
}

// Make the sign with the owner of a Piranha Plant.
void mb2_PlantOwnerCreate(s16 no) {
    Vec3f offset;
    Object *obj;
    BoardSpace *space;
    s16 player = GwCommon.boardWork[no];

    if (mb2_PlantOwnerObj[no] == NULL && player >= 0) {
        mb2_PlantOwnerNum[player]++;
        if (mb2_PlantOwnerBaseObj[player] == NULL) {
            obj = MBModelCreate(mb2_PlantOwnerFileTbl[GwPlayer[player].character], NULL);
            MBModelTempAllocFree(obj);
            mb2_PlantOwnerBaseObj[player] = obj;
        } else {
            obj = MBModelParamCreate(mb2_PlantOwnerBaseObj[player]);
        }
        obj->flags |= 2;
        mb2_PlantOwnerObj[no] = obj;
        HuVecCopyXYZ(&obj->xScale, 0.8f, 0.8f, 0.8f);
        space = BoardSpaceGet(mb2_PlantMasuTbl[no]);
        HuVecCopy3F(&offset, &mb2_PlantOwnerOfsTbl[no]);
        HuVecAdd(&obj->coords, &space->coords, &offset);
        obj->omObj1->rot.x = -30.0f;
        obj->omObj1->rot.z = mb2_PlantOwnerRotTbl[no];
    }
}

// Set up the signs of all Piranha Plants.
void mb2_PlantOwnerInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        mb2_PlantOwnerNum[i] = 0;
        mb2_PlantOwnerBaseObj[i] = NULL;
    }
    for (i = 0; i < 14; i++) {
        mb2_PlantOwnerObj[i] = NULL;
        if (GwCommon.boardWork[i] != -1) {
            mb2_PlantOwnerCreate(i);
        }
    }
}

// A player reaches the Goomba: the flower lottery starts in its own overlay.
void mb2_LotteryPass(void) {
    MBPlayerTurnMasu(-1, 8, 0x45);
    MBExitOvlSet(0x4B, 0, 1);
    SetEventReturnFlag(1);
}

// After the lottery: the way goes on to Bowser or to the star.
void mb2_LotteryLink(void) {

    if (GwCommon.boardWork[0x18] != 0) {
        SetNextChainAndSpace(-1, 2, 0);
    } else {
        SetNextChainAndSpace(-1, 0, 0);
    }
}

// A player reaches Bowser.
void mb2_BowserPass(void) {
    MBPlayerTurnMasu(-1, 8, 0x43);
    MBExitOvlDataSet(0x49, 0, 3, 1);
}

// The way goes on at chain 1, second space.
void mb2_Link1Masu1(void) {
    SetNextChainAndSpace(-1, 1, 1);
}

// *
void mb2_KoopaTroopaCoin(void) {
    s16 playerNo;
    s16 win3;
    s16 win2;
    s16 win;
    s16 coinNum;

    playerNo = GetCurrentPlayerIndex();
    MBDiceNumberKill(playerNo);
    SetPlayerAnimation(-1, -1, 2);
    if (_CheckFlag(FLAG_LAST_TURNS) == 0) {
        win2 = CreateTextWindow(0x48, 0x3C, 0x10, 3);
        win = win2;
        LoadStringIntoWindow(win2, (void *)0x239, -1, -1);
        coinNum = 0xA;
    } else {
        win3 = CreateTextWindow(0x41, 0x3C, 0x11, 3);
        win = win3;
        LoadStringIntoWindow(win3, (void *)0x23A, -1, -1);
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

// *
void mb2_KoopaTroopaPass(void) {
    GwCommon.boardWork[0x1F] = GwCommon.boardWork[0x1F] + 1;
    if ((_CheckFlag(FLAG_LAST_TURNS) == 0) && ((((GwCommon.boardWork[0x1F] % 10) << 0x10) == 0) || (_CheckFlag(FLAG_KOOPA_BONUS_GIVEN) == 0))) {
        if (_CheckFlag(FLAG_KOOPA_BONUS_GIVEN) != 0) {
            MBPlayerVibrate(-1, 1);
        }
        SetBoardFeatureFlag(FLAG_KOOPA_BONUS_GIVEN);
        MBExitOvlSet(0x5F, 0, 1);
        return;
    }
    mb2_KoopaTroopaCoin();
}

// *
void mb2_KoopaTroopaProc(void) {
    MBPlayerTurnMasu(-1, 8, 0x3A);
    mb2_KoopaTroopaPass();
    EndProcess(NULL);
}

// A player reaches the star: the overlay for buying it starts.
void mb2_StarMasuPass(void) {
    GwSystem.starFlagNo = 0x4C;
    MBPlayerTurnMasu(-1, 8, 0x44);
    MBExitOvlSet(0x44, 0, 2);
}

// Happening space: a free one can be bought for 30 coins. The Piranha Plant of another player takes a star.
void mb2_PlantProc(void) {
    s16 masuNo = GetCurrentSpaceIndex();
    GW_PLAYER *player = GetPlayerStruct(-1);
    s16 win;
    s16 i;

    switch (masuNo) {
        case 0x16:
            i = 0;
            break;
        case 0x21:
            i = 1;
            break;
        case 0x37:
            i = 2;
            break;
        case 0x38:
            i = 3;
            break;
        case 0x2:
            i = 4;
            break;
        case 0x3:
            i = 5;
            break;
        case 0x6:
            i = 6;
            break;
        case 0x7:
            i = 7;
            break;
        case 0xC:
            i = 8;
            break;
        case 0xD:
            i = 9;
            break;
        case 0xE:
            i = 10;
            break;
        case 0xF:
            i = 11;
            break;
        case 0x12:
            i = 12;
            break;
        case 0x13:
            i = 13;
            break;
        default:
            return;
    }
    if (GwCommon.boardWork[i] < 0) {
        if (PlayerHasCoins(-1, 30) != 0) {
            GwCommon.boardWork[14] = i;
            MBExitOvlSet(0x4A, 0, 4);
        } else {
            while (MBCameraStopCheck() != 0) {
                HuPrcVSleep();
            }
            HuPrcVSleep();
            win = CreateTextWindow(0x3C, 0x40, 0x11, 1);
            LoadStringIntoWindow(win, (void *) 0x1A4, -1, -1);
            HuWinMesSpeedSet(win, 0);
            ShowTextWindow(win);
            sMBWinInputExec(win, player->player_index);
            HideTextWindow(win);
        }
    } else if (GwSystem.curPlayerIndex == GwCommon.boardWork[i]) {
        while (MBCameraStopCheck() != 0) {
            HuPrcVSleep();
        }
        HuPrcVSleep();
        win = CreateTextWindow(0x50, 0x40, 0xD, 2);
        LoadStringIntoWindow(win, (void *) 0x1A6, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, player->player_index);
        HideTextWindow(win);
    } else if (player->stars == 0) {
        while (MBCameraStopCheck() != 0) {
            HuPrcVSleep();
        }
        HuPrcVSleep();
        win = CreateTextWindow(0x41, 0x40, 0x10, 2);
        LoadStringIntoWindow(win, (void *) 0x1A5, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, player->player_index);
        HideTextWindow(win);
    } else {
        GwCommon.boardWork[14] = i;
        MBExitOvlSet(0x4C, 0, 4);
    }
    EndProcess(NULL);
}

// Chance Time for everyone against the player.
void mb2_ChancePass(void) {
    GW_PLAYER *player;
    s32 i;

    for (i = 0; i < 4; i++) {
        player = GetPlayerStruct(i);
        player->group = i != GetCurrentPlayerIndex();
    }
    MBExitOvlDataSet(1, 0, 5, 1);
}

// Event 4: show the star.
void mb2_NextStarOvl(void) {
    InitCameras(2);
    CameraScissorSet(1, &mb2_NextStarScissor);
    mb2_BoardInit();
    MBStart(2);
    omAddPrcObj(mb2_NextStarProc, 0x1005, 0, 0);
}
