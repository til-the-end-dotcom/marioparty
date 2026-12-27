// The end of a turn: the kind of minigame is found from the colors of the players, and a list picks the game.
// Mario Party 2: the MBMgCall functions.

#include "common.h"
#include "engine/process.h"
#include "engine/pad.h"
#include "43760.h"

// A line of the minigame list.
typedef struct MgCallWin {
    /* 0x00 */ s16 win;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 w;
    /* 0x08 */ s16 h;
} MgCallWin;

typedef struct MgCallWork {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 playerNo;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} MgCallWork; // sizeof 0x10

extern u32 nnRetraceCount;
extern MgCallWin mbMgCallWinTbl[5];
extern omObjData* mbMgCallListObj;
extern s16 mbMgCallListBgSprGrp;
extern s16 mbMgCallListBgSprRes;
extern s16 mbMgCallCursorSprGrp;
extern s16 mbMgCallCursorSprRes;
extern u16 mbMgCallListBgOfsY;

void MBMgCallClose(void);

void MBMgCallHisInit(void);
extern s8 mbMgCallHisTbl[][5];
extern s8 mbMgCallHisPos[];
extern s8 mbMgCallHouseHisTbl[];
extern s8 mbMgCallHouseHisPos;

enum SPACE_TYPES {
    SPACE_NONE = 0,
    SPACE_BLUE = 1,
    SPACE_RED = 2,
    SPACE_UNK = 3,
    SPACE_HAPPENING = 4,
    SPACE_GREEN = SPACE_HAPPENING, //includes HAPPENING, CHANCE_TIME, ITEM, BANK, BATTLE, GAME_GUY
    SPACE_CHANCE_TIME = 5,
    SPACE_ITEM = 6,
    SPACE_BANK = 7,
    SPACE_START = 8,
    SPACE_BATTLE = 9,
    SPACE_UNK2 = 10,
    SPACE_UNK3 = 11,
    SPACE_BOWSER = 12,
    SPACE_ARROW = 13,
    SPACE_STAR = 14,
    SPACE_GAME_GUY = 15,
    SPACE_TYPES_TOTAL
};

enum PlayerFlags {
    PLAYER_IS_CPU = 1,
    PLAYER_UNK_04 = 4 // an event changes the size of the player's model on the board
};

s32 MBStatusColorGet(s32 playerNo);
void MBMgCallColorGet(u8 *outSpaceTypes);
void MBVsSprCreate(void);
s32 MBTelopMgTypeStatGet(void);

#define MB_MAX_PLAYERS 4

extern s8 mbMgCallListMgTbl[];

void MBArrayShuffle(u8 *output, s32 count);

void MBMgCallListExec(omObjData *obj);
void MBTelopMgTypeKill(void);
s16 GWMgBuyCheck(s16);
void sMBMgCallHouseListExec(omObjData *obj);
void sMBMgCallCursorSePlay(void);

u8 mbMgCall4PTbl[] = {
     4,  5,  8, 12, 14, 15, 20, 21, 23, 24, 25, 27, 29, 31, 34, 35,
    38, 39, 41, 44, 45, 46, 47, 56,  4,  5,  8, 12, 14, 15, 20, 23,
    24, 25, 27, 29, 31, 34, 35, 38, 39, 41, 44, 45, 46, 47, 56
};

u8 mbMgCall1vs3Tbl[] = {
    10, 17, 18, 22, 32, 36, 51, 52, 53, 55, 10, 17, 18, 22, 32, 36,
    51, 52, 53, 10, 17, 18, 32, 36, 51, 52, 53
};

u8 mbMgCall2vs2Tbl[] = { 30, 40, 43, 48, 50, 30, 40, 43, 48 };
u8 mbMgCall1PTbl[] = { 1, 3, 6, 11, 13, 16, 19, 26, 33, 42, 1, 6, 11, 13, 16, 19, 26, 33, 42 };
u8 mbMgCallListNumTbl[] = { 5, 3, 3, 5 };
Unk_800CAD28_00 mbMgCallWinPos3Tbl[] = { { 60, 65436, 200, 20 }, { 60, 65456, 200, 20 }, { 60, 65476, 200, 20 } };

Unk_800CAD28_00 mbMgCallWinPos5Tbl[] = {
    { 60, 65416, 200, 20 },
    { 60, 65436, 200, 20 },
    { 60, 65456, 200, 20 },
    { 60, 65476, 200, 20 },
    { 60, 65496, 200, 20 }
};

Unk_800CAE40_00 mbMgCallHouseWinPos3Tbl[] = { { 60, 124, 200, 20 }, { 60, 144, 200, 20 }, { 60, 164, 200, 20 } };

Unk_800CAE40_00 mbMgCallHouseWinPos5Tbl[] = {
    { 60, 104, 200, 20 },
    { 60, 124, 200, 20 },
    { 60, 144, 200, 20 },
    { 60, 164, 200, 20 },
    { 60, 184, 200, 20 }
};

