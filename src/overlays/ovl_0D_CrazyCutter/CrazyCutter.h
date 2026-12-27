#include "common.h"
// CutterWork as PieceStartSet uses it.
typedef struct PieceStartWork {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ char unk_0C[0x24];
    /* 0x30 */ s32 playerNo;
} PieceStartWork;
void crazyCutter_ScoreCreate(void);
void crazyCutter_GameStart(omObjData*);
void crazyCutter_TimeStart(void);
void crazyCutter_TimeMain(omObjData*);
s32 crazyCutter_PlayerFlagGet(s32, s32);
void crazyCutter_PlayerFlagSet(s32, s32, s32);
void crazyCutter_StartShow(omObjData*);
void crazyCutter_Player1Init(omObjData *);
void crazyCutter_Player2Init(omObjData *);
void crazyCutter_Player3Init(omObjData *);
void crazyCutter_Player4Init(omObjData *);
extern s16 crazyCutter_CountSound;
extern s8 *crazyCutter_InnerMask;
extern s32 crazyCutter_InnerWidth;
extern s32 crazyCutter_InnerHeight;
extern s32 crazyCutter_InnerFile;
extern s8 *crazyCutter_OuterMask;
extern s32 crazyCutter_OuterWidth;
extern s32 crazyCutter_OuterHeight;
extern s32 crazyCutter_OuterFile;
extern s32 crazyCutter_PlayerFlags[];
extern u16 crazyCutter_IsScoreShown;
extern f32 crazyCutter_PaperPosX[];
extern f32 crazyCutter_PaperPosZ[];
extern s32 crazyCutter_PieceState[];
extern f32 crazyCutter_PieceStartX[];
extern f32 crazyCutter_PieceStartY[];
extern f32 crazyCutter_PieceStartZ[];
extern s16 crazyCutter_PieceSound;
extern u16 crazyCutter_TimeLeft;
extern u16 crazyCutter_SecondTimer;
extern s16 crazyCutter_CutSound;
extern s16 crazyCutter_WinnerNum;
extern s32 crazyCutter_IsIsland; // the game is played in the Minigame Island
extern s32 crazyCutter_Timer;
extern s32 crazyCutter_IsPlayerInitDone;
extern s32 crazyCutter_PlayerInitTimer;
extern s32 crazyCutter_IsPlaying;

#define OM_OBJ_TAG 31000 // tag of memory that is freed together with the objects
#define HUSPR_ATTR_DISPOFF 0x8000 // not drawn
#define HUSPR_ATTR_XLU 0x1000 // uses the alpha of the picture and of the sprite
#define IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))
#define OM_STAT_NO_PAUSE 0x20 // keeps running during that pause
#define OM_STAT_NO_ALL_PAUSE 0x80 // keeps running during omAllPause
#define CUTTER_FLY 0x80
#define TRAIL_NUM 60
#define RECENT_NUM 10
#define PATH_NUM 30
#define PATH_LOOP -2
#define PLAYER_NUM 4

typedef struct {
    /* 0x00 */ s16 flags;
    /* 0x02 */ s16 next;
    /* 0x04 */ s16 sprGrp; // gid?
    /* 0x06 */ s16 fileNo;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 x; // x center
    /* 0x0C */ s16 y; // y center
    /* 0x0E */ s16 unkE;
    /* 0x10 */ f32 scaleX;
    /* 0x14 */ f32 scaleY;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ s16 targetAlpha;
    /* 0x1E */ s16 alpha;
    /* 0x20 */ s16 alphaSpeed;
    /* 0x22 */ char unk22[2];
} LocalEspData;

typedef struct CutterColor {
    /* 0x00 */ u8 high;
    /* 0x01 */ u8 low; // bit 0 is alpha
} CutterColor;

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

 // Size 0x1C

// Cel-animation playback state. Embedded in HuSprite at offset 0x68 (anm);
// the animation functions get a pointer to it.
typedef struct HuSprAnm {
    /* 0x00 */ HuSprRes *res;
    /* 0x04 */ u8 flags;
    /* 0x06 */ s16 mode;
    /* 0x08 */ s16 animNo;
    /* 0x0A */ s16 frame;
    /* 0x0C */ f32 time; // that the frame has been shown
    /* 0x10 */ f32 speed;
    /* 0x14 */ s16 imageNo; // image to show
    /* 0x16 */ u8 flip;
    /* 0x17 */ u8 ofsX;
    /* 0x18 */ u8 ofsY;
} HuSprAnm;

 // Size 0x1C

