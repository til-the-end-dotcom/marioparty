// The course of a turn on the boards, and the change to other overlays and back.
// Mario Party 2: MBMain, MBExit and the MBOvlCall functions.

#include "common.h"
#include "spaces.h"
#include "game/wipe_defs.h"
#include "game/object.h"
#include "57330.h"

void MBItemSelExec(void* arg0);
void MBMgCallHisInit(void);                                  /* extern */
void MBItemWarpBlockSwapInit(void);                                  /* extern */
extern s16 mbDiceFastNum;
extern s16 mbDiceSlowNum;
extern s16 mbDiceMinusNum;
extern s16 mbDicePlusNum;
extern s16 mbDiceWarpNum;
extern s16 omovlhisidx;
extern omOvlHisData mbOvlHis[];
extern s16 mbOvlReturnF;
extern s16 mbCameraFocusMode;
extern Vec3f mbCameraFocusPos;

void MBMapFullInit(s32);
void MBMgCallInit(void);
void MBCoinChangeInit(void);
void MBTelopInit(void);
void MBPlayerModelLowOn(void);
void MBScissorFullSet(void);
void MBSprSetInit(void);
void FreeSpaceTexturesWrapper(void);
void MBMapFullClose(void);
void MBModelClose(void);
void MBMgCallClose(void);
void MBTelopClose(void);
void MBPlayerClose(void);
void MBSprSetCloseAll(void);
void MBBackDecodeStart(void);
void MBBackDecodeStop(void);
f32 MBCameraScrollDivGet(void);
f32 MBCameraSpeedGet(void);

s8 HuSndMusVolGet(void);
void sMBExitProc(void);
void sMBMainProc(void);
void sMBPadProc(void);

void MBNextPlayerTurn(void);

void islandPause_Create(s32 playerNo);
void MBItemViewExec(s32 playerNo);

void MBScissorClosedSet(void);
void MBMusicFadeUp(void);
void MBStatusHideAll(void);
void MBWinComWaitSpeedSet(s16);
s16 GetSumOfPlayerStars(void);
s32 sMBLast5TurnsCheck(void);
s16 GetRandomChanceSpace(void);
s32 ExecuteEventForSpace(s16 index, s16 activationType);
void sMBWinInputExec(s32 winId, s32 playerNo);
s32 MBDiceRollValueGet(s32 playerNo);
s32 MBItemWarpBlockSwapPlayerGet(void);
void MBItemWarpBlockSwapCreate(void);
void MBPlayerPosMoveSet(s16 arg0, s32 arg1);
void MBPlayerPosStepSet(s16 arg0, f32 arg1);
void MBDiceNumberDec(s32 arg0);
Process *MBDiceYobidasiRollCreate(s32 playerNo);
s32 MBDiceYobidasiResultGet(s32 playerNo);
Process *MBMgCall1PCreate(s32 playerNo);
s32 MBDiceKinokoResultGet(s32 playerNo);
void MBDPlayerMotionShiftCur(s32 playerNo, s16 motionNo, s16 start, s16 blendTime, u16 attr);
Process *MBMgCallCreate(void);
s32 MBStatusColorGet(s32 playerNo);
Process *MBTelopGameEndCreate(void);

s32 mbOvlCallIdTbl[] = { 54, 55, 56, 57, 58, 59, 60, 61, 62, 127 };

// Remember an overlay to go to; MBOvlCallExec takes it off the stack and goes there. An id of -1 means the current overlay, -2 the current board.
void MBOvlCall(s32 id, s16 event, s16 stat) {
    omOvlHisData* history; //is this the correct struct??

    history = &mbOvlHis[mbovlhisidx++];
    
    if (id != -2) {
        if (id == -1) {
            id = omovlhis[omovlhisidx].overlayID;
        }
    } else {
        id = mbOvlCallIdTbl[GwSystem.curBoardIndex];
    }
    
    history->overlayID = id;
    history->event = event;
    history->stat = stat;
    
    if (mbovlhisidx >= 5) {
        mbovlhisidx = 4;
    }
}

void MBSaveInit(void);

// Sets up the board when a game starts: lists the overlays that run before it and resets the saved state.
void MBOvlCallInit(void) {
    mbOvlBoardF = 1;
    mbovlhisidx = 0;
    if (_CheckFlag(FLAG_BOARD_LOADED) == 0) {
        switch (GwSystem.curBoardIndex) {
            case 8:
            case 9:
                break;
            default:
                MBOvlCall(-2, 4, 0x92);
                break;
        }
        MBOvlCall((GwSystem.curBoardIndex == 9) ? 0x82 : 0x62, 0, 0x92);
        MBOvlCall(-2, 1, 0x92);
    }
    GwSystem.unk_00 = 2;
    MBSaveInit();
    MBWinComWaitSpeedSet((s8) GwSystem.messageSpeed);
    ClearBoardFeatureFlag(FLAG_BOARD_EXIT);
    mbOvlExitF = 0;
}

