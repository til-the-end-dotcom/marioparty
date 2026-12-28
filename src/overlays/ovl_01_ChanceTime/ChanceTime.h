#include "common.h"
void chanceTime_Player2Init(omObjData *);
void chanceTime_Player3Init(omObjData *);
void chanceTime_Player4Init(omObjData *);
void chanceTime_FlagMain(omObjData*);
void chanceTime_FlagInit(s32);
void chanceTime_KoopaWheelMain(omObjData *obj);
void chanceTime_StageMain(omObjData*);
extern s8 chanceTime_IsTradeDone;
extern s8 chanceTime_NothingKind;
extern u8 chanceTime_LeftPlayer;
extern u8 chanceTime_RightPlayer;
extern u8 chanceTime_TradeNo;
extern s32* chanceTime_CharacterNames[];
extern s8 chanceTime_IsNothingReverse;
extern s8 chanceTime_IsStarGiven;
extern s8 chanceTime_IsStarTradeDone;
extern s8 chanceTime_IsStarGiveOn;
extern s8 chanceTime_StarTaker;
extern s8 chanceTime_StarGiver;
extern s8 chanceTime_IsPadLocked;
extern s8 chanceTime_IsStageSet;
extern s8 chanceTime_IsMessDone;
extern s16 chanceTime_IsKoopaWheelHit;
extern s16 chanceTime_WheelModel;
extern omObjData* chanceTime_FlagObj;
extern u32 chanceTime_FlagModel;
extern s8 chanceTime_IsKoopaTime;
extern s8 chanceTime_PlayerOrder[4]; // the player who takes part, then the others
extern s8 chanceTime_Player2No;
extern s8 chanceTime_Player3No;
extern s8 chanceTime_Player4No;

#define COIN_MAX 20
#define HU3D_ATTR_DISPOFF 0x4 // not drawn
#define HU3D_MOTATTR_LOOP 2
#define WHEEL_NUM 3

/* a coin or a star that flies from one player to the other */
typedef struct FlyItem {
    /* 0x00 */ s16 model;
    /* 0x04 */ Vec pos;
    /* 0x10 */ f32 height;
    /* 0x14 */ f32 angle;
    /* 0x18 */ s8 active;
    /* 0x19 */ s8 done;
} FlyItem;

 // sizeof 0x18

typedef struct {
    /* 0x00 */ s16 attr;
    /* 0x02 */ s16 loopStart; // a looping motion goes on from this frame
    /* 0x04 */ s16 texAnimNo;
    /* 0x08 */ s32 dataNum;
} MgPlayerMotion;

typedef struct MgMotionTimer {
    /* 0x00 */ s16 attr;
    /* 0x02 */ u16 motionNo;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 texAnimNo;
    /* 0x08 */ s32 time;
    /* 0x0C */ f32 loopStart;
} MgMotionTimer;

/* functions of a game that run instead of the common ones; where a result is checked, 1 skips the common code */
typedef union {
    void *table[21];
    struct {
        /* 0x00 */ void (*preMain)(omObjData *);
        /* 0x04 */ void (*postMain)(omObjData *);
        /* 0x08 */ s32 (*jump)(omObjData *);
        /* 0x0C */ s32 (*stickAction)(omObjData *, struct MgObjWork *);
        /* 0x10 */ s32 (*fallStart)(omObjData *, f32 *);
        /* 0x14 */ s32 (*hipDrop)(omObjData *);
        /* 0x18 */ s32 (*stomped)(omObjData *, struct MgObjWork *);
        /* 0x1C */ s32 (*land)(omObjData *, struct MgObjWork *);
        /* 0x20 */ s32 (*punch)(omObjData *);
        /* 0x24 */ s32 (*actionUpdate)(omObjData *, s32);
        /* 0x28 */ s32 (*buttonA)(omObjData *);
        /* 0x2C */ s32 (*buttonB)(omObjData *);
        /* 0x30 */ s32 (*swingDown)(omObjData *, f32 *, f32 *, f32 *);
        /* 0x34 */ s32 (*swingRound)(omObjData *, f32 *, f32 *, f32 *);
        /* 0x38 */ s32 (*airAttack)(omObjData *);
        /* 0x3C */ s32 (*punchHit)(omObjData *, f32, f32, f32);
        /* 0x40 */ s32 (*canHitCheck)(omObjData *, omObjData *);
        /* 0x44 */ s32 (*hit)(omObjData *, omObjData *, f32, f32);
        /* 0x48 */ s32 (*shadowUpdate)(omObjData *, f32 *, f32 *, f32 *, f32 *, Vec *);
        /* 0x4C */ s32 (*release)(omObjData *, omObjData *);
        /* 0x50 */ void (*posCheck)(omObjData *, f32 *, f32 *, f32 *);
    } f;
} MgPlayerCallbacks;

