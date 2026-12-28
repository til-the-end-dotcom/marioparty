#include "common.h"

void flyGuyWarioBoard_Main(void);
void flyGuyWarioBoard_ModelInit(void);
void flyGuyWarioBoard_BackInit(void);
void flyGuyWarioBoard_ExitCheck(omObjData*);
void flyGuyWarioBoard_ModelKill(void);
void flyGuyWarioBoard_BackKill(void);
void flyGuyWarioBoard_ExitWait(void);
extern Object* flyGuyWarioBoard_FlyGuyModel;
extern Object* flyGuyWarioBoard_CarriedModel;

typedef struct Unk_800F8260_FlyGuyWarioBoard {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ char pad_04[0x4];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
} Unk_800F8260_FlyGuyWarioBoard;

typedef struct FlyGuyChanceSet {
    /* 0x00 */ u8 unk_00[2][4][5];
    /* 0x28 */ u8 unk_28;
} FlyGuyChanceSet; // size 0x29

// Chances in percent. The index that counts to 4 is D_800F825C.
typedef struct FlyGuyChances {
    /* 0x00 */ u8 unk_00[4][2];
    /* 0x08 */ u8 unk_08[4][3];
    /* 0x14 */ FlyGuyChanceSet unk_14[2];
} FlyGuyChances; // size 0x66

extern s32 mbCharNameMesTbl[];
extern omObjData *flyGuyWarioBoard_FlyGuyObj;
extern omObjData *flyGuyWarioBoard_CarriedObj;
extern s32 flyGuyWarioBoard_MapRequest;
extern u8 flyGuyWarioBoard_CostTbl[2];
extern Vec3f flyGuyWarioBoard_FlyGuyPickUpPos;
extern Vec3f flyGuyWarioBoard_FlyGuyBringPos;
extern s32 flyGuyWarioBoard_PlayerMotions[];
extern u8 flyGuyWarioBoard_PlayerNo; // the player of this scene
extern s32 flyGuyWarioBoard_RankPlayerNo[]; // the players in the order of their rank
extern s32 flyGuyWarioBoard_ComChoice; // 0: to Bowser, 1: bring a player, 2: nothing
extern s32 flyGuyWarioBoard_ComTargetNo; // the player to bring
extern s32 flyGuyWarioBoard_ComTargetRank;
extern s32 flyGuyWarioBoard_ComRank; // rank of the computer player itself
extern Unk_800F8260_FlyGuyWarioBoard *flyGuyWarioBoard_ComChanceTbl; // the chances that are used
extern const FlyGuyChances flyGuyWarioBoard_ComChancesEasy;
extern const FlyGuyChances flyGuyWarioBoard_ComChances;
extern Vec3f flyGuyWarioBoard_PlayerTurnPos;