u8 mbMgCallListBgPosYTbl[] = { 50, 30, 30, 50 };
u8 mbMgCallCursorPosYTbl[] = { 114, 134, 134, 114 };
s8 mbMgCallCursorMoveTbl[4][2] = { { 1, 0 }, { 9, 15 }, { 11, 8 }, { 13, 0 } };

u8 mbMgCallMesColTbl[] = {
    7, 7, 4, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 4,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 4, 7, 7, 7, 7, 7, 7, 7, 4, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 4, 7, 7, 7, 7, 7
};

u32 mbMgCallCursorSeTime = 0;
u8 mbMgCallMgNumTbl[] = { 47, 27, 9, 19 };
u8 mbMgCallHouse1PTbl[] = { 1, 3, 6, 11, 13, 16, 19, 26, 33, 42, 28, 37, 54 };
u8 mbMgCallHouse2vs2Tbl[] = { 30, 40, 43, 48, 50 };
u8 mbMgCallHouse1vs3Tbl[] = { 10, 17, 18, 22, 32, 36, 51, 52, 53, 55 };

u8 mbMgCallHouse4PTbl[] = {
     4,  5,  8, 12, 14, 15, 20, 21, 23, 24, 25, 27, 29, 31, 34, 35,
    39, 41, 44, 45, 46, 47, 56,  7,  9
};

u8 mbMgCallHouseMgNumTbl[] = { 25, 10, 5, 13 };

// Play the sound of the moving cursor, at most once in 4 retraces.
void sMBMgCallCursorSePlay(void) {
    if (nnRetraceCount >= (mbMgCallCursorSeTime + 4)) {
        PlaySound(0x3D);
        mbMgCallCursorSeTime = nnRetraceCount;
    }
}

void MBMgCallCursorSprCreate(void);

// The list of minigames slides in, the cursor runs over it and stops at one. MP3: func_800DED3C_F295C_shared_board
void MBMgCallListExec(omObjData *obj) {
    MgCallWin *slot;
    s32 i;

    // 0 slides in, 1 spins, 2 waits after the choice. work[1] is the cursor, work[2] the game to stop at.
    switch (obj->work[0]) {
        case 0:
            obj->trans.y += 16.0f;
            for (i = 0; i < mbMgCallListNumTbl[mbMgCallType]; i++) {
                slot = &mbMgCallWinTbl[i];
                HuWinPosSet(slot->win, (s16)(slot->x + slot->w / 2), (s32)obj->trans.y + slot->y + slot->h / 2);
            }
            SprPosSet(mbMgCallListBgSprGrp, 0, 0xA0, (s32)obj->trans.y + mbMgCallListBgOfsY + mbMgCallListBgPosYTbl[mbMgCallType]);
            if (obj->trans.y > 218.0f) {
                sMBMgCallCursorSePlay();
                obj->work[0] = 1;
                obj->scale.x = 1.0f;
                obj->scale.z = -1.0f;
                obj->scale.y = 0.0f;
                obj->work[1] = 0;
                obj->work[2] = rand8() % mbMgCallListNumTbl[mbMgCallType];
                obj->work[3] = 0;
                MBMgCallCursorSprCreate();
            }
            break;
        case 1:
            // scale.x is the speed of the cursor in lines per frame, scale.z the part of a line that is left over.
            obj->scale.z += obj->scale.x;
            if (obj->scale.z >= 1.0f) {
                if (obj->work[3] != 0 && obj->scale.x <= 0.08f) {
                    obj->work[3]--;
                }
                obj->scale.z -= 1.0f;
                if (obj->scale.y == 0.0f) {
                    obj->work[1]++;
                    obj->work[1] %= mbMgCallListNumTbl[mbMgCallType];
                } else {
                    obj->work[1]--;
                    if (obj->work[1] >= 0x80) {
                        obj->work[1] = mbMgCallListNumTbl[mbMgCallType] - 1;
                    }
                }
                sMBMgCallCursorSePlay();
            }
            for (i = 0; i < mbMgCallListNumTbl[mbMgCallType]; i++) {
                slot = &mbMgCallWinTbl[i];
                if (i == obj->work[1]) {
                    HuWinBGColSet(slot->win, 0, 200, 0);
                    HuWinBGTPLvlSet(slot->win, 0x100);
                    HuWinPriSet(slot->win, 9000);
                } else {
                    HuWinBGColSet(slot->win, 0x40, 0x40, 0x80);
                    HuWinBGTPLvlSet(slot->win, 0);
                    HuWinPriSet(slot->win, 10000);
                }
            }
            if (obj->work[1] == obj->work[2] || obj->scale.x < 1.0f) {
                obj->scale.x -= 0.02;
            }
            if (obj->scale.x <= 0.08f) {
                obj->scale.x = 0.08f;
                if (obj->work[1] == obj->work[2] && obj->work[3] == 0 && obj->scale.z + obj->scale.x >= 1.0f) {
                    if ((rand8() & 0xF) != 0 || obj->scale.y == 1.0f || obj->work[1] == 0) {
                        PlaySound(0x3E);
                        obj->work[0] = 2;
                        obj->work[3] = 60;
                        HuWinSizeIgnoreBreaks();
                        HuWinAttrChange(mbMgCallWinTbl[obj->work[1]].win, 0, 4);
                        LoadStringIntoWindow(mbMgCallWinTbl[obj->work[1]].win, mbMgCallListMgTbl[obj->work[1]] + 0x324, -2, 4);
                        HuWinMesColSet(mbMgCallWinTbl[obj->work[1]].win, 1);
                        HuWinMesPalFirstSet(mbMgCallWinTbl[obj->work[1]].win, 0xA0, 0xA0, 0xA0);
                        HuWinBGColSet(mbMgCallWinTbl[obj->work[1]].win, 0xFE, 0xFF, 0xD0);
                        HuWinMesSpeedSet(mbMgCallWinTbl[obj->work[1]].win, 0);
                    } else {
                        obj->scale.y = 1.0f;
                        obj->work[2]--;
                        if (obj->work[2] >= 0x80) {
                            obj->work[2] = mbMgCallListNumTbl[mbMgCallType] - 1;
                        }
                    }
                }
            }
            break;
        case 2:
            if (obj->work[3] != 0) {
                obj->work[3]--;
            } else {
                // Remember the game, so that it doesn't come up again soon.
                mbMgCallHisTbl[mbMgCallType][mbMgCallHisPos[mbMgCallType]] = mbMgCallListMgTbl[obj->work[2]];
                if (mbMgCallType == 3 || mbMgCallType == 0) {
                    mbMgCallHisPos[mbMgCallType]++;
                    mbMgCallHisPos[mbMgCallType] %= 5;
                }
                GWMgNoSet(mbMgCallListMgTbl[obj->work[2]] - 1);
                if (GwSystem.curBoardIndex != 8) {
                    MBTelopMgTypeKill();
                    MBMgCallClose();
                }
            }
            obj->rot.z += 1.0f;
            if (obj->rot.z >= 13.0f) {
                obj->rot.z -= 13.0f;
            }
            break;
    }
    if (mbMgCallCursorSprGrp != -1) {
        for (i = 0; !(obj->rot.z < *mbMgCallCursorMoveTbl[i]); i++) {
        }
        SprPosSet(mbMgCallCursorSprGrp, 0, mbMgCallCursorMoveTbl[i][1] + 0x32, mbMgCallCursorPosYTbl[mbMgCallType] + obj->work[1] * 0x14);
    }
}

