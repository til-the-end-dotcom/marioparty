// The results after a board: the ranking, a page with details, and then all coins and stars of the human players go
// into the coin box.

#include "ResultsScene.h"
#include "259EB0.h"

typedef struct BoxPos {
/* 0x00 */ f32 x;
/* 0x04 */ char pad_04[0x4];
/* 0x08 */ f32 z;
} BoxPos;
typedef struct SpritePos {
    s16 x;
    s16 y;
} SpritePos;

// Keeps the coin sounds apart.
s32 resultsScene_CoinSoundTimer = 3;
BoxPos resultsScene_BoxPos = { -60.0f, { -63, -16, 0, 0 }, 0.0f };
Vec resultsScene_BoxStartPos = { -60.0f, 200.0f, 0.0f };

Vec resultsScene_CoinPosTbl[] = {
    { -60.0f, 200.0f, 0.0f },
    { -90.0f, 200.0f, 0.0f },
    { -30.0f, 200.0f, 0.0f }
};

// The Goomba leaves the picture here.
Vec3f resultsScene_KuriboGoal = { -500.0f, -30.0f, 0.0f };
s32 resultsScene_BackNoTbl[] = { 6, 17, 26, 38, 46, 55, 67, 76, 76, 102, 76 };
s32 resultsScene_StatusMoveTbl[] = { 14, 15, 16, 17 };
f32 resultsScene_ArrowOffset[2] = { 0.0f, 0.0f };
// First of the four columns that are shown.
s32 resultsScene_ListTop = 0;
s32 resultsScene_ListCursor = 0;
SpritePos resultsScene_CursorPosTbl[] = { { 136, 105 }, { 179, 105 }, { 222, 105 }, { 267, 105 } };
SpritePos resultsScene_ListIconPosTbl[] = { { 136, 64 }, { 179, 64 }, { 222, 64 }, { 267, 64 } };
SpritePos resultsScene_ListWinPosTbl[] = { { 106, 70 }, { 150, 70 }, { 194, 70 }, { 238, 70 } };
SpritePos resultsScene_Char2PosTbl[4] = { { 76, 80 }, { 76, 100 }, { 76, 120 }, { 76, 140 } };
SpritePos resultsScene_Char1PosTbl[4] = { { 36, 80 }, { 36, 100 }, { 36, 120 }, { 36, 140 } };
SpritePos resultsScene_BoardNamePos[] = { { 107, 38 } };
SpritePos resultsScene_PlayTypePos[] = { { 240, 35 } };
SpritePos resultsScene_ArrowPosTbl[2] = { { 120, 157 }, { 280, 157 } };
f32 resultsScene_ListIconScaleTbl[11] = { 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f };
s32 resultsScene_ListIconFileTbl[11] = { 0xA0014, 0xA0013, 0xA018D, 0xA018E, 0xA0190, 0xA018F, 0xA0191, 0xA0192, 0xA0193, 0xA0194, 0xA0195 };
s32 resultsScene_ArrowFileTbl[2] = { 0xA0112, 0xA0113 };
s32 resultsScene_PlayTypeFileTbl[] = { 0xA0189, 0xA018A, 0xA018B };
s32 resultsScene_BoardNameFileTbl[] = { 0xA0196, 0xA0197, 0xA0198, 0xA0199, 0xA019A, 0xA019B, 0xA019C, 0xA019D };
s32 resultsScene_Char2FileTbl[] = { 110, 111, 112, 113, 114, 115 };
s32 resultsScene_Char1FileTbl[] = { 0xA010C, 0xA010D, 0xA010E, 0xA010F, 0xA0110, 0xA0111 };

s32 resultsScene_ListMesTbl[] = {
    0x4F4,
    0x4F5,
    0x4F6,
    0x4F7,
    0x4F8,
    0x4F9,
    0x4FA,
    0x4FB,
    0x4FC,
    0x4FD,
    0x4FE
};

extern s32 resultsScene_ArrowGroup;
extern s32 resultsScene_ListIconGroup;

typedef struct ResultWindow {
    char unk_00[8];
    u8 lineHeight;
    char unk_09[0x1B];
    s16 textWidth;
    char unk_26[0x256];
} ResultWindow;

extern ResultWindow *HuWinData;
extern u8 resultsScene_ListText[11][4][8];
extern s32 resultsScene_Char1Group;
extern s32 resultsScene_Char2Group;
extern s32 resultsScene_BoardNameGroup;
extern s32 resultsScene_BoardNameAnim;
extern s32 resultsScene_CursorGroup;
extern s32 resultsScene_CursorAnim;
extern s32 resultsScene_PlayTypeGroup;
extern s32 resultsScene_PlayTypeAnim;
extern s16 ContBtnRep[];
// Lower half of the first entry of SumNumGroup.
extern s16 resultsScene_SumCoinGroupNo;
extern s32 resultsScene_CoinNo;

typedef struct StarMoveWork {
/* 0x00 */ char pad_00[0x1C];
/* 0x1C */ f32 y;
/* 0x20 */ char pad_20[0x4];
/* 0x24 */ f32 radius;
/* 0x28 */ f32 angle;
/* 0x2C */ char pad_2C[0x20];
/* 0x4C */ u8 starNo;
/* 0x4D */ u8 timer;
} StarMoveWork;

extern void *resultsScene_SumIconSpr[2];

void GWBoardStarNumAdd(s32, u16);
void GWPlayNumInc(s16 index);
s16 GetSumOfPlayerStars(void);
void MBSprSetCloseAll(void);
void MBModelClose(void);
void MBCharFilmKill(void *);
void MBSprSlotKill(s32);
void MBSprSlotScaleSet(s32, f32, f32);
void MBStatusRankSet(s32 arg0, s32 arg1);
void resultsScene_BoxExec(void);
s32 MBSprSlotCreate(s32 dataNum, u16 prio, s16 x, s16 y);

// Starts the overlay: sets up the systems and creates the objects.
void resultsScene_OvlEntry(void) {
    s32 i;

    omInitObjMan(0x64, 0x50);
    resultsScene_CoinTotal = 0;
    for (i = 0; i < 4; i++) {
        resultsScene_PlayerCoin[GwCommon.boardWork[i]] = GwPlayer[GwCommon.boardWork[i]].coins;
        if (!(GwPlayer[GwCommon.boardWork[i]].flags & 1)) {
            resultsScene_CoinTotal += resultsScene_PlayerCoin[GwCommon.boardWork[i]];
        }
    }

    resultsScene_StarTotal = 0;
    
    for (i = 0; i < 4; i++) {
        if (!(GwPlayer[GwCommon.boardWork[i]].flags & 1)) {
            resultsScene_StarTotal += GwPlayer[GwCommon.boardWork[i]].stars + GwCommon.boardWork[GwCommon.boardWork[i] + 10];
        }    
    }

    resultsScene_BackInit();
    HuWinInit();
    MBSprSetInit();
    MBModelInit();
    MBSprSlotInit();
    resultsScene_RankCreate();
    omAddPrcObj(resultsScene_Main, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, &resultsScene_ExitWatch);
}

// Moves the cursor and changes its color.
void resultsScene_CursorMain(omObjData *obj) {
    s32 alpha;

    obj->trans.x += 10.0f;
    if (obj->trans.x >= 360.0f) {
        obj->trans.x -= 360.0f;
    }
    alpha = (u8)(sinf(obj->trans.x * 0.017453292519943295) * 32.0f + 223.0f);
    HuSprColorSet(resultsScene_CursorGroupNo, 0, 0x40, 0x40, alpha);
    obj->trans.y += 20.0f;
    if (obj->trans.y >= 360.0f) {
        obj->trans.y -= 360.0f;
    }
    resultsScene_ArrowOffset[0] += sindf(obj->trans.y) * 0.75f;
    SprPosSet(resultsScene_ArrowGroup, 1, resultsScene_ArrowPosTbl[0].x + resultsScene_ArrowOffset[0], resultsScene_ArrowPosTbl[0].y);
    SprPosSet(resultsScene_ArrowGroup, 2, resultsScene_ArrowPosTbl[1].x - resultsScene_ArrowOffset[0], resultsScene_ArrowPosTbl[1].y);
}

void HuWinDispOff(s16 win);
void HuWinDispOn(s16 win);

// Shows the four columns from ListTop on and the text for the chosen one.
void resultsScene_ListUpdate(void) {
    s32 i;

    if (resultsScene_ListTop == 0) {
        SprAttrSet(resultsScene_ArrowGroup, 1, 0x8000);
    } else {
        SprAttrReset(resultsScene_ArrowGroup, 1, 0x8000);
    }
    if (resultsScene_ListTop == 7) {
        SprAttrSet(resultsScene_ArrowGroup, 2, 0x8000);
    } else {
        SprAttrReset(resultsScene_ArrowGroup, 2, 0x8000);
    }
    for (i = 0; i < 11;) {
        SprAttrSet(resultsScene_ListIconGroup, ++i, 0x8000);
    }
    for (i = 0; i < 4; i++) {
        SprAttrReset(resultsScene_ListIconGroup, i + (s16)(resultsScene_ListTop + 1), 0x8000);
        SprPosSet(resultsScene_ListIconGroup, i + (s16)(resultsScene_ListTop + 1), resultsScene_ListIconPosTbl[i].x / resultsScene_ListIconScaleTbl[i + resultsScene_ListTop], resultsScene_ListIconPosTbl[i].y / resultsScene_ListIconScaleTbl[i + resultsScene_ListTop]);
    }
    SprPosSet(resultsScene_CursorGroupNo, 0, resultsScene_CursorPosTbl[resultsScene_ListCursor].x, resultsScene_CursorPosTbl[resultsScene_ListCursor].y);
    for (i = 0; i < 11; i++) {
        HuWinDispOff(resultsScene_ListWin[i]);
    }
    for (i = 0; i < 4; i++) {
        HuWinDispOn(resultsScene_ListWin[i + resultsScene_ListTop]);
        HuWinPosSet(resultsScene_ListWin[i + resultsScene_ListTop], resultsScene_ListWinPosTbl[i].x, resultsScene_ListWinPosTbl[i].y);
    }
    HuWinMesClear(resultsScene_GuideWin->winId);
    HuWinMesSpeedSet(resultsScene_GuideWin->winId, 0);
    LoadStringIntoWindow(resultsScene_GuideWin->winId, (void *) resultsScene_ListMesTbl[resultsScene_ListTop + resultsScene_ListCursor], -1, -1);
}

