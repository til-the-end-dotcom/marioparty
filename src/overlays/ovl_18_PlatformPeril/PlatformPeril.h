#include "common.h"

typedef struct CoinPlace {
/* 0x00 */ union {
        f32 float32;
        s32 signed32;
    } kind;
    f32 unk4;
    f32 x;
    f32 y;
    f32 z;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
} CoinPlace;

typedef struct CoursePart {
    /* 0x00 */ union {
        s32 signed32;
        f32 float32;
    } kind;
    /* 0x04 */ s32 state;
    /* 0x08 */ void *mainFunc;
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 z;
    /* 0x18 */ f32 wallX;
    /* 0x1C */ f32 wallY;
    /* 0x20 */ f32 wallZ;
} CoursePart; // 0x24

//extern s32 HmfModelData;
typedef struct PlayerState {
    /* 0x00 */ s32 state;
    /* 0x04 */ f32 fall;
} PlayerState; // 0x08

extern PlayerState platformPeril_PlayerStates[]; // 0: runs, 1: falls, 2: at the goal, 3: out
extern s32 platformPeril_ComLevels[];
void platformPeril_BackgroundInit(omObjData*);
void platformPeril_ExitMain(void);
void platformPeril_GameInit(omObjData*);
void platformPeril_CameraInit(void);
void platformPeril_CoinCreate(void);
void platformPeril_PlayerCreate(void);

extern s8 MgKnockbackF;
extern omObjData* MgPlayerObjs[];
extern f32 platformPeril_FrontZ;
extern s32 platformPeril_IsGoalReached[]; // for each player; the code also reaches PlayersLeft as the sixth
extern omObjData* MgObjs[];
extern u16 MgObjNum;
extern CoinPlace platformPeril_CoinPlaces[];
extern s32 platformPeril_CoinNum;
extern omObjData* platformPeril_CourseObjs[];
extern s32 platformPeril_StateTimer;
extern s32 platformPeril_State; // step of the game
extern f32 MgAccelDiv;
extern CoursePart platformPeril_Course[];
extern s32 platformPeril_CourseObjNo;
extern s32 platformPeril_CourseObjNum;
extern s32 platformPeril_StartOrder[];

typedef struct CoinPlaceFunc {
    /* 0x00 */ s32 kind;
    /* 0x04 */ void *mainFunc;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 y;
    /* 0x10 */ f32 z;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
} CoinPlaceFunc;

typedef struct PartOrder {
    /* 0x00 */ s32 no[6];
} PartOrder;

typedef struct PartMap {
    /* 0x00 */ s32 num;
    /* 0x04 */ u8 tiles[80];
} PartMap;

typedef struct AngleLog {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
} AngleLog;

// The files of a character.
typedef struct Dust {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 sprite;
    /* 0x04 */ char unk_04[0x6];
    /* 0x0A */ s16 angle;
    /* 0x0C */ s16 speed;
    /* 0x0E */ s16 timer;
    /* 0x10 */ s16 isActive;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ char unk_16[0x2];
    /* 0x18 */ f32 x;
    /* 0x1C */ f32 y;
    /* 0x20 */ f32 z;
} Dust;

typedef struct GoalCameraKey {
    /* 0x00 */ f32 zoom;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 z;
    /* 0x10 */ f32 rotX;
    /* 0x14 */ f32 rotY;
    /* 0x18 */ f32 rotZ;
    /* 0x1C */ f32 time;
    /* 0x20 */ s32 unk_20;
} GoalCameraKey;

typedef struct CameraKey {
    /* 0x00 */ f32 zoom;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 z;
    /* 0x10 */ f32 rotX;
    /* 0x14 */ f32 rotY;
    /* 0x18 */ f32 rotZ;
    /* 0x1C */ f32 time;
    /* 0x20 */ u8 event;
} CameraKey;

typedef struct StartPart {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ f32 y;
} StartPart;

