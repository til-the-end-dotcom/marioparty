// DK's Jungle Adventure (first board): the star, the Whomps, the coin gates and the boulder.

#include "engine/process.h"
#include "dkJungleAdventure.h"
#include "2418D0.h"

// bss
struct Object *mb1_BowserObj;
struct Object *mb1_KoopaTroopaObj;

void mb1_BoardInit(void);
void mb1_WhompInit(void);
void mb1_BooInit(void);
void mb1_GateInit(void);
void mb1_ToadInit(void);
void mb1_KoopaTroopaInit(void);
void mb1_BowserInit(void);
void mb1_MainOvl(void);
extern Object *mb1_ToadBaseObj;
extern Object *mb1_ToadObj[];
void mb1_WhompCreate(s16 no);
void mb1_BooCreate(s16 no);
void mb1_GateCreate(s16 no);
extern s16 mbPlayerBtnF;
extern s32 mb1_HelpWin1;
extern s32 mb1_HelpWin2;
extern s32 mb1_HelpWin3;
extern s32 mb1_HelpWin4;
extern Object *mb1_BoulderObj;
void MBCameraFocusModeSet(s16 arg0);
s16 MBCameraFocusModeGet(void);
void mb1_BoulderViewStart(void);
void mb1_BoulderViewEnd(void);

void mb1_GateCloseProc(void);

s32 MBPlayerVibrateObjCreate(s16 playerNo, s16 vibrateStrength, s32 sleepTime);
void MBPlayerVibrateObjKill(s32);
void mb1_GateOpenProc(void);
void sMBWinInputExec(s32 winId, s32 playerNo);
void mb1_KoopaTroopaCoin(void);
void mb1_KoopaTroopaPass(void);

f32 MBCameraSpeedGet(void);
f32 MBCameraScrollDivGet(void);
void MBModelDirMasuSet(Object *, s16);
void MBMusicFadeUp(void);
void mb1_WhompMoveProc(void);
s16 BoardGetChainLength(u16);

void mb1_Whomp1Proc(void);
void mb1_Whomp1Link(void);
void mb1_Whomp2Proc(void);
void mb1_Whomp2Link(void);
void mb1_Whomp3Proc(void);
void mb1_Whomp3Link(void);
void mb1_WhompMove(void);
void mb1_BoulderProc(void);
void mb1_Gate1Proc(void);
void mb1_Gate2Proc(void);
void mb1_Link9Masu1(void);
void mb1_Link2(void);
void mb1_Link4(void);
void mb1_Link9(void);
void mb1_Link7(void);
void mb1_Link0(void);
void mb1_KoopaTroopaProc(void);
void mb1_StarMasuPass(void);
void mb1_StarMasuStop(void);
void mb1_BooPass(void);
void mb1_BowserPass(void);

Vec4f mb1_NextStarScissor = { 0.0f, 0.0f, 320.0f, 240.0f };
s16 mb1_StarOrderTbl[] = { 3, 5, 6, 0, 1, 2, 4 };
s16 mb1_StarOrderMinTbl[] = { 0, 0, 0, 1, 1, 1, 3 };
s16 mb1_StarFlagTbl[] = { 70, 71, 72, 73, 74, 75, 76 };
s16 mb1_StarMasuTbl[] = { 119, 128, 127, 132, 131, 117, 118 };
s16 mb1_ToadMasuTbl[] = { 97, 110, 109, 114, 113, 95, 96 };
s16 mb1_GuideMotTbl[] = { 0, 1, 7, 3 };
s16 mb1_ToadPosMasuTbl[] = { 97, 110, 109, 114, 113, 95, 96 };
s16 mb1_ToadFlagTbl[] = { 70, 71, 72, 73, 74, 75, 76 };

struct D_800F9948_tuple mb1_ToadIconOfsTbl[] = {
    { 6, 0 },
    { 0, -3 },
    { 0, -8 },
    { -3, 0 },
    { -2, 0 },
    { -2, 0 },
    { -3, 0 }
};

s16 mb1_WhompWorkNoTbl[] = { 0, 1, 2 };
s16 mb1_WhompMasuTbl[] = { 104, 102, 103 };
s16 mb1_WhompMasuTbl2[] = { 101, 108, 94 };
s16 mb1_WhompLookMasuTbl[] = { 116, 126, 133 };
s32 mb1_WhompMotTbl[] = { 1, 104 };
s16 mb1_BooMasuTbl[] = { 111, 98 };
s16 mb1_GateMasuTbl[] = { 100, 99 };
s16 mb1_GateLookMasuTbl[] = { 122, 123 };

DecisionTreeNonLeafNode mb1_Whomp1ComTree_1[] = {
    { 3, { 0x3F }, { 0x1503C } },
    { 0, { 0 }, { 0x11E32 } }
};

DecisionTreeNonLeafNode mb1_Whomp1ComTree_2[] = {
    { 1, { 40 }, { 0x16450 } },
    { 1, { 30 }, { 0x15F46 } },
    { 1, { 20 }, { (u32) mb1_Whomp1ComTree_1 } },
    { 3, { 0x3F }, { 0x14632 } },
    { 0, { 0 }, { 0x11E28 } }
};

DecisionTreeNonLeafNode mb1_Whomp1ComTree_3[] = {
    { 3, { 0x1F }, { 0x1503C } },
    { 0, { 0 }, { 0x12832 } }
};

DecisionTreeNonLeafNode mb1_Whomp1ComTree_4[] = {
    { 1, { 40 }, { 0x1645A } },
    { 1, { 30 }, { 0x15F50 } },
    { 1, { 20 }, { (u32) mb1_Whomp1ComTree_3 } },
    { 3, { 0x1F }, { 0x14632 } },
    { 0, { 0 }, { 0x11E32 } }
};

DecisionTreeNonLeafNode mb1_Whomp1ComTree_5[] = {
    { 2, { 1 }, { 0x6450 } },
    { 2, { 2 }, { (u32) mb1_Whomp1ComTree_2 } },
    { 2, { 4 }, { (u32) mb1_Whomp1ComTree_4 } },
    { 1, { 20 }, { 0x15F46 } },
    { 0, { 0 }, { 0x1503C } }
};

DecisionTreeNonLeafNode mb1_Whomp1ComTree_6[] = {
    { 3, { 0xF }, { 0x5F50 } },
    { 0, { 0 }, { 0x3C3C } }
};

DecisionTreeNonLeafNode mb1_Whomp1ComTree_7[] = {
    { 3, { 0xF }, { 0x4646 } },
    { 0, { 0 }, { 0x1428 } }
};

DecisionTreeNonLeafNode mb1_Whomp1ComTree_8[] = {
    { 2, { 0x7E }, { 0x1645A } },
    { 1, { 30 }, { 0x5F50 } },
    { 1, { 20 }, { (u32) mb1_Whomp1ComTree_6 } },
    { 0, { 0 }, { (u32) mb1_Whomp1ComTree_7 } }
};

DecisionTreeNonLeafNode mb1_Whomp1ComTree[] = {
    { 4, { 0x10000 }, { (u32) mb1_Whomp1ComTree_5 } },
    { 0, { 0 }, { (u32) mb1_Whomp1ComTree_8 } }
};

DecisionTreeNonLeafNode mb1_Whomp2ComTree_1[] = {
    { 3, { 0x18 }, { 0x1141E } },
    { 0, { 0 }, { 0x16450 } }
};

DecisionTreeNonLeafNode mb1_Whomp2ComTree_2[] = {
    { 1, { 30 }, { (u32) mb1_Whomp2ComTree_1 } },
    { 3, { 7 }, { 0x15F50 } },
    { 0, { 0 }, { 0x11E28 } }
};

DecisionTreeNonLeafNode mb1_Whomp2ComTree_3[] = {
    { 3, { 0x118 }, { 0x13232 } },
    { 0, { 0 }, { 0x10028 } }
};

DecisionTreeNonLeafNode mb1_Whomp2ComTree_4[] = {
    { 2, { 4 }, { (u32) mb1_Whomp2ComTree_2 } },
    { 2, { 2 }, { 0x6450 } },
    { 2, { 1 }, { (u32) mb1_Whomp2ComTree_3 } },
    { 3, { 0x200 }, { 0x1463C } },
    { 0, { 0 }, { 0x10028 } }
};

