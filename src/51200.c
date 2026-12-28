// The pause menu of the boards: its first page, the options and the setup of the controllers.
// Mario Party 2: the MBPause functions.

#include "common.h"
#include "game/sprite.h"
#include "game/object.h"
#include "game/wipe_defs.h"
#include "51200.h"

// Data of sMBPauseMesProc
typedef struct MBPauseMesWork {
    /* 0x00 */ s32* mesTbl; // a message for each line
    /* 0x04 */ u16 win; // window with the lines
} MBPauseMesWork; //sizeof 0x08

extern MBGuide* mbGuideData;

#define MB_MAX_PLAYERS 4

enum PlayerFlags {
    PLAYER_IS_CPU = 1,
    PLAYER_UNK_04 = 4 // an event changes the size of the player's model on the board
};

s32 sMBPausePadHumanCheck(s16 padNo);

void sMBPausePadSwap(GW_PLAYER *target, s16 padNo);

s32 sMBPausePadNextGet(GW_PLAYER *, s16);
s32 HuGetPadInserted(s16 padNum);

enum {
    PAUSE_PAGE_NONE,
    PAUSE_PAGE_MAIN,
    PAUSE_PAGE_PAD,
    PAUSE_PAGE_OPTION = 4,
    PAUSE_PAGE_EXPLAIN,
    PAUSE_PAGE_SAVE_TYPE,
    PAUSE_PAGE_MES_SPEED,
    PAUSE_PAGE_QUIT
};

void sMBPauseMain(void);
s32 MBStatusHideCheck(void);
void MBStatusHideAll(void);
extern s8 HmfPauseF;
s16 MBPauseModeExec(s16 type, s32 padNo);
void MBStatusShowAll(void);

extern s16 mbPausePadFlashF;
extern s16 HuSprReplayHookModelId;
s32 sMBPauseExplainExec(s32 padNo);
s32 sMBPauseSaveTypeExec(s32 padNo);
s32 sMBPauseMesSpeedExec(s32 padNo);
s32 MBPauseQuitWinExec(s32 padNo);
s32 MBPausePadCfgExec(s32 padNo);
s32 MBPauseDebugExec(s32 padNo);
s32 MBPauseMainScrExec(s32 padNo);
s32 MBPauseOptionExec(s32 padNo);

void sMBPausePadCursorPosSet(MBSprSet *, s16);

void sMBPausePadFlashMain(void);

void islandPause_Create(s32 playerNo);
void Hu3DModelLayerSet(s16 id, u8 layerBits);

Process* MBPauseMesCreate(s16, s32*);
void HuWinChoiceDisable(s32 arg0, s16 arg1);
void HuWinStyledPriSet(s16, s32);
extern s16 mbPauseOptionNo;

void MBWinComWaitSpeedSet(s16);
void MBPlayerComLevelSet(s32 index, u8 b);

s32 mbPauseBoardFileTbl[] = { 0xA0114, 0xA0115, 0xA0116, 0xA0117, 0xA0118, 0xA0119, 0xA011A, 0xA011B, 0, 0xA0100 };
s16 mbPauseDebugF = 0;
s16 mbPauseDebugBtnTbl[] = { 0x800, 0x800, 0x400, 0x400, 0x200, 0x100, 0x200, 0x100, 0x4000, 0x8000, 0 };
s32 mbPauseTurnFileTbl[] = { 0xA011D, 0xA011E, 0xA011F };
s16 mbPauseBoardYTbl[] = { 115, 115 };
s16 mbPauseTurnYTbl[] = { 140, 140 };
s16 mbPauseGuideMotTbl[] = { 0, 1, 7, 3 };
s32 mbPauseOptionMesTbl[6] = { 343, 344, 345, 346, 347, 348 };
s32 mbPauseOptionMesTbl2[6] = { 363, 364, 365, 366, 367, 368 };
s32 mbPauseExplainMesTbl[] = { 353, 354 };
s32 mbPauseExplainMesTbl2[] = { 373, 374 };
s32 mbPauseSaveTypeMesTbl[] = { 358, 357, 356 };
s32 mbPauseCharFileTbl[] = { 0xA010C, 0xA010D, 0xA010E, 0xA010F, 0xA0110, 0xA0111 };
s32 mbPauseCharNameFileTbl[] = { 110, 111, 112, 113, 114, 115 };
s16 mbPauseCursorXTbl[] = { 100, 220, 100, 220 };
s16 mbPauseCursorYTbl[] = { 40, 40, 104, 104 };
s16 mbPauseCursorMoveTbl[][4] = { { 0, 2, 0, 1 }, { 0, 2, -1, 0 }, { -2, 0, 0, 1 }, { -2, 0, -1, 0 } };

