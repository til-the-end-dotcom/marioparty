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

void island_Start(void);
void island_Init(s32, s32);
void island_MgSet(s32);
void func_800F67BC_MinigameIslandMap4(void);
void func_800F682C_MinigameIslandMap4(void);
extern s32 D_800F6C5C_MinigameIslandMap4;
extern Object* D_800F6D60_MinigameIslandMap4;
extern testStruct2 D_800F6C40_MinigameIslandMap4;
extern EventTableEntry D_800F6D04_MinigameIslandMap4;
void func_800F6934_MinigameIslandMap4(void);
void func_800F69F4_MinigameIslandMap4(void);
s32 island_ChoiceWinExec(s32);
s32 island_MgWinCreate(s32);
void island_ExitWorldSet(s32, s32, s32, s32);
void island_MoveNextSet(s32);

void func_800F6610_MinigameIslandMap4(void) {
    testStruct2* temp = &D_800F6C40_MinigameIslandMap4;

    for (; temp->unk_00 >= 0; temp++) {
        if (island_FlagCheck(temp->unk_02) != 0) {
            BoardSpaceTypeSet(temp->unk_00, 1);
        }
    }
}

void func_800F666C_MinigameIslandMap4(void) {
    Object* temp_v1;
    GW_PLAYER* player;

    omInitObjMan(0x50, 0x28);
    omSysObjInit();
    InitCameras(2);
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 300.0f);
    island_Init(0x52, 0x51);
    MBPlayerModelDefaultCreate(0);
    player = GetPlayerStruct(0);
    MBModelTempAllocFree(player->player_obj);
    player->player_obj->flags |= 2;
    func_800F69F4_MinigameIslandMap4();
    EventTableHydrate(&D_800F6D04_MinigameIslandMap4);
    func_800F6610_MinigameIslandMap4();
    island_Start();
    PlayMusic(0x46);
}

void func_800F6748_MinigameIslandMap4(void) {
    func_800F666C_MinigameIslandMap4();
}

void func_800F6764_MinigameIslandMap4(void) {
    SetPlayerOntoChain(0, 0, 0);
    func_800F666C_MinigameIslandMap4();
}

void func_800F6790_MinigameIslandMap4(void) {
    SetPlayerOntoChain(0, 0, 8);
    func_800F666C_MinigameIslandMap4();
}

void func_800F67BC_MinigameIslandMap4(void) {
    unkUserData* temp_s1 = HuPrcCurrentGet()->user_data;
    GW_PLAYER* temp_s2 = GetPlayerStruct(-1);
    Vec3f* vec = &temp_s1->vec2;

    while (1) {
        HuPrcVSleep();
        HuVecSubtract(vec, &temp_s2->player_obj->coords, &temp_s1->vec1);
        MBVecNormalize(vec);        
    }
}

void func_800F682C_MinigameIslandMap4(void) {
    Object* temp_s0;
    GW_PLAYER* temp_s1;

    temp_s0 = HuPrcCurrentGet()->user_data;
    temp_s1 = GetPlayerStruct(-1);
    HuPrcSleep(0x28);
    
    while (1) {
        HuPrcVSleep();
        if (GetAbsSpaceIndexFromChainSpaceIndex(temp_s1->cur_chain, temp_s1->cur_space) != 6) {
            continue;
        }
        
        MBMotionShiftSet(temp_s0, 0, 0, 6, 0);
        HuPrcSleep(0xC);
        PlaySound(0x9D);
        HuPrcSleep(0xC);
        PlaySound(0x9D);
        HuPrcSleep(0x12);
        PlaySound(0x9D);
        
        while (!(MBMotionCheck(temp_s0) & 1)) {
            HuPrcVSleep();
        }
        
        MBMotionShiftSet(temp_s0, -1, 0, 6, 2);
        HuPrcSleep(0xA);
        continue;    
    }
}

void func_800F6934_MinigameIslandMap4(void) {
    Object* temp_v0;

    if (D_800F6D60_MinigameIslandMap4 == NULL) {
        temp_v0 = MBModelCreate(0xC, &D_800F6C5C_MinigameIslandMap4);
        MBModelTempAllocFree(temp_v0);
        D_800F6D60_MinigameIslandMap4 = temp_v0;
        temp_v0->flags |= 2;
        HuVecCopyXYZ(&temp_v0->xScale, 1.2f, 1.2f, 1.2f);
        HuVecCopy3F(&temp_v0->coords, &BoardSpaceGet(0)->coords);
        omAddPrcObj(func_800F67BC_MinigameIslandMap4, 0x4800, 0, 0)->user_data = temp_v0;
        omAddPrcObj(func_800F682C_MinigameIslandMap4, 0x4800, 0, 0)->user_data = temp_v0;
    }
}

void func_800F69F4_MinigameIslandMap4(void) {
    D_800F6D60_MinigameIslandMap4 = 0;
    func_800F6934_MinigameIslandMap4();
}

void island_MgSet(s32);
void island_MoveBackSet(s32);

void func_800F6A14_MinigameIslandMap4(void) {
    island_MgSet(-1);
    island_MoveBackSet(0);
}

void func_800F6A38_MinigameIslandMap4(void) {
    s32 temp_s0 = island_MgWinCreate(0x4B5);
    s16 temp_s1 = island_ChoiceWinExec(0);

    HuWinKill(temp_s0);
    if (temp_s1 == 0) {
        island_ExitWorldSet(2, 6, 1, 0);
        MBPlayerVibrate(-1, 0);
    }
    EndProcess(NULL);
}

void func_800F6AB0_MinigameIslandMap4(void) {
    GwCommon.boardWork[0] = 6;
    island_MgSet(-2);
}

void func_800F6AD8_MinigameIslandMap4(void) {
    island_MgSet(0x20);
}

void func_800F6AF4_MinigameIslandMap4(void) {
    island_MgSet(0x21);
}

void func_800F6B10_MinigameIslandMap4(void) {
    island_MgSet(0x22);
}

void func_800F6B2C_MinigameIslandMap4(void) {
    island_MgSet(0x23);
}

void func_800F6B48_MinigameIslandMap4(void) {
    island_MgSet(0x24);
}

void func_800F6B64_MinigameIslandMap4(void) {
    island_MgSet(0x25);
}

void func_800F6B80_MinigameIslandMap4(void) {
    island_MgSet(-1);
    island_MoveNextSet(0);
}

void func_800F6BA4_MinigameIslandMap4(void) {
    s16 temp_s0 = island_MgWinCreate(0x4B6);
    s16 temp_s1 = island_ChoiceWinExec(0);

    HuWinKill(temp_s0);

    if (temp_s1 == 0) {
        island_ExitWorldSet(4, 5, 1, 1);
        MBPlayerVibrate(-1, 0);
    }

    EndProcess(NULL);
}
