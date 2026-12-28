#ifndef _SLOTCARDERBY_H_
#define _SLOTCARDERBY_H_

#include "common.h"

#define CAR_NUM 4 // one car for each player
#define VIEW_POINT_MAX 16
#define CAR_ACTIVE 0x01  // the car takes part in the race
#define ANIM_FREE ((Gfx *)-1)
#define rand16() ((rand8() << 8) | rand8())
#define HUSPR_ATTR_BILERP 0x8 // smooth texture; bits 2 and 3 are the texture filter
#define HUSPR_ATTR_XLU 0x1000 // uses the alpha of the picture and of the sprite
#define HUSPR_ATTR_DISPOFF 0x8000 // not drawn
#define BALLOON_NUM 16
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define EFFECT_NUM 32
#define ANIM_STOP 0x01   // the picture does not change
#define ANIM_FILTER_NO(no) ((no) << 3)
#define ANIM_HIDDEN 0x20 // the animation is not shown
#define ANIM_FLAT 0x80   // the animation does not turn to the camera
#define RANDOM(n) ((rand16() * (n)) >> 16)
#define EFFECT_FIRE 0
#define EFFECT_SMOKE 1
#define EFFECT_SPARK 2 // Unused in the game: nothing adds this effect
#define ANIM_HOLD 0x02   // the last picture stays at the end
#define ANIM_HIDE 0x04   // hide the animation at the end
#define ANIM_FILTER 0x18 // texture filter
#define ANIM_KILL 0x40   // remove the animation at the end
#define TEX_MASK(n) ((n) <= 2 ? 1 : (n) <= 4 ? 2 : (n) <= 8 ? 3 : (n) <= 16 ? 4 : (n) <= 32 ? 5 : (n) <= 64 ? 6 : (n) <= 128 ? 7 : (n) <= 256 ? 8 : 9)
#define HUSPR_ATTR_BACK 0x4000 // only drawn in the first pass, SprExec; the others are drawn over the front models again
#define CAR_ON_ROAD 0x10 // the car is on the track
#define CAR_OUT 0x40     // the car fell off the track
#define CAR_MAX_SPEED 7.0
#define SIGN_NUM 16
#define OM_OBJ_TAG 31000 // tag of memory that is freed together with the objects
#define OM_STAT_NO_PAUSE 0x20 // keeps running during that pause
#define OM_STAT_NO_ALL_PAUSE 0x80 // keeps running during omAllPause
#define HU3D_MOTATTR_LOOP 2
#define OBJ_WORK_ALLOC(obj, type)                             \
    do {                                                      \
        (obj)->data = HuMemAllocTag(sizeof(type), OM_OBJ_TAG); \
        memset((obj)->data, 0, sizeof(type));    \
    } while (0)
#define SMALLEST_DIST 40.0 // cars that are closer can bump into each other
#define CAR_LAP_END 0x80 // the car crossed the line once

/* a car of the race */
typedef struct SlotCar {
    /* 0x00 */ u8 flags;
    /* 0x01 */ u8 playerNo;
    /* 0x02 */ u8 state;
    /* 0x03 */ u8 isHuman;
    /* 0x04 */ u8 rank;
    /* 0x05 */ u8 place; // number of cars in front of it
    /* 0x06 */ u8 overSpeed; // time that the car is too fast for the curve
    /* 0x07 */ u8 stall;
    /* 0x08 */ u8 blink;
    /* 0x0A */ s16 character;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec vel;
    /* 0x24 */ Vec rot;
    /* 0x30 */ Vec dir;
    /* 0x3C */ Vec headRot;
    /* 0x48 */ f32 start;
    /* 0x4C */ f32 dist;
    /* 0x50 */ f32 speed;
    /* 0x54 */ f32 unk54;
    /* 0x58 */ f32 rollAngle;
    /* 0x5C */ f32 spin;
    /* 0x60 */ s16 slide;
    /* 0x62 */ s16 spinTime;
    /* 0x64 */ s16 time;
    /* 0x66 */ s16 isStarted; // the first step of the state is done
    /* 0x68 */ s16 comTime;
    /* 0x6A */ s16 comError;
    /* 0x6C */ s16 comGoal;
    /* 0x6E */ s16 comStep;
    /* 0x70 */ s16 comSpeed;
    /* 0x72 */ s16 comReact;
    /* 0x74 */ s16 seNo;
    /* 0x76 */ s16 seWait;
    /* 0x78 */ s16 unk78; // only written
    /* 0x7C */ omObjData *obj;
} SlotCar;

