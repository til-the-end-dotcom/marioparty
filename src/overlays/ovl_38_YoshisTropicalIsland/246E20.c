// Yoshi's Tropical Island (third board): the star that changes places with Bowser, and the Thwomps on the bridges.

#include "common.h"
#include "246E20.h"
#include "spaces.h"

void mb3_KoopaTroopaInit(void);
void mb3_ToadInit(void);
void mb3_BowserInit(void);
void mb3_ThwompInit(void);
void mb3_BooInit(void);
void mb3_Deco1Init(void);
void mb3_Deco2Init(void);
void mb3_RotObjInit(void);
extern Object *mb3_ThwompObj[];
void mb3_BoardInit(void);
extern Object *mb3_KoopaTroopaObj;
void mb3_KoopaTroopaCreate(void);
extern Object *mb3_ToadObj;
void mb3_ToadCreate(s16 place);
extern Object *mb3_BowserObj;
void mb3_BowserCreate(s16 place);
extern Object *mb3_ThwompBaseObj;
void mb3_ThwompCreate(s16 no);

extern Object *mb3_BooObj;
void mb3_BooCreate(void);
extern Object *mb3_Deco1Obj;
void mb3_Deco1Create(void);
extern Object *mb3_Deco2Obj;
void mb3_Deco2Create(void);
extern Object *mb3_RotObjBaseObj;
void mb3_RotObjCreate(s16 no);
void mb3_RotObjProc(void);
s32 mb3_ThwompCoinCheck(s16 no, s16 add);
extern s16 mbPlayerBtnF;
extern s32 mb3_HelpWin1;
extern s32 mb3_HelpWin2;
extern s32 mb3_HelpWin3;
extern s32 mb3_HelpWin4;

// Work of the process that waits for the falling Thwomp.
typedef struct MB3VibrateWork {
/* 0x00 */ s16 no;
/* 0x02 */ s16 playerNo;
} MB3VibrateWork;

void mb3_ThwompVibrateProc(void);
void mb3_ThwompExec(MB3Thwomp *thwomp);
void mb3_ThwompFall(s16 no);
void sMBWinInputExec(s32 winId, s32 playerNo);
void mb3_KoopaTroopaCoin(void);
void mb3_KoopaTroopaPass(void);
void mb3_NextStarProc(void);

void mb3_Thwomp1CoinCheck40(void);
void mb3_Thwomp1CoinCheck20(void);
void mb3_Thwomp1CoinCheck10(void);
void mb3_Thwomp2CoinCheck10(void);
void mb3_Thwomp1Proc(void);
void mb3_Thwomp1Link(void);
void mb3_Thwomp2Proc(void);
void mb3_Thwomp2Link(void);
void mb3_ThwompPassed(void);
void mb3_Link2(void);
void mb3_Link0(void);
void mb3_Link6Masu1(void);
void mb3_KoopaTroopaProc(void);
void mb3_Star1Pass(void);
void mb3_Star2Pass(void);
void mb3_BooPass(void);
void mb3_StarSwapStop(void);
void mb3_ChancePass(void);

Vec4f mb3_NextStarScissor = { 0.0f, 0.0f, 320.0f, 240.0f };
s16 mb3_GuideMotTbl[] = { 0, 1, 7, 3 };
s16 mb3_StarMasuTbl[] = { 58, 59 };
s16 mb3_StarIconOfsTbl[][2] = { { -3, 0 }, { 3, 0 } };
s16 mb3_ThwompMasuTbl[] = { 56, 57 };
s16 mb3_RotObjMasuTbl[] = { 67, 66, 69, 64, 65, 68, 70 };
f32 mb3_RotObjRotTbl[] = { 16.0f, 70.0f, 130.0f, 50.0f, 270.0f, 300.0f, 200.0f };

DecisionTreeNonLeafNode mb3_Thwomp1ComTree_1[] = {
    { 4, { 0x500000 }, { 0xA1E } },
    { 5, { 1 }, { 0x321E } },
    { 5, { 2 }, { 0x3C28 } },
    { 5, { 4 }, { 0x5A3C } },
    { 0, { 0 }, { 0x6446 } }
};

DecisionTreeNonLeafNode mb3_Thwomp1ComTree_2[] = {
    { 5, { 1 }, { 0x141E } },
    { 5, { 2 }, { 0xA14 } },
    { 5, { 4 }, { 0xA } },
    { 0, { 0 }, { 0xA } }
};