typedef struct HuSprite {
    /* 0x00 */ s16 memberNo;
    /* 0x02 */ s16 memberNum;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ s16 animNo;
    /* 0x0E */ s16 animMode;
    /* 0x10 */ f32 animSpeed;
    /* 0x14 */ u16 prio;
    /* 0x16 */ char pad16[0x2];
    /* 0x18 */ f32 scaleX;
    /* 0x1C */ f32 scaleY;
    /* 0x20 */ f32 rot;
    /* 0x24 */ s32 drawAttr;
    /* 0x28 */ u8 color[4];
    /* 0x2C */ u16 alpha;
    /* 0x2E */ s16 parent;
    /* 0x30 */ union {
        f32 f;
        s32 i;
    } texScaleX;
    /* 0x34 */ union {
        f32 f;
        s32 i;
    } texScaleY;
    /* 0x38 */ u16 maskS;
    /* 0x3A */ u16 maskT;
    /* 0x3C */ s16 rectX0;
    /* 0x3E */ s16 rectY0;
    /* 0x40 */ s16 rectX1;
    /* 0x42 */ s16 rectY1;
    /* 0x44 */ s32 depth;
    /* 0x48 */ f32 posX;
    /* 0x4C */ HuSprRes *res;
    /* 0x50 */ s8 animFlags;
    /* 0x51 */ char pad51[0x1];
    /* 0x52 */ s16 imageNo;
    /* 0x54 */ f32 baseScaleY;
    /* 0x58 */ f32 baseRot;
    /* 0x5C */ s32 attr;
    /* 0x60 */ f32 depthScaleX;
    /* 0x64 */ f32 depthScaleY;
    /* 0x68 */ HuSprAnm anm;
    /* 0x84 */ char pad84[0x3A];
    /* 0xBE */ union {
        f32 f;
        s32 i;
    } palSpeed;
    /* 0xC2 */ s16 palBufNo;
    /* 0xC4 */ char padC4[0x2];
    /* 0xC6 */ s32 palCur;
    /* 0xCA */ void *palBuf[3];
    /* 0xD6 */ s16 nextSibling;
    /* 0xD8 */ s16 firstChild;
    /* 0xDA */ struct HuSprite *drawNext; // next sprite in the priority-sorted draw list
    /* 0xDE */ struct HuSprite *drawPrev; // previous sprite in the priority-sorted draw list
    /* 0xE2 */ s32 dlNo; // buffer that is used next
    /* 0xE6 */ void *dlCur;
    /* 0xEA */ void *dlBuf[3];
    /* 0xF6 */ void *vtxBuf[3];
    /* 0x102 */ Mtx mtx[3];
    /* 0x1C2 */ s32 prevDrawAttr; // drawAttr of the frame before
    /* gone */ f32 posY;
    /* gone */ f32 baseScaleX;
    /* gone */ s16 animFrame;
    /* gone */ s8 frameFlip;
    /* gone */ f32 animTime;
    /* gone */ u8 frameOfsX;
    /* gone */ u8 frameOfsY;
    /* gone */ struct SprPalDesc *palAnm;
    /* gone */ u16 palCel[0x10];
    /* gone */ s32 palTime[0x10];
} HuSprite;

 // sizeof 4

typedef struct CutterRing {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ f32 radius;
    /* 0x08 */ f32 step;
    /* 0x0C */ f32 goal;
    /* 0x10 */ s32 width;
    /* 0x14 */ s8 *mask;
    /* 0x18 */ s32 timer;
} CutterRing;

// Playback modes of an animation, HuSprAnmModeSet.
enum {
    HUSPR_ANM_STOP,
    HUSPR_ANM_FRAMES, // the frames of an animation in the file
    HUSPR_ANM_LOOP, // all images in turn
    HUSPR_ANM_PINGPONG // all images, forwards and backwards
};

