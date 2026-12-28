// Board scene on Luigi's Engine Room: for 20 coins the red and the blue doors trade places.
#include "engine/process.h"
#include "292020.h"

s32 MBDiceRollValueGet(s32);

extern s32 moveDoorsLuigiBoard_ComChances0[];
extern s32 moveDoorsLuigiBoard_ComChances1[];
extern s32 moveDoorsLuigiBoard_ComChances2[];
extern s32 moveDoorsLuigiBoard_ComChances3[];
extern s32 moveDoorsLuigiBoard_ComChances4[];
extern s32 moveDoorsLuigiBoard_ComChances5[];
extern s32 moveDoorsLuigiBoard_ComChances6[];
extern char moveDoorsLuigiBoard_ComChances7[];

s32 moveDoorsLuigiBoard_IsMapRequested = 0; // the player wants to see the map first
Vec3f moveDoorsLuigiBoard_KeeperPos = { -80.0f, 0.0f, 1310.0f };
Vec3f moveDoorsLuigiBoard_PlayerPos = { 80.0f, 0.0f, 1520.0f };
s32 moveDoorsLuigiBoard_KeeperMotions[] = { 2, 0xA00CF, 0xA00D0 }; // motion files: how many, then their numbers
// chances in percent, one byte for each case in ComChoiceGet
s32 moveDoorsLuigiBoard_ComChances0[] = { 0x325005, 0x5A05325A, 0x55A0532, 0x505A0550, 0x4B5A6450, 0x4B5A6405 };
s32 moveDoorsLuigiBoard_ComChances1[] = { 0x53C3C1E, 0x3C143C3C, 0x1E3C143C, 0x3C3C143C, 0x3C46503C, 0x3C46500A };
s32 moveDoorsLuigiBoard_ComChances2[] = { 0x32500032, 0x505A0046, 0x50000050, 0x4B5A6400, 0x504B5A64, 0xF050000 };
s32 moveDoorsLuigiBoard_ComChances3[] = { 0x3C3C053C, 0x3C3C053C, 0x4605053C, 0x3C465005, 0x3C3C4650, 0x1E140A00 };
s32 moveDoorsLuigiBoard_ComChances4[] = { 0x5284B5A, 0x64050500 };
s32 moveDoorsLuigiBoard_ComChances5[] = { 0x143C3C46, 0x500A0A00 };
s32 moveDoorsLuigiBoard_ComChances6[] = { 0x3C4B5A64, 0x53C4B5A, 0x64050000 };
char moveDoorsLuigiBoard_ComChances7[] = "(<FP\n(<FP\n";

MoveDoorsChanceTbl moveDoorsLuigiBoard_ComChanceTbl = { // two tables for each state of the doors, the second one for difficulty 0
    {
        moveDoorsLuigiBoard_ComChances0, moveDoorsLuigiBoard_ComChances1, moveDoorsLuigiBoard_ComChances2,
        moveDoorsLuigiBoard_ComChances3, moveDoorsLuigiBoard_ComChances4, moveDoorsLuigiBoard_ComChances5,
        moveDoorsLuigiBoard_ComChances6, moveDoorsLuigiBoard_ComChances7,
    },
};

// Overlay entry: sets up the scene.
void moveDoorsLuigiBoard_OvlEntry(void) {
    moveDoorsLuigiBoard_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    moveDoorsLuigiBoard_BackInit();
    moveDoorsLuigiBoard_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(moveDoorsLuigiBoard_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &moveDoorsLuigiBoard_ExitCheck);

    if (omovlevtno != 0) {
        SetFadeInTypeAndTime(6, 8);
    } else {
        SetFadeInTypeAndTime(1, 16);
    }
}

