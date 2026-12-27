#include "common.h"
// BallWork, with the parts that ComMain and PlayerSwim use.
typedef struct BallStateWork {
    /* 0x00 */ u16 state;
    /* 0x02 */ char unk_02[0x40];
    /* 0x42 */ u16 cpuState;
    /* 0x44 */ char unk_44[0xC];
    /* 0x50 */ f32 angle;
} BallStateWork;
 //sizeof unknown

extern omObjData** bumperBalls_PlayerObjs;
void bumperBalls_StageMain(omObjData*);
void bumperBalls_PadUnused(void);
void bumperBalls_Player1Init(omObjData *obj);
void bumperBalls_Player2Init(s32 arg0);
void bumperBalls_Player3Init(s32 arg0);
void bumperBalls_Player4Init (s32 arg0);
void bumperBalls_Fish1Init(omObjData *obj);
void bumperBalls_Fish2Init(omObjData *obj);
void bumperBalls_Fish3Init(omObjData *obj);
void bumperBalls_Fish4Init(omObjData *obj);
void bumperBalls_GameInit(omObjData* obj);
void bumperBalls_StageInit(omObjData* obj);
void bumperBalls_CameraSet(f32 fov, f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z);
extern s16 bumperBalls_Unused2; // only cleared
extern u16 bumperBalls_PlayersLeft;
extern u16 bumperBalls_TimeLeft;
extern omObjData *bumperBalls_IntroObj;
extern omObjData *bumperBalls_EndObj;
extern u16 bumperBalls_Phase;
extern s16 gNumOfControllers;
extern s32 MgHitList;
extern const char bumperBalls_PreloadText[];
extern s16 bumperBalls_IsIsland;
extern s16 bumperBalls_UnusedSprite; // only set
extern s16 bumperBalls_SplashTexture1;
extern s16 bumperBalls_SplashTexture2;
extern s16 bumperBalls_HumanNum; // number of people who are still in the game
extern omObjData* bumperBalls_StageObj;
extern omObjData** bumperBalls_FishObjs;
extern u16 bumperBalls_IntroState;
extern u16 bumperBalls_SecondTimer;

#define HU3D_ATTR_DISPOFF 0x4 // not drawn
#define BALL_RADIUS 50.0f
#define BALL_BOTTOM -50.0f
#define WATER_COLS 6
#define WATER_ROWS 6
#define WATER_VTX_NUM 144
#define TEX_MASK(size) ((size) <= 2 ? 1 : (size) <= 4 ? 2 : (size) <= 8 ? 3 : (size) <= 16 ? 4 : (size) <= 32 ? 5 : (size) <= 64 ? 6 : (size) <= 128 ? 7 : 8)
#define OM_STAT_NO_PAUSE 0x20 // keeps running during that pause
#define OM_STAT_NO_ALL_PAUSE 0x80 // keeps running during omAllPause
#define OM_OBJ_TAG 31000 // tag of memory that is freed together with the objects
#define STICK_SPEED 80.0f
#define SET_STICK(angle, stickX, stickY)                                     \
    *(stickX) = cosdf(angle) * STICK_SPEED;                          \
    *(stickY) = -sindf(angle) * STICK_SPEED
#define PLAYER_BOTTOM -100.0f
#define HU3D_MOTATTR_LOOP 2
#define HU3D_MOTATTR_REV 4 // backwards

/* work data of a player on a ball */
typedef struct BallWork {
    /* 0x00 */ u16 state;
    /* 0x02 */ s16 character;
    /* 0x04 */ u16 player;
    /* 0x06 */ char pad06[0x2];
    /* 0x08 */ f32 height;
    /* 0x0C */ f32 rotY;
    /* 0x10 */ f32 prevRotY;
    /* 0x14 */ f32 targetRotY;
    /* 0x18 */ char pad18[0x8];
    /* 0x20 */ f32 radius;
    /* 0x24 */ Vec vel;
    /* 0x30 */ Vec ballRot;
    /* 0x3C */ u16 dustTimer;
    /* 0x3E */ u16 splashed;
    /* 0x40 */ u8 dust[2];
    /* 0x42 */ u16 cpuState;
    /* 0x44 */ u16 cpuRange;
    /* 0x46 */ u16 cpuWait;
    /* 0x48 */ u16 cpuTime;
    /* 0x4A */ u16 aimTime;
    /* 0x4C */ char pad4C[0x4];
    /* 0x50 */ f32 angle;
    /* 0x54 */ omObjData *target;
    /* 0x58 */ u16 first;
    /* 0x5A */ u16 waitCount;
    /* 0x5C */ Vec lightPos;
    /* 0x68 */ u8 red;
    /* 0x69 */ u8 green;
    /* 0x6A */ u8 blue;
    /* 0x6B */ char pad6B[0x1];
    /* 0x6C */ u16 smokeTimer;
    /* 0x6E */ u8 smoke[4];
    /* 0x72 */ char pad72[0x2];
    /* 0x74 */ f32 smokeScale[4];
    /* 0x84 */ s32 winMotion;
    /* 0x88 */ s32 loseMotion;
    /* gone */ s16 surface;
    /* gone */ Vec slope;
} BallWork;

