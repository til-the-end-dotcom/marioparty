#include "common.h"
extern f32 MgJumpSpeed;
extern f32 MgGravity;
extern f32 MgSpeedMax;
extern f32 MgFallTimeMax;
extern f32 hotRopeJump_OldMaxSpeed; // the player settings from before the game
extern f32 hotRopeJump_OldJumpSpeed;
extern f32 hotRopeJump_OldGravity;
extern f32 hotRopeJump_OldFallTimeMax;

#define ROPE_EFFECT_FREE ((Gfx *)-1)
#define ROPE_BUFFER_MAX 3
#define ROPE_LIGHT_MAX 32
#define ROPE_EFFECT_STOP 0x1 // the picture does not change
#define ROPE_EFFECT_KEEP 0x2 // stays at the last picture
#define ROPE_EFFECT_HIDE_END 0x4 // is hidden after the last picture
#define ROPE_EFFECT_FILTER 0x18 // number in hotRopeJump_effectFilters (shares a bit with ROPE_EFFECT_HIDE)
#define ROPE_EFFECT_HIDE 0x10
#define ROPE_EFFECT_ONCE 0x20 // is removed after the last picture
#define ROPE_TILE_MASK(size) \
    ((size) <= 2 ? 1 : (size) <= 4 ? 2 : (size) <= 8 ? 3 : (size) <= 16 ? 4 : (size) <= 32 ? 5 : (size) <= 64 ? 6 : (size) <= 128 ? 7 : (size) <= 256 ? 8 : 9)
#define OM_STAT_NO_PAUSE 0x20 // keeps running during that pause
#define OM_STAT_NO_ALL_PAUSE 0x80 // keeps running during omAllPause
#define OM_OBJ_TAG 31000 // tag of memory that is freed together with the objects
#define rand16() ((rand8() << 8) | rand8())
#define ROPE_SEGMENT_MAX 13
#define ROPE_TORCH_MAX 2
#define ROPE_PLAYER_MAX 4
#define MG_PLAY_GAME 1
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define IS_PAUSED() (omPauseChk() + omAllPauseF != 0)
#define HUSPR_ATTR_XLU 0x1000 // uses the alpha of the picture and of the sprite
#define ROPE_FLOOR_VTX_MAX 768
#define HU3D_ATTR_DISPOFF 0x4 // not drawn

/* a pointer as four bytes */
typedef union PtrBytes {
    struct {
        u32 r : 8;
        u32 g : 8;
        u32 b : 8;
        u32 a : 8;
    } c;
    u32 rgba;
} PtrBytes;

 // sizeof 0x10

typedef struct RopeEffect {
    /* 0x00 */ Gfx *dl;
    /* 0x04 */ HmfData *hmf;
    /* 0x08 */ s8 type;
    /* 0x09 */ char pad09[0x1];
    /* 0x0A */ s16 anim;
    /* 0x0C */ s16 pattern;
    /* 0x0E */ s16 tick;
    /* 0x10 */ u8 flags;
    /* 0x11 */ u8 a;
    /* 0x12 */ u8 r;
    /* 0x13 */ u8 g;
    /* 0x14 */ u8 b;
    /* 0x15 */ char pad15[0x3];
    /* 0x18 */ f32 time;
    /* 0x1C */ f32 speed;
    /* 0x20 */ Vec pos;
    /* OVERLAP */
    /* 0x20 */ Vec scale;
} RopeEffect;

 //sizeof 0x5C

/* the work of a player for this minigame; RopePlayer below is another view of it */
typedef struct RopePlayerWork {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 flags;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ s16 time;
    /* 0x0A */ char unk_0A[0x2];
    /* 0x0C */ s32 unk0C; // only written
    /* 0x10 */ Vec target;
    /* 0x1C */ Vec fallPos;
    /* 0x28 */ Vec scale;
    /* 0x34 */ f32 moveX;
    /* 0x38 */ char unk_38[0x4];
    /* 0x3C */ f32 moveZ;
    /* 0x40 */ s16 work[4][4];
} RopePlayerWork;

 // sizeof 0x110

typedef struct RopeLight {
    /* 0x00 */ s16 active;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 z;
    /* 0x08 */ s32 radius;
    /* 0x0C */ f32 scale; // radius in x divided by radius in z
    /* 0x10 */ s32 radiusSquare;
} RopeLight;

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

 // sizeof 0x24

