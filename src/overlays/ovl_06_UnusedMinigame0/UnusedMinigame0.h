#ifndef _UNUSEDMINIGAME0_H_
#define _UNUSEDMINIGAME0_H_

#include "common.h"

#define rand16() ((rand8() << 8) | rand8())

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

/* work data that the crane and the things in the pile have in common */
typedef struct CraneObjWork {
    /* 0x00 */ s16 isInit;
    /* 0x02 */ u16 flags;
    /* 0x04 */ s16 unk04[2];
    /* 0x08 */ s16 state;
    /* 0x0C */ omObjData *obj;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec unk1C;
    /* 0x28 */ Vec unk28;
    /* 0x34 */ char unk34[0xC];
    /* 0x40 */ s16 unk40[4];
    /* 0x48 */ s16 unk48[4];
    /* 0x50 */ s16 unk50[4];
    /* 0x58 */ s16 unk58[4];
} CraneObjWork;

// The area of a camera: only what is inside is drawn.
typedef struct {
    /* 0x00 */ f32 rot;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 fov;
    /* 0x10 */ f32 len;
    /* 0x14 */ f32 dist;
} HmfGridCone;

extern s16 unusedMinigame0_WorkNum;
extern CraneObjWork *unusedMinigame0_Works[];
extern s16 unusedMinigame0_TimeLeft;
extern HmfGridCone omOutViewDataSingle;

void unusedMinigame0_WorkKill(void);
SlotCarSign *unusedMinigame0_WorkPtrGet(omObjData *obj);
u32 unusedMinigame0_Rand(void);
void unusedMinigame0_CameraSet(f32 zoom, f32 centerX, f32 centerY, f32 centerZ, f32 angleX, f32 angleY, f32 angleZ);
void unusedMinigame0_TimerInit(omObjData *obj);
void unusedMinigame0_OutView(omObjData *obj);
void unusedMinigame0_Exit(omObjData *obj);
CraneObjWork *unusedMinigame0_WorkCreate(omObjData *obj);
void unusedMinigame0_CircleHitFix(f32 *x, f32 *y, f32 radius, Vec2f *hit, s16 hitNum);

extern s16 unusedMinigame0_Result; // 1: found a door or the chest, -1: leave

// How a character comes in.
typedef struct EnterMotion {
    /* 0x00 */ u16 motion;
    /* 0x02 */ u16 time;
} EnterMotion;

// Another view of Vtx.
typedef struct DropVtx {
    /* 0x00 */ s16 x;
    /* 0x02 */ char unk_02[0x2];
    /* 0x04 */ s16 z;
    /* 0x06 */ char unk_06[0x2];
    /* 0x08 */ s32 tc;
    /* 0x0C */ s32 color;
} DropVtx;

// Memory for the display list of the drops; the fields are not used.
typedef struct DropDl {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ DropVtx *unk_04;
} DropDl;

// Memory for the display list of the blocks; the fields are not used.
typedef struct BlockDl {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ DropVtx *unk_04;
} BlockDl;

// A number of 32 bits in two halves.
typedef struct ModelNo {
    /* 0x00 */ s16 high;
    /* 0x02 */ s16 low;
} ModelNo;

// Place of a coin at a door, divided by 10.
typedef struct CoinPoint {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 z;
    /* 0x04 */ s16 angle;
} CoinPoint;

// The files of a character.
// Another view of Drop.
typedef struct DropView {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s32 state;
    /* 0x0C */ char unk_0C[0x4];
    /* 0x10 */ s32 time;
} DropView;

// A colored block.
typedef struct Block {
    /* 0x00 */ DropView *drop;
    /* 0x04 */ s32 gridX;
    /* 0x08 */ s32 gridZ;
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 z;
    /* 0x14 */ s16 color;
    /* 0x16 */ char unk_16[0x1];
    /* 0x17 */ u8 colorLow;
    /* 0x18 */ s32 shape;
    /* 0x1C */ s32 turn;
    /* 0x20 */ u8 joinFlags;
    /* 0x21 */ char unk_21[0x3];
    /* 0x24 */ s32 shakeFlags;
    /* 0x28 */ s32 shade;
    /* 0x2C */ struct Block *parent;
    /* 0x30 */ s32 state; // 1: vanishes, 2: gone
    /* 0x34 */ s32 isChecked;
    /* 0x38 */ s32 moveTime;
    /* 0x3C */ f32 moveX;
    /* 0x40 */ f32 moveZ;
} Block;

