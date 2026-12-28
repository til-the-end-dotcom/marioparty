typedef struct CharDelay {
    /* 0x00 */ s32 frames[6];
} CharDelay;

// The other endings start this part themselves.
extern void (*yoshisTropicalIslandEndingScene_StarFuncTbl[])(void);
extern void (*yoshisTropicalIslandEndingScene_EndingFuncTbl[])(void);
extern s32 yoshisTropicalIslandEndingScene_ClearFlagTbl[];
extern u8 yoshisTropicalIslandEndingScene_BoardNo;