// Writes the numbers of the four players into the eleven columns.
void resultsScene_ListWinSet(void) {
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 11; i++) {
        switch (i) {
            case 0:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsScene_ListText[i][j], "%3d", GwPlayer[GwCommon.boardWork[j]].stars);
                    HuWinInsertMesSet(resultsScene_ListWin[i], resultsScene_ListText[i][j], j);
                }
                HuWinData[resultsScene_ListWin[i]].textWidth = 20;
                LoadStringIntoWindow(resultsScene_ListWin[i], (void *)0x4FF, 20, 4);
                break;
            case 1:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsScene_ListText[i][j], "%3d", GwPlayer[GwCommon.boardWork[j]].coins);
                    HuWinInsertMesSet(resultsScene_ListWin[i], resultsScene_ListText[i][j], j);
                }
                HuWinData[resultsScene_ListWin[i]].textWidth = 20;
                LoadStringIntoWindow(resultsScene_ListWin[i], (void *)0x4FF, 20, 4);
                break;
            case 2:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsScene_ListText[i][j], "%4d", GwPlayer[GwCommon.boardWork[j]].coins_total);
                    for (k = 0; k < 4; k++) {
                        if (resultsScene_ListText[i][j][k] == '-') {
                            resultsScene_ListText[i][j][k] = '=';
                        }
                    }
                    HuWinInsertMesSet(resultsScene_ListWin[i], resultsScene_ListText[i][j], j);
                }
                HuWinData[resultsScene_ListWin[i]].textWidth = 15;
                LoadStringIntoWindow(resultsScene_ListWin[i], (void *)0x4FF, 15, 4);
                break;
            case 3:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsScene_ListText[i][j], "%3d", GwPlayer[GwCommon.boardWork[j]].coins_max);
                    HuWinInsertMesSet(resultsScene_ListWin[i], resultsScene_ListText[i][j], j);
                }
                HuWinData[resultsScene_ListWin[i]].textWidth = 20;
                LoadStringIntoWindow(resultsScene_ListWin[i], (void *)0x4FF, 20, 4);
                break;
            case 4:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsScene_ListText[i][j], "%3d", (s8)GwPlayer[GwCommon.boardWork[j]].blue_count);
                    HuWinInsertMesSet(resultsScene_ListWin[i], resultsScene_ListText[i][j], j);
                }
                HuWinData[resultsScene_ListWin[i]].textWidth = 20;
                LoadStringIntoWindow(resultsScene_ListWin[i], (void *)0x4FF, 20, 4);
                break;
            case 5:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsScene_ListText[i][j], "%3d", (s8)GwPlayer[GwCommon.boardWork[j]].red_count);
                    HuWinInsertMesSet(resultsScene_ListWin[i], resultsScene_ListText[i][j], j);
                }
                HuWinData[resultsScene_ListWin[i]].textWidth = 20;
                LoadStringIntoWindow(resultsScene_ListWin[i], (void *)0x4FF, 20, 4);
                break;
            case 6:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsScene_ListText[i][j], "%3d", (s8)GwPlayer[GwCommon.boardWork[j]].happening_count);
                    HuWinInsertMesSet(resultsScene_ListWin[i], resultsScene_ListText[i][j], j);
                }
                HuWinData[resultsScene_ListWin[i]].textWidth = 20;
                LoadStringIntoWindow(resultsScene_ListWin[i], (void *)0x4FF, 20, 4);
                break;
            case 7:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsScene_ListText[i][j], "%3d", (s8)GwPlayer[GwCommon.boardWork[j]].minigame_count);
                    HuWinInsertMesSet(resultsScene_ListWin[i], resultsScene_ListText[i][j], j);
                }
                HuWinData[resultsScene_ListWin[i]].textWidth = 20;
                LoadStringIntoWindow(resultsScene_ListWin[i], (void *)0x4FF, 20, 4);
                break;
            case 8:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsScene_ListText[i][j], "%3d", (s8)GwPlayer[GwCommon.boardWork[j]].chance_count);
                    HuWinInsertMesSet(resultsScene_ListWin[i], resultsScene_ListText[i][j], j);
                }
                HuWinData[resultsScene_ListWin[i]].textWidth = 20;
                LoadStringIntoWindow(resultsScene_ListWin[i], (void *)0x4FF, 20, 4);
                break;
            case 9:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsScene_ListText[i][j], "%3d", (s8)GwPlayer[GwCommon.boardWork[j]].mushroom_count);
                    HuWinInsertMesSet(resultsScene_ListWin[i], resultsScene_ListText[i][j], j);
                }
                HuWinData[resultsScene_ListWin[i]].textWidth = 20;
                LoadStringIntoWindow(resultsScene_ListWin[i], (void *)0x4FF, 20, 4);
                break;
            case 10:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsScene_ListText[i][j], "%3d", (s8)GwPlayer[GwCommon.boardWork[j]].bowser_count);
                    HuWinInsertMesSet(resultsScene_ListWin[i], resultsScene_ListText[i][j], j);
                }
                HuWinData[resultsScene_ListWin[i]].textWidth = 20;
                LoadStringIntoWindow(resultsScene_ListWin[i], (void *)0x4FF, 20, 4);
                break;
        }
    }
}

void HuSprAnmSpeedSet(s16, s16, f32);

void HuWinStyledDispOn(s32 winId);

void HuWinStyledPriSet(s16 winId, s32 priority);

// Creates the sprites of the page with the details of the game.
void resultsScene_DetailCreate(void) {
    void *data;
    s32 i;
    omObjData *obj;

    resultsScene_Char1Group = SprCreate(5, 5);
    SprPosSet(resultsScene_Char1Group, 0, 0, 0);
    for (i = 0; i < 4; i++) {
        data = DataRead(resultsScene_Char1FileTbl[GwPlayer[GwCommon.boardWork[i]].character]);
        resultsScene_Char1Anim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(resultsScene_Char1Group, i + 1, resultsScene_Char1Anim[i], 0);
        HuSprAnmModeSet(resultsScene_Char1Group, i + 1, 1);
        SprPrioSet(resultsScene_Char1Group, i + 1, 16);
        SprAttrSet(resultsScene_Char1Group, i + 1, 0x1000);
        SprPosSet(resultsScene_Char1Group, i + 1, resultsScene_Char1PosTbl[i].x, resultsScene_Char1PosTbl[i].y);
    }

    resultsScene_Char2Group = SprCreate(5, 5);
    SprPosSet(resultsScene_Char2Group, 0, 0, 0);
    for (i = 0; i < 4; i++) {
        data = DataRead(resultsScene_Char2FileTbl[GwPlayer[GwCommon.boardWork[i]].character]);
        resultsScene_Char2Anim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(resultsScene_Char2Group, i + 1, resultsScene_Char2Anim[i], 0);
        HuSprAnmModeSet(resultsScene_Char2Group, i + 1, 1);
        SprPrioSet(resultsScene_Char2Group, i + 1, 16);
        SprAttrSet(resultsScene_Char2Group, i + 1, 0x1000);
        SprPosSet(resultsScene_Char2Group, i + 1, resultsScene_Char2PosTbl[i].x, resultsScene_Char2PosTbl[i].y);
    }

    resultsScene_BoardNameGroup = SprCreate(1, 5);
    SprPosSet(resultsScene_BoardNameGroup, 0, 0, 0);
    data = DataRead(resultsScene_BoardNameFileTbl[GwSystem.curBoardIndex]);
    resultsScene_BoardNameAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(resultsScene_BoardNameGroup, 0, resultsScene_BoardNameAnim, 0);
    HuSprAnmModeSet(resultsScene_BoardNameGroup, 0, 1);
    SprPrioSet(resultsScene_BoardNameGroup, 0, 16);
    SprAttrSet(resultsScene_BoardNameGroup, 0, 0x1000);
    SprPosSet(resultsScene_BoardNameGroup, 0, resultsScene_BoardNamePos[0].x, resultsScene_BoardNamePos[0].y);

    resultsScene_PlayTypeGroup = SprCreate(1, 5);
    SprPosSet(resultsScene_PlayTypeGroup, 0, 0, 0);
    data = DataRead(resultsScene_PlayTypeFileTbl[GwSystem.playType]);
    resultsScene_PlayTypeAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(resultsScene_PlayTypeGroup, 0, resultsScene_PlayTypeAnim, 0);
    HuSprAnmModeSet(resultsScene_PlayTypeGroup, 0, 1);
    SprPrioSet(resultsScene_PlayTypeGroup, 0, 16);
    SprAttrSet(resultsScene_PlayTypeGroup, 0, 0x1000);
    SprPosSet(resultsScene_PlayTypeGroup, 0, resultsScene_PlayTypePos[0].x, resultsScene_PlayTypePos[0].y);
    HuSprColorSet(resultsScene_PlayTypeGroup, 0, 255, 255, 255);

    resultsScene_CursorGroup = SprCreate(1, 5);
    SprPosSet(resultsScene_CursorGroup, 0, 0, 0);
    data = DataRead(0xA018C);
    resultsScene_CursorAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(resultsScene_CursorGroup, 0, resultsScene_CursorAnim, 0);
    HuSprAnmModeSet(resultsScene_CursorGroup, 0, 1);
    SprPrioSet(resultsScene_CursorGroup, 0, 0x8000);
    SprAttrSet(resultsScene_CursorGroup, 0, 0x1000);
    SprPosSet(resultsScene_CursorGroup, 0, resultsScene_CursorPosTbl[resultsScene_ListCursor].x, resultsScene_CursorPosTbl[resultsScene_ListCursor].y);
    HuSprColorSet(resultsScene_CursorGroup, 0, 64, 64, 128);
    obj = omAddObj(0x1000, 0, 0, -1, resultsScene_CursorMain);
    resultsScene_CursorObj = obj;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    resultsScene_ArrowOffset[0] = resultsScene_ArrowOffset[1] = obj->trans.y;

    resultsScene_ArrowGroup = SprCreate(3, 5);
    SprPosSet(resultsScene_ArrowGroup, 0, 0, 0);
    for (i = 0; i < 2; i++) {
        data = DataRead(resultsScene_ArrowFileTbl[i]);
        resultsScene_ArrowAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(resultsScene_ArrowGroup, i + 1, resultsScene_ArrowAnim[i], 0);
        HuSprAnmModeSet(resultsScene_ArrowGroup, i + 1, 1);
        SprPrioSet(resultsScene_ArrowGroup, i + 1, 16);
        SprAttrSet(resultsScene_ArrowGroup, i + 1, 0x1000);
        SprPosSet(resultsScene_ArrowGroup, i + 1, resultsScene_ArrowPosTbl[i].x, resultsScene_ArrowPosTbl[i].y);
        HuSprColorSet(resultsScene_ArrowGroup, i + 1, 255, 0, 0);
    }

    resultsScene_ListIconGroup = SprCreate(12, 5);
    SprPosSet(resultsScene_ListIconGroup, 0, 0, 0);
    for (i = 0; i < 11; i++) {
        data = DataRead(resultsScene_ListIconFileTbl[i]);
        resultsScene_ListIconAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(resultsScene_ListIconGroup, i + 1, resultsScene_ListIconAnim[i], 0);
        HuSprAnmModeSet(resultsScene_ListIconGroup, i + 1, 1);
        SprPrioSet(resultsScene_ListIconGroup, i + 1, 15);
        SprAttrSet(resultsScene_ListIconGroup, i + 1, 0x9000);
        SprPosSet(resultsScene_ListIconGroup, i + 1, resultsScene_ListIconPosTbl[0].x, resultsScene_ListIconPosTbl[0].y);
        SprScaleSet(resultsScene_ListIconGroup, i + 1, resultsScene_ListIconScaleTbl[i], resultsScene_ListIconScaleTbl[i]);
        HuSprAnmSpeedSet(resultsScene_ListIconGroup, i + 1, 0);
    }

    for (i = 0; i < 11; i++) {
        resultsScene_ListWin[i] = CreateTextWindow(resultsScene_ListWinPosTbl[0].x, resultsScene_ListWinPosTbl[0].y, 4, 6);
        HuWinPriSet(resultsScene_ListWin[i], 0x1000);
        HuWinMesSpeedSet(resultsScene_ListWin[i], 0);
        HuWinBGTPLvlSet(resultsScene_ListWin[i], 0);
        HuWinData[resultsScene_ListWin[i]].lineHeight = 18;
        HuWinDispOff(resultsScene_ListWin[i]);
    }
    resultsScene_ListWinSet();
    resultsScene_GuideWin = MBGuideCreate(NULL);
    HuWinStyledDispOn(resultsScene_GuideWin->winId);
    HuWinStyledPriSet(resultsScene_GuideWin->winId, 0x1000);
    resultsScene_ListUpdate();
}

