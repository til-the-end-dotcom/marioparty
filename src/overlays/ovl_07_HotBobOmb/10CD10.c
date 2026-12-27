// Hot Bob-omb, a minigame for four players: the start, the stage and the random numbers. The players throw a Bob-omb to each other until it explodes.
// The one who holds it then loses up to 15 coins, and the others get 5 each. Mario Party 2 has it as ovl_0D_HotBobOmb, much rewritten.
#include "common.h"
#include "HotBobOmb.h"

s32 hotBobOmb_RandSeed = 0xA6B99CD;
s32 D_800F9D34_HotBobOmb[3] = { 0 };
s32 hotBobOmb_BombState = 0; // 0: falls to the first player, 1: in the game, 2: swells up, 3: exploded

BombPlayer hotBobOmb_PlayerPlaces[] = { // place of each player and of the bomb in his hands
    { 0.0f, -230.0f, 0, -230.0f, 45.0f, 1.0f, -180.0f, 30.0f, -180.0f },
    { 1.0f, 230.0f, 0, -230.0f, 315.0f, 1.0f, 180.0f, 30.0f, -180.0f },
    { 2.0f, 230.0f, 0, 230.0f, 225.0f, 1.0f, 180.0f, 30.0f, 180.0f },
    { 3.0f, -230.0f, 0, 230.0f, 135.0f, 1.0f, -180.0f, 30.0f, 180.0f },
};

BombPlayerData hotBobOmb_PlacesDK[] = { // the places for each character
    {
        0, 0xC3648000, 0, 0xC3738000, 0x42340000,
        { 63, 128, 0, 0, 195, 52, 0, 0, 65, 240, 0, 0, 195, 52, 0, 0 },
    },
    {
        0x3F800000, 0x43508000, 0, 0xC35F8000, 0x439D8000,
        { 63, 128, 0, 0, 67, 52, 0, 0, 65, 240, 0, 0, 195, 52, 0, 0 },
    },
    {
        0x40000000, 0x43618000, 0, 0x43310000, 0x43610000,
        { 63, 128, 0, 0, 67, 52, 0, 0, 65, 240, 0, 0, 67, 52, 0, 0 },
    },
    {
        0x40400000, 0xC3540000, 0, 0x43310000, 0x43070000,
        { 63, 128, 0, 0, 195, 52, 0, 0, 65, 240, 0, 0, 67, 52, 0, 0 },
    },
};

BombPlayerData hotBobOmb_PlacesLuigi[] = {
    {
        0, 0xC3690000, 0, 0xC37D0000, 0x42340000,
        { 63, 128, 0, 0, 195, 52, 0, 0, 65, 32, 0, 0, 195, 52, 0, 0 },
    },
    {
        0x3F800000, 0x43677FFF, 0, 0xC3717FFF, 0x439D8000,
        { 63, 128, 0, 0, 67, 52, 0, 0, 65, 32, 0, 0, 195, 52, 0, 0 },
    },
    {
        0x40000000, 0x43717FFF, 0, 0x434F0000, 0x43610000,
        { 63, 128, 0, 0, 67, 52, 0, 0, 65, 32, 0, 0, 67, 52, 0, 0 },
    },
    {
        0x40400000, 0xC3700000, 0, 0x43520000, 0x43070000,
        { 63, 128, 0, 0, 195, 52, 0, 0, 65, 32, 0, 0, 67, 52, 0, 0 },
    },
};

BombPlayerData hotBobOmb_PlacesWario[] = {
    {
        0, 0xC3677FFF, 0, 0xC3717FFF, 0x42340000,
        { 63, 128, 0, 0, 195, 52, 0, 0, 65, 160, 0, 0, 195, 52, 0, 0 },
    },
    {
        0x3F800000, 0x43677FFF, 0, 0xC37B7FFF, 0x439D8000,
        { 63, 128, 0, 0, 67, 52, 0, 0, 65, 160, 0, 0, 195, 52, 0, 0 },
    },
    {
        0x40000000, 0x437D0000, 0, 0x43558000, 0x43610000,
        { 63, 128, 0, 0, 67, 52, 0, 0, 65, 160, 0, 0, 67, 52, 0, 0 },
    },
    {
        0x40400000, 0xC382C000, 0, 0x43497FFF, 0x43070000,
        { 63, 128, 0, 0, 195, 52, 0, 0, 65, 160, 0, 0, 67, 52, 0, 0 },
    },
};

