// The first map of Minigame Island (worlds 1, 2, 4, 5 and 8): the minigame spaces, the ways that open later, the
// entrances of the cavern and the castle, and the characters next to the track.

#include "common.h"
#include "spaces.h"
#include "2F70B0.h"

typedef struct FlagMasu {
               s16 masuNo;
               u16 flagNo;
} FlagMasu;
void minigameIslandMap1_StartMasuEvent(void);
void minigameIslandMap1_Cloud36PassEvent(void);
void minigameIslandMap1_Cloud36Event(void);
void minigameIslandMap1_Cloud35PassEvent(void);
void minigameIslandMap1_Cloud35Event(void);
void minigameIslandMap1_Mg00Event(void);
void minigameIslandMap1_Mg01Event(void);
void minigameIslandMap1_Mg02Event(void);
void minigameIslandMap1_Mg03Event(void);
void minigameIslandMap1_NokoMasu1Event(void);
void minigameIslandMap1_Mg04Event(void);
void minigameIslandMap1_Mg05Event(void);
void minigameIslandMap1_Mg06Event(void);
void minigameIslandMap1_Mg07Event(void);
void minigameIslandMap1_Mg08Event(void);
void minigameIslandMap1_NokoMasu2Event(void);
void minigameIslandMap1_Mg09Event(void);
void minigameIslandMap1_Mg10Event(void);
void minigameIslandMap1_Mg11Event(void);
void minigameIslandMap1_Mg12Event(void);
void minigameIslandMap1_Mg13Event(void);
void minigameIslandMap1_NokoMasu3Event(void);
void minigameIslandMap1_CaveIn1PassEvent(void);
void minigameIslandMap1_CaveIn1Event(void);
void minigameIslandMap1_Mg18Event(void);
void minigameIslandMap1_Mg19Event(void);
void minigameIslandMap1_Mg20Event(void);
void minigameIslandMap1_Mg21Event(void);
void minigameIslandMap1_Mg22Event(void);
void minigameIslandMap1_Mg23Event(void);
void minigameIslandMap1_Mg24Event(void);
void minigameIslandMap1_Mg25Event(void);
void minigameIslandMap1_CaveIn2PassEvent(void);
void minigameIslandMap1_CaveIn2Event(void);
void minigameIslandMap1_NokoMasu4Event(void);
void minigameIslandMap1_CastleIn1PassEvent(void);
void minigameIslandMap1_CastleIn1Event(void);
void minigameIslandMap1_CastleIn2PassEvent(void);
void minigameIslandMap1_CastleIn2Event(void);
void minigameIslandMap1_NokoMasu5Event(void);
void minigameIslandMap1_Way45PassEvent(void);
void minigameIslandMap1_Way48PassEvent(void);
void minigameIslandMap1_Mg44Event(void);
void minigameIslandMap1_Mg45Event(void);
void minigameIslandMap1_Mg46Event(void);
void minigameIslandMap1_Mg47Event(void);
void minigameIslandMap1_Mg48Event(void);
void minigameIslandMap1_GoalPassEvent(void);
void minigameIslandMap1_GoalEvent(void);

// Minigame spaces and the island flag that says whether the minigame is cleared.
FlagMasu minigameIslandMap1_FlagMasuTbl[] = {
    { 0, 7 },
    { 11, 8 },
    { 22, 9 },
    { 26, 10 },
    { 28, 11 },
    { 29, 12 },
    { 30, 13 },
    { 31, 14 },
    { 1, 15 },
    { 3, 16 },
    { 4, 17 },
    { 5, 18 },
    { 6, 19 },
    { 7, 20 },
    { 9, 25 },
    { 10, 26 },
    { 12, 27 },
    { 13, 28 },
    { 14, 29 },
    { 15, 30 },
    { 16, 31 },
    { 17, 32 },
    { 20, 51 },
    { 21, 52 },
    { 23, 53 },
    { 24, 54 },
    { 25, 55 },
    { -1, 65535 }
};

s32 minigameIslandMap1_PakkunMotTbl[] = { 1, 74 };
// Spaces on which the two Thwomps stand.
s16 minigameIslandMap1_DossunMasuTbl[] = { 40, 38 };
s16 minigameIslandMap1_GateMasuTbl[] = { 34, 32 };

