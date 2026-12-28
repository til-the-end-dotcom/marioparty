#ifndef KNOCKBLOCKTOWER_H
#define KNOCKBLOCKTOWER_H

#include "macros.h"
#include "common.h"

typedef struct SkyDl {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
} SkyDl;

// The files of a character.
// The buttons of a player, and the work data of a computer player.
typedef struct PlayerControl {
    /* 0x00 */ s16 flags;
    /* 0x02 */ u16 comStep;
    /* 0x04 */ u16 comLevel;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u16 comTimer;
    /* 0x0A */ s8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ s8 unk_0C;
    /* 0x0D */ u8 unk_0D;
    /* 0x0E */ u16 comBtnTrg;
    /* 0x10 */ u16 comBtn;
    /* 0x12 */ s8 unk_12;
    /* 0x13 */ u8 padStickX;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ u8 padStickY;
    /* 0x16 */ s16 padBtnTrg;
    /* 0x18 */ s16 padBtn;
} PlayerControl;

typedef struct Block {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ struct Block *next;
    /* 0x08 */ s32 hitNo;
    /* 0x0C */ s16 kind; // -1: end of the list, 0: wood, 1: Thwomp
    /* 0x0E */ s8 unk_0E;
    /* 0x0F */ char unk_0F[0x1];
    /* 0x10 */ u16 state;
    /* 0x12 */ char unk_12[0x2];
    /* 0x14 */ f32 baseY;
    /* 0x18 */ f32 fallSpeed;
    /* 0x1C */ f32 gravity;
    /* 0x20 */ f32 shakeAngle;
    /* 0x24 */ f32 shake;
    /* 0x28 */ f32 shakeMax;
    /* 0x2C */ f32 shakeDir;
} Block;

typedef struct SkyStrip {
    /* 0x00 */ s32 speed;
    /* 0x04 */ s32 pos;
} SkyStrip;

typedef struct SprImage {
    /* 0x00 */ s32 data;
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ u16 centerX;
    /* 0x0A */ u16 centerY;
} SprImage;

typedef struct PlayerData {
    /* 0x00 */ char unk_00[0x2B];
    /* 0x2B */ u8 breakSpr;
    /* 0x2C */ char unk_2C[0xC];
    /* 0x38 */ f32 jumpTime;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk_44[0xE];
    /* 0x52 */ s8 unk_52;
    /* 0x53 */ s8 unk_53;
    /* 0x54 */ char unk_54[0x1];
    /* 0x55 */ s8 hitNo;
    /* 0x56 */ s8 port;
    /* 0x57 */ char unk_57[0x1];
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ char unk_59[0xB];
    /* 0x64 */ f32 armLength;
} PlayerData;

typedef struct LooseObjData {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ u8 burstSpr;
    /* 0x25 */ char unk_25[0x2F];
    /* 0x54 */ u8 isActive;
} LooseObjData;

typedef struct FloorHitData {
    /* 0x00 */ char unk_00[0x5];
    /* 0x05 */ u8 hitNo;
} FloorHitData;

typedef struct BlockFloorData {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 kind;
    /* 0x05 */ s8 hitNo;
} BlockFloorData;

typedef struct ChestData {
    /* 0x00 */ char unk_00[0x38];
    /* 0x38 */ f32 jumpTime;
    /* 0x3C */ s32 angle;
    /* 0x40 */ f32 speed;
} ChestData;

typedef struct StageFloorData {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 kind;
    /* 0x05 */ s8 hitNo;
} StageFloorData;

typedef struct StageFloorData2 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s8 kind;
    /* 0x05 */ s8 hitNo;
} StageFloorData2;

extern f32 MgJumpSpeed;
extern f32 MgGravity;
extern f32 MgSpeedStop;
extern SprImage **HuSprResTbl[256];
extern f32 MgFloorPushX;
extern omObjData *MgObjs[16];
extern u16 ContBtn[4];
extern u16 MgObjNum;
extern omObjData *MgFloorObjs[1];
extern omObjData *D_800F2AFC;
extern s8 ContStkY[4];
extern f32 MgFloorPushZ;
extern s32 knockBlockTower_WinCameraStep;
extern s32 knockBlockTower_IsStarted;
extern u32 knockBlockTower_TimeLeft;
extern s32 knockBlockTower_IsResultSet;
extern s32 knockBlockTower_IsResultMusic;
extern u32 knockBlockTower_VoiceTimer;
extern u32 knockBlockTower_LoseTimer;
extern s32 knockBlockTower_EndStep;
extern u32 knockBlockTower_EndTimer;
extern s32 knockBlockTower_IsTimeUpScene;
extern u16 knockBlockTower_SkyDlNo;
extern f32 knockBlockTower_ZoomBase;
extern f32 knockBlockTower_ZoomSwing;
extern f32 knockBlockTower_ZoomSwingSpeed;
extern f32 knockBlockTower_ChestX;
extern f32 knockBlockTower_ThiefY;
extern s16 knockBlockTower_SkyAnims;
extern SkyDl *knockBlockTower_SkyDls[3];
extern s16 knockBlockTower_SkyModel;
extern SkyStrip knockBlockTower_SkyStrips[11];
extern s16 knockBlockTower_BackSpr;
extern Block knockBlockTower_Blocks[0]; // a list from bottom to top; the first and the last entry are not blocks
extern u16 knockBlockTower_IsChestTaken;
extern u16 knockBlockTower_IsTimeUp;
extern PlayerControl knockBlockTower_PlayerWork[4];
extern f32 knockBlockTower_CameraSpeedZ;
extern u16 knockBlockTower_CameraTimer;
extern s32 knockBlockTower_IsResultReady;
extern omObjData *knockBlockTower_ThiefObj;
extern u16 knockBlockTower_Result; // 0: got the chest, 1: time is up, 2: fell down
extern omObjData *knockBlockTower_ChestObj;
extern s32 knockBlockTower_WinnerNo; // -1: nobody has touched the chest
extern omObjData *knockBlockTower_ThwompHopObj;
extern f32 knockBlockTower_CameraSpeedY;
extern f32 knockBlockTower_CameraZoomSpeed;
extern u16 knockBlockTower_PlayerNo;
extern f32 knockBlockTower_CameraSpeedX;
extern Block *knockBlockTower_FirstBlock; // the next field of the first entry of Blocks

