#ifndef _BOMBSAWAY_H_
#define _BOMBSAWAY_H_

#include "common.h"

#define HU3D_ATTR_DISPOFF 0x4 // not drawn
#define OM_STAT_NO_PAUSE 0x20 // keeps running during that pause
#define OM_STAT_NO_ALL_PAUSE 0x80 // keeps running during omAllPause
#define OM_OBJ_TAG 31000 // tag of memory that is freed together with the objects
#define WRAP_ANGLE(angle)                       \
    (angle) -= (s32)((angle) / 360.0f) * 360;   \
    if ((angle) < 0.0) {                        \
        (angle) += 360.0;                       \
    }
#define HUSPR_ATTR_BACK 0x4000 // only drawn in the first pass, SprExec; the others are drawn over the front models again
#define HUSPR_ATTR_DISPOFF 0x8000 // not drawn
#define HUSPR_ATTR_XLU 0x1000 // uses the alpha of the picture and of the sprite
#define rand16() ((rand8() << 8) | rand8())
#define RANDOM(n) ((rand16() * (n)) >> 16)

 // sizeof 0x60

/* place of a vertex in the grid of the water surface */
typedef struct WavePoint {
    /* 0x00 */ s16 isMoving;
    /* 0x02 */ s16 column;
    /* 0x04 */ s16 row;
} WavePoint;

 // sizeof 0x70

typedef struct IslandLoad {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 weight;
    /* 0x08 */ f32 z;
} IslandLoad;

 // sizeof 0xC

typedef struct Plane {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 distance;
} Plane;

 // sizeof 0x10

/* the island floats on the water and tilts under the players */
typedef struct Island {
    /* 0x00 */ f32 floatAngle;
    /* 0x04 */ f32 swayDirection;
    /* 0x08 */ f32 swayAngle;
    /* 0x0C */ f32 loadDirection;
    /* 0x10 */ f32 loadPower;
    /* 0x14 */ f32 hitDirection;
    /* 0x18 */ f32 hitAngle;
    /* 0x1C */ f32 hitPower;
    /* 0x20 */ f32 hitSign;
    /* 0x24 */ char pad24[0x4];
    /* 0x28 */ f32 shake;
    /* 0x2C */ s16 hitTime;
    /* 0x2E */ char pad2E[0x2];
    /* 0x30 */ f32 height;
    /* 0x34 */ f32 slide;
    /* 0x38 */ Vec pos;
    /* 0x44 */ Vec rot;
    /* 0x50 */ f32 mtx[4][4];
    /* 0x90 */ f32 inverse[4][4];
    /* 0xD0 */ f32 oldInverse[4][4];
    /* 0x110 */ Plane plane;
    /* 0x120 */ f32 normalScale;
    /* 0x124 */ Vec unitNormal;
    /* 0x130 */ s32 loadCount;
    /* 0x134 */ IslandLoad loads[8];
} Island;

/* one of the four players on the island */
typedef struct Bomber {
    /* 0x00 */ u16 flags; // 0x10: is in the water, 0x80: was moved for the first time
    /* 0x02 */ s16 state;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ u8 isBusy;
    /* 0x06 */ u8 player;
    /* 0x07 */ char unk_07[0x1];
    /* 0x08 */ f32 radius;
    /* 0x0C */ Vec move;
    /* 0x18 */ Vec step;
    /* 0x24 */ char unk_24[0xC];
    /* 0x30 */ f32 gravity;
    /* 0x34 */ s16 motionSlot;
    /* 0x36 */ s16 motionId[2];
    /* 0x3A */ s16 timer;
    /* 0x3C */ s16 phase;
    /* 0x3E */ s16 counter;
    /* 0x40 */ s16 unk40;
    /* 0x42 */ s16 hasBonus; // the player gets ten coins at the end
    /* 0x44 */ s16 seNo;
    /* 0x46 */ char unk_46[0x2];
    /* 0x48 */ omObjData *obj;
    /* 0x4C */ f32 cpuDirection;
    /* 0x50 */ f32 cpuSpeed;
    /* 0x54 */ s16 cpuJump;
    /* 0x56 */ char unk_56[0x2];
    /* 0x58 */ Vec cpuTarget;
    /* 0x64 */ char unk_64[0x4];
    /* 0x68 */ s16 cpuSpot;
    /* 0x6A */ s16 cpuUseSpot;
    /* 0x6C */ char unk_6C[0x4];
} Bomber;

 // sizeof 0x30

