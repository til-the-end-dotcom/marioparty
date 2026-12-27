// Luigi's Engine Room (fifth board): the star, the doors in two colors, the pipes and the steam.

#include "spaces.h"
#include "common.h"
#include "24C3C0.h"

void mb5_StarOrderInit(void);
void mb5_StarMasuInit(void);
void mb5_PipeInit(void);
void mb5_DoorHeightInit(void);
void mb5_BooInit(void);
void mb5_ToadInit(void);
void mb5_DoorInit(void);
void mb5_KoopaTroopaInit(void);
void mb5_BowserInit(void);
void mb5_BoardInit(void);
void mb5_BowserCreate(void);
void mb5_KoopaTroopaCreate(void);
void mb5_PipeCreate(s16 no);
void mb5_DoorCreate(s16 no);
extern Object *mb5_DoorBaseObj[];
extern Object *mb5_DoorObj[];
void mb5_DoorHeightSet(s16 no, f32 height);
extern Vec2f mb5_DoorStateHeight[]; // DoorState[0].height
extern Vec2f mb5_DoorStateNewHeight[]; // DoorStateNew[0].height
void mb5_DoorMoveProc(void);
extern Object *mb5_ToadBaseObj;
extern Object *mb5_ToadObj[];
void mb5_BooCreate(s16 no);
extern s16 mbPlayerBtnF;
extern s32 mb5_HelpWin1;
extern s32 mb5_HelpWin2;
extern s32 mb5_HelpWin3;
extern s32 mb5_HelpWin4;
void mb5_DoorStateCalc(MB5DoorState *stateTbl, s16 count);
extern MB5DoorState mb5_DoorState[11];
extern s16 mb5_DoorState3; // DoorState[3].closedF
extern s16 mb5_DoorState5; // DoorState[5].closedF
extern s16 mb5_DoorState7; // DoorState[7].closedF
extern s16 mb5_DoorState9; // DoorState[9].closedF
void mb5_SteamExec(s32 no);
void sMBWinInputExec(s32 winId, s32 playerNo);
void mb5_KoopaTroopaCoin(void);
void mb5_KoopaTroopaPass(void);
extern MB5DoorState mb5_DoorStateNew[11];
void mb5_DoorChangeProc(void);
void mb5_NextStarProc(void);

s32 mb5_DoorOpenColorGet(void);
void mb5_Fork1Proc(void);
void mb5_Fork2Proc(void);
void mb5_Link12(void);
void mb5_Link0(void);
void mb5_Link6Masu1(void);
void mb5_Link14Masu1(void);
void mb5_Door3Link(void);
void mb5_Door5Link(void);
void mb5_Door7Link(void);
void mb5_Door9Link(void);
void mb5_PipeProc(void);
void mb5_Steam2Proc(void);
void mb5_Steam1Proc(void);
void mb5_BooPass(void);
void mb5_BowserPass(void);
void mb5_Link8Masu1(void);
void mb5_KoopaTroopaProc(void);
void mb5_StarMasuPass(void);
void mb5_StarMasuStop(void);
void mb5_DoorPayProc(void);
void mb5_DoorPayReturn(void);
void mb5_DoorChangeStop(void);
void mb5_Link0Door(void);
void mb5_DoorTurnProc(void);

Vec4f mb5_NextStarScissor = { 0.0f, 0.0f, 320.0f, 240.0f };
s16 mb5_StarOrderTbl[] = { 0, 2, 3, 5, 1, 4, 6 };
s16 mb5_StarOrderMinTbl[] = { 0, 0, 1, 1, 2, 2, 4 };
s16 mb5_StarFlagTbl[] = { 70, 71, 72, 73, 74, 75, 76 };
s16 mb5_StarMasuTbl[] = { 114, 116, 95, 97, 118, 115, 117 };
s16 mb5_ToadMasuTbl[] = { 88, 90, 71, 73, 92, 89, 91 };
s16 mb5_GuideMotTbl[] = { 0, 1, 7, 3 };
s16 mb5_PipeMasuTbl[] = { 98, 102, 101, 99, 100 };
s16 mb5_DoorMasuTbl[] = { 74, 76, 75, 77, 78, 79, 80, 82, 83, 85, 86 };
s16 mb5_DoorFileTbl[] = { 119, 51 };
s16 mb5_DoorColorTbl[] = { 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1 };

f32 mb5_DoorRotTbl[] = {
    90.0f, 0.0f, 90.0f, 0.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 0.0f, 90.0f
};

s16 mb5_ToadPosMasuTbl[] = { 88, 90, 71, 73, 92, 89, 91 };
s16 mb5_ToadFlagTbl[] = { 70, 71, 72, 73, 74, 75, 76 };

s16 mb5_ToadIconOfsTbl[][2] = {
    { 0, -2 },
    { 0, 0 },
    { 0, 0 },
    { -3, -1 },
    { 0, -3 },
    { -3, 0 },
    { 0, -3 }
};

s16 mb5_BooMasuTbl[] = { 81 };

DecisionTreeNonLeafNode mb5_Fork1ComTree_1[] = {
    { 3, { 0x1F }, { 0x10A1E } },
    { 3, { 0xE0 }, { 0x15F46 } },
    { 1, { 20 }, { 0x15F46 } },
    { 0, { 0 }, { 0x10A1E } }
};

DecisionTreeNonLeafNode mb5_Fork1ComTree_2[] = {
    { 3, { 0x1F }, { 0x13C50 } },
    { 3, { 0xE0 }, { 0x10514 } },
    { 1, { 20 }, { 0x10A1E } },
    { 0, { 0 }, { 0x15F46 } }
};

DecisionTreeNonLeafNode mb5_Fork1ComTree_3[] = {
    { 3, { 0x1F }, { 0x10A1E } },
    { 3, { 0x60 }, { 0x15F46 } },
    { 3, { 0x80 }, { 0x11428 } },
    { 1, { 20 }, { 0x15F46 } },
    { 0, { 0 }, { 0x13C3C } }
};

DecisionTreeNonLeafNode mb5_Fork1ComTree_4[] = {
    { 3, { 0x1F }, { 0x11432 } },
    { 0, { 0 }, { 0x15A46 } }
};

DecisionTreeNonLeafNode mb5_Fork1ComTree_5[] = {
    { 2, { 1 }, { (u32) mb5_Fork1ComTree_1 } },
    { 2, { 2 }, { (u32) mb5_Fork1ComTree_2 } },
    { 2, { 4 }, { (u32) mb5_Fork1ComTree_3 } },
    { 2, { 0x28 }, { (u32) mb5_Fork1ComTree_4 } },
    { 3, { 0x1F }, { 0x11446 } },
    { 0, { 0 }, { 0x15A5F } }
};

