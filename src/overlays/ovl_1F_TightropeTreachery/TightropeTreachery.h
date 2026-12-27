#ifndef TIGHTROPETREACHERY_H
#define TIGHTROPETREACHERY_H

#include "common.h"

// One of the three who shoot.
typedef struct Shooter {
    /* 0x00 */ f32 velX;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ f32 angle;
    /* 0x0C */ f32 comStickAngle;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 comAimError;
    /* 0x1C */ s32 comTimer;
    /* 0x20 */ s32 straightTimer;
    /* 0x24 */ s16 comButtons;
    /* 0x26 */ s16 comOldButtons;
    /* 0x28 */ u16 no;
    /* 0x2A */ s16 hitTimer;
    /* 0x2C */ s8 unk_2C;
    /* 0x2D */ char unk_2D[0x7];
    /* 0x34 */ s8 unk_34;
    /* 0x35 */ char unk_35[0x7];
    /* 0x3C */ s8 padNo;
    /* 0x3D */ s8 playerNo;
    /* 0x3E */ s8 unk_3E;
    /* 0x3F */ char unk_3F[0x1];
    /* 0x40 */ s8 bobAngle;
    /* 0x41 */ s8 bobDir;
    /* 0x42 */ s8 isLocked;
    /* 0x43 */ s8 isComPlaceSet;
    /* 0x44 */ s8 comPlace;
    /* 0x45 */ s8 isComAiming;
    /* 0x46 */ s8 isResultMotion;
    /* 0x47 */ char unk_47[0x1];
} Shooter;

typedef struct ComPlace {
    /* 0x00 */ f32 angle;
    /* 0x04 */ s8 isTaken[4];
} ComPlace;

typedef struct PlayerSounds {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ char unk_1A[0x2];
} PlayerSounds;

typedef struct FishShape {
    /* 0x00 */ u8 no1;
    /* 0x01 */ u8 no2;
} FishShape;

// A thing that flies with the wind.
typedef struct Leaf {
    /* 0x00 */ s8 isActive;
    /* 0x01 */ char unk_01[0x3];
    /* 0x04 */ f32 speedX;
    /* 0x08 */ f32 speedZ;
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 z;
    /* 0x18 */ s32 swingAngle;
    /* 0x1C */ f32 tilt;
    /* 0x20 */ s8 tiltDir;
    /* 0x21 */ char unk_21[0x3];
    /* 0x24 */ f32 rotY;
} Leaf;

typedef struct LeafRange1 {
    /* 0x00 */ f32 min;
    /* 0x04 */ f32 max;
} LeafRange1;

typedef struct LeafRange2 {
    /* 0x00 */ f32 min;
    /* 0x04 */ f32 max;
} LeafRange2;

typedef struct TexSize {
    /* 0x00 */ u16 width;
    /* 0x02 */ u16 height;
} TexSize;

typedef struct GridData {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ f32 z;
    /* 0x0C */ char unk_0C[0x18];
} GridData;

// Another view of MgPlayerData.
typedef struct WalkerWork {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk_44[0xC];
    /* 0x50 */ s16 stateFlags;
    /* 0x52 */ char unk_52[0x6];
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ char unk_59[0x55];
    /* 0xAE */ u16 blinkTime;
} WalkerWork;

// Another view of omObjData.
typedef struct WalkerObj {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ f32 x;
    /* 0x1C */ char unk_1C[0x4];
    /* 0x20 */ f32 z;
    /* 0x24 */ char unk_24[0x2C];
    /* 0x50 */ WalkerWork *work;
} WalkerObj;

// Another view of Ball.
typedef struct HitBall {
    /* 0x00 */ s8 active;
    /* 0x01 */ s8 isFlying;
    /* 0x02 */ char unk_02[0x6];
    /* 0x08 */ s16 effect3;
} HitBall;

typedef struct HitBallWork {
    /* 0x00 */ char unk_00[0x68];
    /* 0x68 */ HitBall *ball;
} HitBallWork;

// Another view of MgPlayerData.
typedef struct WalkerData {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk_44[0x4];
    /* 0x48 */ f32 radius;
    /* 0x4C */ char unk_4C[0xA];
    /* 0x56 */ s8 padNo;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ char unk_59[0x55];
    /* 0xAE */ u16 blinkTime;
    /* 0xB0 */ char unk_B0[0x2C];
    /* 0xDC */ s32 hitFunc;
} WalkerData;

typedef struct WaterWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} WaterWork;

