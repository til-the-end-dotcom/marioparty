#include "common.h"

void koopaVisitEternalStar_Main(void);
void koopaVisitEternalStar_ModelInit(void);
void koopaVisitEternalStar_BackInit(void);
void koopaVisitEternalStar_ExitCheck(omObjData*);
void koopaVisitEternalStar_ModelKill(void);
void koopaVisitEternalStar_BackKill(void);

typedef struct koopaStartSpace {
s16 amountOfTimesStartPassed;
s16 unk2;
} koopaStartSpace; //unknown size

extern s32 koopaVisitEternalStar_BackNoTbl[];
extern koopaStartSpace D_800ED192;
extern Vec3f koopaVisitEternalStar_KoopaPos;
extern Vec3f koopaVisitEternalStar_PlayerPos;
extern u8 koopaVisitEternalStar_CoinTbl[];

//bss
extern u8 koopaVisitEternalStar_BoardNo;
// the player of this scene
extern u8 koopaVisitEternalStar_PlayerNo; //player index
// 0: 10 coins, 1 to 4: a larger prize
extern u8 koopaVisitEternalStar_PrizeNo; //bonus to give
extern Object* koopaVisitEternalStar_KoopaModel; // model 0x83 is used in its place when flag 0x2C is set
extern Object* koopaVisitEternalStar_PlayerModel;
