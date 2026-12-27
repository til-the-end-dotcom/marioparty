// The scene with Boo on a space where he steals coins or a star. The player chooses what and from whom, then Boo
// goes there and brings it back.

#include "common.h"
#include "2B74A0.h"

Object *unknownBooStealScene_StarObj = NULL;
// Not 0 = the player looks at the map and comes back to this menu: 1 = first menu, 2 = whose coins, 3 = whose star.
s32 unknownBooStealScene_MapViewNo = 0;
s32 unknownBooStealScene_StarTrail = 0;
// Added to the stolen coins, for each TurnStage.
u8 unknownBooStealScene_CoinBaseTbl[] = { 0, 5, 10, 15 };
s32 unknownBooStealScene_BackNoTbl[] = { 2, 9, 20, 31, 41, 49, 58, 70 };

TeresaPos unknownBooStealScene_TeresaPosTbl[] = {
    { -80.0f, 0.0f, 1310.0f },
    { -80.0f, 0.0f, 1310.0f },
    { -80.0f, 0.0f, 1310.0f },
    { -80.0f, 0.0f, 1310.0f },
    { -80.0f, 0.0f, 1310.0f },
    { -80.0f, 0.0f, 1310.0f },
    { -80.0f, 0.0f, 1310.0f },
    { -80.0f, 0.0f, 1310.0f }
};

PlayerPos unknownBooStealScene_PlayerPosTbl[] = {
    { 80.0f, 0.0f, 1520.0f },
    { 80.0f, 0.0f, 1520.0f },
    { 80.0f, 0.0f, 1520.0f },
    { 80.0f, 0.0f, 1520.0f },
    { 80.0f, 0.0f, 1520.0f },
    { 80.0f, 0.0f, 1520.0f },
    { 80.0f, 0.0f, 1520.0f },
    { 80.0f, 0.0f, 1520.0f }
};

// The three other players, for each player.
u8 unknownBooStealScene_TargetTbl[][3] = { { 1, 2, 3 }, { 0, 2, 3 }, { 0, 1, 3 }, { 0, 1, 2 } };

// Places at the status windows of the players.
ThiefSprPos unknownBooStealScene_ThiefSprPosTbl[] = {
    { 76.0f, 48.0f },
    { 244.0f, 48.0f },
    { 76.0f, 192.0f },
    { 244.0f, 192.0f }
};

ThiefSprDir unknownBooStealScene_ThiefSprDirTbl[] = { { -1.0f, -1.0f }, { 1.0f, -1.0f }, { -1.0f, 1.0f }, { 1.0f, 1.0f } };
s32 unknownBooStealScene_MarioMotTbl[] = { 3, 0x1000F, 0x10039, 0x1003D };
s32 unknownBooStealScene_LuigiMotTbl[] = { 3, 0x2000F, 0x20039, 0x2003D };
s32 unknownBooStealScene_PeachMotTbl[] = { 3, 0x6000F, 0x60039, 0x6003D };
s32 unknownBooStealScene_YoshiMotTbl[] = { 3, 0x3000F, 0x30039, 0x3003D };
s32 unknownBooStealScene_WarioMotTbl[] = { 3, 0x4000F, 0x40039, 0x4003D };
s32 unknownBooStealScene_DonkeyMotTbl[] = { 3, 0x5000F, 0x50039, 0x5003D };

s32 unknownBooStealScene_CharMotTbl[] = {
    (s32) unknownBooStealScene_MarioMotTbl,
    (s32) unknownBooStealScene_LuigiMotTbl,
    (s32) unknownBooStealScene_PeachMotTbl,
    (s32) unknownBooStealScene_YoshiMotTbl,
    (s32) unknownBooStealScene_WarioMotTbl,
    (s32) unknownBooStealScene_DonkeyMotTbl
};

// Chance in percent that a computer player wants a star, by turn and by own coins.
u8 unknownBooStealScene_StarChanceTbl[][4] = { { 60, 70, 80, 85 }, { 70, 80, 90, 95 }, { 80, 90, 95, 95 } };
TargetList unknownBooStealScene_NoTarget = { { 0, 0, 0, 0 } };

// The players in the order of their coins.
extern s32 unknownBooStealScene_CoinRankPlayer[4];
extern Object *unknownBooStealScene_PlayerObj;

void HuWinChoiceDisable(s32, s16);
s32 unknownBooStealScene_ChoiceGet(s32 arg0, u8 *arg1);
s32 unknownBooStealScene_TargetGet(s32 arg0, s32 arg1, u8 *arg2);
void unknownBooStealScene_StealExec(s32 arg0, s32 target);
void sMBWinInputExec(s32 winId, s32 playerNo);
void MBStatusFaceReset(s32, s32);

// Starts the overlay: sets up the systems and creates the objects.
void unknownBooStealScene_OvlEntry(void) {
    unknownBooStealScene_BoardNo = GwSystem.curBoardIndex;
    unknownBooStealScene_PlayerNo = GwSystem.curPlayerIndex;
    
    if (GwSystem.currentTurn < 10) {
        unknownBooStealScene_TurnStage = 0;
    } else if (GwSystem.currentTurn < 20) {
        unknownBooStealScene_TurnStage = 1;
    } else if (GwSystem.currentTurn < 40) {
        unknownBooStealScene_TurnStage = 2;
    } else {
        unknownBooStealScene_TurnStage = 3;
    }
    
    omInitObjMan(0x32, 0x32);
    unknownBooStealScene_BackInit();
    unknownBooStealScene_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(unknownBooStealScene_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &unknownBooStealScene_ExitWatch);
    if (omovlevtno != 0) {
        SetFadeInTypeAndTime(6, 8);
    } else {
        SetFadeInTypeAndTime(1, 0x10);
    }
}