// Another view of MgPlayerData.
typedef struct ShooterWork {
    /* 0x00 */ char unk_00[0x4C];
    /* 0x4C */ f32 airSpeedScale;
    /* 0x50 */ char unk_50[0x2];
    /* 0x52 */ s8 motionLockF;
    /* 0x53 */ char unk_53[0xD];
    /* 0x60 */ s32 cameraYaw;
    /* 0x64 */ char unk_64[0x40];
    /* 0xA4 */ f32 speedScale;
    /* 0xA8 */ char unk_A8[0x14];
    /* 0xBC */ f32 throwScale;
    /* 0xC0 */ u16 loopCount;
    /* 0xC2 */ char unk_C2[0x22];
    /* 0xE4 */ Shooter *shooter;
} ShooterWork;

typedef struct RopeWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} RopeWork;

// Another view of Ball.
typedef struct BallData {
    /* 0x00 */ s8 active;
    /* 0x01 */ s8 isFlying;
    /* 0x02 */ u16 no;
    /* 0x04 */ s16 effect1;
    /* 0x06 */ s16 effect2;
    /* 0x08 */ s16 effect3;
    /* 0x0A */ char unk_0A[0x2];
    /* 0x0C */ f32 angle;
    /* 0x10 */ f32 dirX;
    /* 0x14 */ s32 dirY;
    /* 0x18 */ f32 dirZ;
    /* 0x1C */ f32 x;
    /* 0x20 */ f32 y;
    /* 0x24 */ f32 z;
    /* 0x28 */ f32 velY;
    /* 0x2C */ s32 timer;
    /* 0x30 */ f32 speed;
} BallData;

typedef struct BallItemWork {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ f32 height;
    /* 0x38 */ char unk_38[0x4];
    /* 0x3C */ s32 rotY;
    /* 0x40 */ char unk_40[0x4];
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 radius;
    /* 0x4C */ char unk_4C[0x6];
    /* 0x52 */ s8 type;
    /* 0x53 */ char unk_53[0x1];
    /* 0x54 */ s8 active;
    /* 0x55 */ char unk_55[0x7];
    /* 0x5C */ s32 timer;
    /* 0x60 */ s32 lifeTime;
    /* 0x64 */ char unk_64[0x4];
    /* 0x68 */ BallData *ball;
} BallItemWork;

// The files of a character.
extern f32 MgAccelDiv;
extern f32 MgFriction;
extern f32 MgJumpSpeed;
extern f32 MgGravity;
extern f32 MgAirStickDiv;
extern f32 MgTurnDiv;
extern f32 MgStickSpeedDiv;
extern f32 MgSpeedMax;
extern f32 MgSpeedRun;
extern f32 MgSpeedWalk;
extern f32 MgSpeedSlow;
extern PlayerSounds MgPlayerSeTbl[1530];
extern omObjData *MgFloorObjs[];
extern GridData *Hu3DGridTbl;
extern s16 HuPadBtnRep[14];
extern u8 omAllPauseF;
extern s16 tightropeTreachery_IsEnd;
extern s8 tightropeTreachery_IsStarted;
extern s8 tightropeTreachery_IsWalkerReady;
extern s8 tightropeTreachery_IsWaiting;
extern s8 tightropeTreachery_Result;
extern s8 tightropeTreachery_IsTimerStopped;
extern s8 tightropeTreachery_IsCameraMoving;
extern f32 tightropeTreachery_CameraStep;
extern s8 tightropeTreachery_IsResultShown;
extern s8 tightropeTreachery_IsFallen;
extern s8 tightropeTreachery_IsLeaning;
extern s8 tightropeTreachery_WasLeaning;
extern s8 tightropeTreachery_IsFalling;
extern s8 tightropeTreachery_IsGoal;
extern s8 tightropeTreachery_IsSplashDone;
extern s8 tightropeTreachery_IsMusicStopped;
extern s8 tightropeTreachery_IsGoalCameraDone;
extern s8 tightropeTreachery_GoalCameraTimer;
extern s8 tightropeTreachery_IsFallSoundDone;
extern s32 tightropeTreachery_FallTimer;
extern f32 tightropeTreachery_CameraNextZ;
extern s32 tightropeTreachery_CameraMoveTimer;
extern f32 tightropeTreachery_ShooterMoveSpeed;
extern s16 tightropeTreachery_CameraMoveCount;
extern u32 tightropeTreachery_IntroTimer;
extern s8 tightropeTreachery_IsFadeStarted;
extern s8 tightropeTreachery_IsCoinsGiven;
extern s32 tightropeTreachery_Timer;
extern s32 tightropeTreachery_ExitTimer;
extern s8 tightropeTreachery_IsExitReady;
extern s32 tightropeTreachery_EndTime;
extern s32 tightropeTreachery_EndTimer;
extern s8 tightropeTreachery_IsEndTimerOn;
extern s8 tightropeTreachery_IsAreaMoving;
extern f32 tightropeTreachery_AreaZ;
extern f32 tightropeTreachery_WaterScrollX;
extern f32 tightropeTreachery_WaterScrollY;
extern s8 tightropeTreachery_IsWindSoundOn;
extern s8 tightropeTreachery_IsWindOff;
extern f32 tightropeTreachery_WindAngles[7];
extern s8 tightropeTreachery_WindDir;
extern f32 tightropeTreachery_WindPower;
extern f32 tightropeTreachery_RopeX;
extern f32 tightropeTreachery_RopeY;
extern Leaf tightropeTreachery_Leaves[4];
extern LeafRange1 tightropeTreachery_LeafRangeX;
extern LeafRange2 tightropeTreachery_LeafRangeZ;
extern f32 tightropeTreachery_WaveAngle1;
extern f32 tightropeTreachery_WaveAngle2;
extern FishShape tightropeTreachery_FishShapes[8];
extern f32 tightropeTreachery_FishCarryPos[1];
extern Vec3f tightropeTreachery_ShooterPos[4];
extern ComPlace tightropeTreachery_ComPlaces[4];
extern f32 tightropeTreachery_FishGoalZ;
extern TexSize tightropeTreachery_WaterTexSize;
extern s16 tightropeTreachery_FishModels[];
extern s16 tightropeTreachery_CloudModels[3];
extern omObjData *tightropeTreachery_ShooterObjs[3];
extern s16 tightropeTreachery_WindSoundNo; // copy of WindSound
extern Vec2f tightropeTreachery_Wind;
extern f32 tightropeTreachery_CameraZ;
extern Shooter tightropeTreachery_Shooters[3];
extern s8 tightropeTreachery_PlayerNos[4]; // first the player on the rope
extern s8 tightropeTreachery_PlaceOrder[4];
extern f32 tightropeTreachery_CameraY;
extern f32 tightropeTreachery_CameraRotX;
extern u16 ContBtn[4];
extern s8 ContStkY[4];

