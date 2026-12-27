#ifndef _GAME_MGITEM_H_
#define _GAME_MGITEM_H_

#include "common.h"

#define MG_ITEM_HELD 0x20
#define MG_ITEM_CARRY 0x40 // can be carried; other items are collected

typedef struct MgItemWork {
    /* 0x00 */ u8 floorFlags[0x21];
    /* 0x21 */ u8 sprites[0x13];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 rotY;
    /* 0x40 */ f32 speed;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 radius;
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ u16 flags;
    /* 0x52 */ u8 type;
    /* 0x53 */ s8 floorNo;
    /* 0x54 */ u8 active;
    /* 0x55 */ u8 sprModel;
    /* 0x56 */ s16 no;
    /* 0x58 */ f32 slip;
    /* 0x5C */ s32 timer;
    /* 0x60 */ s32 lifeTime;
    /* 0x64 */ omObjData *holder;
    /* 0x68 */ s32 *work;
    /* 0x6C */ char unk6C[0x8];
    /* 0x74 */ f32 holdSpeedScale;
} MgItemWork;

#endif
