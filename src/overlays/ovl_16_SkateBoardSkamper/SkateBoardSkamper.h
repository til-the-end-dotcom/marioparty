#ifndef _SKATEBOARDSKAMPER_H_
#define _SKATEBOARDSKAMPER_H_

#include "common.h"

#define OM_OBJ_TAG 31000 // tag of memory that is freed together with the objects
#define OBJ_WORK_ALLOC(obj, type)                             \
    do {                                                      \
        (obj)->data = HuMemAllocTag(sizeof(type), OM_OBJ_TAG); \
        memset((obj)->data, 0, sizeof(type));    \
    } while (0)
#define OM_STAT_NO_PAUSE 0x20 // keeps running during that pause
#define OM_STAT_NO_ALL_PAUSE 0x80 // keeps running during omAllPause
#define HU3D_ATTR_DISPOFF 0x4 // not drawn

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
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 flags;
    /* 0x02 */ char pad02[0xA];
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
    /* 0x68 */ s32 *work;
} MgItemWork;

// The area of a camera: only what is inside is drawn.
typedef struct {
    /* 0x00 */ f32 rot;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 fov;
    /* 0x10 */ f32 len;
    /* 0x14 */ f32 dist;
} HmfGridCone;

// The faces of a model that a hit function accepted.
typedef struct {
    /* 0x00 */ s16 **faces;
    /* 0x04 */ u16 count;
    /* 0x06 */ u16 index; // next face to read
} HmfHitList;

// Gets the number of vertices of a face, the vertex numbers, the vertices of the model and the position to test.
typedef s32 (*Hu3DAnimHitFunc)();

extern s32 skateBoardSkamper_Order[];
extern HmfGridCone omOutViewDataSingle;
extern u32 skateBoardSkamper_IntroTimer;
extern u8 omAllPauseF;
extern s32 skateBoardSkamper_PlayTime;
extern u8 skateBoardSkamper_Ranks[];
extern u8 skateBoardSkamper_IsIslandLost;
extern u8 skateBoardSkamper_IsWinnerFound;
extern s8 skateBoardSkamper_Winner;
extern u8 skateBoardSkamper_GoalCount;
extern Vec skateBoardSkamper_WinnerPos;
extern u32 skateBoardSkamper_EndTimer;
extern s32 skateBoardSkamper_UnusedTimer;
extern u16 MgObjNum;
extern f32 mgAirSpeedScaleDef;
extern f32 MgSpeedMax;
extern f32 MgSpeedSlow;
extern f32 MgSpeedWalk;
extern f32 MgSpeedRun;
extern omObjData *MgFloorObjs[];
extern omObjData *MgObjs[];
extern f32 MgFloorPushX;
extern f32 MgFloorPushZ;
extern u8 MgStageObjNo;
extern u8 MgFloorNoCur;
extern f32 MgJumpSpeed;
extern Process *HuPrcCreate(void (*func)(void), u16 priority, u32 stack_size, s32 extra_size);

s32 skateBoardSkamper_UnrankedCheck(s32 count, s32 player);
void MgObjSpriteModelSet(omObjData *obj, s32 dataNum, s32 sprArg, s32 sprAttr);
void skateBoardSkamper_RankSet(void);
void skateBoardSkamper_WaterWave();
void HuAudFXStopAll(s16 frames);
void skateBoardSkamper_OutView(omObjData *obj);
void MgPlayerWallCheck(omObjData *, f32 *, f32);
s32 MgPlayerAreaCheck(Vec *pos, MgObjWork *work);
void Hu3DGridHitCheck(s16 model, HmfHitList *list, Hu3DAnimHitFunc func, Vec *pos);
s32 MgFaceCallInsideCheck(s32 model, s16 *face, s16 (*verts)[3], Vec *pos);
s16 *Hu3DGridHitListNext(HmfHitList *list);
f32 HuFaceHeightGet(f32 x, f32 y, f32 z, s16 verts[][3], s16 *face);
void HuVecFaceNormal(s16 *a, s16 *b, s16 *c, Vec *out);
f32 MgFloorHeightGet(omObjData *obj, f32 x, f32 y, f32 z, Vec *normal);
s32 MgPlayerMotionForce(omObjData *obj, u16 motion);
void Hu3DShadowConform(s16 modelId, Vec *normal);
void skateBoardSkamper_PlayerTiltUpdate(omObjData *obj, Vec *normal);
s32 skateBoardSkamper_RankGet(s32 player);
MgItemWork *skateBoardSkamper_CoinInit(omObjData *obj, s32 file, f32 x, f32 y, f32 z, s32 type, s32 flags);
void skateBoardSkamper_GameMain(omObjData *obj);
void skateBoardSkamper_OvlEntry(void);
f32 skateBoardSkamper_PlayerFloorStandCheck(omObjData *obj, f32 angle, f32 x, f32 y, f32 z);

