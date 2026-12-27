// Menu between two games on Minigame Island: save, go on or return to the village. Koopa Troopa gives a hint that
// depends on how far the player is.

#include "common.h"
#include "3005B0.h"

Object *minigameIslandMenu_NokoModel = NULL;
Object *minigameIslandMenu_PlayerModel = NULL;
// 0 = save and go on, 1 = save and leave, 2 = go on, 3 = leave, -1 = cancelled.
s32 minigameIslandMenu_MenuSel = 0;
// Background for each part of the island.
s32 minigameIslandMenu_BackNoTbl[] = { 84, 85, 85, 86, 86, 86, 87, 88 };
Vec3f minigameIslandMenu_NokoPos = { -144.0f, 0.0f, 1576.0f };
Vec3f minigameIslandMenu_PlayerPos = { 144.0f, 0.0f, 1576.0f };
// Both characters look at this point.
Vec3f minigameIslandMenu_LookPos = { 0.0f, 0.0f, 2000.0f };
// Hint of Koopa Troopa for each stage of progress.
s32 minigameIslandMenu_HintMesTbl[] = { 1234, 1235, 1236, 1237, 1238, 1239, 1240, 1241, 1242, 1247, 1248, 1252 };
// Width of the hint window in characters.
u8 minigameIslandMenu_HintMesLenTbl[] = { 18, 16, 17, 14, 16, 14, 18, 18, 17, 15, 15, 13 };
s32 minigameIslandMenu_StatusWin = -1;
Unk_800429CC_MinigameIslandMenu *minigameIslandMenu_StatusSprite = NULL;

void MBSprSetInit(void);
void islandStatus_Create(void);
s32 minigameIslandMenu_ClearNumGet(void);
void minigameIslandMenu_MenuMain(void);
void minigameIslandMenu_ExitWatch(omObjData *obj);
void minigameIslandMenu_ModelInit(void);
void minigameIslandMenu_BackInit(void);
extern s32 minigameIslandMenu_MapNo;

// The flags inside SaveQuest.
extern s8 minigameIslandMenu_SaveQuestFlag[];
void MBSprSetCloseAll();
void islandStatus_Kill();
void island_OvlEnd();
void minigameIslandMenu_ModelKill();
void minigameIslandMenu_BackKill();

void SLReadIsland(u8 *arg0);

// Finds out how far the player is and starts the scene.
void minigameIslandMenu_OvlEntry(void) {
    // The part of the island that called the menu.
    minigameIslandMenu_MapNo = GwCommon.boardWork[0];
    if (island_FlagCheck(0x38) != 0) {
        // All 50 minigames cleared.
        if (minigameIslandMenu_ClearNumGet() == 0x32) {
            minigameIslandMenu_ProgressNo = 0xB;
        } else if (minigameIslandMenu_ClearNumGet() == 0x31) {
            minigameIslandMenu_ProgressNo = 0xA;
        } else {
            minigameIslandMenu_ProgressNo = 9;
        }
    } else if (island_FlagCheck(0x32) != 0) {
        minigameIslandMenu_ProgressNo = 8;
    } else if (island_FlagCheck(0x2C) != 0) {
        minigameIslandMenu_ProgressNo = 7;
    } else if (island_FlagCheck(0x26) != 0) {
        minigameIslandMenu_ProgressNo = 6;
    } else if ((island_FlagCheck(0x20) != 0) || (island_FlagCheck(0x18) != 0)) {
        minigameIslandMenu_ProgressNo = 5;
    } else if (island_FlagCheck(0x14) != 0) {
        minigameIslandMenu_ProgressNo = 4;
    } else if (island_FlagCheck(0xF) != 0) {
        minigameIslandMenu_ProgressNo = 3;
    } else if (island_FlagCheck(0xA) != 0) {
        minigameIslandMenu_ProgressNo = 2;
    } else if (island_FlagCheck(7) != 0) {
        minigameIslandMenu_ProgressNo = 1;
    } else {
        minigameIslandMenu_ProgressNo = 0;
    }
    omInitObjMan(0x32, 0xA);
    minigameIslandMenu_BackInit();
    minigameIslandMenu_ModelInit();
    HuWinInit();
    MBSprSetInit();
    islandStatus_Create();
    omAddPrcObj(minigameIslandMenu_MenuMain, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, minigameIslandMenu_ExitWatch);
    SetFadeInTypeAndTime(2, 0x10);
}

