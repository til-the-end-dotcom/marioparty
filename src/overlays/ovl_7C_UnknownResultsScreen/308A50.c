// Result board after a minigame on a board: adds the won coins and moves the players to their new ranks.
// Mario Party 2 calls it mgResultBoard.

#include "common.h"
#include "308A50.h"

s8 unknownResultsScreen_ExitF = 0;
// A or START was pressed: everything runs without waiting.
s8 unknownResultsScreen_SkipF = 0;
// The buttons are not read.
s8 unknownResultsScreen_SkipOffF = 1;
s32 unknownResultsScreen_FaceFileTbl[] = { 0xA0183, 0xA0184, 0xA0185, 0xA0186, 0xA0187, 0xA0188 };

// Coins that are really added, so that the player has 0 to 999.
extern s16 unknownResultsScreen_CoinAdd[4];
// Coins of the minigame.
extern s16 unknownResultsScreen_CoinBonus[];
extern s16 unknownResultsScreen_CoinOld[];

void unknownResultsScreen_Main(void);
void unknownResultsScreen_ObjInit();
void unknownResultsScreen_BackInit();
void unknownResultsScreen_RankSet(void);
void unknownResultsScreen_BonusSprCreate(void);
void unknownResultsScreen_SkipMain(omObjData *obj);
void unknownResultsScreen_ExitMain(omObjData *obj);

extern u16 ContBtn[];

void HuSprAnmSpeedSet(s16, s16, f32);
void unknownResultsScreen_SprPosXSet(s16 group, s16 member, s16 value);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);

char *unknownResultsScreen_TitleStr = "RESULTS";
TitlePos unknownResultsScreen_TitlePosition = { 160, 34 };
RankPos unknownResultsScreen_RankPosTbl[] = { { 60, 70 }, { 60, 110 }, { 60, 150 }, { 60, 190 } };
FacePos unknownResultsScreen_FacePosTbl[] = { { 110, 70 }, { 110, 110 }, { 110, 150 }, { 110, 190 } };
StarPos unknownResultsScreen_StarPosTbl[] = { { 151, 70 }, { 151, 110 }, { 151, 150 }, { 151, 190 } };
CoinPos unknownResultsScreen_CoinPosTbl[] = { { 226, 70 }, { 226, 110 }, { 226, 150 }, { 226, 190 } };

// Four places for the number of stars, then four for the "X" of the coins.
NumPos unknownResultsScreen_NumPosTbl[] = {
    { 174, 74 },
    { 174, 114 },
    { 174, 154 },
    { 174, 194 },
    { 250, 74 },
    { 250, 114 },
    { 250, 154 },
    { 250, 194 }
};

// For numbers with one, two and three digits: x of each digit and of the "X". 64536 is -1000, outside the screen.
u16 unknownResultsScreen_DigitOfsTbl[][4] = { { 64536, 64536, 0, 250 }, { 64536, 0, 0, 250 }, { 0, 0, 0, 64536 } };
s8 unknownResultsScreen_CloseF = 0;
s16 unknownResultsScreen_BonusDigitPosTbl[][3] = { { -1000, -1000, 0 }, { -1000, -4, 4 }, { -8, 0, 8 } };
s16 unknownResultsScreen_BonusDigitPosTbl2[][3] = { { -1000, -1000, 0 }, { -1000, -4, 4 }, { -8, 0, 8 } };
s8 unknownResultsScreen_CoinUpSeTime = 0;
s8 unknownResultsScreen_CoinDownSeTime = 0;

extern GAMEMES unknownResultsScreen_TitleGMes;
extern s32 unknownResultsScreen_FaceAnim[4];
extern s32 unknownResultsScreen_RankAnim[4];
extern GAMEMES unknownResultsScreen_NumGMes[8];
void MBSprSlotInit();
void MBTexAnimSlotInit();
void MBModelClose();
void MBPlayerClose();
void MBBoardBackCreate();

typedef struct SprMember {
    char unk_00[0x20];
    s32 drawAttr;
    char unk_24[0x1C];
    s16 posX;
    s16 posY;
    char unk_44[4];
    s32 attr;
} SprMember;

typedef struct SprGroup {
    char unk_00[0xC];
    SprMember *members[1];
} SprGroup;

extern SprGroup *HuSprGrpData[];

extern s16 unknownResultsScreen_CoinAddStep[4];
extern s16 unknownResultsScreen_CoinAddNum[4];
extern s32 unknownResultsScreen_BonusBoxAnim[4];
extern s32 unknownResultsScreen_BonusDigitAnim[4][3];
extern s32 unknownResultsScreen_BonusSignAnim[4];
extern s32 unknownResultsScreen_BonusSprGrp[4];

void unknownResultsScreen_CoinAddInit(void);

// Sets up the result board.
void unknownResultsScreen_OvlEntry(void) {
    omInitObjMan(0x14, 0x14);
    unknownResultsScreen_RankSet();
    unknownResultsScreen_BackInit();
    unknownResultsScreen_ObjInit();
    unknownResultsScreen_CoinAddInit();
    unknownResultsScreen_BonusSprCreate();
    omAddPrcObj(unknownResultsScreen_Main, 0x300, 0x2500, 0);
    PlayMusic(0x16);
    omAddObj(5, 0, 0, -1, &unknownResultsScreen_ExitMain);
    omAddObj(5, 0, 0, -1, &unknownResultsScreen_SkipMain);
}

// A or Start of a human player skips the scene.
void unknownResultsScreen_SkipMain(omObjData *obj) {
    s8 i;

    if (unknownResultsScreen_SkipOffF != 1) {
        for (i = 0; i < 4; i++) {
            if (!(GwPlayer[i].flags & 1)) {
                if (ContBtn[GwPlayer[i].port] & (0x8000 | 0x1000)) {
                    unknownResultsScreen_SkipF = 1;
                }
            }
        }
    }
}

