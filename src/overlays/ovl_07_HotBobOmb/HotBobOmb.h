#ifndef _HOTBOBOMB_H_
#define _HOTBOBOMB_H_

#include "common.h"

#define BOMB_MODEL_NUM 5

// A motion. All times and values are in one table each, the curves point into them.
typedef struct Hu3DMotionInfo {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 length;
    /* 0x04 */ char unk04[0x14];
} Hu3DMotionInfo;

extern s32 hotBobOmb_BombMotionTime;
extern Hu3DMotionInfo* Hu3DMotionData;

int abs(int);
void hotBobOmb_Player0Init(omObjData *);
void hotBobOmb_Player1Init(omObjData *obj);
void hotBobOmb_Player2Init(omObjData *obj);
void hotBobOmb_Player3Init(omObjData *obj);
void hotBobOmb_BombModelsUpdate(omObjData *obj, s32 frame);
void hotBobOmb_GameInit(omObjData *obj);
void hotBobOmb_Stage3Init(omObjData *obj);
void hotBobOmb_Stage1Init(omObjData *obj);
void hotBobOmb_Stage5Init(omObjData *obj);
void hotBobOmb_Stage6Init(omObjData *obj);
s32 hotBobOmb_StickDirGet(s8 stickX, s8 stickY);

extern s32 hotBobOmb_GameStep;

void hotBobOmb_StageMain(void);

// The place of a player and of the bomb that the player holds.
typedef struct BombPlayer {
    /* 0x00 */ f32 playerNo;
    /* 0x04 */ f32 posX;
    /* 0x08 */ s32 posY;
    /* 0x0C */ f32 posZ;
    /* 0x10 */ f32 rotY;
    /* 0x14 */ f32 scale;
    /* 0x18 */ f32 bombX;
    /* 0x1C */ f32 bombY;
    /* 0x20 */ f32 bombZ;
} BombPlayer;

// BombPlayer again, kept as plain numbers.
typedef struct BombPlayerData {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ s32 posX;
    /* 0x08 */ s32 posY;
    /* 0x0C */ s32 posZ;
    /* 0x10 */ s32 rotY;
    /* 0x14 */ char bombData[0x10];
} BombPlayerData;

// The files of a character.
typedef struct BombPlayerWork {
    /* 0x00 */ s32 obj;
    /* 0x04 */ f32 motionTime;
    /* 0x08 */ s32 isOut;
} BombPlayerWork;

// One step of the camera flight.
typedef struct CameraPathStep {
    /* 0x00 */ f32 zoom;
    /* 0x04 */ f32 centerX;
    /* 0x08 */ f32 centerY;
    /* 0x0C */ f32 centerZ;
    /* 0x10 */ f32 rotX;
    /* 0x14 */ f32 rotY;
    /* 0x18 */ f32 rotZ;
    /* 0x1C */ f32 time;
    /* 0x20 */ s8 event;
} CameraPathStep;

typedef struct CameraView {
    /* 0x00 */ f32 zoom;
    /* 0x04 */ f32 centerX;
    /* 0x08 */ f32 centerY;
    /* 0x0C */ f32 centerZ;
    /* 0x10 */ f32 rotX;
    /* 0x14 */ f32 rotY;
    /* 0x18 */ f32 rotZ;
} CameraView;