// Like island_FlagCheck, but for the game in the save memory.
s32 minigameIslandMenu_SaveFlagCheck(s32 flag) {
    return minigameIslandMenu_SaveQuestFlag[flag / 8] & (1 << (flag % 8));
}

// Shows the state of the game that would be overwritten: cleared minigames, lives and coins.
void minigameIslandMenu_SaveStatusCreate(void) {
    char clearStr[8];
    char lifeStr[8];
    char coinStr[16];
    s32 clearNum;
    s32 i;

    SLReadIsland(&minigameIslandMenu_SaveQuest);
    clearNum = 0;
    // Flags 7 to 56 are the 50 minigames.
    for (i = 7; i < 57; i++) {
        clearNum += minigameIslandMenu_SaveFlagCheck(i) != 0;
    }
    minigameIslandMenu_StatusSprite = MBCharFilmCreate(minigameIslandMenu_SaveQuest.charNo, 0);
    minigameIslandMenu_StatusSprite->unk_00 |= 2;
    minigameIslandMenu_StatusSprite->unk_08 = 0x3E;
    minigameIslandMenu_StatusSprite->unk_0A = 0x5A;
    minigameIslandMenu_StatusSprite->unk_06 = 0x10;
    minigameIslandMenu_StatusWin = CreateTextWindow(0x18, 0x34, 0x18, 5);
    HuWinData[minigameIslandMenu_StatusWin].unk_08 = 0x14;
    HuWinData[minigameIslandMenu_StatusWin].unk_2A = 0x46;
    HuWinData[minigameIslandMenu_StatusWin].unk_24 = 0x50;
    HuWinData[minigameIslandMenu_StatusWin].unk_26 = 0xA;
    HuWinBGTPLvlSet(minigameIslandMenu_StatusWin, 0x100);
    sprintf(clearStr, "%2d", clearNum);
    if (minigameIslandMenu_SaveFlagCheck(0x38) != 0) {
        HuWinInsertMesSet(minigameIslandMenu_StatusWin, "\x05", 0);
    } else {
        HuWinInsertMesSet(minigameIslandMenu_StatusWin, "\x08", 0);
    }
    HuWinInsertMesSet(minigameIslandMenu_StatusWin, clearStr, 1);
    sprintf(lifeStr, "%2d", minigameIslandMenu_SaveQuest.lifeNum);
    HuWinInsertMesSet(minigameIslandMenu_StatusWin, lifeStr, 2);
    sprintf(coinStr, "%2d", minigameIslandMenu_SaveQuest.coinNum);
    HuWinInsertMesSet(minigameIslandMenu_StatusWin, coinStr, 3);
    HuWinMesSpeedSet(minigameIslandMenu_StatusWin, 0);
    LoadStringIntoWindow(minigameIslandMenu_StatusWin, (void *) 0x4DB, 0x50, 0xA);
    while (HuWinStatGet(minigameIslandMenu_StatusWin) != 0) {
        HuPrcVSleep();
    }
}

void minigameIslandMenu_SaveStatusKill(void) {
    if (minigameIslandMenu_StatusSprite != NULL) {
        MBCharFilmKill(minigameIslandMenu_StatusSprite);
        HuWinKill(minigameIslandMenu_StatusWin);
    }
}

// Returns how many of the 50 minigames are cleared.
s32 minigameIslandMenu_ClearNumGet(void) {
    s32 i;
    s32 clearNum = 0;
    
    for (i = 7; i < 57; i++) {
        clearNum += island_FlagCheck(i) != 0;   
    }
    
    return clearNum;
}

