typedef struct Unk_800D87D8 {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ char pad_01[0x25];
} Unk_800D87D8; // size 0x26

typedef struct Unk_800C5750 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
} Unk_800C5750; // size 0xC

typedef struct Unk_800D8722 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
} Unk_800D8722;

typedef struct Unk_800ED610 {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
} Unk_800ED610;

typedef struct Unk_800ED72C {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
} Unk_800ED72C;

extern s16 townStatusWin[4];
extern s32 townStatusScroll;
extern u16 D_800D872E;
extern s32 townStatusScrollTime;
extern char townStatusBoardStr[8][20];
extern char townStatusCoinStr[6];
extern char townStatusStarStr[6];
extern char townStatusItemStr[][18];
extern Unk_800ED610 *townCameraPos;
extern Unk_800ED72C *townCameraRot;
extern u16 townCameraPad;
extern u8 omAllPauseF;
extern TextWindow *HuWinData;

typedef struct Unk_800C5730 {
    /* 0x00 */ u8 *unk_00;
    /* 0x04 */ u8 unk_04;
} Unk_800C5730; // sizeof 8

