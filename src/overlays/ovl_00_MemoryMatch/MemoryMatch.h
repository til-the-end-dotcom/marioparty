#include "common.h"
#define NUM_OF_TILES 9
extern Vec3f memoryMatch_PanelPos[NUM_OF_TILES];
// typedef struct unk_801DEC9C {
// /* 0x00 */ u16 unk_00;
// /* 0x02 */ u16 unk_02;
// /* 0x04 */ u16 unk_04;
// /* 0x06 */ u16 unk_06;
// /* 0x08 */ u16 unk_08;
// /* 0x0A */ u16 unk_0A;
// /* 0x0C */ s32 unk_0C;
// /* 0x10 */ s32 unk_10;
// /* 0x14 */ void* unk_14;
// /* 0x18 */ f32 unk_18;
// /* 0x1C */ f32 unk_1C;
// /* 0x20 */ f32 unk_20;
// /* 0x24 */ char unk_24[0x0C];
// /* 0x30 */ f32 unk_30;
// /* 0x34 */ f32 unk_34;
// /* 0x38 */ f32 unk_38;
// /* 0x3C */ s32 unk_3C;
// /* 0x40 */ s32 unk_40;
// /* 0x44 */ s32 unk_44;
// /* 0x48 */ s32 unk_48;
// /* 0x4C */ u8 unk_4C;
// /* 0x4D */ u8 unk_4D;
// /* 0x4E */ u8 unk_4E;
// /* 0x4F */ u8 unk_4F;
// /* 0x50 */ void* unk_50;
// } unk_801DEC9C; //sizeof 0x54

extern s16 memoryMatch_SoundQueue[10][2];
void memoryMatch_GameInit(omObjData*);
void memoryMatch_ExitCheck(omObjData*);
void memoryMatch_GameMain(omObjData*);
void memoryMatch_StageCreate(void);
void memoryMatch_PillarInit(void);
void memoryMatch_EffectInit(void);
void memoryMatch_RandSeedSet(u16);
void memoryMatch_CameraInit(void);
void memoryMatch_SoundQueueInit(void);
void memoryMatch_TimerStart(void);
void memoryMatch_GameExit(void);
void memoryMatch_IslandEndMain(omObjData*);
void memoryMatch_StageFree(void);
void memoryMatch_StarFree(void);
void memoryMatch_PlayerMotionStart(omObjData* obj, s16 motionNo);
extern u32 memoryMatch_RandSeed;
extern u8 memoryMatch_StartText[];
 //sjis string
extern u8 memoryMatch_FinishText[];
 //sjis string
extern u8 memoryMatch_TimeUpText[];
 //sjis string
extern omObjData* memoryMatch_GameObj;
extern Matrix4f memoryMatch_CameraMtx;
extern f32 memoryMatch_CameraTan;
extern u16 memoryMatch_GameTimer;
extern s16 memoryMatch_IsIsland;
extern s16 memoryMatch_IsFlyerHidden;
extern u16 memoryMatch_GameState; // 1: play, 2: over, 5: show the result
extern u16 memoryMatch_IsTimeUp;
extern u16 omSysExitReq;
extern Vec3f memoryMatch_CameraStart;
extern Vec3f memoryMatch_CameraGoal;
// A round place that pushes the player out.
typedef struct Pillar {
/* 0x00 */ s16 isActive;
/* 0x02 */ s16 unk_02;
/* 0x04 */ f32 radius;
/* 0x08 */ s32 height;
/* 0x0C */ f32 x;
/* 0x10 */ f32 y;
/* 0x14 */ f32 z;
} Pillar;
typedef struct Effect {
/* 0x00 */ s16 isActive;
/* 0x02 */ s16 unk_02;
/* 0x04 */ s16 sprNo;
/* 0x06 */ s16 unk_06;
/* 0x08 */ s32 x;
/* 0x0C */ s32 y;
/* 0x10 */ s16 unk_10;
/* 0x12 */ s16 unk_12;
/* 0x14 */ s16 unk_14;
/* 0x16 */ s16 unk_16;
/* 0x18 */ s16 unk_18;
/* 0x1A */ s16 unk_1A;
/* 0x1C */ s16 unk_1C;
/* 0x1E */ s16 unk_1E;
} Effect;
typedef struct PictureAnims {
/* 0x00 */ u16 star;
/* 0x02 */ u16 unk_02;
/* 0x04 */ u16 unk_04;
/* 0x06 */ u16 unk_06;
/* 0x08 */ u16 unk_08;
/* 0x0A */ u16 unk_0A;
} PictureAnims;
u16 memoryMatch_AnimLoad(u32);
extern PictureAnims memoryMatch_Anims;
extern Effect memoryMatch_Effects[0x10];
extern Pillar memoryMatch_Pillars[8];
 // Round places that push the player out.

