// Board scene on Bowser's Magma Mountain: for 10 coins the player may try to take the shortcut. A dice block decides.
#include "engine/process.h"
#include "295E40.h"

typedef struct ShortcutPadBits {
    /* 0x00 */ u8 bits[4];
} ShortcutPadBits;

s32 shortcutRouletteMagmaMountain_IsMapRequested = 0; // the player wants to see the map first

Vec3f shortcutRouletteMagmaMountain_LookPos = {0.0f, 0.0f, 840.0f}; // the player looks at this point
Vec3f shortcutRouletteMagmaMountain_PlayerPos = {80.0f, 0.0f, 1520.0f};
Vec3f shortcutRouletteMagmaMountain_DicePos = {0.0f, 0.0f, 1250.0f}; // below the dice block

// motion files: how many, then their numbers
s32 shortcutRouletteMagmaMountain_MotionsMario[] =  {0x00000007, 0x00010003, 0x00010000, 0x000A008B, 0x00010018, 0x00010096, 0x00010039, 0x0001003F};
s32 shortcutRouletteMagmaMountain_MotionsLuigi[] = {0x00000007, 0x00020003, 0x00020000, 0x000A008C, 0x00020018, 0x00020096, 0x00020039, 0x0002003F};
s32 shortcutRouletteMagmaMountain_MotionsPeach[] = {0x00000007, 0x00060003, 0x00060000, 0x000A008D, 0x00060018, 0x00060096, 0x00060039, 0x0006003F};
s32 shortcutRouletteMagmaMountain_MotionsYoshi[] = {0x00000007, 0x00030003, 0x00030000, 0x000A008E, 0x00030018, 0x00030096, 0x00030039, 0x0003003F};
s32 shortcutRouletteMagmaMountain_MotionsWario[] = {0x00000007, 0x00040003, 0x00040000, 0x000A008F, 0x00040018, 0x00040096, 0x00040039, 0x0004003F};
s32 shortcutRouletteMagmaMountain_MotionsDK[] = {0x00000007, 0x00050003, 0x00050000, 0x000A0090, 0x00050018, 0x00050096, 0x00050039, 0x0005003F};
// the motion files of each character
void* shortcutRouletteMagmaMountain_PlayerMotions[] = {shortcutRouletteMagmaMountain_MotionsMario, shortcutRouletteMagmaMountain_MotionsLuigi, shortcutRouletteMagmaMountain_MotionsPeach, shortcutRouletteMagmaMountain_MotionsYoshi, shortcutRouletteMagmaMountain_MotionsWario, shortcutRouletteMagmaMountain_MotionsDK};
ShortcutPadBits shortcutRouletteMagmaMountain_PadBits = {{0x01, 0x02, 0x04, 0x08}}; // the bit of each controller port

// Overlay entry: sets up the scene.
void shortcutRouletteMagmaMountain_OvlEntry(void) {
    shortcutRouletteMagmaMountain_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    shortcutRouletteMagmaMountain_BackInit();
    shortcutRouletteMagmaMountain_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    MBDiceInit();
    omAddPrcObj(shortcutRouletteMagmaMountain_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &shortcutRouletteMagmaMountain_ExitCheck);
    if (omovlevtno != 0) {
        SetFadeInTypeAndTime(6, 8);
    } else {
        SetFadeInTypeAndTime(1, 16);
    }
}

// Lets the player choose in the window and returns the number of the choice. For a computer player the key presses are made here.
s32 shortcutRouletteMagmaMountain_ChoiceGet(s32 winId) {
    s16 input[4];
    s32 isCom = 0;
    ShortcutPadBits padBits = shortcutRouletteMagmaMountain_PadBits;
    s32 i;
    
    for (i = 0; i < 4; i++) {
        if (i == shortcutRouletteMagmaMountain_PlayerNo) {
            if (GwPlayer[i].flags & 1) {
                isCom = 1;
                input[GwPlayer[i].port] = -0x8000;
            } else {
                HuWinPadMaskSet(winId, padBits.bits[GwPlayer[i].port]);
                input[GwPlayer[i].port] = -1;
            }
        } else {
            input[GwPlayer[i].port] = -0;
        }
    }
    
    if (isCom != 0) {
        HuWinAttrChange(winId, 2, 2);
        HuWinComKeyWait(input[0], input[1], input[2], input[3], MBWinComWaitGet());
    } else {
        HuWinComKeyGet(input[0], input[1], input[2], input[3]);
    }
    
    return HuWinChoiceWait(winId, 0, 1);
}

