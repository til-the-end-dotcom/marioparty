#ifndef _BALLOONBURST_H_
#define _BALLOONBURST_H_

#include "common.h"

 // size 0x10

typedef struct M201TexSize {
    /* 0x00 */ u16 w;
    /* 0x02 */ u16 h;
} M201TexSize;

extern u8 omAllPauseF;
extern f32 balloonBurst_SkyScrollX;
extern M201TexSize balloonBurst_SkyTexSize;

void Hu3DModelObjTexScrollSet(s16, f32, f32, s32, s32, char *, s32);
void balloonBurst_Player0Init(omObjData *obj);
void balloonBurst_Player1Init(omObjData *obj);
void balloonBurst_CameraSet(f32 zoom, f32 centerX, f32 centerY, f32 centerZ, f32 rotX, f32 rotY, f32 rotZ);
void balloonBurst_Player3Init(omObjData *obj);
void balloonBurst_SkyMain(omObjData *obj);
void balloonBurst_SkyInit(omObjData *obj);
void balloonBurst_SkyMain(omObjData *obj);

extern f32 balloonBurst_SkyScrollY;

// All data of one player's pump. It is the same as BalloonBurst_Pump: the pump, five parts of the hose and the balloon.
typedef struct PumpData {
    /* 0x00 */ f32 posX;
    /* 0x04 */ f32 posY;
    /* 0x08 */ f32 posZ;
    /* 0x0C */ f32 rotX;
    /* 0x10 */ f32 rotY;
    /* 0x14 */ f32 rotZ;
    /* 0x18 */ f32 scaleX;
    /* 0x1C */ f32 scaleY;
    /* 0x20 */ f32 scaleZ;
    /* 0x24 */ char unk_24[0x1A];
    /* 0x3E */ s16 modelNo;
    /* 0x40 */ char unk_40[0x4];
    /* 0x44 */ f32 motionTime;
    /* 0x48 */ f32 motionMax;
    /* 0x4C */ f32 strokeTime;
    /* 0x50 */ f32 handle;
    /* 0x54 */ f32 air;
    /* 0x58 */ f32 swayAngle;
    /* 0x5C */ f32 swaySpeed;
    /* 0x60 */ f32 floatAngle;
    /* 0x64 */ f32 floatSpeed;
    /* 0x68 */ f32 airSpeed;
    /* 0x6C */ s16 faceStep;
    /* 0x6E */ s16 faceTimer;
    /* 0x70 */ s16 flags;
    /* 0x72 */ s16 gaugeAnim;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ char unk_88[0x8];
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ char unk_94[0x4];
    /* 0x98 */ u16 unk_98;
    /* 0x9A */ char unk_9A[0xE];
    /* 0xA8 */ f32 hoseX;
    /* 0xAC */ f32 hoseY;
    /* 0xB0 */ f32 hoseZ;
    /* 0xB4 */ char unk_B4[0x28];
    /* 0xDC */ f32 unk_DC;
    /* 0xE0 */ char unk_E0[0x6];
    /* 0xE6 */ s16 hoseModel;
    /* 0xE8 */ char unk_E8[0x14];
    /* 0xFC */ f32 hoseAir;
    /* 0x100 */ char unk_100[0x10];
    /* 0x110 */ f32 hoseAirSpeed;
    /* 0x114 */ char unk_114[0x4];
    /* 0x118 */ s16 hoseFlags;
    /* 0x11A */ char unk_11A[0x36];
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ char unk_15C[0x32];
    /* 0x18E */ s16 unk_18E;
    /* 0x190 */ char unk_190[0xBC];
    /* 0x24C */ f32 unk_24C;
    /* 0x250 */ char unk_250[0x10];
    /* 0x260 */ f32 unk_260;
    /* 0x264 */ char unk_264[0x4];
    /* 0x268 */ s16 unk_268;
    /* 0x26A */ char unk_26A[0x8A];
    /* 0x2F4 */ f32 unk_2F4;
    /* 0x2F8 */ char unk_2F8[0x10];
    /* 0x308 */ f32 unk_308;
    /* 0x30C */ char unk_30C[0x4];
    /* 0x310 */ s16 unk_310;
    /* 0x312 */ char unk_312[0x9E];
    /* 0x3B0 */ f32 unk_3B0;
    /* 0x3B4 */ char unk_3B4[0x3C];
    /* 0x3F0 */ f32 balloonX;
    /* 0x3F4 */ f32 balloonY;
    /* 0x3F8 */ f32 balloonZ;
    /* 0x3FC */ char unk_3FC[0x18];
    /* 0x414 */ f32 balloonStartX;
    /* 0x418 */ f32 balloonStartY;
    /* 0x41C */ f32 balloonStartZ;
    /* 0x420 */ f32 balloonNowX;
    /* 0x424 */ f32 balloonNowY;
    /* 0x428 */ f32 balloonNowZ;
    /* 0x42C */ s16 balloonSignal;
    /* 0x42E */ s16 balloonModel;
    /* 0x430 */ s16 burstModel;
    /* 0x432 */ s16 balloonShadow;
    /* 0x434 */ char unk_434[0x10];
    /* 0x444 */ f32 balloonAir;
    /* 0x448 */ f32 unk_448;
    /* 0x44C */ f32 unk_44C;
    /* 0x450 */ f32 balloonFloatAngle;
    /* 0x454 */ f32 balloonFloatSpeed;
    /* 0x458 */ char unk_458[0x4];
    /* 0x45C */ s16 unk_45C;
    /* 0x45E */ s16 unk_45E;
    /* 0x460 */ u16 unk_460;
    /* 0x462 */ char unk_462[0x2];
    /* 0x464 */ f32 unk_464;
    /* 0x468 */ f32 unk_468;
    /* 0x46C */ f32 unk_46C;
    /* 0x470 */ f32 unk_470;
    /* 0x474 */ f32 unk_474;
    /* 0x478 */ f32 burstSpeed;
    /* 0x47C */ f32 burstSpread;
    /* 0x480 */ f32 burstShrink;
    /* 0x484 */ f32 unk_484;
    /* 0x488 */ s32 unk_488;
    /* 0x48C */ f32 unk_48C;
    /* 0x490 */ u16 unk_490;
    /* 0x492 */ u16 hitNum;
    /* 0x494 */ u16 hitFlags;
    /* 0x496 */ s16 hitBalloon;
} PumpData;

