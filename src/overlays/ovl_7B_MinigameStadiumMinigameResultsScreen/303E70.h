typedef struct PlayerCoin {
    /* 0x00 */ char pad_00[0x6];
    /* 0x06 */ s16 coinOld;
    /* 0x08 */ s16 coinBonus;
} PlayerCoin;

typedef struct PlayerState {
    /* 0x00 */ char pad_00[0x2];
    /* 0x02 */ s16 flags;
    /* 0x04 */ char pad_04[0x2];
    /* 0x06 */ s16 coinOld;
    /* 0x08 */ s16 coinBonus;
    /* 0x0A */ char pad_0A[0x70];
    /* 0x7A */ s8 seF;
} PlayerState;

typedef struct ResultProcess {
    /* 0x00 */ char pad_00[0x4];
    /* 0x04 */ Process *player[4];
    /* 0x14 */ Process *stack[4];
    /* 0x24 */ Process *coin[4];
} ResultProcess; // sizeof 0x34

typedef struct StackNo {
    /* 0x00 */ char pad_00[0x2];
    /* 0x02 */ s8 playerNo;
} StackNo;

typedef struct CoinNo {
    /* 0x00 */ char pad_00[0x2];
    /* 0x02 */ s8 playerNo;
} CoinNo;

typedef struct PlayerState2 {
    /* 0x00 */ char pad_00[0x8];
    /* 0x08 */ s16 coinBonus;
    /* 0x0A */ char pad_0A[0x70];
    /* 0x7A */ s8 seF;
} PlayerState2;

typedef struct PlayerState3 {
    /* 0x00 */ char pad_00[0x8];
    /* 0x08 */ s16 coinBonus;
    /* 0x0A */ char pad_0A[0x70];
    /* 0x7A */ s8 seF;
} PlayerState3;

typedef struct PlayerState4 {
    /* 0x00 */ char pad_00[0x8];
    /* 0x08 */ s16 coinBonus;
    /* 0x0A */ char pad_0A[0x70];
    /* 0x7A */ s8 seF;
} PlayerState4;

extern f32 minigameStadiumMinigameResultsScreen_StackPosTbl[];
extern s32 minigameStadiumMinigameResultsScreen_StackFullTbl[];
extern ResultProcess *minigameStadiumMinigameResultsScreen_Process;
extern s8 *minigameStadiumMinigameResultsScreen_PlayerNoPtr[4];
extern StackNo *minigameStadiumMinigameResultsScreen_StackNoPtr[4];
extern CoinNo *minigameStadiumMinigameResultsScreen_CoinNoPtr[4];
extern Process *minigameStadiumMinigameResultsScreen_StackProcess;
extern Process *minigameStadiumMinigameResultsScreen_ParentProcess;
extern PlayerCoin *minigameStadiumMinigameResultsScreen_PlayerCoinPtr[];
// The next three variables are its other elements.
extern PlayerState *minigameStadiumMinigameResultsScreen_PlayerStatePtr[];
extern PlayerState2 *minigameStadiumMinigameResultsScreen_PlayerState2Ptr;
extern PlayerState3 *minigameStadiumMinigameResultsScreen_PlayerState3Ptr;
extern PlayerState4 *minigameStadiumMinigameResultsScreen_PlayerState4Ptr;
// Four values, set but never read.
extern s32 minigameStadiumMinigameResultsScreen_StackWork;
extern s8 minigameStadiumMinigameResultsScreen_PageOld;
extern u16 minigameStadiumMinigameResultsScreen_EndTime;
extern s32 minigameStadiumMinigameResultsScreen_CoinShown;
extern s16 minigameStadiumMinigameResultsScreen_StackModel;
extern s16 minigameStadiumMinigameResultsScreen_CoinModel;
extern s8 minigameStadiumMinigameResultsScreen_CoinLandF;
extern s8 minigameStadiumMinigameResultsScreen_StartF;
extern s16 minigameStadiumMinigameResultsScreen_SparkleAnim;
extern s32 minigameStadiumMinigameResultsScreen_EndF;

// One stack of up to 20 coins. A player has four of them.
typedef struct Stack {
    /* 0x00 */ char pad_00[2];
    /* 0x02 */ s8 playerNo;
    /* 0x03 */ s8 stackNo;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ char pad_10[0x38];
    /* 0x48 */ Vec3f scale;
    /* 0x54 */ char pad_54[2];
    /* 0x56 */ s16 model;
} Stack;
extern u16 ContBtn[4];

typedef struct StackPage {
    /* 0x00 */ u16 flags;
    /* 0x02 */ char pad_02[0x52];
    /* 0x54 */ s16 page;
} StackPage;

typedef struct PlayerRise {
    /* 0x00 */ char pad_00[0x2];
    /* 0x02 */ u16 flags;
    /* 0x04 */ char pad_04[0x4];
    /* 0x08 */ s16 coinBonus;
    /* 0x0A */ s16 coinNew;
    /* 0x0C */ char pad_0C[0x64];
    /* 0x70 */ s32 coinShown;
    /* 0x74 */ s32 riseCount;
} PlayerRise;

// flags 1, 2, 4, 8 = a stack is full, 0x10 = the stacks are changing places, 0x40 to 0x200 = a stack is empty, 0x400 =
// done.
typedef struct StackCtrlInit {
    /* 0x00 */ s16 flags;
    /* 0x02 */ s8 playerNo;
    /* 0x03 */ s8 stackNo;
    /* 0x04 */ char pad_04[0x50];
    /* 0x54 */ s16 page;
    /* 0x56 */ char pad_56[0x32];
    /* 0x88 */ Process *process[4];
} StackCtrlInit;

typedef struct ParentWork {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ Process *process[4];
} ParentWork;

typedef struct StackCtrl {
    /* 0x00 */ u16 flags;
    /* 0x02 */ char pad_02[0x52];
    /* 0x54 */ u16 page;
    /* 0x56 */ char pad_56[0x32];
    /* 0x88 */ Process *process[4];
} StackCtrl;

typedef struct ParentObj {
    /* 0x00 */ char pad_00[4];
    /* 0x04 */ Object *player[4];
    /* 0x14 */ Object *stack[4];
} ParentObj;

typedef struct ResultCoins {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ s8 player;
    /* 0x03 */ char unk03;
    /* 0x04 */ f32 x;
    /* 0x08 */ char unk08[4];
    /* 0x0C */ f32 z;
    /* 0x10 */ f32 y[10];
    /* 0x38 */ s16 count;
    /* 0x3C */ Vec3f rot;
    /* 0x48 */ Vec3f scale;
    /* 0x54 */ char unk54[2];
    /* 0x56 */ u16 ids[10];
} ResultCoins;

typedef struct ResultPlayer {
    /* 0x00 */ s8 player;
    /* 0x02 */ u16 flags;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ s16 coins;
    /* 0x0A */ char unk0A[6];
    /* 0x10 */ f32 y;
    /* 0x14 */ char unk14[0x5C];
    /* 0x70 */ s32 shown;
} ResultPlayer;

typedef struct StackPage2 {
    /* 0x00 */ u16 flags;
    /* 0x02 */ char pad_02[0x52];
    /* 0x54 */ s16 page;
} StackPage2;

typedef struct PlayerDrop {
    /* 0x00 */ char pad_00[6];
    /* 0x06 */ s16 coinOld;
    /* 0x08 */ s16 coinBonus;
    /* 0x0A */ s16 coinNew;
    /* 0x0C */ char pad_0C[0x6C];
    /* 0x78 */ s16 dropCount;
} PlayerDrop;
