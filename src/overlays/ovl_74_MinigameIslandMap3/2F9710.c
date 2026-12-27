// The third map of Minigame Island: the ground floor of the castle, with six minigames.

#include "common.h"
#include "spaces.h"
#include "engine/process.h"
#include "2F9710.h"

typedef struct FlagMasu {
s16 masuNo;
u16 flagNo;
} FlagMasu;
void minigameIslandMap3_EntrancePassEvent(void);
void minigameIslandMap3_EntranceEvent(void);
void minigameIslandMap3_Mg26Event(void);
void minigameIslandMap3_Mg27Event(void);
void minigameIslandMap3_Mg28Event(void);
void minigameIslandMap3_Mg29Event(void);
void minigameIslandMap3_Mg30Event(void);
void minigameIslandMap3_Mg31Event(void);
void minigameIslandMap3_StairsPassEvent(void);
void minigameIslandMap3_StairsEvent(void);

// Minigame spaces and the island flag that says whether the minigame is cleared.
FlagMasu minigameIslandMap3_FlagMasuTbl[] = {
    { 4, 33 },
    { 5, 34 },
    { 6, 35 },
    { 7, 36 },
    { 8, 37 },
    { 9, 38 },
    { -1, 65535 }
};

// Spaces around which the two Lava Bubbles jump.
s16 minigameIslandMap3_BubbleMasuTbl[] = { 3, 2 };
// Length in frames, speed and gravity of three kinds of jump.
s16 minigameIslandMap3_JumpTimeTbl[] = { 10, 14, 20, 0 };
f32 minigameIslandMap3_JumpSpeedTbl[] = { 40.0f, 42.0f, 40.0f };
f32 minigameIslandMap3_JumpGravityTbl[] = { -8.0f, -6.0f, -4.0f };

