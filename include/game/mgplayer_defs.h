#ifndef _GAME_MGPLAYER_DEFS_H_
#define _GAME_MGPLAYER_DEFS_H_

#include "common.h"

#define MG_PLAYER_HOLD_MOTION 0x100 // the carrying motion plays on top

#define MG_STATE_HIPDROP 0x200

enum {
    MG_MOTION_IDLE = 0,
    MG_MOTION_WALK = 1,
    MG_MOTION_RUN = 2,
    MG_MOTION_RUN_TURN_L = 3, // running in a curve; which side is which is a guess
    MG_MOTION_RUN_TURN_R = 4,
    MG_MOTION_PUNCH = 5,
    MG_MOTION_JUMP = 6,
    MG_MOTION_AIR_ATTACK = 7,
    MG_MOTION_HIPDROP = 8, // ground pound
    MG_MOTION_HURT_FRONT = 9, // thrown back by something in front
    MG_MOTION_HURT_BACK = 10,
    MG_MOTION_SINK = 16,
    MG_MOTION_BRAKE = 17,
    MG_MOTION_HIPDROP_END = 18,
    MG_MOTION_RECOVER = 19,
    MG_MOTION_THROW = 20,
    MG_MOTION_LAND = 21,
    MG_MOTION_FACE = 22, // plays on top of the others
    MG_MOTION_HIT_FRONT = 30, // hit by a punch, or flattened
    MG_MOTION_HIT_BACK = 31,
    MG_MOTION_TURN = 32,
    MG_MOTION_GETUP_FRONT = 33,
    MG_MOTION_GETUP_BACK = 34,
    MG_MOTION_SWING_DOWN = 35,
    MG_MOTION_SWING_ROUND = 36,
    MG_MOTION_DIZZY = 37,
    MG_MOTION_FREE = 38 // from here on the motions belong to the minigame
};

enum {
    MG_SE_WALK,
    MG_SE_RUN,
    MG_SE_BRAKE,
    MG_SE_JUMP,
    MG_SE_LAND,
    MG_SE_PUNCH,
    MG_SE_AIR_ATTACK,
    MG_SE_BUMP,
    MG_SE_HIT,
    MG_SE_STOMP,
    MG_SE_HIPDROP,
    MG_SE_HIPDROP_LAND,
    MG_SE_THROW,
    MG_SE_FALL
};

#define MG_PLAYER_FLAT 0x1 // flattened, can't move

#define MG_PLAYER_SQUASHED 0x2 // pressed down by a jump on the head, slow

#define MG_PLAYER_FLAT_END 0x4 // getting back into shape, slow

#define MG_PLAYER_SLOW (MG_PLAYER_SQUASHED | MG_PLAYER_FLAT_END)

#define MG_PLAYER_SQUASH_ANY (MG_PLAYER_FLAT | MG_PLAYER_SQUASHED | MG_PLAYER_FLAT_END)

#define MG_PLAYER_TURN 0x8 // brakes because the stick was pulled round

#define MG_PLAYER_STUMBLE 0x10 // in the small jump of MgPlayerStumble

#define MG_PLAYER_HOLD 0x20 // carries an item

#define MG_PLAYER_POUNDED 0x80 // has bounced off the floor after a ground pound

#define MG_PLAYER_STEADY 0x200 // is not moved or flattened by hits

#define MG_PLAYER_NO_STOMP 0x8000 // can't jump on other players

#define MG_STATE_END 0x1 // the motion is over

#define MG_STATE_IDLE 0x2

#define MG_STATE_SINK 0x20000

#define MG_STATE_MOVE 0x4 // walking and running

#define MG_STATE_8 0x8 // motions 25 and 27

#define MG_STATE_10 0x10 // motion 26, can still be steered a little

#define MG_STATE_JUMP 0x20

#define MG_STATE_THROW 0x80

#define MG_STATE_PUNCH 0x40

#define MG_STATE_AIR_ATTACK 0x100

#define MG_STATE_LAND 0x10000

#define MG_STATE_RECOVER 0x8000 // getting up and the like

#define MG_STATE_HURT_FRONT 0x400

#define MG_STATE_HURT_BACK 0x800

#define MG_STATE_STOP 0x1000 // motions 13 to 15

#define MG_STATE_BRAKE 0x2000

#define MG_STATE_TURN 0x4000

#define MG_MOTION_ATTR_LOOP 0x1

#define MG_MOTION_ATTR_FILE 0x4 // read from a data file, not from the character's model

#endif
