// Board scene on Eternal Star: for 20 coins the player rolls dice against Baby Bowser. The higher number wins a star.
#include "298AE0.h"

Object* starVisitEternalStar_StarModel = 0;
Object* starVisitEternalStar_StarTrail = 0; // the sparkles behind the star
s32 starVisitEternalStar_IsMapRequested = 0; // the player wants to see the map first
s32 starVisitEternalStar_IsStarWon = 0;
s32 starVisitEternalStar_IsMusicStopped = 0; // set when the game goes on to another scene after the star was won

Vec3f starVisitEternalStar_BabyBowserPos = {-115.0f, 0.0f, 1120.0f};
Vec3f starVisitEternalStar_PlayerPos = {115.0f, 0.0f, 1520.0f};
Vec3f starVisitEternalStar_DicePos = {0.0f, 0.0f, 1250.0f}; // below the dice block

typedef struct unk_ovl5E_Struct0 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} unk_ovl5E_Struct0;

s32 starVisitEternalStar_BabyBowserMotions[] = {
    0x00000004, 0x000A00E7,
    0x000A00E8, 0x000A00E9,
    0x000A00EC
};

unk_ovl5E_Struct0 starVisitEternalStar_MotionsMario[] = { // motion files: how many, then their numbers
    {
    0x00000006, 0x00010003,
    0x00010000, 0x000A008B,
    0x00010018, 0x0001000F,
    0x0001003F
    }
};

unk_ovl5E_Struct0 starVisitEternalStar_MotionsLuigi[] = {
    {
    0x00000006, 0x00020003,
    0x00020000, 0x000A008C,
    0x00020018, 0x0002000F,
    0x0002003F
    }
};

unk_ovl5E_Struct0 starVisitEternalStar_MotionsPeach[] = {
    {
    0x00000006, 0x00060003,
    0x00060000, 0x000A008D,
    0x00060018, 0x0006000F,
    0x0006003F
    }
};

unk_ovl5E_Struct0 starVisitEternalStar_MotionsYoshi[] = {
    {
    0x00000006, 0x00030003,
    0x00030000, 0x000A008E,
    0x00030018, 0x0003000F,
    0x0003003F
    }
};

unk_ovl5E_Struct0 starVisitEternalStar_MotionsWario[] = {
    {
    0x00000006, 0x00040003,
    0x00040000, 0x000A008F,
    0x00040018, 0x0004000F,
    0x0004003F
    }
};

unk_ovl5E_Struct0 starVisitEternalStar_MotionsDK[] = {
    {
    0x00000006, 0x00050003,
    0x00050000, 0x000A0090,
    0x00050018, 0x0005000F,
    0x0005003F
    }
};

unk_ovl5E_Struct0* starVisitEternalStar_PlayerMotions[] = { // the motion files of each character
    starVisitEternalStar_MotionsMario,
    starVisitEternalStar_MotionsLuigi,
    starVisitEternalStar_MotionsPeach,
    starVisitEternalStar_MotionsYoshi,
    starVisitEternalStar_MotionsWario,
    starVisitEternalStar_MotionsDK
};

// Overlay entry: sets up the scene.
void starVisitEternalStar_OvlEntry(void) {
    starVisitEternalStar_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(50, 50);
    starVisitEternalStar_BackInit();
    starVisitEternalStar_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    MBDiceInit();
    omAddPrcObj(starVisitEternalStar_Main, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, &starVisitEternalStar_ExitCheck);
    if (omovlevtno != 0) {
        SetFadeInTypeAndTime(6, 8);
    } else {
        SetFadeInTypeAndTime(2, 16);
    }
}