// Decides for a computer player. 1: move the doors, 2: do not. The chance comes from a table, by the place of the star, the dice roll, the coins and
// the rank.
s32 moveDoorsLuigiBoard_ComChoiceGet(void) {
    s32 star = GwSystem.starSpaces[GwSystem.chosenStarSpaceIndex] + 1;
    MoveDoorsChanceTbl chances = moveDoorsLuigiBoard_ComChanceTbl;
    s32 column = 0;
    s32 row;
    s32 rank;
    u8 *chance;

    if (GwPlayer[moveDoorsLuigiBoard_PlayerNo].coins < 20) {
        return 2;
    }
    // boardWork[0]: which doors are open, boardWork[2]: on which side the player stands
    if (GwCommon.boardWork[0] == 0) {
        if (GwCommon.boardWork[2] == 1) {
            row = GwPlayer[moveDoorsLuigiBoard_PlayerNo].cpu_difficulty_copy == 0;
            switch (star) {
                case 1:
                    if (MBDiceRollValueGet(moveDoorsLuigiBoard_PlayerNo) < 5) {
                        column = 0;
                    } else if (MBDiceRollValueGet(moveDoorsLuigiBoard_PlayerNo) < 8) {
                        if (GwPlayer[moveDoorsLuigiBoard_PlayerNo].coins < 40) {
                            column = 1;
                        } else {
                            column = 2;
                        }
                    } else {
                        if (GwPlayer[moveDoorsLuigiBoard_PlayerNo].coins < 40) {
                            column = 3;
                        } else {
                            column = 4;
                        }
                    }
                    break;
                case 3:
                    if (MBDiceRollValueGet(moveDoorsLuigiBoard_PlayerNo) < 5) {
                        column = 5;
                    } else if (MBDiceRollValueGet(moveDoorsLuigiBoard_PlayerNo) < 7) {
                        column = GwPlayer[moveDoorsLuigiBoard_PlayerNo].coins < 40 ? 6 : 7;
                    } else {
                        column = GwPlayer[moveDoorsLuigiBoard_PlayerNo].coins < 40 ? 8 : 9;
                    }
                    break;
                case 4:
                    if (MBDiceRollValueGet(moveDoorsLuigiBoard_PlayerNo) < 5) {
                        column = 10;
                    } else if (GwPlayer[moveDoorsLuigiBoard_PlayerNo].coins < 40) {
                        column = 11;
                    } else {
                        column = GwPlayer[moveDoorsLuigiBoard_PlayerNo].coins < 59 ? 12 : 13;
                    }
                    break;
                case 6:
                    if (MBDiceRollValueGet(moveDoorsLuigiBoard_PlayerNo) < 5) {
                        column = 14;
                    } else if (GwPlayer[moveDoorsLuigiBoard_PlayerNo].coins < 40) {
                        column = 15;
                    } else {
                        rank = MBPlayerRankGet(moveDoorsLuigiBoard_PlayerNo);
                        switch (rank) {
                            case 0:
                                column = 16;
                                break;
                            case 3:
                                column = 18;
                                break;
                            default:
                                column = 17;
                                break;
                        }
                    }
                    break;
                default:
                    if (MBDiceRollValueGet(moveDoorsLuigiBoard_PlayerNo) < 5) {
                        if (GwPlayer[moveDoorsLuigiBoard_PlayerNo].coins < 40) {
                            column = 19;
                        } else {
                            rank = MBPlayerRankGet(moveDoorsLuigiBoard_PlayerNo);
                            switch (rank) {
                                case 0:
                                    column = 20;
                                    break;
                                case 3:
                                    column = 22;
                                    break;
                                default:
                                    column = 21;
                                    break;
                            }
                        }
                    } else {
                        column = 23;
                    }
                    break;
            }
        } else {
            row = GwPlayer[moveDoorsLuigiBoard_PlayerNo].cpu_difficulty_copy == 0 ? 3 : 2;
            switch (star) {
                case 1:
                case 3:
                    if (MBDiceRollValueGet(moveDoorsLuigiBoard_PlayerNo) < 5) {
                        column = GwPlayer[moveDoorsLuigiBoard_PlayerNo].coins < 40 ? 0 : 1;
                    } else {
                        column = 2;
                    }
                    break;
                case 4:
                    if (MBDiceRollValueGet(moveDoorsLuigiBoard_PlayerNo) < 5) {
                        if (GwPlayer[moveDoorsLuigiBoard_PlayerNo].coins < 40) {
                            column = 3;
                        } else {
                            column = GwPlayer[moveDoorsLuigiBoard_PlayerNo].coins < 59 ? 4 : 5;
                        }
                    } else {
                        column = 6;
                    }
                    break;
                case 6:
                    if (MBDiceRollValueGet(moveDoorsLuigiBoard_PlayerNo) < 5) {
                        if (GwPlayer[moveDoorsLuigiBoard_PlayerNo].coins < 40) {
                            column = 7;
                        } else {
                            column = 8;
                        }
                    } else {
                        column = 9;
                    }
                    break;
                case 2:
                    if (MBDiceRollValueGet(moveDoorsLuigiBoard_PlayerNo) < 5) {
                        column = 10;
                    } else if (GwPlayer[moveDoorsLuigiBoard_PlayerNo].coins < 40) {
                        column = 11;
                    } else {
                        rank = MBPlayerRankGet(moveDoorsLuigiBoard_PlayerNo);
                        switch (rank) {
                            case 0:
                                column = 12;
                                break;
                            case 3:
                                column = 14;
                                break;
                            default:
                                column = 13;
                                break;
                        }
                    }
                    break;
                case 5:
                case 7:
                    if (MBDiceRollValueGet(moveDoorsLuigiBoard_PlayerNo) < 5) {
                        column = 15;
                    } else if (MBDiceRollValueGet(moveDoorsLuigiBoard_PlayerNo) < 9) {
                        if (GwPlayer[moveDoorsLuigiBoard_PlayerNo].coins < 40) {
                            column = 16;
                        } else {
                            rank = MBPlayerRankGet(moveDoorsLuigiBoard_PlayerNo);
                            switch (rank) {
                                case 0:
                                    column = 17;
                                    break;
                                case 3:
                                    column = 19;
                                    break;
                                default:
                                    column = 18;
                                    break;
                            }
                        }
                    } else {
                        rank = MBPlayerRankGet(moveDoorsLuigiBoard_PlayerNo);
                        switch (rank) {
                            case 0:
                                column = 20;
                                break;
                            case 3:
                                column = 22;
                                break;
                            default:
                                column = 21;
                                break;
                        }
                    }
                    break;
            }
        }
    } else if (GwCommon.boardWork[2] == 1) {
        row = GwPlayer[moveDoorsLuigiBoard_PlayerNo].cpu_difficulty_copy == 0 ? 5 : 4;
        if (star == 6) {
            if (MBDiceRollValueGet(moveDoorsLuigiBoard_PlayerNo) < 2) {
                column = 0;
            } else if (MBDiceRollValueGet(moveDoorsLuigiBoard_PlayerNo) < 4) {
                if (GwPlayer[moveDoorsLuigiBoard_PlayerNo].coins < 40) {
                    column = 1;
                } else {
                    rank = MBPlayerRankGet(moveDoorsLuigiBoard_PlayerNo);
                    switch (rank) {
                        case 0:
                            column = 2;
                            break;
                        case 3:
                            column = 4;
                            break;
                        default:
                            column = 3;
                            break;
                    }
                }
            } else {
                column = 5;
            }
        } else {
            column = 6;
        }
    } else {
        row = GwPlayer[moveDoorsLuigiBoard_PlayerNo].cpu_difficulty_copy == 0 ? 7 : 6;
        if (star == 6) {
            if (MBDiceRollValueGet(moveDoorsLuigiBoard_PlayerNo) < 2) {
                if (GwPlayer[moveDoorsLuigiBoard_PlayerNo].coins < 40) {
                    column = 0;
                } else {
                    rank = MBPlayerRankGet(moveDoorsLuigiBoard_PlayerNo);
                    switch (rank) {
                        case 0:
                            column = 1;
                            break;
                        case 3:
                            column = 3;
                            break;
                        default:
                            column = 2;
                            break;
                    }
                }
            } else if (MBDiceRollValueGet(moveDoorsLuigiBoard_PlayerNo) < 4) {
                column = 4;
            } else if (GwPlayer[moveDoorsLuigiBoard_PlayerNo].coins < 40) {
                column = 5;
            } else {
                rank = MBPlayerRankGet(moveDoorsLuigiBoard_PlayerNo);
                switch (rank) {
                    case 0:
                        column = 6;
                        break;
                    case 3:
                        column = 8;
                        break;
                    default:
                        column = 7;
                        break;
                }
            }
        } else {
            column = 9;
        }
    }
    chance = chances.rows[row];
    if (MBRand(100.0f) < chance[column]) {
        return 1;
    }
    return 2;
}

