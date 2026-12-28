#include "engine/process.h"
#include "29AB30.h"

extern s32 D_800F6E7C_KoopaStartBonus[];
extern s32 D_800F6D30_KoopaStartBonus[];
extern Vec3f D_800F6D50_KoopaStartBonus[];
extern Vec3f D_800F6DB0_KoopaStartBonus[];
extern s32* D_800F6E64_KoopaStartBonus[];

void sMBWinInputExec(s32, u8);

void func_800F65E0_KoopaStartBonus(void) {
    D_800F6EC0_KoopaStartBonus = GwSystem.curBoardIndex;
    D_800F6EC1_KoopaStartBonus = GwSystem.curPlayerIndex;
    omInitObjMan(0x32, 0xA);
    func_800F6B8C_KoopaStartBonus();
    func_800F69BC_KoopaStartBonus();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(&func_800F66C4_KoopaStartBonus, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &func_800F6978_KoopaStartBonus);
    SetFadeInTypeAndTime(1, 0x10);
}


void func_800F66C4_KoopaStartBonus(void) {
    s16 textWindowID;

    MBMusicFadeDown();
    HuPrcSleep(26);
    MBModelVelYZSet(D_800F6EC4_KoopaStartBonus, 0, -3.0f);
    MBModelJumpWait(D_800F6EC4_KoopaStartBonus);
    PlaySound(117);
    HuPrcSleep(10);
    textWindowID = CreateTextWindow(80, 60, 12, 3);
    LoadStringIntoWindow(textWindowID, (void*)382, -1, -1);
    HuWinMesSpeedSet(textWindowID, 0);
    ShowTextWindow(textWindowID);
    PlaySound(0x432);
    sMBWinInputExec(textWindowID, D_800F6EC1_KoopaStartBonus);
    HideTextWindow(textWindowID);
    MBVecDirGet(&D_800F6EC8_KoopaStartBonus->coords , &Hu3DCameraCur->pos, &D_800F6EC8_KoopaStartBonus->rot );
    MBMotionShiftSetQuick(D_800F6EC8_KoopaStartBonus, 0, 0);
    CharFXPlay(0x451, GwPlayer[D_800F6EC1_KoopaStartBonus].character);
    MBCoinTakeCreate(D_800F6EC1_KoopaStartBonus, 20);
    HuPrcSleep(40);
    MBMotionSet(D_800F6EC8_KoopaStartBonus, 1, 2);
    MBTweenTurnCreate(0, &D_800F6EC4_KoopaStartBonus->coords, 10, D_800F6EC8_KoopaStartBonus);
    HuPrcSleep(10);
    MBMotionShiftSetQuick(D_800F6EC8_KoopaStartBonus, -1, 2);
    textWindowID = CreateTextWindow(100, 60, 14, 3);
    LoadStringIntoWindow(textWindowID, (void*)383, -1, -1);
    HuWinMesSpeedSet(textWindowID, 0);
    ShowTextWindow(textWindowID);
    PlaySound(0x432);
    sMBWinInputExec(textWindowID, D_800F6EC1_KoopaStartBonus);
    HideTextWindow(textWindowID);
    MBMotionShiftSetQuick(D_800F6EC4_KoopaStartBonus, 2, 2);
    MBTweenTurnCreate(0, &D_800F6E10_KoopaStartBonus, 10, D_800F6EC4_KoopaStartBonus);
    PlaySound(85);
    HuPrcSleep(10);
    MBTweenMoveCreate(0, &D_800F6E10_KoopaStartBonus, 20, D_800F6EC4_KoopaStartBonus);
    PlaySound(85);
    HuPrcSleep(20);
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

void func_800F692C_KoopaStartBonus(void) {
    if (WipeStatGet() == 0) {
        func_800F6D04_KoopaStartBonus();
        func_800F6B58_KoopaStartBonus();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

void func_800F6978_KoopaStartBonus(omObjData* arg0) {
    if (omSysExitReq != 0) {
        InitFadeOut(1, 16);
        arg0->func_ptr = &func_800F692C_KoopaStartBonus;
    }
}

void func_800F69BC_KoopaStartBonus(void) {
    MBModelInit();
    D_800F6EC4_KoopaStartBonus = MBModelCreate(8, &D_800F6E7C_KoopaStartBonus);
    D_800F6EC4_KoopaStartBonus->coords.x = D_800F6D50_KoopaStartBonus[D_800F6EC0_KoopaStartBonus].x;
    D_800F6EC4_KoopaStartBonus->coords.y = D_800F6D50_KoopaStartBonus[D_800F6EC0_KoopaStartBonus].y;
    D_800F6EC4_KoopaStartBonus->coords.z = D_800F6D50_KoopaStartBonus[D_800F6EC0_KoopaStartBonus].z;
    D_800F6EC4_KoopaStartBonus->height = 1000.0f;
    MBFlagCreate(*D_800F6EC4_KoopaStartBonus->omObj1->model);
    D_800F6EC8_KoopaStartBonus = MBModelCreate(MBPlayerModelNoGet(D_800F6EC1_KoopaStartBonus), D_800F6E64_KoopaStartBonus[GwPlayer[D_800F6EC1_KoopaStartBonus].character]);
    D_800F6EC8_KoopaStartBonus->coords.x = D_800F6DB0_KoopaStartBonus[D_800F6EC0_KoopaStartBonus].x;
    D_800F6EC8_KoopaStartBonus->coords.y = D_800F6DB0_KoopaStartBonus[D_800F6EC0_KoopaStartBonus].y;
    D_800F6EC8_KoopaStartBonus->coords.z = D_800F6DB0_KoopaStartBonus[D_800F6EC0_KoopaStartBonus].z;
    HuCharFaceMotionLoad(*D_800F6EC8_KoopaStartBonus->omObj1->model, GwPlayer[D_800F6EC1_KoopaStartBonus].character, 0x80);
    MBVecDirGet(&D_800F6EC4_KoopaStartBonus->coords, &D_800F6EC8_KoopaStartBonus->coords, &D_800F6EC4_KoopaStartBonus->rot);
    MBVecDirGet(&D_800F6EC8_KoopaStartBonus->coords, &D_800F6EC4_KoopaStartBonus->coords, &D_800F6EC8_KoopaStartBonus->rot);
}

void func_800F6B58_KoopaStartBonus(void) {
    MBModelKill((Object*) D_800F6EC4_KoopaStartBonus);
    MBModelKill((Object*) D_800F6EC8_KoopaStartBonus);
    MBCameraProcKill();
}

void func_800F6B8C_KoopaStartBonus(void) {
    s32 var_a0;

    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    switch (D_800F6EC0_KoopaStartBonus) {
    case 1:
        if (GwPlayer[D_800F6EC1_KoopaStartBonus].cur_chain == 2) {
            var_a0 = 12;
        } else {
            var_a0 = 9;
        }
        break;
    case 3:
        switch (GwPlayer[D_800F6EC1_KoopaStartBonus].cur_chain) {
        case 2:
            var_a0 = 29;
            break;
        case 3:
            var_a0 = 33;
            break;
        case 8:
            var_a0 = 31;
            break;
        case 1:
            var_a0 = 32;
            break;
        case 0:
        default:
            var_a0 = 30;
            break;
        }
        break;
    default:
        var_a0 = D_800F6D30_KoopaStartBonus[D_800F6EC0_KoopaStartBonus];
    }
    LoadBackgroundIndex(var_a0);
}

void func_800F6D04_KoopaStartBonus(void) {
    MBBackKill();
    MBBackClose();
}

s32 D_800F6D30_KoopaStartBonus[] = {0x00000002, 0x00000009, 0x00000014, 0x0000001D, 0x00000029, 0x00000031, 0x0000003A, 0x00000047};

Vec3f D_800F6D50_KoopaStartBonus[] = {
    {-80.0f, 0.0f, 1310.0f},
    {-80.0f, 0.0f, 1310.0f},
    {-80.0f, 0.0f, 1310.0f},
    {-80.0f, 0.0f, 1310.0f},
    {-80.0f, 0.0f, 1310.0f},
    {-80.0f, 0.0f, 1310.0f},
    {-80.0f, 0.0f, 1310.0f},
    {-80.0f, 0.0f, 1310.0f}
};

Vec3f D_800F6DB0_KoopaStartBonus[] = {
    {80.0f, 0.0f, 1520.0f},
    {80.0f, 0.0f, 1520.0f},
    {80.0f, 0.0f, 1520.0f},
    {80.0f, 0.0f, 1520.0f},
    {80.0f, 0.0f, 1520.0f},
    {80.0f, 0.0f, 1520.0f},
    {80.0f, 0.0f, 1520.0f},
    {80.0f, 0.0f, 1520.0f},
};

Vec3f D_800F6E10_KoopaStartBonus = {-500.0f, 0.0f, 1310.0f};

s32 D_800F6E1C_KoopaStartBonus[] = { 0x00000002, 0x00010039, 0x00010001 };
s32 D_800F6E28_KoopaStartBonus[] = { 0x00000002, 0x00020039, 0x00020001 };
s32 D_800F6E34_KoopaStartBonus[] = { 0x00000002, 0x00060039, 0x00060001 };
s32 D_800F6E40_KoopaStartBonus[] = { 0x00000002, 0x00030039, 0x00030001 };
s32 D_800F6E4C_KoopaStartBonus[] = { 0x00000002, 0x00040039, 0x00040001 };
s32 D_800F6E58_KoopaStartBonus[] = { 0x00000002, 0x00050039, 0x00050001 };

s32* D_800F6E64_KoopaStartBonus[] = { D_800F6E1C_KoopaStartBonus, D_800F6E28_KoopaStartBonus, D_800F6E34_KoopaStartBonus, D_800F6E40_KoopaStartBonus, D_800F6E4C_KoopaStartBonus, D_800F6E58_KoopaStartBonus };

s32 D_800F6E7C_KoopaStartBonus[] = { 0x00000003, 0x000A0072, 0x000A0073, 0x000A0074, 0x00000000 };