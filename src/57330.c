#include "common.h"
#include "spaces.h"

void MBItemSelExec(void* arg0);
void MBMgCallHisInit(void);                                  /* extern */
void MBItemWarpBlockSwapInit(void);                                  /* extern */
extern s32 mbTurnStep;
extern s16 mbDiceFastNum;
extern s16 mbDiceSlowNum;
extern s16 mbMgNum2vs2;
extern s16 mbKakusiMasuNo;
extern s16 mbDiceMinusNum;
extern s16 mbDicePlusNum;
extern s16 mbMgNum1vs3;
extern s16 mbYobidasiNum;
extern s32 mbDiceMoveNum;
extern s16 mbMgNum4P;
extern s16 mbMgNum1P;
extern s16 mbDiceWarpNum;
extern s32 mbOvlCallIdTbl[];
extern s16 omovlhisidx;
extern s16 mbovlhisidx;
extern omOvlHisData mbOvlHis[];
extern s16 mbOvlBoardF;
extern s16 mbExitReq;
extern s16 mbExitWipeType;
extern s16 mbExitMusFadeF;
extern s16 mbOvlReturnF;
extern s16 mbOvlExitF;
extern s16 mbCameraFocusMode;
extern Vec3f mbCameraFocusPos;
extern s32 mbExitOvlId;
extern s16 mbExitOvlEvent;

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
void MBBackDecodeFast(void);
void MBBackThreadPriSet(void);
void MBBackDecodeStart(void);
void MBBackDecodeStop(void);
void MBCameraScrollDivSet(f32);
f32 MBCameraScrollDivGet(void);
void MBCameraSpeedSet(f32);
f32 MBCameraSpeedGet(void);

void MBOvlCall(s32 arg0, s16 arg1, s16 arg2) {
    omOvlHisData* history; //is this the correct struct??

    history = &mbOvlHis[mbovlhisidx++];
    
    if (arg0 != -2) {
        if (arg0 == -1) {
            arg0 = omovlhis[omovlhisidx].overlayID;
        }
    } else {
        arg0 = mbOvlCallIdTbl[GwSystem.curBoardIndex];
    }
    
    history->overlayID = arg0;
    history->event = arg1;
    history->stat = arg2;
    
    if (mbovlhisidx >= 5) {
        mbovlhisidx = 4;
    }
}

INCLUDE_ASM("asm/nonmatchings/57330", MBOvlCallInit);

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
    
    ClearBoardFeatureFlag(0x2C);
    
    if (mbOvlExitF != 0) {
        SetBoardFeatureFlag(0x36);
    } else {
        ClearBoardFeatureFlag(0x36);
    }
    omOvlReturnEx(1);
}

void MBDOvlCallClose(void) {
    mbOvlBoardF = 0;
}

s16 MBOvlReturnCheck(void) {
    return mbOvlReturnF;
}

void sMBOvlEventCall(s32 arg0) {
    mbOvlHis[mbovlhisidx].event = arg0;
    mbovlhisidx++;
    if (mbovlhisidx >= 5) {
        mbovlhisidx = 4;
    }
    MBOvlCall(-2, 3, 0x92);
    omOvlReturnEx(1);
}

