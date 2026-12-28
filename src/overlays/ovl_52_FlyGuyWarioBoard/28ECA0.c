// Board scene on Wario's Battle Canyon: for 10 coins the Fly Guy carries the player to Bowser, or brings another player here.
#include "common.h"
#include "28ECA0.h"

extern Vec3f flyGuyWarioBoard_FlyGuyPos;
extern Vec3f flyGuyWarioBoard_PlayerPos;
extern Object *flyGuyWarioBoard_PlayerModel;

void HuWinChoiceDisable(s32, s16);
void sMBWinInputExec(s32 winId, s32 playerNo);

extern s32 flyGuyWarioBoard_MotionsMario[];
extern s32 flyGuyWarioBoard_MotionsLuigi[];
extern s32 flyGuyWarioBoard_MotionsPeach[];
extern s32 flyGuyWarioBoard_MotionsYoshi[];
extern s32 flyGuyWarioBoard_MotionsWario[];
extern s32 flyGuyWarioBoard_MotionsDK[];

Object*flyGuyWarioBoard_CarriedModel = NULL; // the player who is brought
omObjData *flyGuyWarioBoard_FlyGuyObj = NULL;
omObjData *flyGuyWarioBoard_CarriedObj = NULL;
s32 flyGuyWarioBoard_MapRequest = 0; // 0: no, 1: the map from the first question, 2: from the second
u8 flyGuyWarioBoard_CostTbl[] = { 10, 10 }; // coins for each of the two services
Vec3f flyGuyWarioBoard_FlyGuyPos = { -80.0f, 0.0f, 1310.0f };
Vec3f flyGuyWarioBoard_PlayerPos = { 80.0f, 0.0f, 1520.0f };
Vec3f flyGuyWarioBoard_PlayerTurnPos = { 160.0f, 0.0f, 1730.0f }; // the player turns to this point to be picked up
Vec3f flyGuyWarioBoard_FlyGuyPickUpPos = { 45.0f, 0.0f, 1450.0f };
Vec3f flyGuyWarioBoard_FlyGuyBringPos = { -125.0f, 0.0f, 1240.0f };
s32 flyGuyWarioBoard_MotionsMario[] = { 2, 0x10001, 0x10003 }; // motion files: how many, then their numbers
s32 flyGuyWarioBoard_MotionsLuigi[] = { 2, 0x20001, 0x20003 };
s32 flyGuyWarioBoard_MotionsPeach[] = { 2, 0x60001, 0x60003 };
s32 flyGuyWarioBoard_MotionsYoshi[] = { 2, 0x30001, 0x30003 };
s32 flyGuyWarioBoard_MotionsWario[] = { 2, 0x40001, 0x40003 };
s32 flyGuyWarioBoard_MotionsDK[] = { 2, 0x50001, 0x50038 };

s32 flyGuyWarioBoard_PlayerMotions[] = { // the motion files of each character
    (s32) flyGuyWarioBoard_MotionsMario, (s32) flyGuyWarioBoard_MotionsLuigi, (s32) flyGuyWarioBoard_MotionsPeach,
    (s32) flyGuyWarioBoard_MotionsYoshi, (s32) flyGuyWarioBoard_MotionsWario, (s32) flyGuyWarioBoard_MotionsDK,
};

// Overlay entry: sets up the scene.
void flyGuyWarioBoard_OvlEntry(void) {
    flyGuyWarioBoard_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    flyGuyWarioBoard_BackInit();
    flyGuyWarioBoard_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(flyGuyWarioBoard_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &flyGuyWarioBoard_ExitCheck);
    if (omovlevtno != 0) {
        SetFadeInTypeAndTime(6, 8);
    } else {
        SetFadeInTypeAndTime(1, 16);
    }
}

