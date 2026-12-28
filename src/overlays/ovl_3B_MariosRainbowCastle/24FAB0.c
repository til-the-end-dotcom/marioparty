// Mario's Rainbow Castle (sixth board): the tower where Toad and Bowser take turns.

#include "common.h"
#include "spaces.h"
#include "engine/process.h"
#include "24FAB0.h"

void mb6_BooInit(void);
void mb6_TowerHostInit(void);
void mb6_StandInit(void);
void mb6_KoopaTroopaInit(void);
void mb6_StandPlayerSet(void);
void mb6_BoardInit(void);
void mb6_StandCreate(void);
extern Object *mb6_KoopaTroopaObj;
void mb6_KoopaTroopaCreate(void);
extern Object *mb6_TowerHostObj;
void mb6_TowerHostCreate(void);
extern Object *mb6_BooBaseObj;
extern Object *mb6_BooObj[];
extern s16 mbPlayerBtnF;
extern s32 mb6_HelpWin1;
extern s32 mb6_HelpWin2;
extern s32 mb6_HelpWin3;
extern s32 mb6_HelpWin4;

// The place in the air. y is the height above the ground.
typedef struct MB6FlyPos {
/* 0x00 */ f32 x;
/* 0x04 */ f32 y;
/* 0x08 */ f32 z;
} MB6FlyPos;

void sMBWinInputExec(s32 winId, s32 playerNo);
void mb6_KoopaTroopaCoin(void);
void mb6_KoopaTroopaPass(void);
void mb6_NextStarProc(void);

void MBCameraFocusModeSet(s16);
void MBCameraFocusPosSet(Vec3f *);
f32 MBCameraSpeedGet(void);
f32 MBCameraScrollDivGet(void);
void MBBackDecodeStop(void);
void MBBackDecodeStart(void);

void mb6_Fork1Proc(void);
void mb6_Link3(void);
void mb6_Fork2Proc(void);
void mb6_Link6(void);
void mb6_TowerTurnStop(void);
void mb6_TowerPass(void);
void mb6_TowerReturn(void);
void mb6_Link0Masu1(void);
void mb6_KoopaTroopaProc(void);
void mb6_BooPass(void);
void mb6_ChancePass(void);

Vec4f mb6_NextStarScissor = { 0.0f, 0.0f, 320.0f, 240.0f };
s16 mb6_GuideMotTbl[] = { 0, 1, 7, 3 };
s16 mb6_BooMasuTbl[] = { 1 };

DecisionTreeNonLeafNode mb6_Fork1ComTree_1[] = {
    { 7, { 11 }, { 0x3C3C } },
    { 0, { 0 }, { 0x4646 } }
};

DecisionTreeNonLeafNode mb6_Fork1ComTree_2[] = {
    { 4, { 0 }, { (u32) mb6_Fork1ComTree_1 } },
    { 7, { 11 }, { 0x2828 } },
    { 0, { 0 }, { 0x3232 } }
};

DecisionTreeNonLeafNode mb6_Fork1ComTree_3[] = {
    { 5, { 1 }, { 0x1E14 } },
    { 5, { 6 }, { 0x3228 } },
    { 0, { 0 }, { 0x463C } }
};

DecisionTreeNonLeafNode mb6_Fork1ComTree_4[] = {
    { 7, { 11 }, { (u32) mb6_Fork1ComTree_3 } },
    { 5, { 1 }, { 0x2828 } },
    { 5, { 6 }, { 0x3C3C } },
    { 0, { 0 }, { 0x5046 } }
};

DecisionTreeNonLeafNode mb6_Fork1ComTree_5[] = {
    { 5, { 1 }, { 0x1E28 } },
    { 5, { 6 }, { 0x3232 } },
    { 0, { 0 }, { 0x463C } }
};

