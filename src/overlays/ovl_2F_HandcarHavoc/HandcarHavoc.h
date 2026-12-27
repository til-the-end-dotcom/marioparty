#include "common.h"
extern omObjData** handcarHavoc_CameraObjs;
extern s16 handcarHavoc_IsOver;
extern s16 handcarHavoc_SecondTimer;
extern s16 handcarHavoc_TimeLeft;
extern omObjData *handcarHavoc_StartObj;
extern omObjData *handcarHavoc_ResultObj;
extern u16 handcarHavoc_Phase;
extern s16 handcarHavoc_Winner;
extern u16 handcarHavoc_FallenNum;
extern u16 handcarHavoc_IsRecord;

#define HEAP_TAG 31000
#define CAR_TILT_RIGHT 0x20
#define WRAP_ANGLE(angle)      \
    if ((angle) < 0.0f) {      \
        (angle) += 360.0f;     \
    }                          \
    if ((angle) >= 360.0f) {   \
        (angle) -= 360.0f;     \
    }
#define HU3D_ATTR_DISPOFF 0x4 // not drawn
#define HU3D_MOTATTR_PAUSE 1
#define HU3D_MOTATTR_LOOP 2
#define PAD_PUMP A_BUTTON
#define PAD_BRAKE B_BUTTON
#define CAR_TILTING 0x08
#define CAR_TILT_LEFT 0x40
#define TEAM_MAX 2
#define SPARK_MAX 12
#define SPARK_POINT_MAX 9
#define CAR_LEVEL 0x10
#define OM_STAT_NO_PAUSE 0x20 // keeps running during that pause
#define OM_STAT_NO_ALL_PAUSE 0x80 // keeps running during omAllPause

typedef struct HandcarTimer {
    /* 0x00 */ u16 timeSpr[7];
    /* 0x0E */ u16 recordSpr[7];
    /* 0x1C */ u16 time;
    /* 0x1E */ u16 record;
} HandcarTimer;

 
typedef struct HandcarCamera {
    /* 0x00 */ u16 team;
    /* 0x02 */ u16 time;
    /* 0x04 */ f32 rotX;
    /* 0x08 */ f32 rotY;
} HandcarCamera;

 
typedef struct HandcarWork {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 pump;
    /* 0x08 */ f32 speed; // negative when moving forward
    /* 0x0C */ f32 maxSpeed;
    /* 0x10 */ f32 leanTarget;
    /* 0x14 */ f32 lean;
    /* 0x18 */ f32 tilt;
    /* 0x1C */ char pad1C[0x10];
    /* 0x2C */ f32 rot[3];
    /* 0x38 */ f32 oldRot[3];
    /* 0x44 */ f32 dir[3];
    /* 0x50 */ f32 oldDir[3];
    /* 0x5C */ char pad5C[0xC];
    /* 0x68 */ f32 railPos[2];
    /* 0x70 */ char pad70[0x8];
    /* 0x78 */ f32 distance;
    /* 0x7C */ char pad7C[0x4];
    /* 0x80 */ f32 brake;
    /* 0x84 */ f32 riderOfs[2];
    /* 0x8C */ f32 tiltTime;
    /* 0x90 */ f32 levelTime;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ f32 fallSpeedY;
    /* 0x9C */ f32 fallTime;
    /* 0xA0 */ f32 fallGravity;
    /* 0xA4 */ f32 fallAngle;
    /* 0xA8 */ f32 fallSpeed;
    /* 0xAC */ u16 isAllCpu;
    /* 0xAE */ u16 lastPoint;
    /* 0xB0 */ u16 team;
    /* 0xB2 */ u16 playerNo[2];
    /* 0xB6 */ char padB6[0x4];
    /* 0xBA */ u16 motionDir[5];
    /* 0xC4 */ u16 railPoint[2];
    /* 0xC8 */ u16 sparkNum[2][2];
    /* 0xD0 */ u16 isBraking;
    /* 0xD2 */ u16 isRunSe;
    /* 0xD4 */ s16 runSe;
    /* 0xD6 */ u16 isSparkSe;
    /* 0xD8 */ s16 sparkSe;
    /* 0xDA */ char padDA[0x2];
    /* 0xDC */ u16 markSpr;
    /* 0xDE */ u16 riderSpr[2];
    /* 0xE2 */ u16 isGoal;
    /* 0xE4 */ u16 stopTime;
    /* 0xE6 */ char padE6[0x4];
    /* 0xEA */ u16 comLeanTime[2];
    /* 0xEE */ u16 comBrakeTime[2];
    /* 0xF2 */ s8 comStick[2];
    /* 0xF4 */ u8 comPumpWait[2];
} HandcarWork; // sizeof 0xF8

