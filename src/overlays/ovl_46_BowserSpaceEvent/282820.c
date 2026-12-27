#include "engine/process.h"
#include "282820.h"

void func_800F677C_BowserSpaceEvent(void);
void func_800F69F0_BowserSpaceEvent(void);
void func_800F6AF8_BowserSpaceEvent(void);
void func_800F7044_BowserSpaceEvent(void);
void func_800F7410_BowserSpaceEvent(void);
void func_800F7BFC_BowserSpaceEvent(void);
void func_800F80EC_BowserSpaceEvent(void);

s32 D_800F8ED0_BowserSpaceEvent = 0;
s32 D_800F8ED4_BowserSpaceEvent[] = {0x00000002, 0x0000000C, 0x00000014, 0x00000020, 0x0000029, 0x00000031, 0x0000003A, 0x00000047};

Vec3f D_800F8EF4_BowserSpaceEvent = {-115.0f, 0.0f, 1120.0f};
Vec3f D_800F8F00_BowserSpaceEvent = {115.0f, 0.0f, 1520.0f};

s32 D_800F8F0C_BowserSpaceEvent[] =  {0x00000005, 0x000A0068, 0x000A006A, 0x000A006C, 0x000A006D, 0x000A006B};
s32 D_800F8F24_BowserSpaceEvent[] = {0x00000004, 0x0001003E, 0x0001003D, 0x00010095, 0x00010039};
s32 D_800F8F38_BowserSpaceEvent[] = {0x00000004, 0x0002003E, 0x0002003D, 0x00020095, 0x00020039};
s32 D_800F8F4C_BowserSpaceEvent[] = {0x00000004, 0x0006003E, 0x0006003D, 0x00060095, 0x00060039};
s32 D_800F8F60_BowserSpaceEvent[] = {0x00000004, 0x0003003E, 0x0003003D, 0x00030095, 0x00030039,};
s32 D_800F8F74_BowserSpaceEvent[] = {0x00000004, 0x0004003E, 0x0004003D, 0x00040095, 0x00040039,};
s32 D_800F8F88_BowserSpaceEvent[] = {0x00000004, 0x0005003E, 0x0005003D, 0x00050095, 0x00050039,};

void* D_800F8F9C_BowserSpaceEvent[] = {
    D_800F8F24_BowserSpaceEvent, D_800F8F38_BowserSpaceEvent, D_800F8F4C_BowserSpaceEvent,
    D_800F8F60_BowserSpaceEvent, D_800F8F74_BowserSpaceEvent, D_800F8F88_BowserSpaceEvent, 
};

void (*D_800F8FB4_BowserSpaceEvent[7])() = {
    &func_800F677C_BowserSpaceEvent, &func_800F69F0_BowserSpaceEvent, &func_800F6AF8_BowserSpaceEvent, &func_800F7044_BowserSpaceEvent, &func_800F7410_BowserSpaceEvent, &func_800F7BFC_BowserSpaceEvent, &func_800F80EC_BowserSpaceEvent
};

//bss
extern u8 D_800F8FF0_BowserSpaceEvent;
extern u8 D_800F8FF1_BowserSpaceEvent;
extern u8 D_800F8FF2_BowserSpaceEvent;
extern u8 D_800F8FF3_BowserSpaceEvent;
extern Object* D_800F8FF4_BowserSpaceEvent;
extern Object* D_800F8FF8_BowserSpaceEvent;
extern u8 D_800F8FFC_BowserSpaceEvent[4];

void func_800F65E0_BowserSpaceEvent(void) {
    D_800F8FF0_BowserSpaceEvent = GwSystem.curBoardIndex;
    D_800F8FF1_BowserSpaceEvent = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    func_800F8DF4_BowserSpaceEvent();
    func_800F8C6C_BowserSpaceEvent();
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
    omAddPrcObj(func_800F8608_BowserSpaceEvent, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, &func_800F8C20_BowserSpaceEvent);
    PlayMusic(18);
    SetFadeInTypeAndTime(3, 16);
}

