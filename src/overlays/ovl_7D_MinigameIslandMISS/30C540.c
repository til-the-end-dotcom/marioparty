// Result of a minigame on Minigame Island: cleared or missed, with the lives and coins the player wins or loses.
// Without lives the game is over and the player can go on from the last save.

#include "common.h"
#include "30C540.h"

typedef struct MgNorma {
/* 0x00 */ s16 coins;
} MgNorma;

s8 minigameIslandMISS_ExitF = 0;
// A or START was pressed: everything runs without waiting.
s8 minigameIslandMISS_SkipF = 0;
// The buttons are not read.
s8 minigameIslandMISS_SkipOffF = 1;
// Set, but never read.
u8 minigameIslandMISS_ChoiceEndF = 0;
// 0 = go on from the last save, 2 = begin from the start, 1 and 3 = back to Mushroom Village.
s8 minigameIslandMISS_Choice = -1;
s8 minigameIslandMISS_FadeOutF = 0;
// The minigame was already cleared before.
s8 minigameIslandMISS_ClearedF = 0;
s8 minigameIslandMISS_LifeBonusEndF = 0;
// Coins that have been counted.
s16 minigameIslandMISS_CoinCount = 0;
// Pictures for "cleared" and "missed".
s32 minigameIslandMISS_ResultFileTbl[][2] = { { 0xD0000, 0xD0001 }, { 0xB0060, 0xB0061 } };
s32 minigameIslandMISS_GameOverFileTbl[] = { 0xD0002, 0xD0003 };
s16 minigameIslandMISS_BonusPosTbl[][2] = { { 80, 60 }, { 264, 60 } };
s16 minigameIslandMISS_DigitPosTbl[][3] = { { -1000, -1000, 0 }, { -1000, -4, 4 }, { -8, 0, 8 } };
s16 minigameIslandMISS_DigitPosTbl2[][3] = { { -1000, -1000, 0 }, { -1000, -4, 4 }, { -8, 0, 8 } };

// 1 for minigames in which coins can be lost.
s8 minigameIslandMISS_CoinLoseMgTbl[] = {
    0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 1, 1, 0, 0, 0, 0
};

// Coins that are needed to clear each minigame.
MgNorma minigameIslandMISS_MgNormaTbl[56] = {
    { 10 },
    { 0 },
    { 1 },
    { 10 },
    { 10 },
    { 10 },
    { 0 },
    { 5 },
    { 0 },
    { 10 },
    { 10 },
    { 10 },
    { 10 },
    { 10 },
    { 10 },
    { 25 },
    { 1 },
    { 15 },
    { 10 },
    { 10 },
    { 10 },
    { 10 },
    { 10 },
    { 10 },
    { 10 },
    { 10 },
    { 10 },
    { 0 },
    { 15 },
    { 10 },
    { 10 },
    { 15 },
    { 10 },
    { 10 },
    { 10 },
    { 20 },
    { 0 },
    { 10 },
    { 10 },
    { 10 },
    { 10 },
    { 10 },
    { 10 },
    { 30 },
    { 10 },
    { 10 },
    { 10 },
    { 10 },
    { 0 },
    { 15 },
    { 15 },
    { 15 },
    { 15 },
    { 0 },
    { 20 },
    { 10 }
};

s32 island_MgClearedCheck(void);
void HuAudFadeCreate(void);
void minigameIslandMISS_SkipMain(omObjData *obj);
void minigameIslandMISS_Main(void);
void minigameIslandMISS_ExitMain(void);
void minigameIslandMISS_ObjInit(void);
void minigameIslandMISS_BackInit(void);
s32 minigameIslandMISS_ClearCheck(s16 arg0);
extern s16 minigameIslandMISS_CoinOld;

extern u16 ContBtn[];

typedef struct FaceSprite {
    u16 flags;
    s16 unk_02;
    s16 unk_04;
    s16 prio;
    s16 posX;
    s16 posY;
} FaceSprite;

extern s32 minigameIslandMISS_BackWin;
extern FaceSprite *minigameIslandMISS_FaceSpr;
extern s32 minigameIslandMISS_LifeUpAnim;
extern s32 minigameIslandMISS_FrameSprGrp;
extern s32 minigameIslandMISS_FrameAnim;
extern s32 minigameIslandMISS_ResultSprGrp;
extern s32 minigameIslandMISS_ResultAnim;
extern s32 minigameIslandMISS_GameOverSprGrp;
extern s32 minigameIslandMISS_GameOverAnim;
extern s32 minigameIslandMISS_BonusBoxAnim[3];
extern s32 minigameIslandMISS_BonusSignAnim[2];
extern s32 minigameIslandMISS_BonusDigitAnim[2][3];
// 0 = lives, 1 = coins, 2 = the life for the first clear.
extern s32 minigameIslandMISS_BonusSprGrp[3];
void *MBCharFilmCreate(s16 arg0, s16 arg1);
void HuSprAnmSpeedSet(s16 group, s16 member, f32 speed);
void islandStatus_Create(void);
void islandStatus_Kill();
// Low half of BackWin.
extern s16 minigameIslandMISS_BackWinNo;
void MBTexAnimSlotKillAll(void);
void island_OvlEnd(void);
void island_RestartCall(void);
void island_SaveLoad(void);
void minigameIslandMISS_SprKillAll(void);
void minigameIslandMISS_BackKill(void);
void MBSprSlotInit();
void MBTexAnimSlotInit();
void MBSprSetInit();
void MBBoardBackCreate();
void minigameIslandMISS_BonusOpen(s8 no);
void minigameIslandMISS_BonusNumSet(void);
s32 minigameIslandMISS_ChoiceGet(s32 arg0);
// Low half of GameOverSprGrp.
extern s16 minigameIslandMISS_GameOverSprGrpNo;
void MBCharFilmKill();
void MBPlayerClose(void);
void MBModelClose(void);
void MBSprSetCloseAll(void);