// Go to the next overlay on the list.
void MBOvlCallExec(void) {
    omOvlHisData* history;

    mbOvlReturnF = 1;
    if (mbovlhisidx != 0) {
        history = &mbOvlHis[--mbovlhisidx];
        omOvlCallEx(history->overlayID, history->event, history->stat);
        return;
    }
    if (mbOvlBoardF != 0) {
        mbOvlReturnF = 0;
        omOvlCallEx(mbOvlCallIdTbl[GwSystem.curBoardIndex], 2, 0x92);
        return;
    }
    
    ClearBoardFeatureFlag(FLAG_STADIUM);
    
    if (mbOvlExitF != 0) {
        SetBoardFeatureFlag(FLAG_BOARD_EXIT);
    } else {
        ClearBoardFeatureFlag(FLAG_BOARD_EXIT);
    }
    omOvlReturnEx(1);
}

// The board is not started again after the next overlays.
void MBDOvlCallClose(void) {
    mbOvlBoardF = 0;
}

// Check whether we returned from another overlay.
s16 MBOvlReturnCheck(void) {
    return mbOvlReturnF;
}

// Go back to the board with this event.
void sMBOvlEventCall(s32 event) {
    mbOvlHis[mbovlhisidx].event = event;
    mbovlhisidx++;
    if (mbovlhisidx >= 5) {
        mbovlhisidx = 4;
    }
    MBOvlCall(-2, 3, 0x92);
    omOvlReturnEx(1);
}

// Set up all systems of a board with this background and these spaces.
void MBDInit(s32 backNo, s16 masuFileNo, s32 mapBackNo, s32 unused) {
    LoadBackgroundData(FE2310_ROM_START);
    if (backNo >= 0) {
        LoadBackgroundIndex(backNo);
    }

    LoadInitialSpaceTextures();

    if (masuFileNo >= 0) {
        LoadBoardSpaces(0xA, masuFileNo);
    }

    MBMapFullInit(mapBackNo);
    MBModelInit();
    MBPlayerModelInit();
    MBPlayerModelLowOn();
    MBSprSetInit();
    MBStatusInit();
    MBCoinChangeInit();
    MBMgCallInit();
    MBTelopInit();
    MBDiceInit();
    HuWinInit();
    mbExitReq = -1;
    mbExitWipeType = 0;
    mbExitMusFadeF = 0;
    MBScissorFullSet();
}

// Shut down everything that MBDInit started.
void MBDExit(void) {
    MBDiceKillAll();
    MBTelopClose();
    MBMgCallClose();
    MBCoinChangeKill();
    MBStatusClose();
    HuWinAllKill();
    MBSprSetCloseAll();
    MBPlayerClose();
    MBModelClose();
    MBMapFullClose();
    FreeBoardSpaces();
    FreeSpaceTexturesWrapper();
    MBBackKill();
    MBBackClose();
}

// Start a new game on a board: turns, stars, counters and flags. A continued game keeps them.
void MBSaveInit(void) {
    GW_PLAYER* player;
    GW_SYSTEM* system = &GwSystem;
    s32 i;

    mbMgNum1P = 0;
    mbMgNum1vs3 = 0;
    mbMgNum2vs2 = 0;
    mbMgNum4P = 0;
    mbDicePlusNum = 0;
    mbDiceMinusNum = 0;
    mbDiceFastNum = 0;
    mbDiceSlowNum = 0;
    mbDiceWarpNum = 0;
    mbYobidasiNum = 0;
    mbTurnStep = 0;
    mbDiceMoveNum = 0;
    mbKakusiMasuNo = -1;
    MBMgCallHisInit();
    MBItemWarpBlockSwapInit();
    if (_CheckFlag(FLAG_BOARD_LOADED) == 0) {
        system->chosenStarSpaceIndex = 0;
        system->currentTurn = 1;
        system->curPlayerIndex = 0;
        system->mgNo = 0;
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            switch (system->playType) {
                case 0:
                    system->maxTurns = 20;
                    break;
                case 1:
                    system->maxTurns = 35;
                    break;
                case 2:
                    system->maxTurns = 50;
                    break;
            }
        } else {
            switch (system->playType) {
                case 0:
                    system->maxTurns = 10;
                    break;
                case 1:
                    system->maxTurns = 20;
                    break;
                case 2:
                    system->maxTurns = 30;
                    break;
            }            
        }
        system->saveSetting = 0;
        system->minigameExplanation = 0;
        system->messageSpeed = 1;
        
        for (i = 0; i < MAX_PLAYERS; i++) {
            player = GetPlayerStruct(i);
            player->stars = 0;
            player->poisoned_flag = 0;
            player->coins_total = 0;
            player->coins_max = 0;
            player->happening_count = 0;
            player->red_count = 0;
            player->blue_count = 0;
            player->minigame_count = 0;
            player->chance_count = 0;
            player->mushroom_count = 0;
            player->bowser_count = 0;
        }
        
        for (i = 0; i < ARRAY_COUNT(GwCommon.boardWork); i++) {
            GwCommon.boardWork[i] = 0;
        }

        ClearBoardFeatureFlag(0x46);
        ClearBoardFeatureFlag(0x47);
        ClearBoardFeatureFlag(0x48);
        ClearBoardFeatureFlag(0x49);
        ClearBoardFeatureFlag(0x4A);
        ClearBoardFeatureFlag(0x4B);
        ClearBoardFeatureFlag(0x4C);
        ClearBoardFeatureFlag(0x4F);
        ClearBoardFeatureFlag(0x50);
        ClearBoardFeatureFlag(0x51);
        ClearBoardFeatureFlag(0x52);
        ClearBoardFeatureFlag(0x53);
        ClearBoardFeatureFlag(0x54);
        ClearBoardFeatureFlag(0x55);
        ClearBoardFeatureFlag(0x56);
        ClearBoardFeatureFlag(0x57);
        ClearBoardFeatureFlag(0x58);
        ClearBoardFeatureFlag(0x59);
        ClearBoardFeatureFlag(0x5A);
        ClearBoardFeatureFlag(0x5B);
        ClearBoardFeatureFlag(0x5C);
        ClearBoardFeatureFlag(0x5D);
        ClearBoardFeatureFlag(FLAG_LAST_TURNS);
        ClearBoardFeatureFlag(FLAG_STAR_MOVES);
        ClearBoardFeatureFlag(FLAG_KOOPA_BONUS_GIVEN);
        ClearBoardFeatureFlag(FLAG_STAR_ROUND_DONE);
        ClearBoardFeatureFlag(FLAG_STAR_BOUGHT);
        ClearBoardFeatureFlag(FLAG_BOARD_LOADED);
    }
}


