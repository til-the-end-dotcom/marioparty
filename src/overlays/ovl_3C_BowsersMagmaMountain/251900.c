// Bowser's Magma Mountain (seventh board): the star, the shortcuts and the eruption of the volcano.

#include "spaces.h"
#include "common.h"
#include "251900.h"

void mb7_StarOrderInit(void);
void BoardSetSpaceTypeInChain(u16 chainIndex, u16 oldType, u8 newType);
void mb7_StarMasuInit(void);
void mb7_ToadInit(void);
void mb7_BowserInit(void);
void mb7_KoopaTroopaInit(void);
void mb7_BooInit(void);
void mb7_BoardInit(void);
void mb7_BowserCreate(void);
void mb7_KoopaTroopaCreate(void);
extern Object *mb7_ToadBaseObj;
extern Object *mb7_ToadObj[];
void mb7_BooCreate(void);
extern s16 mbPlayerBtnF;
extern s32 mb7_HelpWin1;
extern s32 mb7_HelpWin2;
extern s32 mb7_HelpWin3;
extern s32 mb7_HelpWin4;
void mb7_ForkExec(MB7Fork *fork);
void mb7_ForkReturn(void *fork);
void sMBWinInputExec(s32 winId, s32 playerNo);
void mb7_EruptionExec(void);
void mb7_KoopaTroopaCoin(void);
void mb7_KoopaTroopaPass(void);
void mb7_NextStarProc(void);

f32 MBCameraSpeedGet(void);
void MBCameraFocusPosSet(Vec3f *);
void mb7_RedFlashProc(void);

void mb7_DicePass(void);
void mb7_DiceReturn(void);
void mb7_Fork1Proc(void);
void mb7_Fork1Return(void);
void mb7_Fork2Proc(void);
void mb7_Fork2Return(void);
void mb7_Fork3Proc(void);
void mb7_Fork3Return(void);
void mb7_Link3(void);
void mb7_Link5(void);
void mb7_Link8(void);
void mb7_BowserPass(void);
void mb7_EruptionStop(void);
void mb7_Link0Masu1(void);
void mb7_KoopaTroopaProc(void);
void mb7_BooPass(void);
void mb7_StarMasuPass(void);
void mb7_StarMasuStop(void);
void mb7_EruptionCount(void);
void mb7_EruptionEndMes(void);

Vec4f mb7_NextStarScissor = { 0.0f, 0.0f, 320.0f, 240.0f };
s16 mb7_StarOrderNum = 14;

u16 mb7_StarOrderTbl[][7] = {
    { 3, 0, 4, 1, 5, 2, 6 }, { 4, 0, 3, 1, 5, 2, 6 }, { 3, 0, 3, 1, 5, 2, 6 },
    { 4, 0, 3, 1, 6, 2, 5 }, { 3, 1, 4, 0, 5, 2, 6 }, { 4, 1, 3, 0, 5, 2, 6 },
    { 3, 1, 4, 0, 6, 2, 5 }, { 4, 1, 3, 0, 6, 2, 5 }, { 3, 1, 4, 2, 5, 0, 6 },
    { 3, 1, 4, 2, 6, 0, 5 }, { 3, 0, 4, 2, 5, 1, 6 }, { 3, 0, 4, 2, 6, 1, 5 },
    { 4, 2, 6, 0, 3, 1, 5 }, { 4, 2, 6, 1, 3, 0, 5 }
};

s16 mb7_StarFlagTbl[] = { 70, 71, 72, 73, 74, 75, 76 };
s16 mb7_StarMasuTbl[] = { 67, 74, 76, 78, 80, 69, 70 };
s16 mb7_ToadMasuTbl[] = { 56, 58, 59, 60, 61, 62, 63 };
s16 mb7_GuideMotTbl[] = { 0, 1, 7, 3 };
s32 mb7_BowserMotTbl[] = { 1, 0xA006A };
s16 mb7_ToadPosMasuTbl[] = { 56, 58, 59, 60, 61, 62, 63 };
s16 mb7_ToadFlagTbl[] = { 70, 71, 72, 73, 74, 75, 76 };

s16 mb7_ToadIconOfsTbl[][2] = {
    { 0, -4 },
    { 0, -4 },
    { 0, -4 },
    { 0, -3 },
    { -4, 0 },
    { 0, -2 },
    { 4, 0 }
};

DecisionTreeNonLeafNode mb7_Fork1ComTree_1[] = {
    { 5, { 1 }, { 0x10500 } },
    { 5, { 2 }, { 0x10A05 } },
    { 5, { 4 }, { 0x11E0A } },
    { 0, { 0 }, { 0x12814 } }
};

DecisionTreeNonLeafNode mb7_Fork1ComTree_2[] = {
    { 1, { 30 }, { (u32) mb7_Fork1ComTree_1 } },
    { 5, { 1 }, { 0x10000 } },
    { 5, { 2 }, { 0x10505 } },
    { 5, { 4 }, { 0x10A05 } },
    { 0, { 0 }, { 0x1140A } }
};

DecisionTreeNonLeafNode mb7_Fork1ComTree_3[] = {
    { 5, { 1 }, { 0x10514 } },
    { 5, { 2 }, { 0x1050A } },
    { 5, { 4 }, { 0x10005 } },
    { 0, { 0 }, { 0x10000 } }
};

DecisionTreeNonLeafNode mb7_Fork1ComTree_4[] = {
    { 5, { 1 }, { 0x13C14 } },
    { 5, { 2 }, { 0x1461E } },
    { 5, { 4 }, { 0x15A32 } },
    { 0, { 0 }, { 0x15F3C } }
};