BombPlayerData hotBobOmb_PlacesPeach[] = {
    {
        0, 0xC35F0000, 0, 0xC3660000, 0x42340000,
        { 63, 128, 0, 0, 195, 52, 0, 0, 66, 112, 0, 0, 195, 52, 0, 0 },
    },
    {
        0x3F800000, 0x43520000, 0, 0xC37A0000, 0x439D8000,
        { 63, 128, 0, 0, 67, 52, 0, 0, 66, 112, 0, 0, 195, 52, 0, 0 },
    },
    {
        0x40000000, 0x434F0000, 0, 0x43340000, 0x43610000,
        { 63, 128, 0, 0, 67, 52, 0, 0, 66, 112, 0, 0, 67, 52, 0, 0 },
    },
    {
        0x40400000, 0xC34BE667, 0, 0x4346E667, 0x43070000,
        { 63, 128, 0, 0, 195, 52, 0, 0, 66, 112, 0, 0, 67, 52, 0, 0 },
    },
};

BombPlayerData hotBobOmb_PlacesMario[] = {
    {
        0, 0xC36A7FFF, 0, 0xC3717FFF, 0x42340000,
        { 63, 128, 0, 0, 195, 52, 0, 0, 66, 72, 0, 0, 195, 52, 0, 0 },
    },
    {
        0x3F800000, 0x43610000, 0, 0xC3717FFF, 0x439D8000,
        { 63, 128, 0, 0, 67, 52, 0, 0, 66, 72, 0, 0, 195, 52, 0, 0 },
    },
    {
        0x40000000, 0x435A8000, 0, 0x43360000, 0x43610000,
        { 63, 128, 0, 0, 67, 52, 0, 0, 66, 72, 0, 0, 67, 52, 0, 0 },
    },
    {
        0x40400000, 0xC3634CCD, 0, 0x43404CCD, 0x43070000,
        { 63, 128, 0, 0, 195, 52, 0, 0, 66, 72, 0, 0, 67, 52, 0, 0 },
    },
};

BombPlayerData hotBobOmb_PlacesYoshi[] = {
    {
        0, 0xC3627FFF, 0, 0xC3717FFF, 0x42340000,
        { 63, 128, 0, 0, 195, 52, 0, 0, 66, 32, 0, 0, 195, 52, 0, 0 },
    },
    {
        0x3F800000, 0x43480000, 0, 0xC382C000, 0x439D8000,
        { 63, 128, 0, 0, 67, 52, 0, 0, 66, 72, 0, 0, 195, 52, 0, 0 },
    },
    {
        0x40000000, 0x434A0000, 0, 0x43400000, 0x43610000,
        { 63, 128, 0, 0, 67, 52, 0, 0, 66, 32, 0, 0, 67, 52, 0, 0 },
    },
    {
        0x40400000, 0xC35A8000, 0, 0x43418000, 0x43070000,
        { 63, 128, 0, 0, 195, 52, 0, 0, 66, 32, 0, 0, 67, 52, 0, 0 },
    },
};

// sounds of the fuse, from the start to the end
s32 hotBobOmb_FuseSounds[] = { 529, 529, 529, 530, 530, 530, 531, 531, 531, 532, 532, 532, 533, 533, 533, 533 };
s32 hotBobOmb_ThrowSound = -1; // the running sound of the throw or the catch
s32 hotBobOmb_FuseSound = -1; // the running sound of the fuse
s32 hotBobOmb_SoundPan = 40; // left and right place of the sounds
s32 hotBobOmb_SoundPans[] = { 40, 88, 96, 32 }; // the same for each player
s32 hotBobOmb_FuseSoundNo = 0;
s32 hotBobOmb_FuseSoundStep = 0; // frames for each of the 15 fuse sounds
s32 hotBobOmb_SoundPanSpeed = 0;
s32 hotBobOmb_ColorTimer = 0; // counts the waves; every third one makes the bomb redder
s32 hotBobOmb_ThrowSoundTimer = 0;
s32 hotBobOmb_ThrowSoundPlayer = -1; // -1: none
s32 hotBobOmb_ExplodeTimer = 0; // counts to 28 after the explosion, not used
s32 hotBobOmb_BombMotionTime = 0; // two for each frame of the motion
s32 hotBobOmb_SwellCount = 0; // waves since the last change, makes them faster and smaller
s32 hotBobOmb_SwellDir = -1; // 1: the bomb grows, -1: it shrinks
s32 hotBobOmb_SwellTimer = 0;
s32 hotBobOmb_SwellState = -1; // -1 until the first waves are over
f32 hotBobOmb_SwellAngle = 0.0f;
f32 hotBobOmb_LastScale = 0.0f; // size of the bomb in the last frame

