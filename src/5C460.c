// Mini-Game Island: the minigames of the spaces, and where the player can walk.
// Mario Party 2: part of the Mini-Game Coaster.

#include "common.h"
#include "spaces.h"
#include "5C460.h"

extern s16 islandMgNo;
void island_FlagSet(s32 flag);

s32 island_MgClearedCheck(void);

typedef struct IslandMg {
    /* 0x00 */ s8 mgNo;
    /* 0x01 */ s8 index;
    /* 0x02 */ s8 level;
} IslandMg;

void island_MgSet(s16 index);
extern s16 islandMgIndex;
extern s16 islandMgLevel;

void island_PlayerForwardSet(void);

s16 island_ChoiceWinExec(s32 mess);

// Mario Party 2: coaster_MgSet

void island_MoveNextSet(s32);
void island_MoveBackSet(s32);
void sMBArrowKill(MBArrow* arg0);
void island_ArrowProc(void);
void *sMBArrowCreate(void);
void MBArrowPlace(MBArrow* arrow, Vec* from, Vec* to, f32 dist);
void HuWinInsertMesSetStrip(s16 winId, u32 mess, s8 slot);

IslandMg islandMgTbl[] = {
    { 20, 1, 1 },
    { 21, 1, 2 },
    { 54, 1, 3 },
    { 52, 1, 4 },
    { 0, 2, 1 },
    { 18, 2, 2 },
    { 41, 2, 3 },
    { 11, 2, 4 },
    { 50, 2, 5 },
    { 13, 3, 1 },
    { 3, 3, 2 },
    { 39, 3, 3 },
    { 51, 3, 4 },
    { 25, 3, 5 },
    { 29, 4, 1 },
    { 22, 4, 2 },
    { 47, 4, 3 },
    { 10, 4, 4 },
    { 43, 5, 1 },
    { 40, 5, 2 },
    { 30, 5, 3 },
    { 4, 5, 4 },
    { 34, 5, 5 },
    { 49, 5, 6 },
    { 26, 5, 7 },
    { 31, 5, 8 },
    { 23, 6, 1 },
    { 12, 6, 2 },
    { 33, 6, 3 },
    { 7, 6, 4 },
    { 42, 6, 5 },
    { 46, 6, 6 },
    { 2, 7, 1 },
    { 35, 7, 2 },
    { 9, 7, 3 },
    { 17, 7, 4 },
    { 15, 7, 5 },
    { 38, 7, 6 },
    { 45, 8, 1 },
    { 28, 8, 2 },
    { 44, 8, 3 },
    { 19, 8, 4 },
    { 14, 8, 5 },
    { 16, 8, 6 },
    { 55, 9, 1 },
    { 37, 9, 2 },
    { 5, 9, 3 },
    { 32, 9, 4 },
    { 24, 9, 5 },
    { 37, 9, 6 }
};

// Sets the minigame of a space of the Minigame Island and the numbers shown at the top. -1 means none.
// Mario Party 2: coaster_MgSet
void island_MgSet(s16 index) {
    islandMgNo = index;
    if (index >= 0) {
        GWMgNoSet(islandMgTbl[index].mgNo);
        islandMgIndex = islandMgTbl[index].index;
        islandMgLevel = islandMgTbl[index].level;
    } else {
        GWMgNoSet(index);
        islandMgLevel = islandMgIndex = -1;
    }
}

// After a won minigame: marks its space as cleared.
// Mario Party 2: coaster_MgWinCheck
void island_MgWinCheck(void) {
    s16 index = islandMgNo;

    if (_CheckFlag(FLAG_ISLAND_MG_WON) != 0 && index >= 0) {
        ClearBoardFeatureFlag(FLAG_ISLAND_MG_WON);
        island_FlagSet(index +7);
    }
}

// TRUE if the minigame of this space has been won.
// Mario Party 2: coaster_MgClearedCheck
s32 island_MgClearedCheck(void) {
    if (islandMgNo >= 0) {
        return island_FlagCheck(islandMgNo +7);
    }
    return 1;
}

// Shows a window with a choice and returns the answer.
// Mario Party 2: coaster_ChoiceWinExec
s16 island_ChoiceWinExec(s32 mess) {
    u8 port = GwPlayer[0].port;
    s16 win;
    s16 choice;

    PlaySound(0x36);
    win = HuWinCreate(0x5F, 0x32, 0x81, 0x22, 0, 0);
    HuWinPriSet(win, 5);
    HuWinBGTPLvlSet(win, 0xDC);
    if (mess == 0) {
        LoadStringIntoWindow(win, 0x4A8, -1, -1);
    } else {
        LoadStringIntoWindow(win, mess, -1, -1);
    }
    HuWinMesSpeedSet(win, 0);
    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    HuWinPadMaskSet(win, (s16)(1 << port));
    choice = HuWinChoiceWait(win, 0, 0);
    HuWinKill(win);
    PlaySound(0x37);
    return choice;
}