// Left and right choose a column, Start ends the page.
void resultsScene_DetailExec(void) {
    s32 i;

    HuPrcSleep(2);
    while (TRUE) {
        for (i = 0; i < 4; i++) {
            if (GwPlayer[i].flags & 1) {
                continue;
            }
            if (ContDStkTrg[GwPlayer[i].port] & 0x1000) {
                break;
            }
            if (ContBtnRep[GwPlayer[i].port] & 0x0200) {
                if (resultsScene_ListCursor != 0) {
                    resultsScene_ListCursor--;
                    resultsScene_ListUpdate();
                } else if (resultsScene_ListTop != 0) {
                    resultsScene_ListTop--;
                    resultsScene_ListUpdate();
                }
                i = 4;
                break;
            }
            if (ContBtnRep[GwPlayer[i].port] & 0x0100) {
                if (resultsScene_ListCursor < 3) {
                    resultsScene_ListCursor++;
                    resultsScene_ListUpdate();
                } else if (resultsScene_ListTop < 7) {
                    resultsScene_ListTop++;
                    resultsScene_ListUpdate();
                }
                i = 4;
                break;
            }
        }
        if (i != 4) {
            break;
        }
        HuPrcVSleep();
    }
}

char *resultsScene_TitleText = "RESULTS";
ResultPos resultsScene_TitlePos = { 160, 34 };
ResultPos resultsScene_RankPosTbl[] = { { 60, 70 }, { 60, 110 }, { 60, 150 }, { 60, 190 } };
// The tables with a 2 are for Mini-Game Stadium, which has no stars.
ResultPos resultsScene_RankPosTbl2[] = { { 80, 70 }, { 80, 110 }, { 80, 150 }, { 80, 190 } };
ResultPos resultsScene_FacePosTbl[] = { { 110, 70 }, { 110, 110 }, { 110, 150 }, { 110, 190 } };
ResultPos resultsScene_FacePosTbl2[] = { { 150, 70 }, { 150, 110 }, { 150, 150 }, { 150, 190 } };
ResultPos resultsScene_StarIconPosTbl[] = { { 151, 70 }, { 151, 110 }, { 151, 150 }, { 151, 190 } };
ResultPos resultsScene_CoinIconPosTbl[] = { { 226, 70 }, { 226, 110 }, { 226, 150 }, { 226, 190 } };
ResultPos resultsScene_CoinIconPosTbl2[] = { { 206, 70 }, { 206, 110 }, { 206, 150 }, { 206, 190 } };

ResultPos resultsScene_ValuePosTbl[] = {
    { 174, 74 },
    { 174, 114 },
    { 174, 154 },
    { 174, 194 },
    { 250, 74 },
    { 250, 114 },
    { 250, 154 },
    { 250, 194 }
};

ResultPos resultsScene_ValuePosTbl2[] = {
    { 174, 74 },
    { 174, 114 },
    { 174, 154 },
    { 174, 194 },
    { 230, 74 },
    { 230, 114 },
    { 230, 154 },
    { 230, 194 }
};

s32 resultsScene_FaceFileTbl[] = { 0xA0183, 0xA0184, 0xA0185, 0xA0186, 0xA0187, 0xA0188 };
s32 resultsScene_CoinNo = 0;
s32 resultsScene_RouletteMesTbl[] = { 608, 609, 610 };

// Frees the page with the details.
void resultsScene_DetailKill(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        SprAnimKill(resultsScene_Char2Anim[i]);
        SprAnimKill(resultsScene_Char1Anim[i]);
    }

    SprKill(resultsScene_Char1GroupNo);
    SprKill(resultsScene_Char2GroupNo);
    SprAnimKill(resultsScene_BoardNameAnimNo);
    SprKill(resultsScene_BoardNameGroupNo);
    SprAnimKill(resultsScene_PlayTypeAnimNo);
    SprKill(resultsScene_PlayTypeGroupNo);
    SprAnimKill(resultsScene_CursorAnimNo);
    SprKill(resultsScene_CursorGroupNo);
    omDelObj(resultsScene_CursorObj);
    
    for (i = 0; i < 2; i++) {
        SprAnimKill(resultsScene_ArrowAnim[i]);
    }

    SprKill(resultsScene_ArrowGroupNo);

    for (i = 0; i < 11; i++) {
        SprAnimKill(resultsScene_ListIconAnim[i]);
    }

    SprKill(resultsScene_ListIconGroupNo);

    for (i = 0; i < 11; i++) {
        HuWinKill(resultsScene_ListWin[i]);
    }
    
    MBGuideKill(resultsScene_GuideWin);
}

FaceSpr *MBCharFilmCreate(s16 arg0, s16 arg1);

