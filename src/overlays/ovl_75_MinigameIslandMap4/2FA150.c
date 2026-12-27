// The fourth map of Minigame Island: the 2nd floor of the castle, with six minigames and a space of Koopa Troopa.

#include "common.h"
#include "spaces.h"
#include "engine/process.h"

typedef struct FlagMasu {
s16 masuNo;
u16 flagNo;
} FlagMasu;
void minigameIslandMap4_DownStairsPassEvent(void);
void minigameIslandMap4_DownStairsEvent(void);
void minigameIslandMap4_NokoMasuEvent(void);
void minigameIslandMap4_Mg32Event(void);
void minigameIslandMap4_Mg33Event(void);
void minigameIslandMap4_Mg34Event(void);
void minigameIslandMap4_Mg35Event(void);
void minigameIslandMap4_Mg36Event(void);
void minigameIslandMap4_Mg37Event(void);
void minigameIslandMap4_UpStairsPassEvent(void);
void minigameIslandMap4_UpStairsEvent(void);

// Minigame spaces and the island flag that says whether the minigame is cleared.
FlagMasu minigameIslandMap4_FlagMasuTbl[] = {
    { 2, 39 },
    { 3, 40 },
    { 4, 41 },
    { 5, 42 },
    { 6, 43 },
    { 7, 44 },
    { -1, 65535 }
};

s32 minigameIslandMap4_PakkunMotTbl[] = { 1, 74 };