// A block that the computer player hits.
typedef struct ComHit {
    /* 0x00 */ u8 x;
    /* 0x01 */ u8 z;
} ComHit;

// Direction out of a door.
typedef struct DoorDir {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
} DoorDir;

// Place in front of a door, divided by 10.
typedef struct ExitPoint {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
} ExitPoint;

// The two places of the field in front of a door.
typedef struct DoorCell {
    /* 0x00 */ s16 x0;
    /* 0x02 */ s16 z0;
    /* 0x04 */ s16 x1;
    /* 0x06 */ s16 z1;
} DoorCell;

// Place of a door in the wall, divided by 10.
typedef struct DoorPoint {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
} DoorPoint;

// Goal of the computer player, divided by 10.
typedef struct ComExitPoint {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
} ComExitPoint;

// Shape of a block and how often it is turned by 90 degrees.
typedef struct ShapeTurn {
    /* 0x00 */ s32 shape;
    /* 0x04 */ s32 turn;
} ShapeTurn;

// The effect of a vanished block.
typedef struct VanishEffect {
    /* 0x00 */ s32 isOn;
    /* 0x04 */ s32 color;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 time;
} VanishEffect;

// The cells, from four bytes before the first one.
typedef struct CellView {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 cells;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ char unk_0C[0x54];
} CellView;

// A drop that turns into a block.
typedef struct Drop {
    /* 0x00 */ s32 no;
    /* 0x04 */ s32 kind;
    /* 0x08 */ s32 state;
    /* 0x0C */ s32 wait;
    /* 0x10 */ s32 time;
    /* 0x14 */ f32 startX;
    /* 0x18 */ f32 startZ;
    /* 0x1C */ f32 x;
    /* 0x20 */ f32 z;
    /* 0x24 */ f32 y;
    /* 0x28 */ f32 speed;
    /* 0x2C */ f32 velX;
    /* 0x30 */ f32 velZ;
    /* 0x34 */ f32 goalAngle;
    /* 0x38 */ f32 angle;
    /* 0x3C */ f32 turnSpeed;
} Drop;

// The vertices of a shape: as it is, and pushed to a side or a corner for each of three frames.
typedef struct BlockShape {
    /* 0x00 */ Vtx *base;
    /* 0x04 */ Vtx *unk_04[11];
    /* 0x30 */ Vtx *side[4][3];
    /* 0x60 */ Vtx *corner[4][3];
} BlockShape;

// The matrices of the blocks for one frame.
typedef struct BlockMtxBuf {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ char unk_01[0xBFF];
} BlockMtxBuf;

// The matrices of the drops for one frame.
typedef struct DropMtxBuf {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ char unk_01[0x3F];
    /* 0x40 */ u8 unk_40;
    /* 0x41 */ char unk_41[0x3F];
    /* 0x80 */ u8 unk_80;
    /* 0x81 */ char unk_81[0x3F];
    /* 0xC0 */ u8 unk_C0;
    /* 0xC1 */ char unk_C1[0x3F];
    /* 0x100 */ u8 unk_100;
    /* 0x101 */ char unk_101[0xAFF];
} DropMtxBuf;

// A hit in the tree of the computer player.
typedef struct ComNode {
    /* 0x00 */ s8 blockNum;
    /* 0x01 */ u8 map;
    /* 0x02 */ char unk_02[0x32];
    /* 0x34 */ struct ComNode *parent;
    /* 0x38 */ s16 childNum;
    /* 0x3A */ s8 hitX;
    /* 0x3B */ s8 hitZ;
} ComNode;

// An end of the tree of the computer player.
typedef struct ComLeaf {
    /* 0x00 */ ComNode *node;
    /* 0x04 */ s8 unk_04;
} ComLeaf;

