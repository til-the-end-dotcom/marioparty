// The results after a board: the ranking, a page with details, and then all coins and stars of the human players go
// into the coin box.

#include "common.h"
#include "2B1670.h"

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
s32 resultsEternalStar2_CoinSoundTimer = 3;
BoxPos resultsEternalStar2_BoxPos = { -60.0f, { -63, -16, 0, 0 }, 0.0f };
Vec resultsEternalStar2_BoxStartPos = { -60.0f, 200.0f, 0.0f };

Vec resultsEternalStar2_CoinPosTbl[] = {
    { -60.0f, 200.0f, 0.0f },
    { -90.0f, 200.0f, 0.0f },
    { -30.0f, 200.0f, 0.0f }
};

// The Goomba leaves the picture here.
Vec3f resultsEternalStar2_KuriboGoal = { -500.0f, -30.0f, 0.0f };
s32 resultsEternalStar2_BackNoTbl[] = { 6, 17, 26, 38, 46, 55, 67, 76, 76, 102, 76 };
s32 resultsEternalStar2_StatusMoveTbl[] = { 14, 15, 16, 17 };
f32 resultsEternalStar2_ArrowOffset[2] = { 0.0f, 0.0f };
// First of the four columns that are shown.
s32 resultsEternalStar2_ListTop = 0;
s32 resultsEternalStar2_ListCursor = 0;
SpritePos resultsEternalStar2_CursorPosTbl[] = { { 136, 105 }, { 179, 105 }, { 222, 105 }, { 267, 105 } };
SpritePos resultsEternalStar2_ListIconPosTbl[] = { { 136, 64 }, { 179, 64 }, { 222, 64 }, { 267, 64 } };
SpritePos resultsEternalStar2_ListWinPosTbl[] = { { 106, 70 }, { 150, 70 }, { 194, 70 }, { 238, 70 } };
SpritePos resultsEternalStar2_Char2PosTbl[4] = { { 76, 80 }, { 76, 100 }, { 76, 120 }, { 76, 140 } };
SpritePos resultsEternalStar2_Char1PosTbl[4] = { { 36, 80 }, { 36, 100 }, { 36, 120 }, { 36, 140 } };
SpritePos resultsEternalStar2_BoardNamePos[] = { { 107, 38 } };
SpritePos resultsEternalStar2_PlayTypePos[] = { { 240, 35 } };
SpritePos resultsEternalStar2_ArrowPosTbl[2] = { { 120, 157 }, { 280, 157 } };
f32 resultsEternalStar2_ListIconScaleTbl[11] = { 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f };
s32 resultsEternalStar2_ListIconFileTbl[11] = { 0xA0014, 0xA0013, 0xA018D, 0xA018E, 0xA0190, 0xA018F, 0xA0191, 0xA0192, 0xA0193, 0xA0194, 0xA0195 };
s32 resultsEternalStar2_ArrowFileTbl[2] = { 0xA0112, 0xA0113 };
s32 resultsEternalStar2_PlayTypeFileTbl[] = { 0xA0189, 0xA018A, 0xA018B };
s32 resultsEternalStar2_BoardNameFileTbl[] = { 0xA0196, 0xA0197, 0xA0198, 0xA0199, 0xA019A, 0xA019B, 0xA019C, 0xA019D };
s32 resultsEternalStar2_Char2FileTbl[] = { 110, 111, 112, 113, 114, 115 };
s32 resultsEternalStar2_Char1FileTbl[] = { 0xA010C, 0xA010D, 0xA010E, 0xA010F, 0xA0110, 0xA0111 };