// Writes the numbers of the new save over the old ones in the open window.
void minigameIslandMenu_SaveStatusUpdate(void) {
    char clearStr[8];
    char lifeStr[8];
    char coinStr[16];
    s32 clearNum;
    s32 i;

    if (minigameIslandMenu_StatusSprite == NULL) {
        return;
    }
    clearNum = 0;
    MBCharFilmKill(minigameIslandMenu_StatusSprite);
    minigameIslandMenu_StatusSprite = MBCharFilmCreate(GwQuest.charNo, 0);
    minigameIslandMenu_StatusSprite->unk_08 = 0x3E;
    minigameIslandMenu_StatusSprite->unk_0A = 0x5A;
    minigameIslandMenu_StatusSprite->unk_06 = 0x10;
    for (i = 7; i < 57; i++) {
        clearNum += island_FlagCheck(i) != 0;
    }
    sprintf(clearStr, "%2d", clearNum);
    if (island_FlagCheck(0x38) != 0) {
        HuWinInsertMesSet(minigameIslandMenu_StatusWin, "\x05", 0);
    } else {
        HuWinInsertMesSet(minigameIslandMenu_StatusWin, "\x08", 0);
    }
    HuWinInsertMesSet(minigameIslandMenu_StatusWin, clearStr, 1);
    sprintf(lifeStr, "%2d", GwQuest.lifeNum);
    HuWinInsertMesSet(minigameIslandMenu_StatusWin, lifeStr, 2);
    sprintf(coinStr, "%2d", GwQuest.coinNum);
    HuWinInsertMesSet(minigameIslandMenu_StatusWin, coinStr, 3);
    HuWinAttrChange(minigameIslandMenu_StatusWin, 0, 4);
    LoadStringIntoWindow(minigameIslandMenu_StatusWin, (void *) 0x4DC, 0xB8, 0xA);
    while (HuWinStatGet(minigameIslandMenu_StatusWin) != 0) {
        HuPrcVSleep();
    }
    LoadStringIntoWindow(minigameIslandMenu_StatusWin, (void *) 0x4DD, 0x72, 0x20);
    while (HuWinStatGet(minigameIslandMenu_StatusWin) != 0) {
        HuPrcVSleep();
    }
    LoadStringIntoWindow(minigameIslandMenu_StatusWin, (void *) 0x4DE, 0x76, 0x36);
    while (HuWinStatGet(minigameIslandMenu_StatusWin) != 0) {
        HuPrcVSleep();
    }
}

// Only the controller of the first player can use the window.
void minigameIslandMenu_WinPadSet(s16 win) {
    s16 padMask = 1 << GwPlayer[0].port;
    HuWinPadMaskSet(win, padMask);
}

void island_FlagSet(s32 flag);
void SLSaveIsland(void);
void sMBWinInputExec(s32 winId, s32 playerNo);
s16 GWMgBuyCheck(s16 arg0);

