// state 1 = not in the game. mgNo is the number of the minigame plus 1.
typedef struct MgData {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 mgNo;
    /* 0x02 */ u8 unk_02;
    /* 0x04 */ s32 ovl;
    /* 0x08 */ u16 nameMes;
    /* 0x0C */ char *name;
} MgData; // size 0x10

typedef struct MgGroup {
    /* 0x00 */ u8 group1;
    /* 0x01 */ u8 group2;
    /* 0x02 */ u8 group3;
    /* 0x03 */ u8 group4;
    /* 0x04 */ char pad_04[0xC];
} MgGroup; // size 0x10

extern s16 gNumOfControllers;
extern MgData debugSequentialPlay_MgTbl[];
extern MgGroup debugSequentialPlay_GroupTbl[];
extern u8 debugSequentialPlay_LightColorTbl[];
extern u16 debugSequentialPlay_AllComF;
extern u16 debugSequentialPlay_ReadyF;
extern u16 debugSequentialPlay_ExitF;
// Never set. The result of InitSprite is not stored.
extern s16 debugSequentialPlay_FaceAnim;
extern s16 debugSequentialPlay_IconAnim;
extern s16 debugSequentialPlay_DigitAnim;
extern s16 debugSequentialPlay_LetterAnim;
extern u16 debugSequentialPlay_LetterSprite[][4];
extern u8 debugSequentialPlay_MgIndex;
extern s16 debugSequentialPlay_TitleWin;
extern s16 debugSequentialPlay_MesWin;
extern s16 debugSequentialPlay_CoinBonus[];
extern Gfx *debugSequentialPlay_WaterDL[];
extern Vtx *debugSequentialPlay_WaterVtx[];
extern s32 debugSequentialPlay_WaterModel;
extern f32 debugSequentialPlay_WaveLength;
extern f32 debugSequentialPlay_WavePeriod;
extern f32 debugSequentialPlay_WaveHeight;
extern f32 debugSequentialPlay_WaveTime;

typedef struct LightWork {
    /* 0x00 */ s16 lightNo;
    /* 0x02 */ u16 colorStart[3];
    /* 0x08 */ u16 colorEnd[3];
    /* 0x0E */ s16 step[3];
    /* 0x14 */ u8 backF[3];
    /* 0x17 */ s8 color[3];
    /* 0x1C */ f32 time;
    /* 0x20 */ f32 speed;
    /* 0x24 */ u8 endF[3];
    /* 0x27 */ u8 unk_27;
} LightWork; // sizeof 0x28
extern u16 ContBtn[4];
extern u16 debugSequentialPlay_StartF;

typedef struct Vec2s_DebugSequentialPlay {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} Vec2s_DebugSequentialPlay;

extern Vec2s_DebugSequentialPlay debugSequentialPlay_PanelPosX[];
extern Vec2s_DebugSequentialPlay debugSequentialPlay_PanelPosY[];