// Another view of MgPlayerData.
typedef struct PlayerData {
    /* 0x00 */ char unk_00[0x38];
    /* 0x38 */ s32 velY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ char unk_40[0x10];
    /* 0x50 */ u16 stateFlags;
    /* 0x52 */ char unk_52[0x4];
    /* 0x56 */ u8 padNo;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ char unk_59[0x3];
    /* 0x5C */ s32 actionFlags;
    /* 0x60 */ char unk_60[0x52];
    /* 0xB2 */ s8 blinkFrame;
    /* 0xB3 */ s8 hitPlayerNo;
} PlayerData;

// Another view of MgObjWork.
typedef struct StageWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 type;
    /* 0x05 */ s8 no;
} StageWork;

// Work of a coin.
typedef struct CoinData {
    /* 0x00 */ char unk_00[0x22];
    /* 0x22 */ u8 sprNo;
    /* 0x23 */ char unk_23[0x11];
    /* 0x34 */ f32 radius;
    /* 0x38 */ f32 startY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ char unk_40[0x14];
    /* 0x54 */ s8 blinkTime;
} CoinData;

// A column of a map of the blocks.
typedef struct MapView {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ char unk_01[0x5];
} MapView;

// A column of a map of the blocks.
typedef struct MapColumn {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ char unk_01[0x5];
} MapColumn;

// An s16 in two halves.
typedef struct CellX {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ u8 unk_01;
} CellX;

// An s16 in two halves.
typedef struct CellZ {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ u8 unk_01;
} CellZ;

// Another view of ComNode.
typedef struct ComNodeView {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ s32 parent;
    /* 0x38 */ char unk_38[0x2];
    /* 0x3A */ u8 hitX;
    /* 0x3B */ u8 hitZ;
} ComNodeView;

// Work of the player in this game. flags: 2 has a goal, 4 is there, 8 goes to a door, 0x10 touches a block, 0x20 found the chest, 0x40 the time is
// up, 0x80 touches a door.
typedef struct RunWork {
    /* 0x00 */ s16 init;
    /* 0x02 */ u16 flags;
    /* 0x04 */ s16 radius;
    /* 0x06 */ s16 height;
    /* 0x08 */ s16 mode;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ Vec start;
    /* 0x1C */ Vec old;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 angle;
    /* 0x30 */ char unk_30[0x8];
    /* 0x38 */ f32 jump;
    /* 0x3C */ char unk_3C[0x4];
    /* 0x40 */ s16 step;
    /* 0x42 */ s16 time;
    /* 0x44 */ s16 goalX;
    /* 0x46 */ s16 goalZ;
    /* 0x48 */ s16 routeNo;
    /* 0x4A */ s16 stuck;
    /* 0x4C */ char unk_4C[0xA];
    /* 0x56 */ s16 turn;
    /* 0x58 */ s16 hitNo;
    /* 0x5A */ s16 exitNo;
    /* 0x5C */ s16 doorTime;
    /* 0x5E */ s16 doorNo;
} RunWork;

// Corner of an open door, from its hinge.
typedef struct DoorCorner {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
} DoorCorner;

// A point of the edges for the collision.
typedef struct EdgePoint {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} EdgePoint;

// The blocks of a column of the field.
typedef struct BlockRow {
    /* 0x00 */ Block *cell[6];
} BlockRow;

// A place of a map while a hit is worked out.
typedef struct MapCell {
    /* 0x00 */ s32 kind;
    /* 0x04 */ u16 cleared;
    /* 0x06 */ s16 seen;
    /* 0x08 */ s32 dx;
    /* 0x0C */ s32 dy;
} MapCell;

// Work of a coin.
typedef struct {
    /* 0x00 */ char unk_00[0x22];
    /* 0x22 */ u8 sprNo;
    /* 0x23 */ char unk_23[0x11];
    /* 0x34 */ f32 radius;
    /* 0x38 */ f32 startY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ char unk_40[0x14];
    /* 0x54 */ u8 blinkTime;
} CoinView;