DecisionTreeNonLeafNode mb3_Thwomp1ComTree_3[] = {
    { 4, { 0x510000 }, { (u32) mb3_Thwomp1ComTree_2 } },
    { 5, { 1 }, { 0x3232 } },
    { 5, { 2 }, { 0x2832 } },
    { 5, { 4 }, { 0x1E32 } },
    { 0, { 0 }, { 0x1E32 } }
};

DecisionTreeNonLeafNode mb3_Thwomp1ComTree_4[] = {
    { 5, { 1 }, { 0x1463C } },
    { 5, { 2 }, { 0x15046 } },
    { 5, { 4 }, { 0x15A46 } },
    { 0, { 0 }, { 0x16450 } }
};

DecisionTreeNonLeafNode mb3_Thwomp1ComTree_5[] = {
    { 5, { 1 }, { 0x13C50 } },
    { 5, { 2 }, { 0x1463C } },
    { 5, { 4 }, { 0x14646 } },
    { 0, { 0 }, { 0x15046 } }
};

DecisionTreeNonLeafNode mb3_Thwomp1ComTree_6[] = {
    { 6, { (u32) mb3_Thwomp1CoinCheck20 }, { (u32) mb3_Thwomp1ComTree_4 } },
    { 6, { (u32) mb3_Thwomp1CoinCheck10 }, { (u32) mb3_Thwomp1ComTree_5 } },
    { 5, { 1 }, { 0x13C3C } },
    { 5, { 2 }, { 0x13C32 } },
    { 5, { 4 }, { 0x13232 } },
    { 0, { 0 }, { 0x13232 } }
};

DecisionTreeNonLeafNode mb3_Thwomp1ComTree_7[] = {
    { 4, { 0x500000 }, { (u32) mb3_Thwomp1ComTree_6 } },
    { 5, { 1 }, { 0x3C32 } },
    { 5, { 2 }, { 0x463C } },
    { 5, { 4 }, { 0x5A46 } },
    { 0, { 0 }, { 0x645A } }
};

DecisionTreeNonLeafNode mb3_Thwomp1ComTree_8[] = {
    { 5, { 1 }, { 0x15A5A } },
    { 5, { 2 }, { 0x15050 } },
    { 5, { 4 }, { 0x14646 } },
    { 0, { 0 }, { 0x14146 } }
};

DecisionTreeNonLeafNode mb3_Thwomp1ComTree_9[] = {
    { 5, { 1 }, { 0x15A5A } },
    { 5, { 2 }, { 0x15050 } },
    { 5, { 4 }, { 0x13C3C } },
    { 0, { 0 }, { 0x1323C } }
};

DecisionTreeNonLeafNode mb3_Thwomp1ComTree_10[] = {
    { 5, { 1 }, { 0x15050 } },
    { 5, { 2 }, { 0x14646 } },
    { 5, { 4 }, { 0x13C3C } },
    { 0, { 0 }, { 0x1323C } }
};

DecisionTreeNonLeafNode mb3_Thwomp1ComTree_11[] = {
    { 6, { (u32) mb3_Thwomp1CoinCheck40 }, { (u32) mb3_Thwomp1ComTree_8 } },
    { 6, { (u32) mb3_Thwomp1CoinCheck20 }, { (u32) mb3_Thwomp1ComTree_9 } },
    { 6, { (u32) mb3_Thwomp1CoinCheck10 }, { (u32) mb3_Thwomp1ComTree_10 } },
    { 5, { 1 }, { 0x1463C } },
    { 5, { 2 }, { 0x13228 } },
    { 5, { 4 }, { 0x1281E } },
    { 0, { 0 }, { 0x12D1E } }
};

DecisionTreeNonLeafNode mb3_Thwomp1ComTree_12[] = {
    { 4, { 0x510000 }, { (u32) mb3_Thwomp1ComTree_11 } },
    { 5, { 1 }, { 0x5555 } },
    { 5, { 2 }, { 0x5A5A } },
    { 5, { 4 }, { 0x5F5A } },
    { 0, { 0 }, { 0x645F } }
};

DecisionTreeNonLeafNode mb3_Thwomp1ComTree_13[] = {
    { 5, { 1 }, { 0x15F5F } },
    { 5, { 2 }, { 0x1645A } },
    { 5, { 4 }, { 0x16464 } },
    { 0, { 0 }, { 0x16464 } }
};

DecisionTreeNonLeafNode mb3_Thwomp1ComTree_14[] = {
    { 5, { 1 }, { 0x15A5A } },
    { 5, { 2 }, { 0x15F5A } },
    { 5, { 4 }, { 0x15F5A } },
    { 0, { 0 }, { 0x15F5A } }
};