void MgPlayerFallSpeedSet(s32, f32);
void MgPlayerHeightSet(s32, f32);
void MgPlayerPunchReachSet(s32, f32);
void MgPlayerHitFlagSet(s32, u8, s32);
void MgObjTransSet(s32, f32, f32, f32);
s32 MgPlayerMotionForce(s32, u16);
s32 Hu3DMotionCopy(s16, s16);
s32 tightropeTreachery_WalkerHit(WalkerObj *walkerObj, omObjData *ballObj);
void tightropeTreachery_WalkerCreate(omObjData *obj, s32 dir, s32 file, u16 playerNo, f32 x, f32 y, f32 z);
void tightropeTreachery_WalkerComMain(omObjData *obj);
void tightropeTreachery_WalkerMain(omObjData *obj);
void tightropeTreachery_GameMain(void);
void tightropeTreachery_CameraMain(void);
void tightropeTreachery_WalkerPadClear(void *work);
void tightropeTreachery_AreaMove(omObjData *obj, f32 step);
void tightropeTreachery_AreaLimit(omObjData *obj, f32 *moveX, f32 *moveZ);
u32 tightropeTreachery_RandNext(void);
void tightropeTreachery_RopeCopy(s16 modelId);
void tightropeTreachery_WindMain(void);
void tightropeTreachery_LeafMain(omObjData *obj);
void tightropeTreachery_TexScroll(s16 modelId, f32 x, f32 y, u16 width, u16 height, s32 objName);
void tightropeTreachery_WaterWave(omObjData *obj);
void tightropeTreachery_WaterMain(omObjData *obj);
void tightropeTreachery_WaterInit(omObjData *obj);
void tightropeTreachery_RopeObjMain(omObjData* obj);
void tightropeTreachery_RopeInit(omObjData *obj);
f32 tightropeTreachery_AngleGet(f32 x, f32 y);
void tightropeTreachery_FishBlend(s16 modelId, s16 modelId2, s16 modelId3, f32 rate);
void tightropeTreachery_FishMain(omObjData *obj);
void tightropeTreachery_FishModelLoad(void);
void tightropeTreachery_FishInit(omObjData *obj);
void tightropeTreachery_BallShoot(omObjData *obj);
void tightropeTreachery_ShooterPush(omObjData *obj, f32 moveX, f32 moveZ);
void tightropeTreachery_ShooterMove(omObjData *obj);
void tightropeTreachery_ShooterMain(omObjData *obj);
void tightropeTreachery_ShooterCreate(omObjData *obj, s32 dir, s32 file, u16 playerNo, f32 x, f32 y, f32 z, s16 no);
void tightropeTreachery_Shooter1Init(omObjData *obj);
void tightropeTreachery_Shooter2Init(omObjData *obj);
void tightropeTreachery_Shooter3Init(omObjData *obj);

#endif