// Forget which minigames were played recently.
void MBMgCallHisInit(void) {
    s32 i;
    s32 j;

    for (i = 0; i <4; i++) {
        for (j = 0; j < 5; j++) {
            mbMgCallHisTbl[i][j] = -1;
        }
        mbMgCallHisPos[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        mbMgCallHouseHisTbl[i] = -1;
    }
    mbMgCallHouseHisPos = 0;
}

// Forget the windows and sprites of the minigame list.
void MBMgCallInit(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbMgCallWinTbl); i++) {
        mbMgCallWinTbl[i].win = -1;
    }

    mbMgCallListObj = 0;
    mbMgCallListBgSprRes = -1;
    mbMgCallListBgSprGrp = -1;
    mbMgCallCursorSprRes = -1;
    mbMgCallCursorSprGrp = -1;
}

// Delete the roulette windows, the list object and the list and cursor sprites. Safe to call when some are already gone.
void MBMgCallClose(void) {
    MgCallWin *entry;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbMgCallWinTbl); i++) {
        entry = &mbMgCallWinTbl[i];
        if (entry->win != -1) {
            HuWinKill(entry->win);
            entry->win = -1;
        }
    }

    if (mbMgCallListObj != NULL) {
        omDelObj(mbMgCallListObj);
        mbMgCallListObj = NULL;
    }

    if (mbMgCallListBgSprGrp != -1) {
        SprKill(mbMgCallListBgSprGrp);
        mbMgCallListBgSprGrp = -1;
    }

    if (mbMgCallListBgSprRes != -1) {
        SprAnimKill(mbMgCallListBgSprRes);
        mbMgCallListBgSprRes = -1;
    }
    if (mbMgCallCursorSprGrp != -1) {
        SprKill(mbMgCallCursorSprGrp);
        mbMgCallCursorSprGrp = -1;
    }

    if (mbMgCallCursorSprRes != -1) {
        SprAnimKill(mbMgCallCursorSprRes);
        mbMgCallCursorSprRes = -1;
    }
}

// Make the picture behind the minigame list, at the height for this list type, if not made yet.
void MBMgCallListBgSprCreate(void) {
    void* data;

    if (mbMgCallListBgSprGrp == -1) {
        mbMgCallListBgSprGrp = SprCreate(1, 5);
        data = DataRead(0xA0023);
        mbMgCallListBgSprRes = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(mbMgCallListBgSprGrp, 0, mbMgCallListBgSprRes, 0);
        SprPrioSet(mbMgCallListBgSprGrp, 0, 0x4770);
        SprAttrSet(mbMgCallListBgSprGrp, 0, 0x1000U);
        SprPosSet(mbMgCallListBgSprGrp, 0, 0xA0, mbMgCallListBgPosYTbl[mbMgCallType] + mbMgCallListBgOfsY);
        
        if (rand8() & 1) {
            HuSprColorSet(mbMgCallListBgSprGrp, 0, 0x35,  0x9D, 0xE6);
        } else {
            HuSprColorSet(mbMgCallListBgSprGrp, 0, 0xAD, 0x71, 0xFE);
        }
    }
}