void minigameIslandMISS_ResultMain(void);

// Sets up the result.
void minigameIslandMISS_OvlEntry(void) {
    if (island_MgClearedCheck() != 0) {
        minigameIslandMISS_ClearedF = 1;
    } else {
        minigameIslandMISS_ClearedF = 0;
    }
    ClearBoardFeatureFlag(FLAG_ISLAND_GOAL);
    if (minigameIslandMISS_ClearCheck(GwSystem.mgNo) != 0) {
        minigameIslandMISS_Result = 0;
        SetBoardFeatureFlag(FLAG_ISLAND_MG_WON);
    } else {
        minigameIslandMISS_Result = 1;
        ClearBoardFeatureFlag(FLAG_ISLAND_MG_WON);
    }
    minigameIslandMISS_CoinOld = GwQuest.coinNum;
    minigameIslandMISS_LifeOld = (s8) *((&GwQuest.coinNum) + -9);
    omInitObjMan(0x14, 0x14);
    HuAudFadeCreate();
    minigameIslandMISS_BackInit();
    minigameIslandMISS_ObjInit();
    omAddPrcObj(minigameIslandMISS_Main, 0x300, 0x2500, 0x1000);
    omAddObj(5, 0, 0, -1, minigameIslandMISS_ExitMain);
    omAddObj(5, 0, 0, -1, minigameIslandMISS_SkipMain);
}

// A or Start of a human player skips the scene.
void minigameIslandMISS_SkipMain(omObjData *obj) {
    s8 i;

    if (minigameIslandMISS_SkipOffF != 1) {
        for (i = 0; i < 4; i++) {
            if (!(GwPlayer[i].flags & 1)) {
                if (ContBtn[GwPlayer[i].port] & (0x8000 | 0x1000)) {
                    minigameIslandMISS_SkipF = 1;
                }
            }
        }
    }
}

#define ABS(x) ((x) < 0 ? -(x) : (x))

