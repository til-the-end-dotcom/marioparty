#include "common.h"

typedef struct CameraParam {
/* 0x00 */ f32 unk_00;
/* 0x04 */ f32 unk_04;
/* 0x08 */ f32 unk_08;
/* 0x0C */ f32 fov;
/* 0x10 */ f32 far;
/* 0x14 */ f32 near;
} CameraParam;

typedef struct LightWork {
    /* 0x00 */ u16 wait;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ f32 rate;
    /* 0x08 */ f32 speed;
    /* 0x0C */ f32 max;
} LightWork; //sizeof 0x10

extern CameraParam omOutViewDataSingle;

extern u8 omAllPauseF;
extern s16 MgObjNum;
// Played for Minigame Island.
extern s16 keyPaWay_IslandF;
extern s16 keyPaWay_FlashAnim;
extern s16 keyPaWay_EnemyFlashAnim;
extern u16 keyPaWay_HumanNum;
extern omObjData* keyPaWay_StageObj;
extern omObjData** keyPaWay_EnemyObj;
extern omObjData* keyPaWay_StarObj;
extern omObjData* keyPaWay_FlashObj;
extern omObjData* keyPaWay_EnemyCtrlObj;
extern omObjData* keyPaWay_LightObj;
extern omObjData* keyPaWay_StandObj;
extern Vec3f keyPaWay_CameraPos;
extern omObjData* keyPaWay_CameraObj;
extern Vec3f keyPaWay_CameraAt;
extern omObjData* keyPaWay_KeyObj;
extern omObjData** keyPaWay_PlayerObj;
extern Vec3f keyPaWay_CameraUp;
extern s16 keyPaWay_OpeningState;
extern s16 keyPaWay_ClearF;
// An enemy already goes to this player.
extern s16 keyPaWay_PlayerTargetF[];
extern u16 keyPaWay_Timer;
extern s32 keyPaWay_OpeningObj;
extern s32 keyPaWay_ResultObj;
extern omObjData* keyPaWay_ClearPlayerObj;
// 0 = opening, 1 = game, 2 = end.
extern u16 keyPaWay_GameState;
extern u16 keyPaWay_TimerCount;
extern omObjData* keyPaWay_LightObj;
extern u16 keyPaWay_ExitF;
extern s16 gNumOfControllers;

void keyPaWay_EnemyCtrlMain(void);
void keyPaWay_OvlExit(s32);
u16 keyPaWay_EnemyNearGet(f32 arg0, f32 arg1, f32 arg2, omObjData* arg3[]);
void keyPaWay_LightMain(omObjData*);
void keyPaWay_GameMain(void);
void keyPaWay_GameInit(omObjData*);
void keyPaWay_LightInit(omObjData*);
void keyPaWay_StageInit(s32 arg0);
void keyPaWay_KeyInit(s32 arg0);
void keyPaWay_StarInit(omObjData *arg0);
void keyPaWay_FlashInit(omObjData *arg0);
void keyPaWay_Player0Init(s32 winId);
void keyPaWay_Player1Init(omObjData *obj);
void keyPaWay_Player2Init(omObjData *obj);
void keyPaWay_Player3Init(omObjData *obj);
void keyPaWay_Enemy0Init(omObjData *obj);
void keyPaWay_Enemy1Init(omObjData *obj);
void keyPaWay_Enemy2Init(omObjData *obj);
void keyPaWay_Enemy3Init(omObjData *obj);
void keyPaWay_Enemy4Init(omObjData *obj);
void keyPaWay_EnemyCtrlInit(omObjData*);
void keyPaWay_StandInit(s32 arg0);
void keyPaWay_ExitWatch(void);
void keyPaWay_Dummy(void);
void keyPaWay_CameraMain(void);
void keyPaWay_CameraObjInit(s32 arg0);