DecisionTreeNonLeafNode mb1_Whomp2ComTree_5[] = {
    { 3, { 7 }, { 0x16450 } },
    { 3, { 7 }, { 0x11432 } },
    { 0, { 0 }, { 0x16450 } }
};

DecisionTreeNonLeafNode mb1_Whomp2ComTree_6[] = {
    { 1, { 20 }, { (u32) mb1_Whomp2ComTree_5 } },
    { 3, { 7 }, { 0x16450 } },
    { 3, { 7 }, { 0x11432 } },
    { 0, { 0 }, { 0x12846 } }
};

DecisionTreeNonLeafNode mb1_Whomp2ComTree_7[] = {
    { 3, { 0xF }, { 0x6446 } },
    { 0, { 0 }, { 0x283C } }
};

DecisionTreeNonLeafNode mb1_Whomp2ComTree_8[] = {
    { 1, { 30 }, { 0x6450 } },
    { 1, { 20 }, { (u32) mb1_Whomp2ComTree_7 } },
    { 3, { 0xF }, { 0x5A46 } },
    { 0, { 0 }, { 0x1E32 } }
};

DecisionTreeNonLeafNode mb1_Whomp2ComTree_9[] = {
    { 3, { 0x1FF }, { 0x514 } },
    { 0, { 0 }, { 0x3232 } }
};

DecisionTreeNonLeafNode mb1_Whomp2ComTree_10[] = {
    { 2, { 4 }, { (u32) mb1_Whomp2ComTree_6 } },
    { 2, { 2 }, { (u32) mb1_Whomp2ComTree_8 } },
    { 2, { 1 }, { (u32) mb1_Whomp2ComTree_9 } },
    { 3, { 0x118 }, { 0x5046 } },
    { 0, { 0 }, { 0x514 } }
};

DecisionTreeNonLeafNode mb1_Whomp2ComTree[] = {
    { 4, { 0x110000 }, { (u32) mb1_Whomp2ComTree_4 } },
    { 0, { 0 }, { (u32) mb1_Whomp2ComTree_10 } }
};

DecisionTreeNonLeafNode mb1_Whomp3ComTree_1[] = {
    { 3, { 0x7F }, { 0x16450 } },
    { 0, { 0 }, { 0x11E32 } }
};

DecisionTreeNonLeafNode mb1_Whomp3ComTree_2[] = {
    { 1, { 30 }, { 0x16450 } },
    { 1, { 20 }, { (u32) mb1_Whomp3ComTree_1 } },
    { 3, { 0x7F }, { 0x16450 } },
    { 0, { 0 }, { 0x11428 } }
};

DecisionTreeNonLeafNode mb1_Whomp3ComTree_3[] = {
    { 2, { 0x20 }, { 0x5F50 } },
    { 2, { 0x40 }, { (u32) mb1_Whomp3ComTree_2 } },
    { 1, { 55 }, { 0x1463C } },
    { 1, { 30 }, { 0x13228 } },
    { 0, { 0 }, { 0x1141E } }
};

DecisionTreeNonLeafNode mb1_Whomp3ComTree_4[] = {
    { 3, { 3 }, { 0x6450 } },
    { 0, { 0 }, { 0x1428 } }
};

DecisionTreeNonLeafNode mb1_Whomp3ComTree_5[] = {
    { 1, { 30 }, { 0x6450 } },
    { 1, { 20 }, { (u32) mb1_Whomp3ComTree_4 } },
    { 3, { 3 }, { 0x5F50 } },
    { 0, { 0 }, { 0xA1E } }
};

DecisionTreeNonLeafNode mb1_Whomp3ComTree_6[] = {
    { 2, { 0x20 }, { (u32) mb1_Whomp3ComTree_5 } },
    { 2, { 0x40 }, { 0x15F50 } },
    { 0, { 0 }, { 0x1428 } }
};

DecisionTreeNonLeafNode mb1_Whomp3ComTree[] = {
    { 4, { 0x200000 }, { (u32) mb1_Whomp3ComTree_3 } },
    { 0, { 0 }, { (u32) mb1_Whomp3ComTree_6 } }
};

DecisionTreeNonLeafNode mb1_Gate1ComTree_1[] = {
    { 3, { 4 }, { 0x2832 } },
    { 0, { 0 }, { 0x5A46 } }
};

DecisionTreeNonLeafNode mb1_Gate1ComTree_2[] = {
    { 5, { 1 }, { 0x5032 } },
    { 5, { 6 }, { 0x3232 } },
    { 0, { 0 }, { 0x1E28 } }
};

DecisionTreeNonLeafNode mb1_Gate1ComTree_3[] = {
    { 5, { 1 }, { 0x1E28 } },
    { 5, { 6 }, { 0x463C } },
    { 0, { 0 }, { 0x5046 } }
};

DecisionTreeNonLeafNode mb1_Gate1ComTree_4[] = {
    { 3, { 0x10 }, { (u32) mb1_Gate1ComTree_2 } },
    { 3, { 0x80 }, { (u32) mb1_Gate1ComTree_3 } },
    { 5, { 1 }, { 0x1E28 } },
    { 5, { 6 }, { 0x3C32 } },
    { 0, { 0 }, { 0x5A46 } }
};

DecisionTreeNonLeafNode mb1_Gate1ComTree[] = {
    { 2, { 0x16 }, { (u32) mb1_Gate1ComTree_1 } },
    { 2, { 0x68 }, { (u32) mb1_Gate1ComTree_4 } },
    { 0, { 0 }, { 0x6450 } }
};

DecisionTreeNonLeafNode mb1_Gate2ComTree_1[] = {
    { 5, { 1 }, { 0x3C32 } },
    { 5, { 6 }, { 0x1428 } },
    { 0, { 0 }, { 0x514 } }
};

DecisionTreeNonLeafNode mb1_Gate2ComTree_2[] = {
    { 3, { 0x30 }, { (u32) mb1_Gate2ComTree_1 } },
    { 0, { 0 }, { 0x6450 } }
};

DecisionTreeNonLeafNode mb1_Gate2ComTree_3[] = {
    { 5, { 1 }, { 0x2832 } },
    { 5, { 6 }, { 0x1428 } },
    { 0, { 0 }, { 0x514 } }
};

DecisionTreeNonLeafNode mb1_Gate2ComTree_4[] = {
    { 1, { 30 }, { (u32) mb1_Gate2ComTree_2 } },
    { 3, { 0x4F }, { 0x5A46 } },
    { 3, { 0x30 }, { (u32) mb1_Gate2ComTree_3 } },
    { 5, { 1 }, { 0x1E32 } },
    { 5, { 6 }, { 0xA1E } },
    { 0, { 0 }, { 0x14 } }
};

DecisionTreeNonLeafNode mb1_Gate2ComTree_5[] = {
    { 3, { 0x3F0 }, { 0x1E32 } },
    { 0, { 0 }, { 0x1428 } }
};

DecisionTreeNonLeafNode mb1_Gate2ComTree_6[] = {
    { 1, { 30 }, { (u32) mb1_Gate2ComTree_5 } },
    { 3, { 0x3F0 }, { 0x1428 } },
    { 0, { 0 }, { 0xA1E } }
};

DecisionTreeNonLeafNode mb1_Gate2ComTree[] = {
    { 2, { 0x10 }, { (u32) mb1_Gate2ComTree_4 } },
    { 2, { 7 }, { (u32) mb1_Gate2ComTree_6 } },
    { 0, { 0 }, { 0x14 } }
};

s16 mb1_Whomp1ArrowTbl[] = { 72, 69, -1 };

EventListEntry mb1_Whomp1EventList[] = {
    { 1, 2, mb1_Whomp1Proc },
    { 2, 1, mb1_Whomp1Link },
    { 0, 0, NULL }
};

s16 mb1_Whomp2ArrowTbl[] = { 66, 56, -1 };

EventListEntry mb1_Whomp2EventList[] = {
    { 1, 2, mb1_Whomp2Proc },
    { 2, 1, mb1_Whomp2Link },
    { 0, 0, NULL }
};

s16 mb1_Whomp3ArrowTbl[] = { 26, 37, -1 };

EventListEntry mb1_Whomp3EventList[] = {
    { 1, 2, mb1_Whomp3Proc },
    { 2, 1, mb1_Whomp3Link },
    { 0, 0, NULL }
};

EventListEntry mb1_WhompMoveEventList[] = {
    { 1, 2, mb1_WhompMove },
    { 0, 0, NULL }
};