DecisionTreeNonLeafNode mb7_Fork1ComTree_5[] = {
    { 5, { 1 }, { 0x12814 } },
    { 5, { 2 }, { 0x1321E } },
    { 5, { 4 }, { 0x14632 } },
    { 0, { 0 }, { 0x1503C } }
};

DecisionTreeNonLeafNode mb7_Fork1ComTree_6[] = {
    { 1, { 30 }, { (u32) mb7_Fork1ComTree_4 } },
    { 3, { 3 }, { (u32) mb7_Fork1ComTree_5 } },
    { 5, { 1 }, { 0x11E28 } },
    { 5, { 2 }, { 0x1141E } },
    { 5, { 4 }, { 0x10A14 } },
    { 0, { 0 }, { 0x1050A } }
};

DecisionTreeNonLeafNode mb7_Fork1ComTree_7[] = {
    { 5, { 1 }, { 0x1281E } },
    { 0, { 0 }, { 0x11E0A } }
};

DecisionTreeNonLeafNode mb7_Fork1ComTree[] = {
    { 2, { 1 }, { (u32) mb7_Fork1ComTree_2 } },
    { 2, { 2 }, { (u32) mb7_Fork1ComTree_3 } },
    { 2, { 4 }, { (u32) mb7_Fork1ComTree_6 } },
    { 1, { 30 }, { (u32) mb7_Fork1ComTree_7 } },
    { 5, { 1 }, { 0x12814 } },
    { 0, { 0 }, { 0x11E0A } }
};

DecisionTreeNonLeafNode mb7_Fork2ComTree_1[] = {
    { 5, { 1 }, { 0x3228 } },
    { 5, { 2 }, { 0x3228 } },
    { 5, { 4 }, { 0x3C32 } },
    { 0, { 0 }, { 0x3C32 } }
};

DecisionTreeNonLeafNode mb7_Fork2ComTree_2[] = {
    { 1, { 30 }, { (u32) mb7_Fork2ComTree_1 } },
    { 5, { 1 }, { 0x281E } },
    { 5, { 2 }, { 0x2814 } },
    { 5, { 4 }, { 0x3214 } },
    { 0, { 0 }, { 0x3214 } }
};

DecisionTreeNonLeafNode mb7_Fork2ComTree_3[] = {
    { 5, { 1 }, { 0x514 } },
    { 5, { 2 }, { 0x50A } },
    { 5, { 4 }, { 0x5 } },
    { 0, { 0 }, { 0x0 } }
};

DecisionTreeNonLeafNode mb7_Fork2ComTree_4[] = {
    { 5, { 1 }, { 0x2814 } },
    { 5, { 2 }, { 0x321E } },
    { 5, { 4 }, { 0x4632 } },
    { 0, { 0 }, { 0x503C } }
};

DecisionTreeNonLeafNode mb7_Fork2ComTree_5[] = {
    { 5, { 1 }, { 0x3C14 } },
    { 5, { 2 }, { 0x461E } },
    { 5, { 4 }, { 0x5A32 } },
    { 0, { 0 }, { 0x643C } }
};

DecisionTreeNonLeafNode mb7_Fork2ComTree_6[] = {
    { 1, { 30 }, { (u32) mb7_Fork2ComTree_5 } },
    { 3, { 0xF }, { (u32) mb7_Fork2ComTree_4 } },
    { 5, { 1 }, { 0x1428 } },
    { 5, { 2 }, { 0x141E } },
    { 5, { 4 }, { 0xA14 } },
    { 0, { 0 }, { 0x50A } }
};

DecisionTreeNonLeafNode mb7_Fork2ComTree_7[] = {
    { 5, { 1 }, { 0x281E } },
    { 0, { 0 }, { 0x3228 } }
};

DecisionTreeNonLeafNode mb7_Fork2ComTree[] = {
    { 2, { 3 }, { (u32) mb7_Fork2ComTree_2 } },
    { 2, { 0xC }, { (u32) mb7_Fork2ComTree_3 } },
    { 2, { 0x10 }, { (u32) mb7_Fork2ComTree_6 } },
    { 1, { 30 }, { (u32) mb7_Fork2ComTree_7 } },
    { 5, { 1 }, { 0x2814 } },
    { 0, { 0 }, { 0x1E0A } }
};

DecisionTreeNonLeafNode mb7_Fork3ComTree_1[] = {
    { 5, { 1 }, { 0x13C14 } },
    { 5, { 2 }, { 0x1461E } },
    { 5, { 4 }, { 0x15A32 } },
    { 0, { 0 }, { 0x1643C } }
};

DecisionTreeNonLeafNode mb7_Fork3ComTree_2[] = {
    { 5, { 1 }, { 0x12814 } },
    { 5, { 2 }, { 0x1321E } },
    { 5, { 4 }, { 0x14632 } },
    { 0, { 0 }, { 0x1503C } }
};

DecisionTreeNonLeafNode mb7_Fork3ComTree_3[] = {
    { 1, { 30 }, { (u32) mb7_Fork3ComTree_1 } },
    { 3, { 7 }, { (u32) mb7_Fork3ComTree_2 } },
    { 5, { 1 }, { 0x11428 } },
    { 5, { 2 }, { 0x1141E } },
    { 5, { 4 }, { 0x10A14 } },
    { 0, { 0 }, { 0x1050A } }
};