// Creates the board: rank, face, stars and coins of each player.
void unknownResultsScreen_SprCreate(void) {
    char text[16];
    s16 coins[4];
    s8 digits[4][3];
    s8 digitMax[4];
    void *data;
    s32 line;
    s32 sprNo;
    s32 i;
    s32 j;

    HuWinInit();
    unknownResultsScreen_BackWin = HuWinCreate(0, 0, 320, 240, 0, 0);
    HuWinBGTPLvlSet(unknownResultsScreen_BackWin, 200);
    HuWinBGColSet(unknownResultsScreen_BackWin, 0, 0, 0);
    SprPosSet(unknownResultsScreen_TitleGMes.strGId[GMesFontMesCreate(&unknownResultsScreen_TitleGMes, unknownResultsScreen_TitleStr, 1, -1, -1)], 0, unknownResultsScreen_TitlePosition.x, unknownResultsScreen_TitlePosition.y);
    unknownResultsScreen_RankSprGrp = SprCreate(17, 5);
    SprPosSet(unknownResultsScreen_RankSprGrp, 0, 0, 0);
    for (i = 0, sprNo = 0; i < 4; i++) {
        data = DataRead((i + 0x125) | 0xA0000);
        unknownResultsScreen_RankAnim[i] = SprAnimRead(data);
        DataClose(data);
        for (j = 0; j < 4; j++) {
            SprAnimSet(unknownResultsScreen_RankSprGrp, sprNo + 1, unknownResultsScreen_RankAnim[i], 0);
            HuSprAnmModeSet(unknownResultsScreen_RankSprGrp, sprNo + 1, 1);
            SprPrioSet(unknownResultsScreen_RankSprGrp, sprNo + 1, 16);
            SprAttrSet(unknownResultsScreen_RankSprGrp, sprNo + 1, 0x1000);
            if (unknownResultsScreen_Rank[j].rank == i) {
                SprPosSet(unknownResultsScreen_RankSprGrp, sprNo + 1, unknownResultsScreen_RankPosTbl[unknownResultsScreen_Rank[j].player].x, unknownResultsScreen_RankPosTbl[unknownResultsScreen_Rank[j].player].y);
            } else {
                SprPosSet(unknownResultsScreen_RankSprGrp, sprNo + 1, -1000, unknownResultsScreen_RankPosTbl[unknownResultsScreen_Rank[j].player].y);
            }
            sprNo++;
        }
    }
    unknownResultsScreen_FaceSprGrp = SprCreate(5, 5);
    SprPosSet(unknownResultsScreen_FaceSprGrp, 0, 0, 0);
    for (i = 0; i < 4; i++) {
        data = DataRead(unknownResultsScreen_FaceFileTbl[GwPlayer[i].character]);
        unknownResultsScreen_FaceAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(unknownResultsScreen_FaceSprGrp, i + 1, unknownResultsScreen_FaceAnim[i], 0);
        HuSprAnmModeSet(unknownResultsScreen_FaceSprGrp, i + 1, 1);
        SprPrioSet(unknownResultsScreen_FaceSprGrp, i + 1, 16);
        SprAttrSet(unknownResultsScreen_FaceSprGrp, i + 1, 0x1000);
        HuSprAnmSet(unknownResultsScreen_FaceSprGrp, i + 1, 0, 0);
        HuSprAnmSpeedSet(unknownResultsScreen_FaceSprGrp, i + 1, 0.0f);
        SprPosSet(unknownResultsScreen_FaceSprGrp, i + 1, unknownResultsScreen_FacePosTbl[unknownResultsScreen_Rank[i].player].x, unknownResultsScreen_FacePosTbl[unknownResultsScreen_Rank[i].player].y);
    }
    unknownResultsScreen_FrameSprGrp = SprCreate(5, 5);
    SprPosSet(unknownResultsScreen_FrameSprGrp, 0, 0, 0);
    data = DataRead(0xA0163);
    unknownResultsScreen_FrameAnim = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 4; i++) {
        SprAnimSet(unknownResultsScreen_FrameSprGrp, i + 1, unknownResultsScreen_FrameAnim, 0);
        HuSprAnmModeSet(unknownResultsScreen_FrameSprGrp, i + 1, 1);
        SprPrioSet(unknownResultsScreen_FrameSprGrp, i + 1, 17);
        SprAttrSet(unknownResultsScreen_FrameSprGrp, i + 1, 0x1000);
        SprScaleSet(unknownResultsScreen_FrameSprGrp, i + 1, 0.5f, 0.5f);
        SprPosSet(unknownResultsScreen_FrameSprGrp, i + 1, unknownResultsScreen_FacePosTbl[unknownResultsScreen_Rank[i].player].x * 2, unknownResultsScreen_FacePosTbl[unknownResultsScreen_Rank[i].player].y * 2);
        HuSprAnmSpeedSet(unknownResultsScreen_FrameSprGrp, i + 1, 0.0f);
    }
    unknownResultsScreen_StarSprGrp = SprCreate(5, 5);
    SprPosSet(unknownResultsScreen_StarSprGrp, 0, 0, 0);
    data = DataRead(0xA0014);
    unknownResultsScreen_StarAnim = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 4; i++) {
        SprAnimSet(unknownResultsScreen_StarSprGrp, i + 1, unknownResultsScreen_StarAnim, 0);
        HuSprAnmModeSet(unknownResultsScreen_StarSprGrp, i + 1, 1);
        SprPrioSet(unknownResultsScreen_StarSprGrp, i + 1, 16);
        SprAttrSet(unknownResultsScreen_StarSprGrp, i + 1, 0x1000);
        SprPosSet(unknownResultsScreen_StarSprGrp, i + 1, unknownResultsScreen_StarPosTbl[unknownResultsScreen_Rank[i].player].x, unknownResultsScreen_StarPosTbl[unknownResultsScreen_Rank[i].player].y);
        HuSprAnmSpeedSet(unknownResultsScreen_StarSprGrp, i + 1, 0.0f);
    }
    unknownResultsScreen_CoinSprGrp = SprCreate(5, 5);
    SprPosSet(unknownResultsScreen_CoinSprGrp, 0, 0, 0);
    data = DataRead(0xA0013);
    unknownResultsScreen_CoinAnim = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 4; i++) {
        SprAnimSet(unknownResultsScreen_CoinSprGrp, i + 1, unknownResultsScreen_CoinAnim, 0);
        HuSprAnmModeSet(unknownResultsScreen_CoinSprGrp, i + 1, 1);
        SprPrioSet(unknownResultsScreen_CoinSprGrp, i + 1, 16);
        SprAttrSet(unknownResultsScreen_CoinSprGrp, i + 1, 0x1000);
        SprPosSet(unknownResultsScreen_CoinSprGrp, i + 1, unknownResultsScreen_CoinPosTbl[unknownResultsScreen_Rank[i].player].x, unknownResultsScreen_CoinPosTbl[unknownResultsScreen_Rank[i].player].y);
        HuSprAnmSpeedSet(unknownResultsScreen_CoinSprGrp, i + 1, 0.0f);
    }
    for (i = 0; i < 8; i++) {
        if (i < 4) {
            if (GwPlayer[i].stars < 10) {
                sprintf(text, "X%d", GwPlayer[i].stars);
            } else {
                sprintf(text, "%d", GwPlayer[i].stars);
            }
        } else {
            sprintf(text, "X");
        }
        line = GMesFontMesCreate(&unknownResultsScreen_NumGMes[i], text, 0, 0, -1);
        unknownResultsScreen_StarNumSprGrp[i] = unknownResultsScreen_NumGMes[i].strGId[line];
        if (i < 4) {
            SprPosSet(unknownResultsScreen_StarNumSprGrp[i], 0, unknownResultsScreen_NumPosTbl[unknownResultsScreen_Rank[i].player].x, unknownResultsScreen_NumPosTbl[unknownResultsScreen_Rank[i].player].y);
        } else {
            SprPosSet(unknownResultsScreen_StarNumSprGrp[i], 0, unknownResultsScreen_NumPosTbl[unknownResultsScreen_Rank[i - 4].player].x, unknownResultsScreen_NumPosTbl[unknownResultsScreen_Rank[i - 4].player].y);
        }
    }
    for (i = 0; i < 4; i++) {
        coins[i] = GwPlayer[i].coins;
        digits[i][0] = coins[i] / 100;
        digits[i][1] = (coins[i] - digits[i][0] * 100) / 10;
        digits[i][2] = coins[i] - digits[i][0] * 100 - digits[i][1] * 10;
        digitMax[i] = 0;
        if (coins[i] >= 10) {
            digitMax[i] = 1;
        }
        if (coins[i] >= 100) {
            digitMax[i] = 2;
        }
    }
    unknownResultsScreen_DigitSprGrp = SprCreate(13, 5);
    SprPosSet(unknownResultsScreen_DigitSprGrp, 0, 0, 0);
    data = DataRead(0x7C);
    unknownResultsScreen_DigitAnim = SprAnimRead(data);
    DataClose(data);
    for (i = 0, sprNo = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            SprAnimSet(unknownResultsScreen_DigitSprGrp, sprNo + 1, unknownResultsScreen_DigitAnim, 0);
            HuSprAnmModeSet(unknownResultsScreen_DigitSprGrp, sprNo + 1, 1);
            SprPrioSet(unknownResultsScreen_DigitSprGrp, sprNo + 1, 16);
            SprAttrSet(unknownResultsScreen_DigitSprGrp, sprNo + 1, 0x1000);
            SprPosSet(unknownResultsScreen_DigitSprGrp, sprNo + 1, unknownResultsScreen_CoinPosTbl[unknownResultsScreen_Rank[i].player].x + (j * 16 + 24) + unknownResultsScreen_DigitOfsTbl[digitMax[i]][j], unknownResultsScreen_CoinPosTbl[unknownResultsScreen_Rank[i].player].y + 4);
            HuSprAnmSet(unknownResultsScreen_DigitSprGrp, sprNo + 1, digits[i][j], 0);
            HuSprAnmSpeedSet(unknownResultsScreen_DigitSprGrp, sprNo + 1, 0.0f);
            sprNo++;
        }
        unknownResultsScreen_SprPosXSet(unknownResultsScreen_CoinXSprGrp[i], 0, unknownResultsScreen_DigitOfsTbl[digitMax[i]][3]);
    }
}

