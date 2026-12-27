typedef struct Unk_800D8930 {
    /* 0x00 */ char pad_00[0x4];
    /* 0x04 */ Object *unk_04;
} Unk_800D8930;

// A space that can be reached from here.
typedef struct IslandMove {
    /* 0x00 */ s16 chain;
    /* 0x02 */ s16 space;
} IslandMove; // size 0x4

extern Unk_800D8930 *islandArrow[];
extern Process *islandArrowProc;
extern s8 islandMoveBackF;
extern IslandMove islandMoveTbl[];
extern s8 islandMoveNextF;
extern s8 islandMoveNum;
extern s8 ContStkY[4];