extern s32 unusedMinigame0_EffectAnim;
extern s16 unusedMinigame0_DropModelLow; // the lower half of DropModel
extern s32 unusedMinigame0_DropModel;
extern f32 MgStickSpeedDiv;
extern omObjData *MgObjs[16];
extern u16 ContBtn[4];
extern s16 MgObjNum;
extern omObjData *MgFloorObjs[33];
extern s8 ContStkY[4];
extern s32 unusedMinigame0_WinMotions[5];
extern DoorDir unusedMinigame0_DoorDirs[5];
extern f32 unusedMinigame0_DoorAngles[5];
extern ExitPoint unusedMinigame0_ExitPoints[5];
extern EnterMotion unusedMinigame0_EnterMotions[6];
extern s16 unusedMinigame0_StageFiles[10];
extern CoinPoint unusedMinigame0_CoinPoints[3];
extern DoorCell unusedMinigame0_DoorCells[5];
extern s16 unusedMinigame0_MapDirs[4][2];
extern DoorPoint unusedMinigame0_DoorPoints[5];
extern s16 unusedMinigame0_DoorWalls[6];
extern s16 unusedMinigame0_ComExitCells[4][4];
extern ComExitPoint unusedMinigame0_ComExitPoints[4];
extern Vtx unusedMinigame0_ShapeVtx0[24];
extern Gfx unusedMinigame0_ShapeDl0[2];
extern Vtx unusedMinigame0_ShapeVtx1[20];
extern Gfx unusedMinigame0_ShapeDl1[2];
extern Vtx unusedMinigame0_ShapeVtx2[16];
extern Gfx unusedMinigame0_ShapeDl2[2];
extern Vtx unusedMinigame0_ShapeVtx3[14];
extern Gfx unusedMinigame0_ShapeDl3[2];
extern Vtx unusedMinigame0_ShapeVtx4[10];
extern Gfx unusedMinigame0_ShapeDl4[2];
extern Vtx unusedMinigame0_ShapeVtx5[4];
extern Gfx unusedMinigame0_ShapeDl5[2];
extern DropVtx unusedMinigame0_DropShape[22];
extern ShapeTurn unusedMinigame0_ShapeTbl[7];
extern s32 unusedMinigame0_SeedTbl[2][8];
extern s32 unusedMinigame0_ShapeVtxNums[30];
extern s32 unusedMinigame0_BlockState;
extern s32 unusedMinigame0_BufNo;
extern s32 unusedMinigame0_RandSeed;
extern s16 unusedMinigame0_BlockDirs[4][2];
extern s16 unusedMinigame0_BlockDirs2[4][2];
extern s16 unusedMinigame0_BlockTime;
extern s32 unusedMinigame0_IsDropStart;
extern s32 unusedMinigame0_DropSound;
extern s16 unusedMinigame0_LastZBuf;
extern s32 unusedMinigame0_PushAngle;
extern s32 unusedMinigame0_ReadyNum;
extern s32 unusedMinigame0_LandSound;
extern f32 unusedMinigame0_PushSize;
extern s16 unusedMinigame0_CellDirs[4][2];
extern s16 unusedMinigame0_CellDirs2[4][2];
extern u8 unusedMinigame0_FinishMes[16];
extern s16 unusedMinigame0_GameState;
extern s16 unusedMinigame0_IsBlocksReady;
extern s16 unusedMinigame0_IsStopped;
extern s16 unusedMinigame0_GameWait;
extern s16 unusedMinigame0_DoorOrders[1]; // 1: open, 2: close
extern s16 unusedMinigame0_IsZBuf; // the blocks are drawn with depth after the play
extern omObjData *unusedMinigame0_TimerObj;
extern s16 unusedMinigame0_PlayerNo;
extern s16 unusedMinigame0_IsChestFound;
extern s16 unusedMinigame0_CoinNum;
extern s16 unusedMinigame0_IsIsland;
extern ComNode *unusedMinigame0_ComNodes;
extern s16 unusedMinigame0_ComNodeNum;
extern ComLeaf *unusedMinigame0_ComLeafs;
extern s16 unusedMinigame0_ComLeafNum;
extern s16 unusedMinigame0_ComDepth;
extern ComHit unusedMinigame0_ComRoute[48];
extern s16 unusedMinigame0_ComRouteNum;
extern s16 unusedMinigame0_EdgePointNum;
extern s16 unusedMinigame0_EdgeLineNum;
extern EdgePoint unusedMinigame0_EdgePoints[0];
extern u8 unusedMinigame0_EdgeLines[284];
extern Vec3f unusedMinigame0_CameraCenters[1];
extern Vec3f unusedMinigame0_CameraRots[1];
extern f32 unusedMinigame0_CameraZoomPrev[1]; // one before CameraZooms
extern f32 unusedMinigame0_CameraZooms[1];
extern f32 unusedMinigame0_CameraZoomNext[1];
extern f32 unusedMinigame0_CameraZoomNext2[6];
extern s16 unusedMinigame0_CameraPointNum;
extern s16 unusedMinigame0_CameraTime;
extern s16 unusedMinigame0_CameraTimeMax;
extern s32 unusedMinigame0_ShakeAngle;
extern f32 unusedMinigame0_ShakeSize;
extern BlockMtxBuf unusedMinigame0_BlockMtxs[3];
extern DropMtxBuf unusedMinigame0_DropMtxs[3];
extern u8 unusedMinigame0_BlockMap[0][6];
extern omObjData *unusedMinigame0_ChestObjs[1];
extern DropDl *unusedMinigame0_DropDls[1];
extern Drop unusedMinigame0_Drops[8];
extern omObjData *unusedMinigame0_CameraObj;
extern BlockDl *unusedMinigame0_BlockDls[3];
extern s16 unusedMinigame0_IsDoorOpen[6];
extern ModelNo unusedMinigame0_BlockModels[0];
extern s32 unusedMinigame0_EffectSprite;
extern BlockShape unusedMinigame0_Shapes[6];
extern Block unusedMinigame0_Blocks[47]; // 48 of them
extern DropVtx *unusedMinigame0_ShapeDls[1];
extern omObjData *unusedMinigame0_MainObj;
extern VanishEffect unusedMinigame0_Effects[1];
extern s32 unusedMinigame0_WobbleAngles[4][17];
extern DropVtx *unusedMinigame0_WobbleVtxs[4][3];
extern s32 D_8010B0A0_UnusedMinigame0[4][3];
extern DropVtx *unusedMinigame0_SpreadVtxs[4][3];
extern DropVtx *unusedMinigame0_SpareVtxs[4][3]; // filled but never drawn
extern CellView unusedMinigame0_CellBase[1]; // MapCells starts four bytes after this
extern u8 unusedMinigame0_ChestNum;
extern s32 unusedMinigame0_WobbleSpeeds[4][17];
extern Block *unusedMinigame0_BlockTbl[8][6];
extern s16 unusedMinigame0_JoinFlags[4];
extern s16 *unusedMinigame0_EdgePointEnd;
extern u8 *unusedMinigame0_EdgeLineEnd;

