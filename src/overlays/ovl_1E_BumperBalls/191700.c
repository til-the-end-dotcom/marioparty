#include "BumperBalls.h"

void func_800F65E0_BumperBalls(void) {
    void* temp_s0;
    void* temp_s0_2;
    s32 i;

    omInitObjMan(32, 0);
    omSysObjInit();
    D_800FCD1E_BumperBalls = 4;
    
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].flags & 1) {
            D_800FCD1E_BumperBalls--;
        }
    }
    
    Hu3DAnimInit(2);
    HmfSprInit(24);
    Hu3DGridHitListInit(&MgHitList, 64);
    Hu3DBGColorSet(0, 32, 128);
    Hu3DBackClearSet(1);
    func_800FB1E0_BumperBalls(20.0f, 3000.0f, 328.0f, 0, 0, 0, 0, -140.0f);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, &omOutView), 160);
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 44, 44, 64);
    HmfLightColorSet(1, 96, 96, 16);
    HmfLightDirSet(1, 100.0f, 80.0f, 100.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightDirSet(2, 100.0f, 80.0f, 100.0f);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightDirSet(3, 100.0f, 80.0f, 100.0f);
    omMakeGroup(0, 4);
    D_800FCD2C_BumperBalls = omGetGroupMemberList(0);
    omMakeGroup(1, 4);
    D_800FCD30_BumperBalls = omGetGroupMemberList(1);
    omSetStatBit(omAddObj(100, 0, 0, -1, &func_800FB298_BumperBalls), 160);
    omAddObj(20, 9, 7, 0, &func_800F6E2C_BumperBalls);
    omAddObj(20, 9, 7, 0, &func_800F6E68_BumperBalls);
    omAddObj(20, 9, 7, 0, &func_800F6E84_BumperBalls);
    omAddObj(20, 9, 7, 0, &func_800F6EA0_BumperBalls);
    omAddObj(10, 7, 0, 1, &func_800F8538_BumperBalls);
    omAddObj(10, 7, 0, 1, &func_800F8554_BumperBalls);
    omAddObj(10, 7, 0, 1, &func_800F8570_BumperBalls);
    omAddObj(10, 7, 0, 1, &func_800F858C_BumperBalls);
    omAddObj(0, 0, 0, -1, &func_800F6A60_BumperBalls);
    D_800FCD20_BumperBalls = omAddObj(6, 3, 0, -1, &func_800F6D98_BumperBalls);
    omAddObj(0x2710, 0, 0, -1, &func_800F9588_BumperBalls);
    D_800FCD18_BumperBalls = InitSprite(117);
    temp_s0 = DataRead(37);
    D_800FCD1A_BumperBalls = HuAnimDataRead(temp_s0);
    HuMemDirectFree(temp_s0);
    temp_s0_2 = DataRead(36);
    D_800FCD1C_BumperBalls = HuAnimDataRead(temp_s0_2);
    HuMemDirectFree(temp_s0_2);
    GMesPreload(D_800FCC28_BumperBalls, 1);
    D_800FCD12_BumperBalls = _CheckFlag(MINIGAME_ISLAND_ENDING);
    D_800FCFF0_BumperBalls = 0;
    SetFadeInTypeAndTime(0, 16);
}

void func_800F6A60_BumperBalls(omObjData* arg0) {
    D_800FCFF4_BumperBalls = 0;
    D_800FCD28_BumperBalls = 0;
    D_800FCD24_BumperBalls = 0;
    D_800FCD16_BumperBalls = 60;
    D_800FCD14_BumperBalls = 30;
    D_800FCD0E_BumperBalls = 0;
    D_800FCD10_BumperBalls = 4;
    arg0->func_ptr = &func_800F6AB4_BumperBalls;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800F6AB4_BumperBalls);

void func_800F6D98_BumperBalls(omObjData* arg0) {
    arg0->model[0] = LoadFormFile(0x310000, 0x20289);
    arg0->model[1] = LoadFormFile(0x380002, 0x48D);
    arg0->model[2] = LoadFormFile(0x380003, 0x48D);
    func_800FB2EC_BumperBalls();
    arg0->func_ptr = &func_800F6E10_BumperBalls;
}