DecisionTreeNonLeafNode mb7_Fork3ComTree_4[] = {
    { 5, { 1 }, { 0x13214 } },
    { 5, { 2 }, { 0x1320A } },
    { 5, { 4 }, { 0x10005 } },
    { 0, { 0 }, { 0x10000 } }
};

DecisionTreeNonLeafNode mb7_Fork3ComTree_5[] = {
    { 5, { 1 }, { 0x1321E } },
    { 5, { 2 }, { 0x1321E } },
    { 5, { 4 }, { 0x12828 } },
    { 0, { 0 }, { 0x12828 } }
};

DecisionTreeNonLeafNode mb7_Fork3ComTree[] = {
    { 2, { 0x40 }, { (u32) mb7_Fork3ComTree_3 } },
    { 2, { 0x38 }, { (u32) mb7_Fork3ComTree_4 } },
    { 1, { 30 }, { (u32) mb7_Fork3ComTree_5 } },
    { 5, { 1 }, { 0x1281E } },
    { 5, { 2 }, { 0x12814 } },
    { 5, { 4 }, { 0x13214 } },
    { 0, { 0 }, { 0x13214 } }
};

EventListEntry mb7_DicePassEventList[] = {
    { 1, 1, mb7_DicePass },
    { 2, 1, mb7_DiceReturn },
    { 0, 0, NULL }
};

s16 mb7_Fork1ArrowTbl[] = { 44, 7, -1 };
MB7Fork mb7_Fork1 = { 0, mb7_Fork1ArrowTbl, mb7_Fork1ComTree, 1, 0, 3, 0, 1 };

EventListEntry mb7_Fork1EventList[] = {
    { 1, 2, mb7_Fork1Proc },
    { 2, 1, mb7_Fork1Return },
    { 0, 0, NULL }
};

s16 mb7_Fork2ArrowTbl[] = { 20, 5, -1 };
MB7Fork mb7_Fork2 = { 1, mb7_Fork2ArrowTbl, mb7_Fork2ComTree, 5, 0, 2, 0, 0 };

EventListEntry mb7_Fork2EventList[] = {
    { 1, 2, mb7_Fork2Proc },
    { 2, 1, mb7_Fork2Return },
    { 0, 0, NULL }
};

s16 mb7_Fork3ArrowTbl[] = { 16, 35, -1 };
MB7Fork mb7_Fork3 = { 2, mb7_Fork3ArrowTbl, mb7_Fork3ComTree, 4, 0, 8, 1, 1 };

EventListEntry mb7_Fork3EventList[] = {
    { 1, 2, mb7_Fork3Proc },
    { 2, 1, mb7_Fork3Return },
    { 0, 0, NULL }
};

EventListEntry mb7_Link3EventList[] = {
    { 1, 1, mb7_Link3 },
    { 0, 0, NULL }
};

EventListEntry mb7_Link5EventList[] = {
    { 1, 1, mb7_Link5 },
    { 0, 0, NULL }
};

EventListEntry mb7_Link8EventList[] = {
    { 1, 1, mb7_Link8 },
    { 0, 0, NULL }
};

EventListEntry mb7_BowserPassEventList[] = {
    { 1, 1, mb7_BowserPass },
    { 0, 0, NULL }
};

MB7Rock mb7_RockTbl[] = {
    { 15, 79, 3.0f, 0.0f, NULL },
    { 15, 79, 3.0f, -10.0f, NULL },
    { 15, 79, 3.0f, -5.0f, NULL },
    { 15, 79, 3.0f, -7.0f, NULL },
    { 15, 79, 3.0f, 0.0f, NULL },
    { 15, 79, 3.0f, -7.0f, NULL },
    { 15, 79, 3.0f, -5.0f, NULL },
    { 15, 79, 3.0f, 1.0f, NULL },
    { 15, 79, 3.0f, -4.0f, NULL },
    { 15, 79, 3.0f, -3.0f, NULL },
    { 15, 79, 3.0f, 7.0f, NULL },
    { 15, 79, 3.0f, 10.0f, NULL },
    { 15, 79, 3.0f, 6.0f, NULL },
    { 15, 79, 3.0f, 4.0f, NULL },
    { 15, 79, 3.0f, -6.0f, NULL },
    { 15, 79, 3.0f, 6.0f, NULL },
    { 15, 79, 3.0f, 10.0f, NULL },
    { 15, 79, 3.0f, 7.0f, NULL },
    { 15, 79, 3.0f, 4.0f, NULL },
    { 15, 79, 3.0f, 3.0f, NULL },
    { 15, 79, 3.0f, -5.0f, NULL },
    { 15, 79, 3.0f, 3.0f, NULL }
};

EventListEntry mb7_EruptionStopEventList[] = {
    { 3, 2, mb7_EruptionStop },
    { 0, 0, NULL }
};

EventListEntry mb7_EruptionStopEventList2[] = {
    { 3, 2, mb7_EruptionStop },
    { 1, 1, mb7_Link8 },
    { 0, 0, NULL }
};

EventListEntry mb7_Link0Masu1EventList[] = {
    { 1, 1, mb7_Link0Masu1 },
    { 0, 0, NULL }
};

EventListEntry mb7_Link0Masu1EventList2[] = {
    { 1, 1, mb7_Link0Masu1 },
    { 1, 2, mb7_KoopaTroopaProc },
    { 0, 0, NULL }
};

EventListEntry mb7_BooPassEventList[] = {
    { 1, 1, mb7_BooPass },
    { 0, 0, NULL }
};

