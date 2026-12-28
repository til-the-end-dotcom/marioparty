#include "common.h"

void whompTollDKBoard_ModelInit(void);
void whompTollDKBoard_BackInit(void);
void whompTollDKBoard_Main(void);
void whompTollDKBoard_ExitCheck(omObjData* obj);
void whompTollDKBoard_ModelKill(void);
void whompTollDKBoard_BackKill(void);
void whompTollDKBoard_ExitWait(omObjData* obj);
extern Vec3f whompTollDKBoard_WhompPos;
extern Vec3f whompTollDKBoard_PlayerPos;
extern s32 whompTollDKBoard_WhompMotions[];
extern Object* whompTollDKBoard_WhompModel;
extern Object* whompTollDKBoard_PlayerModel;

extern s32 whompTollDKBoard_IsMapRequested;
extern u8 whompTollDKBoard_PlayerNo; // the player of this scene
extern Vec3f whompTollDKBoard_WhompTurnPos;