/// Matrices of a motion, one set for every step frames.
 // sizeof 0x18

typedef struct RopeSegment {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec dir; // to the next flame
    /* 0x18 */ Vec move; // offset of the dust when it brakes
    /* 0x24 */ Vec trail; // follows the flame, bends its tip
    /* 0x30 */ f32 swing; // angle of the rope
    /* 0x34 */ f32 radius; // of its light
    /* 0x38 */ s16 light; // number of its light on the floor
    /* 0x3A */ s16 model;
    /* 0x3C */ s16 frame;
    /* 0x3E */ s16 state; // FLAME_...
    /* 0x40 */ s16 time;
    /* 0x42 */ s16 wait;
    /* 0x44 */ char pad44[0x4];
    /* 0x48 */ Mtx mtx[3];
} RopeSegment;

typedef union RopeMtx {
    Mtx m;
    struct {
        u16 i[4][4];
        u16 f[4][4];
    } part;
} RopeMtx;

/* steps of the torches */
enum {
    TORCH_OFF = 0, /* near view; the camera moves back at the end */
    TORCH_LIGHT_UP = 1,
    TORCH_BURN = 2, /* until the rope turns */
    TORCH_GAME = 3, /* until the rope stops */
    TORCH_ROOM_LIGHT = 4 /* the room gets bright */
};

typedef struct RopePlayer {
    /* 0x00 */ s16 fallen;
    /* 0x02 */ u16 flags;
    /* 0x04 */ char pad04[0x4];
    /* 0x08 */ s16 speed; // on the way to the rope
    /* 0x0A */ s16 miss; // a computer player jumps no more
    /* 0x0C */ s16 jumpMax; // a computer player stops jumping after this many
    /* 0x0E */ char pad0E[0x2];
    /* 0x10 */ Vec target; // place on the rope
    /* 0x1C */ Vec fallPos; // where the rope hit, never read
    /* 0x28 */ char pad28[0xC];
    /* 0x34 */ Vec move; // offset of the dust when it brakes
    /* 0x40 */ s16 state; // ROPE_ENTER_...
    /* 0x42 */ s16 smokeTime;
    /* 0x44 */ char pad44[0x1C];
} RopePlayer;

/* result of hotRopeJump_RopeHitCheck */
enum {
    ROPE_HIT_NONE = 0,
    ROPE_HIT = 1,
    ROPE_HIT_SOON = 2 /* time to jump */
};

// Playback modes of an animation, HuSprAnmModeSet.
enum {
    HUSPR_ANM_STOP,
    HUSPR_ANM_FRAMES, // the frames of an animation in the file
    HUSPR_ANM_LOOP, // all images in turn
    HUSPR_ANM_PINGPONG // all images, forwards and backwards
};

/* what the flames of the rope do */
enum {
    FLAME_HOP = 0, /* the flames hop in a circle around the first one */
    FLAME_JUMP_START = 1,
    FLAME_JUMP = 2, /* they jump to their places */
    FLAME_LINE_UP = 3,
    FLAME_TURN = 4, /* they turn as a rope */
    FLAME_GO_OUT = 5
};

