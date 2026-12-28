// Mini-Game Island: start of the game, the walk over the map, the camera and the change to other overlays.
// Mario Party 2: part of the Mini-Game Coaster.

#include "common.h"
#include "engine/process.h"
#include "game/island.h"
#include "5CDB0.h"
#include "spaces.h"

void island_OvlCall(s32 overlay, s16 event, u16 stat);
extern omOvlHisData islandOvlHis[];
extern s16 islandovlhisidx;

void island_SaveLoad(void);
void SLLoadIsland(void);
extern s16 islandMgIndex;
extern s16 islandMgLevel;

void island_CameraFocusPosSet(Vec *pos);
extern Vec islandCameraFocusPos;

#define ISLAND_EXIT_OVL 2 // run the overlay of island_ExitOvlDataSet

void island_ExitOvlDataSet(s32 ovlId, s32 event, s32 wipeType, s32 fadeF);
extern s32 islandExitOvlId;
extern s16 islandExitOvlEvent;

void island_Exit(void);
void MBPlayerClose(void);
void MBModelClose(void);
void FreeSpaceTexturesWrapper(void);

#define ISLAND_EXIT_END 8 // leave Minigame Island for good

void island_ExitEndSet(s16 wipeType, s16 fadeF);

extern s16 islandOvlWorldF;
extern s16 islandOvlEvent;

void island_ExitProc(void);

#define ISLAND_EXIT_WORLD 4 // go to another world

void island_ExitWorldSet(s32 world, s32 event, s32 wipeType, s32 musFadeF);

extern IslandWork D_800F37B7; // One byte before GwQuest. Seen from here, its flags are GwQuest.mgFlag.

void island_FlagSet(s32 flag);

// Mario Party 2: coaster_OvlCall

void island_StateInit(void);
void island_FlagClear(s32 flag);
void MBPlayerModelLowOn(void);
void MBScissorFullSet(void);
void MBSprSetInit(void);
void islandStatus_Create(void);
void island_MgWinCheck(void);
void islandStatus_Kill(void);
void MBSprSetCloseAll(void);
void island_MainProc(void);
void MBMusicFadeUp(void);
s8 HuSndMusVolGet(void);

s32 islandWorldOvlTbl[] = { 114, 115, 116, 117, 118 };

// Puts an overlay on the list of overlays to go to.
// Mario Party 2: coaster_OvlCall
void island_OvlCall(s32 overlay, s16 event, u16 stat) {
    omOvlHisData *his = &islandOvlHis[islandovlhisidx++];

    his->overlayID = overlay;
    his->event = event;
    his->stat = stat;
    if (islandovlhisidx >= 5) {
        islandovlhisidx = 4;
    }
}

// Starts a game of the Minigame Island.
// Mario Party 2: coaster_OvlCallInit
void island_OvlCallInit(void) {
    SetBoardFeatureFlag(FLAG_ISLAND);
    if (island_FlagCheck(1) != 0) {
        island_FlagSet(4);
    } else {
        island_FlagClear(4);
    }
    islandOvlWorldF = 1;
    islandovlhisidx = 0;
    islandOvlEvent = 2;
    if (island_FlagCheck(4) == 0) {
        island_OvlCall(0x78, 0, 0x92);
        island_OvlCall(0x72, 1, 0x92);
    }
    island_StateInit();
    island_FlagClear(4);
    ClearBoardFeatureFlag(FLAG_ISLAND_MG_WON);
}

// Goes to the next overlay on the list, or to the map of the current world.
// Mario Party 2: coaster_OvlCallExec
void island_OvlCallExec(void) {
    omOvlHisData *overlay;

    if (islandovlhisidx != 0) {
        islandovlhisidx--;
        overlay = &islandOvlHis[islandovlhisidx];
        omOvlCallEx(overlay->overlayID, overlay->event, overlay->stat);
    } else if (islandOvlWorldF != 0) {
        if (island_FlagCheck(5) != 0) {
            island_FlagClear(5);
            SetBoardFeatureFlag(FLAG_ISLAND_MG_WON);
        }
        omOvlCallEx(islandWorldOvlTbl[GwQuest.mapNo], islandOvlEvent, 0x92);
        islandOvlEvent = 2;
    } else {
        ClearBoardFeatureFlag(FLAG_ISLAND);
        omOvlReturnEx(1);
    }
}

