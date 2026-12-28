// Wario's Battle Canyon (fourth board): the star, the four cannons and Fly Guy.

#include "common.h"
#include "spaces.h"
#include "248F30.h"

void mb4_StarOrderInit(void);
void mb4_StarMasuInit(void);
void mb4_BowserInit(void);
void mb4_BooInit(void);
void mb4_Bomb1Init(void);
void mb4_Bomb2Init(void);
void mb4_CannonInit(void);
void mb4_FlyGuyInit(void);
void mb4_ToadInit(void);
void mb4_KoopaTroopaInit(void);
void MBStatusHideAll(void);
void MBCameraFocusModeSet(s16 arg0);
void MBCameraFocusPosSet(Vec3f* pos);
void mb4_BombMove(s32 cannonNo);
void mb4_CannonPosGet(s16 no, Vec3f *pos);
void mb4_CannonPlayerCreate(s16 playerNo, s16 cannonNo);
void mb4_BoardInit(void);
extern Object *mb4_BowserObj;
void mb4_BowserCreate(void *motTbl);
void mb4_BowserMotProc(void);
extern Object *mb4_KoopaTroopaObj;
void mb4_KoopaTroopaCreate(void);
extern Object *mb4_ToadBaseObj;
extern Object *mb4_ToadObj[];
void mb4_ToadCreate(s16 no);
extern Object *mb4_BooBaseObj;
extern Object *mb4_BooObj[];
void mb4_Bomb1Create(s16 no);
void mb4_Bomb2Create(s16 no);
extern Object *mb4_Bomb1Obj[];
extern s32 mb4_Bomb1Obj2; // Bomb1Obj[1]
extern Object *mb4_Bomb2Obj[];
extern s32 mb4_Bomb2Obj2; // Bomb2Obj[1]
s32 mb4_BombGet(s32 cannonNo);
void mb4_BombReturnProc(void);
void MBModelDirMasuSet(Object* arg0, s16 arg1);
extern Object *mb4_CannonBaseObj;
void mb4_CannonCreate(s16 no);
extern Object *mb4_FlyGuyBaseObj;
extern Object *mb4_FlyGuyObj[];
void mb4_FlyGuyCreate(s16 no);
s16 mb4_TargetSelExec(s32 area);
extern s16 mb4_TargetSelMasuNo;
void mb4_TargetSelProc(void);
extern void *mb4_CannonPlayerObj;
extern Vec3f mb4_SmokePos;
extern Vec3f mb4_SmokeRot;
void sMBWinInputExec(s32 winId, s32 playerNo);
void MBStatusShowAll(void);
void mb4_CannonSmokeProc(void);
void mb4_CannonLand(s32 area);
void mb4_CannonShot(s16 enterF);
extern Vec3f mb4_FlyStepVec;

// The place in the air. y is the height above the ground.
typedef struct MB4FlyPos {
/* 0x00 */ f32 x;
/* 0x04 */ f32 y;
/* 0x08 */ f32 z;
} MB4FlyPos;

void mb4_KoopaTroopaCoin(void);
void mb4_KoopaTroopaPass(void);
void mb4_NextStarProc(void);

void mb4_FlyGuyProc(void);
f32 MBCameraSpeedGet(void);
void MBVecRotateX(Vec3f *, f32);
s16 BoardGetRandomSpaceTypeInChain(s16, s16);
s16 GetChainSpaceIndexFromAbsSpaceIndex(s16 absIndex, s32 chainIndex);

void mb4_Cannon1Proc(void);
void mb4_Cannon1Return(void);
void mb4_Cannon2Proc(void);
void mb4_Cannon3Proc(void);
void mb4_Cannon4Proc(void);
void mb4_BowserPass(void);
void mb4_BowserReturn(void);
void mb4_FlyGuyPass(void);
void mb4_FlyGuyReturn(void);
void mb4_CannonTurnStop(void);
void mb4_CannonTurnMes(void);
void mb4_BooPass(void);
void mb4_Link2Masu1(void);
void mb4_KoopaTroopaProc(void);
void mb4_StarMasuPass(void);
void mb4_StarMasuStop(void);

Vec4f mb4_NextStarScissor = { 0.0f, 0.0f, 320.0f, 240.0f };
s16 mb4_StarOrderTbl[] = { 1, 2, 3, 5, 0, 4, 6 };
s16 mb4_StarOrderMinTbl[] = { 0, 0, 0, 0, 1, 2, 4 };
s16 mb4_StarFlagTbl[] = { 70, 71, 72, 73, 74, 75, 76 };
s16 mb4_StarMasuTbl[] = { 99, 92, 91, 105, 104, 102, 93 };
s16 mb4_ToadMasuTbl[] = { 72, 65, 64, 84, 83, 81, 66 };
s16 mb4_GuideMotTbl[] = { 0, 1, 7, 3 };
s32 mb4_BowserMotTbl[] = { 1, 0xA006A };
s16 mb4_ToadPosMasuTbl[] = { 72, 65, 64, 84, 83, 81, 66 };
s16 mb4_ToadFlagTbl[] = { 70, 71, 72, 73, 74, 75, 76 };
s16 mb4_BooMasuTbl[] = { 85 };
s16 mb4_Bomb1MasuTbl[] = { 63, 82 };
s16 mb4_Bomb2MasuTbl[] = { 80, 86 };
s16 mb4_BombAsideMasuTbl[] = { 78, 79, 77, 76 };
s16 mb4_BombMasuTbl[] = { 80, 63, 86, 82 };
s16 mb4_CannonMasuTbl[] = { 71, 73, 69, 70 };
s16 mb4_CannonDirMasuTbl[] = { 98, 95, 96, 97 };
s16 mb4_CannonDirMasuTbl2[] = { 96, 97, 98, 95 };
s16 mb4_FlyGuyMasuTbl[] = { 62 };
s16 mb4_TargetLinkTbl[] = { 2, 3, 8, 1, 0 };
s16 mb4_TargetLinkAvoidTbl[] = { 4, 5, 6, 7 };
s16 mb4_TargetViewMasuTbl[] = { 97, 98, 95, 96, 100 };
s16 mb4_CannonPlayerFileTbl[] = { 69, 70, 71, 72, 73, 74 };
s16 mb4_CannonAreaTbl[] = { 1, 2, 3 };
s16 mb4_CannonAreaTbl2[] = { 3, 0, 1, 2 };

