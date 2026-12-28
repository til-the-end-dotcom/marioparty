// Board scene on DK's Jungle Adventure: a Whomp blocks one path and moves out of the way for 10 coins.
#include "common.h"
#include "285230.h"

void HuWinChoiceDisable(s32 arg0, s16 arg1);

s32 whompTollDKBoard_IsMapRequested = 0; // the player wants to see the map first
Vec3f whompTollDKBoard_WhompPos = { -80.0f, 0.0f, 1310.0f };
Vec3f whompTollDKBoard_WhompTurnPos = { -400.0f, 0.0f, 1310.0f }; // the Whomp turns to this point after it was paid
Vec3f whompTollDKBoard_PlayerPos = { 80.0f, 0.0f, 1520.0f };
s32 whompTollDKBoard_WhompMotions[] = { 1, 104 }; // motion files: how many, then their numbers

// Overlay entry: sets up the scene.
void whompTollDKBoard_OvlEntry(void) {
    whompTollDKBoard_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    whompTollDKBoard_BackInit();
    whompTollDKBoard_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(&whompTollDKBoard_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &whompTollDKBoard_ExitCheck);
    if (omovlevtno != 0) {
        SetFadeInTypeAndTime(6, 8);
    } else {
        SetFadeInTypeAndTime(1, 16);
    }
}

// Lets the player choose in the window and returns the number of the choice. For a computer player the key presses are made here.
s32 whompTollDKBoard_ChoiceGet(s32 winId, u8 *enabled) {
    s16 input[4];
    s32 presses = 0;
    u8 mask[4] = { 1, 2, 4, 8 };
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i == whompTollDKBoard_PlayerNo) {
            if (GwPlayer[i].flags & 1) {
                if (GwPlayer[i].coins >= 10) {
                    // A computer player always pays when it can
                    presses = 1;
                } else {
                    presses = 2;
                }
                input[GwPlayer[i].port] = D_JPAD;
            } else {
                HuWinPadMaskSet(winId, mask[GwPlayer[i].port]);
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
                input[GwPlayer[whompTollDKBoard_PlayerNo].port] = A_BUTTON;
            }
            HuWinComKeyWait(input[0], input[1], input[2], input[3], MBWinComWaitGet());
        }
    } else {
        HuWinComKeyGet(input[0], input[1], input[2], input[3]);
    }
    if (enabled[0] == 0) {
        HuWinChoiceDisable(winId, 0);
    }
    i = 0;
    do {
        i = HuWinChoiceWait(winId, i, 1);
    } while (enabled[i] == 0);
    return i;
}

void sMBWinInputExec(s32 winId, s32 playerNo);