// The scene itself: the question, then the player hits the dice block. boardWork[1] gets the result, 0: lost.
void shortcutRouletteMagmaMountain_Main(void) {
    s32 windowID;
    s32 choice;
    s32 state;
    s32 time;
    

    if (omovlevtno != 0) {
        HuPrcSleep(8);
    } else {
        MBMusicFadeDown();
        HuPrcSleep(0x10);
        PlaySound(0xE6);
        HuPrcSleep(10);
    }

    windowID = CreateTextWindow(0x50, 0x28, 0xD, 5);
    LoadStringIntoWindow(windowID, (void* )0x1F3, -1, -1);
    HuWinMesSpeedSet(windowID, 0);
    ShowTextWindow(windowID);
    MBMotionShiftSetQuick(shortcutRouletteMagmaMountain_PlayerModel, 4, 0);
    
    while (HuWinStatGet(windowID)) {
        HuPrcVSleep();
    }
    
    choice = shortcutRouletteMagmaMountain_ChoiceGet(windowID);
    HideTextWindow(windowID);
    
    // 0: try it, 1: no, 2: see the map
    if (choice == 0) {
        MBCoinTakeCreate(shortcutRouletteMagmaMountain_PlayerNo, -0xA);
        HuPrcSleep(0x1E);
        sMBDiceBlockEventCreate(shortcutRouletteMagmaMountain_PlayerNo, 1);
        HuPrcSleep(0x14);
        MBMotionShiftSetQuick(shortcutRouletteMagmaMountain_PlayerModel, 0, 2);
        MBTweenMoveCreate(0, &shortcutRouletteMagmaMountain_DicePos, 0x14, shortcutRouletteMagmaMountain_PlayerModel);
        HuPrcSleep(0x14);
        MBMotionShiftSetQuick(shortcutRouletteMagmaMountain_PlayerModel, 3, 0);
        MBMotionEndShiftSet(shortcutRouletteMagmaMountain_PlayerModel, 1, 2);
        MBTweenTurnCreate(0, Hu3DCameraCur, 0xA, shortcutRouletteMagmaMountain_PlayerModel);
        
        MBEffSlotStart(shortcutRouletteMagmaMountain_StepEffNo, shortcutRouletteMagmaMountain_PlayerModel->coords.x, shortcutRouletteMagmaMountain_PlayerModel->coords.y - 22.0f, shortcutRouletteMagmaMountain_PlayerModel->coords.z + 50.0f, 1);
        HuPrcSleep(3);
        
        MBEffSlotStart(shortcutRouletteMagmaMountain_StepEffNo, (shortcutRouletteMagmaMountain_PlayerModel->coords.x + 20.0f), (shortcutRouletteMagmaMountain_PlayerModel->coords.y - 22.0f), (shortcutRouletteMagmaMountain_PlayerModel->coords.z + 50.0f), 1);
        HuPrcSleep(3);
        MBEffSlotStart(shortcutRouletteMagmaMountain_StepEffNo, shortcutRouletteMagmaMountain_PlayerModel->coords.x - 20.0f, shortcutRouletteMagmaMountain_PlayerModel->coords.y - 22.0f, shortcutRouletteMagmaMountain_PlayerModel->coords.z + 50.0f, 1);
        HuPrcSleep(4);
        // 0: wait for A (a computer player waits 15 frames), 1: the player jumps, 2: the block was hit
        state = 0;
        time = 0;
        // The variable now counts the frames of the jump
        windowID = 0;
        
        while (state != 2) {
            switch (state) {
            case 0:
                if (((GwPlayer[shortcutRouletteMagmaMountain_PlayerNo].flags & 1) && (time >= 0xF)) || (!(GwPlayer[shortcutRouletteMagmaMountain_PlayerNo].flags & 1) && (ContBtnTrg[GwPlayer[shortcutRouletteMagmaMountain_PlayerNo].port] & A_BUTTON))) {
                    state = 1;
                    MBMotionSet(shortcutRouletteMagmaMountain_PlayerModel, 2, 0);
                    MBMotionEndShiftSet(shortcutRouletteMagmaMountain_PlayerModel, 1, 2);
                }
                break;
            case 1:
                if (++windowID == 5) {
                    state = 2;
                    MBDiceBlockHit(shortcutRouletteMagmaMountain_PlayerNo);
                }
                break;
            }
            time++;
            HuPrcVSleep();
        }

        HuPrcSleep(0x28);
        GwCommon.boardWork[1] = MBDiceEventResultGet(shortcutRouletteMagmaMountain_PlayerNo);

        if (!(GwCommon.boardWork[1])) {
            windowID = CreateTextWindow(0x5A, 0x3C, 0xD, 3);
            LoadStringIntoWindow(windowID, (void* )0x1F5, -1, -1);
            HuWinMesSpeedSet(windowID, 0);
            ShowTextWindow(windowID);
            PlaySound(0xE6);
            MBMotionShiftSetQuick(shortcutRouletteMagmaMountain_PlayerModel, 6, 0);
            CharFXPlay(0x44A, GwPlayer[shortcutRouletteMagmaMountain_PlayerNo].character);
        } else {
            windowID = CreateTextWindow(0x60, 0x3C, 0xA, 2);
            LoadStringIntoWindow(windowID, (void* )0x1F4, -1, -1);
            HuWinMesSpeedSet(windowID, 0);
            ShowTextWindow(windowID);
            PlaySound(0xE6);
            MBMotionShiftSetQuick(shortcutRouletteMagmaMountain_PlayerModel, 5, 0);
            CharFXPlay(0x451, GwPlayer[shortcutRouletteMagmaMountain_PlayerNo].character);
        }
        sMBWinInputExec(windowID, shortcutRouletteMagmaMountain_PlayerNo);
        HideTextWindow(windowID);
        HuPrcSleep(0x14);
    } else if (choice == 1) {
        windowID = CreateTextWindow(0x50, 0x3C, 0xF, 2);
        LoadStringIntoWindow(windowID, (void* )0x1F6, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        PlaySound(0xE6);
        sMBWinInputExec(windowID, shortcutRouletteMagmaMountain_PlayerNo);
        HideTextWindow(windowID);
    } else {
        shortcutRouletteMagmaMountain_IsMapRequested = 1;
    }
    
    omSysExitReq = 1;
    
    while (1) {
        HuPrcVSleep();
    }
}

// Closes the scene after the fade out. Returns to the board, or shows the map and starts the scene again.
void shortcutRouletteMagmaMountain_ExitWait(void) {
    if (WipeStatGet() == 0) {
        shortcutRouletteMagmaMountain_BackKill();
        shortcutRouletteMagmaMountain_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        MBDiceKillAll();
        MBDiceNumberKill(shortcutRouletteMagmaMountain_PlayerNo);

        if (shortcutRouletteMagmaMountain_IsMapRequested == 0) {
            omOvlReturnEx(1);
            return;
        }

        MBEventEnd();
        MBEventReturnCall(0x5A, shortcutRouletteMagmaMountain_IsMapRequested);
    }
}

// Starts the fade out when the scene has ended.
void shortcutRouletteMagmaMountain_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        if (shortcutRouletteMagmaMountain_IsMapRequested != 0) {
            InitFadeOut(6, 8);
        } else {
            InitFadeOut(1, 16);
        }
        obj->func_ptr = &shortcutRouletteMagmaMountain_ExitWait;
    }
}