typedef struct PartInitWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u8 type;
    /* 0x05 */ s8 no;
} PartInitWork;

typedef struct PlatformWork {
    /* 0x00 */ char unk_00[0x5];
    /* 0x05 */ u8 no;
} PlatformWork;

typedef struct StartWork {
    /* 0x00 */ char unk_00[0x5];
    /* 0x05 */ u8 no;
} StartWork;

typedef struct CoinWork {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ u8 star;
    /* 0x25 */ char unk_25[0xF];
    /* 0x34 */ f32 height;
    /* 0x38 */ char unk_38[0x4];
    /* 0x3C */ s32 angle;
    /* 0x40 */ char unk_40[0x4];
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 radius;
    /* 0x4C */ char unk_4C[0x6];
    /* 0x52 */ s8 type;
    /* 0x53 */ char unk_53[0x1];
    /* 0x54 */ s8 isActive;
    /* 0x55 */ char unk_55[0x7];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
} CoinWork;

// Another view of MgPlayerData.
typedef struct PlayerWork {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ f32 angle;
    /* 0x40 */ char unk_40[0x10];
    /* 0x50 */ s16 stateFlags;
    /* 0x52 */ char unk_52[0x2];
    /* 0x54 */ s8 hitObjNo;
    /* 0x55 */ char unk_55[0x1];
    /* 0x56 */ s8 padNo;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ char unk_59[0x3];
    /* 0x5C */ s32 actionFlags;
} PlayerWork;

typedef struct CameraPlace {
    /* 0x00 */ f32 zoom;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 z;
    /* 0x10 */ f32 rotX;
    /* 0x14 */ f32 rotY;
    /* 0x18 */ f32 rotZ;
} CameraPlace;

typedef struct SwapItem {
    /* 0x00 */ s32 value;
    /* 0x04 */ char unk_04[0xC];
    /* 0x10 */ s32 unk_10;
} SwapItem;

typedef struct PadWork {
    /* 0x00 */ char unk_00[0x56];
    /* 0x56 */ s8 padNo;
} PadWork;

typedef struct PlayerPos {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ f32 x;
    /* 0x1C */ f32 y;
    /* 0x20 */ f32 z;
} PlayerPos;

extern u16 ContBtn[4];
extern omObjData *MgFloorObjs[33];
extern s8 ContStkY[4];
extern s32 platformPeril_ResultTimer;
extern s32 platformPeril_MusicTime;
extern s32 platformPeril_StartX[4];
extern PartMap platformPeril_PartMaps[];
extern CoursePart platformPeril_CourseParts[];
extern s32 platformPeril_Coins[5];
extern f32 platformPeril_ComAngles[4];
extern s32 platformPeril_ComButtons[4];
extern s32 platformPeril_PlayerBits[];
extern s32 platformPeril_IsGoalStickSet;
extern CameraKey platformPeril_IntroCameraKeys[];
extern CameraKey *platformPeril_UnusedCameraKey;
extern s32 platformPeril_UnusedCameraKeyNo;
extern f32 platformPeril_IntroCameraRate;
extern CameraKey *platformPeril_IntroCameraKey;
extern s32 platformPeril_IntroCameraKeyNo;
extern s32 platformPeril_IsStartMesShown;
extern s32 platformPeril_IsMusicStarted;
extern GoalCameraKey platformPeril_GoalCameraKeys[];
extern f32 platformPeril_GoalCameraRate;
extern GoalCameraKey *platformPeril_GoalCameraKey;
extern s32 platformPeril_GoalCameraKeyNo;
extern s32 platformPeril_RandomSeed;
extern s32 platformPeril_IsGoalCameraDone;
extern StartPart *platformPeril_StartObj; // the second of CourseObjs
extern s32 platformPeril_StartOrder2;
extern s32 platformPeril_StartOrder3;
extern s32 platformPeril_StartOrder4;
extern void *platformPeril_UnusedFile;
extern s16 platformPeril_UnusedAnim;
extern s16 platformPeril_UnusedSprite; // loaded, but never shown
extern s32 platformPeril_GoalTimer; // only counted
extern f32 platformPeril_UnusedNumbers[6]; // only set
extern s32 platformPeril_Winner; // -1: none yet
extern f32 platformPeril_GoalZ;
extern s32 platformPeril_IsCom[4];
extern s32 platformPeril_ComJumpWait[4];
extern s32 platformPeril_RunTimer;
extern Dust platformPeril_Dusts[16];
extern omObjData *platformPeril_PlayerObjs[1];
extern omObjData *platformPeril_PlayerObj2[1]; // the second of PlayerObjs
extern omObjData *platformPeril_PlayerObj3;
extern omObjData *platformPeril_PlayerObj4;
extern AngleLog platformPeril_ComAngleLog[4]; // the last four directions of each computer player
extern s32 platformPeril_RankOrder[4];
extern f32 platformPeril_PlayerRows[4];
extern u8 platformPeril_CourseMap[][12];
extern s32 platformPeril_PlayersLeft; // one bit for each player