// The goto shows the menu again after "no".
// Process of the whole menu.
void minigameIslandMenu_MenuMain(void) {
    s16 mesWin;
    s16 menuWin;
    s32 answer;

    MBMusicFadeDown();
    HuPrcSleep(26);
    mesWin = CreateTextWindow(0x4A, 0xAA, 16, 3);
    LoadStringIntoWindow(mesWin, (void *) 0x4CF, -1, -1);
    HuWinMesSpeedSet(mesWin, 0);
    ShowTextWindow(mesWin);
    PlaySound(0x432);
    menuWin = CreateTextWindow(0x3C, 0x36, 18, 4);
    LoadStringIntoWindow(menuWin, (void *) 0x4CE, -1, -1);
    HuWinMesSpeedSet(menuWin, 0);
    while (HuWinStatGet(menuWin) != 0) {
        HuPrcVSleep();
    }
retry:
    minigameIslandMenu_WinPadSet(menuWin);
    minigameIslandMenu_MenuSel = HuWinChoiceWait(menuWin, minigameIslandMenu_MenuSel, 0);
    if (minigameIslandMenu_MenuSel != -1) {
        if (minigameIslandMenu_MenuSel < 2) {
            if (island_FlagCheck(0) != 0) {
                minigameIslandMenu_SaveStatusCreate();
                HuWinMesClear(mesWin);
                LoadStringIntoWindow(mesWin, (void *) 0x4D0, -1, -1);
                HuWinMesSpeedSet(mesWin, 0);
                while (HuWinStatGet(mesWin) != 0) {
                    HuPrcVSleep();
                }
                minigameIslandMenu_WinPadSet(mesWin);
                if (HuWinChoiceWait(mesWin, 0, 0) != 0) {
                    HuWinMesClear(mesWin);
                    LoadStringIntoWindow(mesWin, (void *) 0x4CF, -1, -1);
                    minigameIslandMenu_SaveStatusKill();
                    goto retry;
                }
            }
            HuWinMesClear(mesWin);
            island_FlagSet(0);
            ClearBoardFeatureFlag(FLAG_BOARD_SAVED);
            SLSaveIsland();
            minigameIslandMenu_SaveStatusUpdate();
            LoadStringIntoWindow(mesWin, (void *) 0x4D1, -1, -1);
            HuWinMesSpeedSet(mesWin, 0);
            sMBWinInputExec(mesWin, 0);
            minigameIslandMenu_SaveStatusKill();
        }
        HuWinKill(menuWin);
        HideTextWindow(mesWin);
        if ((minigameIslandMenu_MenuSel != 1) & (minigameIslandMenu_MenuSel != 3)) {
            mesWin = CreateTextWindow(0x32, 0x3C, minigameIslandMenu_HintMesLenTbl[minigameIslandMenu_ProgressNo], 3);
            LoadStringIntoWindow(mesWin, (void *) minigameIslandMenu_HintMesTbl[minigameIslandMenu_ProgressNo], -1, -1);
            HuWinMesSpeedSet(mesWin, 0);
            ShowTextWindow(mesWin);
            PlaySound(0x437);
            sMBWinInputExec(mesWin, 0);
            if (minigameIslandMenu_ProgressNo == 10) {
                HuWinMesClear(mesWin);
                LoadStringIntoWindow(mesWin, (void *) 0x4E1, -1, -1);
                while (HuWinStatGet(mesWin) != 0) {
                    HuPrcVSleep();
                }
                answer = HuWinChoiceWait(mesWin, 0, 1);
                HuWinMesClear(mesWin);
                if (answer == 0) {
                    LoadStringIntoWindow(mesWin, (void *) 0x4E2, -1, -1);
                } else {
                    LoadStringIntoWindow(mesWin, (void *) 0x4E3, -1, -1);
                }
                sMBWinInputExec(mesWin, 0);
            } else if (minigameIslandMenu_ProgressNo == 11) {
                if (GWMgBuyCheck(0x24) == 0) {
                    HuWinMesClear(mesWin);
                    LoadStringIntoWindow(mesWin, (void *) 0x4E5, -1, -1);
                    sMBWinInputExec(mesWin, 0);
                }
            }
            HideTextWindow(mesWin);
        }
    }
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Leaves the overlay when the fade is done. Two of the choices end the island game.
void minigameIslandMenu_ExitMain(void) {
    if (WipeStatGet() == 0) {
        minigameIslandMenu_BackKill();
        minigameIslandMenu_ModelKill();
        HuWinAllKill();
        islandStatus_Kill();
        MBSprSetCloseAll();
        if (((minigameIslandMenu_MenuSel == 1) | (minigameIslandMenu_MenuSel == 3)) != 0) {
            island_OvlEnd();
        }
        omOvlReturnEx(1);
    }
}

// Waits for the end of the menu, then fades out.
void minigameIslandMenu_ExitWatch(omObjData *obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(2, 16);
        obj->func_ptr = minigameIslandMenu_ExitMain;
    }
}

// Creates Koopa Troopa and the character of the player.
void minigameIslandMenu_ModelInit(void) {
    MBModelInit();
    minigameIslandMenu_PlayerModel = MBModelCreate(MBPlayerModelNoGet(0), NULL);
    HuVecCopyXYZ(&minigameIslandMenu_PlayerModel->coords, minigameIslandMenu_PlayerPos.x, minigameIslandMenu_PlayerPos.y, minigameIslandMenu_PlayerPos.z);
    MBVecDirGet(&minigameIslandMenu_PlayerModel->coords, &minigameIslandMenu_LookPos, &minigameIslandMenu_PlayerModel->rot);
    HuCharFaceMotionLoad(*minigameIslandMenu_PlayerModel->omObj1->model, GwQuest.charNo, 0x80);
    minigameIslandMenu_NokoModel = MBModelCreate(0x83, NULL);
    HuVecCopyXYZ(&minigameIslandMenu_NokoModel->coords, minigameIslandMenu_NokoPos.x, minigameIslandMenu_NokoPos.y, minigameIslandMenu_NokoPos.z);
    MBVecDirGet(&minigameIslandMenu_NokoModel->coords, &minigameIslandMenu_LookPos, &minigameIslandMenu_NokoModel->rot);
}

void minigameIslandMenu_ModelKill(void) {
    if (minigameIslandMenu_NokoModel != NULL) {
        MBModelKill(minigameIslandMenu_NokoModel);
    }
    if (minigameIslandMenu_PlayerModel != NULL) {
        MBModelKill(minigameIslandMenu_PlayerModel);
    }
}

void minigameIslandMenu_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
    LoadBackgroundIndex(minigameIslandMenu_BackNoTbl[minigameIslandMenu_MapNo]);
}

void minigameIslandMenu_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