// Creates the sprites of the ranking.
void resultsScene_RankCreate(void) {
    char text[16];
    void *data;
    s32 priority;
    s16 mes;
    s32 i;

    mes = GMesFontMesCreate(&resultsScene_TitleMes, resultsScene_TitleText, 1, -1, -1);
    SprPosSet(resultsScene_TitleMes.strGId[mes], 0, resultsScene_TitlePos.x, resultsScene_TitlePos.y);
    resultsScene_RankGroup = SprCreate(5, 5);
    SprPosSet(resultsScene_RankGroup, 0, 0, 0);
    for (i = 0; i < 4; i++) {
        data = DataRead((i + 0x125) | 0xA0000);
        resultsScene_RankAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(resultsScene_RankGroup, i + 1, resultsScene_RankAnim[i], 0);
        HuSprAnmModeSet(resultsScene_RankGroup, i + 1, 1);
        SprPrioSet(resultsScene_RankGroup, i + 1, 16);
        SprAttrSet(resultsScene_RankGroup, i + 1, 0x1000);
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            SprPosSet(resultsScene_RankGroup, i + 1, resultsScene_RankPosTbl[i].x, resultsScene_RankPosTbl[i].y);
        } else {
            SprPosSet(resultsScene_RankGroup, i + 1, resultsScene_RankPosTbl2[i].x, resultsScene_RankPosTbl2[i].y);
        }
    }
    for (i = 0; i < 4; i++) {
        if (i == 0 || i == 3) {
            if (i == 0) {
                resultsScene_FaceSpr[0] = MBCharFilmCreate(GwPlayer[GwCommon.boardWork[0]].character, 0);
            } else {
                resultsScene_FaceSpr[i] = MBCharFilmCreate(GwPlayer[GwCommon.boardWork[i]].character, 1);
            }
            resultsScene_FaceSpr[i]->flags |= 2;
            if (_CheckFlag(FLAG_STADIUM) == 0) {
                resultsScene_FaceSpr[i]->x = resultsScene_FacePosTbl[i].x;
                resultsScene_FaceSpr[i]->y = resultsScene_FacePosTbl[i].y;
            } else {
                resultsScene_FaceSpr[i]->x = resultsScene_FacePosTbl2[i].x;
                resultsScene_FaceSpr[i]->y = resultsScene_FacePosTbl2[i].y;
            }
            resultsScene_FaceSpr[i]->scale = 0.5f;
            priority = 2;
            resultsScene_FaceSpr[i]->prio = priority;
        } else {
            priority = 16;
            if (_CheckFlag(FLAG_STADIUM) == 0) {
                resultsScene_FacePicSpr[i] = MBSprSlotCreate(resultsScene_FaceFileTbl[GwPlayer[GwCommon.boardWork[i]].character], priority, resultsScene_FacePosTbl[i].x, resultsScene_FacePosTbl[i].y);
            } else {
                resultsScene_FacePicSpr[i] = MBSprSlotCreate(resultsScene_FaceFileTbl[GwPlayer[GwCommon.boardWork[i]].character], priority, resultsScene_FacePosTbl2[i].x, resultsScene_FacePosTbl2[i].y);
            }
        }
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            resultsScene_FaceBackSpr[i] = MBSprSlotCreate(0xA0163, priority + 1, resultsScene_FacePosTbl[i].x, resultsScene_FacePosTbl[i].y);
        } else {
            resultsScene_FaceBackSpr[i] = MBSprSlotCreate(0xA0163, priority + 1, resultsScene_FacePosTbl2[i].x, resultsScene_FacePosTbl2[i].y);
        }
        MBSprSlotScaleSet(resultsScene_FaceBackSpr[i], 0.5f, 0.5f);
    }
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        resultsScene_StarIconGroup = SprCreate(5, 5);
        SprPosSet(resultsScene_StarIconGroup, 0, 0, 0);
        data = DataRead(0xA0014);
        resultsScene_StarIconAnim = SprAnimRead(data);
        DataClose(data);
        for (i = 0; i < 4; i++) {
            SprAnimSet(resultsScene_StarIconGroup, i + 1, resultsScene_StarIconAnim, 0);
            HuSprAnmModeSet(resultsScene_StarIconGroup, i + 1, 1);
            SprPrioSet(resultsScene_StarIconGroup, i + 1, 16);
            SprAttrSet(resultsScene_StarIconGroup, i + 1, 0x1000);
            SprPosSet(resultsScene_StarIconGroup, i + 1, resultsScene_StarIconPosTbl[i].x, resultsScene_StarIconPosTbl[i].y);
            HuSprAnmSpeedSet(resultsScene_StarIconGroup, i + 1, 0.0f);
        }
    }
    resultsScene_CoinIconGroup = SprCreate(5, 5);
    SprPosSet(resultsScene_CoinIconGroup, 0, 0, 0);
    data = DataRead(0xA0013);
    resultsScene_CoinIconAnim = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 4; i++) {
        SprAnimSet(resultsScene_CoinIconGroup, i + 1, resultsScene_CoinIconAnim, 0);
        HuSprAnmModeSet(resultsScene_CoinIconGroup, i + 1, 1);
        SprPrioSet(resultsScene_CoinIconGroup, i + 1, 16);
        SprAttrSet(resultsScene_CoinIconGroup, i + 1, 0x1000);
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            SprPosSet(resultsScene_CoinIconGroup, i + 1, resultsScene_CoinIconPosTbl[i].x, resultsScene_CoinIconPosTbl[i].y);
        } else {
            SprPosSet(resultsScene_CoinIconGroup, i + 1, resultsScene_CoinIconPosTbl2[i].x, resultsScene_CoinIconPosTbl2[i].y);
        }
        HuSprAnmSpeedSet(resultsScene_CoinIconGroup, i + 1, 0.0f);
    }
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        for (i = 0; i < 8; i++) {
            if (i < 4) {
                if (GwPlayer[GwCommon.boardWork[i]].stars + GwCommon.boardWork[GwCommon.boardWork[i] + 10] >= 10) {
                    sprintf(text, "%d", GwPlayer[GwCommon.boardWork[i]].stars + GwCommon.boardWork[GwCommon.boardWork[i] + 10]);
                } else {
                    sprintf(text, "X%d", GwPlayer[GwCommon.boardWork[i]].stars + GwCommon.boardWork[GwCommon.boardWork[i] + 10]);
                }
            } else {
                if (GwPlayer[GwCommon.boardWork[i - 4]].coins >= 100) {
                    sprintf(text, "%d", GwPlayer[GwCommon.boardWork[i - 4]].coins);
                } else {
                    sprintf(text, "X%2d", GwPlayer[GwCommon.boardWork[i - 4]].coins);
                }
            }
            mes = GMesFontMesCreate(&resultsScene_ValueMes[i], text, 0, 0, -1);
            SprPosSet(resultsScene_ValueMes[i].strGId[mes], 0, resultsScene_ValuePosTbl[i].x, resultsScene_ValuePosTbl[i].y);
        }
    } else {
        for (i = 4; i < 8; i++) {
            if (GwPlayer[GwCommon.boardWork[i - 4]].coins >= 100) {
                sprintf(text, "%d", GwPlayer[GwCommon.boardWork[i - 4]].coins);
            } else {
                sprintf(text, "X%2d", GwPlayer[GwCommon.boardWork[i - 4]].coins);
            }
            mes = GMesFontMesCreate(&resultsScene_ValueMes[i], text, 0, 0, -1);
            SprPosSet(resultsScene_ValueMes[i].strGId[mes], 0, resultsScene_ValuePosTbl2[i].x, resultsScene_ValuePosTbl2[i].y);
        }
    }
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        resultsScene_KeyWin = CreateTextWindow(70, 208, 16, 1);
        HuWinBGTPLvlSet(resultsScene_KeyWin, 0);
        HuWinMesSpeedSet(resultsScene_KeyWin, 0);
        LoadStringIntoWindow(resultsScene_KeyWin, (void *) 0x4F2, -1, -1);
    } else {
        resultsScene_KeyWin = CreateTextWindow(130, 208, 7, 1);
        HuWinBGTPLvlSet(resultsScene_KeyWin, 0);
        HuWinMesSpeedSet(resultsScene_KeyWin, 0);
        LoadStringIntoWindow(resultsScene_KeyWin, (void *) 0x4F3, -1, -1);
    }
    HuWinDispOff(resultsScene_KeyWin);
}

// Shows the face of the winner and then that of the last player in full size.
void resultsScene_FaceExec(void) {
    f32 scale;
    s32 i;

    HuPrcSleep(10);
    for (scale = 0.5f; scale <= 1.0f; scale += 0.05f) {
        resultsScene_FaceSpr[0]->scale = scale;
        MBSprSlotScaleSet(resultsScene_FaceBackSpr[0], scale, scale);
        HuPrcVSleep();
    }
    resultsScene_FaceSpr[0]->scale = 1.0f;
    MBSprSlotScaleSet(resultsScene_FaceBackSpr[0], 1.0f, 1.0f);
    resultsScene_FaceSpr[0]->flags &= ~2;
    i = 0;
    while (1) {
        if (!(resultsScene_FaceSpr[0]->flags & 1)) {
            break;
        }
        i++;
        if (i == 13) {
            CharFXPlay(0x46E, GwPlayer[GwCommon.boardWork[0]].character);
        }
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    for (scale = 1.0f; scale >= 0.5f; scale -= 0.05f) {
        resultsScene_FaceSpr[0]->scale = scale;
        MBSprSlotScaleSet(resultsScene_FaceBackSpr[0], scale, scale);
        HuPrcVSleep();
    }
    resultsScene_FaceSpr[0]->scale = 0.5f;
    MBSprSlotScaleSet(resultsScene_FaceBackSpr[0], 0.5f, 0.5f);
    HuPrcSleep(10);
    for (scale = 0.5f; scale <= 1.0f; scale += 0.05f) {
        resultsScene_LoserFaceSpr->scale = scale;
        MBSprSlotScaleSet(resultsScene_LoserFaceBackSpr, scale, scale);
        HuPrcVSleep();
    }
    resultsScene_LoserFaceSpr->scale = 1.0f;
    MBSprSlotScaleSet(resultsScene_LoserFaceBackSpr, 1.0f, 1.0f);
    resultsScene_LoserFaceSpr->flags &= ~2;
    i = 0;
    while (1) {
        if (!(resultsScene_LoserFaceSpr->flags & 1)) {
            break;
        }
        i++;
        if (i == 13) {
            CharFXPlay(0x44A, GwPlayer[GwCommon.boardWork[3]].character);
        }
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    for (scale = 1.0f; scale >= 0.5f; scale -= 0.05f) {
        resultsScene_LoserFaceSpr->scale = scale;
        MBSprSlotScaleSet(resultsScene_LoserFaceBackSpr, scale, scale);
        HuPrcVSleep();
    }
    resultsScene_LoserFaceSpr->scale = 0.5f;
    MBSprSlotScaleSet(resultsScene_LoserFaceBackSpr, 0.5f, 0.5f);
}

// Frees the ranking.
void resultsScene_RankKill(void) {
    s32 i;

    GMesKillAllSpr(&resultsScene_TitleMes);
    for (i = 0; i < 4; i++) {
        SprAnimKill(resultsScene_RankAnim[i]);
        if (i == 0 || i == 3) {
            MBCharFilmKill(resultsScene_FaceSpr[i]);
        } else {
            MBSprSlotKill(resultsScene_FacePicSpr[i]);
        }
        MBSprSlotKill(resultsScene_FaceBackSpr[i]);
    }
    SprKill(resultsScene_RankGroup);
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        SprAnimKill(resultsScene_StarIconAnim);
        SprKill(resultsScene_StarIconGroup);
    }
    SprAnimKill(resultsScene_CoinIconAnim);
    SprKill(resultsScene_CoinIconGroup);
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        for (i = 0; i < 8; i++) {
            GMesKillAllSpr(&resultsScene_ValueMes[i]);
        }
    } else {
        for (i = 4; i < 8; i++) {
            GMesKillAllSpr(&resultsScene_ValueMes[i]);
        }
    }
    HuWinKill(resultsScene_KeyWin);
}