// Make the list cursor sprite if it does not exist yet.
void MBMgCallCursorSprCreate(void) {
    void* data;

    if (mbMgCallCursorSprGrp == -1) {
        mbMgCallCursorSprGrp = SprCreate(1, 5);
        data = DataRead(0xA0025);
        mbMgCallCursorSprRes = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(mbMgCallCursorSprGrp, 0, mbMgCallCursorSprRes, 0);
        SprPrioSet(mbMgCallCursorSprGrp, 0, 0x100);
        SprAttrSet(mbMgCallCursorSprGrp, 0, 0x1000U);
        SprPosSet(mbMgCallCursorSprGrp, 0, 0x32, mbMgCallCursorPosYTbl[mbMgCallType]);
    }
}

// Fill the list with random minigames of this kind (-1: from the colors of the players). Games played recently and games the players have too few coins for are left out.
void MBMgCallListCreate(s32 type) {
    Unk_800CAD28 layouts = {{mbMgCallWinPos5Tbl, mbMgCallWinPos3Tbl, mbMgCallWinPos3Tbl, mbMgCallWinPos5Tbl}};
    Unk_800CAD38 items = {{mbMgCall4PTbl, mbMgCall1vs3Tbl, mbMgCall2vs2Tbl, mbMgCall1PTbl}};
    MgCallWin *panel;
    s32 mgType;
    omObjData *obj;
    s32 i;
    s32 j;
    s32 k;

    mgType = 3;
    if (type == -1) {
        mgType = MBStatusMgTypeGet();
        if (mgType == -1) {
            mgType = 3;
        }
    }
    mbMgCallType = mgType;
    for (i = 0; i < mbMgCallListNumTbl[mgType]; i++) {
        panel = &mbMgCallWinTbl[i];
        panel->x = layouts.unk_00[mgType][i].x;
        panel->y = layouts.unk_00[mgType][i].y;
        panel->w = layouts.unk_00[mgType][i].width;
        panel->h = layouts.unk_00[mgType][i].height;
        panel->win = HuWinCreate(panel->x + panel->w / 2, panel->y + panel->h / 2, panel->w, panel->h, 0, 0);
        HuWinPriSet(panel->win, 9000);
        HuWinColorTblSet(panel->win);
        HuWinCenterPointSet(panel->win, panel->w / 2, panel->h / 2);
        HuWinBGTPLvlSet(panel->win, 0);
        while (1) {
            mbMgCallListMgTbl[i] = items.unk_00[mgType][rand8() % mbMgCallMgNumTbl[mgType]];
            for (j = 0; j < i; j++) {
                if (j != i && mbMgCallListMgTbl[j] == mbMgCallListMgTbl[i]) {
                    break;
                }
            }
            if (j != i) {
                continue;
            }
            k = 0;
            if ((mgType == 3) | (mgType == 0)) {
                for (; k < 5; k++) { if (mbMgCallListMgTbl[i] == mbMgCallHisTbl[mgType][k]) { break; } }
                if (k != 5) {
                    continue;
                }
            } else if (mbMgCallListMgTbl[i] == mbMgCallHisTbl[mgType][0]) {
                continue;
            }
            switch (mbMgCallListMgTbl[i]) {
                case 8:
                case 29:
                case 47:
                case 53:
                    for (j = 0; j < 4; j++) {
                        if (GwPlayer[j].coins < 15) {
                            break;
                        }
                    }
                    if (j != 4) {
                        continue;
                    }
                    break;
                case 17:
                case 32:
                case 51:
                    if (GwPlayer[mbMg1vs3Player].coins < 15) {
                        continue;
                    }
                    break;
                case 52:
                    for (j = 0; j < 4; j++) {
                        if (j == mbMg1vs3Player) {
                            if (GwPlayer[j].coins < 15) {
                                break;
                            }
                        } else if (GwPlayer[j].coins < 5) {
                            break;
                        }
                    }
                    if (j != 4) {
                        continue;
                    }
                    break;
            }
            break;
        }
        HuWinSizeIgnoreBreaks();
        LoadStringIntoWindow(panel->win, (void *) (mbMgCallListMgTbl[i] + 0x324), -2, 4);
        HuWinMesColSet(panel->win, mbMgCallMesColTbl[mbMgCallListMgTbl[i] - 1]);
        HuWinMesSpeedSet(panel->win, 0);
    }
    obj = mbMgCallListObj = omAddObj(-0x8000, 0, 0, -1, MBMgCallListExec);
    obj->work[0] = 3;
    obj->trans.y = 0.0f;
    obj->rot.z = 0.0f;
    MBMgCallListBgSprCreate();
}

// Start the list opening.
void MBMgCallListStart(void) {
    mbMgCallListObj->work[0] = 0;
}

