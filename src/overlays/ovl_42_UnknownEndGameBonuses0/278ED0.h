typedef struct CoinModelNo {
    /* 0x00 */ s16 no;
    /* 0x02 */ char pad_02[0x2];
} CoinModelNo; // size 0x4

typedef struct NokoPos {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} NokoPos;

typedef struct Unk_800FA1F8_UnknownEndGameBonuses0 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} Unk_800FA1F8_UnknownEndGameBonuses0;

typedef struct Unk_800FA208_UnknownEndGameBonuses0 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} Unk_800FA208_UnknownEndGameBonuses0;

typedef struct Unk_800FA21C_UnknownEndGameBonuses0 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} Unk_800FA21C_UnknownEndGameBonuses0;

extern s32 mbCharNameMesTbl[];
extern s32 unknownEndGameBonuses0_FlashModel;
extern Vec3f unknownEndGameBonuses0_PlayerPosTbl[][4];
extern NokoPos unknownEndGameBonuses0_NokoPos;
extern s32 unknownEndGameBonuses0_CharMotTbl[];
extern f64 D_800FA1A8_UnknownEndGameBonuses0;
extern f64 D_800FA1B0_UnknownEndGameBonuses0;
extern f64 D_800FA1B8_UnknownEndGameBonuses0;
extern f64 D_800FA1C0_UnknownEndGameBonuses0;
extern f64 D_800FA1C8_UnknownEndGameBonuses0;
extern s32 D_800FA1F0_UnknownEndGameBonuses0;
extern s32 D_800FA1F4_UnknownEndGameBonuses0;
extern Unk_800FA1F8_UnknownEndGameBonuses0 D_800FA1F8_UnknownEndGameBonuses0;
extern Unk_800FA208_UnknownEndGameBonuses0 D_800FA208_UnknownEndGameBonuses0;
extern s32 D_800FA218_UnknownEndGameBonuses0;
extern Unk_800FA21C_UnknownEndGameBonuses0 D_800FA21C_UnknownEndGameBonuses0;
extern f64 D_800FA238_UnknownEndGameBonuses0;
extern u8 unknownEndGameBonuses0_BoardNo;
// Lower half of CoinModel.
extern CoinModelNo unknownEndGameBonuses0_CoinModelNo[];
// Played until the winner is known.
extern s16 unknownEndGameBonuses0_AnnounceSe;
extern s16 unknownEndGameBonuses0_StarSe;
extern Vec3f unknownEndGameBonuses0_WinnerPos;