/* what crazyCutter_PointAngleGet and crazyCutter_PosAngleGet give back */
enum { GET_ANGLE, GET_DISTANCE };

/* CutterPiece.mode */
enum { PIECE_GONE, PIECE_RISE, PIECE_FALL };

 // sizeof 0x574

typedef struct CutterPiece {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ Vec scale;
    /* 0x24 */ s32 playerNo;
    /* 0x28 */ s32 unk28; // only written
    /* 0x2C */ f32 velY;
    /* 0x30 */ s32 mode;
    /* 0x34 */ f32 dist;
    /* 0x38 */ f32 angle;
    /* 0x3C */ s32 timer;
    /* 0x40 */ u16 alpha;
} CutterPiece;

 // sizeof 0x1C

typedef struct CutterEffect {
    /* 0x00 */ s32 modelId;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 scale;
} CutterEffect;

typedef struct CutterWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 prevX;
    /* 0x10 */ f32 prevZ;
    /* 0x14 */ Vec rot;
    /* 0x20 */ f32 velX;
    /* 0x24 */ f32 angle;
    /* 0x28 */ char pad28[0x4];
    /* 0x2C */ f32 offsetZ;
    /* 0x30 */ s32 playerNo;
    /* 0x34 */ s32 moved;
    /* 0x38 */ s32 trailX[TRAIL_NUM];
    /* 0x128 */ s32 trailY[TRAIL_NUM];
    /* 0x218 */ s32 cutX[TRAIL_NUM];
    /* 0x308 */ s32 cutY[TRAIL_NUM];
    /* 0x3F8 */ s32 unk_3F8;
    /* 0x3FC */ s32 unk_3FC;
    /* 0x400 */ s32 unk_400;
    /* 0x404 */ f32 startX;
    /* 0x408 */ f32 startZ;
    /* 0x40C */ f32 velZ;
    /* 0x410 */ s32 timer;
    /* 0x414 */ s32 motion;
    /* 0x418 */ s16 texAnim[2];
    /* 0x41C */ s32 level;
    /* 0x420 */ s32 cutNum;
    /* 0x424 */ s32 pathX[PATH_NUM];
    /* 0x49C */ s32 pathY[PATH_NUM];
    /* 0x514 */ s32 pathNo;
    /* 0x518 */ s32 rumbleTimer;
    /* 0x51C */ s32 goalX;
    /* 0x520 */ s32 goalY;
} CutterWork;

/* crazyCutter_Shake: the best papers shake and then open */
enum { SHAKE_NONE, SHAKE_WEAK, SHAKE_STRONG, SHAKE_OVER };

extern LocalEspData *espData;
extern s16 crazyCutter_SpriteGroup;
extern s8 crazyCutter_CutMask[];
extern s16 crazyCutter_RingSound;
extern Process *HuPrcCreate(void (*func)(void), u16 priority, u32 stack_size, s32 extra_size);
extern s32 crazyCutter_Picture; // which of the three pictures is cut
extern u8 *crazyCutter_LineMask[];
extern u32 crazyCutter_LineWidth;
extern u32 crazyCutter_LineHeight;
extern s32 crazyCutter_LinePointNum;
extern s16 crazyCutter_ScoreSprite[];
extern s16 crazyCutter_ScoreNum;
extern s16 crazyCutter_DigitAnim;
extern s16 crazyCutter_PointAnim;
extern f32 crazyCutter_PosAngleResult;
extern f32 crazyCutter_PointAngleResult;
extern s32 crazyCutter_PieceFile;
extern s16 crazyCutter_PieceModel;
extern CutterEffect crazyCutter_Effects[];
extern s16 crazyCutter_EffectModel;
extern u8 omAllPauseF;
extern f32 crazyCutter_ComDir;
extern s8 crazyCutter_PixelMask[];
extern s16 crazyCutter_ScoreNo[];
extern s16 crazyCutter_Scores[];
extern s32 crazyCutter_Shake; // SHAKE_...
extern s32 crazyCutter_ShakeTimer;
extern s16 crazyCutter_ShakeSound;
extern omObjData *crazyCutter_PlayerObjs[];

