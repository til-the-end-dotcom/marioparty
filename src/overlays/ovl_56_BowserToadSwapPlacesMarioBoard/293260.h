#include "common.h"

void bowserToadSwapPlacesMarioBoard_ModelKill(void);
void bowserToadSwapPlacesMarioBoard_BackKill(void);
void bowserToadSwapPlacesMarioBoard_PlatformAngleSet(f32);
void bowserToadSwapPlacesMarioBoard_ExitWait(void);
void bowserToadSwapPlacesMarioBoard_Main(void);
void bowserToadSwapPlacesMarioBoard_ModelInit(void);
void bowserToadSwapPlacesMarioBoard_BackInit(void);
void bowserToadSwapPlacesMarioBoard_ExitCheck(omObjData*);

extern GW_SYSTEM D_800ED154;
extern Vec3f bowserToadSwapPlacesMarioBoard_PlatformPos;
extern Vec3f bowserToadSwapPlacesMarioBoard_CenterPos;
extern s32 bowserToadSwapPlacesMarioBoard_BowserMotions[];
extern s32 bowserToadSwapPlacesMarioBoard_ToadMotions[];
extern u8 bowserToadSwapPlacesMarioBoard_PlayerNo; // the player of this scene
extern Object* bowserToadSwapPlacesMarioBoard_BowserModel;
extern Object* bowserToadSwapPlacesMarioBoard_ToadModel;
extern Object* bowserToadSwapPlacesMarioBoard_PlatformModel;

