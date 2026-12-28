extern f32 minigameStadiumMinigameResultsScreen_PlayerPosX2[];
extern Object *minigameStadiumMinigameResultsScreen_PlayerEndPtr[4];
extern s32 minigameStadiumMinigameResultsScreen_EndWait;
extern s16 minigameStadiumMinigameResultsScreen_DigitAnim;
extern s16 minigameStadiumMinigameResultsScreen_PlusAnim;
extern s16 minigameStadiumMinigameResultsScreen_MinusAnim;
extern s16 minigameStadiumMinigameResultsScreen_CoinDigitAnim;
// Set, but never read.
extern s8 minigameStadiumMinigameResultsScreen_RankLast;
extern s32 minigameStadiumMinigameResultsScreen_EndF;

typedef struct PlayerEnd {
    /* 0x00 */ char pad_00[2];
    /* 0x02 */ u16 flags;
    /* 0x04 */ char pad_04[4];
    /* 0x08 */ s16 coinBonus;
    /* 0x0A */ char pad_0A[0x1A];
    /* 0x24 */ s16 model;
    /* 0x26 */ char pad_26[0x2E];
    /* 0x54 */ s16 winMot;
    /* 0x56 */ s16 loseMot;
} PlayerEnd;

typedef struct PlayerObjs {
    /* 0x00 */ char pad_00[4];
    /* 0x04 */ Object *player[4];
} PlayerObjs;

typedef struct PlayerRank {
    /* 0x00 */ s8 playerNo;
    /* 0x01 */ s8 rank;
    /* 0x02 */ char pad_02[6];
    /* 0x08 */ s16 coinBonus;
} PlayerRank;

typedef struct PlayerFall {
    /* 0x00 */ char pad_00[0x6];
    /* 0x06 */ s16 coinOld;
    /* 0x08 */ s16 coinBonus;
    /* 0x0A */ s16 coinNew;
    /* 0x0C */ Vec3f pos;
    /* 0x18 */ char pad_18[0xC];
    /* 0x24 */ s16 model;
} PlayerFall;

typedef struct PlayerClimb {
    /* 0x00 */ char pad_00[0x6];
    /* 0x06 */ s16 coinOld;
    /* 0x08 */ s16 coinBonus;
    /* 0x0A */ s16 coinNew;
    /* 0x0C */ Vec3f pos;
    /* 0x18 */ char pad_18[0xC];
    /* 0x24 */ s16 model;
    /* 0x26 */ char pad_26[0x4A];
    /* 0x70 */ s32 coinShown;
    /* 0x74 */ s32 riseCount;
} PlayerClimb;

typedef struct PlayerModel {
    /* 0x00 */ s8 playerNo;
    /* 0x01 */ char pad_01[0x23];
    /* 0x24 */ s16 model;
    /* 0x26 */ s16 nameModel;
    /* 0x28 */ char pad_28[0x28];
    /* 0x50 */ s16 waitMot;
    /* 0x52 */ s16 climbMot;
    /* 0x54 */ s16 winMot;
    /* 0x56 */ s16 loseMot;
    /* 0x58 */ s16 jumpMot;
} PlayerModel;

typedef struct CharFile {
    /* 0x00 */ s16 dir[6];
    /* 0x0C */ u8 nameFile[6];
} CharFile;

extern CharFile minigameStadiumMinigameResultsScreen_CharFileTbl;

typedef struct PlayerSprite {
    /* 0x00 */ char pad_00[0x28];
    /* 0x28 */ u16 plusSprite;
    /* 0x2A */ u16 minusSprite;
    /* 0x2C */ u16 plusDigits[4];
    /* 0x34 */ u16 minusDigits[4];
    /* 0x3C */ char pad_3C[8];
    /* 0x44 */ u16 coinSprite[3];
} PlayerSprite;

// flags 1 = coins won, 2 = coins lost, 0x40 = jumping to the next stack, 0x80 = no change, 0x100 = all coins shown,
// 0x400 = number shown, 0x800 = done.
typedef struct PlayerWork {
    /* 0x00 */ s8 playerNo;
    /* 0x02 */ u16 flags;
    /* 0x04 */ char pad_04[8];
    /* 0x0C */ f32 posX;
    /* 0x10 */ f32 posY;
    /* 0x14 */ f32 posZ;
    /* 0x18 */ char pad_18[0xC];
    /* 0x24 */ s16 model;
    /* 0x26 */ s16 nameModel;
    /* 0x28 */ char pad_28[0x52];
    /* 0x7A */ u8 seF;
} PlayerWork;

typedef struct ParentWork2 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ Process *player[4];
    /* 0x14 */ Process *stack[4];
} ParentWork2;

typedef struct ResultNumber {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ u16 flags;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ s16 number;
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 z;
    /* 0x18 */ char unk18[0x10];
    /* 0x28 */ u16 plusSprite;
    /* 0x2A */ u16 minusSprite;
    /* 0x2C */ u16 plusDigits[4];
    /* 0x34 */ u16 minusDigits[4];
    /* 0x3C */ s16 digits[4];
} ResultNumber;

typedef struct PlayerDigit {
    /* 0x00 */ char pad_00[8];
    /* 0x08 */ s16 coinBonus;
    /* 0x0A */ char pad_0A[0x34];
    /* 0x3E */ s16 digit1;
    /* 0x40 */ s16 digit2;
    /* 0x42 */ s16 digit3;
} PlayerDigit;

typedef struct PlayerStart {
    /* 0x00 */ s8 playerNo;
    /* 0x01 */ char pad_01[5];
    /* 0x06 */ s16 coinOld;
    /* 0x08 */ char pad_08[4];
    /* 0x0C */ Vec3f pos;
} PlayerStart;