// Creates all sprites. The numbers have three digits and a sign.
void minigameIslandMISS_SprCreate(void) {
    s16 digitMax[2];
    s16 digits[2][3];
    s16 num[2];
    void *data;
    s16 i;
    s16 first;
    s16 j;
    s16 sprNo;
    s32 sprGrp;

    islandStatus_Create();
    HuWinInit();
    minigameIslandMISS_BackWin = HuWinCreate(0, 0, 320, 240, 0, 0);
    HuWinBGTPLvlSet(minigameIslandMISS_BackWin, 200);
    HuWinBGColSet(minigameIslandMISS_BackWin, 0, 0, 0);
    switch (minigameIslandMISS_Result) {
        case 0:
            minigameIslandMISS_FaceSpr = MBCharFilmCreate(GwPlayer[0].character, 0);
            break;
        case 1:
            minigameIslandMISS_FaceSpr = MBCharFilmCreate(GwPlayer[0].character, 1);
            break;
    }
    minigameIslandMISS_FaceSpr->flags |= 2;
    minigameIslandMISS_FaceSpr->posX = 160;
    minigameIslandMISS_FaceSpr->posY = 100;
    minigameIslandMISS_FaceSpr->prio = 16;
    minigameIslandMISS_FrameSprGrp = SprCreate(5, 5);
    SprPosSet(minigameIslandMISS_FrameSprGrp, 0, 0, 0);
    data = DataRead(0xA0163);
    minigameIslandMISS_FrameAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(minigameIslandMISS_FrameSprGrp, 1, minigameIslandMISS_FrameAnim, 0);
    HuSprAnmModeSet(minigameIslandMISS_FrameSprGrp, 1, 1);
    SprPrioSet(minigameIslandMISS_FrameSprGrp, 1, 17);
    SprAttrSet(minigameIslandMISS_FrameSprGrp, 1, 0x1000);
    SprPosSet(minigameIslandMISS_FrameSprGrp, 1, 160, 100);
    HuSprAnmSpeedSet(minigameIslandMISS_FrameSprGrp, 1, 0.0f);
    minigameIslandMISS_ResultSprGrp = SprCreate(3, 5);
    SprPosSet(minigameIslandMISS_ResultSprGrp, 0, 0, 0);
    first = 0;
    data = DataRead(minigameIslandMISS_ResultFileTbl[minigameIslandMISS_Result][0]);
    minigameIslandMISS_ResultAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(minigameIslandMISS_ResultSprGrp, 1, minigameIslandMISS_ResultAnim, 0);
    HuSprAnmModeSet(minigameIslandMISS_ResultSprGrp, 1, 1);
    SprPrioSet(minigameIslandMISS_ResultSprGrp, 1, 16);
    SprAttrSet(minigameIslandMISS_ResultSprGrp, 1, 0x9000);
    SprPosSet(minigameIslandMISS_ResultSprGrp, 1, 160, 160);
    HuSprAnmSpeedSet(minigameIslandMISS_ResultSprGrp, 1, 0.0f);
    minigameIslandMISS_GameOverSprGrp = SprCreate(3, 5);
    SprPosSet(minigameIslandMISS_GameOverSprGrp, 0, 0, 0);
    data = DataRead(minigameIslandMISS_GameOverFileTbl[0]);
    minigameIslandMISS_GameOverAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(minigameIslandMISS_GameOverSprGrp, 1, minigameIslandMISS_GameOverAnim, 0);
    HuSprAnmModeSet(minigameIslandMISS_GameOverSprGrp, 1, 1);
    SprPrioSet(minigameIslandMISS_GameOverSprGrp, 1, 16);
    SprAttrSet(minigameIslandMISS_GameOverSprGrp, 1, 0x9000);
    SprPosSet(minigameIslandMISS_GameOverSprGrp, 1, 160, 160);
    HuSprAnmSpeedSet(minigameIslandMISS_ResultSprGrp, 1, 0.0f);
    num[0] = (s8)((u8 *)&GwQuest)[3] - minigameIslandMISS_LifeOld;
    num[1] = GwPlayer[0].coins_mg;
    for (i = first; i < 2; i++) {
        digits[i][0] = ABS(num[i]) / 100;
        digits[i][1] = (ABS(num[i]) - digits[i][0] * 100) / 10;
        digits[i][2] = ABS(num[i]) - digits[i][0] * 100 - digits[i][1] * 10;
        digitMax[i] = 0;
        if (ABS(num[i]) >= 10) {
            digitMax[i] = 1;
        }
        if (ABS(num[i]) >= 100) {
            digitMax[i] = 2;
        }
    }
    for (i = 0; i < 2; i++) {
        sprNo = 0;
        sprGrp = SprCreate(6, 5);
        minigameIslandMISS_BonusSprGrp[i] = sprGrp;
        if (i != 0) {
            if (num[i] >= 0) {
                data = DataRead(0xD0004);
            } else {
                data = DataRead(0xC0016);
            }
        } else {
            data = DataRead(0xC0016);
        }
        minigameIslandMISS_BonusBoxAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(sprGrp, sprNo, minigameIslandMISS_BonusBoxAnim[i], 0);
        HuSprParentSet(sprGrp, sprNo, -1);
        SprAttrSet(sprGrp, sprNo, 0x8000);
        SprPosSet(sprGrp, sprNo, minigameIslandMISS_BonusPosTbl[i][0], minigameIslandMISS_BonusPosTbl[i][1]);
        sprNo++;
        SprAnimSet(sprGrp, sprNo, minigameIslandMISS_BonusBoxAnim[i], 0);
        HuSprAnmModeSet(sprGrp, sprNo, 1);
        SprPrioSet(sprGrp, sprNo, 15);
        SprAttrSet(sprGrp, sprNo, 0x9000);
        SprPosSet(sprGrp, sprNo, 0, 0);
        HuSprParentSet(sprGrp, sprNo, 0);
        sprNo++;
        for (j = 0; j < 3; j++) {
            data = DataRead(0xC0017);
            minigameIslandMISS_BonusDigitAnim[i][j] = SprAnimRead(data);
            DataClose(data);
            SprAnimSet(sprGrp, sprNo, minigameIslandMISS_BonusDigitAnim[i][j], 0);
            HuSprAnmModeSet(sprGrp, sprNo, 1);
            SprPrioSet(sprGrp, sprNo, 14);
            SprAttrSet(sprGrp, sprNo, 0x9000);
            HuSprAnmSet(sprGrp, sprNo, digits[i][j], 0);
            HuSprParentSet(sprGrp, sprNo, 0);
            HuSprAnmSpeedSet(sprGrp, sprNo, 0.0f);
            if (i == 0) {
                if (num[0] == 0) {
                    SprPosSet(sprGrp, sprNo, minigameIslandMISS_DigitPosTbl[digitMax[0]][j], 2);
                } else {
                    SprPosSet(sprGrp, sprNo, minigameIslandMISS_DigitPosTbl[digitMax[i]][j] + 4, 2);
                }
            } else if (minigameIslandMISS_Result == 0) {
                if (num[i] == 0) {
                    SprPosSet(sprGrp, sprNo, minigameIslandMISS_DigitPosTbl[digitMax[i]][j], 2);
                } else {
                    SprPosSet(sprGrp, sprNo, minigameIslandMISS_DigitPosTbl[digitMax[i]][j] + 4, 2);
                }
            } else {
                HuSprColorSet(sprGrp, sprNo, 255, 0, 0);
                SprPosSet(sprGrp, sprNo, minigameIslandMISS_DigitPosTbl[digitMax[i]][j], 2);
            }
            sprNo++;
        }
        data = DataRead(0xC0017);
        minigameIslandMISS_BonusSignAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(sprGrp, sprNo, minigameIslandMISS_BonusSignAnim[i], 0);
        HuSprAnmModeSet(sprGrp, sprNo, 1);
        SprPrioSet(sprGrp, sprNo, 14);
        SprAttrSet(sprGrp, sprNo, 0x9000);
        HuSprParentSet(sprGrp, sprNo, 0);
        HuSprAnmSpeedSet(sprGrp, sprNo, 0.0f);
        if (i == 0) {
            if (num[0] == 0) {
                SprPosSet(sprGrp, sprNo, -1000, 2);
                HuSprAnmSet(sprGrp, sprNo, 10, 0);
            } else {
                if (num[i] > 0) {
                    HuSprAnmSet(sprGrp, sprNo, 11, 0);
                } else {
                    HuSprAnmSet(sprGrp, sprNo, 12, 0);
                }
                SprPosSet(sprGrp, sprNo, minigameIslandMISS_DigitPosTbl[digitMax[i]][2 - digitMax[i]] - 4, 2);
            }
        } else if (minigameIslandMISS_Result == 0) {
            if (num[i] == 0) {
                SprPosSet(sprGrp, sprNo, -1000, 2);
                HuSprAnmSet(sprGrp, sprNo, 10, 0);
            } else {
                if (num[i] > 0) {
                    HuSprAnmSet(sprGrp, sprNo, 11, 0);
                } else {
                    HuSprAnmSet(sprGrp, sprNo, 12, 0);
                }
                SprPosSet(sprGrp, sprNo, minigameIslandMISS_DigitPosTbl[digitMax[i]][2 - digitMax[i]] - 4, 2);
            }
        } else {
            SprPosSet(sprGrp, sprNo, -1000, 2);
            HuSprAnmSet(sprGrp, sprNo, 10, 0);
        }
    }
    sprNo = 0;
    sprGrp = SprCreate(6, 5);
    minigameIslandMISS_BonusSprGrp[2] = sprGrp;
    data = DataRead(0xD0004);
    minigameIslandMISS_BonusBoxAnim[2] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(sprGrp, 0, minigameIslandMISS_BonusBoxAnim[2], 0);
    HuSprParentSet(sprGrp, 0, -1);
    SprAttrSet(sprGrp, 0, 0x8000);
    SprPosSet(sprGrp, 0, minigameIslandMISS_BonusPosTbl[0][0], minigameIslandMISS_BonusPosTbl[0][1]);
    SprAnimSet(sprGrp, 1, minigameIslandMISS_BonusBoxAnim[2], 0);
    HuSprAnmModeSet(sprGrp, 1, 1);
    SprPrioSet(sprGrp, 1, 15);
    SprAttrSet(sprGrp, 1, 0x9000);
    SprPosSet(sprGrp, 1, 0, 0);
    HuSprParentSet(sprGrp, 1, 0);
    data = DataRead(0xD0005);
    minigameIslandMISS_LifeUpAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(sprGrp, 2, minigameIslandMISS_LifeUpAnim, 0);
    HuSprAnmModeSet(sprGrp, 2, 1);
    SprPrioSet(sprGrp, 2, 14);
    SprAttrSet(sprGrp, 2, 0x9000);
    HuSprAnmSet(sprGrp, 2, 0, 0);
    HuSprParentSet(sprGrp, 2, 0);
    HuSprAnmSpeedSet(sprGrp, 2, 0.0f);
    SprPosSet(sprGrp, 2, 0, 2);
}