extern Vec3f memoryMatch_PanelDist;
extern omObjData* memoryMatch_PanelObjs[9];

double fmod(double x, double y);
f32 memoryMatch_AngleStep(f32 target, f32 current, f32 speed);

// PlayerPanel from panelNo on.
typedef struct PlayerPanelWork {
    /* 0x00 */ s16 panelNo;
    /* 0x02 */ char unk_02[0x2];
    /* 0x04 */ f32 height;
    /* 0x08 */ f32 tiltX;
    /* 0x0C */ f32 tiltZ;
    /* 0x10 */ f32 tiltHeight;
    /* 0x14 */ s16 comMiss;
    /* 0x16 */ char unk_16[0x6];
} PlayerPanelWork;

typedef struct Star {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 sprModel;
    /* 0x04 */ char unk_04[0x6];
    /* 0x0A */ s16 angle;
    /* 0x0C */ s16 timer;
    /* 0x0E */ s16 time;
    /* 0x10 */ s16 kind;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ char unk_16[0x2];
    /* 0x18 */ f32 x;
    /* 0x1C */ f32 y;
    /* 0x20 */ f32 z;
} Star;

typedef struct IntroSprNos {
    s16 no[4];
} IntroSprNos;

typedef struct FlyerPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
} FlyerPos;

typedef struct CoinPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
} CoinPos;

typedef struct CoinPosEnd {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
} CoinPosEnd;

typedef struct TrailWidth {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
} TrailWidth;

typedef struct SprMember {
    /* 0x00 */ char unk_00[0xA];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ char unk_0C[0x44];
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ char unk_52[0x6];
    /* 0x58 */ s32 unk_58;
} SprMember;

typedef struct SprGroup {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ SprMember *members;
} SprGroup;

// The files of a character.
typedef struct IntroSprPosX {
    f32 x[4];
} IntroSprPosX;

typedef struct IntroSprPosY {
    f32 y[4];
} IntroSprPosY;

// The panel under the player.
typedef struct PlayerPanel {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s16 panelNo;
    /* 0x06 */ char unk_06[0x2];
    /* 0x08 */ f32 height;
    /* 0x0C */ f32 tiltX;
    /* 0x10 */ f32 tiltZ;
    /* 0x14 */ f32 tiltHeight;
    /* 0x18 */ s16 comMiss;
} PlayerPanel;

typedef struct MotionData {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ s16 frameNum;
    /* 0x04 */ char unk_04[0x14];
} MotionData;

// Another view of omObjData.
typedef struct StageObjView {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ s32 func;
} StageObjView;

// Another view of MgPlayerData.
typedef struct PlayerWork {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ f32 angle;
    /* 0x40 */ char unk_40[0x18];
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ char unk_59[0x3];
    /* 0x5C */ s32 actionFlags;
    /* 0x60 */ char unk_60[0x7C];
    /* 0xDC */ s32 hitFunc;
} PlayerWork;