HuSprite *HuSprGet(s16 group, s16 member);
u16 crazyCutter_ClearColorGet(CutterColor *palette, u16 format);
s32 crazyCutter_MaskCount(s16 group, s16 member, s32 x, s32 y, s32 width, s32 height, s8 *mask);
void crazyCutter_RingMain(omObjData *obj);
s32 crazyCutter_PixelCheck4(u32 x, s32 y, u32 width, u8 *data, u8 index);
s32 crazyCutter_PixelCheck8(s32 x, s32 y, s32 width, u8* data, u8 index);
s8 *crazyCutter_MaskCreate(s16 group, s16 member, s32 *width, s32 *height);
f32 crazyCutter_Atan(f32 x);
void crazyCutter_PieceMain(omObjData *obj);
f32 crazyCutter_PointAngleGet(s16 *from, s16 *to, s32 mode);
f32 crazyCutter_PosAngleGet(Vec *from, Vec *to, s32 mode);
s32 crazyCutter_MaskErase(s16 group, s16 member, s32 x, s32 y, s32 width, s32 height, s8 *mask);
s16 crazyCutter_SpriteGroupGet(s32 spriteId);
void crazyCutter_ScoreSet(s16 group, s16 value);
void crazyCutter_FadeOutStart(omObjData *obj);
s32 crazyCutter_PointErase(s16 group, s16 member, s32 x, s32 y);
s32 crazyCutter_PointCheck(s16 group, s16 member, s32 x, s32 y);
void crazyCutter_RingCreate(omObjData *parent, s32 outerFile, s32 innerFile, s32 playerNo);
s32 crazyCutter_LinePointCount(s32 slot);
s16 crazyCutter_ScoreInit(s16 x, s16 y);
void crazyCutter_DigitsLoad(void);
void crazyCutter_PieceCreate(omObjData *parent, s32 playerNo);
void crazyCutter_PointAdd(CutterWork *work, s16 *point);
f32 crazyCutter_ComDirGet(CutterWork *work);
void crazyCutter_ScoreMain(omObjData *obj);

extern s8 crazyCutter_PaperSprite[];

s32 crazyCutter_PixelSet4(u32 x, s32 y, u32 width, u8* data, s32 index);
s32 crazyCutter_PixelSet8(s32 x, s32 y, s32 width, u8* data, u8 index);
void crazyCutter_PaperPointGet(Vec3f* pos, s16 point[], s32 playerNo);
void crazyCutter_GameExit(Object* obj);
void crazyCutter_OuterShapeLoad(s32 file);
void crazyCutter_InnerShapeLoad(s32 file);
void crazyCutter_ScoreShrink(s16 group, s16 time);

// A number of 32 bits as two halves; only the lower one is used.
typedef struct WordHalves {
    /* 0x00 */ s16 high;
    /* 0x02 */ s16 low;
} WordHalves;

typedef struct BackYHalves {
    /* 0x00 */ s16 high;
    /* 0x02 */ s16 low;
} BackYHalves;

typedef struct PaperXHalves {
    /* 0x00 */ s16 high;
    /* 0x02 */ s16 low;
    /* 0x04 */ char unk_04[0x4];
} PaperXHalves;

typedef struct PaperYHalves {
    /* 0x00 */ s16 high;
    /* 0x02 */ s16 low;
    /* 0x04 */ char unk_04[0x4];
} PaperYHalves;

// CutterWork as PlayerInit uses it.
typedef struct CutterInitWork {
    /* 0x00 */ f32 posX;
    /* 0x04 */ f32 posY;
    /* 0x08 */ f32 posZ;
    /* 0x0C */ s32 prevX;
    /* 0x10 */ s32 prevZ;
    /* 0x14 */ f32 rotX;
    /* 0x18 */ f32 rotY;
    /* 0x1C */ f32 rotZ;
    /* 0x20 */ s32 velX;
    /* 0x24 */ s32 angle;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 offsetZ;
    /* 0x30 */ s32 playerNo;
    /* 0x34 */ s32 moved;
    /* 0x38 */ s32 trailX[60];
    /* 0x128 */ s32 trailY[60];
    /* 0x218 */ s32 cutX[60];
    /* 0x308 */ s32 cutY[60];
    /* 0x3F8 */ s32 unk_3F8;
    /* 0x3FC */ s32 unk_3FC;
    /* 0x400 */ s32 unk_400;
    /* 0x404 */ f32 startX;
    /* 0x408 */ f32 startZ;
    /* 0x40C */ char unk_40C[0x4];
    /* 0x410 */ s32 timer;
    /* 0x414 */ s32 motion;
    /* 0x418 */ s16 texAnim0;
    /* 0x41A */ s16 texAnim1;
    /* 0x41C */ s32 level;
    /* 0x420 */ s32 cutNum;
    /* 0x424 */ s32 pathX[30];
    /* 0x49C */ s32 pathY[30];
    /* 0x514 */ s32 pathNo;
    /* 0x518 */ s32 rumbleTimer;
} CutterInitWork;