/* states of a player */
enum {
    BALL_STAND,
    BALL_WALK,
    BALL_RUN,
    BALL_FALL, // falls into the water
    BALL_OUT,
    BALL_CAUGHT, // the fish carries the player away
    BALL_LEFT_OVER // still on the stage at the end
};

typedef struct MinigameVtx16 {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} MinigameVtx16;

/* states of the fish */
enum { FISH_WAIT, FISH_COME, FISH_LEAVE_START, FISH_BITE, FISH_LEAVE, FISH_GONE };

/* work data of the fish that carries a player away */
typedef struct FishWork {
    /* 0x00 */ u16 player;
    /* 0x02 */ u16 state;
    /* 0x04 */ u16 fromLeft;
    /* 0x06 */ u16 modelA;
    /* 0x08 */ u16 modelB;
    /* 0x0C */ f32 angle;
    /* 0x10 */ f32 angleStep;
    /* 0x14 */ f32 speed;
    /* 0x18 */ f32 rise;
    /* 0x1C */ f32 startX;
} FishWork;

/* what a computer player does */
enum {
    BALL_COM_NONE,
    BALL_COM_PUSH_EDGE, // rolls against the player nearest to the edge
    BALL_COM_WAIT,
    BALL_COM_PUSH_TARGET, // rolls against one player
    BALL_COM_AVOID // rolls into a direction without other players
};

/* phases of the game (Phase) */
enum { BALL_GAME_INTRO, BALL_GAME_PLAY, BALL_GAME_END };

// Messages for GMesCreate. Mario Party 3 has other numbers.
enum GMES_MES {
    GMES_MES_START_A, // "START": the letters open vertically
    GMES_MES_START_B, // "START", another animation
    GMES_MES_START_C, // "START", another animation
    GMES_MES_FINISH_A, // "FINISH"
    GMES_MES_FINISH_B, // "FINISH", another animation
    GMES_MES_FINISH_C, // "FINISH", bounces twice
    GMES_MES_WINNER, // name of the character and "WON!"
    GMES_MES_LOSER, // name of a character and "LOSES"; no minigame shows it
    GMES_MES_TEXT_ZOOM, // given text that stretches in and shrinks out
    GMES_MES_TEXT, // given text, shown still
    GMES_MES_TIMER, // two digits that count down
    GMES_MES_GREAT, // "GREAT!"
    GMES_MES_BRAVO, // "BRAVO!"
    GMES_MES_STRIKE, // "STRIKE!"
    GMES_MES_RECORD, // "NEW RECORD"
    GMES_MES_READY_GO, // "READY", then "GO!"
    GMES_MES_GAME_OVER, // "GAME OVER"
    GMES_MES_WINNERS_2, // two names and "WON!"
    GMES_MES_TIME_UP, // "TIME UP"
    GMES_MES_DRAW, // "DRAW"
    GMES_MES_GOAL, // "GOAL"
    GMES_MES_WINNERS_3, // three names and "WON!"
    GMES_MES_WINNERS_4, // four names and "WON!"
    GMES_MES_GOT_ITEM_A, // "GOT ITEM!"
    GMES_MES_GOT_ITEM_B // "GOT ITEM", with a different mark
};

/* steps at the end of the game; nothing leads to the steps 6, 7 and 9 of the switch */
enum {
    BALL_END_TURN_START,
    BALL_END_TURN,
    BALL_END_CHEER,
    BALL_END_LEAVE = 8,
    BALL_END_RESULT = 10,
    BALL_END_MESSAGE,
    BALL_END_COASTER,
    BALL_END_FINISH,
    BALL_END_FINISH_WAIT
};

// Flags of GW_PLAYER.
enum PlayerFlags {
    PLAYER_IS_CPU = 1,
    PLAYER_UNK_04 = 4 // an event changes the size of the player's model on the board
};

extern s32 bumperBalls_WaterModel;
extern Gfx *bumperBalls_WaterGfx[];
extern Vtx *bumperBalls_WaterVtx1[];
extern f32 bumperBalls_WaterAngles[WATER_ROWS * 2][WATER_COLS][2];
extern f32 bumperBalls_WaterTexLeft;
extern f32 bumperBalls_WaterTexTop;
extern f32 bumperBalls_WaterTexRight;
extern f32 bumperBalls_WaterTexBottom;
extern f32 bumperBalls_WaterStepX;
extern f32 bumperBalls_WaterStepY;
extern Vtx *bumperBalls_WaterVtx2[];
extern u8 omAllPauseF;
extern u16 bumperBalls_ComTable1[];
extern u16 bumperBalls_ComTable3[];
extern u16 bumperBalls_ComTable2[];