s16 mb1_BoulderMasuTbl[] = { 1, 2, 3, 4, 5, 6, 7, -1 };

EventListEntry mb1_BoulderEventList[] = {
    { 3, 2, mb1_BoulderProc },
    { 0, 0, NULL }
};

s16 mb1_Gate1ArrowTbl[] = { 77, 87, -1 };

EventListEntry mb1_Gate1EventList[] = {
    { 1, 2, mb1_Gate1Proc },
    { 0, 0, NULL }
};

s16 mb1_Gate2ArrowTbl[] = { 42, 46, -1 };

EventListEntry mb1_Gate2EventList[] = {
    { 1, 2, mb1_Gate2Proc },
    { 0, 0, NULL }
};

EventListEntry mb1_Link9Masu1EventList[] = {
    { 1, 1, mb1_Link9Masu1 },
    { 0, 0, NULL }
};

EventListEntry mb1_Link2EventList[] = {
    { 1, 1, mb1_Link2 },
    { 0, 0, NULL }
};

EventListEntry mb1_Link4EventList[] = {
    { 1, 1, mb1_Link4 },
    { 0, 0, NULL }
};

EventListEntry mb1_Link9EventList[] = {
    { 1, 1, mb1_Link9 },
    { 0, 0, NULL }
};

EventListEntry mb1_Link7EventList[] = {
    { 1, 1, mb1_Link7 },
    { 0, 0, NULL }
};

EventListEntry mb1_Link0EventList[] = {
    { 1, 1, mb1_Link0 },
    { 0, 0, NULL }
};

EventListEntry mb1_Link0EventList2[] = {
    { 1, 1, mb1_Link0 },
    { 1, 2, mb1_KoopaTroopaProc },
    { 0, 0, NULL }
};

EventListEntry mb1_StarMasuPassEventList[] = {
    { 1, 1, mb1_StarMasuPass },
    { 3, 1, mb1_StarMasuStop },
    { 0, 0, NULL }
};

EventListEntry mb1_BooPassEventList[] = {
    { 1, 1, mb1_BooPass },
    { 0, 0, NULL }
};

EventListEntry mb1_BowserPassEventList[] = {
    { 1, 1, mb1_BowserPass },
    { 0, 0, NULL }
};

EventTableEntry mb1_MasuEventTbl[] = {
    { 119, mb1_StarMasuPassEventList },
    { 128, mb1_StarMasuPassEventList },
    { 127, mb1_StarMasuPassEventList },
    { 132, mb1_StarMasuPassEventList },
    { 131, mb1_StarMasuPassEventList },
    { 117, mb1_StarMasuPassEventList },
    { 118, mb1_StarMasuPassEventList },
    { 116, mb1_Whomp1EventList },
    { 69, mb1_WhompMoveEventList },
    { 72, mb1_WhompMoveEventList },
    { 56, mb1_WhompMoveEventList },
    { 66, mb1_WhompMoveEventList },
    { 26, mb1_WhompMoveEventList },
    { 37, mb1_WhompMoveEventList },
    { 126, mb1_Whomp2EventList },
    { 133, mb1_Whomp3EventList },
    { 122, mb1_Gate1EventList },
    { 123, mb1_Gate2EventList },
    { 47, mb1_BoulderEventList },
    { 51, mb1_BoulderEventList },
    { 53, mb1_BoulderEventList },
    { 34, mb1_BoulderEventList },
    { 33, mb1_BoulderEventList },
    { 89, mb1_BoulderEventList },
    { 22, mb1_BoulderEventList },
    { 13, mb1_BoulderEventList },
    { 12, mb1_BoulderEventList },
    { 121, mb1_Link0EventList },
    { 86, mb1_Link2EventList },
    { 91, mb1_Link9Masu1EventList },
    { 52, mb1_Link2EventList },
    { 58, mb1_Link4EventList },
    { 48, mb1_Link4EventList },
    { 9, mb1_Link7EventList },
    { 21, mb1_Link7EventList },
    { 84, mb1_Link9EventList },
    { 28, mb1_Link9EventList },
    { -1, NULL }
};

EventTableEntry mb1_KoopaTroopaEventTbl[] = { { 121, mb1_Link0EventList2 }, { -1, NULL } };

EventTableEntry mb1_BooEventTbl[] = {
    { 129, mb1_BooPassEventList },
    { 10, mb1_BooPassEventList },
    { -1, NULL }
};

EventTableEntry mb1_BowserEventTbl[] = { { 130, mb1_BowserPassEventList }, { -1, NULL } };

// Space next to the current star, where Toad stands.
s16 mb1_ToadMasuGet(void) {
    return mb1_ToadMasuTbl[GwSystem.starSpaces[GwSystem.chosenStarSpaceIndex]];
}

// Shuffle the order of the star spaces. The table says how early each one may come.
void mb1_StarOrderInit(void) {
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

        if (no1 < mb1_StarOrderMinTbl[no2]) {
            continue;
        }

        if (no2 < mb1_StarOrderMinTbl[no1]) {
            continue;
        }

        temp = mb1_StarOrderTbl[no1];
        mb1_StarOrderTbl[no1] = mb1_StarOrderTbl[no2];
        mb1_StarOrderTbl[no2] = temp;

        temp = mb1_StarOrderMinTbl[no1];
        mb1_StarOrderMinTbl[no1] = mb1_StarOrderMinTbl[no2];
        mb1_StarOrderMinTbl[no2] = temp;
    }

    for (i = 0; i < DK_STAR_COUNT; i++) {
        system->starSpaces[i] = mb1_StarOrderTbl[i];
    }
}

// Go to the next star space. After the last one the order is shuffled again, and the same space never comes twice in a row.
void mb1_StarNext(void) {
    s32 lastStar;
    GW_SYSTEM* system;

    system = &GwSystem;

    if (++system->chosenStarSpaceIndex < DK_STAR_COUNT) {
        return;
    }

    lastStar = system->starSpaces[6];
    system->chosenStarSpaceIndex = 0;

    SetBoardFeatureFlag(FLAG_STAR_ROUND_DONE);
    mb1_StarOrderInit();

    if (lastStar != system->starSpaces[0]) {
        return;
    }

    lastStar = system->starSpaces[0];
    system->starSpaces[0] = system->starSpaces[6];
    system->starSpaces[6] = lastStar;
}

// Mark the star space and the spaces where the star was before.
void mb1_StarMasuInit(void) {
    s32 num, i;
    GW_SYSTEM* system = &GwSystem;

    for (i = 0; i < DK_STAR_COUNT; i++) {
        BoardSpaceTypeSet(mb1_StarMasuTbl[i], 1);
        SetBoardFeatureFlag(mb1_StarFlagTbl[i]);
    }

    if (_CheckFlag(FLAG_STAR_ROUND_DONE)) {
        num = DK_STAR_COUNT;
    } else {
        num = system->chosenStarSpaceIndex;
    }

    for (i = 0; i < num; i++) {
        BoardSpaceTypeSet(mb1_StarMasuTbl[system->starSpaces[i]], 6);
    }

    BoardSpaceTypeSet(mb1_StarMasuTbl[system->starSpaces[system->chosenStarSpaceIndex]], 5);

    ClearBoardFeatureFlag(mb1_StarFlagTbl[system->starSpaces[system->chosenStarSpaceIndex]]);
}

