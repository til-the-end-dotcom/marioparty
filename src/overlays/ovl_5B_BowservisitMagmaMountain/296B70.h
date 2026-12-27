#include "common.h"

void sMBWinInputExec(s32 winId, s32 playerNo);
void MBStatusFaceReset(s32 arg0, s32 arg1);

void bowservisitMagmaMountain_Main(void);
void bowservisitMagmaMountain_ModelInit(void);
void bowservisitMagmaMountain_BackInit(void);
void bowservisitMagmaMountain_ExitCheck(omObjData*);
void bowservisitMagmaMountain_ModelKill(void);
void bowservisitMagmaMountain_BackKill(void);
void bowservisitMagmaMountain_ExitWait(void);

//bss
extern Object* bowservisitMagmaMountain_StarModel;
extern s32 bowservisitMagmaMountain_EffModel;
extern s32 bowservisitMagmaMountain_EffModel2;
extern void* bowservisitMagmaMountain_StarTrail;
extern Vec3f bowservisitMagmaMountain_StagePos;
extern Vec3f bowservisitMagmaMountain_DicePos;
extern Vec3f bowservisitMagmaMountain_PlayerPos;
extern u8 bowservisitMagmaMountain_PlayerNo; // the player of this scene
extern Object* bowservisitMagmaMountain_StageModel; // model 0x76, behind Bowser
extern Object* bowservisitMagmaMountain_BowserModel;
extern Object* bowservisitMagmaMountain_PlayerModel;