// Picks by chance what a computer player does. The argument is the place of the chances in the table.
void flyGuyWarioBoard_ComTargetPick(s32 chanceNo) {
    s32 chance = MBRand(100.0f);

    if (chance < ((u8 (*)[5]) flyGuyWarioBoard_ComChanceTbl)[flyGuyWarioBoard_ComRank][chanceNo]) {
        flyGuyWarioBoard_ComChoice = 0;
    } else if (chance < ((u8 *) flyGuyWarioBoard_ComChanceTbl + flyGuyWarioBoard_ComRank * 5 + chanceNo)[1]) {
        chance = MBRand(100.0f);
        if (chance < ((u8 *) flyGuyWarioBoard_ComChanceTbl + flyGuyWarioBoard_ComRank * 5 + chanceNo)[2]) {
            flyGuyWarioBoard_ComChoice = 1;
            if (flyGuyWarioBoard_ComRank == 0) {
                flyGuyWarioBoard_ComTargetRank = 1;
            } else {
                flyGuyWarioBoard_ComTargetRank = 0;
            }
        } else if (chance < ((u8 *) flyGuyWarioBoard_ComChanceTbl + flyGuyWarioBoard_ComRank * 5 + chanceNo)[3]) {
            flyGuyWarioBoard_ComChoice = 1;
            if (flyGuyWarioBoard_ComRank == 0) {
                flyGuyWarioBoard_ComTargetRank = 2;
            } else if (flyGuyWarioBoard_ComRank == 1) {
                flyGuyWarioBoard_ComTargetRank = 2;
            } else {
                flyGuyWarioBoard_ComTargetRank = 1;
            }
        } else {
            flyGuyWarioBoard_ComChoice = 2;
        }
    } else {
        flyGuyWarioBoard_ComChoice = 2;
    }
}

const FlyGuyChances flyGuyWarioBoard_ComChances = { // chances in percent of a computer player
    {
        {100, 0},
        {100, 0},
        {100, 0},
        {100, 0},
    },
    {
        {80, 40, 0},
        {70, 10, 0},
        {70, 10, 0},
        {30, 0, 0},
    },
    {
        {
            {
                {
                    {0, 40, 90, 0, 0},
                    {0, 40, 100, 0, 0},
                    {0, 30, 90, 100, 0},
                    {0, 30, 90, 100, 0},
                },
                {
                    {0, 30, 100, 0, 0},
                    {0, 30, 100, 0, 0},
                    {0, 20, 90, 100, 0},
                    {0, 20, 90, 100, 0},
                },
            },
            100,
        },
        {
            {
                {
                    {0, 40, 90, 0, 0},
                    {0, 40, 100, 0, 0},
                    {0, 30, 90, 100, 0},
                    {0, 30, 90, 100, 0},
                },
                {
                    {0, 30, 100, 0, 0},
                    {0, 30, 100, 0, 0},
                    {0, 20, 90, 100, 0},
                    {0, 20, 90, 100, 0},
                },
            },
            100,
        },
    },
};

const FlyGuyChances flyGuyWarioBoard_ComChancesEasy = { // the same for difficulty 0
    {
        {80, 0},
        {90, 0},
        {90, 0},
        {100, 0},
    },
    {
        {70, 50, 0},
        {60, 20, 0},
        {60, 20, 0},
        {40, 0, 0},
    },
    {
        {
            {
                {
                    {0, 20, 90, 0, 0},
                    {0, 20, 100, 0, 0},
                    {0, 10, 90, 100, 0},
                    {0, 10, 90, 100, 0},
                },
                {
                    {0, 20, 100, 0, 0},
                    {0, 20, 100, 0, 0},
                    {0, 10, 90, 100, 0},
                    {0, 10, 90, 100, 0},
                },
            },
            100,
        },
        {
            {
                {
                    {0, 20, 90, 0, 0},
                    {0, 20, 100, 0, 0},
                    {0, 10, 90, 100, 0},
                    {0, 10, 90, 100, 0},
                },
                {
                    {0, 20, 100, 0, 0},
                    {0, 20, 100, 0, 0},
                    {0, 10, 90, 100, 0},
                    {0, 10, 90, 100, 0},
                },
            },
            100,
        },
    },
};

s32 MBDiceRollValueGet(s32 playerNo);