// 1 follow the current player, 2 a fixed position, 4 a given vector, 3 stay put.
void MBCameraFocusModeSet(s16 value) {
    mbCameraFocusMode = value;
}

// What the camera follows: 1 the current player, 2 a fixed place, 3 nothing.
s16 MBCameraFocusModeGet(void) {
    return mbCameraFocusMode;
}

// Set the place the camera looks at in mode 2.
void MBCameraFocusPosSet(Vec3f* pos) {
    mbCameraFocusPos = *pos;
}

// Moves the view every frame to what the camera follows.
void sMBCameraFocusProc(void) {
    Vec2f pos;
    while (1) {
        switch (mbCameraFocusMode) {
        case 1:
            MBCameraPos3DSet(&GwPlayer[GwSystem.curPlayerIndex].player_obj->coords);
            break;
        case 2:
            MBCameraPos3DSet(&mbCameraFocusPos);
            break;
        case 3:
            MBCameraPos2DGet(&pos);
            MBCameraPos2DSet(&pos);
            break;
        }
        HuPrcVSleep();    
    }
}

// Pass the turn to the next player. After the fourth a new turn starts.
void MBNextPlayerTurn(void) {
    GW_SYSTEM *system = &GwSystem;

    system->curPlayerIndex++;
    if (system->curPlayerIndex >= 4) {
        system->curPlayerIndex = 0;
        system->currentTurn++;
        if (system->currentTurn >= 99) {
            system->currentTurn = 99;
        }
    }
}

    
//     if (++GwSystem.curPlayerIndex >= 4) {
//         gameStatus->curPlayerIndex = 0;
//         gameStatus->currentTurn++;
//         if (gameStatus->currentTurn >= 0x63) {
//             gameStatus->currentTurn = 0x63;
//         }
//     }
// }

// Returns 1 when the last turn before the last five ends.
s32 sMBLast5TurnsCheck(void) {
    GW_SYSTEM *system = &GwSystem;
    if (_CheckFlag(FLAG_STADIUM) != 0) {
        return 0;
    }
    if (system->curPlayerIndex == 3 && system->maxTurns >= 0 && system->maxTurns - system->currentTurn == 5) {
        return 1;
    }
    return 0;
}

// GOTO-REVIEW: the endless loop of the process. Tried: while, for and do loops, which give other registers.
// Waits for the request to leave the board, fades out, and lists the overlays that come next.
void sMBExitProc(void) {
    s16 *boardNo;

    do {
        HuPrcVSleep();
    } while (WipeStatGet() != 0);
loop:
    HuPrcVSleep();
    boardNo = &GwSystem.curBoardIndex;
    if (omSysExitReq != 0 || mbExitReq >= 0) {
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        if (mbExitMusFadeF != 0) {
            HuAudSeqFadeOut(90);
        }
        InitFadeOut(mbExitWipeType, 16);
        HuPrcSleep(17);
        MBDExit();
        if (mbExitReq & 0x20) {
            switch (*boardNo) {
                default:
                    if (GetSumOfPlayerStars() != 0) {
                        mbOvlExitF = 1;
                        if (GwSystem.curBoardIndex == 7 && _CheckFlag(FLAG_ETERNAL_RESULT) == 0) {
                            MBOvlCall(0x63, 0, 0x94);
                        }
                        MBOvlCall(0x41, 0, 0x92);
                        MBOvlCall(0x42, 0, 0x92);
                    } else {
                        MBOvlCall(0x43, 0, 0x92);
                    }
                    break;
                case 9:
                    MBOvlCall(0x80, 0, 0x92);
                    break;
            }
            MBDOvlCallClose();
        }
        if (mbExitReq & 1) {
            if (sMBLast5TurnsCheck() != 0) {
                MBOvlCall(0x3F, 0, 0x92);
            }
            MBNextPlayerTurn();
        }
        if (mbExitReq & 2) {
            MBOvlCall(0x6F, 0, 0x94);
        }
        if (mbExitReq & 8) {
            MBOvlCall(mbExitOvlId, mbExitOvlEvent, 0x92);
        }
        ClearBoardFeatureFlag(FLAG_BOWSER_GAME);
        omOvlReturnEx(1);
        omOvlKill();
        HuPrcVSleep();
    }
    goto loop;
}

