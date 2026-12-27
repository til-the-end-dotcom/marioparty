#include "common.h"
extern s16 MgObjNum;
extern f32 MgAccelDiv;
extern f32 MgGravity;
extern f32 MgAirStickDiv;
extern f32 MgSpeedMax;
extern omObjData* MgFloorObjs[];
extern omObjData* MgPlayerObjs[];
extern s16 bobsledRun_Time;

#define VEL_Y_GROUNDED 1000.0f
#define HUSPR_ATTR_DISPOFF 0x8000 // not drawn
#define HU3D_ATTR_DISPOFF 0x4 // not drawn
#define OM_OBJ_TAG 31000 // tag of memory that is freed together with the objects
#define OM_STAT_NO_PAUSE 0x20 // keeps running during that pause
#define OM_STAT_NO_ALL_PAUSE 0x80 // keeps running during omAllPause

 // sizeof 0x44

/* the last turns of the camera of a sled, to smooth them */
typedef struct SledTurns {
    /* 0x00 */ s32 next;
    /* 0x04 */ f32 unk04[40];
    /* 0xA4 */ f32 turn[20];
} SledTurns;

typedef struct BobsledStickWork {
    /* 0x00 */ char pad00[0x6C];
    /* 0x6C */ s32 history[6]; // stick x in the upper half, y in the lower half
} BobsledStickWork;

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
    /* 0x00 */ char pad00[0x1];
    /* 0x01 */ u8 flags;
    /* 0x02 */ char pad02[0x2];
    /* 0x04 */ u8 type;
    /* 0x05 */ u8 no;
    /* 0x06 */ char pad06[0x6];
    /* 0x0C */ f32 tiltScale;
    /* 0x10 */ f32 topY;
    /* 0x14 */ char pad14[0x18];
} MgObjWork;

// Playback modes of an animation, HuSprAnmModeSet.
enum {
    HUSPR_ANM_STOP,
    HUSPR_ANM_FRAMES, // the frames of an animation in the file
    HUSPR_ANM_LOOP, // all images in turn
    HUSPR_ANM_PINGPONG // all images, forwards and backwards
};

/* a sled with its two players */
typedef struct Sled {
    /* 0x00 */ f32 progress;
    /* 0x04 */ char pad04[0x4];
    /* 0x08 */ f32 unk08[4]; // only the first one is written
    /* 0x18 */ f32 turn;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 fallTimer;
    /* 0x20 */ char pad20[0x4];
    /* 0x24 */ u16 sprite;
    /* 0x26 */ u16 partnerSprite;
    /* 0x28 */ char pad28[0x8];
    /* 0x30 */ s16 seNo;
    /* 0x32 */ u8 isBoosting;
    /* 0x33 */ u8 boostTimer;
    /* 0x34 */ s8 mode;
    /* 0x35 */ s8 player;
    /* 0x36 */ s8 partner;
    /* 0x37 */ s8 playerPort;
    /* 0x38 */ s8 partnerPort;
    /* 0x39 */ s8 playerModel;
    /* 0x3A */ s8 rideModel;
    /* 0x3B */ s8 partnerModel;
    /* 0x3C */ s8 partnerRideModel;
    /* 0x3D */ s8 rideDarkModel;
    /* 0x3E */ s8 partnerDarkModel;
    /* 0x3F */ s8 sledModel;
    /* 0x40 */ s8 sledDarkModel;
    /* 0x41 */ s8 snowModel;
    /* 0x42 */ s8 snowDarkModel;
    /* 0x43 */ s8 isAhead;
    /* 0x44 */ s8 bumpTimer;
} Sled;

// The faces of a model that a hit function accepted.
typedef struct {
    /* 0x00 */ s16 **faces;
    /* 0x04 */ u16 count;
    /* 0x06 */ u16 index; // next face to read
} HmfHitList;

