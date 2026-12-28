#include "common.h"

void func_800F6B2C_TreasureDivers(omObjData*);
void func_800F6F18_TreasureDivers(omObjData*);
void func_800F7010_TreasureDivers(omObjData*);
void func_800F719C_TreasureDivers(omObjData*);
void func_800F7470_TreasureDivers(omObjData*);
void func_800F74E8_TreasureDivers(omObjData*);
void func_800F7560_TreasureDivers(omObjData*);
void func_800F75AC_TreasureDivers(omObjData*);
void func_800FA440_TreasureDivers(void);
void func_800FA678_TreasureDivers(Matrix4f);
void func_800FAA34_TreasureDivers(void*);
void func_800FBB0C_TreasureDivers(void);

s16 GMesSprLoad(s16);
void guMtxL2F(Matrix4f, Mtx*);

extern omObjData* MgFloorObjs[];
extern omObjData* MgPlayerObjs[];
extern s16 D_800FE6F2_TreasureDivers;
extern s16 D_800FE6F4_TreasureDivers;
extern s16 D_800FE6F6_TreasureDivers;
extern s16 D_800FE6F8_TreasureDivers;
extern s16 D_800FE6FA_TreasureDivers;
extern s16 D_800FE6FC_TreasureDivers;
extern s16 D_800FE6FE_TreasureDivers;
extern s16 D_800FE700_TreasureDivers;
extern s16 D_800FE702_TreasureDivers;
extern s16 D_800FE760_TreasureDivers;
extern omObjData* D_800FE764_TreasureDivers;
extern s16 D_800FE768_TreasureDivers;
extern omObjData* D_800FED08_TreasureDivers[];
extern s16 D_800FED30_TreasureDivers;
extern s32 D_800FED40_TreasureDivers[256];
extern Matrix4f D_800FF140_TreasureDivers;
extern s16 D_800FF180_TreasureDivers;
extern omObjData* D_800FF248_TreasureDivers;
extern omObjData* D_800FF24C_TreasureDivers[];
extern f32 D_800FF258_TreasureDivers;
extern s16 D_800FF25C_TreasureDivers;
extern Matrix4f D_800FFAE0_TreasureDivers;

// rodata (func_800F65E0_TreasureDivers)
extern const f64 D_800FE470_TreasureDivers; // 2.0

void func_800F65E0_TreasureDivers(void) {
    omObjData* temp_v0;
    omObjData* temp_v0_4;
    HuCamera* temp_s0_2;
    void* temp_v0_3;
    u8 temp_s0;
    s16 i;

    Hu3DAnimInit(50);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();

    temp_v0 = omAddObj(32730, 0, 0, -1, omOutView);
    omSetStatBit(temp_v0, 160);

    omCameraInit(1);

    temp_s0 = omCameraViewAdd();
    ScissorSet(temp_s0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(temp_s0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 8000.0f);

    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    D_800FE6F2_TreasureDivers = 0;
    D_800FE6F4_TreasureDivers = 45;
    D_800FE6F8_TreasureDivers = 0;
    D_800FE6F6_TreasureDivers = 1;
    D_800FE6FA_TreasureDivers = 2700;
    D_800FE6FC_TreasureDivers = _CheckFlag(0x2B);

    for (i = 0; i < ARRAY_COUNT(D_800FED40_TreasureDivers); i++) {
        D_800FED40_TreasureDivers[i] = 0;
    }

    D_800FE702_TreasureDivers = 0;
    D_800FE700_TreasureDivers = 0;
    D_800FE6FE_TreasureDivers = 0;
    D_800FE760_TreasureDivers = -1;
    D_800FF180_TreasureDivers = 0;
    D_800FF25C_TreasureDivers = 0;
    D_800FED30_TreasureDivers = 0;

    temp_v0_3 = DataRead(0x160014);
    func_800FAA34_TreasureDivers(temp_v0_3);
    DataClose(temp_v0_3);
    func_800FA440_TreasureDivers();
    omOutView(temp_v0);

    temp_s0_2 = gCameraList;
    D_800FF258_TreasureDivers = sindf(temp_s0_2->fov / 2.0) / cosdf(temp_s0_2->fov / 2.0);

    guMtxL2F(D_800FF140_TreasureDivers, &temp_s0_2->mtxs[0].lookAtMtx);
    guMtxL2F(D_800FFAE0_TreasureDivers, &temp_s0_2->mtxs[0].lookAtMtx);
    func_800FA678_TreasureDivers(D_800FFAE0_TreasureDivers);
    func_800FBB0C_TreasureDivers();

    D_800FE768_TreasureDivers = GMesSprLoad(124);
    D_800FF248_TreasureDivers = omAddObj(10, 0, 0, -1, &func_800F6B2C_TreasureDivers);

    MgFloorObjs[MgFloorObjNum++] = temp_v0_4 = omAddObj(2, 9, 0, -1, &func_800F7010_TreasureDivers);
    omSetStatBit(temp_v0_4, 160);

    MgFloorObjs[MgFloorObjNum++] = omAddObj(2, 6, 0, -1, &func_800F7560_TreasureDivers);

    for (i = 0; i < 4; i++) {
        MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 1, 50, -1, &func_800F719C_TreasureDivers);
    }

    for (i = 0; i < 10; i++) {
        D_800FED08_TreasureDivers[D_800FF25C_TreasureDivers++] = omAddObj(4, 1, 0, -1, &func_800F75AC_TreasureDivers);
    }

    D_800FF24C_TreasureDivers[D_800FED30_TreasureDivers++] = temp_v0_4 = omAddObj(5, 3, 0, -1, &func_800F7470_TreasureDivers);
    omSetStatBit(temp_v0_4, 160);

    D_800FF24C_TreasureDivers[D_800FED30_TreasureDivers++] = temp_v0_4 = omAddObj(5, 2, 0, -1, &func_800F74E8_TreasureDivers);
    omSetStatBit(temp_v0_4, 160);

    D_800FE764_TreasureDivers = omAddObj(0, 0, 0, -1, &func_800F6F18_TreasureDivers);

    HmfLightColorSet(0, 128, 128, 128);
    HmfLightColorSet(1, 255, 255, 255);
    HmfLightDirSet(1, 0.0f, 128.0f, 128.0f);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F6B2C_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F6B60_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F6EBC_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F6F18_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F6F90_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F7010_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F719C_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F7470_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F74E8_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F7560_TreasureDivers);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", D_800FE494_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F75AC_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F78BC_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F78D8_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F8B98_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F92A0_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F9580_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F9668_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F9728_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F98B8_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F9BAC_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F9CB0_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F9E08_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800F9E9C_TreasureDivers);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_04_TreasureDivers/EE9A0", func_800FA084_TreasureDivers);