void MgPlayerHitFlagSet(s32, u8, s32);
void MgPlayerModelDispSet(s32, u8, u8);
s32 MgPlayerStateGet(s32);
s32 MgPlayerEffectPlay(s32, u8, f32, f32, f32, s32, f32);
void HmfSprAttrChange(s16, u8, u8);
s32 HmfSprFrameSet(s16, s32);
s32 Hu3DDisplayListModelCreate(s32, s32, s32);
f32 Hu3DMotionTimeGet(s16);
f32 Hu3DModelMotionMaxTimeGet(s16);
f32 HuAngleWrap(f32);
s32 omVibrate(s16, s16, s16, s16);
void MgModelObjPosSet(s32, s32, f32, f32);
void MgModelObjFloorSet(s32, f32);
void MgModelObjTargetSet(s32, f32, f32, f32);
void MgModelObjStateSet(s32, s32);
s32 MgModelObjStateGet(s32);
void knockBlockTower_ThwompHopMain(omObjData *obj);
void knockBlockTower_ThwompHopInit(omObjData *obj);
void knockBlockTower_TowerCreate(void);
void knockBlockTower_ExitCheck(void);
void knockBlockTower_PlayerNoFind(void);
void knockBlockTower_WorkInit(void);
void knockBlockTower_WinCameraMain(omObjData *obj);
void knockBlockTower_WinCameraInit(omObjData *obj);
void knockBlockTower_ShadowSet(omObjData *obj, f32 scale, f32 y, s32 no);
void knockBlockTower_ComInit(omObjData *obj);
s32 knockBlockTower_PlayerGroundCheck(u16 no);
void knockBlockTower_ObjBurst(omObjData *obj, Vec3f *pos);
void knockBlockTower_ObjBurstAll(void);
Block *knockBlockTower_BlockFind(s32 hitNo);
void knockBlockTower_BlockHitOff(omObjData *obj);
void knockBlockTower_BlockBreak(omObjData *obj, s32 hitNo);
f32 knockBlockTower_BlockFloorGet(Block *block);
void knockBlockTower_BlockMain(omObjData *obj);
f32 knockBlockTower_TowerTopGet(void);
s32 knockBlockTower_TowerRestCheck(void);
s32 knockBlockTower_WoodNoGet(void);
void knockBlockTower_ThwompHit(Block *block);
s32 knockBlockTower_ComBlockCheck(s32 no);
s32 knockBlockTower_ComHopCheck(void);
s32 knockBlockTower_ComWaitGet(s32 time, s32 level);
void knockBlockTower_ComMain(omObjData *obj);
void knockBlockTower_VoiceMain(omObjData *obj);
void knockBlockTower_VoiceInit(omObjData *obj);
void knockBlockTower_PlayerMain(omObjData *obj);
void knockBlockTower_WinMain(omObjData *obj);
void knockBlockTower_ChestShakeMain(omObjData *obj);
void knockBlockTower_ChestShakeInit(omObjData *obj);
void knockBlockTower_ChestMain(omObjData *self);
void knockBlockTower_GameMain(omObjData *self);
void knockBlockTower_StageInit(omObjData *obj);
void knockBlockTower_FloorInit(omObjData *obj);
void knockBlockTower_WoodInit(omObjData *obj);
void knockBlockTower_ThwompInit(omObjData *obj);
void knockBlockTower_ChestInit(omObjData *obj);
void knockBlockTower_ThiefMain(omObjData *obj);
void knockBlockTower_ThiefInit(omObjData *obj);
void knockBlockTower_PlayerLoad(omObjData *obj, s32 dir, s32 file, u16 no, s32 pos);
void knockBlockTower_PlayerInit(omObjData *obj);
void knockBlockTower_SkyDraw(SkyDl *dl, s16 sprite, s16 step, s32 posX, s32 posY, u16 count, f32 scaleX, f32 scaleY);
void knockBlockTower_SkyMain(omObjData *obj);
s32 knockBlockTower_AnimLoad(s32 file);
void knockBlockTower_SkyKill(void);
void knockBlockTower_SkyInit(omObjData *obj);

#endif
