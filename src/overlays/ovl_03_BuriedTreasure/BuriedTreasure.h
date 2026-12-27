#include "common.h"

typedef struct DigOffset {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} DigOffset; //sizeof 4

typedef struct DigPlace {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} DigPlace; //sizeof 4

typedef struct DigPlayerPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} DigPlayerPos; //sizeof 6

// One picture of a sprite file.
typedef struct DigBmp {
    /* 0x00 */ u8* data;
    /* 0x04 */ u16 w;
    /* 0x06 */ char unk_06[2];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
} DigBmp; //sizeof 0xC

typedef struct DigSprite {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 type;
    /* 0x04 */ s16 spr;
    /* 0x06 */ s16 param;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 y;
    /* 0x10 */ s16 timer;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
} DigSprite; //sizeof 0x20

// The treasure or an arrow.
typedef struct DigTreasure {
    /* 0x00 */ u16* sprIds;
    /* 0x04 */ u16 sprNum; // number of sprites
    /* 0x06 */ s16 modelNo;
    /* 0x08 */ s8 kind;
    /* 0x09 */ s8 unk_09;
    /* 0x0A */ u8 state;
    /* 0x0B */ char unk_0B[1];
    /* 0x0C */ s16 x;
    /* 0x0E */ s16 y;
    /* 0x10 */ u16 size;
    /* 0x12 */ u16 openNum;
    /* 0x14 */ f32 dist;
    /* 0x18 */ f32 angle;
    /* 0x1C */ omObjData* finder;
    /* 0x20 */ omObjData* obj;
    /* 0x24 */ u8 shownNum;
    /* 0x25 */ u8 leftNum;
    /* 0x26 */ char unk_26[2];
} DigTreasure; //sizeof 0x28

// The work data of a player.
typedef struct DigPlayer {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 flags;
    /* 0x04 */ s16 radiusX;
    /* 0x06 */ s16 radiusY;
    /* 0x08 */ s16 step;
    /* 0x0A */ s16 no;
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 z;
    /* 0x18 */ f32 oldX;
    /* 0x1C */ f32 oldY;
    /* 0x20 */ f32 oldZ;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 dirtAngle;
    /* 0x30 */ char unk_30[0xC];
    /* 0x3C */ s16 startTimer;
    /* 0x3E */ s16 goalAngle;
    /* 0x40 */ s16 playerNo;
    /* 0x42 */ s16 unk_42;
    /* 0x44 */ s16 goalX;
    /* 0x46 */ s16 goalY;
    /* 0x48 */ s16 comTimer;
    /* 0x4A */ s16 treasureNo;
    /* 0x4C */ s16 digTimer;
    /* 0x4E */ s16 hitTimer;
    /* 0x50 */ s16 digPower;
    /* 0x52 */ s16 unk_52;
    /* 0x54 */ s16 vibrateTimer;
    /* 0x56 */ s16 lastBtn;
    /* 0x58 */ s16 unk_58;
    /* 0x5A */ s16 dirtColor;
} DigPlayer; //sizeof 0x5C

// A sprite file.
typedef struct DigAnim {
    /* 0x00 */ DigBmp* bmp;
    /* 0x04 */ char unk_04[0xC];
    /* 0x10 */ u16 bmpNum;
} DigAnim; //sizeof unknown

void buriedTreasure_GameInit(omObjData*);
void buriedTreasure_ExitCheck(void);
void buriedTreasure_TimerInit(omObjData*);
void buriedTreasure_TimerMain(omObjData*);
void buriedTreasure_PlayerInit(omObjData*);
void buriedTreasure_IconSprMain(s16);
void buriedTreasure_DirtSprMain(s16);
void buriedTreasure_HitSprMain(s16);
s32 buriedTreasure_ComMain(omObjData*);
void buriedTreasure_CameraInit(void);
DigPlayer* buriedTreasure_PlayerWorkCreate(omObjData*);
void buriedTreasure_PlayerWorkKill(void);
DigPlayer* buriedTreasure_PlayerWorkGet(omObjData*);
u32 buriedTreasure_RandGet(void);
void buriedTreasure_MtxInverse(Matrix4f);
void buriedTreasure_WorldPosGet(f32, f32, f32, Vec3f*);
void buriedTreasure_PosLimit(s16, f32*, f32*, f32*);
s16 buriedTreasure_GroundCollide(f32*, f32*, s16);
void buriedTreasure_SpriteInit(void);
u16 buriedTreasure_GroundDig(f32, f32, s16, void*, s16*);
s16 buriedTreasure_SpriteCreate(s16, f32, f32, s16);
void buriedTreasure_SpriteKill(s16);
void buriedTreasure_SpriteMain(void);
void buriedTreasure_TreasureCreate(void);
void buriedTreasure_TreasureInit(omObjData*);
void buriedTreasure_TreasureMain(void);
void buriedTreasure_TreasurePlace(void);
s16 buriedTreasure_PlaceCheck(u16, u16);
s16 buriedTreasure_TreasureFindCheck(void);
void buriedTreasure_CoinSprMain(s16);
void buriedTreasure_ArrowSprMain(s16);
u16 buriedTreasure_RandModGet(u16);
void buriedTreasure_RandInit(u16);
void buriedTreasure_TreasureKill(void);

