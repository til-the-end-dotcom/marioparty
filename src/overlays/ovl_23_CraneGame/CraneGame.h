#ifndef _CRANEGAME_H_
#define _CRANEGAME_H_

#include "common.h"

#define MODEL_MAX 64
#define SHADOW_MAX 64
#define SHADOW_VTX_MAX 28
#define DIST2(x, y) (sqrtf((x) * (x) + (y) * (y)))
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define DIST3(x, y, z) (sqrtf((x) * (x) + (y) * (y) + (z) * (z)))
#define HU3D_ATTR_DISPOFF 0x4 // not drawn
#define BAG_PLAYER_MAX 4

typedef struct HitVec {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} HitVec;

 // sizeof 0x6

/* a triangle or a square, with the plane that it lies in */
typedef struct HitFace {
    /* 0x00 */ Vec normal;
    /* 0x0C */ f32 dist;
    /* 0x10 */ s16 vtx[4];
    /* 0x18 */ s16 axis;
} HitFace;

 // sizeof 0x1C

typedef struct HitPart {
    /* 0x00 */ s16 faceNum;
    /* 0x02 */ s16 radius;
    /* 0x04 */ f32 mtx[4][4];
    /* 0x44 */ HitFace *face;
} HitPart;

 // sizeof 0x48

typedef struct HitModel {
    /* 0x00 */ s16 modelNo;
    /* 0x02 */ u8 wait;
    /* 0x03 */ u8 partNum;
    /* 0x04 */ HitPart *part;
    /* 0x08 */ HitVec *vtx;
} HitModel;

 // sizeof 0x6

typedef struct ShadowRate {
    /* 0x00 */ f32 now;
    /* 0x04 */ f32 target;
} ShadowRate;

/* the display list and the vertices of one part of a model */
typedef struct ShadowPart {
    /* 0x00 */ Gfx *gfx;
    /* 0x04 */ u16 vtxStart;
    /* 0x06 */ u16 vtxNum;
} ShadowPart;

typedef struct {
    /* 0x00 */ u8 vtxNum;
    /* 0x01 */ s8 normal[3];
    /* 0x04 */ s16 vtxNo[4];
    /* 0x0C */ f32 texS[4];
    /* 0x1C */ f32 texT[4];
    /* 0x2C */ u8 vtxMatNo[4];
    /* 0x30 */ s16 matNo;
    /* 0x32 */ s16 texNo;
} HmfObjFace;

typedef struct ShadowVec {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} ShadowVec;

 // sizeof 0x8

/* the vertices of a triangle or a square; bit 15 of the first one marks a square */
typedef s16 ShadowFace[4];

 // sizeof 0x280

typedef struct ShadowOrder {
    /* 0x00 */ s16 key;
    /* 0x02 */ s16 no;
} ShadowOrder;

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

 // sizeof 0x8

typedef struct ShadowPartList {
    /* 0x000 */ ShadowPart part[64];
    /* 0x200 */ s16 gfxStart[64];
} ShadowPartList;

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

extern s16 craneGame_ShadowOnFloor;
extern f32 craneGame_ShadowFloorY;
extern Vec craneGame_ShadowLightPos;
extern s16 craneGame_HitModelNum;
extern s16 craneGame_HitSprite; // a model that is drawn by a function
extern HitModel craneGame_HitModels[MODEL_MAX];
extern s16 craneGame_ShadowNum;
extern s16 craneGame_ShadowModel[SHADOW_MAX];
extern ShadowRate craneGame_ShadowAlpha[SHADOW_MAX];
extern Vtx *craneGame_ShadowVtx[SHADOW_MAX][3];
extern ShadowPart *craneGame_ShadowParts[SHADOW_MAX];
extern s16 craneGame_ShadowNo;
extern s16 craneGame_ShadowSprite; // a model that is drawn by a function
extern s16 craneGame_ShadowBuffer;
extern u16 *craneGame_ShadowCountBuf;
extern ShadowOrder *craneGame_ShadowOrderBuf;
extern ShadowFace *craneGame_ShadowFaceBuf;
extern ShadowVec *craneGame_ShadowVecBuf;
extern s16 craneGame_ShadowVtxNum;
extern s16 craneGame_ShadowFaceNum;
extern Vtx *craneGame_ShadowVtxBuf;
extern s16 craneGame_ShadowVtxOut;
extern s16 craneGame_ShadowVtxNo[33];
extern s16 craneGame_ShadowVtxNoNum;
extern f32 craneGame_HitRate;
extern HitVec *craneGame_HitVtx;
extern void guRotateRPYF(float mf[4][4], float r, float p, float h);
extern void guRotateF(float mf[4][4], float a, float x, float y, float z);
extern void guMtxCatF(float m[4][4], float n[4][4], float r[4][4]);
extern s32 craneGame_ShadowFrame;
extern s16 craneGame_ShadowAnim;
extern void *craneGame_ShadowTexture;
extern Gfx craneGame_ShadowDl[];
extern f32 craneGame_ShadowNowAlpha;
extern void guTranslateF(float mf[4][4], float x, float y, float z);
extern Mtx craneGame_ShadowMtx[3];
extern Vtx craneGame_ShadowFloorVtxBuf[3][4];
extern Vtx craneGame_ShadowFloorVtx[];
extern s16 craneGame_NumberPos[][2];

