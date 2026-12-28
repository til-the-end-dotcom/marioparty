#include "common.h"
#include "14E940.h"

void func_800F65E0_CoinBlockBlitz(void) {
    u8 temp_s0;

    Hu3DAnimInit(0x32);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x20);
    omInitObjMan(0x32, 0);
    omSysObjInit();
    MgPlayStatInitSet();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    omCameraInit(1);
    temp_s0 = omCameraViewAdd();
    ScissorSet(temp_s0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(temp_s0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 20.0f, 2500.0f, 6000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    func_800F6D08_CoinBlockBlitz();
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, &func_800F9208_CoinBlockBlitz);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(4, 2, 0, -1, &func_800FA49C_CoinBlockBlitz);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(4, 2, 0, -1, &func_800FA500_CoinBlockBlitz);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(4, 2, 0, -1, &func_800FA554_CoinBlockBlitz);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(4, 2, 0, -1, &func_800FA5A8_CoinBlockBlitz);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(4, 2, 0, -1, &func_800FA5FC_CoinBlockBlitz);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(4, 2, 0, -1, &func_800FA65C_CoinBlockBlitz);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(4, 2, 0, -1, &func_800FA6B0_CoinBlockBlitz);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(4, 2, 0, -1, &func_800FA704_CoinBlockBlitz);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(4, 2, 0, -1, &func_800FA758_CoinBlockBlitz);

    func_800F6E1C_CoinBlockBlitz();
    MgPhysicsInit();
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 0xA, 0x32, -1, &func_800F9FB8_CoinBlockBlitz);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 0xA, 0x32, -1, &func_800FA068_CoinBlockBlitz);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 0xA, 0x32, -1, &func_800FA118_CoinBlockBlitz);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 0xA, 0x32, -1, &func_800FA1C8_CoinBlockBlitz);
    MgObjs[MgObjNum++] = omAddObj(3, 4, 0, -1, &func_800FA278_CoinBlockBlitz);
    MgObjs[MgObjNum++] = omAddObj(3, 4, 0, -1, &func_800FA2D0_CoinBlockBlitz);
    MgObjs[MgObjNum++] = omAddObj(3, 4, 0, -1, &func_800FA32C_CoinBlockBlitz);
    MgObjs[MgObjNum++] = omAddObj(3, 4, 0, -1, &func_800FA388_CoinBlockBlitz);
    MgObjs[MgObjNum++] = omAddObj(3, 4, 0, -1, &func_800FA3E4_CoinBlockBlitz);
    MgObjs[MgObjNum++] = omAddObj(3, 4, 0, -1, &func_800FA440_CoinBlockBlitz);

    omAddObj(1, 0, 0, -1, &func_800F6CB4_CoinBlockBlitz);
    SetFadeInTypeAndTime(0, 0x10);
}

void func_800F6CB4_CoinBlockBlitz(void) {
    if (omSysExitReq == 1 || omSysExitReq == 1) { //yep, this is required to match
        HuAudSeqFadeOut(0x28);
        MgSeStopAll();
        Hu3DBGColorSet(0, 0, 0);
        omOvlReturnEx(1);
    }
}

void func_800F6D08_CoinBlockBlitz(void) {
    unkCoinBlockBlitzStruct1* var_s0;
    unkCoinBlockBlitzStruct2* var_s1;
    s16 temp_a0;
    s32 i;

    var_s0 = &D_800FAA80_CoinBlockBlitz;
    var_s1 = &D_800FA8F0_CoinBlockBlitz;
    temp_a0 = rand8() % 3;
    
    for (i = 0; i < 4; i++, var_s0++, var_s1++) {
        var_s0->unk0 = 0;
        var_s0->unk2 = 0;
        var_s0->unk6 = 0;
        var_s0->unk8 = 0;
        var_s0->unkC = 0;
        var_s0->unkE = 0;
        var_s0->unk10 = 0;
        var_s0->unk12 = 0;
        var_s1->unk0 = 0;
        var_s1->unkA = temp_a0;
    }
    
    D_800FAA78_CoinBlockBlitz = 0;
    CZoom = 3510.0f;
    CRot.x = -40.5f;
    CRot.y = 25.25f;
    CRot.z = 0.0f;
    Center.x = -100.0f;
    Center.y = -100.0f;
    Center.z = -185.0f;
}

extern u16 D_800FA8E0_CoinBlockBlitz[8];

void func_800F6E1C_CoinBlockBlitz(void) {
    s32 i;
    s32 candidate;
    s32 j;
    s32 randomIndex;

    for (i = 0; i < 4; i++) {
        randomIndex = (rand8() & 0xFF) % (4 - i);

        for (candidate = 0; candidate < 4; candidate++) {
            // Check if candidate was already used
            j = i;
            while (j != 0 && D_800FA8E0_CoinBlockBlitz[j] != candidate) {
                j--;
            }

            // If found, skip to next candidate
            if (j != 0) {
                continue;
            }

            // Found an unused candidate - is it the one we randomly picked?
            if (randomIndex == 0) {
                break;
            }
            randomIndex--;
        }

        // Fallback if loop exhausted
        if (candidate >= 4) {
            candidate = i;
        }

        D_800FA8E0_CoinBlockBlitz[i + 1] = candidate;
    }
}

void func_800F6F1C_CoinBlockBlitz(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_CoinBlockBlitz/14E940", func_800F6F24_CoinBlockBlitz);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_CoinBlockBlitz/14E940", func_800F6FA8_CoinBlockBlitz);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_CoinBlockBlitz/14E940", func_800F700C_CoinBlockBlitz);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_CoinBlockBlitz/14E940", func_800F702C_CoinBlockBlitz);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_CoinBlockBlitz/14E940", func_800F713C_CoinBlockBlitz);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_CoinBlockBlitz/14E940", func_800F73F4_CoinBlockBlitz);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_CoinBlockBlitz/14E940", func_800F745C_CoinBlockBlitz);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_CoinBlockBlitz/14E940", func_800F7604_CoinBlockBlitz);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_CoinBlockBlitz/14E940", func_800F7B00_CoinBlockBlitz);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_CoinBlockBlitz/14E940", func_800F7C30_CoinBlockBlitz);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_CoinBlockBlitz/14E940", func_800F7D98_CoinBlockBlitz);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_CoinBlockBlitz/14E940", func_800F7E5C_CoinBlockBlitz);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_CoinBlockBlitz/14E940", func_800F7EE8_CoinBlockBlitz);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_CoinBlockBlitz/14E940", func_800F81F0_CoinBlockBlitz);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_CoinBlockBlitz/14E940", func_800F83A8_CoinBlockBlitz);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_CoinBlockBlitz/14E940", func_800F859C_CoinBlockBlitz);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_CoinBlockBlitz/14E940", func_800F8614_CoinBlockBlitz);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_14_CoinBlockBlitz/14E940", func_800F86F4_CoinBlockBlitz);