// Writes the current coins into the digits.
void unknownResultsScreen_CoinNumSet(void) {
    s16 coins[4];
    s8 digits[4][3];
    s8 digitMax[4];
    s32 sprNo;
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        coins[i] = GwPlayer[i].coins;
        digits[i][0] = coins[i] / 100;
        digits[i][1] = (coins[i] - digits[i][0] * 100) / 10;
        digits[i][2] = coins[i] - digits[i][0] * 100 - digits[i][1] * 10;
        digitMax[i] = 0;
        if (coins[i] >= 10) {
            digitMax[i] = 1;
        }
        if (coins[i] >= 100) {
            digitMax[i] = 2;
        }
    }
    for (i = 0, sprNo = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            SprPosSet(unknownResultsScreen_DigitSprGrpNo, sprNo + 1, unknownResultsScreen_CoinPosTbl[unknownResultsScreen_RankRow[i][0]].x + (j * 16 + 24) + unknownResultsScreen_DigitOfsTbl[digitMax[i]][j], unknownResultsScreen_CoinPosTbl[unknownResultsScreen_RankRow[i][0]].y + 4);
            HuSprAnmSet(unknownResultsScreen_DigitSprGrpNo, sprNo + 1, digits[i][j], 0);
            sprNo++;
        }
        unknownResultsScreen_SprPosXSet(unknownResultsScreen_CoinXSprGrp[i], 0, unknownResultsScreen_DigitOfsTbl[digitMax[i]][3]);
    }
}

// Frees all sprites and windows.
void unknownResultsScreen_SprKill(void) {
    s32 i;

    GMesKillAllSpr(&unknownResultsScreen_TitleGMes);
    for (i = 0; i < 4; i++) {
        SprAnimKill(unknownResultsScreen_FaceAnim[i]);
    }
    for (i = 0; i < 4; i++) {
        SprAnimKill(unknownResultsScreen_RankAnim[i]);
    }
    SprKill(unknownResultsScreen_RankSprGrpNo);
    SprKill(unknownResultsScreen_FaceSprGrpNo);
    SprAnimKill(unknownResultsScreen_FrameAnimNo);
    SprKill(unknownResultsScreen_FrameSprGrpNo);
    SprAnimKill(unknownResultsScreen_StarAnimNo);
    SprAnimKill(unknownResultsScreen_CoinAnimNo);
    SprKill(unknownResultsScreen_StarSprGrpNo);
    SprKill(unknownResultsScreen_CoinSprGrpNo);
    SprKill(unknownResultsScreen_DigitSprGrpNo);
    for (i = 0; i < 8; i++) {
        GMesKillAllSpr(&unknownResultsScreen_NumGMes[i]);
    }
    HuWinKill(unknownResultsScreen_BackWinNo);
    HuWinAllKill();
}