typedef struct {
    /* 0x00 */ u8 hitFlags[6];
    /* 0x06 */ u16 flags;
    /* 0x08 */ s32 slowdown;
    /* 0x0C */ s32 grip;
    /* 0x10 */ s32 tiltScale;
    /* 0x14 */ char pad14[0xD];
    /* 0x21 */ u8 spriteNos[0x13];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char pad44[0x4];
    /* 0x48 */ f32 radius;
    /* 0x4C */ f32 airSpeedScale;
    /* 0x50 */ u16 stateFlags;
    /* 0x52 */ u8 motionLockF;
    /* 0x53 */ s8 floorNo;
    /* 0x54 */ s8 hitObjNo;
    /* 0x55 */ s8 wallNo;
    /* 0x56 */ s8 padNo;
    /* 0x57 */ u8 stickHistoryNo;
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ u8 texAnimModelNo;
    /* 0x5A */ u8 texAnimMotionNo;
    /* 0x5B */ char pad5B[0x1];
    /* 0x5C */ s32 actionFlags;
    /* 0x60 */ f32 cameraYaw;
    /* 0x64 */ f32 punchReach;
    /* 0x68 */ f32 hitReach;
    /* 0x6C */ f32 swingReach;
    /* 0x70 */ f32 swingRadius;
    /* 0x74 */ char pad74[0x10];
    /* 0x84 */ f32 slopeX;
    /* 0x88 */ f32 slopeY;
    /* 0x8C */ f32 slopeZ;
    /* 0x90 */ f32 tiltX;
    /* 0x94 */ f32 tiltY;
    /* 0x98 */ f32 tiltZ;
    /* 0x9C */ u16 squashTime;
    /* 0x9E */ char pad9E[0x2];
    /* 0xA0 */ f32 squashScale;
    /* 0xA4 */ f32 speedScale;
    /* 0xA8 */ f32 frameMax;
    /* 0xAC */ u16 runTime;
    /* 0xAE */ u16 blinkTime;
    /* 0xB0 */ u16 spinTime;
    /* 0xB2 */ u8 blinkFrame;
    /* 0xB3 */ s8 hitPlayerNo;
    /* 0xB4 */ s8 soundState;
    /* 0xB5 */ s8 soundNo;
    /* 0xB6 */ s16 actionTime;
    /* 0xB8 */ omObjData *holdObj;
    /* 0xBC */ f32 throwScale;
    /* 0xC0 */ u16 loopCount;
    /* 0xC2 */ u16 loopNum;
    /* 0xC4 */ char padC4[0x2];
    /* 0xC6 */ u16 motionChangeF;
    /* 0xC8 */ MgMotionTimer timer;
    /* 0xD8 */ MgPlayerMotion *motions;
    /* 0xDC */ s32 (*hitFunc)(omObjData *, omObjData *);
    /* 0xE0 */ u16 punchF;
    /* 0xE2 */ u8 faceAnims[0x12];
    /* 0xF4 */ MgPlayerCallbacks cb;
    /* 0x148 */ s32 gameWork;
    /* gone */ s8 headNo;
    /* gone */ s32 stickHistory[6];
    /* gone */ f32 ceilingY;
    /* gone */ f32 duckScale;
} MgPlayerData;

/* work data of a minigame object (not a player) */
typedef struct MgObjWork {
    /* 0x00 */ char pad00[0x4];
    /* 0x04 */ u8 type;
    /* 0x05 */ u8 no;
    /* 0x06 */ char pad06[0x1];
    /* 0x07 */ u16 flags;
    /* 0x09 */ char pad09[0x3];
    /* 0x0C */ f32 tiltScale;
    /* 0x10 */ f32 topY;
    union {
        /* 0x14 */ f32 mtx[2][4][4]; // of an object that players stand on: its matrix and the inverse
        struct {
            /* 0x18 */ char unk18[4];
            /* 0x1C */ s16 motion;
        } coffin; // of a coffin in Coffin Congestion
    } u;
    /* 0x94 */ f32 height;
    /* 0x98 */ f32 radius;
    /* 0x9C */ f32 minX;
    /* 0xA0 */ f32 minZ;
    /* 0xA4 */ f32 maxX;
    /* 0xA8 */ f32 maxZ;
    /* 0xAC */ void *work;
    /* gone */ f32 slowdown;
    /* gone */ f32 grip;
} MgObjWork;