/* color of a chip of wood */
typedef union LumberColor {
    struct {
        u32 r : 8;
        u32 g : 8;
        u32 b : 8;
        u32 a : 8;
    } c;
    u32 rgba;
} LumberColor;

/* SlotCarGame.state and slotCarDerby_StageState: phases of the game */
enum {
    DERBY_GAME_INTRO, DERBY_GAME_COUNTDOWN, DERBY_GAME_RACE, DERBY_GAME_GOAL, DERBY_GAME_END,
    DERBY_GAME_RESET, DERBY_GAME_EXIT,
    DERBY_GAME_NOBODY, // Unused in the game: nothing sets this phase
    DERBY_GAME_TIME_UP
};

 //sizeof 0x5C

/* work data of the start lights and the lap record */
typedef struct SlotCarSign {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 flags;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ s16 time;
    /* 0x0C */ s32 unk0C; // only written
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec rot;
    /* 0x28 */ Vec scale;
    /* 0x34 */ char unk34[0xC];
    /* 0x40 */ s16 work[4][4];
} SlotCarSign;

/* a flat animation in the 3D picture */
typedef struct FlatAnim {
    /* 0x00 */ Gfx *texDl;
    /* 0x04 */ Gfx *drawDl[3];
    /* 0x10 */ Vtx *vtx[3];
    /* 0x1C */ HmfData *hmf;
    /* 0x20 */ s8 type;
    /* 0x22 */ u16 animNo;
    /* 0x24 */ s16 pattern;
    /* 0x26 */ s16 unk26; // only written
    /* 0x28 */ u8 flags;
    /* 0x29 */ u8 a;
    /* 0x2A */ u8 r;
    /* 0x2B */ u8 g;
    /* 0x2C */ u8 b;
    /* 0x30 */ f32 time;
    /* 0x34 */ f32 speed;
    /* 0x38 */ Vec pos;
    /* 0x44 */ Vec scale;
    /* 0x50 */ Vec rot;
} FlatAnim;

/* a point that the camera has to show */
typedef struct ViewPoint {
    /* 0x00 */ f32 pos[3];
    /* 0x0C */ f32 speed; // speed of the camera
} ViewPoint;

/* state of the minigame */
typedef struct SlotCarGame {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 countdown;
    /* 0x04 */ s16 winner;
    /* 0x06 */ s16 time;
    /* 0x08 */ s16 timeLeft;
    /* 0x0A */ s16 viewTime;
    /* 0x0C */ s16 lastPlace; // place of the last player that is not a com
} SlotCarGame;

/* SlotCar.state */
enum { CAR_GONE, CAR_RACE, CAR_GOAL, CAR_FALL, CAR_WAIT };

// Playback modes of an animation, HuSprAnmModeSet.
enum {
    HUSPR_ANM_STOP,
    HUSPR_ANM_FRAMES, // the frames of an animation in the file
    HUSPR_ANM_LOOP, // all images in turn
    HUSPR_ANM_PINGPONG // all images, forwards and backwards
};

 // sizeof 0x1C

