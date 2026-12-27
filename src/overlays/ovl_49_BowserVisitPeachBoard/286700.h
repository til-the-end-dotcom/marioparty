#include "common.h"

void bowserVisitPeachBoard_Main(void);
void bowserVisitPeachBoard_ModelInit(void);
void bowserVisitPeachBoard_BackInit(void);
void bowserVisitPeachBoard_ExitCheck(omObjData*);
void bowserVisitPeachBoard_ModelKill(void);
void bowserVisitPeachBoard_BackKill(void);
void bowserVisitPeachBoard_ExitWait(void);
void bowserVisitPeachBoard_CakeMain(omObjData*);
void sMBWinInputExec(s32 winId, s32 playerNo);

//bss
extern u8 bowserVisitPeachBoard_PlayerNo; // the player of this scene
extern Object* bowserVisitPeachBoard_BowserModel;
extern Object* bowserVisitPeachBoard_CakeModel;
extern Object* bowserVisitPeachBoard_PlayerModel;
extern omObjData* bowserVisitPeachBoard_CakeObj; // turns the cake