s32 resultsEternalStar2_ListMesTbl[] = {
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

// Coins of the human players that still have to go into the box.
extern s32 resultsEternalStar2_CoinTotal;
extern s16 resultsEternalStar2_Char1GroupNo;
extern s32 resultsEternalStar2_Char1Anim[4];
extern s16 resultsEternalStar2_Char2GroupNo;
extern s32 resultsEternalStar2_Char2Anim[4];
extern s16 resultsEternalStar2_BoardNameGroupNo;
extern s16 resultsEternalStar2_BoardNameAnimNo;
extern s16 resultsEternalStar2_CursorGroupNo;
extern s16 resultsEternalStar2_CursorAnimNo;
extern s16 resultsEternalStar2_PlayTypeGroupNo;
extern s16 resultsEternalStar2_PlayTypeAnimNo;
extern s16 resultsEternalStar2_ArrowGroupNo;
extern s32 resultsEternalStar2_ArrowAnim[2];
extern s16 resultsEternalStar2_ListIconGroupNo;
extern s32 resultsEternalStar2_ListIconAnim[11];
extern MBGuide *resultsEternalStar2_GuideWin;
extern s32 resultsEternalStar2_ListWin[11];
extern void* resultsEternalStar2_CursorObj;
// Lower half of the second entry of SumNumGroup.
extern s16 resultsEternalStar2_SumStarGroupNo;
extern Object* resultsEternalStar2_BoxObj;
extern Object* resultsEternalStar2_CoinObj[0x14];
extern Object* resultsEternalStar2_StarObj[7];
extern Process* resultsEternalStar2_NumProc[2];
extern s32 resultsEternalStar2_SumNumGroup[2];
extern s32 resultsEternalStar2_SumNumAnim[1];
extern GAMEMES resultsEternalStar2_CrossMes[];
// Second entry of CrossMes.
extern GAMEMES resultsEternalStar2_CrossMes2[];

extern s32 resultsEternalStar2_ArrowGroup;
extern s32 resultsEternalStar2_ListIconGroup;

typedef struct ResultWindow {
    char unk_00[8];
    u8 lineHeight;
    char unk_09[0x1B];
    s16 textWidth;
    char unk_26[0x256];
} ResultWindow;

extern ResultWindow *HuWinData;
extern u8 resultsEternalStar2_ListText[11][4][8];
extern s32 resultsEternalStar2_Char1Group;
extern s32 resultsEternalStar2_Char2Group;
extern s32 resultsEternalStar2_BoardNameGroup;
extern s32 resultsEternalStar2_BoardNameAnim;
extern s32 resultsEternalStar2_CursorGroup;
extern s32 resultsEternalStar2_CursorAnim;
extern s32 resultsEternalStar2_PlayTypeGroup;
extern s32 resultsEternalStar2_PlayTypeAnim;
extern s16 ContBtnRep[];
// Lower half of the first entry of SumNumGroup.
extern s16 resultsEternalStar2_SumCoinGroupNo;
extern s32 resultsEternalStar2_CoinNo;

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

extern void *resultsEternalStar2_SumIconSpr[2];

void GWBoardStarNumAdd(s32, u16);
void GWPlayNumInc(s16 index);
s16 GetSumOfPlayerStars(void);
void MBSprSetCloseAll(void);
void MBModelClose(void);
void resultsEternalStar2_BackKill(void);
void resultsEternalStar2_BoxKill(void);
void MBCharFilmKill(void *);
void MBSprSlotKill(s32);
void MBSprSetInit(void);
void MBSprSlotInit(void);
void resultsEternalStar2_RankCreate(void);
void resultsEternalStar2_Main(void);
void resultsEternalStar2_ExitWatch(omObjData *);

void resultsEternalStar2_BackInit(void);
void MBSprSlotScaleSet(s32, f32, f32);
void MBStatusRankSet(s32 arg0, s32 arg1);
void resultsEternalStar2_BoxExec(void);
s32 MBSprSlotCreate(s32 dataNum, u16 prio, s16 x, s16 y);

// Starts the overlay: sets up the systems and creates the objects.
void resultsEternalStar2_OvlEntry(void) {
    s32 i;

    omInitObjMan(100, 80);
    resultsEternalStar2_CoinTotal = 0;
    for (i = 0; i < 4; i++) {
        resultsEternalStar2_PlayerCoin[GwCommon.boardWork[i]] = GwPlayer[GwCommon.boardWork[i]].coins;
        if (!(GwPlayer[GwCommon.boardWork[i]].flags & 1)) {
            resultsEternalStar2_CoinTotal += resultsEternalStar2_PlayerCoin[GwCommon.boardWork[i]];
        }
    }
    resultsEternalStar2_StarTotal = 0;
    for (i = 0; i < 4; i++) {
        if (!(GwPlayer[GwCommon.boardWork[i]].flags & 1)) {
            resultsEternalStar2_StarTotal += GwPlayer[GwCommon.boardWork[i]].stars + GwCommon.boardWork[GwCommon.boardWork[i] + 10];
        }
    }
    resultsEternalStar2_BackInit();
    HuWinInit();
    MBSprSetInit();
    MBModelInit();
    MBSprSlotInit();
    resultsEternalStar2_RankCreate();
    omAddPrcObj(resultsEternalStar2_Main, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, resultsEternalStar2_ExitWatch);
}

// Moves the cursor and changes its color.
void resultsEternalStar2_CursorMain(omObjData *obj) {
    s32 alpha;

    obj->trans.x += 10.0f;
    if (obj->trans.x >= 360.0f) {
        obj->trans.x -= 360.0f;
    }
    alpha = (u8)(sinf(obj->trans.x * 0.017453292519943295) * 32.0f + 223.0f);
    HuSprColorSet(resultsEternalStar2_CursorGroupNo, 0, 0x40, 0x40, alpha);
    obj->trans.y += 20.0f;
    if (obj->trans.y >= 360.0f) {
        obj->trans.y -= 360.0f;
    }
    resultsEternalStar2_ArrowOffset[0] += sindf(obj->trans.y) * 0.75f;
    SprPosSet(resultsEternalStar2_ArrowGroup, 1, resultsEternalStar2_ArrowPosTbl[0].x + resultsEternalStar2_ArrowOffset[0], resultsEternalStar2_ArrowPosTbl[0].y);
    SprPosSet(resultsEternalStar2_ArrowGroup, 2, resultsEternalStar2_ArrowPosTbl[1].x - resultsEternalStar2_ArrowOffset[0], resultsEternalStar2_ArrowPosTbl[1].y);
}

void HuWinDispOff(s16 win);
void HuWinDispOn(s16 win);

// Shows the four columns from ListTop on and the text for the chosen one.
void resultsEternalStar2_ListUpdate(void) {
    s32 i;

    if (resultsEternalStar2_ListTop == 0) {
        SprAttrSet(resultsEternalStar2_ArrowGroup, 1, 0x8000);
    } else {
        SprAttrReset(resultsEternalStar2_ArrowGroup, 1, 0x8000);
    }
    if (resultsEternalStar2_ListTop == 7) {
        SprAttrSet(resultsEternalStar2_ArrowGroup, 2, 0x8000);
    } else {
        SprAttrReset(resultsEternalStar2_ArrowGroup, 2, 0x8000);
    }
    for (i = 0; i < 11;) {
        SprAttrSet(resultsEternalStar2_ListIconGroup, ++i, 0x8000);
    }
    for (i = 0; i < 4; i++) {
        SprAttrReset(resultsEternalStar2_ListIconGroup, i + (s16)(resultsEternalStar2_ListTop + 1), 0x8000);
        SprPosSet(resultsEternalStar2_ListIconGroup, i + (s16)(resultsEternalStar2_ListTop + 1), resultsEternalStar2_ListIconPosTbl[i].x / resultsEternalStar2_ListIconScaleTbl[i + resultsEternalStar2_ListTop], resultsEternalStar2_ListIconPosTbl[i].y / resultsEternalStar2_ListIconScaleTbl[i + resultsEternalStar2_ListTop]);
    }
    SprPosSet(resultsEternalStar2_CursorGroupNo, 0, resultsEternalStar2_CursorPosTbl[resultsEternalStar2_ListCursor].x, resultsEternalStar2_CursorPosTbl[resultsEternalStar2_ListCursor].y);
    for (i = 0; i < 11; i++) {
        HuWinDispOff(resultsEternalStar2_ListWin[i]);
    }
    for (i = 0; i < 4; i++) {
        HuWinDispOn(resultsEternalStar2_ListWin[i + resultsEternalStar2_ListTop]);
        HuWinPosSet(resultsEternalStar2_ListWin[i + resultsEternalStar2_ListTop], resultsEternalStar2_ListWinPosTbl[i].x, resultsEternalStar2_ListWinPosTbl[i].y);
    }
    HuWinMesClear(resultsEternalStar2_GuideWin->winId);
    HuWinMesSpeedSet(resultsEternalStar2_GuideWin->winId, 0);
    LoadStringIntoWindow(resultsEternalStar2_GuideWin->winId, (void *) resultsEternalStar2_ListMesTbl[resultsEternalStar2_ListTop + resultsEternalStar2_ListCursor], -1, -1);
}

// Writes the numbers of the four players into the eleven columns.
void resultsEternalStar2_ListWinSet(void) {
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 11; i++) {
        switch (i) {
            case 0:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsEternalStar2_ListText[i][j], "%3d", GwPlayer[GwCommon.boardWork[j]].stars);
                    HuWinInsertMesSet(resultsEternalStar2_ListWin[i], resultsEternalStar2_ListText[i][j], j);
                }
                HuWinData[resultsEternalStar2_ListWin[i]].textWidth = 20;
                LoadStringIntoWindow(resultsEternalStar2_ListWin[i], (void *)0x4FF, 20, 4);
                break;
            case 1:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsEternalStar2_ListText[i][j], "%3d", GwPlayer[GwCommon.boardWork[j]].coins);
                    HuWinInsertMesSet(resultsEternalStar2_ListWin[i], resultsEternalStar2_ListText[i][j], j);
                }
                HuWinData[resultsEternalStar2_ListWin[i]].textWidth = 20;
                LoadStringIntoWindow(resultsEternalStar2_ListWin[i], (void *)0x4FF, 20, 4);
                break;
            case 2:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsEternalStar2_ListText[i][j], "%4d", GwPlayer[GwCommon.boardWork[j]].coins_total);
                    for (k = 0; k < 4; k++) {
                        if (resultsEternalStar2_ListText[i][j][k] == '-') {
                            resultsEternalStar2_ListText[i][j][k] = '=';
                        }
                    }
                    HuWinInsertMesSet(resultsEternalStar2_ListWin[i], resultsEternalStar2_ListText[i][j], j);
                }
                HuWinData[resultsEternalStar2_ListWin[i]].textWidth = 15;
                LoadStringIntoWindow(resultsEternalStar2_ListWin[i], (void *)0x4FF, 15, 4);
                break;
            case 3:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsEternalStar2_ListText[i][j], "%3d", GwPlayer[GwCommon.boardWork[j]].coins_max);
                    HuWinInsertMesSet(resultsEternalStar2_ListWin[i], resultsEternalStar2_ListText[i][j], j);
                }
                HuWinData[resultsEternalStar2_ListWin[i]].textWidth = 20;
                LoadStringIntoWindow(resultsEternalStar2_ListWin[i], (void *)0x4FF, 20, 4);
                break;
            case 4:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsEternalStar2_ListText[i][j], "%3d", (s8)GwPlayer[GwCommon.boardWork[j]].blue_count);
                    HuWinInsertMesSet(resultsEternalStar2_ListWin[i], resultsEternalStar2_ListText[i][j], j);
                }
                HuWinData[resultsEternalStar2_ListWin[i]].textWidth = 20;
                LoadStringIntoWindow(resultsEternalStar2_ListWin[i], (void *)0x4FF, 20, 4);
                break;
            case 5:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsEternalStar2_ListText[i][j], "%3d", (s8)GwPlayer[GwCommon.boardWork[j]].red_count);
                    HuWinInsertMesSet(resultsEternalStar2_ListWin[i], resultsEternalStar2_ListText[i][j], j);
                }
                HuWinData[resultsEternalStar2_ListWin[i]].textWidth = 20;
                LoadStringIntoWindow(resultsEternalStar2_ListWin[i], (void *)0x4FF, 20, 4);
                break;
            case 6:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsEternalStar2_ListText[i][j], "%3d", (s8)GwPlayer[GwCommon.boardWork[j]].happening_count);
                    HuWinInsertMesSet(resultsEternalStar2_ListWin[i], resultsEternalStar2_ListText[i][j], j);
                }
                HuWinData[resultsEternalStar2_ListWin[i]].textWidth = 20;
                LoadStringIntoWindow(resultsEternalStar2_ListWin[i], (void *)0x4FF, 20, 4);
                break;
            case 7:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsEternalStar2_ListText[i][j], "%3d", (s8)GwPlayer[GwCommon.boardWork[j]].minigame_count);
                    HuWinInsertMesSet(resultsEternalStar2_ListWin[i], resultsEternalStar2_ListText[i][j], j);
                }
                HuWinData[resultsEternalStar2_ListWin[i]].textWidth = 20;
                LoadStringIntoWindow(resultsEternalStar2_ListWin[i], (void *)0x4FF, 20, 4);
                break;
            case 8:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsEternalStar2_ListText[i][j], "%3d", (s8)GwPlayer[GwCommon.boardWork[j]].chance_count);
                    HuWinInsertMesSet(resultsEternalStar2_ListWin[i], resultsEternalStar2_ListText[i][j], j);
                }
                HuWinData[resultsEternalStar2_ListWin[i]].textWidth = 20;
                LoadStringIntoWindow(resultsEternalStar2_ListWin[i], (void *)0x4FF, 20, 4);
                break;
            case 9:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsEternalStar2_ListText[i][j], "%3d", (s8)GwPlayer[GwCommon.boardWork[j]].mushroom_count);
                    HuWinInsertMesSet(resultsEternalStar2_ListWin[i], resultsEternalStar2_ListText[i][j], j);
                }
                HuWinData[resultsEternalStar2_ListWin[i]].textWidth = 20;
                LoadStringIntoWindow(resultsEternalStar2_ListWin[i], (void *)0x4FF, 20, 4);
                break;
            case 10:
                for (j = 0; j < 4; j++) {
                    sprintf((char *)resultsEternalStar2_ListText[i][j], "%3d", (s8)GwPlayer[GwCommon.boardWork[j]].bowser_count);
                    HuWinInsertMesSet(resultsEternalStar2_ListWin[i], resultsEternalStar2_ListText[i][j], j);
                }
                HuWinData[resultsEternalStar2_ListWin[i]].textWidth = 20;
                LoadStringIntoWindow(resultsEternalStar2_ListWin[i], (void *)0x4FF, 20, 4);
                break;
        }
    }
}

void HuSprAnmSpeedSet(s16, s16, f32);

void HuWinStyledDispOn(s32 winId);

void HuWinStyledPriSet(s16 winId, s32 priority);