// Lets island_OvlCallExec leave the game once its list is empty.
// Mario Party 2: coaster_OvlEnd
void island_OvlEnd(void) {
    islandOvlWorldF = 0;
}

// Start again on the first map with a new game.
void island_RestartCall(void) {
    island_FlagClear(4);
    ClearBoardFeatureFlag(FLAG_ISLAND_MG_WON);
    island_StateInit();
    island_OvlCall(0x72, 1, 0x92);
}

// Loads the saved game of the Minigame Island.
// Mario Party 2: coaster_SaveLoad
void island_SaveLoad(void) {
    SLLoadIsland();
    islandMgIndex = -1;
    islandMgLevel = -1;
}

// Set up a map with this background and these spaces.
void island_Init(s32 backNo, s16 masuFileNo) {
    LoadBackgroundData(D_FE2310);
    if (backNo >= 0) {
        LoadBackgroundIndex(backNo);
    }
    LoadInitialSpaceTextures();
    if (masuFileNo >= 0) {
        LoadBoardSpaces(0xA, masuFileNo);
        ChangeSpaceTextures(2);
    }
    GwPlayer->character = GwQuest.charNo;
    MBModelInit();
    MBPlayerModelInit();
    MBPlayerModelLowOn();
    MBSprSetInit();
    HuWinInit();
    islandStatus_Create();
    islandExitReq = -1;
    islandExitWipeType = 0;
    islandExitMusFadeF = 0;
    island_MgWinCheck();
    MBScissorFullSet();
}

// Removes everything of the map.
// Mario Party 2: coaster_Exit
void island_Exit(void) {
    islandStatus_Kill();
    HuWinAllKill();
    MBSprSetCloseAll();
    MBPlayerClose();
    MBModelClose();
    FreeBoardSpaces();
    FreeSpaceTexturesWrapper();
    MBBackKill();
    MBBackClose();
}

void island_MgSet(s16 index);

void island_PlayerPosLoad(void);

// Set the state for the map. A new game starts with three lives and without coins.
void island_StateInit(void) {
    s32 i;

    D_800ED5DC = 0;
    D_800ED5DE = -1;
    D_800ED5E3 = 0;
    island_MgSet(-1);
    island_PlayerPosLoad();
    islandLastSpace = -1;
    if (island_FlagCheck(4) == 0) {
        D_800F37BA = 0;
        D_800F37C4 = 0;
        D_800F37BB = 3;
        for (i = 0; i < 57; i++) {
            if (i != 0) {
                island_FlagClear(i);
            }
        }
        for (i = 0; i < 4; i++) {
            GetPlayerStruct(i)->coins = 0;
        }
    }
}

// Set what the camera follows: 1 the player, 2 a fixed place, 3 nothing.
void island_CameraFocusModeSet(u16 mode) {
    islandCameraFocusMode = mode;
}

// Unused in the game: what the camera follows.
s16 island_CameraFocusModeGet(void) {
    return islandCameraFocusMode;
}

// Unused in the game: set the place the camera looks at in mode 2.
void island_CameraFocusPosSet(Vec *pos) {
    islandCameraFocusPos = *pos;
}

// Moves the view every frame to what the camera follows.
void island_CameraFocusProc(void) {
    Vec2f pos;
    while (1) {
        switch (islandCameraFocusMode) {
        case 1:
            MBCameraPos3DSet(&GwPlayer[GwSystem.curPlayerIndex].player_obj->coords);
            break;
        case 2:
            MBCameraPos3DSet(&islandCameraFocusPos);
            break;
        case 3:
            MBCameraPos2DGet(&pos);
            MBCameraPos2DSet(&pos);
            break;
        }
        HuPrcVSleep();    
    }
}

