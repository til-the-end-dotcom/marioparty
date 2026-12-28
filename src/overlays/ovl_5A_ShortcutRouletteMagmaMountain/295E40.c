#include "engine/process.h"
#include "295E40.h"

typedef struct unkStruct_ovl5A_0 {
    /* 0x00 */ u8 unk_00[4];
} unkStruct_ovl5A_0;

s32 D_800F7200_ShortcutRouletteMagmaMountain = 0;

Vec3f D_800F7204_ShortcutRouletteMagmaMountain = {0.0f, 0.0f, 840.0f};
Vec3f D_800F7210_ShortcutRouletteMagmaMountain = {80.0f, 0.0f, 1520.0f};
Vec3f D_800F721C_ShortcutRouletteMagmaMountain = {0.0f, 0.0f, 1250.0f};

s32 D_800F7228_ShortcutRouletteMagmaMountain[] =  {0x00000007, 0x00010003, 0x00010000, 0x000A008B, 0x00010018, 0x00010096, 0x00010039, 0x0001003F};
s32 D_800F7248_ShortcutRouletteMagmaMountain[] = {0x00000007, 0x00020003, 0x00020000, 0x000A008C, 0x00020018, 0x00020096, 0x00020039, 0x0002003F};
s32 D_800F7268_ShortcutRouletteMagmaMountain[] = {0x00000007, 0x00060003, 0x00060000, 0x000A008D, 0x00060018, 0x00060096, 0x00060039, 0x0006003F};
s32 D_800F7288_ShortcutRouletteMagmaMountain[] = {0x00000007, 0x00030003, 0x00030000, 0x000A008E, 0x00030018, 0x00030096, 0x00030039, 0x0003003F};
s32 D_800F72A8_ShortcutRouletteMagmaMountain[] = {0x00000007, 0x00040003, 0x00040000, 0x000A008F, 0x00040018, 0x00040096, 0x00040039, 0x0004003F};
s32 D_800F72C8_ShortcutRouletteMagmaMountain[] = {0x00000007, 0x00050003, 0x00050000, 0x000A0090, 0x00050018, 0x00050096, 0x00050039, 0x0005003F};
void* D_800F72E8_ShortcutRouletteMagmaMountain[] = {D_800F7228_ShortcutRouletteMagmaMountain, D_800F7248_ShortcutRouletteMagmaMountain, D_800F7268_ShortcutRouletteMagmaMountain, D_800F7288_ShortcutRouletteMagmaMountain, D_800F72A8_ShortcutRouletteMagmaMountain, D_800F72C8_ShortcutRouletteMagmaMountain};
unkStruct_ovl5A_0 D_800F7300_ShortcutRouletteMagmaMountain = {{0x01, 0x02, 0x04, 0x08}};

void func_800F65E0_ShortcutRouletteMagmaMountain(void) {
    D_800F7310_ShortcutRouletteMagmaMountain = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    func_800F711C_ShortcutRouletteMagmaMountain();
    func_800F6F5C_ShortcutRouletteMagmaMountain();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    MBDiceInit();
    omAddPrcObj(func_800F6898_ShortcutRouletteMagmaMountain, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &func_800F6EFC_ShortcutRouletteMagmaMountain);
    if (omovlevtno != 0) {
        SetFadeInTypeAndTime(6, 8);
    } else {
        SetFadeInTypeAndTime(1, 16);
    }
}

s32 func_800F66D8_ShortcutRouletteMagmaMountain(s32 arg0) {
    s16 sp18[4];
    s32 var_s3 = 0;
    unkStruct_ovl5A_0 sp20 = D_800F7300_ShortcutRouletteMagmaMountain;
    s32 i;
    
    for (i = 0; i < 4; i++) {
        if (i == D_800F7310_ShortcutRouletteMagmaMountain) {
            if (GwPlayer[i].flags & 1) {
                var_s3 = 1;
                sp18[GwPlayer[i].port] = -0x8000;
            } else {
                HuWinPadMaskSet(arg0, sp20.unk_00[GwPlayer[i].port]);
                sp18[GwPlayer[i].port] = -1;
            }
        } else {
            sp18[GwPlayer[i].port] = -0;
        }
    }
    
    if (var_s3 != 0) {
        HuWinAttrChange(arg0, 2, 2);
        HuWinComKeyWait(sp18[0], sp18[1], sp18[2], sp18[3], MBWinComWaitGet());
    } else {
        HuWinComKeyGet(sp18[0], sp18[1], sp18[2], sp18[3]);
    }
    
    return HuWinChoiceWait(arg0, 0, 1);
}

