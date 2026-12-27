#ifndef _TIPSYTOURNEY_H_
#define _TIPSYTOURNEY_H_

#include "common.h"

#define FLOOR_SIZE 5 // a floor has 5 * 5 tiles
#define HU3D_ATTR_DISPOFF 0x4 // not drawn
#define TILE_FLIPPED -1 // the tile has finished its turn
#define OM_OBJ_TAG 31000 // tag of memory that is freed together with the objects
#define OM_STAT_NO_PAUSE 0x20 // keeps running during that pause
#define OM_STAT_NO_ALL_PAUSE 0x80 // keeps running during omAllPause

/* work data of an item */
typedef struct MgItemWork {
    /* 0x00 */ u8 floorFlags[0x21];
    /* 0x21 */ u8 sprites[0x13];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 rotY;
    /* 0x40 */ f32 speed;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 radius;
    /* 0x4C */ char pad4C[0x4];
    /* 0x50 */ u16 flags;
    /* 0x52 */ u8 type;
    /* 0x53 */ u8 floorNo;
    /* 0x54 */ u8 active;
    /* 0x55 */ u8 sprModel;
    /* 0x56 */ s16 no;
    /* 0x58 */ f32 holdSpeedScale;
    /* 0x5C */ s32 timer;
    /* 0x60 */ s32 lifeTime;
    /* 0x64 */ omObjData *holder;
    /* 0x68 */ char pad68[0x4];
} MgItemWork;

/* work data of a minigame object (not a player) */
typedef struct MgObjWork {
    /* 0x00 */ char pad00[0x4];
    /* 0x04 */ u8 type;
    /* 0x05 */ u8 no;
    /* 0x06 */ char pad06[0x2];
    /* 0x08 */ u16 flags;
    /* 0x0C */ f32 tiltScale;
    /* 0x10 */ f32 topY;
    /* 0x14 */ char pad14[0x18];
} MgObjWork;

typedef struct UnkSphere {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 radius;
} UnkSphere;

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

/* face of a model */
typedef struct FloorTile {
    /* 0x00 */ u8 vtxNum;
    /* 0x02 */ s16 vtxNo[4];
    /* 0x0C */ Vec center;
} FloorTile;

 // size: 0x18

typedef struct CpuStick {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} CpuStick;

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

// Flags of GW_PLAYER.
enum PlayerFlags {
    PLAYER_IS_CPU = 1,
    PLAYER_UNK_04 = 4 // an event changes the size of the player's model on the board
};

extern s16 tipsyTourney_BackgroundSpr;
extern s16 tipsyTourney_TileTurn[4][FLOOR_SIZE][FLOOR_SIZE];
extern f32 tipsyTourney_ShellSlide;
extern f32 tipsyTourney_TiltStepX;
extern f32 tipsyTourney_TiltStepZ;
extern u8 omAllPauseF;
extern omObjData *MgFloorObjs[];
extern f32 MgFloorPushX;
extern f32 MgFloorPushZ;
extern Vec tipsyTourney_ShellRot[4];
extern s16 tipsyTourney_TileFaces[4][FLOOR_SIZE][FLOOR_SIZE]; // face of the model for each tile
extern Vec CenterM[];
extern Vec CRotM[];
extern f32 CZoomM[];
extern Vec tipsyTourney_ShellNormal[4];
extern f32 tipsyTourney_ShellSpin[4];
extern f32 tipsyTourney_FloorInvMtx[4][4];
extern f32 tipsyTourney_FloorMtx[4][4];
extern f32 tipsyTourney_ComTurns[4];
extern s8 ContStkY[];
extern Vec tipsyTourney_ShellPos[4];
extern s16 tipsyTourney_ComPauses[4];
extern CpuStick tipsyTourney_ComSticks[4];
extern u16 tipsyTourney_ComWaits[4];
extern f32 tipsyTourney_ComForce[4];
extern u16 ContBtn[];
extern s8 tipsyTourney_Winner;
extern u16 MgObjNum;
extern omObjData *MgObjs[];
extern Gfx tipsyTourney_BackgroundDl[];
extern s32 tipsyTourney_IntroTime;
extern s32 tipsyTourney_TimeLeft;
extern s32 tipsyTourney_ResultTime;
extern s16 tipsyTourney_EndTime;
extern s32 tipsyTourney_ExitTime;
extern f32 MgSpeedStop;
extern f32 MgFallTimeMax;
extern f32 MgAccelDiv;

