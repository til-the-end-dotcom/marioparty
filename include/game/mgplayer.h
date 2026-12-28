#ifndef _GAME_MGPLAYER_H_
#define _GAME_MGPLAYER_H_

#include "common.h"
#include "game/mgobj.h"

typedef struct MgMotionTimer {
    /* 0x00 */ s16 attr;
    /* 0x02 */ u16 motionNo;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 texAnimNo;
    /* 0x08 */ s32 time;
    /* 0x0C */ f32 loopStart;
} MgMotionTimer;

typedef struct {
    /* 0x00 */ s16 attr;
    /* 0x02 */ u16 loopStart; // a looping motion goes on from this frame
} MgPlayerMotion; /* 0x04 */

typedef union {
    void *table[21];
    struct {
        /* 0x00 */ void (*preMain)(omObjData *);
        /* 0x04 */ void (*postMain)(omObjData *);
        /* 0x08 */ s32 (*jump)(omObjData *);
        /* 0x0C */ s32 (*stickAction)(omObjData *, struct MgObjWork *);
        /* 0x10 */ s32 (*fallStart)(omObjData *, f32 *);
        /* 0x14 */ s32 (*hipDrop)(omObjData *);
        /* 0x18 */ s32 (*stomped)(omObjData *, struct MgObjWork *);
        /* 0x1C */ s32 (*land)(omObjData *, struct MgObjWork *);
        /* 0x20 */ s32 (*punch)(omObjData *);
        /* 0x24 */ s32 (*actionUpdate)(omObjData *, s32);
        /* 0x28 */ s32 (*buttonA)(omObjData *);
        /* 0x2C */ s32 (*buttonB)(omObjData *);
        /* 0x30 */ s32 (*swingDown)(omObjData *, f32 *, f32 *, f32 *);
        /* 0x34 */ s32 (*swingRound)(omObjData *, f32 *, f32 *, f32 *);
        /* 0x38 */ s32 (*airAttack)(omObjData *);
        /* 0x3C */ s32 (*punchHit)(omObjData *, f32, f32, f32);
        /* 0x40 */ s32 (*canHitCheck)(omObjData *, omObjData *);
        /* 0x44 */ s32 (*hit)(omObjData *, omObjData *, f32, f32);
        /* 0x48 */ s32 (*shadowUpdate)(omObjData *, f32 *, f32 *, f32 *, f32 *, Vec *);
        /* 0x4C */ s32 (*release)(omObjData *, omObjData *);
        /* 0x50 */ void (*posCheck)(omObjData *, f32 *, f32 *, f32 *);
    } f;
} MgPlayerCallbacks;

typedef struct {
    /* 0x00 */ u8 hitFlags[6];
    /* 0x06 */ u16 flags;
    /* 0x08 */ s32 slowdown;
    /* 0x0C */ s32 grip;
    /* 0x10 */ s32 tiltScale;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ char unk18[0x9];
    /* 0x21 */ u8 spriteNos[0x13];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 radius;
    /* 0x4C */ f32 airSpeedScale;
    /* 0x50 */ u16 stateFlags;
    /* 0x52 */ u8 motionLockF;
    /* 0x53 */ s8 floorNo;
    /* 0x54 */ s8 hitObjNo;
    /* 0x55 */ s8 wallNo;
    /* 0x56 */ s8 padNo;
    /* 0x57 */ u8 stickHistoryNo;
    /* 0x58 */ s8 playerNo;
    /* 0x59 */ u8 texAnimModelNo;
    /* 0x5A */ u8 texAnimMotionNo;
    /* 0x5B */ char unk5B[0x1];
    /* 0x5C */ s32 actionFlags;
    /* 0x60 */ f32 cameraYaw;
    /* 0x64 */ f32 punchReach;
    /* 0x68 */ f32 hitReach;
    /* 0x6C */ s32 stickHistory[6];
    /* 0x84 */ f32 slopeX;
    /* 0x88 */ f32 slopeY;
    /* 0x8C */ f32 slopeZ;
    /* 0x90 */ f32 tiltX;
    /* 0x94 */ f32 tiltY;
    /* 0x98 */ f32 tiltZ;
    /* 0x9C */ u16 squashTime;
    /* 0x9E */ char unk9E[0x2];
    /* 0xA0 */ f32 squashScale;
    /* 0xA4 */ f32 speedScale;
    /* 0xA8 */ f32 frameMax;
    /* 0xAC */ u16 runTime;
    /* 0xAE */ u16 blinkTime;
    /* 0xB0 */ u8 unkB0;
    /* 0xB1 */ s8 hitPlayerNo; // who has hit this player last, -1: nobody
    /* 0xB2 */ s8 soundState;
    /* 0xB3 */ s8 soundNo;
    /* 0xB4 */ s16 actionTime;
    /* 0xB6 */ char unkB6[0x2];
    /* 0xB8 */ omObjData *holdObj;
    /* 0xBC */ f32 throwScale;
    /* 0xC0 */ u16 loopCount;
    /* 0xC2 */ u16 loopNum;
    /* 0xC4 */ char unkC4[0x2];
    /* 0xC6 */ u16 motionChangeF;
    /* 0xC8 */ MgMotionTimer timer;
    /* 0xD8 */ MgPlayerMotion *motions;
    /* 0xDC */ s32 (*hitFunc)(omObjData *, omObjData *);
    /* 0xE0 */ u16 punchF;
    /* 0xE2 */ char unkE2[0x2];
    /* 0xE4 */ s32 gameWork;
    /* 0xE8 */ char unkE8[0xC];
    /* 0xF4 */ MgPlayerCallbacks cb;
} MgPlayerData;

#endif