// The files of a character.
typedef struct CharPumpData {
    /* 0x00 */ s16 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 pumpZ;
    /* 0x0C */ f32 balloonZ;
} CharPumpData;

typedef struct BurstSpr {
    /* 0x00 */ u16 sprite;
    /* 0x02 */ char unk_02[0x2];
    /* 0x04 */ f32 frame;
    /* 0x08 */ f32 angle;
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 speedX;
    /* 0x1C */ f32 speedY;
    /* 0x20 */ f32 scaleX;
    /* 0x24 */ f32 scaleY;
    /* 0x28 */ f32 scaleSpeedX;
    /* 0x2C */ f32 scaleSpeedY;
    /* 0x30 */ f32 time;
    /* 0x34 */ s16 alpha;
    /* 0x36 */ u8 isPumpHidden;
    /* 0x37 */ char unk_37[0x1];
} BurstSpr;

typedef struct PreloadModels {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
} PreloadModels;

typedef struct MotionLength {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ s16 length;
    /* 0x04 */ char unk_04[0x14];
} MotionLength;

// The work data of a player.
typedef struct PumpPlayer {
    /* 0x00 */ u16 playerNo;
    /* 0x02 */ s8 port;
    /* 0x03 */ u8 pumpNo;
    /* 0x04 */ s8 isBlink;
    /* 0x05 */ char unk_05[0x3];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 motionTime;
    /* 0x10 */ f32 motionMax;
    /* 0x14 */ char unk_14[0x2];
    /* 0x16 */ s16 comNumMin;
    /* 0x18 */ u16 comNumRange;
    /* 0x1A */ u16 comWaitRange;
    /* 0x1C */ s16 comFlags;
    /* 0x1E */ u16 comNum;
    /* 0x20 */ u16 comCount;
    /* 0x22 */ u16 comWaitTimer;
    /* 0x24 */ s16 sound;
    /* 0x26 */ u16 isStarted;
} PumpPlayer;

// The work number of an object.
typedef struct PumpObjView {
    /* 0x00 */ char unk_00[0x4C];
    /* 0x4C */ u8 pumpNo;
} PumpObjView;

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f rot;
    /* 0x18 */ Vec3f scale;
    /* 0x24 */ Vec3f startPos;
    /* 0x30 */ char unk_30[0xC];
    /* 0x3C */ u16 signal;
    /* 0x3E */ s16 modelNo;
    /* 0x40 */ char unk_40[4];
    /* 0x44 */ f32 motionTime;
    /* 0x48 */ f32 motionMax;
    /* 0x4C */ f32 strokeTime;
    /* 0x50 */ f32 handle;
    /* 0x54 */ f32 air;
    /* 0x58 */ f32 swayAngle;
    /* 0x5C */ f32 swaySpeed;
    /* 0x60 */ f32 floatAngle;
    /* 0x64 */ f32 floatSpeed;
    /* 0x68 */ f32 airSpeed;
    /* 0x6C */ s16 faceStep;
    /* 0x6E */ s16 faceTimer;
    /* 0x70 */ u16 flags;
    /* 0x72 */ s16 gaugeAnim;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ char unk_88[0xC];
    /* 0x94 */ f32 shake;
    /* 0x98 */ f32 shakeMax;
    /* 0x9C */ f32 shakeSpeed;
    /* 0xA0 */ u16 shakeTime;
    /* 0xA4 */ s32 unk_A4;
} BalloonBurst_Seg;

typedef struct {
    BalloonBurst_Seg seg[7];
} BalloonBurst_Pump;

