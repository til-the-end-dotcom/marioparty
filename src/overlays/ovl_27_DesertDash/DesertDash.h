#ifndef DESERTDASH_H
#define DESERTDASH_H

#include "common.h"

typedef struct DashCrusher {
    s16 active;
    s16 hold;
    s16 state;
    s16 model;
    s16 shadowModel;
    s16 dustModel;
    f32 time;
    f32 y;
    f32 z;
} DashCrusher;
extern DashCrusher desertDash_Crushers[];

typedef struct SunWork {
    /* 0x00 */ f32 y;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 time;
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 scaleX;
    /* 0x14 */ f32 scaleY;
} SunWork;

typedef struct VoicePair {
    /* 0x00 */ s32 voice0;
    /* 0x04 */ s32 voice1;
} VoicePair;

// The work data of a player.
typedef struct DashPlayer {
    /* 0x00 */ char unk_00[0x56];
    /* 0x56 */ s8 port;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ char unk_59[0x67];
    /* 0xC0 */ u16 unk_C0;
    /* 0xC2 */ char unk_C2[0x16];
    /* 0xD8 */ void *motionWork;
} DashPlayer;

typedef struct SunDl {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
} SunDl;

typedef struct SceneryData {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u16 kind;
    /* 0x04 */ Vec3f pos;
} SceneryData;

extern s8 ContStkY[4];
extern u8 omAllPauseF;
extern s32 desertDash_GameStep;
extern s32 desertDash_CrusherNum;
extern s32 desertDash_StepTimer;
extern s32 desertDash_CameraMoveNo;
extern s32 desertDash_ResultTime;
extern s32 desertDash_TimeLeft;
extern s32 desertDash_IsSkipped;
extern u8 desertDash_GoalFlags;
extern u32 desertDash_StageTimer;
extern u32 desertDash_CrusherTimer;
extern s16 desertDash_SkyZoomTime;
extern s16 desertDash_SkySlideTime;
extern s16 desertDash_IsLineHidden;
extern s16 desertDash_IsLineShown;
extern f64 desertDash_SunWaveTime;
extern s32 desertDash_ArrowX[1]; // the arrow is on the left or right of the team
extern s32 desertDash_StepSounds[2];
extern VoicePair desertDash_Voices;
extern s32 desertDash_FrameCount; // counts 0 to 2, not read
extern s16 D_800FC3B0_DesertDash;
extern s32 desertDash_ArrowSpr; // shows in which direction the team has to push
extern s32 desertDash_SlipSpr;
extern s32 desertDash_StepCount;
extern s32 desertDash_IsIsland; // played in the Minigame Island, there is no winner scene
extern u16 desertDash_CrusherDelays[8];
extern omObjData *desertDash_StageObjs[3];
extern s16 desertDash_Anims[3]; // 0: sky, 1: line between the pictures, 2: sun
extern s16 desertDash_SkySprs[0];
extern s16 desertDash_SkySpr2; // the second one of SkySprs
extern s16 desertDash_LineSpr[1];
extern s16 desertDash_SunPosSpr[2]; // only used to find the place of the sun on the screen
extern s16 desertDash_SunModels[6];
extern SunWork desertDash_SunData[1];
extern s16 desertDash_IsCrusherOn;
extern s16 desertDash_IsCrusherShownAll;
extern s16 desertDash_IsStageReady;
extern f64 desertDash_TeamZ[2];
extern s16 desertDash_CrusherModels[2]; // the model numbers inside the first entry of Crushers
extern Vec CenterM[];
extern SceneryData desertDash_Scenery[16];

void MgPlayerSubModelCreate(s32, u16, s32, s32, s32);
s32 MgPlayerMotionGet(s32);
s32 MgPlayerEffectPlay(s32, u8, f32, f32, f32, s32, s32);
s32 Hu3DDisplayListModelCreate(s32, s32, s32);
f32 HuAudFXVolSet(s16, s8);
void HuAudFXPanSet(s16, u8);
s32 omVibrate(s16, s16, s16, s16);
s32 SprPos3DSet(s32, s32, s16, f32, f32, f32);
s32 HuSprGet(s32, s32);
void HuSprRectSet(s32, s32, s32, s32, s32, s32);
void desertDash_ExitMain(void);
void desertDash_PlayerLoad(omObjData *obj, s32 playerNo);
void desertDash_GameMain(omObjData *obj);
void desertDash_TeamMain(omObjData *self);
u16 desertDash_CrusherCheck(f32 z);
void desertDash_PlayerMain(omObjData *obj);
void desertDash_ComMain(omObjData *obj, s16 *stickX, s16 *stickY);
void* desertDash_TeamPtrGet(omObjData* obj);
void desertDash_MotionSet(omObjData *obj, s32 motion, f32 speed);
void desertDash_CameraMoveSet(s32 camera, f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, u16 time);
s32 desertDash_CameraMain(omObjData *obj, s32 cameras);
void desertDash_StageInit(omObjData *obj);
void desertDash_StageMain(omObjData *obj);
void desertDash_SplitSet(s16 width);
u16 desertDash_Random(u16 range);
void desertDash_RandomSeedSet(s32 seed);
void desertDash_CrusherReset(DashCrusher *crusher);
void desertDash_StageObjCreate(void);
void desertDash_GroundInit(omObjData *obj);
void desertDash_GroundMain(omObjData *obj);
void desertDash_SceneryInit(omObjData *obj);
void desertDash_SceneryMain(omObjData *obj);
s32 desertDash_TeamPosSet(s32 team, f32 z);
void desertDash_SunMoveSet(u16 team, f32 time);
void desertDash_CrusherCreate(void);
void desertDash_CrusherMain(void);
void desertDash_CrusherPlace(u16 num);
void desertDash_CrusherViewSet(s32 team, f32 z);
void desertDash_DustStart(s16 modelId);
void desertDash_DustMain(void);
void desertDash_SunDraw(SunDl **, s16, s32, s32, s32, s32, s32, f32, s32, s32, f32, f32);

#endif