// Play the sound of the space a player stops on.
void sMBMasuSePlay(s16 spaceType) {
    switch (--spaceType) {
    case 3:
    case 5:
        PlaySound(0x4E);
        break;
    case 0:
        PlaySound(0x30);
        break;
    case 1:
        PlaySound(0x31);
        break;
    case 8:
        PlaySound(0x61);
        break;
    case 2:
    case 7:
        PlaySound(0x60);
        break;
    case 4:
        PlaySound(0x5B);
        break;
    }
}

// Mario Party 2: MBMain. The turn continues after an overlay was loaded: each saved step jumps to where the turn was left.
// GOTO-REVIEW: "step2" to "step9" continue a turn after another overlay ran; "roll" repeats the roll after a good mushroom.
// The turns of the players. The turn continues after an overlay was loaded: each saved step jumps to where the turn was left.
void sMBMainProc(void) {
    GW_SYSTEM *system = &GwSystem;
    Process *process = HuPrcCurrentGet();
    GW_PLAYER *player;
    BoardSpace *space;
    Vec3f rot;
    s16 spaceIdx;
    s16 win;
    s16 turns;
    s32 help;
    s32 help2;
    s32 help3;
    s32 i;
    s32 count;
    s32 mult;
    s32 won;
    s32 lost;

    while (TRUE) {
        if ((mbTurnStep == 0 || mbTurnStep == 1) && system->curPlayerIndex == 0) {
            for (i = 0; i < 4; i++) {
                player = GetPlayerStruct(i);
                player->turn_status = 0;
                player->flags &= ~2;
            }
            if (system->maxTurns >= 0) {
                turns = system->maxTurns - system->currentTurn + 1;
                if (turns < 6) {
                    if (turns > 0 && _CheckFlag(FLAG_STADIUM) == 0) {
                        SetBoardFeatureFlag(FLAG_LAST_TURNS);
                    }
                }
            }
            if (_CheckFlag(FLAG_BOARD_LOADED) == 0) {
                switch ((s8) system->saveSetting) {
                    case 1:
                        system->saveSetting = 0;
                    case 2:
                        SetBoardFeatureFlag(FLAG_BOARD_SAVED);
                        SetBoardFeatureFlag(FLAG_BOARD_SAVE_EXISTS);
                        win = CreateTextWindow(88, 108, 13, 1);
                        HuWinBGTPLvlSet(win, 0);
                        LoadStringIntoWindow(win, (void *) 0x178, -1, -1);
                        HuWinMesSpeedSet(win, 0);
                        while (HuWinStatGet(win) != 0) {
                            HuPrcVSleep();
                        }
                        MBSaveBoardWrite();
                        HuWinMesClear(win);
                        LoadStringIntoWindow(win, (void *) 0x179, -1, -1);
                        HuWinMesSpeedSet(win, 0);
                        WaitForTextConfirmation(win);
                        HuWinKill(win);
                        break;
                }
            }
            ClearBoardFeatureFlag(FLAG_BOARD_LOADED);
            mbMasuEventResult = ExecuteEventForSpace(-2, 7);
        }
        for (i = 0; i < 4; i++) {
            player = GetPlayerStruct(i);
            MBStatusColorSet(i, player->turn_status);
            if (player->poisoned_flag != 0) {
                SetPlayerAnimation(i, 4, 2);
            }
        }
        if (_CheckFlag(FLAG_STADIUM) == 0 && _CheckFlag(FLAG_ITEM_USE_KAKUSI) != 0 && mbKakusiMasuNo == -1) {
            mbKakusiMasuNo = GetRandomChanceSpace();
        }
        player = GetPlayerStruct(system->curPlayerIndex);
        spaceIdx = PLAYER_SPACE(player);
        space = BoardSpaceGet(spaceIdx);
        // Back from another overlay
        if (mbTurnStep != 0 && mbTurnStep != 1) {
            while (WipeStatGet() != 0) {
                HuPrcVSleep();
            }
            MBBackThreadPriSet();
            MBCameraScrollDivSet(3.0f);
            mbPauseEnableF = 1;
            switch (mbTurnStep) {
                case 2:
                    goto step2;
                case 3:
                    goto step3;
                case 4:
                    goto step4;
                case 5:
                    goto step5;
                case 6:
                    goto step6;
                case 7:
                    goto step7;
                case 8:
                    goto step8;
                case 9:
                    goto step9;
            }
        } else {
            MBBackThreadPriSet();
            MBCameraScrollDivSet(3.0f);
            ExecuteEventForSpace(-4, 7);
            HuPrcChildLink(process, MBScissorWipeInCreate());
            HuPrcChildWatch();
        }
        HuPrcSleep(4);
        MBPlayerVibrate(-1, 3);
        HuPrcChildLink(process, MBTelopCreate(system->curPlayerIndex));
        HuPrcChildWatch();
        ExecuteEventForSpace(-5, 7);
        // Poisoned: the player misses this turn.
        if (player->poisoned_flag != 0) {
            player->poisoned_flag--;
            win = CreateTextWindow(30, 60, 23, 1);
            LoadStringIntoWindow(win, (void *) 0x17C, -1, -1);
            HuWinMesSpeedSet(win, 0);
            PlaySound(0x100);
            ShowTextWindow(win);
            sMBWinInputExec(win, player->player_index);
            HideTextWindow(win);
            SetPlayerLandedSpaceType(-1, space->spaceType);
            MBStatusColorSet(system->curPlayerIndex, player->turn_status);
        } else {
        roll:
            help = MBHelpWinCreate(2, 0xA0, 1);
            help2 = MBHelpWinCreate(3, 0xAE, 1);
            help3 = MBHelpWinCreate(0xB, 0xBC, 1);
            mbPlayerBtnF = 1;
            mbPauseEnableF = 1;
            MBItemWarpBlockSwapInit();
            HuPrcChildLink(process, MBDiceRollCreate(system->curPlayerIndex));
            HuPrcChildWatch();
            mbPlayerBtnF = 0;
            MBHelpWinKill(help);
            MBHelpWinKill(help2);
            MBHelpWinKill(help3);
            mbDiceMoveNum = MBDiceRollValueGet(system->curPlayerIndex);
            if (MBItemWarpBlockSwapPlayerGet() != -1) {
                MBItemWarpBlockSwapCreate();
                sMBMasuSePlay(BoardSpaceGet(PLAYER_SPACE(player))->spaceType);
            } else {
                SetPlayerAnimation(-1, 0, 2);
                // One pass for each space that the player walks
                while (mbDiceMoveNum != 0) {
                    if ((u16) BoardSpaceGet(GetAbsSpaceIndexFromChainSpaceIndex(player->next_chain, player->next_space))->flags & 0x8000) {
                        CharFXPlay(0x127, 0);
                        SetPlayerAnimation(-1, 2, 0);
                        player->player_obj->velY = 40.0f;
                        player->player_obj->gravity = -4.0f;
                        MBPlayerPosMoveSet(system->curPlayerIndex, 20);
                    } else {
                        if (player->player_obj->motion != 0) {
                            SetPlayerAnimation(-1, 0, 2);
                        }
                        MBPlayerPosStepSet(system->curPlayerIndex, 19.0f);
                    }
                    player->cur_chain = player->next_chain;
                    player->cur_space = player->next_space;
                    player->next_space++;
                    spaceIdx = PLAYER_SPACE(player);
                    space = BoardSpaceGet(spaceIdx);
                    SetCurrentSpaceIndex(spaceIdx);
                    switch (space->spaceType) {
                        case 1:
                        case 2:
                        case 3:
                        case 4:
                        case 6:
                        case 8:
                        case 9:
                            MBDiceNumberDec(system->curPlayerIndex);
                            mbDiceMoveNum--;
                            SetSpaceStepAnim(spaceIdx);
                            break;
                    }
                    if (mbDiceMoveNum != 0) {
                        switch (space->spaceType) {
                            case 1:
                            case 2:
                            case 3:
                            case 4:
                            case 6:
                            case 8:
                            case 9:
                                PlaySound(0x2F);
                                break;
                            case 5:
                                PlaySound(0x5B);
                                break;
                        }
                    } else {
                        sMBMasuSePlay(space->spaceType);
                    }
                    mbMasuEventResult = ExecuteEventForSpace(spaceIdx, 1);
                    if (mbExitReq >= 0) {
                        SetPlayerAnimation(-1, -1, 2);
                        mbTurnStep = 2;
                        HuPrcSleep(-1);
                    step2:
                        if (mbMasuEventResult & 1) {
                            mbMasuEventResult = ExecuteEventForSpace(GetCurrentSpaceIndex(), 2);
                            if (mbExitReq >= 0) {
                                mbTurnStep = 3;
                                HuPrcSleep(-1);
                            }
                        }
                    step3:
                        if (mbMasuEventResult & 2) {
                            mbDiceMoveNum = 0;
                        } else {
                            MBDiceNumberDisp(system->curPlayerIndex);
                        }
                    }
                }
            }
            SetPlayerAnimation(-1, -1, 2);
            spaceIdx = PLAYER_SPACE(player);
            switch (BoardSpaceGet(spaceIdx)->spaceType) {
                case 4:
                    MBPlayerVibrate(-1, 0);
                    player->happening_count++;
                    break;
                case 2:
                    player->red_count++;
                    break;
                case 1:
                    player->blue_count++;
                    break;
                case 3:
                    player->minigame_count++;
                    break;
                case 6:
                    MBPlayerVibrate(-1, 0);
                    player->chance_count++;
                    break;
                case 8:
                    player->mushroom_count++;
                    break;
                case 9:
                    player->bowser_count++;
                    break;
            }
            MBItemWarpBlockSwapInit();
            mbTurnStep = 4;
            mbMasuEventResult = ExecuteEventForSpace(spaceIdx, 3);
            if (mbExitReq >= 0) {
                HuPrcSleep(-1);
            step4:
                if (mbMasuEventResult & 1) {
                    mbMasuEventResult = ExecuteEventForSpace(GetCurrentSpaceIndex(), 4);
                    if (mbExitReq >= 0) {
                        mbTurnStep = 5;
                        HuPrcSleep(-1);
                    }
                }
            step5:
                HuPrcSleep(30);
            }
            if (MBItemWarpBlockSwapPlayerGet() != -1) {
                MBItemWarpBlockSwapCreate();
            }
            MBVecForwardSet(&rot);
            MBVecTurnCreate(&player->player_obj->rot, &rot, &player->player_obj->rot, 8);
            spaceIdx = PLAYER_SPACE(player);
            space = BoardSpaceGet(spaceIdx);
            if (mbKakusiMasuNo == spaceIdx) {
                mbYobidasiNum++;
                win = CreateTextWindow(56, 60, 18, 1);
                LoadStringIntoWindow(win, (void *) 0x180, -1, -1);
                HuWinMesSpeedSet(win, 0);
                ShowTextWindow(win);
                sMBWinInputExec(win, player->player_index);
                HideTextWindow(win);
                help = MBHelpWinCreate(2, 0xA0, 1);
                HuPrcChildLink(process, MBDiceYobidasiRollCreate(system->curPlayerIndex));
                HuPrcChildWatch();
                MBHelpWinKill(help);
                switch (MBDiceYobidasiResultGet(system->curPlayerIndex)) {
                    case 0:
                        MBExitOvlSet(0x65, 0, 1);
                        break;
                    case 1:
                        MBExitOvlSet(0x60, 0, 1);
                        break;
                    case 2:
                        MBExitOvlDataSet(0x45, 0, 3, 1);
                        break;
                }
                mbKakusiMasuNo = -1;
                mbTurnStep = 7;
                HuPrcSleep(-1);
            }
        step7:
            SetPlayerLandedSpaceType(-1, space->spaceType);
            MBStatusColorSet(system->curPlayerIndex, player->turn_status);
            switch (space->spaceType) {
                case 1:
                    if (_CheckFlag(FLAG_STADIUM) != 0) {
                        HuPrcSleep(20);
                    } else {
                        mult = (_CheckFlag(FLAG_LAST_TURNS) != 0) ? 2 : 1;
                        won = mult * 3;
                        ShowPlayerCoinChange(system->curPlayerIndex, won);
                        MBCoinTakeCreate(system->curPlayerIndex, won);
                        HuPrcSleep(30);
                    }
                    break;
                case 2:
                    if (_CheckFlag(FLAG_STADIUM) == 0) {
                        MBPlayerVibrate(-1, 2);
                        mult = (_CheckFlag(FLAG_LAST_TURNS) != 0) ? 2 : 1;
                        lost = -(mult * 3);
                        ShowPlayerCoinChange(system->curPlayerIndex, lost);
                        MBCoinTakeCreate(system->curPlayerIndex, lost);
                        HuPrcSleep(30);
                    } else {
                        HuPrcSleep(20);
                    }
                    break;
                case 3:
                    mbPauseEnableF = 0;
                    HuPrcSleep(8);
                    HuPrcChildLink(process, MBMgCall1PCreate(system->curPlayerIndex));
                    HuPrcChildWatch();
                    mbTurnStep = 6;
                    mbExitReq = 2;
                    mbExitMusFadeF = 1;
                    mbMgNum1P++;
                    HuPrcSleep(-1);
                step6:
                    HuPrcSleep(30);
                    break;
                case 9:
                    MBPlayerVibrate(-1, 3);
                    mbTurnStep = 8;
                    MBExitOvlDataSet(0x46, 0, 3, 1);
                    HuPrcSleep(-1);
                step8:
                    HuPrcSleep(30);
                    break;
                case 8:
                    if (player->poisoned_flag == 0) {
                        help = MBHelpWinCreate(2, 0xA0, 1);
                        HuPrcChildLink(process, MBDiceKinokoRollCreate(system->curPlayerIndex));
                        HuPrcChildWatch();
                        MBHelpWinKill(help);
                        if (MBDiceKinokoResultGet(system->curPlayerIndex) == 1) {
                            // The good mushroom: roll again
                            MBDPlayerMotionShiftCur(-1, 5, 0, 6, 0);
                            HuPrcSleep(12);
                            CharFXPlayPlayer(0x451, player->player_index);
                            while (MBMotionCheck(player->player_obj) == 0) {
                                HuPrcVSleep();
                            }
                            MBDiceNumberKill(system->curPlayerIndex);
                            goto roll;
                        }
                        win = CreateTextWindow(60, 150, 18, 1);
                        LoadStringIntoWindow(win, (void *) 0x17B, -1, -1);
                        HuWinMesSpeedSet(win, 0);
                        ShowTextWindow(win);
                        sMBWinInputExec(win, player->player_index);
                        HideTextWindow(win);
                        MBDPlayerMotionShiftCur(-1, 3, 0, 6, 0);
                        HuPrcSleep(9);
                        CharFXPlayPlayer(0x44A, player->player_index);
                        player->poisoned_flag = 1;
                        MBDiceNumberKill(system->curPlayerIndex);
                        HuPrcSleep(40);
                    }
                    break;
            }
            mbTurnStep = 9;
            mbMasuEventResult = ExecuteEventForSpace(spaceIdx, 5);
            if (mbExitReq >= 0) {
                HuPrcSleep(-1);
            step9:
                HuPrcSleep(30);
            }
        }
        mbPauseEnableF = 0;
        // All players had their turn: play the minigame of the turn.
        if (system->curPlayerIndex >= 3) {
            HuPrcChildLink(process, MBMgCallCreate());
            HuPrcChildWatch();
            if (system->mgNo >= 0) {
                mbTurnStep = 0;
                if (system->maxTurns >= 0 && system->currentTurn >= system->maxTurns) {
                    mbExitReq = 0x20 | 2 | 1;
                } else {
                    mbExitReq = 2 | 1;
                }
                mbExitMusFadeF = 1;
                i = 0; // number of players on a blue space
                for (count = 0; count < 4; count++) {
                    i += MBStatusColorGet(count) == 1;
                }
                switch (i) {
                    case 0:
                    case 4:
                        mbMgNum4P++;
                        break;
                    case 1:
                    case 3:
                        mbMgNum1vs3++;
                        break;
                    case 2:
                        mbMgNum2vs2++;
                        break;
                }
                HuPrcSleep(-1);
            }
            MBStatusDispMoveSet(3);
            while (MBStatusMoveCheck() != 0) {
                HuPrcVSleep();
            }
            if (system->maxTurns >= 0 && system->currentTurn >= system->maxTurns) {
                mbPauseEnableF = 0;
                HuPrcChildLink(process, MBTelopGameEndCreate());
                HuPrcChildWatch();
                mbExitReq = 0x20;
                mbExitMusFadeF = 1;
                HuPrcSleep(-1);
            }
        }
        if (sMBLast5TurnsCheck() != 0) {
            mbTurnStep = 0;
            mbExitReq = 1;
            HuPrcSleep(-1);
        }
        HuPrcSleep(4);
        HuPrcChildLink(process, MBScissorWipeOutCreate());
        HuPrcChildWatch();
        MBNextPlayerTurn();
        for (i = 0; i < 4; i++) {
            MBPlayerModelKill(i);
            MBPlayerModelDefaultCreate(i);
            player = GetPlayerStruct(i);
            MBModelTempAllocFree(player->player_obj);
            player->player_obj->flags |= 2;
            MBPlayerPosMasuSet(i, PLAYER_SPACE(player));
            MBPlayerForwardSet(i);
        }
        MBCameraViewSnap(NULL);
        mbTurnStep = 1;
    }
}