// A player who is thrown off a falling car.
typedef struct FallWork {
    /* 0x00 */ f32 angle;
    /* 0x04 */ f32 velY;
    /* 0x08 */ f32 time;
    /* 0x0C */ f32 gravity;
    /* 0x10 */ f32 startAngle;
    /* 0x14 */ f32 speed;
} FallWork; // sizeof 0x18

typedef enum HandcarState {
    HANDCAR_INTRO,
    HANDCAR_PLAY,
    HANDCAR_RESULT
} HandcarState;

/* RESULT_...: steps after the finish */
enum {
    RESULT_GOAL,
    RESULT_BRAKE, // until the winners have stopped
    RESULT_STOPPED,
    RESULT_DRAW_WAIT,
    RESULT_END,
    RESULT_WINNER, // gives the coins
    RESULT_LEAVE,
    RESULT_DRAW,
    RESULT_TIME_UP,
    RESULT_TIME_UP_WAIT,
    RESULT_FINISH,
    RESULT_FINISH_END
};

typedef struct HandcarPad {
    /* 0x00 */ s8 stickX;
    /* 0x01 */ s8 stickY;
    /* 0x02 */ u16 press;
    /* 0x04 */ u16 hold;
} HandcarPad;

 
typedef struct HandcarSpark {
    /* 0x000 */ u16 isActive;
    /* 0x002 */ u16 time;
    /* 0x004 */ u16 unk004;
    /* 0x006 */ u16 side;
    /* 0x008 */ u16 wheel;
    /* 0x00C */ Vec points[SPARK_POINT_MAX][3];
} HandcarSpark;

/* JUMP_...: steps of the jump of the winners */
enum { JUMP_TURN, JUMP_FLY, JUMP_TURN_BACK };

 
typedef struct RailPoint {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} RailPoint;

extern s16 gNumOfControllers;
extern s16 handcarHavoc_MapAnim;
extern s16 handcarHavoc_MapGoalAnim;
extern Vec CenterM[];
extern Vec CRotM[];
extern omObjData **handcarHavoc_CarObjs;
extern f32 CZoomM[];
extern Vec handcarHavoc_WheelPos[];
extern u16 handcarHavoc_StartState;
extern omObjData *handcarHavoc_TimeObj;
extern u16 handcarHavoc_StartWait;
extern f32 handcarHavoc_RailLength;
extern s16 handcarHavoc_DigitAnim;
extern s16 handcarHavoc_RecordDigitAnim;
extern s16 handcarHavoc_IsIsland; // played in the Minigame Island
extern u16 handcarHavoc_ResultState;
extern s16 handcarHavoc_SparkModel[][SPARK_MAX];
extern Gfx *handcarHavoc_SparkGfx[][SPARK_MAX][8];
extern HandcarSpark handcarHavoc_Sparks[][SPARK_MAX];
extern Vtx *handcarHavoc_SparkVtx[][SPARK_MAX][8];
extern f32 handcarHavoc_SparkRadius[];
extern u16 handcarHavoc_JumpState;
extern f32 handcarHavoc_JumpAngle;
extern Vec handcarHavoc_JumpStart[];
extern Vec handcarHavoc_JumpGoal[];
extern f32 handcarHavoc_JumpSpeedY[];
extern f32 handcarHavoc_JumpStepX[];
extern f32 handcarHavoc_JumpStepZ[];
extern f32 handcarHavoc_JumpTime;
extern RailPoint handcarHavoc_LightDir;
extern s16 handcarHavoc_LightRed;
extern omObjData *handcarHavoc_TrackObj;
extern s16 handcarHavoc_MarkAnim1;
extern s16 handcarHavoc_MarkAnim2;