// Write the numbers 0..count in random order (Fisher-Yates shuffle).
void MBArrayShuffle(u8 *output, s32 count) {
    u8 numbers[256];
    s32 i;
    s32 j;

    for (i = 0; i <= count; i++) {
        numbers[i] = i;
    }
    for (i = 0; i <= count; i++) {
        j = rand8() % (count - i + 1);
        output[i] = numbers[j];
        for (; j < count; j++) {
            numbers[j] = numbers[j + 1];
        }
    }
}

// Decide each player's final panel color: green ones are turned into blue or red, with odds that depend on how the others are split.
void MBMgCallColorGet(u8 *outSpaceTypes) {
    s32 redAssignmentFlags[MB_MAX_PLAYERS];
    u8 shuffledOrder[MB_MAX_PLAYERS];
    s32 greenCount;
    s32 blueCount;
    s32 i;
    s32 greenIndex;
    s32 randPercent;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        redAssignmentFlags[i] = 0;
    }

    greenCount = 0;
    blueCount = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (MBStatusColorGet(i) == SPACE_BLUE) {
            blueCount++;
        } else if (MBStatusColorGet(i) != SPACE_RED) {
            greenCount += MBStatusColorGet(i) == SPACE_GREEN;
        }
    }

    randPercent = MBRand(100.0f);

    // How many of the green players become red
    switch (greenCount) {
        case 1:
            switch (blueCount) {
                case 3:
                    if (randPercent < 20) {
                        redAssignmentFlags[0] = 1;
                    }
                    break;
                case 2:
                    if (randPercent <40) {
                        redAssignmentFlags[0] = 1;
                    }
                    break;
                case 1:
                    if (randPercent <70) {
                        redAssignmentFlags[0] = 1;
                    }
                    break;
                case 0:
                    if (randPercent <90) {
                        redAssignmentFlags[0] = 1;
                    }
                    break;
            }
            break;
        case 2:
            switch (blueCount) {
                case 2:
                    if (randPercent <10) {
                        redAssignmentFlags[1] = 1;
                        redAssignmentFlags[0] = 1;
                    } else if (randPercent < 30) {
                        redAssignmentFlags[1] = 1;
                    }
                    break;
                case 1:
                    if (randPercent <30) {
                        redAssignmentFlags[1] = 1;
                        redAssignmentFlags[0] = 1;
                    } else if (randPercent <70) {
                        redAssignmentFlags[1] = 1;
                    }
                    break;
                case 0:
                    if (randPercent < 70) {
                        redAssignmentFlags[1] = 1;
                        redAssignmentFlags[0] = 1;
                    } else if (randPercent <90) {
                        redAssignmentFlags[1] = 1;
                    }
                    break;
            }
            break;

        case 3:
            switch (blueCount) {
                case 1:
                    if (randPercent < 10) {
                        redAssignmentFlags[2] = 1;
                        redAssignmentFlags[1] = 1;
                        redAssignmentFlags[0] = 1;
                    } else if (randPercent <40) {
                        redAssignmentFlags[2] = 1;
                        redAssignmentFlags[1] = 1;
                    } else if (randPercent <50) {
                        redAssignmentFlags[2] = 1;
                    }
                    break;
                case 0:
                    if (randPercent <50) {
                        redAssignmentFlags[2] = 1;
                        redAssignmentFlags[1] = 1;
                        redAssignmentFlags[0] = 1;
                    } else if (randPercent <60) {
                        redAssignmentFlags[2] = 1;
                        redAssignmentFlags[1] = 1;
                    } else if (randPercent < 90) {
                        redAssignmentFlags[2] = 1;
                    }
                    break;
            }
            break;

        case 4:
            if (randPercent <30) {
                redAssignmentFlags[3] = 1;
                redAssignmentFlags[2] = 1;
                redAssignmentFlags[1] = 1;
                redAssignmentFlags[0] = 1;
            } else if (randPercent <40) {
                redAssignmentFlags[3] = 1;
                redAssignmentFlags[2] = 1;
                redAssignmentFlags[1] = 1;
            } else if (randPercent <70) {
                redAssignmentFlags[3] = 1;
                redAssignmentFlags[2] = 1;
            } else if (randPercent <80) {
                redAssignmentFlags[3] = 1;
            }
            break;
    }

    // Which of the green players those are
    MBArrayShuffle(shuffledOrder, greenCount - 1);

    greenIndex = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        switch (MBStatusColorGet(i)) {
            case SPACE_RED:
                outSpaceTypes[i] = SPACE_RED;
                break;
            case SPACE_BLUE:
                outSpaceTypes[i] = SPACE_BLUE;
                break;
            case SPACE_GREEN:
                if (redAssignmentFlags[shuffledOrder[greenIndex++]] == FALSE) {
                    outSpaceTypes[i] = SPACE_BLUE;
                } else {
                    outSpaceTypes[i] = SPACE_RED;
                }
                break;
        }
    }
}

void MBVsSprKill(void);

