#ifndef _GAME_MGOBJ_H_
#define _GAME_MGOBJ_H_

#include "common.h"

#define MG_OBJ_NO_WALL 0x02 // nothing is stopped by its sides
#define MG_OBJ_AREA 0x04 // its sides are only checked inside of its bounds
#define MG_OBJ_BOX 0x08 // a room, players stay inside
#define MG_OBJ_BOX_WALL 0x10 // a solid box, players stay outside
#define MG_OBJ_NO_BOUNCE 0x20
#define MG_OBJ_SHAPE_ANY (MG_OBJ_BOX_WALL | MG_OBJ_BOX | MG_OBJ_NO_WALL) // no faces to check
#define MG_OBJ_TILT 0x80 // tilts what stands on it

#define FLOOR_NONE -65536.0f
#define MG_HEIGHT_NONE 65536.0f

// Work of a floor or wall object. Minigames may use a longer one of their own.
typedef struct MgObjWork {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 flags;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ u8 type; // 2: players sink in
    /* 0x05 */ u8 no;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ f32 slowdown;
    /* 0x0C */ f32 tiltScale;
    /* 0x10 */ f32 topY;
    /* 0x14 */ f32 height;
    /* 0x18 */ f32 minX;
    /* 0x1C */ f32 minZ;
    /* 0x20 */ f32 maxX;
    /* 0x24 */ f32 maxZ;
} MgObjWork;

typedef struct HmfHitCircle {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 radius;
} HmfHitCircle;

#define VEL_Y_GROUNDED 1000.0f // velY of a player who stands on the floor

#endif
