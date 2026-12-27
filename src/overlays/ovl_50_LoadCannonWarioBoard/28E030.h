#include "common.h"

void loadCannonWarioBoard_Main(void); 
void loadCannonWarioBoard_ModelInit(void);
void loadCannonWarioBoard_BackInit(void);
void sMBWinInputExec(s32 winId, s32 playerNo);
void loadCannonWarioBoard_ExitCheck(omObjData*);
void loadCannonWarioBoard_ModelKill(void);
void loadCannonWarioBoard_BackKill(void);

extern s16 D_800ED154;
extern u8 loadCannonWarioBoard_PlayerNo; // the player of this scene
extern Object* loadCannonWarioBoard_BobOmbModel;
extern Object* loadCannonWarioBoard_PlayerModel;