// Gets the number of vertices of a face, the vertex numbers, the vertices of the model and the position to test.
typedef s32 (*Hu3DAnimHitFunc)();

 // sizeof 0xF4

/* what a sled does (state) */
enum { SLED_PUSH, SLED_RIDE, SLED_GOAL, SLED_FELL };

extern SledTurns bobsledRun_Turns1;
extern SledTurns bobsledRun_Turns0;
extern Vec CenterM[];
extern f32 bobsledRun_CameraRotX;
extern Vec CRotM[];
extern s16 bobsledRun_RecordAnim;
extern s16 bobsledRun_TimerAnim;
extern s16 bobsledRun_TimerGroups[2]; // 0: the time, 1: the record
extern f32 MgFloorPushX;
extern f32 MgFloorPushZ;
extern Sled bobsledRun_Sleds[2];
extern Vec bobsledRun_SledDirs[2]; // direction from which each sled comes
extern s32 bobsledRun_SnowSound1;
extern s32 bobsledRun_SnowSound2;
extern u8 MgStageObjNo;
extern s16 bobsledRun_FloorVtxNo1;
extern s16 bobsledRun_FloorVtxNo2;
extern s16 bobsledRun_FloorVtxNo3;
extern s16 *bobsledRun_FloorVtx1;
extern s16 *bobsledRun_FloorVtx2;
extern s16 *bobsledRun_FloorVtx3;
extern u8 MgFloorNoCur;
extern f32 MgJumpSpeed;
extern Process *HuPrcCreate(void (*func)(void), u16 priority, u32 stack_size, s32 extra_size);
extern f32 bobsledRun_LayerStart[6];
extern f32 bobsledRun_LayerEnd[6];
extern f32 bobsledRun_TopPush1;
extern f32 bobsledRun_TopPush2;
extern f32 CZoomM[];
extern u16 bobsledRun_MapLineSprite;
extern u16 bobsledRun_MapGoalSprite1;
extern u16 bobsledRun_MapGoalSprite2;
extern u16 bobsledRun_MapSledSprite1;
extern u16 bobsledRun_MapSledSprite2;
extern u16 bobsledRun_DarkSprite;
extern s8 ContStkY[];
extern Vec bobsledRun_ComPoints0[];
extern Vec bobsledRun_ComPoints1[];
extern Vec bobsledRun_ComBrake0[6];
extern Vec bobsledRun_ComBrake1[6];