/* a balloon in front of the picture */
typedef struct SlotCarBalloon {
    /* 0x00 */ s16 flags;
    /* 0x02 */ s16 anim;
    /* 0x04 */ s16 group;
    /* 0x06 */ s16 member;
    /* 0x08 */ s16 time;
    /* 0x0A */ s16 angle;
    /* 0x0C */ Vec pos;
    /* 0x18 */ f32 velY;
    /* 0x1C */ f32 scaleX;
    /* 0x20 */ f32 scaleY;
    /* 0x24 */ f32 sway;
    /* 0x28 */ f32 scale;
    /* 0x2C */ f32 unk2C;
} SlotCarBalloon;

typedef f32 HuMtx4F[4][4];

typedef struct {
    /* 0x00 */ void *pixels;
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ u16 centerX;
    /* 0x0A */ u16 centerY;
} HuSprBitmap;

 // Size 0xC

// One frame of a cel animation (built by the cel-anm loader).
typedef struct HuSprCelFrame {
    /* 0x00 */ u16 imageNo;
    /* 0x02 */ u16 time;
    /* 0x04 */ u8 ofsX;
    /* 0x05 */ u8 ofsY;
    /* 0x06 */ u8 flip;
    /* 0x07 */ u8 unk07;
} HuSprCelFrame;

 // Size 0x8

// A cel within a cel animation: a count plus its frame table.
typedef struct HuSprCelAnm {
    /* 0x00 */ u16 frameNum;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ HuSprCelFrame *frames;
} HuSprCelAnm;

 // Size 0x8

typedef struct {
    /* 0x00 */ HuSprBitmap *images;
    /* 0x04 */ HuSprCelAnm **anims;
    /* 0x08 */ void *firstPixels;
    /* 0x0C */ void *palette;
    /* 0x10 */ u16 imageNum;
    /* 0x12 */ u16 animNum;
    /* 0x14 */ s16 width;
    /* 0x16 */ s16 height;
    /* 0x18 */ u16 pixelBits;
    /* 0x1A */ u16 palColorNum;
} HuSprRes;

 // sizeof 0x60

/* smoke and sparks of the cars */
typedef struct SlotCarEffect {
    /* 0x00 */ s8 animNo;
    /* 0x01 */ s8 type;
    /* 0x02 */ s16 pattern;
    /* 0x04 */ s16 time;
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec rot;
    /* 0x20 */ Vec scale;
    /* 0x2C */ Vec unk2C; // only written
} SlotCarEffect;

 // sizeof 0x10

/* position of the camera */
typedef struct SlotCarView {
    /* 0x00 */ f32 at[3];
    /* 0x0C */ f32 eye[3];
    /* 0x18 */ f32 dist;
} SlotCarView;

/* a matrix with its integer and fraction parts */
typedef union SlotCarMtx {
    Mtx m;
    struct {
        u16 i[4][4];
        u16 f[4][4];
    } part;
} SlotCarMtx;

 // sizeof 0x18

 // sizeof 0x80

/* a part of the track with its own speed limit */
typedef struct SlotCarCurve {
    /* 0x00 */ u8 from;
    /* 0x01 */ u8 to;
    /* 0x02 */ u8 type;
} SlotCarCurve;

 // sizeof 0x18

typedef struct {
    /* 0x00 */ s16 attr;
    /* 0x02 */ s16 loopStart;
} MgPlayerMotion;

typedef struct MgMotionTimer {
    /* 0x00 */ s16 attr;
    /* 0x02 */ u16 motionNo;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 texAnimNo;
    /* 0x08 */ s32 time;
    /* 0x0C */ f32 loopStart;
} MgMotionTimer;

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
    /* 0xE2 */ u8 faceAnims[6];
} MgPlayerData;

// Flags of GW_PLAYER.
enum PlayerFlags {
    PLAYER_IS_CPU = 1,
    PLAYER_UNK_04 = 4 // an event changes the size of the player's model on the board
};

