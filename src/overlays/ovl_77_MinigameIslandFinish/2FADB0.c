// The goal of Minigame Island. Toad comes on a cloud, wants a last race (Slot Car Derby), gives the presents and
// offers to save the game. Event 0: the player reaches the goal. Event 1: back from the race.

#include "common.h"
#include "2FADB0.h"

// Leaving the overlay starts the race.
s32 minigameIslandFinish_RaceF = 0;
Vec3f minigameIslandFinish_NokoStartPos = { -430.0f, 0.0f, 1400.0f };
Vec3f minigameIslandFinish_NokoPos = { -160.0f, 0.0f, 1400.0f };
Vec3f minigameIslandFinish_PlayerStartPos = { 430.0f, 0.0f, 1400.0f };
Vec3f minigameIslandFinish_PlayerPos = { 140.0f, 0.0f, 1400.0f };
// Toad and the cloud start far in the background.
Vec3f minigameIslandFinish_KinopioStartPos = { 400.0f, 0.0f, -6200.0f };
Vec3f minigameIslandFinish_KinopioFarPos = { 650.0f, 0.0f, -4400.0f };
// End point of the arc on which the cloud comes closer. Entry 3 is past its end: it is the end position of the cloud.
Vec3f minigameIslandFinish_KinopioArcPosTbl[] = { { 75.0f, 0.0f, 500.0f } };
Vec3f minigameIslandFinish_KinopioPos = { 0.0f, 0.0f, 1156.0f };
Vec3f minigameIslandFinish_CloudEndPosTbl[] = { { -1000.0f, 300.0f, 1200.0f }, { 400.0f, -200.0f, 0.0f } };
s32 minigameIslandFinish_KinopioMotTbl[] = { 2, 0x70003, 0x70004 };
s32 minigameIslandFinish_NokoMotTbl[] = { 3, 0xA0072, 0xA0073, 0xA0074 };
s32 minigameIslandFinish_MarioMotTbl[] = { 3, 0x10001, 0x10003, 0x1000F };
s32 minigameIslandFinish_LuigiMotTbl[] = { 3, 0x20001, 0x20003, 0x2000F };
s32 minigameIslandFinish_PeachMotTbl[] = { 3, 0x60001, 0x60003, 0x6000F };
s32 minigameIslandFinish_YoshiMotTbl[] = { 3, 0x30001, 0x30003, 0x3000F };
s32 minigameIslandFinish_WarioMotTbl[] = { 3, 0x40001, 0x40003, 0x4000F };
s32 minigameIslandFinish_DonkeyMotTbl[] = { 3, 0x50001, 0x50003, 0x5000F };

s32 minigameIslandFinish_PlayerMotTbl[] = {
    (s32) minigameIslandFinish_MarioMotTbl,
    (s32) minigameIslandFinish_LuigiMotTbl,
    (s32) minigameIslandFinish_PeachMotTbl,
    (s32) minigameIslandFinish_YoshiMotTbl,
    (s32) minigameIslandFinish_WarioMotTbl,
    (s32) minigameIslandFinish_DonkeyMotTbl
};

// What Koopa Troopa says to each character after the win.
s32 minigameIslandFinish_PraiseMesTbl[] = { 1183, 1184, 1185, 1186, 1187, 1188 };
u8 minigameIslandFinish_PraiseMesLenTbl[] = { 16, 17, 17, 13, 16, 15, 0, 0 };
s32 minigameIslandFinish_StatusWin = -1;
Unk_800429CC_MinigameIslandFinish *minigameIslandFinish_StatusSprite = NULL;
s32 D_800F9148_MinigameIslandFinish = 0;
s32 D_800F914C_MinigameIslandFinish = 0;
char minigameIslandFinish_NumFmt[] = "%2d";
char minigameIslandFinish_AllClearIcon[] = "\x05";
char minigameIslandFinish_NotClearIcon[] = "\x08";
Vec3f minigameIslandFinish_PresentEndPos = { 0.0f, 80.0f, 0.0f };

void MBSprSetInit();
void minigameIslandFinish_GoalMain(void);
void minigameIslandFinish_ModelInit(void);
void minigameIslandFinish_BackInit();
void minigameIslandFinish_ExitWatch(omObjData *obj);

extern s8 minigameIslandFinish_SaveQuestFlag[];
void MBSprSetCloseAll(void);
void minigameIslandFinish_BackKill(void);
void minigameIslandFinish_ModelKill(void);
void minigameIslandFinish_ExitMain(void);
s16 HuWinStrLen(u8 *);
void SLReadIsland(u8 *arg0);
s16 GWMgBuyCheck(s16);

// Sets up the scene.
void minigameIslandFinish_OvlEntry(void) {
    omInitObjMan(0x32, 0xA);
    minigameIslandFinish_BackInit();
    minigameIslandFinish_ModelInit();
    HuWinInit();
    MBSprSetInit();
    omAddPrcObj(minigameIslandFinish_GoalMain, 0x2000, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &minigameIslandFinish_ExitWatch);
    if (GwPlayer->coins_mg == 0) {
        PlayMusic(0x13);
    }
    SetFadeInTypeAndTime(2, 0x10);
}

// Returns how many of the 50 minigames are cleared.
s32 minigameIslandFinish_ClearNumGet(void) {
    s32 i;
    s32 clearNum = 0;
    
    for (i = 7; i < 57; i++) {
        clearNum += island_FlagCheck(i) != 0;   
    }
    
    return clearNum;
}