EventListEntry mb7_StarMasuPassEventList[] = {
    { 1, 1, mb7_StarMasuPass },
    { 3, 1, mb7_StarMasuStop },
    { 0, 0, NULL }
};

EventListEntry mb7_EruptionCountEventList[] = {
    { 7, 1, mb7_EruptionCount },
    { 0, 0, NULL }
};

EventListEntry mb7_EruptionEndMesEventList[] = {
    { 7, 2, mb7_EruptionEndMes },
    { 0, 0, NULL }
};

EventTableEntry mb7_MasuEventTbl[] = {
    { -4, mb7_EruptionCountEventList },
    { -5, mb7_EruptionEndMesEventList },
    { 67, mb7_StarMasuPassEventList },
    { 74, mb7_StarMasuPassEventList },
    { 76, mb7_StarMasuPassEventList },
    { 78, mb7_StarMasuPassEventList },
    { 80, mb7_StarMasuPassEventList },
    { 69, mb7_StarMasuPassEventList },
    { 70, mb7_StarMasuPassEventList },
    { 81, mb7_DicePassEventList },
    { 73, mb7_Fork1EventList },
    { 75, mb7_Fork2EventList },
    { 77, mb7_Fork3EventList },
    { 72, mb7_Link0Masu1EventList },
    { 6, mb7_Link3EventList },
    { 19, mb7_Link5EventList },
    { 32, mb7_Link8EventList },
    { 1, mb7_EruptionStopEventList },
    { 10, mb7_EruptionStopEventList },
    { 21, mb7_EruptionStopEventList },
    { 51, mb7_EruptionStopEventList2 },
    { 39, mb7_EruptionStopEventList },
    { 71, mb7_BowserPassEventList },
    { -1, NULL }
};

EventTableEntry mb7_KoopaTroopaEventTbl[] = {
    { 72, mb7_Link0Masu1EventList2 },
    { -1, NULL }
};

EventTableEntry mb7_BooEventTbl[] = {
    { 68, mb7_BooPassEventList },
    { -1, NULL }
};

// Space next to the current star, where Toad stands.
s16 mb7_ToadMasuGet(void) {
    return mb7_ToadMasuTbl[GwSystem.starSpaces[GwSystem.chosenStarSpaceIndex]];
}

// Choose one of 14 fixed orders of the seven star spaces.
void mb7_StarOrderInit(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 tblNo = rand8() % mb7_StarOrderNum;
    s32 i;

    for (i = 0; i < 7; i++) {
        system->starSpaces[i] = mb7_StarOrderTbl[tblNo][i];
    }
}

// Go to the next star space. After the last one the order is shuffled again, and the same space never comes twice in a row.
void mb7_StarNext(void) {
    s32 lastStar;
    GW_SYSTEM* system;

    system = &GwSystem;

    if (++system->chosenStarSpaceIndex < 7) {
        return;
    }

    lastStar = system->starSpaces[6];
    system->chosenStarSpaceIndex = 0;

    SetBoardFeatureFlag(FLAG_STAR_ROUND_DONE);
    mb7_StarOrderInit();

    if (lastStar != system->starSpaces[0]) {
        return;
    }

    lastStar = system->starSpaces[0];
    system->starSpaces[0] = system->starSpaces[6];
    system->starSpaces[6] = lastStar;
}

// Mark the star space and the spaces where the star was before.
void mb7_StarMasuInit(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;
    s32 num;

    for (i = 0; i < 7; i++) {
        BoardSpaceTypeSet(mb7_StarMasuTbl[i], 1);
        SetBoardFeatureFlag(mb7_StarFlagTbl[i]);
    }
    if (_CheckFlag(FLAG_STAR_ROUND_DONE) != 0) {
        num = 7;
    } else {
        num = system->chosenStarSpaceIndex;
    }
    for (i = 0; i < num; i++) {
        BoardSpaceTypeSet(mb7_StarMasuTbl[system->starSpaces[i]], 6);
    }
    BoardSpaceTypeSet(mb7_StarMasuTbl[system->starSpaces[system->chosenStarSpaceIndex]], 5);
    ClearBoardFeatureFlag(mb7_StarFlagTbl[system->starSpaces[system->chosenStarSpaceIndex]]);
}