void craneGame_HitUpdate(Gfx **gfx, HuCamMtxs *camera, s32 layer);
void craneGame_HitModelInit(HitModel *hit, s16 modelNo);
f32 craneGame_CameraAtan2Deg(f32 x, f32 y);
void craneGame_ShadowModelInit(s16 modelNo);
f32 craneGame_Atan2Deg(f32 x, f32 y);
Gfx *craneGame_ShadowGfxWrite(Gfx *gfx, u8 (*tris)[4], s16 triNum);
void craneGame_MtxVecApply(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out);
s32 craneGame_HitBall(f32 *pos, f32 *move, f32 radius);
void craneGame_HitFace(HitFace *face, s16 faceNum, f32 *pos, f32 *move);
s32 craneGame_CornerGet(omObjData *obj, Vec *points);
void craneGame_PointSort(s16 num, Vec *points);
void craneGame_MtxToRot(f32 (*mtx)[4], Vec *rot);
void craneGame_ShadowDraw(Gfx **gfx, s32 camera, s32 layer);
HuSprRes *SprAnimGet(s16 resNo);
void craneGame_HitFaceInit(HitVec *vtx, HitFace *face, HmfObjFace *src, s16 faceNum);
void craneGame_ShadowVtxGet(HmfObjData *mesh, ShadowVec *vtx, s16 num);
void craneGame_ShadowFaceSort(void);
void craneGame_ShadowGfxMake(Gfx **gfx, HmfData *hmf);
void Hu3DCamDisplayListSet(s16 camIndex, Gfx **dispList);
void HuMtxL2F(f32 mf[4][4], Mtx *m);
s16 MtxInv(f32 src[4][4], f32 dst[4][4]);
void HuMtxCatF(f32 a[4][4], f32 b[4][4], f32 res[4][4]);
Gfx *craneGame_ShadowModelDraw(Gfx *gfx, HmfData *hmf, f32 (*viewMtx)[4]);
Gfx *craneGame_ShadowFloorDraw(Gfx *gfx, s32 camera);
void craneGame_ShadowFloorSet(f32 y);
void craneGame_ShadowPosSet(f32 x, f32 y, f32 z);
void craneGame_HitInit(void);
void craneGame_HitAdd(s16 modelNo);
void craneGame_DirToAngles(f32 *dir, f32 *out);
void craneGame_ShadowAdd(s16 modelNo);
void craneGame_ShadowKill(void);
void craneGame_HitKill(void);
s32 craneGame_HitMove(f32 *pos, f32 x, f32 y, f32 z, s16 except);
s16 craneGame_FieldLimit(f32 *x, f32 *y, f32 *z, f32 velX, f32 velY, f32 velZ, f32 radius, s16 type);
s16 craneGame_FloorHit(omObjData *obj);
void craneGame_ShadowInit(void);
void craneGame_PrizeShake(omObjData *obj, s16 strength);
s16 craneGame_PrizeFind(f32 x, f32 y, f32 z, f32 radius);
void craneGame_ScoreInit(omObjData *obj);

extern u8 omAllPauseF;

void craneGame_ScoreHide(void);

typedef struct CameraPoint {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 radius;
} CameraPoint;

// The files of a character.
typedef struct PathZoom {
    /* 0x00 */ f32 zoom1;
    /* 0x04 */ f32 zoom2;
} PathZoom;

// Another view of MgPlayerData.
typedef struct PlayerWork {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk_44[0xC];
    /* 0x50 */ u16 stateFlags;
    /* 0x52 */ s8 motionLockF;
    /* 0x53 */ char unk_53[0x3];
    /* 0x56 */ s8 padNo;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ s8 character;
    /* 0x59 */ char unk_59[0x67];
    /* 0xC0 */ s16 loopCount;
    /* 0xC2 */ char unk_C2[0x8];
    /* 0xCA */ u16 motionNo;
    /* 0xCC */ char unk_CC[0xC];
    /* 0xD8 */ void *motions;
} PlayerWork;