extern SlotCar slotCarDerby_Cars[CAR_NUM];
extern FlatAnim *D_80103298;
extern s32 slotCarDerby_IsRecordStopped;
extern s32 slotCarDerby_RaceTime;
extern s32 slotCarDerby_RecordTime;
extern s16 slotCarDerby_IsHumanWin;
extern s32 slotCarDerby_IsNewRecord;
extern s32 slotCarDerby_CameraPointNum;
extern ViewPoint slotCarDerby_CameraPoints[VIEW_POINT_MAX];
extern s32 slotCarDerby_FlatAnimMax;
extern Gfx *slotCarDerby_FlatAnimDl[3];
extern Mtx *slotCarDerby_FlatAnimMtx[3];
extern SlotCarGame slotCarDerby_Game;
extern s16 slotCarDerby_StartOrder[CAR_NUM];
extern s16 slotCarDerby_StartSlotNo;
extern s16 slotCarDerby_NextRank;
extern s16 slotCarDerby_StartSlotCount;
extern s16 slotCarDerby_StartPoints[][CAR_NUM];
extern s16 slotCarDerby_CourseNo;
extern f32 *slotCarDerby_TrackLengths;
extern s16 slotCarDerby_StartOffsets[];
extern SlotCarBalloon slotCarDerby_Balloons[BALLOON_NUM];
extern s32 slotCarDerby_FlatAnimModel;
extern s32 slotCarDerby_EffectSprite;
extern s32 slotCarDerby_EffectAnims[3];
extern SlotCarEffect *slotCarDerby_Effects;
extern s32 slotCarDerby_AnimBufferNo;
extern s32 slotCarDerby_StageState;
extern s16 slotCarDerby_TexFilters[];
extern HuSprRes *HuSprResTbl[];
extern void guMtxL2F(float mf[4][4], Mtx *m);
extern s16 slotCarDerby_IsExitStart;
extern s16 slotCarDerby_IsFadeOut;
extern s16 slotCarDerby_IsGameClosed;
extern Vec slotCarDerby_TrackCenters[];
extern s16 slotCarDerby_TrackPointNum;
extern SlotCarView slotCarDerby_Views[2];
extern int guRandom(void);
extern void guMtxCatL(Mtx *m, Mtx *n, Mtx *res);
extern HmfNodeData *slotCarDerby_CarHeads[CAR_NUM];
extern SlotCarSign *slotCarDerby_Signs;
extern SlotCarSign *slotCarDerby_DigitSigns;
extern f32 slotCarDerby_TrackTotal;
extern SlotCarCurve slotCarDerby_TrackCurves2[];
extern f32 *slotCarDerby_TrackDists;
extern s32 slotCarDerby_SpeedLevels[];
extern omObjData *MgFloorObjs[];
extern s32 slotCarDerby_StageNo;
extern s16 slotCarDerby_GameMode; // 0: normal, 1: Minigame Island, 2: against the character of the starter
extern s32 slotCarDerby_IsStarterRacing;
extern Vec *slotCarDerby_Track;
extern Vec *slotCarDerby_TrackPointTbl[];
extern s16 slotCarDerby_TrackPointNums[];
extern s32 D_80101DA0_SlotCarDerby[16];
extern Vec slotCarDerby_StarterPos[];
extern u16 slotCarDerby_CarFiles[];
extern const char *slotCarDerby_BodyNames[];
extern f32 slotCarDerby_HeadOffsets[][2];
extern f32 slotCarDerby_HeadScales[];
extern s32 slotCarDerby_FlagModels[2]; // the two shapes of the flag
extern u8 omAllPauseF;
extern s16 slotCarDerby_GoalTime;
extern s16 slotCarDerby_NewRecordNum;
extern s16 slotCarDerby_IsComSlow; // the computer cars are slower for some time
extern u16 MgObjNum;
extern f32 *slotCarDerby_DefaultViews[];
extern f32 slotCarDerby_CameraFollowRate;
extern s32 slotCarDerby_PlaceSpeeds[CAR_NUM];
extern s8 ContStkY[];