typedef struct PillarSize {
    /* 0x00 */ f32 radius;
    /* 0x04 */ f32 height;
} PillarSize;

// Another view of MgPlayerData.
typedef struct PlayerAction {
    /* 0x00 */ char unk_00[0x5C];
    /* 0x5C */ s32 actionFlags;
} PlayerAction;

typedef struct FloorWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} FloorWork;

typedef struct CoinWork {
    /* 0x00 */ char unk_00[0x27];
    /* 0x27 */ u8 sprModel;
    /* 0x28 */ char unk_28[0x10];
    /* 0x38 */ f32 velY;
    /* 0x3C */ char unk_3C[0x18];
    /* 0x54 */ s8 active;
} CoinWork;

extern MotionData *Hu3DMotionData;
extern omObjData *MgObjs[16];
extern u16 ContBtn[4];
extern SprGroup *HuSprGrpData[3];
extern u16 MgObjNum;
extern omObjData *MgFloorObjs[];
extern s8 ContStkY[4];
extern u8 omAllPauseF;
extern s16 memoryMatch_EndStepTimer;
extern s16 memoryMatch_EndStep;
extern s16 memoryMatch_CameraTimer;
extern s16 memoryMatch_IsCameraMoving;
extern u16 memoryMatch_IsLightUpNew;
extern u16 memoryMatch_LightUpTimer;
extern s16 memoryMatch_DizzyTimer;
extern s16 memoryMatch_LookTimer;
extern s16 memoryMatch_LandTimer;
extern s16 memoryMatch_ComMemory[9];
extern s16 memoryMatch_ComPanel;
extern s16 memoryMatch_ComPicture;
extern s16 memoryMatch_ComJumpTimer;
extern s16 memoryMatch_ComJumpTime;
extern f32 memoryMatch_ComJumpDist;
extern f32 memoryMatch_PlayerAngle;
extern s32 memoryMatch_CoinFiles[4];
extern f32 memoryMatch_CoinScales[4];
extern IntroSprNos memoryMatch_IntroSprs[2];
extern IntroSprPosX memoryMatch_IntroSprX[2];
extern IntroSprPosY memoryMatch_IntroSprY[2];
extern s16 memoryMatch_DarkSpr;
extern s16 memoryMatch_DarkAnim[1];
extern s16 memoryMatch_OpenNum;
extern Star memoryMatch_Stars[16];
extern s16 memoryMatch_IsCom;
extern omObjData *memoryMatch_FrameObj;
extern omObjData *memoryMatch_RayObjs[6];
extern omObjData *memoryMatch_FlyerObjs[6];
extern s16 memoryMatch_RayNum;
extern s16 memoryMatch_RayInitNum;
extern s16 memoryMatch_FlyerNum;
extern s16 memoryMatch_FlyerInitNum;
extern s16 memoryMatch_CoinInitNum;
extern s16 memoryMatch_FrameTimer;
extern s16 memoryMatch_SparkAnim;
extern s16 memoryMatch_FlyerStates[2];
extern s16 memoryMatch_FlyerFlags[2]; // bit 0: flies down, bit 15: is close to the player
extern FlyerPos memoryMatch_FlyerGoals[2];
extern f32 memoryMatch_FlyerHeights[2];
extern CoinPos memoryMatch_CoinPos1[4];
extern CoinPosEnd memoryMatch_CoinPos2[4];
extern TrailWidth memoryMatch_TrailWidths[4];
extern s16 memoryMatch_SparkTimers[8];
extern PlayerPanel memoryMatch_PlayerWorks;
extern PlayerPanelWork memoryMatch_PlayerWorkPanels[1]; // PlayerWorks from panelNo on
extern s16 memoryMatch_PlayerNo;
extern s16 memoryMatch_PanelsLeft;
extern s16 memoryMatch_PadNo;
extern s16 memoryMatch_Character;
extern s16 D_800FE2CA_MemoryMatch;