DecisionTreeNonLeafNode mb5_Fork1ComTree_6[] = {
    { 3, { 0x1F }, { 0x15A5F } },
    { 3, { 0xE0 }, { 0x10A1E } },
    { 1, { 20 }, { 0x13C5A } },
    { 0, { 0 }, { 0x15F50 } }
};

DecisionTreeNonLeafNode mb5_Fork1ComTree_7[] = {
    { 3, { 0x1F }, { 0x10A1E } },
    { 3, { 0x1E0 }, { 0x15F50 } },
    { 0, { 0 }, { 0x1051E } }
};

DecisionTreeNonLeafNode mb5_Fork1ComTree_8[] = {
    { 3, { 0x1F }, { 0x15A5F } },
    { 3, { 0x60 }, { 0x10A1E } },
    { 1, { 20 }, { 0x13C5A } },
    { 0, { 0 }, { 0x15F50 } }
};

DecisionTreeNonLeafNode mb5_Fork1ComTree_9[] = {
    { 3, { 0x1F }, { 0x15A5F } },
    { 0, { 0 }, { 0x10A1E } }
};

DecisionTreeNonLeafNode mb5_Fork1ComTree[] = {
    { 6, { (u32) mb5_DoorOpenColorGet }, { (u32) mb5_Fork1ComTree_5 } },
    { 2, { 1 }, { (u32) mb5_Fork1ComTree_6 } },
    { 2, { 2 }, { (u32) mb5_Fork1ComTree_7 } },
    { 2, { 4 }, { (u32) mb5_Fork1ComTree_8 } },
    { 2, { 0x28 }, { (u32) mb5_Fork1ComTree_9 } },
    { 3, { 0x1F }, { 0x15A5F } },
    { 3, { 0x1E0 }, { 0x10A1E } },
    { 0, { 0 }, { 0x1051E } }
};

DecisionTreeNonLeafNode mb5_Fork2ComTree_1[] = {
    { 3, { 7 }, { 0x15F5F } },
    { 5, { 1 }, { 0x15046 } },
    { 5, { 2 }, { 0x1554B } },
    { 5, { 4 }, { 0x15A50 } },
    { 0, { 0 }, { 0x15F5F } }
};

DecisionTreeNonLeafNode mb5_Fork2ComTree_2[] = {
    { 5, { 1 }, { 0x5A50 } },
    { 5, { 2 }, { 0x5F55 } },
    { 5, { 4 }, { 0x645A } },
    { 0, { 0 }, { 0x645F } }
};

DecisionTreeNonLeafNode mb5_Fork2ComTree_3[] = {
    { 5, { 1 }, { 0x5046 } },
    { 5, { 2 }, { 0x554B } },
    { 5, { 4 }, { 0x5A50 } },
    { 0, { 0 }, { 0x645F } }
};

DecisionTreeNonLeafNode mb5_Fork2ComTree_4[] = {
    { 3, { 3 }, { (u32) mb5_Fork2ComTree_2 } },
    { 1, { 20 }, { (u32) mb5_Fork2ComTree_3 } },
    { 5, { 1 }, { 0x3250 } },
    { 5, { 2 }, { 0x283C } },
    { 5, { 4 }, { 0x1428 } },
    { 0, { 0 }, { 0xA14 } }
};

DecisionTreeNonLeafNode mb5_Fork2ComTree_5[] = {
    { 5, { 1 }, { 0x5046 } },
    { 5, { 2 }, { 0x554B } },
    { 5, { 4 }, { 0x5A50 } },
    { 0, { 0 }, { 0x645F } }
};

DecisionTreeNonLeafNode mb5_Fork2ComTree_6[] = {
    { 3, { 0xFF }, { (u32) mb5_Fork2ComTree_5 } },
    { 5, { 1 }, { 0x2850 } },
    { 5, { 2 }, { 0x1E3C } },
    { 5, { 4 }, { 0x1428 } },
    { 0, { 0 }, { 0xA14 } }
};

DecisionTreeNonLeafNode mb5_Fork2ComTree[] = {
    { 2, { 1 }, { (u32) mb5_Fork2ComTree_1 } },
    { 2, { 4 }, { (u32) mb5_Fork2ComTree_4 } },
    { 2, { 8 }, { (u32) mb5_Fork2ComTree_6 } },
    { 2, { 0x20 }, { 0x16450 } },
    { 0, { 0 }, { 0x15A46 } }
};

s16 mb5_Fork1ArrowTbl[] = { 1, 67, -1 };
EventListEntry mb5_Fork1EventList[] = { { 1, 2, mb5_Fork1Proc }, { 0, 0, NULL } };
s16 mb5_Fork2ArrowTbl[] = { 49, 9, -1 };
EventListEntry mb5_Fork2EventList[] = { { 1, 2, mb5_Fork2Proc }, { 0, 0, NULL } };
EventListEntry mb5_Link12EventList[] = { { 1, 1, mb5_Link12 }, { 0, 0, NULL } };
EventListEntry mb5_Link0EventList[] = { { 1, 1, mb5_Link0 }, { 0, 0, NULL } };
EventListEntry mb5_Link6EventList[] = { { 1, 1, mb5_Link6Masu1 }, { 0, 0, NULL } };
EventListEntry mb5_Link14EventList[] = { { 1, 1, mb5_Link14Masu1 }, { 0, 0, NULL } };
EventListEntry mb5_Door3EventList[] = { { 1, 1, mb5_Door3Link }, { 0, 0, NULL } };
EventListEntry mb5_Door5EventList[] = { { 1, 1, mb5_Door5Link }, { 0, 0, NULL } };
EventListEntry mb5_Door7EventList[] = { { 1, 1, mb5_Door7Link }, { 0, 0, NULL } };
EventListEntry mb5_Door9EventList[] = { { 1, 1, mb5_Door9Link }, { 0, 0, NULL } };
EventListEntry mb5_PipeEventList[] = { { 1, 2, mb5_PipeProc }, { 0, 0, NULL } };
s32 mb5_SteamMasuTbl[] = { 62, 61 };
s32 mb5_SteamMot1[] = { 2, 0x10049, 0x10068 };
s32 mb5_SteamMot2[] = { 2, 0x20049, 0x20068 };
s32 mb5_SteamMot3[] = { 2, 0x30049, 0x30068 };
s32 mb5_SteamMot4[] = { 2, 0x40049, 0x40068 };
s32 mb5_SteamMot5[] = { 2, 0x50049, 0x50068 };
s32 mb5_SteamMot6[] = { 2, 0x60049, 0x60068 };

s32 *mb5_SteamMotTbl[] = {
    mb5_SteamMot1, mb5_SteamMot2, mb5_SteamMot6,
    mb5_SteamMot3, mb5_SteamMot4, mb5_SteamMot5
};