/* a sprite that is drawn for a short time, such as smoke */
typedef struct EffectSprite {
    /* 0x00 */ s16 group;
    /* 0x02 */ s16 time;
    /* 0x04 */ u8 type;
    /* 0x08 */ f32 scale;
} EffectSprite;

 // sizeof 0x6

typedef struct WaveSize {
    /* 0x00 */ u32 width;
    /* 0x04 */ s32 depth;
} WaveSize;

// Playback modes of an animation, HuSprAnmModeSet.
enum {
    HUSPR_ANM_STOP,
    HUSPR_ANM_FRAMES, // the frames of an animation in the file
    HUSPR_ANM_LOOP, // all images in turn
    HUSPR_ANM_PINGPONG // all images, forwards and backwards
};

/* work data of a minigame object (not a player) */
typedef struct MgObjWork {
    /* 0x00 */ char pad00[0x4];
    /* 0x04 */ u8 type;
    /* 0x05 */ u8 no;
    /* 0x06 */ char pad06[0x2];
    /* 0x08 */ u16 flags;
    /* 0x0C */ f32 tiltScale;
    /* 0x10 */ f32 topY;
    /* 0x14 */ char pad14[0x18];
} MgObjWork;

 // sizeof 0x14

/* a place where a shell is about to land */
typedef struct ShellTarget {
    /* 0x00 */ s16 age;
    /* 0x02 */ s16 time;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
} ShellTarget;

 // sizeof 0x10

/* GameState.state: phases of the game */
enum {
    BOMBS_GAME_INTRO,
    BOMBS_GAME_PLAY,
    BOMBS_GAME_RESULT,
    BOMBS_GAME_EXIT,
};

typedef struct GameState {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 unk02; // only written
    /* 0x04 */ s16 frame;
    /* 0x06 */ s16 time;
} GameState;

enum BomberState {
    BOMBER_STATE_NORMAL = 0,
    BOMBER_STATE_BURNED = 3,
    BOMBER_STATE_FALL = 5,
    BOMBER_STATE_RESCUED = 6,
    BOMBER_STATE_WIN = 7,
    BOMBER_STATE_BLOWN = 9
};

 // sizeof 0x18

typedef struct SpinStar {
    /* 0x00 */ s16 unk00; // only written
    /* 0x02 */ s16 angle;
    /* 0x04 */ f32 unk04; // only written
    /* 0x08 */ Vec unk08; // only written
} SpinStar;

// Flags of GW_PLAYER.
enum PlayerFlags {
    PLAYER_IS_CPU = 1,
    PLAYER_UNK_04 = 4 // an event changes the size of the player's model on the board
};

 // sizeof 0x18

typedef struct {
    /* 0x00 */ s16 attr;
    /* 0x02 */ s16 loopStart; // a looping motion goes on from this frame
    /* 0x04 */ s16 texAnimNo;
    /* 0x08 */ s32 dataNum;
} MgPlayerMotion;

typedef struct MgMotionTimer {
    /* 0x00 */ s16 attr;
    /* 0x02 */ u16 motionNo;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 texAnimNo;
    /* 0x08 */ s32 time;
    /* 0x0C */ f32 loopStart;
} MgMotionTimer;

/* functions of a game that run instead of the common ones; where a result is checked, 1 skips the common code */
typedef union {
    void *table[21];
    struct {
        /* 0x00 */ void (*preMain)(omObjData *);
        /* 0x04 */ void (*postMain)(omObjData *);
        /* 0x08 */ s32 (*jump)(omObjData *);
        /* 0x0C */ s32 (*stickAction)(omObjData *, struct MgObjWork *);
        /* 0x10 */ s32 (*fallStart)(omObjData *, f32 *);
        /* 0x14 */ s32 (*hipDrop)(omObjData *);
        /* 0x18 */ s32 (*stomped)(omObjData *, struct MgObjWork *);
        /* 0x1C */ s32 (*land)(omObjData *, struct MgObjWork *);
        /* 0x20 */ s32 (*punch)(omObjData *);
        /* 0x24 */ s32 (*actionUpdate)(omObjData *, s32);
        /* 0x28 */ s32 (*buttonA)(omObjData *);
        /* 0x2C */ s32 (*buttonB)(omObjData *);
        /* 0x30 */ s32 (*swingDown)(omObjData *, f32 *, f32 *, f32 *);
        /* 0x34 */ s32 (*swingRound)(omObjData *, f32 *, f32 *, f32 *);
        /* 0x38 */ s32 (*airAttack)(omObjData *);
        /* 0x3C */ s32 (*punchHit)(omObjData *, f32, f32, f32);
        /* 0x40 */ s32 (*canHitCheck)(omObjData *, omObjData *);
        /* 0x44 */ s32 (*hit)(omObjData *, omObjData *, f32, f32);
        /* 0x48 */ s32 (*shadowUpdate)(omObjData *, f32 *, f32 *, f32 *, f32 *, Vec *);
        /* 0x4C */ s32 (*release)(omObjData *, omObjData *);
        /* 0x50 */ void (*posCheck)(omObjData *, f32 *, f32 *, f32 *);
    } f;
} MgPlayerCallbacks;

