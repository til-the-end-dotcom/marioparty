#include "298AE0.h"

void MBDiceBlockCreate(u8);
void MBDiceRollValueSet(u8, s32);
s8 MBDiceRollValueGet(u8);
s32 MBStarMoveOvlCall(void);
void sMBWinInputExec(s32, u8);
void MBStatusFaceReset(u8, s32);
extern s32 mbDiceMoveNum;

Object* D_800F7DC0_StarVisitEternalStar = 0;
Object* D_800F7DC4_StarVisitEternalStar = 0;
s32 D_800F7DC8_StarVisitEternalStar = 0;
s32 D_800F7DCC_StarVisitEternalStar = 0;
s32 D_800F7DD0_StarVisitEternalStar = 0;

Vec3f D_800F7DD4_StarVisitEternalStar = {-115.0f, 0.0f, 1120.0f};
Vec3f D_800F7DE0_StarVisitEternalStar = {115.0f, 0.0f, 1520.0f};
Vec3f D_800F7DEC_StarVisitEternalStar = {0.0f, 0.0f, 1250.0f};

typedef struct unk_ovl5E_Struct0 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} unk_ovl5E_Struct0;

s32 D_800F7DF8_StarVisitEternalStar[] = {
    0x00000004, 0x000A00E7,
    0x000A00E8, 0x000A00E9,
    0x000A00EC
};

unk_ovl5E_Struct0 D_800F7E0C_StarVisitEternalStar[] = {
    {
    0x00000006, 0x00010003,
    0x00010000, 0x000A008B,
    0x00010018, 0x0001000F,
    0x0001003F
    }
};

unk_ovl5E_Struct0 D_800F7E28_StarVisitEternalStar[] = {
    {
    0x00000006, 0x00020003,
    0x00020000, 0x000A008C,
    0x00020018, 0x0002000F,
    0x0002003F
    }
};

unk_ovl5E_Struct0 D_800F7E44_StarVisitEternalStar[] = {
    {
    0x00000006, 0x00060003,
    0x00060000, 0x000A008D,
    0x00060018, 0x0006000F,
    0x0006003F
    }
};

unk_ovl5E_Struct0 D_800F7E60_StarVisitEternalStar[] = {
    {
    0x00000006, 0x00030003,
    0x00030000, 0x000A008E,
    0x00030018, 0x0003000F,
    0x0003003F
    }
};

unk_ovl5E_Struct0 D_800F7E7C_StarVisitEternalStar[] = {
    {
    0x00000006, 0x00040003,
    0x00040000, 0x000A008F,
    0x00040018, 0x0004000F,
    0x0004003F
    }
};

unk_ovl5E_Struct0 D_800F7E98_StarVisitEternalStar[] = {
    {
    0x00000006, 0x00050003,
    0x00050000, 0x000A0090,
    0x00050018, 0x0005000F,
    0x0005003F
    }
};

unk_ovl5E_Struct0* D_800F7EB4_StarVisitEternalStar[] = {
    D_800F7E0C_StarVisitEternalStar,
    D_800F7E28_StarVisitEternalStar,
    D_800F7E44_StarVisitEternalStar,
    D_800F7E60_StarVisitEternalStar,
    D_800F7E7C_StarVisitEternalStar,
    D_800F7E98_StarVisitEternalStar
};

// const u8 D_800F7ED0_StarVisitEternalStar[4] = {1, 2, 4, 8};

void func_800F65E0_StarVisitEternalStar(void) {
    D_800F7F00_StarVisitEternalStar = GwSystem.curPlayerIndex;
    omInitObjMan(50, 50);
    func_800F7CF8_StarVisitEternalStar();
    func_800F7A90_StarVisitEternalStar();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    MBDiceInit();
    omAddPrcObj(func_800F76D4_StarVisitEternalStar, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, &func_800F7A08_StarVisitEternalStar);
    if (omovlevtno != 0) {
        SetFadeInTypeAndTime(6, 8);
    } else {
        SetFadeInTypeAndTime(2, 16);
    }
}