void MBSprSlotPosSet(s32 index, s32 x, s16 y);

// Moves the ranking out of the picture while the detail page is shown.
void resultsScene_RankHide(void) {
    s32 offset = 320;
    s32 i;

    if (_CheckFlag(FLAG_STADIUM) == 0) {
        SprPosSet(resultsScene_TitleGroup, 0, resultsScene_TitlePos.x + offset, resultsScene_TitlePos.y);
        SprPosSet(resultsScene_RankGroupNo, 0, offset, 0);
        for (i = 0; i < 4; i++) {
            if (i == 0 || i == 3) {
                resultsScene_FaceSpr[i]->x = resultsScene_FacePosTbl[i].x + offset;
                resultsScene_FaceSpr[i]->y = resultsScene_FacePosTbl[i].y;
            } else {
                MBSprSlotPosSet(resultsScene_FacePicSpr[i], resultsScene_FacePosTbl[i].x + offset, resultsScene_FacePosTbl[i].y);
            }
            MBSprSlotPosSet(resultsScene_FaceBackSpr[i], resultsScene_FacePosTbl[i].x + offset, resultsScene_FacePosTbl[i].y);
        }
        SprPosSet(resultsScene_StarIconGroupNo, 0, offset, 0);
        SprPosSet(resultsScene_CoinIconGroupNo, 0, offset, 0);
        for (i = 0; i < 8; i++) {
            SprPosSet(resultsScene_ValueMes[i].strGId[0], 0, resultsScene_ValuePosTbl[i].x + offset, resultsScene_ValuePosTbl[i].y);
        }
    } else {
        SprPosSet(resultsScene_TitleGroup, 0, resultsScene_TitlePos.x + offset, resultsScene_TitlePos.y);
        SprPosSet(resultsScene_RankGroupNo, 0, offset, 0);
        for (i = 0; i < 4; i++) {
            if (i == 0 || i == 3) {
                resultsScene_FaceSpr[i]->x = resultsScene_FacePosTbl2[i].x + offset;
                resultsScene_FaceSpr[i]->y = resultsScene_FacePosTbl2[i].y;
            } else {
                MBSprSlotPosSet(resultsScene_FacePicSpr[i], resultsScene_FacePosTbl2[i].x + offset, resultsScene_FacePosTbl2[i].y);
            }
            MBSprSlotPosSet(resultsScene_FaceBackSpr[i], resultsScene_FacePosTbl2[i].x + offset, resultsScene_FacePosTbl2[i].y);
        }
        SprPosSet(resultsScene_CoinIconGroupNo, 0, offset, 0);
        for (i = 4; i < 8; i++) {
            SprPosSet(resultsScene_ValueMes[i].strGId[0], 0, resultsScene_ValuePosTbl2[i].x + offset, resultsScene_ValuePosTbl2[i].y);
        }
    }
    HuWinKill(resultsScene_KeyWinNo);
}

// Shows the ranking.
void resultsScene_RankShow(void) {
    s32 offset = 0;
    s32 i;

    if (_CheckFlag(FLAG_STADIUM) == 0) {
        SprPosSet(resultsScene_TitleGroup, 0, resultsScene_TitlePos.x + offset, resultsScene_TitlePos.y);
        SprPosSet(resultsScene_RankGroupNo, 0, offset, 0);
        for (i = 0; i < 4; i++) {
            if (i == 0 || i == 3) {
                resultsScene_FaceSpr[i]->x = resultsScene_FacePosTbl[i].x + offset;
                resultsScene_FaceSpr[i]->y = resultsScene_FacePosTbl[i].y;
            } else {
                MBSprSlotPosSet(resultsScene_FacePicSpr[i], resultsScene_FacePosTbl[i].x + offset, resultsScene_FacePosTbl[i].y);
            }
            MBSprSlotPosSet(resultsScene_FaceBackSpr[i], resultsScene_FacePosTbl[i].x + offset, resultsScene_FacePosTbl[i].y);
        }
        SprPosSet(resultsScene_StarIconGroupNo, 0, offset, 0);
        SprPosSet(resultsScene_CoinIconGroupNo, 0, offset, 0);
        for (i = 0; i < 8; i++) {
            SprPosSet(resultsScene_ValueMes[i].strGId[0], 0, resultsScene_ValuePosTbl[i].x + offset, resultsScene_ValuePosTbl[i].y);
        }
    } else {
        SprPosSet(resultsScene_TitleGroup, 0, resultsScene_TitlePos.x + offset, resultsScene_TitlePos.y);
        SprPosSet(resultsScene_RankGroupNo, 0, offset, 0);
        for (i = 0; i < 4; i++) {
            if (i == 0 || i == 3) {
                resultsScene_FaceSpr[i]->x = resultsScene_FacePosTbl2[i].x + offset;
                resultsScene_FaceSpr[i]->y = resultsScene_FacePosTbl2[i].y;
            } else {
                MBSprSlotPosSet(resultsScene_FacePicSpr[i], resultsScene_FacePosTbl2[i].x + offset, resultsScene_FacePosTbl2[i].y);
            }
            MBSprSlotPosSet(resultsScene_FaceBackSpr[i], resultsScene_FacePosTbl2[i].x + offset, resultsScene_FacePosTbl2[i].y);
        }
        SprPosSet(resultsScene_CoinIconGroupNo, 0, offset, 0);
        for (i = 4; i < 8; i++) {
            SprPosSet(resultsScene_ValueMes[i].strGId[0], 0, resultsScene_ValuePosTbl2[i].x + offset, resultsScene_ValuePosTbl2[i].y);
        }
    }
    resultsScene_KeyWin = CreateTextWindow(70, 208, 16, 1);
    HuWinBGTPLvlSet(resultsScene_KeyWin, 0);
    HuWinMesSpeedSet(resultsScene_KeyWin, 0);
    LoadStringIntoWindow(resultsScene_KeyWin, (void *) 0x4F2, -1, -1);
}

// Process: shows a number of coins as digits.
void resultsScene_CoinNumProc(void) {
    u8 text[8];
    s32 i;
    s32 found;

    while (1) {
        found = 0;
        sprintf((char *)text, "%5d", GwCommon.coinNum);
        for (i = 0; i < 5; i++) {
            HuSprAnmModeSet(resultsScene_SumCoinGroupNo, i, 1);
            if (found == 0 && text[i] == ' ' && i != 4) {
                HuSprAnmSet(resultsScene_SumCoinGroupNo, i, 0, 0);
                SprAttrSet(resultsScene_SumCoinGroupNo, i, 0x8000);
            } else {
                found = 1;
                HuSprAnmSet(resultsScene_SumCoinGroupNo, i, text[i] - '0', 0);
                SprAttrReset(resultsScene_SumCoinGroupNo, i, 0x8000);
            }
        }
        HuPrcVSleep();
    }
}

// Process: shows a number of stars as digits.
void resultsScene_StarNumProc(void) {
    u8 text[5];
    s32 i;
    s32 found;

    while (1) {
        found = 0;
        sprintf((char*)&text, "%5d", GwCommon.starNum);
        for (i = 0; i < 5; i++) {
            HuSprAnmModeSet(resultsScene_SumStarGroupNo, i, 1);
             if (found == 0 && (text[i] == ' ') & (i != 4)) {
                HuSprAnmSet(resultsScene_SumStarGroupNo, i, 0, 0);
                SprAttrSet(resultsScene_SumStarGroupNo, i, 0x8000);             
             } else {
                found = 1;
                HuSprAnmSet(resultsScene_SumStarGroupNo, i, text[i] - 0x30, 0);
                SprAttrReset(resultsScene_SumStarGroupNo, i, 0x8000);
             }
        }
        HuPrcVSleep();        
    }
}

// A coin falls into the box, or flies out of it if its value in trans.z is negative.
void resultsScene_CoinMain(omObjData *obj) {
    resultsScene_CoinObj[obj->work[0]]->rot.x = sinf(obj->rot.y * (M_PI / 180.0));
    resultsScene_CoinObj[obj->work[0]]->rot.z = cosf(obj->rot.y * (M_PI / 180.0));
    obj->rot.y += obj->trans.y;
    if (obj->rot.y >= 360.0f) {
        obj->rot.y -= 360.0f;
    }
    if (obj->trans.z < 0.0f) {
        resultsScene_CoinObj[obj->work[0]]->coords.y += 10.0f;
        if (resultsScene_CoinObj[obj->work[0]]->coords.y >= 35.0f) {
            if (obj->work[2] == 1) {
                obj->trans.x -= 2.0f;
            } else if (obj->work[2] == 2) {
                obj->trans.x += 2.0f;
            }
        }
    } else {
        resultsScene_CoinObj[obj->work[0]]->coords.y -= 10.0f;
        if (obj->trans.x > resultsScene_CoinPosTbl[0].x) {
            obj->trans.x -= 2.0f;
            if (obj->trans.x < resultsScene_CoinPosTbl[0].x) {
                obj->trans.x = resultsScene_CoinPosTbl[0].x;
            }
        } else if (obj->trans.x < resultsScene_CoinPosTbl[0].x) {
            obj->trans.x += 2.0f;
            if (obj->trans.x > resultsScene_CoinPosTbl[0].x) {
                obj->trans.x = resultsScene_CoinPosTbl[0].x;
            }
        }
    }
    resultsScene_CoinObj[obj->work[0]]->coords.x = obj->trans.x;
    if (resultsScene_CoinObj[obj->work[0]]->coords.y == 100.0f && obj->trans.z <= 0.0f) {
        GwCommon.coinNum += (s32) obj->trans.z;
        if (resultsScene_CoinSoundTimer >= 3) {
            PlaySound(0x57);
            resultsScene_CoinSoundTimer -= 3;
        } else {
            resultsScene_CoinSoundTimer += 2;
        }
    }
    if (resultsScene_CoinObj[obj->work[0]]->coords.y <= 0.0f || resultsScene_CoinObj[obj->work[0]]->coords.y >= 200.0f) {
        if (GwCommon.boardItem != 3 && obj->trans.z > 0.0f) {
            GwCommon.coinNum += (s32) obj->trans.z;
            if ((s32) GwCommon.coinNum > 99999) {
                GwCommon.coinNum = 99999;
            }
            if (resultsScene_CoinSoundTimer >= 3) {
                PlaySound(0xFC);
                resultsScene_CoinSoundTimer -= 3;
            } else {
                resultsScene_CoinSoundTimer += 2;
            }
        }
        resultsScene_CoinObj[obj->work[0]]->coords.y = resultsScene_CoinPosTbl[0].y;
        omDelObj(obj);
    }
}