// Creates the models of the scene.
void shortcutRouletteMagmaMountain_ModelInit(void) {
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    MBEffSlotInit();
    shortcutRouletteMagmaMountain_StepEffNo = MBEffSlotCreate(0x26, 0x20);
    shortcutRouletteMagmaMountain_PlayerModel = MBModelCreate(MBPlayerModelNoGet(shortcutRouletteMagmaMountain_PlayerNo), shortcutRouletteMagmaMountain_PlayerMotions[GwPlayer[shortcutRouletteMagmaMountain_PlayerNo].character]);
    VEC3F_COPY_TO_OBJ(shortcutRouletteMagmaMountain_PlayerModel, shortcutRouletteMagmaMountain_PlayerPos);
    HuCharFaceMotionLoad(*shortcutRouletteMagmaMountain_PlayerModel->omObj1->model, GwPlayer[shortcutRouletteMagmaMountain_PlayerNo].character, 0x80);
    MBVecDirGet(&shortcutRouletteMagmaMountain_PlayerModel->coords, &shortcutRouletteMagmaMountain_LookPos, &shortcutRouletteMagmaMountain_PlayerModel->rot);
    MBPlayerModelDefaultCreate(shortcutRouletteMagmaMountain_PlayerNo);
    MBModelDispOff(GwPlayer[shortcutRouletteMagmaMountain_PlayerNo].player_obj);
    VEC3F_COPY_TO_OBJ(GwPlayer[shortcutRouletteMagmaMountain_PlayerNo].player_obj, shortcutRouletteMagmaMountain_DicePos);
}

// Removes the models of the scene.
void shortcutRouletteMagmaMountain_ModelKill(void) {
    MBModelKill(shortcutRouletteMagmaMountain_PlayerModel);
    MBPlayerModelKill(shortcutRouletteMagmaMountain_PlayerNo);
    MBMotionEndShiftClose();
}

// Sets up the camera and loads the background picture.
void shortcutRouletteMagmaMountain_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    if (GwCommon.boardWork[0] == 1) {
        LoadBackgroundIndex(0x3E);
    } else {
        LoadBackgroundIndex(0x3D);
    }
}

// Removes the background picture.
void shortcutRouletteMagmaMountain_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
