// Scene before the last five turns: Koopa Troopa tells the places and guesses who will win.

#include "common.h"
#include "2592A0.h"

void last5Turns_MainProc(void);
void last5Turns_KoopaTroopaCreate(void);
void last5Turns_ExitCheck(omObjData *obj);

void last5Turns_BackCreate(void);

void last5Turns_KoopaTroopaKill();
void last5Turns_BackKill();

s32 last5Turns_BackNoTbl[] = { 2, 9, 20, 29, 41, 49, 58, 71 };
Vec3f last5Turns_StartPos = { 500.0f, 0.0f, 2050.0f };
Vec3f last5Turns_CenterPos = { 0.0f, 0.0f, 1475.0f };
Vec3f last5Turns_SidePos = { -125.0f, 0.0f, 1275.0f };
s32 last5Turns_MotTbl[] = { 3, 0xA0072, 0xA0073, 0xA0074 };
char *last5Turns_RankNameTbl[] = { "1st\x0E", "2nd\x0E", "3rd\x0E", "Last\x0E" };
s32 last5Turns_StatusMoveInTbl[] = { 14, 15, 16, 17 };
s32 last5Turns_StatusMoveOutTbl[] = { 18, 19, 20, 21 };

// Start of the overlay: picture of the board, Koopa Troopa, status boxes and the process.
void last5Turns_ObjectSetup(void) {
    last5Turns_BoardNo = GwSystem.curBoardIndex;
    omInitObjMan(50, 10);
    last5Turns_BackCreate();
    last5Turns_KoopaTroopaCreate();
    MBStatusInit();
    MBStatusSideSet(0, 0x1C);
    MBStatusSideSet(1, 0x1C);
    MBStatusSideSet(2, 0x1C);
    MBStatusSideSet(3, 0x1C);
    HuWinInit();
    omAddPrcObj(last5Turns_MainProc, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, last5Turns_ExitCheck);
    PlayMusic(0x13);
    SetFadeInTypeAndTime(1, 16);
}