EventListEntry mb4_Cannon1EventList[] = {
    { 1, 2, mb4_Cannon1Proc },
    { 2, 2, mb4_Cannon1Return },
    { 0, 0, NULL }
};

EventListEntry mb4_Cannon2EventList[] = {
    { 1, 2, mb4_Cannon2Proc },
    { 0, 0, NULL }
};

EventListEntry mb4_Cannon3EventList[] = {
    { 1, 2, mb4_Cannon3Proc },
    { 0, 0, NULL }
};

EventListEntry mb4_Cannon4EventList[] = {
    { 1, 2, mb4_Cannon4Proc },
    { 0, 0, NULL }
};

EventListEntry mb4_BowserPassEventList[] = {
    { 1, 1, mb4_BowserPass },
    { 2, 2, mb4_BowserReturn },
    { 0, 0, NULL }
};

EventListEntry mb4_FlyGuyPassEventList[] = {
    { 1, 1, mb4_FlyGuyPass },
    { 2, 1, mb4_FlyGuyReturn },
    { 0, 0, NULL }
};

EventListEntry mb4_CannonTurnStopEventList[] = {
    { 3, 1, mb4_CannonTurnStop },
    { 4, 2, mb4_CannonTurnMes },
    { 0, 0, NULL }
};

EventListEntry mb4_BooPassEventList[] = {
    { 1, 1, mb4_BooPass },
    { 0, 0, NULL }
};

EventListEntry mb4_Link2Masu1EventList[] = {
    { 1, 1, mb4_Link2Masu1 },
    { 0, 0, NULL }
};

EventListEntry mb4_Link2Masu1EventList2[] = {
    { 1, 1, mb4_Link2Masu1 },
    { 1, 2, mb4_KoopaTroopaProc },
    { 0, 0, NULL }
};

EventListEntry mb4_StarMasuPassEventList[] = {
    { 1, 1, mb4_StarMasuPass },
    { 3, 1, mb4_StarMasuStop },
    { 0, 0, NULL }
};

EventTableEntry mb4_MasuEventTbl[] = {
    { 88, mb4_Link2Masu1EventList },
    { 99, mb4_StarMasuPassEventList },
    { 92, mb4_StarMasuPassEventList },
    { 91, mb4_StarMasuPassEventList },
    { 105, mb4_StarMasuPassEventList },
    { 104, mb4_StarMasuPassEventList },
    { 102, mb4_StarMasuPassEventList },
    { 93, mb4_StarMasuPassEventList },
    { 94, mb4_BowserPassEventList },
    { 38, mb4_CannonTurnStopEventList },
    { 10, mb4_CannonTurnStopEventList },
    { 101, mb4_Cannon1EventList },
    { 90, mb4_Cannon2EventList },
    { 107, mb4_Cannon3EventList },
    { 103, mb4_Cannon4EventList },
    { 89, mb4_FlyGuyPassEventList },
    { -1, NULL }
};

EventTableEntry mb4_KoopaTroopaEventTbl[] = { { 88, mb4_Link2Masu1EventList2 }, { -1, NULL } };
EventTableEntry mb4_BooEventTbl[] = { { 106, mb4_BooPassEventList }, { -1, NULL } };

// Space next to the current star, where Toad stands.
s16 mb4_ToadMasuGet(void) {
    return mb4_ToadMasuTbl[GwSystem.starSpaces[GwSystem.chosenStarSpaceIndex]];
}

// Shuffle the order of the star spaces. The table says how early each one may come.
void mb4_StarOrderInit(void) {
    s32 i;
    s32 no1;
    s32 no2;
    s32 temp;
    GW_SYSTEM* system;

    system = &GwSystem;
    for (i = 0; i < 30; i++) {
        no1 = rand8() % 7;
        no2 = rand8() % 7;
        if (no1 == no2) {
            continue;
        }

        if (no1 < mb4_StarOrderMinTbl[no2]) {
            continue;
        }

        if (no2 < mb4_StarOrderMinTbl[no1]) {
            continue;
        }

        temp = mb4_StarOrderTbl[no1];
        mb4_StarOrderTbl[no1] = mb4_StarOrderTbl[no2];
        mb4_StarOrderTbl[no2] = temp;

        temp = mb4_StarOrderMinTbl[no1];
        mb4_StarOrderMinTbl[no1] = mb4_StarOrderMinTbl[no2];
        mb4_StarOrderMinTbl[no2] = temp;
    }

    for (i = 0; i < 7; i++) {
        system->starSpaces[i] = mb4_StarOrderTbl[i];
    }
}

// Go to the next star space. After the last one the order is shuffled again, and the same space never comes twice in a row.
void mb4_StarNext(void) {
    s32 lastStar;
    GW_SYSTEM* system;

    system = &GwSystem;

    if (++system->chosenStarSpaceIndex < 7) {
        return;
    }

    lastStar = system->starSpaces[6];
    system->chosenStarSpaceIndex = 0;

    SetBoardFeatureFlag(FLAG_STAR_ROUND_DONE);
    mb4_StarOrderInit();

    if (lastStar != system->starSpaces[0]) {
        return;
    }

    lastStar = system->starSpaces[0];
    system->starSpaces[0] = system->starSpaces[6];
    system->starSpaces[6] = lastStar;
}

// Mark the star space and the spaces where the star was before.
void mb4_StarMasuInit(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;
    s32 num;

    for (i = 0; i < 7; i++) {
        BoardSpaceTypeSet(mb4_StarMasuTbl[i], 1);
        SetBoardFeatureFlag(mb4_StarFlagTbl[i]);
    }
    if (_CheckFlag(FLAG_STAR_ROUND_DONE) != 0) {
        num = 7;
    } else {
        num = system->chosenStarSpaceIndex;
    }
    for (i = 0; i < num; i++) {
        BoardSpaceTypeSet(mb4_StarMasuTbl[system->starSpaces[i]], 6);
    }
    BoardSpaceTypeSet(mb4_StarMasuTbl[system->starSpaces[system->chosenStarSpaceIndex]], 5);
    ClearBoardFeatureFlag(mb4_StarFlagTbl[system->starSpaces[system->chosenStarSpaceIndex]]);
}

