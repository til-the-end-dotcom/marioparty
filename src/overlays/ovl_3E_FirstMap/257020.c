// First map: a guide explains the rules on a small board that plays by itself.

#include "engine/process.h"
#include "FirstMap.h"
#include "257020.h"

s32 ExecuteEventForSpace(s16 index, s16 activationType);
void MBDiceNumberDec(s32 arg0);
s32 MBDiceRollValueGet(s32 playerNo);
void MBPlayerPosStepSet(s16, f32);
void MBStatusPulseStop(s32 arg0);
Process *MBMgCallTutorialCreate();
void MBVsSprCreate(void);
void MBVsSprKill(void);
void MBMgCallClose(void);
void MBStatusHideAll(void);

void mbFirst_Link1(void);
void mbFirst_Link3(void);
void mbFirst_Link1End(void);
void mbFirst_ForkProc(void);

s16 mbFirst_CharTbl[] = { 3, 0, 1, 2 };
EventListEntry mbFirst_Link1EventList[] = { { 1, 1, mbFirst_Link1 }, { 0, 0, NULL } };
EventListEntry mbFirst_Link3EventList[] = { { 1, 1, mbFirst_Link3 }, { 0, 0, NULL } };
EventListEntry mbFirst_Link1EndEventList[] = { { 1, 1, mbFirst_Link1End }, { 0, 0, NULL } };
s16 mbFirst_ForkArrowTbl[] = { 13, 14, -1 };
s16 mbFirst_ForkComTbl[] = { 2, 1, 2, 2 };
EventListEntry mbFirst_ForkEventList[] = { { 1, 2, mbFirst_ForkProc }, { 0, 0, NULL } };

EventTableEntry mbFirst_MasuEventTbl[] = {
    { 30, mbFirst_Link1EventList },
    { 8, mbFirst_Link3EventList },
    { 17, mbFirst_Link3EventList },
    { 23, mbFirst_ForkEventList },
    { 31, mbFirst_Link1EndEventList },
    { -1, NULL }
};

s32 mbFirst_MasuSprFileTbl[] = { 0xA0028, 0xA0029, 0xA002A, 0xA002B, 0xA002C, 0xA002D, 0xA002E, 0xA002F };
s16 mbFirst_GuideMotTbl[] = { 0, 3, 7, 3, 10, 121, 10, 122 };
s16 mbFirst_GuideMotNo = -1;

// Event 0: set the board, then the start of a board game.
void mbFirst_StartOvl(void) {
    GwSystem.curBoardIndex = 8;
    omInitObjMan(0xA, 0);
    omOvlGotoEx(0x35, 0, 0x92);
}

// All players start at the first space and get the characters of the lesson.
void mbFirst_SaveInitOvl(void) {
    s32 i;

    omInitObjMan(0xA, 0);
    SetPlayerOntoChain(0, 0, 0);
    SetPlayerOntoChain(1, 0, 0);
    SetPlayerOntoChain(2, 0, 0);
    SetPlayerOntoChain(3, 0, 0);
    mbFirst_PlayerComSet();
    
    for (i = 0; i < MAX_PLAYERS; i++) {
        GetPlayerStruct(i)->character = mbFirst_CharTbl[i];
    }

    omOvlReturnEx(1);
}

// Make Toad's model.
void mbFirst_ToadCreate(void) {
    Object* obj;

    if (mbFirst_ToadObj == NULL) {
        obj = MBModelCreate(0x3A, NULL);
        MBModelTempAllocFree(obj);
        mbFirst_ToadObj = obj;
        obj->flags |= 2;
        MBModelCameraFace(obj);
        HuVecCopy3F(&obj->coords, &BoardSpaceGet(0x1C)->coords);
    }
}

// Set up Toad.
void mbFirst_ToadInit(void) {
    mbFirst_ToadObj = 0;
    mbFirst_ToadCreate();
}

// Make Koopa Troopa's model.
void mbFirst_KoopaTroopaCreate(void) {
    Object* obj;

    if (mbFirst_KoopaTroopaObj == NULL) {
        obj = MBModelCreate(0x39, NULL);
        MBModelTempAllocFree(obj);
        mbFirst_KoopaTroopaObj = obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &BoardSpaceGet(0x19)->coords);
    }
}

