#include "common.h"
// Three entries of Points, of which only x is used.
typedef struct FacePointX {
/* 0x00 */ f32 x2;
/* 0x04 */ char unk_04[0x24];
/* 0x28 */ f32 x3;
/* 0x2C */ char unk_2C[0x24];
/* 0x50 */ f32 x4;
} FacePointX;
// A part of the face that can be pulled.
typedef struct FacePoint {
/* 0x00 */ f32 x;
/* 0x04 */ f32 y;
/* 0x08 */ s16 partNo;
/* 0x0A */ s16 unk_0A;
/* 0x0C */ f32 minX;
/* 0x10 */ f32 maxY;
/* 0x14 */ f32 maxX;
/* 0x18 */ f32 minY;
/* 0x1C */ s16 vtxNum;
/* 0x1E */ s16 unk_1E;
/* 0x20 */ s16 *vtxList;
/* 0x24 */ f32 radius;
} FacePoint;
s16 Hu3DHookFuncCreate(s32, void*, s32);
void Hu3DModelScaleSet(s16, f32, f32, f32);
void Hu3DModelAttrChange(s16, s32, s32);
void Hu3DModelCameraSet(s16, s32);
extern s32 faceLift_CaptureBuf;
extern u16 faceLift_IsExit;
extern u16 omSysExitReq;
extern s16 faceLift_BackgroundSpr;
extern FacePoint faceLift_Points[];
extern FacePointX faceLift_PointsFrom2;
extern Vec3f faceLift_ModelPoints[6]; // points of the face in the middle
extern Vec2f faceLift_EyeRates;
extern s16 faceLift_DigitAnim;
extern s16 faceLift_ScoreNum;
extern s16 faceLift_UnitAnim;

#define HUSPR_ATTR_DISPOFF 0x8000 // not drawn
#define FACE_NUM 5
#define OM_OBJ_TAG 31000 // tag of memory that is freed together with the objects
#define HMFSPR_ATTR_HIDE_END 0x4 // is hidden after the last frame
#define SMOKE_MAX 20
#define FRAME_SEGMENT ((void *)0x02000000) // the frame buffer that is being drawn
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define POINT_MAX 6
#define HU3D_ATTR_DISPOFF 0x4 // not drawn
#define OM_STAT_NO_PAUSE 0x20 // keeps running during that pause
#define OM_STAT_NO_ALL_PAUSE 0x80 // keeps running during omAllPause
#define PLAYER_NUM 4

// Playback modes of an animation, HuSprAnmModeSet.
enum {
    HUSPR_ANM_STOP,
    HUSPR_ANM_FRAMES, // the frames of an animation in the file
    HUSPR_ANM_LOOP, // all images in turn
    HUSPR_ANM_PINGPONG // all images, forwards and backwards
};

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

typedef enum FaceGameState {
    FACE_STATE_INIT,
    FACE_STATE_READY,
    FACE_STATE_PLAY,
    FACE_STATE_FINISH,
    FACE_STATE_RESULT = 5
} FaceGameState;

/* a cloud of smoke; an object holds up to 20 of them */
typedef struct CarEffect {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 playerNo;
    /* 0x04 */ s16 alpha;
    /* 0x08 */ Vec pos;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 velY;
    /* 0x1C */ s16 sprite;
    /* 0x1E */ u8 owner;
} CarEffect;

 // sizeof 0x20

typedef struct CarEffectWork {
    /* 0x000 */ CarEffect effect[20];
    /* 0x280 */ u8 mode[20];
} CarEffectWork;

/* FaceWork.mode: what a computer player does */
enum { COM_GO_TO_POINT, COM_PULL, COM_WAIT, COM_ALL_DONE };

 // sizeof 0x34

typedef struct FaceWork {
    /* 0x00 */ u16 sprite;
    /* 0x02 */ s16 holding;
    /* 0x04 */ s16 pointNo;
    /* 0x06 */ s16 sePlaying;
    /* 0x08 */ s16 returning[POINT_MAX];
    /* 0x14 */ s16 pullSound;
    /* 0x16 */ s16 seNo;
    /* 0x18 */ Vec cursor;
    /* 0x24 */ Vec point[POINT_MAX];
    /* 0x6C */ char unk6C[0x18];
    /* 0x84 */ s16 order[POINT_MAX];
    /* 0x90 */ s16 mode;
    /* 0x92 */ s16 orderNo;
    /* 0x94 */ s16 wait;
    /* 0x96 */ s16 tries;
    /* 0x98 */ Vec goal[POINT_MAX];
} FaceWork;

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

 // sizeof 0x2B8 (MP3: 0x230)