// Like island_FlagCheck, but for the game in the save memory.
s32 minigameIslandFinish_SaveFlagCheck(s32 flag) {
    return minigameIslandFinish_SaveQuestFlag[flag / 8] & (1 << (flag % 8));
}

// Shows the state of the game that would be overwritten: cleared minigames, lives and coins.
void minigameIslandFinish_SaveStatusCreate(void) {
    char clearStr[8];
    char lifeStr[8];
    char coinStr[16];
    s32 clearNum;
    s32 i;

    SLReadIsland(&minigameIslandFinish_SaveQuest);
    clearNum = 0;
    for (i = 7; i < 57; i++) {
        clearNum += minigameIslandFinish_SaveFlagCheck(i) != 0;
    }
    minigameIslandFinish_StatusSprite = MBCharFilmCreate(minigameIslandFinish_SaveQuest.charNo, 0);
    minigameIslandFinish_StatusSprite->unk_00 |= 2;
    minigameIslandFinish_StatusSprite->unk_08 = 0x3E;
    minigameIslandFinish_StatusSprite->unk_0A = 0x5A;
    minigameIslandFinish_StatusSprite->unk_06 = 0x10;
    minigameIslandFinish_StatusWin = CreateTextWindow(0x18, 0x34, 0x18, 5);
    HuWinData[minigameIslandFinish_StatusWin].unk_08 = 0x14;
    HuWinData[minigameIslandFinish_StatusWin].unk_2A = 0x46;
    HuWinData[minigameIslandFinish_StatusWin].unk_24 = 0x50;
    HuWinData[minigameIslandFinish_StatusWin].unk_26 = 0xA;
    HuWinBGTPLvlSet(minigameIslandFinish_StatusWin, 0x100);
    sprintf(clearStr, minigameIslandFinish_NumFmt, clearNum);
    if (minigameIslandFinish_SaveFlagCheck(0x38) != 0) {
        HuWinInsertMesSet(minigameIslandFinish_StatusWin, minigameIslandFinish_AllClearIcon, 0);
    } else {
        HuWinInsertMesSet(minigameIslandFinish_StatusWin, minigameIslandFinish_NotClearIcon, 0);
    }
    HuWinInsertMesSet(minigameIslandFinish_StatusWin, clearStr, 1);
    sprintf(lifeStr, minigameIslandFinish_NumFmt, minigameIslandFinish_SaveQuest.lifeNum);
    HuWinInsertMesSet(minigameIslandFinish_StatusWin, lifeStr, 2);
    sprintf(coinStr, minigameIslandFinish_NumFmt, minigameIslandFinish_SaveQuest.coinNum);
    HuWinInsertMesSet(minigameIslandFinish_StatusWin, coinStr, 3);
    HuWinMesSpeedSet(minigameIslandFinish_StatusWin, 0);
    LoadStringIntoWindow(minigameIslandFinish_StatusWin, (void *) 0x4DB, 0x50, 0xA);
    while (HuWinStatGet(minigameIslandFinish_StatusWin) != 0) {
        HuPrcVSleep();
    }
}

void minigameIslandFinish_SaveStatusKill(void) {
    if (minigameIslandFinish_StatusSprite != NULL) {
        MBCharFilmKill(minigameIslandFinish_StatusSprite);
        HuWinKill(minigameIslandFinish_StatusWin);
    }
}

// Writes the numbers of the new save over the old ones in the open window.
void minigameIslandFinish_SaveStatusUpdate(void) {
    char clearStr[8];
    char lifeStr[8];
    char coinStr[16];
    s32 clearNum;
    s32 i;

    if (minigameIslandFinish_StatusSprite == NULL) {
        return;
    }
    clearNum = 0;
    MBCharFilmKill(minigameIslandFinish_StatusSprite);
    minigameIslandFinish_StatusSprite = MBCharFilmCreate(GwPlayer[0].character, 0);
    minigameIslandFinish_StatusSprite->unk_08 = 0x3E;
    minigameIslandFinish_StatusSprite->unk_0A = 0x5A;
    minigameIslandFinish_StatusSprite->unk_06 = 0x10;
    for (i = 7; i < 57; i++) {
        clearNum += island_FlagCheck(i) != 0;
    }
    sprintf(clearStr, minigameIslandFinish_NumFmt, clearNum);
    if (island_FlagCheck(0x38) != 0) {
        HuWinInsertMesSet(minigameIslandFinish_StatusWin, minigameIslandFinish_AllClearIcon, 0);
    } else {
        HuWinInsertMesSet(minigameIslandFinish_StatusWin, minigameIslandFinish_NotClearIcon, 0);
    }
    HuWinInsertMesSet(minigameIslandFinish_StatusWin, clearStr, 1);
    sprintf(lifeStr, minigameIslandFinish_NumFmt, GwQuest.lifeNum);
    HuWinInsertMesSet(minigameIslandFinish_StatusWin, lifeStr, 2);
    sprintf(coinStr, minigameIslandFinish_NumFmt, GwQuest.coinNum);
    HuWinInsertMesSet(minigameIslandFinish_StatusWin, coinStr, 3);
    HuWinAttrChange(minigameIslandFinish_StatusWin, 0, 4);
    LoadStringIntoWindow(minigameIslandFinish_StatusWin, (void *) 0x4DC, 0xB8, 0xA);
    while (HuWinStatGet(minigameIslandFinish_StatusWin) != 0) {
        HuPrcVSleep();
    }
    LoadStringIntoWindow(minigameIslandFinish_StatusWin, (void *) 0x4DD, 0x72, 0x20);
    while (HuWinStatGet(minigameIslandFinish_StatusWin) != 0) {
        HuPrcVSleep();
    }
    LoadStringIntoWindow(minigameIslandFinish_StatusWin, (void *) 0x4DE, 0x76, 0x36);
    while (HuWinStatGet(minigameIslandFinish_StatusWin) != 0) {
        HuPrcVSleep();
    }
}