EventListEntry minigameIslandMap3_Masu10EventTbl[] = {
    { 1, 1, minigameIslandMap3_EntrancePassEvent },
    { 3, 2, minigameIslandMap3_EntranceEvent },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap3_Masu04EventTbl[] = { { 1, 1, minigameIslandMap3_Mg26Event }, { 0, 0, NULL } };
EventListEntry minigameIslandMap3_Masu05EventTbl[] = { { 1, 1, minigameIslandMap3_Mg27Event }, { 0, 0, NULL } };
EventListEntry minigameIslandMap3_Masu06EventTbl[] = { { 1, 1, minigameIslandMap3_Mg28Event }, { 0, 0, NULL } };
EventListEntry minigameIslandMap3_Masu07EventTbl[] = { { 1, 1, minigameIslandMap3_Mg29Event }, { 0, 0, NULL } };
EventListEntry minigameIslandMap3_Masu08EventTbl[] = { { 1, 1, minigameIslandMap3_Mg30Event }, { 0, 0, NULL } };
EventListEntry minigameIslandMap3_Masu09EventTbl[] = { { 1, 1, minigameIslandMap3_Mg31Event }, { 0, 0, NULL } };

EventListEntry minigameIslandMap3_Masu11EventTbl[] = {
    { 1, 1, minigameIslandMap3_StairsPassEvent },
    { 3, 2, minigameIslandMap3_StairsEvent },
    { 0, 0, NULL }
};

EventTableEntry minigameIslandMap3_EventTbl[] = {
    { 10, minigameIslandMap3_Masu10EventTbl },
    { 4, minigameIslandMap3_Masu04EventTbl },
    { 5, minigameIslandMap3_Masu05EventTbl },
    { 6, minigameIslandMap3_Masu06EventTbl },
    { 7, minigameIslandMap3_Masu07EventTbl },
    { 8, minigameIslandMap3_Masu08EventTbl },
    { 9, minigameIslandMap3_Masu09EventTbl },
    { 11, minigameIslandMap3_Masu11EventTbl },
    { -1, NULL }
};

typedef struct LookWork {
char unk_00[0x0C];
Vec3f pos;
Vec3f dir;
} LookWork;

void island_MgSet(s16 index);
void island_Init(s32 arg0, s16 arg1);
void island_Start(void);
void minigameIslandMap3_ClearMasuSet(void);
void minigameIslandMap3_TeresaInit(void);
void minigameIslandMap3_BomheiInit(void);
void minigameIslandMap3_BubbleInit(void);
void minigameIslandMap3_MapInit(void);
void minigameIslandMap3_TeresaCreate(void);
void minigameIslandMap3_LookMain(void);
extern Object* minigameIslandMap3_TeresaModel;
extern Object* minigameIslandMap3_BomheiModel;
void minigameIslandMap3_BomheiCreate(void);

// First Lava Bubble. The second one is a copy that shares its data.
extern Object *minigameIslandMap3_BubbleModel;
extern Object *minigameIslandMap3_BubbleModels[];
void minigameIslandMap3_BubbleCreate(s16 no);
void island_MoveBackSet(s32);
s16 island_ChoiceWinExec(s32 mess);
s32 island_MgWinCreate(void *arg0);
void island_ExitWorldSet(s32, s32, s32, s32);
void island_MoveNextSet(s32);
void minigameIslandMap3_BubbleMain(void);

// Turns the spaces of cleared minigames into blue spaces.
void minigameIslandMap3_ClearMasuSet(void) {
    FlagMasu* flagMasu = minigameIslandMap3_FlagMasuTbl;
    for (; flagMasu->masuNo >= 0; flagMasu++) {
        if (island_FlagCheck(flagMasu->flagNo) != 0) {
            BoardSpaceTypeSet(flagMasu->masuNo, 1);
        }
    }
}

// Sets up the map with its characters, its events and its music.
void minigameIslandMap3_MapInit(void) {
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
    minigameIslandMap3_TeresaInit();
    minigameIslandMap3_BomheiInit();
    minigameIslandMap3_BubbleInit();
    EventTableHydrate(minigameIslandMap3_EventTbl);
    minigameIslandMap3_ClearMasuSet();
    island_Start();
    PlayMusic(0x46);
}

// Back from a minigame or the menu, the player stays where they are.
void minigameIslandMap3_Enter(void) {
    minigameIslandMap3_MapInit();
}

// The player comes in through the entrance.
void minigameIslandMap3_EnterFront(void) {
    SetPlayerOntoChain(0, 0, 0);
    minigameIslandMap3_MapInit();
}

// The player comes down the stairs.
void minigameIslandMap3_EnterBack(void) {
    SetPlayerOntoChain(0, 0, 7);
    minigameIslandMap3_MapInit();
}

// Process of the Boo: it turns towards the player.
void minigameIslandMap3_LookMain(void) {
    LookWork* work = HuPrcCurrentGet()->user_data;
    GW_PLAYER* player = GetPlayerStruct(-1);
    Vec3f* dir = &work->dir;

    while (1) {
        HuPrcVSleep();
        HuVecSubtract(dir, &player->player_obj->coords, &work->pos);
        MBVecNormalize(dir);        
    }
}

// Puts the Boo at its space.
void minigameIslandMap3_TeresaCreate(void) {
    Object* model;

    if (minigameIslandMap3_TeresaModel == NULL) {
        model = MBModelCreate(0x6AU, NULL);
        MBModelTempAllocFree(model);
        minigameIslandMap3_TeresaModel = model;
        model->flags |= 2;
        HuVecCopyXYZ(&model->xScale, 0.6f, 0.6f, 0.6f);
        model->height = 100.0f;
        HuVecCopy3F(&model->coords, &BoardSpaceGet(0)->coords);
        omAddPrcObj(minigameIslandMap3_LookMain, 0x4800, 0, 0)->user_data = model;
    }
}

void minigameIslandMap3_TeresaInit(void) {
    minigameIslandMap3_TeresaModel = 0;
    minigameIslandMap3_TeresaCreate();
}

// Puts a Bob-omb on the second space.
void minigameIslandMap3_BomheiCreate(void) {
    Object* model;

    if (minigameIslandMap3_BomheiModel == NULL) {
        model = MBModelCreate(0xEU, NULL);
        MBModelTempAllocFree(model);
        minigameIslandMap3_BomheiModel = model;
        model->flags |= 2;
        HuVecCopyXYZ(&model->xScale, 1.4f, 1.4f, 1.4f);
        HuVecCopy3F(&model->coords, &BoardSpaceGet(1)->coords);
    }
}

void minigameIslandMap3_BomheiInit(void) {
    minigameIslandMap3_BomheiModel = 0;
    minigameIslandMap3_BomheiCreate();
}

// Process of a Lava Bubble: it jumps to random points around its space.
void minigameIslandMap3_BubbleMain(void) {
    Vec3f pos;
    s32 no = (s32) HuPrcCurrentGet()->user_data;
    Object *model = minigameIslandMap3_BubbleModels[no];
    s32 jumpNo;

    while (1) {
        HuPrcSleep((rand8() % 20) + 10);
        HuVecCopy3F(&pos, &BoardSpaceGet(minigameIslandMap3_BubbleMasuTbl[no])->coords);
        pos.x += (rand8() % 80) - 40;
        pos.z += (rand8() % 80) - 40;
        jumpNo = rand8() % 3;
        model->velY = minigameIslandMap3_JumpSpeedTbl[jumpNo];
        model->gravity = minigameIslandMap3_JumpGravityTbl[jumpNo];
        MBVecTurnCreate(&model->coords, &pos, &model->coords, minigameIslandMap3_JumpTimeTbl[jumpNo]);
        HuPrcSleep(jumpNo + 3);
    }
}

// Puts a lava bubble at its space.
void minigameIslandMap3_BubbleCreate(s16 no) {
    Object *model;

    if (minigameIslandMap3_BubbleModels[no] == NULL) {
        if (minigameIslandMap3_BubbleModel == NULL) {
            model = MBModelCreate(0x8D, NULL);
            MBModelTempAllocFree(model);
            minigameIslandMap3_BubbleModel = model;
        } else {
            model = MBModelParamCreate(minigameIslandMap3_BubbleModel);
        }
        minigameIslandMap3_BubbleModels[no] = model;
        model->flags |= 2;
        if (no > 0) {
            HuVecCopyXYZ(&model->xScale, 0.6f, 0.6f, 0.6f);
        }
        HuVecCopy3F(&model->coords, &BoardSpaceGet(minigameIslandMap3_BubbleMasuTbl[no])->coords);
        omAddPrcObj(minigameIslandMap3_BubbleMain, 0x4800, 0, 0)->user_data = (void *) (s32) no;
    }
}

void minigameIslandMap3_BubbleInit(void) {
    s32 i;

    minigameIslandMap3_BubbleModel = NULL;
    for (i = 0; i < 2; i++) {
        minigameIslandMap3_BubbleModels[i] = NULL;
        minigameIslandMap3_BubbleCreate(i);
    }
}

void minigameIslandMap3_EntrancePassEvent(void) {
    island_MgSet(-1);
    island_MoveBackSet(0);
}

// Asks whether the player wants to leave the castle through the entrance.
void minigameIslandMap3_EntranceEvent(void) {
    s32 mesWin = island_MgWinCreate(0x4B3);
    s16 choice = island_ChoiceWinExec(0x4A9);

    HuWinKill(mesWin);
    if (choice == 0) {
        island_ExitWorldSet(0, 7, 1, 1);
        MBPlayerVibrate(-1, 0);
    }
    EndProcess(NULL);
}

// Space of island minigame 26.
void minigameIslandMap3_Mg26Event(void) {
    island_MgSet(0x1A);
}

// Space of island minigame 27.
void minigameIslandMap3_Mg27Event(void) {
    island_MgSet(0x1B);
    PlaySound(0x94);
}

// Space of island minigame 28.
void minigameIslandMap3_Mg28Event(void) {
    island_MgSet(0x1C);
}

// Space of island minigame 29.
void minigameIslandMap3_Mg29Event(void) {
    island_MgSet(0x1D);
    PlaySound(0xBF);
}

// Space of island minigame 30.
void minigameIslandMap3_Mg30Event(void) {
    island_MgSet(0x1E);
}

// Space of island minigame 31.
void minigameIslandMap3_Mg31Event(void) {
    island_MgSet(0x1F);
}

void minigameIslandMap3_StairsPassEvent(void) {
    island_MgSet(-1);
    island_MoveNextSet(0);
}

// Asks whether the player wants to go up to the 2nd floor.
void minigameIslandMap3_StairsEvent(void) {
    s32 mesWin = island_MgWinCreate(0x4B4);
    s16 choice = island_ChoiceWinExec(0);

    HuWinKill(mesWin);
    if (choice == 0) {
        island_ExitWorldSet(3, 5, 1, 0);
        MBPlayerVibrate(-1, 0);
    }
    EndProcess(NULL);
}
