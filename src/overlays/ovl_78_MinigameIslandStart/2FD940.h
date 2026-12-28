typedef struct SelPos {
    /* 0x00 */ u16 x;
    /* 0x02 */ u16 y;
} SelPos; // size 0x4

typedef struct AnswerPos {
    /* 0x00 */ u16 x;
    /* 0x02 */ u16 y;
} AnswerPos; // size 0x4

typedef struct Unk_800F92C0_MinigameIslandStart {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ char pad_02[0x4];
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ char pad_0C[0xC];
    /* 0x18 */ MBSprSet *unk_18;
} Unk_800F92C0_MinigameIslandStart;

typedef struct CursorOfs {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
} CursorOfs;

typedef struct CursorPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} CursorPos;

typedef struct CursorTarget {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} CursorTarget;

typedef struct CursorStep {
    /* 0x00 */ u16 x;
    /* 0x02 */ u16 y;
} CursorStep;

extern s32 mbCharNameMesTbl[];
extern Object *minigameIslandStart_NokoModel;
extern Object *minigameIslandStart_RaftModel;
extern Object *minigameIslandStart_CharModels[];
extern Object *minigameIslandStart_ShadeModels[];
extern s32 minigameIslandStart_UnusedModel;
extern Object *minigameIslandStart_WaveModel1;
extern Object *minigameIslandStart_WaveModel2;
extern omObjData *minigameIslandStart_WaveObj;
extern omObjData *minigameIslandStart_RiderObj;
extern omObjData *minigameIslandStart_SwayObj;
extern s32 minigameIslandStart_PlayerChar;
extern s32 minigameIslandStart_PartnerChar;
extern Vec3f minigameIslandStart_NokoPos;
extern Vec3f minigameIslandStart_RaftStartPos;
extern s32 *minigameIslandStart_CharMotTbl[];
extern s32 minigameIslandStart_NokoMotTbl[];
extern SelPos minigameIslandStart_CharPosTbl[];
extern AnswerPos minigameIslandStart_AnswerPosTbl[];
extern s32 minigameIslandStart_BackWin;
// Low half of BackWin.
extern s16 minigameIslandStart_BackWinNo;
extern s32 minigameIslandStart_MesWin;
// Low half of MesWin.
extern s16 minigameIslandStart_MesWinNo;
extern s16 D_800F926C_MinigameIslandStart;
extern Unk_800F92C0_MinigameIslandStart *minigameIslandStart_FaceSprites[];
extern s32 minigameIslandStart_CursorSprite;
extern s32 minigameIslandStart_CursorChar;
// Small movement of the cursor around its position.
extern CursorOfs minigameIslandStart_CursorOfs;
extern CursorPos minigameIslandStart_CursorPos;
extern CursorTarget minigameIslandStart_CursorTarget;
extern CursorStep minigameIslandStart_CursorStep;
extern u16 ContBtnRep[];
extern Vec3f minigameIslandStart_RaftPos1;
extern Vec3f minigameIslandStart_RaftPos2;
extern Vec3f minigameIslandStart_RaftBeachPos;
extern Vec3f minigameIslandStart_RaftBackPos;
extern Vec3f minigameIslandStart_PlayerLandPos;
extern Vec3f minigameIslandStart_PartnerLandPos;
