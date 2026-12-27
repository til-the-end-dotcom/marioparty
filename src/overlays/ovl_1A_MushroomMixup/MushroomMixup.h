#include "macros.h"
#include "common.h"
#include "engine/ovlman.h"

#define NUM_OF_MUSHROOMS 7

extern u16 mushroomMixup_CameraTimer;
extern f32 mushroomMixup_CameraStepX;
extern f32 mushroomMixup_CameraStepY;
extern f32 mushroomMixup_CameraStepZ;
extern f32 mushroomMixup_CameraStepZoom;

extern u16 mushroomMixup_FishesBusy; // one bit for each fish
extern s32 mushroomMixup_UnusedOrder;

extern s32 mushroomMixup_MushroomsStopped; // one bit for each mushroom

// Another view of MgPlayerData.
typedef struct PlayerWork {
    /* 0x00 */ char unk_00[0x23];
    /* 0x23 */ u8 splash;
    /* 0x24 */ char unk_24[0x14];
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk_44[0x4];
    /* 0x48 */ f32 radius;
    /* 0x4C */ char unk_4C[0x6];
    /* 0x52 */ s8 motionLockF;
    /* 0x53 */ s8 floorNo;
    /* 0x54 */ s8 hitObjNo;
    /* 0x55 */ char unk_55[0x1];
    /* 0x56 */ s8 padNo;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ char unk_59[0x4B];
    /* 0xA4 */ f32 speedScale;
    /* 0xA8 */ char unk_A8[0xB];
    /* 0xB3 */ s8 unk_B3;
} PlayerWork;

// The files of a character.
typedef struct FishData {
    /* 0x00 */ f32 mouthAngle;
    /* 0x04 */ f32 swimAngle;
    /* 0x08 */ f32 waveAngle;
    /* 0x0C */ f32 speed;
    /* 0x10 */ u16 mouthStep;
    /* 0x12 */ char unk_12[0x2];
} FishData;

// What a player needs to be moved by the computer, and the real stick and buttons while it does so.
typedef struct ComData {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 state;
    /* 0x04 */ u16 level;
    /* 0x06 */ u16 color;
    /* 0x08 */ u16 waitTimer;
    /* 0x0A */ u16 timer;
    /* 0x0C */ u16 mushroomNo;
    /* 0x0E */ s16 stickX;
    /* 0x10 */ s16 stickY;
    /* 0x12 */ s16 buttonTrg;
    /* 0x14 */ s16 button;
    /* 0x16 */ s16 savedStickX;
    /* 0x18 */ s16 savedStickY;
    /* 0x1A */ s16 savedButtonTrg;
    /* 0x1C */ s16 savedButton;
    /* 0x1E */ char unk_1E[0x2];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 jumpX;
    /* 0x2C */ char unk_2C[0x4];
    /* 0x30 */ f32 jumpZ;
} ComData;

typedef struct MushroomBase {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ char unk_04[0x2];
    /* 0x06 */ f32 unk_06;
    /* 0x0A */ char unk_0A[0x8];
    /* 0x12 */ s32 unk_12;
    /* 0x16 */ char unk_16[0x2];
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ char unk_1A[0x8];
    /* 0x22 */ s16 unk_22;
} MushroomBase;

typedef struct Mushroom {
    /* 0x00 */ s32 obj;
    /* 0x04 */ u16 floorNo;
    /* 0x06 */ u16 color;
    /* 0x08 */ s16 state;
    /* 0x0A */ char unk_0A[0x2];
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 topY;
    /* 0x14 */ f32 x;
    /* 0x18 */ f32 y;
    /* 0x1C */ f32 z;
    /* 0x20 */ s16 model;
    /* 0x22 */ char unk_22[0x2];
} Mushroom;

typedef struct MotionData {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ s16 endTime;
    /* 0x04 */ char unk_04[0x14];
} MotionData;

typedef struct MushroomWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ u8 no;
} MushroomWork;

