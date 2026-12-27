// The second map of Minigame Island: the cavern of world 3, with four minigames and five Boos.

#include "common.h"
#include "spaces.h"

typedef struct FlagMasu {
               s16 masuNo;
               u16 flagNo;
} FlagMasu;
void minigameIslandMap2_EntrancePassEvent(void);
void minigameIslandMap2_EntranceEvent(void);
void minigameIslandMap2_Mg14Event(void);
void minigameIslandMap2_Mg15Event(void);
void minigameIslandMap2_Mg16Event(void);
void minigameIslandMap2_Mg17Event(void);
void minigameIslandMap2_ExitPassEvent(void);
void minigameIslandMap2_ExitEvent(void);

// Minigame spaces and the island flag that says whether the minigame is cleared.
FlagMasu minigameIslandMap2_FlagMasuTbl[] = { { 0, 21 }, { 1, 22 }, { 2, 23 }, { 3, 24 }, { -1, 65535 } };
// Spaces on which the Boos stand.
s16 minigameIslandMap2_TeresaMasuTbl[] = { 4, 5, 6, 7, 8, 0 };

EventListEntry minigameIslandMap2_Masu09EventTbl[] = {
    { 1, 1, minigameIslandMap2_EntrancePassEvent },
    { 3, 2, minigameIslandMap2_EntranceEvent },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap2_Masu00EventTbl[] = { { 1, 1, minigameIslandMap2_Mg14Event }, { 0, 0, NULL } };
EventListEntry minigameIslandMap2_Masu01EventTbl[] = { { 1, 1, minigameIslandMap2_Mg15Event }, { 0, 0, NULL } };
EventListEntry minigameIslandMap2_Masu02EventTbl[] = { { 1, 1, minigameIslandMap2_Mg16Event }, { 0, 0, NULL } };
EventListEntry minigameIslandMap2_Masu03EventTbl[] = { { 1, 1, minigameIslandMap2_Mg17Event }, { 0, 0, NULL } };

EventListEntry minigameIslandMap2_Masu10EventTbl[] = {
    { 1, 1, minigameIslandMap2_ExitPassEvent },
    { 3, 2, minigameIslandMap2_ExitEvent },
    { 0, 0, NULL }
};

EventTableEntry minigameIslandMap2_EventTbl[] = {
    { 9, minigameIslandMap2_Masu09EventTbl },
    { 0, minigameIslandMap2_Masu00EventTbl },
    { 1, minigameIslandMap2_Masu01EventTbl },
    { 2, minigameIslandMap2_Masu02EventTbl },
    { 3, minigameIslandMap2_Masu03EventTbl },
    { 10, minigameIslandMap2_Masu10EventTbl },
    { -1, NULL }
};

void BoardSpaceTypeSet(s16 spaceIndex, u8 spaceType);

// Turns the spaces of cleared minigames into blue spaces.
void minigameIslandMap2_ClearMasuSet(void) {
    FlagMasu *flagMasu;

    for (flagMasu = minigameIslandMap2_FlagMasuTbl; flagMasu->masuNo >= 0; flagMasu++) {
        if (island_FlagCheck(flagMasu->flagNo)) {
            BoardSpaceTypeSet(flagMasu->masuNo, 1);
        }
    }
}

void island_Init(s32 arg0, s16 arg1);
void island_Start();
void minigameIslandMap2_TeresaInit(void);

// Sets up the map with its characters, its events and its music.
void minigameIslandMap2_MapInit(void) {
    GW_PLAYER *player;
    Object *model;

    omInitObjMan(0x50, 0x28);
    omSysObjInit();
    InitCameras(2);
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 300.0f);
    island_Init(0x50, 0x4F);
    MBPlayerModelDefaultCreate(0);
    player = GetPlayerStruct(0);
    MBModelTempAllocFree(player->player_obj);
    model = player->player_obj;
    model->flags |= 2;
    minigameIslandMap2_TeresaInit();
    EventTableHydrate(minigameIslandMap2_EventTbl);
    minigameIslandMap2_ClearMasuSet();
    island_Start();
    PlayMusic(0x45);
}

// Back from a minigame or the menu, the player stays where they are.
void minigameIslandMap2_Enter(void) {
    minigameIslandMap2_MapInit();
}

// The player comes in through the entrance.
void minigameIslandMap2_EnterFront(void) {
    SetPlayerOntoChain(0, 0, 0);
    minigameIslandMap2_MapInit();
}


// The player comes in through the exit.
void minigameIslandMap2_EnterBack(void) {
    SetPlayerOntoChain(0, 0, 11);
    minigameIslandMap2_MapInit();
}