void MgPlayerHitFlagSet(s32, u8, s32);
void MgObjSpriteModelSet(s32, s32, s32, s32);
s32 HmfSprFrameSet(s16, s32);
s32 Hu3DMotionCopy(s16, s16);
void platformPeril_GameMain(omObjData *obj);
s32 platformPeril_IntroCheck(void);
s32 platformPeril_RaceEndCheck(void);
void platformPeril_CoinMain(void);
void platformPeril_CourseMake(CoursePart *course);
void platformPeril_CourseCreate(void);
void platformPeril_CourseObjInit(omObjData *obj);
void platformPeril_CoinShadowMain(omObjData* obj);
void platformPeril_CoinInit(omObjData *obj);
void platformPeril_PlayerInit(omObjData* obj, s32 dir, s32 file, u16 playerNo, f32 x, f32 y, f32 z);
void platformPeril_Player1Init(omObjData *obj);
void platformPeril_Player2Init(omObjData *obj);
void platformPeril_Player3Init(omObjData *obj);
void platformPeril_Player4Init(omObjData *obj);
void platformPeril_PlayerMain(omObjData *obj);
void platformPeril_CameraKeyBlend(f32 rate, CameraKey *key, CameraPlace *out);
void platformPeril_BackgroundCreate(void);
s32 platformPeril_ComTurnGet(omObjData *obj);
s32 platformPeril_ComMiddleDirGet(s32 column);
f32 platformPeril_GoalAngleGet(f32 x);
s32 platformPeril_IsAngleNear(f32 angle1, f32 angle2);
s32 platformPeril_ComIsSteady(s32 no);
f32 platformPeril_ComJumpAngleGet(omObjData *obj, s32 *isJump);
f32 platformPeril_ComRunAngleGet(s32 obj);
void platformPeril_RankUpdate(void);
s32 platformPeril_ComRankGet(s32 no);
void platformPeril_Swap(SwapItem *a, s32 *b);
s32 platformPeril_TileGet(omObjData *obj);
void platformPeril_ComMain(omObjData *obj);
void platformPeril_TilePosGet(f32 x, f32 y, f32 z, s32 *column, s32 layer, s32 row);
void platformPeril_PlayerControl(omObjData *obj);
void platformPeril_PlayerStart(omObjData *obj);
void platformPeril_EffectMain(void);
void platformPeril_WorkInit(void);
s32 platformPeril_DustSpriteCreate(s32 file, s32 attr1, s32 attr2);
void platformPeril_DustAdd(f32 x, f32 y, f32 z);
void platformPeril_DustMain(void);
void platformPeril_DoNothing1(void);
void platformPeril_IntroCameraInit(void);
s32 platformPeril_IntroCameraMain(void);
void platformPeril_GoalCameraInit(PlayerPos *player);
s32 platformPeril_GoalCameraMain(void);
void platformPeril_DoNothing3(void);