f32 Hu3DMotionTimeGet(s16 modelId);
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);
void sincosdf(f32 angle, f32 *sine, f32 *cosine);
void MgPlayerPushAdd(f32 dx, f32 dz, f32 dist);
void bobsledRun_SledPush(MgPlayerData *work, f32 x, f32 z, f32 otherX, f32 otherZ);
f32 HuAngleWrap(f32 angle);
s32 bobsledRun_SledHit(omObjData *obj, f32 x, f32 y, f32 z);
void bobsledRun_WallHit(omObjData *obj);
void MgPlayerWallCheck(omObjData *obj, f32 *pos, f32 arg2);
s32 MgPlayerAreaCheck(Vec *pos, MgObjWork *work);
void Hu3DGridHitCheck(s16 model, HmfHitList *list, Hu3DAnimHitFunc func, Vec *pos);
s32 MgFaceCallInsideCheck(s32 model, s16 *face, s16 (*verts)[3], Vec *pos);
s16 *Hu3DGridHitListNext(HmfHitList *list);
f32 HuFaceHeightGet(f32 x, f32 y, f32 z, s16 verts[][3], s16 *face);
void HuVecFaceNormal(s16 *a, s16 *b, s16 *c, Vec *out);
f32 MgFloorHeightGet(omObjData *obj, f32 x, f32 y, f32 z, Vec *normal);
void bobsledRun_SledTiltUpdate(omObjData *obj, Vec *normal);
void bobsledRun_CameraTilt(s8 player, Vec *normal);
f32 MgFloorHeightSelect(omObjData *obj, f32 y);
void Hu3DShadowConform(s16 modelId, Vec *normal);
void espFilePaletteScale(s16 id, f32 r, f32 g, f32 b);
void MgPlayerHitFlagSet(omObjData *obj, u8 index, s8 value);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
void bobsledRun_TurnClear(void);
f32 bobsledRun_TurnAverage(s32 team, f32 value);
s32 bobsledRun_StickSmooth(omObjData *obj);
void bobsledRun_SnowLoop(s32 unused, u8 model);
void bobsledRun_PartnerLayerSet(omObjData *obj);
s16 bobsledRun_TimerSprCreate(s32 x, s32 y);
s16 bobsledRun_RecordSprCreate(s32 x, s32 y);
void bobsledRun_MtxRotAxis(f32 (*mtx)[4], Vec *point, Vec *axis, f32 angle);
void bobsledRun_TimerDigitsSet(s16 index, s16 time);
void bobsledRun_SledTurn(omObjData *obj, Vec *normal, f32 turn);
void bobsledRun_SnowSet(omObjData *obj, s16 power, f32 minSpeed, f32 angle, f32 x, f32 y, f32 z);
f32 bobsledRun_SledFloorStandCheck(omObjData *obj, f32 angle, f32 x, f32 y, f32 z);
f32 bobsledRun_SledFloorFallCheck(omObjData *obj, f32 x, f32 y, f32 z, f32 oldY);
void bobsledRun_TimerAnimLoad(void);
void bobsledRun_RecordAnimLoad(void);
void bobsledRun_Partner0Init(omObjData *obj);
void bobsledRun_Partner1Init(omObjData *obj);
void bobsledRun_StageInit(omObjData *obj);
void bobsledRun_Course2Init(omObjData *obj);
void bobsledRun_Course4Init(omObjData *obj);
void bobsledRun_Course1Init(omObjData *obj);
void bobsledRun_Course3Init(omObjData *obj);
void bobsledRun_BoostInit(omObjData *obj);
void bobsledRun_CourseLayerSet(void);
void bobsledRun_Course0Init(omObjData *obj);
void bobsledRun_ComMain(omObjData *obj, s8 player, s8 pad);

extern Sled bobsledRun_Sleds[2];
extern f32 bobsledRun_CameraRotX;

// Angle, position and range of a camera.
typedef struct CameraRange {
    /* 0x00 */ f32 rotY;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 fov;
    /* 0x10 */ f32 far;
    /* 0x14 */ f32 unk_14;
} CameraRange;

typedef struct TunnelRange1 {
    /* 0x00 */ f32 top;
    /* 0x04 */ f32 bottom;
} TunnelRange1;

typedef struct TunnelRange2 {
    /* 0x00 */ f32 top;
    /* 0x04 */ f32 bottom;
} TunnelRange2;

// MgPlayerData as SledPlayerInit and StateSet use it.
typedef struct SledPlayerWork {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ s8 unk_01;
    /* 0x02 */ s8 unk_02;
    /* 0x03 */ s8 unk_03;
    /* 0x04 */ char unk_04[0x48];
    /* 0x4C */ f32 airSpeedScale;
    /* 0x50 */ char unk_50[0x2];
    /* 0x52 */ s8 motionLockF;
    /* 0x53 */ s8 floorNo;
    /* 0x54 */ char unk_54[0x2];
    /* 0x56 */ u8 padNo;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ char unk_59[0x7];
    /* 0x60 */ s32 cameraYaw;
    /* 0x64 */ char unk_64[0x2C];
    /* 0x90 */ f32 tiltX;
    /* 0x94 */ f32 tiltY;
    /* 0x98 */ f32 tiltZ;
    /* 0x9C */ char unk_9C[0x8];
    /* 0xA4 */ f32 speedScale;
    /* 0xA8 */ char unk_A8[0x9];
    /* 0xB1 */ s8 unk_B1;
    /* 0xB2 */ s8 unk_B2;
    /* 0xB3 */ char unk_B3[0x9];
    /* 0xBC */ f32 throwScale;
    /* 0xC0 */ u16 loopCount;
} SledPlayerWork;

