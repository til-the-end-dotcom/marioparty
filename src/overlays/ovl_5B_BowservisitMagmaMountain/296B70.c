#include "engine/process.h"
#include "296B70.h"

Object* D_800F7590_BowservisitMagmaMountain = NULL;
s32 D_800F7594_BowservisitMagmaMountain = -1;
s32 D_800F7598_BowservisitMagmaMountain = -1;
void* D_800F759C_BowservisitMagmaMountain = NULL;
Vec3f D_800F75A0_BowservisitMagmaMountain = {0.0f, 0.0f, 840.0f};
Vec3f D_800F75AC_BowservisitMagmaMountain = {0.0f, 0.0f, 1250.0f};
Vec3f D_800F75B8_BowservisitMagmaMountain = {80.0f, 0.0f, 1520.0f};
s32 D_800F75C4_BowservisitMagmaMountain[] = {0x00000004, 0x000A006A, 0x000A006C, 0x000A006B, 0x000A0068};
s32 D_800F75D8_BowservisitMagmaMountain[] = {0x00000002, 0x0001000A, 0x0001003E};
s32 D_800F75E4_BowservisitMagmaMountain[] = {0x00000002, 0x0002000A, 0x0002003E};
s32 D_800F75F0_BowservisitMagmaMountain[] = {0x00000002, 0x0006000A, 0x0006003E};
s32 D_800F75FC_BowservisitMagmaMountain[] = {0x00000002, 0x0003000A, 0x0003003E};
s32 D_800F7608_BowservisitMagmaMountain[] = {0x00000002, 0x0004000A, 0x0004003E};
s32 D_800F7614_BowservisitMagmaMountain[] = {0x00000002, 0x0005000A, 0x0005003E};
s32* D_800F7620_BowservisitMagmaMountain[] = {D_800F75D8_BowservisitMagmaMountain, D_800F75E4_BowservisitMagmaMountain, D_800F75F0_BowservisitMagmaMountain, D_800F75FC_BowservisitMagmaMountain, D_800F7608_BowservisitMagmaMountain, D_800F7614_BowservisitMagmaMountain};

void func_800F65E0_BowservisitMagmaMountain(void) {
    D_800F7650_BowservisitMagmaMountain = GwSystem.curPlayerIndex;
    omInitObjMan(0x32, 0x32);
    func_800F74C0_BowservisitMagmaMountain();
    func_800F7120_BowservisitMagmaMountain();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    MBDiceInit();
    omAddPrcObj(func_800F66C4_BowservisitMagmaMountain, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &func_800F70D4_BowservisitMagmaMountain);
    PlayMusic(0x12);
    SetFadeInTypeAndTime(3, 0x10);
}

