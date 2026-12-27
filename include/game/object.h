#ifndef _GAME_OBJECT_H_
#define _GAME_OBJECT_H_

#include "common.h"

#define OM_OBJ_TAG 31000 // tag of memory that is freed together with the objects

#define OM_STAT_FREE 0x1 // unused entry

#define OM_STAT_NO_PAUSE 0x20 // keeps running during that pause

#define OM_STAT_NO_ALL_PAUSE 0x80 // keeps running during omAllPause

typedef void (*omObjFunc)(struct om_obj_data *);

#define OM_STAT_ALL_PAUSE 0x40 // stopped by omAllPause

#define OM_STAT_PAUSE 0x10 // stopped by the pause of a minigame or the debug menu

#define OM_GET_WORK_PTR(object, type) ((type *)(&((object)->work[0])))

#define OM_OVLSTAT_FRAMEBUF_2 0x40 // two frame buffers

#define OM_OVLSTAT_FRAMEBUF_3 0x80 // three frame buffers

#define OM_OVLSTAT_LARGE_BUF 0x1 // large buffers for the graphics

#define OM_OVLSTAT_BOARD 0x2 // small buffers, and the reverb of the board

#define OM_OVLSTAT_MINIGAME 0x4 // large buffers, the reverb of the minigame, and Start pauses

#define OM_OVLSTAT_PAUSE 0x10 // creates the object for the pause

#define OM_OVLSTAT_PRACTICE_QUIT 0x20 // creates the object that ends a practice game

#define OM_OVLSTAT_REVERB_1 0x100 // 0x100 to 0x1000: this type of reverb

#define OM_OVLSTAT_REVERB_2 0x200

#define OM_OVLSTAT_REVERB_3 0x400

#define OM_OVLSTAT_REVERB_4 0x800

#endif