typedef struct CourseWork {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ f32 slowdown;
} CourseWork;

typedef struct PartnerWork {
    /* 0x00 */ char unk_00[0x58];
    /* 0x58 */ s8 playerNo;
} PartnerWork;

typedef struct CameraObj {
    /* 0x00 */ char unk_00[0x4C];
    /* 0x4C */ u8 cameraNum;
} CameraObj;

// MgPlayerData as GameMain uses it.
typedef struct {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk_44[0x14];
    /* 0x58 */ s8 playerNo;
} SledGameWork;

extern s16 MgWallHitNum;
extern u8 MgShadowType;
extern f32 MgSpeedStop;
extern f32 MgFallTimeMax;
extern u16 ContBtn[4];
extern CameraRange omOutViewData[8];
extern s16 mgBlinkHoldCnt;
extern u8 omAllPauseF;
extern s8 bobsledRun_WinnerNo;
extern s8 bobsledRun_LoserNo;
extern f32 bobsledRun_CameraRoll[2];
extern s32 bobsledRun_IsDarkShown;
extern TunnelRange1 bobsledRun_Tunnel1;
extern TunnelRange2 bobsledRun_Tunnel2;
extern u32 bobsledRun_IntroTimer;
extern s32 bobsledRun_RaceTimer;
extern s32 bobsledRun_ResultTimer;
extern s32 bobsledRun_ExitTimer;
extern s32 bobsledRun_WinnerTimer;
extern s32 bobsledRun_Result;
extern s32 bobsledRun_IsMusicStarted;

void MgPlayerPosSave(s32);
void MgPlayerFallSpeedSet(s32, f32);
void MgPlayerHeightSet(s32, f32);
void MgPlayerPunchReachSet(s32, f32);
void MgPlayerHitReachSet(s32, f32);
void MgObjTransSet(s32, f32, f32, f32);
void MgPlayerSePlay(s32, s32);
s32 MgStickSmooth(omObjData *, s16, s16);
void MgStickClamp(s32, s32);
s32 MgPlayerStateGet(s32);
s32 MgPlayerMotionForce(s32, u16);
void espTPLvlFadeSet(u16, s32, s32, s32);
f32 Hu3DMotionShiftTimeGet(s16);
s32 HuVecNormalizeCheck(s32);
void MgModelVtxBufCopy(s16);
void GWMgRecordSet(s32, s32);
void HuAudFXPitchSet(s16, s16);
void HuAudFXStopAll(void);
void* bobsledRun_CourseGet(Object* work);
void bobsledRun_ExitAfterFade(void);
void bobsledRun_GameMain(omObjData *gameObj);
void bobsledRun_SledMain(omObjData *obj);
void bobsledRun_SledPlayerInit(omObjData *obj, s32 dir, s32 file, u16 playerNo, u16 attr1, u16 attr2);
void bobsledRun_DriverInit(omObjData *obj, s32 dir, s32 modelFile, u16 team);
void bobsledRun_PartnerInit(omObjData *obj, s32 dir, s32 modelFile, u16 player, u16 team);
void bobsledRun_SledLayerSet(omObjData *obj);
void bobsledRun_Driver0Init(omObjData *obj);
void bobsledRun_Driver1Init(omObjData *obj);
void bobsledRun_CameraMain(CameraObj *obj);
void bobsledRun_SpeedLimit(MgPlayerData *work);
void bobsledRun_StateSet(omObjData *obj);
void bobsledRun_TeamInit(void);
void bobsledRun_DriverMain(omObjData *obj);
void bobsledRun_SledEnd(omObjData *obj);
void bobsledRun_PartnerMain(omObjData *obj);