// Random number from 0 to 99.
s32 unknownBooStealScene_PercentGet(void) {
    return rand8() / 256.0f * 100.0f;
}

// The check for a player with coins is shared by two branches.
// In the last turn a computer player always takes a star if it can.
void unknownBooStealScene_ComChoiceSet(void) {
    s32 turnLevel;
    s32 coinLevel;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i != unknownBooStealScene_PlayerNo && GwPlayer[i].stars != 0) {
            break;
        }
    }
    if (i != 4 && GwPlayer[unknownBooStealScene_PlayerNo].coins >= 50) {
        if (GwSystem.maxTurns == GwSystem.currentTurn) {
            unknownBooStealScene_ComChoice = 1;
            return;
        }
        if (GwSystem.currentTurn < 10) {
            turnLevel = 0;
        } else if (GwSystem.currentTurn < 30) {
            turnLevel = 1;
        } else {
            turnLevel = 2;
        }
        if (GwPlayer[unknownBooStealScene_PlayerNo].coins <= 60) {
            coinLevel = 0;
        } else if (GwPlayer[unknownBooStealScene_PlayerNo].coins <= 70) {
            coinLevel = 1;
        } else if (GwPlayer[unknownBooStealScene_PlayerNo].coins <= 100) {
            coinLevel = 2;
        } else {
            coinLevel = 3;
        }
        if (unknownBooStealScene_PercentGet() < unknownBooStealScene_StarChanceTbl[turnLevel][coinLevel]) {
            unknownBooStealScene_ComChoice = 1;
        } else {
            goto coin;
        }
    }
    if (unknownBooStealScene_ComChoice != 1) {
coin:
        for (i = 0; i < 4; i++) {
            if (i != unknownBooStealScene_PlayerNo && GwPlayer[i].coins != 0) {
                break;
            }
        }
        if (i != 4) {
            unknownBooStealScene_ComChoice = 0;
        } else {
            unknownBooStealScene_ComChoice = 2;
        }
    }
}

// Best rank among the richest other player and those with nearly as many coins.
s32 unknownBooStealScene_RichRankGet(void) {
    TargetList target = unknownBooStealScene_NoTarget;
    s32 coins;
    s32 i;
    s32 best;

    if (unknownBooStealScene_PlayerNo != unknownBooStealScene_CoinRankPlayer[0]) {
        coins = GwPlayer[unknownBooStealScene_CoinRankPlayer[0]].coins;
        i = 1;
        target.flag[0] = 1;
    } else {
        coins = GwPlayer[unknownBooStealScene_CoinRankPlayer[1]].coins;
        i = 2;
        target.flag[1] = 1;
    }
    for (; i < 4; i++) {
        if (unknownBooStealScene_PlayerNo != unknownBooStealScene_CoinRankPlayer[i] && GwPlayer[unknownBooStealScene_CoinRankPlayer[i]].coins + 5 >= coins) {
            target.flag[i] = 1;
        }
    }
    best = 4;
    for (i = 0; i < 4; i++) {
        if (target.flag[i] != 0 && MBPlayerRankGet(unknownBooStealScene_CoinRankPlayer[i]) < best) {
            best = MBPlayerRankGet(unknownBooStealScene_CoinRankPlayer[i]);
        }
    }
    return best;
}