// Process: waits for a request to leave the map, fades out and goes.
// Mario Party 2: coaster_ExitProc
void island_ExitProc(void) {
    do {
        HuPrcVSleep();
    } while (WipeStatGet() != 0);

    while (1) {
        HuPrcVSleep();
        if (omSysExitReq == 0 && islandExitReq < 0) {
            continue;
        }
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        if (islandExitMusFadeF != 0) {
            HuAudSeqFadeOut(0x5A);
        }
        InitFadeOut(islandExitWipeType, 0x10);
        HuPrcSleep(0x11);
        island_Exit();
        if (islandExitReq & 0x10) {
            island_OvlEnd();
        }
        if (islandExitReq & 1) {
            island_OvlCall(0x6F, 0, 0x94);
        }
        if (islandExitReq & 2) {
            island_OvlCall(islandExitOvlId, islandExitOvlEvent, 0x92);
        }
        ClearBoardFeatureFlag(FLAG_BOWSER_GAME);
        omOvlReturnEx(1);
        omOvlKill();
        HuPrcVSleep();
    }
}

void island_MoveInit(void);
s32 ExecuteEventForSpace(s16 index, s16 activationType);
void island_MoveDefaultAdd(void);
void island_ArrowCreate(s16 skipSpace);
void island_ArrowKill(void);
s16 island_MgWinCreate(void *arg0);
s16 island_ChoiceWinExec(s32 mess);
void island_PlayerForwardSet(void);
s16 MBPadStickTiltCheck(s16 arg0, f32 arg1);
s32 island_MoveSelGet(u16 *chain, u16 *space);
void MBPlayerPosMoveSet(s16 arg0, s32 arg1);
void MBPlayerPosStepSet(s16 arg0, f32 arg1);