s32 func_800F66D8_StarVisitEternalStar(s32 arg0) {
    s16 sp18[4];
    s32 var_s3 = 0;
    u8 sp20[] = {1, 2, 4, 8};
    s32 i;
    
    for (i = 0; i < 4; i++) {
        if (i == D_800F7F00_StarVisitEternalStar) {
            if (GwPlayer[i].flags & 1) {
                var_s3 = 1;
                sp18[GwPlayer[i].port] = -0x8000;
            } else {
                HuWinPadMaskSet(arg0, sp20[GwPlayer[i].port]);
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

void func_800F6898_StarVisitEternalStar(void) {
    Object* Obj;
    f32 temp_f20;
    s32 windowID;
    s32 var_s0;
    s32 var_s2;
    s32 temp_s1;
    s32 i;
    u8 array[2];
    Vec3f* vec;

    MBDiceBlockCreate(D_800F7F00_StarVisitEternalStar);
    MBDiceRollValueForce(D_800F7F00_StarVisitEternalStar, (((rand8() & 0xFF) % 3) & 0xFF) + 8);
    HuPrcSleep(0x14);
    MBMotionShiftSetQuick(D_800F7F08_StarVisitEternalStar, 0, 2);
    MBTweenMoveCreate(0, &D_800F7DEC_StarVisitEternalStar, 0x14, D_800F7F08_StarVisitEternalStar);
    HuPrcSleep(0xF);
    MBMotionShiftSetQuick(D_800F7F08_StarVisitEternalStar, 3, 0);
    MBMotionEndShiftSet(D_800F7F08_StarVisitEternalStar, 1, 2);
    MBTweenTurnCreate(0, Hu3DCameraCur, 0xA, D_800F7F08_StarVisitEternalStar);
    MBEffSlotStart(D_800F7F0C_StarVisitEternalStar, D_800F7F08_StarVisitEternalStar->coords.x, D_800F7F08_StarVisitEternalStar->coords.y - 22.0f, D_800F7F08_StarVisitEternalStar->coords.z + 50.0f, 1);
    HuPrcSleep(3);
    MBEffSlotStart(D_800F7F0C_StarVisitEternalStar, D_800F7F08_StarVisitEternalStar->coords.x + 20.0f, D_800F7F08_StarVisitEternalStar->coords.y - 22.0f, D_800F7F08_StarVisitEternalStar->coords.z + 50.0f, 1);
    HuPrcSleep(3);
    MBEffSlotStart(D_800F7F0C_StarVisitEternalStar, D_800F7F08_StarVisitEternalStar->coords.x - 20.0f, D_800F7F08_StarVisitEternalStar->coords.y - 22.0f, D_800F7F08_StarVisitEternalStar->coords.z + 50.0f, 1);
    HuPrcSleep(4);
    
    var_s0 = 0;
    var_s2 = 0;
    temp_s1 = 0;

    while (var_s0 != 2) {
        switch (var_s0) {
        case 0:
            if (((GwPlayer[D_800F7F00_StarVisitEternalStar].flags & 1) && (var_s2 >= 0xF)) || (!(GwPlayer[D_800F7F00_StarVisitEternalStar].flags & 1) && (ContBtnTrg[GwPlayer[D_800F7F00_StarVisitEternalStar].port] & 0x8000))) {
                var_s0 = 1;
                MBMotionSet(D_800F7F08_StarVisitEternalStar, 2, 0);
                MBMotionEndShiftSet(D_800F7F08_StarVisitEternalStar, 1, 2);
            }
            break;
        case 1:
            if (++temp_s1 == 5) {
                var_s0 = 2;
                MBDiceBlockHit(D_800F7F00_StarVisitEternalStar);
            }
            break;
        }
        var_s2++;
        HuPrcVSleep();
    }
        
    HuPrcSleep(0x28);
    array[0] = MBDiceRollValueGet(D_800F7F00_StarVisitEternalStar);
    MBDiceNumberKill(D_800F7F00_StarVisitEternalStar);
    MBMotionShiftSetQuick(D_800F7F08_StarVisitEternalStar, 0, 2);
    MBTweenMoveCreate(0, &D_800F7DE0_StarVisitEternalStar, 0x14, D_800F7F08_StarVisitEternalStar);
    HuPrcSleep(0xF);
    MBMotionShiftSetQuick(D_800F7F08_StarVisitEternalStar, 3, 0);
    MBMotionEndShiftSet(D_800F7F08_StarVisitEternalStar, 1, 2);
    MBTweenTurnCreate(0, &D_800F7DD4_StarVisitEternalStar, 0xA, D_800F7F08_StarVisitEternalStar);
    MBEffSlotStart(D_800F7F0C_StarVisitEternalStar, D_800F7F08_StarVisitEternalStar->coords.x, D_800F7F08_StarVisitEternalStar->coords.y - 22.0f, D_800F7F08_StarVisitEternalStar->coords.z + 50.0f, 1);
    HuPrcSleep(3);
    MBEffSlotStart(D_800F7F0C_StarVisitEternalStar, D_800F7F08_StarVisitEternalStar->coords.x + 20.0f, D_800F7F08_StarVisitEternalStar->coords.y - 22.0f, D_800F7F08_StarVisitEternalStar->coords.z + 50.0f, 1);
    HuPrcSleep(3);
    MBEffSlotStart(D_800F7F0C_StarVisitEternalStar, D_800F7F08_StarVisitEternalStar->coords.x - 20.0f, D_800F7F08_StarVisitEternalStar->coords.y - 22.0f, D_800F7F08_StarVisitEternalStar->coords.z + 50.0f, 1);
    HuPrcSleep(4);
    MBDiceBlockCreate(D_800F7F00_StarVisitEternalStar);
    
    while (1) {
        array[1] = rand8() % 10 + 1;
        if (array[1] == array[0]) {
            continue;
        } else {
            MBDiceRollValueForce(D_800F7F00_StarVisitEternalStar, array[1]);
            break;
        }
    }
    
    HuPrcSleep(0x14);
    MBMotionShiftSetQuick(D_800F7F04_StarVisitEternalStar, 3, 2);
    MBTweenMoveCreate(0, &D_800F7DEC_StarVisitEternalStar, 0x14, D_800F7F04_StarVisitEternalStar);
    HuPrcSleep(0xF);
    MBMotionShiftSetQuick(D_800F7F04_StarVisitEternalStar, -1, 2);
    MBTweenTurnCreate(0, Hu3DCameraCur, 0xA, D_800F7F04_StarVisitEternalStar);
    HuPrcSleep(0xA);
    
    var_s2 = 0;
    temp_s1 = 0;
    var_s0 = 0;

    while (var_s0 != 2) {
        switch (var_s0) {
        case 0:
            if ((var_s2 >= 0xF)) {
                var_s0 = 1;
                MBMotionSet(D_800F7F04_StarVisitEternalStar, 0, 0);
                MBMotionEndShiftSet(D_800F7F04_StarVisitEternalStar, -1, 2);
            }
            break;
        case 1:
            if (++temp_s1 == 5) {
                var_s0 = 2;
                MBDiceBlockHit(D_800F7F00_StarVisitEternalStar);
            }
            break;
        }
        var_s2++;
        HuPrcVSleep();
    }

    HuPrcSleep(0x28);
    array[1] = MBDiceRollValueGet(D_800F7F00_StarVisitEternalStar);
    MBDiceNumberKill(D_800F7F00_StarVisitEternalStar);
    MBDiceRollValueSet(D_800F7F00_StarVisitEternalStar, mbDiceMoveNum);
    MBMotionShiftSetQuick(D_800F7F04_StarVisitEternalStar, 3, 2);
    MBTweenTurnCreate(0, &D_800F7DD4_StarVisitEternalStar, 0xA, D_800F7F04_StarVisitEternalStar);
    HuPrcSleep(0xA);
    MBTweenMoveCreate(0, &D_800F7DD4_StarVisitEternalStar, 0x14, D_800F7F04_StarVisitEternalStar);
    HuPrcSleep(0xF);
    MBMotionShiftSetQuick(D_800F7F04_StarVisitEternalStar, -1, 2);
    MBTweenTurnCreate(0, &D_800F7DE0_StarVisitEternalStar, 0xA, D_800F7F04_StarVisitEternalStar);
    HuPrcSleep(0xA);
    if (array[0] > array[1]) {
        windowID = CreateTextWindow(0x3C, 0x3C, 0xE, 3);
        LoadStringIntoWindow(windowID, (void* )0x206, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, D_800F7F00_StarVisitEternalStar);
        HideTextWindow(windowID);
        MBMotionShiftSetQuick(D_800F7F04_StarVisitEternalStar, 2, 0);
        MBModelMotionWait(D_800F7F04_StarVisitEternalStar);
        MBMusicPauseFadeDown();
        PlaySound(0x44);
        PlaySound(0x6D);
        D_800F7DC0_StarVisitEternalStar = MBModelCreate(0x40U, NULL);
        HuVecCopyXYZ(&D_800F7DC0_StarVisitEternalStar->coords, D_800F7DD4_StarVisitEternalStar.x, D_800F7DD4_StarVisitEternalStar.y + 200.0f, D_800F7DD4_StarVisitEternalStar.z);
        HuVecCopyXYZ(&D_800F7DC0_StarVisitEternalStar->xScale, 0.5f, 0.5f, 0.5f);
        D_800F7DC4_StarVisitEternalStar = MBTrailCreate(D_800F7DC0_StarVisitEternalStar, 0);
        
        for (i = 0; i < 0xB5; i += 5) {
            HuVecCopyXYZ(&D_800F7DC0_StarVisitEternalStar->coords, D_800F7DD4_StarVisitEternalStar.x + (((D_800F7DE0_StarVisitEternalStar.x - D_800F7DD4_StarVisitEternalStar.x) * i) / 180.0f), D_800F7DD4_StarVisitEternalStar.y + 200.0f + (sinf(i * (M_PI/180)) * 100.0f), D_800F7DD4_StarVisitEternalStar.z + (((D_800F7DE0_StarVisitEternalStar.z - D_800F7DD4_StarVisitEternalStar.z) * i) / 180.0));
            Obj = D_800F7DC0_StarVisitEternalStar;
            Obj->rot.x = sinf((i * 0xA) * (M_PI/180));
            Obj = D_800F7DC0_StarVisitEternalStar;
            Obj->rot.z = cosf((i * 0xA) * (M_PI/180));
            HuPrcVSleep();
        }

        PlaySound(0x474);
        MBStatusFaceReset(D_800F7F00_StarVisitEternalStar, 1);
        MBPlayerVibrateSet(D_800F7F00_StarVisitEternalStar, 4);
        MBModelKill(D_800F7DC0_StarVisitEternalStar);
        D_800F7DC0_StarVisitEternalStar = NULL;
        MBTrailStop(D_800F7DC4_StarVisitEternalStar);
        D_800F7DC4_StarVisitEternalStar = NULL;
        HuCharFaceMotionLink(*D_800F7F08_StarVisitEternalStar->omObj1->model, GwPlayer[D_800F7F00_StarVisitEternalStar].character, 0x81);
        MBVecDirGet(&D_800F7F08_StarVisitEternalStar->coords, &Hu3DCameraCur->pos, &D_800F7F08_StarVisitEternalStar->rot);
        MBMotionSet(D_800F7F08_StarVisitEternalStar, 4, 0U);
        GwPlayer[D_800F7F00_StarVisitEternalStar].stars++;
        D_800F7DD0_StarVisitEternalStar = MBStarMoveOvlCall();
        HuPrcSleep(0x24);
        CharFXPlay(0x443, GwPlayer[D_800F7F00_StarVisitEternalStar].character);
        HuPrcSleep(0x30);
        MBMusicPauseFadeUp();
        D_800F7DCC_StarVisitEternalStar = 1;
        return;
    }
    
    if (GwPlayer[D_800F7F00_StarVisitEternalStar].stars == 0) {
        windowID = CreateTextWindow(0x50, 0x3C, 0xE, 3);
        LoadStringIntoWindow(windowID, (void* )0x204, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, D_800F7F00_StarVisitEternalStar);
        HideTextWindow(windowID);
        MBMotionShiftSetQuick(D_800F7F04_StarVisitEternalStar, 1, 2);
    } else {
        windowID = CreateTextWindow(0x50, 0x3C, 0xB, 3);
        LoadStringIntoWindow(windowID, (void* )0x205, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, D_800F7F00_StarVisitEternalStar);
        HideTextWindow(windowID);
    }
    
    MBMotionShiftSetQuick(D_800F7F08_StarVisitEternalStar, 5, 0);
    MBModelMotionWait(D_800F7F08_StarVisitEternalStar);
    
    if (GwPlayer[D_800F7F00_StarVisitEternalStar].stars != 0) {
        MBMusicPauseFadeDown();
        PlaySound(0x44);
        PlaySound(0x6D);
        GwPlayer[D_800F7F00_StarVisitEternalStar].stars--;
        MBPlayerVibrateSet((s32) D_800F7F00_StarVisitEternalStar, 6);
        D_800F7DC0_StarVisitEternalStar = MBModelCreate(0x40U, NULL);
        HuVecCopyXYZ(&D_800F7DC0_StarVisitEternalStar->coords, D_800F7DE0_StarVisitEternalStar.x, D_800F7DE0_StarVisitEternalStar.y + 200.0f, D_800F7DE0_StarVisitEternalStar.z);
        HuVecCopyXYZ(&D_800F7DC0_StarVisitEternalStar->xScale, 0.5f, 0.5f, 0.5f);
        D_800F7DC4_StarVisitEternalStar = MBTrailCreate(D_800F7DC0_StarVisitEternalStar, 0);
        
        for (i = 0; i < 0xB5; i += 5) {
            HuVecCopyXYZ(&D_800F7DC0_StarVisitEternalStar->coords, D_800F7DE0_StarVisitEternalStar.x + (((D_800F7DD4_StarVisitEternalStar.x - D_800F7DE0_StarVisitEternalStar.x) * i) / 180.0f), (D_800F7DE0_StarVisitEternalStar.y + 200.0f) + (sinf(i * (M_PI/180)) * 100.0f), D_800F7DE0_StarVisitEternalStar.z + (((D_800F7DD4_StarVisitEternalStar.z - D_800F7DE0_StarVisitEternalStar.z) * i) / 180.0));
            Obj = D_800F7DC0_StarVisitEternalStar;
            Obj->rot.x = sinf((i * 0xA * (M_PI/180)));
            Obj = D_800F7DC0_StarVisitEternalStar;
            Obj->rot.z = cosf((i * 0xA * (M_PI/180)));
            HuPrcVSleep();
        }
        
        PlaySound(0x474);
        MBStatusFaceReset(D_800F7F00_StarVisitEternalStar, 2);
        MBModelKill(D_800F7DC0_StarVisitEternalStar);
        D_800F7DC0_StarVisitEternalStar = NULL;
        MBTrailStop(D_800F7DC4_StarVisitEternalStar);
        D_800F7DC4_StarVisitEternalStar = NULL;
        MBMotionShiftSetQuick(D_800F7F04_StarVisitEternalStar, 1, 0);
        MBMotionEndShiftSet(D_800F7F04_StarVisitEternalStar, -1, 2);
        HuPrcSleep(0x24);
        HuPrcSleep(0x30);
        MBMusicPauseFadeUp();
    }
}


void func_800F76D4_StarVisitEternalStar(void) {
    s32 windowID;
    s32 temp_s0;

    if (omovlevtno == 0) {
        MBMusicFadeDown();
        HuPrcSleep(0x10);
        PlaySound(0xF0);
        HuPrcSleep(10);
    } else {
        HuPrcSleep(8);
    }
    
    if (GwPlayer[D_800F7F00_StarVisitEternalStar].stars >= 99) {
        windowID = CreateTextWindow(0x78, 0x3C, 0xC, 4);
        LoadStringIntoWindow(windowID, (void*)0x207, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, D_800F7F00_StarVisitEternalStar);
        HideTextWindow(windowID);
    }
    else if (GwPlayer[D_800F7F00_StarVisitEternalStar].coins < 20) {
        windowID = CreateTextWindow(0x78, 0x28, 0xC, 6);
        LoadStringIntoWindow(windowID, (void*)0x200, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, D_800F7F00_StarVisitEternalStar);
        HideTextWindow(windowID);
    } else {
        windowID = CreateTextWindow(0x6E, 0x28, 0xC, 7);
        LoadStringIntoWindow(windowID, (void*)0x201, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        while ((HuWinStatGet(windowID)) != 0) {
            HuPrcVSleep();
        }
    
        temp_s0 = func_800F66D8_StarVisitEternalStar(windowID);
        HideTextWindow(windowID);
        
        if (temp_s0 == 2) {
            D_800F7DC8_StarVisitEternalStar = 1;
        } else if (temp_s0 == 1) {
            windowID = CreateTextWindow(0x78, 0x50, 9, 2);
            LoadStringIntoWindow(windowID, (void*)0x202, -1, -1);
            HuWinMesSpeedSet(windowID, 0);
            ShowTextWindow(windowID);
            sMBWinInputExec(windowID, D_800F7F00_StarVisitEternalStar);
            HideTextWindow(windowID);
        } else {
            MBCoinTakeCreate(D_800F7F00_StarVisitEternalStar, -0x14);
            HuPrcSleep(0x1E);
            windowID = CreateTextWindow(0x32, 0x3C, 0x13, 3);
            LoadStringIntoWindow(windowID, (void*)0x203, -1, -1);
            HuWinMesSpeedSet(windowID, 0);
            ShowTextWindow(windowID);
            sMBWinInputExec(windowID, D_800F7F00_StarVisitEternalStar);
            HideTextWindow(windowID);
            func_800F6898_StarVisitEternalStar();
        }
    }
    
    omSysExitReq = 1;
    
    while (1) {
        HuPrcVSleep();
    }

}

void func_800F7978_StarVisitEternalStar(void) {
    if (WipeStatGet() == 0) {
        func_800F7D98_StarVisitEternalStar();
        func_800F7C88_StarVisitEternalStar();
        MBStatusClose();
        HuWinAllKill();
        MBDiceKillAll();
        MBDiceNumberKill(D_800F7F00_StarVisitEternalStar);
        if (D_800F7DC8_StarVisitEternalStar == 0) {
            omOvlReturnEx(1);
            return;
        }
        MBEventEnd();
        MBEventReturnCall(0x5E, D_800F7DC8_StarVisitEternalStar);
    }
}

void func_800F7A08_StarVisitEternalStar(omObjData* arg0) {
    if (omSysExitReq != 0) {
        if (D_800F7DC8_StarVisitEternalStar != 0) {
            InitFadeOut(6, 8);
        } else {
            if (D_800F7DCC_StarVisitEternalStar != 0) {
                if (D_800F7DD0_StarVisitEternalStar == 1) {
                    HuAudSeqFadeOut(0x20);
                }
            }
            InitFadeOut(2, 16);
        }
        arg0->func_ptr = &func_800F7978_StarVisitEternalStar;
    }
}

void func_800F7A90_StarVisitEternalStar(void) {
    MBModelInit();
    MBMotionEndShiftInit();
    MBEffSlotInit();
    D_800F7F0C_StarVisitEternalStar = MBEffSlotCreate(0x26, 0x20);
    D_800F7F04_StarVisitEternalStar = MBModelCreate(0x78, &D_800F7DF8_StarVisitEternalStar);
    D_800F7F04_StarVisitEternalStar->coords.x = D_800F7DD4_StarVisitEternalStar.x;
    D_800F7F04_StarVisitEternalStar->coords.y = D_800F7DD4_StarVisitEternalStar.y;
    D_800F7F04_StarVisitEternalStar->coords.z = D_800F7DD4_StarVisitEternalStar.z;
    D_800F7F04_StarVisitEternalStar->xScale = D_800F7F04_StarVisitEternalStar->yScale = D_800F7F04_StarVisitEternalStar->zScale = 1.5f;
    D_800F7F08_StarVisitEternalStar = MBModelCreate(MBPlayerModelNoGet(D_800F7F00_StarVisitEternalStar), D_800F7EB4_StarVisitEternalStar[GwPlayer[D_800F7F00_StarVisitEternalStar].character]);
    D_800F7F08_StarVisitEternalStar->coords.x = D_800F7DE0_StarVisitEternalStar.x;
    D_800F7F08_StarVisitEternalStar->coords.y = D_800F7DE0_StarVisitEternalStar.y;
    D_800F7F08_StarVisitEternalStar->coords.z = D_800F7DE0_StarVisitEternalStar.z;
    HuCharFaceMotionLoad(*D_800F7F08_StarVisitEternalStar->omObj1->model, GwPlayer[D_800F7F00_StarVisitEternalStar].character, 0x80);
    MBVecDirGet(&D_800F7F08_StarVisitEternalStar->coords, &D_800F7F04_StarVisitEternalStar->coords, &D_800F7F08_StarVisitEternalStar->rot);
    MBVecDirGet(&D_800F7F04_StarVisitEternalStar->coords, &D_800F7F08_StarVisitEternalStar->coords, &D_800F7F04_StarVisitEternalStar->rot);
    MBPlayerModelDefaultCreate(D_800F7F00_StarVisitEternalStar);
    MBModelDispOff(GwPlayer[D_800F7F00_StarVisitEternalStar].player_obj);
    (GwPlayer[D_800F7F00_StarVisitEternalStar].player_obj)->coords.x = D_800F7DEC_StarVisitEternalStar.x;
    (GwPlayer[D_800F7F00_StarVisitEternalStar].player_obj)->coords.y = D_800F7DEC_StarVisitEternalStar.y;
    (GwPlayer[D_800F7F00_StarVisitEternalStar].player_obj)->coords.z = D_800F7DEC_StarVisitEternalStar.z;
}

void func_800F7C88_StarVisitEternalStar(void) {
    MBModelKill(D_800F7F08_StarVisitEternalStar);
    MBModelKill(D_800F7F04_StarVisitEternalStar);
    
    if (D_800F7DC0_StarVisitEternalStar != NULL) {
        MBModelKill(D_800F7DC0_StarVisitEternalStar);
    }
    if (D_800F7DC4_StarVisitEternalStar != NULL) {
        MBTrailStop(D_800F7DC4_StarVisitEternalStar);
    }
    
    MBPlayerModelKill(D_800F7F00_StarVisitEternalStar);
    MBMotionEndShiftClose();
}

void func_800F7CF8_StarVisitEternalStar(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(0x47);
}

void func_800F7D98_StarVisitEternalStar(void) {
    MBBackKill();
    MBBackClose();
}