// Draw a number of up to two digits into two sprites starting at memberNo. Used for the turn count.
void sMBPauseNumSprSet(MBSprSet* board, s16 index, s16 value, s16 x, s16 y) {
    u8 asciiChar;
    void* data;
    s32 i;

    data = DataRead(0x000A0122);
    sprintf(pfStrBuf, "%2d", value);
    for (i = 0; i < 2; i++, x += 0x10) {
        asciiChar = pfStrBuf[i];
        if (asciiChar != ' ') {
            board->model[index] = SprAnimRead(data);
            SprAnimSet(board->spriteGroup, index, board->model[index], ASCII_DIGIT_TO_INT(asciiChar));
            SprPrioSet(board->spriteGroup, index, 7U);
            SprAttrSet(board->spriteGroup, index, 0x01001000);
            SprPosSet(board->spriteGroup, index, x, y);
            HuSprColorAlphaSet(board->spriteGroup, index, 0xFF, 0xFF, 0xFF, 0xFF);
            index++;
        }        
    }
    DataClose(data);
}

// Create the sprites at the top of the pause menu: the game length picture, the current and total turns and the board picture.
MBSprSet* MBPauseTurnNumCreate(s16 type) {
    MBSprSet* board;
    void* data;

    board = MBSprSetCreate(7, 0);
    data = DataRead(mbPauseTurnFileTbl[GwSystem.playType]);
    board->model[0] = SprAnimRead(data);
    SprAnimSet(board->spriteGroup, 0, board->model[0], 0);
    SprPrioSet(board->spriteGroup, 0, 7);
    SprAttrSet(board->spriteGroup, 0, 0x1000);
    SprPosSet(board->spriteGroup, 0, 0xA0, mbPauseBoardYTbl[type]);
    HuSprColorAlphaSet(board->spriteGroup, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    DataClose(data);
    data = DataRead(0xA0120);
    board->model[1] = SprAnimRead(data);
    SprAnimSet(board->spriteGroup, 1, board->model[1], 0);
    SprPrioSet(board->spriteGroup, 1, 7);
    SprAttrSet(board->spriteGroup, 1, 0x1000);
    SprPosSet(board->spriteGroup, 1, 0x8C, mbPauseTurnYTbl[type]);
    HuSprColorAlphaSet(board->spriteGroup, 1, 0xFF, 0xFF, 0xFF, 0xFF);
    DataClose(data);
    switch (GwSystem.playType) {
    case 1:
        sMBPauseNumSprSet(board, 2, GwSystem.maxTurns, 0xCA, mbPauseBoardYTbl[type]);
        break;
    case 0:
    case 2:
        sMBPauseNumSprSet(board, 2, GwSystem.maxTurns, 0xAD, mbPauseBoardYTbl[type]);
    }
    sMBPauseNumSprSet(board, 4, GwSystem.currentTurn, 0xB6, mbPauseTurnYTbl[type]);
    data = DataRead(mbPauseBoardFileTbl[GwSystem.curBoardIndex]);
    board->model[6] = SprAnimRead(data);
    SprAnimSet(board->spriteGroup, 6, board->model[6], 0);
    SprPrioSet(board->spriteGroup, 6, 7U);
    SprAttrSet(board->spriteGroup, 6, 0x1000);
    SprPosSet(board->spriteGroup, 6, 0xA0, 0x3C);
    DataClose(data);
    return board;
}

// Removes the sprites at the top of the pause menu.
void sMBPauseTurnNumKill(MBSprSet* sprite) {
    MBSprSetKill(sprite);
}

// First page of the pause menu. A button combination opens the page with the debug text.
s32 MBPauseMainScrExec(s32 padNo) {
    s32 ret;
    s32 combo;
    MBSprSet* turnNum;
    s32 help1;
    s32 helpWin;
    u16* btnTrg;

    combo = MBDebugComboCreate((s32 *) mbPauseDebugBtnTbl);
    helpWin = MBHelpWinCreate(9, 0xAE, 0);
    help1 = MBHelpWinCreate(5, 0xBC, 0);
    turnNum = MBPauseTurnNumCreate(0);
    HuPrcVSleep();
    btnTrg = &ContBtnTrg[padNo];

    while (1) {
        HuPrcVSleep();
        if (mbPauseDebugF != 0) {
            if ((*btnTrg & 2) != 0) {
            ret = 3;
            break;
            }
        } else  {
             if (MBDebugComboCheck(combo) != 0) {
                PlaySound(0x466);
                mbPauseDebugF = 1;
                continue;
            }  
        }

        if (*btnTrg & 0x8000) {
            ret = 4;
            break;
        } else if (*btnTrg & 0x1000) {
            ret = 0;
            break;
        }
    }

    sMBPauseTurnNumKill(turnNum);
    MBHelpWinKill(helpWin);
    MBHelpWinKill(help1);
    MBDebugComboKill(combo);
    return ret;
}

// Let the guide hop to this height in 14 frames.
void sMBPauseGuideMove(MBGuide* guide, s16 posY) {
    Object* obj;
    s16 pos;
    s32 i;
    s16 step;

    pos = guide->y;
    obj = guide->obj;
    obj->velY = 20.0f;
    obj->gravity = -2.5f;
    
    
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        MBMotionSet(guide->obj, 0, 0);
    }

    step = (posY - pos) / 14;

    for (i = 0; i < 14; i++, HuPrcVSleep()) {
        pos = guide->y;
        MBGuidePosSet(guide, pos + step);
    }

    MBGuidePosSet(guide, posY);
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        while (!(MBMotionCheck(guide->obj))) {
            HuPrcVSleep();
        }
        MBMotionSet(guide->obj, -1, 2);
    }
}

