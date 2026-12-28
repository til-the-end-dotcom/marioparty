#ifndef TEETERINGTOWERS_H
#define TEETERINGTOWERS_H

#include "common.h"

extern s32 teeteringTowers_ItemNo;
extern omObjData* MgObjs[];
extern u16 MgObjNum; //obj count
extern s32 teeteringTowers_PlatformNo;
extern s32 teeteringTowers_ItemTypes[]; //array for items on spaces

enum {
    PLATFORM_ITEM_NONE = 0,
    PLATFORM_ITEM_COIN = 1,
    PLATFORM_ITEM_MONEY_BAG = 2
};

typedef struct PlatformData {
    s32 kind;
    s32 hasItem;
    void* func; //
    f32 posX;
    f32 posY;
    f32 posZ;
    char unk_18[0xC];
} PlatformData; //sizeof 0x24

typedef struct ItemOnPlatform {
/* 0x00 */ s32 type; //0 is none, 1 is coin, 2 is money bag
/* 0x04 */ Vec pos;
} ItemOnPlatform; //sizeof 0x10

typedef struct ItemWork {
/* 0x00 */ char unk_00[0x24];
/* 0x24 */ u8 sprite2;
/* 0x25 */ char unk_25[0xF];
/* 0x34 */ f32 unk_34;
/* 0x38 */ char unk_38[4];
/* 0x3C */ f32 angle;
/* 0x40 */ char unk_40[4];
/* 0x44 */ f32 friction;
/* 0x48 */ f32 unk_48;
/* 0x4C */ char unk_4C[6];
/* 0x52 */ u8 kind;
/* 0x53 */ char unk_53[1];
/* 0x54 */ u8 isActive;
/* 0x55 */ char unk_55[7];
/* 0x5C*/ s32 timer;
/* 0x60 */ s32 interval;
/* 0x64 */ char unk_64[8];
} ItemWork; //sizeof 0x6C

extern ItemOnPlatform teeteringTowers_Items[9];
extern PlatformData teeteringTowers_Platforms[];

void MgObjSpriteModelSet(omObjData*, s32, s32, s32);
void HmfLightStatSet(s32, s32, s32);
void teeteringTowers_Swap(s32*, s32*);
void teeteringTowers_ItemInit(omObjData*);

// The files of a character.
// One step of a camera flight.
typedef struct CameraKey {
    /* 0x00 */ f32 zoom;
    /* 0x04 */ f32 centerX;
    /* 0x08 */ f32 centerY;
    /* 0x0C */ f32 centerZ;
    /* 0x10 */ f32 rotX;
    /* 0x14 */ f32 rotY;
    /* 0x18 */ f32 rotZ;
    /* 0x1C */ f32 time;
    /* 0x20 */ s32 unk_20;
} CameraKey;

typedef struct CameraKey2 {
    /* 0x00 */ f32 zoom;
    /* 0x04 */ f32 centerX;
    /* 0x08 */ f32 centerY;
    /* 0x0C */ f32 centerZ;
    /* 0x10 */ f32 rotX;
    /* 0x14 */ f32 rotY;
    /* 0x18 */ f32 rotZ;
    /* 0x1C */ f32 time;
    /* 0x20 */ u8 unk_20;
} CameraKey2;

typedef struct CameraKey3 {
    /* 0x00 */ f32 zoom;
    /* 0x04 */ f32 centerX;
    /* 0x08 */ f32 centerY;
    /* 0x0C */ f32 centerZ;
    /* 0x10 */ f32 rotX;
    /* 0x14 */ f32 rotY;
    /* 0x18 */ f32 rotZ;
    /* 0x1C */ f32 time;
    /* 0x20 */ s32 unk_20;
} CameraKey3;

typedef struct GoalWork {
    /* 0x00 */ char unk_00[0x5];
    /* 0x05 */ u8 floorNo;
} GoalWork;

// Work data of a tower. standNo belongs to the work data of a player.
typedef struct FloorWork {
    /* 0x00 */ char unk_00[0x5];
    /* 0x05 */ u8 floorNo;
    /* 0x06 */ char unk_06[0x4D];
    /* 0x53 */ s8 standNo;
} FloorWork;

typedef struct PlatformWork {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 floorNo;
} PlatformWork;

typedef struct PlayerWork {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ f32 angle;
    /* 0x40 */ s32 speed;
    /* 0x44 */ char unk_44[0xC];
    /* 0x50 */ s16 flags;
    /* 0x52 */ char unk_52[0x1];
    /* 0x53 */ s8 floorNo;
    /* 0x54 */ char unk_54[0x2];
    /* 0x56 */ s8 port;
    /* 0x57 */ char unk_57[0x5];
    /* 0x5C */ s32 unk_5C;
} PlayerWork;