typedef struct {
    /* 0x00 */ u8 hitFlags[6];
    /* 0x06 */ u16 flags;
    /* 0x08 */ s32 slowdown;
    /* 0x0C */ s32 grip;
    /* 0x10 */ s32 tiltScale;
    /* 0x14 */ char pad14[0xD];
    /* 0x21 */ u8 spriteNos[0x13];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char pad44[0x4];
    /* 0x48 */ f32 radius;
    /* 0x4C */ f32 airSpeedScale;
    /* 0x50 */ u16 stateFlags;
    /* 0x52 */ u8 motionLockF;
    /* 0x53 */ s8 floorNo;
    /* 0x54 */ s8 hitObjNo;
    /* 0x55 */ s8 wallNo;
    /* 0x56 */ s8 padNo;
    /* 0x57 */ u8 stickHistoryNo;
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ u8 texAnimModelNo;
    /* 0x5A */ u8 texAnimMotionNo;
    /* 0x5B */ char pad5B[0x1];
    /* 0x5C */ s32 actionFlags;
    /* 0x60 */ f32 cameraYaw;
    /* 0x64 */ f32 punchReach;
    /* 0x68 */ f32 hitReach;
    /* 0x6C */ f32 swingReach;
    /* 0x70 */ f32 swingRadius;
    /* 0x74 */ char pad74[0x10];
    /* 0x84 */ f32 slopeX;
    /* 0x88 */ f32 slopeY;
    /* 0x8C */ f32 slopeZ;
    /* 0x90 */ f32 tiltX;
    /* 0x94 */ f32 tiltY;
    /* 0x98 */ f32 tiltZ;
    /* 0x9C */ u16 squashTime;
    /* 0x9E */ char pad9E[0x2];
    /* 0xA0 */ f32 squashScale;
    /* 0xA4 */ f32 speedScale;
    /* 0xA8 */ f32 frameMax;
    /* 0xAC */ u16 runTime;
    /* 0xAE */ u16 blinkTime;
    /* 0xB0 */ u16 spinTime;
    /* 0xB2 */ u8 blinkFrame;
    /* 0xB3 */ s8 hitPlayerNo;
    /* 0xB4 */ s8 soundState;
    /* 0xB5 */ s8 soundNo;
    /* 0xB6 */ s16 actionTime;
    /* 0xB8 */ omObjData *holdObj;
    /* 0xBC */ f32 throwScale;
    /* 0xC0 */ u16 loopCount;
    /* 0xC2 */ u16 loopNum;
    /* 0xC4 */ char padC4[0x2];
    /* 0xC6 */ u16 motionChangeF;
    /* 0xC8 */ MgMotionTimer timer;
    /* 0xD8 */ MgPlayerMotion *motions;
    /* 0xDC */ s32 (*hitFunc)(omObjData *, omObjData *);
    /* 0xE0 */ u16 punchF;
    /* 0xE2 */ u8 faceAnims[0x12];
    /* 0xF4 */ MgPlayerCallbacks cb;
    /* 0x148 */ s32 gameWork;
    /* gone */ s8 headNo;
    /* gone */ s32 stickHistory[6];
    /* gone */ f32 ceilingY;
    /* gone */ f32 duckScale;
} MgPlayerData;

 // sizeof 0x18

typedef struct Blast {
    /* 0x00 */ s16 timer;
    /* 0x04 */ Vec pos;
    /* 0x10 */ f32 radius;
} Blast;

