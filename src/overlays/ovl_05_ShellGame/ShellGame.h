#include "common.h"
extern Vec3f shellGame_CameraStart;
extern Vec3f shellGame_CameraGoal;
extern u32 shellGame_RandSeed;
void shellGame_GameExit(void);
extern u8 Hu3DBufNum;
extern void* shellGame_BgGfx[];
void shellGame_ExitCheck(omObjData*);
extern omObjData* shellGame_GameObj;
extern s32 shellGame_TimeLeft;
extern s16 shellGame_IsTimeUp;
extern s16 shellGame_IsIsland;
extern s16 shellGame_Result; // Rule.result
extern s32 shellGame_PlayerDemoKind; // 0x29A: dizzy, 0x14D: sad, 0x309: happy
extern s16 shellGame_IsIsland;
void shellGame_GameMain(omObjData*);
void shellGame_CameraInit(void);
void shellGame_RandSeedSet(u8);
void shellGame_GameInit(omObjData*);
f64 fmod(f64, f64);
extern u16 MgObjNum;
extern s16 shellGame_IsPlaying;
extern s16 shellGame_IsChoosing;
extern s16 shellGame_IsKoopaJumping;
extern f32 shellGame_KoopaVelY;
//sjis
extern omObjData* shellGame_GameObj;
extern s32 shellGame_TimeLeft;
extern f32 shellGame_CameraMtx;
extern f32 shellGame_CameraTan;
extern s16 shellGame_IsTimeUp;
extern s16 shellGame_IsTimerEnded;
extern s16 shellGame_IsIsland;
extern s32 shellGame_PlayerState; // 2: walks around, 3: plays, 4: shows a motion
extern s32 shellGame_PlayerDemoKind;

#define OM_STAT_NO_PAUSE 0x20 // keeps running during that pause
#define OM_STAT_NO_ALL_PAUSE 0x80 // keeps running during omAllPause

 // sizeof 0x34

// The step of the Koopas. Only the first two fields belong to it.
typedef struct ShuffleWork {
    /* 0x00 */ u32 state;
    /* 0x04 */ s32 timer;
    /* 0x08 */ u32 winner;
    /* 0x0C */ f32 height;
    /* 0x10 */ f32 maxHeight;
    /* 0x14 */ f32 speed;
    /* 0x18 */ f32 accel;
    /* 0x1C */ f32 fallAccel;
    /* 0x20 */ u32 released;
    /* 0x24 */ u32 power;
    /* 0x28 */ u32 step;
    /* 0x2C */ s32 unk2C; // only written
    /* 0x30 */ f32 motionTime;
    /* 0x34 */ f32 motionSpeed;
    /* 0x38 */ u32 isCom;
    /* 0x3C */ u32 comLevel;
    /* 0x40 */ u32 comHitRate[3];
    /* 0x4C */ u32 comHoldRate;
    /* 0x50 */ u32 comReleaseRate;
    /* 0x54 */ u32 comHold; // holds A until the top of the jump
    /* 0x58 */ u32 comTimer;
    /* 0x5C */ omObjData *obj;
} ShuffleWork;

extern HeapNode* shellGame_SpillCoins;
extern HeapNode* shellGame_FlyCoins;
extern omObjData *shellGame_StageObj;
extern ShuffleWork shellGame_Shuffle[];

f32 shellGame_CurveGet(f32 t, f32 a, f32 b, f32 c);
void shellGame_SpillCoinFree(void);
void shellGame_FlyCoinFree(void);
s32 shellGame_AnimLoad(s32 file);
void shellGame_CurvePosGet(f32 t, f32 *p0, f32 *p1, f32 *p2, f32 *out);
void shellGame_StageCreate(void);
void shellGame_ShuffleMain(omObjData *obj);
void shellGame_OvlEntry(void);

extern omObjData *MgFloorObjs[];

typedef struct Effect {
    /* 0x00 */ s16 isActive;
    /* 0x02 */ s16 sprNo;
    /* 0x04 */ s16 attr;
    /* 0x06 */ s16 animNo;
    /* 0x08 */ u16 time;
    /* 0x0A */ char unk_0A[0x2];
    /* 0x0C */ f32 scale;
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 z;
    /* 0x1C */ s16 isFlying;
    /* 0x1E */ s16 angle;
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ s16 unk_22;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ s16 unk_28;
    /* 0x2A */ s16 unk_2A;
} Effect;

