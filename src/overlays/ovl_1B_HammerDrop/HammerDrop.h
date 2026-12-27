#include "common.h"

typedef struct HammerItem {
    char unk_00[0x38];
    s32 type;
    f32 floorY;
} HammerItem;

void MgPlayerThrow(omObjData*, s32);
void MgPlayerEffectPlay(omObjData*, s32, f32, f32, f32, s32, f32);
void MgPlayerSquashStart(omObjData*, s32);
void omVibrate(s16, s32, s32, s32);

void hammerDrop_GameInit(void);
void hammerDrop_Player1Init(omObjData* obj);
void hammerDrop_Player2Init(omObjData* obj);
void hammerDrop_Player3Init(omObjData* obj);
void hammerDrop_Player4Init(omObjData* obj);
void hammerDrop_StageMain(void);
void hammerDrop_WaterInit(void);
void hammerDrop_WaterObjMain(void);
void hammerDrop_WaterMain(void);
void hammerDrop_CameraInit(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z);
void hammerDrop_ExitMain(void);
void hammerDrop_StageInit(omObjData* obj);
void hammerDrop_WaterCreate(omObjData* obj);

extern f32 MgJumpSpeed;
extern f32 MgSpeedMax;
extern s32 MgSpeedWalk;
extern omObjData* hammerDrop_PlayerObjs[];
extern s32 hammerDrop_NearestNo;
extern s16 ContBtn[];
//extern s8 ContStkX[];
extern s8 ContStkY[];
extern f32 MgFloorPushX;
extern s32 MgHitList;
extern s16 MgObjNum;
extern u16 mgBlinkHoldCnt;
extern f32 MgFloorPushZ;
extern s32 hammerDrop_HitResult;
extern s32 hammerDrop_PlayersLeft;
extern s32 hammerDrop_IsIsland;
extern s32 hammerDrop_IsTimeOver;
extern s32 hammerDrop_LostNum; // coins and bags that fell into the water
extern u16 omSysExitReq;
extern f32 hammerDrop_CameraFov;
extern omObjData* MgFloorObjs[];

// An item. FlagSet takes any word of bits as its first field.
typedef struct ItemData {
    /* 0x00 */ s32 bits;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ f32 velY;
    /* 0x30 */ f32 bounceSpeed;
    /* 0x34 */ f32 gravity;
    /* 0x38 */ s32 type;
    /* 0x3C */ s32 floorY;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ s32 flags;
    /* 0x48 */ s32 bounceNum;
    /* 0x4C */ s32 no;
    /* 0x50 */ s32 shakeTimer;
    /* 0x54 */ char unk_54[0xC];
} ItemData;

// The files of a character.
// Data of a player that only this minigame has.
typedef struct PlayerData {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ char unk_18[0xC];
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 playerNo;
    /* 0x28 */ f32 prevVelY;
    /* 0x2C */ s32 aimTime;
    /* 0x30 */ char unk_30[0x10];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ s32 padNo;
    /* 0x48 */ char unk_48[0x4];
    /* 0x4C */ s32 targetNo;
    /* 0x50 */ s32 level;
    /* 0x54 */ f32 stickAngle;
    /* 0x58 */ s32 turnTimer;
    /* 0x5C */ s32 isScreamed;
} PlayerData;

// Another view of MgPlayerData.
typedef struct PlayerWork {
    /* 0x00 */ char unk_00[0x38];
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk_44[0x4];
    /* 0x48 */ f32 radius;
    /* 0x4C */ char unk_4C[0x4];
    /* 0x50 */ s16 stateFlags;
    /* 0x52 */ char unk_52[0x4];
    /* 0x56 */ s8 padNo;
    /* 0x57 */ char unk_57[0x5A];
    /* 0xB1 */ s8 unk_B1;
    /* 0xB2 */ char unk_B2[0x2A];
    /* 0xDC */ s32 hitFunc;
    /* 0xE0 */ char unk_E0[0x4];
    /* 0xE4 */ PlayerData *player;
} PlayerWork;

typedef struct WaitObj {
    /* 0x00 */ char unk_00[0x50];
    /* 0x50 */ s32 *timer;
} WaitObj;

typedef struct StartMesObj {
    /* 0x00 */ char unk_00[0x50];
    /* 0x50 */ s32 *timer;
} StartMesObj;