// Creates the sprites of the page with the details of the game.
void resultsEternalStar2_DetailCreate(void) {
    void *data;
    s32 i;
    omObjData *obj;

    resultsEternalStar2_Char1Group = SprCreate(5, 5);
    SprPosSet(resultsEternalStar2_Char1Group, 0, 0, 0);
    for (i = 0; i < 4; i++) {
        data = DataRead(resultsEternalStar2_Char1FileTbl[GwPlayer[GwCommon.boardWork[i]].character]);
        resultsEternalStar2_Char1Anim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(resultsEternalStar2_Char1Group, i + 1, resultsEternalStar2_Char1Anim[i], 0);
        HuSprAnmModeSet(resultsEternalStar2_Char1Group, i + 1, 1);
        SprPrioSet(resultsEternalStar2_Char1Group, i + 1, 16);
        SprAttrSet(resultsEternalStar2_Char1Group, i + 1, 0x1000);
        SprPosSet(resultsEternalStar2_Char1Group, i + 1, resultsEternalStar2_Char1PosTbl[i].x, resultsEternalStar2_Char1PosTbl[i].y);
    }

    resultsEternalStar2_Char2Group = SprCreate(5, 5);
    SprPosSet(resultsEternalStar2_Char2Group, 0, 0, 0);
    for (i = 0; i < 4; i++) {
        data = DataRead(resultsEternalStar2_Char2FileTbl[GwPlayer[GwCommon.boardWork[i]].character]);
        resultsEternalStar2_Char2Anim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(resultsEternalStar2_Char2Group, i + 1, resultsEternalStar2_Char2Anim[i], 0);
        HuSprAnmModeSet(resultsEternalStar2_Char2Group, i + 1, 1);
        SprPrioSet(resultsEternalStar2_Char2Group, i + 1, 16);
        SprAttrSet(resultsEternalStar2_Char2Group, i + 1, 0x1000);
        SprPosSet(resultsEternalStar2_Char2Group, i + 1, resultsEternalStar2_Char2PosTbl[i].x, resultsEternalStar2_Char2PosTbl[i].y);
    }

    resultsEternalStar2_BoardNameGroup = SprCreate(1, 5);
    SprPosSet(resultsEternalStar2_BoardNameGroup, 0, 0, 0);
    data = DataRead(resultsEternalStar2_BoardNameFileTbl[GwSystem.curBoardIndex]);
    resultsEternalStar2_BoardNameAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(resultsEternalStar2_BoardNameGroup, 0, resultsEternalStar2_BoardNameAnim, 0);
    HuSprAnmModeSet(resultsEternalStar2_BoardNameGroup, 0, 1);
    SprPrioSet(resultsEternalStar2_BoardNameGroup, 0, 16);
    SprAttrSet(resultsEternalStar2_BoardNameGroup, 0, 0x1000);
    SprPosSet(resultsEternalStar2_BoardNameGroup, 0, resultsEternalStar2_BoardNamePos[0].x, resultsEternalStar2_BoardNamePos[0].y);

    resultsEternalStar2_PlayTypeGroup = SprCreate(1, 5);
    SprPosSet(resultsEternalStar2_PlayTypeGroup, 0, 0, 0);
    data = DataRead(resultsEternalStar2_PlayTypeFileTbl[GwSystem.playType]);
    resultsEternalStar2_PlayTypeAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(resultsEternalStar2_PlayTypeGroup, 0, resultsEternalStar2_PlayTypeAnim, 0);
    HuSprAnmModeSet(resultsEternalStar2_PlayTypeGroup, 0, 1);
    SprPrioSet(resultsEternalStar2_PlayTypeGroup, 0, 16);
    SprAttrSet(resultsEternalStar2_PlayTypeGroup, 0, 0x1000);
    SprPosSet(resultsEternalStar2_PlayTypeGroup, 0, resultsEternalStar2_PlayTypePos[0].x, resultsEternalStar2_PlayTypePos[0].y);
    HuSprColorSet(resultsEternalStar2_PlayTypeGroup, 0, 255, 255, 255);

    resultsEternalStar2_CursorGroup = SprCreate(1, 5);
    SprPosSet(resultsEternalStar2_CursorGroup, 0, 0, 0);
    data = DataRead(0xA018C);
    resultsEternalStar2_CursorAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(resultsEternalStar2_CursorGroup, 0, resultsEternalStar2_CursorAnim, 0);
    HuSprAnmModeSet(resultsEternalStar2_CursorGroup, 0, 1);
    SprPrioSet(resultsEternalStar2_CursorGroup, 0, 0x8000);
    SprAttrSet(resultsEternalStar2_CursorGroup, 0, 0x1000);
    SprPosSet(resultsEternalStar2_CursorGroup, 0, resultsEternalStar2_CursorPosTbl[resultsEternalStar2_ListCursor].x, resultsEternalStar2_CursorPosTbl[resultsEternalStar2_ListCursor].y);
    HuSprColorSet(resultsEternalStar2_CursorGroup, 0, 64, 64, 128);
    obj = omAddObj(0x1000, 0, 0, -1, resultsEternalStar2_CursorMain);
    resultsEternalStar2_CursorObj = obj;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    resultsEternalStar2_ArrowOffset[0] = resultsEternalStar2_ArrowOffset[1] = obj->trans.y;

    resultsEternalStar2_ArrowGroup = SprCreate(3, 5);
    SprPosSet(resultsEternalStar2_ArrowGroup, 0, 0, 0);
    for (i = 0; i < 2; i++) {
        data = DataRead(resultsEternalStar2_ArrowFileTbl[i]);
        resultsEternalStar2_ArrowAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(resultsEternalStar2_ArrowGroup, i + 1, resultsEternalStar2_ArrowAnim[i], 0);
        HuSprAnmModeSet(resultsEternalStar2_ArrowGroup, i + 1, 1);
        SprPrioSet(resultsEternalStar2_ArrowGroup, i + 1, 16);
        SprAttrSet(resultsEternalStar2_ArrowGroup, i + 1, 0x1000);
        SprPosSet(resultsEternalStar2_ArrowGroup, i + 1, resultsEternalStar2_ArrowPosTbl[i].x, resultsEternalStar2_ArrowPosTbl[i].y);
        HuSprColorSet(resultsEternalStar2_ArrowGroup, i + 1, 255, 0, 0);
    }

    resultsEternalStar2_ListIconGroup = SprCreate(12, 5);
    SprPosSet(resultsEternalStar2_ListIconGroup, 0, 0, 0);
    for (i = 0; i < 11; i++) {
        data = DataRead(resultsEternalStar2_ListIconFileTbl[i]);
        resultsEternalStar2_ListIconAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(resultsEternalStar2_ListIconGroup, i + 1, resultsEternalStar2_ListIconAnim[i], 0);
        HuSprAnmModeSet(resultsEternalStar2_ListIconGroup, i + 1, 1);
        SprPrioSet(resultsEternalStar2_ListIconGroup, i + 1, 15);
        SprAttrSet(resultsEternalStar2_ListIconGroup, i + 1, 0x9000);
        SprPosSet(resultsEternalStar2_ListIconGroup, i + 1, resultsEternalStar2_ListIconPosTbl[0].x, resultsEternalStar2_ListIconPosTbl[0].y);
        SprScaleSet(resultsEternalStar2_ListIconGroup, i + 1, resultsEternalStar2_ListIconScaleTbl[i], resultsEternalStar2_ListIconScaleTbl[i]);
        HuSprAnmSpeedSet(resultsEternalStar2_ListIconGroup, i + 1, 0);
    }

    for (i = 0; i < 11; i++) {
        resultsEternalStar2_ListWin[i] = CreateTextWindow(resultsEternalStar2_ListWinPosTbl[0].x, resultsEternalStar2_ListWinPosTbl[0].y, 4, 6);
        HuWinPriSet(resultsEternalStar2_ListWin[i], 0x1000);
        HuWinMesSpeedSet(resultsEternalStar2_ListWin[i], 0);
        HuWinBGTPLvlSet(resultsEternalStar2_ListWin[i], 0);
        HuWinData[resultsEternalStar2_ListWin[i]].lineHeight = 18;
        HuWinDispOff(resultsEternalStar2_ListWin[i]);
    }
    resultsEternalStar2_ListWinSet();
    resultsEternalStar2_GuideWin = MBGuideCreate(NULL);
    HuWinStyledDispOn(resultsEternalStar2_GuideWin->winId);
    HuWinStyledPriSet(resultsEternalStar2_GuideWin->winId, 0x1000);
    resultsEternalStar2_ListUpdate();
}

