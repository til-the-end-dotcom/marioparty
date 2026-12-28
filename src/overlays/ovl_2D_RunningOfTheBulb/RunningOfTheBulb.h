#include "common.h"

typedef struct CameraParam {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 fov;
    f32 far;
    f32 near;
    char unk18[4];
} CameraParam;

typedef struct BooLink {
    u16 flags;
    s16 timer;
    s32 unk_04;
    omObjData* targetObj;
} BooLink;

extern u16 runningOfTheBulb_FlashFlip;
void runningOfTheBulb_BooEndMain(omObjData *arg0);
void runningOfTheBulb_BigBooEndMain(omObjData *arg0);
extern omObjData* runningOfTheBulb_BigBooObj;

f32 runningOfTheBulb_ComWayGet(omObjData*, omObjData*, f32, f32, f32, f32);
void runningOfTheBulb_StageGoalMain(omObjData*);
void runningOfTheBulb_PlayerGoalMain(omObjData*);
void runningOfTheBulb_BooGoalMain(omObjData*);
f32 runningOfTheBulb_AngleDiffGet(f32, f32);
void runningOfTheBulb_OvlExit(s32);
void runningOfTheBulb_PlayerThrowMain(omObjData*);

extern s16 ContBtn[];
extern s8 ContStkY[];;
// Player with the bulb.
extern omObjData* runningOfTheBulb_CarrierObj;
extern s16 runningOfTheBulb_ResultState;
extern f32 runningOfTheBulb_ThrowPosTbl[][2];
extern u16 runningOfTheBulb_ExitF;
extern CameraParam omOutViewDataSingle;
extern Vec3f runningOfTheBulb_CameraPos;
extern Vec3f runningOfTheBulb_CameraAt;
extern Vec2f runningOfTheBulb_CameraRot;
extern s16 gNumOfControllers;
// Played for Minigame Island.
extern s16 runningOfTheBulb_IslandF;
extern s16 runningOfTheBulb_FlashAnim;
extern omObjData** runningOfTheBulb_PlayerObj;
// Only [1] is used.
extern omObjData* runningOfTheBulb_StageObjs[];
extern omObjData* runningOfTheBulb_DossunCtrlObj;
extern omObjData** runningOfTheBulb_DossunObj;
extern omObjData* runningOfTheBulb_StandObj;
extern omObjData** runningOfTheBulb_BooObj;
extern omObjData* runningOfTheBulb_GroundObj;
extern omObjData* runningOfTheBulb_BulbObj;
extern omObjData* D_800FE4C0_RunningOfTheBulb;
extern omObjData* runningOfTheBulb_FrontWallObj;
extern omObjData* runningOfTheBulb_BigBooObj;
extern s16 MgObjNum;
extern s16 runningOfTheBulb_ClearF;
// Set to 0, but never read.
extern s16 runningOfTheBulb_UnusedWork[];
extern u16 runningOfTheBulb_OpeningState;
// 0 = opening, 1 = game, 2 = end.
extern u16 runningOfTheBulb_GameState;
extern omObjData* runningOfTheBulb_OpeningObj;
extern omObjData* runningOfTheBulb_ResultObj;
extern omObjData* MgFloorObjs[];
extern char runningOfTheBulb_FloorTexName[];
extern Vec3f D_800F652C;
extern u16 runningOfTheBulb_GameState;
extern omObjData* runningOfTheBulb_BigBooObj;
extern s16 ContBtn[];
extern s8 ContStkY[];
extern u16 runningOfTheBulb_GameState;
extern omObjData* runningOfTheBulb_CarrierObj;
extern omObjData* runningOfTheBulb_BulbObj;

void runningOfTheBulb_PlayerCreate(omObjData *arg0, u16 arg1);
void runningOfTheBulb_FrontWallMain(omObjData*);
void runningOfTheBulb_StageMain(omObjData*);
void runningOfTheBulb_OpeningMain(omObjData*);
void runningOfTheBulb_ResultMain(void);
void runningOfTheBulb_GameMain(void);
void runningOfTheBulb_GameInit(omObjData*);
void runningOfTheBulb_StageInit(omObjData*);
void runningOfTheBulb_FrontWallInit(omObjData*);
void runningOfTheBulb_DossunCtrlInit(omObjData *arg0);
void runningOfTheBulb_Player0Init(omObjData *arg0);
void runningOfTheBulb_Player1Init(omObjData *arg0);
void runningOfTheBulb_Player2Init(omObjData *arg0);
void runningOfTheBulb_Player3Init(omObjData *arg0);
void runningOfTheBulb_BooInit(omObjData *arg0);
void runningOfTheBulb_BigBooInit(omObjData *arg0);
void runningOfTheBulb_StandInit(omObjData *arg0);
void runningOfTheBulb_BulbInit(omObjData *arg0);
void runningOfTheBulb_ExitWatch(void);
void runningOfTheBulb_Dummy2(void);
void runningOfTheBulb_CameraInit(f32, f32, f32, f32, f32, f32, f32, f32);
void runningOfTheBulb_PlayerMain(omObjData *arg0);