/* work of the process that MBTrailCreate starts to follow an object */
typedef struct MBTrail {
    /* 0x00 */ Process *process;
    /* 0x04 */ Object *object;
    /* 0x08 */ Object *target;
    /* 0x0C */ Vec ofs;
    /* 0x18 */ f32 scale;
    /* 0x1C */ s16 type;
    /* 0x1E */ u16 flags;
} MBTrail;

extern FlyItem chanceTime_FlyItems[COIN_MAX];
extern s8 chanceTime_TradeObjNos[2];
extern u16 chanceTime_SavedButtons[MAX_PLAYERS];
extern u16 ContBtn[];
extern s8 chanceTime_SavedStickX[MAX_PLAYERS];
extern s8 chanceTime_SavedStickY[MAX_PLAYERS]; // what the pads really say
extern s8 ContStkY[];
extern u16 chanceTime_SavedButtonsNew[MAX_PLAYERS];
extern u16 chanceTime_PadButtons[MAX_PLAYERS]; // what the game puts in for the players
extern s8 chanceTime_PadStickX[MAX_PLAYERS];
extern s8 chanceTime_PadStickY[MAX_PLAYERS];
extern u16 chanceTime_PadButtonsNew[MAX_PLAYERS];
extern s8 chanceTime_IsCoinGiveOn;
extern s16 chanceTime_CoinGiveNum;
extern s16 chanceTime_CoinStartCount;
extern s16 chanceTime_CoinDoneCount;
extern f32 chanceTime_CoinRate;
extern s8 chanceTime_CoinGiver;
extern s8 chanceTime_IsCoinPause;
extern f32 chanceTime_CoinGiveRot;
extern s8 chanceTime_IsCoinSwapOn;
extern s16 chanceTime_SwapCoinNums[2]; // at most 10 for each player
extern f32 chanceTime_SwapCoinRates[2];
extern s16 chanceTime_SwapCoins[2];
extern s8 chanceTime_IsRightCoinsAdded;
extern f32 chanceTime_CoinSwapRot;
extern s8 chanceTime_IsLeftCoinsAdded;
extern s8 chanceTime_IsStarSwapOn;
extern s8 chanceTime_SwapStarNums[2];
extern Vec chanceTime_WalkPos[6];
extern u8 omSysPauseEnableFlag;
extern u16 MgObjNum;
extern omObjData *MgFloorObjs[];
extern omObjData *chanceTime_WheelObjs[WHEEL_NUM];
extern omObjData *chanceTime_TradeObj;
extern s32 chanceTime_HostStep;
extern s32 chanceTime_HostTime;
extern s16 chanceTime_HostSound;
extern s8 chanceTime_IsLeftArrived;
extern s8 chanceTime_IsRightArrived;
extern s8 chanceTime_IsTradeOn;
extern s8 chanceTime_HostState;
extern Vec chanceTime_StarFrom;
extern Vec chanceTime_StarPathFrom[];
extern Vec chanceTime_StarPathTo[];
extern Object *chanceTime_StarModelObj;
extern MBTrail *chanceTime_StarTrail;

void chanceTime_CoinClear(omObjData *obj);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
s16 chanceTime_CoinAdd(s8 no);
void MBCoinTakeCreateSound(s32 playerIndex, s32 coinAmount, s32 soundF);
void chanceTime_StarSwapProc(void);
void MBStatusDuelMapInit();
void MBBoardBackCreate(void);
void chanceTime_KoopaInit(omObjData *obj);
void chanceTime_StageInit(omObjData *);
void chanceTime_GroundInit(omObjData *);
void chanceTime_WheelModelLoad(void);
void chanceTime_KoopaWheelInit(omObjData *);
void chanceTime_WheelShadowInit(omObjData *);
void Hu3DMotionCopy(s16 modelId, s16 srcId);
void MBStatusDuelPlayerSet(s32 playerNo1, s32 playerNo2);
void MBStatusShowAll(void);
void chanceTime_IntroMessProc(void);
void MBStatusTradeFirstMove(void);
void MgPlayerHitFlagSet(omObjData *obj, u8 index, s8 value);
void MBStatusTradeSecondMove(void);
void chanceTime_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z);
s16 chanceTime_WheelHitCheck(omObjData *obj, f32 size, omObjData *player);
void chanceTime_OtherPlayerMain(omObjData *obj);
s32 chanceTime_CoinGiveMain(omObjData *obj, s8 from, s16 num);
s32 chanceTime_CoinSwapMain(omObjData *obj, s16 left, s16 right);
s32 chanceTime_StarSwapStart(s16 left, s16 right);
void chanceTime_OvlEntry(void);
void chanceTime_HostMain(omObjData *obj);