// Left and right choose a column, Start ends the page.
void resultsEternalStar2_DetailExec(void) {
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
                if (resultsEternalStar2_ListCursor != 0) {
                    resultsEternalStar2_ListCursor--;
                    resultsEternalStar2_ListUpdate();
                } else if (resultsEternalStar2_ListTop != 0) {
                    resultsEternalStar2_ListTop--;
                    resultsEternalStar2_ListUpdate();
                }
                i = 4;
                break;
            }
            if (ContBtnRep[GwPlayer[i].port] & 0x0100) {
                if (resultsEternalStar2_ListCursor < 3) {
                    resultsEternalStar2_ListCursor++;
                    resultsEternalStar2_ListUpdate();
                } else if (resultsEternalStar2_ListTop < 7) {
                    resultsEternalStar2_ListTop++;
                    resultsEternalStar2_ListUpdate();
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

// Frees the page with the details.
void resultsEternalStar2_DetailKill(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        SprAnimKill(resultsEternalStar2_Char2Anim[i]);
        SprAnimKill(resultsEternalStar2_Char1Anim[i]);
    }

    SprKill(resultsEternalStar2_Char1GroupNo);
    SprKill(resultsEternalStar2_Char2GroupNo);
    SprAnimKill(resultsEternalStar2_BoardNameAnimNo);
    SprKill(resultsEternalStar2_BoardNameGroupNo);
    SprAnimKill(resultsEternalStar2_PlayTypeAnimNo);
    SprKill(resultsEternalStar2_PlayTypeGroupNo);
    SprAnimKill(resultsEternalStar2_CursorAnimNo);
    SprKill(resultsEternalStar2_CursorGroupNo);
    omDelObj(resultsEternalStar2_CursorObj);
    
    for (i = 0; i < 2; i++) {
        SprAnimKill(resultsEternalStar2_ArrowAnim[i]);
    }

    SprKill(resultsEternalStar2_ArrowGroupNo);

    for (i = 0; i < 11; i++) {
        SprAnimKill(resultsEternalStar2_ListIconAnim[i]);
    }

    SprKill(resultsEternalStar2_ListIconGroupNo);

    for (i = 0; i < 11; i++) {
        HuWinKill(resultsEternalStar2_ListWin[i]);
    }
    
    MBGuideKill(resultsEternalStar2_GuideWin);
}

char *resultsEternalStar2_TitleText = "RESULTS";
ResultPos resultsEternalStar2_TitlePos = { 160, 34 };
ResultPos resultsEternalStar2_RankPosTbl[] = { { 60, 70 }, { 60, 110 }, { 60, 150 }, { 60, 190 } };
// The tables with a 2 are for Mini-Game Stadium, which has no stars.
ResultPos resultsEternalStar2_RankPosTbl2[] = { { 80, 70 }, { 80, 110 }, { 80, 150 }, { 80, 190 } };
ResultPos resultsEternalStar2_FacePosTbl[] = { { 110, 70 }, { 110, 110 }, { 110, 150 }, { 110, 190 } };
FacePos resultsEternalStar2_FacePosTbl2[] = { { 150, 70 }, { 150, 110 }, { 150, 150 }, { 150, 190 } };
ResultPos resultsEternalStar2_StarIconPosTbl[] = { { 151, 70 }, { 151, 110 }, { 151, 150 }, { 151, 190 } };
ResultPos resultsEternalStar2_CoinIconPosTbl[] = { { 226, 70 }, { 226, 110 }, { 226, 150 }, { 226, 190 } };
ResultPos resultsEternalStar2_CoinIconPosTbl2[] = { { 206, 70 }, { 206, 110 }, { 206, 150 }, { 206, 190 } };

ResultPos resultsEternalStar2_ValuePosTbl[] = {
    { 174, 74 },
    { 174, 114 },
    { 174, 154 },
    { 174, 194 },
    { 250, 74 },
    { 250, 114 },
    { 250, 154 },
    { 250, 194 }
};

ResultPos resultsEternalStar2_ValuePosTbl2[] = {
    { 174, 74 },
    { 174, 114 },
    { 174, 154 },
    { 174, 194 },
    { 230, 74 },
    { 230, 114 },
    { 230, 154 },
    { 230, 194 }
};

s32 resultsEternalStar2_FaceFileTbl[] = { 0xA0183, 0xA0184, 0xA0185, 0xA0186, 0xA0187, 0xA0188 };
s32 resultsEternalStar2_CoinNo = 0;
s32 resultsEternalStar2_RouletteMesTbl[] = { 608, 609, 610 };

FaceSpr *MBCharFilmCreate(s16 arg0, s16 arg1);

// Creates the sprites of the ranking.
void resultsEternalStar2_RankCreate(void) {
    char text[16];
    void *data;
    s32 priority;
    s16 mes;
    s32 i;

    mes = GMesFontMesCreate(&resultsEternalStar2_TitleMes, resultsEternalStar2_TitleText, 1, -1, -1);
    SprPosSet(resultsEternalStar2_TitleMes.strGId[mes], 0, resultsEternalStar2_TitlePos.x, resultsEternalStar2_TitlePos.y);
    resultsEternalStar2_RankGroup = SprCreate(5, 5);
    SprPosSet(resultsEternalStar2_RankGroup, 0, 0, 0);
    for (i = 0; i < 4; i++) {
        data = DataRead((i + 0x125) | 0xA0000);
        resultsEternalStar2_RankAnim[i] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(resultsEternalStar2_RankGroup, i + 1, resultsEternalStar2_RankAnim[i], 0);
        HuSprAnmModeSet(resultsEternalStar2_RankGroup, i + 1, 1);
        SprPrioSet(resultsEternalStar2_RankGroup, i + 1, 16);
        SprAttrSet(resultsEternalStar2_RankGroup, i + 1, 0x1000);
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            SprPosSet(resultsEternalStar2_RankGroup, i + 1, resultsEternalStar2_RankPosTbl[i].x, resultsEternalStar2_RankPosTbl[i].y);
        } else {
            SprPosSet(resultsEternalStar2_RankGroup, i + 1, resultsEternalStar2_RankPosTbl2[i].x, resultsEternalStar2_RankPosTbl2[i].y);
        }
    }
    for (i = 0; i < 4; i++) {
        if (i == 0 || i == 3) {
            if (i == 0) {
                resultsEternalStar2_FaceSpr[0] = MBCharFilmCreate(GwPlayer[GwCommon.boardWork[0]].character, 0);
            } else {
                resultsEternalStar2_FaceSpr[i] = MBCharFilmCreate(GwPlayer[GwCommon.boardWork[i]].character, 1);
            }
            resultsEternalStar2_FaceSpr[i]->flags |= 2;
            if (_CheckFlag(FLAG_STADIUM) == 0) {
                resultsEternalStar2_FaceSpr[i]->x = resultsEternalStar2_FacePosTbl[i].x;
                resultsEternalStar2_FaceSpr[i]->y = resultsEternalStar2_FacePosTbl[i].y;
            } else {
                resultsEternalStar2_FaceSpr[i]->x = resultsEternalStar2_FacePosTbl2[i].x;
                resultsEternalStar2_FaceSpr[i]->y = resultsEternalStar2_FacePosTbl2[i].y;
            }
            resultsEternalStar2_FaceSpr[i]->scale = 0.5f;
            priority = 2;
            resultsEternalStar2_FaceSpr[i]->prio = priority;
        } else {
            priority = 16;
            if (_CheckFlag(FLAG_STADIUM) == 0) {
                resultsEternalStar2_FacePicSpr[i] = MBSprSlotCreate(resultsEternalStar2_FaceFileTbl[GwPlayer[GwCommon.boardWork[i]].character], priority, resultsEternalStar2_FacePosTbl[i].x, resultsEternalStar2_FacePosTbl[i].y);
            } else {
                resultsEternalStar2_FacePicSpr[i] = MBSprSlotCreate(resultsEternalStar2_FaceFileTbl[GwPlayer[GwCommon.boardWork[i]].character], priority, resultsEternalStar2_FacePosTbl2[i].x, resultsEternalStar2_FacePosTbl2[i].y);
            }
        }
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            resultsEternalStar2_FaceBackSpr[i] = MBSprSlotCreate(0xA0163, priority + 1, resultsEternalStar2_FacePosTbl[i].x, resultsEternalStar2_FacePosTbl[i].y);
        } else {
            resultsEternalStar2_FaceBackSpr[i] = MBSprSlotCreate(0xA0163, priority + 1, resultsEternalStar2_FacePosTbl2[i].x, resultsEternalStar2_FacePosTbl2[i].y);
        }
        MBSprSlotScaleSet(resultsEternalStar2_FaceBackSpr[i], 0.5f, 0.5f);
    }
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        resultsEternalStar2_StarIconGroup = SprCreate(5, 5);
        SprPosSet(resultsEternalStar2_StarIconGroup, 0, 0, 0);
        data = DataRead(0xA0014);
        resultsEternalStar2_StarIconAnim = SprAnimRead(data);
        DataClose(data);
        for (i = 0; i < 4; i++) {
            SprAnimSet(resultsEternalStar2_StarIconGroup, i + 1, resultsEternalStar2_StarIconAnim, 0);
            HuSprAnmModeSet(resultsEternalStar2_StarIconGroup, i + 1, 1);
            SprPrioSet(resultsEternalStar2_StarIconGroup, i + 1, 16);
            SprAttrSet(resultsEternalStar2_StarIconGroup, i + 1, 0x1000);
            SprPosSet(resultsEternalStar2_StarIconGroup, i + 1, resultsEternalStar2_StarIconPosTbl[i].x, resultsEternalStar2_StarIconPosTbl[i].y);
            HuSprAnmSpeedSet(resultsEternalStar2_StarIconGroup, i + 1, 0.0f);
        }
    }
    resultsEternalStar2_CoinIconGroup = SprCreate(5, 5);
    SprPosSet(resultsEternalStar2_CoinIconGroup, 0, 0, 0);
    data = DataRead(0xA0013);
    resultsEternalStar2_CoinIconAnim = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 4; i++) {
        SprAnimSet(resultsEternalStar2_CoinIconGroup, i + 1, resultsEternalStar2_CoinIconAnim, 0);
        HuSprAnmModeSet(resultsEternalStar2_CoinIconGroup, i + 1, 1);
        SprPrioSet(resultsEternalStar2_CoinIconGroup, i + 1, 16);
        SprAttrSet(resultsEternalStar2_CoinIconGroup, i + 1, 0x1000);
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            SprPosSet(resultsEternalStar2_CoinIconGroup, i + 1, resultsEternalStar2_CoinIconPosTbl[i].x, resultsEternalStar2_CoinIconPosTbl[i].y);
        } else {
            SprPosSet(resultsEternalStar2_CoinIconGroup, i + 1, resultsEternalStar2_CoinIconPosTbl2[i].x, resultsEternalStar2_CoinIconPosTbl2[i].y);
        }
        HuSprAnmSpeedSet(resultsEternalStar2_CoinIconGroup, i + 1, 0.0f);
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
            mes = GMesFontMesCreate(&resultsEternalStar2_ValueMes[i], text, 0, 0, -1);
            SprPosSet(resultsEternalStar2_ValueMes[i].strGId[mes], 0, resultsEternalStar2_ValuePosTbl[i].x, resultsEternalStar2_ValuePosTbl[i].y);
        }
    } else {
        for (i = 4; i < 8; i++) {
            if (GwPlayer[GwCommon.boardWork[i - 4]].coins >= 100) {
                sprintf(text, "%d", GwPlayer[GwCommon.boardWork[i - 4]].coins);
            } else {
                sprintf(text, "X%2d", GwPlayer[GwCommon.boardWork[i - 4]].coins);
            }
            mes = GMesFontMesCreate(&resultsEternalStar2_ValueMes[i], text, 0, 0, -1);
            SprPosSet(resultsEternalStar2_ValueMes[i].strGId[mes], 0, resultsEternalStar2_ValuePosTbl2[i].x, resultsEternalStar2_ValuePosTbl2[i].y);
        }
    }
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        resultsEternalStar2_KeyWin = CreateTextWindow(70, 208, 16, 1);
        HuWinBGTPLvlSet(resultsEternalStar2_KeyWin, 0);
        HuWinMesSpeedSet(resultsEternalStar2_KeyWin, 0);
        LoadStringIntoWindow(resultsEternalStar2_KeyWin, (void *) 0x4F2, -1, -1);
    } else {
        resultsEternalStar2_KeyWin = CreateTextWindow(130, 208, 7, 1);
        HuWinBGTPLvlSet(resultsEternalStar2_KeyWin, 0);
        HuWinMesSpeedSet(resultsEternalStar2_KeyWin, 0);
        LoadStringIntoWindow(resultsEternalStar2_KeyWin, (void *) 0x4F3, -1, -1);
    }
    HuWinDispOff(resultsEternalStar2_KeyWin);
}

