#ifndef _GAME_WINDOW_H_
#define _GAME_WINDOW_H_

#include "common.h"

#define WIN_MAX 14 // the first two are the ends of the list
#define WIN_INSERT_MAX 10

// Members of the sprite group of a window.
#define WIN_SPR_BG 0
#define WIN_SPR_TEXT 1 // to 9, one for each text color
#define WIN_SPR_SYMBOL 10 // characters that are colored pictures
#define WIN_SPR_CURSOR 11
#define WIN_SPR_IMAGE 12 // to 19, HuWinSprAdd
#define WIN_SPR_MAX 20

#define WIN_ATTR_NO_CANCEL 0x1
#define WIN_ATTR_COM_KEY 0x2 // the buttons come from the queue of HuWinComKeyAdd
#define WIN_ATTR_OVERWRITE 0x4 // each character erases what is under it
#define WIN_ATTR_HIDDEN 0x8
#define WIN_ATTR_INPUT_LOCK 0x10
#define WIN_ATTR_ALT_SOUND 0x20 // another sound for going on
#define WIN_ATTR_PAUSE_IGNORE 0x40 // goes on while HuWinPauseF is set

// What a window is doing, HuWinStatGet.
enum {
    WIN_STAT_IDLE,
    WIN_STAT_PRINT,
    WIN_STAT_WAIT, // a 0xFF in the text waits for a button
    WIN_STAT_SCROLL = 5,
    WIN_STAT_CHOICE
};

#endif