// Show another message in the guide's window.
void MBPauseDlgMesSet(s16 winId, s32 mesNo) {
    HuWinMesClear(winId);
    LoadStringIntoWindow(winId, (void*)mesNo, -1, -1);
}

// Shows the guide's message for the line that is selected.
void sMBPauseMesProc(void) {
    s16 choiceNo;
    s16 prevNo;
    s32* mesTbl;
    s16 temp;
    Process* process = HuPrcCurrentGet();

    mesTbl = ((MBPauseMesWork*)process->user_data)->mesTbl;
    temp = ((MBPauseMesWork*)process->user_data)->win;
    prevNo = -1;
    while (1) {
        choiceNo = HuWinChoiceNoGet(temp);
        if ((choiceNo != prevNo) & (~choiceNo != 0)) {
            prevNo = choiceNo;
            MBPauseDlgMesSet(mbGuideData->winId, mesTbl[choiceNo]);
        }
        HuPrcVSleep();        
    }
}

// Start the process that shows the message for the entry selected in a window.
Process* MBPauseMesCreate(s16 winId, s32* mesTbl) {
    Process* process;
    MBPauseMesWork* work;

    process = omAddPrcObj(&sMBPauseMesProc, 0x1005, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, sizeof(MBPauseMesWork));
    process->user_data = work;
    work->mesTbl = mesTbl;
    work->win = winId;
    return process;
}

// The page with the options.
s32 MBPauseOptionExec(s32 padNo) {
    Process* process;
    s16 win;
    s16 choice;
    s16 ret;
    Object* obj;
    MBGuide* guide;

    ret = 0;
    win = -1;
    process = NULL;
    if (mbPauseQuitF == 0) {
        win = HuWinCreate(0x6E, 0x32, 0x81, 0x5A, 0, 0);
        HuWinPriSet(win, 5);
        HuWinBGTPLvlSet(win, 0);
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            LoadStringIntoWindow(win, (void* )0x156, -1, -1);
        } else {
            LoadStringIntoWindow(win, (void* )0x16A, -1, -1);
        }
        HuWinMesSpeedSet(win, 0);
        while (HuWinStatGet(win) != 0) {
            HuPrcVSleep();
        }
        if (mbGuideData == NULL) {
            HuPrcVSleep();
            guide = MBGuideCreate(mbPauseGuideMotTbl);
            mbGuideData = guide;
            MBModelTempAllocFree(guide->obj);
            Hu3DModelAttrChange(mbGuideData->obj->omObj1->model[0], 0x8000, 0x8000);
            obj = mbGuideData->obj;
            obj->flags |= 0x10;
            MBGuidePosSet(mbGuideData, 0x104);
            sMBPauseGuideMove(mbGuideData, 0x69);
            HuWinStyledPriSet(mbGuideData->winId, 5);
            HuWinStyledOpen(mbGuideData->winId, 1);
        }
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            process = MBPauseMesCreate(win, mbPauseOptionMesTbl);
        } else {
            process = MBPauseMesCreate(win, mbPauseOptionMesTbl2);
        }
        HuWinPadMaskSet(win, (0x10000 << padNo) >> 0x10);
        if (_CheckFlag(FLAG_STADIUM) != 0) {
            HuWinChoiceDisable(win, 2);
        }
        choice = HuWinChoiceWait(win, mbPauseOptionNo, 0);
        if (choice >= 0) {
            mbPauseOptionNo = choice;
        }
        switch (choice) {
        case 0:
            ret = 2;
            break;
        case 1:
            ret = 5;
            break;
        case 2:
            ret = 6;
            break;
        case 3:
            ret = 7;
            break;
        case 4:
            ret = 8;
            break;
        default:
            ret = 1;
            break;
        }
    }
    if (ret < 2) {
        if (ret >= 0) {
            if (mbGuideData != NULL) {
                HuWinStyledClose(mbGuideData->winId, 1);
                sMBPauseGuideMove(mbGuideData, 0x104);
                MBGuideKill(mbGuideData);
                mbGuideData = NULL;
            }
        }
    }
    if (process != NULL) {
        EndProcess(process);
    }
    if (win != -1) {
        HuWinKill(win);
    }
    return ret;
}