// Set up Koopa Troopa.
void mbFirst_KoopaTroopaInit(void) {
    mbFirst_KoopaTroopaObj = 0;
    mbFirst_KoopaTroopaCreate();
}

// Make the Boo's model.
void mbFirst_BooCreate(void) {
    Object* obj;

    if (mbFirst_BooObj == NULL) {
        obj = MBModelCreate(0x6AU, NULL);
        MBModelTempAllocFree(obj);
        mbFirst_BooObj = obj;
        obj->flags |= 2;
        HuVecCopyXYZ(&obj->xScale, 0.6f, 0.6f, 0.6f);
        obj->height = 100.0f;
        HuVecCopy3F(&obj->coords, &BoardSpaceGet(0x1B)->coords);
    }
}

// Set up the Boo.
void mbFirst_BooInit(void) {
    mbFirst_BooObj = 0;
    mbFirst_BooCreate();
}

// Make Bowser's model.
void mbFirst_BowserCreate(void) {
    Object* obj;

    if (mbFirst_BowserObj == NULL) {
        obj = MBModelCreate(0x3BU, NULL);
        MBModelTempAllocFree(obj);
        mbFirst_BowserObj = obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &BoardSpaceGet(0x1A)->coords);
    }
}

// Set up Bowser.
void mbFirst_BowserInit(void) {
    mbFirst_BowserObj = 0;
    mbFirst_BowserCreate();
}

// The way goes on at chain 1.
void mbFirst_Link1(void) {
    SetNextChainAndSpace(-1, 1, 0);
}

// The way goes on at chain 3.
void mbFirst_Link3(void) {
    SetNextChainAndSpace(-1, 3, 0);
}

// The way goes on at chain 1 (space 31).
void mbFirst_Link1End(void) {
    SetNextChainAndSpace(-1, 1, 0);
}

// Only waits for the camera. The other boards open the help windows here.
void mbFirst_HelpWinOpen(void) {
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    HuPrcSleep(3);
}

// Does nothing. The other boards close the help windows here.
void mbFirst_HelpWinClose(void) {
}

// The fork. The way of the computer players is fixed.
void mbFirst_ForkProc(void) {
    s32 sel, count, arrow, no;
    s32 i;

    SetPlayerAnimation(-1, -1, 2);
    mbFirst_HelpWinOpen();
    arrow = sMBArrowSelSpacesCreate(-1, mbFirst_ForkArrowTbl);
    MBArrowSelStart(arrow, -1, 0);
    if (PlayerIsCPU(-1) != 0) {
        no = GwCommon.boardWork[0]++;
        count = mbFirst_ForkComTbl[no];
        for (i = 0; i < count; i++) {
            MBArrowSelMesgSend(arrow, -2);
        }
        MBArrowSelMesgSend(arrow, -4);
    }
    
    sel = DirectionPrompt(arrow);
    MBArrowSelKill(arrow);
    mbFirst_HelpWinClose();
    
    if (sel != 0) {
        SetNextChainAndSpace(-1, 2, 0);
    }
    
    EndProcess(NULL);
}

// All four players are played by the computer.
void mbFirst_PlayerComSet(void) {
    s32 i;
    
    for (i = 0; i < 4; i++) {
        GetPlayerStruct(i)->flags |= 1;
    }
}

// Close the picture and wait for the end.
void mbFirst_WipeOut(void) {
    Process* process;

    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MBScissorWipeOutCreate());
    HuPrcChildWatch();
}

// Open the picture and wait for the end.
void mbFirst_WipeIn(void) {
    Process* process;

    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MBScissorWipeInCreate());
    HuPrcChildWatch();
}