void minigameIslandMISS_StatusKill(void) {
    islandStatus_Kill();
    HuWinKill(minigameIslandMISS_BackWinNo);
    HuWinAllKill();
}

// Process of the result.
void minigameIslandMISS_Main(void) {
    s16 i;

    minigameIslandMISS_SkipOffF = 0;
    minigameIslandMISS_SprCreate();
    SetFadeInTypeAndTime(0, 0x10);
    if (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    minigameIslandMISS_ResultMain();
    i = 0;
    while ((minigameIslandMISS_SkipF == 1 || i >= 60) == FALSE) {
        i++;
        HuPrcVSleep();
    }
    minigameIslandMISS_SkipOffF = 1;
    minigameIslandMISS_FadeOutF = 1;
    HuAudFXAllFadeOut(0x28);
    HuAudSeqFadeOut(0x28);
    InitFadeOut(0, 0x10);
    minigameIslandMISS_ExitF = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Leaves the overlay when the fade is done.
void minigameIslandMISS_ExitMain(void) {
    if ((minigameIslandMISS_ExitF != 0) && (WipeStatGet() == 0)) {
        minigameIslandMISS_StatusKill();
        minigameIslandMISS_SprKillAll();
        minigameIslandMISS_BackKill();
        MBTexAnimSlotKillAll();
        MBMotionEndShiftClose();
        MBSprSlotKillAll();
        GwPlayer->coins_mg = 0;
        switch (minigameIslandMISS_Choice) {    /* irregular */
        case 0:
            island_SaveLoad();
            break;
        case 2:
            island_RestartCall();
            break;
        case 1:
        case 3:
            island_OvlEnd();
            break;
        }
        omOvlReturnEx(1);
    }
}

// Sets up the systems of the board and loads the characters.
void minigameIslandMISS_ObjInit(void) {
    MBSprSetInit();
    MBModelInit();
    MBPlayerModelInit();
    MBTexAnimSlotInit();
    MBMotionEndShiftInit();
    MBSprSlotInit();
}

void minigameIslandMISS_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
    MBBoardBackCreate();
}

void minigameIslandMISS_BackKill(void) {
    MBBackKill();
    MBBackClose();
}

// Plays the music for a clear or a miss.
void minigameIslandMISS_ResultMusicPlay(void) {
    s32 musicNo;

    switch (minigameIslandMISS_Result) {
    case 0:
        musicNo = 0x35;
        if (minigameIslandMISS_ClearedF == 0) {
            musicNo = 0x33;
        }
        break;
    case 1:
        musicNo = 0x34;
        break;
    default:
        return;
    }
    PlayMusic(musicNo);
}

void minigameIslandMISS_MusicFadeMain(void);
void minigameIslandMISS_CoinAddMain(void);
void minigameIslandMISS_BonusClose(s8 no);
void minigameIslandMISS_BonusOpenAll(void);
void minigameIslandMISS_BonusCloseAll(void);
void minigameIslandMISS_VoiceMain(void);
s8 minigameIslandMISS_CoinLoseCheck(void);
void minigameIslandMISS_LifeBonusMain(void);
void minigameIslandMISS_GameOverMain(void);

// Shows the result and gives or takes the lives and coins.
void minigameIslandMISS_ResultMain(void) {
    s16 gameOverF;
    s16 i;

    minigameIslandMISS_ResultMusicPlay();
    switch (minigameIslandMISS_Result) {
        case 0:
            if (minigameIslandMISS_ClearedF == 0) {
                omAddPrcObj(minigameIslandMISS_LifeBonusMain, 0x300, 0x2000, 0);
            }
            /* fallthrough */
        case 1:
            HuPrcSleep(36);
            break;
    }
    SprAttrReset(minigameIslandMISS_ResultSprGrpNo, 1, 0x8000);
    switch (minigameIslandMISS_Result) {
        case 0:
            PlaySound(0x441);
            break;
        case 1:
            PlaySound(0x422);
            break;
    }
    omAddPrcObj(minigameIslandMISS_VoiceMain, 0x300, 0x2500, 0);
    minigameIslandMISS_FaceSpr->flags &= ~2;
    while (1) {
        if (!(minigameIslandMISS_FaceSpr->flags & 1)) {
            break;
        }
        HuPrcVSleep();
    }
    if (minigameIslandMISS_Result == 0) {
        HuPrcSleep(30);
    } else {
        HuPrcSleep(20);
    }
    PlayMusic(0x16);
    HuAudSeqVolSet(0);
    omAddPrcObj(minigameIslandMISS_MusicFadeMain, 0x300, 0x2500, 0);
    if (minigameIslandMISS_Result == 0 && minigameIslandMISS_ClearedF == 0) {
        while (minigameIslandMISS_LifeBonusEndF == 0) {
            HuPrcVSleep();
        }
    }
    gameOverF = 0;
    switch (minigameIslandMISS_Result) {
        case 0:
            minigameIslandMISS_BonusOpen(1);
            HuPrcSleep(30);
            for (i = 0; i < 30; i++) {
                if (minigameIslandMISS_SkipF == 1) {
                    break;
                }
                HuPrcVSleep();
            }
            minigameIslandMISS_CoinAddMain();
            minigameIslandMISS_BonusCloseAll();
            break;
        case 1:
            if (GwQuest.lifeNum <= 0) {
                gameOverF = 1;
            }
            GwQuest.lifeNum--;
            minigameIslandMISS_BonusNumSet();
            if (GwQuest.lifeNum < 0) {
                GwQuest.lifeNum = 0;
            }
            if (minigameIslandMISS_CoinLoseCheck() != 0) {
                minigameIslandMISS_BonusOpenAll();
            } else {
                minigameIslandMISS_BonusOpen(0);
            }
            HuPrcSleep(30);
            for (i = 0; i < 30; i++) {
                if (minigameIslandMISS_SkipF == 1) {
                    break;
                }
                HuPrcVSleep();
            }
            if (minigameIslandMISS_CoinLoseCheck() != 0) {
                minigameIslandMISS_BonusCloseAll();
            } else {
                minigameIslandMISS_BonusClose(0);
            }
            break;
    }
    if (gameOverF != 0) {
        minigameIslandMISS_GameOverMain();
    }
    if (minigameIslandMISS_SkipF == 0) {
        HuPrcSleep(20);
    }
}

// Process that fades the music in.
void minigameIslandMISS_MusicFadeMain(void) {
    s8 maxVolume = 127;
    f32 volume = 0.0f;

    while (TRUE) {
        if (minigameIslandMISS_FadeOutF == 0) {
            HuAudSeqVolSet((s8) volume);
        }
        volume += 4.233333f;
        if (volume >= maxVolume) {
            break;
        }
        HuPrcVSleep();
    }
    volume = maxVolume;
    if (minigameIslandMISS_FadeOutF == 0) {
        HuAudSeqVolSet((s8) volume);
    }
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Counts the won coins up in about 30 steps. 100 coins are a life, and there are at most 99 lives.
void minigameIslandMISS_CoinAddMain(void) {
    s16 coins;
    s32 step;
    s8 seTime;

    coins = GwPlayer[0].coins_mg;
    if (coins < 31) {
        step = (coins < 0) ? -1 : 1;
    } else if (coins >= 0) {
        step = coins / 30.0f + 0.5f;
    } else {
        step = coins / 30.0f - 0.5f;
    }
    seTime = 0;
    while (coins > minigameIslandMISS_CoinCount) {
        minigameIslandMISS_CoinCount += step;
        if (coins <= minigameIslandMISS_CoinCount) {
            GwQuest.coinNum += step - (minigameIslandMISS_CoinCount - coins);
            minigameIslandMISS_CoinCount = coins;
            break;
        }
        GwQuest.coinNum = step + GwQuest.coinNum;
        if (GwQuest.coinNum >= 100) {
            if (GwQuest.lifeNum >= 99) {
                GwQuest.coinNum = 99;
                GwQuest.lifeNum = 99;
            } else {
                GwQuest.coinNum -= 100;
                if (++GwQuest.lifeNum >= 100) {
                    GwQuest.lifeNum = 99;
                }
                minigameIslandMISS_BonusOpen(2);
                PlaySound(268);
            }
        }
        if (coins > 0) {
            if (seTime < 2) {
                PlaySound(252);
            }
            if (++seTime >= 3) {
                seTime = 0;
            }
        }
        minigameIslandMISS_BonusNumSet();
        HuPrcVSleep();
    }
    if (GwQuest.coinNum >= 100) {
        if (GwQuest.lifeNum >= 99) {
            GwQuest.coinNum = 99;
            GwQuest.lifeNum = 99;
        } else {
            GwQuest.coinNum -= 100;
            if (++GwQuest.lifeNum >= 100) {
                GwQuest.lifeNum = 99;
            }
            PlaySound(268);
            minigameIslandMISS_BonusOpen(2);
        }
    }
    minigameIslandMISS_BonusNumSet();
}

// Lets one of the numbers grow.
void minigameIslandMISS_BonusOpen(s8 no) {
    s32 bonusNo = no;
    s32 i;
    f32 scale;

    for (i = 0; i < 5; i++) {
        SprAttrReset(minigameIslandMISS_BonusSprGrp[bonusNo], i + 1, 0x8000);
    }
    for (scale = 0.0f; scale < 1.0; scale += 0.3) {
        for (i = 0; i < 5; i++) {
            SprScaleSet(minigameIslandMISS_BonusSprGrp[bonusNo], i + 1, scale, scale);
        }
        if (minigameIslandMISS_SkipF == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 5; i++) {
        SprScaleSet(minigameIslandMISS_BonusSprGrp[bonusNo], i + 1, 1.0f, 1.0f);
    }
}

// Lets one of the numbers shrink.
void minigameIslandMISS_BonusClose(s8 no) {
    s32 bonusNo = no;
    s32 i;
    f32 scale;

    for (i = 0; i < 5; i++) {
        SprScaleSet(minigameIslandMISS_BonusSprGrp[bonusNo], i + 1, 1.0f, 1.0f);
    }
    for (scale = 1.0f; scale > 0.0f; scale -= 0.3f) {
        for (i = 0; i < 5; i++) {
            SprScaleSet(minigameIslandMISS_BonusSprGrp[bonusNo], i + 1, scale, scale);
        }
        if (minigameIslandMISS_SkipF == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 5; i++) {
        SprAttrSet(minigameIslandMISS_BonusSprGrp[bonusNo], i + 1, 0x8000);
    }
}

// Opens the numbers of the lives and the coins together.
void minigameIslandMISS_BonusOpenAll(void) {
    s32 i;
    f32 scale;

    for (i = 0; i < 5; i++) {
        SprAttrReset(minigameIslandMISS_BonusSprGrp[0], i + 1, 0x8000);
        SprAttrReset(minigameIslandMISS_BonusSprGrp[1], i + 1, 0x8000);
    }
    for (scale = 0.0f; scale < 1.0; scale += 0.3) {
        for (i = 0; i < 5; i++) {
            SprScaleSet(minigameIslandMISS_BonusSprGrp[0], i + 1, scale, scale);
            SprScaleSet(minigameIslandMISS_BonusSprGrp[1], i + 1, scale, scale);
        }
        if (minigameIslandMISS_SkipF == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 5; i++) {
        SprScaleSet(minigameIslandMISS_BonusSprGrp[0], i + 1, 1.0f, 1.0f);
        SprScaleSet(minigameIslandMISS_BonusSprGrp[1], i + 1, 1.0f, 1.0f);
    }
}

// Makes the bonus smaller until it is gone.
void minigameIslandMISS_BonusCloseAll(void) {
    s32 i;
    f32 scale;

    for (i = 0; i < 5; i++) {
        SprScaleSet(minigameIslandMISS_BonusSprGrp[0], i + 1, 1.0f, 1.0f);
        SprScaleSet(minigameIslandMISS_BonusSprGrp[1], i + 1, 1.0f, 1.0f);
    }
    for (scale = 1.0f; scale > 0.0f; scale -= 0.3f) {
        for (i = 0; i < 5; i++) {
            SprScaleSet(minigameIslandMISS_BonusSprGrp[0], i + 1, scale, scale);
            SprScaleSet(minigameIslandMISS_BonusSprGrp[1], i + 1, scale, scale);
        }
        if (minigameIslandMISS_SkipF == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 5; i++) {
        SprAttrSet(minigameIslandMISS_BonusSprGrp[0], i + 1, 0x8000);
        SprAttrSet(minigameIslandMISS_BonusSprGrp[1], i + 1, 0x8000);
    }
}

// Lets the first player choose in a window, or presses A for a computer player.
s32 minigameIslandMISS_ChoiceGet(s32 win) {
    s16 key[4];
    s32 comF = 0;
    u8 padMask[4] = { 1, 2, 4, 8 };
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i == 0) {
            if (GwPlayer[i].flags & 1) {
                comF = 1;
                key[GwPlayer[i].port] = -0x8000;
            } else {
                HuWinPadMaskSet(win, padMask[GwPlayer[i].port]);
                key[GwPlayer[i].port] = -1;
            }
        } else {
            key[GwPlayer[i].port] = 0;
        }
    }
    if (comF) {
        HuWinAttrChange(win, 2, 2);
        HuWinComKeyWait(key[0], key[1], key[2], key[3], 0x10);
    } else {
        HuWinComKeyGet(key[0], key[1], key[2], key[3]);
    }
    return HuWinChoiceWait(win, 0, 1);
}

// "Game over", and the question where to go on.
void minigameIslandMISS_GameOverMain(void) {
    s32 win;

    SprAttrSet(minigameIslandMISS_ResultSprGrpNo, 1, 0x8000);
    HuPrcSleep(0x1E);
    PlaySound(0x43F);
    SprAttrReset(minigameIslandMISS_GameOverSprGrpNo, 1, 0x8000);
    win = CreateTextWindow(0x3A, 0xB6, 0x12, 2);
    HuWinBGTPLvlSet(win, 0);
    if (island_FlagCheck(0) != 0) {
        LoadStringIntoWindow(win, (void *)0x398, -1, -1);
    } else {
        LoadStringIntoWindow(win, (void *)0x399, -1, -1);
    }
    HuWinMesSpeedSet(win, 0);
    while ((HuWinStatGet(win) << 0x10) != 0) {
        HuPrcVSleep();
    }
    minigameIslandMISS_Choice = minigameIslandMISS_ChoiceGet(win);
    if (island_FlagCheck(0) == 0) {
        minigameIslandMISS_Choice = minigameIslandMISS_Choice + 2;
    }
    minigameIslandMISS_ChoiceEndF = 1;
}

// Writes the current numbers into the sprites.
void minigameIslandMISS_BonusNumSet(void) {
    s16 num[4];
    s16 digitMax[4];
    s16 digits[4][3];
    s16 sprNo;
    s32 i;
    s32 j;

    num[0] = GwQuest.lifeNum - minigameIslandMISS_LifeOld;
    num[1] = GwPlayer[0].coins_mg - minigameIslandMISS_CoinCount;
    for (i = 0; i < 2; i++) {
        digits[i][0] = ABS(num[i]) / 100;
        digits[i][1] = (ABS(num[i]) - digits[i][0] * 100) / 10;
        digits[i][2] = ABS(num[i]) - digits[i][0] * 100 - digits[i][1] * 10;
        digitMax[i] = 0;
        if (ABS(num[i]) >= 10) {
            digitMax[i] = 1;
        }
        if (ABS(num[i]) >= 100) {
            digitMax[i] = 2;
        }
    }
    for (i = 0; i < 2; i++) {
        sprNo = 2;
        for (j = 0; j < 3; j++) {
            HuSprAnmSet(minigameIslandMISS_BonusSprGrp[i], sprNo, digits[i][j], 0);
            if (i == 0) {
                if (num[0] == 0) {
                    SprPosSet(minigameIslandMISS_BonusSprGrp[0], sprNo, minigameIslandMISS_DigitPosTbl2[digitMax[0]][j], 2);
                } else {
                    SprPosSet(minigameIslandMISS_BonusSprGrp[i], sprNo, minigameIslandMISS_DigitPosTbl2[digitMax[i]][j] + 4, 2);
                }
            } else if (minigameIslandMISS_Result == 0) {
                if (num[i] == 0) {
                    SprPosSet(minigameIslandMISS_BonusSprGrp[i], sprNo, minigameIslandMISS_DigitPosTbl2[digitMax[i]][j], 2);
                } else {
                    SprPosSet(minigameIslandMISS_BonusSprGrp[i], sprNo, minigameIslandMISS_DigitPosTbl2[digitMax[i]][j] + 4, 2);
                }
            } else {
                SprPosSet(minigameIslandMISS_BonusSprGrp[i], sprNo, minigameIslandMISS_DigitPosTbl2[digitMax[i]][j], 2);
            }
            sprNo++;
        }
        if (i == 0) {
            if (num[0] == 0) {
                SprPosSet(minigameIslandMISS_BonusSprGrp[0], sprNo, -1000, -2);
                HuSprAnmSet(minigameIslandMISS_BonusSprGrp[0], sprNo, 10, 0);
            } else {
                if (num[i] > 0) {
                    HuSprAnmSet(minigameIslandMISS_BonusSprGrp[i], sprNo, 11, 0);
                } else {
                    HuSprAnmSet(minigameIslandMISS_BonusSprGrp[i], sprNo, 12, 0);
                }
                SprPosSet(minigameIslandMISS_BonusSprGrp[i], sprNo, minigameIslandMISS_DigitPosTbl2[digitMax[i]][2 - digitMax[i]] - 4, 2);
            }
        } else if (minigameIslandMISS_Result == 0) {
            if (num[i] == 0) {
                SprPosSet(minigameIslandMISS_BonusSprGrp[i], sprNo, -1000, -2);
                HuSprAnmSet(minigameIslandMISS_BonusSprGrp[i], sprNo, 10, 0);
            } else {
                if (num[i] > 0) {
                    HuSprAnmSet(minigameIslandMISS_BonusSprGrp[i], sprNo, 11, 0);
                } else {
                    HuSprAnmSet(minigameIslandMISS_BonusSprGrp[i], sprNo, 12, 0);
                }
                SprPosSet(minigameIslandMISS_BonusSprGrp[i], sprNo, minigameIslandMISS_DigitPosTbl2[digitMax[i]][2 - digitMax[i]] - 4, 2);
            }
        } else {
            SprPosSet(minigameIslandMISS_BonusSprGrp[i], sprNo, -1000, -2);
            HuSprAnmSet(minigameIslandMISS_BonusSprGrp[i], sprNo, 10, 0);
        }
    }
}

// Frees all sprites.
void minigameIslandMISS_SprKillAll(void) {
    s32 i;
    s32 j;

    SprKill(minigameIslandMISS_FrameSprGrp);
    SprKill(minigameIslandMISS_ResultSprGrp);
    SprKill(minigameIslandMISS_GameOverSprGrp);
    for (i = 0; i < 3; i++) {
        SprKill(minigameIslandMISS_BonusSprGrp[i]);
        SprAnimKill(minigameIslandMISS_BonusBoxAnim[i]);
    }
    SprAnimKill(minigameIslandMISS_FrameAnim);
    SprAnimKill(minigameIslandMISS_LifeUpAnim);
    for (i = 0; i < 2; i++) {
        SprAnimKill(minigameIslandMISS_BonusSignAnim[i]);
        for (j = 0; j < 3; j++) {
            SprAnimKill(minigameIslandMISS_BonusDigitAnim[i][j]);
        }
    }
    SprAnimKill(minigameIslandMISS_ResultAnim);
    SprAnimKill(minigameIslandMISS_GameOverAnim);
    MBCharFilmKill(minigameIslandMISS_FaceSpr);
    MBPlayerClose();
    MBModelClose();
    MBSprSetCloseAll();
}

// Voice of the character.
void minigameIslandMISS_VoiceMain(void) {
    switch (minigameIslandMISS_Result) {
        case 0:
            HuPrcSleep(12);
            if (minigameIslandMISS_ClearedF == 0) {
                CharFXPlay(0x451, GwQuest.charNo);
            }
            break;
        case 1:
            HuPrcSleep(12);
            CharFXPlay(0x44A, GwQuest.charNo);
            break;
    }
    while (TRUE) {
        HuPrcVSleep();
    }
}

s8 minigameIslandMISS_CoinLoseCheck(void) {
    return minigameIslandMISS_CoinLoseMgTbl[GwSystem.mgNo];
}

// Process that gives one life for the first clear of a minigame.
void minigameIslandMISS_LifeBonusMain(void) {
    s16 i;

    HuPrcSleep(0x69);
    if (++GwQuest.lifeNum >= 100) {
        GwQuest.lifeNum = 99;
    }
    minigameIslandMISS_BonusOpen(2);
    PlaySound(0x10C);
    HuPrcSleep(30);
    for (i = 0; i < 30; i++) {
        if (minigameIslandMISS_SkipF == 1) {
            break;
        }
        HuPrcVSleep();
    }
    minigameIslandMISS_BonusClose(2);
    minigameIslandMISS_LifeBonusEndF = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// TRUE if the player has enough coins for this minigame.
s32 minigameIslandMISS_ClearCheck(s16 mgNo) {
    return (minigameIslandMISS_MgNormaTbl[mgNo].coins > GwPlayer[0].coins_mg) ^ 1;
}