// Shows the face of the winner and then that of the last player in full size.
void resultsEternalStar2_FaceExec(void) {
    f32 scale;
    s32 i;

    HuPrcSleep(10);
    for (scale = 0.5f; scale <= 1.0f; scale += 0.05f) {
        resultsEternalStar2_FaceSpr[0]->scale = scale;
        MBSprSlotScaleSet(resultsEternalStar2_FaceBackSpr[0], scale, scale);
        HuPrcVSleep();
    }
    resultsEternalStar2_FaceSpr[0]->scale = 1.0f;
    MBSprSlotScaleSet(resultsEternalStar2_FaceBackSpr[0], 1.0f, 1.0f);
    resultsEternalStar2_FaceSpr[0]->flags &= ~2;
    i = 0;
    while (1) {
        if (!(resultsEternalStar2_FaceSpr[0]->flags & 1)) {
            break;
        }
        i++;
        if (i == 13) {
            CharFXPlay(0x89, GwPlayer[GwCommon.boardWork[0]].character);
        }
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    for (scale = 1.0f; scale >= 0.5f; scale -= 0.05f) {
        resultsEternalStar2_FaceSpr[0]->scale = scale;
        MBSprSlotScaleSet(resultsEternalStar2_FaceBackSpr[0], scale, scale);
        HuPrcVSleep();
    }
    resultsEternalStar2_FaceSpr[0]->scale = 0.5f;
    MBSprSlotScaleSet(resultsEternalStar2_FaceBackSpr[0], 0.5f, 0.5f);
    HuPrcSleep(10);
    for (scale = 0.5f; scale <= 1.0f; scale += 0.05f) {
        resultsEternalStar2_LoserFaceSpr->scale = scale;
        MBSprSlotScaleSet(resultsEternalStar2_LoserFaceBackSpr, scale, scale);
        HuPrcVSleep();
    }
    resultsEternalStar2_LoserFaceSpr->scale = 1.0f;
    MBSprSlotScaleSet(resultsEternalStar2_LoserFaceBackSpr, 1.0f, 1.0f);
    resultsEternalStar2_LoserFaceSpr->flags &= ~2;
    i = 0;
    while (1) {
        if (!(resultsEternalStar2_LoserFaceSpr->flags & 1)) {
            break;
        }
        i++;
        if (i == 13) {
            CharFXPlay(0x90, GwPlayer[GwCommon.boardWork[3]].character);
        }
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    for (scale = 1.0f; scale >= 0.5f; scale -= 0.05f) {
        resultsEternalStar2_LoserFaceSpr->scale = scale;
        MBSprSlotScaleSet(resultsEternalStar2_LoserFaceBackSpr, scale, scale);
        HuPrcVSleep();
    }
    resultsEternalStar2_LoserFaceSpr->scale = 0.5f;
    MBSprSlotScaleSet(resultsEternalStar2_LoserFaceBackSpr, 0.5f, 0.5f);
}

// Frees the ranking.
void resultsEternalStar2_RankKill(void) {
    s32 i;

    GMesKillAllSpr(&resultsEternalStar2_TitleMes);
    for (i = 0; i < 4; i++) {
        SprAnimKill(resultsEternalStar2_RankAnim[i]);
        if (i == 0 || i == 3) {
            MBCharFilmKill(resultsEternalStar2_FaceSpr[i]);
        } else {
            MBSprSlotKill(resultsEternalStar2_FacePicSpr[i]);
        }
        MBSprSlotKill(resultsEternalStar2_FaceBackSpr[i]);
    }
    SprKill(resultsEternalStar2_RankGroup);
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        SprAnimKill(resultsEternalStar2_StarIconAnim);
        SprKill(resultsEternalStar2_StarIconGroup);
    }
    SprAnimKill(resultsEternalStar2_CoinIconAnim);
    SprKill(resultsEternalStar2_CoinIconGroup);
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        for (i = 0; i < 8; i++) {
            GMesKillAllSpr(&resultsEternalStar2_ValueMes[i]);
        }
    } else {
        for (i = 4; i < 8; i++) {
            GMesKillAllSpr(&resultsEternalStar2_ValueMes[i]);
        }
    }
    HuWinKill(resultsEternalStar2_KeyWin);
}

void MBSprSlotPosSet(s32 index, s32 x, s16 y);

// Moves the ranking out of the picture while the detail page is shown.
void resultsEternalStar2_RankHide(void) {
    s32 offset = 320;
    s32 i;

    if (_CheckFlag(FLAG_STADIUM) == 0) {
        SprPosSet(resultsEternalStar2_TitleGroup, 0, resultsEternalStar2_TitlePos.x + offset, resultsEternalStar2_TitlePos.y);
        SprPosSet(resultsEternalStar2_RankGroupNo, 0, offset, 0);
        for (i = 0; i < 4; i++) {
            if (i == 0 || i == 3) {
                resultsEternalStar2_FaceSpr[i]->x = resultsEternalStar2_FacePosTbl[i].x + offset;
                resultsEternalStar2_FaceSpr[i]->y = resultsEternalStar2_FacePosTbl[i].y;
            } else {
                MBSprSlotPosSet(resultsEternalStar2_FacePicSpr[i], resultsEternalStar2_FacePosTbl[i].x + offset, resultsEternalStar2_FacePosTbl[i].y);
            }
            MBSprSlotPosSet(resultsEternalStar2_FaceBackSpr[i], resultsEternalStar2_FacePosTbl[i].x + offset, resultsEternalStar2_FacePosTbl[i].y);
        }
        SprPosSet(resultsEternalStar2_StarIconGroupNo, 0, offset, 0);
        SprPosSet(resultsEternalStar2_CoinIconGroupNo, 0, offset, 0);
        for (i = 0; i < 8; i++) {
            SprPosSet(resultsEternalStar2_ValueMes[i].strGId[0], 0, resultsEternalStar2_ValuePosTbl[i].x + offset, resultsEternalStar2_ValuePosTbl[i].y);
        }
    } else {
        SprPosSet(resultsEternalStar2_TitleGroup, 0, resultsEternalStar2_TitlePos.x + offset, resultsEternalStar2_TitlePos.y);
        SprPosSet(resultsEternalStar2_RankGroupNo, 0, offset, 0);
        for (i = 0; i < 4; i++) {
            if (i == 0 || i == 3) {
                resultsEternalStar2_FaceSpr[i]->x = resultsEternalStar2_FacePosTbl2[i].x + offset;
                resultsEternalStar2_FaceSpr[i]->y = resultsEternalStar2_FacePosTbl2[i].y;
            } else {
                MBSprSlotPosSet(resultsEternalStar2_FacePicSpr[i], resultsEternalStar2_FacePosTbl2[i].x + offset, resultsEternalStar2_FacePosTbl2[i].y);
            }
            MBSprSlotPosSet(resultsEternalStar2_FaceBackSpr[i], resultsEternalStar2_FacePosTbl2[i].x + offset, resultsEternalStar2_FacePosTbl2[i].y);
        }
        SprPosSet(resultsEternalStar2_CoinIconGroupNo, 0, offset, 0);
        for (i = 4; i < 8; i++) {
            SprPosSet(resultsEternalStar2_ValueMes[i].strGId[0], 0, resultsEternalStar2_ValuePosTbl2[i].x + offset, resultsEternalStar2_ValuePosTbl2[i].y);
        }
    }
    HuWinKill(resultsEternalStar2_KeyWinNo);
}

// Shows the ranking.
void resultsEternalStar2_RankShow(void) {
    s32 offset = 0;
    s32 i;

    if (_CheckFlag(FLAG_STADIUM) == 0) {
        SprPosSet(resultsEternalStar2_TitleGroup, 0, resultsEternalStar2_TitlePos.x + offset, resultsEternalStar2_TitlePos.y);
        SprPosSet(resultsEternalStar2_RankGroupNo, 0, offset, 0);
        for (i = 0; i < 4; i++) {
            if (i == 0 || i == 3) {
                resultsEternalStar2_FaceSpr[i]->x = resultsEternalStar2_FacePosTbl[i].x + offset;
                resultsEternalStar2_FaceSpr[i]->y = resultsEternalStar2_FacePosTbl[i].y;
            } else {
                MBSprSlotPosSet(resultsEternalStar2_FacePicSpr[i], resultsEternalStar2_FacePosTbl[i].x + offset, resultsEternalStar2_FacePosTbl[i].y);
            }
            MBSprSlotPosSet(resultsEternalStar2_FaceBackSpr[i], resultsEternalStar2_FacePosTbl[i].x + offset, resultsEternalStar2_FacePosTbl[i].y);
        }
        SprPosSet(resultsEternalStar2_StarIconGroupNo, 0, offset, 0);
        SprPosSet(resultsEternalStar2_CoinIconGroupNo, 0, offset, 0);
        for (i = 0; i < 8; i++) {
            SprPosSet(resultsEternalStar2_ValueMes[i].strGId[0], 0, resultsEternalStar2_ValuePosTbl[i].x + offset, resultsEternalStar2_ValuePosTbl[i].y);
        }
    } else {
        SprPosSet(resultsEternalStar2_TitleGroup, 0, resultsEternalStar2_TitlePos.x + offset, resultsEternalStar2_TitlePos.y);
        SprPosSet(resultsEternalStar2_RankGroupNo, 0, offset, 0);
        for (i = 0; i < 4; i++) {
            if (i == 0 || i == 3) {
                resultsEternalStar2_FaceSpr[i]->x = resultsEternalStar2_FacePosTbl2[i].x + offset;
                resultsEternalStar2_FaceSpr[i]->y = resultsEternalStar2_FacePosTbl2[i].y;
            } else {
                MBSprSlotPosSet(resultsEternalStar2_FacePicSpr[i], resultsEternalStar2_FacePosTbl2[i].x + offset, resultsEternalStar2_FacePosTbl2[i].y);
            }
            MBSprSlotPosSet(resultsEternalStar2_FaceBackSpr[i], resultsEternalStar2_FacePosTbl2[i].x + offset, resultsEternalStar2_FacePosTbl2[i].y);
        }
        SprPosSet(resultsEternalStar2_CoinIconGroupNo, 0, offset, 0);
        for (i = 4; i < 8; i++) {
            SprPosSet(resultsEternalStar2_ValueMes[i].strGId[0], 0, resultsEternalStar2_ValuePosTbl2[i].x + offset, resultsEternalStar2_ValuePosTbl2[i].y);
        }
    }
    resultsEternalStar2_KeyWin = CreateTextWindow(70, 208, 16, 1);
    HuWinBGTPLvlSet(resultsEternalStar2_KeyWin, 0);
    HuWinMesSpeedSet(resultsEternalStar2_KeyWin, 0);
    LoadStringIntoWindow(resultsEternalStar2_KeyWin, (void *) 0x4F2, -1, -1);
}