EventListEntry mb5_Steam2EventList[] = { { 3, 2, mb5_Steam2Proc }, { 0, 0, NULL } };
EventListEntry mb5_Steam1EventList[] = { { 3, 2, mb5_Steam1Proc }, { 0, 0, NULL } };
EventListEntry mb5_BooEventList[] = { { 1, 1, mb5_BooPass }, { 0, 0, NULL } };
EventListEntry mb5_BowserEventList[] = { { 1, 1, mb5_BowserPass }, { 0, 0, NULL } };
EventListEntry mb5_Link8EventList[] = { { 1, 1, mb5_Link8Masu1 }, { 0, 0, NULL } };

EventListEntry mb5_KoopaTroopaEventList[] = {
    { 1, 1, mb5_Link8Masu1 },
    { 1, 2, mb5_KoopaTroopaProc },
    { 0, 0, NULL }
};

EventListEntry mb5_StarMasuPassEventList[] = {
    { 1, 1, mb5_StarMasuPass },
    { 3, 1, mb5_StarMasuStop },
    { 0, 0, NULL }
};

EventListEntry mb5_DoorPayEventList[] = {
    { 1, 2, mb5_DoorPayProc },
    { 2, 2, mb5_DoorPayReturn },
    { 0, 0, NULL }
};

EventListEntry mb5_DoorChangeStopEventList[] = { { 3, 2, mb5_DoorChangeStop }, { 0, 0, NULL } };

EventListEntry mb5_Link0DoorEventList[] = {
    { 1, 1, mb5_Link0Door },
    { 3, 2, mb5_DoorChangeStop },
    { 0, 0, NULL }
};

EventListEntry mb5_DoorTurnEventList[] = { { 7, 2, mb5_DoorTurnProc }, { 0, 0, NULL } };

EventTableEntry mb5_MasuEventTbl[] = {
    { -2, mb5_DoorTurnEventList },
    { 114, mb5_StarMasuPassEventList },
    { 116, mb5_StarMasuPassEventList },
    { 95, mb5_StarMasuPassEventList },
    { 97, mb5_StarMasuPassEventList },
    { 118, mb5_StarMasuPassEventList },
    { 115, mb5_StarMasuPassEventList },
    { 117, mb5_StarMasuPassEventList },
    { 113, mb5_DoorPayEventList },
    { 109, mb5_DoorPayEventList },
    { 94, mb5_Link8EventList },
    { 5, mb5_Link12EventList },
    { 65, mb5_Link12EventList },
    { 16, mb5_Link0DoorEventList },
    { 25, mb5_Link0EventList },
    { 35, mb5_Link6EventList },
    { 59, mb5_Link14EventList },
    { 110, mb5_Fork1EventList },
    { 107, mb5_Door3EventList },
    { 104, mb5_Door5EventList },
    { 106, mb5_Door7EventList },
    { 111, mb5_Door9EventList },
    { 103, mb5_Fork2EventList },
    { 102, mb5_PipeEventList },
    { 101, mb5_PipeEventList },
    { 99, mb5_PipeEventList },
    { 100, mb5_PipeEventList },
    { 61, mb5_Steam2EventList },
    { 62, mb5_Steam1EventList },
    { 23, mb5_DoorChangeStopEventList },
    { 56, mb5_DoorChangeStopEventList },
    { -1, NULL }
};

EventTableEntry mb5_KoopaTroopaEventTbl[] = { { 94, mb5_KoopaTroopaEventList }, { -1, NULL } };
EventTableEntry mb5_BooEventTbl[] = { { 105, mb5_BooEventList }, { -1, NULL } };
EventTableEntry mb5_BowserEventTbl[] = { { 96, mb5_BowserEventList }, { -1, NULL } };

// Space next to the current star, where Toad stands.
s16 mb5_ToadMasuGet(void) {
    return mb5_ToadMasuTbl[GwSystem.starSpaces[GwSystem.chosenStarSpaceIndex]];
}

// Shuffle the order of the star spaces. The table says how early each one may come.
void mb5_StarOrderInit(void) {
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

        if (no1 < mb5_StarOrderMinTbl[no2]) {
            continue;
        }

        if (no2 < mb5_StarOrderMinTbl[no1]) {
            continue;
        }

        temp = mb5_StarOrderTbl[no1];
        mb5_StarOrderTbl[no1] = mb5_StarOrderTbl[no2];
        mb5_StarOrderTbl[no2] = temp;

        temp = mb5_StarOrderMinTbl[no1];
        mb5_StarOrderMinTbl[no1] = mb5_StarOrderMinTbl[no2];
        mb5_StarOrderMinTbl[no2] = temp;
    }

    for (i = 0; i < 7; i++) {
        system->starSpaces[i] = mb5_StarOrderTbl[i];
    }
}

// Go to the next star space. After the last one the order is shuffled again, and the same space never comes twice in a row.
void mb5_StarNext(void) {
    s32 lastStar;
    GW_SYSTEM* system;

    system = &GwSystem;

    if (++system->chosenStarSpaceIndex < 7) {
        return;
    }

    lastStar = system->starSpaces[6];
    system->chosenStarSpaceIndex = 0;

    SetBoardFeatureFlag(FLAG_STAR_ROUND_DONE);
    mb5_StarOrderInit();

    if (lastStar != system->starSpaces[0]) {
        return;
    }

    lastStar = system->starSpaces[0];
    system->starSpaces[0] = system->starSpaces[6];
    system->starSpaces[6] = lastStar;
}

// Mark the star space and the spaces where the star was before.
void mb5_StarMasuInit(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;
    s32 num;

    for (i = 0; i < 7; i++) {
        BoardSpaceTypeSet(mb5_StarMasuTbl[i], 1);
        SetBoardFeatureFlag(mb5_StarFlagTbl[i]);
    }
    if (_CheckFlag(FLAG_STAR_ROUND_DONE) != 0) {
        num = 7;
    } else {
        num = system->chosenStarSpaceIndex;
    }
    for (i = 0; i < num; i++) {
        BoardSpaceTypeSet(mb5_StarMasuTbl[system->starSpaces[i]], 6);
    }
    BoardSpaceTypeSet(mb5_StarMasuTbl[system->starSpaces[system->chosenStarSpaceIndex]], 5);
    ClearBoardFeatureFlag(mb5_StarFlagTbl[system->starSpaces[system->chosenStarSpaceIndex]]);
}