DecisionTreeNonLeafNode mb3_Thwomp1ComTree[] = {
    { 3, { 2 }, { (u32) mb3_Thwomp1ComTree_1 } },
    { 3, { 8 }, { (u32) mb3_Thwomp1ComTree_3 } },
    { 3, { 0x20 }, { (u32) mb3_Thwomp1ComTree_7 } },
    { 3, { 0x200 }, { (u32) mb3_Thwomp1ComTree_12 } },
    { 4, { 0x500000 }, { 0x6464 } },
    { 6, { (u32) mb3_Thwomp1CoinCheck20 }, { (u32) mb3_Thwomp1ComTree_13 } },
    { 6, { (u32) mb3_Thwomp1CoinCheck10 }, { (u32) mb3_Thwomp1ComTree_14 } },
    { 5, { 1 }, { 0x15A5A } },
    { 5, { 2 }, { 0x15A5A } },
    { 5, { 4 }, { 0x15A5A } },
    { 0, { 0 }, { 0x15F5A } }
};

DecisionTreeNonLeafNode mb3_Thwomp2ComTree_1[] = {
    { 5, { 1 }, { 0x3246 } },
    { 5, { 2 }, { 0x3C46 } },
    { 5, { 4 }, { 0x4646 } },
    { 0, { 0 }, { 0x5046 } }
};

DecisionTreeNonLeafNode mb3_Thwomp2ComTree_2[] = {
    { 4, { 0x510000 }, { (u32) mb3_Thwomp2ComTree_1 } },
    { 5, { 1 }, { 0x281E } },
    { 5, { 2 }, { 0x3228 } },
    { 5, { 4 }, { 0x463C } },
    { 0, { 0 }, { 0x503C } }
};

DecisionTreeNonLeafNode mb3_Thwomp2ComTree_3[] = {
    { 5, { 1 }, { 0x15F5A } },
    { 5, { 2 }, { 0x15A5A } },
    { 5, { 4 }, { 0x1505A } },
    { 0, { 0 }, { 0x1465A } }
};

DecisionTreeNonLeafNode mb3_Thwomp2ComTree[] = {
    { 3, { 0x10 }, { (u32) mb3_Thwomp2ComTree_2 } },
    { 4, { 0x510000 }, { 0x5F5F } },
    { 6, { (u32) mb3_Thwomp2CoinCheck10 }, { (u32) mb3_Thwomp2ComTree_3 } },
    { 5, { 1 }, { 0x15F5A } },
    { 5, { 2 }, { 0x15A5A } },
    { 5, { 4 }, { 0x1465A } },
    { 0, { 0 }, { 0x13C5A } }
};

s16 mb3_Thwomp1ArrowTbl[] = { 53, 50, -1 };
MB3Thwomp mb3_Thwomp1Data = { 0, mb3_Thwomp1ArrowTbl, mb3_Thwomp1ComTree, 1, 0 };

EventListEntry mb3_Thwomp1EventList[] = {
    { 1, 2, mb3_Thwomp1Proc },
    { 2, 1, mb3_Thwomp1Link },
    { 0, 0, NULL }
};

s16 mb3_Thwomp2ArrowTbl[] = { 43, 37, -1 };
MB3Thwomp mb3_Thwomp2Data = { 1, mb3_Thwomp2ArrowTbl, mb3_Thwomp2ComTree, 3, 2 };

EventListEntry mb3_Thwomp2EventList[] = {
    { 1, 2, mb3_Thwomp2Proc },
    { 2, 1, mb3_Thwomp2Link },
    { 0, 0, NULL }
};

EventListEntry mb3_ThwompPassedEventList[] = {
    { 1, 1, mb3_ThwompPassed },
    { 0, 0, NULL }
};

EventListEntry mb3_Link2EventList[] = {
    { 1, 1, mb3_Link2 },
    { 0, 0, NULL }
};

EventListEntry mb3_Link0EventList[] = {
    { 1, 1, mb3_Link0 },
    { 0, 0, NULL }
};

EventListEntry mb3_Link6Masu1EventList[] = {
    { 1, 1, mb3_Link6Masu1 },
    { 0, 0, NULL }
};

EventListEntry mb3_Link6Masu1EventList2[] = {
    { 1, 1, mb3_Link6Masu1 },
    { 1, 2, mb3_KoopaTroopaProc },
    { 0, 0, NULL }
};

EventListEntry mb3_Star1PassEventList[] = {
    { 1, 1, mb3_Star1Pass },
    { 0, 0, NULL }
};

EventListEntry mb3_Star2PassEventList[] = {
    { 1, 1, mb3_Star2Pass },
    { 0, 0, NULL }
};

