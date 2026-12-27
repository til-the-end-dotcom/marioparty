#ifndef _TREASUREDIVERS_H_
#define _TREASUREDIVERS_H_

#include "common.h"

#define rand16() ((rand8() << 8) | rand8())
#define EFFECT_NUM 64

// Another view of the work data of a diver or a chest.
typedef struct DiverWorkData {
    /* 0x00 */ s16 attr;
    /* 0x02 */ s16 flags;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ s16 mode;
    /* 0x0A */ char unk_0A[0x2];
    /* 0x0C */ s32 x; // only written
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec rot;
    /* 0x28 */ Vec scale;
    /* 0x34 */ char unk_34[0x8];
    /* 0x3C */ s16 target;
    /* 0x3E */ s16 angleOrCoins;
    /* 0x40 */ s16 work[4][4];
} DiverWorkData;

// Work data of a diver or a chest when it is new.
typedef struct DiverNewWork {
    /* 0x00 */ s16 attr;
    /* 0x02 */ u16 flags;
    /* 0x04 */ s16 unk04[2];
    /* 0x08 */ s16 mode;
    /* 0x0A */ s16 workNo;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec unk18; // only written
    /* 0x24 */ Vec unk24; // only written
    /* 0x30 */ f32 scale;
    /* 0x34 */ char unk_34[0x8];
    /* 0x3C */ s16 unk3C[4]; // 1: coins of a chest, 2: number of a diver
    /* 0x44 */ s16 unk44[4]; // only written
    /* 0x4C */ s16 unk4C[4]; // only written
    /* 0x54 */ s16 unk54[4]; // only written
} DiverNewWork;

// Playback modes of an animation, HuSprAnmModeSet.
enum {
    HUSPR_ANM_STOP,
    HUSPR_ANM_FRAMES, // the frames of an animation in the file
    HUSPR_ANM_LOOP, // all images in turn
    HUSPR_ANM_PINGPONG // all images, forwards and backwards
};

/* a bubble or a splash */
typedef struct SalvageEffect {
    /* 0x00 */ s16 flags;
    /* 0x02 */ s16 type;
    /* 0x04 */ s16 group;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ Vec2f pos;
    /* 0x10 */ s16 work[4];
    /* 0x18 */ s16 unk18[4];
} SalvageEffect;

extern HeapNode* treasureDivers_WaterGridNo;
extern u32 treasureDivers_RandomSeed;
extern f32 treasureDivers_ViewMtxZ; // ViewMtx[3][2]
extern void guTranslateF(float mf[4][4], float x, float y, float z);
extern void guMtxCatF(float m[4][4], float n[4][4], float r[4][4]);
extern s16 *treasureDivers_RockPoints; // pairs of x and y
extern s8 *treasureDivers_RockLines; // numbers of points, one after another; -1 ends a line
extern SalvageEffect treasureDivers_Effects[EFFECT_NUM];

void treasureDivers_WaterMain(omObjData *obj, f32 speed);
void treasureDivers_TimerMain(omObjData *obj);
void treasureDivers_WorkFree(void);
void treasureDivers_RockFree(void);
void treasureDivers_WaterFree(void);
u32 treasureDivers_Rand16(void);
void treasureDivers_StageMain(omObjData *obj, f32 speed);
DiverWorkData *treasureDivers_WorkGet(omObjData *obj);
s16 treasureDivers_SprAnimLoad(s32 dirAndFile);
void treasureDivers_SchoolLoad(omObjData *obj);
u16 treasureDivers_Random(u32 n);
void treasureDivers_WorldPosGet(f32 x, f32 y, f32 z, Vec *out);
void treasureDivers_ScreenPosGet(Vec *pos, Vec2f *out);
DiverNewWork *treasureDivers_WorkCreate(omObjData *obj);
void treasureDivers_CameraInit(void);
void treasureDivers_TimerInit(omObjData *obj);
void treasureDivers_GameInit(omObjData *obj);
void treasureDivers_ExitWait(omObjData *obj);
void treasureDivers_FloaterLoad(omObjData *obj);
void treasureDivers_BigFishLoad(omObjData *obj);
void treasureDivers_EffectBubble(s16 no);