typedef struct ItemWork2 {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ u8 unk_24;
    /* 0x25 */ char unk_25[0xF];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ char unk_38[0x4];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ char unk_40[0x4];
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ char unk_4C[0x6];
    /* 0x52 */ s8 unk_52;
    /* 0x53 */ char unk_53[0x1];
    /* 0x54 */ s8 isActive;
    /* 0x55 */ char unk_55[0x7];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
} ItemWork2;

typedef struct CameraView {
    /* 0x00 */ f32 zoom;
    /* 0x04 */ f32 centerX;
    /* 0x08 */ f32 centerY;
    /* 0x0C */ f32 centerZ;
    /* 0x10 */ f32 rotX;
    /* 0x14 */ f32 rotY;
    /* 0x18 */ f32 rotZ;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
} CameraView;

extern f32 MgJumpSpeed;
extern u16 ContBtn[4];
extern u16 MgObjNum;
extern omObjData *MgFloorObjs[33];
extern s8 ContStkY[4];
extern s32 teeteringTowers_StepTime;
extern s32 teeteringTowers_GameStep;
extern s32 teeteringTowers_PlayerNo;
extern s32 teeteringTowers_EndTime;
extern s32 teeteringTowers_Result;
extern s32 teeteringTowers_IsBackMoving;
extern s32 teeteringTowers_PlatformNo;
extern s32 teeteringTowers_ItemPlaceNo;
extern s32 teeteringTowers_ItemNum;
extern s32 teeteringTowers_ItemTypes[];
extern s32 teeteringTowers_FallLight;
extern s32 teeteringTowers_PlayTime;
extern s32 teeteringTowers_Coins;
extern s32 teeteringTowers_ComAngle;
extern s32 teeteringTowers_ComBtn;
extern s32 teeteringTowers_ComSide;
extern f32 teeteringTowers_StartZ;
extern CameraKey teeteringTowers_StartPath[3];
extern CameraKey *teeteringTowers_StartPathTop;
extern s32 D_800FAE44_TeeteringTowers;
extern f32 teeteringTowers_CameraFov;
extern s32 teeteringTowers_LightTime;
extern s32 teeteringTowers_StartStep;
extern s32 teeteringTowers_StartTime;
extern f32 teeteringTowers_StartRate;
extern CameraKey *teeteringTowers_StartKey;
extern s32 teeteringTowers_StartKeyNo;
extern CameraKey2 teeteringTowers_WinPath[];
extern f32 teeteringTowers_WinRate;
extern CameraKey2 *teeteringTowers_WinKey;
extern CameraKey2 teeteringTowers_FallPath[3];
extern s32 teeteringTowers_WinKeyNo;
extern s32 teeteringTowers_IsWinPathEnd;
extern f32 teeteringTowers_FallRate;
extern CameraKey2 *teeteringTowers_FallKey;
extern s32 teeteringTowers_FallKeyNo;
extern s32 teeteringTowers_FallTime;
extern CameraKey3 teeteringTowers_FollowPath[];
extern f32 teeteringTowers_FollowRate;
extern CameraKey3 *teeteringTowers_FollowKey;
extern s32 teeteringTowers_FollowKeyNo;
extern omObjData *teeteringTowers_PlayerObj;
extern s32 teeteringTowers_IsFollowing; // the camera moves to the next tower

void MgPlayerHitFlagSet(s32, u8, s32);
s32 omVibrate(s16, s16, s16, s16);
void teeteringTowers_ExitCheck(void);
void teeteringTowers_GameMain(void);
void teeteringTowers_WorkInit(void);
s32 teeteringTowers_FallDirGet(f32 dx, f32 dz);
void teeteringTowers_StickSnap(s8 *stickX, s8 *stickY);
void teeteringTowers_StageCreate(void);
void teeteringTowers_PlatformInit(omObjData *obj);
void teeteringTowers_PlayerCreate(void);
void teeteringTowers_PlayerLoad(omObjData *obj, s32 dir, s32 file, u16 playerNo, f32 x, f32 y, f32 z);
void teeteringTowers_PlayerInit(omObjData *obj);
void teeteringTowers_PlayerMain(omObjData *obj);
void teeteringTowers_ComMain(omObjData *obj);
void teeteringTowers_ItemMain(omObjData *obj);
s32 teeteringTowers_ResultGet(void);
void teeteringTowers_CameraWorkInit(void);
void teeteringTowers_StartPathInit(void);
s32 teeteringTowers_StartMain(void);
void teeteringTowers_WinPathSet(void);
s32 teeteringTowers_WinCameraMain(void);
void teeteringTowers_FallPathSet(void);
s32 teeteringTowers_FallCameraMain(void);
void teeteringTowers_CameraInit(void);
void teeteringTowers_FollowPathSet(void);
s32 teeteringTowers_FollowCameraMain(void);
void teeteringTowers_CameraMain(void);
void teeteringTowers_CameraPathGet(f32 rate, CameraKey *key, CameraView *view);

#endif
