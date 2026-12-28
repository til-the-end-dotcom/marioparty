#ifndef FLOWERSHOWER_H
#define FLOWERSHOWER_H

#include "common.h"

// The files of a character.
typedef struct CoinSlope {
    /* 0x00 */ f32 x;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ f32 z;
} CoinSlope;

// The rotation of a floor object.
typedef struct FloorObjView {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ f32 rotX;
    /* 0x28 */ char unk_28[0x4];
    /* 0x2C */ f32 rotZ;
} FloorObjView;

typedef struct StageWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 unk_04;
    /* 0x05 */ s8 floorNo;
} StageWork;

typedef struct WaterWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 unk_04;
    /* 0x05 */ s8 floorNo;
} WaterWork;

typedef struct FlowerWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 unk_04;
    /* 0x05 */ s8 floorNo;
} FlowerWork;

typedef struct MotionEntry {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
} MotionEntry;

// The work data of a player. The types below are other views of the same data.
typedef struct PlayerWork {
    /* 0x00 */ char unk_00[0x23];
    /* 0x23 */ u8 sprite;
    /* 0x24 */ char unk_24[0x14];
    /* 0x38 */ f32 speedY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ char unk_40[0x10];
    /* 0x50 */ s16 flags;
    /* 0x52 */ char unk_52[0x1];
    /* 0x53 */ s8 floorNo;
    /* 0x54 */ char unk_54[0x2];
    /* 0x56 */ s8 port;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ char unk_59[0x3];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ char unk_60[0x40];
    /* 0xA0 */ f32 unk_A0;
    /* 0xA4 */ char unk_A4[0x34];
    /* 0xD8 */ MotionEntry *motions;
} PlayerWork;

// The work data of a coin.
typedef struct CoinWork {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ u8 sprite2;
    /* 0x25 */ char unk_25[0xF];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ char unk_38[0x4];
    /* 0x3C */ f32 angle;
    /* 0x40 */ char unk_40[0x4];
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ char unk_4C[0x4];
    /* 0x50 */ s16 turnSpeed;
    /* 0x52 */ s8 kind;
    /* 0x53 */ char unk_53[0x9];
    /* 0x5C */ s32 timer;
    /* 0x60 */ s32 interval;
    /* 0x64 */ char unk_64[0x4];
    /* 0x68 */ s32 *coinNo;
} CoinWork;

// The work data of a coin, as CoinMove uses it.
typedef struct CoinWork2 {
    /* 0x00 */ char unk_00[0x23];
    /* 0x23 */ u8 sprite;
    /* 0x24 */ u8 sprite2;
    /* 0x25 */ char unk_25[0x13];
    /* 0x38 */ f32 speedY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ f32 friction;
    /* 0x48 */ char unk_48[0x8];
    /* 0x50 */ u16 turnSpeed;
    /* 0x52 */ u8 kind;
    /* 0x53 */ u8 floorNo;
    /* 0x54 */ u8 isActive;
    /* 0x55 */ char unk_55[0x7];
    /* 0x5C */ s32 timer;
    /* 0x60 */ s32 interval;
    /* 0x64 */ char unk_64[0x4];
    /* 0x68 */ s32 *coinNo;
} CoinWork2;

// The work data of a player.
typedef struct PlayerWork2 {
    /* 0x00 */ char unk_00[0x38];
    /* 0x38 */ f32 speedY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk_44[0xC];
    /* 0x50 */ s16 flags;
    /* 0x52 */ char unk_52[0x1];
    /* 0x53 */ s8 floorNo;
    /* 0x54 */ char unk_54[0x2];
    /* 0x56 */ u8 port;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ char unk_59[0x55];
    /* 0xAE */ u16 unk_AE;
} PlayerWork2;

typedef struct FloorWork {
    /* 0x00 */ char unk_00[0x5];
    /* 0x05 */ u8 floorNo;
} FloorWork;