// The scene itself: the Whomp asks for 10 coins, and turns away to open the path when it gets them.
void whompTollDKBoard_Main(void) {
    u8 enabled[3];
    s32 window;
    s32 result;
    s32 message;
    s32 i;

    if (omovlevtno == 0) {
        MBMusicFadeDown();
        HuPrcSleep(16);
        PlaySound(0x8F);
        HuPrcSleep(10);
    } else {
        HuPrcSleep(8);
    }
    window = CreateTextWindow(120, 40, 11, 5);
    if (GwPlayer[whompTollDKBoard_PlayerNo].coins < 10) {
        // Choice 0 costs 10 coins. It is grayed out when the player has fewer
        HuWinInsertMesSet(window, "\x01", 0);
        enabled[0] = 0;
    } else {
        HuWinInsertMesSet(window, "\x08", 0);
        enabled[0] = 1;
    }
    enabled[1] = enabled[2] = 1;
    LoadStringIntoWindow(window, (void *) 0x187, -1, -1);
    HuWinMesSpeedSet(window, 0);
    ShowTextWindow(window);
    while (HuWinStatGet(window) != 0) {
        HuPrcVSleep();
    }
    result = whompTollDKBoard_ChoiceGet(window, enabled);
    HideTextWindow(window);
    // 0: pay, 1: no, 2: see the map
    if (result == 2) {
        whompTollDKBoard_IsMapRequested = 1;
    } else if (result == 0) {
        MBCoinTakeCreate(whompTollDKBoard_PlayerNo, -10);
        // boardWork[15] tells which Whomp this is. Its own entry tells which path it blocks
        GwCommon.boardWork[GwCommon.boardWork[15]] = (GwCommon.boardWork[GwCommon.boardWork[15]] + 1) & 1;
        message = CreateTextWindow(130, 60, 9, 1);
        LoadStringIntoWindow(message, (void *) 0x188, -1, -1);
        HuWinMesSpeedSet(message, 0);
        ShowTextWindow(message);
        sMBWinInputExec(message, whompTollDKBoard_PlayerNo);
        HideTextWindow(message);
        omSysExitReq = 1;
        MBMotionSet(whompTollDKBoard_WhompModel, 0, 2);
        MBTweenTurnCreate(0, &whompTollDKBoard_WhompTurnPos, 15, whompTollDKBoard_WhompModel);
        for (i = 0; i < 15; i++) {
            if ((i + 1) % 10 == 0) {
                PlaySound(0x8A);
            }
            HuPrcVSleep();
        }
    } else {
        message = CreateTextWindow(140, 60, 8, 1);
        LoadStringIntoWindow(message, (void *) 0x189, -1, -1);
        HuWinMesSpeedSet(message, 0);
        ShowTextWindow(message);
        sMBWinInputExec(message, whompTollDKBoard_PlayerNo);
        HideTextWindow(message);
    }
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Closes the scene after the fade out. Returns to the board, or shows the map and starts the scene again.
void whompTollDKBoard_ExitWait(omObjData* obj) {
    if (WipeStatGet() == 0) {
        whompTollDKBoard_BackKill();
        whompTollDKBoard_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        if (whompTollDKBoard_IsMapRequested == 0) {
            omOvlReturnEx(1);
            return;
        }
        MBEventEnd();
        MBEventReturnCall(0x47, whompTollDKBoard_IsMapRequested);
    }
}

// Starts the fade out when the scene has ended.
void whompTollDKBoard_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        if (whompTollDKBoard_IsMapRequested != 0) {
            InitFadeOut(6, 8);
        } else {
            InitFadeOut (1, 16);
        }
        obj->func_ptr = &whompTollDKBoard_ExitWait;
    }
}

// Creates the models of the scene.
void whompTollDKBoard_ModelInit(void) {
    MBModelInit();
    whompTollDKBoard_WhompModel = MBModelCreate(10, whompTollDKBoard_WhompMotions);
    whompTollDKBoard_WhompModel->coords.x = whompTollDKBoard_WhompPos.x;
    whompTollDKBoard_WhompModel->coords.y = whompTollDKBoard_WhompPos.y;
    whompTollDKBoard_WhompModel->coords.z = whompTollDKBoard_WhompPos.z;
    whompTollDKBoard_PlayerModel = MBModelCreate(MBPlayerModelNoGet(whompTollDKBoard_PlayerNo), NULL);
    whompTollDKBoard_PlayerModel->coords.x = whompTollDKBoard_PlayerPos.x;
    whompTollDKBoard_PlayerModel->coords.y = whompTollDKBoard_PlayerPos.y;
    whompTollDKBoard_PlayerModel->coords.z = whompTollDKBoard_PlayerPos.z;
    MBVecDirGet(&whompTollDKBoard_PlayerModel->coords, &whompTollDKBoard_WhompModel->coords, &whompTollDKBoard_PlayerModel->rot);
    MBVecDirGet(&whompTollDKBoard_WhompModel->coords, &whompTollDKBoard_PlayerModel->coords, &whompTollDKBoard_WhompModel->rot);
}

// Removes the models of the scene.
void whompTollDKBoard_ModelKill(void) {
    MBModelKill(whompTollDKBoard_PlayerModel);
    MBModelKill(whompTollDKBoard_WhompModel);
}

// Sets up the camera and loads the background picture.
void whompTollDKBoard_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(2);
}

// Removes the background picture.
void whompTollDKBoard_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
