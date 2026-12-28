#include "hu_dbg.h"

extern s8 HuPadStkX;
extern u16 HuPadBtn;
extern u16 HuPadBtnRep;
extern u8 HuPadStkY;
extern s8 ContStkY[];

typedef struct HuTriS16 {
    /* 0x00 */ s16 x0;
    /* 0x02 */ s16 y0;
    /* 0x04 */ s16 z0;
    /* 0x06 */ s16 x1;
    /* 0x08 */ s16 y1;
    /* 0x0A */ s16 z1;
    /* 0x0C */ s16 x2;
    /* 0x0E */ s16 y2;
    /* 0x10 */ s16 z2;
} HuTriS16; // sizeof 0x12