// Show a big picture of a kind of space, in a frame.
void* mbFirst_MasuSprCreate(s16 type, s16 posX, s16 posY) {
    MBFirstMasuSpr* work;
    s16 framePosX;
    void* data;

    work = MallocTemp(8U);
    work->grpId = SprCreate(3, 0);
    data = DataRead(0xA0030);
    work->frameAnim = SprAnimRead(data);
    SprAnimSet(work->grpId, 0, work->frameAnim, 0);
    SprPrioSet(work->grpId, 0, 0xB);
    SprAttrSet(work->grpId, 0, 0x1000);
    framePosX = posX + 5;
    SprPosSet(work->grpId, 0, framePosX, posY);
    DataClose(data);
    data = DataRead(0xA0031);
    work->frameColorAnim = SprAnimRead(data);
    SprAnimSet(work->grpId, 1, work->frameColorAnim, 0);
    SprPrioSet(work->grpId, 1, 0xB);
    SprAttrSet(work->grpId, 1, 0x1000);
    SprPosSet(work->grpId, 1, framePosX, posY);
    HuSprAlphaSet(work->grpId, 1, 0xFF);
    HuSprColorSet(work->grpId, 1, 0xFF, 0xD3, 0x4F);
    DataClose(data);
    data = DataRead(mbFirst_MasuSprFileTbl[type]);
    work->masuAnim = SprAnimRead(data);
    SprAnimSet(work->grpId, 2, work->masuAnim, 0);
    SprPrioSet(work->grpId, 2, 0xA);
    SprAttrSet(work->grpId, 2, 0x1000);
    SprPosSet(work->grpId, 2, posX, posY);
    DataClose(data);
    return work;
}

// Remove this picture.
void mbFirst_MasuSprKill(MBFirstMasuSpr* work) {
    SprAnimKill(work->frameAnim);
    SprAnimKill(work->frameColorAnim);
    SprAnimKill(work->masuAnim);
    SprKill(work->grpId);
    FreeTemp(work);
}

// The view follows the current player, or stays at the space in CameraMasuNo.
void mbFirst_CameraProc(void) {
    mbFirst_CameraMasuNo = -1;
    
    SetFadeInTypeAndTime(2, 0x10);
    WipeColorSet(0xFF, 0xFF, 0xFF);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    
    MBBackThreadPriSet();
    MBCameraScrollDivSet(3.0f);
    MBCameraSpeedSet(4.0f);
    while (1) {
        if (mbFirst_CameraMasuNo < 0) {
            MBCameraPos3DSet(&GetPlayerStruct(CURRENT_PLAYER)->player_obj->coords);
        } else {
            MBCameraPos3DSet(&BoardSpaceGet(mbFirst_CameraMasuNo)->coords);
        }
        HuPrcVSleep();        
    }
}

// Show this space, or the current player with -1.
void mbFirst_CameraMasuSet(s16 masuNo) {
    mbFirst_CameraMasuNo = masuNo;
}

// Wait until the view has arrived.
void mbFirst_CameraWait(void) {
    HuPrcSleep(3);
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
}

// Forget the colors of the spaces where the players stand.
void mbFirst_TurnStatusInit(void) {
    GW_PLAYER* player;
    s32 i;

    for (i = 0; i < 4; i++) {
        player = GetPlayerStruct(i);
        player->turn_status = 0;
        player->flags &= ~0x2;
    }
}

// Show the colors of the players' boxes.
void mbFirst_StatusColorReset(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBStatusColorSet(i, GetPlayerStruct(i)->turn_status);
    }

}

// The next player's turn. Make the models new, because only the current player has the detailed one.
void mbFirst_PlayerNext(void) {
    GW_PLAYER* player;
    GW_SYSTEM* system = &GwSystem;
    s32 i;

    if (++system->curPlayerIndex >= 4) {
        system->curPlayerIndex = 0;
    }

    for (i = 0; i < 4; i++) {
        MBPlayerModelKill(i);
        MBPlayerModelDefaultCreate(i);
        player = GetPlayerStruct(i);
        MBModelTempAllocFree(player->player_obj);
        player->player_obj->flags |= 2;
        MBPlayerPosMasuSet(i, GetAbsSpaceIndexFromChainSpaceIndex(player->cur_chain, player->cur_space));
        MBPlayerForwardSet(i);
    }
}

// Move the view at once.
void mbFirst_CameraSnap(Vec3f* pos) {
    MBCameraViewSnap(pos);
}

// Show whose turn it is.
void mbFirst_TurnTelop(void) {
    Process* process;

    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MBTelopCreate(GwSystem.curPlayerIndex));
    HuPrcChildWatch();
}

// Roll the dice with a fixed result.
void mbFirst_DiceRoll(s16 value) {
    Process* process;
    GW_SYSTEM* system = &GwSystem;

    MBDiceRollValueForce(system->curPlayerIndex, value);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MBDiceRollCreate(system->curPlayerIndex));
    HuPrcChildWatch();
}

