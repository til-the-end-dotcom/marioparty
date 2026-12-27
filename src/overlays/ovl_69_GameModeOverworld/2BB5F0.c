// Mushroom Village, the main menu of the game. The player moves a hand between the Warp Pipe (adventure), the bank,
// the Mini-Game House, the Option House, the shop and the raft to Mini-Game Island.

#include "engine/process.h"
#include "2BB5C0.h"

typedef struct { Vec pos; f32 angle; s32 file; } VillagePlace;
typedef struct CameraKey {
               f32 zoom;
               Vec center;
               Vec rot;
               Vec pos;
               f32 time;
} CameraKey;

u8 gameModeOverworld_RaftLeaveF = 0;
u8 gameModeOverworld_CursorMoveF = 0;

// Points on the way of the fish, { 0, 0 } = end.
Vec2f gameModeOverworld_FishPath[] = {
    { 581.0f, 2844.0f },
    { 661.0f, 1714.0f },
    { 701.0f, 404.0f },
    { 581.0f, -376.0f },
    { 181.0f, -706.0f },
    { 21.0f, -706.0f },
    { 0.0f, 0.0f }
};

// Points on the way of a butterfly, { 0, 0 } = back to the start.
Vec2f gameModeOverworld_ButterflyPath1[] = {
    { 131.0f, 914.0f },
    { -119.0f, 1304.0f },
    { -559.0f, 1394.0f },
    { -999.0f, 1124.0f },
    { -539.0f, 2014.0f },
    { 111.0f, 2064.0f },
    { 51.0f, 1634.0f },
    { 371.0f, 1164.0f },
    { 131.0f, 914.0f },
    { 0.0f, 0.0f }
};

Vec2f gameModeOverworld_ButterflyPath2[] = {
    { 201.0f, 914.0f },
    { -159.0f, 614.0f },
    { -599.0f, 464.0f },
    { -949.0f, 544.0f },
    { -959.0f, 1364.0f },
    { -779.0f, 1494.0f },
    { -459.0f, 1444.0f },
    { 1.0f, 1254.0f },
    { 201.0f, 914.0f },
    { 0.0f, 0.0f }
};

// The ground, followed by the places of SelPlaceTbl.
VillagePlace gameModeOverworld_PlaceTbl[] = { { { 0.0f, 0.0f, 0.0f }, 0.0f, 0x90019 } };

// The places the player can choose, in the order of SelPlace.
VillagePlace gameModeOverworld_SelPlaceTbl[] = {
    { { 0.0f, 378.0f, 0.0f }, 0.0f, 0x90000 },
    { { -900.0f, 95.0f, 50.0f }, 45.0f, 0x9001B },
    { { 1325.0f, 34.5f, 450.0f }, 0.0f, 0x9001C },
    { { 190.0f, 315.0f, -1350.0f }, 0.0f, 0x9001E },
    { { -400.0f, 35.0f, 985.0f }, 75.0f, 0x9001D }
};

// The raft, which is the last place.
Vec gameModeOverworld_RaftPlace = { 681.0f, -100.0f, 324.0f };
// Rest of the table: angle and file of the raft, the entry of model 0x9001F and the end mark.
s16 gameModeOverworld_RaftPlaceEnd[] = { 0, 0, 10, 243, 0, 0, 0, 0, 0, 0, 0, 0, 9, 31, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1 };

