#include "common.h"

// A motion and its length, or a sound and the time before it.
typedef struct ShyMotionTime {
/* 0x00 */ s16 no;
/* 0x02 */ s16 time;
} ShyMotionTime;
 //sizeof 4

// The data of a player. ShyPlayer and ShyPlayerStart below are other views of it.
typedef struct ShyPlayerData {
/* 0x00 */ s16 inGame;
/* 0x02 */ s16 unk_02;
/* 0x04 */ s32 answer;
/* 0x08 */ s16 port;
/* 0x0A */ s16 delay;
/* 0x0C */ s16 mistakes;
/* 0x0E */ s16 rank;
/* 0x10 */ s32 flagB;
/* 0x14 */ s32 flagA;
/* 0x18 */ u32 time;
/* 0x1C */ ShyMotionTime motionB;
/* 0x20 */ ShyMotionTime motionA;
/* 0x24 */ ShyMotionTime winMotion;
/* 0x28 */ ShyMotionTime loseMotion;
/* 0x2C */ Vec3f ropePos;
/* 0x38 */ Vec3f ropeJoint;
/* 0x44 */ Vec3f ropeStart;
/* 0x50 */ Vec3f curveMid;
/* 0x5C */ Vec3f curveEnd;
/* 0x68 */ Vec3f curvePos;
/* 0x74 */ Vec3f curveDir;
/* 0x80 */ u32 ropeAngle;
/* 0x84 */ f32 baseX;
/* 0x88 */ s16 swayAngle;
/* 0x8A */ s16 waited;
/* 0x8C */ s16 deciding;
/* 0x8E */ s16 answered;
/* 0x90 */ s16 flagAngle;
/* 0x92 */ s16 isResultMotion;
} ShyPlayerData;
 //0x94 in size

typedef struct ShyPlayerStart {
    /* 0x000 */ s16 inGame;
    /* 0x004 */ s32 answer;
    /* 0x008 */ s16 port;
    /* 0x00A */ s16 delay;
    /* 0x00C */ s16 mistakes;
    /* 0x00E */ s16 rank;
    /* 0x010 */ s32 flagB;
    /* 0x014 */ s32 flagA;
    /* 0x018 */ s32 time;
    /* 0x01C */ char pad1C[0x10];
    /* 0x02C */ f32 ropeX;
    /* 0x030 */ f32 ropeY;
    /* 0x034 */ f32 ropeZ;
    /* 0x038 */ char pad38[0xC];
    /* 0x044 */ f32 startX;
    /* 0x048 */ f32 startY;
    /* 0x04C */ f32 startZ;
    /* 0x050 */ char pad50[0x30];
    /* 0x080 */ s32 ropeAngle;
    /* 0x084 */ s32 baseX;
    /* 0x088 */ u16 swayAngle;
    /* 0x08A */ s16 waited;
    /* 0x08C */ s16 deciding;
    /* 0x08E */ s16 answered;
    /* 0x090 */ s16 flagAngle;
    /* 0x092 */ s16 isResultMotion;
    /* 0x094 */ char pad94[0x70];
} ShyPlayerStart;
                                /* size = 0x104 */

