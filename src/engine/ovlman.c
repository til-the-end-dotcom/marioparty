// The table of all overlays, reading of models and motions, random numbers, and the cameras of an overlay.
// Mario Party 2: util.c, 19A30.c.

#include "common.h"
#include "engine/ovlman.h"

/* TODO: set .bss here. */
// s32 omOutViewData;
// s16 gNumOfControllers;

u8 PadNumAllocCnt = 0;

// rom, start in ram, code, data with constants, variables without a value
#define OVERLAY(name) \
    { name##_ROM_START, name##_ROM_END, name##_VRAM, name##_TEXT_START, name##_TEXT_END, \
      name##_DATA_START, name##_RODATA_END, name##_BSS_START, name##_BSS_END }
// an overlay without content, it has the place of another one
#define OVERLAY_EMPTY(name) \
    { name##_ROM_START, name##_ROM_START, name##_VRAM, name##_VRAM, name##_VRAM, \
      name##_VRAM, name##_VRAM, name##_VRAM, name##_VRAM }

OverlayInfo overlay_table[] = {
    OVERLAY(MemoryMatch), // 0x00
    OVERLAY(ChanceTime), // 0x01
    OVERLAY(SlotMachine), // 0x02
    OVERLAY(BuriedTreasure), // 0x03
    OVERLAY(TreasureDivers), // 0x04
    OVERLAY(ShellGame), // 0x05
    OVERLAY(UnusedMinigame0), // 0x06
    OVERLAY(HotBobOmb), // 0x07
    OVERLAY(UnusedMinigame1), // 0x08
    OVERLAY(PipeMaze), // 0x09
    OVERLAY(GhostGuess), // 0x0A
    OVERLAY(MusicalMushroom), // 0x0B
    OVERLAY(PedalPower), // 0x0C
    OVERLAY(CrazyCutter), // 0x0D
    OVERLAY(FaceLift), // 0x0E
    OVERLAY(WhackAPlant), // 0x0F
    OVERLAY(BashNCash), // 0x10
    OVERLAY(BowlOver), // 0x11
    OVERLAY(GroundPound), // 0x12
    OVERLAY(BalloonBurst), // 0x13
    OVERLAY(CoinBlockBlitz), // 0x14
    OVERLAY(CoinBlockBash), // 0x15
    OVERLAY(SkateBoardSkamper), // 0x16
    OVERLAY(BoxMountainMayhem), // 0x17
    OVERLAY(PlatformPeril), // 0x18
    OVERLAY(TeeteringTowers), // 0x19
    OVERLAY(MushroomMixup), // 0x1A
    OVERLAY(HammerDrop), // 0x1B
    OVERLAY(GrabBag), // 0x1C
    OVERLAY(BobsledRun), // 0x1D
    OVERLAY(BumperBalls), // 0x1E
    OVERLAY(TightropeTreachery), // 0x1F
    OVERLAY(KnockBlockTower), // 0x20
    OVERLAY(TipsyTourney), // 0x21
    OVERLAY(BombsAway), // 0x22
    OVERLAY(CraneGame), // 0x23
    OVERLAY(FlowerShower), // 0x24
    OVERLAY(SlotCarDerby), // 0x25
    OVERLAY(MarioBandstand), // 0x26
    OVERLAY(DesertDash), // 0x27
    OVERLAY(ShyGuySays), // 0x28
    OVERLAY(LimboDance), // 0x29
    OVERLAY(Bombsketball), // 0x2A
    OVERLAY(CastAways), // 0x2B
    OVERLAY(KeyPaWay), // 0x2C
    OVERLAY(RunningOfTheBulb), // 0x2D
    OVERLAY(HotRopeJump), // 0x2E
    OVERLAY(HandcarHavoc), // 0x2F
    OVERLAY(DeepSeaDivers), // 0x30
    OVERLAY(PiranhasPursuit), // 0x31
    OVERLAY(TugOWar), // 0x32
    OVERLAY(PaddleBattle), // 0x33
    OVERLAY(BumperBallMaze), // 0x34
    OVERLAY(BoardStart), // 0x35
    OVERLAY(DKsJungleAdventure), // 0x36
    OVERLAY(PeachsBirthdayCake), // 0x37
    OVERLAY(YoshisTropicalIsland), // 0x38
    OVERLAY(WariosBattleCanyon), // 0x39
    OVERLAY(LuigisEngineRoom), // 0x3A
    OVERLAY(MariosRainbowCastle), // 0x3B
    OVERLAY(BowsersMagmaMountain), // 0x3C
    OVERLAY(EternalStar), // 0x3D
    OVERLAY(FirstMap), // 0x3E
    OVERLAY(Last5Turns), // 0x3F
    OVERLAY(ResultsScene), // 0x40
    OVERLAY(YoshisTropicalIslandEndingScene), // 0x41
    OVERLAY(UnknownEndGameBonuses0), // 0x42
    OVERLAY(UnknownEndGameBonuses1), // 0x43
    OVERLAY(UnknownStarPurchaseScene0), // 0x44
    OVERLAY(UnknownBowserScene0), // 0x45
    OVERLAY(BowserSpaceEvent), // 0x46
    OVERLAY(WhompTollDKBoard), // 0x47
    OVERLAY(BowserVisitDKBoard), // 0x48
    OVERLAY(BowserVisitPeachBoard), // 0x49
    OVERLAY(GoombaCoinStealPeachBoard), // 0x4A
    OVERLAY(FlowerLotteryPeachBoard), // 0x4B
    OVERLAY(PiranhaPlantStarStealPeachBoard), // 0x4C
    OVERLAY(ThwompTollYoshiBoard), // 0x4D
    OVERLAY(BowserToadSwapPlacesYoshiBoard), // 0x4E
    OVERLAY(BowserVisitYoshiBoard), // 0x4F
    OVERLAY(LoadCannonWarioBoard), // 0x50
    OVERLAY(ChangeCannonTargetWarioBoard), // 0x51
    OVERLAY(FlyGuyWarioBoard), // 0x52
    OVERLAY(BowserVisitWarioBoard), // 0x53
    OVERLAY(BowserVisitLuigiBoard), // 0x54
    OVERLAY(MoveDoorsLuigiBoard), // 0x55
    OVERLAY(BowserToadSwapPlacesMarioBoard), // 0x56
    OVERLAY(name_57), // 0x57
    OVERLAY_EMPTY(BowserVisitMagmaMountain), // 0x58
    OVERLAY(BowserVisitMagmaMountain), // 0x59
    OVERLAY(ShortcutRouletteMagmaMountain), // 0x5A
    OVERLAY(BowservisitMagmaMountain), // 0x5B
    OVERLAY(HappeningSpaceEternalStar), // 0x5C
    OVERLAY(BowserVisitEternalStar), // 0x5D
    OVERLAY(StarVisitEternalStar), // 0x5E
    OVERLAY(KoopaVisitEternalStar), // 0x5F
    OVERLAY(KoopaStartBonus), // 0x60
    OVERLAY(OpeningScene), // 0x61
    OVERLAY(BoardIntro), // 0x62
    OVERLAY(StaffScene), // 0x63
    OVERLAY(ResultsEternalStar2), // 0x64
    OVERLAY(UnknownBooStealScene), // 0x65
    OVERLAY(LogosSequence), // 0x66
    OVERLAY(LogosSequenceCopy), // 0x67
    OVERLAY(SaveDataCorrupted), // 0x68
    OVERLAY(GameModeOverworld), // 0x69
    OVERLAY(AdventureModeSetup), // 0x6A
    OVERLAY(MinigameHouse), // 0x6B
    OVERLAY(MushroomShop), // 0x6C
    OVERLAY(MushroomBank), // 0x6D
    OVERLAY(OptionsHouse), // 0x6E
    OVERLAY(MinigameInstructions), // 0x6F
    OVERLAY(TestingRoom), // 0x70
    OVERLAY(MinigameIslandOverworld), // 0x71
    OVERLAY(MinigameIslandMap1), // 0x72
    OVERLAY(MinigameIslandMap2), // 0x73
    OVERLAY(MinigameIslandMap3), // 0x74
    OVERLAY(MinigameIslandMap4), // 0x75
    OVERLAY(MinigameIslandMap5), // 0x76
    OVERLAY(MinigameIslandFinish), // 0x77
    OVERLAY(MinigameIslandStart), // 0x78
    OVERLAY(MinigameIslandMenu), // 0x79
    OVERLAY(DebugRandomPlay), // 0x7A
    OVERLAY(MinigameStadiumMinigameResultsScreen), // 0x7B
    OVERLAY(UnknownResultsScreen), // 0x7C
    OVERLAY(MinigameIslandMISS), // 0x7D
    OVERLAY(DebugSequentialPlay), // 0x7E
    OVERLAY(MinigameStadiumStart), // 0x7F
    OVERLAY(MinigameStadiumResults), // 0x80
    OVERLAY(PressStartScreen), // 0x81
    OVERLAY(MiniGameStadiumStartCopy), // 0x82
    OVERLAY(DebugMinigameMenu) // 0x83
};

Vec3f HuViewportScaleTbl[] = {
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
    { 0.0f, 0.0f, 0.0f }
};

Vec3f HuViewportTransTbl[] = {
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
    { 0.0f, 0.0f, 0.0f }
};

Vec4f HuScissorTbl[] = {
    { 0.0f, 0.0f, 320.0f, 240.0f },
    { 0.0f, 0.0f, 320.0f, 240.0f },
    { 0.0f, 0.0f, 320.0f, 240.0f },
    { 0.0f, 0.0f, 320.0f, 240.0f },
    { 0.0f, 0.0f, 320.0f, 240.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f }
};

u32 rnd_seed = 0xD9ED;
// Unused in the game: this, and the three tables below with the size, middle and edges of the picture for four cameras.
s32 D_800C2FF8[2] = { 0, 0 };
u8 omCameraNum = 0;
u8 omCameraViewNum = 0;

Vec3f D_800C3004[] = {
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f }
};

Vec3f D_800C3034[] = {
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f }
};