// Steps through the numbers of CutterWork.
typedef struct WorkStep {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
} WorkStep;

typedef struct CutterPoint {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} CutterPoint;

extern u16 ContBtn[4];
extern s8 ContStkY[4];
extern s32 crazyCutter_MotionDirs[6];
extern s32 crazyCutter_ModelFiles[6];
extern s32 crazyCutter_WaitMotions[6];
extern s32 crazyCutter_WinMotions1[6];
extern s32 crazyCutter_WinMotions2[6];
extern s32 crazyCutter_LoseMotions1[6];
extern s32 crazyCutter_LoseMotions2[6];
extern s32 crazyCutter_JumpMotions[6];
extern s32 crazyCutter_FallMotions[4];
extern s32 crazyCutter_Path1[];
extern s32 crazyCutter_Path2[];
extern s32 crazyCutter_Path3[];
extern s32 crazyCutter_TimeLimit[3];
extern s16 crazyCutter_ScorePos[8];
extern s32 *crazyCutter_Path;
extern s32 crazyCutter_IsOnLine;
extern u16 crazyCutter_TimeTensSprite; // never set
extern u16 crazyCutter_TimeOnesSprite; // never set
extern s8 crazyCutter_PaperAnim[];
extern s8 crazyCutter_BackSprite[80];
extern WordHalves crazyCutter_BackX[80];
extern BackYHalves crazyCutter_BackY[80];
extern PaperXHalves crazyCutter_PaperX[2];
extern PaperYHalves crazyCutter_PaperY[2];
extern s32 crazyCutter_LineNum[4];
extern s32 crazyCutter_HitNum[4]; // steps of each player on the line
extern s32 crazyCutter_MissNum[4]; // steps beside the line
extern f32 crazyCutter_CutSpeed;
extern s32 crazyCutter_StartPoint; // number of the point where the players land, which is also the goal
extern s16 crazyCutter_MiddlePoint; // point that a player must pass before the start counts as the goal
extern s16 crazyCutter_Music;

s32 Hu3DMotionCopy(s16, s16);
f32 Hu3DMotionTimeGet(s16);
f32 Hu3DModelMotionMaxTimeGet(s16);
void HmfAnimFlagSet(s16, s32, s32);
s32 omVibrate(s16, s16, s16, s16);
void crazyCutter_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z);
void crazyCutter_PlayerCreate(Object* obj);
void crazyCutter_PaperInit(omObjData *obj);
void crazyCutter_PaperShake(omObjData *obj);
void crazyCutter_ResultWait(omObjData *obj);
void crazyCutter_PlayerInit(omObjData *obj, s32 playerNo);
void crazyCutter_PlayerJump(omObjData *obj);
void crazyCutter_PlayerCut(omObjData *obj);
s32 crazyCutter_PointVisitedCheck(WorkStep *, CutterPoint *);
void crazyCutter_PlayerWait(omObjData *obj);
void crazyCutter_StopCheck(s32 obj);
void crazyCutter_PieceStartSet(PieceStartWork* work);
void crazyCutter_ScoreCount(omObjData *obj);
void crazyCutter_ScoreStart(omObjData* obj);
void crazyCutter_ShakeTimeMain(omObjData *obj);
void crazyCutter_PictureCut(s32 file, s32 playerNo);
s32 crazyCutter_LineCheck(CutterWork *work);
void crazyCutter_ScoreHide(s16 group);
