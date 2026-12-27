// Board scene of all boards: the Bowser Space. A roulette picks one of seven events, all of them good for Bowser.
// Mario Party 2 has the same scene in overlay 0x53.
#include "engine/process.h"
#include "282820.h"

void bowserSpaceEvent_CoinEvent(void);
void bowserSpaceEvent_ChanceTimeEvent(void);
void bowserSpaceEvent_RevolutionEvent(void);
void bowserSpaceEvent_BashNCashEvent(void);
void bowserSpaceEvent_FaceLiftEvent(void);
void bowserSpaceEvent_TugOWarEvent(void);
void bowserSpaceEvent_BalloonBurstEvent(void);

s32 bowserSpaceEvent_NextOvl = 0; // where the scene leads to. 0: the board, 1: Chance Time, 2 to 5: the minigame of an event
// background picture of each board
s32 bowserSpaceEvent_BackNoTbl[] = {0x00000002, 0x0000000C, 0x00000014, 0x00000020, 0x0000029, 0x00000031, 0x0000003A, 0x00000047};

Vec3f bowserSpaceEvent_BowserPos = {-115.0f, 0.0f, 1120.0f};
Vec3f bowserSpaceEvent_PlayerPos = {115.0f, 0.0f, 1520.0f};

s32 bowserSpaceEvent_BowserMotions[] =  {0x00000005, 0x000A0068, 0x000A006A, 0x000A006C, 0x000A006D, 0x000A006B};
// motion files: how many, then their numbers
s32 bowserSpaceEvent_MotionsMario[] = {0x00000004, 0x0001003E, 0x0001003D, 0x00010095, 0x00010039};
s32 bowserSpaceEvent_MotionsLuigi[] = {0x00000004, 0x0002003E, 0x0002003D, 0x00020095, 0x00020039};
s32 bowserSpaceEvent_MotionsPeach[] = {0x00000004, 0x0006003E, 0x0006003D, 0x00060095, 0x00060039};
s32 bowserSpaceEvent_MotionsYoshi[] = {0x00000004, 0x0003003E, 0x0003003D, 0x00030095, 0x00030039,};
s32 bowserSpaceEvent_MotionsWario[] = {0x00000004, 0x0004003E, 0x0004003D, 0x00040095, 0x00040039,};
s32 bowserSpaceEvent_MotionsDK[] = {0x00000004, 0x0005003E, 0x0005003D, 0x00050095, 0x00050039,};

void* bowserSpaceEvent_PlayerMotions[] = { // the motion files of each character
    bowserSpaceEvent_MotionsMario, bowserSpaceEvent_MotionsLuigi, bowserSpaceEvent_MotionsPeach,
    bowserSpaceEvent_MotionsYoshi, bowserSpaceEvent_MotionsWario, bowserSpaceEvent_MotionsDK, 
};

void (*bowserSpaceEvent_EventTbl[7])() = { // the seven events of the roulette
    &bowserSpaceEvent_CoinEvent, &bowserSpaceEvent_ChanceTimeEvent, &bowserSpaceEvent_RevolutionEvent, &bowserSpaceEvent_BashNCashEvent, &bowserSpaceEvent_FaceLiftEvent, &bowserSpaceEvent_TugOWarEvent, &bowserSpaceEvent_BalloonBurstEvent
};

//bss
extern u8 bowserSpaceEvent_BoardNo;
extern u8 bowserSpaceEvent_PlayerNo; // the player of this scene
extern u8 bowserSpaceEvent_Unused1;
extern u8 bowserSpaceEvent_Unused2;
extern Object* bowserSpaceEvent_BowserModel;
extern Object* bowserSpaceEvent_PlayerModel;
extern u8 bowserSpaceEvent_IsCoinSeOn[4]; // for each player: 1 when the coins of this player make the sound

// Overlay entry: sets up the scene.
void bowserSpaceEvent_OvlEntry(void) {
    bowserSpaceEvent_BoardNo = GwSystem.curBoardIndex;
    bowserSpaceEvent_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    bowserSpaceEvent_BackInit();
    bowserSpaceEvent_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HidePlayerHUDVisibility(0, 1);
    HidePlayerHUDVisibility(1, 1);
    HidePlayerHUDVisibility(2, 1);
    HidePlayerHUDVisibility(3, 1);
    HuWinInit();
    omAddPrcObj(bowserSpaceEvent_Main, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, &bowserSpaceEvent_ExitCheck);
    PlayMusic(18);
    SetFadeInTypeAndTime(3, 16);
}

// How many coins Bowser takes: 10 to 50, more in later turns.
s32 bowserSpaceEvent_CoinCostGet(void) {
    s32 currentTurn = GwSystem.currentTurn;

    if (currentTurn <= 5) {
        return 10;
    } else if (currentTurn <= 15) {
        return 20;
    } else if (currentTurn <= 30) {
        return 30;
    } else if (currentTurn <= 45) {
        return 40;
    } else {
        return 50;
    }
}

// Moves the coin display of the player into view.
void bowserSpaceEvent_StatusShow(void) {
    MBStatusPairNo2Set(bowserSpaceEvent_PlayerNo);
    MBStatusDispMoveSet(24);
    MBStatusPairNo2Set(-1);
    HuPrcSleep(20);
}

