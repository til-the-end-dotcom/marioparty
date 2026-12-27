typedef struct HuDbgGlyph {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ char pad_01[0x7];
} HuDbgGlyph; // size 0x8

extern f64 D_800CA6E0;
extern f64 D_800CA6E8;
extern f64 D_800CA6F0;
extern s16 HuDbgFieldNum; // fields that the current window has so far
extern s16 HuDbgHookModelId;
extern HuDbgField HuDbgFieldTbl[];
extern s16 D_800EE958;
extern u16 ContBtnRep;
extern u16 HuDbgCursorTime;
extern s16 HuDbgBackLevel;
extern u8 HuDbgPalDark[][2];
extern u8 mainfs_ROM_START[]; // ROM address of the files of the game, here the end of the font
extern u8 D_31BFE0[]; // ROM address of the debug font