// Process: shows a number of coins as digits.
void resultsEternalStar2_CoinNumProc(void) {
    u8 text[8];
    s32 i;
    s32 found;

    while (1) {
        found = 0;
        sprintf((char *)text, "%5d", GwCommon.coinNum);
        for (i = 0; i < 5; i++) {
            HuSprAnmModeSet(resultsEternalStar2_SumCoinGroupNo, i, 1);
            if (found == 0 && text[i] == ' ' && i != 4) {
                HuSprAnmSet(resultsEternalStar2_SumCoinGroupNo, i, 0, 0);
                SprAttrSet(resultsEternalStar2_SumCoinGroupNo, i, 0x8000);
            } else {
                found = 1;
                HuSprAnmSet(resultsEternalStar2_SumCoinGroupNo, i, text[i] - '0', 0);
                SprAttrReset(resultsEternalStar2_SumCoinGroupNo, i, 0x8000);
            }
        }
        HuPrcVSleep();
    }
}

// Process: shows a number of stars as digits.
void resultsEternalStar2_StarNumProc(void) {
    u8 text[5];
    s32 i;
    s32 found;

    while (1) {
        found = 0;
        sprintf((char*)&text, "%5d", GwCommon.starNum);
        for (i = 0; i < 5; i++) {
            HuSprAnmModeSet(resultsEternalStar2_SumStarGroupNo, i, 1);
             if (found == 0 && (text[i] == ' ') & (i != 4)) {
                HuSprAnmSet(resultsEternalStar2_SumStarGroupNo, i, 0, 0);
                SprAttrSet(resultsEternalStar2_SumStarGroupNo, i, 0x8000);             
             } else {
                found = 1;
                HuSprAnmSet(resultsEternalStar2_SumStarGroupNo, i, text[i] - 0x30, 0);
                SprAttrReset(resultsEternalStar2_SumStarGroupNo, i, 0x8000);
             }
        }
        HuPrcVSleep();        
    }
}

// A coin falls into the box, or flies out of it if its value in trans.z is negative.
void resultsEternalStar2_CoinMain(omObjData *obj) {
    resultsEternalStar2_CoinObj[obj->work[0]]->rot.x = sinf(obj->rot.y * (M_PI / 180.0));
    resultsEternalStar2_CoinObj[obj->work[0]]->rot.z = cosf(obj->rot.y * (M_PI / 180.0));
    obj->rot.y += obj->trans.y;
    if (obj->rot.y >= 360.0f) {
        obj->rot.y -= 360.0f;
    }
    if (obj->trans.z < 0.0f) {
        resultsEternalStar2_CoinObj[obj->work[0]]->coords.y += 10.0f;
        if (resultsEternalStar2_CoinObj[obj->work[0]]->coords.y >= 35.0f) {
            if (obj->work[2] == 1) {
                obj->trans.x -= 2.0f;
            } else if (obj->work[2] == 2) {
                obj->trans.x += 2.0f;
            }
        }
    } else {
        resultsEternalStar2_CoinObj[obj->work[0]]->coords.y -= 10.0f;
        if (obj->trans.x > resultsEternalStar2_CoinPosTbl[0].x) {
            obj->trans.x -= 2.0f;
            if (obj->trans.x < resultsEternalStar2_CoinPosTbl[0].x) {
                obj->trans.x = resultsEternalStar2_CoinPosTbl[0].x;
            }
        } else if (obj->trans.x < resultsEternalStar2_CoinPosTbl[0].x) {
            obj->trans.x += 2.0f;
            if (obj->trans.x > resultsEternalStar2_CoinPosTbl[0].x) {
                obj->trans.x = resultsEternalStar2_CoinPosTbl[0].x;
            }
        }
    }
    resultsEternalStar2_CoinObj[obj->work[0]]->coords.x = obj->trans.x;
    if (resultsEternalStar2_CoinObj[obj->work[0]]->coords.y == 100.0f && obj->trans.z <= 0.0f) {
        GwCommon.coinNum += (s32) obj->trans.z;
        if (resultsEternalStar2_CoinSoundTimer >= 3) {
            PlaySound(0x3A);
            resultsEternalStar2_CoinSoundTimer -= 3;
        } else {
            resultsEternalStar2_CoinSoundTimer += 2;
        }
    }
    if (resultsEternalStar2_CoinObj[obj->work[0]]->coords.y <= 0.0f || resultsEternalStar2_CoinObj[obj->work[0]]->coords.y >= 200.0f) {
        if (GwCommon.boardItem != 3 && obj->trans.z > 0.0f) {
            GwCommon.coinNum += (s32) obj->trans.z;
            if ((s32) GwCommon.coinNum > 99999) {
                GwCommon.coinNum = 99999;
            }
            if (resultsEternalStar2_CoinSoundTimer >= 3) {
                PlaySound(0x27);
                resultsEternalStar2_CoinSoundTimer -= 3;
            } else {
                resultsEternalStar2_CoinSoundTimer += 2;
            }
        }
        resultsEternalStar2_CoinObj[obj->work[0]]->coords.y = resultsEternalStar2_CoinPosTbl[0].y;
        omDelObj(obj);
    }
}