extern s16 treasureDivers_IsEnd; // -1: leave the minigame
extern s16 treasureDivers_WorkCount;
extern f32 treasureDivers_ViewMtx[4][4];
extern f32 treasureDivers_ViewMtxInv[4][4];
extern f32 treasureDivers_ViewTan;
extern f32 treasureDivers_ViewMtxZ;
extern s32 treasureDivers_Works[256];
extern s16 treasureDivers_EffectAnims[];

// Another view of the work data of a chest.
typedef struct ChestWork {
    /* 0x00 */ char unk_00[0xA];
    /* 0x0A */ u16 workNo;
} ChestWork;

// Work data of a diver or a chest. Places are in dots from the middle of the screen; -48 is the surface.
typedef struct DiverWork {
    /* 0x00 */ s16 attr;
    /* 0x02 */ s16 flags;
    /* 0x04 */ s16 width;
    /* 0x06 */ s16 height;
    /* 0x08 */ s16 mode;
    /* 0x0A */ s16 workNo;
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 z;
    /* 0x18 */ f32 velX;
    /* 0x1C */ f32 velY;
    /* 0x20 */ f32 speedGoal;
    /* 0x24 */ f32 rotX;
    /* 0x28 */ f32 rotY;
    /* 0x2C */ char unk_2C[0x4];
    /* 0x30 */ f32 scale;
    /* 0x34 */ char unk_34[0x8];
    /* 0x3C */ s16 target;
    /* 0x3E */ s16 angleOrCoins; // direction of a computer player, coins of a chest
    /* 0x40 */ s16 playerNo;
    /* 0x42 */ s16 returnTimer;
    /* 0x44 */ s16 hurtTimer;
    /* 0x46 */ s16 blinkTimer;
    /* 0x48 */ s16 bubbleTimer;
    /* 0x4A */ s16 airTimer;
    /* 0x4C */ s16 drownTimer;
    /* 0x4E */ s16 surfaceTimer;
    /* 0x50 */ s16 shakeY;
    /* 0x52 */ s16 comWaitTimer;
    /* 0x54 */ s16 savedMode;
    /* 0x56 */ s16 oldBtn;
    /* 0x58 */ s16 swimTimer;
    /* 0x5A */ s16 partnerNo; // chest of a diver, diver of a chest
} DiverWork;

// The files of a character.
typedef struct DiverPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} DiverPos;

// Another view of Hazard that starts at rot.
typedef struct HazardFromRot {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 screenX;
    /* 0x10 */ f32 screenY;
    /* 0x14 */ char unk_14[0x4];
    /* 0x18 */ f32 oldScreenX;
    /* 0x1C */ f32 oldScreenY;
    /* 0x20 */ char unk_20[0x4];
    /* 0x24 */ f32 speed;
    /* 0x28 */ s32 isActive;
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ s16 unk_2E;
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ char unk_32[0x2];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
} HazardFromRot;

// Another view of FishData that starts at x.
typedef struct SchoolData {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 rotX;
    /* 0x10 */ f32 rotY;
    /* 0x14 */ f32 rotZ;
    /* 0x18 */ char unk_18[0x18];
    /* 0x30 */ f32 speed;
    /* 0x34 */ char unk_34[0xC];
} SchoolData;

typedef struct SwimAngle {
    /* 0x00 */ f32 rotX;
    /* 0x04 */ f32 rotY;
} SwimAngle;

// Something that hurts the divers.
typedef struct Hazard {
    /* 0x00 */ s16 type;
    /* 0x02 */ s16 width;
    /* 0x04 */ s16 height;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ Vec3f pos;
    /* 0x14 */ s32 rot[3];
    /* 0x20 */ f32 screenX;
    /* 0x24 */ f32 screenY;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ f32 oldScreenX;
    /* 0x30 */ f32 oldScreenY;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ f32 speed;
    /* 0x3C */ s32 isActive;
} Hazard;