// Takes coins from the players and drops them. work[0]: 0-3 player, 4 more coins, 5 lost coins.
void resultsScene_CoinFlowMain(omObjData *obj) {
    omObjData *coin;
    s32 mode = obj->work[0];
    s32 num = 0;
    s32 i;

    if (obj->scale.x >= 1.0f) {
        while (1) {
            if (mode >= 4) {
                if (resultsScene_CoinTotal > 0) {
                    resultsScene_CoinTotal--;
                    num++;
                }
                if (resultsScene_CoinTotal == 0) {
                    break;
                }
            } else {
                if (!(GwPlayer[GwCommon.boardWork[mode]].flags & 1)) {
                    if (resultsScene_PlayerCoin[GwCommon.boardWork[mode]] > 0) {
                        resultsScene_PlayerCoin[GwCommon.boardWork[mode]]--;
                        GwPlayer[GwCommon.boardWork[mode]].coins--;
                        num++;
                    }
                }
                mode++;
                mode &= 3;
                for (i = 0; i < 4; i++) {
                    if (!(GwPlayer[GwCommon.boardWork[i]].flags & 1) && resultsScene_PlayerCoin[GwCommon.boardWork[i]] > 0) {
                        break;
                    }
                }
                if (i == 4) {
                    break;
                }
            }
            if (obj->scale.x < num + 1.0f) {
                obj->scale.x -= num;
                break;
            }
        }
    }
    obj->scale.x += obj->trans.x;
    obj->work[0] = mode;
    if (num != 0) {
        for (mode = 1; num != 0 && mode != 0; num--, mode--) {
            coin = omAddObj(0x1000, 0, 0, -1, resultsScene_CoinMain);
            coin->rot.y = rand8();
            coin->trans.y = 20.0f;
            coin->work[2] = rand8() % 3;
            coin->work[0] = resultsScene_CoinNo;
            coin->trans.x = resultsScene_CoinPosTbl[coin->work[2]].x;
            coin->trans.z = num;
            coin->scale.z = 3.0f;
            if (obj->work[0] == 5) {
                resultsScene_CoinObj[resultsScene_CoinNo]->coords.y = 0.0f;
                coin->trans.z = -coin->trans.z;
                coin->trans.x = resultsScene_CoinPosTbl[0].x;
            }
            resultsScene_CoinNo = (resultsScene_CoinNo + 1) % 20;
        }
    } else {
        resultsScene_CoinSoundTimer += 2;
    }
    if (obj->work[0] >= 4) {
        if (resultsScene_CoinTotal == 0) {
            omDelObj(obj);
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (!(GwPlayer[GwCommon.boardWork[i]].flags & 1) && resultsScene_PlayerCoin[GwCommon.boardWork[i]] > 0) {
                break;
            }
        }
        if (i == 4) {
            omDelObj(obj);
        }
    }
}

// Shakes the box.
void resultsScene_BoxShake(omObjData *obj) {
    Object *box;
    Object *box2;
    f32 angleZ;

    box = resultsScene_BoxObj;
    box->xScale = (sinf((obj->scale.x * 0.017453292519943295)) / 3.0f) + 1.0f;
    box2 = resultsScene_BoxObj;
    box2->zScale = (sinf((obj->scale.z * 0.017453292519943295)) / 3.0f) + 1.0f;
    angleZ = obj->scale.z;
    if (angleZ < 900.0f) {
        if (obj->scale.x >= 45.0f) {
            obj->scale.z = angleZ + 15.0f;
        }
    }
    if (obj->scale.x < 900.0f) {
        obj->scale.x += 15.0f;
    }
    if ((obj->scale.x >= 900.0f) && (obj->scale.z >= 900.0f)) {
        omDelObj(obj);
    }
}

// Shakes the box, faster and faster and then slower.
void resultsScene_BoxShakeStrong(omObjData *obj) {
    Object *box;
    Object *box2;
    f32 speed;
    f32 speed2;

    box = resultsScene_BoxObj;
    box->xScale = (sinf((obj->scale.x * 0.017453292519943295)) / 3.0f) + 1.0f;
    box2 = resultsScene_BoxObj;
    box2->zScale = (sinf((obj->scale.z * 0.017453292519943295)) / 3.0f) + 1.0f;
    obj->scale.z += obj->scale.y + 20.0f;
    obj->scale.x += obj->scale.y + 20.0f;
    if (obj->work[0] == 0) {
        speed = obj->scale.y;
        if (speed <= 20.0f) {
            obj->scale.y = speed + 1.0f;
        } else {
            obj->work[1] += 1;
        }
        if (obj->work[1] == 0xA) {
            obj->work[0] = 1;
        }
    } else {
        speed2 = obj->scale.y;
        if (speed2 > 0.0f) {
            obj->scale.y = speed2 - 2.0f;
        }
    }
    if ((obj->scale.x >= 1980.0f) && (obj->scale.z >= 1980.0f)) {
        omDelObj(obj);
    }
}

// A star circles down into the box. Only up to 100 stars are counted.
void resultsScene_StarMain(StarMoveWork *work) {
    Object *star;
    Object *star2;
    Object *star3;
    Object *star4;
    f32 radius;
    f32 y;
    u16 stars;

    star = resultsScene_StarObj[work->starNo];
    star->coords.x = (sinf((work->angle * 0.017453292519943295)) * work->radius) + resultsScene_BoxPos.x;
    resultsScene_StarObj[work->starNo]->coords.y = work->y;
    star2 = resultsScene_StarObj[work->starNo];
    star2->coords.z = (cosf((work->angle * 0.017453292519943295)) * work->radius) + resultsScene_BoxPos.z;
    star3 = resultsScene_StarObj[work->starNo];
    star3->rot.x = sinf(((2.0f * -work->angle) * 0.017453292519943295));
    star4 = resultsScene_StarObj[work->starNo];
    star4->rot.z = cosf(((2.0f * -work->angle) * 0.017453292519943295));
    work->timer = work->timer + 1;
    work->angle = work->angle + 10.0f;
    radius = work->radius - 1.25f;
    work->radius = radius;
    if (radius < 0.0f) {
        work->radius = 0.0f;
    }
    y = work->y - 1.25f;
    work->y = y;
    if (y <= 45.0f) {
        if (GwCommon.boardItem != 3) {
            stars = *(u16 *) ((&GwCommon.boardItem) + -3) + 1;
            *(u16 *) ((u8 *) (&GwCommon.boardItem) + -3) = stars;
            if ((s16) stars >= 0x65) {
                *(u16 *) ((u8 *) (&GwCommon.boardItem) + -3) = 0x64;
            }
            PlaySound(0x64);
        }
        resultsScene_StarObj[work->starNo]->coords.y = resultsScene_CoinPosTbl[0].y;
        omDelObj(work);
    }
}

void resultsScene_CoinFlowWait(s32 num) {
    if (num == 1) {
        HuPrcSleep(30);
    } else if (num == 2) {
        HuPrcSleep(60);
    } else {
        HuPrcSleep(90);
    }
}