// The whole scene: Koopa Troopa walks in, reads out the places, guesses a winner and walks off.
void last5Turns_MainProc(void) {
    s32 score[4];
    s32 rank[4];
    s32 order[4];
    s16 win;
    s32 guessNo;
    s32 count;
    s32 i;
    s32 j;
    u8 pick;

    HuPrcSleep(51);
    MBMotionSet(last5Turns_KoopaTroopaObj, 2, 2);
    MBTweenTurnCreate(0, &last5Turns_CenterPos, 1, last5Turns_KoopaTroopaObj);
    MBTweenMoveCreate(0, &last5Turns_CenterPos, 15, last5Turns_KoopaTroopaObj);
    HuPrcSleep(10);
    HuPrcSleep(5);
    MBTweenTurnCreate(0, Hu3DCameraCur, 10, last5Turns_KoopaTroopaObj);
    MBMotionShiftSetQuick(last5Turns_KoopaTroopaObj, 0, 2);
    HuPrcSleep(10);
    win = CreateTextWindow(80, 60, 17, 2);
    LoadStringIntoWindow(win, NULL, -1, -1);
    HuWinMesSpeedSet(win, 0);
    ShowTextWindow(win);
    PlaySound(0x432);
    WaitForTextConfirmation(win);
    HideTextWindow(win);
    MBMotionShiftSetQuick(last5Turns_KoopaTroopaObj, 1, 2);
    MBTweenTurnCreate(0, &last5Turns_SidePos, 20, last5Turns_KoopaTroopaObj);
    HuPrcSleep(20);
    MBTweenMoveCreate(0, &last5Turns_SidePos, 20, last5Turns_KoopaTroopaObj);
    for (i = 0; i < 20; i++) {
        HuPrcVSleep();
    }
    MBTweenTurnCreate(0, Hu3DCameraCur, 20, last5Turns_KoopaTroopaObj);
    HuPrcSleep(20);
    MBMotionShiftSetQuick(last5Turns_KoopaTroopaObj, 0, 2);
    for (i = 0; i < 4; i++) {
        score[i] = GwPlayer[i].stars * 1000 + GwPlayer[i].coins;
    }
    for (i = 0; i < 4; i++) {
        order[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0, count = 0; j < 4; j++) {
            if (i != j && score[i] < score[j]) {
                count++;
            }
        }
        rank[i] = count;
        for (j = 0; j < 4; j++) {
            if (order[count + j] == -1) {
                order[count + j] = i;
                break;
            }
        }
    }
    win = CreateTextWindow(30, 40, 13, 4);
    LoadStringIntoWindow(win, (void *) 7, -1, -1);
    HuWinMesSpeedSet(win, 0);
    ShowTextWindow(win);
    PlaySound(0x432);
    WaitForTextConfirmation(win);
    HuWinMesClear(win);
    for (i = 0; i < 4; i++) {
        HuWinInsertMesSet(win, (void *) mbCharNameMes2Tbl[GwPlayer[order[i]].character], i);
        MBStatusSideSet(order[i], i + 28);
    }
    for (i = 0; i < 4; i++) {
        HuWinInsertMesSet(win, last5Turns_RankNameTbl[rank[order[i]]], i + 4);
    }
    pick = rand8() % 7;
    switch (pick) {
        case 1:
        case 2:
            guessNo = order[1];
            break;
        case 3:
        case 4:
            guessNo = order[2];
            break;
        case 5:
        case 6:
            guessNo = order[3];
            break;
        case 0:
        default:
            guessNo = order[0];
            break;
    }
    HuWinInsertMesSet(win, (void *) mbCharNameMes2Tbl[GwPlayer[guessNo].character], 8);
    for (i = 0; i < 4; i++) {
        MBStatusDispMoveSet(last5Turns_StatusMoveInTbl[order[i]]);
        HuWinInsertMesSet(win, (void *) mbCharNameMes2Tbl[GwPlayer[order[i]].character], 0);
        HuWinInsertMesSet(win, last5Turns_RankNameTbl[rank[order[i]]], 2);
        switch (rank[order[i]]) {
            case 0:
                HuWinInsertMesSet(win, "\007", 1);
                break;
            case 1:
            case 2:
                HuWinInsertMesSet(win, "\010", 1);
                break;
            case 3:
                HuWinInsertMesSet(win, "\004", 1);
                break;
        }
        LoadStringIntoWindow(win, (void *) 8, 4, i * 14 + 4);
        HuWinMesSpeedSet(win, 0);
        HuPrcSleep(20);
        if (i == 3) {
            HuPrcSleep(10);
        }
        WaitForTextConfirmation(win);
    }
    HuWinMesClear(win);
    LoadStringIntoWindow(win, (void *) 5, -1, -1);
    HuWinMesSpeedSet(win, 0);
    WaitForTextConfirmation(win);
    for (i = 0; i < 4; i++) {
        if (i != guessNo) {
            MBStatusDispMoveSet(last5Turns_StatusMoveOutTbl[i]);
        }
    }
    LoadStringIntoWindow(win, (void *) 6, 4, 18);
    HuWinMesSpeedSet(win, 0);
    WaitForTextConfirmation(win);
    HideTextWindow(win);
    MBStatusDispMoveSet(last5Turns_StatusMoveOutTbl[guessNo]);
    MBMotionShiftSetQuick(last5Turns_KoopaTroopaObj, 1, 2);
    MBTweenTurnCreate(0, &last5Turns_CenterPos, 10, last5Turns_KoopaTroopaObj);
    HuPrcSleep(10);
    MBTweenMoveCreate(0, &last5Turns_CenterPos, 20, last5Turns_KoopaTroopaObj);
    HuPrcSleep(12);
    HuPrcSleep(8);
    MBTweenTurnCreate(0, Hu3DCameraCur, 10, last5Turns_KoopaTroopaObj);
    HuPrcSleep(10);
    MBMotionShiftSetQuick(last5Turns_KoopaTroopaObj, 0, 2);
    win = CreateTextWindow(65, 40, 19, 3);
    if (last5Turns_BoardNo == 7 || _CheckFlag(FLAG_ITEM_USE_KOOPA) != 0) {
        LoadStringIntoWindow(win, (void *) 10, -1, -1);
    } else {
        LoadStringIntoWindow(win, (void *) 9, -1, -1);
    }
    HuWinMesSpeedSet(win, 0);
    ShowTextWindow(win);
    PlaySound(0x432);
    WaitForTextConfirmation(win);
    HideTextWindow(win);
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// When the picture is dark: clean up and return.
void last5Turns_ExitWait(void) {
    if (WipeStatGet() == 0) {
        last5Turns_BackKill();
        last5Turns_KoopaTroopaKill();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// When the end was asked for: fade out picture and music.
void last5Turns_ExitCheck(omObjData *obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(1, 16);
        HuAudSeqFadeOut(0x20);
        obj->func_ptr = last5Turns_ExitWait;
    }
}

// Make Koopa Troopa with the flag.
void last5Turns_KoopaTroopaCreate(void) {
    Object *obj;

    MBModelInit();
    obj = MBModelCreate(8, last5Turns_MotTbl);
    last5Turns_KoopaTroopaObj = obj;
    obj->coords.x = last5Turns_StartPos.x;
    obj->coords.y = last5Turns_StartPos.y;
    obj->coords.z = last5Turns_StartPos.z;
    MBFlagCreate(*obj->omObj1->model);
}

// Remove Koopa Troopa.
void last5Turns_KoopaTroopaKill(void) {
    MBModelKill(last5Turns_KoopaTroopaObj);
    MBCameraProcKill();
}

// Set up the camera and show the picture of the board.
void last5Turns_BackCreate(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
    LoadBackgroundIndex(last5Turns_BackNoTbl[last5Turns_BoardNo]);
}

// Remove the picture of the board.
void last5Turns_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