// Returns 1 for the space with the star, 2 for a space where it was before, or else 0.
s16 mb5_StarMasuCheck(s32 masuNo) {
    s32 i;
    s32 j;
    s16* masuTbl;
    GW_SYSTEM* system = &GwSystem;

    i = 0;

    masuTbl = mb5_StarMasuTbl;

    masuNo = (s16)masuNo;

    for (; i < 7; i++) {
        if (masuNo == masuTbl[i]) {
            if (i == system->starSpaces[system->chosenStarSpaceIndex]) {
                system->starFlagNo = mb5_StarFlagTbl[i];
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
void mb5_StarMarkProc(void) {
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
void mb5_GuideJump(MBGuide* guide) {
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
void mb5_NextStarProc(void) {
    MBGuide *work;
    BoardSpace *space;
    s32 message;
    GW_SYSTEM *system = &GwSystem;

    PlayMusic(0x2B);
    work = MBGuideCreate(mb5_GuideMotTbl);
    SetFadeInTypeAndTime(2, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    MBBackThreadPriSet();
    MBCameraScrollDivSet(3.0f);
    mb5_GuideJump(work);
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
    space = BoardSpaceGet(mb5_ToadMasuTbl[system->starSpaces[system->chosenStarSpaceIndex]]);
    MBCameraPos3DSet(&space->coords);
    MBCameraSpeedSet(5.0f);
    HuPrcSleep(5);
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    omAddPrcObj(mb5_StarMarkProc, 0x4800, 0, 0)->user_data = space;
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
void mb5_StartOvl(void) {
    GwSystem.curBoardIndex = 4;
    omInitObjMan(0xA, 0);
    omOvlGotoEx(0x35, 0, 0x92);
}

// Event 1: set up a new game on this board.
void mb5_SaveInitOvl(void) {
    s32 flag;

    omInitObjMan(0xA, 0);
    SetPlayerOntoChain(0, 8, 0);
    SetPlayerOntoChain(1, 8, 0);
    SetPlayerOntoChain(2, 8, 0);
    SetPlayerOntoChain(3, 8, 0);
    switch (GwSystem.unk_00) {
    case 0:
        SetBoardFeatureFlag(0x46);
        SetBoardFeatureFlag(0x47);
        SetBoardFeatureFlag(0x48);
        flag = 0x4A;
        SetBoardFeatureFlag(flag);
        break;
    case 1:
        SetBoardFeatureFlag(0x47);
        flag = 0x48;
        SetBoardFeatureFlag(flag);
        break;
    }
    SetBoardFeatureFlag(FLAG_STAR_MOVES);
    mb5_StarOrderInit();
    GwCommon.boardWork[2] = 1;
    GwCommon.boardWork[1] = 0;
    omOvlReturnEx(1);
}

// Load the board, the players and all figures.
void mb5_BoardInit(void) {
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
    MBDInit(0x27, 0x49, 0x2C, 0);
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
        mb5_StarNext();
    }
    mb5_StarMasuInit();
    mb5_ToadInit();
    mb5_PipeInit();
    mb5_DoorInit();
    mb5_DoorHeightInit();
    if (_CheckFlag(FLAG_ITEM_USE_KOOPA) == 0) {
        mb5_KoopaTroopaInit();
    }
    if (_CheckFlag(FLAG_ITEM_USE_BOO) == 0) {
        mb5_BooInit();
    }
    if (_CheckFlag(FLAG_ITEM_USE_BOWSER) == 0) {
        mb5_BowserInit();
    }
}

void MBCameraFocusPosSet(Vec3f* pos);

void MBCameraFocusModeSet(s16 arg0);

// Event 2: the board at the start of a turn.
void mb5_MainOvl(void) {
    PlayMusic(0xC);
    InitCameras(2);
    mb5_BoardInit();
    EventTableHydrate(mb5_MasuEventTbl);
    if (_CheckFlag(FLAG_ITEM_USE_KOOPA) == 0) {
        EventTableHydrate(mb5_KoopaTroopaEventTbl);
    }
    if (_CheckFlag(FLAG_ITEM_USE_BOO) == 0) {
        EventTableHydrate(mb5_BooEventTbl);
    }
    if (_CheckFlag(FLAG_ITEM_USE_BOWSER) == 0) {
        EventTableHydrate(mb5_BowserEventTbl);
    }
    MBStart(0);
    if (GwCommon.boardWork[1] != 0) {
        MBCameraFocusPosSet(&BoardSpaceGet(0x67)->coords);
        MBCameraFocusModeSet(2);
    }
}

// Event 3: the turn goes on after another overlay.
void mb5_ReturnOvl(void) {
    InitCameras(1);
    mb5_BoardInit();
    MBStart(1);
}

// Make Bowser's model.
void mb5_BowserCreate(void) {
    Object *obj;

    if (mb5_BowserObj == NULL) {
        obj = MBModelCreate(0x3B, NULL);
        MBModelTempAllocFree(obj);
        mb5_BowserObj = obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &BoardSpaceGet(0x48)->coords);
        MBMapFullIconAdd(7, obj, 0, 0);
    }
}

// Set up Bowser.
void mb5_BowserInit(void) {
    mb5_BowserObj = 0;
    mb5_BowserCreate();
}

// Make Koopa Troopa's model.
void mb5_KoopaTroopaCreate(void) {
    Object *obj;

    if (mb5_KoopaTroopaObj == NULL) {
        obj = MBModelCreate(0x39, NULL);
        MBModelTempAllocFree(obj);
        mb5_KoopaTroopaObj = obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &BoardSpaceGet(0x46)->coords);
        MBMapFullIconAdd(9, obj, 0, 0);
    }
}

// Set up Koopa Troopa.
void mb5_KoopaTroopaInit(void) {
    mb5_KoopaTroopaObj = 0;
    mb5_KoopaTroopaCreate();
}

// Make a pipe.
void mb5_PipeCreate(s16 no) {
    Object *obj;

    if (mb5_PipeObj[no] == NULL) {
        if (mb5_PipeBaseObj == NULL) {
            obj = MBModelCreate(0x16, NULL);
            MBModelTempAllocFree(obj);
            mb5_PipeBaseObj = obj;
        } else {
            obj = MBModelParamCreate(mb5_PipeBaseObj);
        }
        obj->flags |= 2;
        mb5_PipeObj[no] = obj;
        HuVecCopy3F(&obj->coords, &BoardSpaceGet(mb5_PipeMasuTbl[no])->coords);
        obj->coords.y = 0.0f;
    }
}

// Set up the five pipes.
void mb5_PipeInit(void) {
    s32 i;

    mb5_PipeBaseObj = 0;
    for (i = 0; i < 5; i++) {
        mb5_PipeCreate(i);
    }
}

// Make a door. There are two colors, and one of them is always open.
void mb5_DoorCreate(s16 no) {
    Object *obj;
    s16 color;
    s16 file;

    if (mb5_DoorObj[no] == NULL) {
        color = mb5_DoorColorTbl[no];
        file = mb5_DoorFileTbl[color];
        if (mb5_DoorBaseObj[color] == NULL) {
            obj = MBModelCreate(file, NULL);
            MBModelTempAllocFree(obj);
            mb5_DoorBaseObj[color] = obj;
        } else {
            obj = MBModelParamCreate(mb5_DoorBaseObj[color]);
        }
        obj->flags |= 2;
        mb5_DoorObj[no] = obj;
        HuVecCopyXYZ(&obj->xScale, 1.0f, 2.0f, 1.0f);
        MBVecRotateY(&obj->rot, mb5_DoorRotTbl[no]);
        HuVecCopy3F(&obj->coords, &BoardSpaceGet(mb5_DoorMasuTbl[no])->coords);
        obj->coords.y = 0.0f;
    }
}

// Set up the eleven doors.
void mb5_DoorInit(void) {
    s32 i;

    mb5_DoorBaseObj[0] = NULL;
    mb5_DoorBaseObj[1] = NULL;
    for (i = 0; i < 11; i++) {
        mb5_DoorObj[i] = NULL;
        mb5_DoorCreate(i);
    }
}

// Work out which doors are closed after this many changes.
void mb5_DoorStateCalc(MB5DoorState *stateTbl, s16 count) {
    s32 i;

    switch (count & 1) {
        case 0:
            stateTbl[0].height = 0.1f;
            stateTbl[1].height = 1.0f;
            stateTbl[2].height = 0.1f;
            break;
        case 1:
            stateTbl[0].height = 1.0f;
            stateTbl[1].height = 0.1f;
            stateTbl[2].height = 1.0f;
            break;
    }
    switch (count & 1) {
        case 0:
            stateTbl[3].height = 0.1f;
            stateTbl[4].height = 1.0f;
            break;
        case 1:
            stateTbl[3].height = 1.0f;
            stateTbl[4].height = 0.1f;
            break;
    }
    switch (count & 1) {
        case 0:
            stateTbl[5].height = 0.1f;
            stateTbl[6].height = 1.0f;
            break;
        case 1:
            stateTbl[5].height = 1.0f;
            stateTbl[6].height = 0.1f;
            break;
    }
    switch (count & 1) {
        case 0:
            stateTbl[7].height = 0.1f;
            stateTbl[8].height = 1.0f;
            break;
        case 1:
            stateTbl[7].height = 1.0f;
            stateTbl[8].height = 0.1f;
            break;
    }
    switch (count & 1) {
        case 0:
            stateTbl[9].height = 0.1f;
            stateTbl[10].height = 1.0f;
            break;
        case 1:
            stateTbl[9].height = 1.0f;
            stateTbl[10].height = 0.1f;
            break;
    }
    for (i = 0; i < 11; i++) {
        if (stateTbl[i].height >= 1.0f) {
            stateTbl[i].closedF = 1;
        } else {
            stateTbl[i].closedF = 0;
        }
    }
}

// Set how far a door is closed.
void mb5_DoorHeightSet(s16 no, f32 height) {
    HuVecCopyXYZ((u8 *) mb5_DoorObj[no] + 0x24, 1.0f, height, 1.0f);
}

// Set all doors to their present state.
void mb5_DoorHeightInit(void) {
    s32 i;

    mb5_DoorStateCalc(mb5_DoorState, GwCommon.boardWork[2]);
    for (i = 0; i < 0xB; i++) {
        mb5_DoorHeightSet(i, mb5_DoorStateHeight[i].x);
    }
}

// A door opens or closes in 10 frames.
void mb5_DoorMoveProc(void) {
    f32 step;
    f32 start;
    f32 height;
    s32 no;
    s32 i;

    no = HuPrcCurrentGet()->user_data;
    start = mb5_DoorStateHeight[no].x;
    step = (start - mb5_DoorStateNewHeight[no].x) / 10.0f;
    height = start;
    PlaySound(0xD5);
    for (i = 0; i < 0xA; i++) {
        mb5_DoorHeightSet(no, height);
        height -= step;
        HuPrcVSleep();
    }
    PlaySound(0xD6);
    EndProcess(NULL);
}

// Start to move a door, if its new state differs.
Process *mb5_DoorMove(s32 no) {
    Process *process;

    if (mb5_DoorStateHeight[no].x == mb5_DoorStateNewHeight[no].x) {
        return NULL;
    }
    process = omAddPrcObj(mb5_DoorMoveProc, 0x4800, 0, 0);
    process->user_data = (void *)no;
    return process;
}

// Make the Toad of a star space.
void mb5_ToadCreate(s16 no) {
    Object *obj;

    if (mb5_ToadObj[no] == NULL) {
        if (mb5_ToadBaseObj == NULL) {
            obj = MBModelCreate(0x3A, NULL);
            MBModelTempAllocFree(obj);
            mb5_ToadBaseObj = obj;
        } else {
            obj = MBModelParamCreate(mb5_ToadBaseObj);
        }
        obj->flags |= 2;
        mb5_ToadObj[no] = obj;
        MBModelCameraFace(obj);
        HuVecCopy3F(&obj->coords, &BoardSpaceGet(mb5_ToadPosMasuTbl[no])->coords);
        MBMapFullIconAdd(6, obj, mb5_ToadIconOfsTbl[no][0], mb5_ToadIconOfsTbl[no][1]);
    }
}

// Set up the Toads that are visible.
void mb5_ToadInit(void) {
    s32 i;

    mb5_ToadBaseObj = NULL;
    for (i = 0; i < 7; i++) {
        mb5_ToadObj[i] = NULL;
        if (_CheckFlag(mb5_ToadFlagTbl[i]) == 0) {
            mb5_ToadCreate(i);
        }
    }
}

// Make a Boo.
void mb5_BooCreate(s16 no) {
    Object *obj;

    if (mb5_BooObj[no] == NULL) {
        if (mb5_BooBaseObj == NULL) {
            obj = MBModelCreate(0x6A, NULL);
            MBModelTempAllocFree(obj);
            mb5_BooBaseObj = obj;
        } else {
            obj = MBModelParamCreate(mb5_BooBaseObj);
        }
        mb5_BooObj[no] = obj;
        obj->flags |= 2;
        HuVecCopyXYZ(&obj->xScale, 0.6f, 0.6f, 0.6f);
        obj->height = 100.0f;
        HuVecCopy3F(&obj->coords, &BoardSpaceGet(mb5_BooMasuTbl[no])->coords);
        MBMapFullIconAdd(8, obj, 0, 0);
    }
}

// Set up the Boo.
void mb5_BooInit(void) {
    s32 i;

    mb5_BooBaseObj = 0;
    for (i = 0; i <= 0; i++) {
        mb5_BooCreate(i);
    }
}

// Which color of doors is open now. The decision trees of the computer players ask for it.
s32 mb5_DoorOpenColorGet(void) {
    return (GwCommon.boardWork[2] ^ 1) & 1;
}

// Show the help lines for the choice of a way.
void mb5_HelpWinOpen(void) {
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    mb5_HelpWin1 = MBHelpWinCreate(0, 0x92, 1);
    mb5_HelpWin2 = MBHelpWinCreate(1, 0xA0, 1);
    mb5_HelpWin3 = MBHelpWinCreate(3, 0xAE, 1);
    mb5_HelpWin4 = MBHelpWinCreate(11, 0xBC, 1);
    HuPrcSleep(3);
    mbPlayerBtnF = 1;
}

// Remove the help lines.
void mb5_HelpWinClose(void) {
    mbPlayerBtnF = 0;
    MBHelpWinKill(mb5_HelpWin1);
    MBHelpWinKill(mb5_HelpWin2);
    MBHelpWinKill(mb5_HelpWin3);
    MBHelpWinKill(mb5_HelpWin4);
}

// Fork without doors: chain 9 or 10.
void mb5_Fork1Proc(void) {
    MBArrowSel *arrow;
    s32 sel;
    s32 count;
    s32 i;

    SetPlayerAnimation(-1, -1, 2);
    HuPrcVSleep();
    mb5_HelpWinOpen();
    arrow = (MBArrowSel *)sMBArrowSelSpacesCreate(GwSystem.curPlayerIndex, mb5_Fork1ArrowTbl);
    MBArrowSelStart(arrow, GwSystem.curPlayerIndex, 0);
    if (PlayerIsCPU(-1) != 0) {
        count = RunDecisionTree(mb5_Fork1ComTree);
        for (i = 0; i < count; i++) {
            MBArrowSelMesgSend((s32)arrow, -2);
        }
        MBArrowSelMesgSend((s32)arrow, -4);
    }
    sel = DirectionPrompt((s32)arrow);
    MBArrowSelKill(arrow);
    mb5_HelpWinClose();
    if (sel == 0) {
        SetNextChainAndSpace(-1, 9, 0);
    } else {
        SetNextChainAndSpace(-1, 10, 0);
    }
    EndProcess(NULL);
}

// Fork behind the first door: with the door open the player can choose, or else the way goes on at chain 7.
void mb5_Fork2Proc(void) {
    MBArrowSel *arrow;
    s32 sel;
    s32 count;
    s32 i;

    mb5_DoorStateCalc(mb5_DoorState, GwCommon.boardWork[2]);
    if (mb5_DoorState[0].closedF == 0) {
        SetPlayerAnimation(-1, -1, 2);
        HuPrcVSleep();
        mb5_HelpWinOpen();
        arrow = (MBArrowSel *)sMBArrowSelSpacesCreate(GwSystem.curPlayerIndex, mb5_Fork2ArrowTbl);
        MBArrowSelStart(arrow, GwSystem.curPlayerIndex, 0);
        if (PlayerIsCPU(-1) != 0) {
            count = RunDecisionTree(mb5_Fork2ComTree);
            for (i = 0; i < count; i++) {
                MBArrowSelMesgSend((s32)arrow, -2);
            }
            MBArrowSelMesgSend((s32)arrow, -4);
        }
        sel = DirectionPrompt((s32)arrow);
        MBArrowSelKill(arrow);
        mb5_HelpWinClose();
        if (sel == 0) {
            SetNextChainAndSpace(-1, 13, 0);
        } else {
            SetNextChainAndSpace(-1, 11, 0);
        }
    } else {
        SetNextChainAndSpace(-1, 7, 0);
    }
    EndProcess(NULL);
}

// The way goes on at chain 12.
void mb5_Link12(void) {
    SetNextChainAndSpace(-1, 12, 0);
}

// The way goes on at chain 0.
void mb5_Link0(void) {
    SetNextChainAndSpace(-1, 0, 0);
}

// The way goes on at chain 6, second space.
void mb5_Link6Masu1(void) {
    SetNextChainAndSpace(-1, 0x6, 1);
}

// The way goes on at chain 14, second space.
void mb5_Link14Masu1(void) {
    SetNextChainAndSpace(-1, 0xE, 1);
}

// The way goes through door 3 if it is open.
void mb5_Door3Link(void) {
    mb5_DoorStateCalc(mb5_DoorState, GwCommon.boardWork[2]);
    if (mb5_DoorState3 == 0) {
        SetNextChainAndSpace(-1, 1, 0);
    }
}

// The way goes through door 5 or another way.
void mb5_Door5Link(void) {

    mb5_DoorStateCalc(mb5_DoorState, GwCommon.boardWork[2]);
    if (mb5_DoorState5 == 0) {
        SetNextChainAndSpace(-1, 2, 0);
    } else {
        SetNextChainAndSpace(-1, 6, 0);
    }
}

// The way goes through door 7 if it is open.
void mb5_Door7Link(void) {
    mb5_DoorStateCalc(mb5_DoorState, GwCommon.boardWork[2]);
    if (mb5_DoorState7 == 0) {
        SetNextChainAndSpace(-1, 3, 0);
    }
}

// The way goes through door 9 or another way.
void mb5_Door9Link(void) {

    mb5_DoorStateCalc(mb5_DoorState, GwCommon.boardWork[2]);
    if (mb5_DoorState9 == 0) {
        SetNextChainAndSpace(-1, 0xE, 0);
    } else {
        SetNextChainAndSpace(-1, 0xF, 0);
    }
}

// A player sinks into a pipe and comes out of the one in the middle of the board.
void mb5_PipeProc(void) {
    Vec3f dir;
    GW_PLAYER *player = GetPlayerStruct(-1);
    Process *process = HuPrcCurrentGet();
    BoardSpace *space;

    MBDiceNumberKill(player->player_index);
    SetPlayerAnimation(-1, -1, 2);
    MBVecForwardSet(&dir);
    HuPrcChildLink(process, MBVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, 8));
    HuPrcChildWatch();
    PlaySound(0xD4);
    while (1) {
        player->player_obj->coords.y -= 10.0;
        if (player->player_obj->coords.y <= 0.0f) {
            player->player_obj->coords.y = 0.0f;
            break;
        }
        HuPrcVSleep();
    }
    player->player_obj->flags &= ~2;
    MBModelDispOff(player->player_obj);
    HuPrcVSleep();
    space = BoardSpaceGet(0x62);
    HuVecCopy3F(&dir, &space->coords);
    dir.y = 0.0f;
    HuPrcChildLink(process, MBPosStepCreate(&player->player_obj->coords, &dir, &player->player_obj->coords, 20.0f));
    HuPrcChildWatch();
    HuPrcVSleep();
    MBModelDispOn(player->player_obj);
    player->player_obj->flags |= 2;
    PlaySound(0xD4);
    while (1) {
        player->player_obj->coords.y += 10.0;
        if (player->player_obj->coords.y >= space->coords.y) {
            player->player_obj->coords.y = space->coords.y;
            break;
        }
        HuPrcVSleep();
    }
    SetPlayerOntoChain(-1, 5, 0);
    MBDiceNumberDisp(player->player_index);
    EndProcess(NULL);
}

// A cloud flies away and fades.
void mb5_SmokeProc(void) {
    Object *obj;
    s16 *smoke;
    s32 alpha;

    smoke = HuPrcCurrentGet()->user_data;
    obj = MBModelCreate(0x57, NULL);
    HuVecCopy3F(&obj->coords, smoke + 2);
    alpha = 0xFF;
    Hu3DModelColorChangeInit(*obj->omObj1->model);
    do {
        Hu3DModelTPLvlSet(*obj->omObj1->model, alpha & 0xFF);
        HuVecAdd((&obj->coords), (&obj->coords), smoke + 8);
        alpha -= 0xA;
        HuPrcVSleep();
    } while (alpha > 0);
    *smoke = 0;
    MBModelKill(obj);
    EndProcess(NULL);
}

// Get the clouds ready.
void mb5_SmokeInit(void) {
    s32 i;

    mb5_SmokeObj = MBModelCreate(0x57, NULL);
    for (i = 0; i < 20; i++) {
        mb5_SmokeWork[i].stat = 0;
    }
}

// Remove the model of the clouds.
void mb5_SmokeKill(void) {
    MBModelKill(mb5_SmokeObj);
}

// One of five random speeds, forwards or backwards
#define RANDOM_SPEED(speed, value) ({      \
    (speed) = (u8) (rand8() % 5) * 1.5f;   \
    if (rand8() & 1) {                     \
        (value) = (speed);                 \
    } else {                               \
        (value) = -(speed);                \
    }                                      \
    (value);                               \
})

// Start a cloud with a random direction.
void mb5_SmokeCreate(Vec3f *pos) {
    s32 i;
    f32 speed;
    f32 value;

    for (i = 0; i < 20; i++) {
        if (mb5_SmokeWork[i].stat == 0) {
            break;
        }
    }
    if (i == 20) {
        return;
    }
    mb5_SmokeWork[i].stat = -1;
    omAddPrcObj(mb5_SmokeProc, 0x4800, 0, 0)->user_data = &mb5_SmokeWork[i];
    HuVecCopy3F(&mb5_SmokeWork[i].pos, pos);
    mb5_SmokeWork[i].vel.x = RANDOM_SPEED(speed, value);
    mb5_SmokeWork[i].vel.y = 9.0f;
    mb5_SmokeWork[i].vel.z = RANDOM_SPEED(speed, value);
}

// Clouds rise from the space for 40 frames.
void mb5_SmokeTrailProc(void) {
    Vec3f pos;
    s32 i;

    HuVecCopy3F(&pos, &GetPlayerStruct(-1)->player_obj->coords);
    for (i = 0; i < 0x14; i++) {
        mb5_SmokeCreate(&pos);
        HuPrcSleep(2);
    }
    mb5_SmokeTrail = NULL;
    EndProcess(NULL);
}

// Happening space over the steam: the space breaks away, and the player is thrown to another part of the board.
void mb5_SteamExec(s32 no) {
    Vec3f rot;
    GW_PLAYER *player = GetPlayerStruct(-1);
    Process *process = HuPrcCurrentGet();
    Process *child;
    Object *model;
    Vec3f *coords;

    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    player->player_obj->flags &= ~2;
    MBModelDispOff(player->player_obj);
    model = MBModelCreate(player->character, mb5_SteamMotTbl[player->character]);
    HuVecCopy3F(&model->coords, &player->player_obj->coords);
    HuVecCopy3F(&model->rot, &player->player_obj->rot);
    mb5_SmokeInit();
    HuPrcSleep(5);
    SetSpaceDisappearAnim(mb5_SteamMasuTbl[(s16) no]);
    PlaySound(0xDF);
    mb5_SmokeTrail = omAddPrcObj(mb5_SmokeTrailProc, 0x4800, 0, 0);
    HuPrcSleep(10);
    MBVecForwardSet(&rot);
    MBVecRotateY(&rot, 180.0f);
    MBVecTurnCreate(&model->rot, &rot, &model->rot, 8);
    CharFXPlay(0x45E, 0);
    MBPlayerVibrate(-1, 4);
    MBMotionSet(model, 0, 0);
    model->velY = 45.0f;
    model->gravity = -3.0f;
    coords = &BoardSpaceGet(GetAbsSpaceIndexFromChainSpaceIndex(4, no))->coords;
    child = MBPlayerPosMoveCreate(&model->coords, coords, &model->coords, 30);
    MBPlayerPosMoveCreate(&player->player_obj->coords, coords, &player->player_obj->coords, 30);
    HuPrcChildLink(process, child);
    HuPrcChildWatch();
    MBMotionShiftSet(model, 1, 0, 15, 0);
    HuPrcSleep(15);
    while (!(MBMotionCheck(model) & 1)) {
        HuPrcVSleep();
    }
    MBMotionShiftSet(model, -1, 0, 15, 2);
    SetPlayerOntoChain(-1, 4, no);
    while (mb5_SmokeTrail != NULL) {
        HuPrcVSleep();
    }
    mb5_SmokeKill();
    MBModelDispOn(player->player_obj);
    player->player_obj->flags |= 2;
    HuVecCopy3F(&player->player_obj->rot, &model->rot);
    MBModelKill(model);
    SetSpaceSpawnAnim(mb5_SteamMasuTbl[(s16) no]);
}

// Happening space over the second steam pipe.
void mb5_Steam2Proc(void) {
    mb5_SteamExec(1);
    EndProcess(NULL);
}

// Happening space over the first steam pipe.
void mb5_Steam1Proc(void) {
    mb5_SteamExec(0);
    EndProcess(NULL);
}

// A player reaches the Boo.
void mb5_BooPass(void) {
    MBPlayerTurnMasu(-1, 8, 0x51);
    MBExitOvlSet(0x65, 0, 1);
}

// A player reaches Bowser.
void mb5_BowserPass(void) {
    MBPlayerTurnMasu(-1, 8, 0x48);
    MBExitOvlDataSet(0x54, 0, 3, 1);
}

// The way goes on at chain 8, second space.
void mb5_Link8Masu1(void) {
    SetNextChainAndSpace(-1, 0x8, 1);
}

// Koopa Troopa gives 10 coins, in the last five turns 20.
void mb5_KoopaTroopaCoin(void) {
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
void mb5_KoopaTroopaPass(void) {
    GwCommon.boardWork[0x1F] = GwCommon.boardWork[0x1F] + 1;
    if ((_CheckFlag(FLAG_LAST_TURNS) == 0) && ((((GwCommon.boardWork[0x1F] % 10) << 0x10) == 0) || (_CheckFlag(FLAG_KOOPA_BONUS_GIVEN) == 0))) {
        if (_CheckFlag(FLAG_KOOPA_BONUS_GIVEN) != 0) {
            MBPlayerVibrate(-1, 1);
        }
        SetBoardFeatureFlag(FLAG_KOOPA_BONUS_GIVEN);
        MBExitOvlSet(0x5F, 0, 1);
        return;
    }
    mb5_KoopaTroopaCoin();
}

// A player passes Koopa Troopa at the start.
void mb5_KoopaTroopaProc(void) {
    MBPlayerTurnMasu(-1, 8, 0x46);
    mb5_KoopaTroopaPass();
    EndProcess(NULL);
}

// A player reaches a star space. With the star on it, the overlay for buying it starts.
void mb5_StarMasuPass(void) {
    if (mb5_StarMasuCheck(GetCurrentSpaceIndex()) == 1) {
        MBExitOvlSet(0x44, 0, 2);
        MBPlayerTurnMasu(-1, 8, mb5_ToadMasuGet());
    }
}

// A player stops where the star was before: Chance Time for everyone against the player.
void mb5_StarMasuStop(void) {
    s32 i;

    if (mb5_StarMasuCheck(GetCurrentSpaceIndex()) == 2) {
        for (i = 0; i < 4; i++) {
            GetPlayerStruct(i)->group = (i != GetCurrentPlayerIndex());
        }
        MBExitOvlDataSet(1, 0, 5, 1);
    }
}

// A player reaches one of the two places where 20 coins change the doors. The question is asked in its own overlay.
void mb5_DoorPayProc(void) {
    s16 win;

    if (GetCurrentSpaceIndex() == 0x71) {
        MBPlayerTurnMasu(-1, 8, 0x57);
        GwCommon.boardWork[0] = 0;
    } else {
        MBPlayerTurnMasu(-1, 8, 0x54);
        GwCommon.boardWork[0] = 1;
    }
    SetPlayerAnimation(-1, -1, 2);
    HuPrcVSleep();
    if (PlayerHasCoins(-1, 0x14) != 0) {
        GwCommon.boardWork[1] = 0;
        MBExitOvlSet(0x55, 0, 1);
        SetEventReturnFlag(1);
    } else {
        while (MBCameraStopCheck() != 0) {
            HuPrcVSleep();
        }
        HuPrcVSleep();
        win = CreateTextWindow(0x54, 0x82, 0xD, 2);
        LoadStringIntoWindow(win, (void *)0x1D8, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0xDA);
        sMBWinInputExec(win, GetCurrentPlayerIndex());
        HideTextWindow(win);
    }
    EndProcess(NULL);
}

// All doors change, then a message tells which color is open.
void mb5_DoorChangeProc(void) {
    s16 win;
    void *mesNo;

    mb5_DoorStateCalc(mb5_DoorState, (GwCommon.boardWork[2] + 1));
    mesNo = (void *)0x1E0;
    mb5_DoorStateCalc(mb5_DoorStateNew, GwCommon.boardWork[2]);
    mb5_DoorMove(0);
    mb5_DoorMove(1);
    mb5_DoorMove(2);
    mb5_DoorMove(3);
    mb5_DoorMove(4);
    mb5_DoorMove(5);
    mb5_DoorMove(6);
    mb5_DoorMove(7);
    mb5_DoorMove(8);
    mb5_DoorMove(9);
    mb5_DoorMove(0xA);
    HuPrcSleep(0xC);
    if (!(GwCommon.boardWork[2] & 1)) {
        mesNo = (void *)0x1DF;
    }
    win = CreateTextWindow(0x46, 0x8C, 0xF, 2);
    LoadStringIntoWindow(win, mesNo, -1, -1);
    HuWinMesSpeedSet(win, 0);
    ShowTextWindow(win);
    WaitForTextConfirmation(win);
    HideTextWindow(win);
    HuPrcSleep(5);
    EndProcess(NULL);
}

// Change the doors and wait for the end.
void mb5_DoorChange(void) {
    Process *process;

    process = HuPrcCurrentGet();
    GwCommon.boardWork[2] = GwCommon.boardWork[2] + 1;
    HuPrcChildLink(process, omAddPrcObj(mb5_DoorChangeProc, 0x1007, 0, 0));
    HuPrcChildWatch();
}

// After the overlay: if the player paid, the doors change.
void mb5_DoorPayReturn(void) {
    if (GwCommon.boardWork[1] != 0) {
        GwCommon.boardWork[1] = 0;
        MBCameraFocusModeSet(2);
        MBCameraFocusPosSet(&BoardSpaceGet(0x67)->coords);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        mb5_DoorChange();
        InitFadeOut(6, 0x10);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        MBCameraFocusModeSet(1);
        MBCameraViewSnap(NULL);
        SetFadeInTypeAndTime(6, 0x10);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        HuPrcSleep(15);
    }
    EndProcess(NULL);
}

// Happening space: the doors change.
void mb5_DoorChangeStop(void) {
    Vec3f *pos;

    SetPlayerAnimation(-1, -1, 2);
    InitFadeOut(4, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    MBCameraFocusModeSet(2);
    pos = &BoardSpaceGet(0x67)->coords;
    MBCameraFocusPosSet(pos);
    MBCameraViewSnap(pos);
    SetFadeInTypeAndTime(4, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    mb5_DoorChange();
    InitFadeOut(4, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    MBCameraFocusModeSet(1);
    MBCameraViewSnap(NULL);
    SetFadeInTypeAndTime(4, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(15);
    EndProcess(NULL);
}

// The way goes on at chain 0.
void mb5_Link0Door(void) {
    SetNextChainAndSpace(-1, 0, 0);
}

// At the start of each turn the doors change, except in the first one.
void mb5_DoorTurnProc(void) {
    Vec3f *pos;
    Process *process;

    if (_CheckFlag(0x4F) != 0) {
        MBCameraFocusModeSet(2);
        pos = &BoardSpaceGet(0x67)->coords;
        MBCameraFocusPosSet(pos);
        MBCameraViewSnap(pos);
        process = HuPrcCurrentGet();
        HuPrcChildLink(process, MBScissorWipeInCreate());
        HuPrcChildWatch();
        MBBackDecodeFast();
        mb5_DoorChange();
        MBBackThreadPriSet();
        HuPrcChildLink(process, MBScissorWipeOutCreate());
        HuPrcChildWatch();
        MBCameraFocusModeSet(1);
        MBCameraViewSnap(NULL);
    }
    SetBoardFeatureFlag(0x4F);
    EndProcess(NULL);
}

// Event 4: show the next star.
void mb5_NextStarOvl(void) {
    InitCameras(2);
    CameraScissorSet(1, &mb5_NextStarScissor);
    mb5_BoardInit();
    MBStart(2);
    omAddPrcObj(mb5_NextStarProc, 0x1005, 0, 0);
}