DecisionTreeNonLeafNode mb6_Fork1ComTree[] = {
    { 3, { 1 }, { (u32) mb6_Fork1ComTree_2 } },
    { 3, { 8 }, { (u32) mb6_Fork1ComTree_4 } },
    { 7, { 11 }, { (u32) mb6_Fork1ComTree_5 } },
    { 5, { 1 }, { 0x1E28 } },
    { 5, { 6 }, { 0x3C3C } },
    { 0, { 0 }, { 0x5046 } }
};

DecisionTreeNonLeafNode mb6_Fork2ComTree_1[] = {
    { 5, { 1 }, { 0x1E28 } },
    { 5, { 6 }, { 0x3232 } },
    { 0, { 0 }, { 0x463C } }
};

DecisionTreeNonLeafNode mb6_Fork2ComTree_2[] = {
    { 5, { 1 }, { 0x3232 } },
    { 5, { 6 }, { 0x1E28 } },
    { 0, { 0 }, { 0x141E } }
};

DecisionTreeNonLeafNode mb6_Fork2ComTree_3[] = {
    { 4, { 0x10000 }, { (u32) mb6_Fork2ComTree_2 } },
    { 5, { 1 }, { 0x2832 } },
    { 5, { 6 }, { 0x463C } },
    { 0, { 0 }, { 0x5A46 } }
};

DecisionTreeNonLeafNode mb6_Fork2ComTree_4[] = {
    { 4, { 0 }, { 0x504B } },
    { 0, { 0 }, { 0x1423 } }
};

DecisionTreeNonLeafNode mb6_Fork2ComTree_5[] = {
    { 7, { 11 }, { 0x504B } },
    { 0, { 0 }, { 0x3C3C } }
};

DecisionTreeNonLeafNode mb6_Fork2ComTree_6[] = {
    { 4, { 0x10000 }, { (u32) mb6_Fork2ComTree_5 } },
    { 7, { 11 }, { 0x1423 } },
    { 0, { 0 }, { 0xA1E } }
};

DecisionTreeNonLeafNode mb6_Fork2ComTree_7[] = {
    { 5, { 1 }, { 0x1E28 } },
    { 5, { 6 }, { 0x141E } },
    { 0, { 0 }, { 0xA } }
};

DecisionTreeNonLeafNode mb6_Fork2ComTree_8[] = {
    { 4, { 0x10000 }, { (u32) mb6_Fork2ComTree_7 } },
    { 7, { 11 }, { 0x2828 } },
    { 5, { 1 }, { 0x3C3C } },
    { 5, { 6 }, { 0x2828 } },
    { 0, { 0 }, { 0x1E1E } }
};

DecisionTreeNonLeafNode mb6_Fork2ComTree_9[] = {
    { 4, { 0x10000 }, { 0x5F50 } },
    { 7, { 11 }, { 0x514 } },
    { 5, { 1 }, { 0xA1E } },
    { 5, { 6 }, { 0x514 } },
    { 0, { 0 }, { 0x14 } }
};

DecisionTreeNonLeafNode mb6_Fork2ComTree[] = {
    { 3, { 1 }, { (u32) mb6_Fork2ComTree_1 } },
    { 3, { 4 }, { (u32) mb6_Fork2ComTree_3 } },
    { 3, { 0x10 }, { (u32) mb6_Fork2ComTree_4 } },
    { 3, { 0x40 }, { (u32) mb6_Fork2ComTree_6 } },
    { 3, { 0x80 }, { (u32) mb6_Fork2ComTree_8 } },
    { 3, { 0x200 }, { (u32) mb6_Fork2ComTree_9 } },
    { 4, { 0 }, { 0x514 } },
    { 0, { 0 }, { 0x5F50 } }
};

s16 mb6_Fork1ArrowTbl[] = { 11, 24, -1 };

EventListEntry mb6_Fork1EventList[] = {
    { 1, 2, mb6_Fork1Proc },
    { 0, 0, NULL }
};

EventListEntry mb6_Link3EventList[] = {
    { 1, 1, mb6_Link3 },
    { 0, 0, NULL }
};

