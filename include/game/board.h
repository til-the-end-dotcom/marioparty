#ifndef _GAME_BOARD_H_
#define _GAME_BOARD_H_

#include "common.h"

typedef struct MBMotionShift {
/* 0x00 */ s16 motionNo;
/* 0x02 */ s16 attr;
/* 0x04 */ Object* object;
/* 0x08 */ omObjData* obj;
} MBMotionShift;

typedef struct MBVibrateWork {
    s16 playerNo;
    s16 vibrateStrength;
    s16 sleepTime;
    Process *proc;
} MBVibrateWork;

enum {
    MB_ARROW_NONE = -6, // no arrow is picked
    MB_ARROW_CANCEL,
    MB_ARROW_CONFIRM,
    MB_ARROW_PREV,
    MB_ARROW_NEXT
};

#define CUR_PLAYER -1

#endif