void func_800F66C4_BowservisitMagmaMountain(void) { //fix me: remove gotos
    char sp10;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 var_f22;
    f32 var_f24;
    s32 var_s2;
    s32 var_s1_3;
    Object* temp_s0_4;
    omObjData* tempStruct04;
    s32 windowID;
    s32 tempVar;
    s32 tempVar2;
    s32 temp_s2;

    HuPrcSleep(0x10);
    PlaySound(0x46A);
    HuPrcSleep(0xA);

    if (GwPlayer[D_800F7650_BowservisitMagmaMountain].stars != 0 && GwPlayer[D_800F7650_BowservisitMagmaMountain].coins == 0) {
        windowID = CreateTextWindow(0x3C, 0x3C, 0x12, 3);
        LoadStringIntoWindow(windowID, (void* )0x1EE, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, D_800F7650_BowservisitMagmaMountain);
        HideTextWindow(windowID);
        labelTest:
        MBMotionShiftSetQuick(D_800F7658_BowservisitMagmaMountain, 2, 0);
        HuPrcSleep(15);
        PlaySound(0x6C);
        HuPrcSleep(5);
        MBMotionSet(D_800F765C_BowservisitMagmaMountain, 0, 0);
        D_800F7598_BowservisitMagmaMountain = LoadFormFile(0x1E, 0x6B9);
        var_s1_3 = 0;
        Hu3DModelPosSet(D_800F7598_BowservisitMagmaMountain, D_800F765C_BowservisitMagmaMountain->coords.x, D_800F765C_BowservisitMagmaMountain->coords.y, D_800F765C_BowservisitMagmaMountain->coords.z);
        Hu3DModelScaleSet(D_800F7598_BowservisitMagmaMountain, 0.5f, 0.5f, 0.5f);
        MBStatusFaceReset(D_800F7650_BowservisitMagmaMountain, 2);
        GwPlayer[D_800F7650_BowservisitMagmaMountain].stars--;
        MBPlayerVibrateSet(D_800F7650_BowservisitMagmaMountain, 6);
        CharFXPlayPlayer(0x44A, D_800F7650_BowservisitMagmaMountain);
        PlaySound(0x79);
        D_800F7590_BowservisitMagmaMountain = MBModelCreate(0x25, 0);
        D_800F7590_BowservisitMagmaMountain->coords.x = D_800F75B8_BowservisitMagmaMountain.x;
        D_800F7590_BowservisitMagmaMountain->coords.y = D_800F75B8_BowservisitMagmaMountain.y + 200.0f;
        D_800F7590_BowservisitMagmaMountain->coords.z = D_800F75B8_BowservisitMagmaMountain.z;
        tempStruct04 = D_800F7590_BowservisitMagmaMountain->omObj1;
        tempStruct04->rot.x = 90.0f;
        D_800F7590_BowservisitMagmaMountain->xScale = D_800F7590_BowservisitMagmaMountain->yScale = D_800F7590_BowservisitMagmaMountain->zScale = 0.5f;
        D_800F759C_BowservisitMagmaMountain = MBTrailCreate(D_800F7590_BowservisitMagmaMountain, 0);
            var_f24 = 0.0f;
            var_f22 = 7.0f;
            do {
                temp_s0_4 = D_800F7590_BowservisitMagmaMountain;
                temp_s0_4->coords.y = D_800F75B8_BowservisitMagmaMountain.y + 200.0f + (f32) (var_s1_3 / 2);
                temp_f20 = var_s1_3 * 5 * (M_PI/180);
                temp_s0_4->coords.x = (sinf(temp_f20) * var_f22) + D_800F75B8_BowservisitMagmaMountain.x;
                temp_s0_4 = D_800F7590_BowservisitMagmaMountain;
                temp_s0_4->coords.z = (cosf(temp_f20) * var_f22) + D_800F75B8_BowservisitMagmaMountain.z;
                temp_s0_4 = D_800F7590_BowservisitMagmaMountain;
                temp_f20_2 = var_f24 * (M_PI/180);
                temp_s0_4->rot.x = sinf(temp_f20_2);
                temp_s0_4 = D_800F7590_BowservisitMagmaMountain;
                temp_s0_4->rot.z = cosf(temp_f20_2);
                HuPrcVSleep();
                if (var_s1_3 == 0x4B) {
                    MBMotionSet(D_800F7658_BowservisitMagmaMountain, 0, 0);
                    MBMotionEndShiftSet(D_800F7658_BowservisitMagmaMountain, 3, 2);
                    PlaySound(0x9E);
                    D_800F7594_BowservisitMagmaMountain = LoadFormFile(0x1D, 0x6B9);
                    Hu3DModelPosSet(D_800F7594_BowservisitMagmaMountain, D_800F765C_BowservisitMagmaMountain->coords.x, D_800F765C_BowservisitMagmaMountain->coords.y, D_800F765C_BowservisitMagmaMountain->coords.z);
                }
                var_s1_3 += 5;
                var_f24 += 10.0f;
                var_f22 += 0.0f;
            } while (var_s1_3 < 0x15F);
            MBModelKill(D_800F7590_BowservisitMagmaMountain);
            D_800F7590_BowservisitMagmaMountain = NULL;
            MBTrailStop(D_800F759C_BowservisitMagmaMountain);
            D_800F759C_BowservisitMagmaMountain = NULL;
    }

    else if (GwPlayer[D_800F7650_BowservisitMagmaMountain].coins != 0 && GwPlayer[D_800F7650_BowservisitMagmaMountain].stars == 0) {
        windowID = CreateTextWindow(0x3C, 0x3C, 0x12, 3);
        if (!(GwPlayer[D_800F7650_BowservisitMagmaMountain].coins < 0x14)) {
            var_s2 = 0x14;
        } else {
            var_s2 = GwPlayer[D_800F7650_BowservisitMagmaMountain].coins;
        }
        sprintf(&sp10, "%d", var_s2);
        HuWinInsertMesSet(windowID, &sp10, 0);
        LoadStringIntoWindow(windowID, (void* )0x1E6, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, D_800F7650_BowservisitMagmaMountain);
        HideTextWindow(windowID);
        labelTemp2:
        MBMotionSet(D_800F7658_BowservisitMagmaMountain, 0, 0);
        MBMotionEndShiftSet(D_800F7658_BowservisitMagmaMountain, 3, 2);
        MBMotionShiftSetQuick(D_800F765C_BowservisitMagmaMountain, 1, 0);
        MBCoinTakeCreate(D_800F7650_BowservisitMagmaMountain, -var_s2);
        MBPlayerVibrateSet(D_800F7650_BowservisitMagmaMountain, 5);
        CharFXPlayPlayer(0x44A, D_800F7650_BowservisitMagmaMountain);
        HuPrcSleep(0x1E);
    }

    else if (GwPlayer[D_800F7650_BowservisitMagmaMountain].stars == 0 && GwPlayer[D_800F7650_BowservisitMagmaMountain].coins == 0) {
        windowID = CreateTextWindow(0x3C, 0x3C, 0x11, 3);
        LoadStringIntoWindow(windowID, (void*)0x1EA, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        goto label3;
    } else {
        windowID = CreateTextWindow(0x3C, 0x3C, 0x10, 3);
        LoadStringIntoWindow(windowID, (void*)0x1E7, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, D_800F7650_BowservisitMagmaMountain);
        HideTextWindow(windowID);
        MBDiceKoopaBlockCreate(D_800F7650_BowservisitMagmaMountain);
        temp_s2 = 0;
        tempVar2 = 0;
        tempVar = 0;
        while (tempVar != 2) {
            switch (tempVar) {
            case 0:
                if (((GwPlayer[D_800F7650_BowservisitMagmaMountain].flags & 1) && (temp_s2 >= 0xF)) || (!(GwPlayer[D_800F7650_BowservisitMagmaMountain].flags & 1) && (ContBtnTrg[GwPlayer[D_800F7650_BowservisitMagmaMountain].port] & 0x8000))) {
                    tempVar = 1;
                    MBMotionShiftSetQuick(D_800F7658_BowservisitMagmaMountain, 1, 0);
                    MBMotionEndShiftSet(D_800F7658_BowservisitMagmaMountain, 3, 2); 
                }
                break;
            case 1:
                if (++tempVar2 == 20) {
                    tempVar = 2;
                    MBDiceBlockHit(D_800F7650_BowservisitMagmaMountain);
                }
                break;
            }
            temp_s2++;
            HuPrcVSleep();
        }

        HuPrcSleep(0x1E);

        if (MBDiceKoopaResultGet(D_800F7650_BowservisitMagmaMountain) == 0) {
            windowID = CreateTextWindow(0x46, 0x41, 0xE, 2);
            if (!(GwPlayer[D_800F7650_BowservisitMagmaMountain].coins < 0x14)) {
                var_s2 = 0x14;
            } else {
                var_s2 = GwPlayer[D_800F7650_BowservisitMagmaMountain].coins;
            }

            sprintf(&sp10, "%d", var_s2);
            HuWinInsertMesSet(windowID, &sp10, 0);
            LoadStringIntoWindow(windowID, (void* )0x1E9, -1, -1);
            HuWinMesSpeedSet(windowID, 0);
            ShowTextWindow(windowID);
            sMBWinInputExec(windowID, D_800F7650_BowservisitMagmaMountain);
            HideTextWindow(windowID);
            MBDiceNumberKill(D_800F7650_BowservisitMagmaMountain);
            goto labelTemp2;
        }
        windowID = CreateTextWindow(0x50, 0x41, 0x0D, 2);
        LoadStringIntoWindow(windowID, (void*)0x1E8, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, D_800F7650_BowservisitMagmaMountain);
        HideTextWindow(windowID);
        MBDiceNumberKill(D_800F7650_BowservisitMagmaMountain);
        goto labelTest;
    }
    windowID = CreateTextWindow(0x50, 0x3C, 0xF, 3);
    LoadStringIntoWindow(windowID, (void* )0x1EF, -1, -1);
    HuWinMesSpeedSet(windowID, 0);
    ShowTextWindow(windowID);
    PlaySound(0x469);
    label3:
    sMBWinInputExec(windowID, D_800F7650_BowservisitMagmaMountain);
    HideTextWindow(windowID);
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

void func_800F7074_BowservisitMagmaMountain(void) {
    if (WipeStatGet() == 0) {
        func_800F7560_BowservisitMagmaMountain();
        func_800F7404_BowservisitMagmaMountain();
        MBStatusClose();
        HuWinAllKill();
        MBDiceKillAll();
        MBDiceNumberKill(D_800F7650_BowservisitMagmaMountain);
        omOvlReturnEx(1);
    }
}

void func_800F70D4_BowservisitMagmaMountain(omObjData* arg0) {
    if (omSysExitReq != 0) {
        InitFadeOut(3, 0x10);
        HuAudSeqFadeOut(0x20);
        arg0->func_ptr = &func_800F7074_BowservisitMagmaMountain;
    }
}

void func_800F7120_BowservisitMagmaMountain(void) {
    Object* temp_s0;
    Object* temp_s0_2;

    MBModelInit();
    MBMotionEndShiftInit();
    D_800F7654_BowservisitMagmaMountain = MBModelCreate(0x76U, NULL);
    Hu3DModelDynamicFree(*D_800F7654_BowservisitMagmaMountain->omObj1->model);
    VEC3F_COPY_TO_OBJ(D_800F7654_BowservisitMagmaMountain, D_800F75A0_BowservisitMagmaMountain);
    D_800F7654_BowservisitMagmaMountain->xScale = D_800F7654_BowservisitMagmaMountain->yScale = D_800F7654_BowservisitMagmaMountain->zScale = 1.5f;
    Hu3DModelTaskModeSet(*D_800F7654_BowservisitMagmaMountain->omObj1->model, 0);
    temp_s0 = D_800F7654_BowservisitMagmaMountain;
    temp_s0->rot.x = sinf(0.10471976f);
    temp_s0_2 = D_800F7654_BowservisitMagmaMountain;
    temp_s0_2->rot.z = cosf(0.10471976f);
    D_800F7658_BowservisitMagmaMountain = MBModelCreate(6U, &D_800F75C4_BowservisitMagmaMountain);
    Hu3DModelDynamicFree(*D_800F7658_BowservisitMagmaMountain->omObj1->model);
    D_800F7658_BowservisitMagmaMountain->coords.x = D_800F75A0_BowservisitMagmaMountain.x;
    D_800F7658_BowservisitMagmaMountain->coords.y = D_800F75A0_BowservisitMagmaMountain.y;
    D_800F7658_BowservisitMagmaMountain->coords.z = D_800F75A0_BowservisitMagmaMountain.z + 200.0f;
    D_800F7658_BowservisitMagmaMountain->xScale = D_800F7658_BowservisitMagmaMountain->yScale = D_800F7658_BowservisitMagmaMountain->zScale = 1.5f;
    Hu3DModelTaskModeSet(*D_800F7658_BowservisitMagmaMountain->omObj1->model, 0);
    Hu3DModelAttrChange(*D_800F7658_BowservisitMagmaMountain->omObj2->model, 0x180, 0x80);
    Hu3DModelRemakeStatic(*D_800F7658_BowservisitMagmaMountain->omObj2->model);
    D_800F765C_BowservisitMagmaMountain = MBModelCreate(MBPlayerModelNoGet(D_800F7650_BowservisitMagmaMountain), D_800F7620_BowservisitMagmaMountain[GwPlayer[D_800F7650_BowservisitMagmaMountain].character]);
    Hu3DModelDynamicFree(*D_800F765C_BowservisitMagmaMountain->omObj1->model);
    VEC3F_COPY_TO_OBJ(D_800F765C_BowservisitMagmaMountain, D_800F75B8_BowservisitMagmaMountain);
    MBVecDirGet(&D_800F765C_BowservisitMagmaMountain->coords, &D_800F7658_BowservisitMagmaMountain->coords, &D_800F765C_BowservisitMagmaMountain->rot);
    MBVecDirGet(&D_800F7658_BowservisitMagmaMountain->coords, &D_800F765C_BowservisitMagmaMountain->coords, &D_800F7658_BowservisitMagmaMountain->rot);
    MBPlayerModelDefaultCreate(D_800F7650_BowservisitMagmaMountain);
    MBModelDispOff(GwPlayer[D_800F7650_BowservisitMagmaMountain].player_obj);
    (GwPlayer[D_800F7650_BowservisitMagmaMountain].player_obj)->coords.x = D_800F75AC_BowservisitMagmaMountain.x;
    (GwPlayer[D_800F7650_BowservisitMagmaMountain].player_obj)->coords.y = D_800F75AC_BowservisitMagmaMountain.y;
    (GwPlayer[D_800F7650_BowservisitMagmaMountain].player_obj)->coords.z = D_800F75AC_BowservisitMagmaMountain.z;
}

void func_800F7404_BowservisitMagmaMountain(void) {
    MBModelKill(D_800F7654_BowservisitMagmaMountain);
    MBModelKill(D_800F7658_BowservisitMagmaMountain);
    MBModelKill(D_800F765C_BowservisitMagmaMountain);
    
    if (D_800F7590_BowservisitMagmaMountain != NULL) {
        MBModelKill(D_800F7590_BowservisitMagmaMountain);
    }

    if (D_800F759C_BowservisitMagmaMountain != NULL) {
        MBTrailStop(D_800F759C_BowservisitMagmaMountain);
    }
    
    if (D_800F7594_BowservisitMagmaMountain != -1) {
        Hu3DModelKill(D_800F7594_BowservisitMagmaMountain);
    }
    
    if (D_800F7598_BowservisitMagmaMountain != -1) {
        Hu3DModelKill(D_800F7598_BowservisitMagmaMountain);
    }
    
    MBPlayerModelKill(D_800F7650_BowservisitMagmaMountain);
    MBMotionEndShiftClose();
}

void func_800F74C0_BowservisitMagmaMountain(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(0x3B);
}

void func_800F7560_BowservisitMagmaMountain(void) {
    MBBackKill();
    MBBackClose();
}