void MBDInit(s32 arg0, s16 arg1, s32 arg2, s32 arg3) {
    LoadBackgroundData(FE2310_ROM_START);
    if (arg0 >= 0) {
        LoadBackgroundIndex(arg0);
    }

    LoadInitialSpaceTextures();

    if (arg1 >= 0) {
        LoadBoardSpaces(0xA, arg1);
    }

    MBMapFullInit(arg2);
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

void MBSaveInit(void) {
    GW_PLAYER* temp_v0;
    GW_SYSTEM* gameStatus = &GwSystem;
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
    if (_CheckFlag(0x41) == 0) {
        gameStatus->chosenStarSpaceIndex = 0;
        gameStatus->currentTurn = 1;
        gameStatus->curPlayerIndex = 0;
        gameStatus->mgNo = 0;
        if (_CheckFlag(0x2C) == 0) {
            switch (gameStatus->playType) {
                case 0:
                    gameStatus->maxTurns = 20;
                    break;
                case 1:
                    gameStatus->maxTurns = 35;
                    break;
                case 2:
                    gameStatus->maxTurns = 50;
                    break;
            }
        } else {
            switch (gameStatus->playType) {
                case 0:
                    gameStatus->maxTurns = 10;
                    break;
                case 1:
                    gameStatus->maxTurns = 20;
                    break;
                case 2:
                    gameStatus->maxTurns = 30;
                    break;
            }            
        }
        gameStatus->saveSetting = 0;
        gameStatus->minigameExplanation = 0;
        gameStatus->messageSpeed = 1;
        
        for (i = 0; i < MAX_PLAYERS; i++) {
            temp_v0 = GetPlayerStruct(i);
            temp_v0->stars = 0;
            temp_v0->poisoned_flag = 0;
            temp_v0->coins_total = 0;
            temp_v0->coins_max = 0;
            temp_v0->happening_count = 0;
            temp_v0->red_count = 0;
            temp_v0->blue_count = 0;
            temp_v0->minigame_count = 0;
            temp_v0->chance_count = 0;
            temp_v0->mushroom_count = 0;
            temp_v0->bowser_count = 0;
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
        ClearBoardFeatureFlag(0x42);
        ClearBoardFeatureFlag(0x43);
        ClearBoardFeatureFlag(0x4D);
        ClearBoardFeatureFlag(0x44);
        ClearBoardFeatureFlag(0x4E);
        ClearBoardFeatureFlag(0x41);
    }
}


void MBCameraFocusModeSet(s16 arg0) {
    mbCameraFocusMode = arg0;
}

s16 MBCameraFocusModeGet(void) {
    return mbCameraFocusMode;
}

void MBCameraFocusPosSet(Vec3f* arg0) {
    mbCameraFocusPos = *arg0;
}

void sMBCameraFocusProc(void) {
    Vec2f sp10;
    while (1) {
        switch (mbCameraFocusMode) {
        case 1:
            MBCameraPos3DSet(&GwPlayer[GwSystem.curPlayerIndex].player_obj->coords);
            break;
        case 2:
            MBCameraPos3DSet(&mbCameraFocusPos);
            break;
        case 3:
            MBCameraPos2DGet(&sp10);
            MBCameraPos2DSet(&sp10);
            break;
        }
        HuPrcVSleep();    
    }
}

INCLUDE_ASM("asm/nonmatchings/57330", MBNextPlayerTurn);

// void MBNextPlayerTurn(void) {
//     GW_SYSTEM* gameStatus = &GwSystem;
    
//     if (++GwSystem.curPlayerIndex >= 4) {
//         gameStatus->curPlayerIndex = 0;
//         gameStatus->currentTurn++;
//         if (gameStatus->currentTurn >= 0x63) {
//             gameStatus->currentTurn = 0x63;
//         }
//     }
// }

INCLUDE_ASM("asm/nonmatchings/57330", sMBLast5TurnsCheck);

INCLUDE_ASM("asm/nonmatchings/57330", sMBExitProc);

void sMBMasuSePlay(s16 arg0) {
    switch (--arg0) {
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

INCLUDE_ASM("asm/nonmatchings/57330", sMBMainProc);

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

INCLUDE_ASM("asm/nonmatchings/57330", sMBPadProc);

INCLUDE_ASM("asm/nonmatchings/57330", MBStart);

void ExecBoardScene(board_overlay_entrypoint* arg0, s16 arg1) {
    if (arg0->index < 0) {
        return;
    }
    for (; arg0->index >= 0; arg0++) {
        if (arg0->index == arg1) {
            arg0->fn();
        }
    }       
}

void MBExitOvlDataSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    mbExitOvlId = arg0;
    mbExitOvlEvent = arg1;
    mbExitReq = 8;
    mbExitWipeType = arg2;
    mbExitMusFadeF = arg3;
}

void MBExitOvlSet(s32 arg0, s16 arg1, s16 arg2) {
    MBExitOvlDataSet(arg0, arg1,  arg2, 0);
}

void MBExitReturnSet(s16 arg0, s16 arg1) {
    mbExitReq = 0x10;
    mbExitWipeType = arg0;
    mbExitMusFadeF = arg1;
    MBDOvlCallClose();
}

void MBCameraViewSnap(Vec3f *coords) {
    f32 temp_f20;
    f32 temp_f22;

    MBBackDecodeStop();
    MBBackDecodeStart();
    temp_f22 = MBCameraSpeedGet();
    MBCameraSpeedSet(-1.0f);
    temp_f20 = MBCameraScrollDivGet();
    MBCameraScrollDivSet(1.0f);
    MBBackDecodeFast();

    if (coords == NULL) {
        coords = &GetPlayerStruct(-1)->player_obj->coords;
    }

    MBCameraPos3DSet(coords);
    HuPrcVSleep();
    MBBackThreadPriSet();
    MBCameraScrollDivSet(temp_f20);
    MBCameraSpeedSet(temp_f22);
}