// The part for coins that goes by skipped never runs, because count is always 0 there.
void unknownBooStealScene_ComTargetRankSet(void) {
    s32 skipped[4];
    s32 chance = unknownBooStealScene_PercentGet();
    s32 choice = unknownBooStealScene_ComChoice;
    s32 count;
    s32 i;

    switch (choice) {
        case 1:
            if (GwSystem.maxTurns < GwSystem.currentTurn + 5) {
                switch (MBPlayerRankGet(unknownBooStealScene_PlayerNo)) {
                    case 0:
                        if (chance < 95) {
                            unknownBooStealScene_ComTargetRank = 1;
                        } else if (GwPlayer[unknownBooStealScene_RankPlayer2].stars >= 2) {
                            unknownBooStealScene_ComTargetRank = 1;
                        } else if (GwPlayer[unknownBooStealScene_RankPlayer2].stars != 0) {
                            unknownBooStealScene_ComTargetRank = 2;
                        } else {
                            unknownBooStealScene_ComTargetRank = 1;
                        }
                        break;
                    case 1:
                        if (chance >= 95 && GwPlayer[unknownBooStealScene_RankPlayer2].stars != 0) {
                            unknownBooStealScene_ComTargetRank = 2;
                        } else {
                            unknownBooStealScene_ComTargetRank = 0;
                        }
                        break;
                    case 2:
                        if (chance >= 95 && GwPlayer[unknownBooStealScene_RankPlayer1].stars != 0) {
                            unknownBooStealScene_ComTargetRank = 1;
                        } else {
                            unknownBooStealScene_ComTargetRank = 0;
                        }
                        break;
                    case 3:
                        if (chance >= 95 && GwPlayer[unknownBooStealScene_RankPlayer1].stars != 0) {
                            unknownBooStealScene_ComTargetRank = 1;
                        } else {
                            unknownBooStealScene_ComTargetRank = 0;
                        }
                        break;
                }
            } else {
                switch (MBPlayerRankGet(unknownBooStealScene_PlayerNo)) {
                    case 0:
                        if (chance < 80) {
                            unknownBooStealScene_ComTargetRank = 1;
                        } else if (GwPlayer[unknownBooStealScene_RankPlayer2].stars >= 2) {
                            unknownBooStealScene_ComTargetRank = 1;
                        } else if (GwPlayer[unknownBooStealScene_RankPlayer2].stars != 0) {
                            unknownBooStealScene_ComTargetRank = 2;
                        } else {
                            unknownBooStealScene_ComTargetRank = 1;
                        }
                        break;
                    case 1:
                        if (chance >= 90 && GwPlayer[unknownBooStealScene_RankPlayer2].stars != 0) {
                            unknownBooStealScene_ComTargetRank = 2;
                        } else {
                            unknownBooStealScene_ComTargetRank = 0;
                        }
                        break;
                    case 2:
                        if (chance >= 90 && GwPlayer[unknownBooStealScene_RankPlayer1].stars != 0) {
                            unknownBooStealScene_ComTargetRank = 1;
                        } else {
                            unknownBooStealScene_ComTargetRank = 0;
                        }
                        break;
                    case 3:
                        if (chance >= 95 && GwPlayer[unknownBooStealScene_RankPlayer1].stars != 0) {
                            unknownBooStealScene_ComTargetRank = 1;
                        } else {
                            unknownBooStealScene_ComTargetRank = 0;
                        }
                        break;
                }
            }
            break;
        case 0:
            for (i = 0, count = 0; i < 4; i++) {
                skipped[i] = 0;
            }
            if (count == 0 || GwSystem.maxTurns == GwSystem.currentTurn || (GwSystem.maxTurns < GwSystem.currentTurn + 5 && unknownBooStealScene_PercentGet() < 80) || unknownBooStealScene_PercentGet() < 40) {
                if (GwSystem.maxTurns < GwSystem.currentTurn + 5) {
                    if (MBPlayerRankGet(unknownBooStealScene_PlayerNo) == 0) {
                    if (GwPlayer[unknownBooStealScene_RankPlayer[1]].coins == 0) {
                        unknownBooStealScene_ComTargetRank = unknownBooStealScene_RichRankGet();
                    } else {
                        if (GwPlayer[unknownBooStealScene_RankPlayer[0]].stars == GwPlayer[unknownBooStealScene_RankPlayer[1]].stars) {
                            unknownBooStealScene_ComTargetRank = 1;
                        } else if (chance < 85) {
                            unknownBooStealScene_ComTargetRank = 1;
                        } else {
                            unknownBooStealScene_ComTargetRank = unknownBooStealScene_RichRankGet();
                        }
                    }
                    } else {
                    if (GwPlayer[unknownBooStealScene_RankPlayer[0]].coins == 0) {
                        unknownBooStealScene_ComTargetRank = unknownBooStealScene_RichRankGet();
                    } else {
                        if (GwPlayer[unknownBooStealScene_RankPlayer[0]].stars - 1 <= GwPlayer[unknownBooStealScene_RankPlayer[1]].stars) {
                            if (chance < 80) {
                                unknownBooStealScene_ComTargetRank = 0;
                            } else {
                                unknownBooStealScene_ComTargetRank = unknownBooStealScene_RichRankGet();
                            }
                        } else if (GwPlayer[unknownBooStealScene_RankPlayer[0]].stars - 2 == GwPlayer[unknownBooStealScene_RankPlayer[1]].stars) {
                            if (chance < 85) {
                                unknownBooStealScene_ComTargetRank = 0;
                            } else {
                                unknownBooStealScene_ComTargetRank = unknownBooStealScene_RichRankGet();
                            }
                        } else if (chance < 95) {
                            unknownBooStealScene_ComTargetRank = 0;
                        } else {
                            unknownBooStealScene_ComTargetRank = unknownBooStealScene_RichRankGet();
                        }
                    }
                    }
                } else if (MBPlayerRankGet(unknownBooStealScene_PlayerNo) == 0) {
                    if (GwPlayer[unknownBooStealScene_RankPlayer[1]].coins == 0) {
                        unknownBooStealScene_ComTargetRank = unknownBooStealScene_RichRankGet();
                    } else {
                        if (GwPlayer[unknownBooStealScene_RankPlayer[0]].stars == GwPlayer[unknownBooStealScene_RankPlayer[1]].stars) {
                            unknownBooStealScene_ComTargetRank = 1;
                        } else if (chance < 35) {
                            unknownBooStealScene_ComTargetRank = 1;
                        } else {
                            unknownBooStealScene_ComTargetRank = unknownBooStealScene_RichRankGet();
                        }
                    }
                } else {
                    if (GwPlayer[unknownBooStealScene_RankPlayer[0]].coins == 0) {
                        unknownBooStealScene_ComTargetRank = unknownBooStealScene_RichRankGet();
                    } else {
                        if (GwPlayer[unknownBooStealScene_RankPlayer[0]].stars - 1 <= GwPlayer[unknownBooStealScene_RankPlayer[1]].stars) {
                            if (chance < 60) {
                                unknownBooStealScene_ComTargetRank = 0;
                            } else {
                                unknownBooStealScene_ComTargetRank = unknownBooStealScene_RichRankGet();
                            }
                        } else if (GwPlayer[unknownBooStealScene_RankPlayer[0]].stars - 2 == GwPlayer[unknownBooStealScene_RankPlayer[1]].stars) {
                            if (chance < 75) {
                                unknownBooStealScene_ComTargetRank = 0;
                            } else {
                                unknownBooStealScene_ComTargetRank = unknownBooStealScene_RichRankGet();
                            }
                        } else if (chance < 80) {
                            unknownBooStealScene_ComTargetRank = 0;
                        } else {
                            unknownBooStealScene_ComTargetRank = unknownBooStealScene_RichRankGet();
                        }
                    }
                }
            } else {
                for (i = 0; i < 4; i++) {
                    if (skipped[unknownBooStealScene_RankPlayer[i]] != 0) {
                        count--;
                        if (count == 0) {
                            unknownBooStealScene_ComTargetRank = i;
                            break;
                        }
                    }
                }
            }
            break;
    }
}