void slotCarDerby_CarInit(omObjData *obj, s32 playerNo);
void slotCarDerby_EffectStart(s32 type, Vec *pos, Vec *rot);
void slotCarDerby_GameMain(omObjData *obj);
void slotCarDerby_RaceInit(void);
void slotCarDerby_StageStateSet(s16 type);
void slotCarDerby_CarStartSet(omObjData *obj);
void slotCarDerby_MotionSpeedSet(s16 model, f32 time);
f32 slotCarDerby_Atan2Deg(f32 x, f32 y);
void slotCarDerby_CameraPointAdd(f32 *pos, f32 speed);
f32 slotCarDerby_CurveGet(f32 t, f32 a, f32 b, f32 c);
void slotCarDerby_FlatAnimKill(s16 id);
void slotCarDerby_DirToAngles(f32 *dir, f32 *out);
f32 slotCarDerby_CurveSlopeGet(f32 t, f32 a, f32 b, f32 c);
double fmod(double x, double y);
s32 Hu3DDisplayListModelCreate(s32 attr, void *dl, s32 mode);
void slotCarDerby_EffectMain(omObjData *obj);
HuSprRes *SprAnimGet(s16 resNo);
s16 slotCarDerby_FlatAnimCreate(s16 animNo, u8 flags);
void slotCarDerby_FlatAnimDraw(void);
void slotCarDerby_ScreenPosGet(s32 camNo, Vec *pos, f32 *screen);
void slotCarDerby_FlatAnimScaleSet(s16 id, f32 x, f32 y, f32 z);
void slotCarDerby_FlatAnimBankSet(s16 id, s16 value);
void slotCarDerby_FlatAnimAttrSet(s16 id, s32 flags);
void slotCarDerby_FlatAnimMain(void);
void slotCarDerby_TrackInit(void);
void slotCarDerby_CarClear(void);
void slotCarDerby_CameraInit(void);
void slotCarDerby_BalloonCreate(void);
void slotCarDerby_BalloonStart(void);
void slotCarDerby_RaceEnd(void);
int abs(int);
void slotCarDerby_FlatAnimAttrReset(s16 id, s32 flags);
void slotCarDerby_FlatAnimPosSet(s16 id, f32 x, f32 y, f32 z);
void slotCarDerby_FlatAnimRotSet(s16 id, f32 x, f32 y, f32 z);
void slotCarDerby_FlatAnimColorSet(s16 id, u8 r, u8 g, u8 b, s32 a);
void slotCarDerby_FlatAnimSpeedSet(s16 id, f32 value);
SlotCar *slotCarDerby_CarGet(omObjData *obj);
s32 slotCarDerby_RecordStop(s32 playerNo, s16 isGoal);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
s32 slotCarDerby_TrackFloorGet(f32 *pos, f32 *height);
void slotCarDerby_EffectAdd(s32 type, Vec *pos, Vec *rot);
void guTranslate(Mtx *m, f32 x, f32 y, f32 z);
void slotCarDerby_CarRace(omObjData *obj, f32 power);
void slotCarDerby_CarFall(omObjData *obj);
void slotCarDerby_CarWait(omObjData *obj);
void HuMtxRotAxisF(f32 mf[4][4], f32 a, f32 x, f32 y, f32 z);
void HuMtxCatF(f32 a[4][4], f32 b[4][4], f32 res[4][4]);
void slotCarDerby_MtxToRot(HuMtx4F mtx, Vec *rot);
void slotCarDerby_CarEffectAdd(s16 type, SlotCar *car);
void HuAudFXPitchSet(s32 seNo, s32 pitch);
void slotCarDerby_StarterInit(omObjData *obj);
void slotCarDerby_EffectInit(omObjData *obj);
void slotCarDerby_FlatAnimInit(u8 num);
void slotCarDerby_MtxVecApply(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out);
s32 MgHitEffStart(s16 no, f32 x, f32 y, f32 z);
void slotCarDerby_StarterMain(omObjData *obj);
void slotCarDerby_WorkPtrSet(omObjData *obj, void *work);
void Hu3DMotionKill(s16 motion);
void *Hu3DModelObjGroupGet(s16 model, const char *name);
void Hu3DModelObjLink(s16 srcModelId, const char *name1, s16 dstModelId, const char *name2);
void slotCarDerby_CarSetup(omObjData *obj);
SlotCarSign *slotCarDerby_WorkPtrGet(omObjData *obj);
void slotCarDerby_GameInit(omObjData *obj);
void slotCarDerby_TrackModelInit(omObjData *obj);
void slotCarDerby_Car1Init(omObjData *);
void slotCarDerby_Car2Init(omObjData *obj);
void slotCarDerby_Car3Init(omObjData *obj);
void slotCarDerby_Car4Init(omObjData *obj);
void slotCarDerby_StageCreate(s16 course);
void slotCarDerby_CarSoundPlay(SlotCar *car, s16 seNo);
s32 slotCarDerby_TrackSpeedGet(f32 pos);
void slotCarDerby_DriverHeadTurn(SlotCar *car, f32 ahead);
void slotCarDerby_CameraPointAddInt(s32 x, s32 y, s32 z, s32 speed);
void slotCarDerby_CurvePosGet(f32 t, f32 *p0, f32 *p1, f32 *p2, f32 *out);
void slotCarDerby_FlatAnimClose(void);
void slotCarDerby_PlaceUpdate(void);
void slotCarDerby_BalloonMain(void);
void slotCarDerby_CurveDirGet(f32 t, f32 *a, f32 *b, f32 *c, f32 *out);
void slotCarDerby_CarUpdate(omObjData *obj, s32 speed);
s32 slotCarDerby_CarBump(void);
void slotCarDerby_OvlEntry(void);
void slotCarDerby_CameraMain(Vec *pos);
s32 slotCarDerby_CarPowerGet(omObjData *obj);