// The current player walks as many spaces as were rolled.
void mbFirst_PlayerMove(void) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player = GetPlayerStruct(-1);
    BoardSpace *space;
    Vec3f pos;
    s16 masuNo = 0;
    s16 steps = MBDiceRollValueGet(system->curPlayerIndex);

    SetPlayerAnimation(-1, 0, 2);
    while (steps != 0) {
        space = BoardSpaceGet(GetAbsSpaceIndexFromChainSpaceIndex(player->next_chain, player->next_space));
        if (player->player_obj->motion != 0) {
            SetPlayerAnimation(-1, 0, 2);
        }
        MBPlayerPosStepSet(system->curPlayerIndex, 19.0f);
        player->cur_chain = player->next_chain;
        player->cur_space = player->next_space;
        player->next_space++;
        masuNo = GetAbsSpaceIndexFromChainSpaceIndex(player->cur_chain, player->cur_space);
        space = BoardSpaceGet(masuNo);
        SetCurrentSpaceIndex(masuNo);
        switch (space->spaceType) {
            case SPACE_TYPE_BLUE:
            case SPACE_TYPE_RED:
            case SPACE_TYPE_MINIGAME:
            case SPACE_TYPE_HAPPENING:
            case SPACE_TYPE_CHANCE:
            case SPACE_TYPE_MUSHROOM:
            case SPACE_TYPE_BOWSER:
                steps--;
                MBDiceNumberDec(system->curPlayerIndex);
                SetSpaceStepAnim(masuNo);
                break;
        }
        if (steps != 0) {
            switch (space->spaceType) {
                case SPACE_TYPE_BLUE:
                case SPACE_TYPE_RED:
                case SPACE_TYPE_MINIGAME:
                case SPACE_TYPE_HAPPENING:
                case SPACE_TYPE_CHANCE:
                case SPACE_TYPE_MUSHROOM:
                case SPACE_TYPE_BOWSER:
                    PlaySound(0x2F);
                    break;
                case SPACE_TYPE_STAR:
                    PlaySound(0x5B);
                    break;
            }
        } else {
            switch (space->spaceType) {
                case SPACE_TYPE_HAPPENING:
                case SPACE_TYPE_CHANCE:
                    PlaySound(0x4E);
                    break;
                case SPACE_TYPE_BLUE:
                    PlaySound(0x30);
                    break;
                case SPACE_TYPE_RED:
                    PlaySound(0x31);
                    break;
                case SPACE_TYPE_BOWSER:
                    PlaySound(0x61);
                    break;
                case SPACE_TYPE_MINIGAME:
                case SPACE_TYPE_MUSHROOM:
                    PlaySound(0x60);
                    break;
                case SPACE_TYPE_STAR:
                    PlaySound(0x5B);
                    break;
            }
        }
        ExecuteEventForSpace(masuNo, 1);
    }
    SetPlayerAnimation(-1, -1, 2);
    ExecuteEventForSpace(masuNo, 3);
    MBVecForwardSet(&pos);
    MBVecTurnCreate(&player->player_obj->rot, &pos, &player->player_obj->rot, 8);
    MBStatusPulseStop(system->curPlayerIndex);
} //has rodata jump table

// Three coins more on a blue space, three less on a red one.
void mbFirst_MasuCoin(void) {
    GW_SYSTEM* system = &GwSystem;
    GW_PLAYER* player = GetPlayerStruct(CURRENT_PLAYER);
    BoardSpace* space = BoardSpaceGet(GetAbsSpaceIndexFromChainSpaceIndex(player->cur_chain, player->cur_space));

    SetPlayerLandedSpaceType(-1, space->spaceType);
    MBStatusColorSet(system->curPlayerIndex, player->turn_status);

    switch (space->spaceType) {
    case 1:
        ShowPlayerCoinChange(system->curPlayerIndex, 3);
        MBCoinTakeCreate(system->curPlayerIndex, 3);
        PlaySound(0x30);
        HuPrcSleep(30);
        return;
    case 2:
        ShowPlayerCoinChange(system->curPlayerIndex, -3);
        MBCoinTakeCreate(system->curPlayerIndex, -3);
        PlaySound(0x31);
        HuPrcSleep(30);
        return;
    }
}