CameraPathStep hotBobOmb_CameraPath[] = { // the steps of the camera flight
    { 500.0f, -180.0f, 3500.0f, -180.0f, 300.0f, 13.0f, 0.0f, 10.0f, 0 },
    { 500.0f, -180.0f, 3150.0f, -180.0f, 305.0f, 13.0f, 0.0f, 10.0f, 3 },
    { 500.0f, -180.0f, 2800.0f, -180.0f, 310.0f, 13.0f, 0.0f, 10.0f, 0 },
    { 500.0f, -180.0f, 2450.0f, -180.0f, 315.0f, 13.0f, 0.0f, 10.0f, 0 },
    { 500.0f, -180.0f, 2100.0f, -180.0f, 320.0f, 13.0f, 0.0f, 10.0f, 4 },
    { 500.0f, -180.0f, 1750.0f, -180.0f, 320.0f, 13.0f, 0.0f, 10.0f, 0 },
    { 620.0f, -172.0f, 1400.0f, -182.0f, 320.0f, 13.0f, 0.0f, 10.0f, 0 },
    { 740.0f, -164.0f, 1050.0f, -184.0f, 320.0f, 13.0f, 0.0f, 10.0f, 1 },
    { 980.0f, -148.0f, 700.0f, -188.0f, 320.0f, 13.0f, 0.0f, 10.0f, 0 },
    { 1340.0f, -124.0f, 350.0f, -194.0f, 320.0f, 13.0f, 0.0f, 10.0f, 0 },
    { 1700.0f, -100.0f, 0.0f, -200.0f, 320.0f, 13.0f, 0.0f, 10.0f, 0 },
    { 1700.0f, -100.0f, 0.0f, -200.0f, 320.0f, 13.0f, 0.0f, 30.0f, 2 },
    { -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
};

f32 hotBobOmb_CameraPathTime = 0.0f; // frames of the whole flight, not used
CameraPathStep *hotBobOmb_CameraStart = hotBobOmb_CameraPath;
s32 D_800FA3A4_HotBobOmb = 0;
s32 hotBobOmb_StartSoundNo = 0;
f32 hotBobOmb_CameraRate = 0.0f; // 0 to 1, the place between two steps
CameraPathStep *hotBobOmb_CameraStep = hotBobOmb_CameraPath;
s32 hotBobOmb_CameraStepNo = 0;
s32 D_800FA3B8_HotBobOmb[2] = { 0 };

s32 hotBobOmb_ThrowTbl[][25] = { // 1: the player may throw this many frames before the timer ends, for each level
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 2, 1, 1, 1, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 2, 1, 1, 1, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 2, 2, 1, 1, 1, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 2, 2, 1, 1, 1, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 0, 0 },
};

s32 hotBobOmb_ComTimers[7] = { 0 }; // frames that each computer player has waited

// Starts the minigame and adds its objects.
void hotBobOmb_OvlEntry(void) {
    hotBobOmb_RandSeedSet(rand8());
    Hu3DAnimInit(1);
    HmfSprInit(0x14);
    omInitObjMan(0x14, 0);
    omSysObjInit();
    hotBobOmb_CameraInit();
    omMakeGroup(0, 1);
    omMakeGroup(1, 4);
    GMesPreload("\x82\x72\x82\x73\x82\x60\x82\x71\x82\x73", 1); // "ＳＴＡＲＴ"
    GMesPreload("\x82\x65\x82\x68\x82\x6D\x82\x68\x82\x72\x82\x67", 1); // "ＦＩＮＩＳＨ"
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    omAddObj(4, 0, 0, -1, hotBobOmb_ExitCheck);
    hotBobOmb_StageCreate();
    hotBobOmb_PlayerCreate();
    omAddObj(1, 0, 0, 1, hotBobOmb_GameInit);
    hotBobOmb_SpriteCreate();
    SetFadeInTypeAndTime(0, 0x10);
}

// Sets up the game.
void hotBobOmb_GameInit(omObjData *obj) {
    hotBobOmb_GameStep = 0;
    hotBobOmb_WorkInit(obj);
    obj->func_ptr = hotBobOmb_GameMain;
}

// Runs the parts of the game one after another: camera flight, game, end.
void hotBobOmb_GameMain(omObjData *obj) {
    switch (hotBobOmb_GameStep) {
    case 0:
        hotBobOmb_CameraPathInit();
        hotBobOmb_GameStep = 1;
        return;
    case 1:
        if (hotBobOmb_CameraPathMain() != 0) {
            hotBobOmb_GameStep = 2;
            return;
        }
    default:
        return;
    case 2:
        hotBobOmb_GameStep = 3;
        return;
    case 3:
        hotBobOmb_FuseMain();
        return;
    case 4:
        hotBobOmb_GameEnd();
        break;
    }
}

// Leaves the overlay when the game asks for it.
void hotBobOmb_ExitCheck(void) {
    if (omSysExitReq == 1) {
        HuAudSeqFadeOut(0x3C);
        omOvlReturnEx(1);
    }
}

// Sets the start value of the random numbers.
void hotBobOmb_RandSeedSet(s32 seed) {
    hotBobOmb_RandSeed = seed;
}

// Next random number of this overlay.
s32 hotBobOmb_RandGet(void) {
    s32 value;

    value = hotBobOmb_RandSeed << 2;
    value += 2;
    value *= value + 1;
    hotBobOmb_RandSeed = (u32) value >> 2;
    return hotBobOmb_RandSeed;
}