typedef struct InverseTable {
/* 0x00 */ f32 rate[100];
} InverseTable;
// Only its size is used: 100 numbers.
typedef struct InverseTableMem {
/* 0x00 */ InverseTable* unk_00;
/* 0x04 */ f32 unk_04;
/* 0x08 */ f32 unk_08;
/* 0x0C */ char unk_0C[0x184];
} InverseTableMem;
typedef struct UnknownBlock8 {
    /* 0x00 */ u16 unk_00[4];
} UnknownBlock8;
extern u8 omAllPauseF;
extern InverseTable* shyGuySays_InverseTbl;
extern ShyPlayerData shyGuySays_PlayerRank[]; // the rank field of Players, with a name of its own
extern u16 omSysExitReq;
extern s16 shyGuySays_CameraTime;
extern s16 shyGuySays_IslandEndStep;
extern ShyMotionTime shyGuySays_Sounds[];
extern ShyPlayerData shyGuySays_Players[];
extern s32 shyGuySays_TurnStep;
extern f32 shyGuySays_AnswerTime; // frames to raise a flag, gets shorter
extern s16 MgObjNum;
extern u32 shyGuySays_CaptainAngle;
extern u32 shyGuySays_FlagAngle;
extern s16 shyGuySays_Answer;
extern u16 shyGuySays_HitPlayerNo;
extern f32 shyGuySays_TurnWait;
extern omObjData* shyGuySays_GameObj;
extern s32 shyGuySays_StepTime;
extern s32 shyGuySays_GameStep; // 1: start, 2: game, 3: end
extern u16 shyGuySays_AliveNum;
extern s16 shyGuySays_RankNum;
extern s16 shyGuySays_TurnNum;
extern s16 shyGuySays_Characters[];
extern s16 shyGuySays_IsWinnerMotion;
extern s16 shyGuySays_IsIsland; // played in the Minigame Island
extern s16 shyGuySays_HumanNo;
extern omObjData* MgFloorObjs[];
 extern s32 shyGuySays_GameStep;
extern s16 shyGuySays_MusicTempo; // tempo of the music before the game
extern u16 MgPlayerNum;
extern u32 shyGuySays_RandomSeed;
extern Vec3f shyGuySays_CameraGoal;
extern Vec3f shyGuySays_CameraStart;
extern omObjData* shyGuySays_CaptainObj;
extern s32 shyGuySays_CaptainMode; // the mode field of CaptainPose
extern s16 shyGuySays_FlagParts[2]; // red and white
extern s16 shyGuySays_FlagPart2;
extern u16 shyGuySays_BirdAngles[2];
 extern f64 D_800FD820_ShyGuySays;
 extern UnknownBlock8 D_800FD850_ShyGuySays;
extern f64 func_800FD658_ShyGuySays;
extern u16 shyGuySays_StartStep;
void HuAudFXPanSet(s16, s16);
f64 fmod(f64, f64);
void shyGuySays_GameExit(void);
void shyGuySays_IslandEndMain(omObjData*);
void shyGuySays_StopCheck(omObjData*);
void shyGuySays_SoundMain(void);
f32 shyGuySays_CurveSlopeGet(f32, f32, f32, f32);
void shyGuySays_ComMain(omObjData*);
void shyGuySays_GameExit(void);
void HuAudSeqTempoSet(s16);
void shyGuySays_InverseTableKill(void);
void shyGuySays_PlayerActionStart(omObjData*, s16);
u16 shyGuySays_Random(u16 max);
void shyGuySays_GameMain(omObjData*);
void shyGuySays_CaptainFlagWave(s16, s16, f32, u16*, u16*);
void shyGuySays_SoundClear(void);
void shyGuySays_InverseTableCreate(void);
void shyGuySays_GameInit(omObjData* obj);
void shyGuySays_RandomSeedSet(u16 seed);
void shyGuySays_CameraInit(void);

#define HUSPR_ATTR_DISPOFF 0x8000 // not drawn
#define OM_STAT_NO_PAUSE 0x20 // keeps running during that pause
#define OM_STAT_NO_ALL_PAUSE 0x80 // keeps running during omAllPause
#define SHY_PLAYER_MAX 4
#define HUSPR_ATTR_XLU 0x1000 // uses the alpha of the picture and of the sprite

/* states of a flag: held down or raised */
enum {
    SHY_FLAG_DOWN = 1,
    SHY_FLAG_UP = 2
};

 // sizeof 0x10

/* what the captain holds */
typedef struct ShyPose {
    /* 0x00 */ u32 flagA;
    /* 0x04 */ u32 flagB;
    /* 0x08 */ u32 mode; // 1: flags, 2: cannon
    /* 0x0C */ u32 swapTime;
} ShyPose;

