#include "common.h"

extern s8 MgKnockbackF;
extern f32 MgAccelDiv;
extern s32 MgFallSpeedStart;
extern omObjData* MgObjs[];
extern u16 MgObjNum;
extern omObjData* MgFloorObjs[];
extern omObjData* MgPlayerObjs[];
extern f32 D_800F33F0;
extern u32 testingRoom_StartTime;
extern s32 testingRoom_PlayTime;
extern u32 testingRoom_FinishTime;
extern s32 testingRoom_ExitTime;
extern s16 ContBtn[];

void testingRoom_PlayerInit(omObjData*, s32, s32, s32, f32, f32, f32);
extern u8 D_800F32E4;

void testingRoom_SeesawMain(s32 arg0);
void testingRoom_LiftMain(omObjData *arg0);
void testingRoom_MainFloorMain(void);
void testingRoom_MainFloorInit(omObjData*);
void testingRoom_LiftInit(omObjData*);
void testingRoom_SeesawInit(omObjData*);
void testingRoom_StepInit(omObjData*);
void testingRoom_StageInit(omObjData*);
void testingRoom_Player1Init(s32 arg0);
void testingRoom_Player2Init(omObjData*);
void testingRoom_Player3Init(omObjData *arg0);
void testingRoom_Player4Init(omObjData *arg0);
void testingRoom_Item1Init(omObjData *arg0);
void testingRoom_Shell1Init(omObjData *arg0);
void testingRoom_StepMain(void);