// The Hammer Bro.
typedef struct BroData {
    /* 0x00 */ s16 isThrowing;
    /* 0x02 */ char unk_02[0x2];
    /* 0x04 */ f32 targetRotY;
    /* 0x08 */ f32 rotStep;
    /* 0x0C */ f32 dist;
    /* 0x10 */ f32 distStep;
    /* 0x14 */ f32 targetDist;
    /* 0x18 */ char unk_18[0x4];
    /* 0x1C */ f32 angleStep;
    /* 0x20 */ f32 targetAngle;
    /* 0x24 */ f32 angle;
    /* 0x28 */ f32 angleLeft;
    /* 0x2C */ s32 itemNo;
    /* 0x30 */ f32 velY;
} BroData;

typedef struct BroWork {
    /* 0x00 */ char unk_00[0x68];
    /* 0x68 */ BroData *bro;
} BroWork;

typedef struct ItemWork {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ f32 height;
    /* 0x38 */ char unk_38[0x4];
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk_44[0x4];
    /* 0x48 */ f32 radius;
    /* 0x4C */ char unk_4C[0x6];
    /* 0x52 */ s8 type;
    /* 0x53 */ char unk_53[0x1];
    /* 0x54 */ s8 isActive;
    /* 0x55 */ char unk_55[0x13];
    /* 0x68 */ ItemData *item;
} ItemWork;

// ItemData as ItemMain uses it.
typedef struct ItemMoveData {
    /* 0x00 */ char unk_00[0x2C];
    /* 0x2C */ f32 velY;
    /* 0x30 */ f32 bounceSpeed;
    /* 0x34 */ f32 gravity;
    /* 0x38 */ s32 type;
    /* 0x3C */ f32 floorY;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 flags;
    /* 0x48 */ s32 bounceNum;
    /* 0x4C */ char unk_4C[0x4];
    /* 0x50 */ s32 shakeTimer;
} ItemMoveData;

typedef struct ItemMoveWork {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk_44[0x10];
    /* 0x54 */ u8 isActive;
    /* 0x55 */ char unk_55[0x13];
    /* 0x68 */ ItemMoveData *item;
} ItemMoveWork;

extern f32 MgSpeedStop;
extern omObjData *MgObjs[1];
extern s32 hammerDrop_ComAimTime[4];
extern s32 hammerDrop_PlayerFlags[4]; // 1: out, 2: last motion shown, 0x200: shows it, 0x400: waits for it
// 1: throws, 2: comes down, 4: flies away. The code also reaches it as the fifth of PlayerFlags.
extern ItemData hammerDrop_BroFlags;
extern omObjData *hammerDrop_BroObj;
extern u8 hammerDrop_CharacterNo;

void MgPlayerPunchReachSet(s32, f32);
void MgPlayerHitFlagSet(s32, u8, s32);
void MgObjSpriteModelSet(s32, s32, s32, s32);
s32 MgPlayerStateGet(s32);
s32 MgPlayerMotionForce(s32, u16);
s32 Hu3DMotionCopy(s16, s16);
f32 Hu3DMotionTimeGet(s16);
f32 Hu3DModelMotionMaxTimeGet(s16);
void MgModelVtxBufCopy(s16);
void hammerDrop_PlayerInit(omObjData *obj, s32 playerNo);
void hammerDrop_PlayerMain(omObjData *obj);
void hammerDrop_ResultStickSet(omObjData *obj);
void hammerDrop_ComTargetSet(omObjData *);
void hammerDrop_ComMain(omObjData *obj);
void hammerDrop_ComStickSet(omObjData *obj);
void hammerDrop_ComJump(omObjData* obj);
void hammerDrop_ComHipDrop(omObjData* obj);
s32 hammerDrop_NearestPlayerGet(omObjData* obj, f32 maxDist);
void hammerDrop_GameCreate(void);
void hammerDrop_GameMain(void);
void hammerDrop_TimerInit(void);
void hammerDrop_TimerMain(void);
void hammerDrop_WaitMain(WaitObj *obj);
void hammerDrop_StartMesCreate(void);
void hammerDrop_StartMesMain(StartMesObj *obj);
void hammerDrop_EndStart(void);
void hammerDrop_EndMain(omObjData *obj);
void hammerDrop_ResultStart(void);
void hammerDrop_ResultMain(omObjData *obj);
void hammerDrop_FadeOutMain(omObjData *obj);
void hammerDrop_BroInit(void);
void hammerDrop_BroMain(omObjData *obj);
void hammerDrop_ItemThrow(void);
void hammerDrop_ItemInit(void);
void hammerDrop_ItemStart(omObjData *obj);
void hammerDrop_ItemMain(omObjData *obj);
s32 hammerDrop_ItemHit(omObjData* obj, omObjData* itemObj);
s32 hammerDrop_FlagCheck(s32 flags, s32 mask);
void hammerDrop_FlagSet(ItemData *flags, s32 mask, s32 isOn);
void hammerDrop_VecPolarGet(Vec *from, Vec *to, Vec *out);
