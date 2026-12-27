#include "engine/process.h"
#include "29A400.h"

u8 D_800F6C60_KoopaVisitEternalStar[] = {10, 20, 30, 40, 50};
s32 D_800F6C68_KoopaVisitEternalStar[] = {
    2, 9, 20, 29, 41, 49, 58, 71, 71, 101, 71
};

Vec3f D_800F6C94_KoopaVisitEternalStar = {-80.0f, 0.0f, 1310.0f};
Vec3f D_800F6CA0_KoopaVisitEternalStar = {80.0f, 0.0f, 1520.0f};

s32 D_800F6CAC_KoopaVisitEternalStar[] = {
    0x00000001, 0x00010039,
};

s32 D_800F6CB4_KoopaVisitEternalStar[] = {
    0x00000001, 0x00020039
};

s32 D_800F6CBC_KoopaVisitEternalStar[] = {
    0x00000001, 0x00060039
};

s32 D_800F6CC4_KoopaVisitEternalStar[] = {
    0x00000001, 0x00030039,
};

s32 D_800F6CCC_KoopaVisitEternalStar[] = {
    0x00000001, 0x00040039
};

s32 D_800F6CD4_KoopaVisitEternalStar[] = {
    0x00000001, 0x00050039
};

s32* D_800F6CDC_KoopaVisitEternalStar[] = {
    D_800F6CAC_KoopaVisitEternalStar,
    D_800F6CB4_KoopaVisitEternalStar,
    D_800F6CBC_KoopaVisitEternalStar,
    D_800F6CC4_KoopaVisitEternalStar,
    D_800F6CCC_KoopaVisitEternalStar,
    D_800F6CD4_KoopaVisitEternalStar
};

void sMBWinInputExec(s32, u8);

void func_800F65E0_KoopaVisitEternalStar(void) {
    D_800F6D10_KoopaVisitEternalStar = GwSystem.curBoardIndex;
    D_800F6D11_KoopaVisitEternalStar = GwSystem.curPlayerIndex;
    if (GwCommon.boardWork[31] % 10 == 0) { //GwCommon.boardWork[31] is amountOfTimesStartPassed
        D_800F6D12_KoopaVisitEternalStar = GwCommon.boardWork[31] / 10;
        if (D_800F6D12_KoopaVisitEternalStar >= 5) {
            D_800F6D12_KoopaVisitEternalStar = 4;
        }
    } else {
        D_800F6D12_KoopaVisitEternalStar = 0;
    }
    omInitObjMan(0x32, 0xA);
    func_800F6B80_KoopaVisitEternalStar();
    func_800F69CC_KoopaVisitEternalStar();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(&func_800F673C_KoopaVisitEternalStar, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &func_800F6988_KoopaVisitEternalStar);
    SetFadeInTypeAndTime(1, 0x10);
}

void func_800F673C_KoopaVisitEternalStar(void) {
    char buffer1[8];
    char buffer2[8];
    s16 temp_s0;
    
    MBMusicFadeDown();
    HuPrcSleep(0x1A);
    if (GwCommon.boardWork[31] % 10 == 0) { //GwCommon.boardWork[31] is amountOfTimesStartPassed
        temp_s0 = CreateTextWindow(0x32, 0x32, 0xF, 4);
        sprintf(buffer1, "%d", GwCommon.boardWork[31]);
        sprintf(buffer2, "%d", D_800F6C60_KoopaVisitEternalStar[D_800F6D12_KoopaVisitEternalStar]);
        HuWinInsertMesSet(temp_s0, buffer1, 0);
        HuWinInsertMesSet(temp_s0, buffer2, 1);
        LoadStringIntoWindow(temp_s0, (void*)0x17A, -1, -1);
        HuWinMesSpeedSet(temp_s0, 0);
        ShowTextWindow(temp_s0);
        PlaySound(0x432);
        sMBWinInputExec(temp_s0, D_800F6D11_KoopaVisitEternalStar);
        HideTextWindow(temp_s0);
    } else {
        temp_s0 = CreateTextWindow(0x50, 0x3C, 0xC, 3);
        LoadStringIntoWindow(temp_s0, (void*)0x239, -1, -1);
        HuWinMesSpeedSet(temp_s0, 0);
        ShowTextWindow(temp_s0);
        PlaySound(0x432);
        sMBWinInputExec(temp_s0, D_800F6D11_KoopaVisitEternalStar);
        HideTextWindow(temp_s0);
    }
    
    MBVecDirGet(&D_800F6D18_KoopaVisitEternalStar->coords, &Hu3DCameraCur->pos, &D_800F6D18_KoopaVisitEternalStar->rot);
    MBMotionShiftSetQuick(D_800F6D18_KoopaVisitEternalStar, 0, 0);
    CharFXPlay(0x451, GwPlayer[D_800F6D11_KoopaVisitEternalStar].character);
    MBCoinTakeCreate(D_800F6D11_KoopaVisitEternalStar, D_800F6C60_KoopaVisitEternalStar[D_800F6D12_KoopaVisitEternalStar]);
    HuPrcSleep(0x28);
    omSysExitReq = 1;
    
    while (1) {
       HuPrcVSleep(); 
    }
}