void handcarHavoc_CameraInit(omObjData *obj, u16 team);
void handcarHavoc_TimeShow(u16 time, u16 *spr);
f64 kmc_asin(f64 x);
u16 handcarHavoc_MotionSwing(s16 model, u16 dir, f32 step);
void HuVecFaceNormal(s16 *a, s16 *b, s16 *c, Vec *out);
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);
f32 Hu3DMotionTimeGet(s16 modelId);
void handcarHavoc_CameraFollow(omObjData *obj);
f32 handcarHavoc_Asin(f32 x);
void handcarHavoc_AngleLimit(f32 *angle, f32 max);
double fmod(double x, double y);
void espSpeedSet(u16 spriteId, f32 speed);
void handcarHavoc_TimeMain(omObjData *obj);
void handcarHavoc_RiderPosGet(omObjData *obj, u16 side, Vec *out);
void HuAudFXPitchSet(s32 seNo, s32 pitch);
void handcarHavoc_CarModelSet(omObjData *obj);
void handcarHavoc_SparkMain(HandcarWork *car);
void handcarHavoc_CarMarkSet(omObjData *obj);
void handcarHavoc_CarJumpMain(omObjData *obj);
void handcarHavoc_CarStopMain(omObjData *obj);
void handcarHavoc_StartMain(omObjData *obj);
void handcarHavoc_CarStopStart(omObjData *obj);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
void Hu3DMotionCopy(s16 modelId, s16 srcId);
void handcarHavoc_CameraEndSlide(omObjData *obj);
void omCameraInitMulti(s32 count);
void HmfLightStatSet(s16 lightNo, u8 clear, u8 set);
void handcarHavoc_Camera1Init(omObjData *);
void handcarHavoc_TimeInit(omObjData *obj);
void handcarHavoc_PadUnused(omObjData *obj);
void espFilePaletteScale(s16 id, f32 r, f32 g, f32 b);
void handcarHavoc_GameExit(void);
void handcarHavoc_MapCreate(void);
void handcarHavoc_CarMotionMain(omObjData *obj);
f32 handcarHavoc_FaceHeightGet(f32 x, f32 y, f32 z, s16 verts[][3], s16 *face);
void handcarHavoc_CameraEndTurn(omObjData *obj);
void handcarHavoc_CameraFallStart(omObjData *obj);
void handcarHavoc_WheelPosGet(omObjData *obj, u16 side, Vec *out);
void handcarHavoc_ComMain(omObjData *obj, HandcarPad *pad, u16 no);
void handcarHavoc_GameMain(omObjData *obj);
void handcarHavoc_CarTiltMain(omObjData *obj);
s16 handcarHavoc_SparkAdd(s32 team, u16 side, u16 wheel);
void handcarHavoc_OvlEntry(void);

void handcarHavoc_GameInit(omObjData* obj);
void handcarHavoc_Car1Init(omObjData *obj);
void handcarHavoc_Car2Init(omObjData *obj);
void handcarHavoc_Camera2Init(s32 obj);
void handcarHavoc_CameraFallMain(void);
void handcarHavoc_CameraEndStart(omObjData* obj);

// Another view of omOutViewData: what the cameras see.
typedef struct CameraRange {
    /* 0x00 */ f32 angle;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 fov;
    /* 0x10 */ f32 far;
    /* 0x14 */ f32 near;
} CameraRange;

typedef struct SparkRow {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ char unk_02[0x2];
} SparkRow;

typedef struct GfxWords {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
} GfxWords;

// The files of a character.
// The end of one BgLayer and the start of the next one.
typedef struct BgLayerTail {
    /* 0x00 */ f32 y[1];
    /* 0x04 */ f32 angle;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 angleSpeed;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s16 nextLayer;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ s16 unk_22;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ s16 unk_28;
    /* 0x2A */ char unk_2A[0x2];
    /* 0x2C */ f32 unk_2C;
} BgLayerTail;

typedef struct TexSize {
    /* 0x00 */ u16 width;
    /* 0x02 */ u16 height;
} TexSize;

// A part of the background that is drawn in pieces.
typedef struct BgLayer {
    /* 0x00 */ s16 sprNo;
    /* 0x02 */ s16 x0;
    /* 0x04 */ s16 y0;
    /* 0x06 */ u16 x1;
    /* 0x08 */ u16 y1;
    /* 0x0A */ u16 colNum;
    /* 0x0C */ u16 rowNum;
    /* 0x0E */ u16 width;
    /* 0x10 */ u16 height;
    /* 0x12 */ s16 scaleX;
    /* 0x14 */ s16 scaleY;
    /* 0x16 */ char unk_16[0x2];
    /* 0x18 */ f32 x;
    /* 0x1C */ f32 y;
    /* 0x20 */ f32 angle;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 angleSpeed;
    /* 0x2C */ s8 unk_2C;
} BgLayer;