Vec4f D_800C3064[] = {
    { 0.0f, 0.0f, 320.0f, 240.0f },
    { 0.0f, 0.0f, 320.0f, 240.0f },
    { 0.0f, 0.0f, 320.0f, 240.0f },
    { 0.0f, 0.0f, 320.0f, 240.0f }
};

// Likey different return types for the first 3 functions?
u16 ModelRead(s32 dataNum, s32 attr) {
    return LoadFormBinary(DataRead(dataNum), attr);
}

// Identical to ModelRead.
u16 ModelRead2(s32 dataNum, s32 attr) {
    return LoadFormBinary(DataRead(dataNum), attr);
}

// Identical to ModelRead.
// Mario Party 2: ModelRead3
u16 LoadFormFile(s32 dataNum, s32 attr) {
    return LoadFormBinary(DataRead(dataNum), attr);
}

// Creates a motion from a data file, as a model without its vertices and faces. Used for motion files (see MotionRead).
s16 MotionModelRead(s32 dataNum) {
    return LoadFormBinary(DataRead(dataNum), 0x1D);
}

// Linear congruential random number, 0-255.
u8 rand8(void) {
    rnd_seed = rnd_seed * 0x41C64E6D + 0x3039;
    return (rnd_seed + 1) >> 16;
}

