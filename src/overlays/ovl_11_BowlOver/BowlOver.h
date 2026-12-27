#ifndef _BOWLOVER_H_
#define _BOWLOVER_H_

#include "common.h"

#define OM_STAT_NO_PAUSE 0x20 // keeps running during that pause
#define OM_STAT_NO_ALL_PAUSE 0x80 // keeps running during omAllPause
#define HU3D_ATTR_HOOK 0x4000 // placed on an object of another model, Hu3DModelHookSet
#define BOWL_DTOR 0.017453289f
#define HU3D_MOTATTR_PAUSE 1
#define HU3D_MOTATTR_LOOP 2
#define MG_PLAY_GAME 1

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

/* work data of a minigame object (not a player) */
typedef struct MgObjWork {
    /* 0x00 */ char pad00[0x4];
    /* 0x04 */ u8 type;
    /* 0x05 */ u8 no;
    /* 0x06 */ char pad06[0x1];
    /* 0x07 */ u16 flags;
    /* 0x09 */ char pad09[0x3];
    /* 0x0C */ f32 tiltScale;
    /* 0x10 */ f32 topY;
    union {
        /* 0x14 */ f32 mtx[2][4][4]; // of an object that players stand on: its matrix and the inverse
        struct {
            /* 0x18 */ char unk18[4];
            /* 0x1C */ s16 motion;
        } coffin; // of a coffin in Coffin Congestion
    } u;
    /* 0x94 */ f32 height;
    /* 0x98 */ f32 radius;
    /* 0x9C */ f32 minX;
    /* 0xA0 */ f32 minZ;
    /* 0xA4 */ f32 maxX;
    /* 0xA8 */ f32 maxZ;
    /* 0xAC */ void *work;
    /* gone */ f32 slowdown;
    /* gone */ f32 grip;
} MgObjWork;

 // sizeof 0x2B8 (MP3: 0x230)

typedef struct RectF {
/* 0x00 */ f32 x1;
/* 0x04 */ f32 y1;
/* 0x08 */ f32 x2;
/* 0x0C */ f32 y2;
} RectF;

/* work data of an item */
typedef struct MgItemWork {
    /* 0x00 */ u8 floorFlags[0x21];
    /* 0x21 */ u8 sprites[0x13];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 rotY;
    /* 0x40 */ f32 speed;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 radius;
    /* 0x4C */ char pad4C[0x4];
    /* 0x50 */ u16 flags;
    /* 0x52 */ u8 type;
    /* 0x53 */ s8 floorNo;
    /* 0x54 */ u8 active;
    /* 0x55 */ u8 sprModel;
    /* 0x56 */ s16 no;
    /* 0x58 */ f32 holdSpeedScale;
    /* 0x5C */ s32 timer;
    /* 0x60 */ s32 lifeTime;
    /* 0x64 */ omObjData *holder;
    /* 0x68 */ Vec tilt;
    /* 0x74 */ char pad74[0x18];
    /* 0x8C */ s32 *work;
    /* gone */ f32 slip;
    /* gone */ Vec slope;
    /* gone */ s32 (*callbacks[9])(omObjData *);
} MgItemWork;

 // sizeof 0x1C

/* motion of a player that is dressed as a pin */
typedef struct BowlPinMotion {
    /* 0x00 */ f32 speedY;
    /* 0x04 */ f32 wobbleSpeed;
    /* 0x08 */ f32 direction;
    /* 0x0C */ f32 oldX; // where a computer player chose last
    /* 0x10 */ f32 oldZ;
    /* 0x14 */ s16 isJumping;
    /* 0x16 */ s16 wobbleTime;
    /* 0x18 */ s16 onGround;
    /* 0x1A */ s16 isWobbling;
    /* 0x1C */ s16 wobbleSide; // -1 or 0, changes at each turn
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s8 stickPos;
    /* 0x21 */ s8 stickX[8];
    /* 0x29 */ s8 stickY[8];
    /* 0x31 */ s8 cpuJump; // jump in the next frame
    /* 0x32 */ s8 unk32;
    /* 0x33 */ s8 lastX; // last position of the stick
    /* 0x34 */ s8 lastY;
    /* 0x35 */ u8 cpuMode; // how a computer player runs away (0 to 3)
} BowlPinMotion;