// GOTO-REVIEW: "restart" repeats the loop from inside the wait for the stick, which "again" repeats.
// The player walks from space to space with the stick, and A starts the minigame of a space.
void island_MainProc(void) {
    u16 chain;
    u16 space;
    GW_PLAYER *player;
    BoardSpace *boardSpace;
    s16 index;
    s16 win;
    s16 choice;
    s8 shown;
    s16 canShow;
    s16 connected;
    GW_SYSTEM *system = &GwSystem;

    shown = 0;
    player = GetPlayerStruct(0);
    MBBackThreadPriSet();
    MBCameraScrollDivSet(3.0f);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    island_FlagClear(3);
restart:
    while (1) {
        system->mgNo = -1;
        index = GetAbsSpaceIndexFromChainSpaceIndex(player->cur_chain, player->cur_space);
        boardSpace = BoardSpaceGet(index);
        island_MoveInit();
        islandMasuEventResult = ExecuteEventForSpace(index, 1);
        island_MoveDefaultAdd();
        connected = 0;
        if (islandMasuEventResult & 2) {
            island_ArrowCreate(islandLastSpace);
            shown = 1;
            connected = 1;
        }
        canShow = connected;
again:
        HuPrcVSleep();
        if (ContBtnTrg[player->port] & 0x8000) {
            if (shown) {
                shown = 0;
                island_ArrowKill();
            }
            islandMasuEventResult = ExecuteEventForSpace(index, 3);
            if (islandMasuEventResult & 1) {
                goto restart;
            }
            if (islandExitReq >= 0) {
                HuPrcSleep(-1);
            }
            if (system->mgNo >= 0) {
                win = island_MgWinCreate(NULL);
                choice = island_ChoiceWinExec(0);
                HuWinKill(win);
                if (choice == 0) {
                    islandExitReq = 1;
                    islandExitMusFadeF = 1;
                    islandExitWipeType = 1;
                    island_PlayerForwardSet();
                    HuPrcSleep(-1);
                }
            } else if (system->mgNo == -2) {
                win = island_MgWinCreate(NULL);
                choice = island_ChoiceWinExec(0);
                HuWinKill(win);
                if (choice == 0) {
                    island_ExitOvlDataSet(0x79, 0, 1, 0);
                    island_PlayerForwardSet();
                    HuPrcSleep(-1);
                } else if (canShow & (shown ^ 1)) {
                    island_ArrowCreate(islandLastSpace);
                    shown = 1;
                }
            }
        }
        if (MBPadStickTiltCheck(player->port, 50.0f) == 0) {
            goto again;
        }
        if (island_MoveSelGet(&chain, &space) == 0) {
            goto again;
        }
        if (boardSpace->spaceType == 2 && GetAbsSpaceIndexFromChainSpaceIndex(chain, space) != islandLastSpace) {
            goto again;
        }
        if (shown) {
            shown = 0;
            island_ArrowKill();
        }
        islandLastSpace = index;
        player->next_chain = chain;
        player->next_space = space;
        index = GetAbsSpaceIndexFromChainSpaceIndex(chain, space);
        boardSpace = BoardSpaceGet(index);
        if ((u16) boardSpace->flags & 0x8000) {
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
        switch (boardSpace->spaceType) {
            case 1:
            case 2:
            case 3:
            case 4:
                SetSpaceStepAnim(index);
                PlaySound(0x2F);
                break;
        }
        if (boardSpace->spaceType == 2) {
            MBPlayerVibrate(-1, 0);
        }
        island_FlagSet(3);
    }
}

// Put the player on the map, fade in and start the processes.
void island_Start(void) {
    GW_PLAYER *player = GetPlayerStruct(0);

    MBPlayerPosMasuSet(0, GetAbsSpaceIndexFromChainSpaceIndex(player->cur_chain, player->cur_space));
    MBBackDecodeFast();
    MBCameraScrollDivSet(1.0f);
    MBCameraSpeedSet(-1.0f);
    Hu3DBackClearSet(1);
    SetFadeInTypeAndTime(0xFF, 0x10);
    MBCameraPos3DSet(&GwPlayer[GwSystem.curPlayerIndex].player_obj->coords);
    omAddPrcObj(island_MainProc, 0xEFFF, 0, 0);
    omAddPrcObj(island_ExitProc, 0x1005, 0, 0);
    omAddPrcObj(island_CameraFocusProc, 0x1005, 0, 0);
    island_CameraFocusModeSet(1);
    if (HuSndMusVolGet() < 0x7F) {
        MBMusicFadeUp();
    }
}

// Asks to leave the map for another overlay.
// Mario Party 2: coaster_ExitOvlDataSet
void island_ExitOvlDataSet(s32 ovlId, s32 event, s32 wipeType, s32 fadeF) {
    islandExitOvlId = ovlId;
    islandExitOvlEvent = event;
    islandExitReq = ISLAND_EXIT_OVL;
    islandExitWipeType = wipeType;
    islandExitMusFadeF = fadeF;
}

// Asks to leave the map for another world.
// Mario Party 2: coaster_ExitWorldSet
void island_ExitWorldSet(s32 world, s32 event, s32 wipeType, s32 musFadeF) {
    islandExitReq = ISLAND_EXIT_WORLD;
    GwQuest.mapNo = world;
    islandOvlEvent = event;
    islandExitWipeType = wipeType;
    islandExitMusFadeF = musFadeF;
}

// Unused in the game: leave the map and end the game on the island.
void island_ExitEndSet(s16 wipeType, s16 fadeF) {
    islandExitReq = ISLAND_EXIT_END;
    islandExitWipeType = wipeType;
    islandExitMusFadeF = fadeF;
    island_OvlEnd();
}

extern s8 D_800F37C5; // GwQuest.masuPathNo
extern s8 D_800F37C6; // GwQuest.masuNo
extern s8 D_800F37B8; // GwQuest.charNo

// Keep the player's place for the saved game.
void island_PlayerPosSave(void) {
    D_800F37C5 = GwPlayer[0].cur_chain;
    D_800F37C6 = GwPlayer[0].cur_space;
}

// Put the player back in the kept place.
void island_PlayerPosLoad(void) {
    GwPlayer->cur_chain = D_800F37C5;
    GwPlayer->cur_space = D_800F37C6;
    GwPlayer->character = D_800F37B8;
}

// Flag of the map of the slot car game
s32 island_FlagCheck(s32 flag) {
    return D_800F37B7.flags[flag / 8] & (1 << (flag % 8));
}

// Sets a flag of the game.
// Mario Party 2: coaster_FlagSet
void island_FlagSet(s32 flag) {
    GwQuest.mgFlag[flag / 8] |= (1 << flag % 8);
}

// Clears a flag of the game.
// Mario Party 2: coaster_FlagClear
void island_FlagClear(s32 flag) {
    GwQuest.mgFlag[flag / 8] &= ~(1 << flag % 8);
}