// Roll the dice of the Mushroom Space with a fixed result.
void mbFirst_DiceKinokoRoll(s16 value) {
    Process* process;
    GW_SYSTEM* system = &GwSystem;

    MBDiceRollValueForce(system->curPlayerIndex, value);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MBDiceKinokoRollCreate(system->curPlayerIndex));
    HuPrcChildWatch();
}

// Remove the number of the dice.
void mbFirst_DiceKill(void) {
    MBDiceNumberKill(GwSystem.curPlayerIndex);
}

// The guide says something. Wait for the button.
void mbFirst_GuideMes(Object* guide, void* mes) {
    LoadStringIntoWindow(guide->modelNo, mes, -1, -1);
    HuWinStyledOpen(guide->modelNo, 1);
    MBDlgWinChoiceWait(guide->modelNo);
    HuWinStyledClose(guide->modelNo, 1);
    HuWinMesClear(guide->modelNo);
}

// The guide jumps on the spot.
void mbFirst_GuideJump(Object** guide) {
    Object* obj;

    obj = *guide;
    obj->velY = 20.0f;
    obj->gravity = -3.0f;
    MBMotionSet(*guide, 0, 0U);
    HuPrcSleep(3);

    while (!(MBMotionCheck(*guide))) {
        HuPrcVSleep();
    }
    
    MBMotionSet(*guide, -1, 2);
}

// The guide jumps to another height on the screen.
void mbFirst_GuideJumpMove(MBGuide* guide, s16 posY) {
    Object* obj;
    s32 i;
    s16 pos;
    s16 step;

    pos = guide->y;
    obj = guide->obj;
    obj->velY = 20.0f;
    obj->gravity = -2.5f;
    MBMotionSet(guide->obj, 0, 0);
    step = (posY - pos) / 14;

    for (i = 0; i < 14; i++) {
        pos = guide->y;
        MBGuidePosSet(guide, pos + step);
        HuPrcVSleep();
    }
    
    MBGuidePosSet(guide, posY);
    
    while (!(MBMotionCheck(guide->obj))) {
        HuPrcVSleep();
    }
    
    MBMotionSet(guide->obj, -1, 2);
}

// Plays a motion of the guide once, when one is asked for.
void mbFirst_GuideMotProc(void) {
    Process* process = HuPrcCurrentGet();
    Object** guide = process->user_data;

    while (1) {
        HuPrcVSleep();
        if (mbFirst_GuideMotNo == -1) {
            continue;
        }
        
        MBMotionSet(*guide, mbFirst_GuideMotNo, 0);
        mbFirst_GuideMotNo = -1;
        
        while (!(MBMotionCheck(*guide))) {
            HuPrcVSleep();
        }
        
        MBMotionSet(*guide, -1, 2);
    }
}

// Ask for a motion of the guide.
void mbFirst_GuideMotSet(s32 motNo) {
    mbFirst_GuideMotNo = motNo;
}