void unknownResultsScreen_BonusCloseAll(void);
void unknownResultsScreen_BonusOpenAll(void);
void unknownResultsScreen_BonusNumSet(void);
void unknownResultsScreen_RankMoveExec(void);
void unknownResultsScreen_CoinAddSpeedSet(s16 arg0);
s32 unknownResultsScreen_CoinAddUpdate(void);

// Process of the result board.
void unknownResultsScreen_Main(void) {
    s16 next;
    s16 playerNo;
    s16 i;
    s8 comNum;
    s8 allComF;

    unknownResultsScreen_SprCreate();
    SetFadeInTypeAndTime(0, 0x10);
    if (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    unknownResultsScreen_SkipOffF = 0;
    if (unknownResultsScreen_SkipF == 0) {
        HuPrcSleep(0x1E);
    }
    unknownResultsScreen_BonusOpenAll();
    HuPrcSleep(0x3C);
    unknownResultsScreen_CoinAddSpeedSet(0x3C);
    while ((unknownResultsScreen_CoinAddUpdate() << 0x18) == 0) {
        unknownResultsScreen_CoinNumSet();
        unknownResultsScreen_BonusNumSet();
        if (unknownResultsScreen_SkipF == 0) {
            HuPrcVSleep();
        }
    }
    unknownResultsScreen_CoinNumSet();
    unknownResultsScreen_BonusNumSet();
    if (unknownResultsScreen_SkipF != 0) {
        HuPrcSleep(0x1E);
    }
    unknownResultsScreen_BonusCloseAll();
    unknownResultsScreen_RankMoveExec();
    allComF = 0;
    comNum = 0;
    playerNo = 0;
    do {
        if (GwPlayer[playerNo].flags & 1) {
            comNum++;
        }
        next = playerNo + 1;
        playerNo = next;
    } while (next < 4);
    if (comNum >= 4) {
        allComF = 1;
    }
    if (unknownResultsScreen_CloseF == 0) {
        do {
            for (i = 0; i < 4; i++) {
                if (!(GwPlayer[i].flags & 1)) {
                    if (ContBtn[GwPlayer[i].port] & 0x9000) {
                        unknownResultsScreen_CloseF = 1;
                    }
                }
            }
            if (allComF == 1) {
                HuPrcSleep(0xA);
                unknownResultsScreen_CloseF = 1;
            }
            HuPrcVSleep();
        } while (unknownResultsScreen_CloseF == 0);
    }
    HuPrcSleep(0xA);
    unknownResultsScreen_SkipOffF = 1;
    InitFadeOut(0, 0x10);
    HuAudSeqFadeOut(0x28);
    unknownResultsScreen_ExitF = 1;
    while (1) {
        HuPrcVSleep();
    }
}

void unknownResultsScreen_BonusSprKill(void);

void unknownResultsScreen_BackKill(void);

void unknownResultsScreen_ObjKill(void);

void MBTexAnimSlotKillAll(void);

// Frees everything and goes on when the fade is over.
void unknownResultsScreen_ExitMain(omObjData *obj) {
    if (unknownResultsScreen_ExitF != 0 && WipeStatGet() == 0) {
        unknownResultsScreen_BonusSprKill();
        unknownResultsScreen_SprKill();
        unknownResultsScreen_BackKill();
        unknownResultsScreen_ObjKill();
        MBTexAnimSlotKillAll();
        MBMotionEndShiftClose();
        MBSprSlotKillAll();
        omOvlReturnEx(1);
    }
}

// Sets up the systems of the board and loads the characters.
void unknownResultsScreen_ObjInit(void) {
    MBModelInit();
    MBPlayerModelInit();
    MBTexAnimSlotInit();
    MBMotionEndShiftInit();
    MBSprSlotInit();
}

void unknownResultsScreen_ObjKill(void) {
    MBModelClose();
    MBPlayerClose();
}

void unknownResultsScreen_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
    MBBoardBackCreate();
}

void unknownResultsScreen_BackKill(void) {
    MBBackKill();
    MBBackClose();
}

void unknownResultsScreen_SprPosAdd(s16 group, s16 memberNo, s16 x, s32 y) {
    SprMember *member = HuSprGrpData[group]->members[memberNo];

    member->posX += x;
    member->posY += y;
}

void unknownResultsScreen_SprPosXSet(s16 group, s16 member, s16 value) {
    HuSprGrpData[group]->members[member]->posX = value;
}

void unknownResultsScreen_SprPosYSet(s16 group, s16 member, s16 value) {
    HuSprGrpData[group]->members[member]->posY = value;
}

// Keeps only the attributes in the mask.
void unknownResultsScreen_SprAttrMask(s16 group, s16 member, s32 mask) {
    SprMember *sprite = HuSprGrpData[group]->members[member];

    sprite->attr &= mask;
    sprite->drawAttr = sprite->attr;
}

// Lets the numbers of won coins shrink.
void unknownResultsScreen_BonusCloseAll(void) {
    s32 i;
    s32 j;
    f32 scale;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            SprScaleSet(unknownResultsScreen_BonusSprGrp[i], j + 1, 1.0f, 1.0f);
        }
    }
    for (scale = 1.0f; scale > 0.0f; scale -= 0.3f) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 5; j++) {
                SprScaleSet(unknownResultsScreen_BonusSprGrp[i], j + 1, scale, scale);
            }
        }
        if (unknownResultsScreen_SkipF == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            SprAttrSet(unknownResultsScreen_BonusSprGrp[i], j + 1, 0x8000);
        }
    }
}

// Lets the numbers of won coins grow.
void unknownResultsScreen_BonusOpenAll(void) {
    s32 i;
    s32 j;
    f32 scale;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            unknownResultsScreen_SprAttrMask(unknownResultsScreen_BonusSprGrp[i], j + 1, 0x7FFF);
        }
    }
    for (scale = 0.0f; scale < 1.0; scale += 0.3) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 5; j++) {
                SprScaleSet(unknownResultsScreen_BonusSprGrp[i], j + 1, scale, scale);
            }
        }
        if (unknownResultsScreen_SkipF == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            SprScaleSet(unknownResultsScreen_BonusSprGrp[i], j + 1, 1.0f, 1.0f);
        }
    }
}