extern s16 skateBoardSkamper_BreakSound;
extern u8 skateBoardSkamper_FallRank;
extern f32 skateBoardSkamper_CameraZ;
extern u8 MgShadowType;

// The files of a character.
typedef struct TexSize {
    /* 0x00 */ u16 width;
    /* 0x02 */ s16 height;
} TexSize;

typedef struct StageWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} StageWork;

typedef struct StartWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} StartWork;

typedef struct GoalWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} GoalWork;

typedef struct Road1Work {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} Road1Work;

typedef struct Road2Work {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} Road2Work;

typedef struct Road3Work {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} Road3Work;

typedef struct Road4Work {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} Road4Work;

typedef struct Road5Work {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} Road5Work;

typedef struct Road6Work {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} Road6Work;

typedef struct Hurdle1Work {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} Hurdle1Work;

typedef struct Hurdle2Work {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} Hurdle2Work;

typedef struct Hurdle3Work {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} Hurdle3Work;

// Another view of MgPlayerData.
typedef struct PlayerWork {
    /* 0x00 */ s8 hitFlags;
    /* 0x01 */ char unk_01[0x37];
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ char unk_40[0xC];
    /* 0x4C */ f32 airSpeedScale;
    /* 0x50 */ char unk_50[0x3];
    /* 0x53 */ s8 floorNo;
    /* 0x54 */ char unk_54[0x2];
    /* 0x56 */ u8 padNo;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ s8 playerNo;
} PlayerWork;

extern f32 MgFriction;
extern f32 MgGravity;
extern f32 MgTurnDiv;
extern f32 MgSpeedStop;
extern f32 MgFallTimeMax;
extern s16 mgBlinkHoldCnt;
extern s8 ContStkY[4];
extern f32 skateBoardSkamper_JumpTilts[4];
extern f32 skateBoardSkamper_Road1Z[4];
extern f32 skateBoardSkamper_Road2Z[4];
extern f32 skateBoardSkamper_Road3Z[4];
extern f32 skateBoardSkamper_Road4Z[4];
extern f32 skateBoardSkamper_Road5Z[4];
extern f32 skateBoardSkamper_Road6Z[4];
extern f32 skateBoardSkamper_Hurdle1Z[4];
extern f32 skateBoardSkamper_Hurdle2Z[3];
extern f32 skateBoardSkamper_Hurdle3Z[4];
extern f32 skateBoardSkamper_PushSpeed[4];
extern f32 skateBoardSkamper_SpeedLoss[4];
extern s32 skateBoardSkamper_ResultTimer;
extern f32 skateBoardSkamper_WaterScrollX;
extern f32 skateBoardSkamper_WaterScrollY;
extern f32 skateBoardSkamper_WaveTime;
extern s32 skateBoardSkamper_RoadStep;
extern s32 skateBoardSkamper_BreakEffectNo;
extern s32 skateBoardSkamper_RoadRound;
extern u8 skateBoardSkamper_IsStartShown;
extern f32 skateBoardSkamper_Hurdle1Speed0;
extern f32 skateBoardSkamper_Hurdle1Speed1;
extern f32 skateBoardSkamper_Hurdle1Speed2;
extern f32 skateBoardSkamper_Hurdle1Speed3;
extern f32 skateBoardSkamper_Hurdle1Y1;
extern f32 skateBoardSkamper_Hurdle1Y2;
extern f32 skateBoardSkamper_Hurdle1Y3;
extern f32 skateBoardSkamper_Hurdle1Rot1;
extern f32 skateBoardSkamper_Hurdle1Rot2;
extern f32 skateBoardSkamper_Hurdle1Rot3;
extern s32 skateBoardSkamper_Hurdle1Count;
extern f32 skateBoardSkamper_Hurdle2Speed0;
extern f32 skateBoardSkamper_Hurdle2Speed1;
extern f32 skateBoardSkamper_Hurdle2Speed2;
extern f32 skateBoardSkamper_Hurdle2Speed3;
extern f32 skateBoardSkamper_Hurdle2Y1;
extern f32 skateBoardSkamper_Hurdle2Y2;
extern f32 skateBoardSkamper_Hurdle2Y3;
extern f32 skateBoardSkamper_Hurdle2Rot1;
extern f32 skateBoardSkamper_Hurdle2Rot2;
extern f32 skateBoardSkamper_Hurdle2Rot3;
extern s32 skateBoardSkamper_Hurdle2Count;
extern f32 skateBoardSkamper_Hurdle3Speed0;
extern f32 skateBoardSkamper_Hurdle3Speed1;
extern f32 skateBoardSkamper_Hurdle3Speed2;
extern f32 skateBoardSkamper_Hurdle3Speed3;
extern f32 skateBoardSkamper_Hurdle3Y1;
extern f32 skateBoardSkamper_Hurdle3Y2;
extern f32 skateBoardSkamper_Hurdle3Y3;
extern f32 skateBoardSkamper_Hurdle3Rot1;
extern f32 skateBoardSkamper_Hurdle3Rot2;
extern f32 skateBoardSkamper_Hurdle3Rot3;
extern s32 skateBoardSkamper_Hurdle3Count;
extern s16 skateBoardSkamper_BreakEffect2;
extern s16 skateBoardSkamper_BreakEffect4;
extern s16 skateBoardSkamper_BreakEffect6;
extern s16 skateBoardSkamper_BreakEffect1;
extern s16 skateBoardSkamper_BreakEffect3;
extern s16 skateBoardSkamper_BreakEffect5;
extern TexSize skateBoardSkamper_WaterTexSize;
extern s16 skateBoardSkamper_UnusedModel; // loaded, but never shown
extern s16 skateBoardSkamper_WinSounds[535];