// Event 0: coins for Bowser.
void bowserSpaceEvent_CoinEvent(void) {
    char text;
    s32 windowID;
    s32 cost;

    if (bowserSpaceEvent_CoinCostGet() > GwPlayer[bowserSpaceEvent_PlayerNo].coins ) {
        windowID = CreateTextWindow(40, 60, 18, 3);
        LoadStringIntoWindow(windowID, (void*)0xCD, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        PlaySound(145);
        sMBWinInputExec(windowID, bowserSpaceEvent_PlayerNo);
        HideTextWindow(windowID);
        cost = GwPlayer[bowserSpaceEvent_PlayerNo].coins;
    } else {
        windowID = CreateTextWindow(40, 60, 19, 3);
        sprintf(&text, "%d", bowserSpaceEvent_CoinCostGet());
        HuWinInsertMesSet(windowID, &text, 0);
        LoadStringIntoWindow(windowID, (void*)0xCC, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        PlaySound(145);
        sMBWinInputExec(windowID, bowserSpaceEvent_PlayerNo);
        HideTextWindow(windowID);
        cost = bowserSpaceEvent_CoinCostGet();
    }
    bowserSpaceEvent_StatusShow();
    MBMotionSet(bowserSpaceEvent_BowserModel, 1, 0);
    MBMotionShiftSetQuick(bowserSpaceEvent_PlayerModel, 0, 0);
    CharFXPlay(0x44A, GwPlayer[bowserSpaceEvent_PlayerNo].character);
    MBCoinTakeCreate(bowserSpaceEvent_PlayerNo, -cost);
    MBPlayerVibrateSet(bowserSpaceEvent_PlayerNo, 5);
    MBModelMotionWait(bowserSpaceEvent_BowserModel);
    MBMotionShiftSetQuick(bowserSpaceEvent_BowserModel, 0, 2);
    windowID = CreateTextWindow(80, 60, 14, 3);
    LoadStringIntoWindow(windowID, (void*)0xCE, -1, -1);
    HuWinMesSpeedSet(windowID, 0);
    ShowTextWindow(windowID);
    PlaySound(76);
    sMBWinInputExec(windowID, bowserSpaceEvent_PlayerNo);
    HideTextWindow(windowID);
}

// Event 1: Chance Time. The player is alone against the other three.
void bowserSpaceEvent_ChanceTimeEvent(void) {
    s32 windowID;
    s32 i;

    windowID = CreateTextWindow(40, 60, 19, 3);
    LoadStringIntoWindow(windowID, (void*)0xCF, -1, -1);
    HuWinMesSpeedSet(windowID, 0);
    ShowTextWindow(windowID);
    PlaySound(0x91);
    sMBWinInputExec(windowID, bowserSpaceEvent_PlayerNo);
    HideTextWindow(windowID);

    for (i = 0; i < 4; i++) {
        if (i == bowserSpaceEvent_PlayerNo) {
            GwPlayer[i].group = 0;
        } else {
            GwPlayer[i].group = 1;
        }        
    }
    bowserSpaceEvent_NextOvl = 1;
    MBMotionShiftSetQuick(bowserSpaceEvent_BowserModel, 2, 0);
    HuPrcSleep(30);
}

// Event 2: Bowser Revolution. The coins of all players are added up and shared equally.
void bowserSpaceEvent_RevolutionEvent(void) {
    s32 windowID;
    s32 oldCoins;
    s32 average;
    s32 mostNo;
    s32 sum;
    s32 i;
    s32 change;
    s32 most;

    change = 0;
    windowID = CreateTextWindow(40, 60, 19, 4);
    LoadStringIntoWindow(windowID, (void*)0xD4, -1, -1);
    HuWinMesSpeedSet(windowID, 0);
    ShowTextWindow(windowID);
    PlaySound(145);
    sMBWinInputExec(windowID, bowserSpaceEvent_PlayerNo);
    HideTextWindow(windowID);
    MBStatusDispMoveSet(0);
    HuPrcSleep(20);
    MBMotionSet(bowserSpaceEvent_BowserModel, 2, 0);
    MBMotionEndShiftSet(bowserSpaceEvent_BowserModel, 0, 2);
    PlaySound(0x56);
    MBStatusPulseStart(0);
    MBStatusPulseStart(1);
    MBStatusPulseStart(2);
    MBStatusPulseStart(3);
    
    for (i = 0; i < 60; i++) {
        MBStatusColorSet(0, i % 5);
        MBStatusColorSet(1, i % 5);
        MBStatusColorSet(2, i % 5);
        MBStatusColorSet(3, i % 5);
        HuPrcVSleep();
    }

    average = 0;
    
    for (i = 0; i < 4; i++) {
        average += GwPlayer[i].coins;
    }

    if (average >= 0) {
        sum = average;
    } else {
        sum = average + 3;
    }
    
    average = sum >> 2;
    
    if (GwPlayer[bowserSpaceEvent_PlayerNo].coins < average) {
        // 1: the player gets coins, 2: the player loses coins
        change = 1;
    } else if (average < GwPlayer[bowserSpaceEvent_PlayerNo].coins) {
        change = 2;
    }
    
    // Only one player's coins make the sound: the one who gets the most
    mostNo = -1;
    most = 0;

    for (i = 0; i < 4; i++) {
        if (most < (average - GwPlayer[i].coins)) {
            if (mostNo != -1) {
                bowserSpaceEvent_IsCoinSeOn[mostNo] = 0;
            }
            bowserSpaceEvent_IsCoinSeOn[i] = 1;
            mostNo = i;
            most = average - GwPlayer[i].coins;
        } else {
            bowserSpaceEvent_IsCoinSeOn[i] = 0;
        }
    }

    oldCoins = GwPlayer[bowserSpaceEvent_PlayerNo].coins;
    
    for (i = 0; i < 4; i++) {
        MBCoinTakeCreateSound(i, average - GwPlayer[i].coins, bowserSpaceEvent_IsCoinSeOn[i]);
        if ((average - GwPlayer[i].coins) < 0) {
            MBPlayerVibrateSet(i, 5);
        }
    }

    for (i = 0; i < 30; i++) {
        MBStatusColorSet(0, i % 5);
        MBStatusColorSet(1, i % 5);
        MBStatusColorSet(2, i % 5);
        MBStatusColorSet(3, i % 5);
        HuPrcVSleep();
    }
 
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    MBStatusPulseStop(0);
    MBStatusPulseStop(1);
    MBStatusPulseStop(2);
    MBStatusPulseStop(3);
    windowID = CreateTextWindow(80, 60, 14, 4);
    LoadStringIntoWindow(windowID, (void*)0xD5, -1, -1);
    HuWinMesSpeedSet(windowID, 0);
    ShowTextWindow(windowID);
    PlaySound(0x4C);
    sMBWinInputExec(windowID, bowserSpaceEvent_PlayerNo);
    HideTextWindow(windowID);
    MBMotionSet(bowserSpaceEvent_BowserModel, 1, 2);
    switch (change) {
    case 1:
        MBMotionShiftSetQuick(bowserSpaceEvent_PlayerModel, 3, 0);
        if (oldCoins + 10 <= GwPlayer[bowserSpaceEvent_PlayerNo].coins) {
            CharFXPlay(0x451, GwPlayer[bowserSpaceEvent_PlayerNo].character);
            HuPrcSleep(10);
        }
        break;
    case 2:
        MBMotionShiftSetQuick(bowserSpaceEvent_PlayerModel, 0, 0);
        if (oldCoins - 10 >= GwPlayer[bowserSpaceEvent_PlayerNo].coins) {
            CharFXPlay(0x44A, GwPlayer[bowserSpaceEvent_PlayerNo].character);
            HuPrcSleep(10); 
        }
        break;
    }
    HuPrcSleep(30);
}

// Event 3: Bash 'n' Cash. After the minigame the player pays the coins that were lost in it, or 15 when none were lost.
void bowserSpaceEvent_BashNCashEvent(void) {
    char text;
    s32 windowID;
    s32 lostCoins;
    s32 coins;
    s32 i;

    if (omovlevtno == 0) {
        windowID = CreateTextWindow(60, 60, 16, 3);
        LoadStringIntoWindow(windowID, (void*)0xD6, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        PlaySound(0x91);
        sMBWinInputExec(windowID, bowserSpaceEvent_PlayerNo);
        HideTextWindow(windowID);
        
        for (i = 0; i < 4; i++) {
            if (i == bowserSpaceEvent_PlayerNo)
                GwPlayer[i].group = 0;
            else {
                GwPlayer[i].group = 1;
            }
            
        }
        
        bowserSpaceEvent_NextOvl = 2;
        MBMotionShiftSetQuick(bowserSpaceEvent_BowserModel, 2, 0);
        HuPrcSleep(0x1E);
        return;
    }

    if (GwPlayer[bowserSpaceEvent_PlayerNo].coins_mg == 0) {
        windowID = CreateTextWindow(80, 60, 14, 3);
        LoadStringIntoWindow(windowID, (void*)0xD9, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        PlaySound(0x4D);
        sMBWinInputExec(windowID, bowserSpaceEvent_PlayerNo);
        HideTextWindow(windowID);
        coins = 0xF;
    } else {
        windowID = CreateTextWindow(60, 60, 16, 3);
        lostCoins = GwPlayer[bowserSpaceEvent_PlayerNo].coins_mg;
        
        if (lostCoins < 0) {
            lostCoins = -lostCoins;
        }
        
        sprintf(&text, "%d", lostCoins);
        HuWinInsertMesSet(windowID, &text, 1);
        LoadStringIntoWindow(windowID, (void*)0xD7, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        PlaySound(0x4D);
        sMBWinInputExec(windowID, bowserSpaceEvent_PlayerNo);
        HideTextWindow(windowID);
        coins = -GwPlayer[bowserSpaceEvent_PlayerNo].coins_mg;
    }

    bowserSpaceEvent_StatusShow();
    MBMotionShiftSetQuick(bowserSpaceEvent_PlayerModel, 0, 0);
    MBMotionSet(bowserSpaceEvent_BowserModel, 1, 0);
    if (coins >= 10) {
        CharFXPlay(0x44A, GwPlayer[bowserSpaceEvent_PlayerNo].character);
    }

    MBCoinTakeCreate(bowserSpaceEvent_PlayerNo, -coins);
    MBPlayerVibrateSet(bowserSpaceEvent_PlayerNo, 5);

    for (i = 0; i < 4; i++) {
        if (i != bowserSpaceEvent_PlayerNo) {
            MBCoinTakeCreateSound(i, GwPlayer[i].coins_mg, 0);
        }        
    }

    MBModelMotionWait(bowserSpaceEvent_BowserModel);
    MBMotionShiftSetQuick(bowserSpaceEvent_BowserModel, 0, 2);
    windowID = CreateTextWindow(80, 60, 14, 3);
    LoadStringIntoWindow(windowID, (void*)0xD8, -1, -1);
    HuWinMesSpeedSet(windowID, 0);
    ShowTextWindow(windowID);
    PlaySound(0x4C);
    sMBWinInputExec(windowID, bowserSpaceEvent_PlayerNo);
    HideTextWindow(windowID);
}

// Event 4: Bowser's Face Lift. After the minigame everybody who lost pays Bowser. When nobody lost, the player of this turn pays.
void bowserSpaceEvent_FaceLiftEvent(void) {
    char text;
    s32 most;
    s32 cost;
    s32 win;
    s32 loserNum;
    s32 i;
    s32 mostNo;

    cost = 0;
    if (omovlevtno == 0) {
        win = CreateTextWindow(40, 60, 19, 3);
        sprintf(&text, "%d", bowserSpaceEvent_CoinCostGet());
        HuWinInsertMesSet(win, &text, 0);
        LoadStringIntoWindow(win, (void*)0xDA, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x91);
        sMBWinInputExec(win, bowserSpaceEvent_PlayerNo);
        HideTextWindow(win);
        
        for (i = 0; i < 4; i++) {
            GwPlayer[i].group = i;
        }
        
        bowserSpaceEvent_NextOvl = 3;
        MBMotionShiftSetQuick(bowserSpaceEvent_BowserModel, 2, 0);
        HuPrcSleep(0x1E);
        return;
    }
    
    loserNum = 0;
    
    for (i = 0; i < 4; i++) {
        switch (GwPlayer[i].coins_mg) {
        case 0:
            loserNum++;
        }
    }
    
    switch (loserNum) {
    case 4:
        win = CreateTextWindow(60, 60, 16, 3);
        sprintf(&text, "%d", bowserSpaceEvent_CoinCostGet());
        HuWinInsertMesSet(win, &text, 0);
        LoadStringIntoWindow(win, (void*)0xDB, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x4D);
        sMBWinInputExec(win, bowserSpaceEvent_PlayerNo);
        HideTextWindow(win);
        break;
    case 3:
        win = CreateTextWindow(60, 60, 16, 4);
        sprintf(&text, "%d", bowserSpaceEvent_CoinCostGet());
        HuWinInsertMesSet(win, &text, 0);
        for (i = 0, cost = 1; i < 4; i++) {
            if (GwPlayer[i].coins_mg == 0) {
                HuWinInsertMesSet(win, mbCharNameMesTbl[GwPlayer[i].character], cost++);
            }
        }
        LoadStringIntoWindow(win, (void*)0xDC, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x4D);
        sMBWinInputExec(win, bowserSpaceEvent_PlayerNo);
        HideTextWindow(win);
        break;
    case 2:
        win = CreateTextWindow(60, 60, 16, 4);
        sprintf(&text, "%d", bowserSpaceEvent_CoinCostGet());
        HuWinInsertMesSet(win, &text, 0);
        for (i = 0, cost = 1; i < 4; i++) {
            if (GwPlayer[i].coins_mg == 0) {
                HuWinInsertMesSet(win, mbCharNameMesTbl[GwPlayer[i].character], cost++);
            }
        }
        LoadStringIntoWindow(win, (void*)0xDD, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x4D);
        sMBWinInputExec(win, bowserSpaceEvent_PlayerNo);
        HideTextWindow(win);
        break;
    case 1:
        win = CreateTextWindow(80, 60, 14, 4);
        sprintf(&text, "%d", bowserSpaceEvent_CoinCostGet());
        HuWinInsertMesSet(win, &text, 0);
        i = 0;
        cost = 1;
        for (; i < 4; i++) {
            if (GwPlayer[i].coins_mg == 0) {
                HuWinInsertMesSet(win, mbCharNameMesTbl[GwPlayer[i].character], cost++);
            }
        }
        LoadStringIntoWindow(win, (void*)0xDE, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x4D);
        sMBWinInputExec(win, bowserSpaceEvent_PlayerNo);
        HideTextWindow(win);
        break;
    default:
        win = CreateTextWindow(60, 60, 16, 4);
        if (GwPlayer[bowserSpaceEvent_PlayerNo].coins < bowserSpaceEvent_CoinCostGet()) {
            cost = GwPlayer[bowserSpaceEvent_PlayerNo].coins;
        } else {
            cost = bowserSpaceEvent_CoinCostGet();
        }
        sprintf(&text, "%d", cost);
        HuWinInsertMesSet(win, &text, 0);
        LoadStringIntoWindow(win, (void*)0xDF, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x4D);
        sMBWinInputExec(win, bowserSpaceEvent_PlayerNo);
        HideTextWindow(win);
    }

    if (loserNum == 0) {
        bowserSpaceEvent_StatusShow();
        MBMotionShiftSetQuick(bowserSpaceEvent_PlayerModel, 0, 0);
        MBMotionSet(bowserSpaceEvent_BowserModel, 1, 0);
        MBCoinTakeCreate(bowserSpaceEvent_PlayerNo, -cost);
        if (GwPlayer[bowserSpaceEvent_PlayerNo].coins != 0) {
            MBPlayerVibrateSet(bowserSpaceEvent_PlayerNo, 5);
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (GwPlayer[i].coins_mg == 0) {
                MBStatusDispMoveSet(i + 10);
            }            
        }
        
        HuPrcSleep(0x14);
        
        if (GwPlayer[bowserSpaceEvent_PlayerNo].coins_mg == 0) {
            MBMotionShiftSetQuick(bowserSpaceEvent_PlayerModel, 0, 0);
        }
        MBMotionSet(bowserSpaceEvent_BowserModel, 1, 0U);
        
        mostNo = -1;
        most = 0; //a0
        
    
        for (i = 0; i < 4; i++) {
            if ((GwPlayer[i].coins_mg == 0) && (most < GwPlayer[i].coins)) {
                if (mostNo != -1) {
                    bowserSpaceEvent_IsCoinSeOn[mostNo] = 0;
                }
                bowserSpaceEvent_IsCoinSeOn[i] = 1;
                most = GwPlayer[i].coins;
                mostNo = i;
            } else {
                bowserSpaceEvent_IsCoinSeOn[i] = 0;
            }
            
        }

        for (i = 0; i < 4; i++) {
            if (GwPlayer[i].coins_mg == 0) {
                MBCoinTakeCreateSound(i, -bowserSpaceEvent_CoinCostGet(), bowserSpaceEvent_IsCoinSeOn[i]);
                if (GwPlayer[i].coins != 0) {
                    MBPlayerVibrateSet(i, 5);
                }
            }
        }
    }
    
    MBModelMotionWait(bowserSpaceEvent_BowserModel);
    MBMotionShiftSetQuick(bowserSpaceEvent_BowserModel, 0, 2);
    win = CreateTextWindow(80, 60, 14, 3);
    LoadStringIntoWindow(win, (void*)0xE0, -1, -1);
    HuWinMesSpeedSet(win, 0);
    ShowTextWindow(win);
    PlaySound(76);
    sMBWinInputExec(win, bowserSpaceEvent_PlayerNo);
    HideTextWindow(win);
}

// Event 5: Bowser's Tug o' War. After the minigame the losing side pays Bowser. At a tie all pay.
void bowserSpaceEvent_TugOWarEvent(void) {
    char text;
    s32 most;
    s32 win;
    s32 mostNo;
    s32 i;

    if (omovlevtno == 0) {
        win = CreateTextWindow(40, 60, 17, 3);
        sprintf(&text, "%d", bowserSpaceEvent_CoinCostGet());
        HuWinInsertMesSet(win, &text, 0);
        LoadStringIntoWindow(win, (void*)0xE1, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(145);
        sMBWinInputExec(win, bowserSpaceEvent_PlayerNo);
        HideTextWindow(win);
        for (i = 0; i < 4; i++) {
            if (i == bowserSpaceEvent_PlayerNo) {
                GwPlayer[i].group = 0;
            } else {
                GwPlayer[i].group = 1;
            }
        }
        bowserSpaceEvent_NextOvl = 4;
        MBMotionShiftSetQuick(bowserSpaceEvent_BowserModel, 2, 0);
        HuPrcSleep(0x1E);
        return;
    }
    if (GwPlayer[bowserSpaceEvent_PlayerNo].coins_mg < 0) {
        win = CreateTextWindow(60, 60, 16, 3);
        sprintf(&text, "%d", bowserSpaceEvent_CoinCostGet());
        HuWinInsertMesSet(win, &text, 0);
        LoadStringIntoWindow(win, (void*)0xE2, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x4D);
        sMBWinInputExec(win, bowserSpaceEvent_PlayerNo);
        HideTextWindow(win);
    } else if (GwPlayer[bowserSpaceEvent_PlayerNo].coins_mg > 0) {
        win = CreateTextWindow(60, 60, 16, 3);
        sprintf(&text, "%d", bowserSpaceEvent_CoinCostGet());
        HuWinInsertMesSet(win, &text, 0);
        LoadStringIntoWindow(win, (void*)0xE3, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x4D);
        sMBWinInputExec(win, bowserSpaceEvent_PlayerNo);
        HideTextWindow(win);
    } else {
        win = CreateTextWindow(60, 60, 16, 3);
        sprintf(&text, "%d", bowserSpaceEvent_CoinCostGet());
        HuWinInsertMesSet(win, &text, 0);
        LoadStringIntoWindow(win, (void*)0xE4, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x4D);
        sMBWinInputExec(win, bowserSpaceEvent_PlayerNo);
        HideTextWindow(win);
    }

    for (i = 0; i < 4; i++) {
       if (GwPlayer[i].coins_mg <= 0) {
           MBStatusDispMoveSet(i + 10);
       }
    }
    
    HuPrcSleep(20);
    
    if (GwPlayer[bowserSpaceEvent_PlayerNo].coins_mg <= 0) {
        MBMotionShiftSetQuick(bowserSpaceEvent_PlayerModel, 0, 0);
    }
    
    MBMotionSet(bowserSpaceEvent_BowserModel, 1, 0);
    
    mostNo = -1;
    most = 0; //a0
    

    for (i = 0; i < 4; i++) {
        if ((GwPlayer[i].coins_mg <= 0) && (most < GwPlayer[i].coins)) {
            if (mostNo != -1) {
                bowserSpaceEvent_IsCoinSeOn[mostNo] = 0;
            }
            bowserSpaceEvent_IsCoinSeOn[i] = 1;
            most = GwPlayer[i].coins;
            mostNo = i;
        } else {
            bowserSpaceEvent_IsCoinSeOn[i] = 0;
        }
        
    }
    
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].coins_mg > 0) {
            continue;
        } else {
            MBCoinTakeCreateSound(i, -(bowserSpaceEvent_CoinCostGet()), bowserSpaceEvent_IsCoinSeOn[i]);
            if (GwPlayer[i].coins) {
                MBPlayerVibrateSet(i, 5);
            }
        }
    }
    
    MBModelMotionWait(bowserSpaceEvent_BowserModel);
    MBMotionShiftSetQuick(bowserSpaceEvent_BowserModel, 0, 2);
    win = CreateTextWindow(80, 60, 14, 3);
    LoadStringIntoWindow(win, (void*)0xE5, -1, -1);
    HuWinMesSpeedSet(win, 0);
    ShowTextWindow(win);
    PlaySound(0x4C);
    sMBWinInputExec(win, bowserSpaceEvent_PlayerNo);
    HideTextWindow(win);
}

// Event 6: Bowser Balloon Burst. After the minigame the losers pay Bowser.
void bowserSpaceEvent_BalloonBurstEvent(void) {
    char text;
    s32 most;
    s32 win;
    s32 nameNo;
    s32 i;
    s32 mostNo;

    if (omovlevtno == 0) {
        win = CreateTextWindow(40, 60, 16, 3);
        sprintf(&text, "%d", bowserSpaceEvent_CoinCostGet());
        HuWinInsertMesSet(win, &text, 0);
        LoadStringIntoWindow(win, (void*)0xE6, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x91);
        sMBWinInputExec(win, bowserSpaceEvent_PlayerNo);
        HideTextWindow(win);
        
        for (i = 0; i < 4; i++) {
            if (i == bowserSpaceEvent_PlayerNo) {
                GwPlayer[i].group = 0;
            } else {
                GwPlayer[i].group = 1;
            }
        }
        
        bowserSpaceEvent_NextOvl = 5;
        MBMotionShiftSetQuick(bowserSpaceEvent_BowserModel, 2, 0);
        HuPrcSleep(0x1E);
        return;
    }

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].coins_mg != 0) {
            break;
        }
    }
    
    if (i != 4) {
        win = CreateTextWindow(60, 60, 16, 4);
        sprintf(&text, "%d", bowserSpaceEvent_CoinCostGet());
        HuWinInsertMesSet(win, &text, 0);

        for (i = 0, nameNo = 1; i < 4; i++) {
            if (GwPlayer[i].coins_mg == 0) {
                HuWinInsertMesSet(win, mbCharNameMesTbl[GwPlayer[i].character], nameNo++);
            }
        }

        LoadStringIntoWindow(win, (void*)0xE7, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(77);
        sMBWinInputExec(win, bowserSpaceEvent_PlayerNo);
        HideTextWindow(win);
    } else {
        win = CreateTextWindow(60, 60, 16, 3);
        sprintf(&text, "%d", bowserSpaceEvent_CoinCostGet());
        HuWinInsertMesSet(win, &text, 0);
        LoadStringIntoWindow(win, (void*)0xE8, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(77);
        sMBWinInputExec(win, bowserSpaceEvent_PlayerNo);
        HideTextWindow(win);
    }

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].coins_mg == 0) {
            MBStatusDispMoveSet(i + 10);
        }        
    }
    
    HuPrcSleep(20);
    if (GwPlayer[bowserSpaceEvent_PlayerNo].coins_mg == 0) {
        MBMotionShiftSetQuick(bowserSpaceEvent_PlayerModel, 0, 0);
    }
    
    MBMotionSet(bowserSpaceEvent_BowserModel, 1, 0);
    
    mostNo = -1;
    most = 0;

    for (i = 0; i < 4; i++) {
        if ((GwPlayer[i].coins_mg == 0) && (most < GwPlayer[i].coins)) {
            if (mostNo != -1) {
                bowserSpaceEvent_IsCoinSeOn[mostNo] = 0;
            }
            
            bowserSpaceEvent_IsCoinSeOn[i] = 1;
            most = GwPlayer[i].coins;
            mostNo = i;
        } else {
            bowserSpaceEvent_IsCoinSeOn[i] = 0;
        }
    }

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].coins_mg == 0) {
            MBCoinTakeCreateSound(i, -bowserSpaceEvent_CoinCostGet(), bowserSpaceEvent_IsCoinSeOn[i]);
            if (GwPlayer[i].coins != 0) {
                MBPlayerVibrateSet(i, 5);
            }
        }
    }
    
    MBModelMotionWait(bowserSpaceEvent_BowserModel);
    MBMotionShiftSetQuick(bowserSpaceEvent_BowserModel, 0, 2);
    win = CreateTextWindow(80, 60, 14, 3);
    LoadStringIntoWindow(win, (void*)0xE9, -1, -1);
    HuWinMesSpeedSet(win, 0);
    ShowTextWindow(win);
    PlaySound(0x4C);
    sMBWinInputExec(win, bowserSpaceEvent_PlayerNo);
    HideTextWindow(win);
}

