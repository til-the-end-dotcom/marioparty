#include "common.h"

s32 MBRouletteResultGet(void);
s32 MBRouletteEventGet(void);
s32 MBRouletteModeGet(void);
void MBRouletteInit(void);
void MBRouletteKill(void);
void MBRouletteCreate(s32 arg0);
void MBRouletteStart(void);
void MBStatusFaceReset(s32 arg0, s32 arg1);

extern char* mbCharNameMesTbl[];

void MBStatusPulseStart(s32);
void MBStatusPulseStop(s32);
void MBCoinTakeCreateSound(s32 playerIndex, s32 coinAmount, s32 soundF);
void bowserSpaceEvent_BackKill(void);
void bowserSpaceEvent_ModelKill(void);

s32 bowserSpaceEvent_CoinCostGet(void);
void bowserSpaceEvent_StatusShow(void);
void HidePlayerHUDVisibility(s32 playerIndex, s32 hideHUDBool);
void bowserSpaceEvent_Main(void);
void bowserSpaceEvent_ModelInit(void);
void bowserSpaceEvent_BackInit(void);
void bowserSpaceEvent_ExitCheck(omObjData*);
void sMBWinInputExec(s32 winId, s32 playerNo);
void bowserSpaceEvent_ExitWait(void);