// The whole lesson: eight turns with all kinds of spaces, the minigames, then Toad, Boo, Koopa Troopa and Bowser.
void mbFirst_MainProc(void) {
    Process *process;
    MBFirstMasuSpr *masuSpr;

    process = HuPrcCurrentGet();
    GwCommon.boardWork[0] = 0;
    mbFirst_PlayerComSet();
    mbFirst_Guide = MBGuideCreate(mbFirst_GuideMotTbl);
    MBModelTempAllocFree(mbFirst_Guide->obj);
    MBGuidePosSet(mbFirst_Guide, 0x4A);
    omAddPrcObj(mbFirst_GuideMotProc, 0x4800, 0, 0)->user_data = mbFirst_Guide;
    HuWinAttrChange(mbFirst_Guide->winId, 0x40, 0x40);
    mbFirst_TurnStatusInit();
    mbFirst_StatusColorReset();
    HuPrcSleep(3);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(3);
    mbFirst_GuideJump(&mbFirst_Guide->obj);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x214);
    mbFirst_TurnTelop();
    mbFirst_DiceRoll(1);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x215);
    mbFirst_PlayerMove();
    mbFirst_GuideMotSet(1);
    HuPrcVSleep();
    masuSpr = mbFirst_MasuSprCreate(0, 0x64, 0x64);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x216);
    mbFirst_MasuSprKill(masuSpr);
    mbFirst_MasuCoin();
    mbFirst_WipeOut();
    mbFirst_PlayerNext();
    mbFirst_CameraSnap(NULL);
    mbFirst_WipeIn();
    mbFirst_StatusColorReset();
    mbFirst_TurnTelop();
    mbFirst_DiceRoll(4);
    mbFirst_PlayerMove();
    mbFirst_GuideMotSet(1);
    HuPrcVSleep();
    masuSpr = mbFirst_MasuSprCreate(1, 0x64, 0x64);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x217);
    mbFirst_MasuSprKill(masuSpr);
    mbFirst_MasuCoin();
    mbFirst_WipeOut();
    mbFirst_PlayerNext();
    mbFirst_CameraSnap(NULL);
    mbFirst_WipeIn();
    mbFirst_StatusColorReset();
    mbFirst_TurnTelop();
    mbFirst_DiceRoll(6);
    mbFirst_PlayerMove();
    mbFirst_GuideMotSet(1);
    HuPrcVSleep();
    masuSpr = mbFirst_MasuSprCreate(2, 0x64, 0x64);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x218);
    mbFirst_MasuSprKill(masuSpr);
    mbFirst_MasuCoin();
    mbFirst_WipeOut();
    mbFirst_PlayerNext();
    mbFirst_CameraSnap(NULL);
    mbFirst_WipeIn();
    mbFirst_StatusColorReset();
    mbFirst_TurnTelop();
    mbFirst_DiceRoll(9);
    mbFirst_PlayerMove();
    mbFirst_GuideMotSet(1);
    HuPrcVSleep();
    masuSpr = mbFirst_MasuSprCreate(3, 0x64, 0x64);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x219);
    mbFirst_MasuSprKill(masuSpr);
    mbFirst_MasuCoin();
    HuPrcSleep(0x1E);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x21A);
    mbFirst_WipeOut();
    mbFirst_PlayerNext();
    mbFirst_CameraSnap(NULL);
    mbFirst_WipeIn();
    mbFirst_TurnStatusInit();
    mbFirst_StatusColorReset();
    mbFirst_TurnTelop();
    mbFirst_DiceRoll(7);
    mbFirst_PlayerMove();
    mbFirst_GuideMotSet(1);
    HuPrcVSleep();
    masuSpr = mbFirst_MasuSprCreate(4, 0x64, 0x64);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x21C);
    mbFirst_MasuSprKill(masuSpr);
    mbFirst_MasuCoin();
    mbFirst_WipeOut();
    mbFirst_PlayerNext();
    mbFirst_CameraSnap(NULL);
    mbFirst_WipeIn();
    mbFirst_StatusColorReset();
    mbFirst_TurnTelop();
    mbFirst_DiceRoll(6);
    mbFirst_PlayerMove();
    mbFirst_GuideMotSet(1);
    HuPrcVSleep();
    masuSpr = mbFirst_MasuSprCreate(7, 0x64, 0x64);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x21D);
    mbFirst_MasuSprKill(masuSpr);
    mbFirst_MasuCoin();
    mbFirst_WipeOut();
    mbFirst_PlayerNext();
    mbFirst_CameraSnap(NULL);
    mbFirst_WipeIn();
    mbFirst_StatusColorReset();
    mbFirst_TurnTelop();
    mbFirst_DiceRoll(8);
    mbFirst_PlayerMove();
    mbFirst_GuideMotSet(1);
    HuPrcVSleep();
    masuSpr = mbFirst_MasuSprCreate(6, 0x64, 0x64);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x21E);
    mbFirst_MasuSprKill(masuSpr);
    mbFirst_MasuCoin();
    mbFirst_DiceKinokoRoll(4);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x220);
    mbFirst_DiceKill();
    mbFirst_DiceKinokoRoll(3);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x221);
    mbFirst_DiceKill();
    mbFirst_WipeOut();
    mbFirst_PlayerNext();
    mbFirst_CameraSnap(NULL);
    mbFirst_WipeIn();
    mbFirst_StatusColorReset();
    mbFirst_GuideJump(&mbFirst_Guide->obj);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x222);
    mbFirst_TurnTelop();
    mbFirst_DiceRoll(6);
    mbFirst_PlayerMove();
    mbFirst_MasuCoin();
    MBStatusDispMoveSet(4);
    mbFirst_GuideJumpMove((Object *) mbFirst_Guide, -0x28);
    while (MBStatusMoveCheck() != 0) {
        HuPrcVSleep();
    }
    mbFirst_GuideMotSet(2);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x223);
    HuPrcChildLink(process, MBMgCallTutorialCreate());
    HuPrcChildWatch();
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x224);
    MBStatusColorSet(0, 1);
    MBStatusColorSet(1, 1);
    MBStatusColorSet(2, 1);
    MBStatusColorSet(3, 1);
    MBStatusDispMoveSet(2);
    MBVsSprCreate();
    while (MBStatusMoveCheck() != 0) {
        HuPrcVSleep();
    }
    mbFirst_GuideMotSet(2);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x225);
    MBVsSprKill();
    MBStatusColorSet(0, 2);
    MBStatusColorSet(1, 1);
    MBStatusColorSet(2, 2);
    MBStatusColorSet(3, 1);
    MBStatusDispMoveSet(2);
    MBVsSprCreate();
    while (MBStatusMoveCheck() != 0) {
        HuPrcVSleep();
    }
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x226);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x227);
    MBVsSprKill();
    MBStatusColorSet(0, 1);
    MBStatusColorSet(1, 2);
    MBStatusColorSet(2, 2);
    MBStatusColorSet(3, 2);
    MBStatusDispMoveSet(2);
    MBVsSprCreate();
    while (MBStatusMoveCheck() != 0) {
        HuPrcVSleep();
    }
    mbFirst_GuideMotSet(2);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x228);
    MBStatusColorSet(0, 1);
    MBStatusColorSet(1, 1);
    MBStatusColorSet(2, 1);
    MBStatusColorSet(3, 2);
    MBStatusDispMoveSet(2);
    MBVsSprCreate();
    while (MBStatusMoveCheck() != 0) {
        HuPrcVSleep();
    }
    mbFirst_GuideMotSet(2);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x229);
    HuPrcSleep(0xF);
    mbFirst_GuideJump(&mbFirst_Guide->obj);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x22A);
    MBVsSprKill();
    HuPrcSleep(1);
    GwSystem.mgNo = -1;
    MBMgCallListCreate(-1);
    MBMgCallListStart();
    MBStatusDispMoveSet(5);
    while (GwSystem.mgNo == -1) {
        HuPrcVSleep();
    }
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x22B);
    MBMgCallClose();
    MBStatusHideAll();
    mbFirst_GuideJumpMove((Object *) mbFirst_Guide, 0x69);
    mbFirst_GuideJump(&mbFirst_Guide->obj);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x22C);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x22D);
    mbFirst_CameraMasuSet(0x1C);
    mbFirst_CameraWait();
    mbFirst_GuideMotSet(1);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x22E);
    PlaySound(0x466);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x22F);
    mbFirst_CameraMasuSet(0x1B);
    mbFirst_CameraWait();
    mbFirst_GuideMotSet(1);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x232);
    PlaySound(0x90);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x233);
    mbFirst_CameraMasuSet(0x19);
    mbFirst_CameraWait();
    mbFirst_GuideMotSet(1);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x230);
    PlaySound(0x432);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x231);
    mbFirst_CameraMasuSet(0x1A);
    mbFirst_CameraWait();
    mbFirst_GuideMotSet(1);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x234);
    PlaySound(0xA0);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x235);
    mbFirst_GuideJump(&mbFirst_Guide->obj);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x236);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x237);
    HuPrcSleep(0x1E);
    mbFirst_GuideJump(&mbFirst_Guide->obj);
    mbFirst_GuideMes((Object *) mbFirst_Guide, (void *) 0x238);
    HuAudSeqFadeOut(0x3C);
    InitFadeOut(2, 0x10);
    WipeColorSet(0xFF, 0xFF, 0xFF);
    HuPrcSleep(0x10);
    MBGuideKill(mbFirst_Guide);
    MBDExit();
    MBDOvlCallClose();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// Ask whether to stop the lesson. Returns 1 for yes.