/* state of a pin; the players are pins 0 to 2 */
typedef struct BowlPin {
    /* 0x00 */ f32 tilt;
    /* 0x04 */ f32 direction; // in which it falls
    /* 0x08 */ f32 maxTilt;
    /* 0x0C */ s16 unk14;
    /* 0x0E */ u8 isDown;
    /* 0x0F */ u8 isGone;
    /* 0x10 */ u8 isCoinOut;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ char unk_12[0x2];
    /* 0x14 */ f32 coinNum;
    /* 0x18 */ f32 coinY[5];
    /* 0x2C */ f32 coinVelY;
    /* 0x30 */ char unk_30[0x24];
    /* 0x54 */ f32 coinDirX;
    /* 0x58 */ char unk_58[0x10];
    /* 0x68 */ f32 coinDirZ;
    /* 0x6C */ char unk_6C[0x10];
    /* 0x7C */ f32 coinDist;
    /* 0x80 */ char unk_80[0x10];
    /* 0x90 */ f32 coinBounce;
    /* 0x94 */ char unk_94[0x10];
} BowlPin;

 // sizeof 0x48

typedef struct BowlRange {
    /* 0x00 */ f32 min;
    /* 0x04 */ f32 max;
} BowlRange;

// bowlOver_BowlerStep
enum {
    BOWLER_AIM = 0,
    BOWLER_THROW = 1
};

/* models of the bowler. The second one with its own shadow is for the result. */
enum {
    BOWLER_MODEL = 0,
    BOWLER_MODEL_SHADOW = 1,
    BOWLER_MODEL_RESULT = 2,
    BOWLER_MODEL_RESULT_SHADOW = 3
};

/* motions of the bowler */
enum {
    BOWLER_MOTION_LOSE = 0,
    BOWLER_MOTION_WIN = 1,
    BOWLER_MOTION_WALK = 2,
    BOWLER_MOTION_THROW = 3,
    BOWLER_MOTION_IDLE = 4
};

extern s32 bowlOver_RandSeed;
extern u16 bowlOver_PinOrder[6];
extern s8 bowlOver_IsExitStarted;
extern f32 CZoomM[];
extern Vec CRotM[];
extern Vec CenterM[];
extern int guRandom(void);
extern f32 bowlOver_PinMinZ;
extern f32 bowlOver_PinMaxZ;
extern s8 ContStkY[];
extern s8 bowlOver_StickXs[8];
extern s8 bowlOver_StickNo;
extern s8 bowlOver_StickYs[8];
extern Vec bowlOver_ViewportScales[2];
extern Vec bowlOver_ViewportPos[2];
extern RectF bowlOver_ScissorRects[];
extern f32 bowlOver_Gravity;
extern omObjData *bowlOver_BallObj;
extern omObjData *bowlOver_PinObjs[6];
extern BowlPin bowlOver_Pins[6];
extern BowlPinMotion bowlOver_PinMotions[6];
extern s16 bowlOver_PinHitCount;
extern s8 bowlOver_PlayerNos[4]; // first the bowler
extern s16 bowlOver_IsBallHeld;
extern s32 bowlOver_AimTime;
extern s32 bowlOver_BowlerStep;
extern s16 bowlOver_ThrowTimer;
extern s16 bowlOver_IsBowlerMoving;
extern u8 bowlOver_IsStandMotion;
extern u8 bowlOver_IsWalkMotion;
extern u8 bowlOver_IsRunUp;
extern s16 bowlOver_BowlerView; // cameras that show the bowler, one bit each
extern u8 bowlOver_Lane;