extern u8 omOvlChangeF;
extern MotionLength *Hu3DMotionData;
extern u16 ContBtn[4];
extern s16 gNumOfControllers;
extern s16 balloonBurst_FaceAnimNos[3];
extern s16 balloonBurst_BurstFaceNo;
extern u16 balloonBurst_FaceAnimTimes[8];
extern BurstSpr balloonBurst_BurstSprs[9];
extern Vec3f balloonBurst_PlayerPos[];
extern s16 balloonBurst_SoundPans[4];
extern CharPumpData balloonBurst_CharPumpTbl[6];
extern s16 balloonBurst_GaugeFrames[9];
extern s16 balloonBurst_Winners[4];
extern u16 balloonBurst_WinnerNum;
extern u16 balloonBurst_BurstEndTimer;
extern u16 balloonBurst_BurstWaitTimer;
extern f32 balloonBurst_CameraRotDiff;
extern f32 balloonBurst_CameraSpeedX;
extern f32 balloonBurst_CameraSpeedY;
extern f32 balloonBurst_CameraSpeedZ;
extern f32 balloonBurst_CameraRotStart;
extern f32 balloonBurst_CameraGoalX;
extern f32 balloonBurst_CameraGoalY;
extern f32 balloonBurst_CameraGoalZ;
extern f32 balloonBurst_CameraCurve; // falls from 90 to 0, makes the turn of the camera slower at the end
extern f32 balloonBurst_CameraUnusedAngle; // not used
extern f32 balloonBurst_CameraUnusedSpeed; // not used
extern u16 balloonBurst_ResultTimer;
extern f32 balloonBurst_CameraBounceSpeed;
extern f32 balloonBurst_CameraBounceMin;
extern f32 balloonBurst_CameraBounceMax;
extern f32 balloonBurst_CameraBounceEnd;
extern u16 balloonBurst_CameraBounceNum;
extern PreloadModels balloonBurst_PreloadModels; // loaded for their textures and removed at once
extern s16 balloonBurst_FaceModels[1];
extern s32 balloonBurst_FaceDls[1]; // display lists of the balloon with each face
extern u16 balloonBurst_GameStep; // 0: start, 1: game, 2: end
extern u16 balloonBurst_StartStep;
extern u16 balloonBurst_EndStep;
extern PumpData balloonBurst_Pumps[0];
extern f32 balloonBurst_CameraZoomGoal;
extern u16 balloonBurst_CameraZoomStep;
extern u16 balloonBurst_TimeLeft; // in seconds
extern u16 balloonBurst_SecondTimer;
extern u16 balloonBurst_IsPumpHidden;
extern u16 balloonBurst_IsTimeUp;
extern s16 balloonBurst_Winner; // -1: none
extern s16 balloonBurst_IsWinMesOff; // system flag 0x45: no message with the name of the winner
extern s16 balloonBurst_IsIsland; // played in the Minigame Island, there is no winner scene
extern omObjData *balloonBurst_LastObj;
extern omObjData *balloonBurst_LeaderObj;
extern omObjData **balloonBurst_PlayerObjs;
extern s16 balloonBurst_BurstSprGroup;
extern omObjData *balloonBurst_StartObj;
extern omObjData *balloonBurst_EndObj;
extern s32 balloonBurst_FaceTexNames[10];

void espImageSet(u16, s16);
void espColorSet(u16, u8, u8, u8);
s32 Hu3DMotionCopy(s16, s16);
void Hu3DModelTexReplace(s16, s32, s32);
void Hu3DModelLodSet(s16, s16, f32);
void MgModelVtxBufCopy(s16);
void HmfAnimFlagSet(s16, s32, s32);
s32 HmfAnimFrameSet(s16, u8, s32, s32);
void omSetGroupFlagBit(s32, s32);
void HuAudSeqMasterVolSet(s8);
void HuAudFXPitchSet(s16, s16);
void HuAudFXPanSet(s16, u8);
s32 omVibrate(s16, s16, s16, s16);
void balloonBurst_PlayerInit(omObjData *obj, s32 playerNo, u16 pumpNo);
void balloonBurst_Player2Init(omObjData *obj);
void balloonBurst_ExitCheck(void);
void balloonBurst_GameInit(omObjData *obj);
void balloonBurst_GameMain(omObjData *obj, s32 arg1, s32 arg2, s32 arg3);
void balloonBurst_PumpInit(u8 pumpNo, s16 signal, f32 x, f32 y, f32 z, f32 balloonX, f32 balloonY, f32 balloonZ);
void balloonBurst_PumpHide(u16 pumpNo);
void balloonBurst_PumpPlayerSet(omObjData *obj, u8 pumpNo);
void balloonBurst_PlayerMain(omObjData *obj, s32 arg1, s32 arg2, s32 arg3);
void balloonBurst_PumpMain(PumpObjView *obj);
void balloonBurst_BalloonUpdate(u8 pumpNo, f32 rate);
void balloonBurst_HoseCalc(f32 length, Vec3f goal, s16 num, f32 rate, Vec3f *joints);
void balloonBurst_BalloonFaceSet(s16 modelId, s32 faceNo);
void balloonBurst_StartMain(s32 obj);
void balloonBurst_EndMain(omObjData *obj);
void balloonBurst_BurstModelSet(u16 pumpNo);
void balloonBurst_FloatPosGet(f32 angle, Vec3f *offset);
void balloonBurst_ComMain(omObjData *obj, s16 *btn, s16 *btnTrg);

#endif