s32 func_800F66FC_BowserSpaceEvent(void) {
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

void func_800F6744_BowserSpaceEvent(void) {
    MBStatusPairNo2Set(D_800F8FF1_BowserSpaceEvent);
    MBStatusDispMoveSet(24);
    MBStatusPairNo2Set(-1);
    HuPrcSleep(20);
}

void func_800F677C_BowserSpaceEvent(void) {
    char sp10;
    s32 windowID;
    s32 var_s0;

    if (func_800F66FC_BowserSpaceEvent() > GwPlayer[D_800F8FF1_BowserSpaceEvent].coins ) {
        windowID = CreateTextWindow(40, 60, 18, 3);
        LoadStringIntoWindow(windowID, (void*)0xCD, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        PlaySound(145);
        sMBWinInputExec(windowID, D_800F8FF1_BowserSpaceEvent);
        HideTextWindow(windowID);
        var_s0 = GwPlayer[D_800F8FF1_BowserSpaceEvent].coins;
    } else {
        windowID = CreateTextWindow(40, 60, 19, 3);
        sprintf(&sp10, "%d", func_800F66FC_BowserSpaceEvent());
        HuWinInsertMesSet(windowID, &sp10, 0);
        LoadStringIntoWindow(windowID, (void*)0xCC, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        PlaySound(145);
        sMBWinInputExec(windowID, D_800F8FF1_BowserSpaceEvent);
        HideTextWindow(windowID);
        var_s0 = func_800F66FC_BowserSpaceEvent();
    }
    func_800F6744_BowserSpaceEvent();
    MBMotionSet(D_800F8FF4_BowserSpaceEvent, 1, 0);
    MBMotionShiftSetQuick(D_800F8FF8_BowserSpaceEvent, 0, 0);
    CharFXPlay(0x44A, GwPlayer[D_800F8FF1_BowserSpaceEvent].character);
    MBCoinTakeCreate(D_800F8FF1_BowserSpaceEvent, -var_s0);
    MBPlayerVibrateSet(D_800F8FF1_BowserSpaceEvent, 5);
    MBModelMotionWait(D_800F8FF4_BowserSpaceEvent);
    MBMotionShiftSetQuick(D_800F8FF4_BowserSpaceEvent, 0, 2);
    windowID = CreateTextWindow(80, 60, 14, 3);
    LoadStringIntoWindow(windowID, (void*)0xCE, -1, -1);
    HuWinMesSpeedSet(windowID, 0);
    ShowTextWindow(windowID);
    PlaySound(76);
    sMBWinInputExec(windowID, D_800F8FF1_BowserSpaceEvent);
    HideTextWindow(windowID);
}


void func_800F69F0_BowserSpaceEvent(void) {
    s32 windowID;
    s32 i;

    windowID = CreateTextWindow(40, 60, 19, 3);
    LoadStringIntoWindow(windowID, (void*)0xCF, -1, -1);
    HuWinMesSpeedSet(windowID, 0);
    ShowTextWindow(windowID);
    PlaySound(0x91);
    sMBWinInputExec(windowID, D_800F8FF1_BowserSpaceEvent);
    HideTextWindow(windowID);

    for (i = 0; i < 4; i++) {
        if (i == D_800F8FF1_BowserSpaceEvent) {
            GwPlayer[i].group = 0;
        } else {
            GwPlayer[i].group = 1;
        }        
    }
    D_800F8ED0_BowserSpaceEvent = 1;
    MBMotionShiftSetQuick(D_800F8FF4_BowserSpaceEvent, 2, 0);
    HuPrcSleep(30);
}

void func_800F6AF8_BowserSpaceEvent(void) {
    s32 windowID;
    s32 temp_s4;
    s32 temp_s2;
    s32 var_a0;
    s32 var_s0;
    s32 i;
    s32 var_s3;
    s32 var_v1;

    var_s3 = 0;
    windowID = CreateTextWindow(40, 60, 19, 4);
    LoadStringIntoWindow(windowID, (void*)0xD4, -1, -1);
    HuWinMesSpeedSet(windowID, 0);
    ShowTextWindow(windowID);
    PlaySound(145);
    sMBWinInputExec(windowID, D_800F8FF1_BowserSpaceEvent);
    HideTextWindow(windowID);
    MBStatusDispMoveSet(0);
    HuPrcSleep(20);
    MBMotionSet(D_800F8FF4_BowserSpaceEvent, 2, 0);
    MBMotionEndShiftSet(D_800F8FF4_BowserSpaceEvent, 0, 2);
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

    temp_s2 = 0;
    
    for (i = 0; i < 4; i++) {
        temp_s2 += GwPlayer[i].coins;
    }

    if (temp_s2 >= 0) {
        var_s0 = temp_s2;
    } else {
        var_s0 = temp_s2 + 3;
    }
    
    temp_s2 = var_s0 >> 2;
    
    if (GwPlayer[D_800F8FF1_BowserSpaceEvent].coins < temp_s2) {
        var_s3 = 1;
    } else if (temp_s2 < GwPlayer[D_800F8FF1_BowserSpaceEvent].coins) {
        var_s3 = 2;
    }
    
    var_a0 = -1;
    var_v1 = 0;

    for (i = 0; i < 4; i++) {
        if (var_v1 < (temp_s2 - GwPlayer[i].coins)) {
            if (var_a0 != -1) {
                D_800F8FFC_BowserSpaceEvent[var_a0] = 0;
            }
            D_800F8FFC_BowserSpaceEvent[i] = 1;
            var_a0 = i;
            var_v1 = temp_s2 - GwPlayer[i].coins;
        } else {
            D_800F8FFC_BowserSpaceEvent[i] = 0;
        }
    }

    temp_s4 = GwPlayer[D_800F8FF1_BowserSpaceEvent].coins;
    
    for (i = 0; i < 4; i++) {
        MBCoinTakeCreateSound(i, temp_s2 - GwPlayer[i].coins, D_800F8FFC_BowserSpaceEvent[i]);
        if ((temp_s2 - GwPlayer[i].coins) < 0) {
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
    sMBWinInputExec(windowID, D_800F8FF1_BowserSpaceEvent);
    HideTextWindow(windowID);
    MBMotionSet(D_800F8FF4_BowserSpaceEvent, 1, 2);
    switch (var_s3) {
    case 1:
        MBMotionShiftSetQuick(D_800F8FF8_BowserSpaceEvent, 3, 0);
        if (temp_s4 + 10 <= GwPlayer[D_800F8FF1_BowserSpaceEvent].coins) {
            CharFXPlay(0x451, GwPlayer[D_800F8FF1_BowserSpaceEvent].character);
            HuPrcSleep(10);
        }
        break;
    case 2:
        MBMotionShiftSetQuick(D_800F8FF8_BowserSpaceEvent, 0, 0);
        if (temp_s4 - 10 >= GwPlayer[D_800F8FF1_BowserSpaceEvent].coins) {
            CharFXPlay(0x44A, GwPlayer[D_800F8FF1_BowserSpaceEvent].character);
            HuPrcSleep(10); 
        }
        break;
    }
    HuPrcSleep(30);
}

void func_800F7044_BowserSpaceEvent(void) {
    char sp10;
    s32 windowID;
    s32 var_a2;
    s32 var_s0_2;
    s32 i;

    if (omovlevtno == 0) {
        windowID = CreateTextWindow(60, 60, 16, 3);
        LoadStringIntoWindow(windowID, (void*)0xD6, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        PlaySound(0x91);
        sMBWinInputExec(windowID, D_800F8FF1_BowserSpaceEvent);
        HideTextWindow(windowID);
        
        for (i = 0; i < 4; i++) {
            if (i == D_800F8FF1_BowserSpaceEvent)
                GwPlayer[i].group = 0;
            else {
                GwPlayer[i].group = 1;
            }
            
        }
        
        D_800F8ED0_BowserSpaceEvent = 2;
        MBMotionShiftSetQuick(D_800F8FF4_BowserSpaceEvent, 2, 0);
        HuPrcSleep(0x1E);
        return;
    }

    if (GwPlayer[D_800F8FF1_BowserSpaceEvent].coins_mg == 0) {
        windowID = CreateTextWindow(80, 60, 14, 3);
        LoadStringIntoWindow(windowID, (void*)0xD9, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        PlaySound(0x4D);
        sMBWinInputExec(windowID, D_800F8FF1_BowserSpaceEvent);
        HideTextWindow(windowID);
        var_s0_2 = 0xF;
    } else {
        windowID = CreateTextWindow(60, 60, 16, 3);
        var_a2 = GwPlayer[D_800F8FF1_BowserSpaceEvent].coins_mg;
        
        if (var_a2 < 0) {
            var_a2 = -var_a2;
        }
        
        sprintf(&sp10, "%d", var_a2);
        HuWinInsertMesSet(windowID, &sp10, 1);
        LoadStringIntoWindow(windowID, (void*)0xD7, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        PlaySound(0x4D);
        sMBWinInputExec(windowID, D_800F8FF1_BowserSpaceEvent);
        HideTextWindow(windowID);
        var_s0_2 = -GwPlayer[D_800F8FF1_BowserSpaceEvent].coins_mg;
    }

    func_800F6744_BowserSpaceEvent();
    MBMotionShiftSetQuick(D_800F8FF8_BowserSpaceEvent, 0, 0);
    MBMotionSet(D_800F8FF4_BowserSpaceEvent, 1, 0);
    if (var_s0_2 >= 10) {
        CharFXPlay(0x44A, GwPlayer[D_800F8FF1_BowserSpaceEvent].character);
    }

    MBCoinTakeCreate(D_800F8FF1_BowserSpaceEvent, -var_s0_2);
    MBPlayerVibrateSet(D_800F8FF1_BowserSpaceEvent, 5);

    for (i = 0; i < 4; i++) {
        if (i != D_800F8FF1_BowserSpaceEvent) {
            MBCoinTakeCreateSound(i, GwPlayer[i].coins_mg, 0);
        }        
    }

    MBModelMotionWait(D_800F8FF4_BowserSpaceEvent);
    MBMotionShiftSetQuick(D_800F8FF4_BowserSpaceEvent, 0, 2);
    windowID = CreateTextWindow(80, 60, 14, 3);
    LoadStringIntoWindow(windowID, (void*)0xD8, -1, -1);
    HuWinMesSpeedSet(windowID, 0);
    ShowTextWindow(windowID);
    PlaySound(0x4C);
    sMBWinInputExec(windowID, D_800F8FF1_BowserSpaceEvent);
    HideTextWindow(windowID);
}

void func_800F7410_BowserSpaceEvent(void) {
    char sp10;
    s32 var_a1_2;
    s32 var_s2;
    s32 var_s1;
    s32 var_s4;
    s32 i;
    s32 tempVar;

    var_s2 = 0;
    if (omovlevtno == 0) {
        var_s1 = CreateTextWindow(40, 60, 19, 3);
        sprintf(&sp10, "%d", func_800F66FC_BowserSpaceEvent());
        HuWinInsertMesSet(var_s1, &sp10, 0);
        LoadStringIntoWindow(var_s1, (void*)0xDA, -1, -1);
        HuWinMesSpeedSet(var_s1, 0);
        ShowTextWindow(var_s1);
        PlaySound(0x91);
        sMBWinInputExec(var_s1, D_800F8FF1_BowserSpaceEvent);
        HideTextWindow(var_s1);
        
        for (i = 0; i < 4; i++) {
            GwPlayer[i].group = i;
        }
        
        D_800F8ED0_BowserSpaceEvent = 3;
        MBMotionShiftSetQuick(D_800F8FF4_BowserSpaceEvent, 2, 0);
        HuPrcSleep(0x1E);
        return;
    }
    
    var_s4 = 0;
    
    for (i = 0; i < 4; i++) {
        switch (GwPlayer[i].coins_mg) {
        case 0:
            var_s4++;
        }
    }
    
    switch (var_s4) {
    case 4:
        var_s1 = CreateTextWindow(60, 60, 16, 3);
        sprintf(&sp10, "%d", func_800F66FC_BowserSpaceEvent());
        HuWinInsertMesSet(var_s1, &sp10, 0);
        LoadStringIntoWindow(var_s1, (void*)0xDB, -1, -1);
        HuWinMesSpeedSet(var_s1, 0);
        ShowTextWindow(var_s1);
        PlaySound(0x4D);
        sMBWinInputExec(var_s1, D_800F8FF1_BowserSpaceEvent);
        HideTextWindow(var_s1);
        break;
    case 3:
        var_s1 = CreateTextWindow(60, 60, 16, 4);
        sprintf(&sp10, "%d", func_800F66FC_BowserSpaceEvent());
        HuWinInsertMesSet(var_s1, &sp10, 0);
        for (i = 0, var_s2 = 1; i < 4; i++) {
            if (GwPlayer[i].coins_mg == 0) {
                HuWinInsertMesSet(var_s1, mbCharNameMesTbl[GwPlayer[i].character], var_s2++);
            }
        }
        LoadStringIntoWindow(var_s1, (void*)0xDC, -1, -1);
        HuWinMesSpeedSet(var_s1, 0);
        ShowTextWindow(var_s1);
        PlaySound(0x4D);
        sMBWinInputExec(var_s1, D_800F8FF1_BowserSpaceEvent);
        HideTextWindow(var_s1);
        break;
    case 2:
        var_s1 = CreateTextWindow(60, 60, 16, 4);
        sprintf(&sp10, "%d", func_800F66FC_BowserSpaceEvent());
        HuWinInsertMesSet(var_s1, &sp10, 0);
        for (i = 0, var_s2 = 1; i < 4; i++) {
            if (GwPlayer[i].coins_mg == 0) {
                HuWinInsertMesSet(var_s1, mbCharNameMesTbl[GwPlayer[i].character], var_s2++);
            }
        }
        LoadStringIntoWindow(var_s1, (void*)0xDD, -1, -1);
        HuWinMesSpeedSet(var_s1, 0);
        ShowTextWindow(var_s1);
        PlaySound(0x4D);
        sMBWinInputExec(var_s1, D_800F8FF1_BowserSpaceEvent);
        HideTextWindow(var_s1);
        break;
    case 1:
        var_s1 = CreateTextWindow(80, 60, 14, 4);
        sprintf(&sp10, "%d", func_800F66FC_BowserSpaceEvent());
        HuWinInsertMesSet(var_s1, &sp10, 0);
        i = 0;
        var_s2 = 1;
        for (; i < 4; i++) {
            if (GwPlayer[i].coins_mg == 0) {
                HuWinInsertMesSet(var_s1, mbCharNameMesTbl[GwPlayer[i].character], var_s2++);
            }
        }
        LoadStringIntoWindow(var_s1, (void*)0xDE, -1, -1);
        HuWinMesSpeedSet(var_s1, 0);
        ShowTextWindow(var_s1);
        PlaySound(0x4D);
        sMBWinInputExec(var_s1, D_800F8FF1_BowserSpaceEvent);
        HideTextWindow(var_s1);
        break;
    default:
        var_s1 = CreateTextWindow(60, 60, 16, 4);
        if (GwPlayer[D_800F8FF1_BowserSpaceEvent].coins < func_800F66FC_BowserSpaceEvent()) {
            var_s2 = GwPlayer[D_800F8FF1_BowserSpaceEvent].coins;
        } else {
            var_s2 = func_800F66FC_BowserSpaceEvent();
        }
        sprintf(&sp10, "%d", var_s2);
        HuWinInsertMesSet(var_s1, &sp10, 0);
        LoadStringIntoWindow(var_s1, (void*)0xDF, -1, -1);
        HuWinMesSpeedSet(var_s1, 0);
        ShowTextWindow(var_s1);
        PlaySound(0x4D);
        sMBWinInputExec(var_s1, D_800F8FF1_BowserSpaceEvent);
        HideTextWindow(var_s1);
    }

    if (var_s4 == 0) {
        func_800F6744_BowserSpaceEvent();
        MBMotionShiftSetQuick(D_800F8FF8_BowserSpaceEvent, 0, 0);
        MBMotionSet(D_800F8FF4_BowserSpaceEvent, 1, 0);
        MBCoinTakeCreate(D_800F8FF1_BowserSpaceEvent, -var_s2);
        if (GwPlayer[D_800F8FF1_BowserSpaceEvent].coins != 0) {
            MBPlayerVibrateSet(D_800F8FF1_BowserSpaceEvent, 5);
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (GwPlayer[i].coins_mg == 0) {
                MBStatusDispMoveSet(i + 10);
            }            
        }
        
        HuPrcSleep(0x14);
        
        if (GwPlayer[D_800F8FF1_BowserSpaceEvent].coins_mg == 0) {
            MBMotionShiftSetQuick(D_800F8FF8_BowserSpaceEvent, 0, 0);
        }
        MBMotionSet(D_800F8FF4_BowserSpaceEvent, 1, 0U);
        
        tempVar = -1;
        var_a1_2 = 0; //a0
        
    
        for (i = 0; i < 4; i++) {
            if ((GwPlayer[i].coins_mg == 0) && (var_a1_2 < GwPlayer[i].coins)) {
                if (tempVar != -1) {
                    D_800F8FFC_BowserSpaceEvent[tempVar] = 0;
                }
                D_800F8FFC_BowserSpaceEvent[i] = 1;
                var_a1_2 = GwPlayer[i].coins;
                tempVar = i;
            } else {
                D_800F8FFC_BowserSpaceEvent[i] = 0;
            }
            
        }

        for (i = 0; i < 4; i++) {
            if (GwPlayer[i].coins_mg == 0) {
                MBCoinTakeCreateSound(i, -func_800F66FC_BowserSpaceEvent(), D_800F8FFC_BowserSpaceEvent[i]);
                if (GwPlayer[i].coins != 0) {
                    MBPlayerVibrateSet(i, 5);
                }
            }
        }
    }
    
    MBModelMotionWait(D_800F8FF4_BowserSpaceEvent);
    MBMotionShiftSetQuick(D_800F8FF4_BowserSpaceEvent, 0, 2);
    var_s1 = CreateTextWindow(80, 60, 14, 3);
    LoadStringIntoWindow(var_s1, (void*)0xE0, -1, -1);
    HuWinMesSpeedSet(var_s1, 0);
    ShowTextWindow(var_s1);
    PlaySound(76);
    sMBWinInputExec(var_s1, D_800F8FF1_BowserSpaceEvent);
    HideTextWindow(var_s1);
}

void func_800F7BFC_BowserSpaceEvent(void) {
    char sp10;
    s32 var_a1_2;
    s32 temp_s1;
    s32 tempVar;
    s32 i;

    if (omovlevtno == 0) {
        temp_s1 = CreateTextWindow(40, 60, 17, 3);
        sprintf(&sp10, "%d", func_800F66FC_BowserSpaceEvent());
        HuWinInsertMesSet(temp_s1, &sp10, 0);
        LoadStringIntoWindow(temp_s1, (void*)0xE1, -1, -1);
        HuWinMesSpeedSet(temp_s1, 0);
        ShowTextWindow(temp_s1);
        PlaySound(145);
        sMBWinInputExec(temp_s1, D_800F8FF1_BowserSpaceEvent);
        HideTextWindow(temp_s1);
        for (i = 0; i < 4; i++) {
            if (i == D_800F8FF1_BowserSpaceEvent) {
                GwPlayer[i].group = 0;
            } else {
                GwPlayer[i].group = 1;
            }
        }
        D_800F8ED0_BowserSpaceEvent = 4;
        MBMotionShiftSetQuick(D_800F8FF4_BowserSpaceEvent, 2, 0);
        HuPrcSleep(0x1E);
        return;
    }
    if (GwPlayer[D_800F8FF1_BowserSpaceEvent].coins_mg < 0) {
        temp_s1 = CreateTextWindow(60, 60, 16, 3);
        sprintf(&sp10, "%d", func_800F66FC_BowserSpaceEvent());
        HuWinInsertMesSet(temp_s1, &sp10, 0);
        LoadStringIntoWindow(temp_s1, (void*)0xE2, -1, -1);
        HuWinMesSpeedSet(temp_s1, 0);
        ShowTextWindow(temp_s1);
        PlaySound(0x4D);
        sMBWinInputExec(temp_s1, D_800F8FF1_BowserSpaceEvent);
        HideTextWindow(temp_s1);
    } else if (GwPlayer[D_800F8FF1_BowserSpaceEvent].coins_mg > 0) {
        temp_s1 = CreateTextWindow(60, 60, 16, 3);
        sprintf(&sp10, "%d", func_800F66FC_BowserSpaceEvent());
        HuWinInsertMesSet(temp_s1, &sp10, 0);
        LoadStringIntoWindow(temp_s1, (void*)0xE3, -1, -1);
        HuWinMesSpeedSet(temp_s1, 0);
        ShowTextWindow(temp_s1);
        PlaySound(0x4D);
        sMBWinInputExec(temp_s1, D_800F8FF1_BowserSpaceEvent);
        HideTextWindow(temp_s1);
    } else {
        temp_s1 = CreateTextWindow(60, 60, 16, 3);
        sprintf(&sp10, "%d", func_800F66FC_BowserSpaceEvent());
        HuWinInsertMesSet(temp_s1, &sp10, 0);
        LoadStringIntoWindow(temp_s1, (void*)0xE4, -1, -1);
        HuWinMesSpeedSet(temp_s1, 0);
        ShowTextWindow(temp_s1);
        PlaySound(0x4D);
        sMBWinInputExec(temp_s1, D_800F8FF1_BowserSpaceEvent);
        HideTextWindow(temp_s1);
    }

    for (i = 0; i < 4; i++) {
       if (GwPlayer[i].coins_mg <= 0) {
           MBStatusDispMoveSet(i + 10);
       }
    }
    
    HuPrcSleep(20);
    
    if (GwPlayer[D_800F8FF1_BowserSpaceEvent].coins_mg <= 0) {
        MBMotionShiftSetQuick(D_800F8FF8_BowserSpaceEvent, 0, 0);
    }
    
    MBMotionSet(D_800F8FF4_BowserSpaceEvent, 1, 0);
    
    tempVar = -1;
    var_a1_2 = 0; //a0
    

    for (i = 0; i < 4; i++) {
        if ((GwPlayer[i].coins_mg <= 0) && (var_a1_2 < GwPlayer[i].coins)) {
            if (tempVar != -1) {
                D_800F8FFC_BowserSpaceEvent[tempVar] = 0;
            }
            D_800F8FFC_BowserSpaceEvent[i] = 1;
            var_a1_2 = GwPlayer[i].coins;
            tempVar = i;
        } else {
            D_800F8FFC_BowserSpaceEvent[i] = 0;
        }
        
    }
    
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].coins_mg > 0) {
            continue;
        } else {
            MBCoinTakeCreateSound(i, -(func_800F66FC_BowserSpaceEvent()), D_800F8FFC_BowserSpaceEvent[i]);
            if (GwPlayer[i].coins) {
                MBPlayerVibrateSet(i, 5);
            }
        }
    }
    
    MBModelMotionWait(D_800F8FF4_BowserSpaceEvent);
    MBMotionShiftSetQuick(D_800F8FF4_BowserSpaceEvent, 0, 2);
    temp_s1 = CreateTextWindow(80, 60, 14, 3);
    LoadStringIntoWindow(temp_s1, (void*)0xE5, -1, -1);
    HuWinMesSpeedSet(temp_s1, 0);
    ShowTextWindow(temp_s1);
    PlaySound(0x4C);
    sMBWinInputExec(temp_s1, D_800F8FF1_BowserSpaceEvent);
    HideTextWindow(temp_s1);
}

void func_800F80EC_BowserSpaceEvent(void) {
    char sp10;
    s32 var_a1_2;
    s32 var_s1;
    s32 var_s2;
    s32 i;
    s32 tempVar;

    if (omovlevtno == 0) {
        var_s1 = CreateTextWindow(40, 60, 16, 3);
        sprintf(&sp10, "%d", func_800F66FC_BowserSpaceEvent());
        HuWinInsertMesSet(var_s1, &sp10, 0);
        LoadStringIntoWindow(var_s1, (void*)0xE6, -1, -1);
        HuWinMesSpeedSet(var_s1, 0);
        ShowTextWindow(var_s1);
        PlaySound(0x91);
        sMBWinInputExec(var_s1, D_800F8FF1_BowserSpaceEvent);
        HideTextWindow(var_s1);
        
        for (i = 0; i < 4; i++) {
            if (i == D_800F8FF1_BowserSpaceEvent) {
                GwPlayer[i].group = 0;
            } else {
                GwPlayer[i].group = 1;
            }
        }
        
        D_800F8ED0_BowserSpaceEvent = 5;
        MBMotionShiftSetQuick(D_800F8FF4_BowserSpaceEvent, 2, 0);
        HuPrcSleep(0x1E);
        return;
    }

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].coins_mg != 0) {
            break;
        }
    }
    
    if (i != 4) {
        var_s1 = CreateTextWindow(60, 60, 16, 4);
        sprintf(&sp10, "%d", func_800F66FC_BowserSpaceEvent());
        HuWinInsertMesSet(var_s1, &sp10, 0);

        for (i = 0, var_s2 = 1; i < 4; i++) {
            if (GwPlayer[i].coins_mg == 0) {
                HuWinInsertMesSet(var_s1, mbCharNameMesTbl[GwPlayer[i].character], var_s2++);
            }
        }

        LoadStringIntoWindow(var_s1, (void*)0xE7, -1, -1);
        HuWinMesSpeedSet(var_s1, 0);
        ShowTextWindow(var_s1);
        PlaySound(77);
        sMBWinInputExec(var_s1, D_800F8FF1_BowserSpaceEvent);
        HideTextWindow(var_s1);
    } else {
        var_s1 = CreateTextWindow(60, 60, 16, 3);
        sprintf(&sp10, "%d", func_800F66FC_BowserSpaceEvent());
        HuWinInsertMesSet(var_s1, &sp10, 0);
        LoadStringIntoWindow(var_s1, (void*)0xE8, -1, -1);
        HuWinMesSpeedSet(var_s1, 0);
        ShowTextWindow(var_s1);
        PlaySound(77);
        sMBWinInputExec(var_s1, D_800F8FF1_BowserSpaceEvent);
        HideTextWindow(var_s1);
    }

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].coins_mg == 0) {
            MBStatusDispMoveSet(i + 10);
        }        
    }
    
    HuPrcSleep(20);
    if (GwPlayer[D_800F8FF1_BowserSpaceEvent].coins_mg == 0) {
        MBMotionShiftSetQuick(D_800F8FF8_BowserSpaceEvent, 0, 0);
    }
    
    MBMotionSet(D_800F8FF4_BowserSpaceEvent, 1, 0);
    
    tempVar = -1;
    var_a1_2 = 0;

    for (i = 0; i < 4; i++) {
        if ((GwPlayer[i].coins_mg == 0) && (var_a1_2 < GwPlayer[i].coins)) {
            if (tempVar != -1) {
                D_800F8FFC_BowserSpaceEvent[tempVar] = 0;
            }
            
            D_800F8FFC_BowserSpaceEvent[i] = 1;
            var_a1_2 = GwPlayer[i].coins;
            tempVar = i;
        } else {
            D_800F8FFC_BowserSpaceEvent[i] = 0;
        }
    }

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].coins_mg == 0) {
            MBCoinTakeCreateSound(i, -func_800F66FC_BowserSpaceEvent(), D_800F8FFC_BowserSpaceEvent[i]);
            if (GwPlayer[i].coins != 0) {
                MBPlayerVibrateSet(i, 5);
            }
        }
    }
    
    MBModelMotionWait(D_800F8FF4_BowserSpaceEvent);
    MBMotionShiftSetQuick(D_800F8FF4_BowserSpaceEvent, 0, 2);
    var_s1 = CreateTextWindow(80, 60, 14, 3);
    LoadStringIntoWindow(var_s1, (void*)0xE9, -1, -1);
    HuWinMesSpeedSet(var_s1, 0);
    ShowTextWindow(var_s1);
    PlaySound(0x4C);
    sMBWinInputExec(var_s1, D_800F8FF1_BowserSpaceEvent);
    HideTextWindow(var_s1);
}