typedef struct PlayerAngle {
    /* 0x00 */ f32 angle1;
    /* 0x04 */ f32 angle2;
    /* 0x08 */ f32 angle3;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ char unk_1C[0x4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ char unk_24[0x8];
} PlayerAngle;

typedef struct KoopaWork {
    /* 0x00 */ s16 isOpen;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ f32 angle;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u16 timer;
    /* 0x0E */ char unk_0E[0x2];
    /* 0x10 */ f32 goalX;
    /* 0x14 */ f32 goalY;
    /* 0x18 */ f32 goalZ;
    /* 0x1C */ f32 chestX;
    /* 0x20 */ f32 chestY;
    /* 0x24 */ f32 chestZ;
    /* 0x28 */ f32 startX;
    /* 0x2C */ f32 startY;
    /* 0x30 */ f32 startZ;
    /* 0x34 */ f32 endX;
    /* 0x38 */ f32 endY;
    /* 0x3C */ f32 endZ;
    /* 0x40 */ f32 midX;
    /* 0x44 */ s32 midY;
    /* 0x48 */ f32 midZ;
    /* 0x4C */ f32 x;
    /* 0x50 */ f32 y;
    /* 0x54 */ f32 z;
    /* 0x58 */ f32 speed;
    /* 0x5C */ f32 moveAngle;
    /* 0x60 */ s32 velY;
    /* 0x64 */ f32 chestOfsZ;
    /* 0x68 */ f32 chestOfsY;
    /* 0x6C */ s16 content;
    /* 0x6E */ s16 effectNo;
} KoopaWork;

// The files of a character.
// Two Koopas that change places.
typedef struct SwapPair {
    /* 0x00 */ u16 side;
    /* 0x02 */ u16 no1;
    /* 0x04 */ u16 no2;
    /* 0x06 */ char unk_06[0x2];
    /* 0x08 */ f32 angle1;
    /* 0x0C */ f32 angle2;
    /* 0x10 */ f32 midAngle;
} SwapPair;

typedef struct BgRow {
    /* 0x00 */ s32 speed;
    /* 0x04 */ s32 pos;
} BgRow;

typedef struct EffectAnim {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
} EffectAnim;

typedef struct TurnRule {
    /* 0x00 */ u16 timer;
    /* 0x02 */ char unk_02[0x2];
    /* 0x04 */ f32 speed;
} TurnRule;

typedef struct PlayerDemoWork {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ f32 angle1;
    /* 0x0C */ f32 angle2;
    /* 0x10 */ char unk_10[0x8];
    /* 0x18 */ s32 unk_18;
} PlayerDemoWork;

typedef struct SprImage {
    /* 0x00 */ s32 data;
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ u16 centerX;
    /* 0x0A */ u16 centerY;
} SprImage;

// Another view of MgPlayerData.
typedef struct PlayerWork {
    /* 0x00 */ char unk_00[0x38];
    /* 0x38 */ s32 velY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ s32 speed;
    /* 0x44 */ char unk_44[0x4];
    /* 0x48 */ f32 radius;
    /* 0x4C */ char unk_4C[0xC];
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ char unk_59[0x3];
    /* 0x5C */ s32 actionFlags;
    /* 0x60 */ char unk_60[0x4];
    /* 0x64 */ f32 punchReach;
    /* 0x68 */ char unk_68[0x74];
    /* 0xDC */ s32 hitFunc;
} PlayerWork;

// Another view of MgItemWork.
typedef struct KoopaItem {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ f32 height;
    /* 0x38 */ char unk_38[0x4];
    /* 0x3C */ s32 rotY;
    /* 0x40 */ char unk_40[0x4];
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 radius;
    /* 0x4C */ char unk_4C[0x4];
    /* 0x50 */ s16 flags;
    /* 0x52 */ s8 type;
    /* 0x53 */ char unk_53[0x1];
    /* 0x54 */ s8 active;
    /* 0x55 */ char unk_55[0x7];
    /* 0x5C */ s32 timer;
    /* 0x60 */ s32 lifeTime;
} KoopaItem;

// Another view of omObjData.
typedef struct CoinStart {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ f32 x;
    /* 0x1C */ f32 y;
    /* 0x20 */ f32 z;
    /* 0x24 */ char unk_24[0x34];
} CoinStart;

typedef struct StageWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} StageWork;

typedef struct GfxWords {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
} GfxWords;

typedef struct FloorWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} FloorWork;

typedef struct FlyCoin {
    /* 0x00 */ s16 kind;
    /* 0x02 */ s16 sprNo;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u16 time;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 scale;
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s16 endX;
    /* 0x1E */ s16 endY;
    /* 0x20 */ s16 dist;
    /* 0x22 */ s16 maxTime;
    /* 0x24 */ s16 wait;
    /* 0x26 */ s16 angle;
    /* 0x28 */ s16 unk_28;
    /* 0x2A */ s16 isGain;
} FlyCoin;