void tipsyTourney_BackgroundDraw(omObjData *obj);
void tipsyTourney_ShellMove(omObjData *obj);
void tipsyTourney_TileFlipStart(omObjData *obj);
void tipsyTourney_WinnerCheck(omObjData *obj);
f32 tipsyTourney_TiltStepXGet(omObjData *obj);
f32 tipsyTourney_TiltStepZGet(omObjData *obj);
void tipsyTourney_FloorTilt(omObjData *obj, f32 x, f32 z);
void tipsyTourney_TileFlipMain(omObjData *obj);
void tipsyTourney_PlayerPush(UnkSphere *sphere);
s8 MgPlayerWallCheck(omObjData *obj, UnkSphere *sphere, f32 speed);
f32 MgFloorHeightGet(omObjData *obj, f32 x, f32 y, f32 z, Vec *normal);
void MgPlayerPushAdd(f32 dx, f32 dz, f32 dist);
void MgPlayerStumble(omObjData *obj, f32 x, f32 z);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
void MgObjMtxInvGet(f32 (*mtx)[4], f32 (*inv)[4], Vec *pos, omObjData *obj);
void tipsyTourney_ShellMain(omObjData *obj);
void tipsyTourney_GameMain(omObjData *obj);
f32 tipsyTourney_ShellGroundGet(omObjData *obj, f32 x, f32 y, f32 z, Vec *normal);
f32 HuAngleWrap(f32 angle);
void Hu3DShadowConform(s16 modelId, Vec *normal);
void tipsyTourney_ShellTilt(omObjData *obj, Vec *normal);
s32 tipsyTourney_EdgeDoneCheck(s32 no);
s32 HuVecNormalizeCheck(Vec *v);
s32 tipsyTourney_RingDoneCheck(s32 no);
s32 tipsyTourney_RingLeftGet(s32 no);
void tipsyTourney_ShellInit(omObjData *obj, s32 file, f32 scale, f32 rotY, f32 x, f32 y, f32 z, s32 no);
void MgPlayerHitFlagSet(omObjData *obj, u8 index, s8 value);
void tipsyTourney_FloorMain(omObjData *obj);
void tipsyTourney_TileFaceFind(s16 model, s32 no);
HuSprite *HuSprGet(s16 group, s16 member);
void HuGfxLoadTile(Gfx **gdl, void *timg, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);
void tipsyTourney_MessageMain(omObjData *obj, u8 state, u32 time);
void tipsyTourney_TimerShow(void);
void tipsyTourney_TileFlipAll(void);
void tipsyTourney_FloorHide(void);
void tipsyTourney_ExitAfterFade(omObjData *obj);
void tipsyTourney_ComMain(omObjData *obj);
void omCameraInitMulti(s32 count);
void tipsyTourney_StageInit(omObjData *obj);
void tipsyTourney_Floor1Init(omObjData *obj);
void tipsyTourney_Floor2Init(omObjData *obj);
void tipsyTourney_Floor3Init(omObjData *obj);
void tipsyTourney_Floor4Init(omObjData *obj);
void tipsyTourney_Shell1Init(omObjData *obj);
void tipsyTourney_Shell2Init(omObjData *obj);
void tipsyTourney_Shell3Init(omObjData *obj);
void tipsyTourney_Shell4Init(omObjData *obj);
void tipsyTourney_Player1Init(omObjData *obj);
void tipsyTourney_Player2Init(omObjData *obj);
void tipsyTourney_Player3Init(omObjData *obj);
void tipsyTourney_Player4Init(omObjData *obj);
void tipsyTourney_BackgroundInit(omObjData *obj);
void omOutViewMulti(omObjData *object);
s32 tipsyTourney_ShellPush(omObjData *obj, omObjData *shell);
void tipsyTourney_PlayerMain(omObjData *obj);
void tipsyTourney_OvlEntry(void);


// MgPlayerData as PlayerInit uses it.
typedef struct PlayerInitWork {
    /* 0x00 */ char unk_00[0x38];
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk_44[0xF];
    /* 0x53 */ s8 floorNo;
    /* 0x54 */ char unk_54[0x2];
    /* 0x56 */ s8 padNo;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ char unk_59[0x83];
    /* 0xDC */ s32 hitFunc;
} PlayerInitWork;

void tipsyTourney_PlayerInit(omObjData *obj, s32 dir, s32 file, s32 subFile, s32 player, f32 x, f32 y, f32 z);
void tipsyTourney_TileMeshSet(s16 model, s32 no);

#endif