typedef struct ShyMotion {
    /* 0x00 */ s16 motion;
    /* 0x02 */ s16 length;
} ShyMotion;

 // sizeof 0x04

typedef struct ShyPlayer {
    /* 0x00 */ s16 inGame;
    /* 0x04 */ s32 answer;
    /* 0x08 */ s16 port; // -1 for a computer player
    /* 0x0A */ s16 delay;
    /* 0x0C */ s16 mistakes; // how fast a computer player gets worse
    /* 0x0E */ s16 rank;
    /* 0x10 */ s32 flagB;
    /* 0x14 */ s32 flagA;
    /* 0x18 */ u32 time;
    /* 0x1C */ ShyMotion motion[5];
    /* 0x30 */ char unk30[0x60];
    /* 0x90 */ f32 baseX;
    /* 0x94 */ s16 angleX;
    /* 0x96 */ s16 angleY;
    /* 0x98 */ s16 waited;
    /* 0x9A */ s16 deciding;
    /* 0x9C */ s16 answered;
    /* 0x9E */ s16 angleFlag;
    /* 0xA0 */ s16 unkA0; // only written
    /* 0xA4 */ s32 outTime;
} ShyPlayer;

 // sizeof 0x14

typedef struct ShySpark {
    /* 0x00 */ s16 inUse;
    /* 0x02 */ s16 group;
    /* 0x04 */ Vec pos;
    /* 0x10 */ s16 time;
    /* 0x12 */ u16 flags;
} ShySpark;

// Playback modes of an animation, HuSprAnmModeSet.
enum {
    HUSPR_ANM_STOP,
    HUSPR_ANM_FRAMES, // the frames of an animation in the file
    HUSPR_ANM_LOOP, // all images in turn
    HUSPR_ANM_PINGPONG // all images, forwards and backwards
};

 // sizeof 0x60

/* place of a vertex in the grid of the water surface */
typedef struct WavePoint {
    /* 0x00 */ s16 isMoving;
    /* 0x02 */ s16 column;
    /* 0x04 */ s16 row;
} WavePoint;

 // sizeof 0x6

typedef struct WaveSize {
    /* 0x00 */ u16 width;
    /* 0x02 */ s16 depth;
} WaveSize;

/* ShyPlayer.answer */
enum {
    SHY_ANSWER_NONE = 0,
    SHY_ANSWER_B = 1,
    SHY_ANSWER_A = 2,
    SHY_ANSWER_OUT = 0x200 // the player is out of the game
};

extern WavePoint *shyGuySays_WaterPoints;
extern s16 shyGuySays_WaterModel;
extern ShyPose shyGuySays_CaptainPose;
extern ShySpark shyGuySays_Sparks[];
extern s16 shyGuySays_Anims[];
extern WaveSize shyGuySays_WaterStep;

void shyGuySays_WaterGridInit(s16 model);
s16 MotionModelRead(s32 dataNum);
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);
void SprPos3DSet(s16 group, s16 member, s16 cam, f32 x, f32 y, f32 z);
s32 shyGuySays_AnimLoad(s32 file);
void shyGuySays_ListSort(s16 *list, u16 num);
int abs(int);
void shyGuySays_WaterKill(void);
f32 shyGuySays_CaptainFrameGet(void);
f32 shyGuySays_CurveGet(f32 t, f32 a, f32 b, f32 c);
void shyGuySays_WaterInit(omObjData *obj);
s16 shyGuySays_CaptainFlagGet(void);
f32 shyGuySays_ValueStep(f32 goal, f32 value, f32 step);
void shyGuySays_PlayerMotionLoad(omObjData *obj, ShyPlayer *player, u16 no, s32 file);
void shyGuySays_SparkMain(void);
void shyGuySays_PlayerCreate(void);
void shyGuySays_SparkCreate(void);
s16 shyGuySays_FlagsDownCheck(void);
s16 shyGuySays_SparkAdd(f32 x, f32 y, f32 z, s16 anim, u16 flags);