extern u16 ContBtn[4];
extern s8 ContStkY[4];
extern s32 hotBobOmb_RandSeed;
extern s32 hotBobOmb_BombState;
extern BombPlayer hotBobOmb_PlayerPlaces[4];
extern BombPlayerData hotBobOmb_PlacesDK[4];
extern BombPlayerData hotBobOmb_PlacesLuigi[4];
extern BombPlayerData hotBobOmb_PlacesWario[4];
extern BombPlayerData hotBobOmb_PlacesPeach[4];
extern BombPlayerData hotBobOmb_PlacesMario[4];
extern BombPlayerData hotBobOmb_PlacesYoshi[4];
extern s32 hotBobOmb_FuseSounds[16];
extern s32 hotBobOmb_ThrowSound;
extern s32 hotBobOmb_FuseSound;
extern s32 hotBobOmb_SoundPan;
extern s32 hotBobOmb_SoundPans[4];
extern s32 hotBobOmb_FuseSoundNo;
extern s32 hotBobOmb_FuseSoundStep;
extern s32 hotBobOmb_SoundPanSpeed;
extern s32 hotBobOmb_ColorTimer;
extern s32 hotBobOmb_ThrowSoundTimer;
extern s32 hotBobOmb_ThrowSoundPlayer;
extern s32 hotBobOmb_ExplodeTimer;
extern s32 hotBobOmb_SwellCount;
extern s32 hotBobOmb_SwellDir;
extern s32 hotBobOmb_SwellTimer;
extern s32 hotBobOmb_SwellState;
extern f32 hotBobOmb_SwellAngle;
extern f32 hotBobOmb_LastScale;
extern CameraPathStep hotBobOmb_CameraPath[];
extern f32 hotBobOmb_CameraPathTime;
extern CameraPathStep *hotBobOmb_CameraStart;
extern s32 D_800FA3A4_HotBobOmb;
extern s32 hotBobOmb_StartSoundNo;
extern f32 hotBobOmb_CameraRate;
extern CameraPathStep *hotBobOmb_CameraStep;
extern s32 hotBobOmb_CameraStepNo;
extern s32 hotBobOmb_ThrowTbl[5][25];
extern s32 hotBobOmb_ComTimers[7];
extern f32 hotBobOmb_SwellHeight; // grows with the time
extern f32 hotBobOmb_BombY; // height of the bomb while it falls at the start
extern s32 hotBobOmb_BombFrame; // 0 to 3, not used
extern s16 hotBobOmb_BombModelsPrev[1]; // the model before each one of BombModels
extern s16 hotBobOmb_BombModels[1];
extern s32 hotBobOmb_Ports[0]; // controller of each player
extern s16 hotBobOmb_SparkAnims[5];
extern s16 D_800FA89A_HotBobOmb;
extern s32 hotBobOmb_IsThrowOk;
extern s32 hotBobOmb_CatchTimers[0]; // falls from 25 to 0 after a catch
extern s32 hotBobOmb_Loser;
extern s32 hotBobOmb_HasBomb[1];
extern s32 hotBobOmb_EndStep;
extern s32 D_800FA8D0_HotBobOmb;
extern omObjData *hotBobOmb_PlayerObjs[1];
extern s32 hotBobOmb_HoldTimer; // not used
extern s16 hotBobOmb_SprGroup;
extern BombPlayerWork hotBobOmb_PlayerWork[4];
extern s32 hotBobOmb_EndTimer;
extern s32 hotBobOmb_FlyTimer; // frames until the bomb arrives
extern s32 hotBobOmb_ThrowDir; // 0 and 1: to the side, 2: across
extern s32 D_800FA98C_HotBobOmb;
extern s16 hotBobOmb_HiddenSprite; // never shown
extern s32 hotBobOmb_Level; // makes the throws faster near the end
extern s32 hotBobOmb_Receiver;
extern s32 hotBobOmb_Thrower;
extern s32 D_800FA9A0_HotBobOmb;
extern omObjData *hotBobOmb_BombObj;
extern s32 hotBobOmb_FuseTime;
extern s16 hotBobOmb_BombAnims[];
extern s32 D_800FA9B8_HotBobOmb;
extern s32 hotBobOmb_FuseTimer;
extern u16 hotBobOmb_StartSprite; // never shown

s32 HuSndMusPlay(s16);
f32 HuSndSePanSet(s16, u8);
void espKill(u16);
void MgHitEffInit(void);
void MgHitEffStart(s32, f32, f32, f32);
s32 Hu3DMotionCopy(s16, s16);
void HmfAnimFlagSet(s16, s32, s32);
s32 omVibrate(s16, s16, s16, s16);
void hotBobOmb_GameMain(omObjData *obj);
void hotBobOmb_ExitCheck(void);
void hotBobOmb_RandSeedSet(s32 seed);
s32 hotBobOmb_RandGet(void);
void hotBobOmb_StageCreate(void);
void hotBobOmb_PlayerCreate(void);
void hotBobOmb_Stage0Init(omObjData *obj);
void hotBobOmb_Stage2Init(omObjData *obj);
void hotBobOmb_Stage4Init(omObjData *obj);
void hotBobOmb_PlayerInit(omObjData *obj, s32 playerNo);
void hotBobOmb_PlayerMain(omObjData *obj);
void hotBobOmb_BombInit(omObjData *obj);
void hotBobOmb_BombMain(omObjData *obj);
void hotBobOmb_CameraPathInit(void);
s32 hotBobOmb_CameraPathMain(void);
void hotBobOmb_CameraInit(void);
void hotBobOmb_CameraPathGet(f32 rate, CameraPathStep *step, CameraView *view);
void hotBobOmb_SpriteCreate(void);
void hotBobOmb_GameEnd(void);
void hotBobOmb_WorkInit(omObjData *obj);
s32 hotBobOmb_ThrowCheck(s32 playerNo);
void hotBobOmb_FuseMain(void);
void hotBobOmb_ComMain(s32 playerNo);
void hotBobOmb_PlayerPad(s32 playerNo);

#endif