// Shows the name of the minigame, or a message.
// Mario Party 2: coaster_MgWinCreate
s16 island_MgWinCreate(void *mes) {
    s16 type = islandMgNo;
    s16 winId;

    PlaySound(0x36);
    winId = HuWinCreate(0x48, 0x96, 0xAD, 0x30, 0, 0);
    HuWinPriSet(winId, 5);
    HuWinBGTPLvlSet(winId, 0xDC);
    HuWinColorTblSet(winId);
    if (mes == NULL) {
        if (type == -2) {
            if (GwCommon.boardWork[0] != 0) {
                LoadStringIntoWindow(winId, (void *) 0x4AD, -1, -1);
            } else {
                LoadStringIntoWindow(winId, (void *) 0x4AC, -1, -1);
            }
        } else {
            if (island_FlagCheck(type + 7) != 0) {
                LoadStringIntoWindow(winId, (void *) 0x4AA, -1, -1);
            } else {
                LoadStringIntoWindow(winId, (void *) 0x4AB, -1, -1);
            }
            HuWinInsertMesSetStrip(winId, islandMgTbl[type].mgNo + 0x325, 0);
        }
    } else {
        LoadStringIntoWindow(winId, mes, -1, -1);
    }
    HuWinMesSpeedSet(winId, 0);
    PlaySound(0x37);
    return winId;
}

// Turns the player to the front.
// Mario Party 2: coaster_PlayerForwardSet
void island_PlayerForwardSet(void) {
    Vec pos;
    GW_PLAYER *player = GetPlayerStruct(-1);

    SetPlayerAnimation(-1, -1, 2);
    MBVecForwardSet(&pos);
    MBVecTurnCreate(&player->player_obj->rot, &pos, &player->player_obj->rot, 8);
}

// Forget the ways from the last space.
void island_MoveInit(void) {
    s32 i;

    islandMoveNum = 0;
    for (i = 0; i < 4; i++) {
        islandMoveTbl[i].chain = -1;
    }
    islandMoveNextF = 1;
    islandMoveBackF = 1;
}

// Add a space that can be reached from here.
void island_MoveAdd(s16 chain, s16 space) {
    if (islandMoveNum < 4) {
        islandMoveTbl[islandMoveNum].chain = chain;
        islandMoveTbl[islandMoveNum].space = space;
        islandMoveNum += 1;
    }
}

// Allow the way to the next space, or not.
void island_MoveNextSet(s32 flag) {
    islandMoveNextF = flag;
}

// Allow the way to the space before, or not.
void island_MoveBackSet(s32 flag) {
    islandMoveBackF = flag;
}

// Add the next space and the one before, where allowed.
void island_MoveDefaultAdd(void) {
    GW_PLAYER *player;

    player = GetPlayerStruct(0);
    if (islandMoveNextF != 0) {
        island_MoveAdd(player->cur_chain, (player->cur_space + 1));
    }
    if (islandMoveBackF != 0) {
        island_MoveAdd(player->cur_chain, (player->cur_space - 1));
    }
}

// Find the way within 30 degrees of the stick. Returns 0 if there is none.
s32 island_MoveSelGet(u16 *chain, u16 *space) {
    Vec3f stick;
    Vec3f diff;
    GW_PLAYER *player = GetPlayerStruct(0);
    s32 i;

    stick.x = ContStkX[player->port];
    stick.z = -(f32) ContStkY[player->port];
    stick.y = 0.0f;
    for (i = 0; i < islandMoveNum; i++) {
        HuVecSubtract(&diff, &BoardSpaceGet(GetAbsSpaceIndexFromChainSpaceIndex(islandMoveTbl[i].chain, islandMoveTbl[i].space))->coords, &player->player_obj->coords);
        diff.y = 0.0f;
        if (MBVecAngleBetweenGet(&stick, &diff) <= 30.0f) {
            *chain = islandMoveTbl[i].chain;
            *space = islandMoveTbl[i].space;
            return 1;
        }
    }
    return 0;
}

// Lets the arrows pulse.
void island_ArrowProc(void) {
    f32 angle = 0.0f;
    f32 scale;
    s32 i;

    while (TRUE) {
        HuPrcVSleep();
        angle += 15.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        scale = cosdf(angle) * 0.15f + 1.1f;
        for (i = 0; i < 4; i++) {
            if (islandArrow[i] != NULL) {
                HuVecCopyXYZ(&islandArrow[i]->unk_04->xScale, scale, 1.0f, scale);
            }
        }
    }
}

// Make an arrow for every way except the one to skipSpace.
void island_ArrowCreate(s16 skipSpace) {
    GW_PLAYER *player = GetPlayerStruct(-1);
    BoardSpace *space;
    s16 spaceNo;
    s32 i;

    for (i = 0; i < 4; i++) {
        islandArrow[i] = NULL;
        if (islandMoveTbl[i].chain != -1) {
            spaceNo = GetAbsSpaceIndexFromChainSpaceIndex(islandMoveTbl[i].chain, islandMoveTbl[i].space);
            if (spaceNo != skipSpace) {
                space = BoardSpaceGet(spaceNo);
                islandArrow[i] = sMBArrowCreate();
                MBArrowPlace(islandArrow[i], &player->player_obj->coords, &space->coords, 170.0f);
            }
        }
    }
    islandArrowProc = omAddPrcObj(island_ArrowProc, 0x4800, 0, 0);
}

// Remove the arrows.
void island_ArrowKill(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (islandArrow[i] != NULL) {
            sMBArrowKill(islandArrow[i]);
            islandArrow[i] = NULL;
        }
        if (islandArrowProc != NULL) {
            EndProcess(islandArrowProc);
            islandArrowProc = NULL;
        }
    }
}