// Only the choice of an item, then back to the overlay before.
void sMBItemSelProc(void) {
    HuPrcVSleep();
    MBBackThreadPriSet();
    MBCameraScrollDivSet(3.0f);
    MBItemSelExec(GwPlayer[GwSystem.curPlayerIndex].port); //TODO: what arg type should this take?
    MBDExit();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// Waits for the buttons that open the pause menu, the options or the map
void sMBPadProc(void) {
    Vec2f pos;
    s32 curPlayer;
    s32 port;
    s32 i;

    while (TRUE) {
        HuPrcVSleep();
        if (WipeStatGet() != 0 || mbPauseEnableF == 0 || WipeState == 3) {
            continue;
        }
        curPlayer = GetCurrentPlayerIndex();
        for (i = 0; i < 4; i++) {
            if (ContDStkTrg[i] & START_BUTTON) {
                MBDiceSoundStop(curPlayer);
                MBCameraPos2DGet(&pos);
                MBCameraPos2DSet(&pos);
                islandPause_Create(i);
                MBDiceSoundResume(curPlayer);
                break;
            }
            if (PlayerIsCPU(i) == 0) {
                port = GwPlayer[i].port;
                if (i == curPlayer && mbPlayerBtnF != 0) {
                    if (ContDStkTrg[port] & B_BUTTON) {
                        MBDiceSoundStop(i);
                        MBItemSelExec(port);
                        MBDiceSoundResume(i);
                        break;
                    }
                    if (mbPlayerBtnF != 0 && (ContDStkTrg[port] & R_TRIG)) {
                        MBDiceSoundStop(curPlayer);
                        MBItemViewExec(port);
                        MBDiceSoundResume(curPlayer);
                        break;
                    }
                }
            }
        }
    }
}

// Entry point: set the board up and start the loop.
void MBStart(s32 startNo) {
    GW_PLAYER *player;
    Process *process;
    s16 spaceNo;
    s32 i;

    for (i = 0; i < 4; i++) {
        player = GetPlayerStruct(i);
        spaceNo = GetAbsSpaceIndexFromChainSpaceIndex(player->cur_chain, player->cur_space);
        MBPlayerPosMasuSet(i, spaceNo);
    }
    MBBackDecodeFast();
    MBCameraScrollDivSet(1.0f);
    MBCameraSpeedSet(-1.0f);
    Hu3DBackClearSet(1);

    // 0 plays the board, 1 only shows the map, 2 shows the board without the status boxes.
    switch ((u32)startNo) {
        case 0:
            switch (mbTurnStep) {
                case 0:
                case 1:
                    SetFadeInTypeAndTime(WIPE_FADE, 0);
                    MBScissorClosedSet();
                    break;
                default:
                    SetFadeInTypeAndTime(WIPE_LAST, 16);
                    break;
            }
            MBCameraPos3DSet(&GwPlayer[GwSystem.curPlayerIndex].player_obj->coords);
            omAddPrcObj(sMBMainProc, 0xEFFF, 0, 0);
            omAddPrcObj(sMBExitProc, 0x1005, 0, 0);
            process = omAddPrcObj(sMBPadProc, 0x1005, 0, 0);
            omPrcSetStatBit(process, OM_STAT_NO_ALL_PAUSE);
            mbPlayerBtnF = 0;
            mbPauseEnableF = 0;
            omAddPrcObj(sMBCameraFocusProc, 0x1005, 0, 0);
            MBCameraFocusModeSet(1);
            if (HuSndMusVolGet() < 0x7F) {
                MBMusicFadeUp();
            }
            break;
        case 1:
            MBCameraPos3DSet(&GwPlayer[GwSystem.curPlayerIndex].player_obj->coords);
            for (i = 0; i < 4; i++) {
                MBStatusColorSet(i, GetPlayerStruct(i)->turn_status);
            }
            process = omAddPrcObj(sMBItemSelProc, 0x1005, 0, 0);
            omPrcSetStatBit(process, OM_STAT_NO_ALL_PAUSE);
            mbPlayerBtnF = 1;
            break;
        case 2:
            MBStatusHideAll();
            MBCameraFocusModeSet(0);
            break;
    }
}

// Run every entry of an overlay's event table that matches the event number.
// Mario Party 2: ovlEventCall
void ExecBoardScene(board_overlay_entrypoint* entry, s16 event) {
    if (entry->index < 0) {
        return;
    }
    for (; entry->index >= 0; entry++) {
        if (entry->index == event) {
            entry->fn();
        }
    }       
}

// Ask to leave the board for another overlay.
void MBExitOvlDataSet(s32 ovlId, s32 event, s32 wipeType, s32 fadeF) {
    mbExitOvlId = ovlId;
    mbExitOvlEvent = event;
    mbExitReq = 8;
    mbExitWipeType = wipeType;
    mbExitMusFadeF = fadeF;
}

// Ask to leave the board and call another overlay, with a wipe of the given kind.
void MBExitOvlSet(s32 ovlId, s16 event, s16 wipeType) {
    MBExitOvlDataSet(ovlId, event,  wipeType, 0);
}

// Unused in the game: leave the board and do not come back.
void MBExitReturnSet(s16 wipeType, s16 musicFadeF) {
    mbExitReq = 0x10;
    mbExitWipeType = wipeType;
    mbExitMusFadeF = musicFadeF;
    MBDOvlCallClose();
}

// Reload the background tiles and jump the camera to pos (the current player if NULL).
void MBCameraViewSnap(Vec3f *coords) {
    f32 div;
    f32 speed;

    MBBackDecodeStop();
    MBBackDecodeStart();
    speed = MBCameraSpeedGet();
    MBCameraSpeedSet(-1.0f);
    div = MBCameraScrollDivGet();
    MBCameraScrollDivSet(1.0f);
    MBBackDecodeFast();

    if (coords == NULL) {
        coords = &GetPlayerStruct(-1)->player_obj->coords;
    }

    MBCameraPos3DSet(coords);
    HuPrcVSleep();
    MBBackThreadPriSet();
    MBCameraScrollDivSet(div);
    MBCameraSpeedSet(speed);
}
