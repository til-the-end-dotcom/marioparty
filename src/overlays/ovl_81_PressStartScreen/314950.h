typedef struct LetterPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} LetterPos; // size 0xC

typedef struct LetterRot {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} LetterRot; // size 0xC

typedef struct Unk_800ED60C {
    /* 0x00 */ char pad_00[0x4];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ char pad_06[0x1E];
} Unk_800ED60C; // size 0x24

extern u8 slInitF;
extern Unk_800ED60C *espData;
extern u8 WipeColorR;
extern s32 nnRetraceCount;
extern s32 pressStartScreen_LetterMode;
extern s32 pressStartScreen_StartF;
extern Vec3f pressStartScreen_LetterStartPosTbl[];
extern f32 pressStartScreen_LetterStartRotTbl[];
extern f32 pressStartScreen_LetterDelayTbl[];
extern s32 pressStartScreen_LetterTime;
extern f32 pressStartScreen_WaveTime;
extern Process *pressStartScreen_MainProcess;
extern s16 pressStartScreen_LogoSprGrp;
extern s16 pressStartScreen_BackSprGrp;
extern s16 pressStartScreen_TMSprGrp;
extern omObjData *pressStartScreen_RibbonObjR;
extern omObjData *pressStartScreen_RibbonObjL;
extern LetterPos pressStartScreen_LetterPosTbl[];
extern LetterRot pressStartScreen_LetterRotTbl[];
extern u8 omSysPauseEnableFlag;