// Option: explain the minigames or not.
s32 sMBPauseExplainExec(s32 padNo) {
    GW_SYSTEM *system = &GwSystem;
    Process *process;
    s16 win;
    s16 choice;

    win = HuWinCreate(0x5A, 0x50, 0xA2, 0x22, 0, 0);
    HuWinPriSet(win, 5);
    HuWinBGTPLvlSet(win, 0);
    LoadStringIntoWindow(win, (void *)0x160, -1, -1);
    HuWinMesSpeedSet(win, 0);
    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    if (_CheckFlag(FLAG_STADIUM) == 0) {
        process = MBPauseMesCreate(win, mbPauseExplainMesTbl);
    } else {
        process = MBPauseMesCreate(win, mbPauseExplainMesTbl2);
    }
    HuWinPadMaskSet(win, (s16)(1 << padNo));
    choice = HuWinChoiceWait(win, system->minigameExplanation, 0);
    if (choice >= 0) {
        system->minigameExplanation = choice;
    }
    // NO-EFFECT-REVIEW: both arms are the same; the compiler merges them after it has chosen the registers, and it chooses others without the if.
    if (choice || system->minigameExplanation) {
        EndProcess(process);
        HuWinKill(win);
        return 4;
    } else {
        EndProcess(process);
        HuWinKill(win);
        return 4;
    }
}

// Option: when the game is saved.
s32 sMBPauseSaveTypeExec(s32 padNo) {
    GW_SYSTEM *system = &GwSystem;
    s16 winId;
    s16 choice;
    Process *process;

    winId = HuWinCreate(0x69, 0x46, 0x8C, 0x30, 0, 0);
    HuWinPriSet(winId, 5);
    HuWinBGTPLvlSet(winId, 0);
    LoadStringIntoWindow(winId, (void *) 0x163, -1, -1);
    HuWinMesSpeedSet(winId, 0);
    while (HuWinStatGet(winId) != 0) {
        HuPrcVSleep();
    }
    process = MBPauseMesCreate(winId, mbPauseSaveTypeMesTbl);
    HuWinPadMaskSet(winId, (s16) (1 << padNo));
    choice = HuWinChoiceWait(winId, (s8) system->saveSetting, 0);
    if (choice >= 0) {
        system->saveSetting = choice;
    }
    EndProcess(process);
    HuWinKill(winId);
    return 4;
}

// Option: the speed of the messages.
s32 sMBPauseMesSpeedExec(s32 padNo) {
    GW_SYSTEM *system = &GwSystem;
    s16 winId = HuWinCreate(0x87, 0x46, 0x34, 0x30, 0, 0);
    s16 choice;

    HuWinPriSet(winId, 5);
    HuWinBGTPLvlSet(winId, 0);
    LoadStringIntoWindow(winId, (void *) 0x169, -1, -1);
    HuWinMesSpeedSet(winId, 0);
    while (HuWinStatGet(winId) != 0) {
        HuPrcVSleep();
    }
    HuWinPadMaskSet(winId, (s16) (1 << padNo));
    choice = HuWinChoiceWait(winId, (s8) system->messageSpeed, 0);
    if (choice >= 0) {
        system->messageSpeed = choice;
        MBWinComWaitSpeedSet((s8) system->messageSpeed);
    }
    HuWinKill(winId);
    return 4;
}

// Ask whether to quit the game, and remember a yes.
s32 MBPauseQuitWinExec(s32 padNo) {
    s16 winId = HuWinCreate(0x5F, 0x46, 0x8C, 0x30, 0, 0);
    s16 choice;

    HuWinPriSet(winId, 5);
    HuWinBGTPLvlSet(winId, 0);
    LoadStringIntoWindow(winId, (void *) 0x168, -1, -1);
    HuWinMesSpeedSet(winId, 0);
    while (HuWinStatGet(winId) != 0) {
        HuPrcVSleep();
    }
    HuWinPadMaskSet(winId, (s16) (1 << padNo));
    choice = HuWinChoiceWait(winId, 0, 0);
    if (choice == 1) {
        mbPauseQuitF = 1;
    }
    HuWinKill(winId);
    return 4;
}