typedef struct RailPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} RailPos;

// Another view of HandcarWork.
typedef struct CarBytes {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ s8 unk_01;
    /* 0x02 */ s8 unk_02;
    /* 0x03 */ s8 unk_03;
} CarBytes;

extern u16 ContBtn[4];
extern CameraRange omOutViewData[1];
extern s8 ContStkY[4];
extern u8 omAllPauseF;
extern s32 handcarHavoc_RiderSpriteFiles[6];
extern f32 handcarHavoc_AxleOffset[2];
extern SparkRow handcarHavoc_SparkMax[2];
extern f32 handcarHavoc_RiderOffset[6];
extern f32 handcarHavoc_BgGoalY[5];
extern u16 handcarHavoc_ResultTimer;
extern u16 handcarHavoc_RecordTimer; // until the text for a new record
extern f32 handcarHavoc_FloorY[1];
extern f32 handcarHavoc_LightAngle;
extern s16 handcarHavoc_BgAnim;
extern u16 handcarHavoc_BgSpr;
extern TexSize handcarHavoc_FloorTexSize;
extern f32 handcarHavoc_FloorScrollX1;
extern f32 handcarHavoc_FloorScrollY1;
extern f32 handcarHavoc_FloorScrollX2;
extern f32 handcarHavoc_FloorScrollY2;
extern s16 handcarHavoc_RailModel;
extern RailPos *handcarHavoc_Rail;
extern s16 handcarHavoc_RailNum;
extern BgLayer handcarHavoc_BgLayer; // the layer of the left half; the right one follows it
extern BgLayerTail handcarHavoc_BgLayerEnd[1]; // in the first layer, from its y on
extern GfxWords *handcarHavoc_BgGfx[8];
extern s16 handcarHavoc_BgModel;

s32 Hu3DDisplayListModelCreate(s32, s32, s32);
void Hu3DModelTexReplace(s16, s32, s32);
void Hu3DModelObjTexScrollSet(s16, f32, f32, u16, s32, s32, s32);
void GWMgRecordSet(s32, s32);
void omSetObjPrio(s32, s32);
s32 HuSprGet(s32, s32);
void handcarHavoc_TrackInit(omObjData *obj);
void handcarHavoc_TrackMain(omObjData *obj);
void handcarHavoc_CarInit(omObjData *obj, u16 team, f32 x0, f32 y0, f32 z0);
void handcarHavoc_CarMain(omObjData *obj);
u16 handcarHavoc_CarTurnGet(omObjData *obj);
f32 handcarHavoc_LeanGet(s8 stick);
void handcarHavoc_CarTipMain(omObjData *obj);
void handcarHavoc_RiderThrow(omObjData *obj);
void handcarHavoc_CarFallMain(omObjData *obj);
void handcarHavoc_RiderFallMain(omObjData *obj);
void handcarHavoc_WinnerPoseStart(omObjData *obj);
void handcarHavoc_LoserPoseStart(omObjData *obj);
void handcarHavoc_ResultMain(void);
void handcarHavoc_StopCheck(void);
void handcarHavoc_RailLengthInit(void);
void handcarHavoc_RailPointGet(u16 point, Vec3f *out);
void handcarHavoc_RailCenterGet(u16 point, Vec3f *center);
f32 handcarHavoc_RailPointLengthGet(u16 point);
f32 handcarHavoc_RailPointDistGet(f32 x, f32 y, f32 z, u16 point);
void handcarHavoc_RailDirGet(u16 point, Vec3f *dir);
void handcarHavoc_CarRailPosGet(omObjData *obj, Vec *rot, Vec *center);
s32 handcarHavoc_CarRailMove(omObjData *obj);
s32 handcarHavoc_WinnerGet(void);
void handcarHavoc_CarSparkAdd(omObjData *obj, u16 side);
void handcarHavoc_BgMain(void);
void handcarHavoc_CameraMain(omObjData *obj);
void handcarHavoc_BgInit(void);
void handcarHavoc_BgLayerInit(u16 sprNo, BgLayer *layer, f32 x, f32 y);
void handcarHavoc_BgDraw(BgLayer *layers);
void handcarHavoc_SparkInit(s32 team);
void handcarHavoc_SparkGfxMake(s32 team, s32 no, s32 buffer);