void func_800F8608_BowserSpaceEvent(void) {
    s32 windowID;
    s32 var_s0_2;
    s32 var_s2;
    s32 i;
    u8 new_var2;

    var_s2 = 0;
    if (omovlevtno == 0) {
        MBRouletteInit();
        MBRouletteCreate(D_800F8FF1_BowserSpaceEvent);
        HuPrcSleep(0x1A);
        if (GwPlayer[D_800F8FF1_BowserSpaceEvent].coins == 0) {
            if (GwPlayer[D_800F8FF1_BowserSpaceEvent].stars == 0) {
                windowID = CreateTextWindow(80, 60, 14, 4);
                LoadStringIntoWindow(windowID, (void*)0xCA, -1, -1);
                HuWinMesSpeedSet(windowID, 0);
                ShowTextWindow(windowID);
                PlaySound(77);
                sMBWinInputExec(windowID, D_800F8FF1_BowserSpaceEvent);
                HideTextWindow(windowID);
                func_800F6744_BowserSpaceEvent();
                MBMotionShiftSetQuick(D_800F8FF8_BowserSpaceEvent, 2, 0);
                MBCoinTakeCreate(D_800F8FF1_BowserSpaceEvent, 20);
                HuPrcSleep(30);
                windowID = CreateTextWindow(80, 60, 14, 3);
                LoadStringIntoWindow(windowID, (void*)0xCB, -1, -1);
                HuWinMesSpeedSet(windowID, 0);
                ShowTextWindow(windowID);
                PlaySound(76);
                sMBWinInputExec(windowID, D_800F8FF1_BowserSpaceEvent);
                HideTextWindow(windowID);
            } else {
                windowID = CreateTextWindow(80, 60, 14, 4);
                LoadStringIntoWindow(windowID, (void*)0xC8, -1, -1);
                HuWinMesSpeedSet(windowID, 0);
                ShowTextWindow(windowID);
                PlaySound(0x4D);
                sMBWinInputExec(windowID, D_800F8FF1_BowserSpaceEvent);
                HideTextWindow(windowID);
                func_800F6744_BowserSpaceEvent();
                MBMotionSet(D_800F8FF4_BowserSpaceEvent, 1, 0);
                MBMotionEndShiftSet(D_800F8FF4_BowserSpaceEvent, 0, 2);
                MBMotionSet(D_800F8FF8_BowserSpaceEvent, 1, 0);
                MBStatusFaceReset(D_800F8FF1_BowserSpaceEvent, 2);
                new_var2 = D_800F8FF1_BowserSpaceEvent; //?
                GwPlayer[new_var2].stars--;
                CharFXPlayPlayer(0x44A, D_800F8FF1_BowserSpaceEvent);
                MBCoinTakeCreate(D_800F8FF1_BowserSpaceEvent, 10);
                MBPlayerVibrateSet(D_800F8FF1_BowserSpaceEvent, 6);
                HuPrcSleep(0x1E);
                windowID = CreateTextWindow(80, 60, 14, 3);
                LoadStringIntoWindow(windowID, (void*)0xC9, -1, -1);
                HuWinMesSpeedSet(windowID, 0);
                ShowTextWindow(windowID);
                PlaySound(0x4C);
                sMBWinInputExec(windowID, D_800F8FF1_BowserSpaceEvent);
                HideTextWindow(windowID);
            }
        } else {
            windowID = CreateTextWindow(80, 60, 13, 4);
            LoadStringIntoWindow(windowID, (void*)0xC6, -1, -1);
            HuWinMesSpeedSet(windowID, 0);
            ShowTextWindow(windowID);
            PlaySound(77);
            sMBWinInputExec(windowID, D_800F8FF1_BowserSpaceEvent);
            HideTextWindow(windowID);
            MBMotionShiftSetQuick(D_800F8FF4_BowserSpaceEvent, 3, 0);
            HuPrcSleep(0x20);
            MBMotionShiftSetQuick(D_800F8FF4_BowserSpaceEvent, 0, 2);
            MBTweenTurnCreate(0, Hu3DCameraCur, 15, D_800F8FF4_BowserSpaceEvent);
            var_s0_2 = 0;
            MBRouletteStart();
            
            while (MBRouletteResultGet() == -1) {
                if (MBRouletteModeGet() == 2) {
                    if (var_s0_2 == 0) {
                        MBMotionShiftSetQuick(D_800F8FF4_BowserSpaceEvent, 1, 0);
                        var_s0_2 = 1;
                    } else if (++var_s0_2 == 40) {
                        MBMotionShiftSetQuick(D_800F8FF4_BowserSpaceEvent, 4, 6);
                    }
                }
                
                if ((MBRouletteModeGet() == 4) && (var_s2 == 0)) {
                    MBTweenTurnCreate(0, &D_800F8F00_BowserSpaceEvent.x, 15, D_800F8FF4_BowserSpaceEvent);
                    var_s2 = 1;
                }
                
                HuPrcVSleep();     
                
            }

            MBRouletteKill();
            MBMotionShiftSetQuick(D_800F8FF4_BowserSpaceEvent, 0, 2);
            
            if (omovlevtno == 0) {
                D_800F8FB4_BowserSpaceEvent[MBRouletteResultGet()]();
            } else {
                HuPrcSleep(26);
                D_800F8FB4_BowserSpaceEvent[MBRouletteEventGet()](); //function ptr array
            }
        }
    } else {
        HuPrcSleep(26);
        D_800F8FB4_BowserSpaceEvent[MBRouletteEventGet()](); //function ptr array
    }

    for (i = 0; i < 4; i++) {
        GwPlayer[i].coins_mg = 0;
    }
    
    omSysExitReq = 1;
    
    while (1) {
        HuPrcVSleep();
    }
}