extern RopeEffect *D_80103298;
extern f32 hotRopeJump_CameraZoom;
extern f32 hotRopeJump_CameraZoomTarget;
extern Vec hotRopeJump_CameraRot;
extern Vec hotRopeJump_CameraRotTarget;
extern Vec hotRopeJump_CameraPos;
extern Vec hotRopeJump_CameraPosTarget;
extern s16 hotRopeJump_CameraTimer;
extern s16 hotRopeJump_CameraTime;
extern Gfx *hotRopeJump_EffectDl[ROPE_BUFFER_MAX];
extern Vtx *hotRopeJump_EffectVtx[ROPE_BUFFER_MAX];
extern Gfx *hotRopeJump_EffectModelDl[ROPE_BUFFER_MAX];
extern RopeLight hotRopeJump_Lights[ROPE_LIGHT_MAX];
extern u16 hotRopeJump_LightNum;
extern s32 hotRopeJump_BufferNo; // buffer for the effects in this frame
extern s32 hotRopeJump_EffectMax;
extern HuSprRes *HuSprResTbl[];
extern s16 hotRopeJump_EffectFilters[];
extern RopeSegment *hotRopeJump_Segments; // flames of the rope
extern RopeSegment *hotRopeJump_Torches;
extern s32 hotRopeJump_SmokeAnim;
extern s32 hotRopeJump_EffectModel;
extern void guMtxCatL(Mtx *m, Mtx *n, Mtx *res);
extern Mtx hotRopeJump_EffectMtx[ROPE_BUFFER_MAX][32];
extern void guMtxL2F(float mf[4][4], Mtx *m);
extern s16 hotRopeJump_TorchShadowAnim;
extern s16 hotRopeJump_FlameAnim;
extern Vec hotRopeJump_EndCenter; // camera after that
extern Vec hotRopeJump_EndRot;
extern f32 hotRopeJump_EndZoom;
extern Vec hotRopeJump_StartCenter; // camera while the torches are lit
extern Vec hotRopeJump_StartRot;
extern f32 hotRopeJump_StartZoom;
extern s16 hotRopeJump_ExitState; // -1 at the end, never read
extern s32 hotRopeJump_IsIsland;
extern s32 hotRopeJump_Goal;
extern u16 MgObjNum;
extern omObjData *hotRopeJump_MainObj;
extern s32 hotRopeJump_PlaceOwners[ROPE_PLAYER_MAX];
extern s32 hotRopeJump_Places[ROPE_PLAYER_MAX];
extern f32 hotRopeJump_BillMtx[4][4]; // turns the flames towards the camera
extern void guMtxCatF(float m[4][4], float n[4][4], float r[4][4]);
extern s16 hotRopeJump_IsRopeTurning;
extern s16 hotRopeJump_EndLight; // the light in the middle after the game
extern u8 omAllPauseF;
extern RopePlayer hotRopeJump_Players[ROPE_PLAYER_MAX];
extern f32 hotRopeJump_PlaceZ[];
extern f32 hotRopeJump_RopeSpeed;
extern f32 hotRopeJump_Speed;
extern s32 hotRopeJump_DigitGroup;
extern s32 hotRopeJump_DigitPos[][2];
extern s16 hotRopeJump_RopeShadowAnim;
extern s16 hotRopeJump_RopeFlameAnim;
extern Vtx_t hotRopeJump_RopeVtx[];
extern s16 hotRopeJump_FloorModel;
extern Gfx *hotRopeJump_FloorDl;
extern s16 hotRopeJump_RopeTimer;
extern s16 hotRopeJump_RopeTimes[];
extern s16 hotRopeJump_RopeStep;

void hotRopeJump_EffectDraw(void);
void hotRopeJump_CameraUpdate(omObjData *obj);
void hotRopeJump_CameraMoveFromHere(void);
void hotRopeJump_CameraMoveEnd(void);
void hotRopeJump_EffectAttrSet(s16 no, s32 flags);
void hotRopeJump_EffectReset(s16 no);
s16 hotRopeJump_EffectCreate(s16 anim, u8 flags);
void hotRopeJump_EffectPosSet(s16 no, f32 x, f32 y, f32 z);
void hotRopeJump_EffectScaleSet(s16 no, f32 x, f32 y, f32 z);
void hotRopeJump_EffectColorSet(s16 no, u8 r, u8 g, u8 b, s32 a);
void hotRopeJump_EffectSpeedSet(s16 no, f32 speed);
s32 Hu3DDisplayListModelCreate(s32 attr, void *dl, s32 mode);
void guTranslate(Mtx *m, f32 x, f32 y, f32 z);
void hotRopeJump_EffectGfxBuild(void);
void hotRopeJump_TorchMain(omObjData *obj);
HuSprRes *SprAnimGet(s16 resNo);
s32 hotRopeJump_FlameModelCreate(Vtx_t *vtx, HuSprRes *shadow, HuSprRes *sprite);
s16 hotRopeJump_LightCreate(f32 x, f32 y, f32 z, f32 radius);
void hotRopeJump_CameraSet(f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ);
void hotRopeJump_MainInit(omObjData *obj);
void hotRopeJump_Player1Init(omObjData *obj);
void hotRopeJump_Player2Init(omObjData *obj);
void hotRopeJump_Player3Init(omObjData *obj);
void hotRopeJump_Player4Init(omObjData *obj);
void hotRopeJump_StageCreate(void);
void guTranslateF(f32 mf[4][4], f32 x, f32 y, f32 z);
void hotRopeJump_FlameDraw(RopeSegment *segment, Vtx_t *src, HuSprRes *sprite);
void hotRopeJump_WorkSet(omObjData *obj, void *work);
void MgObjTransSet(omObjData *obj, f32 x, f32 y, f32 z);
void hotRopeJump_TorchInit(omObjData *obj);
void hotRopeJump_RopeInit(omObjData *obj);
void hotRopeJump_EffectInit(u8 count);
void hotRopeJump_RopeMain(omObjData *obj);
int abs(int);
void Hu3DCamDisplayListSet(s16 camIndex, Gfx **dispList);
RopePlayerWork *hotRopeJump_WorkGet(omObjData *obj);
void hotRopeJump_ExitCheck(omObjData *obj);
void hotRopeJump_CameraMoveTo(f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, s16 time);
void hotRopeJump_MtxVecApply(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out);
void hotRopeJump_EffectKill(void);
void hotRopeJump_CameraAdd(f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ);
void hotRopeJump_StageKill(void);
void hotRopeJump_SmokeCreate(f32 x, f32 y, f32 z);
void hotRopeJump_ScreenPosGet(s32 index, Vec *in, f32 *out);
void hotRopeJump_OvlEntry(void);
s32 hotRopeJump_RopeHitCheck(omObjData *obj);
void hotRopeJump_FloorDraw(Gfx **gfx, s32 unused1, s32 unused2);