// Item 1 adds 10 percent, item 2 is a roulette with win, nothing or loss, and item 3 is a Goomba that takes everything.
void resultsScene_BoxExec(void) {
    s32 windows[4];
    char text[24];
    omObjData *obj;
    s32 i;
    s32 j;
    s32 choice;
    s32 k;

    MBTweenMoveCreate(0, (Vec3f *) &resultsScene_BoxPos, 50, resultsScene_BoxObj);
    HuPrcSleep(60);
    resultsScene_CoinTotalFit = resultsScene_CoinTotal;
    if ((s32) (resultsScene_CoinTotal + GwCommon.coinNum) > 99999) {
        resultsScene_CoinTotalFit = 99999 - GwCommon.coinNum;
    }
    if (resultsScene_CoinTotal != 0) {
        obj = omAddObj(0x1000, 0, 0, -1, resultsScene_CoinFlowMain);
        obj->trans.x = resultsScene_CoinTotal / 60.0f;
        obj->work[0] = 0;
        obj->scale.x = 1.0f;
        resultsScene_CoinFlowWait(resultsScene_CoinTotal);
    }
    if (GwCommon.boardItem == 1 || GwCommon.boardItem == 2 || GwCommon.boardItem == 3) {
        if (GwCommon.boardItem == 1) {
            resultsScene_CoinTotal /= 10;
            if (resultsScene_CoinTotal != 0) {
                windows[0] = CreateTextWindow(40, 80, 11, 2);
                HuWinScaleSet(windows[0], 1.0f, 1.0f);
                sprintf(text, "%d", resultsScene_CoinTotal);
                HuWinInsertMesSet(windows[0], text, 0);
                LoadStringIntoWindow(windows[0], (void *) 0x267, -1, -1);
                HuWinMesSpeedSet(windows[0], 0);
                while (HuWinStatGet(windows[0]) != 0) {
                    HuPrcVSleep();
                }
                HuWinKill(windows[0]);
                PlaySound(0x84);
                obj = omAddObj(0x1000, 0, 0, -1, resultsScene_BoxShake);
                obj->scale.x = 0.0f;
                obj->scale.z = 0.0f;
                HuPrcSleep(90);
                obj = omAddObj(0x1000, 0, 0, -1, resultsScene_CoinFlowMain);
                obj->trans.x = resultsScene_CoinTotal / 60.0f;
                obj->work[0] = 4;
                obj->scale.x = 1.0f;
                resultsScene_CoinFlowWait(resultsScene_CoinTotal);
            }
        } else if (GwCommon.boardItem == 2 && resultsScene_CoinTotal != 0) {
            windows[0] = CreateTextWindow(40, 80, 10, 4);
            HuWinScaleSet(windows[0], 1.0f, 1.0f);
            LoadStringIntoWindow(windows[0], (void *) 0x263, -1, -1);
            HuWinMesSpeedSet(windows[0], 0);
            while (HuWinStatGet(windows[0]) != 0) {
                HuPrcVSleep();
            }
            HuWinKill(windows[0]);
            for (i = 0; i < 3; i++) {
                windows[i] = CreateTextWindow(81, 120, 3, 1);
                HuWinScaleSet(windows[i], 1.0f, 1.0f);
                LoadStringIntoWindow(windows[i], (void *) resultsScene_RouletteMesTbl[i], -1, -1);
                HuWinMesSpeedSet(windows[i], 0);
                HuWinDispOff(windows[i]);
                while (HuWinStatGet(windows[i]) != 0) {
                    HuPrcVSleep();
                }
            }
            choice = rand8() % 3U;
            for (j = 0; j < 150; j++) {
                choice++;
                choice %= 3;
                if (!(j & 1)) {
                    PlaySound(0x3D);
                }
                for (i = 0; i < 3; i++) {
                    if (choice - i == 0) {
                        HuWinDispOn(windows[choice]);
                    } else {
                        HuWinDispOff(windows[i]);
                    }
                }
                for (i = 0; i < 4; i++) {
                    if (!(GwPlayer[i].flags & 1) && (ContBtnTrg[GwPlayer[i].port] & 0xC000)) {
                        break;
                    }
                }
                if (i != 4) {
                    break;
                }
                HuPrcVSleep();
            }
            if (choice == 0) {
                PlaySound(0x100);
            }
            if (choice == 2) {
                PlaySound(0xFF);
            }
            HuPrcSleep(30);
            switch (choice) {
                case 0:
                    windows[3] = CreateTextWindow(50, 60, 9, 3);
                    HuWinScaleSet(windows[3], 1.0f, 1.0f);
                    sprintf(text, "%d", resultsScene_CoinTotalFit / 2);
                    HuWinInsertMesSet(windows[3], text, 0);
                    LoadStringIntoWindow(windows[3], (void *) 0x266, -1, -1);
                    break;
                case 1:
                    windows[3] = CreateTextWindow(50, 60, 10, 2);
                    HuWinScaleSet(windows[3], 1.0f, 1.0f);
                    LoadStringIntoWindow(windows[3], (void *) 0x265, -1, -1);
                    break;
                case 2:
                    windows[3] = CreateTextWindow(55, 60, 8, 3);
                    HuWinScaleSet(windows[3], 1.0f, 1.0f);
                    sprintf(text, "%d", resultsScene_CoinTotal);
                    HuWinInsertMesSet(windows[3], text, 0);
                    LoadStringIntoWindow(windows[3], (void *) 0x264, -1, -1);
                    break;
            }
            HuWinMesSpeedSet(windows[3], 0);
            while (HuWinStatGet(windows[3]) != 0) {
                HuPrcVSleep();
            }
            for (j = 0; j < 4; j++) {
                HuWinKill(windows[j]);
            }
            if (choice == 0) {
                resultsScene_CoinTotal = resultsScene_CoinTotalFit / 2;
                if (resultsScene_CoinTotal != 0) {
                    PlaySound(0x87);
                    obj = omAddObj(0x1000, 0, 0, -1, resultsScene_BoxShakeStrong);
                    obj->scale.x = 0.0f;
                    obj->scale.y = 0.0f;
                    obj->scale.z = 0.0f;
                    obj->work[1] = 0;
                    obj->work[0] = 0;
                    HuPrcSleep(90);
                    obj = omAddObj(0x1000, 0, 0, -1, resultsScene_CoinFlowMain);
                    obj->trans.x = resultsScene_CoinTotal / 60.0f;
                    obj->work[0] = 5;
                    obj->scale.x = 1.0f;
                    resultsScene_CoinFlowWait(resultsScene_CoinTotal);
                }
            } else if (choice == 2) {
                PlaySound(0x84);
                obj = omAddObj(0x1000, 0, 0, -1, resultsScene_BoxShakeStrong);
                obj->scale.x = 0.0f;
                obj->scale.y = 0.0f;
                obj->scale.z = 0.0f;
                obj->work[1] = 0;
                obj->work[0] = 0;
                HuPrcSleep(90);
                obj = omAddObj(0x1000, 0, 0, -1, resultsScene_CoinFlowMain);
                obj->trans.x = resultsScene_CoinTotal / 60.0f;
                obj->work[0] = 4;
                obj->scale.x = 1.0f;
                resultsScene_CoinFlowWait(resultsScene_CoinTotal);
            }
        }
    }
    HuPrcSleep(20);
    for (j = 0; j < 7; j++) {
        resultsScene_StarTrail[j] = MBTrailCreate(resultsScene_StarObj[j], 2);
    }
    for (j = 0; j < resultsScene_StarTotal; j++) {
        obj = omAddObj(0x1000, 0, 0, -1, resultsScene_StarMain);
        obj->rot.x = 100.0f;
        obj->rot.y = 0.0f;
        obj->trans.y = 160.0f;
        obj->work[0] = j % 7;
        obj->work[1] = 0;
        for (k = 0; k < 4; k++) {
            if (!(GwPlayer[GwCommon.boardWork[k]].flags & 1) && GwPlayer[GwCommon.boardWork[k]].stars != 0) {
                GwPlayer[GwCommon.boardWork[k]].stars--;
                break;
            }
        }
        HuPrcSleep(20);
        if (j + 1 == resultsScene_StarTotal) {
            HuPrcSleep(90);
        }
    }
    for (j = 0; j < 7; j++) {
        MBTrailStop(resultsScene_StarTrail[j]);
    }
    if (GwCommon.boardItem == 3) {
        MBTweenTurnCreate(0, &resultsScene_KuriboGoal, 10, resultsScene_BoxObj);
        HuPrcSleep(10);
        MBTweenMoveCreate(0, &resultsScene_KuriboGoal, 20, resultsScene_BoxObj);
        HuPrcSleep(20);
    }
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

void resultsScene_BoxCreate(void);

// Shows the ranking, on Start the details, then the box with the coins and stars.
void resultsScene_Main(void) {
    s32 i;
    s32 offset;

    SetFadeInTypeAndTime(0, 16);
    HuPrcSleep(26);
    resultsScene_FaceExec();
    HuWinDispOn(resultsScene_KeyWinNo);
    for (i = 0; i < 4; i++) {
        ((s32 *) resultsScene_StarBackup)[i] = GwPlayer[i].stars;
        GwPlayer[i].stars += GwCommon.boardWork[10 + i];
    }
    HuPrcSleep(2);
    for (i = 0; i < 4; i++) {
        if (!(GwPlayer[i].flags & 1)) {
            break;
        }
    }
    if (i == 4) {
        HuPrcSleep(30);
    } else {
        while (1) {
            for (i = 0; i < 4; i++) {
                if (GwPlayer[i].flags & 1) {
                    continue;
                }
                if (ContBtnTrg[GwPlayer[i].port] & 0x8000) {
                    break;
                }
                if (_CheckFlag(FLAG_STADIUM) == 0 && (ContBtnTrg[GwPlayer[i].port] & 0x1000)) {
                    i = 4;
                    resultsScene_RankHide();
                    resultsScene_DetailCreate();
                    resultsScene_DetailExec();
                    resultsScene_DetailKill();
                    resultsScene_RankShow();
                    HuPrcSleep(5);
                    break;
                }
            }
            if (i != 4) {
                break;
            }
            HuPrcVSleep();
        }
    }
    HuWinDispOff(resultsScene_KeyWinNo);
    for (offset = 0; offset >= -320; offset -= 16) {
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            SprPosSet(resultsScene_TitleGroup, 0, resultsScene_TitlePos.x + offset, resultsScene_TitlePos.y);
            SprPosSet(resultsScene_RankGroupNo, 0, offset, 0);
            for (i = 0; i < 4; i++) {
                if (i == 0 || i == 3) {
                    resultsScene_FaceSpr[i]->x = resultsScene_FacePosTbl[i].x + offset;
                    resultsScene_FaceSpr[i]->y = resultsScene_FacePosTbl[i].y;
                } else {
                    MBSprSlotPosSet(resultsScene_FacePicSpr[i], resultsScene_FacePosTbl[i].x + offset, resultsScene_FacePosTbl[i].y);
                }
                MBSprSlotPosSet(resultsScene_FaceBackSpr[i], resultsScene_FacePosTbl[i].x + offset, resultsScene_FacePosTbl[i].y);
            }
            SprPosSet(resultsScene_StarIconGroupNo, 0, offset, 0);
            SprPosSet(resultsScene_CoinIconGroupNo, 0, offset, 0);
            for (i = 0; i < 8; i++) {
                SprPosSet(resultsScene_ValueMes[i].strGId[0], 0, resultsScene_ValuePosTbl[i].x + offset, resultsScene_ValuePosTbl[i].y);
            }
        } else {
            SprPosSet(resultsScene_TitleGroup, 0, resultsScene_TitlePos.x + offset, resultsScene_TitlePos.y);
            SprPosSet(resultsScene_RankGroupNo, 0, offset, 0);
            for (i = 0; i < 4; i++) {
                if (i == 0 || i == 3) {
                    resultsScene_FaceSpr[i]->x = resultsScene_FacePosTbl2[i].x + offset;
                    resultsScene_FaceSpr[i]->y = resultsScene_FacePosTbl2[i].y;
                } else {
                    MBSprSlotPosSet(resultsScene_FacePicSpr[i], resultsScene_FacePosTbl2[i].x + offset, resultsScene_FacePosTbl2[i].y);
                }
                MBSprSlotPosSet(resultsScene_FaceBackSpr[i], resultsScene_FacePosTbl2[i].x + offset, resultsScene_FacePosTbl2[i].y);
            }
            SprPosSet(resultsScene_CoinIconGroupNo, 0, offset, 0);
            for (i = 4; i < 8; i++) {
                SprPosSet(resultsScene_ValueMes[i].strGId[0], 0, resultsScene_ValuePosTbl2[i].x + offset, resultsScene_ValuePosTbl2[i].y);
            }
        }
        HuPrcVSleep();
    }
    resultsScene_RankKill();
    resultsScene_BoxCreate();
    MBStatusInit();
    for (i = 0; i < 4; i++) {
        MBStatusSideSet(GwCommon.boardWork[i], i + 28);
        MBStatusRankSet(GwCommon.boardWork[i], i);
    }
    for (offset = 0; offset >= -320; offset -= 16) {
        MBSprSlotPosSet((s32) resultsScene_SumIconSpr[0], offset + 370, 170);
        MBSprSlotPosSet((s32) resultsScene_SumIconSpr[1], offset + 370, 204);
        SprPosSet(resultsScene_CrossMes[0].strGId[0], 0, offset + 400, 170);
        SprPosSet(resultsScene_CrossMes[1].strGId[0], 0, offset + 400, 204);
        SprPosSet(resultsScene_SumNumGroup[0], 0, offset + 420, 170);
        SprPosSet(resultsScene_SumNumGroup[1], 0, offset + 420, 204);
        HuPrcVSleep();
        if (offset == 0) {
            for (i = 0; i < 4; i++) {
                MBStatusDispMoveSet(resultsScene_StatusMoveTbl[i]);
            }
        }
    }
    resultsScene_BoxExec();
}