// The goto is used because the case of space 7 is the same in both switches.
// Decides what a computer player does, by the place of the star, its own rank and its coins.
void flyGuyWarioBoard_ComThink(void) {
    s32 space = GwSystem.starSpaces[GwSystem.chosenStarSpaceIndex] + 1;

    flyGuyWarioBoard_ComRank = MBPlayerRankGet(flyGuyWarioBoard_PlayerNo);
    if (GwPlayer[flyGuyWarioBoard_PlayerNo].cpu_difficulty_copy == 0) {
        flyGuyWarioBoard_ComChanceTbl = (Unk_800F8260_FlyGuyWarioBoard *) &flyGuyWarioBoard_ComChancesEasy;
    } else {
        flyGuyWarioBoard_ComChanceTbl = (Unk_800F8260_FlyGuyWarioBoard *) &flyGuyWarioBoard_ComChances;
    }
    if (GwCommon.boardWork[15] == 0) {
        switch (space) {
            case 7:
            lastSpace:
                if (GwPlayer[flyGuyWarioBoard_PlayerNo].coins >= 40) {
                    if (MBRand(100.0f) < ((u8 *) flyGuyWarioBoard_ComChanceTbl)[flyGuyWarioBoard_ComRank * 2]) {
                        flyGuyWarioBoard_ComChoice = 0;
                    } else {
                        flyGuyWarioBoard_ComChoice = 2;
                    }
                } else if (GwPlayer[flyGuyWarioBoard_PlayerNo].coins >= 20) {
                    if (MBDiceRollValueGet(flyGuyWarioBoard_PlayerNo) < 3) {
                        if (MBRand(100.0f) < ((u8 *) flyGuyWarioBoard_ComChanceTbl)[flyGuyWarioBoard_ComRank * 3 + 8]) {
                            flyGuyWarioBoard_ComChoice = 0;
                        } else {
                            flyGuyWarioBoard_ComChoice = 2;
                        }
                    } else {
                        if (MBRand(100.0f) < ((u8 *) flyGuyWarioBoard_ComChanceTbl)[flyGuyWarioBoard_ComRank * 3 + 9]) {
                            flyGuyWarioBoard_ComChoice = 0;
                        } else {
                            flyGuyWarioBoard_ComChoice = 2;
                        }
                    }
                } else {
                    flyGuyWarioBoard_ComChoice = 2;
                }
                break;
            case 2:
            case 4:
                if (GwPlayer[flyGuyWarioBoard_PlayerNo].coins >= 40) {
                    flyGuyWarioBoard_ComTargetPick(20);
                } else if (GwPlayer[flyGuyWarioBoard_PlayerNo].coins >= 20) {
                    flyGuyWarioBoard_ComTargetPick(40);
                } else {
                    flyGuyWarioBoard_ComChoice = 2;
                }
                break;
            case 1:
            case 3:
            case 5:
            case 6:
                flyGuyWarioBoard_ComChoice = 2;
                break;
        }
    } else {
        switch (space) {
            case 7:
                goto lastSpace;
            case 1:
                if (GwPlayer[flyGuyWarioBoard_PlayerNo].coins >= 40) {
                    flyGuyWarioBoard_ComTargetPick(61);
                } else if (GwPlayer[flyGuyWarioBoard_PlayerNo].coins >= 20) {
                    flyGuyWarioBoard_ComTargetPick(81);
                } else {
                    flyGuyWarioBoard_ComChoice = 2;
                }
                break;
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                flyGuyWarioBoard_ComChoice = 2;
                break;
        }
    }
}

