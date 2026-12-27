// Board scene on Yoshi's Tropical Island: a Thwomp blocks the way until the player pays more than the last one did.
#include "common.h"
#include "28ABA0.h"

void sMBWinInputExec(s32 winId, s32 playerNo);

extern s32 thwompTollYoshiBoard_MotionsMario[];
extern s32 thwompTollYoshiBoard_MotionsLuigi[];
extern s32 thwompTollYoshiBoard_MotionsPeach[];
extern s32 thwompTollYoshiBoard_MotionsYoshi[];
extern s32 thwompTollYoshiBoard_MotionsWario[];
extern s32 thwompTollYoshiBoard_MotionsDK[];

s32 thwompTollYoshiBoard_IsMapRequested = 0; // the player wants to see the map first
Vec3f thwompTollYoshiBoard_ThwompPos = { -80.0f, 0.0f, 1310.0f };
Vec3f thwompTollYoshiBoard_PlayerPos = { 80.0f, 0.0f, 1520.0f };
f32 thwompTollYoshiBoard_ThwompUpX = -80.0f;
f32 thwompTollYoshiBoard_ThwompUpY = 200.0f; // how high the Thwomp flies to let the player pass
f32 thwompTollYoshiBoard_ThwompUpZ = 1310.0f;
s32 thwompTollYoshiBoard_MotionsMario[] = { 1, 0x10001 }; // motion files: how many, then their numbers
s32 thwompTollYoshiBoard_MotionsLuigi[] = { 1, 0x20001 };
s32 thwompTollYoshiBoard_MotionsPeach[] = { 1, 0x60001 };
s32 thwompTollYoshiBoard_MotionsYoshi[] = { 1, 0x30001 };
s32 thwompTollYoshiBoard_MotionsWario[] = { 1, 0x40001 };
s32 thwompTollYoshiBoard_MotionsDK[] = { 1, 0x50001 };

s32*thwompTollYoshiBoard_PlayerMotions[] = { // the motion files of each character
    thwompTollYoshiBoard_MotionsMario, thwompTollYoshiBoard_MotionsLuigi, thwompTollYoshiBoard_MotionsPeach,
    thwompTollYoshiBoard_MotionsYoshi, thwompTollYoshiBoard_MotionsWario, thwompTollYoshiBoard_MotionsDK,
};

// Overlay entry: sets up the scene.
void thwompTollYoshiBoard_OvlEntry(void) {
    thwompTollYoshiBoard_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    thwompTollYoshiBoard_BackInit();
    thwompTollYoshiBoard_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(&thwompTollYoshiBoard_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &thwompTollYoshiBoard_ExitCheck);
    if (omovlevtno != 0) {
        SetFadeInTypeAndTime(6, 8);
    } else {
        SetFadeInTypeAndTime(1, 16);
    }
}

// Lets the player choose in the window and returns the number of the choice. For a computer player the key presses are made here.
s32 thwompTollYoshiBoard_ChoiceGet(s32 winId) {
    s16 input[4];
    s32 isCom = 0;
    u8 mask[4] = { 1, 2, 4, 8 };
    s32 i;

    GwCommon.boardWork[3] = 0;
    for (i = 0; i < 4; i++) {
        if (i == thwompTollYoshiBoard_PlayerNo) {
            if (GwPlayer[i].flags & 1) {
                isCom = 1;
                input[GwPlayer[i].port] = D_JPAD;
            } else {
                HuWinPadMaskSet(winId, mask[GwPlayer[i].port]);
                input[GwPlayer[i].port] = -1;
            }
        } else {
            input[GwPlayer[i].port] = 0;
        }
    }
    if (isCom) {
        HuWinAttrChange(winId, 2, 2);
        input[GwPlayer[thwompTollYoshiBoard_PlayerNo].port] = A_BUTTON;
        HuWinComKeyWait(input[0], input[1], input[2], input[3], MBWinComWaitGet());
    } else {
        HuWinComKeyGet(input[0], input[1], input[2], input[3]);
    }
    return HuWinChoiceWait(winId, 0, 1);
}

