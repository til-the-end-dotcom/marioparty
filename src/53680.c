// The players on the board: coins, motions, computer level and models.
// Mario Party 2: the MBPlayer functions.

#include "common.h"
#include "engine/process.h"

extern s16 mbPlayerModelLowF;

u8 mbPlayerComLevelTbl[] = { 0, 1, 2 };
u8 mbPlayerComLevelTbl2[] = { 1, 2, 3 };
s32 mbPlayerMotMario[] = { 6, 0x10001, 0x10003, 0x10005, 0x1003F, 0x1002F, 0x10039 };
s32 mbPlayerMotLuigi[] = { 6, 0x20001, 0x20003, 0x20005, 0x2003F, 0x2002F, 0x20039 };
s32 mbPlayerMotPeach[] = { 6, 0x60001, 0x60003, 0x60005, 0x6003F, 0x6002F, 0x60039 };
s32 mbPlayerMotYoshi[] = { 6, 0x30001, 0x30003, 0x30005, 0x3003F, 0x3002F, 0x30039 };
s32 mbPlayerMotWario[] = { 6, 0x40001, 0x40003, 0x40005, 0x4003F, 0x4002F, 0x40039 };
s32 mbPlayerMotDonkey[] = { 6, 0x50001, 0x50003, 0x50005, 0x5003F, 0x5002F, 0x50039 };
s32 *mbPlayerMotTbl[] = { mbPlayerMotMario, mbPlayerMotLuigi, mbPlayerMotPeach, mbPlayerMotYoshi, mbPlayerMotWario, mbPlayerMotDonkey };
u8 mbPlayerModelTbl[] = { 23, 24, 25, 26, 27, 28 };
u8 mbPlayerModelLowTbl[] = { 94, 95, 96, 97, 98, 99 };

// Get the number of the player whose turn it is.
// Mario Party 3: MBDGetCurrentPlayerIndex
s16 GetCurrentPlayerIndex(void) {
    return GwSystem.curPlayerIndex;
}

// Player data by index; a negative index means the current player.
// Mario Party 3: MBPlayerGet
// Mario Party 2: BoardPlayerGet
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

// Nonzero if the player is computer controlled.
// Mario Party 2: MBPlayerComCheck
u32 PlayerIsCPU(s16 index) {
    return GetPlayerStruct(index)->flags & 1;
}

/*
 * Adjust's a player's coin total by a given count.
*/
// Change coins, kept within 0..999, and record the most ever held.
// Mario Party 2: MBPlayerCoinAdd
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
// Mario Party 2: BoardSpaceGet
s32 PlayerHasCoins(s32 index, s32 count) {
    GW_PLAYER* player = GetPlayerStruct(index);
    return player->coins >= count;
}

/*
 * Updates the given player's current animation.
*/
// Set the motion only if this is the current player.
// Mario Party 3: MBDPlayerMotionSetCur
void SetPlayerAnimation(s32 index, s16 animation, s32 unk) {
    GW_PLAYER* player = GetPlayerStruct(index);
    if (player == GetPlayerStruct(-1)) {
        MBMotionSet(player->player_obj, animation, unk);
    }
}

// Blend to a motion only if this is the current player.
void MBDPlayerMotionShiftCur(s32 index, s16 a, s16 b, s16 c, u16 d) {
    GW_PLAYER* player = GetPlayerStruct(index);
    if (player == GetPlayerStruct(-1)) {
        MBMotionShiftSet(player->player_obj, a, b, c, d);
    }
}

// Set a computer player's difficulty. The pause menu's controller page calls it.
void MBPlayerComLevelSet(s32 index, u8 b) {
    GW_PLAYER* player = GetPlayerStruct(index);
    player->cpu_difficulty_copy = b;
    if (!_CheckFlag(FLAG_STADIUM)) {
        player->cpu_difficulty = mbPlayerComLevelTbl[b];
    }
    else {
        player->cpu_difficulty = mbPlayerComLevelTbl2[b];
    }
}

// Keeps the size of a player's model: everyone but the current player is smaller.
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

// Make a player's model with these motions, and the process that sets its size.
void MBPlayerModelCreate(s16 playerNo, void *motTbl) {
    u8 character;
    Process* process;

    GW_PLAYER* player = GetPlayerStruct(playerNo);
    player->player_index = playerNo;

    // This was hard to match, seems awkward still.
    if (mbPlayerModelLowF != 0) {
        if (PlayerIsCurrent(playerNo) != 0) {
            character = player->character;
        }
        else {
            character = MBPlayerModelLowNoGet(playerNo);
        }
    }
    else {
        character = player->character;
    }

    player->player_obj = MBModelCreate(character, motTbl);

    process = omAddPrcObj(sMBPlayerScaleProc, 0x5000, 0, 0);
    player->process = process;
    process->user_data = player;
}

// Make the model with the character's usual motion list.
void MBPlayerModelDefaultCreate(s16 index) {
    GW_PLAYER* player = GetPlayerStruct(index);
    MBPlayerModelCreate(index, mbPlayerMotTbl[player->character]);
}

// Change a player's model.
void MBPlayerModelChange(s16 index, u8 param_2) {
    GW_PLAYER* player = GetPlayerStruct(index);
    MBModelIDSet(player->player_obj, param_2);
}

// Number of a player's detailed model.
u8 MBPlayerModelNoGet(s16 index) {
    GW_PLAYER* player = GetPlayerStruct(index);
    return mbPlayerModelTbl[player->character];
}

// Give a player the detailed model.
void MBPlayerModelNormalSet(s16 playerNo) {
    u8 modelNo = MBPlayerModelNoGet(playerNo);
    MBPlayerModelChange(playerNo, modelNo);
}

// Number of a player's simple model.
u8 MBPlayerModelLowNoGet(s16 playerNo) {
    GW_PLAYER* player = GetPlayerStruct(playerNo);
    return mbPlayerModelLowTbl[player->character];
}

// Give a player the simple model.
void MBPlayerModelLowSet(s16 playerNo) {
    u8 modelNo = MBPlayerModelLowNoGet(playerNo);
    MBPlayerModelChange(playerNo, modelNo);
}

// Remove a player's board model and its helper process.
void MBPlayerModelKill(s16 index) {
    GW_PLAYER* player = GetPlayerStruct(index);
    if (player->player_obj != NULL) {
        EndProcess(player->process);
        MBModelKill(player->player_obj);
        player->player_obj = NULL;
    }
}

// Clears the model pointer of every player.
void MBPlayerModelInit(void) {
    s32 i;
    GW_PLAYER* player;

    for (i = 0; i < MAX_PLAYERS; i++) {
        player = GetPlayerStruct(i);
        player->player_obj = NULL;
    }
    mbPlayerModelLowF = 0;
}

// From now on, everyone but the current player gets the simple model.
void MBPlayerModelLowOn(void) {
    mbPlayerModelLowF = 1;
}

// Called when a board closes. Does nothing.
void MBPlayerClose(void) {
}