// 1 if a human player is on this controller port.
s32 sMBPausePadHumanCheck(s16 padNo) {
    GW_PLAYER* player;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        player = GetPlayerStruct(i);
        if (!(player->flags & PLAYER_IS_CPU)) {
            if (player->port == padNo) {
                return 1;
            }
        }
    }
    return 0;
}

// Give a player another controller, swapping with whoever had it; 4 or more makes it a computer.
void sMBPausePadSwap(GW_PLAYER* target, s16 padNo) {
    GW_PLAYER* player;
    s32 i;
    u8 pad;

    pad = target->port;
    if (padNo < 4) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            player = GetPlayerStruct(i);
            if (player->port != padNo) {
                continue;
            }
            player->port = pad;
            target->port = padNo;
            target->flags &= ~PLAYER_IS_CPU;
            return;
        }        
    } else {
        target->flags |= PLAYER_IS_CPU;
    }
}

// Return the next connected controller in direction dir that no human player uses, or 4 (computer).
s32 sMBPausePadNextGet(GW_PLAYER *target, s16 dir) {
    s32 count;
    u32 port;

    if (PlayerIsCPU(target->player_index) != 0) {
        count = 4;
        if (dir > 0) {
            port = 0;
        } else {
            port = 3;
        }
        for (; count != 0; count--) {
            if (sMBPausePadHumanCheck(port) == 0 && HuGetPadInserted(port) != 0) {
                return port;
            }
            port += dir;
        }
        return -1;
    }

    if (dir > 0) {
        port = target->port + 1;
    } else {
        port = target->port - 1;
    }
    // Going down from controller 0 also ends the loop: port is unsigned.
    for (; port < 4; port += dir) {
        if (sMBPausePadHumanCheck(port) == 0 && HuGetPadInserted(port) != 0) {
            return port;
        }
    }
    return 4;
}

// Let the two arrows of the controller page flash, or hide them.
void sMBPausePadFlashSet(s16 flashF) {
    mbPausePadFlashF = flashF;
}

// Place the cursor arrows on the controller page.
void sMBPausePadCursorPosSet(MBSprSet *set, s16 i) {
    SprPosSet(set->spriteGroup, 0, mbPauseCursorXTbl[i], mbPauseCursorYTbl[i]);
    SprPosSet(set->spriteGroup, 1, mbPauseCursorXTbl[i] +32, mbPauseCursorYTbl[i] +27);
    SprPosSet(set->spriteGroup, 2, mbPauseCursorXTbl[i] -32, mbPauseCursorYTbl[i] +27);
}

// Process: pulse the color of the two cursor arrows while flashing is on, else hide them. The alpha 0x255 is cut to 0x55.
void sMBPausePadFlashMain(void) {
    f32 angle;
    s32 green;
    MBSprSet* cursor;

    cursor = HuPrcCurrentGet()->user_data;
    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        if (mbPausePadFlashF != 0) {
            green = (s16) (sindf(angle) * 255.0f);
            if (green < 0) {
                green = -green;
            }
            angle += 6.0f;
            if (angle > 360.0f) {
                angle -= 360.0f;
            }
            HuSprColorAlphaSet(cursor->spriteGroup, 0, 0xFFU, green, 0,0xC0);
            HuSprColorAlphaSet(cursor->spriteGroup, 1, 0xFFU, green, 0,0xC0);
            HuSprColorAlphaSet(cursor->spriteGroup, 2, 0xFFU, green, 0,0xC0);
            SprAttrReset(cursor->spriteGroup, 1, HUSPR_ATTR_DISPOFF);
            SprAttrReset(cursor->spriteGroup, 2, HUSPR_ATTR_DISPOFF);
        } else {
            angle = 0.0f;
            HuSprColorAlphaSet(cursor->spriteGroup, 0, 0, 0, 0xFF, 0xC0);
            SprAttrSet(cursor->spriteGroup, 1, HUSPR_ATTR_DISPOFF);
            SprAttrSet(cursor->spriteGroup, 2, HUSPR_ATTR_DISPOFF);
        }
    }
}

