#include "common.h"

typedef struct unkOvl4BStruct {
    u16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} unkOvl4BStruct;

void flowerLotteryPeachBoard_Main(void);
void flowerLotteryPeachBoard_ModelInit(void);
void flowerLotteryPeachBoard_BackInit(void);
void flowerLotteryPeachBoard_ExitCheck(omObjData*);
void flowerLotteryPeachBoard_ModelKill(void);
void flowerLotteryPeachBoard_BackKill(void);
void flowerLotteryPeachBoard_ExitWait(void);
void flowerLotteryPeachBoard_SprInit(void);

extern s32 flowerLotteryPeachBoard_SprGroup;
extern s16 flowerLotteryPeachBoard_SprGroupNo[]; // the lower half of SprGroup
extern s32 flowerLotteryPeachBoard_SprAnim;
extern s16 flowerLotteryPeachBoard_SprAnimNo; // the lower half of SprAnim
extern unkOvl4BStruct D_800ED178;
extern Object *flowerLotteryPeachBoard_PlayerModel;

extern Object *flowerLotteryPeachBoard_FlowerModel;
extern Object *flowerLotteryPeachBoard_SeedModels[];
extern Vec3f flowerLotteryPeachBoard_SeedPosTbl[4];
extern Vec3f flowerLotteryPeachBoard_SeedThrowPos;
extern Vec3f flowerLotteryPeachBoard_FlowerPosTbl[3];
extern Vec3f flowerLotteryPeachBoard_GoombaPos;
extern Vec3f flowerLotteryPeachBoard_PlayerPos;
extern s32 flowerLotteryPeachBoard_PlayerMotions[];
extern u8 flowerLotteryPeachBoard_SeedWorkNo[];
extern u8 flowerLotteryPeachBoard_PlayerNo; // the player of this scene
extern Object *flowerLotteryPeachBoard_GoombaModel;
extern s32 flowerLotteryPeachBoard_SeedLeftNum; // how many seeds are left to pick
extern s32 flowerLotteryPeachBoard_SprSlotNo;
extern s32 flowerLotteryPeachBoard_WinMotions[];
extern s32 flowerLotteryPeachBoard_LoseMotions[];
