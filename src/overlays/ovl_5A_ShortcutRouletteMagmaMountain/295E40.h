#include "common.h"

void sMBWinInputExec(s32 winId, s32 playerNo);

void shortcutRouletteMagmaMountain_Main(void);
void shortcutRouletteMagmaMountain_ModelInit(void);
void shortcutRouletteMagmaMountain_BackInit(void);
void shortcutRouletteMagmaMountain_ExitCheck(omObjData*);
void shortcutRouletteMagmaMountain_ModelKill(void);
void shortcutRouletteMagmaMountain_BackKill(void);
void shortcutRouletteMagmaMountain_ExitWait(void);
s32 shortcutRouletteMagmaMountain_ChoiceGet(s32);

extern GW_SYSTEM D_800ED154;
extern u8 shortcutRouletteMagmaMountain_PlayerNo; // the player of this scene
extern Object* shortcutRouletteMagmaMountain_PlayerModel;
extern s32 shortcutRouletteMagmaMountain_StepEffNo; // effect at the feet of the player