// Takes coins from the players and drops them. work[0]: 0-3 player, 4 more coins, 5 lost coins.
void resultsEternalStar2_CoinFlowMain(omObjData *obj) {
    omObjData *coin;
    s32 mode = obj->work[0];
    s32 num = 0;
    s32 i;

    if (obj->scale.x >= 1.0f) {
        while (1) {
            if (mode >= 4) {
                if (resultsEternalStar2_CoinTotal > 0) {
                    resultsEternalStar2_CoinTotal--;
                    num++;
                }
                if (resultsEternalStar2_CoinTotal == 0) {
                    break;
                }
            } else {
                if (!(GwPlayer[GwCommon.boardWork[mode]].flags & 1)) {
                    if (resultsEternalStar2_PlayerCoin[GwCommon.boardWork[mode]] > 0) {
                        resultsEternalStar2_PlayerCoin[GwCommon.boardWork[mode]]--;
                        GwPlayer[GwCommon.boardWork[mode]].coins--;
                        num++;
                    }
                }
                mode++;
                mode &= 3;
                for (i = 0; i < 4; i++) {
                    if (!(GwPlayer[GwCommon.boardWork[i]].flags & 1) && resultsEternalStar2_PlayerCoin[GwCommon.boardWork[i]] > 0) {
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
            coin = omAddObj(0x1000, 0, 0, -1, resultsEternalStar2_CoinMain);
            coin->rot.y = rand8();
            coin->trans.y = 20.0f;
            coin->work[2] = rand8() % 3;
            coin->work[0] = resultsEternalStar2_CoinNo;
            coin->trans.x = resultsEternalStar2_CoinPosTbl[coin->work[2]].x;
            coin->trans.z = num;
            coin->scale.z = 3.0f;
            if (obj->work[0] == 5) {
                resultsEternalStar2_CoinObj[resultsEternalStar2_CoinNo]->coords.y = 0.0f;
                coin->trans.z = -coin->trans.z;
                coin->trans.x = resultsEternalStar2_CoinPosTbl[0].x;
            }
            resultsEternalStar2_CoinNo = (resultsEternalStar2_CoinNo + 1) % 20;
        }
    } else {
        resultsEternalStar2_CoinSoundTimer += 2;
    }
    if (obj->work[0] >= 4) {
        if (resultsEternalStar2_CoinTotal == 0) {
            omDelObj(obj);
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (!(GwPlayer[GwCommon.boardWork[i]].flags & 1) && resultsEternalStar2_PlayerCoin[GwCommon.boardWork[i]] > 0) {
                break;
            }
        }
        if (i == 4) {
            omDelObj(obj);
        }
    }
}

// Shakes the box.
void resultsEternalStar2_BoxShake(omObjData *obj) {
    Object *box;
    Object *box2;
    f32 angleZ;

    box = resultsEternalStar2_BoxObj;
    box->xScale = (sinf((obj->scale.x * 0.017453292519943295)) / 3.0f) + 1.0f;
    box2 = resultsEternalStar2_BoxObj;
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
void resultsEternalStar2_BoxShakeStrong(omObjData *obj) {
    Object *box;
    Object *box2;
    f32 speed;
    f32 speed2;

    box = resultsEternalStar2_BoxObj;
    box->xScale = (sinf((obj->scale.x * 0.017453292519943295)) / 3.0f) + 1.0f;
    box2 = resultsEternalStar2_BoxObj;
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
void resultsEternalStar2_StarMain(StarMoveWork *work) {
    Object *star;
    Object *star2;
    Object *star3;
    Object *star4;
    f32 radius;
    f32 y;
    u16 stars;

    star = resultsEternalStar2_StarObj[work->starNo];
    star->coords.x = (sinf((work->angle * 0.017453292519943295)) * work->radius) + resultsEternalStar2_BoxPos.x;
    resultsEternalStar2_StarObj[work->starNo]->coords.y = work->y;
    star2 = resultsEternalStar2_StarObj[work->starNo];
    star2->coords.z = (cosf((work->angle * 0.017453292519943295)) * work->radius) + resultsEternalStar2_BoxPos.z;
    star3 = resultsEternalStar2_StarObj[work->starNo];
    star3->rot.x = sinf(((2.0f * -work->angle) * 0.017453292519943295));
    star4 = resultsEternalStar2_StarObj[work->starNo];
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
            PlaySound(0x3E);
        }
        resultsEternalStar2_StarObj[work->starNo]->coords.y = resultsEternalStar2_CoinPosTbl[0].y;
        omDelObj(work);
    }
}

void resultsEternalStar2_CoinFlowWait(s32 num) {
    if (num == 1) {
        HuPrcSleep(30);
    } else if (num == 2) {
        HuPrcSleep(60);
    } else {
        HuPrcSleep(90);
    }
}

// Item 1 adds 10 percent, item 2 is a roulette with win, nothing or loss, and item 3 is a Goomba that takes everything.
void resultsEternalStar2_BoxExec(void) {
    s32 windows[4];
    char text[24];
    omObjData *obj;
    s32 i;
    s32 j;
    s32 choice;
    s32 k;

    MBTweenMoveCreate(0, (Vec3f *) &resultsEternalStar2_BoxPos, 50, resultsEternalStar2_BoxObj);
    HuPrcSleep(60);
    resultsEternalStar2_CoinTotalFit = resultsEternalStar2_CoinTotal;
    if ((s32) (resultsEternalStar2_CoinTotal + GwCommon.coinNum) > 99999) {
        resultsEternalStar2_CoinTotalFit = 99999 - GwCommon.coinNum;
    }
    if (resultsEternalStar2_CoinTotal != 0) {
        obj = omAddObj(0x1000, 0, 0, -1, resultsEternalStar2_CoinFlowMain);
        obj->trans.x = resultsEternalStar2_CoinTotal / 60.0f;
        obj->work[0] = 0;
        obj->scale.x = 1.0f;
        resultsEternalStar2_CoinFlowWait(resultsEternalStar2_CoinTotal);
    }
    if (GwCommon.boardItem == 1 || GwCommon.boardItem == 2 || GwCommon.boardItem == 3) {
        if (GwCommon.boardItem == 1) {
            resultsEternalStar2_CoinTotal /= 10;
            if (resultsEternalStar2_CoinTotal != 0) {
                windows[0] = CreateTextWindow(40, 80, 11, 2);
                HuWinAttrChange(windows[0], 32, 32);
                HuWinScaleSet(windows[0], 1.0f, 1.0f);
                sprintf(text, "%d", resultsEternalStar2_CoinTotal);
                HuWinInsertMesSet(windows[0], text, 0);
                LoadStringIntoWindow(windows[0], (void *) 0x267, -1, -1);
                HuWinMesSpeedSet(windows[0], 0);
                while (HuWinStatGet(windows[0]) != 0) {
                    HuPrcVSleep();
                }
                HuWinKill(windows[0]);
                PlaySound(0x42);
                obj = omAddObj(0x1000, 0, 0, -1, resultsEternalStar2_BoxShake);
                obj->scale.x = 0.0f;
                obj->scale.z = 0.0f;
                HuPrcSleep(90);
                obj = omAddObj(0x1000, 0, 0, -1, resultsEternalStar2_CoinFlowMain);
                obj->trans.x = resultsEternalStar2_CoinTotal / 60.0f;
                obj->work[0] = 4;
                obj->scale.x = 1.0f;
                resultsEternalStar2_CoinFlowWait(resultsEternalStar2_CoinTotal);
            }
        } else if (GwCommon.boardItem == 2 && resultsEternalStar2_CoinTotal != 0) {
            windows[0] = CreateTextWindow(40, 80, 10, 4);
            HuWinAttrChange(windows[0], 32, 32);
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
                LoadStringIntoWindow(windows[i], (void *) resultsEternalStar2_RouletteMesTbl[i], -1, -1);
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
                    PlaySound(0x2F);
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
                PlaySound(0x29);
            }
            if (choice == 2) {
                PlaySound(0x28);
            }
            HuPrcSleep(30);
            switch (choice) {
                case 0:
                    windows[3] = CreateTextWindow(50, 60, 9, 3);
                    HuWinAttrChange(windows[3], 32, 32);
                    HuWinScaleSet(windows[3], 1.0f, 1.0f);
                    sprintf(text, "%d", resultsEternalStar2_CoinTotalFit / 2);
                    HuWinInsertMesSet(windows[3], text, 0);
                    LoadStringIntoWindow(windows[3], (void *) 0x266, -1, -1);
                    break;
                case 1:
                    windows[3] = CreateTextWindow(50, 60, 10, 2);
                    HuWinAttrChange(windows[3], 32, 32);
                    HuWinScaleSet(windows[3], 1.0f, 1.0f);
                    LoadStringIntoWindow(windows[3], (void *) 0x265, -1, -1);
                    break;
                case 2:
                    windows[3] = CreateTextWindow(55, 60, 8, 3);
                    HuWinAttrChange(windows[3], 32, 32);
                    HuWinScaleSet(windows[3], 1.0f, 1.0f);
                    sprintf(text, "%d", resultsEternalStar2_CoinTotal);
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
                resultsEternalStar2_CoinTotal = resultsEternalStar2_CoinTotalFit / 2;
                if (resultsEternalStar2_CoinTotal != 0) {
                    PlaySound(0x45);
                    obj = omAddObj(0x1000, 0, 0, -1, resultsEternalStar2_BoxShakeStrong);
                    obj->scale.x = 0.0f;
                    obj->scale.y = 0.0f;
                    obj->scale.z = 0.0f;
                    obj->work[1] = 0;
                    obj->work[0] = 0;
                    HuPrcSleep(90);
                    obj = omAddObj(0x1000, 0, 0, -1, resultsEternalStar2_CoinFlowMain);
                    obj->trans.x = resultsEternalStar2_CoinTotal / 60.0f;
                    obj->work[0] = 5;
                    obj->scale.x = 1.0f;
                    resultsEternalStar2_CoinFlowWait(resultsEternalStar2_CoinTotal);
                }
            } else if (choice == 2) {
                PlaySound(0x42);
                obj = omAddObj(0x1000, 0, 0, -1, resultsEternalStar2_BoxShakeStrong);
                obj->scale.x = 0.0f;
                obj->scale.y = 0.0f;
                obj->scale.z = 0.0f;
                obj->work[1] = 0;
                obj->work[0] = 0;
                HuPrcSleep(90);
                obj = omAddObj(0x1000, 0, 0, -1, resultsEternalStar2_CoinFlowMain);
                obj->trans.x = resultsEternalStar2_CoinTotal / 60.0f;
                obj->work[0] = 4;
                obj->scale.x = 1.0f;
                resultsEternalStar2_CoinFlowWait(resultsEternalStar2_CoinTotal);
            }
        }
    }
    HuPrcSleep(20);
    for (j = 0; j < 7; j++) {
        resultsEternalStar2_StarTrail[j] = MBTrailCreate(resultsEternalStar2_StarObj[j], 2);
    }
    for (j = 0; j < resultsEternalStar2_StarTotal; j++) {
        obj = omAddObj(0x1000, 0, 0, -1, resultsEternalStar2_StarMain);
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
        if (j + 1 == resultsEternalStar2_StarTotal) {
            HuPrcSleep(90);
        }
    }
    for (j = 0; j < 7; j++) {
        MBTrailStop(resultsEternalStar2_StarTrail[j]);
    }
    if (GwCommon.boardItem == 3) {
        MBTweenTurnCreate(0, &resultsEternalStar2_KuriboGoal, 10, resultsEternalStar2_BoxObj);
        HuPrcSleep(10);
        MBTweenMoveCreate(0, &resultsEternalStar2_KuriboGoal, 20, resultsEternalStar2_BoxObj);
        HuPrcSleep(20);
    }
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

void resultsEternalStar2_BoxCreate(void);

// Shows the ranking, on Start the details, then the box with the coins and stars.
void resultsEternalStar2_Main(void) {
    s32 i;
    s32 offset;

    SetFadeInTypeAndTime(0, 16);
    HuPrcSleep(26);
    resultsEternalStar2_FaceExec();
    HuWinDispOn(resultsEternalStar2_KeyWinNo);
    for (i = 0; i < 4; i++) {
        ((s32 *) resultsEternalStar2_StarBackup)[i] = GwPlayer[i].stars;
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
                    resultsEternalStar2_RankHide();
                    resultsEternalStar2_DetailCreate();
                    resultsEternalStar2_DetailExec();
                    resultsEternalStar2_DetailKill();
                    resultsEternalStar2_RankShow();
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
    HuWinDispOff(resultsEternalStar2_KeyWinNo);
    for (offset = 0; offset >= -320; offset -= 16) {
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            SprPosSet(resultsEternalStar2_TitleGroup, 0, resultsEternalStar2_TitlePos.x + offset, resultsEternalStar2_TitlePos.y);
            SprPosSet(resultsEternalStar2_RankGroupNo, 0, offset, 0);
            for (i = 0; i < 4; i++) {
                if (i == 0 || i == 3) {
                    resultsEternalStar2_FaceSpr[i]->x = resultsEternalStar2_FacePosTbl[i].x + offset;
                    resultsEternalStar2_FaceSpr[i]->y = resultsEternalStar2_FacePosTbl[i].y;
                } else {
                    MBSprSlotPosSet(resultsEternalStar2_FacePicSpr[i], resultsEternalStar2_FacePosTbl[i].x + offset, resultsEternalStar2_FacePosTbl[i].y);
                }
                MBSprSlotPosSet(resultsEternalStar2_FaceBackSpr[i], resultsEternalStar2_FacePosTbl[i].x + offset, resultsEternalStar2_FacePosTbl[i].y);
            }
            SprPosSet(resultsEternalStar2_StarIconGroupNo, 0, offset, 0);
            SprPosSet(resultsEternalStar2_CoinIconGroupNo, 0, offset, 0);
            for (i = 0; i < 8; i++) {
                SprPosSet(resultsEternalStar2_ValueMes[i].strGId[0], 0, resultsEternalStar2_ValuePosTbl[i].x + offset, resultsEternalStar2_ValuePosTbl[i].y);
            }
        } else {
            SprPosSet(resultsEternalStar2_TitleGroup, 0, resultsEternalStar2_TitlePos.x + offset, resultsEternalStar2_TitlePos.y);
            SprPosSet(resultsEternalStar2_RankGroupNo, 0, offset, 0);
            for (i = 0; i < 4; i++) {
                if (i == 0 || i == 3) {
                    resultsEternalStar2_FaceSpr[i]->x = resultsEternalStar2_FacePosTbl2[i].x + offset;
                    resultsEternalStar2_FaceSpr[i]->y = resultsEternalStar2_FacePosTbl2[i].y;
                } else {
                    MBSprSlotPosSet(resultsEternalStar2_FacePicSpr[i], resultsEternalStar2_FacePosTbl2[i].x + offset, resultsEternalStar2_FacePosTbl2[i].y);
                }
                MBSprSlotPosSet(resultsEternalStar2_FaceBackSpr[i], resultsEternalStar2_FacePosTbl2[i].x + offset, resultsEternalStar2_FacePosTbl2[i].y);
            }
            SprPosSet(resultsEternalStar2_CoinIconGroupNo, 0, offset, 0);
            for (i = 4; i < 8; i++) {
                SprPosSet(resultsEternalStar2_ValueMes[i].strGId[0], 0, resultsEternalStar2_ValuePosTbl2[i].x + offset, resultsEternalStar2_ValuePosTbl2[i].y);
            }
        }
        HuPrcVSleep();
    }
    resultsEternalStar2_RankKill();
    resultsEternalStar2_BoxCreate();
    MBStatusInit();
    for (i = 0; i < 4; i++) {
        MBStatusSideSet(GwCommon.boardWork[i], i + 28);
        MBStatusRankSet(GwCommon.boardWork[i], i);
    }
    for (offset = 0; offset >= -320; offset -= 16) {
        MBSprSlotPosSet((s32) resultsEternalStar2_SumIconSpr[0], offset + 370, 170);
        MBSprSlotPosSet((s32) resultsEternalStar2_SumIconSpr[1], offset + 370, 204);
        SprPosSet(resultsEternalStar2_CrossMes[0].strGId[0], 0, offset + 400, 170);
        SprPosSet(resultsEternalStar2_CrossMes[1].strGId[0], 0, offset + 400, 204);
        SprPosSet(resultsEternalStar2_SumNumGroup[0], 0, offset + 420, 170);
        SprPosSet(resultsEternalStar2_SumNumGroup[1], 0, offset + 420, 204);
        HuPrcVSleep();
        if (offset == 0) {
            for (i = 0; i < 4; i++) {
                MBStatusDispMoveSet(resultsEternalStar2_StatusMoveTbl[i]);
            }
        }
    }
    resultsEternalStar2_BoxExec();
}

// Frees everything and goes on when the fade is over.
void resultsEternalStar2_ExitMain(omObjData *obj) {
    StarBackup *backup;
    s32 i;

    if (WipeStatGet() == 0) {
        backup = resultsEternalStar2_StarBackup;
        for (i = 0; i < 4; i++) {
            GwPlayer[i].stars = backup[i].stars;
        }
        GWBoardStarNumAdd(-1, GetSumOfPlayerStars());
        for (i = 0; i < 4; i++) {
            GWBoardStarNumAdd(-1, GwCommon.boardWork[10 + i]);
        }
        GWPlayNumInc(-1);
        if (GwSystem.curBoardIndex == 7 && _CheckFlag(FLAG_ETERNAL_RESULT) == 0) {
            SetBoardFeatureFlag(FLAG_ETERNAL_RESULT);
            GwCommon.unk_46 = -1;
        } else if (_CheckFlag(FLAG_STADIUM) == 0) {
            GwCommon.unk_46 = GwPlayer[GwCommon.boardWork[0]].character;
        }
        ClearBoardFeatureFlag(FLAG_STADIUM);
        MBSaveCommonWrite();
        resultsEternalStar2_BackKill();
        resultsEternalStar2_BoxKill();
        MBSprSlotKillAll();
        MBStatusClose();
        HuWinAllKill();
        MBSprSetCloseAll();
        MBModelClose();
        omOvlReturnEx(1);
    }
}

void resultsEternalStar2_ExitWatch(omObjData* obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(0, 0x4B);
        HuAudSeqFadeOut(0x96);
        obj->func_ptr = &resultsEternalStar2_ExitMain;
    }
}

void MBSprSlotAnmSpeedSet(s32 index, f32 speed);

// Creates the boxes with the values of the players.
void resultsEternalStar2_BoxCreate(void) {
    s32 models[4] = { 0x5B, 0x59, 0x5A, 0xB };
    Object *box;
    void *data;
    s32 i;
    s32 j;

    resultsEternalStar2_NumProc[0] = omAddPrcObj(resultsEternalStar2_CoinNumProc, 0x1001, 0, 0);
    resultsEternalStar2_NumProc[1] = omAddPrcObj(resultsEternalStar2_StarNumProc, 0x1001, 0, 0);
    resultsEternalStar2_SumIconSpr[0] = MBSprSlotCreate(0xA0013, 10, 370, 170);
    resultsEternalStar2_SumIconSpr[1] = MBSprSlotCreate(0xA0014, 10, 370, 204);
    MBSprSlotAnmSpeedSet(resultsEternalStar2_SumIconSpr[0], 0);
    MBSprSlotAnmSpeedSet(resultsEternalStar2_SumIconSpr[1], 0);
    SprPosSet(resultsEternalStar2_CrossMes[0].strGId[GMesFontMesCreate(&resultsEternalStar2_CrossMes[0], "X", 0, -1, -1)], 0, 400, 170);
    SprPosSet(resultsEternalStar2_CrossMes[1].strGId[GMesFontMesCreate(&resultsEternalStar2_CrossMes[1], "X", 0, -1, -1)], 0, 400, 204);
    data = DataRead(0x7C);
    resultsEternalStar2_SumNumAnim[0] = SprAnimRead(data);
    DataClose(data);
    resultsEternalStar2_SumNumGroup[0] = SprCreate(5, 5);
    for (i = 0; i < 5; i++) {
        SprAnimSet(resultsEternalStar2_SumNumGroup[0], i, resultsEternalStar2_SumNumAnim[0], 0);
        HuSprAnmModeSet(resultsEternalStar2_SumNumGroup[0], i, 1);
        SprPrioSet(resultsEternalStar2_SumNumGroup[0], i, 10);
        SprAttrSet(resultsEternalStar2_SumNumGroup[0], i, 0x1000);
        if (i == 0) {
            SprPosSet(resultsEternalStar2_SumNumGroup[0], 0, 420, 170);
        } else {
            SprPosSet(resultsEternalStar2_SumNumGroup[0], i, i * 16, 0);
        }
    }
    resultsEternalStar2_SumNumGroup[1] = SprCreate(5, 5);
    for (i = 0; i < 5; i++) {
        SprAnimSet(resultsEternalStar2_SumNumGroup[1], i, resultsEternalStar2_SumNumAnim[0], 0);
        HuSprAnmModeSet(resultsEternalStar2_SumNumGroup[1], i, 1);
        SprPrioSet(resultsEternalStar2_SumNumGroup[1], i, 10);
        SprAttrSet(resultsEternalStar2_SumNumGroup[1], i, 0x1000);
        HuSprAnmSet(resultsEternalStar2_SumNumGroup[1], i, 0, 0);
        HuSprAnmSpeedSet(resultsEternalStar2_SumNumGroup[1], i, 0);
        if (i == 0) {
            SprPosSet(resultsEternalStar2_SumNumGroup[1], 0, 420, 204);
        } else {
            SprPosSet(resultsEternalStar2_SumNumGroup[1], i, i * 16, 0);
        }
    }
    box = MBModelCreate(models[GwCommon.boardItem], NULL);
    resultsEternalStar2_BoxObj = box;
    box->coords.x = resultsEternalStar2_BoxStartPos.x;
    box->coords.y = resultsEternalStar2_BoxStartPos.y;
    box->coords.z = resultsEternalStar2_BoxStartPos.z;
    *(f32 *)((char *)box->omObj1 + 36) = 5.0f;
    MBVecDirGet(&box->coords, gCameraList, &box->rot);
    for (j = 0; j < 20; j++) {
        if (j == 0) {
            resultsEternalStar2_CoinObj[0] = MBModelCreate(61, NULL);
        } else {
            resultsEternalStar2_CoinObj[j] = MBModelParamCreate(resultsEternalStar2_CoinObj[0]);
        }
        resultsEternalStar2_CoinObj[j]->coords.x = resultsEternalStar2_CoinPosTbl[0].x;
        resultsEternalStar2_CoinObj[j]->coords.y = resultsEternalStar2_CoinPosTbl[0].y;
        resultsEternalStar2_CoinObj[j]->coords.z = resultsEternalStar2_CoinPosTbl[0].z;
        resultsEternalStar2_CoinObj[j]->xScale = resultsEternalStar2_CoinObj[j]->yScale = resultsEternalStar2_CoinObj[j]->zScale = 0.5f;
    }
    for (j = 0; j < 7; j++) {
        if (j == 0) {
            resultsEternalStar2_StarObj[0] = MBModelCreate(64, NULL);
        } else {
            resultsEternalStar2_StarObj[j] = MBModelParamCreate(resultsEternalStar2_StarObj[0]);
        }
        resultsEternalStar2_StarObj[j]->coords.x = resultsEternalStar2_CoinPosTbl[0].x;
        resultsEternalStar2_StarObj[j]->coords.y = resultsEternalStar2_CoinPosTbl[0].y;
        resultsEternalStar2_StarObj[j]->coords.z = resultsEternalStar2_CoinPosTbl[0].z;
        resultsEternalStar2_StarObj[j]->xScale = resultsEternalStar2_StarObj[j]->yScale = resultsEternalStar2_StarObj[j]->zScale = 0.2f;
    }
}

// Frees the boxes.
void resultsEternalStar2_BoxKill(void) {
    s32 i;

    MBModelKill(resultsEternalStar2_BoxObj);

    for (i = 0; i < ARRAY_COUNT(resultsEternalStar2_CoinObj); i++) {
        MBModelKill(resultsEternalStar2_CoinObj[i]);
    }
    for (i = 0; i < ARRAY_COUNT(resultsEternalStar2_StarObj); i++) {
        MBModelKill(resultsEternalStar2_StarObj[i]);
    }
    for (i = 0; i < ARRAY_COUNT(resultsEternalStar2_NumProc); i++) {
        EndProcess(resultsEternalStar2_NumProc[i]);
    }
    for (i = 0; i < ARRAY_COUNT(resultsEternalStar2_SumNumGroup); i++) {
        SprKill(resultsEternalStar2_SumNumGroup[i]);
    }
    for (i = 0; i < ARRAY_COUNT(resultsEternalStar2_SumNumAnim); i++) {
        SprAnimKill(resultsEternalStar2_SumNumAnim[i]);
    }

    GMesKillAllSpr(resultsEternalStar2_CrossMes);
    GMesKillAllSpr(resultsEternalStar2_CrossMes2);
}

void MBBackTPLvlSet(s32);

void resultsEternalStar2_BackInit(void) {
    omCameraInit(2);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    ScissorSet(1, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
    LoadBackgroundIndex(resultsEternalStar2_BackNoTbl[GwSystem.curBoardIndex]);
    MBBackTPLvlSet(0x80);
}

void resultsEternalStar2_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
