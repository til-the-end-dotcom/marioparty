typedef struct RankPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} RankPos; // size 0x4

typedef struct FacePos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} FacePos; // size 0x4

typedef struct StarPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} StarPos; // size 0x4

typedef struct CoinPos {
    /* 0x00 */ u16 x;
    /* 0x02 */ u16 y;
} CoinPos; // size 0x4

typedef struct NumPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} NumPos; // size 0x4

typedef struct TitlePos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} TitlePos;

// player holds a player number while RankSet sorts, afterwards it is the row of the player on the board.
typedef struct ResultRank {
               s8 rank;
               s8 player;
} ResultRank;

extern ResultRank unknownResultsScreen_Rank[4];
extern ResultRank unknownResultsScreen_RankOld[4];
extern s8 unknownResultsScreen_ExitF;
extern s8 unknownResultsScreen_SkipF;
extern s8 unknownResultsScreen_SkipOffF;
extern s32 unknownResultsScreen_FaceFileTbl[];
extern char *unknownResultsScreen_TitleStr;
extern TitlePos unknownResultsScreen_TitlePosition;
extern RankPos unknownResultsScreen_RankPosTbl[];
extern FacePos unknownResultsScreen_FacePosTbl[];
extern StarPos unknownResultsScreen_StarPosTbl[];
extern CoinPos unknownResultsScreen_CoinPosTbl[];
extern NumPos unknownResultsScreen_NumPosTbl[];
extern u16 unknownResultsScreen_DigitOfsTbl[][4];
extern s8 unknownResultsScreen_CloseF;
extern s16 unknownResultsScreen_BonusDigitPosTbl[][3];
extern s16 unknownResultsScreen_BonusDigitPosTbl2[][3];
// The player fields of Rank.
extern s8 unknownResultsScreen_RankRow[][2];
extern s32 unknownResultsScreen_BackWin;
// Low half of BackWin. The other names with No are low halves, too.
extern s16 unknownResultsScreen_BackWinNo;
extern s32 unknownResultsScreen_RankSprGrp;
extern s16 unknownResultsScreen_RankSprGrpNo;
extern s32 unknownResultsScreen_FaceSprGrp;
extern s16 unknownResultsScreen_FaceSprGrpNo;
extern s32 unknownResultsScreen_StarSprGrp;
extern s16 unknownResultsScreen_StarSprGrpNo;
extern s32 unknownResultsScreen_StarAnim;
extern s16 unknownResultsScreen_StarAnimNo;
extern s32 unknownResultsScreen_CoinSprGrp;
extern s16 unknownResultsScreen_CoinSprGrpNo;
extern s32 unknownResultsScreen_CoinAnim;
extern s16 unknownResultsScreen_CoinAnimNo;
extern s32 unknownResultsScreen_StarNumSprGrp[];
extern s32 unknownResultsScreen_CoinXSprGrp[];
extern s32 unknownResultsScreen_DigitSprGrp;
extern s16 unknownResultsScreen_DigitSprGrpNo;
extern s32 unknownResultsScreen_DigitAnim;
extern s32 unknownResultsScreen_FrameSprGrp;
extern s16 unknownResultsScreen_FrameSprGrpNo;
extern s32 unknownResultsScreen_FrameAnim;
extern s16 unknownResultsScreen_FrameAnimNo;
extern s32 unknownResultsScreen_BonusSprGrpNew;
