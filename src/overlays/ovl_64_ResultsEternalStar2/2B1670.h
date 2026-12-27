typedef struct ResultPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} ResultPos;

typedef struct FacePos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} FacePos;

typedef struct StarBackup {
    /* 0x00 */ s16 high;
    /* 0x02 */ s16 stars;
} StarBackup;

typedef struct FaceSpr {
    /* 0x00 */ u16 flags;
    /* 0x02 */ char pad_02[0x4];
    /* 0x06 */ s16 prio;
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ f32 scale;
} FaceSpr;

typedef struct LoserFaceSpr {
    /* 0x00 */ u16 flags;
    /* 0x02 */ char pad_02[0x6];
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ f32 scale;
} LoserFaceSpr;

extern s32 resultsEternalStar2_CoinSoundTimer;
extern s32 resultsEternalStar2_StatusMoveTbl[];
extern char *resultsEternalStar2_TitleText;
extern ResultPos resultsEternalStar2_TitlePos;
extern ResultPos resultsEternalStar2_RankPosTbl[];
extern ResultPos resultsEternalStar2_RankPosTbl2[];
extern ResultPos resultsEternalStar2_FacePosTbl[];
extern FacePos resultsEternalStar2_FacePosTbl2[];
extern ResultPos resultsEternalStar2_StarIconPosTbl[];
extern ResultPos resultsEternalStar2_CoinIconPosTbl[];
extern ResultPos resultsEternalStar2_CoinIconPosTbl2[];
extern ResultPos resultsEternalStar2_ValuePosTbl[];
extern ResultPos resultsEternalStar2_ValuePosTbl2[];
extern s32 resultsEternalStar2_FaceFileTbl[];
extern s32 resultsEternalStar2_RouletteMesTbl[];
extern s32 resultsEternalStar2_PlayerCoin[];
// CoinTotal, but not more than still fits into the box.
extern s32 resultsEternalStar2_CoinTotalFit;
extern s32 resultsEternalStar2_StarTotal;
extern void *resultsEternalStar2_StarTrail[];
extern StarBackup resultsEternalStar2_StarBackup[];
extern s16 resultsEternalStar2_TitleGroup;
extern s32 resultsEternalStar2_RankGroup;
// Lower half of RankGroup.
extern s16 resultsEternalStar2_RankGroupNo;
extern s32 resultsEternalStar2_RankAnim[];
// Entry 3 of FaceSpr.
extern LoserFaceSpr *resultsEternalStar2_LoserFaceSpr;
// Moving faces of the first and the last player.
extern FaceSpr *resultsEternalStar2_FaceSpr[];
extern s32 resultsEternalStar2_FaceBackSpr[];
// Entry 3 of FaceBackSpr.
extern s32 resultsEternalStar2_LoserFaceBackSpr;
// Pictures of the second and third player.
extern void *resultsEternalStar2_FacePicSpr[];
extern s32 resultsEternalStar2_StarIconGroup;
// Lower half of StarIconGroup.
extern s16 resultsEternalStar2_StarIconGroupNo;
extern s32 resultsEternalStar2_StarIconAnim;
extern s32 resultsEternalStar2_CoinIconGroup;
// Lower half of CoinIconGroup.
extern s16 resultsEternalStar2_CoinIconGroupNo;
extern s32 resultsEternalStar2_CoinIconAnim;
extern s32 resultsEternalStar2_KeyWin;
// Lower half of KeyWin.
extern s16 resultsEternalStar2_KeyWinNo;
extern GAMEMES resultsEternalStar2_TitleMes;
// Stars of the four players, then their coins.
extern GAMEMES resultsEternalStar2_ValueMes[];
extern Vec3f resultsEternalStar2_KuriboGoal;
