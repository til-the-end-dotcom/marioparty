#include "common.h"


s32 MBRouletteResultGet(void);
s32 MBRouletteEventGet(void);
s32 MBRouletteModeGet(void);
void MBRouletteInit(void);
void MBRouletteKill(void);
void MBRouletteCreate(u8);
void MBRouletteStart(void);
void MBStatusFaceReset(u8, s32);

extern char* mbCharNameMesTbl[];

void MBStatusPulseStart(s32);
void MBStatusPulseStop(s32);
void MBCoinTakeCreateSound(s32, s32, u8);
void func_800F8EA8_BowserSpaceEvent(void);
void func_800F8DC0_BowserSpaceEvent(void);

s32 func_800F66FC_BowserSpaceEvent(void);
void func_800F6744_BowserSpaceEvent(void);
void HidePlayerHUDVisibility(s32 playerIndex, s32 hideHUDBool);
void func_800F8608_BowserSpaceEvent(void);
void func_800F8C6C_BowserSpaceEvent(void);
void func_800F8DF4_BowserSpaceEvent(void);
void func_800F8C20_BowserSpaceEvent(omObjData*);
void sMBWinInputExec(s32, u8);
void func_800F8B1C_BowserSpaceEvent(void);

