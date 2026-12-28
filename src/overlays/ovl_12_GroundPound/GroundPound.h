#include "common.h"

typedef struct PostData {
/* 0x00 */ f32 x;
/* 0x04 */ f32 z;
/* 0x06 */ u16 flags;
/* 0x08 */ u16 no;
} PostData;

s32 MgWorkMotionCheck(unkGlobalStruct_00*, s32);
void groundPound_PostCheck(omObjData*);
void groundPound_ComMain(omObjData*);
extern s16 ContBtn[];
extern u8 ContStkY[];
// Frames until the motion after a pointed post ends.
extern s32 groundPound_HurtTimer;
extern s32 groundPound_WalkEndWait;

void groundPound_StageCreate(void);
void groundPound_CameraInit(f32, f32, f32, f32, f32, f32, f32);
void groundPound_GameInit(omObjData* arg0);
void groundPound_ExitWatch(void);
void groundPound_PlayerCreate(omObjData*);
void groundPound_GameMain(void);
void GMesTimerValueSet(s16);
void groundPound_StartMain(void);
void groundPound_ResultMain(void);

extern f64 D_800FA250_GroundPound;
// Square of a distance to a post. The computer player uses it with another value.
extern f32 groundPound_NearDist2;
extern PostData groundPound_PointedPost[];
// Post that the computer player goes to, NULL = none.
extern void *groundPound_ComTarget;
extern s32 groundPound_ComBlockWait;
extern s32 groundPound_ComLevel;
// Pointed post in the way of the computer player, -1 = none.
extern s32 groundPound_ComBlockNo;
extern s32 groundPound_RandomSeed;
// After the game: 1 = the player walks to WalkGoalX, 2 = has arrived.
extern s32 groundPound_WalkState;
extern f32 groundPound_WalkGoalX;
extern u8 omOvlChangeF;
extern s16 groundPound_ResultState;
// 1 = all flat posts are in the ground.
extern s32 groundPound_ClearF;
extern s16 MgObjNum;
extern s16 groundPound_StartState;
// 0 = start, 1 = game, 2 = result.
extern u16 groundPound_GameState;
// In seconds.
extern u16 groundPound_TimeLeft;
extern u16 groundPound_SecondTimer;
extern omObjData* groundPound_PlayerObj;
extern s16 groundPound_TimerMesNo;