// The scene itself. omovlevtno 0: the player has just landed on the space. Otherwise the event's minigame is over and its result is handled.
void bowserSpaceEvent_Main(void) {
    s32 windowID;
    s32 spinTime;
    s32 isTurned;
    s32 i;
    u8 playerNo;

    isTurned = 0;
    if (omovlevtno == 0) {
        MBRouletteInit();
        MBRouletteCreate(bowserSpaceEvent_PlayerNo);
        HuPrcSleep(0x1A);
        // Without coins there is no roulette. Bowser gives 20 coins for nothing, or 10 coins for a star
        if (GwPlayer[bowserSpaceEvent_PlayerNo].coins == 0) {
            if (GwPlayer[bowserSpaceEvent_PlayerNo].stars == 0) {
                windowID = CreateTextWindow(80, 60, 14, 4);
                LoadStringIntoWindow(windowID, (void*)0xCA, -1, -1);
                HuWinMesSpeedSet(windowID, 0);
                ShowTextWindow(windowID);
                PlaySound(77);
                sMBWinInputExec(windowID, bowserSpaceEvent_PlayerNo);
                HideTextWindow(windowID);
                bowserSpaceEvent_StatusShow();
                MBMotionShiftSetQuick(bowserSpaceEvent_PlayerModel, 2, 0);
                MBCoinTakeCreate(bowserSpaceEvent_PlayerNo, 20);
                HuPrcSleep(30);
                windowID = CreateTextWindow(80, 60, 14, 3);
                LoadStringIntoWindow(windowID, (void*)0xCB, -1, -1);
                HuWinMesSpeedSet(windowID, 0);
                ShowTextWindow(windowID);
                PlaySound(76);
                sMBWinInputExec(windowID, bowserSpaceEvent_PlayerNo);
                HideTextWindow(windowID);
            } else {
                windowID = CreateTextWindow(80, 60, 14, 4);
                LoadStringIntoWindow(windowID, (void*)0xC8, -1, -1);
                HuWinMesSpeedSet(windowID, 0);
                ShowTextWindow(windowID);
                PlaySound(0x4D);
                sMBWinInputExec(windowID, bowserSpaceEvent_PlayerNo);
                HideTextWindow(windowID);
                bowserSpaceEvent_StatusShow();
                MBMotionSet(bowserSpaceEvent_BowserModel, 1, 0);
                MBMotionEndShiftSet(bowserSpaceEvent_BowserModel, 0, 2);
                MBMotionSet(bowserSpaceEvent_PlayerModel, 1, 0);
                MBStatusFaceReset(bowserSpaceEvent_PlayerNo, 2);
                playerNo = bowserSpaceEvent_PlayerNo; //?
                GwPlayer[playerNo].stars--;
                CharFXPlayPlayer(0x44A, bowserSpaceEvent_PlayerNo);
                MBCoinTakeCreate(bowserSpaceEvent_PlayerNo, 10);
                MBPlayerVibrateSet(bowserSpaceEvent_PlayerNo, 6);
                HuPrcSleep(0x1E);
                windowID = CreateTextWindow(80, 60, 14, 3);
                LoadStringIntoWindow(windowID, (void*)0xC9, -1, -1);
                HuWinMesSpeedSet(windowID, 0);
                ShowTextWindow(windowID);
                PlaySound(0x4C);
                sMBWinInputExec(windowID, bowserSpaceEvent_PlayerNo);
                HideTextWindow(windowID);
            }
        } else {
            windowID = CreateTextWindow(80, 60, 13, 4);
            LoadStringIntoWindow(windowID, (void*)0xC6, -1, -1);
            HuWinMesSpeedSet(windowID, 0);
            ShowTextWindow(windowID);
            PlaySound(77);
            sMBWinInputExec(windowID, bowserSpaceEvent_PlayerNo);
            HideTextWindow(windowID);
            MBMotionShiftSetQuick(bowserSpaceEvent_BowserModel, 3, 0);
            HuPrcSleep(0x20);
            MBMotionShiftSetQuick(bowserSpaceEvent_BowserModel, 0, 2);
            MBTweenTurnCreate(0, Hu3DCameraCur, 15, bowserSpaceEvent_BowserModel);
            spinTime = 0;
            MBRouletteStart();
            
            while (MBRouletteResultGet() == -1) {
                if (MBRouletteModeGet() == 2) {
                    if (spinTime == 0) {
                        MBMotionShiftSetQuick(bowserSpaceEvent_BowserModel, 1, 0);
                        spinTime = 1;
                    } else if (++spinTime == 40) {
                        MBMotionShiftSetQuick(bowserSpaceEvent_BowserModel, 4, 6);
                    }
                }
                
                if ((MBRouletteModeGet() == 4) && (isTurned == 0)) {
                    MBTweenTurnCreate(0, &bowserSpaceEvent_PlayerPos.x, 15, bowserSpaceEvent_BowserModel);
                    isTurned = 1;
                }
                
                HuPrcVSleep();     
                
            }

            MBRouletteKill();
            MBMotionShiftSetQuick(bowserSpaceEvent_BowserModel, 0, 2);
            
            if (omovlevtno == 0) {
                bowserSpaceEvent_EventTbl[MBRouletteResultGet()]();
            } else {
                HuPrcSleep(26);
                bowserSpaceEvent_EventTbl[MBRouletteEventGet()](); //function ptr array
            }
        }
    } else {
        HuPrcSleep(26);
        bowserSpaceEvent_EventTbl[MBRouletteEventGet()](); //function ptr array
    }

    for (i = 0; i < 4; i++) {
        GwPlayer[i].coins_mg = 0;
    }
    
    omSysExitReq = 1;
    
    while (1) {
        HuPrcVSleep();
    }
}