// The whole end-of-turn sequence: colors, roulette and the VS screen.
void MBMgCallExec(void) {
    u8 isActive[4];
    u8 status[4];
    s32 *state = HuPrcCurrentGet()->user_data;
    s32 i;
    s32 j;

    while (TRUE) {
        switch (*state) {
            case 0:
                MBStatusDispMoveSet(4);
                *state = 10;
                break;
            case 10:
                if (MBStatusMoveCheck() == 0) {
                    *state = 11;
                }
                break;
            case 11:
                j = FALSE;
                for (i = 0; i < 4; i++) {
                    if (MBStatusColorGet(i) == SPACE_GREEN) {
                        j = TRUE;
                        isActive[i] = TRUE;
                    } else {
                        isActive[i] = FALSE;
                    }
                }
                if (j) {
                    *state = 12;
                } else {
                    *state = 1;
                }
                break;
            case 12:
                MBMgCallColorGet(status);
                PlaySound(0x77);
                for (i = 0; i < 24; i++) {
                    for (j = 0; j < 4; j++) {
                        if (isActive[j]) {
                            MBStatusColorSet(j, i + 5);
                        }
                    }
                    HuPrcVSleep();
                }
                for (i = 0; i < 4; i++) {
                    if (MBStatusColorGet(i) != status[i]) {
                        MBStatusColorSet(i, status[i]);
                    }
                }
                *state = 1;
                break;
            case 1:
                if (MBStatusMoveCheck() == 0) {
                    HuPrcSleep(1);
                    MBTelopMgTypeCreate(0);
                    HuPrcSleep(5);
                    (*state)++;
                }
                break;
            case 2:
                MBStatusDispMoveSet(2);
                MBVsSprCreate();
                (*state)++;
                break;
            case 3:
                if (MBStatusMoveCheck() != 0) {
                    break;
                }
                for (i = 0; i < 4; i++) {
                    if (!(GwPlayer[i].flags & PLAYER_IS_CPU)) {
                        break;
                    }
                }
                if (i != 4) {
                    for (i = 0; i < 4; i++) {
                        if ((ContBtnTrg[GwPlayer[i].port] & A_BUTTON) && !(GwPlayer[i].flags & PLAYER_IS_CPU)) {
                            break;
                        }
                    }
                    if (i == 4) {
                        break;
                    }
                }
                if (MBStatusMgTypeGet() != -1) {
                    MBMgCallListStart();
                    MBStatusDispMoveSet(5);
                } else {
                    GWMgNoSet(-1);
                }
                (*state)++;
                break;
            case 4:
                if (MBStatusMgTypeGet() == -1 || MBTelopMgTypeStatGet() == 0) {
                    MBVsSprKill();
                    EndProcess(NULL);
                }
                break;
        }
        HuPrcVSleep();
    }
}

// Starts the end-of-turn sequence that picks the minigame.
Process* MBMgCallCreate(void) {
    Process* process;
    s32* data;

    process = omAddPrcObj(&MBMgCallExec, 0, 0x2000, 0x40);
    data = HuMemMemoryAlloc(process->heap, 16);
    process->user_data = data;
    *data = 0;
    return process;
}

// GOTO-REVIEW: the endless loop of the process. Tried: while, for and do loops, which give other registers.
// A minigame for one player: show the banner, and start the list when the player presses A.
void sMBMgCall1PExec(void) {
    MgCallWork* work = HuPrcCurrentGet()->user_data;
    u16* temp = ContBtnTrg;

loop_1:
    switch (work->state) {
    case 0:
        MBStatusDispMoveSet(work->playerNo + 6);
        MBTelopMgTypeCreate(1);
        work->state++;
        break;
    case 1:
        if (MBStatusMoveCheck() == 0) {
            if (temp[GwPlayer[work->playerNo].port] & 0x8000) {
                if (!(GwPlayer[work->playerNo].flags & 1)) {    
                    MBMgCallListStart();
                    MBStatusDispMoveSet(5);
                    work->state++;
                    break;
                }
            }
            
            if (GwPlayer[work->playerNo].flags & 1) {
                MBMgCallListStart();
                MBStatusDispMoveSet(5);
                work->state++;
            }  
        }
        break;
    case 2:
        if (mbMgCallListBgSprGrp == -1) {
            EndProcess(NULL);
        }
        break;
    }
    HuPrcVSleep();
    goto loop_1;
}

// Starts the process that picks a minigame for one player.
Process* MBMgCall1PCreate(s32 playerNo) {
    Process* process;
    MgCallWork* userData;

    process = omAddPrcObj(sMBMgCall1PExec, 0, 0x2000, 0x40);
    userData = HuMemMemoryAlloc(process->heap, sizeof(MgCallWork));
    process->user_data = userData;
    userData->state = 0;
    userData->playerNo = playerNo;
    return process;
}