// The controller page: who plays with which controller, and how good a computer player is.
s32 MBPausePadCfgExec(s32 padNo) {
    s16 cursorPos;
    MBSprSet *charSpr;
    MBSprSet *portSpr;
    MBSprSet *cursorSpr;
    MBSprSet *frameSpr;
    GW_PLAYER *player;
    Process *process;
    s32 messNo;
    s16 dir;
    s16 winId;
    s16 level;
    s32 i;
    void *data;

    messNo = 0;
    cursorPos = 0;
    for (i = 0; i < 4; i++) {
        if (PlayerIsCPU(i) == 0 && GwPlayer[i].port == padNo) {
            cursorPos = i;
            break;
        }
    }
    charSpr = MBSprSetCreate(8, 0);
    for (i = 0; i < 4; i++) {
        player = GetPlayerStruct(i);
        data = DataRead(mbPauseCharFileTbl[player->character]);
        charSpr->model[i] = SprAnimRead(data);
        SprAnimSet(charSpr->spriteGroup, i, charSpr->model[i], 0);
        SprPrioSet(charSpr->spriteGroup, i, 7);
        SprAttrSet(charSpr->spriteGroup, i, HUSPR_ATTR_XLU);
        SprPosSet(charSpr->spriteGroup, i, mbPauseCursorXTbl[i] - 30, mbPauseCursorYTbl[i]);
        DataClose(data);
        data = DataRead(mbPauseCharNameFileTbl[player->character]);
        charSpr->model[i + 4] = SprAnimRead(data);
        SprAnimSet(charSpr->spriteGroup, i + 4, charSpr->model[i + 4], 0);
        SprPrioSet(charSpr->spriteGroup, i + 4, 7);
        SprAttrSet(charSpr->spriteGroup, i + 4, HUSPR_ATTR_XLU);
        SprPosSet(charSpr->spriteGroup, i + 4, mbPauseCursorXTbl[i] + 8, mbPauseCursorYTbl[i]);
        DataClose(data);
    }
    data = DataRead(0x90024);
    portSpr = MBSprSetCreate(4, 0);
    for (i = 0; i < 4; i++) {
        portSpr->model[i] = SprAnimRead(data);
        if (PlayerIsCPU(i) != 0) {
            SprAnimSet(portSpr->spriteGroup, i, portSpr->model[i], 4);
        } else {
            SprAnimSet(portSpr->spriteGroup, i, portSpr->model[i], GwPlayer[i].port);
        }
        SprPrioSet(portSpr->spriteGroup, i, 7);
        SprAttrSet(portSpr->spriteGroup, i, 0x01001000);
        SprPosSet(portSpr->spriteGroup, i, mbPauseCursorXTbl[i] - 16, mbPauseCursorYTbl[i] + 46);
    }
    DataClose(data);
    cursorSpr = MBSprSetCreate(3, 0);
    data = DataRead(0xA0020);
    cursorSpr->model[0] = SprAnimRead(data);
    SprAnimSet(cursorSpr->spriteGroup, 0, cursorSpr->model[0], 0);
    SprAttrSet(cursorSpr->spriteGroup, 0, 0x1808);
    SprPrioSet(cursorSpr->spriteGroup, 0, 8);
    HuSprColorAlphaSet(cursorSpr->spriteGroup, 0, 0, 0, 0xFF, 0x80);
    DataClose(data);
    data = DataRead(0xA0113);
    cursorSpr->model[1] = SprAnimRead(data);
    SprAnimSet(cursorSpr->spriteGroup, 1, cursorSpr->model[1], 0);
    SprAttrSet(cursorSpr->spriteGroup, 1, 0x9808);
    SprPrioSet(cursorSpr->spriteGroup, 1, 8);
    HuSprColorAlphaSet(cursorSpr->spriteGroup, 1, 0xFF, 0, 0, 0x80);
    DataClose(data);
    data = DataRead(0xA0112);
    cursorSpr->model[2] = SprAnimRead(data);
    SprAnimSet(cursorSpr->spriteGroup, 2, cursorSpr->model[2], 0);
    SprAttrSet(cursorSpr->spriteGroup, 2, 0x9808);
    SprPrioSet(cursorSpr->spriteGroup, 2, 8);
    HuSprColorAlphaSet(cursorSpr->spriteGroup, 2, 0xFF, 0, 0, 0x80);
    DataClose(data);
    sMBPausePadCursorPosSet(cursorSpr, cursorPos);
    sMBPausePadFlashSet(0);
    process = omAddPrcObj(sMBPausePadFlashMain, 0x1005, 0, 0);
    process->user_data = cursorSpr;
    do {
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            if (messNo != 0x15D) {
                messNo = 0x15D;
                MBPauseDlgMesSet(mbGuideData->winId, messNo);
            }
        } else {
            if (messNo != 0x171) {
                messNo = 0x171;
                MBPauseDlgMesSet(mbGuideData->winId, messNo);
            }
        }
        HuPrcVSleep();
        dir = -1;
        if (ContDStkTrg[padNo] & 0x800) {
            dir = 0;
        }
        if (ContDStkTrg[padNo] & 0x400) {
            dir = 1;
        }
        if (ContDStkTrg[padNo] & 0x200) {
            dir = 2;
        }
        if (ContDStkTrg[padNo] & 0x100) {
            dir = 3;
        }
        if (dir != -1) {
            cursorPos += mbPauseCursorMoveTbl[cursorPos][dir];
            sMBPausePadCursorPosSet(cursorSpr, cursorPos);
            PlaySound(0xF5);
            continue;
        }
        if (ContBtnTrg[padNo] & 0x8000) {
            PlaySound(0xF6);
            player = GetPlayerStruct(cursorPos);
            sMBPausePadFlashSet(1);
            while (1) {
                HuPrcVSleep();
                if (_CheckFlag(FLAG_STADIUM) == 0) {
                    if (messNo != 0x15E) {
                        messNo = 0x15E;
                        MBPauseDlgMesSet(mbGuideData->winId, messNo);
                    }
                } else {
                    if (messNo != 0x172) {
                        messNo = 0x172;
                        MBPauseDlgMesSet(mbGuideData->winId, messNo);
                    }
                }
                i = -1;
                if (ContDStkTrg[padNo] & 0x200) {
                    i = sMBPausePadNextGet(player, -1);
                    PlaySound(0xF5);
                } else if (ContDStkTrg[padNo] & 0x100) {
                    i = sMBPausePadNextGet(player, 1);
                    PlaySound(0xF5);
                }
                if (i >= 0) {
                    sMBPausePadSwap(player, i);
                    if (PlayerIsCPU(cursorPos) != 0) {
                        SprAnimSet(portSpr->spriteGroup, cursorPos, portSpr->model[cursorPos], 4);
                    } else {
                        SprAnimSet(portSpr->spriteGroup, cursorPos, portSpr->model[cursorPos], GwPlayer[cursorPos].port);
                    }
                    continue;
                }
                if (ContDStkTrg[padNo] & 0x8000) {
                    PlaySound(0xF6);
                    if (PlayerIsCPU(cursorPos) == 0) {
                        break;
                    }
                    level = player->cpu_difficulty_copy;
                    if (_CheckFlag(FLAG_STADIUM) == 0) {
                        if (messNo != 0x15F) {
                            messNo = 0x15F;
                            MBPauseDlgMesSet(mbGuideData->winId, messNo);
                        }
                    } else {
                        if (messNo != 0x173) {
                            messNo = 0x173;
                            MBPauseDlgMesSet(mbGuideData->winId, messNo);
                        }
                    }
                    frameSpr = MBSprSetCreate(1, 0);
                    data = DataRead(0xA0123);
                    frameSpr->model[0] = SprAnimRead(data);
                    SprAnimSet(frameSpr->spriteGroup, 0, frameSpr->model[0], 0);
                    SprAttrSet(frameSpr->spriteGroup, 0, 0x1808);
                    SprPrioSet(frameSpr->spriteGroup, 0, 6);
                    SprPosSet(frameSpr->spriteGroup, 0, mbPauseCursorXTbl[cursorPos] + 44, mbPauseCursorYTbl[cursorPos] + 40);
                    DataClose(data);
                    winId = HuWinCreate(mbPauseCursorXTbl[cursorPos] + 14, mbPauseCursorYTbl[cursorPos] + 10, 0x3F, 0x3E, 0, 0);
                    HuWinPriSet(winId, 5);
                    HuWinBGTPLvlSet(winId, 0);
                    HuWinMesPalFirstSet(winId, 0xC0, 0xC0, 0xC0);
                    LoadStringIntoWindow(winId, (void *) 0x167, -1, -1);
                    HuWinMesSpeedSet(winId, 0);
                    while (HuWinStatGet(winId) != 0) {
                        HuPrcVSleep();
                    }
                    HuWinPadMaskSet(winId, (s16) (1 << padNo));
                    level = HuWinChoiceWait(winId, level, 0);
                    if (level >= 0) {
                        MBPlayerComLevelSet(cursorPos, level);
                        HuPrcSleep(10);
                    }
                    HuWinKill(winId);
                    MBSprSetKill(frameSpr);
                    if (level < 0) {
                        continue;
                    }
                    break;
                } else if (ContDStkTrg[padNo] & 0x4000) {
                    PlaySound(0xF8);
                    break;
                }
            }
            sMBPausePadFlashSet(0);
            HuPrcVSleep();
        }
    } while (!(ContBtnTrg[padNo] & 0x4000));
    PlaySound(0xF8);
    EndProcess(process);
    MBSprSetKill(cursorSpr);
    MBSprSetKill(portSpr);
    MBSprSetKill(charSpr);
    return PAUSE_PAGE_OPTION;
}

