typedef struct ResultPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} ResultPos;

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
    /* 0x02 */ char pad_02[0xA];
    /* 0x0C */ f32 scale;
} LoserFaceSpr;

extern s32 resultsScene_CoinSoundTimer;
extern s32 resultsScene_StatusMoveTbl[];
extern char *resultsScene_TitleText;
extern ResultPos resultsScene_TitlePos;
extern ResultPos resultsScene_RankPosTbl[];
extern ResultPos resultsScene_RankPosTbl2[];
extern ResultPos resultsScene_FacePosTbl[];
extern ResultPos resultsScene_FacePosTbl2[];
extern ResultPos resultsScene_StarIconPosTbl[];
extern ResultPos resultsScene_CoinIconPosTbl[];
extern ResultPos resultsScene_CoinIconPosTbl2[];
extern ResultPos resultsScene_ValuePosTbl[];
extern ResultPos resultsScene_ValuePosTbl2[];
extern s32 resultsScene_FaceFileTbl[];
extern s32 resultsScene_RouletteMesTbl[];
// CoinTotal, but not more than still fits into the box.
extern s32 resultsScene_CoinTotalFit;
extern void *resultsScene_StarTrail[];
extern StarBackup resultsScene_StarBackup[];
extern s16 resultsScene_TitleGroup;
extern s32 resultsScene_RankGroup;
// Lower half of RankGroup.
extern s16 resultsScene_RankGroupNo;
extern s32 resultsScene_RankAnim[];
// Moving faces of the first and the last player.
extern FaceSpr *resultsScene_FaceSpr[];
// Entry 3 of FaceSpr.
extern LoserFaceSpr *resultsScene_LoserFaceSpr;
extern s32 resultsScene_FaceBackSpr[];
// Entry 3 of FaceBackSpr.
extern s32 resultsScene_LoserFaceBackSpr;
// Pictures of the second and third player.
extern void *resultsScene_FacePicSpr[];
extern s32 resultsScene_StarIconGroup;
// Lower half of StarIconGroup.
extern s16 resultsScene_StarIconGroupNo;
extern s32 resultsScene_StarIconAnim;
extern s32 resultsScene_CoinIconGroup;
// Lower half of CoinIconGroup.
extern s16 resultsScene_CoinIconGroupNo;
extern s32 resultsScene_CoinIconAnim;
extern s32 resultsScene_KeyWin;
// Lower half of KeyWin.
extern s16 resultsScene_KeyWinNo;
extern GAMEMES resultsScene_TitleMes;
// Stars of the four players, then their coins.
extern GAMEMES resultsScene_ValueMes[];
extern Vec3f resultsScene_KuriboGoal;