extern SlotCarCurve slotCarDerby_TrackCurves1[];
extern f32 slotCarDerby_CameraStart1[];
extern f32 slotCarDerby_CameraStart2[];

void GWMgRecordSet(s16, u16);

extern ViewPoint slotCarDerby_IntroViews[];
extern s16 slotCarDerby_EngineSound;
extern s16 slotCarDerby_ResultWait;
extern f32 slotCarDerby_IntroRate;
extern f32 slotCarDerby_DigitX[6];
extern f32 slotCarDerby_DigitZ[2];
extern f32 slotCarDerby_MarkX[2];
extern Vec3f slotCarDerby_SignPos[2];
extern s32 slotCarDerby_RecordDigits[7];
extern s32 slotCarDerby_DigitSprX[7];
extern s32 slotCarDerby_MarkFiles[2];
extern s32 slotCarDerby_SignTimes[6];
extern s32 slotCarDerby_TimeDigits[5];
extern s16 slotCarDerby_TimeSpriteLow; // the lower half of TimeSprite
extern s32 slotCarDerby_TimeSprite;
extern s32 slotCarDerby_RecordSprite;

void MgHitEffInit(void);
f32 HuAudFXVolSet(s16, s8);
void slotCarDerby_CarMain(omObjData *obj);
void slotCarDerby_CarGoal(omObjData *obj);
f32 slotCarDerby_TrackPosGet(f32 start, f32 dist, f32 step, Vec3f *pos, Vec3f *dir);
void slotCarDerby_RaceMain(s32 x, s32 y, s32 z);
void slotCarDerby_SignInit(omObjData *obj);
void slotCarDerby_PaletteTint(s32 animNo, s32 rateR, s32 rateG, s32 rateB);
void slotCarDerby_SignMain(omObjData *obj);

#endif