// Another view of MgPlayerData.
typedef struct PlayerWork {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk_44[0xC];
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s8 motionLockF;
    /* 0x53 */ char unk_53[0x3];
    /* 0x56 */ s8 padNo;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ s8 characterNo;
    /* 0x59 */ char unk_59[0x55];
    /* 0xAE */ u16 vibrateTimer;
    /* 0xB0 */ char unk_B0[0x10];
    /* 0xC0 */ u16 unk_C0;
    /* 0xC2 */ char unk_C2[0x16];
    /* 0xD8 */ void *motionWork;
} PlayerWork;

typedef struct RockFile {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ char unk_08[0xFFFFF8];
} RockFile;

typedef struct BlendModels {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ s16 model1;
    /* 0x0E */ s16 model2;
} BlendModels;

typedef struct BlendObj {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ BlendModels *models;
} BlendObj;

// Another view of Hazard that starts at pos.
typedef struct HazardFromPos {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ s32 rot[3];
    /* 0x18 */ char unk_18[0x18];
    /* 0x30 */ f32 speed;
    /* 0x34 */ s32 isActive;
    /* 0x38 */ char unk_38[8];
} HazardFromPos;

// The big fish or a school of fish; the same fields as in Hazard.
typedef struct FishData {
    /* 0x00 */ s16 type;
    /* 0x02 */ s16 width;
    /* 0x04 */ s16 height;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 y;
    /* 0x10 */ f32 z;
    /* 0x14 */ f32 rotX;
    /* 0x18 */ f32 rotY;
    /* 0x1C */ f32 rotZ;
    /* 0x20 */ f32 screenX;
    /* 0x24 */ f32 screenY;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 oldScreenX;
    /* 0x30 */ f32 oldScreenY;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 speed;
    /* 0x3C */ s32 isActive;
} FishData;

extern u16 ContBtn[4];
extern s8 ContStkY[4];
extern u8 omAllPauseF;
extern s16 treasureDivers_StageFiles[10];
extern s16 treasureDivers_PlayerOrder[4];
extern DiverPos treasureDivers_StartPos[4];
extern SwimAngle treasureDivers_SwimAngles[4];
extern Vec3f treasureDivers_HoldPos[6];
extern s32 treasureDivers_FloaterAngle;
extern s32 treasureDivers_BigFishAngle;
extern s32 treasureDivers_BlendAngle;
extern s32 treasureDivers_TrailNo;
extern s32 treasureDivers_SchoolAngles[3];
extern s32 treasureDivers_SchoolSpread[3];
extern f32 treasureDivers_WaterAngle;
extern f32 treasureDivers_WaterUnused;
extern f32 treasureDivers_WaterScroll;
extern s16 treasureDivers_EndDelay;
extern s16 treasureDivers_Phase;
extern s16 treasureDivers_PhaseTime;
extern s16 treasureDivers_IsWaiting; // 1: the divers cannot move
extern s16 treasureDivers_Timer;
extern s16 treasureDivers_IsIsland; // played as Minigame Island
extern s16 treasureDivers_DiverCount; // number for the next diver
extern s16 treasureDivers_ChestCount; // number for the next chest
extern s16 treasureDivers_FreeChestNum;
extern ChestWork *treasureDivers_FreeChests[10];
extern s16 treasureDivers_HolderNum;
extern DiverWork *treasureDivers_Holders[10]; // divers who hold a chest
extern s16 treasureDivers_ChestResult; // 1: somebody got a chest, -1: nobody
extern s16 treasureDivers_CountdownAnim;
extern s16 treasureDivers_RockPointNum;
extern s16 treasureDivers_RockLineNum;
extern f32 treasureDivers_WaveX[1]; // one entry before WaveRowX, the code counts rows from 1
extern f32 treasureDivers_WaveRowX[5];
extern f32 treasureDivers_WaveY[1]; // one entry before WaveColumnY, the code counts columns from 1
extern f32 treasureDivers_WaveColumnY[12];
extern f32 treasureDivers_SchoolScale[2];
extern s16 treasureDivers_WaterColumns[11];
extern s16 treasureDivers_WaterRows[6];
extern s16 treasureDivers_WaterModel;
extern f32 treasureDivers_WaterScale;
extern s16 treasureDivers_CoinAnim; // EffectAnims[1]
extern s16 treasureDivers_RecoverAnim; // EffectAnims[2]
extern omObjData *treasureDivers_ChestObjs[];
extern Hazard treasureDivers_Hazards[2]; // 0 and 1: the small things, 2: the big fish
extern HazardFromRot treasureDivers_HazardRot[1]; // Hazards, from rot on
extern s32 treasureDivers_BigFishIsActive; // isActive of Hazards[2]
extern s16 treasureDivers_ChestNum;
extern SchoolData treasureDivers_SchoolPos[1]; // Schools, from x on
extern FishData treasureDivers_BigFish; // Hazards[2]
extern SchoolData treasureDivers_SchoolTrail[2][10]; // the last ten places of each school
extern HazardFromPos treasureDivers_HazardPos[2]; // Hazards, from pos on
extern FishData treasureDivers_Schools[];