// Only the controller of the first player can use the window.
void minigameIslandFinish_WinPadSet(s16 win) {
    s16 padMask = 1 << GwPlayer[0].port;
    HuWinPadMaskSet(win, padMask);
}

// Makes big letters of the name of a minigame, one sprite group per line. Returns the number of the last line.
s16 minigameIslandFinish_MgNameCreate(s16 mgNo) {
    u8 *text = HuStrRead(mgNo + 0x325);
    u8 *start = text;
    u8 *p = text;
    s16 line;

    for (line = 0; line < 16; line++) {
        minigameIslandFinish_PresentSprGrp2[line] = minigameIslandFinish_PresentSprGrp[line] = -1;
    }
    line = 0;
    while (*p != 0) {
        // End of a line.
        if (*p == 0xA) {
            *p = 0;
            minigameIslandFinish_PresentLineNo[line] = GMesFontCreate(&minigameIslandFinish_PresentGMes, start, 0, -1, -1);
            minigameIslandFinish_PresentLineLen[line] = HuWinStrLen(start);
            line++;
            start = p + 1;
        }
        p++;
    }
    minigameIslandFinish_PresentLineNo[line] = GMesFontCreate(&minigameIslandFinish_PresentGMes, start, 0, -1, -1);
    minigameIslandFinish_PresentLineLen[line] = HuWinStrLen(start);
    HuStrFree(text);
    return line;
}

void island_FlagSet(s32 flag);
void sMBWinInputExec(s32 winId, s32 playerNo);
void island_OvlEnd(void);
void sGWMgBuySet(s16 arg0);
void SLSaveIsland(void);