typedef struct CraneGame_Crane {
    /* 0x00 */ s16 init;
    /* 0x02 */ u16 flags;
    /* 0x04 */ s16 radius;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 state;
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 z;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 ground;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ char unk_24[0x18];
    /* 0x3C */ s16 time;
    /* 0x3E */ s16 moveTime;
    /* 0x40 */ s16 grip;
    /* 0x42 */ char unk_42[0x2];
    /* 0x44 */ s16 moveSe;
    /* 0x46 */ s16 moveSeTime;
    /* 0x48 */ s16 liftSe;
    /* 0x4A */ char unk_4A[0x2];
    /* 0x4C */ s16 gripTime;
    /* 0x4E */ s16 gripTimeMax;
    /* 0x50 */ char unk_50[0x8];
    /* 0x58 */ s16 comTarget;
    /* 0x5A */ s16 target;
} CraneGame_Crane;

// Another view of PrizeWork.
typedef struct PrizeWork2 {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ f32 width;
    /* 0x38 */ f32 height;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 velY;
    /* 0x44 */ char unk_44[0xC];
    /* 0x50 */ s16 state;
    /* 0x52 */ s8 isInHole;
    /* 0x53 */ s8 shape;
    /* 0x54 */ char unk_54[0x2];
    /* 0x56 */ s8 padNo;
    /* 0x57 */ char unk_57[0x55];
    /* 0xAC */ s16 freeTime;
    /* 0xAE */ s16 isLandSound;
    /* 0xB0 */ s8 pressTime;
    /* 0xB1 */ char unk_B1[0x3];
    /* 0xB4 */ s16 wait;
} PrizeWork2;

extern omObjData *MgObjs[6];
extern u16 MgObjNum;
extern s8 ContStkY[4];
extern s32 craneGame_ShownCoins[];
extern s16 craneGame_GripLimit[4];
extern s16 craneGame_GripBonus[6];
extern f32 craneGame_GripHeight[6];
extern f32 craneGame_PathCenter2X[];
extern f32 craneGame_PathPos2X[];
extern PathZoom craneGame_PathZooms;
extern s16 craneGame_IsStopped;
extern s16 craneGame_ExitState;
extern s16 craneGame_Timer;
extern s16 craneGame_PrizeInitNo;
extern s16 craneGame_IsIsland;
extern s16 craneGame_HoleModel;
extern s16 craneGame_PrizeOrder[6];
extern s16 craneGame_CranePlayerNo;
extern s16 craneGame_CatcherPlayerNo[];
extern u16 craneGame_NumberSpr[][3];
extern s16 craneGame_IsCameraOn;
extern s16 craneGame_CameraMode;
extern s16 craneGame_CameraPointNum;
extern s16 craneGame_PathTime;
extern s16 D_80100A64_CraneGame;
extern s16 craneGame_PathWait;
extern s16 craneGame_PathTimeMax;
extern f32 craneGame_CameraCenter[0];
extern f32 craneGame_CameraRot[0];
extern f32 craneGame_CameraZoom;
extern Vec3f craneGame_CameraPosStart;
extern Vec3f craneGame_HomeCenter;
extern Vec3f craneGame_HomeRot;
extern f32 craneGame_HomeZoom;
extern Vec3f craneGame_HomePos;
extern CameraPoint craneGame_CameraPoints[16];
extern f32 craneGame_PathPos2Y;
extern f32 craneGame_PathPos2Z;
extern f32 craneGame_PathCenter2Y;
extern f32 craneGame_PathCenter2Z;

void MgObjTransSet(s32, f32, f32, f32);
void MgObjRotSet(s32, s32, f32, s32);
s32 MgStickSmooth(omObjData *, s16, s16);
void espImageSet(u16, s16);
f32 Hu3DModelMotionMaxTimeGet(s16);
f32 HuAudFXVolSet(s16, s8);
void HuAudFXPitchSet(s16, s16);
f32 *craneGame_WorkCreate(omObjData *obj);
void* craneGame_WorkGet(omObjData* obj);
s16 craneGame_GripGet(f32 x, f32 z, f32 radius, s16 no);
void craneGame_CraneInit(omObjData *obj);
void craneGame_CraneMain(omObjData *obj);
void craneGame_PrizePush(omObjData *pushObj);
void craneGame_PrizeInit(omObjData *obj);
void craneGame_PrizeMain(omObjData* obj);
void craneGame_ScoreMain(omObjData *obj);
void craneGame_ScoreSet(s32 playerNo, s32 coins);
void craneGame_CameraInit(void);
void craneGame_CameraStart(void);
void craneGame_CameraModeSet(s32 mode);
void craneGame_CameraPathStart(s32 wait, s32 time);
void craneGame_CameraPointAdd(f32 x, f32 y, f32 z, f32 radius);
void craneGame_CameraPathMain(void);
void craneGame_CameraMain(void);

#endif