// Calculates the ranks from the stars and coins.
void unknownResultsScreen_RankSet(void) {
    s32 score[4];
    s32 order[4];
    s32 player[4];
    s32 rank[4];
    s32 temp;
    s16 i;
    s16 j;
    s32 count;

    for (j = 0; j < 4; j++) {
        score[j] = GwPlayer[j].coins;
        score[j] += GwPlayer[j].stars * 10000;
        order[j] = j;
    }
    for (i = 0; i < 3; i++) {
        for (j = i + 1; j < 4; j++) {
            if (score[i] < score[j]) {
                temp = score[i];
                score[i] = score[j];
                score[j] = temp;
                temp = order[i];
                order[i] = order[j];
                order[j] = temp;
            }
        }
    }
    unknownResultsScreen_Rank[0].rank = 0;
    unknownResultsScreen_Rank[0].player = order[0];
    for (j = 1, i = 0, count = 0; j < 4; j++) {
        count++;
        if (score[j - 1] != score[j]) {
            i = count;
        }
        unknownResultsScreen_Rank[j].rank = i;
        unknownResultsScreen_Rank[j].player = order[j];
    }
    for (j = 0; j < 4; j++) {
        player[j] = unknownResultsScreen_Rank[j].player;
        rank[j] = unknownResultsScreen_Rank[j].rank;
    }
    for (j = 0; j < 4; j++) {
        unknownResultsScreen_Rank[player[j]].player = j;
        unknownResultsScreen_Rank[player[j]].rank = rank[j];
    }
}

// Takes the coins of the minigame out of the player data.
void unknownResultsScreen_CoinAddInit(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        unknownResultsScreen_CoinOld[i] = GwPlayer[i].coins;
        unknownResultsScreen_CoinAdd[i] = GwPlayer[i].coins_mg;
        if ((GwPlayer[i].coins + unknownResultsScreen_CoinAdd[i]) > 999) {
            unknownResultsScreen_CoinAdd[i] = 999 - GwPlayer[i].coins;
        }
        if ((GwPlayer[i].coins + unknownResultsScreen_CoinAdd[i] < 0)) {
            unknownResultsScreen_CoinAdd[i] = -GwPlayer[i].coins;
        }
        GwPlayer[i].coins_total = GwPlayer[i].coins_total + GwPlayer[i].coins_mg;
        unknownResultsScreen_CoinBonus[i] = GwPlayer[i].coins_mg;
        GwPlayer[i].coins_mg = 0;
    }
}

// Creates the numbers of won coins. Each has three digits and a sign.
void unknownResultsScreen_BonusSprCreate(void) {
    s16 digitMax[4];
    s16 digits[4][3];
    void *data;
    s32 sprNo;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        digits[i][0] = (unknownResultsScreen_CoinBonus[i] >= 0 ? unknownResultsScreen_CoinBonus[i] : unknownResultsScreen_CoinBonus[i] * -1) / 100;
        digits[i][1] = ((unknownResultsScreen_CoinBonus[i] >= 0 ? unknownResultsScreen_CoinBonus[i] : unknownResultsScreen_CoinBonus[i] * -1) - digits[i][0] * 100) / 10;
        digits[i][2] = (unknownResultsScreen_CoinBonus[i] >= 0 ? unknownResultsScreen_CoinBonus[i] : unknownResultsScreen_CoinBonus[i] * -1) - digits[i][0] * 100 - digits[i][1] * 10;
        digitMax[i] = 0;
        if ((unknownResultsScreen_CoinBonus[i] >= 0 ? unknownResultsScreen_CoinBonus[i] : unknownResultsScreen_CoinBonus[i] * -1) >= 10) {
            digitMax[i] = 1;
        }
        if ((unknownResultsScreen_CoinBonus[i] >= 0 ? unknownResultsScreen_CoinBonus[i] : unknownResultsScreen_CoinBonus[i] * -1) >= 100) {
            digitMax[i] = 2;
        }
    }
    for (i = 0; i < 4; i++) {
        sprNo = 0;
        unknownResultsScreen_BonusSprGrpNew = SprCreate(6, 5);
        unknownResultsScreen_BonusSprGrp[i] = unknownResultsScreen_BonusSprGrpNew;
        if (unknownResultsScreen_CoinBonus[i] >= 0) {
            data = DataRead(0xC0015);
        } else {
            data = DataRead(0xC0016);
        }
        unknownResultsScreen_BonusBoxAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(unknownResultsScreen_BonusSprGrpNew, sprNo, unknownResultsScreen_BonusBoxAnim[i], 0);
        HuSprParentSet(unknownResultsScreen_BonusSprGrpNew, sprNo, -1);
        SprAttrSet(unknownResultsScreen_BonusSprGrpNew, sprNo, 0x8000);
        if (unknownResultsScreen_CoinBonus[i] >= 0) {
            SprPosSet(unknownResultsScreen_BonusSprGrpNew, sprNo, unknownResultsScreen_FacePosTbl[unknownResultsScreen_Rank[i].player].x - 24, unknownResultsScreen_FacePosTbl[unknownResultsScreen_Rank[i].player].y - 16);
        } else {
            SprPosSet(unknownResultsScreen_BonusSprGrpNew, sprNo, unknownResultsScreen_FacePosTbl[unknownResultsScreen_Rank[i].player].x + 24, unknownResultsScreen_FacePosTbl[unknownResultsScreen_Rank[i].player].y + 16);
        }
        sprNo++;
        SprAnimSet(unknownResultsScreen_BonusSprGrpNew, sprNo, unknownResultsScreen_BonusBoxAnim[i], 0);
        HuSprAnmModeSet(unknownResultsScreen_BonusSprGrpNew, sprNo, 1);
        SprPrioSet(unknownResultsScreen_BonusSprGrpNew, sprNo, 15);
        SprAttrSet(unknownResultsScreen_BonusSprGrpNew, sprNo, 0x1000);
        SprPosSet(unknownResultsScreen_BonusSprGrpNew, sprNo, 0, 0);
        HuSprParentSet(unknownResultsScreen_BonusSprGrpNew, sprNo, 0);
        sprNo++;
        for (j = 0; j < 3; j++) {
            data = DataRead(0xC0017);
            unknownResultsScreen_BonusDigitAnim[i][j] = SprAnimRead(data);
            DataClose(data);
            SprAnimSet(unknownResultsScreen_BonusSprGrpNew, sprNo, unknownResultsScreen_BonusDigitAnim[i][j], 0);
            HuSprAnmModeSet(unknownResultsScreen_BonusSprGrpNew, sprNo, 1);
            SprPrioSet(unknownResultsScreen_BonusSprGrpNew, sprNo, 14);
            SprAttrSet(unknownResultsScreen_BonusSprGrpNew, sprNo, 0x1000);
            HuSprAnmSet(unknownResultsScreen_BonusSprGrpNew, sprNo, digits[i][j], 0);
            HuSprParentSet(unknownResultsScreen_BonusSprGrpNew, sprNo, 0);
            HuSprAnmSpeedSet(unknownResultsScreen_BonusSprGrpNew, sprNo, 0.0f);
            if (unknownResultsScreen_CoinBonus[i] == 0) {
                SprPosSet(unknownResultsScreen_BonusSprGrpNew, sprNo, unknownResultsScreen_BonusDigitPosTbl[digitMax[i]][j], -2);
            } else if (unknownResultsScreen_CoinBonus[i] > 0) {
                SprPosSet(unknownResultsScreen_BonusSprGrpNew, sprNo, unknownResultsScreen_BonusDigitPosTbl[digitMax[i]][j] + 4, -2);
            } else {
                SprPosSet(unknownResultsScreen_BonusSprGrpNew, sprNo, unknownResultsScreen_BonusDigitPosTbl[digitMax[i]][j] + 4, 2);
            }
            sprNo++;
        }
        data = DataRead(0xC0017);
        unknownResultsScreen_BonusSignAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(unknownResultsScreen_BonusSprGrpNew, sprNo, unknownResultsScreen_BonusSignAnim[i], 0);
        HuSprAnmModeSet(unknownResultsScreen_BonusSprGrpNew, sprNo, 1);
        SprPrioSet(unknownResultsScreen_BonusSprGrpNew, sprNo, 14);
        SprAttrSet(unknownResultsScreen_BonusSprGrpNew, sprNo, 0x1000);
        HuSprParentSet(unknownResultsScreen_BonusSprGrpNew, sprNo, 0);
        if (unknownResultsScreen_CoinBonus[i] == 0) {
            SprPosSet(unknownResultsScreen_BonusSprGrpNew, sprNo, -1000, -2);
            HuSprAnmSet(unknownResultsScreen_BonusSprGrpNew, sprNo, 10, 0);
        } else if (unknownResultsScreen_CoinBonus[i] > 0) {
            HuSprAnmSet(unknownResultsScreen_BonusSprGrpNew, sprNo, 11, 0);
            SprPosSet(unknownResultsScreen_BonusSprGrpNew, sprNo, unknownResultsScreen_BonusDigitPosTbl[digitMax[i]][2 - digitMax[i]] - 4, -2);
        } else {
            HuSprAnmSet(unknownResultsScreen_BonusSprGrpNew, sprNo, 12, 0);
            SprPosSet(unknownResultsScreen_BonusSprGrpNew, sprNo, unknownResultsScreen_BonusDigitPosTbl[digitMax[i]][2 - digitMax[i]] - 4, 2);
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            SprAttrSet(unknownResultsScreen_BonusSprGrp[i], j + 1, 0x8000);
        }
    }
}