void func_800F693C_KoopaVisitEternalStar(void) {
    if (WipeStatGet() == 0) {
        func_800F6C34_KoopaVisitEternalStar();
        func_800F6B3C_KoopaVisitEternalStar();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

void func_800F6988_KoopaVisitEternalStar(omObjData* arg0) {
    if (omSysExitReq != 0) {
        InitFadeOut(1, 0x10);
        arg0->func_ptr = &func_800F693C_KoopaVisitEternalStar;
    }
}

void func_800F69CC_KoopaVisitEternalStar(void) {
    MBModelInit();
    if (_CheckFlag(0x2C) == 0) {
        D_800F6D14_KoopaVisitEternalStar = MBModelCreate(8, NULL);
        MBFlagCreate(*D_800F6D14_KoopaVisitEternalStar->omObj1->model);
    } else {
        D_800F6D14_KoopaVisitEternalStar = MBModelCreate(0x83, NULL);
    }

    D_800F6D14_KoopaVisitEternalStar->coords.x = D_800F6C94_KoopaVisitEternalStar.x;
    D_800F6D14_KoopaVisitEternalStar->coords.y = D_800F6C94_KoopaVisitEternalStar.y;
    D_800F6D14_KoopaVisitEternalStar->coords.z = D_800F6C94_KoopaVisitEternalStar.z;
    D_800F6D18_KoopaVisitEternalStar = MBModelCreate(MBPlayerModelNoGet(D_800F6D11_KoopaVisitEternalStar), D_800F6CDC_KoopaVisitEternalStar[GwPlayer[D_800F6D11_KoopaVisitEternalStar].character]);
    D_800F6D18_KoopaVisitEternalStar->coords.x = D_800F6CA0_KoopaVisitEternalStar.x;
    D_800F6D18_KoopaVisitEternalStar->coords.y = D_800F6CA0_KoopaVisitEternalStar.y;
    D_800F6D18_KoopaVisitEternalStar->coords.z = D_800F6CA0_KoopaVisitEternalStar.z;
    HuCharFaceMotionLoad(*D_800F6D18_KoopaVisitEternalStar->omObj1->model, GwPlayer[D_800F6D11_KoopaVisitEternalStar].character, 0x80);
    MBVecDirGet(&D_800F6D14_KoopaVisitEternalStar->coords, &D_800F6D18_KoopaVisitEternalStar->coords, &D_800F6D14_KoopaVisitEternalStar->rot);
    MBVecDirGet(&D_800F6D18_KoopaVisitEternalStar->coords, &D_800F6D14_KoopaVisitEternalStar->coords, &D_800F6D18_KoopaVisitEternalStar->rot);
}

void func_800F6B3C_KoopaVisitEternalStar(void) {
    MBModelKill(D_800F6D14_KoopaVisitEternalStar);
    MBModelKill(D_800F6D18_KoopaVisitEternalStar);
    if (_CheckFlag(0x2C) == 0) {
        MBCameraProcKill();
    }
}

void func_800F6B80_KoopaVisitEternalStar(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(D_800F6C68_KoopaVisitEternalStar[D_800F6D10_KoopaVisitEternalStar]);
}

void func_800F6C34_KoopaVisitEternalStar(void) {
    MBBackKill();
    MBBackClose();
}
