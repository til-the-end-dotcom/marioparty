#include "common.h"
#include "spaces.h"

typedef struct testStruct2 {
s16 unk_00;
u16 unk_02;
} testStruct2;

s32 island_ChoiceWinExec(s32);
s32 island_MgWinCreate(s32);
void island_ExitWorldSet(s32, s32, s32, s32);
void island_MgSet(s32);
void island_Init(s32, s32);
void island_Start(void);
void func_800F6610_MinigameIslandMap5(void);
void island_MgSet(s32);
void island_MoveBackSet(s32);
void island_MgSet(s32);
void island_MoveNextSet(s32);
void island_MgSet(s32);
void island_MgSet(s32);
extern EventTableEntry D_800F6A9C_MinigameIslandMap5;
extern testStruct2 D_800F69E0_MinigameIslandMap5[];

void func_800F6610_MinigameIslandMap5(void) {
    testStruct2* temp = D_800F69E0_MinigameIslandMap5;

    for (; temp->unk_00 >= 0; temp++) {
        if (island_FlagCheck(temp->unk_02) != 0) {
            BoardSpaceTypeSet(temp->unk_00, 1);
        }
    }
}

void func_800F666C_MinigameIslandMap5(void) {
    GW_PLAYER* player;

    omInitObjMan(0x50, 0x28);
    omSysObjInit();
    InitCameras(2);
    HmfLightMaxSet(1);
    HmfLightColorSet(0U, 0x78U, 0x78U, 0x78U);
    HmfLightColorSet(1U, 0x40U, 0x40U, 0x60U);
    HmfLightDirSet(1, -100.0f, 100.0f, 300.0f);
    island_Init(0x53, 0x52);
    MBPlayerModelDefaultCreate(0);
    player = GetPlayerStruct(0);
    MBModelTempAllocFree(player->player_obj);
    player->player_obj->flags |= 2;
    EventTableHydrate(&D_800F6A9C_MinigameIslandMap5);
    func_800F6610_MinigameIslandMap5();
    island_Start();
    PlayMusic(0x47);
}

void func_800F6744_MinigameIslandMap5(void) {
    func_800F666C_MinigameIslandMap5();
}

void func_800F6760_MinigameIslandMap5(void) {
    SetPlayerOntoChain(0, 0, 0);
    func_800F666C_MinigameIslandMap5();
}

void func_800F678C_MinigameIslandMap5(void) {
    SetPlayerOntoChain(0, 0, 8);
    func_800F666C_MinigameIslandMap5();
}

void func_800F67B8_MinigameIslandMap5(void) {
    island_MgSet(-1);
    island_MoveBackSet(0);
}

void func_800F67DC_MinigameIslandMap5(void) {
    s32 temp_s0 = island_MgWinCreate(0x4B7);
    s16 temp_s1 = island_ChoiceWinExec(0);

    HuWinKill(temp_s0);
    if (temp_s1 == 0) {
        island_ExitWorldSet(3, 6, 1, 1);
        MBPlayerVibrate(-1, 0);
    }
    EndProcess(NULL);
}

void func_800F6854_MinigameIslandMap5(void) {
    GwCommon.boardWork[0] = 7;
    island_MgSet(-2);
}

void func_800F687C_MinigameIslandMap5(void) {
    island_MgSet(0x26);
}

void func_800F6898_MinigameIslandMap5(void) {
    island_MgSet(0x27);
}

void func_800F68B4_MinigameIslandMap5(void) {
    island_MgSet(0x28);
}

void func_800F68D0_MinigameIslandMap5(void) {
    island_MgSet(0x29);
}

void func_800F68EC_MinigameIslandMap5(void) {
    island_MgSet(0x2A);
}

void func_800F6908_MinigameIslandMap5(void) {
    island_MgSet(0x2B);
}

void func_800F6924_MinigameIslandMap5(void) {
    island_MgSet(-1);
    island_MoveNextSet(0);
}

void func_800F6948_MinigameIslandMap5(void) {
    s32 temp_s0 = island_MgWinCreate(0x4B8);
    s16 temp_s1 = island_ChoiceWinExec(0x4A9);

    HuWinKill(temp_s0);
    if (temp_s1 == 0) {
        island_ExitWorldSet(0, 8, 1, 1);
        MBPlayerVibrate(-1, 0);
    }
    EndProcess(NULL);
}