s16 mb6_Fork2ArrowTbl[] = { 39, 45, -1 };

EventListEntry mb6_Fork2EventList[] = {
    { 1, 2, mb6_Fork2Proc },
    { 0, 0, NULL }
};

EventListEntry mb6_Link6EventList[] = {
    { 1, 1, mb6_Link6 },
    { 0, 0, NULL }
};

EventListEntry mb6_TowerTurnStopEventList[] = {
    { 3, 1, mb6_TowerTurnStop },
    { 0, 0, NULL }
};

s32 mb6_TowerMot1[] = { 2, 0x1001E, 0x1001D };
s32 mb6_TowerMot2[] = { 2, 0x2001E, 0x2001D };
s32 mb6_TowerMot3[] = { 2, 0x3001E, 0x3001D };
s32 mb6_TowerMot4[] = { 2, 0x4001E, 0x4001D };
s32 mb6_TowerMot5[] = { 2, 0x5001E, 0x5001D };
s32 mb6_TowerMot6[] = { 2, 0x6001E, 0x6001D };

s32 *mb6_TowerMotTbl[] = {
    mb6_TowerMot1, mb6_TowerMot2, mb6_TowerMot6,
    mb6_TowerMot3, mb6_TowerMot4, mb6_TowerMot5
};

EventListEntry mb6_TowerPassEventList[] = {
    { 1, 2, mb6_TowerPass },
    { 2, 2, mb6_TowerReturn },
    { 0, 0, NULL }
};

EventListEntry mb6_Link0Masu1EventList[] = {
    { 1, 1, mb6_Link0Masu1 },
    { 0, 0, NULL }
};

EventListEntry mb6_Link0Masu1EventList2[] = {
    { 1, 1, mb6_Link0Masu1 },
    { 1, 2, mb6_KoopaTroopaProc },
    { 0, 0, NULL }
};

EventListEntry mb6_BooPassEventList[] = {
    { 1, 1, mb6_BooPass },
    { 0, 0, NULL }
};

EventListEntry mb6_ChancePassEventList[] = {
    { 3, 1, mb6_ChancePass },
    { 0, 0, NULL }
};

EventTableEntry mb6_MasuEventTbl[] = {
    { 14, mb6_ChancePassEventList },
    { 52, mb6_ChancePassEventList },
    { 61, mb6_Fork1EventList },
    { 62, mb6_Fork2EventList },
    { 63, mb6_Link0Masu1EventList },
    { 23, mb6_Link3EventList },
    { 25, mb6_Link3EventList },
    { 44, mb6_Link6EventList },
    { 48, mb6_Link6EventList },
    { 60, mb6_TowerPassEventList },
    { 54, mb6_TowerTurnStopEventList },
    { 24, mb6_TowerTurnStopEventList },
    { 35, mb6_TowerTurnStopEventList },
    { 43, mb6_TowerTurnStopEventList },
    { 50, mb6_TowerTurnStopEventList },
    { -1, NULL }
};

EventTableEntry mb6_KoopaTroopaEventTbl[] = { { 63, mb6_Link0Masu1EventList2 }, { -1, NULL } };
EventTableEntry mb6_BooEventTbl[] = { { 59, mb6_BooPassEventList }, { -1, NULL } };

