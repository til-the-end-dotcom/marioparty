#include "common.h"

void miniGameStadiumStartCopy_ObjInit(void);
void miniGameStadiumStartCopy_BackInit(void);
void miniGameStadiumStartCopy_Main(void);
void miniGameStadiumStartCopy_ExitWatch(omObjData *obj);

typedef struct MoveTimes {
    /* 0x00 */ s32 time1;
    /* 0x04 */ s32 time2;
    /* 0x08 */ s32 time3;
    /* 0x0C */ s32 time4;
} MoveTimes;

extern s32 mbCharNameMesTbl[];
extern s32 miniGameStadiumStartCopy_StatusF;
extern s32 miniGameStadiumStartCopy_DiceF;
extern Vec3f miniGameStadiumStartCopy_PipePos;
extern s32 miniGameStadiumStartCopy_PlayerMotTbl[];
extern Vec3f miniGameStadiumStartCopy_GreetPosTbl[];
extern Vec3f miniGameStadiumStartCopy_PlayerPosTbl[];