EventListEntry mb3_BooPassEventList[] = {
    { 1, 1, mb3_BooPass },
    { 0, 0, NULL }
};

EventListEntry mb3_StarSwapStopEventList[] = {
    { 3, 1, mb3_StarSwapStop },
    { 0, 0, NULL }
};

EventListEntry mb3_ChancePassEventList[] = {
    { 3, 1, mb3_ChancePass },
    { 0, 0, NULL }
};

EventTableEntry mb3_MasuEventTbl[] = {
    { 74, mb3_Star1PassEventList },
    { 76, mb3_Star2PassEventList },
    { 72, mb3_Thwomp1EventList },
    { 77, mb3_Thwomp2EventList },
    { 0, mb3_StarSwapStopEventList },
    { 54, mb3_StarSwapStopEventList },
    { 17, mb3_StarSwapStopEventList },
    { 48, mb3_StarSwapStopEventList },
    { 26, mb3_StarSwapStopEventList },
    { 34, mb3_StarSwapStopEventList },
    { 41, mb3_StarSwapStopEventList },
    { 45, mb3_ChancePassEventList },
    { 14, mb3_ChancePassEventList },
    { 50, mb3_ThwompPassedEventList },
    { 37, mb3_ThwompPassedEventList },
    { 5, mb3_Link2EventList },
    { 49, mb3_Link0EventList },
    { 71, mb3_Link6Masu1EventList },
    { -1, NULL }
};

EventTableEntry mb3_KoopaTroopaEventTbl[] = {
    { 71, mb3_Link6Masu1EventList2 },
    { -1, NULL }
};

EventTableEntry mb3_BooEventTbl[] = {
    { 73, mb3_BooPassEventList },
    { -1, NULL }
};