extern omObjData *bombsAway_RescueObjs[2][4];
extern s16 bombsAway_WaterModel;
extern WavePoint *bombsAway_WavePoints;
extern Island bombsAway_Island;
extern Bomber bombsAway_Bombers[4];
extern s32 bombsAway_PlayerNum;
extern Vec3f bombsAway_IslandPos;
extern f32 bombsAway_IslandPosY;
extern f32 bombsAway_IslandPosZ;
extern u32 bombsAway_RandomSeed;
extern f32 bombsAway_ViewMtx[4][4];
extern f32 bombsAway_ViewScale;
extern EffectSprite bombsAway_EffectSprites[32];
extern s16 bombsAway_EffectAnims[4];
extern s16 bombsAway_RescuerModels[];
extern WaveSize bombsAway_WaveGridSize;
extern u8 omAllPauseF;
extern u8 bombsAway_RescuerModelNos[][2];
extern f32 bombsAway_IslandSlide;
extern GameState bombsAway_Game;
extern s16 bombsAway_NextTarget;
extern ShellTarget bombsAway_Targets[8];
extern s16 bombsAway_HitRumbleTime;
extern s16 bombsAway_BackSprite;
extern u8 D_80100780_BombsAway;
extern s16 D_80100B6A_BombsAway;
extern s16 bombsAway_StarSoundPlayer;
extern SpinStar bombsAway_SpinStars[12];
extern s16 bombsAway_StarSprite;
extern s16 bombsAway_StarSound;
extern s16 bombsAway_BlownSoundWait;
extern omObjData *MgFloorObjs[];
extern s16 bombsAway_SpotFlags[6];
extern s16 bombsAway_IsIsland;
extern s16 bombsAway_IsIslandLost;
extern u16 MgObjNum;
extern s32 bombsAway_ShotWait;
extern s32 bombsAway_MissNum; // shots that must miss before the next one may hit
extern s32 bombsAway_IsShotStarted;
extern s32 bombsAway_PlayersLeft;
extern Blast bombsAway_Blasts[8];
extern u16 bombsAway_BlastModel;
extern s16 bombsAway_PlayerEffectModels[9];
extern s16 bombsAway_StarAnim;
extern u16 bombsAway_IsCloudNew;
extern u16 bombsAway_IntroStep;
extern s16 bombsAway_Cloud1Sprite;
extern s16 bombsAway_Cloud2Sprite;
extern s16 bombsAway_Cloud1Angle;
extern s16 bombsAway_Cloud2Angle;
extern s16 bombsAway_Cloud1ScaleAngle;
extern s16 bombsAway_Cloud2ScaleAngle;
extern s16 bombsAway_Cloud2Dir;
extern s16 bombsAway_Cloud1Dir;
extern f32 bombsAway_CloudY;
extern u16 bombsAway_WaterWaveTime;
extern f32 bombsAway_WaterTexX;
extern f32 bombsAway_WaterTexY;
extern f32 bombsAway_ComSpots[][2];
extern u16 ContBtn[];
extern s16 HuPadStkXAccum[];
extern s8 ContStkY[];
extern s16 HuPadStkYAccum[];

