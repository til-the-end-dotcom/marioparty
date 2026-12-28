#ifndef BOXMOUNTAINMAYHEM_H
#define BOXMOUNTAINMAYHEM_H

#include "common.h"

typedef struct StackRow {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ char unk_04[0xC];
} StackRow;

// The files of a character.
typedef struct CoinType {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ u8 type;
} CoinType;

typedef struct StackPlace {
    /* 0x00 */ u8 x;
    /* 0x01 */ u8 z;
} StackPlace;

typedef struct StartPlace {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
} StartPlace;

typedef struct EffectModel {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
} EffectModel;

// Data of a Whomp Block.
typedef struct WhompData {
    /* 0x00 */ f32 velY;
    /* 0x04 */ f32 gravity;
    /* 0x08 */ f32 velX;
    /* 0x0C */ f32 velZ;
    /* 0x10 */ f32 targetX;
    /* 0x14 */ f32 targetZ;
    /* 0x18 */ omObjData *player;
    /* 0x1C */ f32 offsetX;
    /* 0x20 */ f32 offsetY;
    /* 0x24 */ f32 offsetZ;
    /* 0x28 */ f32 explodeProgress;
    /* 0x2C */ f32 explodeScale;
} WhompData;

typedef struct WhompWork {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ f32 height;
    /* 0x38 */ char unk_38[0x4];
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 radius;
    /* 0x4C */ char unk_4C[0x4];
    /* 0x50 */ s16 stateFlags;
    /* 0x52 */ char unk_52[0x2];
    /* 0x54 */ u8 state;
    /* 0x55 */ char unk_55[0x7];
    /* 0x5C */ s32 timer;
    /* 0x60 */ s32 resetTimer;
    /* 0x64 */ char unk_64[0x4];
    /* 0x68 */ WhompData *whomp;
} WhompWork;

typedef struct CoinInitData {
    /* 0x00 */ f32 velY;
    /* 0x04 */ f32 gravity;
} CoinInitData;

// Data of a player that only this minigame has.
typedef struct PlayerData {
    /* 0x00 */ f32 coinHeight;
    /* 0x04 */ s16 padNo;
    /* 0x06 */ s16 prevButton;
    /* 0x08 */ s16 aim;
    /* 0x0A */ char unk_0A[0x2];
    /* 0x0C */ s16 level;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 coinStep;
    /* 0x12 */ s16 coinTimer;
} PlayerData;

// MgPlayerData of a player, or the work data of a coin.
typedef struct GameWork {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ char unk_04[0x64];
    /* 0x68 */ CoinInitData *coin;
    /* 0x6C */ char unk_6C[0x78];
    /* 0xE4 */ s8 unk_E4;
} GameWork;

typedef struct CoinData {
    /* 0x00 */ f32 velY;
    /* 0x04 */ f32 gravity;
} CoinData;

typedef struct CoinWork {
    /* 0x00 */ char unk_00[0x38];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk_44[0x10];
    /* 0x54 */ s8 isActive;
    /* 0x55 */ char unk_55[0x7];
    /* 0x5C */ s32 wallTimer;
    /* 0x60 */ s32 isHidden;
    /* 0x64 */ char unk_64[0x4];
    /* 0x68 */ CoinData *coin;
} CoinWork;

typedef struct BoxHalf {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
} BoxHalf;

typedef struct StackWork {
    /* 0x00 */ char unk_00[0x28];
    /* 0x28 */ BoxHalf *box;
} StackWork;

typedef struct BoxHalf2 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
} BoxHalf2;

typedef struct StackHitWork {
    /* 0x00 */ char unk_00[0x28];
    /* 0x28 */ BoxHalf2 *box;
} StackHitWork;

typedef struct PlacePos {
    /* 0x00 */ f32 x;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ f32 z;
} PlacePos;

typedef struct FromPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ f32 z;
} FromPos;

typedef struct ToPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ f32 z;
} ToPos;

// The picture of a breaking box, and the object of the stage, which has a name of its own too.
typedef struct StageData {
    /* 0x00 */ s16 breakAnim;
    /* 0x02 */ u8 pad_02[0x4E];
    /* 0x50 */ omObjData *obj;
} StageData;