typedef struct SpillCoin {
    /* 0x00 */ s16 isActive;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 sprModel;
    /* 0x06 */ s16 model;
    /* 0x08 */ s16 unk_08;
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 z;
    /* 0x18 */ f32 scaleX;
    /* 0x1C */ f32 scaleY;
    /* 0x20 */ f32 scaleZ;
    /* 0x24 */ s16 wait;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ s16 unk_28;
    /* 0x2A */ s16 unk_2A;
    /* 0x2C */ s16 unk_2C;
    /* 0x30 */ f32 angle;
    /* 0x34 */ f32 speed;
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
} SpillCoin;

typedef struct BgAnim {
    /* 0x00 */ s16 row;
    /* 0x02 */ s16 back;
} BgAnim;

typedef struct ShellRule {
    /* 0x00 */ u16 comLevel;
    /* 0x02 */ u16 koopaNum;
    /* 0x04 */ u16 answer;
    /* 0x06 */ s16 result;
    /* 0x08 */ s16 turnTimer;
    /* 0x0A */ char unk_0A[0x2];
    /* 0x0C */ f32 turnSpeed;
    /* 0x10 */ u16 spinTime;
    /* 0x12 */ u16 spinStartTime;
    /* 0x14 */ s16 swapTime;
    /* 0x16 */ u16 crossTime;
    /* 0x18 */ u16 shuffleNum;
} ShellRule;

typedef struct AnswerRule {
    /* 0x00 */ u16 answer;
    /* 0x02 */ u8 pad_02[0xA];
    /* 0x0C */ u16 unk_0C;
} AnswerRule;

typedef struct CrossRule {
    /* 0x00 */ s16 crossTime;
    /* 0x02 */ u16 shuffleNum;
} CrossRule;

extern SprImage **HuSprResTbl[256];
extern omObjData *MgObjs[16];
extern u16 ContBtn[4];
extern s8 ContStkY[4];
extern omObjData *D_800F3FB4[11];
extern s16 shellGame_EndStep;
extern s16 shellGame_EndTimer;
extern s16 shellGame_IsCameraMoving;
extern s16 shellGame_CameraTimer;
extern s16 shellGame_IslandEndStep;
extern u16 shellGame_BgBufNo;
extern s16 shellGame_ShuffleNo;
extern s16 shellGame_SwapCount;
extern s16 shellGame_SpinSound;
extern u32 shellGame_SpinTime;
extern f32 shellGame_SpinAccel;
extern f32 shellGame_SpinSpeed;
extern omObjData *shellGame_TouchObj;
extern omObjData *shellGame_HitObj;
extern s16 shellGame_IsComChoiceNew;
extern s16 shellGame_ComChoice;
extern f32 shellGame_WalkAngle;
extern f32 shellGame_WalkSpeed;
extern u16 shellGame_WalkTimer;
extern f32 shellGame_PlayerAngle;
extern s16 shellGame_BounceStep;
extern SwapPair shellGame_SwapPairs[2];
extern omObjData *shellGame_ShuffleObj;
extern s16 shellGame_EffectAnims[1]; // the numbers start with 1
extern EffectAnim shellGame_EffectAnims1;
extern BgAnim shellGame_BgAnims;
extern s16 shellGame_BackSpr;
extern Effect shellGame_Effects[0];
extern s16 shellGame_BgModel;
extern BgRow shellGame_BgRows[11];
extern s16 shellGame_PlayerMotionNo;
extern s16 shellGame_IsCom;
extern s16 shellGame_PadNo;
extern s16 shellGame_IsChosen;
extern f32 shellGame_BounceSpeed;
extern f32 shellGame_BounceAngle;
extern KoopaWork shellGame_Koopas[5];
extern ShellRule shellGame_Rule;
extern u16 shellGame_RuleKoopaNum; // Rule.koopaNum
extern AnswerRule shellGame_RuleAnswer; // Rule.answer
extern TurnRule shellGame_RuleTurn; // Rule.turnTimer and Rule.turnSpeed
extern u16 shellGame_RuleSwapTime; // Rule.swapTime
extern CrossRule shellGame_RuleCross; // Rule.crossTime and Rule.shuffleNum
extern s16 shellGame_PlayerNo;
extern omObjData *shellGame_KoopaObjs[5];
extern s16 shellGame_Character;
extern PlayerDemoWork shellGame_PlayerWorks;
extern s16 D_800FFA12_ShellGame;
extern s16 D_800FFA14_ShellGame;
extern PlayerAngle shellGame_PlayerAngles[1];
extern u16 shellGame_ShuffleKinds[]; // 0: spin, 1: swap, 2: cross
extern f32 MgSpeedRun;