// A star appears at the new place, spins, shrinks and sinks.
void mb3_StarMarkProc(void) {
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
void mb3_GuideJump(MBGuide* guide) {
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

// The guide shows where the next star is, then back to the overlay before.
void mb3_NextStarProc(void) {
    MBGuide *guide;
    void *space;

    PlayMusic(0x2B);
    guide = MBGuideCreate(mb3_GuideMotTbl);
    SetFadeInTypeAndTime(2, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    MBBackThreadPriSet();
    MBCameraScrollDivSet(3.0f);
    mb3_GuideJump(guide);
    LoadStringIntoWindow(guide->winId, (void *)0x4E6, -1, -1);
    HuWinStyledOpen(guide->winId, 1);
    PlaySound(0x465);
    WaitForTextConfirmation(guide->winId);
    HuWinStyledClose(guide->winId, 1);
    HuWinMesClear(guide->winId);
    space = BoardSpaceGet(0x3B);
    MBCameraPos3DSet(space + 4);
    MBCameraSpeedSet(5.0f);
    HuPrcSleep(5);
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    omAddPrcObj(mb3_StarMarkProc, 0x4800, 0, 0)->user_data = space;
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
void mb3_StartOvl(void) {
    GwSystem.curBoardIndex = 2;
    omInitObjMan(0xA, 0);
    omOvlGotoEx(0x35, 0, 0x92);
}

// Event 1: set up a new game on this board.
void mb3_SaveInitOvl(void) {
    omInitObjMan(0xA, 0);
    SetPlayerOntoChain(0, 6, 0);
    SetPlayerOntoChain(1, 6, 0);
    SetPlayerOntoChain(2, 6, 0);
    SetPlayerOntoChain(3, 6, 0);
    GwCommon.boardWork[0] = 0;
    GwCommon.boardWork[1] = 0;
    GwCommon.boardWork[5] = 1;
    GwCommon.boardWork[3] = 0;
    omOvlReturnEx(1);
}

// Load the board, the players and all figures. A player who just paid a Thwomp stands behind it.
void mb3_BoardInit(void) {
    GW_PLAYER *player;
    GW_PLAYER *player2;
    Object *obj;
    Object *obj2;
    s32 i;

    omInitObjMan(0x50, 0x28);
    omSysObjInit();
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 300.0f);
    MBDInit(0x12, 0x47, 0x19, 0);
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
    mb3_ToadInit();
    mb3_BowserInit();
    mb3_ThwompInit();
    mb3_Deco1Init();
    mb3_Deco2Init();
    mb3_RotObjInit();
    if (_CheckFlag(FLAG_ITEM_USE_KOOPA) == 0) {
        mb3_KoopaTroopaInit();
    }
    if (_CheckFlag(FLAG_ITEM_USE_BOO) == 0) {
        mb3_BooInit();
    }
    if (GwCommon.boardWork[5] != 0) {
        BoardSpaceTypeSet(0x4A, 0);
        BoardSpaceTypeSet(0x4C, 5);
    } else {
        BoardSpaceTypeSet(0x4A, 5);
        BoardSpaceTypeSet(0x4C, 0);
    }
    if (GwCommon.boardWork[3] != 0) {
        mb3_ThwompObj[GwCommon.boardWork[2]]->height = 200.0f;
        player2 = GetPlayerStruct(-1);
        if (GwCommon.boardWork[2] != 0) {
            MBVecRotateY(&player2->player_obj->rot, -90.0f);
            SetPlayerOntoChain(-1, 5, 0);
        } else {
            MBVecRotateY(&player2->player_obj->rot, 90.0f);
            SetPlayerOntoChain(-1, 4, 0);
        }
    }
}

// Event 2: the board at the start of a turn.
void mb3_MainOvl(void) {
    PlayMusic(0xA);
    InitCameras(2);
    mb3_BoardInit();
    EventTableHydrate(mb3_MasuEventTbl);
    if (_CheckFlag(FLAG_ITEM_USE_KOOPA) == 0) {
        EventTableHydrate(mb3_KoopaTroopaEventTbl);
    }
    if (_CheckFlag(FLAG_ITEM_USE_BOO) == 0) {
        EventTableHydrate(mb3_BooEventTbl);
    }
    MBStart(0);
}

// Event 3: the turn goes on after another overlay.
void mb3_ReturnOvl(void) {
    InitCameras(1);
    mb3_BoardInit();
    MBStart(1);
}

// Make Koopa Troopa's model.
void mb3_KoopaTroopaCreate(void) {
    Object *object;

    if (mb3_KoopaTroopaObj == 0) {
        object = MBModelCreate(0x39, NULL);
        MBModelTempAllocFree(object);
        mb3_KoopaTroopaObj = object;
        object->flags |= 2;
        HuVecCopy3F(&object->coords, &BoardSpaceGet(0x37)->coords);
        MBMapFullIconAdd(9, object, 2, 2);
    }
}

// Set up Koopa Troopa.
void mb3_KoopaTroopaInit(void) {
    mb3_KoopaTroopaObj = 0;
    mb3_KoopaTroopaCreate();
}

// Make Toad with the star on one of the two places.
void mb3_ToadCreate(s16 place) {
    Object *object;

    if (mb3_ToadObj == 0) {
        object = MBModelCreate(0x3A, NULL);
        MBModelTempAllocFree(object);
        mb3_ToadObj = object;
        object->flags |= 2;
        MBModelCameraFace(object);
        HuVecCopy3F(&object->coords, &BoardSpaceGet(mb3_StarMasuTbl[place])->coords);
        MBMapFullIconAdd(6, object, mb3_StarIconOfsTbl[place][0], mb3_StarIconOfsTbl[place][1]);
    }
}

// Set up Toad.
void mb3_ToadInit(void) {
    mb3_ToadObj = 0;
    mb3_ToadCreate(GwCommon.boardWork[5] & 1);
}

// Make Bowser on one of the two places.
void mb3_BowserCreate(s16 place) {
    Object *object;

    if (mb3_BowserObj == 0) {
        object = MBModelCreate(0x3B, NULL);
        MBModelTempAllocFree(object);
        mb3_BowserObj = object;
        object->flags |= 2;
        HuVecCopy3F(&object->coords, &BoardSpaceGet(mb3_StarMasuTbl[place])->coords);
        MBMapFullIconAdd(7, object, mb3_StarIconOfsTbl[place][0], mb3_StarIconOfsTbl[place][1]);
    }
}

// Set up Bowser, on the place where Toad is not.
void mb3_BowserInit(void) {
    mb3_BowserObj = 0;
    mb3_BowserCreate((GwCommon.boardWork[5] & 1) ^ 1);
}

// Make a Thwomp.
void mb3_ThwompCreate(s16 no) {
    Object *object;

    if (mb3_ThwompObj[no] == 0) {
        if (mb3_ThwompBaseObj == 0) {
            object = MBModelCreate(0xD, NULL);
            MBModelTempAllocFree(object);
            mb3_ThwompBaseObj = object;
        } else {
            object = MBModelParamCreate(mb3_ThwompBaseObj);
        }
        object->flags |= 2;
        mb3_ThwompObj[no] = object;
        HuVecCopy3F(&object->coords, &BoardSpaceGet(mb3_ThwompMasuTbl[no])->coords);
    }
}

// Set up both Thwomps.
void mb3_ThwompInit(void) {
    s32 i;

    mb3_ThwompBaseObj = 0;
    for (i = 0; i < 2; i++) {
        mb3_ThwompCreate(i);
    }
}

// Let a raised Thwomp fall down.
void mb3_ThwompFall(s16 no) {
    Object *obj;

    obj = mb3_ThwompObj[no];
    obj->velY = 0;
    obj->gravity = -10.0f;
}

// Make the Boo.
void mb3_BooCreate(void) {
    Object *object;

    if (mb3_BooObj == 0) {
        object = MBModelCreate(0x6A, NULL);
        MBModelTempAllocFree(object);
        mb3_BooObj = object;
        object->flags |= 2;
        HuVecCopyXYZ(&object->xScale, 0.8f, 0.8f, 0.8f);
        object->height = 100.0f;
        HuVecCopy3F(&object->coords, &BoardSpaceGet(0x3E)->coords);
        MBMapFullIconAdd(8, object, 1, 2);
    }
}

// Set up the Boo.
void mb3_BooInit(void) {
    mb3_BooObj = 0;
    mb3_BooCreate();
}

// Make the figure at space 0x3D that looks at the one at 0x3C. Not known which figure it is.
void mb3_Deco1Create(void) {
    Object *object;

    if (mb3_Deco1Obj == 0) {
        object = MBModelCreate(0x72, NULL);
        MBModelTempAllocFree(object);
        mb3_Deco1Obj = object;
        object->flags |= 2;
        HuVecCopy3F((&object->coords), &BoardSpaceGet(0x3D)->coords);
        HuVecCopy3F((&object->rot), &BoardSpaceGet(0x3C)->coords);
        HuVecSubtract((&object->rot), (&object->rot), (&object->coords));
        MBVecNormalize((&object->rot));
    }
}

// Set up the first figure.
void mb3_Deco1Init(void) {
    mb3_Deco1Obj = 0;
    mb3_Deco1Create();
}

// Make the figure at space 0x3C that looks at the one at 0x3D. Not known which figure it is.
void mb3_Deco2Create(void) {
    Object *object;

    if (mb3_Deco2Obj == 0) {
        object = MBModelCreate(0x73, NULL);
        MBModelTempAllocFree(object);
        mb3_Deco2Obj = object;
        object->flags |= 2;
        HuVecCopy3F((&object->coords), &BoardSpaceGet(0x3C)->coords);
        HuVecCopy3F((&object->rot), &BoardSpaceGet(0x3D)->coords);
        HuVecSubtract((&object->rot), (&object->rot), (&object->coords));
        MBVecNormalize((&object->rot));
    }
}

// Set up the second figure.
void mb3_Deco2Init(void) {
    mb3_Deco2Obj = 0;
    mb3_Deco2Create();
}

// Make one of the seven objects that turn all the time.
void mb3_RotObjCreate(s16 no) {
    Object *object;

    if (mb3_RotObjObj[no] == 0) {
        if (mb3_RotObjBaseObj == 0) {
            object = MBModelCreate(0x75, NULL);
            MBModelTempAllocFree(object);
            mb3_RotObjBaseObj = object;
        } else {
            object = MBModelParamCreate(mb3_RotObjBaseObj);
        }
        object->flags |= 2;
        mb3_RotObjObj[no] = object;
        HuVecCopy3F(&object->coords, &BoardSpaceGet(mb3_RotObjMasuTbl[no])->coords);
        MBVecRotateY(&object->rot, mb3_RotObjRotTbl[no]);
        Hu3DMotionAttrChange(*object->omObj1->model, 1, 1);
    }
}

// Turns the seven objects.
void mb3_RotObjProc(void) {
    s32 i;

    while (1) {
        HuPrcVSleep();

        for (i = 0; i < 7; i++) {
            MBVecRotateY((u8 *) mb3_RotObjObj[i] + 0x18, 12.0f);
        }
    }
}

// Set up the seven objects that turn all the time.
void mb3_RotObjInit(void) {
    s32 i;

    mb3_RotObjBaseObj = 0;
    for (i = 0; i < 7; i++) {
        mb3_RotObjCreate(i);
    }
    omPrcSetStatBit(omAddPrcObj(mb3_RotObjProc, 0x1005, 0, 0), 0x80);
}

// Can the player pay the price of a Thwomp plus this many coins?
s32 mb3_ThwompCoinCheck(s16 no, s16 add) {
    return PlayerHasCoins(-1, GwCommon.boardWork[no] + add) != 0;
}

// Unused in the game: the result is lost.
void mb3_Thwomp1CoinCheck40(void) {
    mb3_ThwompCoinCheck(0, 0x28);
}

// Unused in the game: the result is lost.
void mb3_Thwomp1CoinCheck20(void) {
    mb3_ThwompCoinCheck(0, 0x14);
}

// Unused in the game: the result is lost.
void mb3_Thwomp1CoinCheck10(void) {
    mb3_ThwompCoinCheck(0, 0xA);
}

// Unused in the game: the result is lost.
void mb3_Thwomp2CoinCheck10(void) {
    mb3_ThwompCoinCheck(1, 0xA);
}

// Show the help lines for the choice of a way.
void mb3_HelpWinOpen(void) {
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    mb3_HelpWin1 = MBHelpWinCreate(0, 0x92, 1);
    mb3_HelpWin2 = MBHelpWinCreate(1, 0xA0, 1);
    mb3_HelpWin3 = MBHelpWinCreate(3, 0xAE, 1);
    mb3_HelpWin4 = MBHelpWinCreate(11, 0xBC, 1);
    HuPrcSleep(3);
    mbPlayerBtnF = 1;
}

// Remove the help lines.
void mb3_HelpWinClose(void) {
    mbPlayerBtnF = 0;
    MBHelpWinKill(mb3_HelpWin1);
    MBHelpWinKill(mb3_HelpWin2);
    MBHelpWinKill(mb3_HelpWin3);
    MBHelpWinKill(mb3_HelpWin4);
}

// A player reaches a Thwomp: who can pay one coin more than the last player may choose the bridge. The price is paid in its own overlay.
void mb3_ThwompExec(MB3Thwomp *thwomp) {
    char text[8];
    MBArrowSel *arrow;
    s16 win;
    s32 count;
    s32 sel;
    s32 i;

    SetPlayerAnimation(-1, -1, 2);
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    if (PlayerHasCoins(-1, GwCommon.boardWork[thwomp->no] + 1) != 0) {
        mb3_HelpWinOpen();
        arrow = sMBArrowSelSpacesCreate(-1, thwomp->arrowTbl);
        MBArrowSelStart(arrow, -1, 0);
        if (PlayerIsCPU(-1) != 0) {
            count = RunDecisionTree(thwomp->comTree);
            for (i = 0; i < count; i++) {
                MBArrowSelMesgSend((s32) arrow, -2);
            }
            MBArrowSelMesgSend((s32) arrow, -4);
        }
        sel = DirectionPrompt((s32) arrow);
        MBArrowSelKill(arrow);
        mb3_HelpWinClose();
        if (sel != 0) {
            GwCommon.boardWork[2] = thwomp->no;
            MBExitOvlSet(0x4D, 0, 1);
            SetEventReturnFlag(1);
        } else {
            SetNextChainAndSpace(-1, thwomp->link, 0);
        }
    } else {
        win = CreateTextWindow(0x4E, 0x3C, 0xE, 2);
        LoadStringIntoWindow(win, (void *) 0x1B5, -1, -1);
        sprintf(text, "%d", GwCommon.boardWork[thwomp->no] + 1);
        HuWinInsertMesSet(win, text, 0);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, GetCurrentPlayerIndex());
        HideTextWindow(win);
        SetNextChainAndSpace(-1, thwomp->link, 0);
    }
}

// Waits until the Thwomp hits the ground, then the controller rumbles.
void mb3_ThwompVibrateProc(void) {
    s32 obj;
    MB3VibrateWork *work;

    work = HuPrcCurrentGet()->user_data;
    obj = mb3_ThwompObj[work->no];
    while (((Object *) obj)->height > 1.0f) {
        HuPrcVSleep();
    }
    MBPlayerVibrate(work->playerNo, 2);
    EndProcess(NULL);
}

// Start to wait for the falling Thwomp.
void mb3_ThwompVibrate(s16 playerNo, s16 no) {
    Process *process;
    s16 player;
    MB3VibrateWork *work;

    player = playerNo;
    if (playerNo == -1) {
        player = GetCurrentPlayerIndex();
    }
    process = omAddPrcObj(mb3_ThwompVibrateProc, 0x4800, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, 4);
    process->user_data = work;
    work->playerNo = player;
    work->no = no;
}

// A player reaches the first Thwomp.
void mb3_Thwomp1Proc(void) {
    mb3_ThwompExec(&mb3_Thwomp1Data);
    EndProcess(NULL);
}

// After the first Thwomp's overlay: over the bridge if the player paid.
void mb3_Thwomp1Link(void) {

    if (GwCommon.boardWork[3] != 0) {
        mb3_ThwompVibrate(-1, 0);
        SetNextChainAndSpace(-1, 0, 0);
    } else {
        SetNextChainAndSpace(-1, 1, 0);
    }
}

// A player reaches the second Thwomp.
void mb3_Thwomp2Proc(void) {
    mb3_ThwompExec(&mb3_Thwomp2Data);
    EndProcess(NULL);
}

// After the second Thwomp's overlay: over the bridge if the player paid.
void mb3_Thwomp2Link(void) {

    if (GwCommon.boardWork[3] != 0) {
        mb3_ThwompVibrate(-1, 1);
        SetNextChainAndSpace(-1, 2, 0);
    } else {
        SetNextChainAndSpace(-1, 3, 0);
    }
}

// Behind the Thwomp: it falls down again.
void mb3_ThwompPassed(void) {
    if (GwCommon.boardWork[3] != 0) {
        GwCommon.boardWork[3] = 0;
        mb3_ThwompFall(GwCommon.boardWork[2]);
    }
}

// The way goes on at chain 2.
void mb3_Link2(void) {
    SetNextChainAndSpace(-1, 2, 0);
}

// The way goes on at chain 0.
void mb3_Link0(void) {
    SetNextChainAndSpace(-1, 0, 0);
}

// The way goes on at chain 6, second space.
void mb3_Link6Masu1(void) {
    SetNextChainAndSpace(-1, 0x6, 1);
}

// Koopa Troopa gives 10 coins, in the last five turns 20.
void mb3_KoopaTroopaCoin(void) {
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

// Counts who passes the start. The first and every tenth player get the big bonus in its own overlay.
void mb3_KoopaTroopaPass(void) {
    GwCommon.boardWork[0x1F] = GwCommon.boardWork[0x1F] + 1;
    if ((_CheckFlag(FLAG_LAST_TURNS) == 0) && ((((GwCommon.boardWork[0x1F] % 10) << 0x10) == 0) || (_CheckFlag(FLAG_KOOPA_BONUS_GIVEN) == 0))) {
        if (_CheckFlag(FLAG_KOOPA_BONUS_GIVEN) != 0) {
            MBPlayerVibrate(-1, 1);
        }
        SetBoardFeatureFlag(FLAG_KOOPA_BONUS_GIVEN);
        MBExitOvlSet(0x5F, 0, 1);
        return;
    }
    mb3_KoopaTroopaCoin();
}

// A player passes Koopa Troopa at the start.
void mb3_KoopaTroopaProc(void) {
    MBPlayerTurnMasu(-1, 8, 0x37);
    mb3_KoopaTroopaPass();
    EndProcess(NULL);
}

// A player reaches the first place: here is Bowser or the star.
void mb3_Star1Pass(void) {
    MBPlayerTurnMasu(-1, 8, 0x3A);
    if (GwCommon.boardWork[5] != 0) {
        MBExitOvlDataSet(0x4F, 0, 3, 1);
        return;
    }
    GwSystem.starFlagNo = 0x46;
    MBExitOvlSet(0x44, 0, 2);
}

// A player reaches the second place: here is the star or Bowser.
void mb3_Star2Pass(void) {
    MBPlayerTurnMasu(-1, 8, 0x3B);
    if (GwCommon.boardWork[5] != 0) {
        GwSystem.starFlagNo = 0x46;
        MBExitOvlSet(0x44, 0, 2);
        return;
    }
    MBExitOvlDataSet(0x4F, 0, 3, 1);
}

// A player reaches the Boo.
void mb3_BooPass(void) {
    MBPlayerTurnMasu(-1, 8, 0x3E);
    MBExitOvlSet(0x65, 0, 1);
}

// Happening space: Toad and Bowser change places, in their own overlay.
void mb3_StarSwapStop(void) {
    MBExitOvlSet(0x4E, 0, 4);
}

// Chance Time for everyone against the player.
void mb3_ChancePass(void) {
    GW_PLAYER *player;
    s32 i;

    for (i = 0; i < 4; i++) {
        player = GetPlayerStruct(i);
        player->group = i != GetCurrentPlayerIndex();
    }
    MBExitOvlDataSet(1, 0, 5, 1);
}

// Event 4: show the next star.
void mb3_NextStarOvl(void) {
    InitCameras(2);
    CameraScissorSet(1, &mb3_NextStarScissor);
    mb3_BoardInit();
    MBStart(2);
    omAddPrcObj(mb3_NextStarProc, 0x1005, 0, 0);
}