// Closes the scene after the fade out and returns to the board.
void bowserSpaceEvent_ExitWait(void) {
    if ( WipeStatGet() == 0 ) {
        bowserSpaceEvent_BackKill();
        bowserSpaceEvent_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        switch (bowserSpaceEvent_NextOvl) {
            case 0:
                omOvlReturnEx(1);
                break;
            case 1:
                SetBoardFeatureFlag(FLAG_BOWSER_GAME);
                omOvlGotoEx(1, 0, 146);
                break;
            case 2:
                SetBoardFeatureFlag(FLAG_BOWSER_GAME);
                GWMgNoSet(16);
                omOvlCallEx(111, 0, 148);
                omOvlHisChg(1, 70, 1, 146);
                break;
            case 3:
                SetBoardFeatureFlag(FLAG_BOWSER_GAME);
                GWMgNoSet(14);
                omOvlCallEx(111, 0, 148);
                omOvlHisChg(1, 70, 1, 146);
                break;
            case 4:
                SetBoardFeatureFlag(FLAG_BOWSER_GAME);
                GWMgNoSet(51);
                omOvlCallEx(111, 0, 148);
                omOvlHisChg(1, 70, 1, 146);
                break;
            case 5:
                SetBoardFeatureFlag(FLAG_BOWSER_GAME);
                GWMgNoSet(19);
                omOvlCallEx(111, 0, 148);
                omOvlHisChg(1, 70, 1, 146);
                break;
        }
    }
}

