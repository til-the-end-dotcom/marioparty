typedef struct CoinModelNo {
    /* 0x00 */ s16 no;
    /* 0x02 */ char pad_02[0x2];
} CoinModelNo; // size 0x4

typedef struct NokoPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} NokoPos;

extern s32 mbCharNameMesTbl[];
extern s32 unknownEndGameBonuses1_FlashModel;
extern Vec3f unknownEndGameBonuses1_PlayerPosTbl[];
extern NokoPos unknownEndGameBonuses1_NokoPos;
extern s32 unknownEndGameBonuses1_CharMotTbl[];
// Lower half of CoinModel.
extern CoinModelNo unknownEndGameBonuses1_CoinModelNo[];
// Played until the winner is known.
extern s16 unknownEndGameBonuses1_AnnounceSe;
extern s16 unknownEndGameBonuses1_StarSe;
extern Vec3f unknownEndGameBonuses1_FinalPosTbl[];
extern Vec3f unknownEndGameBonuses1_WinnerPos;