void func_800F6E10_BumperBalls(omObjData* arg0) { //unused arg?
    func_800FC618_BumperBalls();
}

void func_800F6E2C_BumperBalls(s32 arg0) {
    LoadFormFile(0x310002, 0x69D);
    func_800F6EBC_BumperBalls(arg0, 0);
}

void func_800F6E68_BumperBalls (s32 arg0) {
    func_800F6EBC_BumperBalls(arg0, 1);
}

void func_800F6E84_BumperBalls (s32 arg0) {
    func_800F6EBC_BumperBalls(arg0, 2);
}

void func_800F6EA0_BumperBalls (s32 arg0) {
    func_800F6EBC_BumperBalls(arg0, 3);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", D_800FCBE0_BumperBalls);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", D_800FCBEC_BumperBalls);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", D_800FCBF8_BumperBalls);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", D_800FCC04_BumperBalls);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", D_800FCC10_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800F6EBC_BumperBalls);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", D_800FCC28_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800F74E8_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800F7EC4_BumperBalls);

void func_800F821C_BumperBalls(omObjData* arg0) {
    UnkBumberBallsStruct* temp_s1 = arg0->data;
    s32 temp_v1 = arg0->signals;

    if (temp_v1 != 0) {
        arg0->signals = 0;
        if (temp_v1 == 1) {
            temp_s1->unk_00 = 5;
            Hu3DMotionShiftSet(arg0->model[0], Hu3DModelMotionGet(arg0->motion[5]), 0, 15, 0);
        }
    }
    if (temp_s1->unk_00 != 5) {
        omSetTra(arg0, arg0->trans.x, (2.0f * sindf(temp_s1->unk_50)) + arg0->trans.y, arg0->trans.z);
        temp_s1->unk_50 = temp_s1->unk_50 + 8.0f;
        
        if (temp_s1->unk_50 >= 360.0f) {
            temp_s1->unk_50 = temp_s1->unk_50 - 360.0f;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800F8304_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800F8384_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800F84AC_BumperBalls);

void func_800F8538_BumperBalls(s32 arg0) {
    func_800F85A8_BumperBalls(arg0, 0);
}

void func_800F8554_BumperBalls(s32 arg0) {
    func_800F85A8_BumperBalls(arg0, 1);
}

void func_800F8570_BumperBalls(s32 arg0) {
    func_800F85A8_BumperBalls(arg0, 2);
}

void func_800F858C_BumperBalls(s32 arg0) {
    func_800F85A8_BumperBalls(arg0, 3);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800F85A8_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800F87F4_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800F8D68_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800F8E40_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800F9588_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800F95CC_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800F98CC_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800F9A7C_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800F9B70_BumperBalls);

void func_800F9CA8_BumperBalls(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_800F9CC8_BumperBalls(arg3, (arg1 - 2));
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800F9CC8_BumperBalls);

s32 func_800F9EE0_BumperBalls(void) {
    u16 phi_a0_2 = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (((unkGlobalStruct_00*) D_800FCD2C_BumperBalls[i]->data)->unk_00 != 3) {
            phi_a0_2++;
        }
    }

    return (phi_a0_2 < 4) ^ 1;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800F9F30_BumperBalls);

s32 func_800FA36C_BumperBalls(omObjData* arg0) {
    unkGlobalStruct_00* temp_v1 = arg0->data;

    if (temp_v1->unk_00 == 3 || temp_v1->unk_00 == 4 || temp_v1->unk_00 == 5) {
        return 1;
    } else {
        return 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800FA3A0_BumperBalls);

void func_800FA510_BumperBalls(omObjData* arg0) {
    switch (((UnkBumberBallsStruct*) arg0->data)->unk_42) {
    case 1:
        func_800FA5A4_BumperBalls();
        return;
    case 2:
        func_800FA950_BumperBalls();
        return;
    case 3:
        func_800FAB54_BumperBalls();
        return;
    case 4:
        func_800FAE60_BumperBalls();
        return;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800FA5A4_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800FA950_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800FAB54_BumperBalls);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_1E_BumperBalls/191700", func_800FAE60_BumperBalls);