typedef struct RectF {
/* 0x00 */ f32 x1;
/* 0x04 */ f32 y1;
/* 0x08 */ f32 x2;
/* 0x0C */ f32 y2;
} RectF;

extern Gfx faceLift_DepthClearDl[];
extern s16 faceLift_ScoreSprs[];
extern s16 faceLift_Timer;
extern s16 faceLift_State; // FACE_STATE_...
extern s16 faceLift_ScreenPos[][2];
extern f32 faceLift_ComRanges[];
extern s16 faceLift_ComLevels[];
extern char *faceLift_Names[];
extern omObjData *faceLift_EffectObj;
extern s32 faceLift_HandFiles[];
extern Gfx faceLift_BackgroundDl[];
extern Vec faceLift_ViewScale[];
extern Vec faceLift_ViewCenter[];
extern RectF faceLift_ScissorRects[];
extern omObjData *faceLift_ShapeObj;
extern s16 faceLift_ScoreGroups[];
extern s16 faceLift_ScorePos[];
extern s16 faceLift_IsIsland; // the game is played in the Minigame Island

void faceLift_PlayMain(omObjData *obj);
void HmfSprAttrChange(s16 spr, s32 clearBits, s32 setBits);
void faceLift_EffectMain(omObjData *obj);
void HuGfxLoadTile(Gfx **gdl, void *timg, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);
void faceLift_StartShow(omObjData *obj);
HuSprite *HuSprGet(s16 group, s16 member);
void faceLift_CameraMain(omObjData *obj);
s16 faceLift_ScoreCreate(s16 x, s16 y);
void faceLift_ScoreHide(s16 group);
void faceLift_ExitWait(omObjData *obj);
void faceLift_DepthClearGfxMake(Gfx **gfx, s32 camera, s32 layer);
void faceLift_ScoreSet(s16 group, s16 value);
void faceLift_EffectInit(omObjData *obj);
void faceLift_ScreenCapture(Gfx **dl, s32 img);
s32 faceLift_ScreenPosCheck(s16 no, Vec *pos);
void faceLift_ComPadSet(s16 no, FaceWork *work, Vec2f *move, u16 *trigger, u16 *button);
void faceLift_FinishWait(omObjData *obj);
void faceLift_IslandEnd(omObjData *obj);
void faceLift_NameShow(omObjData *obj);
void faceLift_EffectAdd(s16 no, f32 x, f32 y, f32 z, u16 mode);
void faceLift_FaceMain(omObjData *obj);
void faceLift_BackgroundDraw(omObjData *obj);
void faceLift_OvlEntry(void);

extern s16 faceLift_WinnerNum;

extern Gfx faceLift_CaptureDl[];
extern const char faceLift_Letters[];
extern s16 faceLift_IsBowserGame; // system flag 0x45: 90 points are needed and the computer players are good

typedef struct FaceSprite {
    /* 0x00 */ char pad00[0x4];
    /* 0x04 */ s16 group;
    /* 0x06 */ char pad06[0x1E];
} FaceSprite;

extern FaceSprite *espData;

void faceLift_ModelFaceInit(omObjData* obj);
void faceLift_BackgroundInit(omObjData* obj);
void faceLift_GameExit(omObjData* obj);
void faceLift_DigitsLoad(void);

typedef struct ShapePoint {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
} ShapePoint;

// Only used as an address: the functions read x and y as numbers from it.
typedef struct FacePointPos {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ char unk_34[0x6];
    /* 0x3A */ s16 unk_3A;
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ s16 unk_3E;
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ s16 unk_42;
    /* 0x44 */ s16 unk_44;
    /* 0x46 */ s16 unk_46;
    /* 0x48 */ s16 unk_48;
    /* 0x4A */ s16 unk_4A;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s16 unk_52;
} FacePointPos;