// A star appears at the new place, spins, shrinks and sinks.
void mb6_StarMarkProc(void) {
    Object* obj;
    f32 scale;
    f32 rotY;
    s32 i;
    void* space;
    void* trail;

    space = HuPrcCurrentGet()->user_data;
    PlaySound(0x6D);
    obj = MBModelCreate(0x40U, NULL);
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
void mb6_GuideJump(MBGuide* guide) {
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
void mb6_NextStarProc(void) {
    MBGuide *guide;
    void *space;

    PlayMusic(0x2B);
    guide = MBGuideCreate(mb6_GuideMotTbl);
    SetFadeInTypeAndTime(2, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    MBBackThreadPriSet();
    MBCameraScrollDivSet(3.0f);
    mb6_GuideJump(guide);
    LoadStringIntoWindow(guide->winId, (void *)0x4E6, -1, -1);
    HuWinStyledOpen(guide->winId, 1);
    PlaySound(0x465);
    WaitForTextConfirmation(guide->winId);
    HuWinStyledClose(guide->winId, 1);
    HuWinMesClear(guide->winId);
    space = BoardSpaceGet(2);
    MBCameraPos3DSet(space + 4);
    MBCameraSpeedSet(5.0f);
    HuPrcSleep(5);
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    omAddPrcObj(mb6_StarMarkProc, 0x4800, 0, 0)->user_data = space;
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
void mb6_StartOvl(void) {
    GwSystem.curBoardIndex = 5;
    omInitObjMan(0xA, 0);
    omOvlGotoEx(0x35, 0, 0x92);
}

// Event 1: set up a new game on this board.
void mb6_SaveInitOvl(void) {
    omInitObjMan(0xA, 0);
    SetPlayerOntoChain(0, 0, 0);
    SetPlayerOntoChain(1, 0, 0);
    SetPlayerOntoChain(2, 0, 0);
    SetPlayerOntoChain(3, 0, 0);
    GwCommon.boardWork[0] = 0;
    omOvlReturnEx(1);
}

// Load the board, the players and all figures.
void mb6_BoardInit(void) {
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
    MBDInit(0x2F, 0x4A, 0x35, 0);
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
    mb6_TowerHostInit();
    mb6_StandInit();
    if (_CheckFlag(FLAG_ITEM_USE_KOOPA) == 0) {
        mb6_KoopaTroopaInit();
    }
    if (_CheckFlag(FLAG_ITEM_USE_BOO) == 0) {
        mb6_BooInit();
    }
}

// Event 2: the board at the start of a turn.
void mb6_MainOvl(void) {
    PlayMusic(0xD);
    InitCameras(2);
    mb6_BoardInit();
    EventTableHydrate(mb6_MasuEventTbl);
    if (_CheckFlag(FLAG_ITEM_USE_KOOPA) == 0) {
        EventTableHydrate(mb6_KoopaTroopaEventTbl);
    }
    if (_CheckFlag(FLAG_ITEM_USE_BOO) == 0) {
        EventTableHydrate(mb6_BooEventTbl);
    }
    MBStart(0);
    if (_CheckFlag(0x4F) != 0) {
        ClearBoardFeatureFlag(0x4F);
        mb6_StandPlayerSet();
    }
}

// Event 3: the turn goes on after another overlay.
void mb6_ReturnOvl(void) {
    InitCameras(1);
    mb6_BoardInit();
    MBStart(1);
    if (_CheckFlag(0x4F) != 0) {
        mb6_StandPlayerSet();
    }
}

// Put the floating stand under the current player.
void mb6_StandPlayerSet(void) {
    GW_PLAYER *player;
    Object *obj;

    player = GetPlayerStruct(-1);
    obj = mb6_StandObj;
    BoardSpaceGet(GetAbsSpaceIndexFromChainSpaceIndex(player->cur_chain, player->cur_space));
    HuVecCopy3F(&obj->coords, &player->player_obj->coords);
}

// Make the floating stand that carries players to the tower.
void mb6_StandCreate(void) {
    Object *object;

    if (mb6_StandObj == 0) {
        object = MBModelCreate(0x12, NULL);
        MBModelTempAllocFree(object);
        mb6_StandObj = object;
        HuVecCopy3F(&object->coords, &BoardSpaceGet(3)->coords);
    }
}

// Set up the floating stand.
void mb6_StandInit(void) {
    mb6_StandObj = 0;
    mb6_StandCreate();
}

// Make Koopa Troopa's model.
void mb6_KoopaTroopaCreate(void) {
    Object *object;

    if (mb6_KoopaTroopaObj == 0) {
        object = MBModelCreate(0x39, NULL);
        MBModelTempAllocFree(object);
        mb6_KoopaTroopaObj = object;
        object->flags |= 2;
        HuVecCopy3F(&object->coords, &BoardSpaceGet(0)->coords);
        MBMapFullIconAdd(9, object, 0, 0);
    }
}

// Set up Koopa Troopa.
void mb6_KoopaTroopaInit(void) {
    mb6_KoopaTroopaObj = 0;
    mb6_KoopaTroopaCreate();
}

// Make the one who stands in front of the tower: Toad (boardWork[0] is 0) or Bowser.
void mb6_TowerHostCreate(void) {
    Object *object;
    s8 icon;

    if (mb6_TowerHostObj == 0) {
        if (GwCommon.boardWork[0] == 0) {
            object = MBModelCreate(0x3A, NULL);
            MBModelCameraFace(object);
            icon = 6;
        } else {
            object = MBModelCreate(0x3B, NULL);
            icon = 7;
        }
        MBMapFullIconAdd(icon, object, 0, 0);
        object->flags |= 2;
        mb6_TowerHostObj = object;
        MBModelTempAllocFree(object);
        HuVecCopy3F(&object->coords, &BoardSpaceGet(2)->coords);
    }
}

// Set up Toad or Bowser at the tower.
void mb6_TowerHostInit(void) {
    mb6_TowerHostObj = 0;
    mb6_TowerHostCreate();
}

// Make a Boo.
void mb6_BooCreate(s16 no) {
    Object *object;
    s16 no2;
    s16 no3;

    if (mb6_BooObj[no] == 0) {
        if (mb6_BooBaseObj == NULL) {
            object = MBModelCreate(0x6A, NULL);
            MBModelTempAllocFree(object);
            mb6_BooBaseObj = object;
            no3 = no;
        } else {
            no3 = no;
            object = MBModelParamCreate(mb6_BooBaseObj);
        }
        no2 = no3;
        mb6_BooObj[no2] = object;
        object->flags |= 2;
        HuVecCopyXYZ(&object->xScale, 0.6f, 0.6f, 0.6f);
        object->height = 100.0f;
        HuVecCopy3F(&object->coords, &BoardSpaceGet(mb6_BooMasuTbl[no2])->coords);
        MBMapFullIconAdd(8, object, 0, 0);
    }
}

// Set up the Boo.
void mb6_BooInit(void) {
    s32 i;

    mb6_BooBaseObj = NULL;
    for (i = 0; i <= 0; i++) {
        mb6_BooCreate(i);
    }
}

// Show the help lines for the choice of a way.
void mb6_HelpWinOpen(void) {
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    mb6_HelpWin1 = MBHelpWinCreate(0, 0x92, 1);
    mb6_HelpWin2 = MBHelpWinCreate(1, 0xA0, 1);
    mb6_HelpWin3 = MBHelpWinCreate(3, 0xAE, 1);
    mb6_HelpWin4 = MBHelpWinCreate(11, 0xBC, 1);
    HuPrcSleep(3);
    mbPlayerBtnF = 1;
}

// Remove the help lines.
void mb6_HelpWinClose(void) {
    mbPlayerBtnF = 0;
    MBHelpWinKill(mb6_HelpWin1);
    MBHelpWinKill(mb6_HelpWin2);
    MBHelpWinKill(mb6_HelpWin3);
    MBHelpWinKill(mb6_HelpWin4);
}

// First fork: chain 1 or 2.
void mb6_Fork1Proc(void) {
    MBArrowSel *arrow;
    s32 sel;
    s32 count;
    s32 i;

    SetPlayerAnimation(-1, -1, 2);
    HuPrcVSleep();
    mb6_HelpWinOpen();
    arrow = (MBArrowSel *)sMBArrowSelSpacesCreate(GwSystem.curPlayerIndex, mb6_Fork1ArrowTbl);
    MBArrowSelStart(arrow, GwSystem.curPlayerIndex, 0);
    if (PlayerIsCPU(-1) != 0) {
        count = RunDecisionTree(mb6_Fork1ComTree);
        for (i = 0; i < count; i++) {
            MBArrowSelMesgSend((s32)arrow, -2);
        }
        MBArrowSelMesgSend((s32)arrow, -4);
    }
    sel = DirectionPrompt((s32)arrow);
    MBArrowSelKill(arrow);
    mb6_HelpWinClose();
    if (sel == 0) {
        SetNextChainAndSpace(-1, 1, 0);
    } else {
        SetNextChainAndSpace(-1, 2, 0);
    }
    EndProcess(NULL);
}

// The way goes on at chain 3.
void mb6_Link3(void) {
    SetNextChainAndSpace(-1, 3, 0);
}

// Second fork: chain 4 or 5.
void mb6_Fork2Proc(void) {
    MBArrowSel *arrow;
    s32 sel;
    s32 count;
    s32 i;

    SetPlayerAnimation(-1, -1, 2);
    HuPrcVSleep();
    mb6_HelpWinOpen();
    arrow = (MBArrowSel *)sMBArrowSelSpacesCreate(GwSystem.curPlayerIndex, mb6_Fork2ArrowTbl);
    MBArrowSelStart(arrow, GwSystem.curPlayerIndex, 0);
    if (PlayerIsCPU(-1) != 0) {
        count = RunDecisionTree(mb6_Fork2ComTree);
        for (i = 0; i < count; i++) {
            MBArrowSelMesgSend((s32)arrow, -2);
        }
        MBArrowSelMesgSend((s32)arrow, -4);
    }
    sel = DirectionPrompt((s32)arrow);
    MBArrowSelKill(arrow);
    mb6_HelpWinClose();
    if (sel == 0) {
        SetNextChainAndSpace(-1, 4, 0);
    } else {
        SetNextChainAndSpace(-1, 5, 0);
    }
    EndProcess(NULL);
}

// The way goes on at chain 6.
void mb6_Link6(void) {
    SetNextChainAndSpace(-1, 6, 0);
}

// Happening space: the tower turns, so that Toad and Bowser swap places. Runs in its own overlay.
void mb6_TowerTurnStop(void) {
    MBExitOvlSet(0x56, 0, 4);
}

// A player reaches the tower: jumps onto the stand, rides over, and Toad or Bowser sells a star in their overlay.
void mb6_TowerPass(void) {
    Vec3f dir;
    GW_PLAYER *player = GetPlayerStruct(-1);
    Object *obj = player->player_obj;
    Object *stand = mb6_StandObj;
    BoardSpace *space;

    MBCameraSpeedSet(4.0f);
    MBCameraFocusModeSet(2);
    MBCameraFocusPosSet(&BoardSpaceGet(2)->coords);
    HuVecSubtract(&dir, &BoardSpaceGet(3)->coords, &obj->coords);
    MBVecTurnCreate(&obj->rot, &dir, &obj->rot, 8);
    HuPrcSleep(8);
    MBDiceNumberKill(player->player_index);
    space = BoardSpaceGet(3);
    SetPlayerAnimation(-1, -1, 2);
    obj->velY = 40.0f;
    obj->gravity = -10.0f;
    MBPlayerPosMoveCreate(&obj->coords, &space->coords, &obj->coords, 8);
    HuPrcSleep(16);
    space = BoardSpaceGet(4);
    MBPlayerPosMoveCreate(&obj->coords, &space->coords, &obj->coords, 40);
    MBPlayerPosMoveCreate(&stand->coords, &space->coords, &stand->coords, 40);
    HuPrcSleep(55);
    SetPlayerOntoChain(-1, 7, 0);
    GwSystem.starFlagNo = 0x46;
    if (GwCommon.boardWork[0] == 0) {
        MBExitOvlSet(0x57, 0, 2);
    } else {
        MBExitOvlDataSet(0x57, 0, 3, 1);
    }
    SetEventReturnFlag(1);
    SetBoardFeatureFlag(0x4F);
    EndProcess(NULL);
}

// One frame of a flight: speed up towards a place, up to a highest speed.
void mb6_FlyMove(Object *obj, Vec3f *target, Vec3f *vel, f32 accel, f32 maxSpeed) {
    Vec3f dir;
    MB6FlyPos pos;

    pos.x = obj->coords.x;
    pos.y = obj->height;
    pos.z = obj->coords.z;
    HuVecSubtract(&dir, target, (Vec3f *) &pos);
    MBVecNormalize(&dir);
    HuVecMulScalar(&dir, accel, &dir);
    HuVecAdd(vel, &dir, vel);
    if (maxSpeed <= HuVecGetLength3F(vel)) {
        MBVecNormalize(vel);
        HuVecMulScalar(vel, maxSpeed, vel);
    }
    vel->y *= 0.7f;
    HuVecAdd((Vec3f *) &pos, vel, (Vec3f *) &pos);
    obj->coords.x = pos.x;
    obj->height = pos.y;
    obj->coords.z = pos.z;
}

// The stand moves away and is back at its place.
void mb6_StandReturnProc(void) {
    Object *obj;
    s32 i;

    obj = mb6_StandObj;
    HuPrcSleep(8);
    for (i = 0; i < 0x28; i++) {
        obj->coords.x -= 30.0f;
        HuPrcVSleep();
    }
    HuVecCopy3F(&obj->coords, &BoardSpaceGet(3)->coords);
    EndProcess(NULL);
}

// After the overlay: something (model 0x13, not identified) carries the player off and drops them at chain 8.
void mb6_TowerReturn(void) {
    Vec3f target;
    Vec3f speed;
    Vec3f offset;
    GW_PLAYER *player;
    Object *carrier;
    Object *model;
    Vec3f *landPos;
    f32 speedOld;
    f32 scrollDiv;
    s32 fallF;
    s32 i;

    player = GetPlayerStruct(-1);
    HuPrcVSleep();
    omAddPrcObj(mb6_StandReturnProc, 0x4800, 0, 0);
    carrier = MBModelCreate(0x13, NULL);
    HuVecCopy3F(&carrier->coords, &BoardSpaceGet(0x3D)->coords);
    MBCameraFocusModeSet(0);
    player->player_obj->flags &= ~2;
    MBModelDispOff(player->player_obj);
    model = MBModelCreate(player->character, mb6_TowerMotTbl[player->character]);
    HuVecCopy3F(&model->coords, &player->player_obj->coords);
    HuVecCopy3F(&model->rot, &player->player_obj->rot);
    model->height = model->coords.y + 500.0f;
    model->coords.y = -500.0f;
    HuPrcSleep(8);
    MBMotionShiftSet(model, 0, 0, 8, 0);
    model->velY = 0.0f;
    model->gravity = -3.0f;
    HuPrcSleep(24);
    model->velY = 0.0f;
    model->gravity = 0.0f;
    model->height = 0.0f;
    HuVecCopy3F(&target, &BoardSpaceGet(4)->coords);
    target.y += 2000.0f;
    HuVecCopyXYZ(&speed, -20.0f, 40.0f, 0.0f);
    HuVecCopyXYZ(&offset, 0.0f, 60.0f, -60.0f);
    PlaySound(0xE5);
    for (i = 0; i < 35; i++) {
        mb6_FlyMove(model, &target, &speed, 20.0f, 80.0f);
        HuVecAdd(&carrier->coords, &model->coords, &offset);
        carrier->coords.y += model->height;
        HuPrcVSleep();
    }
    InitFadeOut(1, 8);
    HuPrcSleep(8);
    MBBackDecodeStop();
    MBBackDecodeStart();
    speedOld = MBCameraSpeedGet();
    MBCameraSpeedSet(-1.0f);
    scrollDiv = MBCameraScrollDivGet();
    MBCameraScrollDivSet(1.0f);
    MBBackDecodeFast();
    landPos = &BoardSpaceGet(GetAbsSpaceIndexFromChainSpaceIndex(8, 0))->coords;
    MBCameraPos3DSet(landPos);
    HuPrcVSleep();
    MBBackThreadPriSet();
    MBCameraScrollDivSet(scrollDiv);
    MBCameraSpeedSet(speedOld);
    SetFadeInTypeAndTime(1, 8);
    HuVecCopy3F(&model->coords, landPos);
    model->height = 300.0f;
    model->velY = 0.0f;
    model->gravity = -3.0f;
    HuVecCopy3F(&carrier->coords, &model->coords);
    HuVecAdd(&carrier->coords, &model->coords, &offset);
    carrier->coords.y += model->height;
    carrier->coords.x -= 230.0f;
    carrier->coords.z -= 230.0f;
    HuVecCopy3F(&target, landPos);
    target.z += 1000.0f;
    HuVecCopyXYZ(&speed, 40.0f, 7.0f, 40.0f);
    fallF = 1;
    for (i = 0; i < 35; i++) {
        if (fallF != 0 && model->height == 0.0f) {
            MBPlayerVibrate(-1, 0);
            fallF = 0;
        }
        mb6_FlyMove(carrier, &target, &speed, 4.0f, 60.0f);
        HuPrcVSleep();
    }
    MBMotionShiftSet(model, 1, 0, 3, 0);
    HuPrcSleep(10);
    do {
        HuPrcVSleep();
    } while (!(MBMotionCheck(model) & 1));
    SetPlayerOntoChain(-1, 8, 0);
    HuVecCopy3F(&player->player_obj->coords, &model->coords);
    MBModelKill(model);
    MBModelKill(carrier);
    MBModelDispOn(player->player_obj);
    player->player_obj->flags |= 2;
    MBCameraFocusModeSet(1);
    EndProcess(NULL);
}

// The way goes on at chain 0, second space.
void mb6_Link0Masu1(void) {
    SetNextChainAndSpace(-1, 0, 1);
}

// Koopa Troopa gives 10 coins, in the last five turns 20.
void mb6_KoopaTroopaCoin(void) {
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
void mb6_KoopaTroopaPass(void) {
    GwCommon.boardWork[0x1F] = GwCommon.boardWork[0x1F] + 1;
    if ((_CheckFlag(FLAG_LAST_TURNS) == 0) && ((((GwCommon.boardWork[0x1F] % 10) << 0x10) == 0) || (_CheckFlag(FLAG_KOOPA_BONUS_GIVEN) == 0))) {
        if (_CheckFlag(FLAG_KOOPA_BONUS_GIVEN) != 0) {
            MBPlayerVibrate(-1, 1);
        }
        SetBoardFeatureFlag(FLAG_KOOPA_BONUS_GIVEN);
        MBExitOvlSet(0x5F, 0, 1);
        return;
    }
    mb6_KoopaTroopaCoin();
}

// A player passes Koopa Troopa at the start.
void mb6_KoopaTroopaProc(void) {
    MBPlayerTurnMasu(-1, 8, 0);
    mb6_KoopaTroopaPass();
    EndProcess(NULL);
}

// A player reaches the Boo.
void mb6_BooPass(void) {
    MBPlayerTurnMasu(-1, 8, 1);
    MBExitOvlSet(0x65, 0, 1);
}

// Chance Time for everyone against the player.
void mb6_ChancePass(void) {
    GW_PLAYER *player;
    s32 i;

    for (i = 0; i < 4; i++) {
        player = GetPlayerStruct(i);
        player->group = i != GetCurrentPlayerIndex();
    }
    MBExitOvlDataSet(1, 0, 5, 1);
}

// Event 4: show the next star.
void mb6_NextStarOvl(void) {
    InitCameras(2);
    CameraScissorSet(1, &mb6_NextStarScissor);
    mb6_BoardInit();
    MBStart(2);
    omAddPrcObj(mb6_NextStarProc, 0x1005, 0, 0);
}