void MgPlayerHitFlagSet(s32, u8, s32);
void MgObjTransSet(s32, f32, f32, f32);
void MgObjRotSet(s32, s32, f32, s32);
s32 MgPlayerEffectPlay(s32, u8, f32, f32, f32, f32, f32);
s32 HmfSprFrameSet(s16, s32);
s32 Hu3DDisplayListModelCreate(s32, s32, s32);
f32 Hu3DMotionTimeGet(s16);
f32 Hu3DMotionShiftTimeGet(s16);
void Hu3DMotionStartSet(s16, s32);
void HuAudFXPitchSet(s16, s16);
void HuAudFXStopId(s16);
s32 omVibrate(s16, s16, s16, s16);
s32 SprPos3DSet(s32, s32, s16, f32, f32, f32);
void HuSprAnmSpeedSet(s32, s32, f32);
s32 HuSprGet(s32, s32);
void shellGame_EndMain(omObjData *obj);
void shellGame_IslandEndMain(omObjData *obj);
void shellGame_FadeWait(omObjData* obj);
void shellGame_CameraMove(f32 rate);
u16 shellGame_RandGet(u16 limit);
f32 shellGame_AngleStepGet(f32, f32, f32);
f32 shellGame_AngleGet(f32, f32);
void shellGame_EffectInit(void);
void shellGame_EffectMain(void);
s32 shellGame_EffectAdd(u16 animNo, f32 x, f32 y, f32 z, u16 attr);
void shellGame_DustAdd(omObjData *obj, u16 chance);
void shellGame_DustAddPos(f32 x, f32 y, f32 z);
void shellGame_EffectFlyMain(void);
void shellGame_DizzyMain(omObjData *, s16);
s16 shellGame_TimerMain(void);
s32 shellGame_SprModelLoad(s32 file, s32 attr, s32 layer);
void shellGame_SpillCoinInit(void);
void shellGame_SpillCoinStart(f32 x, f32 y, f32 z);
void shellGame_SpillCoinMain(void);
void shellGame_FlyCoinInit(void);
void shellGame_FlyCoinStart(CoinStart *startObj, omObjData *obj, s16 time, s16 kind);
void shellGame_FlyCoinMain(void);
void shellGame_StageInit(omObjData *obj);
void shellGame_StageMain(omObjData *obj);
void shellGame_KoopaItemInit(omObjData *obj);
void shellGame_PlayerAdd(void);
void shellGame_KoopaCreate(void);
void shellGame_KoopaInit(omObjData *obj);
void shellGame_KoopaMain(omObjData *obj);
void shellGame_ShuffleShow(void);
void shellGame_ShuffleGather(void);
void shellGame_ShuffleNext(void);
void shellGame_ShuffleEnd(void);
void shellGame_ShuffleSpin(void);
void shellGame_ShuffleSwap(void);
void shellGame_ShuffleCross(void);
void shellGame_KoopaOpenMain(void);
void shellGame_KoopaOpenStart(s16 no);
void shellGame_KoopaWorkInit(omObjData *obj);
void shellGame_KoopaSort(s16 *order);
void shellGame_SwapPairSet(SwapPair *pair, u16 *order);
void shellGame_SwapStart(SwapPair *pairs);
void shellGame_SwapMove(SwapPair *pair, f32 rate);
void shellGame_SwapEnd(SwapPair *pairs);
void shellGame_KoopaHideStart(omObjData *obj);
void shellGame_KoopaComeOutStart(omObjData *obj);
void shellGame_ChestOpenStart(omObjData *obj);
void shellGame_ChestCloseStart(omObjData *obj);
void shellGame_ResultSet(u16 result);
void shellGame_BgGfxMake(GfxWords *gfxStart, s16 sprite, s16 step, s32 posX, s32 posY, u16 count, f32 scaleX, f32 scaleY);
void shellGame_PlayerInit(omObjData *obj);
void shellGame_PlayerMain(omObjData *obj);
void shellGame_ComMain(s32 playerObj);
void shellGame_PlayerDemoMain(omObjData *obj);
void shellGame_PlayerWorkInit(u16 no);
void shellGame_PlayerMotionStart(omObjData *obj, s16 motionNo);
void shellGame_PlayerFrontTurn(omObjData *obj);
void shellGame_PlayerTurn(omObjData *obj);
void shellGame_KoopaChoose(omObjData *obj);
void shellGame_PlayerHitCheck(omObjData *playerObj);
void shellGame_PlayerPullIn(omObjData *obj);
void shellGame_PlayerBounce(omObjData *obj);
void shellGame_FloorInit(omObjData *obj);
void shellGame_FloorMain(void);
void shellGame_PlayerLimit(omObjData *obj);
s32 shellGame_PlayerTouch(omObjData *obj, omObjData *koopaObj);
void shellGame_PlayerPushOut(omObjData *obj);
