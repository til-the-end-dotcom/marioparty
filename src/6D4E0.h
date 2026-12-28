typedef struct HuWinColor {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
} HuWinColor; // sizeof 3

// Font file. The offsets count from the start of the file.
typedef struct HuWinFont {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s32 symbolOfs; // characters 0x20 to 0x2F, 10x12 pixels with 8 bits
    /* 0x08 */ s32 charOfs; // characters from 0x30, 4 bits per pixel
    /* 0x0C */ u8 palette[0xC8]; // colors of the symbols
} HuWinFont;

extern u16 HuWinPri;
extern u8 HuWinSizeBreakIgnoreF;
extern Process *HuWinUpdateProc;
extern HuWinFont *HuWinSmallFontData;
extern HuWinFont *HuWinFontData;
extern s32 HuWinBGSprData;
extern s32 HuWinTextSprData;
extern u8 omAllPauseF;