extern s32 unusedMinigame0_LoseMotions[5];
extern DoorCorner unusedMinigame0_DoorCorners[5][4];
extern MapCell unusedMinigame0_MapCells[8][6];

void MgPlayerSubModelCreate(s32, u16, s32, s32, f32);
void MgPlayerHitFlagSet(s32, u8, s32);
void MgObjSpriteModelSet(s32, s32, s32, s32);
void MgObjTransSet(s32, f32, f32, f32);
void MgPlayerSePlay(s32, s32);
s32 HuSndSePlayPlayer(s16, s16);
s32 HuSndSeStateGet(s16);
void HmfSprAttrChange(s16, u8, u8);
s32 HmfSprFrameSet(s16, s32);
s32 Hu3DDisplayListModelCreate(s32, s32, s32);
f32 Hu3DMotionTimeGet(s16);
s32 omVibrate(s16, s16, s16, s16);
s32 SprPos3DSet(s32, s32, s16, f32, f32, f32);
void HuSprAnmSpeedSet(s32, s32, f32);
void guMtxIdent(Mtx *);
s32 guMtxCatF(s32, s32, s32);
void guMtxCatL(Mtx *, Mtx *, Mtx *);
void guRotate(Mtx *, f32, f32, f32, f32);
void guScale(Mtx *, f32, f32, f32);
void guTranslateF(s32, f32, f32, f32);
void guTranslate(Mtx *, f32, f32, f32);
f32 fmod(f32, f32);
void unusedMinigame0_MainInit(omObjData *obj);
void unusedMinigame0_Main(omObjData *obj);
void unusedMinigame0_TimerMain(omObjData *obj);
void unusedMinigame0_PlayerInit(omObjData *obj);
f32 unusedMinigame0_AngleStep(f32 angle, f32 goal, f32 step);
void unusedMinigame0_PlayerMain(omObjData *obj);
void unusedMinigame0_StageInit(omObjData *obj);
void unusedMinigame0_StageMain(omObjData *obj);
void unusedMinigame0_ChestInit(omObjData *obj);
void unusedMinigame0_ChestMain(omObjData *obj);
void unusedMinigame0_CoinInit(omObjData *obj);
void unusedMinigame0_CoinMain(omObjData *obj);
void unusedMinigame0_ComRouteInit(void);
void unusedMinigame0_MapCopy(u8 (*src)[6], u8 (*dst)[6]);
s32 unusedMinigame0_MapNearGet(MapView *map, s16 mapX, s16 mapZ, u8 color);
void unusedMinigame0_MapRandCellGet(MapView *map, CellX *cellX, CellZ *cellZ);
void unusedMinigame0_ComTreeInit(s32 map);
void unusedMinigame0_ComNodeAdd(ComNode *node);
ComNodeView *unusedMinigame0_ComBestGet(void);
s32 unusedMinigame0_MapRandHitGet(MapView *map, s16 *hitX, s16 *hitZ);
void unusedMinigame0_CameraInit(omObjData *obj);
void unusedMinigame0_CameraPointAdd(f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, u16 time);
void unusedMinigame0_CameraCurveSet(s32 no, f32 rate);
void unusedMinigame0_CameraMain(omObjData *obj);
u8 unusedMinigame0_WallPosFix(omObjData *obj);
s16 unusedMinigame0_DoorFind(f32 x, f32 z, u8 walls);
s32 unusedMinigame0_ComExitGet(s16 *goalX, s16 *goalZ);
s32 unusedMinigame0_IsCellEmpty(s16 x, s16 z);
void unusedMinigame0_BlockEdgesSet(f32 x, f32 z);
void unusedMinigame0_DoorEdgesSet(omObjData *obj);
s32 unusedMinigame0_CircleHitCheck(f32 *x, f32 *y, f32 radius);
f32 unusedMinigame0_BlockHeightGet(f32 posX, f32 posZ);
s16 unusedMinigame0_ChestHitCheck(omObjData *self, f32 moveX, f32 moveZ, f32 radius);
void unusedMinigame0_BlockInit(s16 colorNum);
void unusedMinigame0_BlockTblInit(s32 colorNum);
void unusedMinigame0_BlockKill(void);
void unusedMinigame0_ShapeInit(void);
s32 unusedMinigame0_BlockVanishStart(s32 hitX, s32 hitZ);
void unusedMinigame0_BlockJoin(Block *block, s32 isVanish);
s32 unusedMinigame0_BlockHit(s16 x, s16 z);
s32 unusedMinigame0_BlockMain(s16 isZBuf);
void unusedMinigame0_BlockMove(Block *block);
void unusedMinigame0_BlockVanish(Block *block);
void unusedMinigame0_BlockTblClean(void);
void unusedMinigame0_BlockShapeMain(s32 time);
void unusedMinigame0_BlockDraw(s32 isZBuf);
void unusedMinigame0_EffectMain(void);
void unusedMinigame0_DropInit(void);
void unusedMinigame0_DropDraw(void);
s32 unusedMinigame0_DropMain(void);
s32 unusedMinigame0_RandMod(s32 max);
void unusedMinigame0_MapGet(MapColumn *map);
s32 unusedMinigame0_MapHit(u8 (*map)[6], s32 hitX, s32 hitZ);
void unusedMinigame0_CellJoin(s32 cellX, s32 cellZ);

#endif