void HuWinChoiceDisable(s32 arg0, s16 arg1);

// Lets the player choose in the window and returns the number of the choice. For a computer player the key presses are made here.
s32 moveDoorsLuigiBoard_ChoiceGet(s32 winId, u8 *enabled) {
    s16 input[4];
    s32 presses = 0;
    u8 mask[4] = { 1, 2, 4, 8 };
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        if (i == moveDoorsLuigiBoard_PlayerNo) {
            if (GwPlayer[i].flags & 1) {
                presses = moveDoorsLuigiBoard_ComChoiceGet();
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
                input[GwPlayer[moveDoorsLuigiBoard_PlayerNo].port] = A_BUTTON;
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
    for (i = 0; i < 1; i++) {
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

// The scene itself: the door keeper asks for 20 coins and moves the doors.
void moveDoorsLuigiBoard_Main(void) {
    s8 enabled[3];
    s32 win;
    s32 choice;

    if (omovlevtno == 0) {
        MBMusicFadeDown();
        HuPrcSleep(0x10);
        PlaySound(0xDA);
        HuPrcSleep(10);
    } else {
        HuPrcSleep(8);
    }
    
    win = CreateTextWindow(0x3C, 0x28, 0x11, 7);
    
    if (GwPlayer[moveDoorsLuigiBoard_PlayerNo].coins < 0x14) {
        HuWinInsertMesSet(win, "\x01", 0);
        enabled[0] = 0;
    } else {
        HuWinInsertMesSet(win, "\x08", 0);
        enabled[0] = 1;
    }
    enabled[2] = 1;
    enabled[1] = 1;
    LoadStringIntoWindow(win, (void* )0x1D5, -1, -1);
    HuWinMesSpeedSet(win, 0);
    ShowTextWindow(win);

    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    
    choice = moveDoorsLuigiBoard_ChoiceGet(win, enabled);
    
    HideTextWindow(win);
    // 0: move the doors, 1: no, 2: see the map
    if (choice == 2) {
        moveDoorsLuigiBoard_IsMapRequested = 1;
    } else if (choice == 1) {
        win = CreateTextWindow(80, 60, 15, 3);
        LoadStringIntoWindow(win, (void* )0x1D7, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, moveDoorsLuigiBoard_PlayerNo);
        HideTextWindow(win);
        // boardWork[1] tells the board to move the doors
        GwCommon.boardWork[1] = 0;
    } else {
        MBCoinTakeCreate(moveDoorsLuigiBoard_PlayerNo, -0x14);
        HuPrcSleep(30);
        GwCommon.boardWork[1] = 1;
        win = CreateTextWindow(0x50, 0x3C, 0xD, 3);
        LoadStringIntoWindow(win, (void* )0x1D6, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, moveDoorsLuigiBoard_PlayerNo);
        HideTextWindow(win);
        MBMotionShiftSetQuick(moveDoorsLuigiBoard_KeeperModel, 0, 0);
        MBPlayerVibrateSet(moveDoorsLuigiBoard_PlayerNo, 1);
        PlaySound(0xE1);
        HuPrcSleep(15);
    }
    
    omSysExitReq = 1;
    
    while (1) {
        HuPrcVSleep();
    }
}

// Closes the scene after the fade out. Returns to the board, or shows the map and starts the scene again.
void moveDoorsLuigiBoard_ExitWait(void) {
    if (WipeStatGet() == 0) {
        moveDoorsLuigiBoard_BackKill();
        moveDoorsLuigiBoard_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        if (moveDoorsLuigiBoard_IsMapRequested == 0) {
            omOvlReturnEx(1);
            return;
        }
        MBEventEnd();
        MBEventReturnCall(85, moveDoorsLuigiBoard_IsMapRequested);
    }
}

// Starts the fade out when the scene has ended.
void moveDoorsLuigiBoard_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        if (moveDoorsLuigiBoard_IsMapRequested != 0) {
            InitFadeOut(6, 8);
        } else {
            InitFadeOut(1, 16);
        }
        obj->func_ptr = &moveDoorsLuigiBoard_ExitWait;
    }
}

// Creates the models of the scene.
void moveDoorsLuigiBoard_ModelInit(void) {
    MBModelInit();
    moveDoorsLuigiBoard_KeeperModel = MBModelCreate(0x11, moveDoorsLuigiBoard_KeeperMotions);
    moveDoorsLuigiBoard_KeeperModel->coords.x = moveDoorsLuigiBoard_KeeperPos.x;
    moveDoorsLuigiBoard_KeeperModel->coords.y = moveDoorsLuigiBoard_KeeperPos.y;
    moveDoorsLuigiBoard_KeeperModel->coords.z = moveDoorsLuigiBoard_KeeperPos.z;
    MBMotionSet(moveDoorsLuigiBoard_KeeperModel, 1, 2);
    moveDoorsLuigiBoard_PlayerModel = MBModelCreate(MBPlayerModelNoGet(moveDoorsLuigiBoard_PlayerNo), mbPlayerMotTbl[GwPlayer[moveDoorsLuigiBoard_PlayerNo].character]);
    moveDoorsLuigiBoard_PlayerModel->coords.x = moveDoorsLuigiBoard_PlayerPos.x;
    moveDoorsLuigiBoard_PlayerModel->coords.y = moveDoorsLuigiBoard_PlayerPos.y;
    moveDoorsLuigiBoard_PlayerModel->coords.z = moveDoorsLuigiBoard_PlayerPos.z;
    MBVecDirGet(&moveDoorsLuigiBoard_PlayerModel->coords, &moveDoorsLuigiBoard_KeeperModel->coords, &moveDoorsLuigiBoard_PlayerModel->rot);
    MBVecDirGet(&moveDoorsLuigiBoard_KeeperModel->coords, &moveDoorsLuigiBoard_PlayerModel->coords, &moveDoorsLuigiBoard_KeeperModel->rot);
}

// Removes the models of the scene.
void moveDoorsLuigiBoard_ModelKill(void) {
    MBModelKill(moveDoorsLuigiBoard_PlayerModel);
    MBModelKill(moveDoorsLuigiBoard_KeeperModel);
}

// Sets up the camera and loads the background picture.
void moveDoorsLuigiBoard_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0U, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0U, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(41);
}

// Removes the background picture.
void moveDoorsLuigiBoard_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
