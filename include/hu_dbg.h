#ifndef _HU_DBG_H_
#define _HU_DBG_H_

// Debug windows, 156F0.c.
typedef struct HuDbgWin {
    /* 0x00 */ u8 prio; // 0: end of the list, 0xFF: not used
    /* 0x01 */ u8 next;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 width;
    /* 0x08 */ s16 height;
    /* 0x0A */ s16 scaleX; // 0x400: normal
    /* 0x0C */ s16 scaleY;
    /* 0x0E */ s16 cursorX; // place of the next character
    /* 0x10 */ s16 cursorY;
    /* 0x12 */ s16 marginX;
    /* 0x14 */ s16 marginY;
    /* 0x16 */ s16 lineHeight;
    /* 0x18 */ s32 unk_18[4];
    /* 0x28 */ s16 fieldNo; // selected field, -1: none
    /* 0x2A */ s16 attr; // 1: always bright
    /* 0x2C */ void *image; // 4 bits for each dot
    /* 0x30 */ void (*func)(s16); // writes the text
} HuDbgWin; // sizeof 0x34

// A part of the text that can be selected.
typedef struct HuDbgField {
    /* 0x00 */ s16 left;
    /* 0x02 */ s16 top;
    /* 0x04 */ u16 right;
    /* 0x06 */ u16 bottom;
} HuDbgField; // sizeof 0x8

extern HuDbgWin HuDbgWinTbl[]; // number 0 is the start of the list, 1 its end
extern s16 HuDbgWinNo; // window whose function runs

#endif