extern s8 chanceTime_IsHostReady;
extern Vec chanceTime_StarTo;

f32 sinf(f32);
f32 cosf(f32);
void MBMusicPauseFadeDown(void);
void MBMusicPauseFadeUp(void);
void MBStatusFaceReset(s32, s32);
void chanceTime_PlayerInit(omObjData *obj);
void chanceTime_OtherPlayerCreate(s16 no);
void chanceTime_HostInit(omObjData* obj);

// A place on the ground.
typedef struct WalkPoint {
    /* 0x00 */ f32 x;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ f32 z;
} WalkPoint;

// The states of the three wheels.
typedef struct WheelStateSet {
    /* 0x00 */ s16 left;
    /* 0x02 */ s16 middle;
    /* 0x04 */ s16 right;
} WheelStateSet;

// Coins that the two players get.
typedef struct CoinChange {
    /* 0x00 */ s16 left;
    /* 0x02 */ s16 right;
} CoinChange;

// Stars that the two players get.
typedef struct StarChange {
    /* 0x00 */ s16 left;
    /* 0x02 */ s16 right;
} StarChange;

// Another view of MgPlayerData.
typedef struct WalkPlayer {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ s32 speed;
    /* 0x44 */ char unk_44[0x12];
    /* 0x56 */ s8 padNo;
    /* 0x57 */ char unk_57[0x5];
    /* 0x5C */ s32 actionFlags;
} WalkPlayer;

// Another view of MgPlayerData.
typedef struct PlayerWork {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ f32 height;
    /* 0x38 */ char unk_38[0x4];
    /* 0x3C */ f32 angle;
    /* 0x40 */ char unk_40[0x16];
    /* 0x56 */ s8 padNo;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ s8 playerNo;
} PlayerWork;

// Another view of MgPlayerData.
typedef struct OtherPlayerWork {
    /* 0x00 */ char unk_00[0x56];
    /* 0x56 */ s8 padNo;
} OtherPlayerWork;

// Work of a wheel.
typedef struct WheelWork {
    /* 0x00 */ s8 faceNo;
    /* 0x02 */ s16 face[4];
    /* 0x0A */ s16 itemNo;
    /* 0x0C */ s16 item[21];
    /* 0x36 */ s16 itemNum;
    /* 0x38 */ f32 rot;
} WheelWork;

// Another view of MgObjWork.
typedef struct WheelObjWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
    /* 0x06 */ char unk_06[0x22];
    /* 0x28 */ WheelWork *wheel;
} WheelObjWork;