// Lets the player choose in the window and returns the number of the choice. For a computer player the key presses are made here.
s32 starVisitEternalStar_ChoiceGet(s32 winId) {
    s16 input[4];
    s32 isCom = 0;
    u8 padBits[] = {1, 2, 4, 8};
    s32 i;
    
    for (i = 0; i < 4; i++) {
        if (i == starVisitEternalStar_PlayerNo) {
            if (GwPlayer[i].flags & 1) {
                isCom = 1;
                input[GwPlayer[i].port] = -0x8000;
            } else {
                HuWinPadMaskSet(winId, padBits[GwPlayer[i].port]);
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

// The battle: the player rolls, then Baby Bowser, and the star goes to the winner.
void starVisitEternalStar_DiceBattle(void) {
    Object* star;
    s32 windowID;
    s32 state;
    s32 time;
    s32 jumpTime;
    s32 i;
    u8 rolls[2];

    MBDiceBlockCreate(starVisitEternalStar_PlayerNo);
    // The player always rolls 8, 9 or 10
    MBDiceRollValueForce(starVisitEternalStar_PlayerNo, (((rand8() & 0xFF) % 3) & 0xFF) + 8);
    HuPrcSleep(0x14);
    MBMotionShiftSetQuick(starVisitEternalStar_PlayerModel, 0, 2);
    MBTweenMoveCreate(0, &starVisitEternalStar_DicePos, 0x14, starVisitEternalStar_PlayerModel);
    HuPrcSleep(0xF);
    MBMotionShiftSetQuick(starVisitEternalStar_PlayerModel, 3, 0);
    MBMotionEndShiftSet(starVisitEternalStar_PlayerModel, 1, 2);
    MBTweenTurnCreate(0, Hu3DCameraCur, 0xA, starVisitEternalStar_PlayerModel);
    MBEffSlotStart(starVisitEternalStar_StepEffNo, starVisitEternalStar_PlayerModel->coords.x, starVisitEternalStar_PlayerModel->coords.y - 22.0f, starVisitEternalStar_PlayerModel->coords.z + 50.0f, 1);
    HuPrcSleep(3);
    MBEffSlotStart(starVisitEternalStar_StepEffNo, starVisitEternalStar_PlayerModel->coords.x + 20.0f, starVisitEternalStar_PlayerModel->coords.y - 22.0f, starVisitEternalStar_PlayerModel->coords.z + 50.0f, 1);
    HuPrcSleep(3);
    MBEffSlotStart(starVisitEternalStar_StepEffNo, starVisitEternalStar_PlayerModel->coords.x - 20.0f, starVisitEternalStar_PlayerModel->coords.y - 22.0f, starVisitEternalStar_PlayerModel->coords.z + 50.0f, 1);
    HuPrcSleep(4);
    
    state = 0;
    time = 0;
    jumpTime = 0;

    while (state != 2) {
        switch (state) {
        case 0:
            if (((GwPlayer[starVisitEternalStar_PlayerNo].flags & 1) && (time >= 0xF)) || (!(GwPlayer[starVisitEternalStar_PlayerNo].flags & 1) && (ContBtnTrg[GwPlayer[starVisitEternalStar_PlayerNo].port] & A_BUTTON))) {
                state = 1;
                MBMotionSet(starVisitEternalStar_PlayerModel, 2, 0);
                MBMotionEndShiftSet(starVisitEternalStar_PlayerModel, 1, 2);
            }
            break;
        case 1:
            if (++jumpTime == 5) {
                state = 2;
                MBDiceBlockHit(starVisitEternalStar_PlayerNo);
            }
            break;
        }
        time++;
        HuPrcVSleep();
    }
        
    HuPrcSleep(0x28);
    rolls[0] = MBDiceRollValueGet(starVisitEternalStar_PlayerNo);
    MBDiceNumberKill(starVisitEternalStar_PlayerNo);
    MBMotionShiftSetQuick(starVisitEternalStar_PlayerModel, 0, 2);
    MBTweenMoveCreate(0, &starVisitEternalStar_PlayerPos, 0x14, starVisitEternalStar_PlayerModel);
    HuPrcSleep(0xF);
    MBMotionShiftSetQuick(starVisitEternalStar_PlayerModel, 3, 0);
    MBMotionEndShiftSet(starVisitEternalStar_PlayerModel, 1, 2);
    MBTweenTurnCreate(0, &starVisitEternalStar_BabyBowserPos, 0xA, starVisitEternalStar_PlayerModel);
    MBEffSlotStart(starVisitEternalStar_StepEffNo, starVisitEternalStar_PlayerModel->coords.x, starVisitEternalStar_PlayerModel->coords.y - 22.0f, starVisitEternalStar_PlayerModel->coords.z + 50.0f, 1);
    HuPrcSleep(3);
    MBEffSlotStart(starVisitEternalStar_StepEffNo, starVisitEternalStar_PlayerModel->coords.x + 20.0f, starVisitEternalStar_PlayerModel->coords.y - 22.0f, starVisitEternalStar_PlayerModel->coords.z + 50.0f, 1);
    HuPrcSleep(3);
    MBEffSlotStart(starVisitEternalStar_StepEffNo, starVisitEternalStar_PlayerModel->coords.x - 20.0f, starVisitEternalStar_PlayerModel->coords.y - 22.0f, starVisitEternalStar_PlayerModel->coords.z + 50.0f, 1);
    HuPrcSleep(4);
    MBDiceBlockCreate(starVisitEternalStar_PlayerNo);
    
    while (1) {
        // Baby Bowser rolls 1 to 10, but never the number of the player
        rolls[1] = rand8() % 10 + 1;
        if (rolls[1] == rolls[0]) {
            continue;
        } else {
            MBDiceRollValueForce(starVisitEternalStar_PlayerNo, rolls[1]);
            break;
        }
    }
    
    HuPrcSleep(0x14);
    MBMotionShiftSetQuick(starVisitEternalStar_BabyBowserModel, 3, 2);
    MBTweenMoveCreate(0, &starVisitEternalStar_DicePos, 0x14, starVisitEternalStar_BabyBowserModel);
    HuPrcSleep(0xF);
    MBMotionShiftSetQuick(starVisitEternalStar_BabyBowserModel, -1, 2);
    MBTweenTurnCreate(0, Hu3DCameraCur, 0xA, starVisitEternalStar_BabyBowserModel);
    HuPrcSleep(0xA);
    
    time = 0;
    jumpTime = 0;
    state = 0;

    while (state != 2) {
        switch (state) {
        case 0:
            if ((time >= 0xF)) {
                state = 1;
                MBMotionSet(starVisitEternalStar_BabyBowserModel, 0, 0);
                MBMotionEndShiftSet(starVisitEternalStar_BabyBowserModel, -1, 2);
            }
            break;
        case 1:
            if (++jumpTime == 5) {
                state = 2;
                MBDiceBlockHit(starVisitEternalStar_PlayerNo);
            }
            break;
        }
        time++;
        HuPrcVSleep();
    }

    HuPrcSleep(0x28);
    rolls[1] = MBDiceRollValueGet(starVisitEternalStar_PlayerNo);
    MBDiceNumberKill(starVisitEternalStar_PlayerNo);
    MBDiceRollValueSet(starVisitEternalStar_PlayerNo, mbDiceMoveNum);
    MBMotionShiftSetQuick(starVisitEternalStar_BabyBowserModel, 3, 2);
    MBTweenTurnCreate(0, &starVisitEternalStar_BabyBowserPos, 0xA, starVisitEternalStar_BabyBowserModel);
    HuPrcSleep(0xA);
    MBTweenMoveCreate(0, &starVisitEternalStar_BabyBowserPos, 0x14, starVisitEternalStar_BabyBowserModel);
    HuPrcSleep(0xF);
    MBMotionShiftSetQuick(starVisitEternalStar_BabyBowserModel, -1, 2);
    MBTweenTurnCreate(0, &starVisitEternalStar_PlayerPos, 0xA, starVisitEternalStar_BabyBowserModel);
    HuPrcSleep(0xA);
    // rolls[0]: the player, rolls[1]: Baby Bowser
    if (rolls[0] > rolls[1]) {
        windowID = CreateTextWindow(0x3C, 0x3C, 0xE, 3);
        LoadStringIntoWindow(windowID, (void* )0x206, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, starVisitEternalStar_PlayerNo);
        HideTextWindow(windowID);
        MBMotionShiftSetQuick(starVisitEternalStar_BabyBowserModel, 2, 0);
        MBModelMotionWait(starVisitEternalStar_BabyBowserModel);
        MBMusicPauseFadeDown();
        PlaySound(0x44);
        PlaySound(0x6D);
        starVisitEternalStar_StarModel = MBModelCreate(0x40U, NULL);
        HuVecCopyXYZ(&starVisitEternalStar_StarModel->coords, starVisitEternalStar_BabyBowserPos.x, starVisitEternalStar_BabyBowserPos.y + 200.0f, starVisitEternalStar_BabyBowserPos.z);
        HuVecCopyXYZ(&starVisitEternalStar_StarModel->xScale, 0.5f, 0.5f, 0.5f);
        starVisitEternalStar_StarTrail = MBTrailCreate(starVisitEternalStar_StarModel, 0);
        
        for (i = 0; i < 0xB5; i += 5) {
            HuVecCopyXYZ(&starVisitEternalStar_StarModel->coords, starVisitEternalStar_BabyBowserPos.x + (((starVisitEternalStar_PlayerPos.x - starVisitEternalStar_BabyBowserPos.x) * i) / 180.0f), starVisitEternalStar_BabyBowserPos.y + 200.0f + (sinf(i * (M_PI/180)) * 100.0f), starVisitEternalStar_BabyBowserPos.z + (((starVisitEternalStar_PlayerPos.z - starVisitEternalStar_BabyBowserPos.z) * i) / 180.0));
            star = starVisitEternalStar_StarModel;
            star->rot.x = sinf((i * 0xA) * (M_PI/180));
            star = starVisitEternalStar_StarModel;
            star->rot.z = cosf((i * 0xA) * (M_PI/180));
            HuPrcVSleep();
        }

        PlaySound(0x474);
        MBStatusFaceReset(starVisitEternalStar_PlayerNo, 1);
        MBPlayerVibrateSet(starVisitEternalStar_PlayerNo, 4);
        MBModelKill(starVisitEternalStar_StarModel);
        starVisitEternalStar_StarModel = NULL;
        MBTrailStop(starVisitEternalStar_StarTrail);
        starVisitEternalStar_StarTrail = NULL;
        HuCharFaceMotionLink(*starVisitEternalStar_PlayerModel->omObj1->model, GwPlayer[starVisitEternalStar_PlayerNo].character, 0x81);
        MBVecDirGet(&starVisitEternalStar_PlayerModel->coords, &Hu3DCameraCur->pos, &starVisitEternalStar_PlayerModel->rot);
        MBMotionSet(starVisitEternalStar_PlayerModel, 4, 0U);
        GwPlayer[starVisitEternalStar_PlayerNo].stars++;
        starVisitEternalStar_IsMusicStopped = MBStarMoveOvlCall();
        HuPrcSleep(0x24);
        CharFXPlay(0x443, GwPlayer[starVisitEternalStar_PlayerNo].character);
        HuPrcSleep(0x30);
        MBMusicPauseFadeUp();
        starVisitEternalStar_IsStarWon = 1;
        return;
    }
    
    if (GwPlayer[starVisitEternalStar_PlayerNo].stars == 0) {
        windowID = CreateTextWindow(0x50, 0x3C, 0xE, 3);
        LoadStringIntoWindow(windowID, (void* )0x204, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, starVisitEternalStar_PlayerNo);
        HideTextWindow(windowID);
        MBMotionShiftSetQuick(starVisitEternalStar_BabyBowserModel, 1, 2);
    } else {
        windowID = CreateTextWindow(0x50, 0x3C, 0xB, 3);
        LoadStringIntoWindow(windowID, (void* )0x205, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, starVisitEternalStar_PlayerNo);
        HideTextWindow(windowID);
    }
    
    MBMotionShiftSetQuick(starVisitEternalStar_PlayerModel, 5, 0);
    MBModelMotionWait(starVisitEternalStar_PlayerModel);
    
    if (GwPlayer[starVisitEternalStar_PlayerNo].stars != 0) {
        MBMusicPauseFadeDown();
        PlaySound(0x44);
        PlaySound(0x6D);
        GwPlayer[starVisitEternalStar_PlayerNo].stars--;
        MBPlayerVibrateSet(starVisitEternalStar_PlayerNo, 6);
        starVisitEternalStar_StarModel = MBModelCreate(0x40U, NULL);
        HuVecCopyXYZ(&starVisitEternalStar_StarModel->coords, starVisitEternalStar_PlayerPos.x, starVisitEternalStar_PlayerPos.y + 200.0f, starVisitEternalStar_PlayerPos.z);
        HuVecCopyXYZ(&starVisitEternalStar_StarModel->xScale, 0.5f, 0.5f, 0.5f);
        starVisitEternalStar_StarTrail = MBTrailCreate(starVisitEternalStar_StarModel, 0);
        
        for (i = 0; i < 0xB5; i += 5) {
            HuVecCopyXYZ(&starVisitEternalStar_StarModel->coords, starVisitEternalStar_PlayerPos.x + (((starVisitEternalStar_BabyBowserPos.x - starVisitEternalStar_PlayerPos.x) * i) / 180.0f), (starVisitEternalStar_PlayerPos.y + 200.0f) + (sinf(i * (M_PI/180)) * 100.0f), starVisitEternalStar_PlayerPos.z + (((starVisitEternalStar_BabyBowserPos.z - starVisitEternalStar_PlayerPos.z) * i) / 180.0));
            star = starVisitEternalStar_StarModel;
            star->rot.x = sinf((i * 0xA * (M_PI/180)));
            star = starVisitEternalStar_StarModel;
            star->rot.z = cosf((i * 0xA * (M_PI/180)));
            HuPrcVSleep();
        }
        
        PlaySound(0x474);
        MBStatusFaceReset(starVisitEternalStar_PlayerNo, 2);
        MBModelKill(starVisitEternalStar_StarModel);
        starVisitEternalStar_StarModel = NULL;
        MBTrailStop(starVisitEternalStar_StarTrail);
        starVisitEternalStar_StarTrail = NULL;
        MBMotionShiftSetQuick(starVisitEternalStar_BabyBowserModel, 1, 0);
        MBMotionEndShiftSet(starVisitEternalStar_BabyBowserModel, -1, 2);
        HuPrcSleep(0x24);
        HuPrcSleep(0x30);
        MBMusicPauseFadeUp();
    }
}

// The scene itself: Baby Bowser asks for 20 coins and starts the battle, or says why there is none.
void starVisitEternalStar_Main(void) {
    s32 windowID;
    s32 choice;

    if (omovlevtno == 0) {
        MBMusicFadeDown();
        HuPrcSleep(0x10);
        PlaySound(0xF0);
        HuPrcSleep(10);
    } else {
        HuPrcSleep(8);
    }
    
    if (GwPlayer[starVisitEternalStar_PlayerNo].stars >= 99) {
        windowID = CreateTextWindow(0x78, 0x3C, 0xC, 4);
        LoadStringIntoWindow(windowID, (void*)0x207, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, starVisitEternalStar_PlayerNo);
        HideTextWindow(windowID);
    }
    else if (GwPlayer[starVisitEternalStar_PlayerNo].coins < 20) {
        windowID = CreateTextWindow(0x78, 0x28, 0xC, 6);
        LoadStringIntoWindow(windowID, (void*)0x200, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, starVisitEternalStar_PlayerNo);
        HideTextWindow(windowID);
    } else {
        windowID = CreateTextWindow(0x6E, 0x28, 0xC, 7);
        LoadStringIntoWindow(windowID, (void*)0x201, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        while ((HuWinStatGet(windowID)) != 0) {
            HuPrcVSleep();
        }
    
        choice = starVisitEternalStar_ChoiceGet(windowID);
        HideTextWindow(windowID);
        
        // 0: battle, 1: no, 2: see the map
        if (choice == 2) {
            starVisitEternalStar_IsMapRequested = 1;
        } else if (choice == 1) {
            windowID = CreateTextWindow(0x78, 0x50, 9, 2);
            LoadStringIntoWindow(windowID, (void*)0x202, -1, -1);
            HuWinMesSpeedSet(windowID, 0);
            ShowTextWindow(windowID);
            sMBWinInputExec(windowID, starVisitEternalStar_PlayerNo);
            HideTextWindow(windowID);
        } else {
            MBCoinTakeCreate(starVisitEternalStar_PlayerNo, -0x14);
            HuPrcSleep(0x1E);
            windowID = CreateTextWindow(0x32, 0x3C, 0x13, 3);
            LoadStringIntoWindow(windowID, (void*)0x203, -1, -1);
            HuWinMesSpeedSet(windowID, 0);
            ShowTextWindow(windowID);
            sMBWinInputExec(windowID, starVisitEternalStar_PlayerNo);
            HideTextWindow(windowID);
            starVisitEternalStar_DiceBattle();
        }
    }
    
    omSysExitReq = 1;
    
    while (1) {
        HuPrcVSleep();
    }

}

// Closes the scene after the fade out. Returns to the board, or shows the map and starts the scene again.
void starVisitEternalStar_ExitWait(void) {
    if (WipeStatGet() == 0) {
        starVisitEternalStar_BackKill();
        starVisitEternalStar_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        MBDiceKillAll();
        MBDiceNumberKill(starVisitEternalStar_PlayerNo);
        if (starVisitEternalStar_IsMapRequested == 0) {
            omOvlReturnEx(1);
            return;
        }
        MBEventEnd();
        MBEventReturnCall(0x5E, starVisitEternalStar_IsMapRequested);
    }
}

// Starts the fade out when the scene has ended.
void starVisitEternalStar_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        if (starVisitEternalStar_IsMapRequested != 0) {
            InitFadeOut(6, 8);
        } else {
            if (starVisitEternalStar_IsStarWon != 0) {
                if (starVisitEternalStar_IsMusicStopped == 1) {
                    HuAudSeqFadeOut(0x20);
                }
            }
            InitFadeOut(2, 16);
        }
        obj->func_ptr = &starVisitEternalStar_ExitWait;
    }
}

// Creates the models of the scene.
void starVisitEternalStar_ModelInit(void) {
    MBModelInit();
    MBMotionEndShiftInit();
    MBEffSlotInit();
    starVisitEternalStar_StepEffNo = MBEffSlotCreate(0x26, 0x20);
    starVisitEternalStar_BabyBowserModel = MBModelCreate(0x78, &starVisitEternalStar_BabyBowserMotions);
    starVisitEternalStar_BabyBowserModel->coords.x = starVisitEternalStar_BabyBowserPos.x;
    starVisitEternalStar_BabyBowserModel->coords.y = starVisitEternalStar_BabyBowserPos.y;
    starVisitEternalStar_BabyBowserModel->coords.z = starVisitEternalStar_BabyBowserPos.z;
    starVisitEternalStar_BabyBowserModel->xScale = starVisitEternalStar_BabyBowserModel->yScale = starVisitEternalStar_BabyBowserModel->zScale = 1.5f;
    starVisitEternalStar_PlayerModel = MBModelCreate(MBPlayerModelNoGet(starVisitEternalStar_PlayerNo), starVisitEternalStar_PlayerMotions[GwPlayer[starVisitEternalStar_PlayerNo].character]);
    starVisitEternalStar_PlayerModel->coords.x = starVisitEternalStar_PlayerPos.x;
    starVisitEternalStar_PlayerModel->coords.y = starVisitEternalStar_PlayerPos.y;
    starVisitEternalStar_PlayerModel->coords.z = starVisitEternalStar_PlayerPos.z;
    HuCharFaceMotionLoad(*starVisitEternalStar_PlayerModel->omObj1->model, GwPlayer[starVisitEternalStar_PlayerNo].character, 0x80);
    MBVecDirGet(&starVisitEternalStar_PlayerModel->coords, &starVisitEternalStar_BabyBowserModel->coords, &starVisitEternalStar_PlayerModel->rot);
    MBVecDirGet(&starVisitEternalStar_BabyBowserModel->coords, &starVisitEternalStar_PlayerModel->coords, &starVisitEternalStar_BabyBowserModel->rot);
    MBPlayerModelDefaultCreate(starVisitEternalStar_PlayerNo);
    MBModelDispOff(GwPlayer[starVisitEternalStar_PlayerNo].player_obj);
    (GwPlayer[starVisitEternalStar_PlayerNo].player_obj)->coords.x = starVisitEternalStar_DicePos.x;
    (GwPlayer[starVisitEternalStar_PlayerNo].player_obj)->coords.y = starVisitEternalStar_DicePos.y;
    (GwPlayer[starVisitEternalStar_PlayerNo].player_obj)->coords.z = starVisitEternalStar_DicePos.z;
}

// Removes the models of the scene.
void starVisitEternalStar_ModelKill(void) {
    MBModelKill(starVisitEternalStar_PlayerModel);
    MBModelKill(starVisitEternalStar_BabyBowserModel);
    
    if (starVisitEternalStar_StarModel != NULL) {
        MBModelKill(starVisitEternalStar_StarModel);
    }
    if (starVisitEternalStar_StarTrail != NULL) {
        MBTrailStop(starVisitEternalStar_StarTrail);
    }
    
    MBPlayerModelKill(starVisitEternalStar_PlayerNo);
    MBMotionEndShiftClose();
}

// Sets up the camera and loads the background picture.
void starVisitEternalStar_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(0x47);
}

// Removes the background picture.
void starVisitEternalStar_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