// How much a computer player pays: the lowest price and 0 to 4 coins on top, by chance and by how many coins it has. 50 at most.
s32 thwompTollYoshiBoard_ComTollGet(void) {
    s32 chance;
    s32 toll;

    chance = MBRand(100.0f);
    if ((GwCommon.boardWork[GwCommon.boardWork[2]] + 40) < GwPlayer[thwompTollYoshiBoard_PlayerNo].coins) {
        if (GwPlayer[thwompTollYoshiBoard_PlayerNo].cpu_difficulty_copy == 0) {
            toll = 1;
            if (chance >= 80) {
                toll = (-(chance >= 95) & 3) | 2;
            }
        } else {
            if (chance >= 60) {
                if (chance < 80) {
                    toll = 2;
                } else {
                    toll = 4;
                    if (chance < 90) {
                        toll = 3;
                    }
                }
            } else {
                toll = 1;
            }   
        }

    } else {
        if ((GwCommon.boardWork[GwCommon.boardWork[2]] + 20) < GwPlayer[thwompTollYoshiBoard_PlayerNo].coins) {
            if (GwPlayer[thwompTollYoshiBoard_PlayerNo].cpu_difficulty_copy != 0) {
                if (chance >= 70) {
                    toll = (-(chance >= 90) & 3) | 2;
                } else {
                    toll = 1;
                }
            } else {
                toll = 1;
                if (chance >= 80) {
                    toll = (-(chance >= 95) & 3) | 2;
                }
            }
        } else if ((GwPlayer[thwompTollYoshiBoard_PlayerNo].cpu_difficulty_copy == 0) || (toll = chance < 95, ((chance < 80) != 0))) {
            toll = 1;
        } else {
            toll = (-(chance >= 95) & 3) | 2;
        }
    }
    
    toll += GwCommon.boardWork[GwCommon.boardWork[2]];
    
    if (toll >= 51) {
        toll = 50;
    }
    
    if (GwPlayer[thwompTollYoshiBoard_PlayerNo].coins < toll) {
        toll = GwPlayer[thwompTollYoshiBoard_PlayerNo].coins;
    }
    
    return toll;
}