// Returns 1 for the space with the star, 2 for a space where it was before, or else 0.
s16 mb1_StarMasuCheck(s32 masuNo) {
    s32 i;
    s32 j;
    s16* masuTbl;
    GW_SYSTEM* system = &GwSystem;

    i = 0;

    masuTbl = mb1_StarMasuTbl;

    // This feels a bit odd, but the match was difficult.
    masuNo = (s16)masuNo;

    for (; i < DK_STAR_COUNT; i++) {
        if (masuNo == masuTbl[i]) {
            if (i == system->starSpaces[system->chosenStarSpaceIndex]) {
                system->starFlagNo = mb1_StarFlagTbl[i];
                return 1;
            }

            if (_CheckFlag(FLAG_STAR_ROUND_DONE)) {
                masuNo = DK_STAR_COUNT;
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
void mb1_StarMarkProc(void) {
    BoardSpace* space;
    Object* obj;
    HmfModel *model;
    void *trail;
    s32 i;
    f32 scale;
    f32 rotY;
    f32 rotStep;

    space = (HuPrcCurrentGet())->user_data;

    PlaySound(109);
    obj = MBModelCreate(64, NULL);
    obj->flags |= 4;
    MBModelCameraFace(obj);
    HuVecCopy3F(&obj->coords, &space->coords);

    obj->height = 500.0f;

    trail = MBTrailCreate(obj, 0);

    scale = 0.0f;
    for (i = 0; i < 6; i++) {
        HuVecCopyXYZ(&obj->xScale, scale, scale, scale);
        scale += 0.4f;
        HuPrcVSleep();
    }

    for (i = 0; i < 3; i++) {
        HuVecCopyXYZ(&obj->xScale, scale, scale, scale);
        scale -= 0.4f;
        HuPrcVSleep();
    }

    HuPrcSleep(30);
    PlaySound(68);

    rotY = 0.0f;
    rotStep = 20.0f;
    while (TRUE) {
        model = &HmfModelData[*obj->omObj1->model];
        HuMtxRotYF(&model->mtx, rotY);
        scale -= 0.02f;

        rotY += rotStep;
        if (scale < 0) {
            break;
        }

        HuVecCopyXYZ(&obj->xScale, scale, scale, scale);
        obj->height -= 6.0f;
        HuPrcVSleep();
    }

    MBTrailStop(trail);
    HuPrcSleep(30);
    MBModelKill(obj);
    EndProcess(NULL);
}

// Lets the guide jump once.
void mb1_GuideJump(MBGuide* guide) {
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
void mb1_NextStarProc(void) {
    GW_SYSTEM* system;
    MBGuide *guide;
    BoardSpace* space;
    Process* process;
    s32 mesNo;

    system = &GwSystem;

    PlayMusic(43);
    guide = MBGuideCreate(mb1_GuideMotTbl);
    SetFadeInTypeAndTime(2, 16);

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    MBBackThreadPriSet();
    MBCameraScrollDivSet(3.0f);
    mb1_GuideJump(guide);

    if (system->chosenStarSpaceIndex == 0 && !_CheckFlag(FLAG_STAR_ROUND_DONE)) {
        mesNo = 1256;
    } else {
        mesNo = 1258;
    }

    LoadStringIntoWindow(guide->winId, (void*)mesNo, -1, -1);
    HuWinStyledOpen(guide->winId, 1);
    PlaySound(1125);
    WaitForTextConfirmation(guide->winId);
    HuWinStyledClose(guide->winId, 1);
    HuWinMesClear(guide->winId);

    space = BoardSpaceGet(mb1_ToadMasuTbl[system->starSpaces[system->chosenStarSpaceIndex]]);
    MBCameraPos3DSet(&space->coords);
    MBCameraSpeedSet(5.0f);
    HuPrcSleep(5);

    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }

    HuPrcSleep(5);

    process = omAddPrcObj(&mb1_StarMarkProc, 18432, 0, 0);
    process->user_data = space;

    HuPrcSleep(30);

    if (system->chosenStarSpaceIndex == 0 && !_CheckFlag(FLAG_STAR_ROUND_DONE)) {
        mesNo = 1257;
    } else {
        mesNo = 1259;
    }

    LoadStringIntoWindow(guide->winId, (void*)mesNo, -1, -1);
    HuWinStyledOpen(guide->winId, 1);
    WaitForTextConfirmation(guide->winId);
    HuWinStyledClose(guide->winId, 1);
    HuAudSeqFadeOut(90);
    HuPrcSleep(30);
    InitFadeOut(2, 16);
    HuPrcSleep(17);
    MBGuideKill(guide);
    MBDExit();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// Event 0: set the board, then the start of a board game.
void mb1_StartOvl(void) {
    GW_SYSTEM* system = &GwSystem;

    system->curBoardIndex = 0;
    omInitObjMan(10, 0);
    omOvlGotoEx(53, 0, 146);
}

// Event 1: set up a new game on this board.
void mb1_SaveInitOvl(void) {
    GW_SYSTEM* system;
    system = &GwSystem;

    omInitObjMan(10, 0);

    SetPlayerOntoChain(0, 0, 0);
    SetPlayerOntoChain(1, 0, 0);
    SetPlayerOntoChain(2, 0, 0);
    SetPlayerOntoChain(3, 0, 0);

    switch (system->unk_00) {
        case 0:
            SetBoardFeatureFlag(0x46);
            SetBoardFeatureFlag(0x47);
            SetBoardFeatureFlag(0x49);
            SetBoardFeatureFlag(0x4B);
            break;

        case 1:
            SetBoardFeatureFlag(0x47);
            SetBoardFeatureFlag(0x49);
            break;
    }

    SetBoardFeatureFlag(FLAG_STAR_MOVES);

    mb1_StarOrderInit();

    GwCommon.boardWork[0] = 0;
    GwCommon.boardWork[1] = 0;
    GwCommon.boardWork[2] = 0;

    omOvlReturnEx(1);
}

// Load the board, the players and all figures.
void mb1_BoardInit(void) {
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
    MBDInit(0, 0x45, 4, 0);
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
        mb1_StarNext();
    }
    mb1_StarMasuInit();
    mb1_ToadInit();
    mb1_WhompInit();
    mb1_GateInit();
    if (_CheckFlag(FLAG_ITEM_USE_KOOPA) == 0) {
        mb1_KoopaTroopaInit();
    }
    if (_CheckFlag(FLAG_ITEM_USE_BOO) == 0) {
        mb1_BooInit();
    }
    if (_CheckFlag(FLAG_ITEM_USE_BOWSER) == 0) {
        mb1_BowserInit();
    }
}

// Event 2: the board at the start of a turn.
void mb1_MainOvl(void) {
    PlayMusic(8);
    InitCameras(2);
    mb1_BoardInit();
    EventTableHydrate(mb1_MasuEventTbl);
    if (_CheckFlag(FLAG_ITEM_USE_KOOPA) == 0) {
        EventTableHydrate(mb1_KoopaTroopaEventTbl);
    }
    if (_CheckFlag(FLAG_ITEM_USE_BOO) == 0) {
        EventTableHydrate(mb1_BooEventTbl);
    }
    if (_CheckFlag(FLAG_ITEM_USE_BOWSER) == 0) {
        EventTableHydrate(mb1_BowserEventTbl);
    }
    MBStart(0);
}

//     EventTableHydrate(main_event_table);

// Event 3: the turn goes on after another overlay.
void mb1_ReturnOvl(void) {
    InitCameras(1);
    mb1_BoardInit();
    MBStart(1);
}

// Make Bowser's model.
void mb1_BowserCreate(void) {
    Object *obj;

    if (mb1_BowserObj != NULL) {
        return;
    }

    obj = MBModelCreate(0x3B, NULL);
    MBModelTempAllocFree(obj);
    mb1_BowserObj = obj;

    obj->flags |= 0x2;

    HuVecCopy3F(&obj->coords, &BoardSpaceGet(0x70)->coords);
    MBMapFullIconAdd(7, obj, -2, 0);
}

// Set up Bowser.
void mb1_BowserInit(void) {
    mb1_BowserObj = 0;
    mb1_BowserCreate();
}

// Make Koopa Troopa's model.
void mb1_KoopaTroopaCreate(void) {
    Object *obj;

    if (mb1_KoopaTroopaObj != NULL) {
        return;
    }

    obj = MBModelCreate(0x39, NULL);
    MBModelTempAllocFree(obj);
    mb1_KoopaTroopaObj = obj;

    obj->flags |= 0x2;

    HuVecCopy3F(&obj->coords, &BoardSpaceGet(0x5D)->coords);
    MBMapFullIconAdd(9, obj, -1, -3);
}

// Set up Koopa Troopa.
void mb1_KoopaTroopaInit(void) {
    mb1_KoopaTroopaObj = NULL;
    mb1_KoopaTroopaCreate();
}

// Make the Toad of a star space.
void mb1_ToadCreate(s16 no) {
    Object *obj;

    if (mb1_ToadObj[no] == NULL) {
        if (mb1_ToadBaseObj == NULL) {
            obj = MBModelCreate(0x3A, NULL);
            MBModelTempAllocFree(obj);
            mb1_ToadBaseObj = obj;
        } else {
            obj = MBModelParamCreate(mb1_ToadBaseObj);
        }
        mb1_ToadObj[no] = obj;
        obj->flags |= 2;
        MBModelCameraFace(obj);
        HuVecCopy3F(&obj->coords, &BoardSpaceGet(mb1_ToadPosMasuTbl[no])->coords);
        MBMapFullIconAdd(6, obj, mb1_ToadIconOfsTbl[no].one, mb1_ToadIconOfsTbl[no].two);
    }
}

// Set up the Toads that are visible.
void mb1_ToadInit(void) {
    s32 i;

    mb1_ToadBaseObj = NULL;
    for (i = 0; i < 7; i++) {
        mb1_ToadObj[i] = NULL;
        if (_CheckFlag(mb1_ToadFlagTbl[i]) == 0) {
            mb1_ToadCreate(i);
        }
    }
}

// Make a Whomp. It stands on one of its two places.
void mb1_WhompCreate(s16 no) {
    Object *obj;
    Vec3f *coords;
    BoardSpace *space;

    if (mb1_WhompObj[no] == NULL) {
        if (mb1_WhompBaseObj == NULL) {
            obj = MBModelCreate(10, mb1_WhompMotTbl);
            MBModelTempAllocFree(obj);
            mb1_WhompBaseObj = obj;
        } else {
            obj = MBModelParamCreate(mb1_WhompBaseObj);
        }
        mb1_WhompObj[no] = obj;
        HuVecCopyXYZ(&obj->xScale, 0.8f, 0.8f, 0.8f);
        obj->flags |= 2;
        if (GwCommon.boardWork[mb1_WhompWorkNoTbl[no]] == 0) {
            space = BoardSpaceGet(mb1_WhompMasuTbl[no]);
        } else {
            space = BoardSpaceGet(mb1_WhompMasuTbl2[no]);
        }
        coords = &obj->coords;
        HuVecCopy3F(coords, &space->coords);
        HuVecSubtract(&obj->rot, &BoardSpaceGet(mb1_WhompLookMasuTbl[no])->coords, coords);
    }
}

// Set up the three Whomps.
void mb1_WhompInit(void) {
    s32 i;

    mb1_WhompBaseObj = 0;
    for (i = 0; i < 3; i++) {
        mb1_WhompCreate(i);
    }
}

// Make a Boo.
void mb1_BooCreate(s16 no) {
    Object *obj;

    if (mb1_BooObj[no] == NULL) {
        if (mb1_BooBaseObj == NULL) {
            obj = MBModelCreate(0x6A, NULL);
            MBModelTempAllocFree(obj);
            mb1_BooBaseObj = obj;
        } else {
            obj = MBModelParamCreate(mb1_BooBaseObj);
        }
        mb1_BooObj[no] = obj;
        obj->flags |= 2;
        HuVecCopyXYZ(&obj->xScale, 0.6f, 0.6f, 0.6f);
        obj->height = 100.0f;
        HuVecCopy3F(&obj->coords, &BoardSpaceGet(mb1_BooMasuTbl[no])->coords);
        MBMapFullIconAdd(8, obj, 0, 0);
    }
}

// Set up both Boos.
void mb1_BooInit(void) {
    s32 i;

    mb1_BooBaseObj = 0;
    for (i = 0; i < 2; i++) {
        mb1_BooCreate(i);
    }
}

// Make a coin gate.
void mb1_GateCreate(s16 no) {
    Object *obj;

    if (mb1_GateObj[no] == NULL) {
        if (mb1_GateBaseObj == NULL) {
            obj = MBModelCreate(0x29, NULL);
            MBModelTempAllocFree(obj);
            mb1_GateBaseObj = obj;
        } else {
            obj = MBModelParamCreate(mb1_GateBaseObj);
        }
        obj->flags |= 2;
        mb1_GateObj[no] = obj;
        HuVecCopy3F(&obj->coords, &BoardSpaceGet(mb1_GateMasuTbl[no])->coords);
        MBModelDirMasuSet(obj, mb1_GateLookMasuTbl[no]);
    }
}

// Set up both coin gates.
void mb1_GateInit(void) {
    s32 i;

    mb1_GateBaseObj = 0;
    for (i = 0; i < 2; i++) {
        mb1_GateCreate(i);
    }
}

// Show the help lines for the choice of a way.
void mb1_HelpWinOpen(void) {
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    mb1_HelpWin1 = MBHelpWinCreate(0, 0x92, 1);
    mb1_HelpWin2 = MBHelpWinCreate(1, 0xA0, 1);
    mb1_HelpWin3 = MBHelpWinCreate(3, 0xAE, 1);
    mb1_HelpWin4 = MBHelpWinCreate(11, 0xBC, 1);
    HuPrcSleep(3);
    mbPlayerBtnF = 1;
}

// Remove the help lines.
void mb1_HelpWinClose(void) {
    mbPlayerBtnF = 0;
    MBHelpWinKill(mb1_HelpWin1);
    MBHelpWinKill(mb1_HelpWin2);
    MBHelpWinKill(mb1_HelpWin3);
    MBHelpWinKill(mb1_HelpWin4);
}

// First Whomp: with 10 coins the player can choose the blocked way. Then the Whomp is paid in its own overlay.
void mb1_Whomp1Proc(void) {
    MBArrowSel *arrow;
    s16 win;
    s32 count;
    s32 sel;
    s32 i;

    SetPlayerAnimation(-1, -1, 2);
    HuPrcVSleep();
    if (PlayerHasCoins(-1, 10) != 0) {
        mb1_HelpWinOpen();
        arrow = sMBArrowSelSpacesCreate(-1, mb1_Whomp1ArrowTbl);
        MBArrowSelStart(arrow, -1, 0);
        if (PlayerIsCPU(-1) != 0) {
            count = RunDecisionTree(mb1_Whomp1ComTree);
            for (i = 0; i < count; i++) {
                MBArrowSelMesgSend((s32) arrow, -2);
            }
            MBArrowSelMesgSend((s32) arrow, -4);
        }
        sel = DirectionPrompt((s32) arrow);
        MBArrowSelKill(arrow);
        mb1_HelpWinClose();
        if (GwCommon.boardWork[0] == 0 && sel != 0) {
            SetNextChainAndSpace(-1, 3, 0);
        } else if (GwCommon.boardWork[0] != 0 && sel == 0) {
            SetNextChainAndSpace(-1, 1, 0);
        } else {
            GwCommon.boardWork[15] = 0;
            MBExitOvlSet(0x47, 0, 1);
            SetEventReturnFlag(1);
        }
    } else {
        while (MBCameraStopCheck() != 0) {
            HuPrcVSleep();
        }
        HuPrcVSleep();
        win = CreateTextWindow(0x32, 0x3C, 0xC, 2);
        LoadStringIntoWindow(win, (void *) 0x18B, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x8F);
        sMBWinInputExec(win, GetCurrentPlayerIndex());
        HideTextWindow(win);
        if (GwCommon.boardWork[0] == 0) {
            SetNextChainAndSpace(-1, 3, 0);
        } else {
            SetNextChainAndSpace(-1, 1, 0);
        }
    }
    EndProcess(NULL);
}

// After the first Whomp's overlay: the way goes on where it is free now.
void mb1_Whomp1Link(void) {

    if (GwCommon.boardWork[0] != 0) {
        SetNextChainAndSpace(-1, 1, 0);
    } else {
        SetNextChainAndSpace(-1, 3, 0);
    }
}

// Second Whomp, like the first.
void mb1_Whomp2Proc(void) {
    MBArrowSel *arrow;
    s16 win;
    s32 count;
    s32 sel;
    s32 i;

    SetPlayerAnimation(-1, -1, 2);
    HuPrcVSleep();
    if (PlayerHasCoins(-1, 10) != 0) {
        mb1_HelpWinOpen();
        arrow = sMBArrowSelSpacesCreate(-1, mb1_Whomp2ArrowTbl);
        MBArrowSelStart(arrow, -1, 0);
        if (PlayerIsCPU(-1) != 0) {
            count = RunDecisionTree(mb1_Whomp2ComTree);
            for (i = 0; i < count; i++) {
                MBArrowSelMesgSend((s32) arrow, -2);
            }
            MBArrowSelMesgSend((s32) arrow, -4);
        }
        sel = DirectionPrompt((s32) arrow);
        MBArrowSelKill(arrow);
        mb1_HelpWinClose();
        if (GwCommon.boardWork[1] == 0 && sel != 0) {
            SetNextChainAndSpace(-1, 0xF, 0);
        } else if (GwCommon.boardWork[1] != 0 && sel == 0) {
            SetNextChainAndSpace(-1, 0xE, 0);
        } else {
            GwCommon.boardWork[15] = 1;
            MBExitOvlSet(0x47, 0, 1);
            SetEventReturnFlag(1);
        }
    } else {
        while (MBCameraStopCheck() != 0) {
            HuPrcVSleep();
        }
        HuPrcVSleep();
        win = CreateTextWindow(0x32, 0x3C, 0xC, 2);
        LoadStringIntoWindow(win, (void *) 0x18B, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x8F);
        sMBWinInputExec(win, GetCurrentPlayerIndex());
        HideTextWindow(win);
        if (GwCommon.boardWork[1] == 0) {
            SetNextChainAndSpace(-1, 0xF, 0);
        } else {
            SetNextChainAndSpace(-1, 0xE, 0);
        }
    }
    EndProcess(NULL);
}

// After the second Whomp's overlay: the way goes on where it is free now.
void mb1_Whomp2Link(void) {

    if (GwCommon.boardWork[1] != 0) {
        SetNextChainAndSpace(-1, 0xE, 0);
    } else {
        SetNextChainAndSpace(-1, 0xF, 0);
    }
}

// Third Whomp, like the first.
void mb1_Whomp3Proc(void) {
    MBArrowSel *arrow;
    s16 win;
    s32 count;
    s32 sel;
    s32 i;

    SetPlayerAnimation(-1, -1, 2);
    HuPrcVSleep();
    if (PlayerHasCoins(-1, 10) != 0) {
        mb1_HelpWinOpen();
        arrow = sMBArrowSelSpacesCreate(-1, mb1_Whomp3ArrowTbl);
        MBArrowSelStart(arrow, -1, 0);
        if (PlayerIsCPU(-1) != 0) {
            count = RunDecisionTree(mb1_Whomp3ComTree);
            for (i = 0; i < count; i++) {
                MBArrowSelMesgSend((s32) arrow, -2);
            }
            MBArrowSelMesgSend((s32) arrow, -4);
        }
        sel = DirectionPrompt((s32) arrow);
        MBArrowSelKill(arrow);
        mb1_HelpWinClose();
        if (GwCommon.boardWork[2] == 0 && sel == 0) {
            SetNextChainAndSpace(-1, 6, 0);
        } else if (GwCommon.boardWork[2] != 0 && sel != 0) {
            SetNextChainAndSpace(-1, 5, 0);
        } else {
            GwCommon.boardWork[15] = 2;
            MBExitOvlSet(0x47, 0, 1);
            SetEventReturnFlag(1);
        }
    } else {
        while (MBCameraStopCheck() != 0) {
            HuPrcVSleep();
        }
        HuPrcVSleep();
        win = CreateTextWindow(0x32, 0x3C, 0xC, 2);
        LoadStringIntoWindow(win, (void *) 0x18B, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x8F);
        sMBWinInputExec(win, GetCurrentPlayerIndex());
        HideTextWindow(win);
        if (GwCommon.boardWork[2] == 0) {
            SetNextChainAndSpace(-1, 6, 0);
        } else {
            SetNextChainAndSpace(-1, 5, 0);
        }
    }
    EndProcess(NULL);
}

// After the third Whomp's overlay: the way goes on where it is free now.
void mb1_Whomp3Link(void) {

    if (GwCommon.boardWork[2] != 0) {
        SetNextChainAndSpace(-1, 5, 0);
    } else {
        SetNextChainAndSpace(-1, 6, 0);
    }
}

// A Whomp turns, walks to its other place and looks back at the crossing.
void mb1_WhompMoveProc(void) {
    Vec3f dir;
    Process *process = HuPrcCurrentGet();
    MB1WhompMove *work = process->user_data;
    Object *obj = work->obj;
    BoardSpace *space = work->space;

    MBMotionSet(obj, 0, 2);
    HuVecSubtract(&dir, &space->coords, &obj->coords);
    HuPrcChildLink(process, MBVecTurnCreate(&obj->rot, &dir, &obj->rot, 0xA));
    HuPrcChildWatch();
    HuVecCopy3F(&dir, &obj->coords);
    HuPrcChildLink(process, MBPlayerPosMoveCreate(&dir, &space->coords, &obj->coords, 0x19));
    HuPrcChildWatch();
    space = work->lookSpace;
    HuVecSubtract(&dir, &space->coords, &obj->coords);
    HuPrcChildLink(process, MBVecTurnCreate(&obj->rot, &dir, &obj->rot, 0xA));
    HuPrcChildWatch();
    MBMotionSet(obj, -1, 2);
    EndProcess(NULL);
}

// Behind a Whomp: it steps into the way the player just used.
void mb1_WhompMove(void) {
    s16 masuNo = GetCurrentSpaceIndex();
    s16 spaceNo = -1;
    s16 whompNo = 0;
    Process *process;
    MB1WhompMove *work;

    switch (masuNo) {
        case 0x45:
            spaceNo = 0x65;
            GwCommon.boardWork[0] = 1;
            whompNo = 0;
            break;
        case 0x48:
            spaceNo = 0x68;
            GwCommon.boardWork[0] = 0;
            whompNo = 0;
            break;
        case 0x38:
            whompNo = 1;
            GwCommon.boardWork[1] = 1;
            spaceNo = 0x6C;
            break;
        case 0x42:
            spaceNo = 0x66;
            GwCommon.boardWork[1] = 0;
            whompNo = 1;
            break;
        case 0x1A:
            spaceNo = 0x5E;
            GwCommon.boardWork[2] = 1;
            whompNo = 2;
            break;
        case 0x25:
            spaceNo = 0x67;
            whompNo = 2;
            GwCommon.boardWork[2] = 0;
            break;
    }
    if (spaceNo != 0) {
        process = omAddPrcObj(mb1_WhompMoveProc, 0x4800, 0, 0x40);
        work = process->user_data = HuMemMemoryAlloc(process->heap, sizeof(MB1WhompMove));
        work->obj = mb1_WhompObj[whompNo];
        work->space = BoardSpaceGet(spaceNo);
        work->lookSpace = BoardSpaceGet(mb1_WhompLookMasuTbl[whompNo]);
    }
    EndProcess(NULL);
}

// Put Bowser and two Toads out of the way of the boulder.
void mb1_BoulderFigureMove(void) {
    if (_CheckFlag(FLAG_ITEM_USE_BOWSER) == 0) {
        HuVecCopy3F(&mb1_BowserObj->coords, &BoardSpaceGet(0x6A)->coords);
    }
    if (_CheckFlag(0x48) == 0) {
        HuVecCopy3F(&mb1_ToadObj3->coords, &BoardSpaceGet(0x69)->coords);
    }
    if (_CheckFlag(0x4A) == 0) {
        HuVecCopy3F(&mb1_ToadObj5->coords, &BoardSpaceGet(0x6B)->coords);
    }
}

// Put Bowser and the two Toads back.
void mb1_BoulderFigureReturn(void) {
    if (_CheckFlag(FLAG_ITEM_USE_BOWSER) == 0) {
        HuVecCopy3F(&mb1_BowserObj->coords, &BoardSpaceGet(0x70)->coords);
    }
    if (_CheckFlag(0x48) == 0) {
        HuVecCopy3F(&mb1_ToadObj3->coords, &BoardSpaceGet(0x6D)->coords);
    }
    if (_CheckFlag(0x4A) == 0) {
        HuVecCopy3F(&mb1_ToadObj5->coords, &BoardSpaceGet(0x71)->coords);
    }
}

void MBBackDecodeStop(void);

void MBBackDecodeStart(void);

// Fade over to the start of the boulder.
void mb1_BoulderViewStart(void) {
    InitFadeOut(4, 0x10);
    HuPrcSleep(0x10);
    mb1_BoulderFigureMove();
    MBBackDecodeStop();
    MBBackDecodeStart();
    mb1_CameraSpeedOld = MBCameraSpeedGet();
    MBCameraSpeedSet(-1.0f);
    mb1_CameraScrollDivOld = MBCameraScrollDivGet();
    MBCameraScrollDivSet(1.0f);
    MBBackDecodeFast();
    MBCameraPos3DSet(&BoardSpaceGet(0)->coords);
    HuPrcVSleep();
    MBBackThreadPriSet();
    MBCameraScrollDivSet(mb1_CameraScrollDivOld);
    MBCameraSpeedSet(mb1_CameraSpeedOld);
    MBMusicFadeDown();
    SetFadeInTypeAndTime(4, 0x10);
    HuPrcSleep(0x10);
}

// Fade back to the current player.
void mb1_BoulderViewEnd(void) {
    InitFadeOut(4, 0x10);
    HuPrcSleep(0x10);
    mb1_BoulderFigureReturn();
    MBBackDecodeStop();
    MBBackDecodeStart();
    mb1_CameraSpeedOld = MBCameraSpeedGet();
    MBCameraSpeedSet(-1.0f);
    mb1_CameraScrollDivOld = MBCameraScrollDivGet();
    MBCameraScrollDivSet(1.0f);
    MBBackDecodeFast();
    MBCameraPos3DSet(&GetPlayerStruct(-1)->player_obj->coords);
    HuPrcVSleep();
    MBBackThreadPriSet();
    MBCameraScrollDivSet(mb1_CameraScrollDivOld);
    MBCameraSpeedSet(mb1_CameraSpeedOld);
    MBMusicFadeUp();
    SetFadeInTypeAndTime(4, 0x10);
    HuPrcSleep(0x10);
}

// A player on the way of the boulder runs away from it, up to the end of the chain.
void mb1_BoulderPlayerProc(void) {
    Vec3f pos;
    s32 vibrate;
    s16 masuNo = 0;
    s16 stepNum;
    GW_PLAYER *player = HuPrcCurrentGet()->user_data;
    Object *obj = player->player_obj;
    Object *boulder = mb1_BoulderObj;
    Process *process = HuPrcCurrentGet();

    vibrate = MBPlayerVibrateObjCreate(player->player_index, 0, 10);
    while (!(HuVecDistance(&BoardSpaceGet(GetAbsSpaceIndexFromChainSpaceIndex(player->cur_chain, player->cur_space))->coords, &boulder->coords) < 310.0f)) {
        MBVecDirGet(&obj->coords, &boulder->coords, &obj->rot);
        HuPrcVSleep();
    }
    CharFXPlayPlayer(0x45F, player->player_index);
    stepNum = BoardGetChainLength(player->cur_chain) - player->cur_space;
    SetPlayerAnimation(player->player_index, 1, 2);
    while (stepNum > 0) {
        if (stepNum == 1) {
            SetNextChainAndSpace(player->player_index, 9, 1);
        }
        if (masuNo == 0x7C) {
            obj->velY = 40.0f;
            obj->gravity = -5.0f;
            SetPlayerAnimation(player->player_index, 2, 0);
        }
        if (masuNo == 0x24) {
            SetPlayerAnimation(player->player_index, -1, 2);
            HuVecSubtract(&pos, &boulder->coords, &obj->coords);
            MBVecTurnCreate(&obj->rot, &pos, &obj->rot, 8);
            HuPrcSleep(30);
            SetPlayerAnimation(player->player_index, 1, 2);
        }
        if (player->player_obj->gravity == 0.0f && player->player_obj->motion != 1) {
            SetPlayerAnimation(player->player_index, 1, 2);
        }
        masuNo = GetAbsSpaceIndexFromChainSpaceIndex(player->next_chain, player->next_space);
        MBMasuPlayerPosGet(player->player_index, masuNo, &pos);
        MBVecDirGet(&obj->coords, &pos, &obj->rot);
        HuPrcChildLink(process, MBPosStepCreate(&obj->coords, &pos, &obj->coords, 20.0f));
        HuPrcChildWatch();
        SetPlayerOntoChain(player->player_index, player->next_chain, player->next_space);
        stepNum--;
    }
    SetPlayerAnimation(player->player_index, -1, 2);
    MBPlayerVibrateObjKill(vibrate);
    EndProcess(NULL);
}

// The view follows the boulder until it is gone.
void mb1_BoulderCameraProc(void) {
    s16 focusMode;

    focusMode = MBCameraFocusModeGet();
    MBCameraFocusModeSet(0);
    mb1_BoulderViewStart();
    if (mb1_BoulderObj != NULL) {
        do {
            MBCameraPos3DSet(&mb1_BoulderObj->coords);
            HuPrcVSleep();
        } while (mb1_BoulderObj != NULL);
    }
    mb1_BoulderViewEnd();
    MBCameraFocusModeSet(focusMode);
    EndProcess(NULL);
}

s16 HuAudFXStopId(s16 seId);
void HuAudFXFadeOut(s16 channel, s16 frames);
s16 GetChainSpaceIndexFromAbsSpaceIndex(s16 absIndex, s32 chainIndex);

// Happening space: a boulder rolls through the canyon and chases the players there. If nobody is there, only a message appears.
void mb1_BoulderProc(void) {
    Vec3f pos;
    Process *process;
    Object *model;
    GW_PLAYER *player;
    Vec3f *spacePos;
    s16 masuNo;
    s16 win;
    s32 se;
    s32 playerNum;
    s32 i;

    process = HuPrcCurrentGet();
    for (i = 0, playerNum = 0; i < 4; i++) {
        player = GetPlayerStruct(i);
        masuNo = GetChainSpaceIndexFromAbsSpaceIndex(GetAbsSpaceIndexFromChainSpaceIndex(player->cur_chain, player->cur_space), 0x11);
        if (masuNo >= 0) {
            player->cur_chain = 0x11;
            player->cur_space = masuNo;
            player->next_chain = 0x11;
            player->next_space = masuNo + 1;
            omAddPrcObj(mb1_BoulderPlayerProc, 0x4800, 0, 0)->user_data = player;
            playerNum++;
        }
    }
    if (playerNum == 0) {
        model = GetPlayerStruct(-1)->player_obj;
        MBVecForwardSet(&pos);
        MBVecRotateY(&pos, 0.0f);
        HuPrcChildLink(process, MBVecTurnCreate(&model->rot, &pos, &model->rot, 6));
        HuPrcChildWatch();
        win = CreateTextWindow(0x4B, 0x40, 0xE, 1);
        LoadStringIntoWindow(win, (void *) 0x194, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, GetCurrentPlayerIndex());
        HideTextWindow(win);
        EndProcess(NULL);
    }
    mb1_BoulderEndF = 0;
    mb1_BoulderObj = NULL;
    omAddPrcObj(mb1_BoulderCameraProc, 0x1003, 0, 0);
    mb1_BoulderObj = model = MBModelCreate(0x26, NULL);
    HuVecCopy3F(&model->coords, &BoardSpaceGet(0)->coords);
    HuVecCopyXYZ(&model->xScale, 0.8f, 0.8f, 0.8f);
    HuPrcSleep(30);
    se = PlaySound(0x8B);
    for (i = 0; mb1_BoulderMasuTbl[i] >= 0; i++) {
        spacePos = &BoardSpaceGet(mb1_BoulderMasuTbl[i])->coords;
        MBVecDirGet(&model->coords, spacePos, &model->rot);
        HuPrcChildLink(process, MBPosStepCreate(&model->coords, spacePos, &model->coords, 20.0f));
        HuPrcChildWatch();
        if (mb1_BoulderMasuTbl[i] == 6) {
            HuVecSubtract(&pos, &BoardSpaceGet(mb1_BoulderMasuTbl[i + 1])->coords, &model->coords);
            MBVecTurnCreate(&model->rot, &pos, &model->rot, 20);
            model->velY = 38.0f;
            model->gravity = -2.0f;
            PlaySound(0x8D);
            HuAudFXStopId(0x8B);
            while (model->gravity != 0.0) {
                HuPrcVSleep();
            }
            PlaySound(0x8D);
            se = PlaySound(0x8B);
        }
    }
    HuAudFXFadeOut(se, 30);
    MBModelKill(model);
    mb1_BoulderObj = NULL;
    HuPrcSleep(30);
    mb1_BoulderEndF = 1;
    EndProcess(NULL);
}

// A coin gate grows back.
void mb1_GateCloseProc(void) {
    f32 scale;
    Object *obj;

    obj = HuPrcCurrentGet()->user_data;
    HuPrcSleep(5);
    PlaySound(0x92);
    while (obj->yScale < 1.0f) {
        HuPrcVSleep();
        scale = obj->yScale + 0.05f;
        obj->yScale = scale;
    }
    obj->yScale = 1.0f;
    PlaySound(0x93);
    EndProcess(NULL);
}

// Start to close a coin gate.
void mb1_GateClose(void *obj) {
    omAddPrcObj(mb1_GateCloseProc, 0x4800, 0, 0)->user_data = obj;
}

// A coin gate sinks into the ground.
void mb1_GateOpenProc(void) {
    f32 scale;
    s32 vibrate;
    Object *obj;

    obj = HuPrcCurrentGet()->user_data;
    HuPrcSleep(5);
    vibrate = MBPlayerVibrateObjCreate(-1, 0, 0xA);
    PlaySound(0x92);
    while (obj->yScale > 0.0f) {
        HuPrcVSleep();
        scale = obj->yScale - 0.05f;
        obj->yScale = scale;
    }
    obj->yScale = 0.0f;
    PlaySound(0x93);
    MBPlayerVibrateObjKill(vibrate);
    EndProcess(NULL);
}

// Start to open a coin gate.
Process *mb1_GateOpen(void *obj) {
    Process *process = omAddPrcObj(mb1_GateOpenProc, 0x4800, 0, 0);

    process->user_data = obj;
    return process;
}

// First coin gate: it opens for players with 20 coins or more.
void mb1_Gate1Proc(void) {
    GW_PLAYER *player = GetPlayerStruct(-1);
    s16 win;
    Process *process;
    MBArrowSel *arrow;
    s32 count;
    s32 sel;
    s32 i;

    SetPlayerAnimation(-1, -1, 2);
    if (player->coins < 20) {
        while (MBCameraStopCheck() != 0) {
            HuPrcVSleep();
        }
        HuPrcVSleep();
        win = CreateTextWindow(0x3C, 0x3C, 0x11, 2);
        LoadStringIntoWindow(win, (void *) 0x186, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, player->player_index);
        HideTextWindow(win);
        SetNextChainAndSpace(player->player_index, 0xA, 0);
    } else {
        process = HuPrcCurrentGet();
        HuPrcChildLink(process, mb1_GateOpen(mb1_GateObj[0]));
        HuPrcChildWatch();
        mb1_HelpWinOpen();
        arrow = sMBArrowSelSpacesCreate(-1, mb1_Gate1ArrowTbl);
        MBArrowSelStart(arrow, -1, 0);
        if (PlayerIsCPU(-1) != 0) {
            count = RunDecisionTree(mb1_Gate1ComTree);
            for (i = 0; i < count; i++) {
                MBArrowSelMesgSend((s32) arrow, -2);
            }
            MBArrowSelMesgSend((s32) arrow, -4);
        }
        sel = DirectionPrompt((s32) arrow);
        MBArrowSelKill(arrow);
        mb1_HelpWinClose();
        if (sel == 0) {
            SetNextChainAndSpace(player->player_index, 0xB, 0);
        } else {
            SetNextChainAndSpace(player->player_index, 0xA, 0);
        }
        mb1_GateClose(mb1_GateObj[0]);
    }
    EndProcess(NULL);
}

// Second coin gate, like the first.
void mb1_Gate2Proc(void) {
    GW_PLAYER *player = GetPlayerStruct(-1);
    s16 win;
    Process *process;
    MBArrowSel *arrow;
    s32 count;
    s32 sel;
    s32 i;

    SetPlayerAnimation(-1, -1, 2);
    if (player->coins < 20) {
        while (MBCameraStopCheck() != 0) {
            HuPrcVSleep();
        }
        HuPrcVSleep();
        win = CreateTextWindow(0x3C, 0x3C, 0x11, 2);
        LoadStringIntoWindow(win, (void *) 0x186, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, player->player_index);
        HideTextWindow(win);
        SetNextChainAndSpace(-1, 0x10, 0);
    } else {
        process = HuPrcCurrentGet();
        HuPrcChildLink(process, mb1_GateOpen(mb1_GateObj2));
        HuPrcChildWatch();
        mb1_HelpWinOpen();
        arrow = sMBArrowSelSpacesCreate(-1, mb1_Gate2ArrowTbl);
        MBArrowSelStart(arrow, -1, 0);
        if (PlayerIsCPU(-1) != 0) {
            count = RunDecisionTree(mb1_Gate2ComTree);
            for (i = 0; i < count; i++) {
                MBArrowSelMesgSend((s32) arrow, -2);
            }
            MBArrowSelMesgSend((s32) arrow, -4);
        }
        sel = DirectionPrompt((s32) arrow);
        MBArrowSelKill(arrow);
        mb1_HelpWinClose();
        if (sel == 0) {
            SetNextChainAndSpace(-1, 8, 0);
        } else {
            SetNextChainAndSpace(-1, 0x10, 0);
        }
        mb1_GateClose(mb1_GateObj2);
    }
    EndProcess(NULL);
}

// The way goes on at chain 9, second space.
void mb1_Link9Masu1(void) {
    SetNextChainAndSpace(-1, 0x9, 1);
}

// The way goes on at chain 2.
void mb1_Link2(void) {
    SetNextChainAndSpace(-1, 2, 0);
}

// The way goes on at chain 4.
void mb1_Link4(void) {
    SetNextChainAndSpace(-1, 4, 0);
}

// The way goes on at chain 9.
void mb1_Link9(void) {
    SetNextChainAndSpace(-1, 9, 0);
}

// The way goes on at chain 7.
void mb1_Link7(void) {
    SetNextChainAndSpace(-1, 7, 0);
}

// The way goes on at chain 0, behind the start.
void mb1_Link0(void) {
    SetNextChainAndSpace(-1, 0, 1);
}

// Koopa Troopa gives 10 coins, in the last five turns 20.
void mb1_KoopaTroopaCoin(void) {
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
void mb1_KoopaTroopaPass(void) {
    GwCommon.boardWork[0x1F] = GwCommon.boardWork[0x1F] + 1;
    if ((_CheckFlag(FLAG_LAST_TURNS) == 0) && ((((GwCommon.boardWork[0x1F] % 10) << 0x10) == 0) || (_CheckFlag(FLAG_KOOPA_BONUS_GIVEN) == 0))) {
        if (_CheckFlag(FLAG_KOOPA_BONUS_GIVEN) != 0) {
            MBPlayerVibrate(-1, 1);
        }
        SetBoardFeatureFlag(FLAG_KOOPA_BONUS_GIVEN);
        MBExitOvlSet(0x5F, 0, 1);
        return;
    }
    mb1_KoopaTroopaCoin();
}

// A player passes Koopa Troopa at the start.
void mb1_KoopaTroopaProc(void) {
    MBPlayerTurnMasu(-1, 8, 0x5D);
    mb1_KoopaTroopaPass();
    EndProcess(NULL);
}

// A player reaches a star space. With the star on it, the overlay for buying it starts.
void mb1_StarMasuPass(void) {
    if (mb1_StarMasuCheck(GetCurrentSpaceIndex()) == 1) {
        MBExitOvlSet(0x44, 0, 2);
        MBPlayerTurnMasu(-1, 8, mb1_ToadMasuGet());
    }
}

// A player stops where the star was before: Chance Time for everyone against the player.
void mb1_StarMasuStop(void) {
    s32 i;

    if (mb1_StarMasuCheck(GetCurrentSpaceIndex()) == 2) {
        for (i = 0; i < 4; i++) {
            GetPlayerStruct(i)->group = (i != GetCurrentPlayerIndex());
        }
        MBExitOvlDataSet(1, 0, 5, 1);
    }
}

// A player reaches a Boo.
void mb1_BooPass(void) {
    switch (GetCurrentSpaceIndex()) {
        case 0x81:
            MBPlayerTurnMasu(-1, 8, 0x6F);
            break;
        case 0xA:
            MBPlayerTurnMasu(-1, 8, 0x62);
            break;
    }
    MBExitOvlSet(0x65, 0, 1);
}

// A player reaches Bowser.
void mb1_BowserPass(void) {
    MBPlayerTurnMasu(-1, 8, 0x70);
    MBExitOvlDataSet(0x48, 0, 3, 1);
}

// Event 4: show the next star.
void mb1_NextStarOvl(void) {
    InitCameras(2);
    CameraScissorSet(1, &mb1_NextStarScissor);
    mb1_BoardInit();
    MBStart(2);
    omAddPrcObj(mb1_NextStarProc, 0x1005, 0, 0);
}