// Writes the coins that are still to be added into the sprites.
void unknownResultsScreen_BonusNumSet(void) {
    s16 rest[4];
    s16 digitMax[4];
    s16 digits[4][3];
    s16 sprNo;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        rest[i] = unknownResultsScreen_CoinBonus[i] - (GwPlayer[i].coins - unknownResultsScreen_CoinOld[i]);
        digits[i][0] = (rest[i] >= 0 ? rest[i] : rest[i] * -1) / 100;
        digits[i][1] = ((rest[i] >= 0 ? rest[i] : rest[i] * -1) - digits[i][0] * 100) / 10;
        digits[i][2] = (rest[i] >= 0 ? rest[i] : rest[i] * -1) - digits[i][0] * 100 - digits[i][1] * 10;
        digitMax[i] = 0;
        if ((rest[i] >= 0 ? rest[i] : rest[i] * -1) >= 10) {
            digitMax[i] = 1;
        }
        if ((rest[i] >= 0 ? rest[i] : rest[i] * -1) >= 100) {
            digitMax[i] = 2;
        }
    }
    for (i = 0; i < 4; i++) {
        sprNo = 2;
        for (j = 0; j < 3; j++) {
            HuSprAnmSet(unknownResultsScreen_BonusSprGrp[i], sprNo, digits[i][j], 0);
            if (rest[i] == 0) {
                if (unknownResultsScreen_CoinBonus[i] >= 0) {
                    SprPosSet(unknownResultsScreen_BonusSprGrp[i], sprNo, unknownResultsScreen_BonusDigitPosTbl2[digitMax[i]][j], -2);
                } else {
                    SprPosSet(unknownResultsScreen_BonusSprGrp[i], sprNo, unknownResultsScreen_BonusDigitPosTbl2[digitMax[i]][j], 2);
                }
            } else if (rest[i] > 0) {
                SprPosSet(unknownResultsScreen_BonusSprGrp[i], sprNo, unknownResultsScreen_BonusDigitPosTbl2[digitMax[i]][j] + 4, -2);
            } else {
                SprPosSet(unknownResultsScreen_BonusSprGrp[i], sprNo, unknownResultsScreen_BonusDigitPosTbl2[digitMax[i]][j] + 4, 2);
            }
            sprNo++;
        }
        if (rest[i] == 0) {
            SprPosSet(unknownResultsScreen_BonusSprGrp[i], sprNo, -1000, -2);
            HuSprAnmSet(unknownResultsScreen_BonusSprGrp[i], sprNo, 10, 0);
        } else if (rest[i] > 0) {
            HuSprAnmSet(unknownResultsScreen_BonusSprGrp[i], sprNo, 11, 0);
            SprPosSet(unknownResultsScreen_BonusSprGrp[i], sprNo, unknownResultsScreen_BonusDigitPosTbl2[digitMax[i]][2 - digitMax[i]] - 4, -2);
        } else {
            HuSprAnmSet(unknownResultsScreen_BonusSprGrp[i], sprNo, 12, 0);
            SprPosSet(unknownResultsScreen_BonusSprGrp[i], sprNo, unknownResultsScreen_BonusDigitPosTbl2[digitMax[i]][2 - digitMax[i]] - 4, 2);
        }
    }
}