s16 mbFirst_QuitWinExec(s32 padNo) {
    s16 sel;
    s16 win;
    void* data;
    MBSprSet* spr;

    HuAudSeqVolSet(0x60);
    spr = MBSprSetCreate(1, 0);
    data = DataRead(0xA012A);
    *spr->model = SprAnimRead(data);
    SprAnimSet(spr->spriteGroup, 0, *spr->model, 0);
    SprPrioSet(spr->spriteGroup, 0, 9);
    SprAttrSet(spr->spriteGroup, 0, 0x1000);
    SprPosSet(spr->spriteGroup, 0, 0xA0, 0x78);
    SprScaleSet(spr->spriteGroup, 0, 40.0f, 30.0f);
    HuSprColorAlphaSet(spr->spriteGroup, 0, 0, 0, 0, 0xC0);
    DataClose(data);
    win = HuWinCreate(0x49, 0x4B, 0xB8, 0x4C, 0, 0);
    HuWinPriSet(win, 5);
    HuWinBGTPLvlSet(win, 0);
    HuWinColorTblSet(win);
    LoadStringIntoWindow(win, (void* )0x209, -1, -1);
    HuWinMesSpeedSet(win, 0);

    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    
    HuWinPadMaskSet(win, (0x10000 << padNo) >> 0x10);
    sel = HuWinChoiceWait(win, 0, 0);
    HuWinKill(win);
    HuAudSeqVolSet(0x7F);
    MBSprSetKill(spr);
    return sel == 1;
}