f32 MgFloorFallCheck(s32, f32, f32, f32, f32);
void MgPlayerPosSave(s32);
void MgPlayerSubModelCreate(s32, u16, s32, s32, f32);
void MgPlayerHitFlagSet(s32, u8, s32);
void MgObjTransSet(s32, f32, f32, f32);
s32 MgStickSmooth(omObjData *, s16, s16);
void MgStickClamp(s32, s32);
s32 MgPlayerStateGet(s32);
f32 Hu3DMotionTimeGet(s16);
f32 Hu3DMotionShiftTimeGet(s16);
void Hu3DModelTexReplace(s16, s32, s32);
void Hu3DModelObjTexScrollSet(s16, f32, f32, u16, s32, s32, s32);
s32 omVibrate(s16, s16, s16, s16);
void skateBoardSkamper_ExitWait(omObjData *obj);
void skateBoardSkamper_MessageMain(omObjData *obj, u8 state, s32 time);
void skateBoardSkamper_CameraMain(omObjData *obj);
void skateBoardSkamper_StageInit(omObjData *obj);
void skateBoardSkamper_StartInit(omObjData *obj);
void skateBoardSkamper_GoalInit(omObjData *obj);
void skateBoardSkamper_Road1Init(omObjData *obj);
void skateBoardSkamper_Road2Init(omObjData *obj);
void skateBoardSkamper_Road3Init(omObjData *obj);
void skateBoardSkamper_Road4Init(omObjData *obj);
void skateBoardSkamper_Road5Init(omObjData *obj);
void skateBoardSkamper_Road6Init(omObjData *obj);
void skateBoardSkamper_Hurdle1Init(omObjData *obj);
void skateBoardSkamper_Hurdle2Init(omObjData *obj);
void skateBoardSkamper_Hurdle3Init(omObjData *obj);
void skateBoardSkamper_PlayerInit(omObjData *obj, s32 dir, s32 file, s32 headFile, u16 no, f32 x, f32 y, f32 z);
void skateBoardSkamper_Player1Init(omObjData *obj);
void skateBoardSkamper_Player2Init(omObjData *obj);
void skateBoardSkamper_Player3Init(omObjData *obj);
void skateBoardSkamper_Player4Init(omObjData *obj);
void skateBoardSkamper_Coin1Init(omObjData *obj);
void skateBoardSkamper_Coin2Init(omObjData *obj);
void skateBoardSkamper_Coin3Init(omObjData *obj);
void skateBoardSkamper_Coin4Init(omObjData *obj);
void skateBoardSkamper_RoadMain(omObjData *obj);
void skateBoardSkamper_StartMain(omObjData *obj);
void skateBoardSkamper_GoalMain(omObjData *obj);
void skateBoardSkamper_Hurdle1Main(omObjData *obj);
void skateBoardSkamper_Hurdle2Main(omObjData *obj);
void skateBoardSkamper_Hurdle3Main(omObjData *obj);
void skateBoardSkamper_PlayerMain(omObjData *obj);
void skateBoardSkamper_RoadStepSet(s16 modelId, s16 step);
void skateBoardSkamper_RoadReset(omObjData *obj);
void skateBoardSkamper_BreakEffectMain(omObjData *obj);
void skateBoardSkamper_PlayerMove(omObjData *obj);
void skateBoardSkamper_ComMain(omObjData *self);

#endif