s32 bowlOver_RandStep(u32 seed);
void GMesSprClose(void);
void sincosdf(f32 angle, f32 *sine, f32 *cosine);
void bowlOver_CameraUpdate(omObjData *obj);
void bowlOver_CameraSet(s16 camera, f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z);
void Hu3DMotionOverlayClear(s16 modelId);
void Hu3DModelHookSet(s16 modelId, s16 parentId, const char *name);
void bowlOver_PinKeepInside(omObjData *obj, f32 *velX, f32 *velZ);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
void Hu3DMotionCopy(s16 modelId, s16 srcId);
s32 bowlOver_BallHold(omObjData *obj, omObjData *other);
void Hu3DMotionTimeReset(HmfData *hmf);
void bowlOver_BallRelease(omObjData *obj, f32 x, f32 y, f32 z);
void bowlOver_CoinPin1Init(omObjData *obj);
void bowlOver_CoinPin2Init(omObjData *obj);
u32 bowlOver_RandNext(void);
void bowlOver_CoinPin3Init(omObjData *obj);
void bowlOver_ExitCheck(omObjData *obj);
void bowlOver_ShadowUpdate(omObjData *obj);
void bowlOver_PinShuffle(void);
f32 bowlOver_StickDirGet2(void);
f32 bowlOver_StickDirGet(void);
void bowlOver_AxisMtxGet(Vec *point, Vec *axis, f32 angle, f32 (*mtx)[4]);
void bowlOver_CameraInit(void);
void bowlOver_PinComMain(omObjData *obj, BowlPinMotion *motion, s8 *stickX, s8 *stickY);
void bowlOver_PinMove(omObjData *obj, f32 velX, f32 velZ);
void bowlOver_PinStateInit(void);
void bowlOver_PinKnock(omObjData *obj);
void bowlOver_BowlerMove(omObjData *obj);

extern BowlRange bowlOver_BowlerRanges[3];

// The files of a character.
typedef struct PinPlace {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} PinPlace;

typedef struct SidePlaces {
    /* 0x00 */ struct { f32 x; f32 z; } pos[16];
} SidePlaces;

// The head of a character and the pin that it goes on.
typedef struct BowlHead {
    /* 0x00 */ s32 dirNo;
    /* 0x04 */ s32 file;
    /* 0x08 */ u8 headObjName;
    /* 0x09 */ char unk_09[0x14];
    /* 0x1D */ u8 pinObjName;
    /* 0x1E */ char unk_1E[0x16];
} BowlHead;

typedef struct BallSound {
    /* 0x00 */ s16 roll;
    /* 0x02 */ s16 spin;
} BallSound;

// Another view of MgPlayerData.
typedef struct BowlerWork {
    /* 0x00 */ char unk_00[0x38];
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ char unk_40[0x10];
    /* 0x50 */ s16 stateFlags;
    /* 0x52 */ s8 motionLockF;
    /* 0x53 */ char unk_53[0x3];
    /* 0x56 */ s8 padNo;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ char unk_59[0x47];
    /* 0xA0 */ f32 squashScale;
    /* 0xA4 */ f32 speedScale;
    /* 0xA8 */ char unk_A8[0x10];
    /* 0xB8 */ omObjData *holdObj;
    /* 0xBC */ char unk_BC[0x4];
    /* 0xC0 */ u16 loopCount;
    /* 0xC2 */ char unk_C2[0x16];
    /* 0xD8 */ void *motions;
} BowlerWork;

// Another view of MgItemWork; the pins use it too.
typedef struct BallWork {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 velY;
    /* 0x3C */ s32 rotY;
    /* 0x40 */ char unk_40[0x4];
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 radius;
    /* 0x4C */ char unk_4C[0x4];
    /* 0x50 */ s16 flags;
    /* 0x52 */ char unk_52[0x4];
    /* 0x56 */ s8 padNo;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ f32 holdSpeedScale;
    /* 0x5C */ s32 timer;
    /* 0x60 */ s32 lifeTime;
    /* 0x64 */ char unk_64[0x74];
    /* 0xD8 */ void *motions;
} BallWork;

typedef struct LaneWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} LaneWork;

typedef struct ThrowTime {
    /* 0x00 */ s16 time;
    /* 0x02 */ s16 unk_02;
} ThrowTime;

typedef struct HitPos {
    /* 0x00 */ Vec pos;
    /* 0x0C */ s32 unk_0C;
} HitPos;

