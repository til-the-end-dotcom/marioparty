typedef struct Unk_800ED4B0 {
    /* 0x00 */ char pad_00[0x8];
    /* 0x08 */ s8 unk_08;
    /* 0x09 */ char pad_09[0x1B];
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ char pad_28[0x2];
    /* 0x2A */ s16 unk_2A;
    /* 0x2C */ char pad_2C[0x250];
} Unk_800ED4B0; // size 0x27C

typedef struct Unk_800F9187_MinigameIslandFinish {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ char pad_01[0x8];
    /* 0x09 */ s8 unk_09;
} Unk_800F9187_MinigameIslandFinish;

extern s32 mbCharNameMesTbl[];
extern Unk_800ED4B0 *HuWinData;
extern s32 minigameIslandFinish_RaceF;
extern Vec3f minigameIslandFinish_NokoStartPos;
extern Vec3f minigameIslandFinish_NokoPos;
extern Vec3f minigameIslandFinish_PlayerStartPos;
extern Vec3f minigameIslandFinish_PlayerPos;
extern Vec3f minigameIslandFinish_KinopioStartPos;
extern Vec3f minigameIslandFinish_KinopioPos;
extern s32 minigameIslandFinish_PlayerMotTbl[];
extern s32 minigameIslandFinish_PraiseMesTbl[];
extern s32 minigameIslandFinish_StatusWin;
typedef struct Unk_800429CC_MinigameIslandFinish {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ char pad_02[0x4];
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
} Unk_800429CC_MinigameIslandFinish;

Unk_800429CC_MinigameIslandFinish *MBCharFilmCreate(s16 arg0, s16 arg1);
void MBCharFilmKill(Unk_800429CC_MinigameIslandFinish *);

extern Unk_800429CC_MinigameIslandFinish *minigameIslandFinish_StatusSprite;
extern Vec3f minigameIslandFinish_PresentEndPos;
extern Object *minigameIslandFinish_NokoModel;
extern Object *minigameIslandFinish_PlayerModel;
extern Object *minigameIslandFinish_KinopioModel;
extern Object *minigameIslandFinish_CloudModel;
// Little cloud that carries the name of the new minigame.
extern Object *minigameIslandFinish_PresentModel;
// The island game that is in the save memory, for the question before overwriting it.
extern GWQUEST minigameIslandFinish_SaveQuest;
extern Unk_800F9187_MinigameIslandFinish D_800F9187_MinigameIslandFinish;
extern s16 minigameIslandFinish_PresentSprGrp[];
extern s16 minigameIslandFinish_PresentLineNo[];
extern s16 minigameIslandFinish_PresentLineLen[];
extern GAMEMES minigameIslandFinish_PresentGMes;
extern s16 minigameIslandFinish_PresentSprGrp2[];
extern s32 minigameIslandFinish_KinopioMotTbl[];
extern s32 minigameIslandFinish_NokoMotTbl[];
extern char minigameIslandFinish_NumFmt[];
extern char minigameIslandFinish_AllClearIcon[];
extern char minigameIslandFinish_NotClearIcon[];
extern Vec3f minigameIslandFinish_KinopioFarPos;
extern Vec3f minigameIslandFinish_KinopioArcPosTbl[];
extern Vec3f minigameIslandFinish_CloudEndPosTbl[];
extern u8 minigameIslandFinish_PraiseMesLenTbl[];