// Waits for START. Pauses the lesson and asks whether to stop.
void mbFirst_QuitProc(void) {
    Vec2f pos;
    s32 playerNo;
    s32 i;

    while (1) {
        HuPrcVSleep();
        if (WipeStatGet() != 0) {
            continue;
        }
        if (WipeState == 3) {
            continue;
        }
    
        playerNo = GetCurrentPlayerIndex();
    
        for (i = 0; i < 4; i++) {
            if (ContDStkTrg[i] & 0x1000) {
                MBDiceSoundStop(playerNo);
                MBCameraPos2DGet(&pos);
                MBCameraPos2DSet(&pos);
                HuWinPauseF = 1;
                omAllPause();
                HmfPauseF = 1;
                if (mbFirst_QuitWinExec(i) != 0) {
                    HuAudSeqFadeOut(0x5A);
                    InitFadeOut(0, 0x10);
                    HuPrcSleep(0x11);
                    MBDExit();
                    MBDOvlCallClose();
                    omOvlReturnEx(1);
                    omOvlKill();
                    HuPrcVSleep();                
                }
                
                HmfPauseF = 0;
                omAllResume();
                HuWinPauseF = 0;
                MBDiceSoundResume(playerNo);
                break;
            }
        }        
    }
}

// Set up the board of the lesson and start it.
void mbFirst_MainOvl(void) {
    GW_PLAYER* player;
    s32 i;
    s16 masuNo;

    PlayMusic(0x2A);
    InitCameras(2);
    omInitObjMan(0x50, 0x28);
    omSysObjInit();
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 300.0f);
    MBDInit(0x4D, 0x4D, 0, 0);
    MBPlayerModelDefaultCreate(0);
    MBPlayerModelDefaultCreate(1);
    MBPlayerModelDefaultCreate(2);
    MBPlayerModelDefaultCreate(3);

    for (i = 0; i < 4; i++) {
        player = GetPlayerStruct(i);
        MBModelTempAllocFree(player->player_obj);
        player->player_obj->flags |= 2;
        player->coins = 0xA;
    }

    mbFirst_ToadInit();
    mbFirst_KoopaTroopaInit();
    mbFirst_BooInit();
    mbFirst_BowserInit();
    EventTableHydrate(mbFirst_MasuEventTbl);
    
    for (i = 0; i < 4; i++) {
        player = GetPlayerStruct(i);
        masuNo = GetAbsSpaceIndexFromChainSpaceIndex(player->cur_chain, player->cur_space);
        MBPlayerPosMasuSet(i, masuNo);
        MBPlayerForwardSet(i);
    }
    
    MBBackDecodeFast();
    MBCameraScrollDivSet(1.0f);
    MBCameraSpeedSet(-1.0f);
    MBCameraPos3DSet(&GetPlayerStruct(CURRENT_PLAYER)->player_obj->coords);
    omAddPrcObj(mbFirst_MainProc, 0x1005, 0, 0);
    omAddPrcObj(mbFirst_CameraProc, 0x1005, 0, 0);
    omPrcSetStatBit(omAddPrcObj(mbFirst_QuitProc, 0x1005, 0, 0), 0x80);
}

