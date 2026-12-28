#include "common.h"

void boardIntro_Main(void);
void boardIntro_ObjInit(void);
void boardIntro_BackInit(void);
void MBSprSlotScaleSet(s32, f32, f32);
s32 boardIntro_LogoCreate(s32);
s32 boardIntro_LogoNop(void);
void boardIntro_ExitWatch(omObjData *obj);
extern u8 D_801102B0_BoardIntro;
extern s16 D_800FDA60_ovl62[];

typedef struct LogoPos {
    s16 x;
    s16 y;
} LogoPos;

s32 MBSprSlotCreate(s32 dataNum, u16 prio, s16 x, s16 y);
extern LogoPos boardIntro_LogoPosTbl[];
extern u8 D_801102B0_BoardIntro;

typedef struct PipePos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} PipePos; // size 0xC

typedef struct KinopioPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} KinopioPos;

extern s32 mbCharNameMesTbl[];
extern s32 boardIntro_StatusF;
extern s32 boardIntro_LetterF;
extern s32 boardIntro_DiceF;
extern s32 boardIntro_LogoBackNoTbl[];
extern s32 boardIntro_PipeBackNoTbl[];
extern s32 boardIntro_BoardNameTbl[];
extern PipePos boardIntro_PipePosTbl[];
extern KinopioPos boardIntro_KinopioPos;
extern Vec3f boardIntro_PlayerPosTbl[][4];
extern s32 boardIntro_GreetMesTbl[];
extern s32 boardIntro_CharMotTbl[];
extern s32 boardIntro_LogoFileTbl[];
extern s32 boardIntro_LogoFuncTbl[];
extern f64 D_800FD990_BoardIntro;
extern f64 D_800FD998_BoardIntro;
extern f64 D_800FD9A0_BoardIntro;
extern f64 D_800FD9A8_BoardIntro;
extern f64 D_800FD9B0_BoardIntro;
extern f64 D_800FD9B8_BoardIntro;
extern s32 D_800FD9C0_BoardIntro;
extern s32 D_800FD9C4_BoardIntro;
extern f64 D_800FD9C8_BoardIntro;
extern f64 D_800FD9D0_BoardIntro;
extern f64 D_800FD9D8_BoardIntro;
extern f64 D_800FD9E0_BoardIntro;
extern u8 D_801102B0;

typedef struct KinopioJumpWork {
    /* 0x00 */ char pad_00[0x1C];
    /* 0x1C */ f32 y;
    /* 0x20 */ char pad_20[0x14];
    /* 0x34 */ f32 speedY;
} KinopioJumpWork;

typedef struct PlayerJumpWork {
    /* 0x00 */ char pad_00[0x1C];
    /* 0x1C */ f32 y;
    /* 0x20 */ char pad_20[0x14];
    /* 0x34 */ f32 speedY;
    /* 0x38 */ char pad_38[0x14];
    /* 0x4C */ u8 playerNo;
    /* 0x4D */ u8 timer;
} PlayerJumpWork;
extern Vec3f boardIntro_PlayerTalkPosTbl[][4];
extern u8 boardIntro_GreetWinWidthTbl[];
extern u8 boardIntro_GreetWinHeightTbl[];
extern u8 boardIntro_LogoF[];
extern u8 boardIntro_BoardNameLenTbl[];
extern s32 boardIntro_KinopioMotTbl[];
extern Vec3f boardIntro_PlayerDicePosTbl[][4];