extern f32 MgFriction;
extern f32 MgJumpSpeed;
extern f32 MgSpeedRun;
extern f32 MgSpeedStop;
extern f32 MgFloorPushX;
extern u16 ContBtn[4];
extern FloorObjView *D_800F2B00;
extern s8 ContStkY[4];
extern f32 MgFloorPushZ;
extern s32 flowerShower_IsSoloLanded;
extern u32 flowerShower_StartTime;
extern s32 flowerShower_TimeLeft;
extern s32 flowerShower_FinishTime;
extern s32 flowerShower_ExitTime;
extern s32 flowerShower_Result;
extern s32 flowerShower_ResultTime;
extern s32 flowerShower_SwimmerNo;
extern f32 flowerShower_SwimmerAngles[3];
extern s32 flowerShower_IntroTime;
extern s32 flowerShower_SoloPlayer;
extern s32 flowerShower_IsSoloFallen;
extern s32 flowerShower_LostCoins;
extern CoinSlope flowerShower_CoinSlopes[8];
extern f32 flowerShower_TiltX;
extern f32 flowerShower_TiltZ;

s32 MgPlayerPlayerCollide(s32, f32, f32, f32);
f32 MgFloorHeightGet(s32, f32, f32, f32, s32);
void MgPlayerFallSpeedSet(s32, f32);
void MgPlayerHeightSet(s32, f32);
void MgPlayerPunchReachSet(s32, f32);
void MgPlayerHitFlagSet(s32, u8, s32);
void MgPlayerModelDispSet(s32, u8, u8);
void MgObjSpriteModelSet(s32, s32, s32, s32);
void MgObjTransSet(s32, f32, f32, f32);
s32 MgPlayerIndexGet(s32);
s32 MgStickSmooth(s32, s32, u16);
void MgPlayerSquashUpdate(s32);
void HmfSprAttrChange(s16, u8, u8);
s32 HmfSprFrameSet(s16, s32);
f32 Hu3DMotionMaxTimeGet(s16);
f32 HuAngleWrap(f32);
s32 HuVecNormalizeCheck(s32);
void MgModelVtxBufCopy(s16);
void Hu3DShadowConform(s16, s32);
s32 omVibrate(s16, s16, s16, s16);
void flowerShower_ExitWait(void);
void flowerShower_GameMain(omObjData *obj);
void flowerShower_StageInit(omObjData *obj);
void flowerShower_WaterInit(omObjData *obj);
void flowerShower_FlowerInit(omObjData *obj);
void flowerShower_SoloInit(omObjData *obj, s32 dir, s32 file, u16 playerNo);
void flowerShower_SwimmerInit(omObjData *obj, s32 dir, s32 file, u16 playerNo, f32 x, f32 y, f32 z);
CoinWork *flowerShower_CoinInit(omObjData *obj, s32 file, f32 scale, f32 angle, s32 timer, s32 interval, s32 kind, s32 turnSpeed);
void flowerShower_Player0Init(omObjData *obj);
void flowerShower_Player1Init(omObjData *obj);
void flowerShower_Player2Init(omObjData *obj);
void flowerShower_Player3Init(omObjData *obj);
void flowerShower_Coin0Init(omObjData *obj);
void flowerShower_Coin1Init(omObjData *obj);
void flowerShower_Coin2Init(omObjData *obj);
void flowerShower_Coin3Init(omObjData *obj);
void flowerShower_Coin4Init(omObjData *obj);
void flowerShower_IntroMain(omObjData *solo);
void flowerShower_TimerCreate(void);
void flowerShower_MesMain(omObjData *obj, u8 stat, s32 time);
void flowerShower_ObjPosGet(f32 (*mtx)[4], Vec *pos, omObjData *obj);
f32 flowerShower_FloorHeightGet(omObjData *obj, f32 x, f32 y, f32 z, s32 normal);
void flowerShower_SoloComMain(omObjData *obj);
void flowerShower_SoloMain(omObjData *obj);
void flowerShower_SwimmerComMain(omObjData *obj, s16 *stickX, s16 *stickY);
void flowerShower_SwimmerMain(omObjData *obj);
void flowerShower_CoinMove(omObjData *obj);
void flowerShower_CoinMain(omObjData *obj);
void flowerShower_WaterMain(omObjData *obj);
void flowerShower_FlowerTilt(omObjData *obj, f32 rotX, f32 rotZ);
f32 flowerShower_TiltXGet(omObjData *flower);
f32 flowerShower_TiltZGet(omObjData *flower);
void flowerShower_FlowerMain(omObjData *obj);

#endif