// The files of a character.
typedef struct CaptainMotion {
    /* 0x00 */ s16 motion;
    /* 0x02 */ s16 length;
} CaptainMotion;

typedef struct RaftModels {
    /* 0x00 */ s16 rope;
    /* 0x02 */ s16 raft;
    /* 0x04 */ s16 ropeEnd;
    /* 0x06 */ char unk_06[0x2];
} RaftModels;

typedef struct StageWork {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ s32 func;
    /* 0x18 */ char unk_18[0x34];
    /* 0x4C */ s8 groupHigh;
    /* 0x4D */ s8 groupLow;
} StageWork;

extern s16 shyGuySays_EndStep;
extern s16 shyGuySays_EndTimer;
extern s16 shyGuySays_IsCameraMoving;
extern f32 shyGuySays_WaveAngle;
extern f32 shyGuySays_WaterScrollX;
extern f32 shyGuySays_WaterScrollY;
extern omObjData *shyGuySays_WaterObj;
extern CaptainMotion shyGuySays_RedMotion;
extern CaptainMotion shyGuySays_BothMotion;
extern CaptainMotion shyGuySays_ShotMotion;
extern CaptainMotion shyGuySays_CannonMotion;
extern RaftModels shyGuySays_RaftModels;
extern s16 shyGuySays_BirdAnim;
extern CaptainMotion shyGuySays_CaptainMotions[5]; // 0: white flag, 1: red flag, 2: both flags, 3: shot, 4: take out the cannon

s32 omVibrate(s16, s16, s16, s16);
void HuSprAnmSpeedSet(s32, s32, f32);
void shyGuySays_EndMain(omObjData *obj);
void shyGuySays_CameraWinnerMove(omObjData* obj, f32 rate);
void shyGuySays_SoundAdd(s16 sound, s16 delay);
f32 shyGuySays_AngleGet(f32 x, f32 z);
void shyGuySays_CurvePosGet(f32 t, Vec3f* a, Vec3f* b, Vec3f* c, Vec3f* out);
void shyGuySays_CurveDirGet(f32 t, Vec3f* a, Vec3f* b, Vec3f* c, Vec3f* out);
void shyGuySays_MotionStart(s16 modelId, ShyMotionTime* motion, s16 direction);
void shyGuySays_ModelPartSet(s16 modelId, s16 *dstModel, u16 partNo);
void shyGuySays_RaftLoad(void);
s32 shyGuySays_RaftLink(s16 kind);
void shyGuySays_PlayerInit(omObjData *obj);
void shyGuySays_PlayerMain(omObjData* obj);
void shyGuySays_ComAnswer(void);
void shyGuySays_PlayerLateAnswer(void);
void shyGuySays_PlayerStop(void);
s16 shyGuySays_PlayerMotionCheck(void);
void shyGuySays_PlayerRestart(void);
s16 shyGuySays_PlayerAnswerCheck(u16 playerNo, s16 answer);
void shyGuySays_PlayerHit(u16 playerNo);
void shyGuySays_RankGet(u16 ranks[]);
void shyGuySays_PlayerClear(ShyPlayerStart* player, u16 playerIndex);
void shyGuySays_RopeMain(omObjData *obj, s16 *models, u16 num);
void shyGuySays_RopeEndMain(omObjData *obj, s16 *models, u16 num);
void shyGuySays_StageInit(StageWork *obj);
void shyGuySays_WaterMain(omObjData *obj);
void shyGuySays_WaterWave(s16 modelId, s32 angle);
f32 shyGuySays_WaterHeightGet(f32 x, f32 z);
void shyGuySays_BirdInit(omObjData *obj);
void shyGuySays_BirdMain(omObjData* obj);
void shyGuySays_CaptainInit(omObjData *obj);
void shyGuySays_CaptainMain(omObjData* obj);
void shyGuySays_CaptainPoseMain(omObjData *obj, u16 action);
s16 shyGuySays_CaptainMotionCheck(omObjData *obj);