void MBDebugTurnPrint(s16 x, s16 y);
void MBDebugPlayerStatPrint(s16 x, s16 y);
void MBDebugTotalStarPrint(s16 x, s16 y);
void MBDebugMgPlayNumPrint(s32 x, s16 y);
void MBDebugKakusiMasuPrint(s16 x, s16 y);
void MBDebugDiceNumPrint(s32 x, s16 y);

// The hidden page with the debug text of the board.
s32 MBPauseDebugExec(s32 padNo) {
    s32 winId = MBHelpWinCreate(8, 0xBC, 0);
    s16 page;

    while (TRUE) {
        HuPrcVSleep();
        MBDebugTurnPrint(3, 3);
        MBDebugPlayerStatPrint(3, 5);
        MBDebugTotalStarPrint(3, 0xB);
        MBDebugMgPlayNumPrint(3, 0xD);
        MBDebugKakusiMasuPrint(3, 0x12);
        MBDebugDiceNumPrint(0xD, 0xB);
        if (ContBtnTrg[padNo] & 0x4000) {
            page = 1;
            break;
        }
    }
    MBHelpWinKill(winId);
    return page;
}

// Run one page of the pause menu and return the next one.
s16 MBPauseModeExec(s16 type, s32 padNo) {
    switch (type) {
        case 1:
            return MBPauseMainScrExec(padNo);
        case 2:
            return MBPausePadCfgExec(padNo);
        case 4:
            return MBPauseOptionExec(padNo);
        case 5:
            return sMBPauseExplainExec(padNo);
        case 6:
            return sMBPauseSaveTypeExec(padNo);
        case 7:
            return sMBPauseMesSpeedExec(padNo);
        case 8:
            return MBPauseQuitWinExec(padNo);
        case 3:
            return MBPauseDebugExec(padNo);
        default:
            return 0;
    }
}