// The goto asks again after the player took back the price with B.
// The scene itself: the Thwomp asks for the toll and flies up when it is paid.
void thwompTollYoshiBoard_Main(void) {
    char text[8];
    s32 target = 0;
    s32 window;
    s32 amount;
    s32 answer;
    s32 wait;
    s32 frame;
    s32 shown;
    s32 choice;
    s32 i;

    if (omovlevtno == 0) {
        MBMusicFadeDown();
        HuPrcSleep(16);
        PlaySound(0xAA);
        HuPrcSleep(10);
    } else {
        HuPrcSleep(8);
    }
    // boardWork[2] tells which Thwomp this is. Its own entry holds the last price that was paid, 49 at most
    sprintf(text, "%d", GwCommon.boardWork[GwCommon.boardWork[2]] + 1);
    if (GwPlayer[thwompTollYoshiBoard_PlayerNo].coins < GwCommon.boardWork[GwCommon.boardWork[2]] + 1) {
        if (GwCommon.boardWork[GwCommon.boardWork[2]] + 1 == 1000) {
            window = CreateTextWindow(100, 40, 16, 5);
            HuWinInsertMesSet(window, text, 0);
            LoadStringIntoWindow(window, (void *) 0x1B4, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            sMBWinInputExec(window, thwompTollYoshiBoard_PlayerNo);
            HideTextWindow(window);
        } else {
            window = CreateTextWindow(120, 60, 14, 2);
            HuWinInsertMesSet(window, text, 0);
            if (GwCommon.boardWork[GwCommon.boardWork[2]] + 1 == 50) {
                LoadStringIntoWindow(window, (void *) 0x1B8, -1, -1);
            } else {
                LoadStringIntoWindow(window, (void *) 0x1B5, -1, -1);
            }
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            sMBWinInputExec(window, thwompTollYoshiBoard_PlayerNo);
            HideTextWindow(window);
        }
    } else {
retry:
        window = CreateTextWindow(120, 40, 13, 6);
        sprintf(text, "%d", GwCommon.boardWork[GwCommon.boardWork[2]] + 1);
        HuWinInsertMesSet(window, text, 0);
        if (GwCommon.boardWork[GwCommon.boardWork[2]] + 1 == 50) {
            LoadStringIntoWindow(window, (void *) 0x1B7, -1, -1);
        } else {
            LoadStringIntoWindow(window, (void *) 0x1AF, -1, -1);
        }
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
        choice = thwompTollYoshiBoard_ChoiceGet(window);
        HideTextWindow(window);
        // 0: pay, 1: no, 2: see the map
        if (choice == 2) {
            thwompTollYoshiBoard_IsMapRequested = 1;
        } else if (choice == 1) {
            window = CreateTextWindow(140, 60, 8, 2);
            LoadStringIntoWindow(window, (void *) 0x1B3, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            sMBWinInputExec(window, thwompTollYoshiBoard_PlayerNo);
            HideTextWindow(window);
        } else {
        window = CreateTextWindow(120, 60, 14, 5);
        LoadStringIntoWindow(window, (void *) 0x1B0, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        amount = GwCommon.boardWork[GwCommon.boardWork[2]] + 1;
        sprintf(text, "%-3d", amount);
        HuWinInsertMesSet(window, text, 0);
        HuWinAttrChange(window, 0, 4);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
        wait = 0;
        answer = -1;
        shown = -1;
        if (GwPlayer[thwompTollYoshiBoard_PlayerNo].flags & 1) {
            target = thwompTollYoshiBoard_ComTollGet();
        }
        frame = 0;
        while (1) {
            if (shown != amount) {
                sprintf(text, "\006%-3d", amount);
                LoadStringIntoWindow(window, text, 61, 32);
                shown = amount;
            }
            if (GwPlayer[thwompTollYoshiBoard_PlayerNo].flags & 1) {
                if (frame == 0) {
                    HuPrcSleep(MBWinComWaitGet());
                }
                frame++;
                if (wait == 16) {
                    if (target == amount) {
                            answer = 1;
                            PlaySound(0xF7);
                        } else {
                            amount++;
                        }
                    wait = 0;
                }
            } else {
                if (ContBtnTrg[GwPlayer[thwompTollYoshiBoard_PlayerNo].port] & A_BUTTON) {
                    answer = 1;
                    PlaySound(0xF7);
                } else if (ContBtnTrg[GwPlayer[thwompTollYoshiBoard_PlayerNo].port] & B_BUTTON) {
                    answer = 0;
                    PlaySound(0xF8);
                } else if (ContBtnRep[GwPlayer[thwompTollYoshiBoard_PlayerNo].port] & U_JPAD) {
                    if (GwPlayer[thwompTollYoshiBoard_PlayerNo].coins >= amount + 1) {
                        amount++;
                    }
                } else if (ContBtnRep[GwPlayer[thwompTollYoshiBoard_PlayerNo].port] & R_JPAD) {
                    if (amount + 10 <= GwPlayer[thwompTollYoshiBoard_PlayerNo].coins) {
                            amount += 10;
                        } else {
                            amount = GwPlayer[thwompTollYoshiBoard_PlayerNo].coins;
                        }
                } else if (ContBtnRep[GwPlayer[thwompTollYoshiBoard_PlayerNo].port] & D_JPAD) {
                    if (GwCommon.boardWork[GwCommon.boardWork[2]] + 1 <= amount - 1) {
                        amount--;
                    }
                } else if (ContBtnRep[GwPlayer[thwompTollYoshiBoard_PlayerNo].port] & L_JPAD) {
                    if (amount - 10 >= GwCommon.boardWork[GwCommon.boardWork[2]] + 1) {
                            amount -= 10;
                        } else {
                            amount = GwCommon.boardWork[GwCommon.boardWork[2]] + 1;
                        }
                }
                if (amount > 50) {
                    amount = 50;
                }
            }
            if (answer != -1) {
                break;
            }
            if (shown != amount) {
                PlaySound(0xF5);
            }
            wait++;
            HuPrcVSleep();
        }
        HideTextWindow(window);
        if (answer == 0) {
            goto retry;
        }
            MBCoinTakeCreate(thwompTollYoshiBoard_PlayerNo, -amount);
            HuPrcSleep(30);
            // The board lets the player pass
            GwCommon.boardWork[3] = 1;
            if (amount == 50) {
                GwCommon.boardWork[GwCommon.boardWork[2]] = 49;
            } else {
                GwCommon.boardWork[GwCommon.boardWork[2]] = amount;
            }
            window = CreateTextWindow(140, 60, 11, 1);
            LoadStringIntoWindow(window, (void *) 0x1B1, -1, -1);
            HuWinMesSpeedSet(window, 0);
            ShowTextWindow(window);
            sMBWinInputExec(window, thwompTollYoshiBoard_PlayerNo);
            HideTextWindow(window);
            for (i = 0; i < 20; i++) {
                thwompTollYoshiBoard_ThwompModel->height += thwompTollYoshiBoard_ThwompUpY / 20.0f;
                HuPrcVSleep();
            }
        }
    }
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Closes the scene after the fade out. Returns to the board, or shows the map and starts the scene again.
void thwompTollYoshiBoard_ExitWait(void) {
    if (WipeStatGet() == 0) {
        thwompTollYoshiBoard_BackKill();
        thwompTollYoshiBoard_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        if (thwompTollYoshiBoard_IsMapRequested == 0) {
            omOvlReturnEx(1);
            return;
        }
        MBEventEnd();
        MBEventReturnCall(0x4D, thwompTollYoshiBoard_IsMapRequested);
    }
}

// Starts the fade out when the scene has ended.
void thwompTollYoshiBoard_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        if (thwompTollYoshiBoard_IsMapRequested != 0) {
            InitFadeOut(6, 8);
        } else {
            InitFadeOut(1, 16);
        }
        obj->func_ptr = &thwompTollYoshiBoard_ExitWait;
    }
}

// Creates the models of the scene.
void thwompTollYoshiBoard_ModelInit(void) {
    MBModelInit();
    thwompTollYoshiBoard_ThwompModel = MBModelCreate(13, NULL);
    thwompTollYoshiBoard_ThwompModel->coords.x = thwompTollYoshiBoard_ThwompPos.x;
    thwompTollYoshiBoard_ThwompModel->coords.y = thwompTollYoshiBoard_ThwompPos.y;
    thwompTollYoshiBoard_ThwompModel->coords.z = thwompTollYoshiBoard_ThwompPos.z;
    HuVecCopyXYZ(&thwompTollYoshiBoard_ThwompModel->xScale, 2.0f, 2.0f, 2.0f);
    thwompTollYoshiBoard_PlayerModel = MBModelCreate(MBPlayerModelNoGet(thwompTollYoshiBoard_PlayerNo), thwompTollYoshiBoard_PlayerMotions[GwPlayer[thwompTollYoshiBoard_PlayerNo].character]);
    thwompTollYoshiBoard_PlayerModel->coords.x = thwompTollYoshiBoard_PlayerPos.x;
    thwompTollYoshiBoard_PlayerModel->coords.y = thwompTollYoshiBoard_PlayerPos.y;
    thwompTollYoshiBoard_PlayerModel->coords.z = thwompTollYoshiBoard_PlayerPos.z;
    MBVecDirGet(&thwompTollYoshiBoard_PlayerModel->coords, &thwompTollYoshiBoard_ThwompModel->coords, &thwompTollYoshiBoard_PlayerModel->rot);
    MBVecDirGet(&thwompTollYoshiBoard_ThwompModel->coords, &thwompTollYoshiBoard_PlayerModel->coords, &thwompTollYoshiBoard_ThwompModel->rot);
}

// Removes the models of the scene.
void thwompTollYoshiBoard_ModelKill(void) {
    MBModelKill(thwompTollYoshiBoard_PlayerModel);
    MBModelKill(thwompTollYoshiBoard_ThwompModel);
}

// Sets up the camera and loads the background picture.
void thwompTollYoshiBoard_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0U, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0U, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(0x15);
}

// Removes the background picture.
void thwompTollYoshiBoard_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