extern Vtx_t hotRopeJump_TorchVtx[];
extern u8 omAllPauseF;
extern s16 hotRopeJump_TorchTimes[];
extern s16 hotRopeJump_TorchTimer;
extern s16 hotRopeJump_TorchStep;
extern s32 hotRopeJump_SlashGroup; // the sprite between the two numbers
extern Gfx hotRopeJump_FloorSetupDl[];

void hotRopeJump_Cleanup(void);

// The files of a character.
// The work data of a player.
typedef struct PlayerData {
    /* 0x00 */ char unk_00[0x38];
    /* 0x38 */ f32 jumpSpeed;
    /* 0x3C */ f32 angle;
    /* 0x40 */ char unk_40[0x16];
    /* 0x56 */ u8 port;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ char unk_59[0x83];
    /* 0xDC */ s32 unk_DC;
} PlayerData;

extern u16 ContBtn[4];
extern s32 hotRopeJump_State;
extern s16 hotRopeJump_IsEnding;
extern s32 hotRopeJump_LoserNo;
extern u16 hotRopeJump_ComPlayers;
extern f32 hotRopeJump_ZoomStep;
extern omObjData *hotRopeJump_FallenObj;
extern s32 hotRopeJump_IntroTimer;
extern s32 hotRopeJump_JumpCount;
extern s32 hotRopeJump_TurnTime;
extern f32 hotRopeJump_LastSwing;
extern f32 hotRopeJump_IsTurnCounted;
extern s32 hotRopeJump_FinishTimer;
extern s32 hotRopeJump_IsSkipped;
extern s16 hotRopeJump_JumpTimes[4];
extern u16 hotRopeJump_ReadyPlayers;
extern f32 hotRopeJump_SpeedTarget;
extern s16 hotRopeJump_FloorAnim;

void MgPlayerHitFlagSet(s32, u8, s32);
s32 HuSndSeFadeOut(s32);
s32 MgPlayerStateGet(s32);
f32 MgModelMotionEndHide(u8);
s32 MgPlayerEffectPlay(s32, u8, f32, f32, f32, s32, f32);
s32 HuMemCopy(s32, s32, s32);
s32 Hu3DHookFuncCreate(s32, s32, u8);
s32 omVibrate(s16, s16, s16, s16);
void hotRopeJump_PlayerInit(omObjData *obj, s32 playerNo);
void hotRopeJump_Main(omObjData *obj);
void hotRopeJump_PlayerMain(omObjData *obj);
void hotRopeJump_ZoomNeedGet(s32 no, Vec3f *pos, Vec3f *out, f32 rateX, f32 rateY);
void hotRopeJump_SceneLightSet(f32 angle);
void hotRopeJump_StageInit(omObjData *obj);
void hotRopeJump_StageMain(omObjData *obj);
void hotRopeJump_LightPosSet(s16 no, f32 x, f32 y, f32 z);
void hotRopeJump_LightRadiusSet(s16 no, f32 radiusX, f32 radiusZ);
void hotRopeJump_LightOff(s16 no);
s32 hotRopeJump_FloorModelCreate(void);
void hotRopeJump_RopeStart(void);
void hotRopeJump_RopeStop(void);
void hotRopeJump_RopeSpeedSet(f32 speed);