// copies in an overlay and clears bss region.
void OvlLoad(s32 overlayIndex) {
    u8 *rom_start;
    u8 *rom_end;
    u8 *bss_start;
    u8 *bss_end;
    u8* curBssAddr;

    rom_start = overlay_table[overlayIndex].rom_start;
    rom_end = overlay_table[overlayIndex].rom_end;
    bss_start = overlay_table[overlayIndex].bss_start;
    bss_end = overlay_table[overlayIndex].bss_end;

    HuRomDmaCodeRead(rom_start, overlay_table[overlayIndex].ram_start, rom_end - rom_start);

    curBssAddr = bss_start;
    while (bss_start < bss_end) {
        *curBssAddr++ = 0;
        bss_start++;
    }

    PadNumAllocCnt = 0;
}

// Stores and applies a camera's scissor rectangle.
void ScissorSet(u8 camIndex, f32 x1, f32 y1, f32 x2, f32 y2) {
    s8 i;

    i = camIndex;
    HuScissorTbl[camIndex].x = x1;
    HuScissorTbl[camIndex].y = y1;
    HuScissorTbl[camIndex].z = x2;
    HuScissorTbl[camIndex].w = y2;
    CameraScissorSet(i & 0xff, &HuScissorTbl[camIndex]);
}

// Stores and applies a camera's viewport scale and translation.
void ViewportSet(u8 camIndex, f32 scaleX, f32 scaleY, f32 scaleZ, f32 transX, f32 transY, f32 transZ) {
    s8 i;

    i = camIndex;
    HuViewportScaleTbl[camIndex].x = scaleX;
    HuViewportScaleTbl[camIndex].y = scaleY;
    HuViewportScaleTbl[camIndex].z = scaleZ;
    HuViewportTransTbl[camIndex].x = transX;
    HuViewportTransTbl[camIndex].y = transY;
    HuViewportTransTbl[camIndex].z = transZ;
    CameraViewportSet(i & 0xff, &HuViewportScaleTbl[camIndex], &HuViewportTransTbl[camIndex]);
}

