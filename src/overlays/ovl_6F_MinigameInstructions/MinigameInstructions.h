#ifndef MINIGAME_INSTRUCTIONS_H
#define MINIGAME_INSTRUCTIONS_H

#include "common.h"

// One of the characters shown on the instruction screen
// pos.x and pos.y are the place on the screen, pos.z is the x where the character stops after walking in. scenePos is
// the same place in the scene. The fields fwork and work mean something else in each minigame.
typedef struct InstrActor {
/* 0x00 */ Vec pos;
/* 0x0C */ Vec scenePos;
/* 0x18 */ f32 speed;
/* 0x1C */ f32 scale;
/* 0x20 */ Vec rot;
/* 0x2C */ f32 fwork0;
/* 0x30 */ f32 fwork1;
/* 0x34 */ f32 fwork2;
/* 0x38 */ s16 player;
/* 0x3A */ s16 unk_3A;
/* 0x3C */ s16 state;
/* 0x3E */ s16 group;
/* 0x40 */ s16 charNo;
/* 0x42 */ u16 timer;
/* 0x44 */ s16 sound;
/* 0x46 */ s16 sound2;
/* 0x48 */ s16 sound3;
/* 0x4A */ s16 sound4;
/* 0x4C */ s16 vibTimer;
/* 0x4E */ s16 model;
/* 0x50 */ s16 motion[16];
/* 0x70 */ s16 extraModel[16];
/* 0x90 */ s16 anim[18];
/* 0xB4 */ s16 work0;
/* 0xB6 */ s16 work1;
/* 0xB8 */ s16 work2;
/* 0xBA */ s16 work3;
/* 0xBC */ s16 work4;
} InstrActor;

#endif
