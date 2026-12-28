// The fifth map of Minigame Island: the 3rd floor of the castle, with six minigames and a space of Koopa Troopa.

#include "common.h"
#include "spaces.h"

typedef struct FlagMasu {
s16 masuNo;
u16 flagNo;
} FlagMasu;
void minigameIslandMap5_DownStairsPassEvent(void);
void minigameIslandMap5_DownStairsEvent(void);
void minigameIslandMap5_NokoMasuEvent(void);
void minigameIslandMap5_Mg38Event(void);
void minigameIslandMap5_Mg39Event(void);
void minigameIslandMap5_Mg40Event(void);
void minigameIslandMap5_Mg41Event(void);
void minigameIslandMap5_Mg42Event(void);
void minigameIslandMap5_Mg43Event(void);
void minigameIslandMap5_ExitPassEvent(void);
void minigameIslandMap5_ExitEvent(void);

// Minigame spaces and the island flag that says whether the minigame is cleared.
FlagMasu minigameIslandMap5_FlagMasuTbl[] = {
    { 1, 45 },
    { 2, 46 },
    { 3, 47 },
    { 4, 48 },
    { 5, 49 },
    { 6, 50 },
    { -1, 65535 }
};

EventListEntry minigameIslandMap5_Masu07EventTbl[] = {
    { 1, 1, minigameIslandMap5_DownStairsPassEvent },
    { 3, 2, minigameIslandMap5_DownStairsEvent },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap5_Masu00EventTbl[] = { { 1, 1, minigameIslandMap5_NokoMasuEvent }, { 0, 0, NULL } };
EventListEntry minigameIslandMap5_Masu01EventTbl[] = { { 1, 1, minigameIslandMap5_Mg38Event }, { 0, 0, NULL } };
EventListEntry minigameIslandMap5_Masu02EventTbl[] = { { 1, 1, minigameIslandMap5_Mg39Event }, { 0, 0, NULL } };
EventListEntry minigameIslandMap5_Masu03EventTbl[] = { { 1, 1, minigameIslandMap5_Mg40Event }, { 0, 0, NULL } };
EventListEntry minigameIslandMap5_Masu04EventTbl[] = { { 1, 1, minigameIslandMap5_Mg41Event }, { 0, 0, NULL } };
EventListEntry minigameIslandMap5_Masu05EventTbl[] = { { 1, 1, minigameIslandMap5_Mg42Event }, { 0, 0, NULL } };
EventListEntry minigameIslandMap5_Masu06EventTbl[] = { { 1, 1, minigameIslandMap5_Mg43Event }, { 0, 0, NULL } };

EventListEntry minigameIslandMap5_Masu08EventTbl[] = {
    { 1, 1, minigameIslandMap5_ExitPassEvent },
    { 3, 2, minigameIslandMap5_ExitEvent },
    { 0, 0, NULL }
};

EventTableEntry minigameIslandMap5_EventTbl[] = {
    { 7, minigameIslandMap5_Masu07EventTbl },
    { 0, minigameIslandMap5_Masu00EventTbl },
    { 1, minigameIslandMap5_Masu01EventTbl },
    { 2, minigameIslandMap5_Masu02EventTbl },
    { 3, minigameIslandMap5_Masu03EventTbl },
    { 4, minigameIslandMap5_Masu04EventTbl },
    { 5, minigameIslandMap5_Masu05EventTbl },
    { 6, minigameIslandMap5_Masu06EventTbl },
    { 8, minigameIslandMap5_Masu08EventTbl },
    { -1, NULL }
};

s16 island_ChoiceWinExec(s32 mess);
s32 island_MgWinCreate(void *arg0);
void island_ExitWorldSet(s32, s32, s32, s32);
void island_MgSet(s16 index);
void island_Init(s32 arg0, s16 arg1);
void island_Start(void);
void minigameIslandMap5_ClearMasuSet(void);
void island_MoveBackSet(s32);
void island_MoveNextSet(s32);

// Turns the spaces of cleared minigames into blue spaces.
void minigameIslandMap5_ClearMasuSet(void) {
    FlagMasu* flagMasu = minigameIslandMap5_FlagMasuTbl;

    for (; flagMasu->masuNo >= 0; flagMasu++) {
        if (island_FlagCheck(flagMasu->flagNo) != 0) {
            BoardSpaceTypeSet(flagMasu->masuNo, 1);
        }
    }
}

// Sets up the map with its events and its music.
void minigameIslandMap5_MapInit(void) {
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
    EventTableHydrate(minigameIslandMap5_EventTbl);
    minigameIslandMap5_ClearMasuSet();
    island_Start();
    PlayMusic(0x47);
}

// Back from a minigame or the menu, the player stays where they are.
void minigameIslandMap5_Enter(void) {
    minigameIslandMap5_MapInit();
}

// The player comes up the stairs.
void minigameIslandMap5_EnterFront(void) {
    SetPlayerOntoChain(0, 0, 0);
    minigameIslandMap5_MapInit();
}

// The player comes in through the exit.
void minigameIslandMap5_EnterBack(void) {
    SetPlayerOntoChain(0, 0, 8);
    minigameIslandMap5_MapInit();
}

void minigameIslandMap5_DownStairsPassEvent(void) {
    island_MgSet(-1);
    island_MoveBackSet(0);
}

// Asks whether the player wants to go down to the 2nd floor.
void minigameIslandMap5_DownStairsEvent(void) {
    s32 mesWin = island_MgWinCreate(0x4B7);
    s16 choice = island_ChoiceWinExec(0);

    HuWinKill(mesWin);
    if (choice == 0) {
        island_ExitWorldSet(3, 6, 1, 1);
        MBPlayerVibrate(-1, 0);
    }
    EndProcess(NULL);
}

// Space of Koopa Troopa: opens the menu.
void minigameIslandMap5_NokoMasuEvent(void) {
    GwCommon.boardWork[0] = 7;
    island_MgSet(-2);
}

// Space of island minigame 38.
void minigameIslandMap5_Mg38Event(void) {
    island_MgSet(0x26);
}

// Space of island minigame 39.
void minigameIslandMap5_Mg39Event(void) {
    island_MgSet(0x27);
}

// Space of island minigame 40.
void minigameIslandMap5_Mg40Event(void) {
    island_MgSet(0x28);
}

// Space of island minigame 41.
void minigameIslandMap5_Mg41Event(void) {
    island_MgSet(0x29);
}

// Space of island minigame 42.
void minigameIslandMap5_Mg42Event(void) {
    island_MgSet(0x2A);
}

// Space of island minigame 43.
void minigameIslandMap5_Mg43Event(void) {
    island_MgSet(0x2B);
}

void minigameIslandMap5_ExitPassEvent(void) {
    island_MgSet(-1);
    island_MoveNextSet(0);
}

// Asks whether the player wants to leave the castle.
void minigameIslandMap5_ExitEvent(void) {
    s32 mesWin = island_MgWinCreate(0x4B8);
    s16 choice = island_ChoiceWinExec(0x4A9);

    HuWinKill(mesWin);
    if (choice == 0) {
        island_ExitWorldSet(0, 8, 1, 1);
        MBPlayerVibrate(-1, 0);
    }
    EndProcess(NULL);
}