// Loads a motion file into the given slot of an object's motion list.
void MotionRead(omObjData* obj, u16 index, s32 dataNum) {
    s16 motion;

    motion = MotionModelRead(dataNum);
    if (motion >= 0) {
        obj->motion[index] = motion;
    }
}

// Hands out controller numbers in order. Returns -1 when all connected controllers are taken. The count restarts when an overlay is loaded.
s8 PadNumAlloc(void) {
    s8 ret;
    if (gNumOfControllers > PadNumAllocCnt) {
        ret = PadNumAllocCnt++;
    } else {
        ret = -1;
    }
    return ret;
}

// Creates a sprite model from a data file, then frees the file.
// Mario Party 2: SprModelRead
u16 ReadImgPackand(s32 dataNum, s32 attr, s32 spriteNo) {
    u16 model;
    void* data;

    data = DataRead(dataNum);
    model = HmfSprModelCreate(data, attr, spriteNo );
    HuMemDirectFree(data);
    return model;
}

// Creates an animation from a data file.
s16 HmfAnimRead(HmfData* model, s32 dataNum, char* name) {
    return HmfAnimCreate(model, DataRead(dataNum), 0, name);
}

// Sets up count cameras and gives the first a 45 degree field of view.
void omCameraInit(s32 count) {
    omCameraNum = count;
    InitCameras(omCameraNum);
    gCameraList->fov = 45.0f;
    omCameraViewNum = 0;
}

// Registers the next camera's drawing callback and returns its index.
s16 omCameraViewAdd(void) {
    s16 camNo;

    camNo = omCameraViewNum;
    Hu3DCamModelHookSet(omCameraViewNum, &Hu3DGridDrawView, &omOutViewDataSingle);
    omCameraViewNum += 1;
    return camNo;
}

// Sets up count cameras, each with a 45 degree field of view.
void omCameraInitMulti(u8 count) {
    s32 i;

    omCameraNum = count;
    InitCameras(omCameraNum);
    for (i = 0; i < omCameraNum; i++) {
        gCameraList[i].fov = 45.0f;
    }
    omCameraViewNum = 0;
}

// Registers drawing callbacks for count cameras and returns the camera count used.
u8 omCameraViewAddMulti(s32 count) {
    s32 noHigh;
    s32 i;

    for (i = 0; i < count; i++) {
        noHigh = i << 0x10;
        Hu3DCamModelHookSet(noHigh >> 0x10, &Hu3DGridDrawView, (i * 0x6) + &omOutViewData);
        omCameraViewNum += 1;
    }

    return omCameraViewNum;
}