EventListEntry minigameIslandMap4_Masu08EventTbl[] = {
    { 1, 1, minigameIslandMap4_DownStairsPassEvent },
    { 3, 2, minigameIslandMap4_DownStairsEvent },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap4_Masu01EventTbl[] = { { 1, 1, minigameIslandMap4_NokoMasuEvent }, { 0, 0, NULL } };
EventListEntry minigameIslandMap4_Masu02EventTbl[] = { { 1, 1, minigameIslandMap4_Mg32Event }, { 0, 0, NULL } };
EventListEntry minigameIslandMap4_Masu03EventTbl[] = { { 1, 1, minigameIslandMap4_Mg33Event }, { 0, 0, NULL } };
EventListEntry minigameIslandMap4_Masu04EventTbl[] = { { 1, 1, minigameIslandMap4_Mg34Event }, { 0, 0, NULL } };
EventListEntry minigameIslandMap4_Masu05EventTbl[] = { { 1, 1, minigameIslandMap4_Mg35Event }, { 0, 0, NULL } };
EventListEntry minigameIslandMap4_Masu06EventTbl[] = { { 1, 1, minigameIslandMap4_Mg36Event }, { 0, 0, NULL } };
EventListEntry minigameIslandMap4_Masu07EventTbl[] = { { 1, 1, minigameIslandMap4_Mg37Event }, { 0, 0, NULL } };

EventListEntry minigameIslandMap4_Masu09EventTbl[] = {
    { 1, 1, minigameIslandMap4_UpStairsPassEvent },
    { 3, 2, minigameIslandMap4_UpStairsEvent },
    { 0, 0, NULL }
};

EventTableEntry minigameIslandMap4_EventTbl[] = {
    { 8, minigameIslandMap4_Masu08EventTbl },
    { 1, minigameIslandMap4_Masu01EventTbl },
    { 2, minigameIslandMap4_Masu02EventTbl },
    { 3, minigameIslandMap4_Masu03EventTbl },
    { 4, minigameIslandMap4_Masu04EventTbl },
    { 5, minigameIslandMap4_Masu05EventTbl },
    { 6, minigameIslandMap4_Masu06EventTbl },
    { 7, minigameIslandMap4_Masu07EventTbl },
    { 9, minigameIslandMap4_Masu09EventTbl },
    { -1, NULL }
};

typedef struct LookWork {
char unk_00[0x0C];
Vec3f pos;
Vec3f dir;
} LookWork;

void island_Start(void);
void island_Init(s32 arg0, s16 arg1);
void island_MgSet(s16 index);
void minigameIslandMap4_LookMain(void);
void minigameIslandMap4_PakkunMain(void);
extern Object* minigameIslandMap4_PakkunModel;
void minigameIslandMap4_PakkunCreate(void);
void minigameIslandMap4_PakkunInit(void);
s16 island_ChoiceWinExec(s32 mess);
s32 island_MgWinCreate(void *arg0);
void island_ExitWorldSet(s32, s32, s32, s32);
void island_MoveNextSet(s32);

// Turns the spaces of cleared minigames into blue spaces.
void minigameIslandMap4_ClearMasuSet(void) {
    FlagMasu* flagMasu = minigameIslandMap4_FlagMasuTbl;

    for (; flagMasu->masuNo >= 0; flagMasu++) {
        if (island_FlagCheck(flagMasu->flagNo) != 0) {
            BoardSpaceTypeSet(flagMasu->masuNo, 1);
        }
    }
}

// Sets up the map with its characters, its events and its music.
void minigameIslandMap4_MapInit(void) {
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
    minigameIslandMap4_PakkunInit();
    EventTableHydrate(minigameIslandMap4_EventTbl);
    minigameIslandMap4_ClearMasuSet();
    island_Start();
    PlayMusic(0x46);
}

// Back from a minigame or the menu, the player stays where they are.
void minigameIslandMap4_Enter(void) {
    minigameIslandMap4_MapInit();
}

// The player comes up the stairs.
void minigameIslandMap4_EnterFront(void) {
    SetPlayerOntoChain(0, 0, 0);
    minigameIslandMap4_MapInit();
}

// The player comes down the stairs.
void minigameIslandMap4_EnterBack(void) {
    SetPlayerOntoChain(0, 0, 8);
    minigameIslandMap4_MapInit();
}

// Process of the Piranha Plant: it turns towards the player.
void minigameIslandMap4_LookMain(void) {
    LookWork* work = HuPrcCurrentGet()->user_data;
    GW_PLAYER* player = GetPlayerStruct(-1);
    Vec3f* dir = &work->dir;

    while (1) {
        HuPrcVSleep();
        HuVecSubtract(dir, &player->player_obj->coords, &work->pos);
        MBVecNormalize(dir);        
    }
}

// Process of the Piranha Plant: it bites three times when the player is on the space in front of it.
void minigameIslandMap4_PakkunMain(void) {
    Object* model;
    GW_PLAYER* player;

    model = HuPrcCurrentGet()->user_data;
    player = GetPlayerStruct(-1);
    HuPrcSleep(0x28);
    
    while (1) {
        HuPrcVSleep();
        if (GetAbsSpaceIndexFromChainSpaceIndex(player->cur_chain, player->cur_space) != 6) {
            continue;
        }
        
        MBMotionShiftSet(model, 0, 0, 6, 0);
        HuPrcSleep(0xC);
        PlaySound(0x9D);
        HuPrcSleep(0xC);
        PlaySound(0x9D);
        HuPrcSleep(0x12);
        PlaySound(0x9D);
        
        while (!(MBMotionCheck(model) & 1)) {
            HuPrcVSleep();
        }
        
        MBMotionShiftSet(model, -1, 0, 6, 2);
        HuPrcSleep(0xA);
        continue;    
    }
}

// Puts the Piranha Plant at its space.
void minigameIslandMap4_PakkunCreate(void) {
    Object* model;

    if (minigameIslandMap4_PakkunModel == NULL) {
        model = MBModelCreate(0xC, minigameIslandMap4_PakkunMotTbl);
        MBModelTempAllocFree(model);
        minigameIslandMap4_PakkunModel = model;
        model->flags |= 2;
        HuVecCopyXYZ(&model->xScale, 1.2f, 1.2f, 1.2f);
        HuVecCopy3F(&model->coords, &BoardSpaceGet(0)->coords);
        omAddPrcObj(minigameIslandMap4_LookMain, 0x4800, 0, 0)->user_data = model;
        omAddPrcObj(minigameIslandMap4_PakkunMain, 0x4800, 0, 0)->user_data = model;
    }
}

void minigameIslandMap4_PakkunInit(void) {
    minigameIslandMap4_PakkunModel = 0;
    minigameIslandMap4_PakkunCreate();
}

void island_MoveBackSet(s32);

void minigameIslandMap4_DownStairsPassEvent(void) {
    island_MgSet(-1);
    island_MoveBackSet(0);
}

// Asks whether the player wants to go down to the ground floor.
void minigameIslandMap4_DownStairsEvent(void) {
    s32 mesWin = island_MgWinCreate(0x4B5);
    s16 choice = island_ChoiceWinExec(0);

    HuWinKill(mesWin);
    if (choice == 0) {
        island_ExitWorldSet(2, 6, 1, 0);
        MBPlayerVibrate(-1, 0);
    }
    EndProcess(NULL);
}

// Space of Koopa Troopa: opens the menu.
void minigameIslandMap4_NokoMasuEvent(void) {
    GwCommon.boardWork[0] = 6;
    island_MgSet(-2);
}

// Space of island minigame 32.
void minigameIslandMap4_Mg32Event(void) {
    island_MgSet(0x20);
}

// Space of island minigame 33.
void minigameIslandMap4_Mg33Event(void) {
    island_MgSet(0x21);
}

// Space of island minigame 34.
void minigameIslandMap4_Mg34Event(void) {
    island_MgSet(0x22);
}

// Space of island minigame 35.
void minigameIslandMap4_Mg35Event(void) {
    island_MgSet(0x23);
}

// Space of island minigame 36.
void minigameIslandMap4_Mg36Event(void) {
    island_MgSet(0x24);
}

// Space of island minigame 37.
void minigameIslandMap4_Mg37Event(void) {
    island_MgSet(0x25);
}

void minigameIslandMap4_UpStairsPassEvent(void) {
    island_MgSet(-1);
    island_MoveNextSet(0);
}

// Asks whether the player wants to go up to the 3rd floor.
void minigameIslandMap4_UpStairsEvent(void) {
    s16 mesWin = island_MgWinCreate(0x4B6);
    s16 choice = island_ChoiceWinExec(0);

    HuWinKill(mesWin);

    if (choice == 0) {
        island_ExitWorldSet(4, 5, 1, 1);
        MBPlayerVibrate(-1, 0);
    }

    EndProcess(NULL);
}