typedef struct BallTexture {
    /* 0x00 */ char name[0x18];
    /* 0x18 */ u8 fmt;
    /* 0x19 */ u8 siz;
    /* 0x1A */ u8 width;
    /* 0x1B */ u8 height;
    /* 0x1C */ char pad1C[0x4];
    /* 0x20 */ u16 nameHash;
    /* 0x24 */ void *img;
    /* 0x28 */ char pad28[0x4];
    /* 0x2C */ struct BallTexture *palette;
} BallTexture;

extern BallTexture *HuTexTbl;
extern BallTexture *bumperBalls_WaterTex2;
extern BallTexture *bumperBalls_WaterTex1;
extern u16 bumperBalls_EndStep;
extern u16 bumperBalls_Winner;
extern omObjData *bumperBalls_WinnerObj;
extern f32 bumperBalls_WinnerTurnSpeed;
extern u16 bumperBalls_Winners[];
extern u16 bumperBalls_WinnerCount;
extern u16 bumperBalls_EndTimer;
extern u16 bumperBalls_Unused1; // only cleared
extern u16 bumperBalls_IsLeaving;
extern s8 ContStkY[];

f32 Hu3DMotionTimeGet(s16 modelId);
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);
void bumperBalls_DustMain(omObjData *obj);
f32 HuTriSideXZ(f32 x, f32 z, s16 *a, s16 *b);
void bumperBalls_BallHitSound(f32 speed, u16 player);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
void HuVecFaceNormal(s16 *a, s16 *b, s16 *c, Vec *out);
double fmod(double x, double y);
void HuAudFXPitchSet(s32 seNo, s32 pitch);
void HuAudFXVolSet(s16 index, s8 val);
void bumperBalls_FishMain(omObjData *obj);
void bumperBalls_ComStateSet(omObjData *obj);
u16 bumperBalls_ComSafeCheck(omObjData *obj, f32 scale);
u16 bumperBalls_OutPlayerHit(omObjData *obj);
void bumperBalls_BallFall(omObjData *obj);
int strcmp(const char *, const char *);
void bumperBalls_WaterGfxMake(void);
s32 Hu3DDisplayListModelCreate(s32 attr, void *dl, s32 mode);
void bumperBalls_IntroMain(omObjData *obj);
void bumperBalls_EndMain(omObjData *obj);
u16 bumperBalls_BallHit(omObjData *obj);
void bumperBalls_DustAdd(omObjData *obj);
void bumperBalls_FishInit(omObjData *obj, s32 player);
void bumperBalls_ComPushTarget(omObjData *obj, s8 *stickX, s8 *stickY);
void bumperBalls_PlayerFallWater(omObjData *obj);
void bumperBalls_ComAvoid(omObjData *obj, s8 *stickX, s8 *stickY);
void bumperBalls_ComPushEdge(omObjData *obj, s8 *stickX, s8 *stickY);
void bumperBalls_WaterInit(void);
void bumperBalls_GameMain(omObjData *obj);
void bumperBalls_PlayerMain(omObjData *obj);
s32 bumperBalls_PointInFace();
void bumperBalls_WaterMain();
void bumperBalls_PlayerSwim(omObjData* obj);
s32 bumperBalls_NobodyFallingCheck(void);
s32 bumperBalls_PlayerOutCheck(omObjData* obj);
void bumperBalls_ComMain(omObjData* obj, s8* stickX, s8* stickY);

// The files of a character.
// BallWork as PlayerInit uses it.
typedef struct BallInitWork {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ char unk_04[0x50];
    /* 0x54 */ s8 unk_54;
    /* 0x55 */ char unk_55[0x3];
    /* 0x58 */ s16 first;
    /* 0x5A */ s16 waitCount;
} BallInitWork;

extern Vec3f bumperBalls_StartPos[4];
extern char *bumperBalls_BallTexNames[6];
extern u8 bumperBalls_IsPlaceUsed[4];
extern u8 bumperBalls_PlayerCount;

void HmfSprAttrChange(s16, u8, u8);
s32 Hu3DMotionCopy(s16, s16);
void Hu3DModelTexReplace(s16, s32, s32);
f32 HuFaceHeightGet(f32, f32, s32, s32, s32);
void Hu3DGridHitCheck(s16, s32, s32, s32);
s32 Hu3DGridHitListNext(s32);
void MgModelVtxBufCopy(s16);
void bumperBalls_PlayerInit(omObjData *obj, s32 no);
void bumperBalls_ExitMain(void);
f32 bumperBalls_GroundGet(f32 x, f32 startY, f32 z);
void bumperBalls_PointInFaceCallback(s32 no, s32 indices, s32 verts, s32 pos);
void bumperBalls_ComWait(omObjData *obj, s8 *stickX, s8 *stickY);
void bumperBalls_GameExit(void);
