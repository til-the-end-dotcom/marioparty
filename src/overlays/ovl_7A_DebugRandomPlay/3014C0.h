typedef struct MgGroup {
    /* 0x00 */ u8 group1;
    /* 0x01 */ u8 group2;
    /* 0x02 */ u8 group3;
    /* 0x03 */ u8 group4;
    /* 0x04 */ char pad_04[0xC];
} MgGroup; // size 0x10

// Colors of the two lights. allComF starts every minigame at once when there are only computer players.
typedef struct LightWork {
    /* 0x00 */ u8 r1;
    /* 0x01 */ u8 g1;
    /* 0x02 */ u8 b1;
    /* 0x03 */ u8 r2;
    /* 0x04 */ u8 g2;
    /* 0x05 */ u8 b2;
    /* 0x06 */ u16 allComF;
} LightWork;

extern s16 D_800F370E;
extern MgGroup debugRandomPlay_GroupTbl[];
extern LightWork debugRandomPlay_Light;
extern u16 debugRandomPlay_ReadyF;
// Never set. The result of InitSprite is not stored.
extern s16 debugRandomPlay_FaceAnim;
extern s16 debugRandomPlay_IconAnim;
extern s16 debugRandomPlay_DigitAnim;
extern s16 debugRandomPlay_LetterAnim;
extern u16 debugRandomPlay_LetterSprite[][4];
extern u8 debugRandomPlay_MgIndex;
extern s16 debugRandomPlay_TitleWin;
extern s16 debugRandomPlay_MesWin;
extern s16 debugRandomPlay_CoinBonus[];
extern Gfx *debugRandomPlay_WaterDL[];
extern Vtx *debugRandomPlay_WaterVtx[];
extern s32 debugRandomPlay_WaterModel;
extern f32 debugRandomPlay_WaveLength;
extern f32 debugRandomPlay_WavePeriod;
extern f32 debugRandomPlay_WaveHeight;
extern f32 debugRandomPlay_WaveTime;

typedef struct Vec2s_DebugRandomPlay {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} Vec2s_DebugRandomPlay;

extern Vec2s_DebugRandomPlay debugRandomPlay_PanelPosX[];
extern Vec2s_DebugRandomPlay debugRandomPlay_PanelPosY[];

// state 1 = not in the game. mgNo is the number of the minigame plus 1.
typedef struct MgData {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 mgNo;
    /* 0x02 */ u8 unk_02;
    /* 0x04 */ s32 ovl;
    /* 0x08 */ u16 nameMes;
    /* 0x0C */ char *name;
} MgData;

extern MgData debugRandomPlay_MgTbl[];
extern u16 debugRandomPlay_StartF;
extern u16 ContBtn[4];