// The boxes of one place, from below.
typedef struct {
    /* 0x00 */ u8 cnt;
    /* 0x01 */ u8 item[4];
} Pile;

typedef struct CameraNeighbor {
    /* 0x00 */ u8 x;
    /* 0x01 */ u8 z;
} CameraNeighbor;

// The boxes of a stack.
typedef struct {
    /* 0x00 */ f32 ofs[4];
    /* 0x10 */ s16 spr[4];
    /* 0x18 */ s16 time[4];
    /* 0x20 */ u8 item[4];
    /* 0x24 */ u8 life[4];
} BoxWork;

// MgObjWork with the box that stops players.
typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 flag;
    /* 0x02 */ char unk_02[0xE];
    /* 0x10 */ f32 top;
    /* 0x14 */ f32 bottom;
    /* 0x18 */ f32 x0;
    /* 0x1C */ f32 z0;
    /* 0x20 */ f32 x1;
    /* 0x24 */ f32 z1;
} FloorWork;

extern f32 MgAccelDiv;
extern u8 omOvlChangeF;
extern omObjData *MgObjs[16];
extern u16 ContBtn[4];
extern s16 MgObjNum;
extern omObjData *MgFloorObjs[33];
extern s8 ContStkY[4];
extern u8 omAllPauseF;
extern u16 boxMountainMayhem_IsLeaving;
extern s32 boxMountainMayhem_LastHit;
extern u8 boxMountainMayhem_BoxMoveChance[16];
extern StartPlace boxMountainMayhem_StartPos[4];
extern u8 boxMountainMayhem_ComMissTbl[16];
extern f32 boxMountainMayhem_CameraDistTbl;
extern u16 boxMountainMayhem_Phase; // 0: start, 1: play, 2: end
extern u16 boxMountainMayhem_IntroStep;
extern u16 boxMountainMayhem_EndStep;
extern u16 boxMountainMayhem_TimeLeft;
extern u16 boxMountainMayhem_SecondTimer;
extern u16 boxMountainMayhem_EndTimer;
extern s32 boxMountainMayhem_WaitTimer;
extern s16 boxMountainMayhem_TimerMes;
extern s16 boxMountainMayhem_WhompModel;
extern s32 boxMountainMayhem_CoinCreateNo;
extern CoinType boxMountainMayhem_CoinTypes[12]; // 3: coin, 6: coin bag
extern s16 boxMountainMayhem_Unused; // only cleared
// the boxes of each place: 1: a coin, 2: a Whomp Block, 3: a Whomp Block with three coins
extern Pile boxMountainMayhem_Piles[4][4];
extern StackPlace boxMountainMayhem_StackPlaces[16];
extern s16 boxMountainMayhem_BoxModel;
extern s32 boxMountainMayhem_StackNum;
extern s32 boxMountainMayhem_StackCreateNo;
extern s16 boxMountainMayhem_PlayerCreateNo;
extern EffectModel boxMountainMayhem_EffectModels;
extern f32 boxMountainMayhem_CameraZoom;
extern omObjData *boxMountainMayhem_WhompObjs[4];
extern StageData boxMountainMayhem_Stage;
extern StackRow boxMountainMayhem_StackObjs[0];
extern s16 boxMountainMayhem_CoinSprite[1];
extern s16 boxMountainMayhem_StarSprite[1];
extern u8 boxMountainMayhem_BagSprite[4];
extern omObjData *boxMountainMayhem_StageObj;
extern s16 boxMountainMayhem_ShadowModel;
extern omObjData *boxMountainMayhem_CoinObjs[12];
extern omObjData *boxMountainMayhem_PlayerObjs[4];
extern s16 boxMountainMayhem_CoinUsedNum;
extern f32 boxMountainMayhem_CameraNeighborDist[6];

extern CameraNeighbor boxMountainMayhem_CameraNeighbors[6];