// Tutorial version of the panel colors: if any panel is green, run those panels through colors for 24 frames, then set the final ones.
void MBMgCallTutorialExec(void) {
    u8 greenPlayers[MB_MAX_PLAYERS];
    u8 spaceTypes[MB_MAX_PLAYERS];
    s32 i;
    s32 j;
    s32 *state;

    state = HuPrcCurrentGet()->user_data;

    while (1) {
        switch (*state) {
            case 10:
                if (MBStatusMoveCheck() == 0) {
                    *state = 11;
                }
                break;
            case 11:
                for (j = 0, i = 0; i < MB_MAX_PLAYERS; i++) {
                    if (MBStatusColorGet(i) == SPACE_GREEN) {
                        j = 1;
                        greenPlayers[i] = 1;
                    } else {
                        greenPlayers[i] = 0;
                    }
                }
                if (j == 0) {
                    *state = 1;
                } else {
                    *state = 12;
                }
                break;
            case 12:
                MBMgCallColorGet(spaceTypes);
                PlaySound(0x77);
                for (i = 0; i < 24; i++) {
                    for (j = 0; j < MB_MAX_PLAYERS; j++) {
                        if (greenPlayers[j] != 0) {
                            MBStatusColorSet(j, i + 5);
                        }
                    }
                    HuPrcVSleep();
                }
                for (i = 0; i < MB_MAX_PLAYERS; i++) {
                    if (MBStatusColorGet(i) != spaceTypes[i]) {
                        MBStatusColorSet(i, spaceTypes[i]);
                    }
                }
                *state = 1;
                break;
            case 1:
                EndProcess(NULL);
                break;
        }
        HuPrcVSleep();
    }
}

// Starts the tutorial version of the end-of-turn sequence.
Process* MBMgCallTutorialCreate(s32 type) {
    Process* process;
    MgCallWork* userData;

    process = omAddPrcObj(MBMgCallTutorialExec, 0, 0x2000, 0x40);
    userData = HuMemMemoryAlloc(process->heap, sizeof(MgCallWork));
    process->user_data = userData;
    userData->state = 10;
    return process;
}

// Mario Party 2: MBMgCallListExec
// GOTO-REVIEW: also stops when the next game was played already.
// The list in the Minigame House: the cursor runs over it and stops at a game.
void sMBMgCallHouseListExec(omObjData *obj) {
    MgCallWin *slot;
    s32 i;

    // 1 spins, 2 waits after the choice. work[1] is the cursor, work[2] the game to stop at.
    switch (obj->work[0]) {
        case 1:
            // scale.x is the speed of the cursor in lines per frame, scale.z the part of a line that is left over.
            obj->scale.z += obj->scale.x;
            if (obj->scale.z >= 1.0f) {
                if (obj->work[3] != 0 && obj->scale.x <= 0.08f) {
                    obj->work[3]--;
                }
                obj->scale.z -= 1.0f;
                if (obj->scale.y == 0.0f) {
                    obj->work[1]++;
                    obj->work[1] %= mbMgCallListNumTbl[mbMgCallType];
                } else {
                    obj->work[1]--;
                    if (obj->work[1] >= 0x80) {
                        obj->work[1] = mbMgCallListNumTbl[mbMgCallType] - 1;
                    }
                }
                sMBMgCallCursorSePlay();
            }
            for (i = 0; i < mbMgCallListNumTbl[mbMgCallType]; i++) {
                slot = &mbMgCallWinTbl[i];
                if (i == obj->work[1]) {
                    HuWinBGColSet(slot->win, 0, 200, 0);
                    HuWinBGTPLvlSet(slot->win, 0x100);
                    HuWinPriSet(slot->win, 9000);
                } else {
                    HuWinBGColSet(slot->win, 0x40, 0x40, 0x80);
                    HuWinBGTPLvlSet(slot->win, 0);
                    HuWinPriSet(slot->win, 10000);
                }
            }
            if (obj->work[1] == obj->work[2] || obj->scale.x < 1.0f) {
                obj->scale.x -= 0.02;
            }
            if (obj->scale.x <= 0.08f) {
                obj->scale.x = 0.08f;
                if (obj->work[1] == obj->work[2] && obj->work[3] == 0 && obj->scale.z + obj->scale.x >= 1.0f) {
                    if ((rand8() & 1) || obj->scale.y == 1.0f || obj->work[1] == 0) {
                    stop:
                        PlaySound(0x3E);
                        obj->work[0] = 2;
                        obj->work[3] = 60;
                        HuWinSizeIgnoreBreaks();
                        HuWinAttrChange(mbMgCallWinTbl[obj->work[1]].win, 0, 4);
                        LoadStringIntoWindow(mbMgCallWinTbl[obj->work[1]].win, mbMgCallListMgTbl[obj->work[1]] + 0x324, -2, 4);
                        HuWinMesColSet(mbMgCallWinTbl[obj->work[1]].win, 1);
                        HuWinMesPalFirstSet(mbMgCallWinTbl[obj->work[1]].win, 0xA0, 0xA0, 0xA0);
                        HuWinBGColSet(mbMgCallWinTbl[obj->work[1]].win, 0xFE, 0xFF, 0xD0);
                        HuWinMesSpeedSet(mbMgCallWinTbl[obj->work[1]].win, 0);
                    } else {
                        for (i = 0; i < mbMgCallListNumTbl[mbMgCallType]; i++) {
                            if (mbMgCallListMgTbl[obj->work[2] - 1] == mbMgCallHouseHisTbl[i]) {
                                break;
                            }
                        }
                        if (i == mbMgCallListNumTbl[mbMgCallType]) {
                            obj->scale.y = 1.0f;
                            obj->work[2]--;
                            if (obj->work[2] >= 0x80) {
                                obj->work[2] = mbMgCallListNumTbl[mbMgCallType] - 1;
                            }
                        } else {
                            goto stop;
                        }
                    }
                }
            }
            break;
        case 2:
            if (obj->work[3] != 0) {
                obj->work[3]--;
            } else {
                mbMgCallHouseHisTbl[mbMgCallHouseHisPos] = mbMgCallListMgTbl[obj->work[2]];
                mbMgCallHouseHisPos++;
                mbMgCallHouseHisPos %= mbMgCallListNumTbl[mbMgCallType] - 1;
                GWMgNoSet(mbMgCallListMgTbl[obj->work[2]] - 1);
                MBMgCallClose();
            }
            obj->rot.z += 1.0f;
            if (obj->rot.z >= 13.0f) {
                obj->rot.z -= 13.0f;
            }
            break;
        case 3:
            break;
    }
    if (mbMgCallCursorSprGrp != -1) {
        for (i = 0; !(obj->rot.z < *mbMgCallCursorMoveTbl[i]); i++) {
        }
        SprPosSet(mbMgCallCursorSprGrp, 0, mbMgCallCursorMoveTbl[i][1] + 0x32, mbMgCallCursorPosYTbl[mbMgCallType] + obj->work[1] * 0x14);
    }
}