void bombsAway_RescuerInit(omObjData *obj, s32 side);
HmfNodeData *bombsAway_NodeFindName(s16 model, char *name);
void bombsAway_GameExit(void);
void bombsAway_CloudMain(void);
void bombsAway_EffectSpriteMain(void);
f32 bombsAway_Atan2Deg(f32 x, f32 y);
void bombsAway_WaterMain(omObjData *obj);
void bombsAway_WaterGridInit(s16 model);
s16 bombsAway_PartFind(HmfData *hmf, char *name);
HmfNodeData *bombsAway_NodeFind(HmfData *hmf, s16 objNo, s32 entryNo);
int strcmp(const char *,const char *);
void bombsAway_MtxVecApply(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out);
s32 bombsAway_IslandInsideCheck(Vec *pos);
void bombsAway_ScreenPosGet(Vec *pos, Vec *out);
void HuAudFXPanSet(s16 seNo, s16 pitch);
void bombsAway_RescuerMain(omObjData *obj);
s32 MgPlayerMotionCheck(omObjData *obj, u16 motion);
Bomber *bombsAway_BomberFind(omObjData *obj);
void bombsAway_Player1Init(omObjData *);
void bombsAway_Player2Init(omObjData *obj);
void bombsAway_Player3Init(omObjData *obj);
void bombsAway_Player4Init(omObjData *obj);
s32 bombsAway_IslandGroundCheck(Vec *pos);
s32 bombsAway_IslandPushUp(Vec *pos, Vec *out);
void HuSprAnmSpeedSet(s16 group, s16 member, f32 speed);
void SprPos3DSet(s16 group, s16 member, s16 cam, f32 x, f32 y, f32 z);
void bombsAway_Sort(s16 *list, u16 num);
int abs(int);
s16 bombsAway_RescueGet(void);
void bombsAway_RescueEnd(s16 no);
void bombsAway_ModelMorph(s16 model, s16 modelA, s16 modelB, f32 rate);
u16 MgPlayerMotionGet(omObjData *obj);
void bombsAway_IslandMain(omObjData *obj);
void bombsAway_EffectSpriteInit(void);
void bombsAway_WaterInit(omObjData *obj);
void bombsAway_CameraIntroSet(void);
s32 bombsAway_IslandGroundGet(Vec *pos, Vec *out);
void bombsAway_ComMain(omObjData *obj);
void bombsAway_PlayerStateMain(omObjData *obj);
s32 bombsAway_IslandMoveHit(Vec *pos, Vec *move, Vec *out, s16 onIsland);
void bombsAway_IslandLoadAdd(f32 x, f32 z, f32 weight);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
void bombsAway_RescuerModelsLoad(void);
void bombsAway_CameraInit(void);
void bombsAway_IslandInit(omObjData *obj);
void bombsAway_Rescuer1Init(omObjData *);
void bombsAway_Rescuer2Init(omObjData *obj);
void bombsAway_PlayerCreate(void);
void bombsAway_SeaInit(void);
s16 bombsAway_EffectSpriteAdd(s16 type, f32 x, f32 y, f32 z, f32 scale, s16 time, f32 speed);
u16 bombsAway_Random(u32 n);
void bombsAway_MotionSet(omObjData *obj, s32 motion);
f32 bombsAway_IslandAngleGet(Vec *pos);
void bombsAway_SoundPan(s16 seNo, Vec *pos);
void bombsAway_RescueAdd(omObjData *obj);
void bombsAway_MotionFree(omObjData *obj, u8 motionA, u8 motionB);
f32 bombsAway_IslandDistGet(Vec *pos);
void HuMtxRotAxisF(f32 mf[4][4], f32 a, f32 x, f32 y, f32 z);
void bombsAway_DirToAngles(f32 *dir, f32 *out);
void HuMtxCatF(f32 a[4][4], f32 b[4][4], f32 res[4][4]);
void bombsAway_MtxToRot(f32 (*mtx)[4], Vec *rot);
void MgPlayerSquashUpdate(omObjData *obj);
s16 MtxInv(f32 src[4][4], f32 dst[4][4]);
void bombsAway_WaterWave(s16 model, s32 angle);
void bombsAway_SeaExit(void);
Vec *bombsAway_NodeRotGet(s16 model, char *name);
Vec *bombsAway_NodeScaleGet(s16 model, char *name);
void bombsAway_ExitAfterFade(omObjData *obj);
void bombsAway_EffectMain(void);
void bombsAway_WaterExit(void);
void bombsAway_CameraGameSet(void);
void bombsAway_VecNormalize(f32 *vec);
s32 bombsAway_ShellMoveHit(Vec *pos, Vec *move, Vec *out);
void bombsAway_ViewMtxSet(s16 cameraNo);
void bombsAway_IslandHit(f32 x, f32 z, f32 power);
void bombsAway_StarMain(void);
void bombsAway_PlayerMain(omObjData *obj);
void bombsAway_OvlEntry(void);

extern f32 bombsAway_IslandHeight;

typedef struct SplashGfx {
    /* 0x00 */ s32 word0;
    /* 0x04 */ s32 word1;
    /* 0x08 */ s32 unk_08;
} SplashGfx;

// Water that splashes up where a shell lands.
typedef struct Splash {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 kind;
    /* 0x04 */ f32 timer;
    /* 0x08 */ f32 speed;
    /* 0x0C */ f32 scaleX;
    /* 0x10 */ f32 scaleY;
    /* 0x14 */ f32 scaleZ;
    /* 0x18 */ f32 x;
    /* 0x1C */ f32 y;
    /* 0x20 */ f32 z;
    /* 0x24 */ SplashGfx *gfx;
    /* 0x28 */ s32 texture;
} Splash;

typedef struct Shell {
    /* 0x00 */ u16 isActive;
    /* 0x02 */ u16 type;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 z;
    /* 0x10 */ f32 moveX;
    /* 0x14 */ f32 moveY;
    /* 0x18 */ f32 moveZ;
    /* 0x1C */ f32 targetX;
    /* 0x20 */ char unk_20[0x4];
    /* 0x24 */ f32 targetZ;
    /* 0x28 */ f32 speed;
    /* 0x2C */ f32 scale;
} Shell;