void MgPlayerHitFlagSet(s32, u8, s32);
void MgPlayerModelDispSet(s32, u8, u8);
void MgObjTransSet(s32, f32, f32, f32);
s32 MgPlayerMotionCheck(s32, u16);
s32 HmfSprModelLink(s16, u8);
void HmfSprAttrChange(s16, u8, u8);
s32 HmfSprFrameSet(s16, s32);
f32 Hu3DMotionTimeGet(s16);
f32 Hu3DMotionShiftTimeGet(s16);
f32 HuAngleWrap(f32);
s32 omVibrate(s16, s16, s16, s16);
s32 SprPos3DSet(s32, s32, s16, f32, f32, f32);
void HuSprAnmSpeedSet(s32, s32, f32);
void boxMountainMayhem_GameInit(omObjData *obj);
void boxMountainMayhem_GameMain(omObjData *obj);
void boxMountainMayhem_IntroMain(void);
void boxMountainMayhem_EndMain(void);
void boxMountainMayhem_ExitMain(void);
void boxMountainMayhem_WhompCreate(void);
void boxMountainMayhem_WhompInit(omObjData *obj);
void boxMountainMayhem_WhompMove(omObjData *obj, WhompWork *work, WhompData *whomp);
void boxMountainMayhem_CoinDrop(f32 x, f32 y, f32 z, s32 num);
void boxMountainMayhem_WhompJumpSet(omObjData *obj);
void boxMountainMayhem_WhompMain(omObjData *obj);
void boxMountainMayhem_WhompStart(Vec3f *pos, omObjData *obj, s32 coinNum);
void boxMountainMayhem_CoinCreate(void);
void boxMountainMayhem_CoinInit(omObjData *obj);
void boxMountainMayhem_CoinStart(omObjData *obj, Vec3f *pos, f32 angle);
s32 boxMountainMayhem_NearestCoinGet(Vec3f *pos, Vec3f *coinPos, f32 *minDist);
s32 boxMountainMayhem_CoinLeftGet(void);
f32 boxMountainMayhem_StackHitCheck(omObjData *obj, Vec *pos, f32 radius, s32 *flags);
void boxMountainMayhem_CoinMain(omObjData *obj);
void boxMountainMayhem_StageCreate(void);
void boxMountainMayhem_StageInit(omObjData *obj);
void boxMountainMayhem_StackMain(omObjData *obj);
void boxMountainMayhem_StackInit(omObjData *obj);
void boxMountainMayhem_BoxPlace(u8 x, u8 z, u8 count);
void boxMountainMayhem_StackCreate(void);
void boxMountainMayhem_BoxBreak(omObjData *obj, s32 x, s32 y, s32 z, Vec *hitPos, omObjData *player);
s32 boxMountainMayhem_PlayerBoxHit(omObjData *obj);
s32 boxMountainMayhem_BoxNumGet(void);
s32 boxMountainMayhem_NearestStackGet(PlacePos *pos, Vec3f *stackPos, f32 *minDist);
void boxMountainMayhem_PlayerCreate(void);
void boxMountainMayhem_PlayerInit(omObjData *obj);
s32 boxMountainMayhem_ModelAttrGet(s16 modelId, s32 mask);
void boxMountainMayhem_CoinGetMain(omObjData *obj, GameWork *work, PlayerData *player);
void boxMountainMayhem_PlayerMain(omObjData *obj);
void boxMountainMayhem_CoinGetStart(omObjData *obj);
f32 boxMountainMayhem_AngleGet(FromPos *from, ToPos *to);
f32 boxMountainMayhem_ComBoxAttack(GameWork *work, FromPos *pos, ToPos *stackPos, f32 dist, u16 *button);
void boxMountainMayhem_ComMain(omObjData *obj);
void boxMountainMayhem_CameraInit(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z);
f32 boxMountainMayhem_CameraDistAngleGet(f32 dist);
f32 boxMountainMayhem_CameraStackAngleGet(void);
void boxMountainMayhem_CameraPosSet(void);
void boxMountainMayhem_CameraMain(void);
u32 boxMountainMayhem_Random(void);
void boxMountainMayhem_StickRotate(s8 padNo);
void boxMountainMayhem_SpriteModelAdd(omObjData *obj, s32 file, u16 attr1, u8 attr2, s16 modelNo, s16 *loaded);

#endif
