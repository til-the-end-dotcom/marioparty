#include "common.h"

void bowserVisitWarioBoard_Main(void);
void bowserVisitWarioBoard_ModelInit(void);
void bowserVisitWarioBoard_BackInit(void);
void bowserVisitWarioBoard_ModelKill(void);
void bowserVisitWarioBoard_BackKill(void);
void bowserVisitWarioBoard_ExitCheck(omObjData*);
void bowserVisitWarioBoard_ExitWait(void);
void sMBWinInputExec(s32 winId, s32 playerNo);

extern u8 bowserVisitWarioBoard_PlayerNo; // the player of this scene
extern s32 bowserVisitWarioBoard_FlyEffNo; // effect behind the flying player
extern Vec3f bowserVisitWarioBoard_PlayerLookPos;
extern Vec3f bowserVisitWarioBoard_PlayerFlyPos;