void func_800F8B1C_BowserSpaceEvent(void) {
    if ( WipeStatGet() == 0 ) {
        func_800F8EA8_BowserSpaceEvent();
        func_800F8DC0_BowserSpaceEvent();
        MBStatusClose();
        HuWinAllKill();
        switch (D_800F8ED0_BowserSpaceEvent) {
            case 0:
                omOvlReturnEx(1);
                break;
            case 1:
                SetBoardFeatureFlag(69);
                omOvlGotoEx(1, 0, 146);
                break;
            case 2:
                SetBoardFeatureFlag(69);
                GWMgNoSet(16);
                omOvlCallEx(111, 0, 148);
                omOvlHisChg(1, 70, 1, 146);
                break;
            case 3:
                SetBoardFeatureFlag(69);
                GWMgNoSet(14);
                omOvlCallEx(111, 0, 148);
                omOvlHisChg(1, 70, 1, 146);
                break;
            case 4:
                SetBoardFeatureFlag(69);
                GWMgNoSet(51);
                omOvlCallEx(111, 0, 148);
                omOvlHisChg(1, 70, 1, 146);
                break;
            case 5:
                SetBoardFeatureFlag(69);
                GWMgNoSet(19);
                omOvlCallEx(111, 0, 148);
                omOvlHisChg(1, 70, 1, 146);
                break;
        }
    }
}