// Unused in the game: a list of 4 player minigames in the Minigame House.
void MBMgCallHouse4PCreate(void) {
    MBMgCallHouseCreate(0);
}

// Make a list of minigames that were bought in the Minigame House, and pick one.
void MBMgCallHouseCreate(s32 type) {
    u8 choices[56];
    Unk_800CAE40 layouts = {{mbMgCallHouseWinPos5Tbl, mbMgCallHouseWinPos3Tbl, mbMgCallHouseWinPos3Tbl, mbMgCallHouseWinPos5Tbl}};
    Unk_800CAE50 items = {{mbMgCallHouse4PTbl, mbMgCallHouse1vs3Tbl, mbMgCallHouse2vs2Tbl, mbMgCallHouse1PTbl}};
    MgCallWin *panel;
    omObjData *obj;
    s32 count;
    s32 i;
    s32 j;

    count = 0;
    HuWinInit();
    GWMgNoSet(-1);
    mbMgCallType = type;
    for (i = 0; i < mbMgCallHouseMgNumTbl[mbMgCallType]; i++) {
        if (GWMgBuyCheck(items.unk_00[mbMgCallType][i] - 1) != 0) {
            choices[count++] = items.unk_00[mbMgCallType][i];
        }
    }
    for (i = 0; i < mbMgCallListNumTbl[mbMgCallType]; i++) {
        panel = &mbMgCallWinTbl[i];
        panel->x = layouts.unk_00[mbMgCallType][i].x;
        panel->y = layouts.unk_00[mbMgCallType][i].y;
        panel->w = layouts.unk_00[mbMgCallType][i].width;
        panel->h = layouts.unk_00[mbMgCallType][i].height;
        panel->win = HuWinCreate(panel->x + panel->w / 2, panel->y + panel->h / 2, panel->w, panel->h, 0, 0);
        HuWinPriSet(panel->win, 9000);
        HuWinColorTblSet(panel->win);
        HuWinCenterPointSet(panel->win, panel->w / 2, panel->h / 2);
        HuWinBGTPLvlSet(panel->win, 0);
        do {
            mbMgCallListMgTbl[i] = choices[rand8() % count];
            for (j = 0; j < i; j++) {
                if (j != i && mbMgCallListMgTbl[j] == mbMgCallListMgTbl[i]) {
                    break;
                }
            }
        } while (j != i);
        HuWinSizeIgnoreBreaks();
        LoadStringIntoWindow(panel->win, (void *) (mbMgCallListMgTbl[i] + 0x324), -2, 4);
        HuWinMesColSet(panel->win, mbMgCallMesColTbl[mbMgCallListMgTbl[i] - 1]);
        HuWinMesSpeedSet(panel->win, 0);
    }
    mbMgCallListObj = obj = omAddObj(-0x8000, 0, 0, -1, sMBMgCallHouseListExec);
    obj->work[0] = 1;
    obj->trans.y = 0.0f;
    obj->rot.z = 0.0f;
    obj->scale.x = 1.0f;
    obj->scale.z = -1.0f;
    obj->scale.y = 0.0f;
    obj->work[1] = 0;
    do {
        obj->work[2] = rand8() % mbMgCallListNumTbl[mbMgCallType];
        for (i = 0; i < mbMgCallListNumTbl[mbMgCallType]; i++) {
            if (mbMgCallListMgTbl[obj->work[2]] == mbMgCallHouseHisTbl[i]) {
                break;
            }
        }
    } while (i != mbMgCallListNumTbl[mbMgCallType]);
    obj->work[3] = 0;
    MBMgCallListBgSprCreate();
    MBMgCallCursorSprCreate();
    sMBMgCallCursorSePlay();
}

