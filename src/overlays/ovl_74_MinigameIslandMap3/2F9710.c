#include "common.h"
#include "spaces.h"
#include "engine/process.h"

typedef struct testStruct2 {
s16 unk_00;
u16 unk_02;
} testStruct2;

typedef struct unkUserData {
char unk_00[0x0C];
Vec3f vec1;
Vec3f vec2;
} unkUserData;

void island_MgSet(s32);
extern testStruct2 D_800F6F00_MinigameIslandMap3[];
void island_Init(s32, s32);
void island_Start(void);
void func_800F6610_MinigameIslandMap3(void);
void func_800F68E8_MinigameIslandMap3(void);
void func_800F6988_MinigameIslandMap3(void);
void func_800F6C88_MinigameIslandMap3(void);
extern EventTableEntry D_800F6FD0_MinigameIslandMap3;
void func_800F666C_MinigameIslandMap3(void);
void func_800F683C_MinigameIslandMap3(void);
void func_800F67CC_MinigameIslandMap3(void);
extern Object* D_800F7020_MinigameIslandMap3;
extern Object* D_800F7024_MinigameIslandMap3;
void func_800F6908_MinigameIslandMap3(void);

void func_800F6610_MinigameIslandMap3(void) {
    testStruct2* temp = D_800F6F00_MinigameIslandMap3;
    for (; temp->unk_00 >= 0; temp++) {
        if (island_FlagCheck(temp->unk_02) != 0) {
            BoardSpaceTypeSet(temp->unk_00, 1);
        }
    }
}

void func_800F666C_MinigameIslandMap3(void) {
    Object* temp_v1;
    GW_PLAYER* player;

    omInitObjMan(0x50, 0x28);
    omSysObjInit();
    InitCameras(2);
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 300.0f);
    island_Init(0x51, 0x50);
    MBPlayerModelDefaultCreate(0);
    player = GetPlayerStruct(0);
    MBModelTempAllocFree(player->player_obj);
    player->player_obj->flags |= 2;
    func_800F68E8_MinigameIslandMap3();
    func_800F6988_MinigameIslandMap3();
    func_800F6C88_MinigameIslandMap3();
    EventTableHydrate(&D_800F6FD0_MinigameIslandMap3);
    func_800F6610_MinigameIslandMap3();
    island_Start();
    PlayMusic(0x46);
}

void func_800F6758_MinigameIslandMap3(void) {
    func_800F666C_MinigameIslandMap3();
}

void func_800F6774_MinigameIslandMap3(void) {
    SetPlayerOntoChain(0, 0, 0);
    func_800F666C_MinigameIslandMap3();
}

void func_800F67A0_MinigameIslandMap3(void) {
    SetPlayerOntoChain(0, 0, 7);
    func_800F666C_MinigameIslandMap3();
}

void func_800F67CC_MinigameIslandMap3(void) {
    unkUserData* temp_s1 = HuPrcCurrentGet()->user_data;
    GW_PLAYER* temp_s2 = GetPlayerStruct(-1);
    Vec3f* vec = &temp_s1->vec2;

    while (1) {
        HuPrcVSleep();
        HuVecSubtract(vec, &temp_s2->player_obj->coords, &temp_s1->vec1);
        MBVecNormalize(vec);        
    }
}

void func_800F683C_MinigameIslandMap3(void) {
    Object* obj;

    if (D_800F7020_MinigameIslandMap3 == NULL) {
        obj = MBModelCreate(0x6AU, NULL);
        MBModelTempAllocFree(obj);
        D_800F7020_MinigameIslandMap3 = obj;
        obj->flags |= 2;
        HuVecCopyXYZ(&obj->xScale, 0.6f, 0.6f, 0.6f);
        obj->height = 100.0f;
        HuVecCopy3F(&obj->coords, &BoardSpaceGet(0)->coords);
        omAddPrcObj(func_800F67CC_MinigameIslandMap3, 0x4800, 0, 0)->user_data = obj;
    }
}

void func_800F68E8_MinigameIslandMap3(void) {
    D_800F7020_MinigameIslandMap3 = 0;
    func_800F683C_MinigameIslandMap3();
}

void func_800F6908_MinigameIslandMap3(void) {
    Object* temp_v0;

    if (D_800F7024_MinigameIslandMap3 == NULL) {
        temp_v0 = MBModelCreate(0xEU, NULL);
        MBModelTempAllocFree(temp_v0);
        D_800F7024_MinigameIslandMap3 = temp_v0;
        temp_v0->flags |= 2;
        HuVecCopyXYZ(&temp_v0->xScale, 1.4f, 1.4f, 1.4f);
        HuVecCopy3F(&temp_v0->coords, &BoardSpaceGet(1)->coords);
    }
}

void func_800F6988_MinigameIslandMap3(void) {
    D_800F7024_MinigameIslandMap3 = 0;
    func_800F6908_MinigameIslandMap3();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_74_MinigameIslandMap3/2F9710", func_800F69A8_MinigameIslandMap3);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_74_MinigameIslandMap3/2F9710", func_800F6B7C_MinigameIslandMap3);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_74_MinigameIslandMap3/2F9710", func_800F6C88_MinigameIslandMap3);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_74_MinigameIslandMap3/2F9710", func_800F6CE8_MinigameIslandMap3);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_74_MinigameIslandMap3/2F9710", func_800F6D0C_MinigameIslandMap3);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_74_MinigameIslandMap3/2F9710", func_800F6D84_MinigameIslandMap3);

void func_800F6DA0_MinigameIslandMap3(void) {
    island_MgSet(0x1B);
    PlaySound(0x94);
}

void func_800F6DC4_MinigameIslandMap3(void) {
    island_MgSet(0x1C);
}

void func_800F6DE0_MinigameIslandMap3(void) {
    island_MgSet(0x1D);
    PlaySound(0xBF);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_74_MinigameIslandMap3/2F9710", func_800F6E04_MinigameIslandMap3);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_74_MinigameIslandMap3/2F9710", func_800F6E20_MinigameIslandMap3);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_74_MinigameIslandMap3/2F9710", func_800F6E3C_MinigameIslandMap3);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_74_MinigameIslandMap3/2F9710", func_800F6E60_MinigameIslandMap3);