// Another view of a node of a model.
typedef struct GunNode {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 y;
    /* 0x10 */ f32 z;
    /* 0x14 */ char unk_14[0x30];
    /* 0x44 */ f32 rotX;
    /* 0x48 */ f32 rotY;
    /* 0x4C */ f32 rotZ;
    /* 0x50 */ f32 scaleX;
    /* 0x54 */ f32 scaleY;
    /* 0x58 */ f32 scaleZ;
    /* 0x5C */ char unk_5C[0x8];
} GunNode;

// A gun of the ship.
typedef struct Gun {
    /* 0x00 */ u16 step;
    /* 0x02 */ u16 timer;
    /* 0x04 */ u16 type;
    /* 0x06 */ char unk_06[0x2];
    /* 0x08 */ s32 rotX;
    /* 0x0C */ Vec *scale;
    /* 0x10 */ f32 speed;
    /* 0x14 */ f32 targetX;
    /* 0x18 */ char unk_18[0x4];
    /* 0x1C */ f32 targetZ;
    /* 0x20 */ GunNode *node;
} Gun;

// The files of a character.
typedef struct Ship {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 rotX;
    /* 0x10 */ f32 rotY;
    /* 0x14 */ f32 rotZ;
    /* 0x18 */ f32 speed;
} Ship;

typedef struct SplashFile {
    /* 0x00 */ char unk_00[0xA];
    /* 0x0A */ u8 ofsHigh;
    /* 0x0B */ s8 ofsLow;
} SplashFile;

// Another view of MgPlayerData.
typedef struct PlayerWork {
    /* 0x00 */ char unk_00[0x50];
    /* 0x50 */ s16 stateFlags;
    /* 0x52 */ char unk_52[0x4];
    /* 0x56 */ s8 padNo;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ char unk_59[0x3];
    /* 0x5C */ s32 actionFlags;
} PlayerWork;

typedef struct BombsAway_801007B0 {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ f32 unk_08;
} BombsAway_801007B0;

extern s16 bombsAway_ShotWaits[6];
extern u16 bombsAway_IntroTime;
extern s16 bombsAway_BackY;
extern Vec3f bombsAway_IntroSplashPos1;
extern Vec3f bombsAway_IntroSplashPos2;
extern u8 bombsAway_SplashVtx[64];
extern s16 bombsAway_SplashBufNo;
extern u16 bombsAway_ShipBobAngle;
extern u16 bombsAway_ShipSwayAngle;
extern u16 bombsAway_GunNo;
extern Ship bombsAway_Ship;
extern BombsAway_801007B0 D_801007B0_BombsAway;
extern Gun bombsAway_Guns[4];
extern Shell bombsAway_Shells[0];
extern s16 bombsAway_ShellModels[6];
extern s16 bombsAway_ShellShadowModels[6];
extern SplashFile *bombsAway_SplashData;
extern Splash bombsAway_Splashes[0];

void MgPlayerHitFlagSet(s32, u8, s32);
void MgHitEffInit(void);
void MgHitEffStart(s32, f32, f32, f32);
s32 Hu3DDisplayListModelCreate(s32, s32, s32);
void bombsAway_GameInit(omObjData *obj);
void bombsAway_GameMain(omObjData *obj);
void bombsAway_ShellFire(void);
void bombsAway_BlastHitCheck(void);
void bombsAway_BlastAdd(s32 timer, f32 x, f32 y, f32 z, f32 radius);
void bombsAway_PlayerInit(omObjData *obj, s16 playerNo);
void bombsAway_EffectInit(omObjData *obj);
void bombsAway_IntroMain(omObjData *obj);
void bombsAway_SplashInit(void);
void bombsAway_SplashMain(void);
void bombsAway_SplashStart(f32 x, f32 y, f32 z, f32 scale, f32 time, f32 speed, s16 kind);
void bombsAway_SplashExit(void);
void bombsAway_SplashAdd(f32 x, f32 y, f32 z, f32 size);
void bombsAway_CloudInit(void);
void bombsAway_ShipInit(omObjData *obj);
void bombsAway_ShipMain(omObjData *obj);
s32 bombsAway_ShipFire(f32 x, f32 z, f32 speed, u16 type);
void bombsAway_ShellStart(u16 gunNo, f32 x, f32 z, f32 speed, u16 type);
void bombsAway_ShellReset(u16 no, u16 gunNo);
void bombsAway_ShellInit(void);
void bombsAway_ShellMain(void);

#endif
