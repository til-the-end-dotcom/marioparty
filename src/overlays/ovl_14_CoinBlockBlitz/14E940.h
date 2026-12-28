#include "common.h"

// Work of a player. flags 1 = computer player, 2 = has chosen another block once. The pad fields keep the real input
// while a computer player overwrites it.
typedef struct ComData {
u16 flags;
u16 state;
u16 level;
u16 waitTimer;
s16 blockNo;
u16 jumpTimer;
s16 stickX;
s16 stickY;
u16 trigger;
u16 button;
s16 padStickX;
s16 padStickY;
s16 padTrigger;
s16 padButton;
} ComData; //sizeof 0x1C

typedef struct UnusedWork {
s32 unk0;
s32 unk4;
s16 unk8;
s16 unkA;
s16 unkC;
s16 unkE;
s16 unk10;
s16 unk12;
} UnusedWork;

// Set, but never read.
extern UnusedWork coinBlockBlitz_UnusedPlayer;
// Set, but never read.
extern s16 coinBlockBlitz_UnusedValue;
extern ComData coinBlockBlitz_ComWork;

void coinBlockBlitz_WorkInit(void);
void coinBlockBlitz_StartPlaceInit(void);
extern omObjData* MgFloorObjs[];
extern omObjData* MgPlayerObjs[];
extern omObjData* MgObjs[];
void coinBlockBlitz_ExitWatch(void);
void coinBlockBlitz_StageCreate(void);
void coinBlockBlitz_Player1Init(void);
void coinBlockBlitz_Player2Init(void);
void coinBlockBlitz_Player3Init(void);
void coinBlockBlitz_Player4Init(void);
void coinBlockBlitz_Coin1Init(void);
void coinBlockBlitz_Coin2Init(void);
void coinBlockBlitz_Coin3Init(void);
void coinBlockBlitz_Coin4Init(void);
void coinBlockBlitz_Coin5Init(void);
void coinBlockBlitz_Coin6Init(void);
void coinBlockBlitz_Block1Init(void);
void coinBlockBlitz_Block2Init(void);
void coinBlockBlitz_Block3Init(void);
void coinBlockBlitz_Block4Init(void);
void coinBlockBlitz_Block5Init(void);
void coinBlockBlitz_Block6Init(void);
void coinBlockBlitz_Block7Init(void);
void coinBlockBlitz_Block8Init(void);
void coinBlockBlitz_Block9Init(void);
extern u16 MgObjNum;