// Makes the choice of a computer player and picks the player to bring. It lets the Fly Guy go when that player is not on the path 3.
void flyGuyWarioBoard_ComChoiceMake(void) {
    s32 counts[4];
    s32 i;
    s32 pick;
    s32 rank;

    for (i = 0; i < 4; i++) {
        counts[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        counts[MBPlayerRankGet(i)]++;
    }
    for (i = 0; i < 4; i++) {
        flyGuyWarioBoard_RankPlayerNo[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        // Sorts the players by rank. Players with the same rank get the next free places
        rank = MBPlayerRankGet(i);
        while (1) {
            if (flyGuyWarioBoard_RankPlayerNo[rank] == -1) {
                break;
            }
            rank++;
        }
        flyGuyWarioBoard_RankPlayerNo[rank] = i;
    }
    flyGuyWarioBoard_ComChoice = flyGuyWarioBoard_ComTargetNo = flyGuyWarioBoard_ComTargetRank = -1;
    flyGuyWarioBoard_ComThink();
    if (flyGuyWarioBoard_ComChoice == -1) {
        flyGuyWarioBoard_ComChoice = 2;
    }
    if (flyGuyWarioBoard_ComChoice == 1) {
        while (counts[flyGuyWarioBoard_ComTargetRank] == 0) {
            flyGuyWarioBoard_ComTargetRank--;
        }
        rank = MBPlayerRankGet(flyGuyWarioBoard_PlayerNo);
        if (rank == flyGuyWarioBoard_ComTargetRank) {
            counts[rank]--;
        }
        pick = rand8() % counts[flyGuyWarioBoard_ComTargetRank];
        for (i = 0; i < 4; i++) {
            if (i != flyGuyWarioBoard_PlayerNo && flyGuyWarioBoard_ComTargetRank == MBPlayerRankGet(i)) {
                if (pick == 0) {
                    flyGuyWarioBoard_ComTargetNo = i;
                    break;
                }
                pick--;
            }
        }
        if (GwPlayer[flyGuyWarioBoard_ComTargetNo].cur_chain != 3) {
            flyGuyWarioBoard_ComChoice = 2;
        }
    }
}

// Lets the player choose what the Fly Guy does and returns the number of the choice.
s32 flyGuyWarioBoard_ChoiceGet(s32 winId, u8 *enabled) {
    s16 input[4];
    s32 presses = 0;
    u8 mask[4] = { 1, 2, 4, 8 };
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        if (i == flyGuyWarioBoard_PlayerNo) {
            if (GwPlayer[i].flags & 1) {
                flyGuyWarioBoard_ComChoiceMake();
                presses = flyGuyWarioBoard_ComChoice + 1;
                input[GwPlayer[i].port] = D_JPAD;
            } else {
                HuWinPadMaskSet(winId, (s16) mask[GwPlayer[i].port]);
                input[GwPlayer[i].port] = -1;
            }
        } else {
            input[GwPlayer[i].port] = 0;
        }
    }
    if (presses != 0) {
        HuWinAttrChange(winId, 2, 2);
        for (j = 0; presses != 0; j++) {
            presses--;
            if (presses == 0) {
                input[GwPlayer[flyGuyWarioBoard_PlayerNo].port] = A_BUTTON;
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
            HuWinChoiceDisable(winId, i);
        }
    }
    i = 0;
    do {
        i = HuWinChoiceWait(winId, i, 1);
    } while (enabled[i] == 0);
    return i;
}

// Lets the player choose whom to bring. Returns -1 after a cancel.
s32 flyGuyWarioBoard_PlayerChoiceGet(s32 winId, u8 *enabled) {
    s16 input[4];
    s32 presses = 0;
    u8 mask[4] = { 1, 2, 4, 8 };
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i == flyGuyWarioBoard_PlayerNo) {
            if (GwPlayer[i].flags & 1) {
                presses = flyGuyWarioBoard_ComTargetNo;
                presses += (presses < i);
                input[GwPlayer[i].port] = D_JPAD;
            } else {
                HuWinPadMaskSet(winId, (s16) mask[GwPlayer[i].port]);
                input[GwPlayer[i].port] = -1;
            }
        } else {
            input[GwPlayer[i].port] = 0;
        }
    }
    if (presses != 0) {
        HuWinAttrChange(winId, 2, 2);
        while (presses != 0) {
            presses--;
            if (presses == 0) {
                input[GwPlayer[flyGuyWarioBoard_PlayerNo].port] = A_BUTTON;
            }
            HuWinComKeyWait(input[0], input[1], input[2], input[3], 0x10);
        }
    } else {
        HuWinComKeyGet(input[0], input[1], input[2], input[3]);
    }
    for (i = 0; i < 3; i++) {
        if (enabled[i] == 0) {
            HuWinChoiceDisable(winId, i);
        }
    }
    i = 0;
    do {
        i = HuWinChoiceWait(winId, i, 0);
    } while (i != -1 && enabled[i] == 0);
    return i;
}

// The Fly Guy floats up and down. work[0] is how far.
void flyGuyWarioBoard_FlyGuyMain(omObjData* obj) {
    Object* model = flyGuyWarioBoard_FlyGuyModel;

    model->height = ((sinf((obj->rot.y * (M_PI/180))) * obj->work[0]) + obj->trans.y);
    obj->rot.y += 10.0f;
    if (obj->rot.y >= 360.0f) {
        obj->rot.y -= 360.0f;
    }
}