EventListEntry minigameIslandMap1_Masu41EventTbl[] = {
    { 1, 2, minigameIslandMap1_StartMasuEvent },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu36EventTbl[] = {
    { 1, 1, minigameIslandMap1_Cloud36PassEvent },
    { 3, 2, minigameIslandMap1_Cloud36Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu35EventTbl[] = {
    { 1, 1, minigameIslandMap1_Cloud35PassEvent },
    { 3, 2, minigameIslandMap1_Cloud35Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu00EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg00Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu11EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg01Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu22EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg02Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu26EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg03Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu27EventTbl[] = {
    { 1, 1, minigameIslandMap1_NokoMasu1Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu28EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg04Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu29EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg05Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu30EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg06Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu31EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg07Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu01EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg08Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu02EventTbl[] = {
    { 1, 1, minigameIslandMap1_NokoMasu2Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu03EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg09Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu04EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg10Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu05EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg11Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu06EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg12Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu07EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg13Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu08EventTbl[] = {
    { 1, 1, minigameIslandMap1_NokoMasu3Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu42EventTbl[] = {
    { 1, 1, minigameIslandMap1_CaveIn1PassEvent },
    { 3, 2, minigameIslandMap1_CaveIn1Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu09EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg18Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu10EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg19Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu12EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg20Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu13EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg21Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu14EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg22Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu15EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg23Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu16EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg24Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu17EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg25Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu43EventTbl[] = {
    { 1, 1, minigameIslandMap1_CaveIn2PassEvent },
    { 3, 2, minigameIslandMap1_CaveIn2Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu18EventTbl[] = {
    { 1, 1, minigameIslandMap1_NokoMasu4Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu44EventTbl[] = {
    { 1, 1, minigameIslandMap1_CastleIn1PassEvent },
    { 3, 2, minigameIslandMap1_CastleIn1Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu47EventTbl[] = {
    { 1, 1, minigameIslandMap1_CastleIn2PassEvent },
    { 3, 2, minigameIslandMap1_CastleIn2Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu19EventTbl[] = {
    { 1, 2, minigameIslandMap1_NokoMasu5Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu45EventTbl[] = {
    { 1, 1, minigameIslandMap1_Way45PassEvent },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu48EventTbl[] = {
    { 1, 1, minigameIslandMap1_Way48PassEvent },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu20EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg44Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu21EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg45Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu23EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg46Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu24EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg47Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu25EventTbl[] = {
    { 1, 1, minigameIslandMap1_Mg48Event },
    { 0, 0, NULL }
};

EventListEntry minigameIslandMap1_Masu46EventTbl[] = {
    { 1, 1, minigameIslandMap1_GoalPassEvent },
    { 3, 2, minigameIslandMap1_GoalEvent },
    { 0, 0, NULL }
};

EventTableEntry minigameIslandMap1_EventTbl[] = {
    { 41, minigameIslandMap1_Masu41EventTbl },
    { 0, minigameIslandMap1_Masu00EventTbl },
    { 11, minigameIslandMap1_Masu11EventTbl },
    { 22, minigameIslandMap1_Masu22EventTbl },
    { 26, minigameIslandMap1_Masu26EventTbl },
    { 27, minigameIslandMap1_Masu27EventTbl },
    { 28, minigameIslandMap1_Masu28EventTbl },
    { 29, minigameIslandMap1_Masu29EventTbl },
    { 30, minigameIslandMap1_Masu30EventTbl },
    { 31, minigameIslandMap1_Masu31EventTbl },
    { 1, minigameIslandMap1_Masu01EventTbl },
    { 2, minigameIslandMap1_Masu02EventTbl },
    { 3, minigameIslandMap1_Masu03EventTbl },
    { 4, minigameIslandMap1_Masu04EventTbl },
    { 5, minigameIslandMap1_Masu05EventTbl },
    { 6, minigameIslandMap1_Masu06EventTbl },
    { 7, minigameIslandMap1_Masu07EventTbl },
    { 8, minigameIslandMap1_Masu08EventTbl },
    { 42, minigameIslandMap1_Masu42EventTbl },
    { 9, minigameIslandMap1_Masu09EventTbl },
    { 10, minigameIslandMap1_Masu10EventTbl },
    { 12, minigameIslandMap1_Masu12EventTbl },
    { 13, minigameIslandMap1_Masu13EventTbl },
    { 14, minigameIslandMap1_Masu14EventTbl },
    { 15, minigameIslandMap1_Masu15EventTbl },
    { 16, minigameIslandMap1_Masu16EventTbl },
    { 17, minigameIslandMap1_Masu17EventTbl },
    { 43, minigameIslandMap1_Masu43EventTbl },
    { 18, minigameIslandMap1_Masu18EventTbl },
    { 44, minigameIslandMap1_Masu44EventTbl },
    { 47, minigameIslandMap1_Masu47EventTbl },
    { 19, minigameIslandMap1_Masu19EventTbl },
    { 20, minigameIslandMap1_Masu20EventTbl },
    { 21, minigameIslandMap1_Masu21EventTbl },
    { 23, minigameIslandMap1_Masu23EventTbl },
    { 24, minigameIslandMap1_Masu24EventTbl },
    { 25, minigameIslandMap1_Masu25EventTbl },
    { 46, minigameIslandMap1_Masu46EventTbl },
    { 45, minigameIslandMap1_Masu45EventTbl },
    { 48, minigameIslandMap1_Masu48EventTbl },
    { 35, minigameIslandMap1_Masu35EventTbl },
    { 36, minigameIslandMap1_Masu36EventTbl },
    { -1, NULL }
};

void minigameIslandMap1_MapInit(void);

typedef struct LookWork {
char unk_00[0x0C];
Vec3f pos;
Vec3f dir;
} LookWork;

void minigameIslandMap1_LookMain(void);
void minigameIslandMap1_PakkunCreate(void);

typedef struct Unk_800F6B38_MinigameIslandMap1 {
/* 0x00 */ char pad_00[0x30];
/* 0x30 */ f32 unk_30;
/* 0x34 */ s32 unk_34;
/* 0x38 */ f32 unk_38;
} Unk_800F6B38_MinigameIslandMap1;

void minigameIslandMap1_DossunCreate(s16 arg0);
void minigameIslandMap1_GateCreate(s16 arg0);
extern Object *minigameIslandMap1_RopeModel;
void minigameIslandMap1_SpringMove(Object *arg0, Vec3f *arg1, Vec3f *arg2, f32 arg3, f32 arg4);
extern s32 minigameIslandMap1_KumoModel;
extern Object *minigameIslandMap1_KumoRiderModel;
void minigameIslandMap1_KumoMain(void);
void minigameIslandMap1_KumoCreate(void);

typedef struct ObjectCoords {
    s32 unk_00;
    Vec coords;
} ObjectCoords;

extern Object *minigameIslandMap1_CloudModel;
void island_MoveAdd(s16 arg0, s16 arg1);
void island_FlagSet(s32 flag);
void island_MgSet();
void island_MoveBackSet(s32 arg0);
void island_MoveNextSet(s32 arg0);
void island_FlagClear(s32 flag);
void minigameIslandMap1_RideToGoalMain(void);
s32 island_MgWinCreate(void *arg0);
void minigameIslandMap1_RideToStartMain(void);
void island_ExitWorldSet(s32 world, s32 event, s32 wipeType, s32 musFadeF);
void island_PlayerForwardSet(void);
void island_ExitOvlDataSet(s32 ovlId, s32 event, s32 wipeType, s32 fadeF);
void island_Init(s32 arg0, s16 arg1);
void island_Start(void);

// Turns the spaces of cleared minigames into blue spaces.
void minigameIslandMap1_ClearMasuSet(void) {
    FlagMasu *flagMasu;

    for (flagMasu = minigameIslandMap1_FlagMasuTbl; flagMasu->masuNo >= 0; flagMasu++) {
        if (island_FlagCheck(flagMasu->flagNo)) {
            BoardSpaceTypeSet(flagMasu->masuNo, 1);
        }
    }
}

// Event 0: goes to the overlay that manages the island.
void minigameIslandMap1_Start(void) {
    omInitObjMan(0xA, 0);
    omOvlGotoEx(0x71, 0, 0x92);
}

// Event 1: puts the player on the first space of the island.
void minigameIslandMap1_PlayerPosInit(void) {
    omInitObjMan(0xA, 0);
    SetPlayerOntoChain(0, 1, 0);
    omOvlReturnEx(1);
}

void minigameIslandMap1_PakkunInit(void);

void minigameIslandMap1_DossunInit(void);

void minigameIslandMap1_GateInit(void);

void minigameIslandMap1_RopeInit(void);

void minigameIslandMap1_KumoInit(void);

void minigameIslandMap1_CloudInit(void);

// Sets up the map with its characters, its events and its music.
void minigameIslandMap1_MapInit(void) {
    GW_PLAYER *player;

    omInitObjMan(80, 40);
    omSysObjInit();
    InitCameras(2);
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 300.0f);
    island_Init(0x4F, 0x4E);
    MBPlayerModelDefaultCreate(0);
    player = GetPlayerStruct(0);
    MBModelTempAllocFree(player->player_obj);
    player->player_obj->flags |= 2;
    minigameIslandMap1_PakkunInit();
    minigameIslandMap1_DossunInit();
    minigameIslandMap1_GateInit();
    minigameIslandMap1_RopeInit();
    minigameIslandMap1_KumoInit();
    minigameIslandMap1_CloudInit();
    EventTableHydrate(minigameIslandMap1_EventTbl);
    minigameIslandMap1_ClearMasuSet();
    island_Start();
    // Flags 7 to 56 say which of the 50 minigames are cleared. The music changes with the progress.
    if (island_FlagCheck(0x32) != 0) {
        PlayMusic(0x48);
    } else if (island_FlagCheck(0xF) != 0) {
        PlayMusic(0x44);
    } else if (island_FlagCheck(0xA) != 0) {
        PlayMusic(0x43);
    } else {
        PlayMusic(0x42);
    }
}

// Event 2: back from a minigame or the menu, the player stays where they are.
void minigameIslandMap1_Enter(void) {
    minigameIslandMap1_MapInit();
}

// Events 5 to 8: the player comes out of the cavern or the castle at the space given here.
void minigameIslandMap1_EnterCave1(void) {
    SetPlayerOntoChain(0, 2, 6);
    minigameIslandMap1_MapInit();
}

void minigameIslandMap1_EnterCave2(void) {
    SetPlayerOntoChain(0, 3, 0);
    minigameIslandMap1_MapInit();
}

void minigameIslandMap1_EnterCastle1(void) {
    SetPlayerOntoChain(0, 3, 2);
    minigameIslandMap1_MapInit();
}

void minigameIslandMap1_EnterCastle2(void) {
    SetPlayerOntoChain(0, 5, 0);
    minigameIslandMap1_MapInit();
}

// Process of a character that turns towards the player.
void minigameIslandMap1_LookMain(void) {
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
void minigameIslandMap1_PakkunMain(void) {
    Object *obj = HuPrcCurrentGet()->user_data;
    GW_PLAYER *player = GetPlayerStruct(-1);

    HuPrcSleep(0x28);
    while (TRUE) {
        HuPrcVSleep();
        if (GetAbsSpaceIndexFromChainSpaceIndex(player->cur_chain, player->cur_space) != 1) {
            continue;
        }
        MBMotionShiftSet(obj, 0, 0, 6, 0);
        HuPrcSleep(12);
        PlaySound(0x9D);
        HuPrcSleep(12);
        PlaySound(0x9D);
        HuPrcSleep(18);
        PlaySound(0x9D);
        while (!(MBMotionCheck(obj) & 1)) {
            HuPrcVSleep();
        }
        MBMotionShiftSet(obj, -1, 0, 6, 2);
        HuPrcSleep(10);
    }
}

// Puts the Piranha Plant at its space.
void minigameIslandMap1_PakkunCreate(void) {
    Object *model;

    if (minigameIslandMap1_PakkunModel == NULL) {
        model = MBModelCreate(0xC, minigameIslandMap1_PakkunMotTbl);
        MBModelTempAllocFree(model);
        minigameIslandMap1_PakkunModel = model;
        model->flags |= 2;
        HuVecCopyXYZ(&model->xScale, 0.8f, 0.8f, 0.8f);
        HuVecCopy3F(&model->coords, &BoardSpaceGet(0x25)->coords);
        omAddPrcObj(minigameIslandMap1_LookMain, 0x4800, 0, 0)->user_data = model;
        omAddPrcObj(minigameIslandMap1_PakkunMain, 0x4800, 0, 0)->user_data = model;
    }
}

void minigameIslandMap1_PakkunInit(void) {
    minigameIslandMap1_PakkunModel = 0;
    minigameIslandMap1_PakkunCreate();
}

// Process of a Thwomp: it rises and falls when the player is on one of the two spaces next to it.
void minigameIslandMap1_DossunMain(void) {
    GW_PLAYER *player;
    f32 height;
    s16 masuNo;
    Unk_800F6B38_MinigameIslandMap1 *model;

    model = HuPrcCurrentGet()->user_data;
    player = GetPlayerStruct(-1);
    HuPrcSleep(0x28);
    while (1) {
        HuPrcVSleep();
        masuNo = GetAbsSpaceIndexFromChainSpaceIndex(player->cur_chain, player->cur_space);
        if (((masuNo == 5) | (masuNo == 0x18)) == 0) {
            continue;
        }
        do {
            HuPrcVSleep();
            height = model->unk_30 + 5.0f;
            model->unk_30 = height;
        } while (!(height >= 200.0f));
        HuPrcSleep(0xA);
        model->unk_34 = 0;
        model->unk_38 = -10.0f;
        do {
            HuPrcVSleep();
        } while (!(model->unk_30 <= 0.0f));
        PlaySound(0xAA);
        HuPrcSleep(0x3C);
    }
}

// Puts a Thwomp at its space.
void minigameIslandMap1_DossunCreate(s16 no) {
    Object *model;

    if (minigameIslandMap1_DossunModels[no] == 0) {
        if (minigameIslandMap1_DossunModel == NULL) {
            model = MBModelCreate(0xD, NULL);
            MBModelTempAllocFree(model);
            minigameIslandMap1_DossunModel = model;
        } else {
            model = MBModelParamCreate(minigameIslandMap1_DossunModel);
        }
        model->flags |= 2;
        minigameIslandMap1_DossunModels[no] = model;
        HuVecCopy3F(&model->coords, &BoardSpaceGet(minigameIslandMap1_DossunMasuTbl[no])->coords);
        omAddPrcObj(minigameIslandMap1_DossunMain, 0x4800, 0, 0)->user_data = model;
    }
}

void minigameIslandMap1_DossunInit(void) {
    minigameIslandMap1_DossunModel = 0;
    minigameIslandMap1_DossunCreate(0);
    minigameIslandMap1_DossunCreate(1);
}

// Puts a gate at its space.
void minigameIslandMap1_GateCreate(s16 no) {
    Object *model;

    if (minigameIslandMap1_GateModels[no] == 0) {
        if (minigameIslandMap1_GateModel == NULL) {
            model = MBModelCreate(0x86, NULL);
            MBModelTempAllocFree(model);
            minigameIslandMap1_GateModel = model;
        } else {
            model = MBModelParamCreate(minigameIslandMap1_GateModel);
        }
        model->flags |= 2;
        minigameIslandMap1_GateModels[no] = model;
        HuVecCopy3F(&model->coords, &BoardSpaceGet(minigameIslandMap1_GateMasuTbl[no])->coords);
    }
}

// Puts up the barriers of the ways that are still closed.
void minigameIslandMap1_GateInit(void) {
    minigameIslandMap1_GateModel = 0;
    if (island_FlagCheck(0x18) == 0) {
        minigameIslandMap1_GateCreate(0);
    }
    if (island_FlagCheck(0x32) == 0) {
        minigameIslandMap1_GateCreate(1);
    }
}

void minigameIslandMap1_RopeCreate(void) {
    Object *model;

    if (minigameIslandMap1_RopeModel == NULL) {
        model = MBModelCreate(0x8A, NULL);
        MBModelTempAllocFree(model);
        minigameIslandMap1_RopeModel = model;
        model->flags |= 2;
        HuVecCopy3F(&model->coords, &BoardSpaceGet(0x21)->coords);
    }
}

// The rope is only there when the way with minigame flag 0x20 is open.
void minigameIslandMap1_RopeInit(void) {
    minigameIslandMap1_RopeModel = NULL;
    if (island_FlagCheck(0x20) != 0) {
        minigameIslandMap1_RopeCreate();
    }
}

// Pulls the model towards a point as if on a spring, with a limit for the speed.
void minigameIslandMap1_SpringMove(Object *model, Vec3f *target, Vec3f *speed, f32 accel, f32 maxSpeed) {
    Vec3f dir;

    HuVecSubtract(&dir, target, &model->coords);
    MBVecNormalize(&dir);
    HuVecMulScalar(&dir, accel, &dir);
    HuVecAdd(speed, &dir, speed);
    if (maxSpeed <= HuVecGetLength3F(speed)) {
        MBVecNormalize(speed);
        HuVecMulScalar(speed, maxSpeed, speed);
    }
    HuVecAdd(&model->coords, speed, &model->coords);
}

// Process of the cloud: it floats around its space, turned to the player, and carries its rider.
void minigameIslandMap1_KumoMain(void) {
    Vec3f speed;
    GW_PLAYER *player;
    Object *rider;
    s32 kumo;
    s32 masu;

    kumo = minigameIslandMap1_KumoModel;
    rider = minigameIslandMap1_KumoRiderModel;
    masu = BoardSpaceGet(0x27);
    player = GetPlayerStruct(-1);
    HuVecCopyXYZ(&speed, 0.0f, 0.0f, 0.0f);
    while (1) {
        HuPrcVSleep();
        minigameIslandMap1_SpringMove(kumo, masu + 4, &speed, 0.1f, 2.0f);
        HuVecCopy3F(&rider->coords, (kumo + 0xC));
        HuVecSubtract((kumo + 0x18), &player->player_obj->coords, (kumo + 0xC));
        MBVecNormalize((kumo + 0x18));
        HuVecCopy3F(&rider->rot, (kumo + 0x18));
    }
}

// Creates the character on the cloud.
void minigameIslandMap1_KumoCreate(void) {
    Object *rider;
    Object *cloud;

    if (minigameIslandMap1_KumoModel == 0) {
        rider = MBModelCreate(0x8C, NULL);
        MBModelTempAllocFree(rider);
        minigameIslandMap1_KumoModel = rider;
        rider->flags |= 2;
        HuVecCopy3F(&rider->coords, &BoardSpaceGet(0x27)->coords);
        rider->coords.x += 30.0f;
        rider->coords.y += 3.0f;
        rider->coords.z += 10.0f;
        cloud = MBModelCreate(0x85, NULL);
        MBModelTempAllocFree(cloud);
        minigameIslandMap1_KumoRiderModel = cloud;
        cloud->flags |= 2;
        HuVecCopy3F(&cloud->coords, &BoardSpaceGet(0x27)->coords);
        cloud->coords.x += 30.0f;
        cloud->coords.y += 3.0f;
        cloud->coords.z += 10.0f;
        omAddPrcObj(minigameIslandMap1_KumoMain, 0x4800, 0, 0);
    }
}

void minigameIslandMap1_KumoInit(void) {
    minigameIslandMap1_KumoModel = 0;
    minigameIslandMap1_KumoCreate();
}

// Creates Fwoosh, the cloud that carries the player between the start and world 9. Flag 2 says at which end it waits.
void minigameIslandMap1_CloudCreate(void) {
    Object *model;

    if (minigameIslandMap1_CloudModel == NULL) {
        model = MBModelCreate(18, NULL);
        MBModelTempAllocFree(model);
        minigameIslandMap1_CloudModel = model;
        model->flags |= 2;
        HuVecCopy3F(&model->coords, &((ObjectCoords *)BoardSpaceGet(island_FlagCheck(2) ? 36 : 35))->coords);
    }
}

// Fwoosh only appears when flag 0x38, the last minigame, is set.
void minigameIslandMap1_CloudInit(void) {
    minigameIslandMap1_CloudModel = NULL;
    if (island_FlagCheck(0x38) != 0) {
        minigameIslandMap1_CloudCreate();
    }
}

// Start space: opens the menu. Fwoosh comes to this end when it is at the other one.
void minigameIslandMap1_StartMasuEvent(void) {
    Object *model;
    Process *process;
    Vec3f *pos;
    s32 masu;

    GwCommon.boardWork[0] = 0;
    island_MgSet(-2);
    island_MoveBackSet(0);
    if (island_FlagCheck(0x38) != 0) {
        if (island_FlagCheck(2) == 0) {
            island_FlagSet(2);
            model = minigameIslandMap1_CloudModel;
            masu = BoardSpaceGet(0x24);
            process = HuPrcCurrentGet();
            pos = &model->coords;
            HuPrcChildLink(process, MBPlayerPosMoveCreate(pos, masu + 4, pos, 0x1E));
            HuPrcChildWatch();
        }
        island_MoveAdd(6, 0);
    }
    EndProcess(NULL);
}

// Fwoosh at the start: the player can go on to the first world or take a ride.
void minigameIslandMap1_Cloud36PassEvent(void) {
    island_MgSet(-1);
    island_MoveNextSet(0);
    island_MoveBackSet(0);
    island_MoveAdd(1, 0);
}

// Moves the player and Fwoosh together to world 9.
void minigameIslandMap1_RideToGoalMain(void) {
    Vec3f dir;
    GW_PLAYER *player;
    Object *model;
    Process *playerMove;
    Process *process;
    Vec3f *rot;
    Vec3f *playerPos;
    Vec3f *target;
    Vec3f *cloudPos;
    s32 masu;

    player = GetPlayerStruct(-1);
    model = minigameIslandMap1_CloudModel;
    SetPlayerAnimation(-1, -1, 2);
    MBVecForwardSet(&dir);
    rot = &player->player_obj->rot;
    MBVecTurnCreate(rot, &dir, rot, 8);
    masu = BoardSpaceGet(0x23);
    process = HuPrcCurrentGet();
    playerPos = &player->player_obj->coords;
    target = masu + 4;
    playerMove = MBPosStepCreate(playerPos, target, playerPos, 20.0f);
    cloudPos = &model->coords;
    MBPosStepCreate(cloudPos, target, cloudPos, 20.0f);
    HuPrcChildLink(process, playerMove);
    HuPrcChildWatch();
    EndProcess(NULL);
}

s32 island_ChoiceWinExec(s32 mess);

// Asks whether the player wants to ride to world 9.
void minigameIslandMap1_Cloud36Event(void) {
    Process *process;
    s32 mesWin;
    s32 choice;

    mesWin = island_MgWinCreate(0x4BA);
    choice = island_ChoiceWinExec(0x4B9);
    HuWinKill(mesWin);
    if ((choice << 0x10) == 0) {
        process = HuPrcCurrentGet();
        HuPrcChildLink(process, omAddPrcObj(minigameIslandMap1_RideToGoalMain, 0x4800, 0, 0));
        HuPrcChildWatch();
        island_FlagClear(2);
        SetPlayerOntoChain(-1, 7, 0);
        SetEventReturnFlag(1);
    }
    EndProcess(NULL);
}

// Fwoosh in world 9.
void minigameIslandMap1_Cloud35PassEvent(void) {
    island_MgSet(-1);
    island_MoveNextSet(0);
    island_MoveBackSet(0);
    island_MoveAdd(5, 1);
}

// Moves the player and Fwoosh together to the start.
void minigameIslandMap1_RideToStartMain(void) {
    Vec3f dir;
    GW_PLAYER *player;
    Object *model;
    Process *playerMove;
    Process *process;
    Vec3f *rot;
    Vec3f *playerPos;
    Vec3f *target;
    Vec3f *cloudPos;
    s32 masu;

    player = GetPlayerStruct(-1);
    model = minigameIslandMap1_CloudModel;
    SetPlayerAnimation(-1, -1, 2);
    MBVecForwardSet(&dir);
    rot = &player->player_obj->rot;
    MBVecTurnCreate(rot, &dir, rot, 8);
    masu = BoardSpaceGet(0x24);
    process = HuPrcCurrentGet();
    playerPos = &player->player_obj->coords;
    target = masu + 4;
    playerMove = MBPosStepCreate(playerPos, target, playerPos, 20.0f);
    cloudPos = &model->coords;
    MBPosStepCreate(cloudPos, target, cloudPos, 20.0f);
    HuPrcChildLink(process, playerMove);
    HuPrcChildWatch();
    EndProcess(NULL);
}

// Asks whether the player wants to ride to the start.
void minigameIslandMap1_Cloud35Event(void) {
    Process *process;
    s32 mesWin;
    s32 choice;

    mesWin = island_MgWinCreate(0x4BB);
    choice = island_ChoiceWinExec(0x4B9);
    HuWinKill(mesWin);
    if ((choice << 0x10) == 0) {
        process = HuPrcCurrentGet();
        HuPrcChildLink(process, omAddPrcObj(minigameIslandMap1_RideToStartMain, 0x4800, 0, 0));
        HuPrcChildWatch();
        island_FlagSet(2);
        SetPlayerOntoChain(-1, 6, 0);
        SetEventReturnFlag(1);
    }
    EndProcess(NULL);
}

// Space of island minigame 0.
void minigameIslandMap1_Mg00Event(void) {
    island_MgSet(0);
}

// Space of island minigame 1.
void minigameIslandMap1_Mg01Event(void) {
    island_MgSet(1);
}

// Space of island minigame 2.
void minigameIslandMap1_Mg02Event(void) {
    island_MgSet(2);
}

// Space of island minigame 3.
void minigameIslandMap1_Mg03Event(void) {
    island_MgSet(3);
}

// Space of Koopa Troopa: opens the menu with the number of the part of the island.
void minigameIslandMap1_NokoMasu1Event(void) {
    GwCommon.boardWork[0] = 1;
    island_MgSet(-2);
}

// Space of island minigame 4.
void minigameIslandMap1_Mg04Event(void) {
    island_MgSet(4);
}

// Space of island minigame 5.
void minigameIslandMap1_Mg05Event(void) {
    island_MgSet(5);
}

// Space of island minigame 6.
void minigameIslandMap1_Mg06Event(void) {
    island_MgSet(6);
}

// Space of island minigame 7.
void minigameIslandMap1_Mg07Event(void) {
    island_MgSet(7);
}

// Space of island minigame 8.
void minigameIslandMap1_Mg08Event(void) {
    island_MgSet(8);
}

// Second space of Koopa Troopa, at a fork: the player chooses between two ways.
void minigameIslandMap1_NokoMasu2Event(void) {
    GwCommon.boardWork[0] = 2;
    island_MgSet(-2);
    island_MoveNextSet(0);
    island_MoveAdd(2, 0);
    island_MoveAdd(0, 0);
    SetEventReturnFlag(2);
}

// Space of island minigame 9. The way back leads to the fork.
void minigameIslandMap1_Mg09Event(void) {
    island_MgSet(9);
    island_MoveBackSet(0);
    island_MoveAdd(1, 0xB);
}

// Space of island minigame 10.
void minigameIslandMap1_Mg10Event(void) {
    island_MgSet(0xA);
}

// Space of island minigame 11.
void minigameIslandMap1_Mg11Event(void) {
    island_MgSet(0xB);
}

// Space of island minigame 12.
void minigameIslandMap1_Mg12Event(void) {
    island_MgSet(0xC);
}

// Space of island minigame 13.
void minigameIslandMap1_Mg13Event(void) {
    island_MgSet(0xD);
}

void minigameIslandMap1_NokoMasu3Event(void) {
    GwCommon.boardWork[0] = 3;
    island_MgSet(-2);
}

// Entrance of the cavern: there is no way on except through it.
void minigameIslandMap1_CaveIn1PassEvent(void) {
    island_MgSet(-1);
    island_MoveNextSet(0);
}

// Asks whether the player wants to enter the cavern.
void minigameIslandMap1_CaveIn1Event(void) {
    Vec3f dir;
    GW_PLAYER *player;
    Vec3f *rot;
    s32 mesWin;
    s32 choice;

    player = GetPlayerStruct(-1);
    mesWin = island_MgWinCreate(0x4AF);
    choice = island_ChoiceWinExec(0);
    HuWinKill(mesWin);
    if ((choice << 0x10) == 0) {
        island_ExitWorldSet(1, 5, 1, 1);
        MBVecForwardSet(&dir);
        MBVecRotateY(&dir, 180.0f);
        rot = &player->player_obj->rot;
        MBVecTurnCreate(rot, &dir, rot, 8);
        MBPlayerVibrate(-1, 0);
    }
    EndProcess(NULL);
}

// Space of island minigame 18. The way back leads to the fork.
void minigameIslandMap1_Mg18Event(void) {
    island_MgSet(0x12);
    island_MoveBackSet(0);
    island_MoveAdd(1, 0xB);
}

// Space of island minigame 19.
void minigameIslandMap1_Mg19Event(void) {
    island_MgSet(0x13);
}

// Space of island minigame 20.
void minigameIslandMap1_Mg20Event(void) {
    island_MgSet(0x14);
}

// Space of island minigame 21.
void minigameIslandMap1_Mg21Event(void) {
    island_MgSet(0x15);
}

// Space of island minigame 22.
void minigameIslandMap1_Mg22Event(void) {
    island_MgSet(0x16);
}

// Space of island minigame 23.
void minigameIslandMap1_Mg23Event(void) {
    island_MgSet(0x17);
}

// Space of island minigame 24.
void minigameIslandMap1_Mg24Event(void) {
    island_MgSet(0x18);
}

// Space of island minigame 25, the last one before the entrance of the castle.
void minigameIslandMap1_Mg25Event(void) {
    island_MgSet(0x19);
    island_MoveNextSet(0);
    island_MoveAdd(3, 1);
}

void minigameIslandMap1_CaveIn2PassEvent(void) {
    island_MgSet(-1);
    island_MoveBackSet(0);
}

// The same question at the other end of the cavern.
void minigameIslandMap1_CaveIn2Event(void) {
    s32 mesWin = island_MgWinCreate(0x4AF);
    s16 choice = island_ChoiceWinExec(0);

    HuWinKill(mesWin);
    if (choice == 0) {
        island_ExitWorldSet(1, 6, 1, 1);
        MBPlayerVibrate(-1, 0);
    }
    EndProcess(NULL);
}

// Fourth space of Koopa Troopa: counts the ways that are open and lets the player choose when there are at least two.
void minigameIslandMap1_NokoMasu4Event(void) {
    s16 wayNum;

    wayNum = 0;
    GwCommon.boardWork[0] = 4;
    island_MgSet(-2);
    if (island_FlagCheck(0x18) == 0) {
        island_MoveBackSet(0);
    } else {
        wayNum++;
    }
    if (island_FlagCheck(0x20) != 0) {
        island_MoveAdd(0, 7);
        wayNum++;
    }
    if (island_FlagCheck(0x32) != 0) {
        island_MoveAdd(4, 0);
        wayNum++;
    }
    if (wayNum >= 2) {
        SetEventReturnFlag(2);
    }
}

void minigameIslandMap1_CastleIn1PassEvent(void) {
    island_MgSet(-1);
    island_MoveNextSet(0);
}

// Asks whether the player wants to enter the castle.
void minigameIslandMap1_CastleIn1Event(void) {
    Vec3f dir;
    GW_PLAYER *player;
    Vec3f *rot;
    s32 mesWin;
    s32 choice;

    player = GetPlayerStruct(-1);
    mesWin = island_MgWinCreate(0x4B2);
    choice = island_ChoiceWinExec(0);
    HuWinKill(mesWin);
    if ((choice << 0x10) == 0) {
        island_ExitWorldSet(2, 5, 1, 1);
        MBVecForwardSet(&dir);
        MBVecRotateY(&dir, 180.0f);
        rot = &player->player_obj->rot;
        MBVecTurnCreate(rot, &dir, rot, 8);
        MBPlayerVibrate(-1, 0);
    }
    EndProcess(NULL);
}

void minigameIslandMap1_CastleIn2PassEvent(void) {
    island_MgSet(-1);
    island_MoveBackSet(0);
}

// The same question at the other end of the castle.
void minigameIslandMap1_CastleIn2Event(void) {
    Vec3f dir;
    GW_PLAYER *player;
    Vec3f *rot;
    s32 mesWin;
    s32 choice;

    player = GetPlayerStruct(-1);
    mesWin = island_MgWinCreate(0x4B2);
    choice = island_ChoiceWinExec(0);
    HuWinKill(mesWin);
    if ((choice << 0x10) == 0) {
        island_ExitWorldSet(4, 6, 1, 1);
        MBVecForwardSet(&dir);
        MBVecRotateY(&dir, 180.0f);
        rot = &player->player_obj->rot;
        MBVecTurnCreate(rot, &dir, rot, 8);
        MBPlayerVibrate(-1, 0);
    }
    EndProcess(NULL);
}

// Koopa Troopa in world 9: opens the menu. Fwoosh comes to this end when it is at the other one.
void minigameIslandMap1_NokoMasu5Event(void) {
    Object *model;
    Process *process;
    Vec3f *pos;
    s32 masu;

    GwCommon.boardWork[0] = 5;
    island_MgSet(-2);
    island_MoveAdd(4, 1);
    if (island_FlagCheck(0x38) != 0) {
        if (island_FlagCheck(2) != 0) {
            island_FlagClear(2);
            model = minigameIslandMap1_CloudModel;
            masu = BoardSpaceGet(0x23);
            process = HuPrcCurrentGet();
            pos = &model->coords;
            HuPrcChildLink(process, MBPlayerPosMoveCreate(pos, masu + 4, pos, 0x1E));
            HuPrcChildWatch();
        }
        island_MoveAdd(7, 0);
    }
    SetEventReturnFlag(2);
    EndProcess(NULL);
}

// Corner between two parts of the track.
void minigameIslandMap1_Way45PassEvent(void) {
    island_MgSet(-1);
    island_MoveNextSet(0);
    island_MoveAdd(5, 1);
}

void minigameIslandMap1_Way48PassEvent(void) {
    island_MgSet(-1);
    island_MoveBackSet(0);
    island_MoveAdd(3, 1);
}

// Space of island minigame 44.
void minigameIslandMap1_Mg44Event(void) {
    island_MgSet(44);
}

// Space of island minigame 45.
void minigameIslandMap1_Mg45Event(void) {
    island_MgSet(45);
}

// Space of island minigame 46.
void minigameIslandMap1_Mg46Event(void) {
    island_MgSet(46);
}

// Space of island minigame 47.
void minigameIslandMap1_Mg47Event(void) {
    island_MgSet(47);
}

// Space of island minigame 48.
void minigameIslandMap1_Mg48Event(void) {
    island_MgSet(48);
}

void minigameIslandMap1_GoalPassEvent(void) {
    island_MgSet(-1);
    island_MoveNextSet(0);
}

// Goal: asks whether the player wants to finish the island game.
void minigameIslandMap1_GoalEvent(void) {
    s32 mesWin;
    s32 choice;

    mesWin = island_MgWinCreate(0x4AE);
    choice = island_ChoiceWinExec(0);
    HuWinKill(mesWin);
    if ((choice << 0x10) == 0) {
        island_ExitOvlDataSet(0x77, 0, 1, 1);
        island_PlayerForwardSet();
    }
    EndProcess(NULL);
}