// Starts the fade out when the scene has ended.
void bowserSpaceEvent_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(3, 16);
        HuAudSeqFadeOut(32);
        obj->func_ptr = &bowserSpaceEvent_ExitWait;
    }
}

// Creates the models of the scene.
void bowserSpaceEvent_ModelInit(void) {
    MBModelInit();
    MBMotionEndShiftInit();
    bowserSpaceEvent_BowserModel = MBModelCreate(6, &bowserSpaceEvent_BowserMotions);
    bowserSpaceEvent_BowserModel->coords.x = bowserSpaceEvent_BowserPos.x;
    bowserSpaceEvent_BowserModel->coords.y = bowserSpaceEvent_BowserPos.y;
    bowserSpaceEvent_BowserModel->coords.z = bowserSpaceEvent_BowserPos.z;
    bowserSpaceEvent_BowserModel->xScale = bowserSpaceEvent_BowserModel->yScale = bowserSpaceEvent_BowserModel->zScale = 1.5f;
    bowserSpaceEvent_PlayerModel = MBModelCreate(MBPlayerModelNoGet(bowserSpaceEvent_PlayerNo), bowserSpaceEvent_PlayerMotions[GwPlayer[bowserSpaceEvent_PlayerNo].character]);
    bowserSpaceEvent_PlayerModel->coords.x = bowserSpaceEvent_PlayerPos.x;
    bowserSpaceEvent_PlayerModel->coords.y = bowserSpaceEvent_PlayerPos.y;
    bowserSpaceEvent_PlayerModel->coords.z = bowserSpaceEvent_PlayerPos.z;
    HuCharFaceMotionLoad(*bowserSpaceEvent_PlayerModel->omObj1->model, GwPlayer[bowserSpaceEvent_PlayerNo].character, 0x80);
    MBVecDirGet(&bowserSpaceEvent_PlayerModel->coords, &bowserSpaceEvent_BowserModel->coords, &bowserSpaceEvent_PlayerModel->rot);
    MBVecDirGet(&bowserSpaceEvent_BowserModel->coords, &bowserSpaceEvent_PlayerModel->coords, &bowserSpaceEvent_BowserModel->rot);
}

// Removes the models of the scene.
void bowserSpaceEvent_ModelKill(void) {
    MBModelKill(bowserSpaceEvent_PlayerModel);
    MBModelKill(bowserSpaceEvent_BowserModel);
    MBMotionEndShiftClose();
}

// Sets up the camera and loads the background picture.
void bowserSpaceEvent_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(bowserSpaceEvent_BackNoTbl[bowserSpaceEvent_BoardNo]);
}

// Removes the background picture.
void bowserSpaceEvent_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