s32 MgStickSmooth(omObjData *, s16, s16);
s32 HuSndMusStateGet(void);
s32 MgPlayerStateGet(s32);
void Hu3DMotionOverlaySet(s16, s32, s32);
s32 omVibrate(s16, s16, s16, s16);
s32 SprAnimGet(s32);
s32 HuSprAnmFlagsGet(s32, s32);
f64 kmc_floor(f64);
void treasureDivers_GameMain(void);
void treasureDivers_StageInit(omObjData *obj);
void treasureDivers_DiverInit(omObjData *obj);
void treasureDivers_ChestInit(omObjData *obj);
void treasureDivers_DiverMain(omObjData *obj);
void treasureDivers_ChestMain(omObjData *self);
void treasureDivers_EffectSplash(s16 no);
void treasureDivers_EffectPicture(s16 no);
void treasureDivers_EffectCountdown(s16 no);
void treasureDivers_EffectCoin(s16 no);
void treasureDivers_EffectRecover(s16 no);
s32 treasureDivers_ChestListUpdate(void);
s32 treasureDivers_ComTurnCheck(omObjData *obj);
s32 treasureDivers_ComDangerGet(omObjData *obj, s16 angle);
s32 treasureDivers_ComMain(omObjData *obj);
void treasureDivers_MtxInvert(f32 (*m)[4]);
void treasureDivers_PosLimit(s32 unused, f32 *x, f32 *y, f32 *z);
void treasureDivers_RockInit(RockFile *file);
s32 treasureDivers_RockPush(f32 *posX, f32 *posY, s16 radius);
s32 treasureDivers_FloorHeightGet(f32 x);
s32 treasureDivers_ChestFind(f32 x, f32 y, f32 width, f32 height);
s32 treasureDivers_DiverHurtCheck(DiverWork *diver);
s32 treasureDivers_ChestSlide(DiverWork *chest, f32 stepY);
void treasureDivers_DiverPush(DiverWork *diver, f32 stepX, f32 stepY);
void treasureDivers_EffectInit(void);
s32 treasureDivers_EffectAdd(s32 type, f32 x, f32 y, s32 param);
void treasureDivers_EffectEnd(s16 no);
void treasureDivers_EffectMain(void);
void treasureDivers_FloaterStart(s32 no);
void treasureDivers_FloaterInit(omObjData *obj);
void treasureDivers_FloaterMain(omObjData *obj);
void treasureDivers_BigFishStart(void);
void treasureDivers_BigFishInit(omObjData *obj);
void treasureDivers_BigFishMain(omObjData *obj);
s32 treasureDivers_AngleStep(s32 target, s32 angle, s32 step);
void treasureDivers_SchoolStart(omObjData *obj, s16 no);
void treasureDivers_SchoolInit(omObjData *obj);
void treasureDivers_SchoolMain(omObjData *obj);
void treasureDivers_WaterInit(omObjData *obj);
void treasureDivers_WaterGridInit(s16 modelId);
void treasureDivers_WaterWave(s16 modelId, f32 speed);

#endif