// Players whose rank has changed move out of the board to the right and come back in their new row.
void unknownResultsScreen_RankMoveExec(void) {
    s16 delay[4];
    s16 offsetX[4];
    f32 angle[4];
    s8 usedRow[4];
    s8 newRank[4];
    s8 oldRank[4];
    u16 speed;
    s32 i;
    s32 j;
    s32 k;
    s32 time;
    s32 outX;
    s32 rank = 0;
    s32 *starNums = unknownResultsScreen_StarNumSprGrp;
    s32 *coinXs = unknownResultsScreen_CoinXSprGrp;
    s32 step;
    s32 *coinXs2;
    s16 rate;

    for (i = 0; i < 4; i++) {
        unknownResultsScreen_RankOld[i] = unknownResultsScreen_Rank[i];
    }
    unknownResultsScreen_RankSet();
    speed = unknownResultsScreen_SkipF != 0 ? 3 : 1;
    for (i = 0; i < 4; i++) {
        oldRank[unknownResultsScreen_RankOld[i].player] = unknownResultsScreen_RankOld[i].rank;
        newRank[unknownResultsScreen_Rank[i].player] = unknownResultsScreen_Rank[i].rank;
    }
    for (time = 0, step = speed; time < 90; time += step * 5) {
        for (i = 0, k = 0; i < 4; i++) {
            outX = sindf(time) * 25.0f * step;
            if (newRank[unknownResultsScreen_RankOld[i].player] != oldRank[unknownResultsScreen_RankOld[i].player] || unknownResultsScreen_RankOld[i].rank != unknownResultsScreen_Rank[i].rank) {
                unknownResultsScreen_SprPosAdd(unknownResultsScreen_FaceSprGrpNo, i + 1, outX, 0);
                unknownResultsScreen_SprPosAdd(unknownResultsScreen_FrameSprGrpNo, i + 1, outX * 2, 0);
                unknownResultsScreen_SprPosAdd(unknownResultsScreen_StarSprGrpNo, i + 1, outX, 0);
                unknownResultsScreen_SprPosAdd(unknownResultsScreen_CoinSprGrpNo, i + 1, outX, 0);
                unknownResultsScreen_SprPosAdd(starNums[i], 0, outX, 0);
                unknownResultsScreen_SprPosAdd(coinXs[i], 0, outX, 0);
            }
            for (j = 0; j < 3; j++, k++) {
                if (newRank[unknownResultsScreen_RankOld[i].player] != oldRank[unknownResultsScreen_RankOld[i].player] || unknownResultsScreen_RankOld[i].rank != unknownResultsScreen_Rank[i].rank) {
                    unknownResultsScreen_SprPosAdd(unknownResultsScreen_DigitSprGrpNo, k + 1, outX, 0);
                }
            }
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        if (newRank[unknownResultsScreen_RankOld[i].player] != oldRank[unknownResultsScreen_RankOld[i].player] || unknownResultsScreen_RankOld[i].rank != unknownResultsScreen_Rank[i].rank) {
            usedRow[unknownResultsScreen_RankOld[i].player] = 0;
        } else {
            usedRow[unknownResultsScreen_RankOld[i].player] = 1;
        }
    }
    for (i = 0, k = 0; i < 4; i++) {
        if (newRank[unknownResultsScreen_RankOld[i].player] != oldRank[unknownResultsScreen_RankOld[i].player] || unknownResultsScreen_RankOld[i].rank != unknownResultsScreen_Rank[i].rank) {
            for (rank = unknownResultsScreen_Rank[i].rank; rank < 4; rank++) {
                if (usedRow[rank] == 0) {
                    usedRow[rank] = 1;
                    break;
                }
            }
            rank = rank < 4 ? rank : 0;
            unknownResultsScreen_SprPosYSet(unknownResultsScreen_FaceSprGrpNo, i + 1, unknownResultsScreen_FacePosTbl[rank].y);
            unknownResultsScreen_SprPosYSet(unknownResultsScreen_FrameSprGrpNo, i + 1, unknownResultsScreen_FacePosTbl[rank].y * 2);
            unknownResultsScreen_SprPosYSet(unknownResultsScreen_StarSprGrpNo, i + 1, unknownResultsScreen_StarPosTbl[rank].y);
            unknownResultsScreen_SprPosYSet(unknownResultsScreen_CoinSprGrpNo, i + 1, unknownResultsScreen_CoinPosTbl[rank].y);
            unknownResultsScreen_SprPosYSet(starNums[i], 0, unknownResultsScreen_NumPosTbl[rank].y);
            unknownResultsScreen_SprPosYSet(coinXs[i], 0, unknownResultsScreen_NumPosTbl[rank].y);
        }
        for (j = 0; j < 3; j++, k++) {
            if (newRank[unknownResultsScreen_RankOld[i].player] != oldRank[unknownResultsScreen_RankOld[i].player] || unknownResultsScreen_RankOld[i].rank != unknownResultsScreen_Rank[i].rank) {
                unknownResultsScreen_SprPosYSet(unknownResultsScreen_DigitSprGrpNo, k + 1, unknownResultsScreen_CoinPosTbl[rank].y + 4);
            }
        }
        if (unknownResultsScreen_RankOld[i].rank == unknownResultsScreen_Rank[i].rank) {
            HuSprAnmSet(unknownResultsScreen_FaceSprGrpNo, i + 1, 0, 0);
        } else if (unknownResultsScreen_RankOld[i].rank > unknownResultsScreen_Rank[i].rank) {
            HuSprAnmSet(unknownResultsScreen_FaceSprGrpNo, i + 1, 1, 0);
        } else {
            HuSprAnmSet(unknownResultsScreen_FaceSprGrpNo, i + 1, 2, 0);
        }
    }
    for (i = 0; i < 4; i++) {
        if (newRank[unknownResultsScreen_RankOld[i].player] != oldRank[unknownResultsScreen_RankOld[i].player] || unknownResultsScreen_RankOld[i].rank != unknownResultsScreen_Rank[i].rank) {
            delay[i] = unknownResultsScreen_Rank[i].rank * 8;
        } else {
            delay[i] = -1;
        }
        angle[i] = 0.0f;
    }
    time = 0;
    do {
        rate = speed;
        for (i = 0; i < 4; i++) {
            if (delay[i] >= 0) {
                if (unknownResultsScreen_SkipF != 0) {
                    delay[i] = 0;
                }
                if (delay[i] < time) {
                    offsetX[i] = -sindf(angle[i]) * (rate * 25);
                    unknownResultsScreen_SprPosAdd(unknownResultsScreen_FaceSprGrpNo, i + 1, offsetX[i], 0);
                    unknownResultsScreen_SprPosAdd(unknownResultsScreen_FrameSprGrpNo, i + 1, offsetX[i] * 2, 0);
                    unknownResultsScreen_SprPosAdd(unknownResultsScreen_StarSprGrpNo, i + 1, offsetX[i], 0);
                    coinXs2 = unknownResultsScreen_CoinXSprGrp;
                    unknownResultsScreen_SprPosAdd(unknownResultsScreen_CoinSprGrpNo, i + 1, offsetX[i], 0);
                    unknownResultsScreen_SprPosAdd(starNums[i], 0, offsetX[i], 0);
                    unknownResultsScreen_SprPosAdd(coinXs2[i], 0, offsetX[i], 0);
                    for (j = 0; j < 3; j++) {
                        unknownResultsScreen_SprPosAdd(unknownResultsScreen_DigitSprGrpNo, i * 3 + j + 1, offsetX[i], 0);
                    }
                    angle[i] += rate * 5;
                    if (angle[i] >= 90.0f) {
                        delay[i] = -1;
                        if (unknownResultsScreen_SkipF == 0) {
                            omVibrate(i, 2, 3, 10);
                        }
                    }
                }
            }
        }
        time++;
        HuPrcVSleep();
    } while (delay[0] >= 0 || delay[1] >= 0 || delay[2] >= 0 || delay[3] >= 0);
    for (i = 0, k = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (unknownResultsScreen_Rank[j].rank == i) {
                SprPosSet(unknownResultsScreen_RankSprGrpNo, k + 1, unknownResultsScreen_RankPosTbl[unknownResultsScreen_Rank[j].player].x, unknownResultsScreen_RankPosTbl[unknownResultsScreen_Rank[j].player].y);
            } else {
                SprPosSet(unknownResultsScreen_RankSprGrpNo, k + 1, -1000, unknownResultsScreen_RankPosTbl[j].y);
            }
            k++;
        }
    }
}

