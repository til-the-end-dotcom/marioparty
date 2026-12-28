#include "common.h"
#include "engine/process.h"

typedef struct unk_ovl_5E {
    /* 0x00 */ u8 unk_00[4];
} unk_ovl_5E;

extern u8 starVisitEternalStar_PlayerNo; // the player of this scene
extern Object* starVisitEternalStar_BabyBowserModel;
extern Object* starVisitEternalStar_PlayerModel;
extern s32 starVisitEternalStar_StepEffNo; // effect at the feet of the player
extern s32 starVisitEternalStar_IsMapRequested;
extern s32 starVisitEternalStar_IsStarWon;
extern s32 starVisitEternalStar_IsMusicStopped;
void starVisitEternalStar_ExitWait(void);
void starVisitEternalStar_Main(void);
void starVisitEternalStar_ModelInit(void);
void starVisitEternalStar_BackInit(void);
void starVisitEternalStar_ExitCheck(omObjData*);
void starVisitEternalStar_ModelKill(void);
void starVisitEternalStar_BackKill(void);
extern s32 starVisitEternalStar_IsMapRequested;
extern unk_ovl_5E D_800F7ED0_StarVisitEternalStar;
extern u8 starVisitEternalStar_PlayerNo;
extern Object* starVisitEternalStar_StarModel;
extern Object* starVisitEternalStar_StarTrail;
void sMBWinInputExec(s32, u8);
s32 starVisitEternalStar_ChoiceGet(s32);
void starVisitEternalStar_DiceBattle(void);
void MBDiceBlockCreate(u8);
void MBDiceRollValueSet(u8, s32);
s8 MBDiceRollValueGet(u8);
s32 MBStarMoveOvlCall(void);
void sMBWinInputExec(s32, u8);
void MBStatusFaceReset(u8, s32);
extern s32 mbDiceMoveNum;
extern Vec3f starVisitEternalStar_BabyBowserPos;
extern Vec3f starVisitEternalStar_PlayerPos;