// Process: dims the screen and runs the pages of the pause menu until it is closed.
void sMBPauseMain(void) {
    MBSprSet* back;
    s16 pageNo;
    s16 statusF;
    s32 padNo;
    void* data;

    padNo = (s32)HuPrcCurrentGet()->user_data;
    pageNo = PAUSE_PAGE_MAIN;
    statusF = MBStatusHideCheck();
    
    if (statusF != 0) {
        MBStatusHideAll();
    }
    
    HuPrcVSleep();
    HmfPauseF = 1;
    back = MBSprSetCreate(1, 0);
    data = DataRead(0xA012A);
    back->model[0] = SprAnimRead(data);
    SprAnimSet(back->spriteGroup, 0, back->model[0], 0U);
    SprPrioSet(back->spriteGroup, 0, 9U);
    SprAttrSet(back->spriteGroup, 0, HUSPR_ATTR_XLU);
    SprPosSet(back->spriteGroup, 0, 0xA0, 0x78);
    SprScaleSet(back->spriteGroup, 0, 40.0f, 30.0f);
    HuSprColorAlphaSet(back->spriteGroup, 0, 0, 0, 0, 0xC0);
    DataClose(data);
    
    do {
        HuPrcVSleep();
        pageNo = MBPauseModeExec(pageNo, padNo);
    } while (pageNo != PAUSE_PAGE_NONE);
    
    if (mbPauseQuitF == 0) {
        HmfPauseF = 0;
    }
    
    MBSprSetKill(back);
    
    if (statusF != 0) {
        MBStatusShowAll();
    }
    
    EndProcess(NULL);
}

// The pause of the board
void islandPause_Create(s32 playerNo) {
    Process *process;
    Process *child;

    HuWinPauseF = 1;
    omAllPause();
    HuAudSeqVolSet(0x60);
    Hu3DModelLayerSet(HuSprReplayHookModelId, 2);
    Hu3DModelCameraSet(HuSprReplayHookModelId, 1);
    mbGuideData = NULL;
    mbPauseOptionNo = 0;
    mbPauseQuitF = 0;
    process =HuPrcCurrentGet();
    child = omAddPrcObj(sMBPauseMain, 0xEFFF, 0, 0);
    child->user_data = (void *)playerNo;
    omPrcSetStatBit(child, OM_STAT_NO_ALL_PAUSE);
    HuPrcChildLink(process, child);
    HuPrcChildWatch();
    Hu3DModelLayerSet(HuSprReplayHookModelId, 6);
    HuAudSeqVolSet(0x7F);
    if (mbPauseQuitF != 0) {
        HuAudSeqFadeOut(0x5A);
        InitFadeOut(WIPE_FADE, 0x10);
        HuPrcSleep(0x11);
        MBDExit();
        MBDOvlCallClose();
        omOvlReturnEx(1);
        omOvlKill();
        HuPrcVSleep();
    }
    omAllResume();
    HuWinPauseF = 0;
}