// The player who was brought floats up and down with the Fly Guy.
void flyGuyWarioBoard_CarriedMain(omObjData* obj) {
    Object* model = flyGuyWarioBoard_CarriedModel;

    model->height = ((sinf((obj->rot.y * (M_PI/180))) * obj->work[0]) + obj->trans.y);
    obj->rot.y += 10.0f;
    if (obj->rot.y >= 360.0f) {
        obj->rot.y -= 360.0f;
    }
}

// "selectPlayer" skips the first question, "retry" asks it again after a cancel.
// The scene itself. omovlevtno 1: back from the map, 2: back from the map to the question whom to bring.
void flyGuyWarioBoard_Main(void) {
    u8 enabled[4];
    s32 window;
    s32 choice;
    f32 time;
    f32 angle;
    s32 i;
    s32 count;

    if (omovlevtno == 0) {
        MBMusicFadeDown();
        HuPrcSleep(16);
        PlaySound(0xC9);
        HuPrcSleep(10);
    } else {
        HuPrcSleep(8);
    }
    // boardWork[1] tells the board what to do. -1: nothing, 0 to 3: bring this player, 4: carry the player to Bowser
    GwCommon.boardWork[1] = -1;
    if (omovlevtno == 2) {
        goto selectPlayer;
    }
retry:
    window = CreateTextWindow(80, 40, 17, 6);
    for (i = 0; i < 2; i++) {
        if (GwPlayer[flyGuyWarioBoard_PlayerNo].coins < flyGuyWarioBoard_CostTbl[i]) {
            HuWinInsertMesSet(window, "\001", i);
            enabled[i] = 0;
        } else {
            HuWinInsertMesSet(window, "\010", i);
            enabled[i] = 1;
        }
    }
    enabled[2] = enabled[3] = 1;
    LoadStringIntoWindow(window, (void *) 0x1C7, -1, -1);
    HuWinMesSpeedSet(window, 0);
    ShowTextWindow(window);
    while (HuWinStatGet(window) != 0) {
        HuPrcVSleep();
    }
    choice = flyGuyWarioBoard_ChoiceGet(window, enabled);
    HideTextWindow(window);
    if (choice == 3) {
        flyGuyWarioBoard_MapRequest = 1;
    } else if (choice == 2) {
        window = CreateTextWindow(120, 60, 11, 2);
        LoadStringIntoWindow(window, (void *) 0x1CB, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        sMBWinInputExec(window, flyGuyWarioBoard_PlayerNo);
        HideTextWindow(window);
        GwCommon.boardWork[1] = -1;
    } else if (choice == 0) {
        MBCoinTakeCreate(flyGuyWarioBoard_PlayerNo, -flyGuyWarioBoard_CostTbl[0]);
        HuPrcSleep(30);
        window = CreateTextWindow(120, 60, 8, 2);
        LoadStringIntoWindow(window, (void *) 0x1C8, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        sMBWinInputExec(window, flyGuyWarioBoard_PlayerNo);
        HideTextWindow(window);
        PlaySound(0xCE);
        GwCommon.boardWork[1] = 4;
        MBMotionShiftSetQuick(flyGuyWarioBoard_PlayerModel, 0, 2);
        MBTweenTurnCreate(0, &flyGuyWarioBoard_PlayerTurnPos, 20, flyGuyWarioBoard_PlayerModel);
        HuPrcSleep(10);
        MBTweenMoveCreate(0, &flyGuyWarioBoard_FlyGuyPickUpPos, 15, flyGuyWarioBoard_FlyGuyModel);
        HuPrcSleep(11);
        if (GwPlayer[flyGuyWarioBoard_PlayerNo].character == 5) {
            MBMotionShiftSetQuick(flyGuyWarioBoard_PlayerModel, 1, 0);
        } else {
            MBMotionShiftSetQuick(flyGuyWarioBoard_PlayerModel, 1, 2);
        }
        PlaySound(0xCD);
        HuPrcSleep(4);
        omDelObj(flyGuyWarioBoard_FlyGuyObj);
        flyGuyWarioBoard_FlyGuyObj = NULL;
        time = 0.0f;
        for (i = 0; i < 90; i++) {
            flyGuyWarioBoard_PlayerModel->height += 5.0f;
            flyGuyWarioBoard_FlyGuyModel->height += 5.0f;
            angle = time * (M_PI / 180);
            flyGuyWarioBoard_FlyGuyModel->coords.x = sinf(angle) * 10.0f + flyGuyWarioBoard_FlyGuyPickUpPos.x;
            flyGuyWarioBoard_PlayerModel->coords.x = sinf(angle) * 10.0f + flyGuyWarioBoard_PlayerPos.x;
            time += 10.0f;
            if (time >= 360.0f) {
                time -= 360.0f;
            }
            HuPrcVSleep();
        }
    } else {
selectPlayer:
        window = CreateTextWindow(120, 40, 15, 5);
        for (i = 0, count = 0; i < 4; i++) {
            enabled[i] = 1;
            if (i != flyGuyWarioBoard_PlayerNo) {
                HuWinInsertMesSet(window, (void *) mbCharNameMesTbl[GwPlayer[i].character], count++);
            }
        }
        LoadStringIntoWindow(window, (void *) 0x1C9, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
        choice = flyGuyWarioBoard_PlayerChoiceGet(window, enabled);
        HideTextWindow(window);
        if (choice == -1) {
            goto retry;
        }
        if (choice == 3) {
            flyGuyWarioBoard_MapRequest = 2;
        } else {
            MBCoinTakeCreate(flyGuyWarioBoard_PlayerNo, -flyGuyWarioBoard_CostTbl[1]);
            HuPrcSleep(30);
            window = CreateTextWindow(120, 60, 10, 2);
            LoadStringIntoWindow(window, (void *) 0x1CA, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            sMBWinInputExec(window, flyGuyWarioBoard_PlayerNo);
            HideTextWindow(window);
            GwCommon.boardWork[1] = choice;
            if (choice >= flyGuyWarioBoard_PlayerNo) {
                GwCommon.boardWork[1] = choice + 1;
            }
            omDelObj(flyGuyWarioBoard_FlyGuyObj);
            flyGuyWarioBoard_FlyGuyObj = NULL;
            PlaySound(0xCE);
            flyGuyWarioBoard_FlyGuyModel->height = 50.0f;
            for (i = 0; i < 50; i++) {
                flyGuyWarioBoard_FlyGuyModel->height += 10.0f;
                HuPrcVSleep();
            }
            flyGuyWarioBoard_CarriedModel = MBModelCreate(MBPlayerModelNoGet(GwCommon.boardWork[1]), (void *) flyGuyWarioBoard_PlayerMotions[GwPlayer[GwCommon.boardWork[1]].character]);
            flyGuyWarioBoard_CarriedModel->coords.x = flyGuyWarioBoard_FlyGuyModel->coords.x;
            flyGuyWarioBoard_CarriedModel->coords.y = flyGuyWarioBoard_FlyGuyModel->coords.y;
            flyGuyWarioBoard_CarriedModel->coords.z = flyGuyWarioBoard_FlyGuyModel->coords.z;
            flyGuyWarioBoard_CarriedModel->height = flyGuyWarioBoard_FlyGuyModel->height - 50.0f;
            HuCharFaceMotionLoad(*flyGuyWarioBoard_CarriedModel->omObj1->model, GwPlayer[GwCommon.boardWork[1]].character, 0x80);
            MBVecDirGet(&flyGuyWarioBoard_CarriedModel->coords, &flyGuyWarioBoard_PlayerModel->coords, &flyGuyWarioBoard_CarriedModel->rot);
            flyGuyWarioBoard_FlyGuyModel->coords.x = flyGuyWarioBoard_FlyGuyBringPos.x;
            flyGuyWarioBoard_FlyGuyModel->coords.z = flyGuyWarioBoard_FlyGuyBringPos.z;
            for (i = 0; i < 95; i++) {
                flyGuyWarioBoard_CarriedModel->height -= 5.0f;
                flyGuyWarioBoard_FlyGuyModel->height -= 5.0f;
                HuPrcVSleep();
                if (i == 20) {
                    PlaySound(0xD3);
                }
            }
            flyGuyWarioBoard_FlyGuyObj = omAddObj(0x1000, 0, 0, -1, flyGuyWarioBoard_FlyGuyMain);
            flyGuyWarioBoard_FlyGuyObj->trans.y = flyGuyWarioBoard_FlyGuyModel->height;
            flyGuyWarioBoard_FlyGuyObj->rot.y = 180.0f;
            flyGuyWarioBoard_FlyGuyObj->work[0] = 6;
            flyGuyWarioBoard_CarriedObj = omAddObj(0x1000, 0, 0, -1, flyGuyWarioBoard_CarriedMain);
            flyGuyWarioBoard_CarriedObj->trans.y = flyGuyWarioBoard_CarriedModel->height;
            flyGuyWarioBoard_CarriedObj->rot.y = 180.0f;
            flyGuyWarioBoard_CarriedObj->work[0] = 6;
            HuPrcSleep(60);
        }
    }
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Closes the scene after the fade out. Returns to the board, or shows the map and starts the scene again.
void flyGuyWarioBoard_ExitWait(void) {
    if (WipeStatGet() == 0) {
        flyGuyWarioBoard_BackKill();
        flyGuyWarioBoard_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        if (flyGuyWarioBoard_MapRequest == 0) {
            omOvlReturnEx(1);
            return;
        }
        MBEventEnd();
        MBEventReturnCall(0x52, flyGuyWarioBoard_MapRequest);
    }
}

// Starts the fade out when the scene has ended.
void flyGuyWarioBoard_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        if (flyGuyWarioBoard_MapRequest != 0) {
            InitFadeOut(6, 8);
        } else {
            InitFadeOut(1, 16);
        }
        obj->func_ptr = &flyGuyWarioBoard_ExitWait;
    }
}

// Creates the models of the scene.
void flyGuyWarioBoard_ModelInit(void) {
    Object *model;
    Object *model2;
    omObjData *obj;

    MBModelInit();
    model = MBModelCreate(0x10, NULL);
    flyGuyWarioBoard_FlyGuyModel = model;
    model->coords.x = flyGuyWarioBoard_FlyGuyPos.x;
    model->coords.y = flyGuyWarioBoard_FlyGuyPos.y;
    model->coords.z = flyGuyWarioBoard_FlyGuyPos.z;
    model->height = 50.0f;
    obj = omAddObj(0x1000, 0, 0, -1, flyGuyWarioBoard_FlyGuyMain);
    flyGuyWarioBoard_FlyGuyObj = obj;
    obj->trans.y = 50.0f;
    obj->rot.y = 0.0f;
    obj->work[0] = 3;
    model2 = MBModelCreate(MBPlayerModelNoGet(flyGuyWarioBoard_PlayerNo) & 0xFF, (void *) flyGuyWarioBoard_PlayerMotions[GwPlayer[flyGuyWarioBoard_PlayerNo].character]);
    flyGuyWarioBoard_PlayerModel = model2;
    model2->coords.x = flyGuyWarioBoard_PlayerPos.x;
    model2->coords.y = flyGuyWarioBoard_PlayerPos.y;
    model2->coords.z = flyGuyWarioBoard_PlayerPos.z;
    MBVecDirGet(&model2->coords, &flyGuyWarioBoard_FlyGuyModel->coords, &model2->rot);
    MBVecDirGet(&flyGuyWarioBoard_FlyGuyModel->coords, &flyGuyWarioBoard_PlayerModel->coords, &flyGuyWarioBoard_FlyGuyModel->rot);
}

// Removes the models of the scene.
void flyGuyWarioBoard_ModelKill(void) {
    if (flyGuyWarioBoard_FlyGuyObj != NULL) {
        omDelObj(flyGuyWarioBoard_FlyGuyObj);
    }
    if (flyGuyWarioBoard_CarriedObj != NULL) {
        omDelObj(flyGuyWarioBoard_CarriedObj);
    }
    if (flyGuyWarioBoard_CarriedModel != NULL) {
        MBModelKill(flyGuyWarioBoard_CarriedModel);
    }
    MBModelKill(flyGuyWarioBoard_PlayerModel);
    MBModelKill(flyGuyWarioBoard_FlyGuyModel);
}

// Sets up the camera and loads the background picture.
void flyGuyWarioBoard_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
    LoadBackgroundIndex(0x20);
}

// Removes the background picture.
void flyGuyWarioBoard_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
