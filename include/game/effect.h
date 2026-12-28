#ifndef _GAME_EFFECT_H_
#define _GAME_EFFECT_H_

#include "common.h"

typedef struct HuEffParticle {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 camera;
    /* 0x04 */ union {
        u16 h;
        u8 b[2];
    } fade;
    /* 0x06 */ s16 wait;
    /* 0x08 */ Vec pos;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ f32 speed;
    /* 0x1C */ s16 model;
} HuEffParticle;

typedef struct HuEffPool {
    /* 0x00 */ HuEffParticle *particles;
    /* 0x04 */ u8 *modes;
    /* 0x08 */ u8 r;
    /* 0x09 */ u8 g;
    /* 0x0A */ u8 b;
    /* 0x0C */ Vec scale;
    /* 0x18 */ u16 count;
} HuEffPool;

#endif