extern f32 MgJumpSpeed;
extern f32 MgGravity;
extern s8 chanceTime_IsHitReady;
extern s8 chanceTime_KoopaState;
extern WalkPoint chanceTime_WalkLeftPos;
extern u32 chanceTime_IntroTime;
extern s32 chanceTime_IsLanded;
extern s8 chanceTime_IsResultStart;
extern s8 chanceTime_IsExitFadeOn;
extern s8 chanceTime_IsExitStart;
extern s8 chanceTime_IsTitleSoundOn;
extern s8 chanceTime_IsTitleGrown;
extern f32 chanceTime_TitleAngle;
extern s16 chanceTime_TitleAlpha;
extern u16 chanceTime_IsComOrderSet;
extern s16 chanceTime_LastButtons;
extern u8 chanceTime_ComWheelNo;
extern u16 chanceTime_IsUnderWheel;
extern s8 chanceTime_WalkMiddleStep;
extern s8 chanceTime_WalkOutStep;
extern s8 chanceTime_WalkLeftStep;
extern s32 chanceTime_WalkLeftTime;
extern s8 chanceTime_TradeStep;
extern s32 chanceTime_TradeWait;
extern s32 chanceTime_KoopaTime;
extern s32 chanceTime_KoopaStep;
extern u16 chanceTime_IsWheelDone[3];
extern GAMEMES GMesData[];
extern s8 chanceTime_IsWheelStart;
extern s16 chanceTime_LeftHitItem;
extern s16 chanceTime_MiddleHitItem;
extern s16 chanceTime_RightHitItem;
extern s8 chanceTime_IsWheelSoundOn[3];
extern s16 chanceTime_LeftWheelSound;
extern s16 chanceTime_MiddleWheelSound;
extern s16 chanceTime_RightWheelSound;
extern WheelStateSet chanceTime_WheelStates;
extern s8 chanceTime_WheelSpeedNo;
extern f32 chanceTime_WheelSpeeds[2];
extern f32 chanceTime_KoopaWheelSpeed;
extern s32 chanceTime_FaceTexNames[4];
extern s16 chanceTime_IsLeftHit;
extern s16 chanceTime_IsLeftStopped;
extern s16 chanceTime_IsMiddleHit;
extern s16 chanceTime_IsMiddleStopped;
extern u8 chanceTime_Trades[20];
extern u8 chanceTime_KoopaTrades[6];
extern s16 chanceTime_IsRightHit;
extern s16 chanceTime_IsRightStopped;
extern CoinChange chanceTime_CoinChanges;
extern StarChange chanceTime_StarChanges;
extern s8 chanceTime_IsExitFade;
extern s32 chanceTime_UnitNames;
extern const char chanceTime_TitleText[];
extern s16 chanceTime_TitleMessNo;
extern s32 chanceTime_ComWaitTime;
extern u8 chanceTime_ComWheelOrder[4];
extern s16 chanceTime_ComWait;
extern WalkPlayer *chanceTime_WalkMiddlePlayer;
extern WalkPlayer *chanceTime_WalkOutPlayer;
extern WalkPlayer *chanceTime_WalkLeftPlayer;
extern u8 chanceTime_PayCoins[28];
extern s16 chanceTime_FaceAnim;
extern s16 chanceTime_LeftItem;
extern s16 chanceTime_MiddleItem;
extern s16 chanceTime_RightItem;

void MgObjTransSet(s32, f32, f32, f32);
f32 Hu3DMotionTimeGet(s16);
f32 Hu3DModelMotionMaxTimeGet(s16);
s32 HmfAnimLink(s32, u16, s32, s32);
void HmfAnimFlagSet(s16, s32, s32);
void HmfAnimBankSet(s16, u8);
s32 MBItemWarpBlockSwapCheck(s16, s16);
s32 sMBItemWarpBlockSwapSet(s32, s16);
s32 MBStarModelCreate(void);
void GMesSprClose(void);
s32 guRandom(void);
void chanceTime_GameMain(void);
void chanceTime_PlayerMain(omObjData *self);
void chanceTime_PlayerSetup(omObjData *obj, s32 dir, s32 model, u16 playerNo, f32 x, f32 y, f32 z);
void chanceTime_OtherPlayerSetup(omObjData *obj, s32 dir, s32 model, u16 playerNo, f32 x, f32 y, f32 z);
void chanceTime_WalkMiddleProc(void);
void chanceTime_WalkOutProc(void);
void chanceTime_WalkLeftProc(void);
void chanceTime_NothingMessProc(void);
s32 chanceTime_TradeMain(omObjData *obj);
void chanceTime_TradeObjMain(omObjData *obj);
void chanceTime_TradeInit(omObjData *obj);
void chanceTime_KoopaMain(omObjData *obj);
void chanceTime_LeftWheelMain(omObjData *obj);
void chanceTime_LeftWheelInit(omObjData *obj);
void chanceTime_MiddleWheelMain(omObjData *obj);
void chanceTime_MiddleWheelInit(omObjData *obj);
void chanceTime_RightWheelMain(omObjData *obj);
void chanceTime_RightWheelInit(omObjData *obj);
void chanceTime_ExitMain(omObjData *obj);
void chanceTime_ResultMessProc(void);
void chanceTime_KoopaIntroMessProc(void);
void chanceTime_PayMessProc(void);
void chanceTime_StarGiveProc(void);
s8 chanceTime_StarGiveStart(s8 to, s8 from);