// Returns 1 for the space with the star, 2 for a space where it was before, or else 0.
s16 mb7_StarMasuCheck(s32 masuNo) {
    s32 i;
    s32 j;
    s16* masuTbl;
    GW_SYSTEM* system = &GwSystem;

    i = 0;

    masuTbl = mb7_StarMasuTbl;

    masuNo = (s16)masuNo;

    for (; i < 7; i++) {
        if (masuNo == masuTbl[i]) {
            if (i == system->starSpaces[system->chosenStarSpaceIndex]) {
                system->starFlagNo = mb7_StarFlagTbl[i];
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
void mb7_StarMarkProc(void) {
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
void mb7_GuideJump(MBGuide* guide) {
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
void mb7_NextStarProc(void) {
    MBGuide *work;
    BoardSpace *space;
    s32 message;
    GW_SYSTEM *system = &GwSystem;

    PlayMusic(0x2B);
    work = MBGuideCreate(mb7_GuideMotTbl);
    SetFadeInTypeAndTime(2, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    MBBackThreadPriSet();
    MBCameraScrollDivSet(3.0f);
    mb7_GuideJump(work);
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
    space = BoardSpaceGet(mb7_ToadMasuTbl[system->starSpaces[system->chosenStarSpaceIndex]]);
    MBCameraPos3DSet(&space->coords);
    MBCameraSpeedSet(5.0f);
    HuPrcSleep(5);
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    omAddPrcObj(mb7_StarMarkProc, 0x4800, 0, 0)->user_data = space;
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
void mb7_StartOvl(void) {
    GwSystem.curBoardIndex = 6;
    omInitObjMan(0xA, 0);
    omOvlGotoEx(0x35, 0, 0x92);
}

// Event 1: set up a new game on this board.
void mb7_SaveInitOvl(void) {
    omInitObjMan(10, 0);
    SetPlayerOntoChain(0, 0, 0);
    SetPlayerOntoChain(1, 0, 0);
    SetPlayerOntoChain(2, 0, 0);
    SetPlayerOntoChain(3, 0, 0);
    SetBoardFeatureFlag(FLAG_STAR_MOVES);
    mb7_StarOrderInit();
    GwCommon.boardWork[2] = 0;
    GwCommon.boardWork[4] = 0;
    omOvlReturnEx(1);
}

// Load the board, the players and all figures.
void mb7_BoardInit(void) {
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
    MBDInit(0x38, 0x4B, 0x40, 0);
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
        mb7_StarNext();
    }
    mb7_StarMasuInit();
    mb7_ToadInit();
    mb7_BowserInit();
    if (_CheckFlag(FLAG_ITEM_USE_KOOPA) == 0) {
        mb7_KoopaTroopaInit();
    }
    if (_CheckFlag(FLAG_ITEM_USE_BOO) == 0) {
        mb7_BooInit();
    }
    if (GwCommon.boardWork[2] != 0) {
        BoardSetSpaceTypeInChain(0xA, 1, 2);
    }
}

// Event 2: the board at the start of a turn.
void mb7_MainOvl(void) {
    PlayMusic(0xE);
    InitCameras(2);
    mb7_BoardInit();
    EventTableHydrate(mb7_MasuEventTbl);
    if (_CheckFlag(FLAG_ITEM_USE_KOOPA) == 0) {
        EventTableHydrate(mb7_KoopaTroopaEventTbl);
    }
    if (_CheckFlag(FLAG_ITEM_USE_BOO) == 0) {
        EventTableHydrate(mb7_BooEventTbl);
    }
    MBStart(0);
}

// Event 3: the turn goes on after another overlay.
void mb7_ReturnOvl(void) {
    InitCameras(1);
    mb7_BoardInit();
    MBStart(1);
}

// Make Bowser's model.
void mb7_BowserCreate(void) {
    Object *obj;

    if (mb7_BowserObj == NULL) {
        obj = MBModelCreate(0x3B, mb7_BowserMotTbl);
        MBModelTempAllocFree(obj);
        mb7_BowserObj = obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &BoardSpaceGet(0x41)->coords);
        MBMapFullIconAdd(7, obj, 0, 0);
    }
}

// Set up Bowser.
void mb7_BowserInit(void) {
    mb7_BowserObj = 0;
    mb7_BowserCreate();
}

// Make Koopa Troopa's model.
void mb7_KoopaTroopaCreate(void) {
    Object *obj;

    if (mb7_KoopaTroopaObj == NULL) {
        obj = MBModelCreate(0x39, NULL);
        MBModelTempAllocFree(obj);
        mb7_KoopaTroopaObj = obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &BoardSpaceGet(0x39)->coords);
        MBMapFullIconAdd(9, obj, 0, 3);
    }
}

// Set up Koopa Troopa.
void mb7_KoopaTroopaInit(void) {
    mb7_KoopaTroopaObj = 0;
    mb7_KoopaTroopaCreate();
}

// Make the Toad of a star space.
void mb7_ToadCreate(s16 no) {
    Object *obj;

    if (mb7_ToadObj[no] == NULL) {
        if (mb7_ToadBaseObj == NULL) {
            obj = MBModelCreate(0x3A, NULL);
            MBModelTempAllocFree(obj);
            mb7_ToadBaseObj = obj;
        } else {
            obj = MBModelParamCreate(mb7_ToadBaseObj);
        }
        obj->flags |= 2;
        mb7_ToadObj[no] = obj;
        MBModelCameraFace(obj);
        HuVecCopy3F(&obj->coords, &BoardSpaceGet(mb7_ToadPosMasuTbl[no])->coords);
        MBMapFullIconAdd(6, obj, mb7_ToadIconOfsTbl[no][0], mb7_ToadIconOfsTbl[no][1]);
    }
}

// Set up the Toads that are visible.
void mb7_ToadInit(void) {
    s32 i;

    mb7_ToadBaseObj = NULL;
    for (i = 0; i < 7; i++) {
        mb7_ToadObj[i] = NULL;
        if (_CheckFlag(mb7_ToadFlagTbl[i]) == 0) {
            mb7_ToadCreate(i);
        }
    }
}

// Make the Boo's model.
void mb7_BooCreate(void) {
    Object *obj;

    if (mb7_BooObj == NULL) {
        obj = MBModelCreate(0x6A, NULL);
        MBModelTempAllocFree(obj);
        mb7_BooObj = obj;
        obj->flags |= 2;
        HuVecCopyXYZ(&obj->xScale, 0.6f, 0.6f, 0.6f);
        obj->height = 100.0f;
        HuVecCopy3F(&obj->coords, &BoardSpaceGet(0x40)->coords);
        MBMapFullIconAdd(8, obj, -1, 0);
    }
}

// Set up the Boo.
void mb7_BooInit(void) {
    mb7_BooObj = 0;
    mb7_BooCreate();
}

// Show the help lines for the choice of a way.
void mb7_HelpWinOpen(void) {
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    mb7_HelpWin1 = MBHelpWinCreate(0, 0x92, 1);
    mb7_HelpWin2 = MBHelpWinCreate(1, 0xA0, 1);
    mb7_HelpWin3 = MBHelpWinCreate(3, 0xAE, 1);
    mb7_HelpWin4 = MBHelpWinCreate(11, 0xBC, 1);
    HuPrcSleep(3);
    mbPlayerBtnF = 1;
}

// Remove the help lines.
void mb7_HelpWinClose(void) {
    mbPlayerBtnF = 0;
    MBHelpWinKill(mb7_HelpWin1);
    MBHelpWinKill(mb7_HelpWin2);
    MBHelpWinKill(mb7_HelpWin3);
    MBHelpWinKill(mb7_HelpWin4);
}

// A player reaches the fork where a dice block decides the way, in its own overlay.
void mb7_DicePass(void) {
    GwCommon.boardWork[0] = 0;
    MBExitOvlSet(0x59, 0, 1);
    SetEventReturnFlag(1);
}

// After the dice block: boardWork[1] tells which way it is.
void mb7_DiceReturn(void) {

    if (GwCommon.boardWork[1] != 0) {
        SetNextChainAndSpace(-1, 7, 0);
    } else {
        SetNextChainAndSpace(-1, 6, 0);
    }
}

// A fork with a shortcut: with 10 coins the player can choose to try it, or else has to take the long way.
void mb7_ForkExec(MB7Fork *fork) {
    s16 win;
    MBArrowSel *arrow;
    s32 count;
    s32 sel;
    s32 i;

    SetPlayerAnimation(-1, -1, 2);
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    GwCommon.boardWork[1] = 0;
    GwCommon.boardWork[0] = fork->no;
    if (PlayerHasCoins(-1, 10) != 0) {
    mb7_HelpWinOpen();
    arrow = sMBArrowSelSpacesCreate(-1, fork->arrowTbl);
    MBArrowSelStart(arrow, -1, 0);
    if (PlayerIsCPU(-1) != 0) {
        count = RunDecisionTree(fork->comTree);
        for (i = 0; i < count; i++) {
            MBArrowSelMesgSend((s32) arrow, -2);
        }
        MBArrowSelMesgSend((s32) arrow, -4);
    }
    sel = DirectionPrompt((s32) arrow);
    MBArrowSelKill(arrow);
    mb7_HelpWinClose();
    if (sel == fork->shortcutSel) {
        MBExitOvlSet(0x5A, 0, 1);
        SetEventReturnFlag(1);
    } else if (sel != 0) {
        SetNextChainAndSpace(-1, fork->link1, fork->masu1);
    } else {
        SetNextChainAndSpace(-1, fork->link0, fork->masu0);
    }
    } else {
        win = CreateTextWindow(0x5E, 0x3C, 0xB, 2);
        LoadStringIntoWindow(win, (void *) 0x1F7, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, GetCurrentPlayerIndex());
        HideTextWindow(win);
        if (fork->shortcutSel == 0) {
            SetNextChainAndSpace(-1, fork->link1, fork->masu1);
        } else {
            SetNextChainAndSpace(-1, fork->link0, fork->masu0);
        }
    }
}

// After the dice block of a shortcut: boardWork[1] tells if the player may take it.
void mb7_ForkReturn(void *fork) {
    MB7Fork *forkP = fork;

    if (GwCommon.boardWork[1] != 0) {
        if (forkP->shortcutSel != 0) {
            SetNextChainAndSpace(-1, forkP->link1, forkP->masu1);
        } else {
            SetNextChainAndSpace(-1, forkP->link0, forkP->masu0);
        }
    } else {
        if (forkP->shortcutSel == 0) {
            SetNextChainAndSpace(-1, forkP->link1, forkP->masu1);
        } else {
            SetNextChainAndSpace(-1, forkP->link0, forkP->masu0);
        }
    }
}

// First shortcut.
void mb7_Fork1Proc(void) {
    mb7_ForkExec(&mb7_Fork1);
    EndProcess(NULL);
}

// First shortcut, after the dice block.
void mb7_Fork1Return(void) {
    mb7_ForkReturn(&mb7_Fork1);
}

// Second shortcut.
void mb7_Fork2Proc(void) {
    mb7_ForkExec(&mb7_Fork2);
    EndProcess(NULL);
}

// Second shortcut, after the dice block.
void mb7_Fork2Return(void) {
    mb7_ForkReturn(&mb7_Fork2);
}

// Third shortcut.
void mb7_Fork3Proc(void) {
    mb7_ForkExec(&mb7_Fork3);
    EndProcess(NULL);
}

// Third shortcut, after the dice block.
void mb7_Fork3Return(void) {
    mb7_ForkReturn(&mb7_Fork3);
}

// The way goes on at chain 3.
void mb7_Link3(void) {
    SetNextChainAndSpace(-1, 3, 0);
}

// The way goes on at chain 5.
void mb7_Link5(void) {
    SetNextChainAndSpace(-1, 5, 0);
}

// The way goes on at chain 8.
void mb7_Link8(void) {
    SetNextChainAndSpace(-1, 8, 0);
}

// A player reaches Bowser.
void mb7_BowserPass(void) {
    MBPlayerTurnMasu(-1, 8, 0x41);
    MBExitOvlDataSet(0x5B, 0, 3, 1);
}

// The screen flashes red once.
void mb7_RedFlashProc(void) {
    void *data = DataRead(0xA012A);
    s16 group;
    s16 anim;
    s16 i;

    group = SprCreate(1, 0);
    anim = SprAnimRead(data);
    SprAnimSet(group, 0, anim, 0);
    SprPrioSet(group, 0, 0x100);
    SprAttrSet(group, 0, 0x1000);
    SprPosSet(group, 0, 0xA0, 0x78);
    SprScaleSet(group, 0, 39.0f, 29.0f);
    DataClose(data);
    for (i = 0; i < 0x90; i += 4) {
        HuSprColorAlphaSet(group, 0, 0xFF, 0, 0, (u16) i);
        HuPrcVSleep();
    }
    for (i = 0x90; i > 0; i -= 4) {
        HuSprColorAlphaSet(group, 0, 0xFF, 0, 0, (u16) i);
        HuPrcVSleep();
    }
    SprAnimKill(anim);
    SprKill(group);
    EndProcess(NULL);
}

// View of the eruption: the volcano, two red flashes, blue spaces turn red, then back to Bowser.
void mb7_EruptionViewProc(void) {
    Process *process = HuPrcCurrentGet();
    f32 speedOld;

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    speedOld = MBCameraSpeedGet();
    MBCameraSpeedSet(2.0f);
    MBCameraFocusPosSet(&BoardSpaceGet(0x4F)->coords);
    do {
        HuPrcSleep(2);
    } while (MBCameraStopCheck() != 0);
    HuPrcChildLink(process, omAddPrcObj(mb7_RedFlashProc, 0x4800, 0, 0));
    HuPrcChildWatch();
    HuPrcChildLink(process, omAddPrcObj(mb7_RedFlashProc, 0x4800, 0, 0));
    HuPrcChildWatch();
    BoardSetSpaceTypeInChain(10, 1, 2);
    HuPrcSleep(60);
    MBCameraFocusPosSet(&BoardSpaceGet(0x41)->coords);
    do {
        HuPrcSleep(2);
    } while (MBCameraStopCheck() != 0);
    MBCameraSpeedSet(speedOld);
    EndProcess(NULL);
}

// A piece of rock falls onto a space.
void mb7_RockProc(void) {
    MB7Rock *work = HuPrcCurrentGet()->user_data;
    Object *obj = MBModelParamCreate(mb7_RockBaseObj);

    HuVecCopyXYZ(&obj->xScale, work->scale, work->scale, work->scale);
    HuVecCopy3F(&obj->coords, &work->space->coords);
    obj->height = 1400.0f;
    while (TRUE) {
        HuPrcVSleep();
        obj->coords.x += work->speedX;
        obj->height -= 100.0f;
        if (obj->height <= 0.0f) {
            obj->height = 0.0f;
            break;
        }
    }
    MBModelKill(obj);
    EndProcess(NULL);
}

// Rocks fall onto the 14 spaces of chain 9, twice.
void mb7_RockCreateProc(void) {
    s32 seNo = 0;
    s32 i;
    s32 j;

    mb7_RockBaseObj = MBModelCreate(0x4F, NULL);
    HuPrcSleep(40);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 14; j++) {
            switch (seNo) {
                case 0:
                    PlaySound(0xEB);
                    seNo++;
                    break;
                case 1:
                    PlaySound(0xEC);
                    seNo++;
                    break;
                case 2:
                    PlaySound(0xED);
                    seNo = 0;
                    break;
            }
            mb7_RockTbl[j].space = BoardSpaceGet(GetAbsSpaceIndexFromChainSpaceIndex(9, j));
            omAddPrcObj(mb7_RockProc, 0x4800, 0, 0)->user_data = &mb7_RockTbl[j];
            HuPrcSleep(6);
        }
    }
    MBModelKill(mb7_RockBaseObj);
    EndProcess(NULL);
}

void MBCameraFocusModeSet(s16 arg0);
void MBMusicFadeUp(void);
struct MBVibrateWork* MBPlayerVibrateObjCreate(s16 playerNo, s16 vibrateStrength, s32 sleepTime);
void MBPlayerVibrateObjKill(struct MBVibrateWork* work);

// The volcano erupts. For two turns of this player all blue spaces are red.
void mb7_EruptionExec(void) {
    s32 vibrate0;
    s32 vibrate1;
    s32 vibrate2;
    s32 vibrate3;
    Vec3f *bowserPos;
    Object *model;
    s16 win;

    InitFadeOut(4, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    MBCameraFocusModeSet(2);
    bowserPos = &BoardSpaceGet(0x41)->coords;
    MBCameraFocusPosSet(bowserPos);
    MBCameraViewSnap(bowserPos);
    SetFadeInTypeAndTime(4, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    MBMusicFadeDown();
    omAddPrcObj(mb7_EruptionViewProc, 0x4800, 0, 0);
    omAddPrcObj(mb7_RockCreateProc, 0x4800, 0, 0);
    PlaySound(0xE8);
    PlaySound(0xEE);
    vibrate0 = MBPlayerVibrateObjCreate(0, 4, 30);
    vibrate1 = MBPlayerVibrateObjCreate(1, 4, 30);
    vibrate2 = MBPlayerVibrateObjCreate(2, 4, 30);
    vibrate3 = MBPlayerVibrateObjCreate(3, 4, 30);
    model = MBModelCreate(0x56, NULL);
    HuVecCopy3F(&model->coords, &BoardSpaceGet(0x4F)->coords);
    MBMotionSet(mb7_BowserObj, 0, 0);
    HuPrcSleep(10);
    while (!(MBMotionCheck(mb7_BowserObj) & 1)) {
        HuPrcVSleep();
    }
    MBMotionSet(mb7_BowserObj, -1, 2);
    HuPrcSleep(300);
    MBModelKill(model);
    MBPlayerVibrateObjKill(vibrate0);
    MBPlayerVibrateObjKill(vibrate1);
    MBPlayerVibrateObjKill(vibrate2);
    MBPlayerVibrateObjKill(vibrate3);
    win = CreateTextWindow(70, 120, 15, 2);
    LoadStringIntoWindow(win, (void *) 0x1ED, -1, -1);
    HuWinMesSpeedSet(win, 0);
    ShowTextWindow(win);
    sMBWinInputExec(win, GwSystem.curPlayerIndex);
    HideTextWindow(win);
    GwCommon.boardWork[3] = GetCurrentPlayerIndex();
    GwCommon.boardWork[2] = 2;
    MBMusicFadeUp();
    InitFadeOut(4, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    MBCameraFocusModeSet(1);
    MBCameraViewSnap(NULL);
    SetFadeInTypeAndTime(4, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(15);
}

// Happening space: the eruption, or only a message if one is still going on.
void mb7_EruptionStop(void) {
    s16 win;

    if (GwCommon.boardWork[2] != 0) {
        while (MBCameraStopCheck() != 0) {
            HuPrcVSleep();
        }
        HuPrcVSleep();
        win = CreateTextWindow(0x50, 0x40, 0xD, 1);
        LoadStringIntoWindow(win, (void *)0x1EC, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, GetCurrentPlayerIndex());
        HideTextWindow(win);
    } else {
        mb7_EruptionExec();
    }
    EndProcess(NULL);
}

// The way goes on at chain 0, second space.
void mb7_Link0Masu1(void) {
    SetNextChainAndSpace(-1, 0, 1);
}

// Koopa Troopa gives 10 coins, in the last five turns 20.
void mb7_KoopaTroopaCoin(void) {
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
void mb7_KoopaTroopaPass(void) {
    GwCommon.boardWork[0x1F] = GwCommon.boardWork[0x1F] + 1;
    if ((_CheckFlag(FLAG_LAST_TURNS) == 0) && ((((GwCommon.boardWork[0x1F] % 10) << 0x10) == 0) || (_CheckFlag(FLAG_KOOPA_BONUS_GIVEN) == 0))) {
        if (_CheckFlag(FLAG_KOOPA_BONUS_GIVEN) != 0) {
            MBPlayerVibrate(-1, 1);
        }
        SetBoardFeatureFlag(FLAG_KOOPA_BONUS_GIVEN);
        MBExitOvlSet(0x5F, 0, 1);
        return;
    }
    mb7_KoopaTroopaCoin();
}

// A player passes Koopa Troopa at the start.
void mb7_KoopaTroopaProc(void) {
    MBPlayerTurnMasu(-1, 8, 0x39);
    mb7_KoopaTroopaPass();
    EndProcess(NULL);
}

// A player reaches the Boo.
void mb7_BooPass(void) {
    MBPlayerTurnMasu(-1, 8, 0x40);
    MBExitOvlSet(0x65, 0, 1);
}

// A player reaches a star space. With the star on it, the overlay for buying it starts.
void mb7_StarMasuPass(void) {
    if (mb7_StarMasuCheck(GetCurrentSpaceIndex()) == 1) {
        MBExitOvlSet(0x44, 0, 2);
        MBPlayerTurnMasu(-1, 8, mb7_ToadMasuGet());
    }
}

// A player stops where the star was before: Chance Time for everyone against the player.
void mb7_StarMasuStop(void) {
    GW_PLAYER* player;
    s32 i;

    if (mb7_StarMasuCheck(GetCurrentSpaceIndex()) == 2) {
        for (i = 0; i < 4; i++) {
            player = GetPlayerStruct(i);
            player->group = i != GetCurrentPlayerIndex();
        }
        MBExitOvlDataSet(1, 0, 5, 1);
    }
}

// Counts the turns of the player who caused the eruption. After the last one the spaces turn blue again.
void mb7_EruptionCount(void) {
    s16 left;

    if ((GwCommon.boardWork[2] != 0) && (GwCommon.boardWork[3] == GetCurrentPlayerIndex())) {
        left = GwCommon.boardWork[2] - 1;
        GwCommon.boardWork[2] = left;
        if ((left << 0x10) == 0) {
            BoardSetSpaceTypeInChain(0xA, 2, 1);
            GwCommon.boardWork[4] = 1;
        }
    }
}

// Message that the eruption is over.
void mb7_EruptionEndMes(void) {
    s16 win;

    if (GwCommon.boardWork[4] != 0) {
        GwCommon.boardWork[4] = 0;
        win = CreateTextWindow(0x3C, 0x5A, 0x12, 2);
        LoadStringIntoWindow(win, (void *)0x1EB, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, GetCurrentPlayerIndex());
        HideTextWindow(win);
    }
    EndProcess(NULL);
}

// Event 4: show the next star.
void mb7_NextStarOvl(void) {
    InitCameras(2);
    CameraScissorSet(1, &mb7_NextStarScissor);
    mb7_BoardInit();
    MBStart(2);
    omAddPrcObj(mb7_NextStarProc, 0x1005, 0, 0);
}
