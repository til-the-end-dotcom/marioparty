#include "common.h"

void thwompTollYoshiBoard_ModelInit(void);
void thwompTollYoshiBoard_BackInit(void);
void thwompTollYoshiBoard_Main(void);
void thwompTollYoshiBoard_ExitCheck(omObjData*);
void thwompTollYoshiBoard_ModelKill(void);
void thwompTollYoshiBoard_BackKill(void);
void thwompTollYoshiBoard_ExitWait(void);
extern Vec3f thwompTollYoshiBoard_ThwompPos;
extern Vec3f thwompTollYoshiBoard_PlayerPos;
extern Object* thwompTollYoshiBoard_ThwompModel;
extern Object* thwompTollYoshiBoard_PlayerModel;
extern s32* thwompTollYoshiBoard_PlayerMotions[];
extern s16 D_800ED154[5];

extern s32 thwompTollYoshiBoard_IsMapRequested;
extern f32 thwompTollYoshiBoard_ThwompUpY;
extern u8 thwompTollYoshiBoard_PlayerNo; // the player of this scene
extern u16 ContBtnRep[];