typedef struct LookWork {
char unk_00[0x0C];
Vec3f pos;
Vec3f dir;
} LookWork;
void minigameIslandMap2_LookMain(void);

// Process of a Boo: it turns towards the player.
void minigameIslandMap2_LookMain(void) {
    LookWork* work = HuPrcCurrentGet()->user_data;
    GW_PLAYER* player = GetPlayerStruct(-1);
    Vec3f* dir = &work->dir;

    while (1) {
        HuPrcVSleep();
        HuVecSubtract(dir, &player->player_obj->coords, &work->pos);
        MBVecNormalize(dir);        
    }
}

// First Boo. The others are copies that share its data.
extern Object *minigameIslandMap2_TeresaModel;
extern Object *minigameIslandMap2_TeresaModels[];

// Puts a Boo at its space.
void minigameIslandMap2_TeresaCreate(s16 no) {
    Object *model;
    s16 teresaNo;
    s16 modelNo;

    if (minigameIslandMap2_TeresaModels[no] == 0) {
        if (minigameIslandMap2_TeresaModel == NULL) {
            model = MBModelCreate(0x6A, NULL);
            MBModelTempAllocFree(model);
            minigameIslandMap2_TeresaModel = model;
            modelNo = no;
        } else {
            modelNo = no;
            model = MBModelParamCreate(minigameIslandMap2_TeresaModel);
        }
        teresaNo = modelNo;
        minigameIslandMap2_TeresaModels[teresaNo] = model;
        model->flags |= 2;
        HuVecCopyXYZ(&model->xScale, 0.6f, 0.6f, 0.6f);
        model->height = 100.0f;
        HuVecCopy3F(&model->coords, &BoardSpaceGet(minigameIslandMap2_TeresaMasuTbl[teresaNo])->coords);
        omAddPrcObj(minigameIslandMap2_LookMain, 0x4800, 0, 0)->user_data = model;
    }
}

void minigameIslandMap2_TeresaInit(void) {
    s32 i;

    minigameIslandMap2_TeresaModel = NULL;
    for (i = 0; i < 5; i++) {
        minigameIslandMap2_TeresaModels[i] = NULL;
        minigameIslandMap2_TeresaCreate(i);
    }
}

void island_MoveBackSet(s32);

void island_MgSet();

// No way back at the entrance except out of the cavern.
void minigameIslandMap2_EntrancePassEvent(void) {
    island_MgSet(-1);
    island_MoveBackSet(0);
}

s32 island_ChoiceWinExec(s32 mess);
s32 island_MgWinCreate(void *arg0);
void island_ExitWorldSet(s32, s32, s32, s32);

// Asks whether the player wants to leave the cavern through the entrance.
void minigameIslandMap2_EntranceEvent(void) {
    s32 mesWin = island_MgWinCreate(0x4B0);
    s16 choice = island_ChoiceWinExec(0x4A9);

    HuWinKill(mesWin);
    if (choice == 0) {
        island_ExitWorldSet(0, 5, 1, 1);
        MBPlayerVibrate(-1, 0);
    }
    EndProcess(NULL);
}

// Space of island minigame 14.
void minigameIslandMap2_Mg14Event(void) {
    island_MgSet(0xE);
}

// Space of island minigame 15.
void minigameIslandMap2_Mg15Event(void) {
    island_MgSet(0xF);
}

// Space of island minigame 16.
void minigameIslandMap2_Mg16Event(void) {
    island_MgSet(0x10);
}

// Space of island minigame 17.
void minigameIslandMap2_Mg17Event(void) {
    island_MgSet(0x11);
    PlaySound(0x94);
}

void island_MoveNextSet(s32);

void minigameIslandMap2_ExitPassEvent(void) {
    island_MgSet(-1);
    island_MoveNextSet(0);
}

// Asks whether the player wants to leave the cavern through the exit.
void minigameIslandMap2_ExitEvent(void) {
    Vec3f dir;
    GW_PLAYER *player;
    Vec3f *rot;
    s32 mesWin;
    s32 choice;

    player = GetPlayerStruct(-1);
    mesWin = island_MgWinCreate(0x4B1);
    choice = island_ChoiceWinExec(0x4A9);
    HuWinKill(mesWin);
    if ((choice << 0x10) == 0) {
        island_ExitWorldSet(0, 6, 1, 1);
        MBVecForwardSet(&dir);
        MBVecRotateY(&dir, 230.0f);
        rot = &player->player_obj->rot;
        MBVecTurnCreate(rot, &dir, rot, 8);
        MBPlayerVibrate(-1, 0);
    }
    EndProcess(NULL);
}