CameraKey gameModeOverworld_PipeCameraKey[] = {
    { 7120.0f, { 55.0f, 59.0f, 61.0f }, { 341.0f, 28.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 7120.0f, { 55.0f, 59.0f, 61.0f }, { 341.0f, 28.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 4480.0f, { -356.0f, 568.0f, -712.0f }, { 341.0f, 28.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 3380.0f, { -196.0f, 650.0f, -324.0f }, { 299.0f, 28.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 1940.0f, { 0.0f, 58.0f, 0.0f }, { 270.0f, 30.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 320.0f, { 0.0f, -269.0f, 0.0f }, { 270.0f, 80.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 320.0f, { 0.0f, -269.0f, 0.0f }, { 270.0f, 100.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 0.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f }
};

CameraKey gameModeOverworld_ShopCameraKey[] = {
    { 7120.0f, { 55.0f, 59.0f, 61.0f }, { 341.0f, 28.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 7120.0f, { 55.0f, 59.0f, 61.0f }, { 341.0f, 28.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 4080.0f, { 412.0f, -215.0f, 733.0f }, { 331.0f, 28.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 1400.0f, { -137.0f, 56.0f, 1078.0f }, { 350.0f, 66.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 580.0f, { -138.0f, 86.0f, 1048.0f }, { 358.0f, 77.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 580.0f, { -138.0f, 86.0f, 1048.0f }, { 358.0f, 77.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 0.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f }
};

CameraKey gameModeOverworld_BankCameraKey[] = {
    { 7120.0f, { 55.0f, 59.0f, 61.0f }, { 341.0f, 28.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 7120.0f, { 55.0f, 59.0f, 61.0f }, { 341.0f, 28.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 3100.0f, { -705.0f, 292.0f, 281.0f }, { 350.0f, 45.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 300.0f, { -744.0f, 109.0f, 197.0f }, { 363.0f, 49.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 300.0f, { -744.0f, 109.0f, 197.0f }, { 363.0f, 49.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 0.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f }
};

CameraKey gameModeOverworld_MgHouseCameraKey[] = {
    { 7120.0f, { 55.0f, 59.0f, 61.0f }, { 341.0f, 28.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 7120.0f, { 55.0f, 59.0f, 61.0f }, { 341.0f, 28.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 3520.0f, { 1185.0f, 207.0f, 217.0f }, { 350.0f, 10.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 620.0f, { 1321.0f, 64.0f, 535.0f }, { 357.0f, 4.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 620.0f, { 1321.0f, 64.0f, 535.0f }, { 357.0f, 4.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 0.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f }
};

CameraKey gameModeOverworld_OptionCameraKey[] = {
    { 7120.0f, { 55.0f, 59.0f, 61.0f }, { 341.0f, 28.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 7120.0f, { 55.0f, 59.0f, 61.0f }, { 341.0f, 28.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 2740.0f, { 365.0f, 340.0f, -653.0f }, { 341.0f, 28.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 580.0f, { 192.0f, 356.0f, -1315.0f }, { 364.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 580.0f, { 192.0f, 356.0f, -1315.0f }, { 364.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 0.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f }
};

CameraKey gameModeOverworld_RaftCameraKey[] = {
    { 7120.0f, { 55.0f, 59.0f, 61.0f }, { 341.0f, 28.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 7120.0f, { 55.0f, 59.0f, 61.0f }, { 341.0f, 28.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 2560.0f, { 417.46487f, -203.62753f, 381.2375f }, { 341.0f, 28.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 2560.0f, { 417.46487f, -203.62753f, 381.2375f }, { 341.0f, 28.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { 0.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f }
};

s16 gameModeOverworld_FishNum = 0;
// Start point and direction of each fish.
s16 gameModeOverworld_FishStartTbl[] = { 0, 1, 4, -1, 2, 1 };

HmfNodeData *Hu3DModelObjGroupGet(s16, void*);
void gameModeOverworld_MenuMain(void);
void gameModeOverworld_ExitMainUnused(void);

// Sets up the village.
void gameModeOverworld_VillageInit(void) {
    omObjData *obj;

    InitCameras(1);
    Hu3DAnimInit(1);
    HmfSprInit(25);
    omInitObjMan(50, 20);
    omSysObjInit();
    HuWinInit();
    obj = omAddObj(0x7FDA, 0, 0, -1, gameModeOverworld_OutView);
    omSetStatBit(obj, 0xA0);
    omSysPauseEnableFlag = 1;
    omAddObj(10000, 0, 0, -1, gameModeOverworld_ExitWatch);
    CZoom = 7120.0f;
    Center.x = 54.9103f;
    Center.y = 59.226612f;
    Center.z = 61.478203f;
    CRot.x = 341.0f;
    CRot.y = 28.0f;
    CRot.z = 0.0f;
    Hu3DCamSetPerspective(0, 20.0f, 80.0f, 13000.0f);
    gameModeOverworld_SubCRot.x = gameModeOverworld_SubCRot.y = gameModeOverworld_SubCRot.z = 0.0f;
    gameModeOverworld_SubCZoom = 2000.0f;
    gameModeOverworld_SubCenter.x = gameModeOverworld_SubCenter.y = gameModeOverworld_SubCenter.z = 0.0f;
    Hu3DCamSetPerspective(1, 10.0f, 80.0f, 8000.0f);
    gameModeOverworld_OutView(obj);
    HuWinPauseF = 1;
    TownInit();
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 100.0f);
    HmfLightDirSet(2, -100.0f, 100.0f, 100.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightColorSet(3, 0, 0, 0);
    omAddPrcObj(gameModeOverworld_VillageMain, 0x3F00, 0x1000, 0);
    gameModeOverworld_Mode = 0;
    gameModeOverworld_ExitF = 0;
    gameModeOverworld_SelPlace = 0;
    gameModeOverworld_NextOvl = -1;
    gameModeOverworld_NextOvlEvt = 0;
    gameModeOverworld_CursorOnF = 0;
    // 100 stars and Bowser's Magma Mountain is cleared: Bowser steals the stars.
    if (GwCommon.starNum >= 100 && _CheckFlag(FLAG_STARS_STOLEN) == 0 && _CheckFlag(FLAG_MAGMA_CLEAR) != 0) {
        SetBoardFeatureFlag(FLAG_STARS_STOLEN);
        SetBoardFeatureFlag(FLAG_STARS_STOLEN_SCENE);
    }
    gameModeOverworld_StarStolenF = _CheckFlag(FLAG_STARS_STOLEN);
    gameModeOverworld_StarStealF = _CheckFlag(FLAG_STARS_STOLEN_SCENE);
    gameModeOverworld_EternalStarF = _CheckFlag(FLAG_ETERNAL_CLEAR);
    if (gameModeOverworld_StarStealF != 0) {
        gameModeOverworld_SelPlace = 1;
    }
    ClearBoardFeatureFlag(FLAG_BOARD_SAVED);
    ClearBoardFeatureFlag(FLAG_HOUSE_RESULT);
    ClearBoardFeatureFlag(FLAG_ISLAND);
    ClearBoardFeatureFlag(FLAG_STADIUM);
    if (_CheckFlag(FLAG_BOARD_EXIT) != 0) {
        ClearBoardFeatureFlag(FLAG_BOARD_EXIT);
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

extern s16 gameModeOverworld_PlaceModel[];
extern s16 gameModeOverworld_SelPlaceModel[];
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
void gameModeOverworld_SeaMain(void);
void gameModeOverworld_RaftMain(void);
void gameModeOverworld_KinopioMain(void);
void gameModeOverworld_ButterflyMain(void);
void gameModeOverworld_FishMain(void);

// Process that loads the village and lets the chosen place grow and shrink.
void gameModeOverworld_VillageMain(void) {
    void *data;
    VillagePlace *place;
    f32 scale;
    f32 speed;
    f32 angle;
    s16 previous;
    s16 i;

    for (i = 0; gameModeOverworld_PlaceTbl[i].file != -1; i++) {
        place = &gameModeOverworld_PlaceTbl[i];
        gameModeOverworld_PlaceModel[i] = LoadFormFile(place->file, 0x289);
        if (HmfModelData[gameModeOverworld_PlaceModel[i]].motionNo != -1) {
            Hu3DMotionAttrChange(gameModeOverworld_PlaceModel[i], 1, 1);
        }
        Hu3DModelPosSet(gameModeOverworld_PlaceModel[i], place->pos.x, place->pos.y, place->pos.z);
        Hu3DModelRotSet(gameModeOverworld_PlaceModel[i], 0.0f, place->angle, 0.0f);
        Hu3DModelCameraSet(gameModeOverworld_PlaceModel[i], 1);
        if (i != 3) {
            Hu3DModelDynamicFree(gameModeOverworld_PlaceModel[i]);
        }
    }
    omPrcSetStatBit(omAddPrcObj(gameModeOverworld_SeaMain, 0x3F00, 0x800, 0), 0xA0);
    omAddPrcObj(gameModeOverworld_RaftMain, 0x3F00, 0x800, 0);
    data = DataRead(0x90021);
    HmfAnimCreate(HmfModelData[gameModeOverworld_PlaceModel[3]].hmf, data, 0, "02tt004a_DEF");
    DataClose(data);
    Hu3DModelRemakeStatic(gameModeOverworld_PlaceModel[3]);
    Hu3DModelDynamicFree(gameModeOverworld_PlaceModel[3]);
    omAddPrcObj(gameModeOverworld_KinopioMain, 0x3F00, 0x1000, 0);
    if (gameModeOverworld_StarStolenF == 0 || gameModeOverworld_EternalStarF != 0) {
        omAddPrcObj(gameModeOverworld_ButterflyMain, 0x3F00, 0x800, 0)->user_data = gameModeOverworld_ButterflyPath1;
        omAddPrcObj(gameModeOverworld_ButterflyMain, 0x3F00, 0x800, 0)->user_data = gameModeOverworld_ButterflyPath2;
        omAddPrcObj(gameModeOverworld_FishMain, 0x3F00, 0x800, 0)->user_data = gameModeOverworld_FishPath;
        omAddPrcObj(gameModeOverworld_FishMain, 0x3F00, 0x800, 0)->user_data = gameModeOverworld_FishPath;
        omAddPrcObj(gameModeOverworld_FishMain, 0x3F00, 0x800, 0)->user_data = gameModeOverworld_FishPath;
        Hu3DModelAttrChange(gameModeOverworld_PlaceModel[7], 4, 4);
        SetFadeInTypeAndTime(0xFF, 0x10);
        Hu3DBGColorSet(0x40, 0xF0, 0xFF);
        PlayMusic(2);
    } else {
        if (gameModeOverworld_StarStealF != 0) {
            for (i = 0; i < 4; i++) {
                omVibrate(i, 2, 1, 60);
            }
            HuPrcSleep(5);
            PlaySound(0x4C);
            HuPrcSleep(10);
        }
        PlayMusic(0x2F);
        Hu3DBGColorSet(0, 0xA0, 0xAF);
        SetFadeInTypeAndTime(3, 0x10);
    }
    angle = 180.0f;
    previous = -1;
    while (1) {
        HuPrcVSleep();
        if (gameModeOverworld_SelPlace != previous || gameModeOverworld_CursorOnF == 0) {
            Hu3DModelScaleSet(gameModeOverworld_SelPlaceModel[previous], 1.0f, 1.0f, 1.0f);
            place = &gameModeOverworld_SelPlaceTbl[previous];
            Hu3DModelPosSet(gameModeOverworld_SelPlaceModel[previous], place->pos.x, place->pos.y, place->pos.z);
            angle = 180.0f;
        } else {
            place = &gameModeOverworld_SelPlaceTbl[gameModeOverworld_SelPlace];
            if (gameModeOverworld_StarStealF == 0) {
                if (angle > 180.0f) {
                    scale = 0.2f;
                    speed = 15.0f;
                } else {
                    scale = 0.05f;
                    speed = 18.0f;
                }
            } else {
                if (angle > 180.0f) {
                    scale = 0.1f;
                    speed = 10.0f;
                } else {
                    scale = 0.05f;
                    speed = 12.0f;
                }
            }
            scale = sindf(angle) * scale + 1.0f;
            Hu3DModelScaleSet(gameModeOverworld_SelPlaceModel[gameModeOverworld_SelPlace], scale, scale, scale);
            if (gameModeOverworld_SelPlace != 0) {
                Hu3DModelPosSet(gameModeOverworld_SelPlaceModel[gameModeOverworld_SelPlace], place->pos.x, scale * place->pos.y, place->pos.z);
            }
            angle += speed;
        }
        previous = gameModeOverworld_SelPlace;
    }
}

// Moves the water.
void gameModeOverworld_SeaMain(void) {
    f32 scrollY, scrollX;
    u16 model;

    model = LoadFormFile(0x9001A, 0x299);
    Hu3DModelVtxBufferCopy(model);
    Hu3DModelCameraSet(model, 1);
    scrollY = 0.0f;
    scrollX = scrollY;
    while (1) {
        HuPrcVSleep();
        Hu3DModelTexScrollSet(model, scrollX, scrollY, 0x20, 0x20);
        scrollY += 0.5f;
    }

}

extern s16 gameModeOverworld_RaftModel[];

// Rocks the raft, and lets it leave when the player goes to the island.
void gameModeOverworld_RaftMain(void) {
    f32 x = gameModeOverworld_RaftPlace.x;
    f32 y = gameModeOverworld_RaftPlace.y;
    f32 z = gameModeOverworld_RaftPlace.z;
    f32 angle = 0.0f;
    f32 dx;
    f32 dz;
    s16 i;

    do {
        HuPrcVSleep();
        Hu3DModelPosSet(gameModeOverworld_RaftModel[0], x, y + sindf(angle) * 5.0f, z);
        Hu3DModelRotSet(gameModeOverworld_RaftModel[0], sindf(angle / 2.0f) * 3.0f, 0.0f, 0.0f);
        angle += 10.0f;
    } while (gameModeOverworld_RaftLeaveF == 0);
    for (i = 0; i < 300; i++) {
        HuPrcVSleep();
        if (i == 45) {
            gameModeOverworld_Mode = 4;
        }
        dx = (731.0f - x) / 300.0f * i;
        dz = (2704.0f - z) / 300.0f * i;
        Hu3DModelPosSet(gameModeOverworld_RaftModel[0], x + dx, y + sindf(angle) * 5.0f, z + dz);
        Hu3DModelRotSet(gameModeOverworld_RaftModel[0], sindf(angle / 2.0f) * 3.0f, 0.0f, 0.0f);
        angle += 20.0f;
    }
    while (1) {
        HuPrcVSleep();
    }
}

// Toad, who stands in front.
void gameModeOverworld_KinopioMain(void) {
    s32 model;
    Vec3f pos;

    model = LoadFormFile(0x7000A, 0x202B9);
    Hu3DMotionAttrChange(model, 2, 2);
    Hu3DModelCameraSet(model, 1);

    pos.x = 291.0f;
    pos.y = 0.0f;
    pos.z = 2234.0f;
    
    Hu3DModelPosSet(model, pos.x, pos.y, pos.z);
    Hu3DModelScaleSet(model, 3.0f, 3.0f, 3.0f);
    Hu3DModelRotSet(model, 0.0f, 45.0f, 0.0f);
    omAddPrcObj(gameModeOverworld_MenuMain, 0x3F00, 0x1000, 0);
    Hu3DModelObjGroupGet(model, "c100_1-atama")->rot.x = -20.0f;
    while (1) {
        HuPrcVSleep();
    }
}

extern u8 gameModeOverworld_PadNo;
extern s16 gameModeOverworld_MesWin;
void MBSaveBoardRead(void);
void SLLoadIsland(void);
s16 MBSaveWinPadSet(s16 win);
void island_FlagSet(s32 flag);
void island_FlagClear(s32 flag);
void HuWinStyledTPLvlSet(s32 win, s32 alpha);
void gameModeOverworld_WinClose(s16 arg0);
void gameModeOverworld_PipeSeMain(void);
void gameModeOverworld_CursorMain(void);
void gameModeOverworld_CameraMove(CameraKey *keys, f32 speed);

// Process of the messages and of the choice of a place.
void gameModeOverworld_MenuMain(void) {
    s16 lastPlace;
    s16 pipeMesF = 0;
    s16 win;
    s16 pipeWin;
    s16 i;
    s16 place;
    s16 choice;
    u8 firstChoice;

    HuWinPauseF = 0;
    win = HuWinStyledCreate(70, 194, 2);
    gameModeOverworld_MesWin = win;
    gameModeOverworld_PadNo = GwPlayer[0].port = MBSaveWinPadSet(win);
    pipeWin = HuWinStyledCreate(70, 190, 5);
    MBSaveWinPadSet(pipeWin);
    HuWinMesColSet(win, 1);
    HuWinMesColSet(pipeWin, 1);
    if (gameModeOverworld_StarStealF == 0) {
        if (gameModeOverworld_StarStolenF == 0 || gameModeOverworld_EternalStarF != 0) {
            if (_CheckFlag(FLAG_VILLAGE_GREETING) == 0) {
                SetBoardFeatureFlag(FLAG_VILLAGE_GREETING);
                LoadStringIntoWindow(win, (void *) 150, -1, -1);
            } else {
                LoadStringIntoWindow(win, (void *) 151, -1, -1);
            }
        } else {
            LoadStringIntoWindow(win, (void *) 151, -1, -1);
        }
    } else {
        LoadStringIntoWindow(win, (void *) 159, -1, -1);
    }
    HuWinStyledTPLvlSet(win, 192);
    HuWinStyledTPLvlSet(pipeWin, 192);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuWinStyledOpen(win, 1);
    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    omAddPrcObj(gameModeOverworld_CursorMain, 0x3F00, 0x800, 0);
    HuPrcVSleep();
    HuWinPauseF = 1;
    gameModeOverworld_RaftLeaveF = 0;
    lastPlace = gameModeOverworld_SelPlace;
    while (1) {
        HuPrcVSleep();
        if (gameModeOverworld_Mode == 2) {
            break;
        }
        place = gameModeOverworld_SelPlace;
        if (place != lastPlace) {
            lastPlace = place;
            HuWinMesClear(win);
            switch (place) {
            case 0:
                LoadStringIntoWindow(win, (void *) 152, -1, -1);
                pipeMesF = 1;
                break;
            case 1:
                LoadStringIntoWindow(win, (void *) 156, -1, -1);
                break;
            case 2:
                LoadStringIntoWindow(win, (void *) 157, -1, -1);
                break;
            case 3:
                LoadStringIntoWindow(win, (void *) 158, -1, -1);
                break;
            case 4:
                LoadStringIntoWindow(win, (void *) 155, -1, -1);
                break;
            case 5:
                LoadStringIntoWindow(win, (void *) 160, -1, -1);
                break;
            }
        }
        if (gameModeOverworld_Mode == 1 && (ContBtnTrg[gameModeOverworld_PadNo] & 0x8000) && gameModeOverworld_CursorMoveF == 0) {
            PlaySound(246);
            switch (gameModeOverworld_SelPlace) {
                case 0:
                    if (pipeMesF == 0) {
                        HuWinMesClear(win);
                        LoadStringIntoWindow(win, (void *) 152, -1, -1);
                        pipeMesF = 1;
                        break;
                    }
                    gameModeOverworld_Mode = 3;
                    // Adventure mode.
                    gameModeOverworld_NextOvl = 106;
                    HuWinPauseF = 0;
                    HuWinStyledClose(win, 1);
                    HuWinMesClear(pipeWin);
                    if (_CheckFlag(FLAG_BOARD_SAVE_EXISTS) == 0) {
                        LoadStringIntoWindow(pipeWin, (void *) 153, -1, -1);
                        firstChoice = _CheckFlag(FLAG_RULES_HEARD) == 0;
                    } else {
                        LoadStringIntoWindow(pipeWin, (void *) 154, -1, -1);
                        firstChoice = 0;
                    }
                    while (HuWinStatGet(pipeWin) != 0) {
                        HuPrcVSleep();
                    }
                    HuWinStyledOpen(pipeWin, 1);
                    choice = HuWinChoiceWait(pipeWin, firstChoice, 0);
                    HuWinPauseF = 1;
                    if (choice == -1) {
                        HuWinStyledClose(pipeWin, 1);
                        HuWinStyledOpen(win, 1);
                        HuWinMesClear(win);
                        LoadStringIntoWindow(win, (void *) 152, -1, -1);
                        gameModeOverworld_Mode = 1;
                        break;
                    }
                    if (_CheckFlag(FLAG_BOARD_SAVE_EXISTS) == 0) {
                        if (choice == 0) {
                            ClearBoardFeatureFlag(FLAG_BOARD_SAVED);
                            gameModeOverworld_NextOvlEvt = 0;
                        } else {
                            gameModeOverworld_NextOvlEvt = 1;
                        }
                    } else {
                        switch (choice) {
                            case 0:
                                gameModeOverworld_NextOvlEvt = 2;
                                MBSaveBoardRead();
                                SetBoardFeatureFlag(FLAG_BOARD_SAVED);
                                break;
                            case 1:
                                ClearBoardFeatureFlag(FLAG_BOARD_SAVED);
                                gameModeOverworld_NextOvlEvt = 0;
                                break;
                            case 2:
                                gameModeOverworld_NextOvlEvt = 1;
                                break;
                        }
                    }
                    HuWinStyledKill(win);
                    gameModeOverworld_WinClose(pipeWin);
                    gameModeOverworld_Mode = 2;
                    Hu3DBGColorSet(0, 0, 0);
                    omAddPrcObj(gameModeOverworld_PipeSeMain, 0x3F00, 0x800, 0);
                    gameModeOverworld_CameraMove(gameModeOverworld_PipeCameraKey, 150.0f);
                    gameModeOverworld_Mode = 4;
                    break;
                case 1:
                    gameModeOverworld_Mode = 2;
                    // Mushroom Bank.
                    gameModeOverworld_NextOvl = 109;
                    gameModeOverworld_WinClose(win);
                    gameModeOverworld_CameraMove(gameModeOverworld_BankCameraKey, 150.0f);
                    Hu3DMotionAttrChange(gameModeOverworld_SelPlaceModel[gameModeOverworld_SelPlace], 1, 0);
                    gameModeOverworld_Mode = 4;
                    for (i = 0; i < 25; i++) {
                        HuPrcVSleep();
                        Hu3DModelScaleSet(gameModeOverworld_SelPlaceModel[gameModeOverworld_SelPlace], 1.0f + i * 0.1f, 1.0f + i * 0.1f, 1.0f + i * 0.1f);
                    }
                    break;
                case 2:
                    gameModeOverworld_Mode = 2;
                    // Mini-Game House.
                    gameModeOverworld_NextOvl = 107;
                    gameModeOverworld_WinClose(win);
                    gameModeOverworld_CameraMove(gameModeOverworld_MgHouseCameraKey, 150.0f);
                    Hu3DMotionAttrChange(gameModeOverworld_SelPlaceModel[gameModeOverworld_SelPlace], 1, 0);
                    HuPrcVSleep();
                    gameModeOverworld_Mode = 4;
                    for (i = 0; i < 25; i++) {
                        HuPrcVSleep();
                        Hu3DModelScaleSet(gameModeOverworld_SelPlaceModel[gameModeOverworld_SelPlace], 1.0f + i * 0.1f, 1.0f + i * 0.1f, 1.0f + i * 0.1f);
                    }
                    break;
                case 3:
                    gameModeOverworld_Mode = 2;
                    // Option House.
                    gameModeOverworld_NextOvl = 110;
                    gameModeOverworld_WinClose(win);
                    gameModeOverworld_CameraMove(gameModeOverworld_OptionCameraKey, 150.0f);
                    Hu3DMotionAttrChange(gameModeOverworld_SelPlaceModel[gameModeOverworld_SelPlace], 1, 0);
                    gameModeOverworld_Mode = 4;
                    for (i = 0; i < 25; i++) {
                        HuPrcVSleep();
                        Hu3DModelScaleSet(gameModeOverworld_SelPlaceModel[gameModeOverworld_SelPlace], 1.0f + i * 0.1f, 1.0f + i * 0.1f, 1.0f + i * 0.1f);
                    }
                    break;
                case 4:
                    gameModeOverworld_Mode = 2;
                    // Mushroom Shop.
                    gameModeOverworld_NextOvl = 108;
                    gameModeOverworld_WinClose(win);
                    gameModeOverworld_CameraMove(gameModeOverworld_ShopCameraKey, 150.0f);
                    Hu3DMotionAttrChange(gameModeOverworld_SelPlaceModel[gameModeOverworld_SelPlace], 1, 0);
                    gameModeOverworld_Mode = 4;
                    for (i = 0; i < 25; i++) {
                        HuPrcVSleep();
                        Hu3DModelScaleSet(gameModeOverworld_SelPlaceModel[gameModeOverworld_SelPlace], 1.0f + i * 0.1f, 1.0f + i * 0.1f, 1.0f + i * 0.1f);
                    }
                    break;
                case 5:
                    gameModeOverworld_Mode = 3;
                    // Mini-Game Island.
                    gameModeOverworld_NextOvl = 114;
                    HuWinPauseF = 0;
                    HuWinStyledClose(win, 1);
                    HuWinMesClear(win);
                    if (island_FlagCheck(0) == 0) {
                        LoadStringIntoWindow(win, (void *) 161, -1, -1);
                    } else {
                        LoadStringIntoWindow(win, (void *) 162, -1, -1);
                    }
                    firstChoice = 0;
                    while (HuWinStatGet(win) != 0) {
                        HuPrcVSleep();
                    }
                    HuWinStyledOpen(win, 1);
                    choice = HuWinChoiceWait(win, firstChoice, 0);
                    HuWinPauseF = 1;
                    island_FlagClear(1);
                    if (choice == -1 || (island_FlagCheck(0) == 0 && choice == 1)) {
                        HuWinStyledClose(win, 1);
                        HuWinMesClear(win);
                        LoadStringIntoWindow(win, (void *) 160, -1, -1);
                        HuWinStyledOpen(win, 1);
                        gameModeOverworld_Mode = 1;
                        break;
                    }
                    gameModeOverworld_Mode = 2;
                    GwSystem.curBoardIndex = 10;
                    if (island_FlagCheck(0) != 0 && choice == 0) {
                        SLLoadIsland();
                        island_FlagSet(1);
                    }
                    gameModeOverworld_WinClose(win);
                    gameModeOverworld_RaftLeaveF = 1;
                    gameModeOverworld_CameraMove(gameModeOverworld_RaftCameraKey, 75.0f);
                    while (1) {
                        HuPrcVSleep();
                    }
                    break;
            }
        }
    }
    while (1) {
        HuPrcVSleep();
    }
}

void gameModeOverworld_WinClose(s16 win) {
    HuWinStyledClose(win, 1);
    HuWinStyledKill(win);
}

// Plays the sound of the Warp Pipe after a moment.
void gameModeOverworld_PipeSeMain(void) {
    HuPrcSleep(0x37);
    PlaySound(0);
    while (1) {
        HuPrcVSleep(); 
    }
}

s32 gameModeOverworld_StickXGet(u8 arg0);
s32 gameModeOverworld_StickYGet(u8 arg0);

// Process of the hand. It goes to the place that lies best in the direction of the stick.
void gameModeOverworld_CursorMain(void) {
    Vec pos;
    Vec2f screen;
    f32 dirX[6];
    f32 dirY[6];
    s32 sprite;
    s16 i;
    s16 place;
    s16 nearest;
    f32 x;
    f32 y;
    f32 stickX;
    f32 stickY;
    f32 best;
    f32 dx;
    f32 dy;
    f32 dist;

    nearest = 0;
    sprite = InitEspriteSlot((s16) InitSprite(0x90023), 0, 1);
    espPriSet(sprite, 15000);
    place = gameModeOverworld_SelPlace;
    pos.x = gameModeOverworld_PlaceTbl[place + 1].pos.x;
    pos.y = gameModeOverworld_PlaceTbl[place + 1].pos.y + 200.0f;
    pos.z = gameModeOverworld_PlaceTbl[place + 1].pos.z;
    Convert3DTo2D(0, &pos, &screen);
    x = screen.x;
    y = screen.y;
    SetBasicSpritePos((u16) sprite, x, y);
    SetBasicSpriteSize(sprite, 0.0f, 0.0f);
    for (i = 0; i < 11; i++) {
        HuPrcVSleep();
        dx = i / 10.0f;
        SetBasicSpriteSize(sprite, dx, dx);
    }
    gameModeOverworld_Mode = 1;
    gameModeOverworld_CursorOnF = 1;
    for (i = 0; i < 6; i++) {
        dirX[i] = dirY[i] = 0.0f;
    }
    while (1) {
        HuPrcVSleep();
        if (gameModeOverworld_Mode == 2) {
            break;
        }
        if (gameModeOverworld_StarStealF == 0 && ((s16) ((s16) gameModeOverworld_StickXGet(gameModeOverworld_PadNo) / 10) != 0 || (s16) ((s16) gameModeOverworld_StickYGet(gameModeOverworld_PadNo) / 10) != 0) && gameModeOverworld_Mode != 3) {
            for (i = 0; i < 6; i++) {
                if (place != i) {
                    pos.x = gameModeOverworld_PlaceTbl[i + 1].pos.x;
                    pos.y = gameModeOverworld_PlaceTbl[i + 1].pos.y + 100.0f;
                    pos.z = gameModeOverworld_PlaceTbl[i + 1].pos.z;
                    Convert3DTo2D(0, &pos, &screen);
                    dx = x - screen.x;
                    dy = y - screen.y;
                    dist = kmc_sqrtf(dx * dx + dy * dy);
                    dirX[i] = dx / dist;
                    dirY[i] = dy / dist;
                }
            }
            stickX = -(s16) gameModeOverworld_StickXGet(gameModeOverworld_PadNo);
            stickY = (s16) gameModeOverworld_StickYGet(gameModeOverworld_PadNo);
            dist = kmc_sqrtf(stickX * stickX + stickY * stickY);
            stickX /= dist;
            stickY /= dist;
            best = 10.0f;
            dx = stickX - dirX[0];
            dy = stickY - dirY[0];
            dist = kmc_sqrtf(dx * dx + dy * dy);
            // The pipe and the raft go first, then the nearest direction of the others.
            if (place != 0 && dist < 0.5f) {
                best = 0.0f;
                nearest = 0;
            } else if (place != 5) {
                dx = stickX - dirX[5];
                dy = stickY - dirY[5];
                if (kmc_sqrtf(dx * dx + dy * dy) < 0.3f) {
                    best = 0.0f;
                    nearest = 5;
                } else {
                    for (i = 1; i < 5; i++) {
                        if (place != i) {
                            dx = stickX - dirX[i];
                            dy = stickY - dirY[i];
                            dist = kmc_sqrtf(dx * dx + dy * dy);
                            if (dist < best) {
                                best = dist;
                                nearest = i;
                            }
                        }
                    }
                }
            } else {
                for (i = 1; i < 6; i++) {
                    if (place != i) {
                        dx = stickX - dirX[i];
                        dy = stickY - dirY[i];
                        dist = kmc_sqrtf(dx * dx + dy * dy);
                        if (dist < best) {
                            best = dist;
                            nearest = i;
                        }
                    }
                }
            }
            if (best < 0.5f) {
                PlaySound(245);
                gameModeOverworld_CursorMoveF = 1;
                place = nearest;
                pos.x = gameModeOverworld_PlaceTbl[place + 1].pos.x;
                pos.y = gameModeOverworld_PlaceTbl[place + 1].pos.y + 100.0f;
                pos.z = gameModeOverworld_PlaceTbl[place + 1].pos.z;
                Convert3DTo2D(0, &pos, &screen);
                for (i = 1; i < 6; i++) {
                    dx = x + (screen.x - x) * (i / 5.0f);
                    dy = y + (screen.y - y) * (i / 5.0f);
                    SetBasicSpritePos((u16) sprite, dx, dy);
                    HuPrcVSleep();
                }
                x = screen.x;
                y = screen.y;
                SetBasicSpritePos((u16) sprite, x, y);
                gameModeOverworld_SelPlace = place;
                gameModeOverworld_CursorMoveF = 0;
                for (i = 0; i < 10; i++) {
                    if ((s16) ((s16) gameModeOverworld_StickXGet(gameModeOverworld_PadNo) / 10) == 0 && (s16) ((s16) gameModeOverworld_StickYGet(gameModeOverworld_PadNo) / 10) == 0) {
                        break;
                    }
                    HuPrcVSleep();
                }
            }
        }
    }
    gameModeOverworld_CursorOnF = 0;
    for (i = 10; i >= 0; i--) {
        HuPrcVSleep();
        dx = i * 0.1f;
        SetBasicSpriteSize(sprite, dx, dx);
    }
    while (1) {
        HuPrcVSleep();
    }
}

// Unused in the game: older version of ExitWatch.
void gameModeOverworld_FadeInitUnused(omObjData* obj) {
    obj->model[0] = -1;
    SetFadeInTypeAndTime(0xFF, 0x10);
    obj->func_ptr = &gameModeOverworld_ExitMainUnused;
}

// Unused in the game.
void gameModeOverworld_ExitMainUnused(void) {
    if (gameModeOverworld_Mode == 4) {
        HuWinAllKill();
        if (gameModeOverworld_NextOvl == -1) {
            omOvlReturnEx(1);
            return;
        }
        omOvlCallEx(gameModeOverworld_NextOvl, gameModeOverworld_NextOvlEvt, 0x11);
    }
}

// The control pad counts as a stick that is pushed to the end.
s32 gameModeOverworld_StickXGet(u8 padNo) {
    if ((ContBtn[padNo] & 0x300) == 0) {
        return ContStkX[padNo];
    }
    
    if ((ContBtn[padNo] & 0x200) != 0) {
        return -0x50;
    } else {
        return -((ContBtn[padNo] & 0x100) != 0) & 0x50;
    }
}

s32 gameModeOverworld_StickYGet(u8 padNo) {
    if ((ContBtn[padNo] & 0xC00) == 0) {
        return ContStkY[padNo];
    }
    
    if ((ContBtn[padNo] & 0x800) != 0) {
        return 0x50;
    } else {
        return -((ContBtn[padNo] & 0x400) != 0) & -0x50;
    }
}

// Sets both cameras from their centre, rotation and distance.
void gameModeOverworld_OutView(omObjData *obj) {
    Vec3f pos;
    Vec3f at;
    Vec3f up;
    f32 rotX;
    f32 rotY;

    rotX = CRot.x;
    rotY = CRot.y;
    pos.x = Center.x + sindf(rotY) * cosdf(rotX) * CZoom;
    pos.y = Center.y + -sindf(rotX) * CZoom;
    pos.z = Center.z + cosdf(rotY) * cosdf(rotX) * CZoom;
    at.x = Center.x;
    at.y = Center.y;
    at.z = Center.z;
    up.x = sindf(rotY) * sindf(rotX);
    up.y = cosdf(rotX);
    up.z = cosdf(rotY) * sindf(rotX);
    Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
    Hu3DCamUpdateMtx(0);

    rotX = gameModeOverworld_SubCRot.x;
    rotY = gameModeOverworld_SubCRot.y;
    pos.x = gameModeOverworld_SubCenter.x + sindf(rotY) * cosdf(rotX) * gameModeOverworld_SubCZoom;
    pos.y = gameModeOverworld_SubCenter.y + -sindf(rotX) * gameModeOverworld_SubCZoom;
    pos.z = gameModeOverworld_SubCenter.z + cosdf(rotY) * cosdf(rotX) * gameModeOverworld_SubCZoom;
    at.x = gameModeOverworld_SubCenter.x;
    at.y = gameModeOverworld_SubCenter.y;
    at.z = gameModeOverworld_SubCenter.z;
    up.x = sindf(rotY) * sindf(rotX);
    up.y = cosdf(rotX);
    up.z = cosdf(rotY) * sindf(rotX);
    Hu3DCamSetPositionOrientation(1, &pos, &at, &up);
    Hu3DCamUpdateMtx(1);
}

void gameModeOverworld_ExitWatch(omObjData* obj) {
    if ((gameModeOverworld_Mode == 4) || (gameModeOverworld_ExitF != 0) || (omSysExitReq != 0)) {
        InitFadeOut(0, 0x14);
        obj->func_ptr = &gameModeOverworld_ExitMain;
        if (gameModeOverworld_StarStealF == 0) {
            HuAudSeqFadeOut(0x28);
        }
    }
}

// Frees everything and goes on when the fade is over.
void gameModeOverworld_ExitMain(void) {
    if (WipeStatGet() == 0) {
        HuWinAllKill();
        if (gameModeOverworld_NextOvl == -1) {
            omOvlReturnEx(1);
            return;
        }
        omOvlCallEx(gameModeOverworld_NextOvl, gameModeOverworld_NextOvlEvt, 0x11);
    }
}

f32 HuCurveInterp(const f32 *v, const f32 *t, f32 x);

// Moves the camera along the keys with the given speed. A key with zoom 0 ends the list.
void gameModeOverworld_CameraMove(CameraKey *keys, f32 speed) {
    f32 values[4];
    f32 times[4];
    CameraKey *prev = NULL;
    f32 total = 0.0f;
    CameraKey *key;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    s16 time;
    s16 keyNo;

    for (time = 0, key = keys; key->zoom != 0.0f; time++, key = &keys[time]) {
        key->pos.x = sindf(key->rot.y) * cosdf(key->rot.x) * key->zoom + key->center.x;
        key->pos.y = -sindf(key->rot.x) * key->zoom + key->center.y;
        key->pos.z = cosdf(key->rot.y) * cosdf(key->rot.x) * key->zoom + key->center.z;
        if (time > 0) {
            dx = prev->pos.x - key->pos.x;
            dy = prev->pos.y - key->pos.y;
            dz = prev->pos.z - key->pos.z;
            dist = kmc_sqrtf(dx * dx + dy * dy + dz * dz);
            if (dist == 0.0f) {
                dist = speed * 10.0f;
            }
            total += dist / speed;
            key->time = total;
        }
        prev = key;
    }
    total -= 10.0f;
    keyNo = 1;
    for (time = 10; time < total; time++) {
        if (time > keys[keyNo + 1].time) {
            keyNo++;
        }
        times[0] = keys[keyNo - 1].time;
        times[1] = keys[keyNo].time;
        times[2] = keys[keyNo + 1].time;
        times[3] = keys[keyNo + 2].time;
        values[0] = keys[keyNo - 1].center.x;
        values[1] = keys[keyNo].center.x;
        values[2] = keys[keyNo + 1].center.x;
        values[3] = keys[keyNo + 2].center.x;
        Center.x = HuCurveInterp(values, times, time);
        values[0] = keys[keyNo - 1].center.y;
        values[1] = keys[keyNo].center.y;
        values[2] = keys[keyNo + 1].center.y;
        values[3] = keys[keyNo + 2].center.y;
        Center.y = HuCurveInterp(values, times, time);
        values[0] = keys[keyNo - 1].center.z;
        values[1] = keys[keyNo].center.z;
        values[2] = keys[keyNo + 1].center.z;
        values[3] = keys[keyNo + 2].center.z;
        Center.z = HuCurveInterp(values, times, time);
        values[0] = keys[keyNo - 1].rot.x;
        values[1] = keys[keyNo].rot.x;
        values[2] = keys[keyNo + 1].rot.x;
        values[3] = keys[keyNo + 2].rot.x;
        CRot.x = HuCurveInterp(values, times, time);
        values[0] = keys[keyNo - 1].rot.y;
        values[1] = keys[keyNo].rot.y;
        values[2] = keys[keyNo + 1].rot.y;
        values[3] = keys[keyNo + 2].rot.y;
        CRot.y = HuCurveInterp(values, times, time);
        values[0] = keys[keyNo - 1].rot.z;
        values[1] = keys[keyNo].rot.z;
        values[2] = keys[keyNo + 1].rot.z;
        values[3] = keys[keyNo + 2].rot.z;
        CRot.z = HuCurveInterp(values, times, time);
        values[0] = keys[keyNo - 1].zoom;
        values[1] = keys[keyNo].zoom;
        values[2] = keys[keyNo + 1].zoom;
        values[3] = keys[keyNo + 2].zoom;
        CZoom = HuCurveInterp(values, times, time);
        HuPrcVSleep();
    }
    keyNo++;
    CRot.x = keys[keyNo].rot.x;
    CRot.y = keys[keyNo].rot.y;
    CRot.z = keys[keyNo].rot.z;
    CZoom = keys[keyNo].zoom;
    Center.x = keys[keyNo].center.x;
    Center.y = keys[keyNo].center.y;
    Center.z = keys[keyNo].center.z;
    HuWinPauseF = 0;
}

// Process of a butterfly with its shadow: it flutters along its path.
void gameModeOverworld_ButterflyMain(void) {
    s16 index = 0;
    Vec2f *path = HuPrcCurrentGet()->user_data;
    u16 model;
    u16 shadow;
    f32 x;
    f32 z;
    f32 moveX;
    f32 moveZ;
    f32 dist;
    f32 oldX;
    f32 oldZ;
    f32 swayX;
    f32 swayY;
    f32 drawX;
    f32 drawZ;
    f32 dx;
    f32 dz;
    f32 rotY;

    model = LoadFormFile(0x120006, 665);
    Hu3DModelCameraSet(model, 1);
    Hu3DModelScaleSet(model, 0.8f, 0.8f, 0.8f);
    Hu3DMotionAttrChange(model, 2, 2);
    HmfModelData[(s16) model].motionSpeed = 2.0f;
    shadow = LoadFormFile(6, 665);
    Hu3DModelScaleSet(shadow, 0.5f, 0.5f, 0.5f);
    Hu3DModelCameraSet(shadow, 1);
    x = path[0].x;
    z = path[0].y;
    oldZ = 0.0f;
    swayX = rand8();
    oldX = 0.0f;
    swayY = rand8();
    while (1) {
        moveX = path[index + 1].x - x;
        moveZ = path[index + 1].y - z;
        dist = kmc_sqrtf(moveX * moveX + moveZ * moveZ);
        moveX = moveX / dist * 3.0f;
        moveZ = moveZ / dist * 3.0f;
        while (1) {
            x += moveX;
            z += moveZ;
            drawX = x + sindf(swayX) * 20.0f;
            drawZ = z + cosdf(swayX) * 20.0f;
            Hu3DModelPosSet(model, drawX, sindf(swayY) * 20.0f + 100.0f, drawZ);
            Hu3DModelPosSet(shadow, drawX, 0.0f, drawZ);
            dx = x - path[index + 1].x;
            dz = z - path[index + 1].y;
            dist = kmc_sqrtf(dx * dx + dz * dz);
            if (dist <= 3.0f) {
                break;
            }
            if ((oldX != drawX) | (oldZ != drawZ)) {
                rotY = atan2df(oldX - drawX, oldZ - drawZ);
            }
            Hu3DModelRotSet(model, 0.0f, rotY, 0.0f);
            oldX = drawX;
            oldZ = drawZ;
            swayX += 5.0f;
            swayY += 10.0f;
            HuPrcVSleep();
        }
        // The do { } while (0) does nothing; the compiler gives other registers without it.
        do {
            index++;
            if (path[index + 1].x == 0.0f) {
                if (path[index + 1].y == 0.0f) {
                    // The do { } while (0) does nothing; the compiler gives other registers without it.
                    do {
                        index = 0;
                    } while (0);
                }
            }
        } while (0);
    }
}

// Process of a fish: it swims along its path in bursts, then turns round.
void gameModeOverworld_FishMain(void) {
    f32 oldZ = 0.0f;
    Vec2f *path = HuPrcCurrentGet()->user_data;
    Vec2f *target;
    s16 model;
    s16 index;
    s16 direction;
    f32 oldX;
    f32 x;
    f32 z;
    f32 time;
    f32 rate;
    f32 speed;
    f32 moveX;
    f32 moveZ;
    f32 dist;
    f32 dx;
    f32 dz;
    f32 tx;
    f32 tz;
    // Original quirk: rot has no value yet when the first step moves by nothing.
    f32 rotY;

    model = LoadFormFile(0x90022, 665);
    Hu3DModelCameraSet(model, 1);
    Hu3DMotionAttrChange(model, 2, 2);
    index = gameModeOverworld_FishStartTbl[gameModeOverworld_FishNum * 2];
    direction = gameModeOverworld_FishStartTbl[gameModeOverworld_FishNum * 2 + 1];
    gameModeOverworld_FishNum++;
    x = path[index].x;
    z = path[index].y;
    // The three do { } while (0) do nothing; the compiler gives oldX and oldZ other registers with fewer of them.
    do {
        do {
            // The do { } while (0) does nothing; the compiler gives other registers without it.
            do {
                oldX = oldZ;
            } while (0);
        } while (0);
    } while (0);
    time = (rand8() * 45) >> 6;
    rate = 15.0f;
    speed = rand8() * 21.0f / 256.0f + 9.0f;
    while (1) {
        rand8();
        target = (Vec2f *) ((index + direction) * 8 + (s32) path);
        rand8();
        tz = target->y;
        tx = target->x;
        moveX = tx - x;
        moveZ = tz - z;
        dist = kmc_sqrtf(moveX * moveX + moveZ * moveZ);
        moveX /= dist;
        moveZ /= dist;
        while (1) {
            x += moveX * (sindf(time) * speed + 10.0f);
            z += moveZ * (sindf(time) * speed + 10.0f);
            Hu3DModelPosSet(model, x, -300.0f, z);
            dx = x - path[index + direction].x;
            dz = z - path[index + direction].y;
            if (kmc_sqrtf(dx * dx + dz * dz) <= 40.0f) {
                break;
            }
            // The do { } while (0) does nothing; the compiler gives other registers without it.
            do {
                if ((oldX != x) | (oldZ != z)) {
                    rotY = atan2df(oldX - x, oldZ - z);
                }
            } while (0);
            Hu3DModelRotSet(model, 0.0f, rotY + 180.0f, 0.0f);
            oldX = x;
            oldZ = z;
            time += rate;
            // The do { } while (0) does nothing; the compiler gives other registers without it.
            do {
                if (time == 90.0f) {
                    speed *= 0.5f;
                    rate = 5.0f;
                    HmfModelData[model].motionSpeed = 1.0f;
                }
            } while (0);
            if (time >= 180.0f) {
                rate = 15.0f;
                time = 0.0f;
                speed = rand8() * 21.0f / 256.0f + 9.0f;
                HmfModelData[model].motionSpeed = 5.0f;
            }
            HuPrcVSleep();
        }
        index += direction;
        if (index == 0 || (path[index + direction].x == 0.0f && path[index + direction].y == 0.0f)) {
            direction = -direction;
        }
    }
}