void resultsScene_BackKill(void);

void resultsScene_BoxKill(void);

// Frees everything and goes on when the fade is over.
void resultsScene_ExitMain(omObjData *obj) {
    StarBackup *backup;
    s32 i;

    if (WipeStatGet() == 0) {
        backup = resultsScene_StarBackup;
        for (i = 0; i < 4; i++) {
            GwPlayer[i].stars = backup[i].stars;
        }
        GWBoardStarNumAdd(-1, GetSumOfPlayerStars());
        for (i = 0; i < 4; i++) {
            GWBoardStarNumAdd(-1, GwCommon.boardWork[10 + i]);
        }
        GWPlayNumInc(-1);
        if ((GwSystem.curBoardIndex == 7 && _CheckFlag(FLAG_ETERNAL_RESULT) == 0) || _CheckFlag(FLAG_STADIUM) == 0) {
            GwCommon.unk_46 = GwPlayer[GwCommon.boardWork[0]].character;
        }
        ClearBoardFeatureFlag(FLAG_STADIUM);
        MBSaveCommonWrite();
        resultsScene_BackKill();
        resultsScene_BoxKill();
        MBSprSlotKillAll();
        MBStatusClose();
        HuWinAllKill();
        MBSprSetCloseAll();
        MBModelClose();
        omOvlReturnEx(1);
    }
}

void resultsScene_ExitWatch(omObjData* obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(0, 0x4B);
        HuAudSeqFadeOut(0x96);
        obj->func_ptr = &resultsScene_ExitMain;
    }
}

void MBSprSlotAnmSpeedSet(s32 index, f32 speed);

// Creates the boxes with the values of the players.
void resultsScene_BoxCreate(void) {
    s32 models[4] = { 0x5B, 0x59, 0x5A, 0xB };
    Object *box;
    void *data;
    s32 i;
    s32 j;

    resultsScene_NumProc[0] = omAddPrcObj(resultsScene_CoinNumProc, 0x1001, 0, 0);
    resultsScene_NumProc[1] = omAddPrcObj(resultsScene_StarNumProc, 0x1001, 0, 0);
    resultsScene_SumIconSpr[0] = MBSprSlotCreate(0xA0013, 10, 370, 170);
    resultsScene_SumIconSpr[1] = MBSprSlotCreate(0xA0014, 10, 370, 204);
    MBSprSlotAnmSpeedSet(resultsScene_SumIconSpr[0], 0);
    MBSprSlotAnmSpeedSet(resultsScene_SumIconSpr[1], 0);
    SprPosSet(resultsScene_CrossMes[0].strGId[GMesFontMesCreate(&resultsScene_CrossMes[0], "X", 0, -1, -1)], 0, 400, 170);
    SprPosSet(resultsScene_CrossMes[1].strGId[GMesFontMesCreate(&resultsScene_CrossMes[1], "X", 0, -1, -1)], 0, 400, 204);
    data = DataRead(0x7C);
    resultsScene_SumNumAnim[0] = SprAnimRead(data);
    DataClose(data);
    resultsScene_SumNumGroup[0] = SprCreate(5, 5);
    for (i = 0; i < 5; i++) {
        SprAnimSet(resultsScene_SumNumGroup[0], i, resultsScene_SumNumAnim[0], 0);
        HuSprAnmModeSet(resultsScene_SumNumGroup[0], i, 1);
        SprPrioSet(resultsScene_SumNumGroup[0], i, 10);
        SprAttrSet(resultsScene_SumNumGroup[0], i, 0x1000);
        if (i == 0) {
            SprPosSet(resultsScene_SumNumGroup[0], 0, 420, 170);
        } else {
            SprPosSet(resultsScene_SumNumGroup[0], i, i * 16, 0);
        }
    }
    resultsScene_SumNumGroup[1] = SprCreate(5, 5);
    for (i = 0; i < 5; i++) {
        SprAnimSet(resultsScene_SumNumGroup[1], i, resultsScene_SumNumAnim[0], 0);
        HuSprAnmModeSet(resultsScene_SumNumGroup[1], i, 1);
        SprPrioSet(resultsScene_SumNumGroup[1], i, 10);
        SprAttrSet(resultsScene_SumNumGroup[1], i, 0x1000);
        HuSprAnmSet(resultsScene_SumNumGroup[1], i, 0, 0);
        HuSprAnmSpeedSet(resultsScene_SumNumGroup[1], i, 0);
        if (i == 0) {
            SprPosSet(resultsScene_SumNumGroup[1], 0, 420, 204);
        } else {
            SprPosSet(resultsScene_SumNumGroup[1], i, i * 16, 0);
        }
    }
    box = MBModelCreate(models[GwCommon.boardItem], NULL);
    resultsScene_BoxObj = box;
    box->coords.x = resultsScene_BoxStartPos.x;
    box->coords.y = resultsScene_BoxStartPos.y;
    box->coords.z = resultsScene_BoxStartPos.z;
    *(f32 *)((char *)box->omObj1 + 36) = 5.0f;
    MBVecDirGet(&box->coords, gCameraList, &box->rot);
    for (j = 0; j < 20; j++) {
        if (j == 0) {
            resultsScene_CoinObj[0] = MBModelCreate(61, NULL);
        } else {
            resultsScene_CoinObj[j] = MBModelParamCreate(resultsScene_CoinObj[0]);
        }
        resultsScene_CoinObj[j]->coords.x = resultsScene_CoinPosTbl[0].x;
        resultsScene_CoinObj[j]->coords.y = resultsScene_CoinPosTbl[0].y;
        resultsScene_CoinObj[j]->coords.z = resultsScene_CoinPosTbl[0].z;
        resultsScene_CoinObj[j]->xScale = resultsScene_CoinObj[j]->yScale = resultsScene_CoinObj[j]->zScale = 0.5f;
    }
    for (j = 0; j < 7; j++) {
        if (j == 0) {
            resultsScene_StarObj[0] = MBModelCreate(64, NULL);
        } else {
            resultsScene_StarObj[j] = MBModelParamCreate(resultsScene_StarObj[0]);
        }
        resultsScene_StarObj[j]->coords.x = resultsScene_CoinPosTbl[0].x;
        resultsScene_StarObj[j]->coords.y = resultsScene_CoinPosTbl[0].y;
        resultsScene_StarObj[j]->coords.z = resultsScene_CoinPosTbl[0].z;
        resultsScene_StarObj[j]->xScale = resultsScene_StarObj[j]->yScale = resultsScene_StarObj[j]->zScale = 0.2f;
    }
}

// Frees the boxes.
void resultsScene_BoxKill(void) {
    s32 i;

    MBModelKill(resultsScene_BoxObj);

    for (i = 0; i < ARRAY_COUNT(resultsScene_CoinObj); i++) {
        MBModelKill(resultsScene_CoinObj[i]);
    }
    for (i = 0; i < ARRAY_COUNT(resultsScene_StarObj); i++) {
        MBModelKill(resultsScene_StarObj[i]);
    }
    for (i = 0; i < ARRAY_COUNT(resultsScene_NumProc); i++) {
        EndProcess(resultsScene_NumProc[i]);
    }
    for (i = 0; i < ARRAY_COUNT(resultsScene_SumNumGroup); i++) {
        SprKill(resultsScene_SumNumGroup[i]);
    }
    for (i = 0; i < ARRAY_COUNT(resultsScene_SumNumAnim); i++) {
        SprAnimKill(resultsScene_SumNumAnim[i]);
    }

    GMesKillAllSpr(resultsScene_CrossMes);
    GMesKillAllSpr(resultsScene_CrossMes2);
}

void resultsScene_BackInit(void) {
    omCameraInit(2);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    ScissorSet(1, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(resultsScene_BackNoTbl[GwSystem.curBoardIndex]);
    MBBackTPLvlSet(0x80);
}

void resultsScene_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