void MgPlayerHitFlagSet(s32, u8, s32);
void MgObjSpriteModelSet(s32, s32, s32, s32);
s32 HmfSprFrameSet(s16, s32);
f32 Hu3DMotionTimeGet(s16);
f32 Hu3DMotionShiftTimeGet(s16);
void HuAudFXStopId(s16);
s32 omVibrate(s16, s16, s16, s16);
void HuSprGrpMemberKill(s16, s16, u16);
s32 SprPos3DSet(s16, s16, s16, f32, f32, f32);
void HuSprAnmSpeedSet(s16, s16, f32);
void memoryMatch_IntroMain(omObjData *obj);
void memoryMatch_StartWait(omObjData* obj);
void memoryMatch_FadeWait(omObjData* obj);
void memoryMatch_EndMain(omObjData *obj);
u16 memoryMatch_RandGet(u16 limit);
f32 memoryMatch_AngleGet(f32 x, f32 z);
void memoryMatch_CameraMove(f32 rate);
void memoryMatch_SoundQueueAdd(s16 soundNo, s16 wait);
void memoryMatch_SoundQueueMain(void);
void memoryMatch_LightUpMain(StageObjView *arg0);
s32 memoryMatch_PanelOpen(s16 no);
void memoryMatch_PanelCloseCheck(void);
void memoryMatch_PanelInit(omObjData *obj);
void memoryMatch_PanelMain(omObjData *obj);
void memoryMatch_PairCoinAdd(s16 picture);
void memoryMatch_PillarPushOut(omObjData *obj);
s16 memoryMatch_PillarAdd(Vec3f *pos, PillarSize *size);
void memoryMatch_EffectMain(void);
u16 memoryMatch_TimerMain(void);
void memoryMatch_StarInit(void);
void memoryMatch_StarMain(void);
s16 memoryMatch_SprModelLoad(s32 file, s32 attr, s32 layer);
void memoryMatch_StarStart(f32 x, f32 y, f32 z);
void memoryMatch_PlayerAdd(void);
f32 memoryMatch_PanelHeightGet(f32 posX, f32 posZ);
void memoryMatch_PlayerPanelCheck(omObjData *);
s16 memoryMatch_PlayerIsStill(omObjData *obj);
void memoryMatch_PlayerInit(omObjData *obj);
void memoryMatch_PlayerMain(omObjData *obj);
void memoryMatch_ComMain(omObjData *playerObj);
void memoryMatch_PlayerDemoMain(omObjData* obj);
void memoryMatch_PlayerPanelMain(omObjData *obj);
void memoryMatch_PlayerWorkInit(u16 no);
void memoryMatch_PlayerFrontTurn(omObjData *obj);
void memoryMatch_PlayerTurn(omObjData *obj);
void memoryMatch_PlayerHipDropCheck(omObjData *obj);
void memoryMatch_FloorInit(omObjData *obj);
void memoryMatch_FloorMain(void);
void memoryMatch_FloorHeightSet(omObjData *obj);
void memoryMatch_EffectCreate(void);
void memoryMatch_FrameInit(omObjData *obj);
void memoryMatch_FrameMain(omObjData *obj);
f32 memoryMatch_AngleTurn(f32 angle, f32 goal, f32 step);
void memoryMatch_RayInit(omObjData* obj);
void memoryMatch_FlyerInit(omObjData *obj);
void memoryMatch_FlyerMain(omObjData *flyerObj);
void memoryMatch_PairCoinInit(omObjData *obj);
void memoryMatch_TrailReset(s16 modelId, Vec3f *pos1, Vec3f *pos2);
void memoryMatch_TrailMain(s16 modelId, Vec3f *pos1, Vec3f *pos2);
void memoryMatch_PairCoinMain(omObjData *obj);
void memoryMatch_PairCoinStart(omObjData *panel1, omObjData *panel2);