void func_800F6898_ShortcutRouletteMagmaMountain(void) {
    s32 windowID;
    s32 temp_s0_2;
    s32 var_s1;
    s32 temp_s2;
    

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
    MBMotionShiftSetQuick(D_800F7314_ShortcutRouletteMagmaMountain, 4, 0);
    
    while (HuWinStatGet(windowID)) {
        HuPrcVSleep();
    }
    
    temp_s0_2 = func_800F66D8_ShortcutRouletteMagmaMountain(windowID);
    HideTextWindow(windowID);
    
    if (temp_s0_2 == 0) {
        MBCoinTakeCreate(D_800F7310_ShortcutRouletteMagmaMountain, -0xA);
        HuPrcSleep(0x1E);
        sMBDiceBlockEventCreate(D_800F7310_ShortcutRouletteMagmaMountain, 1);
        HuPrcSleep(0x14);
        MBMotionShiftSetQuick(D_800F7314_ShortcutRouletteMagmaMountain, 0, 2);
        MBTweenMoveCreate(0, &D_800F721C_ShortcutRouletteMagmaMountain, 0x14, D_800F7314_ShortcutRouletteMagmaMountain);
        HuPrcSleep(0x14);
        MBMotionShiftSetQuick(D_800F7314_ShortcutRouletteMagmaMountain, 3, 0);
        MBMotionEndShiftSet(D_800F7314_ShortcutRouletteMagmaMountain, 1, 2);
        MBTweenTurnCreate(0, Hu3DCameraCur, 0xA, D_800F7314_ShortcutRouletteMagmaMountain);
        
        MBEffSlotStart(D_800F7318_ShortcutRouletteMagmaMountain, D_800F7314_ShortcutRouletteMagmaMountain->coords.x, D_800F7314_ShortcutRouletteMagmaMountain->coords.y - 22.0f, D_800F7314_ShortcutRouletteMagmaMountain->coords.z + 50.0f, 1);
        HuPrcSleep(3);
        
        MBEffSlotStart(D_800F7318_ShortcutRouletteMagmaMountain, (D_800F7314_ShortcutRouletteMagmaMountain->coords.x + 20.0f), (D_800F7314_ShortcutRouletteMagmaMountain->coords.y - 22.0f), (D_800F7314_ShortcutRouletteMagmaMountain->coords.z + 50.0f), 1);
        HuPrcSleep(3);
        MBEffSlotStart(D_800F7318_ShortcutRouletteMagmaMountain, D_800F7314_ShortcutRouletteMagmaMountain->coords.x - 20.0f, D_800F7314_ShortcutRouletteMagmaMountain->coords.y - 22.0f, D_800F7314_ShortcutRouletteMagmaMountain->coords.z + 50.0f, 1);
        HuPrcSleep(4);
        var_s1 = 0;
        temp_s2 = 0;
        windowID = 0;
        
        while (var_s1 != 2) {
            switch (var_s1) {
            case 0:
                if (((GwPlayer[D_800F7310_ShortcutRouletteMagmaMountain].flags & 1) && (temp_s2 >= 0xF)) || (!(GwPlayer[D_800F7310_ShortcutRouletteMagmaMountain].flags & 1) && (ContBtnTrg[GwPlayer[D_800F7310_ShortcutRouletteMagmaMountain].port] & 0x8000))) {
                    var_s1 = 1;
                    MBMotionSet(D_800F7314_ShortcutRouletteMagmaMountain, 2, 0);
                    MBMotionEndShiftSet(D_800F7314_ShortcutRouletteMagmaMountain, 1, 2);
                }
                break;
            case 1:
                if (++windowID == 5) {
                    var_s1 = 2;
                    MBDiceBlockHit(D_800F7310_ShortcutRouletteMagmaMountain);
                }
                break;
            }
            temp_s2++;
            HuPrcVSleep();
        }

        HuPrcSleep(0x28);
        GwCommon.boardWork[1] = MBDiceEventResultGet(D_800F7310_ShortcutRouletteMagmaMountain);

        if (!(GwCommon.boardWork[1])) {
            windowID = CreateTextWindow(0x5A, 0x3C, 0xD, 3);
            LoadStringIntoWindow(windowID, (void* )0x1F5, -1, -1);
            HuWinMesSpeedSet(windowID, 0);
            ShowTextWindow(windowID);
            PlaySound(0xE6);
            MBMotionShiftSetQuick(D_800F7314_ShortcutRouletteMagmaMountain, 6, 0);
            CharFXPlay(0x44A, GwPlayer[D_800F7310_ShortcutRouletteMagmaMountain].character);
        } else {
            windowID = CreateTextWindow(0x60, 0x3C, 0xA, 2);
            LoadStringIntoWindow(windowID, (void* )0x1F4, -1, -1);
            HuWinMesSpeedSet(windowID, 0);
            ShowTextWindow(windowID);
            PlaySound(0xE6);
            MBMotionShiftSetQuick(D_800F7314_ShortcutRouletteMagmaMountain, 5, 0);
            CharFXPlay(0x451, GwPlayer[D_800F7310_ShortcutRouletteMagmaMountain].character);
        }
        sMBWinInputExec(windowID, D_800F7310_ShortcutRouletteMagmaMountain);
        HideTextWindow(windowID);
        HuPrcSleep(0x14);
    } else if (temp_s0_2 == 1) {
        windowID = CreateTextWindow(0x50, 0x3C, 0xF, 2);
        LoadStringIntoWindow(windowID, (void* )0x1F6, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        PlaySound(0xE6);
        sMBWinInputExec(windowID, D_800F7310_ShortcutRouletteMagmaMountain);
        HideTextWindow(windowID);
    } else {
        D_800F7200_ShortcutRouletteMagmaMountain = 1;
    }
    
    omSysExitReq = 1;
    
    while (1) {
        HuPrcVSleep();
    }
}

void func_800F6E6C_ShortcutRouletteMagmaMountain(void) {
    if (WipeStatGet() == 0) {
        func_800F71D4_ShortcutRouletteMagmaMountain();
        func_800F70E8_ShortcutRouletteMagmaMountain();
        MBStatusClose();
        HuWinAllKill();
        MBDiceKillAll();
        MBDiceNumberKill(D_800F7310_ShortcutRouletteMagmaMountain);

        if (D_800F7200_ShortcutRouletteMagmaMountain == 0) {
            omOvlReturnEx(1);
            return;
        }

        MBEventEnd();
        MBEventReturnCall(0x5A, D_800F7200_ShortcutRouletteMagmaMountain);
    }
}

void func_800F6EFC_ShortcutRouletteMagmaMountain(omObjData* arg0) {
    if (omSysExitReq != 0) {
        if (D_800F7200_ShortcutRouletteMagmaMountain != 0) {
            InitFadeOut(6, 8);
        } else {
            InitFadeOut(1, 16);
        }
        arg0->func_ptr = &func_800F6E6C_ShortcutRouletteMagmaMountain;
    }
}

void func_800F6F5C_ShortcutRouletteMagmaMountain(void) {
    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    MBEffSlotInit();
    D_800F7318_ShortcutRouletteMagmaMountain = MBEffSlotCreate(0x26, 0x20);
    D_800F7314_ShortcutRouletteMagmaMountain = MBModelCreate(MBPlayerModelNoGet(D_800F7310_ShortcutRouletteMagmaMountain), D_800F72E8_ShortcutRouletteMagmaMountain[GwPlayer[D_800F7310_ShortcutRouletteMagmaMountain].character]);
    VEC3F_COPY_TO_OBJ(D_800F7314_ShortcutRouletteMagmaMountain, D_800F7210_ShortcutRouletteMagmaMountain);
    HuCharFaceMotionLoad(*D_800F7314_ShortcutRouletteMagmaMountain->omObj1->model, GwPlayer[D_800F7310_ShortcutRouletteMagmaMountain].character, 0x80);
    MBVecDirGet(&D_800F7314_ShortcutRouletteMagmaMountain->coords, &D_800F7204_ShortcutRouletteMagmaMountain, &D_800F7314_ShortcutRouletteMagmaMountain->rot);
    MBPlayerModelDefaultCreate(D_800F7310_ShortcutRouletteMagmaMountain);
    MBModelDispOff(GwPlayer[D_800F7310_ShortcutRouletteMagmaMountain].player_obj);
    VEC3F_COPY_TO_OBJ(GwPlayer[D_800F7310_ShortcutRouletteMagmaMountain].player_obj, D_800F721C_ShortcutRouletteMagmaMountain);
}

void func_800F70E8_ShortcutRouletteMagmaMountain(void) {
    MBModelKill(D_800F7314_ShortcutRouletteMagmaMountain);
    MBPlayerModelKill(D_800F7310_ShortcutRouletteMagmaMountain);
    MBMotionEndShiftClose();
}

void func_800F711C_ShortcutRouletteMagmaMountain(void) {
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

void func_800F71D4_ShortcutRouletteMagmaMountain(void) {
    MBBackKill();
    MBBackClose();
}
