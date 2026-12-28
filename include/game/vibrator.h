#ifndef _GAME_VIBRATOR_H_
#define _GAME_VIBRATOR_H_

#include "common.h"

typedef struct {
    s16 stat;
    s16 mode;
    s16 onTime;
    s16 offTime;
    s16 timer;
    s16 duration;
} VibratorState;

enum {
    VIB_STAT_NONE, // no Rumble Pak
    VIB_STAT_OFF,
    VIB_STAT_ON
};

enum {
    VIB_MODE_NONE,
    VIB_MODE_STOP,
    VIB_MODE_START,
    VIB_MODE_REPEAT // on and off, RepeatVibrator
};

typedef struct {
    s16 stateIdx;
    s16 onTime;
    s16 offTime;
    s16 duration;
} VibratorSetting;

#endif
