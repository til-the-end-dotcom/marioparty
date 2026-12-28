#include "common.h"

typedef struct Unk_800429CC_MinigameIslandMenu {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ char pad_02[0x4];
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
} Unk_800429CC_MinigameIslandMenu;

Unk_800429CC_MinigameIslandMenu *MBCharFilmCreate(s16 arg0, s16 arg1);
void MBCharFilmKill(Unk_800429CC_MinigameIslandMenu *);
void HuWinKill(s16);

typedef struct Unk_800ED4B0 {
    /* 0x00 */ char pad_00[0x8];
    /* 0x08 */ s8 unk_08;
    /* 0x09 */ char pad_09[0x1B];
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ char pad_28[0x2];
    /* 0x2A */ s16 unk_2A;
    /* 0x2C */ char pad_2C[0x250];
} Unk_800ED4B0; // size 0x27C

extern Unk_800ED4B0 *HuWinData;
extern Object *minigameIslandMenu_NokoModel;
extern Object *minigameIslandMenu_PlayerModel;
extern s32 minigameIslandMenu_MenuSel;
extern Vec3f minigameIslandMenu_NokoPos;
extern Vec3f minigameIslandMenu_PlayerPos;
extern s32 minigameIslandMenu_HintMesTbl[];
extern s32 minigameIslandMenu_StatusWin;
extern Unk_800429CC_MinigameIslandMenu *minigameIslandMenu_StatusSprite;
// How far the player is, 0 to 11. Index into the hint tables.
extern s32 minigameIslandMenu_ProgressNo;
// The island game that is in the save memory, for the question before overwriting it.
extern GWQUEST minigameIslandMenu_SaveQuest;
extern Vec3f minigameIslandMenu_LookPos;