// Decides what a computer player steals and from whom.
void unknownBooStealScene_ComTargetSet(void) {
    s32 starRanks[4];
    s32 coinRanks[4];
    s32 i;
    s32 j;
    s32 rank;
    s32 ownRank;

    for (i = 0; i < 4; i++) {
        starRanks[i] = 0;
        coinRanks[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        starRanks[MBPlayerRankGet(i)]++;
        rank = 0;
        for (j = 0; j < 4; j++) {
            if (i != j) {
                rank += GwPlayer[i].coins < GwPlayer[j].coins;
            }
        }
        coinRanks[rank]++;
    }
    for (i = 0; i < 4; i++) {
        unknownBooStealScene_RankPlayer[i] = -1;
        unknownBooStealScene_CoinRankPlayer[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        j = MBPlayerRankGet(i);
        while (1) {
            if (unknownBooStealScene_RankPlayer[j] == -1) {
                break;
            }
            j++;
        }
        unknownBooStealScene_RankPlayer[j] = i;
        rank = 0;
        for (j = 0; j < 4; j++) {
            if (i != j) {
                rank += GwPlayer[i].coins < GwPlayer[j].coins;
            }
        }
        while (1) {
            if (unknownBooStealScene_CoinRankPlayer[rank] == -1) {
                break;
            }
            rank++;
        }
        unknownBooStealScene_CoinRankPlayer[rank] = i;
    }
    unknownBooStealScene_ComTargetRank = -1;
    unknownBooStealScene_ComTarget = -1;
    unknownBooStealScene_ComChoice = -1;
    unknownBooStealScene_ComChoiceSet();
    if (unknownBooStealScene_ComTargetRank == -1) {
        unknownBooStealScene_ComTargetRankSet();
    }
    while (starRanks[unknownBooStealScene_ComTargetRank] == 0) {
        unknownBooStealScene_ComTargetRank--;
    }
    ownRank = MBPlayerRankGet(unknownBooStealScene_PlayerNo);
    if (ownRank == unknownBooStealScene_ComTargetRank) {
        starRanks[ownRank]--;
    }
    rank = rand8() % starRanks[unknownBooStealScene_ComTargetRank];
    for (i = 0; i < 4; i++) {
        if (i != unknownBooStealScene_PlayerNo && unknownBooStealScene_ComTargetRank == MBPlayerRankGet(i)) {
            if (rank == 0) {
                unknownBooStealScene_ComTarget = i;
                break;
            }
            rank--;
        }
    }
    if (unknownBooStealScene_ComChoice == 0 && GwPlayer[unknownBooStealScene_ComTarget].coins == 0) {
        for (i = 0; i < 4; i++) {
            if (i != unknownBooStealScene_PlayerNo && GwPlayer[i].coins != 0) {
                unknownBooStealScene_ComTarget = i;
                break;
            }
        }
    }
}

// Coins, star, nothing or map. Entries that are not possible stay locked.
s32 unknownBooStealScene_ChoiceGet(s32 win, u8 *enabled) {
    s16 input[4];
    s32 moves = 0;
    u8 mask[4] = { 1, 2, 4, 8 };
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        if (i == unknownBooStealScene_PlayerNo) {
            if (GwPlayer[i].flags & 1) {
                unknownBooStealScene_ComTargetSet();
                moves = unknownBooStealScene_ComChoice + 1;
                input[GwPlayer[unknownBooStealScene_PlayerNo].port] = 0x400;
            } else {
                HuWinPadMaskSet(win, (s16) mask[GwPlayer[i].port]);
                input[GwPlayer[i].port] = -1;
            }
        } else {
            input[GwPlayer[i].port] = 0;
        }
    }
    if (moves != 0) {
        HuWinAttrChange(win, 2, 2);
        for (j = 0; moves != 0; j++) {
            moves--;
            if (moves == 0) {
                input[GwPlayer[unknownBooStealScene_PlayerNo].port] = 0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(input[0], input[1], input[2], input[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(input[0], input[1], input[2], input[3], 0x10);
            }
        }
    } else {
        HuWinComKeyGet(input[0], input[1], input[2], input[3]);
    }
    for (i = 0; i < 2; i++) {
        if (enabled[i] == 0) {
            HuWinChoiceDisable(win, i);
        }
    }
    i = 0;
    do {
        i = HuWinChoiceWait(win, i, 1);
    } while (enabled[i] == 0);
    return i;
}

// Returns the entry, 3 = map, -1 = back.
s32 unknownBooStealScene_TargetGet(s32 win, s32 choice, u8 *enabled) {
    s16 input[4];
    s32 moves = 0;
    u8 mask[4] = { 1, 2, 4, 8 };
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i == unknownBooStealScene_PlayerNo) {
            if (GwPlayer[i].flags & 1) {
                moves = unknownBooStealScene_ComTarget;
                moves += (moves < i);
                input[GwPlayer[i].port] = 0x400;
            } else {
                HuWinPadMaskSet(win, (s16) mask[GwPlayer[i].port]);
                input[GwPlayer[i].port] = -1;
            }
        } else {
            input[GwPlayer[i].port] = 0;
        }
    }
    if (moves != 0) {
        HuWinAttrChange(win, 2, 2);
        while (moves != 0) {
            moves--;
            if (moves == 0) {
                input[GwPlayer[unknownBooStealScene_PlayerNo].port] = 0x8000;
            }
            HuWinComKeyWait(input[0], input[1], input[2], input[3], 0x10);
        }
    } else {
        HuWinComKeyGet(input[0], input[1], input[2], input[3]);
    }
    for (i = 0; i < 3; i++) {
        if (enabled[i] == 0) {
            HuWinChoiceDisable(win, i);
        }
    }
    i = 0;
    while (1) {
        i = HuWinChoiceWait(win, i, 0);
        if (i == -1) {
            return -1;
        }
        if (enabled[i] != 0) {
            return i;
        }
    }
}

void MBCoinTakeCreateSound(s32 playerIndex, s32 coinAmount, s32 soundF);

// Boo fades away, appears at the status window of the target and comes back with the coins or the star.
void unknownBooStealScene_StealExec(s32 starF, s32 target) {
    s32 coinModel[25];
    s16 id;
    s16 anim;
    s32 count;
    s32 i;
    s32 j;
    void *data;

    Hu3DModelColorChangeInit(*unknownBooStealScene_TeresaObj->omObj1->model);
    Hu3DModelColorChangeInit(*unknownBooStealScene_TeresaObj->omObj2->model);
    for (i = 0; i < 256; i += 10) {
        Hu3DModelTPLvlSet(*unknownBooStealScene_TeresaObj->omObj1->model, i);
        Hu3DModelTPLvlSet(*unknownBooStealScene_TeresaObj->omObj2->model, 255 - i);
        unknownBooStealScene_TeresaObj->coords.x += unknownBooStealScene_TeresaObj->rot.x;
        unknownBooStealScene_TeresaObj->coords.y += unknownBooStealScene_TeresaObj->rot.y;
        unknownBooStealScene_TeresaObj->coords.z += unknownBooStealScene_TeresaObj->rot.z;
        HuPrcVSleep();
    }
    MBModelDispOff(unknownBooStealScene_TeresaObj);
    id = SprCreate(1, 5);
    data = DataRead(0xA000E);
    anim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(id, 0, anim, 0);
    SprPrioSet(id, 0, 10);
    HuSprAnmModeSet(id, 0, 0);
    SprAttrSet(id, 0, 0x1000);
    SprPosSet(id, 0, unknownBooStealScene_ThiefSprPosTbl[target].x, unknownBooStealScene_ThiefSprPosTbl[target].y);
    HuSprAlphaSet(id, 0, 0);
    PlaySound(0x94);
    for (i = 0; i < 17; i++) {
        SprPosSet(id, 0, i * unknownBooStealScene_ThiefSprDirTbl[target].x + unknownBooStealScene_ThiefSprPosTbl[target].x, i * unknownBooStealScene_ThiefSprDirTbl[target].y + unknownBooStealScene_ThiefSprPosTbl[target].y);
        HuSprAlphaSet(id, 0, i * 16);
        HuPrcVSleep();
    }
    HuSprAlphaSet(id, 0, 255);
    if (starF == 0) {
        s32 base;

        count = rand8() % 10;
        base = unknownBooStealScene_CoinBaseTbl[unknownBooStealScene_TurnStage] + 1;
        count += base;
        if (GwPlayer[target].coins < count) {
            count = GwPlayer[target].coins;
        }
    } else {
        count = 1;
    }
    if (starF != 0) {
        MBStatusFaceReset(target, 2);
        MBPlayerVibrateSet(target, 5);
    } else {
        MBPlayerVibrateSet(target, 4);
    }
    for (i = 0; i < 30; i++) {
        SprPosSet(id, 0, unknownBooStealScene_ThiefSprDirTbl[target].x * 16.0f + unknownBooStealScene_ThiefSprPosTbl[target].x + sinf(i * 50 * 0.017453292519943295) * 2.0f, unknownBooStealScene_ThiefSprDirTbl[target].y * 16.0f + unknownBooStealScene_ThiefSprPosTbl[target].y);
        HuPrcVSleep();
    }
    PlaySound(0x94);
    for (i = 16; i >= 0; i--) {
        SprPosSet(id, 0, i * unknownBooStealScene_ThiefSprDirTbl[target].x + unknownBooStealScene_ThiefSprPosTbl[target].x, i * unknownBooStealScene_ThiefSprDirTbl[target].y + unknownBooStealScene_ThiefSprPosTbl[target].y);
        HuSprAlphaSet(id, 0, i * 16);
        HuPrcVSleep();
    }
    SprKill(id);
    SprAnimKill(anim);
    MBModelDispOn(unknownBooStealScene_TeresaObj);
    for (i = 255; i >= 0; i -= 10) {
        Hu3DModelTPLvlSet(*unknownBooStealScene_TeresaObj->omObj1->model, i);
        Hu3DModelTPLvlSet(*unknownBooStealScene_TeresaObj->omObj2->model, 255 - i);
        unknownBooStealScene_TeresaObj->coords.x = unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].x;
        unknownBooStealScene_TeresaObj->coords.y = unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].y;
        unknownBooStealScene_TeresaObj->coords.z = unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].z;
        HuPrcVSleep();
    }
    Hu3DModelTPLvlSet(*unknownBooStealScene_TeresaObj->omObj1->model, 0);
    Hu3DModelTPLvlSet(*unknownBooStealScene_TeresaObj->omObj2->model, 255);
    if (starF == 0) {
        for (i = 0; i < count; i++) {
            if (i == 0) {
                coinModel[0] = LoadFormFile(0x1F0001, 0x2B9) & 0xFFFF;
            } else {
                coinModel[i] = Hu3DModelLink(coinModel[0]);
            }
            Hu3DModelPosSet(coinModel[i], unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].x, unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].y + 200.0f, unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].z);
            Hu3DModelScaleSet(coinModel[i], 0.15f, 0.15f, 0.15f);
            Hu3DModelAttrChange(coinModel[i], 4, 4);
        }
        for (j = 0; j < count; j++) {
            f32 angle;

            for (i = 0, angle = 0.0f; i < 181; i += 30) {
                Hu3DModelAttrChange(coinModel[j], 4, 0);
                Hu3DModelPosSet(coinModel[j], (unknownBooStealScene_PlayerPosTbl[unknownBooStealScene_BoardNo].x - unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].x) * i / 180.0f + unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].x, unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].y + 200.0f + sinf(i * 0.017453292519943295) * 100.0f, (unknownBooStealScene_PlayerPosTbl[unknownBooStealScene_BoardNo].z - unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].z) * i / 180.0f + unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].z);
                Hu3DModelRotSet(coinModel[j], 0.0f, angle, 0.0f);
                HuPrcVSleep();
                angle += 50.0f;
            }
            Hu3DModelAttrChange(coinModel[j], 4, 4);
            MBCoinTakeCreate(unknownBooStealScene_PlayerNo, 1);
            MBCoinTakeCreateSound(target, -1, 0);
        }
        if (count == 1) {
            MBMotionSet(unknownBooStealScene_PlayerObj, 2, 0);
            HuPrcSleep(5);
            CharFXPlay(0x44A, GwPlayer[unknownBooStealScene_PlayerNo].character);
            HuPrcSleep(50);
        } else {
            MBVecDirGet(&unknownBooStealScene_PlayerObj->coords, &Hu3DCameraCur->pos, &unknownBooStealScene_PlayerObj->rot);
            MBMotionSet(unknownBooStealScene_PlayerObj, 1, 0);
            HuPrcSleep(5);
            if (count >= 10) {
                CharFXPlay(0x451, GwPlayer[unknownBooStealScene_PlayerNo].character);
            }
            HuPrcSleep(35);
        }
        for (i = 0; i < count; i++) {
            Hu3DModelKill(coinModel[i]);
        }
    } else {
        MBMusicPauseFadeDown();
        PlaySound(0x44);
        PlaySound(0x6D);
        unknownBooStealScene_StarObj = MBModelCreate(0x40, NULL);
        unknownBooStealScene_StarObj->coords.x = unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].x;
        unknownBooStealScene_StarObj->coords.y = unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].y + 200.0f;
        unknownBooStealScene_StarObj->coords.z = unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].z;
        unknownBooStealScene_StarObj->xScale = 0.5f;
        unknownBooStealScene_StarObj->yScale = 0.5f;
        unknownBooStealScene_StarObj->zScale = 0.5f;
        unknownBooStealScene_StarTrail = MBTrailCreate(unknownBooStealScene_StarObj, 0);
        for (i = 0; i < 181; i += 5) {
            unknownBooStealScene_StarObj->coords.x = (unknownBooStealScene_PlayerPosTbl[unknownBooStealScene_BoardNo].x - unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].x) * i / 180.0f + unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].x;
            unknownBooStealScene_StarObj->coords.y = unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].y + 200.0f + sinf(i * 0.017453292519943295) * 100.0f;
            unknownBooStealScene_StarObj->coords.z = (unknownBooStealScene_PlayerPosTbl[unknownBooStealScene_BoardNo].z - unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].z) * i / 180.0f + unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].z;
            unknownBooStealScene_StarObj->rot.x = sinf(i * 10 * 0.017453292519943295);
            unknownBooStealScene_StarObj->rot.z = cosf(i * 10 * 0.017453292519943295);
            HuPrcVSleep();
        }
        PlaySound(0x474);
        MBStatusFaceReset(unknownBooStealScene_PlayerNo, 1);
        MBPlayerVibrateSet(unknownBooStealScene_PlayerNo, 4);
        MBModelKill(unknownBooStealScene_StarObj);
        unknownBooStealScene_StarObj = NULL;
        MBTrailStop(unknownBooStealScene_StarTrail);
        unknownBooStealScene_StarTrail = 0;
        HuCharFaceMotionLink(*unknownBooStealScene_PlayerObj->omObj1->model, GwPlayer[unknownBooStealScene_PlayerNo].character, 0x81);
        MBVecDirGet(&unknownBooStealScene_PlayerObj->coords, &Hu3DCameraCur->pos, &unknownBooStealScene_PlayerObj->rot);
        MBMotionSet(unknownBooStealScene_PlayerObj, 0, 0);
        GwPlayer[unknownBooStealScene_PlayerNo].stars++;
        GwPlayer[target].stars--;
        HuPrcSleep(36);
        CharFXPlay(0x443, GwPlayer[unknownBooStealScene_PlayerNo].character);
        HuPrcSleep(48);
        MBMusicPauseFadeUp();
    }
}