// The gotos: "allClear" and "end" skip parts of the scene, "askQuit" asks again.
// Process of the whole scene.
void minigameIslandFinish_GoalMain(void) {
    s32 win;
    s32 i;
    s32 j;
    s32 k;

    HuPrcSleep(26);
    if (omovlevtno == 0) {
        GwCommon.boardWork[1] = 0;
        // Flag 6: the scene with the arrival of Toad has been shown.
        if (island_FlagCheck(6) == 0) {
            island_FlagSet(6);
            MBMotionSet(minigameIslandFinish_NokoModel, 2, 2);
            MBTweenTurnCreate(0, &minigameIslandFinish_NokoPos, 1, minigameIslandFinish_NokoModel);
            MBTweenMoveCreate(0, &minigameIslandFinish_NokoPos, 30, minigameIslandFinish_NokoModel);
            MBMotionSet(minigameIslandFinish_PlayerModel, 0, 2);
            MBTweenTurnCreate(0, &minigameIslandFinish_PlayerPos, 1, minigameIslandFinish_PlayerModel);
            MBTweenMoveCreate(0, &minigameIslandFinish_PlayerPos, 30, minigameIslandFinish_PlayerModel);
            HuPrcSleep(30);
            MBMotionShiftSetQuick(minigameIslandFinish_NokoModel, -1, 2);
            MBMotionShiftSetQuick(minigameIslandFinish_PlayerModel, -1, 2);
            win = CreateTextWindow(30, 60, 10, 2);
            LoadStringIntoWindow(win, (void *) 0x48e, -1, -1);
            HuWinMesSpeedSet(win, 0);
            ShowTextWindow(win);
            PlaySound(0x432);
            sMBWinInputExec(win, 0);
            HideTextWindow(win);
            MBTweenMoveCreate(0, &minigameIslandFinish_KinopioFarPos, 20, minigameIslandFinish_CloudModel);
            MBTweenMoveCreate(0, &minigameIslandFinish_KinopioFarPos, 20, minigameIslandFinish_KinopioModel);
            HuPrcSleep(20);
            MBTweenTurnCreate(0, &minigameIslandFinish_KinopioModel->coords, 10, minigameIslandFinish_NokoModel);
            MBTweenTurnCreate(0, &minigameIslandFinish_KinopioModel->coords, 10, minigameIslandFinish_PlayerModel);
            HuPrcSleep(10);
            win = CreateTextWindow(30, 60, 16, 2);
            LoadStringIntoWindow(win, (void *) 0x48f, -1, -1);
            HuWinMesSpeedSet(win, 0);
            ShowTextWindow(win);
            PlaySound(0x437);
            sMBWinInputExec(win, 0);
            HideTextWindow(win);
            MBTweenArcCreate(minigameIslandFinish_CloudModel, &minigameIslandFinish_KinopioArcPosTbl[0], 60, &minigameIslandFinish_KinopioArcPosTbl[3]);
            MBTweenArcCreate(minigameIslandFinish_KinopioModel, &minigameIslandFinish_KinopioArcPosTbl[0], 60, &minigameIslandFinish_KinopioArcPosTbl[3]);
            for (k = 0; k < 60; k++) {
                MBVecDirGet(&minigameIslandFinish_NokoModel->coords, &minigameIslandFinish_KinopioModel->coords, &minigameIslandFinish_NokoModel->rot);
                MBVecDirGet(&minigameIslandFinish_PlayerModel->coords, &minigameIslandFinish_KinopioModel->coords, &minigameIslandFinish_PlayerModel->rot);
                HuPrcVSleep();
            }
            MBTweenMoveCreate(0, minigameIslandFinish_CloudEndPosTbl, 24, minigameIslandFinish_CloudModel);
            MBTweenMoveCreate(0, &minigameIslandFinish_KinopioPos, 24, minigameIslandFinish_KinopioModel);
            PlaySound(0x466);
            MBModelVelYZSet(minigameIslandFinish_KinopioModel, 40.0f, -3.0f);
            MBMotionSet(minigameIslandFinish_KinopioModel, 1, 2);
            for (k = 0; k < 24; k++) {
                MBVecDirGet(&minigameIslandFinish_NokoModel->coords, &minigameIslandFinish_KinopioModel->coords, &minigameIslandFinish_NokoModel->rot);
                MBVecDirGet(&minigameIslandFinish_PlayerModel->coords, &minigameIslandFinish_KinopioModel->coords, &minigameIslandFinish_PlayerModel->rot);
                HuPrcVSleep();
            }
            MBMotionShiftSetQuick(minigameIslandFinish_KinopioModel, -1, 2);
            win = CreateTextWindow(30, 60, 12, 2);
            LoadStringIntoWindow(win, (void *) 0x490, -1, -1);
            HuWinMesSpeedSet(win, 0);
            ShowTextWindow(win);
            sMBWinInputExec(win, 0);
            HideTextWindow(win);
            MBTweenTurnCreate(0, &minigameIslandFinish_PlayerModel->coords, 10, minigameIslandFinish_KinopioModel);
            HuPrcSleep(10);
            MBMotionSet(minigameIslandFinish_KinopioModel, 0, 0);
            MBModelVelYZSet(minigameIslandFinish_KinopioModel, 40.0f, -5.0f);
            MBModelJumpWait(minigameIslandFinish_KinopioModel);
            MBMotionSet(minigameIslandFinish_KinopioModel, -1, 2);
            win = CreateTextWindow(80, 60, 15, 3);
            LoadStringIntoWindow(win, (void *) 0x491, -1, -1);
            HuWinMesSpeedSet(win, 0);
            ShowTextWindow(win);
            sMBWinInputExec(win, 0);
            PlaySound(0x465);
            HuWinMesClear(win);
            LoadStringIntoWindow(win, (void *) 0x492, -1, -1);
            HuWinMesSpeedSet(win, 0);
            sMBWinInputExec(win, 0);
            HideTextWindow(win);
            minigameIslandFinish_RaceF = 1;
            goto end;
        }
        // All 50 minigames cleared: the second present, minigame 0x24.
        if (GWMgBuyCheck(0x24) == 0 && minigameIslandFinish_ClearNumGet() == 50) {
            win = CreateTextWindow(80, 60, 15, 3);
            HuWinInsertMesSet(win, (void *) mbCharNameMesTbl[GwPlayer[0].character], 0);
            LoadStringIntoWindow(win, (void *) 0x4a5, -1, -1);
            HuWinMesSpeedSet(win, 0);
            ShowTextWindow(win);
            PlaySound(0x465);
            sMBWinInputExec(win, 0);
            HideTextWindow(win);
            HuPrcVSleep();
            island_OvlEnd();
            goto allClear;
        }
    // The player has won the race.
    } else if (GwPlayer[0].coins_mg != 0) {
        island_OvlEnd();
        PlayMusic(63);
        HuPrcSleep(57);
        HuCharFaceMotionLink(*minigameIslandFinish_PlayerModel->omObj1->model, GwPlayer[0].character, 0x81);
        MBVecDirGet(&minigameIslandFinish_PlayerModel->coords, gCameraList, &minigameIslandFinish_PlayerModel->rot);
        MBMotionShiftSetQuick(minigameIslandFinish_PlayerModel, 2, 0);
        CharFXPlay(0x458, GwPlayer[0].character);
        HuPrcSleep(88);
        PlayMusic(64);
        MBMotionSet(minigameIslandFinish_KinopioModel, 0, 0);
        PlaySound(0x465);
        MBModelVelYZSet(minigameIslandFinish_KinopioModel, 40.0f, -5.0f);
        MBModelJumpWait(minigameIslandFinish_KinopioModel);
        MBMotionSet(minigameIslandFinish_KinopioModel, -1, 2);
        win = CreateTextWindow(80, 60, 17, 3);
        LoadStringIntoWindow(win, (void *) 0x493, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        MBMotionShiftSetQuick(minigameIslandFinish_PlayerModel, -1, 2);
        HuCharFaceMotionLink(*minigameIslandFinish_PlayerModel->omObj1->model, GwPlayer[0].character, 0x80);
        sMBWinInputExec(win, 0);
        HideTextWindow(win);
        MBTweenTurnCreate(0, &minigameIslandFinish_PlayerModel->coords, 10, minigameIslandFinish_NokoModel);
        HuPrcSleep(10);
        win = CreateTextWindow(30, 60, minigameIslandFinish_PraiseMesLenTbl[GwPlayer[0].character], 3);
        LoadStringIntoWindow(win, (void *) minigameIslandFinish_PraiseMesTbl[GwPlayer[0].character], -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x432);
        MBTweenTurnCreate(0, &minigameIslandFinish_NokoModel->coords, 10, minigameIslandFinish_PlayerModel);
        sMBWinInputExec(win, 0);
        HideTextWindow(win);
        island_FlagSet(0x38);
        // First win: Koopa Troopa gives the first present, minigame 0x1B.
        if (_CheckFlag(FLAG_ISLAND_CLEARED) == 0) {
            SetBoardFeatureFlag(FLAG_ISLAND_CLEARED);
            sGWMgBuySet(0x1B);
            win = CreateTextWindow(30, 60, 13, 3);
            LoadStringIntoWindow(win, (void *) 0x494, -1, -1);
            HuWinMesSpeedSet(win, 0);
            ShowTextWindow(win);
            PlaySound(0x437);
            sMBWinInputExec(win, 0);
            HideTextWindow(win);
            HuPrcVSleep();
            {
                Vec3f pos;
                Vec2f screen;
                Vec3f end = minigameIslandFinish_PresentEndPos;
                s16 lines;
                f32 scale;

                lines = minigameIslandFinish_MgNameCreate(0x1B);
                SprPosSet(minigameIslandFinish_PresentSprGrp[0], 0, 80, 120);
                minigameIslandFinish_PresentModel = MBModelCreate(0x85, NULL);
                HuVecCopyXYZ(&minigameIslandFinish_PresentModel->coords, minigameIslandFinish_NokoModel->coords.x + 20.0f + 20.0f, minigameIslandFinish_NokoModel->coords.y + 150.0f, minigameIslandFinish_NokoModel->coords.z);
                HuVecCopyXYZ(&minigameIslandFinish_PresentModel->rot, 0.0f, 0.0f, -1.0f);
                Hu3DModelAttrChange(*minigameIslandFinish_PresentModel->omObj1->model, 4, 4);
                PlaySound(0x11);
                for (scale = 0.0f; scale < 1.0f; scale += 0.1f) {
                    HuVecCopyXYZ(&minigameIslandFinish_PresentModel->xScale, scale / 2.0f, scale / 2.0f, scale / 2.0f);
                    HuVecCopyXYZ(&pos, minigameIslandFinish_PresentModel->coords.x, minigameIslandFinish_PresentModel->coords.y, minigameIslandFinish_PresentModel->coords.z);
                    MBCamera3Dto2D(&pos, &screen);
                    for (i = 0; i < lines + 1; i++) {
                        SprPosSet(minigameIslandFinish_PresentSprGrp[minigameIslandFinish_PresentLineNo[i]], 0, screen.x, (i * 16 - lines * 8) * scale + screen.y);
                        for (j = 0; j < minigameIslandFinish_PresentLineLen[i]; j++) {
                            SprScaleSet(minigameIslandFinish_PresentSprGrp[minigameIslandFinish_PresentLineNo[i]], j + 1, scale, scale);
                        }
                    }
                    minigameIslandFinish_PresentModel->coords.y += 5.0f;
                    HuPrcVSleep();
                    Hu3DModelAttrChange(*minigameIslandFinish_PresentModel->omObj1->model, 4, 0);
                }
                scale = 1.0f;
                HuVecCopyXYZ(&minigameIslandFinish_PresentModel->xScale, scale / 2.0f, scale / 2.0f, scale / 2.0f);
                HuVecCopyXYZ(&pos, minigameIslandFinish_PresentModel->coords.x, minigameIslandFinish_PresentModel->coords.y, minigameIslandFinish_PresentModel->coords.z);
                MBCamera3Dto2D(&pos, &screen);
                for (i = 0; i < lines + 1; i++) {
                    SprPosSet(minigameIslandFinish_PresentSprGrp[minigameIslandFinish_PresentLineNo[i]], 0, screen.x, (i * 16 - lines * 8) * scale + screen.y);
                    for (j = 0; j < minigameIslandFinish_PresentLineLen[i]; j++) {
                        SprScaleSet(minigameIslandFinish_PresentSprGrp[minigameIslandFinish_PresentLineNo[i]], j + 1, scale, scale);
                    }
                }
                HuPrcSleep(20);
                HuVecCopyXYZ(&pos, minigameIslandFinish_PlayerModel->coords.x, minigameIslandFinish_PlayerModel->coords.y + 200.0f, minigameIslandFinish_PlayerModel->coords.z);
                MBTweenArcCreate(minigameIslandFinish_PresentModel, &pos, 30, &end);
                for (j = 0; j < 31; j++) {
                    HuVecCopyXYZ(&pos, minigameIslandFinish_PresentModel->coords.x, minigameIslandFinish_PresentModel->coords.y, minigameIslandFinish_PresentModel->coords.z);
                    MBCamera3Dto2D(&pos, &screen);
                    for (i = 0; i < lines + 1; i++) {
                        SprPosSet(minigameIslandFinish_PresentSprGrp[minigameIslandFinish_PresentLineNo[i]], 0, screen.x, (i * 16 - lines * 8) * scale + screen.y);
                    }
                    HuPrcVSleep();
                }
                HuPrcSleep(20);
                for (; scale > 0.1f; scale -= 0.1f) {
                    HuVecCopyXYZ(&minigameIslandFinish_PresentModel->xScale, scale / 2.0f, scale / 2.0f, scale / 2.0f);
                    HuVecCopyXYZ(&pos, minigameIslandFinish_PresentModel->coords.x, minigameIslandFinish_PresentModel->coords.y, minigameIslandFinish_PresentModel->coords.z);
                    MBCamera3Dto2D(&pos, &screen);
                    for (i = 0; i < lines + 1; i++) {
                        SprPosSet(minigameIslandFinish_PresentSprGrp[minigameIslandFinish_PresentLineNo[i]], 0, screen.x, (i * 16 - lines * 8) * scale + screen.y);
                        for (j = 0; j < minigameIslandFinish_PresentLineLen[i]; j++) {
                            SprScaleSet(minigameIslandFinish_PresentSprGrp[minigameIslandFinish_PresentLineNo[i]], j + 1, scale, scale);
                        }
                    }
                    minigameIslandFinish_PresentModel->coords.y -= 5.0f;
                    HuPrcVSleep();
                }
                GMesKillAllSpr(&minigameIslandFinish_PresentGMes);
                MBModelKill(minigameIslandFinish_PresentModel);
                MBPlayerVibrateSet(0, 2);
                HuPrcVSleep();
            }
            win = CreateTextWindow(30, 60, 12, 3);
            LoadStringIntoWindow(win, (void *) 0x495, -1, -1);
            HuWinMesSpeedSet(win, 0);
            ShowTextWindow(win);
            PlaySound(0x437);
            sMBWinInputExec(win, 0);
            HideTextWindow(win);
        }
        win = CreateTextWindow(30, 60, 16, 3);
        HuWinInsertMesSet(win, (void *) mbCharNameMesTbl[GwPlayer[0].character], 0);
        LoadStringIntoWindow(win, (void *) 0x496, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x437);
        sMBWinInputExec(win, 0);
        HideTextWindow(win);
        MBMotionSet(minigameIslandFinish_KinopioModel, 0, 0);
        PlaySound(0x465);
        MBModelVelYZSet(minigameIslandFinish_KinopioModel, 40.0f, -5.0f);
        MBModelJumpWait(minigameIslandFinish_KinopioModel);
        MBMotionSet(minigameIslandFinish_KinopioModel, -1, 2);
        MBTweenTurnCreate(0, &minigameIslandFinish_KinopioModel->coords, 10, minigameIslandFinish_PlayerModel);
        HuPrcSleep(10);
        if (GWMgBuyCheck(0x24) == 0 && minigameIslandFinish_ClearNumGet() == 50) {
            win = CreateTextWindow(80, 60, 10, 3);
            HuWinInsertMesSet(win, (void *) mbCharNameMesTbl[GwPlayer[0].character], 0);
            LoadStringIntoWindow(win, (void *) 0x4a7, -1, -1);
            HuWinMesSpeedSet(win, 0);
            ShowTextWindow(win);
            sMBWinInputExec(win, 0);
            HideTextWindow(win);
            HuPrcVSleep();
        allClear:
            sGWMgBuySet(0x24);
            {
                Vec3f pos;
                Vec2f screen;
                Vec3f end = minigameIslandFinish_PresentEndPos;
                s16 lines;
                f32 scale;

                lines = minigameIslandFinish_MgNameCreate(0x24);
                SprPosSet(minigameIslandFinish_PresentSprGrp[0], 0, 80, 120);
                minigameIslandFinish_PresentModel = MBModelCreate(0x85, NULL);
                HuVecCopyXYZ(&minigameIslandFinish_PresentModel->coords, minigameIslandFinish_KinopioModel->coords.x + 20.0f, minigameIslandFinish_KinopioModel->coords.y + 150.0f, minigameIslandFinish_KinopioModel->coords.z);
                HuVecCopyXYZ(&minigameIslandFinish_PresentModel->rot, 0.0f, 0.0f, -1.0f);
                Hu3DModelAttrChange(*minigameIslandFinish_PresentModel->omObj1->model, 4, 4);
                PlaySound(0x11);
                for (scale = 0.0f; scale < 1.0f; scale += 0.1f) {
                    HuVecCopyXYZ(&minigameIslandFinish_PresentModel->xScale, scale / 2.0f, scale / 2.0f, scale / 2.0f);
                    HuVecCopyXYZ(&pos, minigameIslandFinish_PresentModel->coords.x, minigameIslandFinish_PresentModel->coords.y, minigameIslandFinish_PresentModel->coords.z);
                    MBCamera3Dto2D(&pos, &screen);
                    for (i = 0; i < lines + 1; i++) {
                        SprPosSet(minigameIslandFinish_PresentSprGrp[minigameIslandFinish_PresentLineNo[i]], 0, screen.x, (i * 16 - lines * 8) * scale + screen.y);
                        for (j = 0; j < minigameIslandFinish_PresentLineLen[i]; j++) {
                            SprScaleSet(minigameIslandFinish_PresentSprGrp[minigameIslandFinish_PresentLineNo[i]], j + 1, scale, scale);
                        }
                    }
                    minigameIslandFinish_PresentModel->coords.y += 5.0f;
                    HuPrcVSleep();
                    Hu3DModelAttrChange(*minigameIslandFinish_PresentModel->omObj1->model, 4, 0);
                }
                scale = 1.0f;
                HuVecCopyXYZ(&minigameIslandFinish_PresentModel->xScale, scale / 2.0f, scale / 2.0f, scale / 2.0f);
                HuVecCopyXYZ(&pos, minigameIslandFinish_PresentModel->coords.x, minigameIslandFinish_PresentModel->coords.y, minigameIslandFinish_PresentModel->coords.z);
                MBCamera3Dto2D(&pos, &screen);
                for (i = 0; i < lines + 1; i++) {
                    SprPosSet(minigameIslandFinish_PresentSprGrp[minigameIslandFinish_PresentLineNo[i]], 0, screen.x, (i * 16 - lines * 8) * scale + screen.y);
                    for (j = 0; j < minigameIslandFinish_PresentLineLen[i]; j++) {
                        SprScaleSet(minigameIslandFinish_PresentSprGrp[minigameIslandFinish_PresentLineNo[i]], j + 1, scale, scale);
                    }
                }
                HuPrcSleep(20);
                HuVecCopyXYZ(&pos, minigameIslandFinish_PlayerModel->coords.x, minigameIslandFinish_PlayerModel->coords.y + 200.0f, minigameIslandFinish_PlayerModel->coords.z);
                MBTweenArcCreate(minigameIslandFinish_PresentModel, &pos, 30, &end);
                for (j = 0; j < 31; j++) {
                    HuVecCopyXYZ(&pos, minigameIslandFinish_PresentModel->coords.x, minigameIslandFinish_PresentModel->coords.y, minigameIslandFinish_PresentModel->coords.z);
                    MBCamera3Dto2D(&pos, &screen);
                    for (i = 0; i < lines + 1; i++) {
                        SprPosSet(minigameIslandFinish_PresentSprGrp[minigameIslandFinish_PresentLineNo[i]], 0, screen.x, (i * 16 - lines * 8) * scale + screen.y);
                    }
                    HuPrcVSleep();
                }
                HuPrcSleep(20);
                for (; scale > 0.1f; scale -= 0.1f) {
                    HuVecCopyXYZ(&minigameIslandFinish_PresentModel->xScale, scale / 2.0f, scale / 2.0f, scale / 2.0f);
                    HuVecCopyXYZ(&pos, minigameIslandFinish_PresentModel->coords.x, minigameIslandFinish_PresentModel->coords.y, minigameIslandFinish_PresentModel->coords.z);
                    MBCamera3Dto2D(&pos, &screen);
                    for (i = 0; i < lines + 1; i++) {
                        SprPosSet(minigameIslandFinish_PresentSprGrp[minigameIslandFinish_PresentLineNo[i]], 0, screen.x, (i * 16 - lines * 8) * scale + screen.y);
                        for (j = 0; j < minigameIslandFinish_PresentLineLen[i]; j++) {
                            SprScaleSet(minigameIslandFinish_PresentSprGrp[minigameIslandFinish_PresentLineNo[i]], j + 1, scale, scale);
                        }
                    }
                    minigameIslandFinish_PresentModel->coords.y -= 5.0f;
                    HuPrcVSleep();
                }
                GMesKillAllSpr(&minigameIslandFinish_PresentGMes);
                MBModelKill(minigameIslandFinish_PresentModel);
                MBPlayerVibrateSet(0, 2);
                HuPrcVSleep();
            }
            win = CreateTextWindow(80, 60, 15, 3);
            LoadStringIntoWindow(win, (void *) 0x4a6, -1, -1);
            HuWinMesSpeedSet(win, 0);
            ShowTextWindow(win);
            sMBWinInputExec(win, 0);
            HideTextWindow(win);
        }
    askQuit:
        win = CreateTextWindow(80, 60, 13, 3);
        LoadStringIntoWindow(win, (void *) 0x497, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        minigameIslandFinish_WinPadSet(win);
        k = HuWinChoiceWait(win, 0, 1);
        HideTextWindow(win);
        if (k == 0) {
            if (island_FlagCheck(0) != 0) {
                minigameIslandFinish_SaveStatusCreate();
                win = CreateTextWindow(80, 170, 14, 3);
                LoadStringIntoWindow(win, (void *) 0x498, -1, -1);
                HuWinMesSpeedSet(win, 0);
                ShowTextWindow(win);
                minigameIslandFinish_WinPadSet(win);
                k = HuWinChoiceWait(win, 0, 0);
                HideTextWindow(win);
                if (k != 0) {
                    minigameIslandFinish_SaveStatusKill();
                    goto askQuit;
                }
            }
            island_FlagSet(0);
            ClearBoardFeatureFlag(FLAG_BOARD_SAVED);
            ClearBoardFeatureFlag(FLAG_ISLAND_GOAL);
            SLSaveIsland();
            minigameIslandFinish_SaveStatusUpdate();
            if (minigameIslandFinish_StatusSprite == NULL) {
                win = CreateTextWindow(100, 80, 9, 1);
            } else {
                win = CreateTextWindow(100, 170, 9, 1);
            }
            LoadStringIntoWindow(win, (void *) 0x499, -1, -1);
            HuWinMesSpeedSet(win, 0);
            ShowTextWindow(win);
            sMBWinInputExec(win, 0);
            minigameIslandFinish_SaveStatusKill();
            HideTextWindow(win);
        }
        win = CreateTextWindow(80, 60, 15, 2);
        LoadStringIntoWindow(win, (void *) 0x49a, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, 0);
        HideTextWindow(win);
        goto end;
    } else {
        GwCommon.boardWork[1]++;
        win = CreateTextWindow(80, 60, 16, 2);
        LoadStringIntoWindow(win, (void *) 0x49b, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x465);
        sMBWinInputExec(win, 0);
        HideTextWindow(win);
    }
    win = CreateTextWindow(80, 60, 14, 2);
    LoadStringIntoWindow(win, (void *) 0x49c, -1, -1);
    HuWinMesSpeedSet(win, 0);
    ShowTextWindow(win);
    minigameIslandFinish_WinPadSet(win);
    k = HuWinChoiceWait(win, 0, 1);
    HideTextWindow(win);
    if (k == 0) {
        win = CreateTextWindow(90, 60, 11, 3);
        LoadStringIntoWindow(win, (void *) 0x49d, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        PlaySound(0x468);
        sMBWinInputExec(win, 0);
        HideTextWindow(win);
        minigameIslandFinish_RaceF = 1;
    } else {
        win = CreateTextWindow(80, 60, 11, 1);
        LoadStringIntoWindow(win, (void *) 0x49e, -1, -1);
        HuWinMesSpeedSet(win, 0);
        ShowTextWindow(win);
        sMBWinInputExec(win, 0);
        HideTextWindow(win);
    }
end:
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Leaves the overlay when the fade is done, to the race if there is one.
void minigameIslandFinish_ExitMain(void) {
    if (WipeStatGet() == 0) {
        minigameIslandFinish_BackKill();
        minigameIslandFinish_ModelKill();
        HuWinAllKill();
        MBSprSetCloseAll();
        if (minigameIslandFinish_RaceF != 0) {
            SetBoardFeatureFlag(FLAG_ISLAND_GOAL);
            // Slot Car Derby. The minigame instructions (overlay 0x6F) start it.
            GWMgNoSet(0x25);
            omOvlCallEx(0x6F, 0, 0x94);
            omOvlHisChg(1, 0x77, 1, 0x92);
            return;
        }
        ClearBoardFeatureFlag(FLAG_ISLAND_GOAL);
        omOvlReturnEx(1);
    }
}

// Waits for the end of the scene, then fades out.
void minigameIslandFinish_ExitWatch(omObjData *obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(2, 16);
        HuAudSeqFadeOut(32);
        obj->func_ptr = minigameIslandFinish_ExitMain;
    }
}

// Creates the characters. After the first visit they stand in their places from the start.
void minigameIslandFinish_ModelInit(void) {
    MBModelInit();
    minigameIslandFinish_NokoModel = MBModelCreate(0x83, minigameIslandFinish_NokoMotTbl);
    minigameIslandFinish_PlayerModel = MBModelCreate(MBPlayerModelNoGet(0), (void *) minigameIslandFinish_PlayerMotTbl[GwPlayer[0].character]);
    HuCharFaceMotionLoad(*minigameIslandFinish_PlayerModel->omObj1->model, GwPlayer[0].character, 0x80);
    minigameIslandFinish_KinopioModel = MBModelCreate(7, minigameIslandFinish_KinopioMotTbl);
    minigameIslandFinish_CloudModel = MBModelCreate(0x12, NULL);
    HuVecCopyXYZ(&minigameIslandFinish_CloudModel->coords, minigameIslandFinish_KinopioStartPos.x, minigameIslandFinish_KinopioStartPos.y, minigameIslandFinish_KinopioStartPos.z);
    if (omovlevtno == 0 && island_FlagCheck(6) == 0) {
        HuVecCopyXYZ(&minigameIslandFinish_KinopioModel->coords, minigameIslandFinish_KinopioStartPos.x, minigameIslandFinish_KinopioStartPos.y, minigameIslandFinish_KinopioStartPos.z);
        HuVecCopyXYZ(&minigameIslandFinish_NokoModel->coords, minigameIslandFinish_NokoStartPos.x, minigameIslandFinish_NokoStartPos.y, minigameIslandFinish_NokoStartPos.z);
        HuVecCopyXYZ(&minigameIslandFinish_PlayerModel->coords, minigameIslandFinish_PlayerStartPos.x, minigameIslandFinish_PlayerStartPos.y, minigameIslandFinish_PlayerStartPos.z);
    } else {
        HuVecCopyXYZ(&minigameIslandFinish_KinopioModel->coords, minigameIslandFinish_KinopioPos.x, minigameIslandFinish_KinopioPos.y, minigameIslandFinish_KinopioPos.z);
        HuVecCopyXYZ(&minigameIslandFinish_NokoModel->coords, minigameIslandFinish_NokoPos.x, minigameIslandFinish_NokoPos.y, minigameIslandFinish_NokoPos.z);
        HuVecCopyXYZ(&minigameIslandFinish_PlayerModel->coords, minigameIslandFinish_PlayerPos.x, minigameIslandFinish_PlayerPos.y, minigameIslandFinish_PlayerPos.z);
        MBVecDirGet(&minigameIslandFinish_NokoModel->coords, &minigameIslandFinish_KinopioModel->coords, &minigameIslandFinish_NokoModel->rot);
        MBVecDirGet(&minigameIslandFinish_KinopioModel->coords, &minigameIslandFinish_PlayerModel->coords, &minigameIslandFinish_KinopioModel->rot);
        MBVecDirGet(&minigameIslandFinish_PlayerModel->coords, &minigameIslandFinish_KinopioModel->coords, &minigameIslandFinish_PlayerModel->rot);
    }
}

void minigameIslandFinish_ModelKill(void) {
    MBModelKill(minigameIslandFinish_NokoModel);
    MBModelKill(minigameIslandFinish_PlayerModel);
    MBModelKill(minigameIslandFinish_KinopioModel);
    MBModelKill(minigameIslandFinish_CloudModel);
}

void minigameIslandFinish_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
    LoadBackgroundIndex(0x59);
}

void minigameIslandFinish_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