typedef struct StandWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} StandWork;

typedef struct WaterWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} WaterWork;

extern f32 MgSpeedStop;
extern MotionData *Hu3DMotionData;
extern u16 ContBtn[4];
extern s8 ContStkY[4];
extern u8 omAllPauseF;
extern s8 mushroomMixup_FlagStep;
extern s8 mushroomMixup_IsNextColorSet;
extern s8 mushroomMixup_IsStepStarted;
extern s8 mushroomMixup_Unused;
extern s16 mushroomMixup_StepTimer;
extern s16 mushroomMixup_SoundTimer;
extern s16 mushroomMixup_RoundNum;
extern s32 mushroomMixup_OverCount;
extern s32 mushroomMixup_VibrateTimers[4];
extern u32 mushroomMixup_IntroStep;
extern s32 mushroomMixup_IntroTimer;
extern s32 mushroomMixup_IsFinishShown;
extern u32 mushroomMixup_ExitStep;
extern s32 mushroomMixup_ExitTimer;
extern s32 mushroomMixup_RippleModel;
extern s32 mushroomMixup_FishModel1;
extern s32 mushroomMixup_IsRising; // 1: the mushrooms are on the way up
extern s32 mushroomMixup_IsMoveSoundDone;
extern s32 mushroomMixup_IsTurned; // 1: the mushrooms have been at the bottom
extern s32 mushroomMixup_SafeColor; // color of the mushroom that stays
extern s32 mushroomMixup_ShownColor; // color that the computer players have seen
extern s32 mushroomMixup_FlagColor;
extern u32 mushroomMixup_NextColor;
extern s32 mushroomMixup_FishModel2;
extern s32 mushroomMixup_FishModel3;
extern s32 mushroomMixup_FishModel4;
extern s32 mushroomMixup_FishModel5;
extern s32 mushroomMixup_FishModel6;
extern f32 mushroomMixup_WaterScrollX;
extern f32 mushroomMixup_WaterScrollY;
extern FishData mushroomMixup_Fishes[2];
extern PlayerWork *mushroomMixup_PlayerWorks[4];
extern s16 mushroomMixup_FlagTime; // how long a flag stays up; it gets shorter
extern s16 mushroomMixup_SinkTimes[5];
extern u16 mushroomMixup_PlayersInWater; // one bit for each player, until a fish has carried the player away
extern omObjData *mushroomMixup_FishObjs[1];
extern ComData mushroomMixup_Coms[3];
extern MushroomBase mushroomMixup_MushroomBase[1]; // place before Mushrooms and the variables around it; the code counts from here
extern u16 mushroomMixup_FishCalls; // one bit for each player who waits for a fish
extern omObjData *mushroomMixup_PlayerObjs[4];
extern f32 mushroomMixup_MushroomExtraSpeed;
extern Mushroom mushroomMixup_Mushrooms[0];
extern Mushroom mushroomMixup_Mushroom2[0]; // the second of Mushrooms
extern Mushroom mushroomMixup_Mushroom3[0];
extern Mushroom mushroomMixup_Mushroom4[0];
extern Mushroom mushroomMixup_Mushroom5[0];
extern Mushroom mushroomMixup_Mushroom6[0];
extern Mushroom mushroomMixup_Mushroom7[0];
extern s16 mushroomMixup_Winner; // 4: nobody, -1: the game goes on
extern s32 mushroomMixup_IsWaterSoundDone;
extern u16 mushroomMixup_IsControlOff;