typedef struct LightWork {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 angle;
    /* 0x10 */ f32 speed;
    /* 0x14 */ s16 sprModel;
    /* 0x16 */ s16 smokeTimer;
    /* 0x18 */ s16 wait;
} LightWork;

// FaceWork as ComPlan uses it.
typedef struct ComPlanWork {
    /* 0x00 */ char unk_00[0x84];
    /* 0x84 */ s16 order[6];
    /* 0x90 */ s16 mode;
    /* 0x92 */ s16 orderNo;
    /* 0x94 */ char unk_94[0x4];
    /* 0x98 */ f32 goal[6][3];
} ComPlanWork;

typedef struct {
    /* 0x00 */ u16 sprite;
    /* 0x02 */ char unk_02[4];
    /* 0x06 */ s16 sePlaying;
    /* 0x08 */ char unk_08[0xC];
    /* 0x14 */ s16 pullSound;
    /* 0x16 */ char unk_16[2];
    /* 0x18 */ Vec3f cursor;
    /* 0x24 */ Vec3f point[9];
} FaceStepWork;

extern u16 ContBtn[4];
extern s8 ContStkY[4];
extern s8 HmfPauseF;
extern u16 faceLift_IsResult;
extern s16 faceLift_LightKind;
extern f32 faceLift_Point4Y;
extern s8 faceLift_ShapeNo;
extern Vec3f faceLift_ViewScaleNow;
extern Vec3f faceLift_ViewCenterNow;
extern s16 faceLift_WinnerNo;
extern ShapePoint faceLift_Shapes[8][6];
extern s32 faceLift_LightFiles[3];
extern s16 faceLift_IsWinner[4];
extern s16 faceLift_ResultTimer;
extern omObjData *faceLift_FaceObjs[1];
extern s16 faceLift_Scores[0];
extern s16 faceLift_CaptureModel;
extern Vec4f faceLift_ScissorFull;

s32 HmfSprModelLink(s16, u8);
s32 HuMemDelayedFree(s32);
void HuAudFXPitchSet(s16, s16);
void HuAudFXStopId(s16);
s32 omVibrate(s16, s16, s16, s16);
void GMesMaxTimeGet(s16, s32);
void GMesPosSet(s16, f32, f32);
void faceLift_ComPlan(FaceWork *work, f32 range);
void faceLift_FaceStep(omObjData *obj);
void faceLift_HandMove(s16 no, FaceWork *work);
void faceLift_FaceLoad(omObjData *obj, s32 cameraNo);
void faceLift_ShapeInit(omObjData *obj);
void faceLift_FaceCreate(omObjData *obj);
void faceLift_FinishShow(omObjData *obj);
void faceLift_ScoreShow(omObjData *obj);
void faceLift_ResultShow(omObjData *obj);
void faceLift_ResultWait(omObjData *obj);
void faceLift_ModelFaceWait(omObjData *obj);
void faceLift_ModelFaceBounce(omObjData *obj);
void faceLift_ModelFacePull(omObjData *obj);
void faceLift_ModelFaceMain(omObjData *obj);
void faceLift_EyeSet(FacePointPos *center, FacePointPos *side, s16 modelId, s16 no);
void faceLift_TimeMain(omObjData *obj);
void faceLift_PointVtxFind(s16 modelId, s16 modelId2);
void faceLift_PointVtxMove(s16 modelId, s16 pointNo, FacePointPos *pos);
void faceLift_PointVtxAdd(s16 modelId, s16 pointNo, FacePointPos *pos);
void faceLift_CaptureInit(omObjData *obj);
void faceLift_CaptureMain(omObjData *obj);
void faceLift_CaptureDraw(Gfx **gfx);
void faceLift_CaptureShow(s32 img);
void faceLift_LightCreate(s16 playerNo);
void faceLift_LightInit(omObjData *obj);
void faceLift_LightMain(omObjData *obj);
s16 faceLift_ScoreGet(void);
void faceLift_ScoreShrink(s16 group, s16 time);
void faceLift_ScorePosSet(s16 group, s16 x, s16 y);
extern s16 faceLift_Point4Part;
extern f32 faceLift_Point4Rest[19];