// Talks to the player and shows the choice.
void unknownBooStealScene_Main(void) {
    u8 enabled[4];
    s32 event = omovlevtno;
    s32 choice;
    s32 slot = 0;
    s16 window;
    s32 mesNo;
    s32 i;

    if (event != 0) {
        HuPrcSleep(8);
    } else {
        MBMusicFadeDown();
        HuPrcSleep(16);
        PlaySound(0x43A);
        HuPrcSleep(10);
    }
    while (1) {
        if (event < 2) {
            window = CreateTextWindow(56, 60, 18, 9);
            for (i = 0; i < 4; i++) {
                if (i != unknownBooStealScene_PlayerNo && GwPlayer[i].coins != 0) {
                    break;
                }
            }
            if (i == 4) {
                HuWinInsertMesSet(window, "\001", 0);
                enabled[0] = 0;
            } else {
                HuWinInsertMesSet(window, "\010", 0);
                enabled[0] = 1;
            }
            for (i = 0; i < 4; i++) {
                if (i != unknownBooStealScene_PlayerNo && GwPlayer[i].stars != 0) {
                    break;
                }
            }
            if (i == 4 || GwPlayer[unknownBooStealScene_PlayerNo].coins < 50 || GwPlayer[unknownBooStealScene_PlayerNo].stars >= 99) {
                HuWinInsertMesSet(window, "\001", 1);
                enabled[1] = 0;
            } else {
                HuWinInsertMesSet(window, "\010", 1);
                enabled[1] = 1;
            }
            enabled[2] = 1;
            enabled[3] = 1;
            LoadStringIntoWindow(window, (void *) 0x268, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            while (HuWinStatGet(window) != 0) {
                HuPrcVSleep();
            }
            choice = unknownBooStealScene_ChoiceGet(window, enabled);
            HideTextWindow(window);
            if (choice == 3) {
                choice = -2;
                unknownBooStealScene_MapViewNo = 1;
                break;
            }
            event = 0;
            if (choice == 2) {
                choice = -1;
                break;
            }
        } else {
            choice = event - 2;
            event = 0;
        }
        window = CreateTextWindow(160, 60, 6, 5);
        for (i = 0, mesNo = 0; i < 4; i++) {
            if (i != unknownBooStealScene_PlayerNo) {
                if (choice == 0) {
                    if (GwPlayer[i].coins == 0) {
                        enabled[mesNo / 2] = 0;
                        HuWinInsertMesSet(window, "\001", mesNo++);
                    } else {
                        enabled[mesNo / 2] = 1;
                        HuWinInsertMesSet(window, "\010", mesNo++);
                    }
                } else {
                    if (GwPlayer[i].stars == 0) {
                        enabled[mesNo / 2] = 0;
                        HuWinInsertMesSet(window, "\001", mesNo++);
                    } else {
                        enabled[mesNo / 2] = 1;
                        HuWinInsertMesSet(window, "\010", mesNo++);
                    }
                }
                HuWinInsertMesSet(window, (void *) mbCharNameMesTbl[GwPlayer[i].character], mesNo++);
            }
        }
        enabled[3] = 1;
        LoadStringIntoWindow(window, (void *) 0x269, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
        slot = unknownBooStealScene_TargetGet(window, choice, enabled);
        HideTextWindow(window);
        if (slot != -1) {
            if (slot == 3) {
                unknownBooStealScene_MapViewNo = choice + 2;
                choice = -2;
            }
            break;
        }
    }
    if (choice == -1) {
        Hu3DModelColorChangeInit(*unknownBooStealScene_TeresaObj->omObj1->model);
        Hu3DModelColorChangeInit(*unknownBooStealScene_TeresaObj->omObj2->model);
        PlaySound(0x43A);
        for (i = 0; i < 256; i += 10) {
            Hu3DModelTPLvlSet(*unknownBooStealScene_TeresaObj->omObj1->model, i);
            Hu3DModelTPLvlSet(*unknownBooStealScene_TeresaObj->omObj2->model, 255 - i);
            HuPrcVSleep();
        }
        MBModelDispOff(unknownBooStealScene_TeresaObj);
        window = CreateTextWindow(140, 80, 10, 2);
        LoadStringIntoWindow(window, (void *) 0x26B, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        sMBWinInputExec(window, unknownBooStealScene_PlayerNo);
        HideTextWindow(window);
        HuPrcSleep(10);
    } else if (choice != -2) {
        if (choice != 0) {
            MBCoinTakeCreate(unknownBooStealScene_PlayerNo, -50);
        }
        window = CreateTextWindow(140, 80, 10, 1);
        LoadStringIntoWindow(window, (void *) 0x26A, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        sMBWinInputExec(window, unknownBooStealScene_PlayerNo);
        HideTextWindow(window);
        unknownBooStealScene_StealExec(choice, unknownBooStealScene_TargetTbl[unknownBooStealScene_PlayerNo][slot]);
    }
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

void unknownBooStealScene_BackKill(void);

void unknownBooStealScene_ModelKill(void);

// Goes to the map view, or back to the board.
void unknownBooStealScene_ExitMain(void) {
    if (WipeStatGet() == 0) {
        unknownBooStealScene_BackKill();
        unknownBooStealScene_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        if (unknownBooStealScene_MapViewNo != 0) {
            MBEventEnd();
            MBEventReturnCall(0x65, (s16) unknownBooStealScene_MapViewNo);
            return;
        }
        omOvlReturnEx(1);
    }
}

void unknownBooStealScene_ExitWatch(omObjData *obj) {
    if (omSysExitReq != 0) {
        if (unknownBooStealScene_MapViewNo != 0) {
            InitFadeOut(6, 8);
        } else {
            InitFadeOut(1, 0x10);
        }
        obj->func_ptr = unknownBooStealScene_ExitMain;
    }
}

void unknownBooStealScene_TeresaFloat(omObjData* obj) {
    Object* teresa;

    teresa = unknownBooStealScene_TeresaObj;
    teresa->height = sinf(obj->rot.y * (M_PI/180))* 20.0f + 150.0f;
    obj->rot.y += 2.0f;
    if (obj->rot.y >= 360.0f) {
        obj->rot.y -=  360.0f;
    }
}

// Loads Boo and the player.
void unknownBooStealScene_ModelInit(void) {
    Object *player;

    MBModelInit();
    unknownBooStealScene_TeresaObj = MBModelCreate(0x6D, NULL);
    unknownBooStealScene_TeresaObj->coords.x = unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].x;
    unknownBooStealScene_TeresaObj->coords.y = unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].y;
    unknownBooStealScene_TeresaObj->coords.z = unknownBooStealScene_TeresaPosTbl[unknownBooStealScene_BoardNo].z;
    unknownBooStealScene_TeresaObj->height = 150.0f;
    player = MBModelCreate(MBPlayerModelNoGet(unknownBooStealScene_PlayerNo) & 0xFF, (void *) unknownBooStealScene_CharMotTbl[GwPlayer[unknownBooStealScene_PlayerNo].character]);
    unknownBooStealScene_PlayerObj = player;
    player->coords.x = unknownBooStealScene_PlayerPosTbl[unknownBooStealScene_BoardNo].x;
    player->coords.y = unknownBooStealScene_PlayerPosTbl[unknownBooStealScene_BoardNo].y;
    player->coords.z = unknownBooStealScene_PlayerPosTbl[unknownBooStealScene_BoardNo].z;
    HuCharFaceMotionLoad(*player->omObj1->model, GwPlayer[unknownBooStealScene_PlayerNo].character, 0x80);
    MBVecDirGet(&unknownBooStealScene_TeresaObj->coords, &unknownBooStealScene_PlayerObj->coords, &unknownBooStealScene_TeresaObj->rot);
    MBVecDirGet(&unknownBooStealScene_PlayerObj->coords, &unknownBooStealScene_TeresaObj->coords, &unknownBooStealScene_PlayerObj->rot);
    omAddObj(0x1000, 0, 0, -1, unknownBooStealScene_TeresaFloat)->rot.y = 0.0f;
}

void unknownBooStealScene_ModelKill(void) {
    MBModelKill(unknownBooStealScene_TeresaObj);
    MBModelKill(unknownBooStealScene_PlayerObj);
    if (unknownBooStealScene_StarObj != NULL) {
        MBModelKill(unknownBooStealScene_StarObj);
    }
    if (unknownBooStealScene_StarTrail != NULL) {
        MBTrailStop(unknownBooStealScene_StarTrail);
    }
}

// Background by board, and on some boards by the path of the player.
void unknownBooStealScene_BackInit(void) {
    s32 backNo;

    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
    switch (unknownBooStealScene_BoardNo) {
        case 1:
            if (GwPlayer[unknownBooStealScene_PlayerNo].cur_chain == 2) {
                backNo = 12;
            } else {
                backNo = 9;
            }
            break;
        case 3:
            switch (GwPlayer[unknownBooStealScene_PlayerNo].cur_chain) {
                case 2:
                    backNo = 0x1D;
                    break;
                case 3:
                    backNo = 0x21;
                    break;
                case 8:
                    backNo = 0x1F;
                    break;
                case 1:
                    backNo = 0x20;
                    break;
                case 0:
                default:
                    backNo = 0x1E;
                    break;
            }
            break;
        default:
            backNo = unknownBooStealScene_BackNoTbl[unknownBooStealScene_BoardNo];
            break;
    }
    LoadBackgroundIndex(backNo);
}

void unknownBooStealScene_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