void func_800F8C20_BowserSpaceEvent(omObjData* arg0) {
    if (omSysExitReq != 0) {
        InitFadeOut(3, 16);
        HuAudSeqFadeOut(32);
        arg0->func_ptr = &func_800F8B1C_BowserSpaceEvent;
    }
}

void func_800F8C6C_BowserSpaceEvent(void) {
    MBModelInit();
    MBMotionEndShiftInit();
    D_800F8FF4_BowserSpaceEvent = MBModelCreate(6, &D_800F8F0C_BowserSpaceEvent);
    D_800F8FF4_BowserSpaceEvent->coords.x = D_800F8EF4_BowserSpaceEvent.x;
    D_800F8FF4_BowserSpaceEvent->coords.y = D_800F8EF4_BowserSpaceEvent.y;
    D_800F8FF4_BowserSpaceEvent->coords.z = D_800F8EF4_BowserSpaceEvent.z;
    D_800F8FF4_BowserSpaceEvent->xScale = D_800F8FF4_BowserSpaceEvent->yScale = D_800F8FF4_BowserSpaceEvent->zScale = 1.5f;
    D_800F8FF8_BowserSpaceEvent = MBModelCreate(MBPlayerModelNoGet(D_800F8FF1_BowserSpaceEvent), D_800F8F9C_BowserSpaceEvent[GwPlayer[D_800F8FF1_BowserSpaceEvent].character]);
    D_800F8FF8_BowserSpaceEvent->coords.x = D_800F8F00_BowserSpaceEvent.x;
    D_800F8FF8_BowserSpaceEvent->coords.y = D_800F8F00_BowserSpaceEvent.y;
    D_800F8FF8_BowserSpaceEvent->coords.z = D_800F8F00_BowserSpaceEvent.z;
    HuCharFaceMotionLoad(*D_800F8FF8_BowserSpaceEvent->omObj1->model, GwPlayer[D_800F8FF1_BowserSpaceEvent].character, 0x80);
    MBVecDirGet(&D_800F8FF8_BowserSpaceEvent->coords, &D_800F8FF4_BowserSpaceEvent->coords, &D_800F8FF8_BowserSpaceEvent->rot);
    MBVecDirGet(&D_800F8FF4_BowserSpaceEvent->coords, &D_800F8FF8_BowserSpaceEvent->coords, &D_800F8FF4_BowserSpaceEvent->rot);
}

void func_800F8DC0_BowserSpaceEvent(void) {
    MBModelKill(D_800F8FF8_BowserSpaceEvent);
    MBModelKill(D_800F8FF4_BowserSpaceEvent);
    MBMotionEndShiftClose();
}

void func_800F8DF4_BowserSpaceEvent(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(D_800F8ED4_BowserSpaceEvent[D_800F8FF0_BowserSpaceEvent]);
}

void func_800F8EA8_BowserSpaceEvent(void) {
    MBBackKill();
    MBBackClose();
}