// Returns 1 for the space with the star, 2 for a space where it was before, or else 0.
s16 mb4_StarMasuCheck(s32 masuNo) {
    s32 i;
    s32 j;
    s16* masuTbl;
    GW_SYSTEM* system = &GwSystem;

    i = 0;

    masuTbl = mb4_StarMasuTbl;

    masuNo = (s16)masuNo;

    for (; i < 7; i++) {
        if (masuNo == masuTbl[i]) {
            if (i == system->starSpaces[system->chosenStarSpaceIndex]) {
                system->starFlagNo = mb4_StarFlagTbl[i];
                return 1;
            }

            if (_CheckFlag(FLAG_STAR_ROUND_DONE)) {
                masuNo = 7;
            }
            else {
                masuNo = system->chosenStarSpaceIndex;
            }

            for (j = 0; j < masuNo; j++) {
                if (i == system->starSpaces[j]) {
                  return 2;
                }
            }

            return 0;
        }        
    }
    return 0;
}

// A star appears at the new place, spins, shrinks and sinks.
void mb4_StarMarkProc(void) {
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
void mb4_GuideJump(MBGuide* guide) {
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
void mb4_NextStarProc(void) {
    MBGuide *work;
    BoardSpace *space;
    s32 message;
    GW_SYSTEM *system = &GwSystem;

    PlayMusic(0x2B);
    work = MBGuideCreate(mb4_GuideMotTbl);
    SetFadeInTypeAndTime(2, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    MBBackThreadPriSet();
    MBCameraScrollDivSet(3.0f);
    mb4_GuideJump(work);
    if (system->chosenStarSpaceIndex == 0 && _CheckFlag(FLAG_STAR_ROUND_DONE) == 0) {
        message = 0x4E8;
    } else {
        message = 0x4EA;
    }
    LoadStringIntoWindow(work->winId, (void *) message, -1, -1);
    HuWinStyledOpen(work->winId, 1);
    PlaySound(0x465);
    WaitForTextConfirmation(work->winId);
    HuWinStyledClose(work->winId, 1);
    HuWinMesClear(work->winId);
    space = BoardSpaceGet(mb4_ToadMasuTbl[system->starSpaces[system->chosenStarSpaceIndex]]);
    MBCameraPos3DSet(&space->coords);
    MBCameraSpeedSet(5.0f);
    HuPrcSleep(5);
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    omAddPrcObj(mb4_StarMarkProc, 0x4800, 0, 0)->user_data = space;
    HuPrcSleep(30);
    if (system->chosenStarSpaceIndex == 0 && _CheckFlag(FLAG_STAR_ROUND_DONE) == 0) {
        message = 0x4E9;
    } else {
        message = 0x4EB;
    }
    LoadStringIntoWindow(work->winId, (void *) message, -1, -1);
    HuWinStyledOpen(work->winId, 1);
    WaitForTextConfirmation(work->winId);
    HuWinStyledClose(work->winId, 1);
    HuAudSeqFadeOut(90);
    HuPrcSleep(30);
    InitFadeOut(2, 16);
    HuPrcSleep(17);
    MBGuideKill(work);
    MBDExit();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// Event 0: set the board, then the start of a board game.
void mb4_StartOvl(void) {
    GwSystem.curBoardIndex = 3;
    omInitObjMan(0xA, 0);
    omOvlGotoEx(0x35, 0, 0x92);
}

// Event 1: set up a new game on this board.
void mb4_SaveInitOvl(void) {
    omInitObjMan(0xA, 0);
    SetPlayerOntoChain(0, 2, 0);
    SetPlayerOntoChain(1, 2, 0);
    SetPlayerOntoChain(2, 2, 0);
    SetPlayerOntoChain(3, 2, 0);
    switch (GwSystem.unk_00) {
        case 0:
            SetBoardFeatureFlag(0x46);
            SetBoardFeatureFlag(0x48);
            SetBoardFeatureFlag(0x49);
            SetBoardFeatureFlag(0x4A);
            break;
        case 1:
            SetBoardFeatureFlag(0x48);
            SetBoardFeatureFlag(0x4A);
            break;
    }
    SetBoardFeatureFlag(FLAG_STAR_MOVES);
    mb4_StarOrderInit();
    GwCommon.boardWork[15] = 0;
    GwCommon.boardWork[1] = -1;
    ClearBoardFeatureFlag(0x4F);
    ClearBoardFeatureFlag(0x50);
    ClearBoardFeatureFlag(0x51);
    omOvlReturnEx(1);
}

// Load the board, the players and all figures.
void mb4_BoardInit(void) {
    GW_PLAYER *player;
    Object *obj;
    Object *obj2;
    s32 i;

    omInitObjMan(0x50, 0x32);
    omSysObjInit();
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 300.0f);
    MBDInit(0x1B, 0x48, 0x24, 0);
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
    if (_CheckFlag(FLAG_STAR_BOUGHT) != 0) {
        ClearBoardFeatureFlag(FLAG_STAR_BOUGHT);
        mb4_StarNext();
    }
    mb4_StarMasuInit();
    mb4_ToadInit();
    mb4_Bomb1Init();
    mb4_Bomb2Init();
    mb4_FlyGuyInit();
    mb4_CannonInit();
    mb4_BowserInit();
    if (_CheckFlag(FLAG_ITEM_USE_KOOPA) == 0) {
        mb4_KoopaTroopaInit();
    }
    if (_CheckFlag(FLAG_ITEM_USE_BOO) == 0) {
        mb4_BooInit();
    }
}

// Event 2: the board at the start of a turn, or back from the overlay of a cannon, Bowser or Fly Guy.
void mb4_MainOvl(void) {
    GW_PLAYER *player2;
    GW_PLAYER *player;
    Object *obj;
    Object *obj2;

    PlayMusic(0xB);
    InitCameras(2);
    mb4_BoardInit();
    EventTableHydrate(mb4_MasuEventTbl);
    if (_CheckFlag(FLAG_ITEM_USE_KOOPA) == 0) {
        EventTableHydrate(mb4_KoopaTroopaEventTbl);
    }
    if (_CheckFlag(FLAG_ITEM_USE_BOO) == 0) {
        EventTableHydrate(mb4_BooEventTbl);
    }
    MBStart(0);
    if (_CheckFlag(0x50) != 0) {
        player = GetPlayerStruct(-1);
        ClearBoardFeatureFlag(0x50);
        mb4_CannonPosGet(GwCommon.boardWork[2], &player->player_obj->coords);
        mb4_CannonPlayerCreate(-1, GwCommon.boardWork[2]);
        obj = player->player_obj;
        obj->flags &= 0xFFFD;
        MBModelDispOff(player->player_obj);
        mb4_BombMove(GwCommon.boardWork[2]);
        PlaySound(0xC2);
        MBStatusHideAll();
    }
    if (_CheckFlag(0x51) != 0) {
        player2 = GetPlayerStruct(-1);
        ClearBoardFeatureFlag(0x51);
        obj2 = player2->player_obj;
        obj2->flags &= 0xFFFD;
        MBModelDispOff(player2->player_obj);
        MBStatusHideAll();
    }
    if (GwCommon.boardWork[1] == 4) {
        MBCameraFocusModeSet(2);
        MBCameraFocusPosSet(&BoardSpaceGet(0x64)->coords);
        MBStatusHideAll();
    }
}

// Event 3: the turn goes on after another overlay.
void mb4_ReturnOvl(void) {
    InitCameras(1);
    mb4_BoardInit();
    MBStart(1);
}

// Make Bowser's model with these motions.
void mb4_BowserCreate(void *motTbl) {
    Object *object;

    if (mb4_BowserObj == NULL) {
        object = MBModelCreate(0x3B, motTbl);
        MBModelTempAllocFree(object);
        mb4_BowserObj = object;
        object->flags |= 2;
        HuVecCopy3F(&object->coords, &BoardSpaceGet(0x43)->coords);
        MBMapFullIconAdd(7, object, 2, 0);
    }
}

// Bowser moves for 150 frames, then stands still.
void mb4_BowserMotProc(void) {
    MBMotionSet(mb4_BowserObj, 0, 2);
    HuPrcSleep(0x96);
    MBMotionSet(mb4_BowserObj, -1, 2);
    EndProcess(NULL);
}

// Set up Bowser.
void mb4_BowserInit(void) {
    mb4_BowserObj = 0;
    if (_CheckFlag(0x51) != 0) {
        mb4_BowserCreate(mb4_BowserMotTbl);
        omAddPrcObj(mb4_BowserMotProc, 0x4800, 0, 0);
        return;
    }
    mb4_BowserCreate(NULL);
}

// Make Koopa Troopa's model.
void mb4_KoopaTroopaCreate(void) {
    Object *object;

    if (mb4_KoopaTroopaObj == 0) {
        object = MBModelCreate(0x39, NULL);
        MBModelTempAllocFree(object);
        mb4_KoopaTroopaObj = object;
        object->flags |= 2;
        HuVecCopy3F(&object->coords, &BoardSpaceGet(0x3D)->coords);
        MBMapFullIconAdd(9, object, 0, 0);
    }
}

// Set up Koopa Troopa.
void mb4_KoopaTroopaInit(void) {
    mb4_KoopaTroopaObj = 0;
    mb4_KoopaTroopaCreate();
}

// Make the Toad of a star space.
void mb4_ToadCreate(s16 no) {
    Object *object;

    if (mb4_ToadObj[no] == 0) {
        if (mb4_ToadBaseObj == NULL) {
            object = MBModelCreate(0x3A, NULL);
            MBModelTempAllocFree(object);
            mb4_ToadBaseObj = object;
        } else {
            object = MBModelParamCreate(mb4_ToadBaseObj);
        }
        object->flags |= 2;
        mb4_ToadObj[no] = object;
        MBModelCameraFace(object);
        HuVecCopy3F(&object->coords, &BoardSpaceGet(mb4_ToadPosMasuTbl[no])->coords);
        MBMapFullIconAdd(6, object, 0, 0);
    }
}

// Set up the Toads that are visible.
void mb4_ToadInit(void) {
    s32 i;

    mb4_ToadBaseObj = NULL;
    for (i = 0; i < 7; i++) {
        mb4_ToadObj[i] = NULL;
        if (_CheckFlag(mb4_ToadFlagTbl[i]) == 0) {
            mb4_ToadCreate(i);
        }
    }
}

// Make a Boo.
void mb4_BooCreate(s16 no) {
    Object *object;
    s16 no2;
    s16 no3;

    if (mb4_BooObj[no] == 0) {
        if (mb4_BooBaseObj == NULL) {
            object = MBModelCreate(0x6A, NULL);
            MBModelTempAllocFree(object);
            mb4_BooBaseObj = object;
            no3 = no;
        } else {
            no3 = no;
            object = MBModelParamCreate(mb4_BooBaseObj);
        }
        no2 = no3;
        mb4_BooObj[no2] = object;
        object->flags |= 2;
        HuVecCopyXYZ(&object->xScale, 0.6f, 0.6f, 0.6f);
        object->height = 100.0f;
        HuVecCopy3F(&object->coords, &BoardSpaceGet(mb4_BooMasuTbl[no2])->coords);
        MBMapFullIconAdd(8, object, 3, 0);
    }
}

// Set up the Boo.
void mb4_BooInit(void) {
    s32 i;

    mb4_BooBaseObj = NULL;
    for (i = 0; i <= 0; i++) {
        mb4_BooCreate(i);
    }
}

// Make a figure that stands at the second or fourth cannon (probably a Bob-omb).
void mb4_Bomb1Create(s16 no) {
    Object *obj;

    if (mb4_Bomb1Obj[no] == NULL) {
        if (mb4_Bomb1BaseObj == NULL) {
            obj = MBModelCreate(0xE, NULL);
            MBModelTempAllocFree(obj);
            mb4_Bomb1BaseObj = obj;
        } else {
            obj = MBModelParamCreate(mb4_Bomb1BaseObj);
        }
        obj->flags |= 2;
        mb4_Bomb1Obj[no] = obj;
        HuVecCopy3F(&obj->coords, (&BoardSpaceGet(mb4_Bomb1MasuTbl[no])->coords));
    }
}

// Set up the figures at the second and fourth cannon.
void mb4_Bomb1Init(void) {
    s32 i;

    mb4_Bomb1BaseObj = 0;
    for (i = 0; i < 2; i++) {
        mb4_Bomb1Create(i);
    }
}

// Make a figure that stands at the first or third cannon (probably a Bob-omb).
void mb4_Bomb2Create(s16 no) {
    Object *obj;

    if (mb4_Bomb2Obj[no] == NULL) {
        if (mb4_Bomb2BaseObj == NULL) {
            obj = MBModelCreate(0xF, NULL);
            MBModelTempAllocFree(obj);
            mb4_Bomb2BaseObj = obj;
        } else {
            obj = MBModelParamCreate(mb4_Bomb2BaseObj);
        }
        obj->flags |= 2;
        mb4_Bomb2Obj[no] = obj;
        HuVecCopy3F(&obj->coords, (&BoardSpaceGet(mb4_Bomb2MasuTbl[no])->coords));
    }
}

// Set up the figures at the first and third cannon.
void mb4_Bomb2Init(void) {
    s32 i;

    mb4_Bomb2BaseObj = 0;
    for (i = 0; i < 2; i++) {
        mb4_Bomb2Create(i);
    }
}

// Model of the figure that stands at a cannon.
s32 mb4_BombGet(s32 cannonNo) {
    switch (cannonNo) {                                 /* irregular */
    case 0:
        return (s32) mb4_Bomb2Obj[0];
    case 1:
        return (s32) mb4_Bomb1Obj[0];
    case 2:
        return mb4_Bomb2Obj2;
    default:
        return mb4_Bomb1Obj2;
    }
}

// Puts the figure back to its cannon after 90 frames.
void mb4_BombReturnProc(void) {
    s32 cannonNo;
    s32 obj;

    cannonNo = HuPrcCurrentGet()->user_data;
    HuPrcSleep(0x5A);
    obj = mb4_BombGet(cannonNo);
    HuVecCopy3F(obj + 0xC, &BoardSpaceGet(mb4_BombMasuTbl[cannonNo])->coords);
    EndProcess(NULL);
}

// Put the figure of a cannon aside while it shoots.
void mb4_BombMove(s32 cannonNo) {
    s32 obj;

    omAddPrcObj(mb4_BombReturnProc, 0x4800, 0, 0)->user_data = cannonNo;
    obj = mb4_BombGet(cannonNo);
    HuVecCopy3F(obj + 0xC, &BoardSpaceGet(mb4_BombAsideMasuTbl[cannonNo])->coords);
}

// Make a cannon that points to the area it shoots at now.
void mb4_CannonCreate(s16 no) {
    Object *object;

    if (mb4_CannonObj[no] == 0) {
        if (mb4_CannonBaseObj == 0) {
            object = MBModelCreate(0x43, NULL);
            MBModelTempAllocFree(object);
            mb4_CannonBaseObj = object;
        } else {
            object = MBModelParamCreate(mb4_CannonBaseObj);
        }
        object->flags |= 2;
        mb4_CannonObj[no] = object;
        HuVecCopyXYZ(&object->xScale, 0.8f, 0.8f, 0.8f);
        HuVecCopy3F(&object->coords, &BoardSpaceGet(mb4_CannonMasuTbl[no])->coords);
        if (GwCommon.boardWork[0xF] == 0) {
            MBModelDirMasuSet(object, mb4_CannonDirMasuTbl[no]);
        } else {
            MBModelDirMasuSet(object, mb4_CannonDirMasuTbl2[no]);
        }
    }
}

// Set up the four cannons.
void mb4_CannonInit(void) {
    s32 i;

    mb4_CannonBaseObj = 0;
    for (i = 0; i < 4; i++) {
        mb4_CannonCreate(i);
    }
}

// Get the place of a cannon.
void mb4_CannonPosGet(s16 no, Vec3f *pos) {
    HuVecCopy3F(pos, (&BoardSpaceGet(mb4_CannonMasuTbl[no])->coords));
}

// Make Fly Guy.
void mb4_FlyGuyCreate(s16 no) {
    Object *object;

    if (mb4_FlyGuyObj[no] == 0) {
        if (mb4_FlyGuyBaseObj == 0) {
            object = MBModelCreate(0x10, NULL);
            MBModelTempAllocFree(object);
            mb4_FlyGuyBaseObj = object;
        } else {
            object = MBModelParamCreate(mb4_FlyGuyBaseObj);
        }
        object->flags |= 2;
        mb4_FlyGuyObj[no] = object;
        HuVecCopy3F(&object->coords, &BoardSpaceGet(mb4_FlyGuyMasuTbl[no])->coords);
    }
}

// Set up Fly Guy.
void mb4_FlyGuyInit(void) {
    s32 i;

    mb4_FlyGuyBaseObj = 0;
    for (i = 0; i <= 0; i++) {
        mb4_FlyGuyCreate(i);
    }
}

// A mark jumps between random spaces of an area until the player presses A. Returns the space.
s16 mb4_TargetSelExec(s32 area) {
    s16 window;
    GW_PLAYER *player = GetPlayerStruct(-1);
    s16 masuNo = 0;
    s16 prevNo = -1;
    s16 absNo;
    Object *model;
    s32 timer;
    s32 delay;
    f32 angle;
    f32 scale;

    window = CreateTextWindow(115, 200, 7, 1);
    LoadStringIntoWindow(window, (void *) 0x1CD, -1, -1);
    HuWinMesSpeedSet(window, 0);
    model = MBModelCreate(0x4B, NULL);
    MBModelTempAllocFree(model);
    timer = 30;
    delay = 0;
    while (1) {
        if (delay == 0) {
            do {
                masuNo = BoardGetRandomSpaceTypeInChain(14, mb4_TargetLinkTbl[area]);
            } while (prevNo == masuNo);
            absNo = GetAbsSpaceIndexFromChainSpaceIndex(mb4_TargetLinkTbl[area], masuNo);
            if (area != 4 && GetChainSpaceIndexFromAbsSpaceIndex(absNo, mb4_TargetLinkAvoidTbl[area]) >= 0 && RNGPercentChance(100)) {
                do {
                    masuNo = BoardGetRandomSpaceTypeInChain(14, mb4_TargetLinkTbl[area]);
                } while (prevNo == masuNo);
            }
            prevNo = masuNo;
            HuVecCopy3F(&model->coords, &BoardSpaceGet(GetAbsSpaceIndexFromChainSpaceIndex(mb4_TargetLinkTbl[area], masuNo))->coords);
            delay = 3;
            PlaySound(0xC1);
        } else {
            delay--;
        }
        if (PlayerIsCPU(-1)) {
            timer--;
            if (timer == 0) {
                break;
            }
        } else if (ContBtnTrg[player->port] & 0x8000) {
            break;
        }
        HuPrcVSleep();
    }
    PlaySound(0xC8);
    angle = 0.0f;
    for (timer = 0; timer < 40; timer++) {
        angle += 50.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        scale = cosdf(angle) * 0.3f + 1.2f;
        HuVecCopyXYZ(&model->xScale, scale, 1.0f, scale);
        HuPrcVSleep();
    }
    MBModelKill(model);
    HuWinKill(window);
    return masuNo;
}

// Runs the choice of the space.
void mb4_TargetSelProc(void) {
    s32 area;

    area = HuPrcCurrentGet()->user_data;
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    mb4_TargetSelMasuNo = mb4_TargetSelExec(area);
    EndProcess(NULL);
}

// Start the choice of the space where the player lands.
void mb4_TargetSelStart(void *area) {
    mb4_TargetSelMasuNo = -1;
    omAddPrcObj(mb4_TargetSelProc, 0x4800, 0, 0)->user_data = area;
}

// The chosen space, or -1 while the mark still jumps.
s16 mb4_TargetSelGet(void) {
    return mb4_TargetSelMasuNo;
}

// A cloud of smoke flies away and fades.
void mb4_SmokeProc(void) {
    Vec3f step;
    Object *obj;
    f32 slow;
    s16 *smoke;
    s32 alpha;

    alpha = 0xFF;
    smoke = HuPrcCurrentGet()->user_data;
    slow = 1.0f;
    obj = MBModelCreate(0x67, NULL);
    HuVecCopy3F(&obj->coords, smoke + 2);
    Hu3DModelColorChangeInit(*obj->omObj1->model);
    do {
        HuVecMulScalar(&step, 1.0f / slow, smoke + 8);
        Hu3DModelTPLvlSet(*obj->omObj1->model, alpha & 0xFF);
        HuVecAdd((&obj->coords), (&obj->coords), &step);
        slow += 1.3f;
        HuPrcVSleep();
        alpha -= 0x14;
    } while (alpha > 0);
    *smoke = 0;
    MBModelKill(obj);
    EndProcess(NULL);
}

// Start a cloud of smoke. Returns NULL if there are already 20.
MB4Smoke *mb4_SmokeCreate(void) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (mb4_SmokeWork[i].stat == 0) {
            break;
        }
    }
    if (i == 20) {
        return NULL;
    }
    mb4_SmokeWork[i].stat = -1;
    omAddPrcObj(mb4_SmokeProc, 0x4800, 0, 0)->user_data = &mb4_SmokeWork[i];
    return &mb4_SmokeWork[i];
}

// Smoke of a shot: a ring of 12 clouds, then four fast ones.
void mb4_CannonSmokeProc(void) {
    Vec3f dir;
    MB4Smoke *smoke;
    f32 angle;
    s32 i;

    for (i = 0; i < 20; i++) {
        mb4_SmokeWork[i].stat = 0;
    }
    for (i = 0; i < 12; i++) {
        smoke = mb4_SmokeCreate();
        angle = i * 30.0f;
        dir.x = cosdf(angle);
        dir.y = sindf(angle);
        dir.z = 0.6f;
        MBVecRotateX(&dir, -45.0f);
        MBVecRotateY(&dir, MBVecAngleGet(&mb4_SmokeRot));
        HuVecMulScalar(&dir, 56.0f, &dir);
        HuVecCopy3F(&smoke->vel, &dir);
        HuVecCopy3F(&smoke->pos, &mb4_SmokePos);
    }
    for (i = 0; i < 4; i++) {
        smoke = mb4_SmokeCreate();
        dir.x = ((rand8() % 200) - 100) * 0.0015f;
        dir.y = ((rand8() % 200) - 100) * 0.0015f;
        dir.z = 1.0f;
        MBVecRotateX(&dir, -45.0f);
        MBVecRotateY(&dir, MBVecAngleGet(&mb4_SmokeRot));
        HuVecMulScalar(&dir, 72.0f, &dir);
        HuVecCopy3F(&smoke->vel, &dir);
        HuVecCopy3F(&smoke->pos, &mb4_SmokePos);
        HuPrcSleep(1);
    }
    EndProcess(NULL);
}

// Make the figure of a player that sits in the cannon.
void mb4_CannonPlayerCreate(s16 playerNo, s16 cannonNo) {
    GW_PLAYER *player = GetPlayerStruct(playerNo);
    Object *obj = MBModelCreate(mb4_CannonPlayerFileTbl[player->character], NULL);
    BoardSpace *space;

    MBModelTempAllocFree(obj);
    space = BoardSpaceGet(mb4_CannonMasuTbl[cannonNo]);
    HuVecCopy3F(&player->player_obj->coords, &space->coords);
    HuVecCopy3F(&obj->rot, &mb4_CannonObj[cannonNo]->rot);
    MBVecForwardSet(&obj->coords);
    HuVecMulScalar(&obj->coords, 110.0f, &obj->coords);
    obj->coords.y = 210.0f;
    MBVecRotateY(&obj->coords, MBVecAngleGet(&obj->rot));
    HuVecAdd(&obj->coords, &obj->coords, &space->coords);
    mb4_CannonPlayerObj = obj;
}

// Remove the figure in the cannon.
void mb4_CannonPlayerKill(void) {
    MBModelKill(mb4_CannonPlayerObj);
}

// The view moves to the area, the space is chosen, and the player falls onto it.
void mb4_CannonLand(s32 area) {
    Object *model = GetPlayerStruct(-1)->player_obj;
    f32 speed = MBCameraSpeedGet();
    s16 masuNo;

    MBCameraSpeedSet(6.0f);
    MBCameraFocusModeSet(2);
    MBCameraFocusPosSet(&BoardSpaceGet(mb4_TargetViewMasuTbl[area])->coords);
    HuPrcSleep(1);
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    mb4_TargetSelStart((void *) area);
    while ((masuNo = mb4_TargetSelGet()) < 0) {
        HuPrcVSleep();
    }
    SetPlayerOntoChain(-1, mb4_TargetLinkTbl[area], masuNo);
    HuVecCopy3F(&model->coords, &BoardSpaceGet(GetAbsSpaceIndexFromChainSpaceIndex(mb4_TargetLinkTbl[area], masuNo))->coords);
    MBModelDispOn(model);
    model->flags |= 2;
    model->height = 1000.0f;
    model->velY = 0.0f;
    model->gravity = -10.0f;
    MBCameraFocusModeSet(1);
    MBMotionSet(model, -1, 0);
    while (model->gravity != 0.0f) {
        if (model->velY > 30.0f) {
            model->velY = 30.0f;
        }
        HuPrcVSleep();
    }
    MBPlayerVibrate(-1, 0);
    HuPrcSleep(15);
    MBCameraSpeedSet(speed);
}

// Shoot the current player. enterF: with message and fade into the cannon.
void mb4_CannonShot(s16 enterF) {
    Vec3f pos;
    GW_PLAYER *player;
    Object *obj;
    s16 win;

    player = GetPlayerStruct(-1);
    if ((enterF << 0x10) != 0) {
        MBMotionSet(player->player_obj, -1, 0);
        while (MBCameraStopCheck() != 0) {
            HuPrcVSleep();
        }
        HuPrcVSleep();
        win = CreateTextWindow(0x64, 0x3C, 0xA, 3);
        LoadStringIntoWindow(win, (void *)0x1CE, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0xCB);
        sMBWinInputExec(win, GetCurrentPlayerIndex());
        HideTextWindow(win);
        PlaySound(0xC4);
        InitFadeOut(8, 0x10);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        MBStatusHideAll();
        MBDiceNumberKill(player->player_index);
        mb4_CannonPlayerCreate(-1, GwCommon.boardWork[2]);
        mb4_BombMove(GwCommon.boardWork[2]);
        mb4_CannonPosGet(GwCommon.boardWork[2], &pos);
        MBCameraViewSnap(&pos);
        HuPrcVSleep();
        obj = player->player_obj;
        obj->flags &= 0xFFFD;
        MBModelDispOff(player->player_obj);
        SetFadeInTypeAndTime(8, 0x10);
        HuPrcSleep(0xF);
        PlaySound(0xC5);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        PlaySound(0xC2);
    }
    HuPrcSleep(0xF);
    HuVecCopy3F(&mb4_SmokePos, mb4_CannonPlayerObj + 0xC);
    HuVecCopy3F(&mb4_SmokeRot, mb4_CannonPlayerObj + 0x18);
    omAddPrcObj(mb4_CannonSmokeProc, 0x4800, 0, 0);
    mb4_CannonPlayerKill();
    HuPrcSleep(2);
    PlaySound(0xBE);
    MBPlayerVibrate(-1, 5);
    PlaySound(0xC6);
    HuPrcSleep(0xC);
    if (GwCommon.boardWork[15] == 0) {
        mb4_CannonLand(mb4_CannonAreaTbl[GwCommon.boardWork[2]]);
    } else {
        mb4_CannonLand(mb4_CannonAreaTbl2[GwCommon.boardWork[2]]);
    }
    MBStatusShowAll();
    if ((enterF << 0x10) != 0) {
        MBDiceNumberDisp(player->player_index);
    }
}

// First cannon. Its first use in a game shows the loading in its own overlay.
void mb4_Cannon1Proc(void) {
    MBPlayerTurnMasu(-1, 8, 0x50);
    GwCommon.boardWork[2] = 0;
    if (_CheckFlag(0x4F) == 0) {
        SetBoardFeatureFlag(0x4F);
        SetBoardFeatureFlag(0x50);
        GwCommon.boardWork[0] = 1;
        MBExitOvlSet(0x50, 0, 1);
        SetEventReturnFlag(1);
    } else {
        mb4_CannonShot(1);
    }
    EndProcess(NULL);
}

// After the overlay of the first cannon: the shot.
void mb4_Cannon1Return(void) {
    mb4_CannonShot(0);
    EndProcess(NULL);
}

// Second cannon.
void mb4_Cannon2Proc(void) {
    MBPlayerTurnMasu(-1, 8, 0x3F);
    GwCommon.boardWork[2] = 1;
    mb4_CannonShot(1);
    EndProcess(NULL);
}

// Third cannon.
void mb4_Cannon3Proc(void) {
    MBPlayerTurnMasu(-1, 8, 0x56);
    GwCommon.boardWork[2] = 2;
    mb4_CannonShot(1);
    EndProcess(NULL);
}

// Fourth cannon.
void mb4_Cannon4Proc(void) {
    MBPlayerTurnMasu(-1, 8, 0x52);
    GwCommon.boardWork[2] = 3;
    mb4_CannonShot(1);
    EndProcess(NULL);
}

// A player reaches Bowser.
void mb4_BowserPass(void) {
    MBPlayerTurnMasu(-1, 8, 0x43);
    MBExitOvlDataSet(0x53, 0, 3, 1);
    SetEventReturnFlag(1);
    SetBoardFeatureFlag(0x51);
}

// After Bowser's overlay: the player lands in a random area.
void mb4_BowserReturn(void) {
    mb4_CannonLand((s16)(rand8() & 3));
    MBStatusShowAll();
    EndProcess(NULL);
}

// A player reaches Fly Guy.
void mb4_FlyGuyPass(void) {
    MBPlayerTurnMasu(-1, 8, 0x3E);
    MBExitOvlSet(0x52, 0, 1);
    SetEventReturnFlag(1);
}

// Set the step so that the flight to a place takes 30 frames.
void mb4_FlyStepSet(s32 obj, Vec3f *target) {
    HuVecSubtract(&mb4_FlyStepVec, target, obj + 0xC);
    HuVecMulScalar(&mb4_FlyStepVec, 0.033333335f, &mb4_FlyStepVec);
}

// One frame of the flight down to the space.
void mb4_FlyStep(omObjData *obj) {
    s16 *pos;

    pos = &obj->group;
    HuVecAdd((Vec3f *) pos, (Vec3f *) pos, &mb4_FlyStepVec);
    obj->scale.x *= 0.9f;
}

// One frame of the flight around a place: speed up towards it, up to a highest speed.
void mb4_FlyMove(Object *obj, Vec3f *target, Vec3f *vel, f32 accel, f32 maxSpeed) {
    Vec3f dir;
    MB4FlyPos pos;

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
    HuVecAdd((Vec3f *) &pos, vel, (Vec3f *) &pos);
    obj->coords.x = pos.x;
    obj->height = pos.y;
    obj->coords.z = pos.z;
}

// Keep Fly Guy above the player it carries.
void mb4_FlyGuyFollow(Object *flyGuy, Object *playerObj) {
    Vec3f ofs;

    HuVecCopyXYZ(&ofs, 0.0f, 0.0f, -60.0f);
    HuVecAdd(&flyGuy->coords, &playerObj->coords, &ofs);
    flyGuy->height = playerObj->height + 75.0f;
}

// Fly Guy flies up and away.
void mb4_FlyGuyLeaveProc(void) {
    f32 height;
    Object *obj;

    obj = HuPrcCurrentGet()->user_data;
    while (1) {
        height = obj->height + 35.0f;
        obj->height = height;
        if (height >= 700.0f) {
            break;
        }
        HuPrcVSleep();
    }
    MBModelKill(obj);
    EndProcess(NULL);
}

// Fly Guy carries the player over the board and drops them on the chosen space.
void mb4_FlyGuyProc(void) {
    Vec3f target;
    GW_PLAYER *player = GetPlayerStruct(-1);
    f32 speed = MBCameraSpeedGet();
    Object *flyGuy;
    Object *model;
    BoardSpace *space;
    s16 masuNo;

    MBCameraSpeedSet(3.0f);
    mb4_TargetSelStart((void *) 4);
    flyGuy = MBModelCreate(0x10, NULL);
    MBModelTempAllocFree(flyGuy);
    model = player->player_obj;
    MBVecForwardSet(&model->rot);
    MBModelDispOn(flyGuy);
    MBModelDispOn(model);
    HuVecCopy3F(&model->coords, &BoardSpaceGet(0x4B)->coords);
    model->height = model->coords.y;
    model->coords.y = 0.0f;
    HuVecCopy3F(&target, &BoardSpaceGet(0x4A)->coords);
    HuVecCopyXYZ(&mb4_FlyVel, -10.0f, 13.0f, -11.0f);
    while ((masuNo = mb4_TargetSelGet()) < 0) {
        mb4_FlyMove(model, &target, &mb4_FlyVel, 0.4f, 6.0f);
        mb4_FlyGuyFollow(flyGuy, model);
        HuPrcVSleep();
    }
    SetPlayerOntoChain(-1, mb4_TargetLinkTbl[4], masuNo);
    PlaySound(0xCF);
    space = BoardSpaceGet(GetAbsSpaceIndexFromChainSpaceIndex(mb4_TargetLinkTbl[4], masuNo));
    mb4_FlyStepSet((s32) model, &space->coords);
    while (1) {
        mb4_FlyStep((omObjData *) model);
        mb4_FlyGuyFollow(flyGuy, model);
        if (HuVecDistance(&model->coords, &space->coords) < 3.0f) {
            break;
        }
        HuPrcVSleep();
    }
    MBCameraFocusModeSet(1);
    omAddPrcObj(mb4_FlyGuyLeaveProc, 0x4800, 0, 0)->user_data = flyGuy;
    HuPrcSleep(30);
    MBCameraSpeedSet(speed);
    MBStatusShowAll();
    EndProcess(NULL);
}

// After Fly Guy's overlay: a player it brought stands here now, or it carries the current player away.
void mb4_FlyGuyReturn(void) {
    Process *process;
    GW_PLAYER *player;
    GW_PLAYER *other;
    s32 playerNo;

    switch (GwCommon.boardWork[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
            playerNo = GwCommon.boardWork[1];
            player = GetPlayerStruct(-1);
            other = GetPlayerStruct(playerNo);
            SetPlayerOntoChain(playerNo, player->cur_chain, player->cur_space - 1);
            MBPlayerPosMasuSet(playerNo, GetAbsSpaceIndexFromChainSpaceIndex(other->cur_chain, other->cur_space));
            break;
        case 4:
            process = HuPrcCurrentGet();
            HuPrcChildLink(process, omAddPrcObj(mb4_FlyGuyProc, 0x4800, 0, 0));
            HuPrcChildWatch();
            break;
    }
    GwCommon.boardWork[1] = -1;
}

// Happening space: all cannons turn to other areas, in their own overlay.
void mb4_CannonTurnStop(void) {
    MBExitOvlSet(0x51, 0, 4);
    SetEventReturnFlag(1);
    GwCommon.boardWork[0xF] = GwCommon.boardWork[0xF] ^ 1;
}

// After the cannons turned: a message.
void mb4_CannonTurnMes(void) {
    s16 win;

    win = CreateTextWindow(0x36, 0x3C, 0x12, 2);
    LoadStringIntoWindow(win, (void *)0x1C6, -1, -1);
    HuWinMesSpeedSet(win, 0);
    ShowTextWindow(win);
    sMBWinInputExec(win, GwSystem.curPlayerIndex);
    HideTextWindow(win);
    EndProcess(NULL);
}

// A player reaches the Boo.
void mb4_BooPass(void) {
    MBPlayerTurnMasu(-1, 8, 0x55);
    MBExitOvlSet(0x65, 0, 1);
}

// The way goes on at chain 2, second space.
void mb4_Link2Masu1(void) {
    SetNextChainAndSpace(GetCurrentPlayerIndex(), 2, 1);
}

// Koopa Troopa gives 10 coins, in the last five turns 20.
void mb4_KoopaTroopaCoin(void) {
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
void mb4_KoopaTroopaPass(void) {
    GwCommon.boardWork[0x1F] = GwCommon.boardWork[0x1F] + 1;
    if ((_CheckFlag(FLAG_LAST_TURNS) == 0) && ((((GwCommon.boardWork[0x1F] % 10) << 0x10) == 0) || (_CheckFlag(FLAG_KOOPA_BONUS_GIVEN) == 0))) {
        if (_CheckFlag(FLAG_KOOPA_BONUS_GIVEN) != 0) {
            MBPlayerVibrate(-1, 1);
        }
        SetBoardFeatureFlag(FLAG_KOOPA_BONUS_GIVEN);
        MBExitOvlSet(0x5F, 0, 1);
        return;
    }
    mb4_KoopaTroopaCoin();
}

// A player passes Koopa Troopa at the start.
void mb4_KoopaTroopaProc(void) {
    MBPlayerTurnMasu(-1, 8, 0x3D);
    mb4_KoopaTroopaPass();
    EndProcess(NULL);
}

// A player reaches a star space. With the star on it, the overlay for buying it starts.
void mb4_StarMasuPass(void) {
    if (mb4_StarMasuCheck(GetCurrentSpaceIndex()) == 1) {
        MBExitOvlSet(0x44, 0, 2);
        MBPlayerTurnMasu(-1, 8, mb4_ToadMasuGet());
    }
}

// A player stops where the star was before: Chance Time for everyone against the player.
void mb4_StarMasuStop(void) {
    GW_PLAYER *player;
    s32 i;

    if (mb4_StarMasuCheck(GetCurrentSpaceIndex()) == 2) {
        for (i = 0; i < 4; i++) {
            player = GetPlayerStruct(i);
            player->group = i != GetCurrentPlayerIndex();
        }
        MBExitOvlDataSet(1, 0, 5, 1);
    }
}

// Event 4: show the next star.
void mb4_NextStarOvl(void) {
    InitCameras(2);
    CameraScissorSet(1, &mb4_NextStarScissor);
    mb4_BoardInit();
    MBStart(2);
    omAddPrcObj(mb4_NextStarProc, 0x1005, 0, 0);
}