void MgPlayerHeightSet(s32, f32);
void MgPlayerPunchReachSet(s32, f32);
void MgPlayerHitFlagSet(s32, u8, s32);
void MgObjTransSet(s32, f32, f32, f32);
s32 MgPlayerStateGet(s32);
s32 MgPlayerMotionForce(s32, u16);
void HmfSprAttrChange(s16, u8, u8);
s32 HmfSprFrameSet(s16, s32);
void Hu3DModelTexReplace(s16, s32, s32);
void Hu3DModelObjVtxColorSet(s16, s32, s32, s32, s32, s32);
f32 HuAngleWrap(f32);
f32 Hu3DMotionTimeNext(s32, s32, f32, f32, f32);
s32 omVibrate(s16, s16, s16, s16);
void mushroomMixup_OrderShuffle(void);
void mushroomMixup_GameInit(void);
void mushroomMixup_ToadModelInit(u16 modelId);
void mushroomMixup_MushroomTexLoad(void);
void mushroomMixup_MushroomTexSet(u16 modelId, s32 color);
void mushroomMixup_SoundPlay(s16 sound);
s32 mushroomMixup_FlagMotion(u8 modelId, u8 step, u8 isRestart, u8 leftColor, u8 rightColor);
s32 mushroomMixup_MushroomStopCheck(void);
void mushroomMixup_ToadMain(omObjData *obj);
void mushroomMixup_MushroomMain(omObjData *obj);
u8 mushroomMixup_PlayerOutCheck(omObjData* obj);
void mushroomMixup_PlayerSink(omObjData *obj);
s32 mushroomMixup_PlayerStandCheck(u16 no);
s32 mushroomMixup_WinnerGet(void);
void mushroomMixup_ComInit(omObjData *obj);
f32 mushroomMixup_ComAvoidAngleGet(omObjData *obj, f32 x, f32 z);
void mushroomMixup_ComMain(omObjData *self);
void mushroomMixup_WinnerCameraMain(omObjData* obj);
void mushroomMixup_WinnerCameraInit(omObjData *obj);
void mushroomMixup_ModelPosSet(omObjData *obj, s32 modelNo);
void mushroomMixup_PlayerMain(omObjData *obj);
void mushroomMixup_GameMain(void);
void mushroomMixup_StandInit(omObjData *obj);
void mushroomMixup_WaterMain(omObjData *obj);
void mushroomMixup_WaterInit(omObjData *obj);
void mushroomMixup_MushroomInit(omObjData *obj, Mushroom *mushroom, s32 file, s16 no, s32 pos);
void mushroomMixup_PlayerInit(omObjData *obj, s32 dir, s32 file, u16 no, f32 angle, s32 partner);
void mushroomMixup_ToadInit(omObjData *obj);
void mushroomMixup_RippleMain(omObjData *obj);
void mushroomMixup_RippleInit(omObjData *obj, Vec3f *pos, s32 no);
void mushroomMixup_RippleDataFree(omObjData* obj);
void mushroomMixup_FishCall(void);
void mushroomMixup_FishMain(omObjData *obj);
void mushroomMixup_FishInit(omObjData *obj, u16 no);
void mushroomMixup_Player1Init(omObjData *obj);
void mushroomMixup_Player2Init(omObjData *obj);
void mushroomMixup_Player3Init(omObjData *obj);
void mushroomMixup_Player4Init(omObjData *obj);
void mushroomMixup_Mushroom1Init(omObjData *obj);
void mushroomMixup_Mushroom2Init(omObjData *obj);
void mushroomMixup_Mushroom3Init(omObjData *obj);
void mushroomMixup_Mushroom4Init(omObjData *obj);
void mushroomMixup_Mushroom5Init(omObjData *obj);
void mushroomMixup_Mushroom6Init(omObjData *obj);
void mushroomMixup_Mushroom7Init(omObjData *obj);
void mushroomMixup_Ripple1Init(omObjData *obj);
void mushroomMixup_Ripple2Init(omObjData *obj);
void mushroomMixup_Ripple3Init(omObjData *obj);
void mushroomMixup_Ripple4Init(omObjData *obj);
void mushroomMixup_Ripple5Init(omObjData *obj);
void mushroomMixup_Ripple6Init(omObjData *obj);
void mushroomMixup_Ripple7Init(omObjData *obj);
