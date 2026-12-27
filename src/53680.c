#include "common.h"
#include "engine/process.h"

extern u8 mbPlayerComLevelTbl[]; // { 0, 1, 2 }
extern u8 mbPlayerComLevelTbl2[]; // { 1, 2, 3 }
extern void *mbPlayerMotTbl[];
extern u8 mbPlayerModelTbl[]; // { 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C }
extern u8 mbPlayerModelLowTbl[]; // { 0x5E, 0x5F, 0x60, 0x61, 0x62, 0x63 }
extern s16 mbPlayerModelLowF;

u8 MBPlayerModelLowNoGet(s16 index);

s16 GetCurrentPlayerIndex(void) {
    return GwSystem.curPlayerIndex;
}

GW_PLAYER* GetPlayerStruct(s32 index) {
    if (index < 0) {
        index = GetCurrentPlayerIndex();
    }
    return &GwPlayer[index];
}

// Returns true if the given index matches the current player index.
s16 PlayerIsCurrent(s16 index) {
    return index == GwSystem.curPlayerIndex;
}

// Returns true if the given player is the same as the current player.
u32 PlayerStructIsCurrent(GW_PLAYER* player) {
  s16 cur_index = GetCurrentPlayerIndex();
  return player->player_index == cur_index;
}

u32 PlayerIsCPU(s16 index) {
    return GetPlayerStruct(index)->flags & 1;
}

/*
 * Adjust's a player's coin total by a given count.
*/
void AdjustPlayerCoins(s32 index, s32 count) {
    GW_PLAYER* player = GetPlayerStruct(index);
    player->coins += count;
    if (player->coins >= 1000) {
        player->coins = 999;
    }
    if (player->coins < 0) {
        player->coins = 0;
    }

    if (player->coins_max <= player->coins) {
        player->coins_max = player->coins;
    }
}

/*
 * Returns true if a player has at least the given coin count.
*/
s32 PlayerHasCoins(s32 index, s32 count) {
    GW_PLAYER* player = GetPlayerStruct(index);
    return player->coins >= count;
}

/*
 * Updates the given player's current animation.
*/
void SetPlayerAnimation(s32 index, s16 animation, s32 unk) {
    GW_PLAYER* player = GetPlayerStruct(index);
    if (player == GetPlayerStruct(-1)) {
        MBMotionSet(player->player_obj, animation, unk);
    }
}

void MBDPlayerMotionShiftCur(s32 index, s16 a, s16 b, s16 c, u16 d) {
    GW_PLAYER* player = GetPlayerStruct(index);
    if (player == GetPlayerStruct(-1)) {
        MBMotionShiftSet(player->player_obj, a, b, c, d);
    }
}

void MBPlayerComLevelSet(s32 index, u8 b) {
    GW_PLAYER* player = GetPlayerStruct(index);
    player->cpu_difficulty_copy = b;
    if (!_CheckFlag(44)) {
        player->cpu_difficulty = mbPlayerComLevelTbl[b];
    }
    else {
        player->cpu_difficulty = mbPlayerComLevelTbl2[b];
    }
}

void sMBPlayerScaleProc(void) {
    Process* process = HuPrcCurrentGet();
    GW_PLAYER* player = (GW_PLAYER*)process->user_data;
    u16 flags;
    f32 val;

    while (1) {
        HuPrcVSleep();
        while (((flags = player->flags) & 4) != 0) {
            HuPrcVSleep();
        }

        val = 1.0f;

        if ((flags & 2) == 0 && !PlayerStructIsCurrent(player)) {
            val = 0.7f;
        }

        HuVecCopyXYZ(&player->player_obj->xScale, val, val, val);
        
    }
}

void MBPlayerModelCreate(s16 index, void *param_2) {
    u8 character;
    Process* process;

    GW_PLAYER* player = GetPlayerStruct(index);
    player->player_index = index;

    // This was hard to match, seems awkward still.
    if (mbPlayerModelLowF != 0) {
        if (PlayerIsCurrent(index) != 0) {
            character = player->character;
        }
        else {
            character = MBPlayerModelLowNoGet(index);
        }
    }
    else {
        character = player->character;
    }

    player->player_obj = MBModelCreate(character, param_2);

    process = omAddPrcObj(sMBPlayerScaleProc, 0x5000, 0, 0);
    player->process = process;
    process->user_data = player;
}

void MBPlayerModelDefaultCreate(s16 index) {
    GW_PLAYER* player = GetPlayerStruct(index);
    MBPlayerModelCreate(index, mbPlayerMotTbl[player->character]);
}

void MBPlayerModelChange(s16 index, u8 param_2) {
    GW_PLAYER* player = GetPlayerStruct(index);
    MBModelIDSet(player->player_obj, param_2);
}

u8 MBPlayerModelNoGet(s16 index) {
    GW_PLAYER* player = GetPlayerStruct(index);
    return mbPlayerModelTbl[player->character];
}

void MBPlayerModelNormalSet(s16 index) {
    u8 var1 = MBPlayerModelNoGet(index);
    MBPlayerModelChange(index, var1);
}

u8 MBPlayerModelLowNoGet(s16 index) {
    GW_PLAYER* player = GetPlayerStruct(index);
    return mbPlayerModelLowTbl[player->character];
}

void MBPlayerModelLowSet(s16 index) {
    u8 var1 = MBPlayerModelLowNoGet(index);
    MBPlayerModelChange(index, var1);
}

void MBPlayerModelKill(s16 index) {
    GW_PLAYER* player = GetPlayerStruct(index);
    if (player->player_obj != NULL) {
        EndProcess(player->process);
        MBModelKill(player->player_obj);
        player->player_obj = NULL;
    }
}

void MBPlayerModelInit(void) {
    s32 i;
    GW_PLAYER* player;

    for (i = 0; i < MAX_PLAYERS; i++) {
        player = GetPlayerStruct(i);
        player->player_obj = NULL;
    }
    mbPlayerModelLowF = 0;
}

void MBPlayerModelLowOn(void) {
    mbPlayerModelLowF = 1;
}

void MBPlayerClose(void) {
}