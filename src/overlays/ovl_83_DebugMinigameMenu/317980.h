#include "common.h"

void debugMinigameMenu_CharSelMain(void);
void print8(u16, u16, s32);
extern s32 fontcolor;
// Copy of the players that the options change.
extern GW_PLAYER debugMinigameMenu_Players[4]; //struct of size 0x30?

extern s16 omDbgMgOvl;
extern u8 omDbgMgMode;
extern s16 D_800F370E;
extern s16 gNumOfControllers;
extern char *debugMinigameMenu_ComNameTbl[];
extern char *debugMinigameMenu_LevelNameTbl[];
extern char *debugMinigameMenu_CharNameTbl[];
extern s16 debugMinigameMenu_Page;
extern s16 debugMinigameMenu_Row;
extern s16 debugMinigameMenu_OptionRow;
extern s16 debugMinigameMenu_OptionPlayer;
// 0 = a player is chosen, 1 = the values of the player are changed.
extern s16 debugMinigameMenu_OptionEditF;
extern u8 debugMinigameMenu_CharOkF[4];
extern u8 debugMinigameMenu_CharUsedF[6];
// Set, but never read.
extern s16 debugMinigameMenu_CharUnused[4];
extern u8 debugMinigameMenu_ExitF;
extern u16 debugMinigameMenu_CursorSprite;
extern f32 debugMinigameMenu_CharRotY[];

typedef struct DebugOption {
    /* 0x00 */ u8 unk00[4];
    /* 0x04 */ s32 max;
    /* 0x08 */ s32 min;
    /* 0x0C */ char *format;
} DebugOption;

extern DebugOption debugMinigameMenu_OptionTbl[];
