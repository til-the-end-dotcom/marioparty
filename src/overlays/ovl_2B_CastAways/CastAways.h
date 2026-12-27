#include "common.h"

typedef struct CastPowerWork {
/* 0x000 */ char unk_00[4];
/* 0x004 */ s16 power;
/* 0x006 */ char unk_06[0x146];
/* 0x14C */ s16 unk_14C;
} CastPowerWork; //unknown size

extern f32 castAways_ItemRadiusTbl[];
extern s32 castAways_ItemAnimFile[];
extern u16 castAways_ItemAnim[];
extern u16 castAways_FlashAnim;
extern u16 castAways_SplashAnim;
extern u16 castAways_Splash2Anim;
extern s16 castAways_ChestModel;
extern omObjData* castAways_LaneObj[];
// Somebody has caught something.
extern u16 castAways_CatchF;
// Played for Minigame Island.
extern s16 castAways_IslandF;
extern Vec3f castAways_CameraAt;
// 0 = opening, 1 = game, 2 = result.
extern u16 castAways_GameState;
extern Vec3f castAways_CameraPos;
extern u16 castAways_OpeningState;
extern Vec castAways_CameraUp;
extern s16 D_800F3778_ovl2B;
extern u16 castAways_TimeLeft;
extern u16 castAways_TimeFrame;
extern u16 castAways_BackAnim;
extern u16 castAways_BackSpr;
extern f32 castAways_WaterScrollX;
extern f32 castAways_WaterScrollY;
extern s16 castAways_OpeningSe;
extern u16 castAways_ResultState;
extern char castAways_WaterTexName[];
extern u16 castAways_WaterTexSize[2];
extern u16 castAways_UnusedTbl[];

void castAways_OvlExit(s16 arg0);
void castAways_PlayerInit(omObjData*, s32);
void castAways_StageMain(omObjData *obj);
void castAways_LaneInit(omObjData *arg0, u16 arg1);
void castAways_LaneMain(omObjData*);
void castAways_OpeningMain(void);
void castAways_ResultMain(void);
void castAways_Main(void);
void castAways_Dummy(void);
void castAways_MainInit(omObjData*);
void castAways_StageInit(omObjData*);
void castAways_Lane0Init(omObjData*);
void castAways_Lane1Init(omObjData*);
void castAways_Lane2Init(omObjData*);
void castAways_Player0Init(omObjData*);
void castAways_Player1Init(omObjData*);
void castAways_Player2Init(omObjData*);
void castAways_Player3Init(omObjData*);
void castAways_ExitWatch(void);
void castAways_CameraView(void);