void guMtxCatF(Matrix4f, Matrix4f, Matrix4f);
void guMtxL2F(Matrix4f, Mtx*);
void guTranslateF(Matrix4f, f32, f32, f32);
u32 MgStickSmooth(omObjData*, s8, s8);
void MgPlayerStateGet(omObjData*);
void Hu3DDisplayListModelCreate(s32, void*, s32);
void HuAudFXPitchSet(s16, s16);
void omVibrate(s16, s32, s32, s32);
void HuSprAnmSpeedSet(s16, s32, f32);
s32 HuSprAnmFlagsGet(s16, s16);
f64 fmod(f64, f64);

extern DigAnim* HuSprResTbl[];
extern s16 ContBtn[];
extern s8 ContStkY[];
extern omObjData* MgPlayerObjs[];
extern s16 buriedTreasure_IsMesEnd;
extern s16 buriedTreasure_MesEndTimer;
extern s16 buriedTreasure_PlayerOrder[];
extern DigPlayerPos buriedTreasure_PlayerPosTbl[];
extern f32 buriedTreasure_PlayerRotTbl[4];
extern u16 buriedTreasure_RimMask[];
extern u8 buriedTreasure_HoleMask[];
extern u8 buriedTreasure_PointMasks[];
extern s8 buriedTreasure_PointMasks2[];
extern DigOffset buriedTreasure_CheckOffsets[];
extern u32 buriedTreasure_RandSeed; //rng sub seed
extern s16 buriedTreasure_PlaceNum;
extern s16 buriedTreasure_GameStep; // step in GameMain
extern s16 buriedTreasure_GameTimer;
extern s16 buriedTreasure_IsPadStopped; // 1 before the start and after the end: the players do not listen to the pad
extern s16 buriedTreasure_EndState; // 1: the treasure was found, 2: the game is over, -1: leave the overlay
extern s16 buriedTreasure_TimeLeft; // in frames
extern s16 buriedTreasure_IsIsland; // played in the Minigame Island, there is no winner scene
extern s16 buriedTreasure_PlayerNo; // the player who is created
extern omObjData* buriedTreasure_TimerObj;
extern s16 buriedTreasure_Winner; // -1: none
extern s16 buriedTreasure_BackSprites[1];
extern DigPlace buriedTreasure_Places[]; // the places of the treasure and the arrows
extern omObjData* buriedTreasure_TreasureMainObj;
extern omObjData* buriedTreasure_TreasureObj; // the models of the chest
extern DigTreasure buriedTreasure_Arrows[2];
extern u16 buriedTreasure_TreasureAnims[];
extern s16 buriedTreasure_SparkleAnim; // the last one of TreasureAnims
extern Matrix4f buriedTreasure_ViewMtx;
extern s32 buriedTreasure_DigCounts[16]; // how much was dug in each of the 16 areas of the ground
extern s16 buriedTreasure_PlayerWorkNum;
extern omObjData* buriedTreasure_GameObj;
extern Matrix4f buriedTreasure_ViewMtxInv;
extern DigPlayer* buriedTreasure_PlayerWorks[4];
extern s16 buriedTreasure_Anims[6]; // length >= 6
extern DigSprite buriedTreasure_Sprites[32];
extern DigTreasure buriedTreasure_Treasures[1];
extern Gfx* buriedTreasure_GroundDl;
extern s16 buriedTreasure_Finder; // the player who found the treasure, -1: none
extern f32 buriedTreasure_FovTan; // tangent of half the angle of view

// The part of the shared player data that PlayerMain uses.
typedef struct DigPlayerWork {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk_44[0xC];
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s8 unk_52;
    /* 0x53 */ char unk_53[0x3];
    /* 0x56 */ s8 port;
    /* 0x57 */ char unk_57[0x69];
    /* 0xC0 */ s16 unk_C0;
    /* 0xC2 */ char unk_C2[0x16];
    /* 0xD8 */ s32 unk_D8;
} DigPlayerWork;

void buriedTreasure_GameMain(void);
void buriedTreasure_PlayerMain(omObjData *obj);
void buriedTreasure_ScreenPosGet(f32* pos, f32* screenPos);
void buriedTreasure_PlayerCollide(DigPlayer *work);
s16 buriedTreasure_GroundPush(f32* x, f32* y, s16 radius);
void buriedTreasure_TreasureUpdate(void);