extern u16 ContBtn[4];
extern s16 MgObjNum;
extern omObjData *MgFloorObjs[33];
extern s16 bowlOver_IsBallGone;
extern u16 bowlOver_IsLaneViewOnly;
extern u16 bowlOver_IsSplitOff;
extern u16 bowlOver_IsGutter;
extern s8 bowlOver_IsKoopaGone;
extern s8 bowlOver_IsKoopaShown;
extern f32 bowlOver_KoopaSpeed;
extern s16 bowlOver_KoopaWalkTimer;
extern s16 bowlOver_KoopaTimer;
extern u32 bowlOver_IntroTimer;
extern s8 bowlOver_IsExitReady;
extern s8 bowlOver_IsResultStarted;
extern s8 bowlOver_DownNum;
extern s8 bowlOver_IsResultSet;
extern s8 bowlOver_IsResultCameraSet;
extern s8 bowlOver_IsMusicStarted;
extern s8 bowlOver_IsFadeStarted;
extern s8 bowlOver_Result;
extern s32 bowlOver_EndTime;
extern s32 bowlOver_EndTimer;
extern u16 bowlOver_IsComLevelSet;
extern s16 bowlOver_ComLastButtons;
extern s32 bowlOver_ComTimer;
extern f32 bowlOver_ComStickX;
extern s8 bowlOver_RollFade;
extern f32 bowlOver_BallFallSpeed;
extern f32 bowlOver_SpinInput;
extern f32 bowlOver_BallSpeedX;
extern f32 bowlOver_BallSpeedZ;
extern f32 bowlOver_BallSpin;
extern s8 bowlOver_IsSoundStopped;
extern s8 bowlOver_IsBallLanded;
extern s32 bowlOver_LaneFiles[3];
extern SidePlaces bowlOver_SidePos[3];
extern PinPlace bowlOver_PinPos[6];
extern s16 bowlOver_Coins[8];
extern BowlHead bowlOver_HeadSetup[6];
extern s8 bowlOver_KoopaDir; // 0: walks to the right, 1: to the left
extern f32 bowlOver_ComPower; // how much harder a better computer player steers the ball
extern s16 bowlOver_ComWalkStart;
extern s16 bowlOver_ComWalkEnd;
extern ThrowTime bowlOver_ComThrowTime;
extern s16 bowlOver_ComSteerTime;
extern s16 bowlOver_ComAimStart; // from here the ball is steered toward the players
extern BallSound bowlOver_BallSounds;
extern s16 bowlOver_PinView; // cameras that show the pins, one bit each

void MgFaceCallInsideCheck(s32, s32, s32, s32);
void MgPlayerHeightSet(s32, f32);
void MgPlayerPunchReachSet(s32, f32);
void MgPlayerHitFlagSet(s32, u8, s32);
void MgObjTransSet(s32, f32, f32, f32);
void MgObjRotSet(s32, s32, f32, s32);
f32 MgModelMotionEndHide(u8);
void Hu3DModelObjLink(s16, s32, s16, s32);
f32 Hu3DMotionTimeGet(s16);
f32 Hu3DModelMotionMaxTimeGet(s16);
void Hu3DGridHitCheck(s16, s32, s32, s32);
s32 Hu3DGridHitListNext(s32);
void HmfAnimSpeedSet(s16, f32);
f32 HuAudFXVolSet(s16, s8);
void HuAudFXPitchSet(s16, s16);
void HuAudFXStopAll(void);
s32 bowlOver_KoopaMain(void);
void bowlOver_GameMain(void);
void bowlOver_BowlerInit(omObjData *obj);
void bowlOver_BowlerShadowSet(omObjData *obj);
void bowlOver_BowlerMain(omObjData *obj);
void bowlOver_BowlerCreate(omObjData *obj, s32 dir, s32 file, u16 playerNo, f32 x, f32 y, f32 z);
void bowlOver_BallMain(omObjData *obj);
void bowlOver_BallInit(omObjData *obj);
void bowlOver_ModelColorSet(s16 modelId, u8 r, u8 g, u8 b);
void bowlOver_ModelVtxColorSet(s16 modelId, s32 r, s32 g, s32 b);
s32 bowlOver_BallWallCheck(omObjData *obj, f32 *speedX);
void bowlOver_LaneMain(omObjData *obj);
void bowlOver_LaneInit(omObjData *obj);
void bowlOver_CoinShadowSet(u8 modelId, f32 x, f32 y, f32 z);
void bowlOver_BallHitCheck(omObjData *obj);
void bowlOver_PlayerPinMain(omObjData *obj);
void bowlOver_PlayerPinCreate(omObjData *obj, u32 dir, s32 file, u16 playerNo, u16 place, u16 pin);
void bowlOver_CoinPinMain(omObjData *obj);
void bowlOver_CoinPinCreate(omObjData *obj, u16 place, s8 pin);
void bowlOver_PlayerPin1Init(omObjData *obj);
void bowlOver_PlayerPin2Init(omObjData *obj);
void bowlOver_PlayerPin3Init(omObjData *obj);

#endif