// Sets how many coins are added in each frame.
void unknownResultsScreen_CoinAddSpeedSet(s16 time) {
    s16 i;
    f32 rate;
    s32 frames;

    for (i = 0; i < 4; i++) {
        frames = time;
        if ((unknownResultsScreen_CoinAdd[i] >= 0) ? (frames >= unknownResultsScreen_CoinAdd[i]) : (frames >= -unknownResultsScreen_CoinAdd[i])) {
            if (unknownResultsScreen_CoinAdd[i] >= 0) {
                unknownResultsScreen_CoinAddStep[i] = 1;
            } else {
                unknownResultsScreen_CoinAddStep[i] = -1;
            }
        } else {
            rate = (f32) unknownResultsScreen_CoinAdd[i] / frames;
            if (unknownResultsScreen_CoinAdd[i] >= 0) {
                rate += 0.5f;
            } else {
                rate -= 0.5f;
            }
            unknownResultsScreen_CoinAddStep[i] = rate;
        }
        unknownResultsScreen_CoinAddNum[i] = 0;
    }
}

#define ABS(x) ((x) < 0 ? -(x) : (x))

void AdjustPlayerCoins(s32 index, s32 count);

// Adds the coins of one frame. Returns TRUE when everybody has got them.
s32 unknownResultsScreen_CoinAddUpdate(void) {
    s16 upF;
    s8 upF2 = 0;
    s8 downF = 0;
    s8 upSeF = 0;
    s8 downSeF = 0;
    s8 i;
    s8 endNum;
    s32 pad[4]; // Never used. Only the size of the stack frame in the ROM asks for it.

    for (i = 0, endNum = 0; i < 4; i++) {
        if (unknownResultsScreen_CoinAddNum[i] != unknownResultsScreen_CoinAdd[i]) {
            if (ABS(unknownResultsScreen_CoinAddNum[i] + unknownResultsScreen_CoinAddStep[i]) > ABS(unknownResultsScreen_CoinAdd[i])) {
                AdjustPlayerCoins(i, -unknownResultsScreen_CoinAddNum[i] + unknownResultsScreen_CoinAdd[i]);
                unknownResultsScreen_CoinAddNum[i] = unknownResultsScreen_CoinAdd[i];
            } else {
                unknownResultsScreen_CoinAddNum[i] += unknownResultsScreen_CoinAddStep[i];
                AdjustPlayerCoins(i, unknownResultsScreen_CoinAddStep[i]);
            }
            if (!upF2 && (upF = unknownResultsScreen_CoinAddStep[i] > 0)) {
                if (unknownResultsScreen_CoinUpSeTime < 2) {
                    upSeF = 1;
                }
                unknownResultsScreen_CoinUpSeTime++;
                if (unknownResultsScreen_CoinUpSeTime >= 3) {
                    unknownResultsScreen_CoinUpSeTime = 0;
                }
                upF2 = 1;
            }
            if (!downF && unknownResultsScreen_CoinAddStep[i] < 0) {
                if (unknownResultsScreen_CoinDownSeTime < 2) {
                    downSeF = 1;
                }
                unknownResultsScreen_CoinDownSeTime++;
                if (unknownResultsScreen_CoinDownSeTime >= 3) {
                    unknownResultsScreen_CoinDownSeTime = 0;
                }
                downF = 1;
            }
        } else {
            endNum++;
        }
    }
    if (upSeF == 1) {
        PlaySound(252);
    } else if (downSeF == 1) {
        PlaySound(87);
    }
    return endNum > 3;
}

// Frees the sprites of the bonus.
void unknownResultsScreen_BonusSprKill(void) {
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        SprAnimKill(unknownResultsScreen_BonusBoxAnim[i]);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            SprAnimKill(unknownResultsScreen_BonusDigitAnim[i][j]);
        }
    }
    for (i = 0; i < 4; i++) {
        SprAnimKill(unknownResultsScreen_BonusSignAnim[i]);
    }
    for (i = 0; i < 4; i++) {
        SprKill(unknownResultsScreen_BonusSprGrp[i]);
    }
}
