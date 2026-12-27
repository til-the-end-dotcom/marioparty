// Eternal Star (eighth board): seven stars with Baby Bowsers, and the warps that lead to other places each round.

#include "EternalStar.h"

Vec4f mb8_NextStarScissor = {0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT};
s16 mb8_StarFlagTbl[] = {0x0046, 0x0047, 0x0048, 0x0049, 0x004A, 0x004B, 0x004C};
s16 mb8_StarMasuTbl[] = {0x0055, 0x0054, 0x0053, 0x0052, 0x0051, 0x0050, 0x004F};
s16 mb8_BabyBowserMasuTbl[] = {0x0001, 0x0009, 0x0008, 0x0007, 0x0006, 0x0005, 0x0004};
s32 mb8_TalkMotTbl[] = {0x00000001, 0x000A00E8};
s16 mb8_BabyBowserPosMasuTbl[] = {0x0001, 0x0009, 0x0008, 0x0007, 0x0006, 0x0005, 0x0004, 0x0000};
s16 mb8_BabyBowserFlagTbl[] = {0x0046, 0x0047, 0x0048, 0x0049, 0x004A, 0x004B, 0x004C};
MB8IconOfs mb8_BabyBowserIconOfsTbl[] = {
    {2, 8},
    {-2, 2},
    {3, -1},
    {5, 0},
    {7, 0},
    {0, -5},
    {4, -5}
};
s16 mb8_BooMasuTbl[] = {0};
s32 mb8_BowserMotTbl[] = {0x00000001, 0x000A006C};
DecisionTreeNonLeafNode mb8_Com01Tree[4] = { { 5, {0x00000001}, {0x00005541} }, { 5, {0x00000002}, {0x00005A46} }, {5, {0x00000004}, {0x00005F4B} }, { 0, {0x00000000}, {0x00006450} } };
DecisionTreeNonLeafNode mb8_Com02Tree[4] = { { 5, {0x00000001}, {0x00005041} }, { 5, {0x00000002}, {0x00005546} }, {5, {0x00000004}, {0x00005A4B} }, { 0, {0x00000000}, {0x00005F55} } };
DecisionTreeNonLeafNode mb8_Com03Tree[4] = { { 5, {0x00000001}, {0x00004650} }, { 5, {0x00000002}, {0x00004B55} }, {5, {0x00000004}, {0x0000505A} }, { 0, {0x00000000}, {0x0000555F} } };
DecisionTreeNonLeafNode mb8_Com12Tree[4] = { { 5, {0x00000001}, {0x00005541} }, { 5, {0x00000002}, {0x00005041} }, {5, {0x00000004}, {0x00004B3C} }, { 0, {0x00000000}, {0x00004637} } };
DecisionTreeNonLeafNode mb8_Com13Tree[4] = { { 5, {0x00000001}, {0x00004B5A} }, { 5, {0x00000002}, {0x00004650} }, {5, {0x00000004}, {0x00004146} }, { 0, {0x00000000}, {0x00003C3C} } };
DecisionTreeNonLeafNode mb8_Com23Tree[4] = { { 5, {0x00000001}, {0x0000141E} }, { 5, {0x00000002}, {0x00000A1E} }, {5, {0x00000004}, {0x00000514} }, { 0, {0x00000000}, {0x0000000A} } };
DecisionTreeNonLeafNode mb8_ComEvenTree[1] = { { 0, {0x00000000}, {0x00003232} } };
s16 (*mb8_ComSelTbl[16])() = {mb8_ComSelEven, mb8_ComSel01, mb8_ComSel02, mb8_ComSel03, mb8_ComSel10, mb8_ComSelEven, mb8_ComSel12, mb8_ComSel13, mb8_ComSel20, mb8_ComSel21, mb8_ComSelEven, mb8_ComSel23, mb8_ComSel30, mb8_ComSel31, mb8_ComSel32, mb8_ComSelEven};
s32 mb8_ForkComPartTree[] = {0x05000000, 0x00000001, 0x00015541, 0x05000000, 0x00000002, 0x00015A46, 0x05000000, 0x00000004, 0x00015F4B, 0x00000000, 0x00000000, 0x00016450};
DecisionTreeNonLeafNode mb8_Fork1ComTree[2] = { { 6, {(u32) mb8_ComFork1Sel}, {0x00016464} },               { 0, {0x00000000},           {0x00006464} } };
DecisionTreeNonLeafNode mb8_Fork2ComTree[3] = { { 2, {0x00000004},   {(u32) mb8_ForkComPartTree} },  { 6, {(u32) mb8_ComFork2Sel}, {0x00016464} }, { 0, {0x00000000}, {0x00006464} } };
DecisionTreeNonLeafNode mb8_Fork3ComTree[2] = { { 6, {(u32) mb8_ComFork3Sel}, {0x00016464} },               { 0, {0x00000000},           {0x00006464} } };
DecisionTreeNonLeafNode mb8_Fork4ComTree[3] = { { 2, {0x00000010},   {(u32) mb8_ForkComPartTree} },  { 6, {(u32) mb8_ComFork4Sel}, {0x00016464} }, { 0, {0x00000000}, {0x00006464} } };
DecisionTreeNonLeafNode mb8_Fork5ComTree[3] = { { 2, {0x00000040},   {(u32) mb8_ForkComPartTree} },  { 6, {(u32) mb8_ComFork5Sel}, {0x00016464} }, { 0, {0x00000000}, {0x00006464} } };
s16 mb8_Warp1LinkTbl[] = {0x0002, 0x0002, 0x0002, 0x0000};
s16 mb8_Warp2LinkTbl[] = {0x000D, 0x000D, 0x000D, 0x0000};
s16 mb8_Warp3LinkTbl[] = {0x0005, 0x000A, 0x0013, 0x0000};
s16 mb8_Warp4LinkTbl[] = {0x0013, 0x0005, 0x0006, 0x0000};
s16 mb8_Warp5LinkTbl[] = {0x000A, 0x0014, 0x0011, 0x0000};
s16 mb8_Warp6LinkTbl[] = {0x0010, 0x0013, 0x000A, 0x0000};
s16 mb8_Warp7LinkTbl[] = {0x0014, 0x0010, 0x0014, 0x0000};
s16 mb8_Warp8LinkTbl[] = {0x0011, 0x0011, 0x0010, 0x0000};
s16 mb8_Warp9LinkTbl[] = {0x0013, 0x0006, 0x0005, 0x0000};
s16 mb8_Warp10LinkTbl[] = {0x0006, 0x0013, 0x0013, 0x0000};
s16 mb8_Warp11LinkTbl[] = {0x0013, 0x0013, 0x0013, 0x0000};
s16 mb8_Warp12LinkTbl[] = {0x0013, 0x0013, 0x0013, 0x0000};
s16* mb8_WarpLinkTbl[] = {mb8_Warp1LinkTbl, mb8_Warp2LinkTbl, mb8_Warp3LinkTbl, mb8_Warp4LinkTbl, mb8_Warp5LinkTbl, mb8_Warp6LinkTbl, mb8_Warp7LinkTbl, mb8_Warp8LinkTbl, mb8_Warp9LinkTbl, mb8_Warp10LinkTbl, mb8_Warp11LinkTbl, mb8_Warp12LinkTbl};
s16 mb8_WarpMasuTbl[] = {0x0042, 0x004D, 0x0044, 0x0045, 0x0049, 0x004A, 0x0062, 0x0063, 0x005E, 0x005F, 0x0060, 0x004B};

EventListEntry mb8_WarpPassEventList[] = {
    {1, 2, mb8_WarpPass},
    {0, 0, 0}
};

EventListEntry mb8_BowserPassEventList[] = {
    {1, 2, mb8_BowserPass},
    {2, 2, mb8_BowserReturn},
    {0, 0, 0}
};

EventListEntry mb8_HappeningStopEventList[] = {
    {3, 1, mb8_HappeningStop},
    {4, 2, mb8_HappeningReturn},
    {0, 0, 0}
};

s16 mb8_Fork1ArrowTbl[] = {0x0027, 0x003E, -1, 0};
MB8Fork mb8_Fork1 = {mb8_Fork1ArrowTbl, mb8_Fork1ComTree, 0x0001, 0x0000};

EventListEntry mb8_Fork1EventList[] = {
    {1, 2, mb8_Fork1Proc},
    {0, 0, 0}
};

s16 mb8_Fork2ArrowTbl[] = {0x0029, 0x0026, -1, 0};
MB8Fork mb8_Fork2 = {mb8_Fork2ArrowTbl, mb8_Fork2ComTree, 3, 4};

EventListEntry mb8_Fork2EventList[] = {
    {1, 2, mb8_Fork2Proc},
    {0, 0, 0}
};

s16 mb8_Fork3ArrowTbl[] = {0x0049, 0x0036, -1, 0};
MB8Fork mb8_Fork3 = {mb8_Fork3ArrowTbl, mb8_Fork3ComTree, 0x0009, 0x0008};

EventListEntry mb8_Fork3EventList[] = {
    {1, 2, mb8_Fork3Proc},
    {0, 0, 0}
};

s16 mb8_Fork4ArrowTbl[] = {0x0063, 0x001F, -1, 0};
MB8Fork mb8_Fork4 = {mb8_Fork4ArrowTbl, mb8_Fork4ComTree, 0x000C, 0x000B};

EventListEntry mb8_Fork4EventList[] = {
    {1, 2, mb8_Fork4Proc},
    {0, 0, 0}
};

s16 mb8_Fork5ArrowTbl[] = {16, 15, -1, 0};
MB8Fork mb8_Fork5 = {mb8_Fork5ArrowTbl, mb8_Fork5ComTree, 0x000F, 0x000E};

EventListEntry mb8_Fork5EventList[] = {
    {1, 2, mb8_Fork5Proc},
    {0, 0, 0}
};

EventListEntry mb8_Link18Masu2EventList[] = {
    {1, 1, mb8_Link18Masu2},
    {0, 0, 0}
};

EventListEntry mb8_Link7EventList[] = {
    {1, 1, mb8_Link7},
    {0, 0, 0}
};

EventListEntry mb8_BooPassEventList[] = {
    {1, 1, mb8_BooPass},
    {0, 0, 0}
};

EventListEntry mb8_StarMasuPassEventList[] = {
    {1, 1, mb8_StarMasuPass},
    {3, 1, mb8_StarMasuStop},
    {0, 0, 0}
};

EventTableEntry mb8_MasuEventTbl[] = {
    {0x0055, mb8_StarMasuPassEventList},
    {0x0054, mb8_StarMasuPassEventList},
    {0x0053, mb8_StarMasuPassEventList},
    {0x0052, mb8_StarMasuPassEventList},
    {0x0051, mb8_StarMasuPassEventList},
    {0x0050, mb8_StarMasuPassEventList},
    {0x004F, mb8_StarMasuPassEventList},
    {0x0042, mb8_WarpPassEventList},
    {0x004D, mb8_WarpPassEventList},
    {0x0044, mb8_WarpPassEventList},
    {0x0045, mb8_WarpPassEventList},
    {0x0049, mb8_WarpPassEventList},
    {0x004A, mb8_WarpPassEventList},
    {0x0062, mb8_WarpPassEventList},
    {0x0063, mb8_WarpPassEventList},
    {0x005E, mb8_WarpPassEventList},
    {0x005F, mb8_WarpPassEventList},
    {0x0060, mb8_WarpPassEventList},
    {0x004B, mb8_WarpPassEventList},
    {0x002A, mb8_HappeningStopEventList},
    {0x0034, mb8_HappeningStopEventList},
    {0x000E, mb8_HappeningStopEventList},
    {0x001A, mb8_HappeningStopEventList},
    {0x0059, mb8_Fork1EventList},
    {0x005C, mb8_Fork2EventList},
    {0x0035, mb8_Fork3EventList},
    {0x005B, mb8_Fork4EventList},
    {0x005A, mb8_Fork5EventList},
    {0x000A, mb8_Link18Masu2EventList},
    {0x002C, mb8_Link7EventList},
    {0x002E, mb8_Link7EventList},
    {0x0057, mb8_BowserPassEventList},
    {0xFFFF, 0x00000000}
};

EventTableEntry mb8_BooEventTbl[] = {
    {0x0056, mb8_BooPassEventList},
    {0xFFFF, 0x00000000},
    {0x0000, 0x00000000}
};

void sMBWinInputExec(s32 winId, s32 playerNo);

// Space where the Baby Bowser of the current star stands.
s16 mb8_BabyBowserMasuGet(void) {
    s16 cur_space = GetCurrentSpaceIndex();
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mb8_BabyBowserMasuTbl); i++) {
        if (cur_space == mb8_StarMasuTbl[i]) {
            return mb8_BabyBowserMasuTbl[i];
        }
    }
    return mb8_BabyBowserMasuTbl[0];
}

// All seven stars can be won again.
void mb8_StarFlagClear(void) {
    ClearBoardFeatureFlag(0x46);
    ClearBoardFeatureFlag(0x47);
    ClearBoardFeatureFlag(0x48);
    ClearBoardFeatureFlag(0x49);
    ClearBoardFeatureFlag(0x4A);
    ClearBoardFeatureFlag(0x4B);
    ClearBoardFeatureFlag(0x4C);
}

// After a star was won: count it. After the seventh all are there again.
void mb8_StarNext(void) {
    GW_SYSTEM* system = &GwSystem;
    if (++system->chosenStarSpaceIndex >= ARRAY_COUNT(system->starSpaces)) {
        system->chosenStarSpaceIndex = 0;
        SetBoardFeatureFlag(FLAG_STAR_ROUND_DONE);
        mb8_StarFlagClear();
    }
}

// Mark the star spaces: star, or already won.
void mb8_StarMasuInit(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mb8_StarMasuTbl); i++) {
        if (_CheckFlag(mb8_StarFlagTbl[i])) {
            BoardSpaceTypeSet(mb8_StarMasuTbl[i], 6);
        } else {
            BoardSpaceTypeSet(mb8_StarMasuTbl[i], 5);
        }
    }
}

// What a space is. 0: no star space, 1: star, 2: star already won.
s16 mb8_StarMasuCheck(s16 masuNo) {
    GW_SYSTEM* system = &GwSystem;
    s32 i;
    
    for (i = 0; i < ARRAY_COUNT(mb8_StarMasuTbl); i++) {
        if (masuNo != mb8_StarMasuTbl[i]) {
            continue;
        } else {
            if (_CheckFlag(mb8_StarFlagTbl[i]) != 0) {
                return 2;
            } else {
                system->starFlagNo = mb8_StarFlagTbl[i];
                return 1;
            }
        }
    }
    return 0;
}

// Set the camera of the talking figure.
void mb8_TalkCameraSet(void) {
    Hu3DCamSetPerspective(1, 40.0f, 80.0f, 8000.0f);
    Hu3DCamSetPositionOrientation(1, &mb8_TalkCamPos, &mb8_TalkCamTarget, &mb8_TalkCamUp);
    Hu3DCamUpdateMtx(1);
    CameraViewportSet(1, &mb8_TalkCamScale, &mb8_TalkCamTrans);
}

// Sets this camera every frame.
void mb8_TalkCameraProc(void) {
    while (1) {
        mb8_TalkCameraSet();
        HuPrcVSleep();   
    }
}

// Make the figure (model 0x7B) that talks when a star was won, with its own camera and window.
MB8Talk* mb8_TalkCreate(s32* motTbl) {
    Process* process;
    Object* obj;
    MB8Talk* talk;

    talk = (MB8Talk*)MallocTemp(sizeof(MB8Talk));
    if (talk != NULL) {
        obj = MBModelCreate(0x7B, motTbl);
        talk->obj = obj;
        HuVecCopyXYZ(&obj->xScale, 0.5f, 0.5f, 0.5f);
        Hu3DModelCameraSet(*talk->obj->omObj1->model, 2);
        process = omAddPrcObj(&mb8_TalkCameraProc, 0x4000, 0, 0);
        talk->process = process;
        process->user_data = talk;
        talk->posY = 0x69;
        mb8_TalkCamPos.x = 0;
        mb8_TalkCamPos.y = 0;
        mb8_TalkCamPos.z = 600.0f;
        mb8_TalkCamTarget.x = 0;
        mb8_TalkCamTarget.y = 0;
        mb8_TalkCamTarget.z = 0;
        mb8_TalkCamUp.x = 0;
        mb8_TalkCamUp.y = 1.0f;
        mb8_TalkCamUp.z = 0;
        mb8_TalkCamScale.x = 1280.0f;
        mb8_TalkCamScale.y = 960.0f;
        mb8_TalkCamScale.z = 511.0f;
        mb8_TalkCamTrans.x = 240.0f;
        mb8_TalkCamTrans.y =  talk->posY * 4.0f + 480.0f;
        mb8_TalkCamTrans.z = 511.5f;
        mb8_TalkCameraSet();
        talk->win = HuWinStyledCreate(0x4B, talk->posY + 0x5A, 3);
        HuWinMesSpeedSet(talk->win, 0);
    }
    return talk;
}

// Remove the figure and its window.
void mb8_TalkKill(MB8Talk* talk) {
    if (talk != NULL) {
        MBModelKill(talk->obj);
        EndProcess(talk->process);
        HuWinStyledKill(talk->win);
        FreeTemp(talk);
    }
}

// Set the height of figure and window.
void mb8_TalkPosSet(MB8Talk* talk, s16 posY) {
    talk->posY = posY;
    mb8_TalkCamTransY = (posY * 4.0f) + 480.0f;
    HuWinPosSet(talk->win, 0x4B, (talk->posY + 0x5A));
}

// The figure plays its motion once.
void mb8_TalkJump(MB8Talk* talk) {
    MBMotionShiftSet(talk->obj, 0, 0, 6, 0);
    HuPrcSleep(3);
    while (1) {
        if (!(MBMotionCheck(talk->obj))) {
            HuPrcVSleep();
        } else {
            break;
        }
    }
    MBMotionShiftSet(talk->obj, -1, 0, 6, 2);
}

// After a star was won: the figure says how it goes on. Other words if it was the last one.
void mb8_NextStarProc(void) {
    s32 mes;
    s32 mes2;
    MB8Talk* talk;

    PlayMusic(0x30);
    talk = mb8_TalkCreate(mb8_TalkMotTbl);
    SetFadeInTypeAndTime(2, 0x10);

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    
    mb8_TalkJump(talk);
    
    if (_CheckFlag(FLAG_STAR_ROUND_DONE) == 0) {
        mes = 0x4EE;
    } else {
        mes = 0x4F0;
    }

    LoadStringIntoWindow(talk->win, (void*)mes, -1, -1);
    HuWinStyledOpen(talk->win, 1);
    PlaySound(0xF0);
    WaitForTextConfirmation(talk->win);
    HuWinStyledClose(talk->win, 1);
    HuWinMesClear(talk->win);
    
    if (_CheckFlag(FLAG_STAR_ROUND_DONE) == 0) {
        mes2 = 0x4EF;
    } else {
        mes2 = 0x4F1;
    }

    LoadStringIntoWindow(talk->win, (void*)mes2, -1, -1);
    HuWinStyledOpen(talk->win, 1);
    WaitForTextConfirmation(talk->win);
    HuWinStyledClose(talk->win, 1);
    HuAudSeqFadeOut(0x5A);
    HuPrcSleep(5);
    InitFadeOut(2, 0x10);
    HuPrcSleep(0x11);
    mb8_TalkKill(talk);
    MBDExit();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// Event 0: set the board, then the start of a board game.
void mb8_StartOvl(void) {
    GwSystem.curBoardIndex = 7;
    omInitObjMan(0xA, 0);
    omOvlGotoEx(0x35, 0, 0x92);
}

// New game on this board: all players at the start, no star won, places of the warps chosen.
void mb8_SaveInitOvl(void) {
    omInitObjMan(0xA, 0);
    SetPlayerOntoChain(0, 0x12, 0);
    SetPlayerOntoChain(1, 0x12, 0);
    SetPlayerOntoChain(2, 0x12, 0);
    SetPlayerOntoChain(3, 0x12, 0);
    SetBoardFeatureFlag(FLAG_STAR_MOVES);
    mb8_StarFlagClear();
    GwCommon.boardWork[15] = rand8() % 3;
    ClearBoardFeatureFlag(0x4F);
    ClearBoardFeatureFlag(0x50);
    mb8_WarpUsedClear();
    omOvlReturnEx(1);
}

// Load the board, the players and all figures.
void mb8_BoardInit(void) {
    GW_PLAYER* player;
    s32 i;

    omInitObjMan(0x50, 0x28);
    omSysObjInit();
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 300.0f);
    MBDInit(0x44, 0x4C, 0x48, 0);
    MBPlayerModelDefaultCreate(0);
    MBPlayerModelDefaultCreate(1);
    MBPlayerModelDefaultCreate(2);
    MBPlayerModelDefaultCreate(3);
    
    for (i = 0; i < 4; i++) {
        player = GetPlayerStruct(i);
        MBModelTempAllocFree(player->player_obj);
        player->player_obj->flags |= 2;
    }

    if (_CheckFlag(FLAG_STAR_BOUGHT) != 0) {
        ClearBoardFeatureFlag(FLAG_STAR_BOUGHT);
        mb8_StarNext();
    }

    mb8_StarMasuInit();
    mb8_BowserInit();
    mb8_BabyBowserInit();

    if (_CheckFlag(FLAG_ITEM_USE_BOO) == 0) {
        mb8_BooInit();
    }
}

// Event 2: the board at the start of a turn.
void mb8_MainOvl(void) {
    GW_PLAYER* player;
    GW_PLAYER* player2;
    s32 i;

    PlayMusic(0xF);
    InitCameras(2);
    mb8_BoardInit();
    EventTableHydrate(mb8_MasuEventTbl);
    
    if (_CheckFlag(FLAG_ITEM_USE_BOO) == 0) {
        EventTableHydrate(mb8_BooEventTbl);
    }
    
    MBStart(0);
    
    if (_CheckFlag(0x4F) != 0) {
        player = GetPlayerStruct(-1);
        ClearBoardFeatureFlag(0x4F);
        HuVecCopy3F(&player->player_obj->coords, &BoardSpaceGet(0x4E)->coords);
        HuVecSubtract(&player->player_obj->rot, &BoardSpaceGet(2)->coords, &player->player_obj->coords);
    }
    
    if (_CheckFlag(0x50) != 0) {
        ClearBoardFeatureFlag(0x50);
        for (i = 0; i < 4; i++) {
            player2 = GetPlayerStruct(i);
            player2->player_obj->flags &= ~2;
            MBModelDispOff(player2->player_obj);
        }
    }
}

// Event 3: the turn goes on after another overlay.
void mb8_ReturnOvl(void) {
    InitCameras(1);
    mb8_BoardInit();
    MBStart(1);
}

// Make the Baby Bowser of a star.
void mb8_BabyBowserCreate(s16 no) {
    Object* obj;
    BoardSpace* space;

    if (mb8_BabyBowserObj[no] == 0) {
        if (mb8_BabyBowserBaseObj == NULL) {
            obj = MBModelCreate(0x79, NULL);
            MBModelTempAllocFree(obj);
            mb8_BabyBowserBaseObj = obj;
        } else {
            obj = MBModelParamCreate(mb8_BabyBowserBaseObj);
        }
        
        obj->flags |= 2;

        mb8_BabyBowserObj[no] = obj;
        MBModelCameraFace(obj);
        space = BoardSpaceGet(mb8_BabyBowserPosMasuTbl[no]);
        HuVecCopy3F(&obj->coords, &space->coords);
        MBMapFullIconAdd(0xA, obj, mb8_BabyBowserIconOfsTbl[no].x, mb8_BabyBowserIconOfsTbl[no].y);
    }
}

// Set up the Baby Bowsers whose star is not won yet.
void mb8_BabyBowserInit(void) {
    s32 i;
    mb8_BabyBowserBaseObj = 0;

    for (i = 0; i < ARRAY_COUNT(mb8_BabyBowserFlagTbl); i++) {
        mb8_BabyBowserObj[i] = NULL;
        if (_CheckFlag(mb8_BabyBowserFlagTbl[i]) == 0) {
            mb8_BabyBowserCreate(i);
        }
    }
}

// Make a Boo.
void mb8_BooCreate(s16 no) {
    Object* obj;

    if (mb8_BooObj[no] == 0) {
        if (mb8_BooBaseObj == NULL) {
            obj = MBModelCreate(0x6A, NULL);
            MBModelTempAllocFree(obj);
            mb8_BooBaseObj = obj;
        } else {
            obj = MBModelParamCreate(mb8_BooBaseObj);
        }
        mb8_BooObj[no] = obj;
        obj->flags |= 2;
        HuVecCopyXYZ(&obj->xScale, 0.6f, 0.6f, 0.6f);
        obj->height = 100.0f;
        HuVecCopy3F(&obj->coords, &(BoardSpaceGet(mb8_BooMasuTbl[no])->coords) );
        MBMapFullIconAdd(8, obj, 0, 0);
    }
}

// Set up the Boo.
void mb8_BooInit(void) {
    s32 i;
    mb8_BooBaseObj = 0;
    
    for (i = 0; i < ARRAY_COUNT(mb8_BooMasuTbl); i++) {
        mb8_BooCreate(i);
    }
}

// Make Bowser's model.
void mb8_BowserCreate(void) {
    Object* obj;

    if (mb8_BowserObj == NULL) {
        obj = MBModelCreate(0x3B, &mb8_BowserMotTbl);
        MBModelTempAllocFree(obj);
        mb8_BowserObj = obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &BoardSpaceGet(2)->coords);
        MBMapFullIconAdd(7, obj, 0, 0);
    }
}

// Bowser plays his motion and turns to the front, after a player was sent back.
void mb8_BowserLaughProc(void) {
    Process* process;
    Vec3f dir;
    
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    
    HuPrcSleep(0x1E);
    MBMotionSet(mb8_BowserObj, 0, 0);
    PlaySound(0x4D);

    while ((MBMotionCheck(mb8_BowserObj) & 1) == 0) {
        HuPrcVSleep();
    }

    MBMotionSet(mb8_BowserObj, -1, 2);
    MBVecForwardSet(&dir);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MBVecTurnCreate(&mb8_BowserObj->rot, &dir, &mb8_BowserObj->rot, 0x14));
    HuPrcChildWatch();
    EndProcess(NULL);
}

// Set up Bowser.
void mb8_BowserInit(void) {
    mb8_BowserObj = 0;
    mb8_BowserCreate();
    
    if (_CheckFlag(0x4F)) {
        HuVecSubtract(&mb8_BowserObj->rot, &(BoardSpaceGet(0x4E)->coords), &mb8_BowserObj->coords);
        omAddPrcObj(mb8_BowserLaughProc, 0x1005, 0, 0);
    }
}

// Choice of a computer player: both ways are equally good.
s16 mb8_ComSelEven(void) {
    return RunDecisionTree(mb8_ComEvenTree);
}

// Stars on the first way, second not known.
s16 mb8_ComSel01(void) {
    return RunDecisionTree(mb8_Com01Tree);
}

// Stars on the first way, Bowser on the second.
s16 mb8_ComSel02(void) {
    return RunDecisionTree(mb8_Com02Tree);
}

// Stars on the first way, chain 16 on the second.
s16 mb8_ComSel03(void) {
    return RunDecisionTree(mb8_Com03Tree);
}

// First way not known, stars on the second.
s16 mb8_ComSel10(void) {
    return RunDecisionTree(mb8_Com01Tree) ^ 1;
}

// First way not known, Bowser on the second.
s16 mb8_ComSel12(void) {
    return RunDecisionTree(mb8_Com12Tree);
}

// First way not known, chain 16 on the second.
s16 mb8_ComSel13(void) {
    return RunDecisionTree(mb8_Com13Tree);
}

// Bowser on the first way, stars on the second.
s16 mb8_ComSel20(void) {
    return RunDecisionTree(mb8_Com02Tree) ^ 1;
}

// Bowser on the first way, second not known.
s16 mb8_ComSel21(void) {
    return RunDecisionTree(mb8_Com12Tree) ^ 1;
}

// Bowser on the first way, chain 16 on the second.
s16 mb8_ComSel23(void) {
    return RunDecisionTree(mb8_Com23Tree);
}

// Chain 16 on the first way, stars on the second.
s16 mb8_ComSel30(void) {
    return RunDecisionTree(mb8_Com03Tree) ^ 1;
}

// Chain 16 on the first way, second not known.
s16 mb8_ComSel31(void) {
    return RunDecisionTree(mb8_Com13Tree) ^ 1;
}

// Chain 16 on the first way, Bowser on the second.
s16 mb8_ComSel32(void) {
    return RunDecisionTree(mb8_Com23Tree) ^ 1;
}

// What a computer player expects behind warp 1. 0: stars are left there, 1: not used yet or no stars left, 2: Bowser, 3: chain 16.
s32 mb8_ComWarp1Get(void) {
    if (GwCommon.boardWork[0] != 0) {
        if (!(_CheckFlag(0x48))) {
            return 0;
        }
    }
    return 1;
}

// The same for warp 2.
s32 mb8_ComWarp2Get(void) {
    if (GwCommon.boardWork[1] != 0) {
        if (!(_CheckFlag(0x4C))) {
            return 0;
        }
    }
    return 1;
}

// The same for warp 3.
s32 mb8_ComWarp3Get(void) {
    if (GwCommon.boardWork[2] != 0) {
        switch (GwCommon.boardWork[15]) {
        case 0:
            if (!(_CheckFlag(0x46)) || !(_CheckFlag(0x47))) {
                return 0;
            }
            break;
        case 1:
            if (!(_CheckFlag(0x49)) || !(_CheckFlag(0x4A))) {
                return 0;
            }
            break;
        default:
            return 2;
        }
    }
    return 1;
}

// The same for warp 4.
s32 mb8_ComWarp4Get(void) {
    if (GwCommon.boardWork[3] != 0) {
        switch (GwCommon.boardWork[15]) {
        case 0:
            return 2;
        case 1:
            if (_CheckFlag(0x46) == 0 || _CheckFlag(0x47) == 0) {
                return 0;
            }
            break;
        case 2:
            if (_CheckFlag(0x46) == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// The same for warp 5.
s32 mb8_ComWarp5Get(void) {
    if (GwCommon.boardWork[4] != 0) {
        switch (GwCommon.boardWork[15]) {
        case 0:
            if (_CheckFlag(0x49) == 0 || _CheckFlag(0x4A) == 0) {
                return 0;
            }
            break;
        case 1:
            if (_CheckFlag(0x4B) == 0) {
                return 0;
            }
            break;
        }
    }
    return 1;
}

// The same for warp 6.
s32 mb8_ComWarp6Get(void) {
    if (GwCommon.boardWork[5] != 0) {
        switch (GwCommon.boardWork[15]) {
        case 0:
            return 3;
        case 1:
            return 2;
        case 2:
            if ( _CheckFlag(0x49) == 0 || _CheckFlag(0x4A) == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// The same for warp 7.
s32 mb8_ComWarp7Get(void) {
    if (GwCommon.boardWork[6] != 0) {
        switch (GwCommon.boardWork[15]) {
        case 0:
            if (_CheckFlag(0x4B) == 0) {
                return 0;
            }
            break;
        case 2:
            if (_CheckFlag(0x4B) == 0) {
                return 0;
            }
            break;
        case 1:
            return 3;
        }
    }
    return 1;
}

// The same for warp 8.
s32 mb8_ComWarp8Get(void) {
    if (GwCommon.boardWork[7] != 0 && GwCommon.boardWork[15] == 2) {
        return 3;
    } else {
        return 1;
    }
}

// The same for warp 9.
s32 mb8_ComWarp9Get(void) {
    if (GwCommon.boardWork[8] != 0) {
        switch (GwCommon.boardWork[15]) {
            case 0:
                return 2;
            case 1:
                if (_CheckFlag(0x46) == 0) {
                    return 0;
                }
                break;
            case 2:
                if (_CheckFlag(0x46) == 0 || _CheckFlag(0x47) == 0) {
                    return 0;
                }
            break;
        }
    }
    return 1;
}

// The same for warp 10.
s32 mb8_ComWarp10Get(void) {
    if (GwCommon.boardWork[9] != 0) {
        if (GwCommon.boardWork[15] == 0) {
            if (_CheckFlag(0x46) == 0) {
                return 0;
            }
        } else {
            return 2;
        }
    }
    return 1;
}

// Choose a way from what is behind the two warps.
void mb8_ComForkSel(s32 way1, s32 way2) {
    mb8_ComSelTbl[((way1 & 3) << 2 | (way2 & 3))]();
}

// Fork 1: warp 1 or 2.
void mb8_ComFork1Sel(void) {
    mb8_ComForkSel(mb8_ComWarp1Get(), mb8_ComWarp2Get());
}

// Fork 2: warp 4 or 3.
void mb8_ComFork2Sel(void) {
    mb8_ComForkSel(mb8_ComWarp4Get(), mb8_ComWarp3Get());
}

// Fork 3: warp 5 or 6.
void mb8_ComFork3Sel(void) {
    mb8_ComForkSel(mb8_ComWarp5Get(), mb8_ComWarp6Get());
}

// Fork 4: warp 8 or 7.
void mb8_ComFork4Sel(void) {
    mb8_ComForkSel(mb8_ComWarp8Get(), mb8_ComWarp7Get());
}

// Fork 5: warp 10 or 9.
void mb8_ComFork5Sel(void) {
    mb8_ComForkSel(mb8_ComWarp10Get(), mb8_ComWarp9Get());
}

// Show the help lines for the choice of a way.
void mb8_HelpWinOpen(void) {
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    mb8_HelpWin1 = MBHelpWinCreate(0, 0x92, 1);
    mb8_HelpWin2 = MBHelpWinCreate(1, 0xA0, 1);
    mb8_HelpWin3 = MBHelpWinCreate(3, 0xAE, 1);
    mb8_HelpWin4 = MBHelpWinCreate(0xB, 0xBC, 1);
    HuPrcSleep(3);
    mbPlayerBtnF = 1;
}

// Remove the help lines.
void mb8_HelpWinClose(void) {
    mbPlayerBtnF = 0;
    MBHelpWinKill(mb8_HelpWin1);
    MBHelpWinKill(mb8_HelpWin2);
    MBHelpWinKill(mb8_HelpWin3);
    MBHelpWinKill(mb8_HelpWin4);
}

// Make a copy of a player's model that can fade.
Object* mb8_WarpObjCreate(s16 playerNo) {
    Object* obj;
    GW_PLAYER* player = GetPlayerStruct(playerNo);

    if (player->player_index == GetCurrentPlayerIndex()) {
        obj = MBModelCreate(player->character, NULL);
    } else {
        obj = MBModelCreate(MBPlayerModelLowNoGet(playerNo), NULL);
    }
    HuVecCopy3F(&obj->coords, &player->player_obj->coords);
    HuVecCopy3F(&obj->rot, &player->player_obj->rot);
    HmfModelObjAttrSet(*obj->omObj1->model, 0, 0x8000);
    HmfModelObjAttrSet(*obj->omObj2->model, 0, 0x8000);
    Hu3DModelColorChangeInit(*obj->omObj1->model);
    Hu3DModelColorChangeInit(*obj->omObj2->model);
    return obj;
}

// Remove the copy.
void mb8_WarpObjKill(Object* obj) {
    MBModelKill(obj);
}

// The copy appears in 32 frames.
void mb8_WarpObjAppear(Object* obj) {
    s32 i;

    for (i = 255; i >= 0; i = i - 8) {
        Hu3DModelTPLvlSet(*obj->omObj1->model, i);
        Hu3DModelTPLvlSet(*obj->omObj2->model, ~i); 
        HuPrcVSleep();
    }
}

// The copy vanishes in 32 frames.
void mb8_WarpObjVanish(Object* obj) {
    s32 i;

    for (i = 0; i <= 255; i = i + 8) {
        Hu3DModelTPLvlSet(*obj->omObj1->model, i);
        Hu3DModelTPLvlSet(*obj->omObj2->model, ~i); 
        HuPrcVSleep();
    }
}

// No warp has been used since the places were changed.
void mb8_WarpUsedClear(void) {
    s32 i;

    for (i = 0; i < 12; i++) {
        GwCommon.boardWork[i] = 0;
    }
}

// The current player vanishes, moves unseen to the next space, and appears there.
void mb8_WarpExec(void) {
    Object* effectObj;
    Object* warpObj;
    Process* process;
    BoardSpace* space;
    GW_PLAYER* player = GetPlayerStruct(-1);

    player->player_obj->flags &= ~2;
    MBModelDispOff(player->player_obj);
    warpObj = mb8_WarpObjCreate(-1);
    effectObj = MBModelCreate(0x4C, NULL);
    Hu3DMotionAttrChange(*effectObj->omObj1->model, 2, 0);
    HuVecCopy3F(&effectObj->coords, &player->player_obj->coords);
    MBPlayerVibrate(-1, 3);
    PlaySound(0x47);
    mb8_WarpObjVanish(warpObj);
    MBModelKill(effectObj);
    space = BoardSpaceGet(GetAbsSpaceIndexFromChainSpaceIndex(player->next_chain, player->next_space));
    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MBPosStepCreate(&player->player_obj->coords, &space->coords, &player->player_obj->coords, 25.0f));
    HuPrcChildWatch();
    SetPlayerOntoChain(-1, player->next_chain, player->next_space);
    effectObj = MBModelCreate(0x4C, NULL);
    Hu3DMotionAttrChange(*effectObj->omObj1->model, 2, 0);
    HuVecCopy3F(&effectObj->coords, &player->player_obj->coords);
    PlaySound(0x47);
    HuVecCopy3F(&warpObj->coords, &player->player_obj->coords);
    HuVecCopy3F(&warpObj->rot, &player->player_obj->rot);
    mb8_WarpObjAppear(warpObj);
    MBModelKill(effectObj);
    mb8_WarpObjKill(warpObj);
    MBModelDispOn(player->player_obj);
    player->player_obj->flags |= 2;
}

// A player steps on a warp. Where it leads depends on boardWork[15].
void mb8_WarpPass(void) {
    GW_PLAYER* player = GetPlayerStruct(-1);
    s16 masuNo = GetCurrentSpaceIndex();
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mb8_WarpMasuTbl); i++) {
        if (mb8_WarpMasuTbl[i] != masuNo) {
            continue;
        } else {
            while (MBCameraStopCheck() != 0) {
                HuPrcSleep(1);
            }
            
            GwCommon.boardWork[i] = 1;

            SetNextChainAndSpace(-1, mb8_WarpLinkTbl[i][GwCommon.boardWork[15]], 0);
            MBDiceNumberKill(player->player_index);
            mb8_WarpExec();
            MBDiceNumberDisp(player->player_index);
            break;
        }        
    }

    EndProcess(NULL);
}

// A player reaches Bowser, who has his own overlay.
void mb8_BowserPass(void) {
    SetPlayerAnimation(-1, -1, 2);
    HuPrcSleep(30);
    SetBoardFeatureFlag(0x4F);
    MBExitOvlDataSet(0x5D, 0, 3, 1);
    SetEventReturnFlag(1);
    EndProcess(NULL);
}

// After Bowser's overlay: the player is back at the start, looks around, and the warps lead to other places now.
void mb8_BowserReturn(void) {
    Vec3f dir;
    GW_PLAYER* player;
    s16 win;
    BoardSpace* space;
    s32 oldNo;

    player = GetPlayerStruct(-1);

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    
    HuPrcSleep(0x32);
    SetNextChainAndSpace(-1, 0x13, 0);
    mb8_WarpExec();
    SetPlayerAnimation(-1, 0, 2);
    space = BoardSpaceGet(GetAbsSpaceIndexFromChainSpaceIndex(0x12, 1));
    HuVecSubtract(&player->player_obj->rot, &space->coords, &player->player_obj->coords);
    MBPlayerPosMoveCreate(&player->player_obj->coords, &space->coords, &player->player_obj->coords, 0xF);
    HuPrcSleep(0xF);
    SetPlayerOntoChain(-1, 0x12, 1);
    SetPlayerAnimation(-1, -1, 2);
    HuPrcSleep(0xF);
    HuVecCopy3F(&dir, &player->player_obj->rot);
    MBVecRotateY(&dir, -90.0f);
    MBVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, 4);
    HuPrcSleep(4);
    MBVecRotateY(&dir, 170.0f);
    MBVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, 8);
    HuPrcSleep(8);
    MBVecRotateY(&dir, -80.0f);
    MBVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, 4);
    HuPrcSleep(4);
    oldNo = GwCommon.boardWork[15];
    
    while (1) {
        GwCommon.boardWork[15] =  rand8() % 3;
        if (oldNo != GwCommon.boardWork[15]) {
            break;
        }
    }

    mb8_WarpUsedClear();
    win = CreateTextWindow(0x4C, 0x3C, 0xE, 3);
    
    switch (GwCommon.boardWork[15]) {
    case 0:
        LoadStringIntoWindow(win, (void*)0x1FD, -1, -1);
        break;
    case 1:
        LoadStringIntoWindow(win, (void*)0x1FE, -1, -1);
        break;
    default:
        LoadStringIntoWindow(win, (void*)0x1FF, -1, -1);
        break;
    }
    
    HuWinMesSpeedSet(win, 0);
    ShowTextWindow(win);
    sMBWinInputExec(win, player->player_index);
    HideTextWindow(win);
    EndProcess(NULL);
}

// Happening space: everybody goes back to the start, in its own overlay.
void mb8_HappeningStop(void) {
    SetBoardFeatureFlag(0x50);
    MBExitOvlSet(0x5C, 0, 4);
    SetEventReturnFlag(1);
    SetPlayerOntoChain(0, 0x12, 1);
    SetPlayerOntoChain(1, 0x12, 1);
    SetPlayerOntoChain(2, 0x12, 1);
    SetPlayerOntoChain(3, 0x12, 1);
}

// After that overlay: the current player appears at the start, then the other three.
void mb8_HappeningReturn(void) {
    GW_PLAYER* player;
    GW_PLAYER* turnPlayer;
    s32 playerNo;
    Object* warpObj[4];
    s32 i;
    s32 j;

    turnPlayer = GetPlayerStruct(-1);
    
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    
    HuPrcSleep(5);
    playerNo = turnPlayer->player_index;
    warpObj[playerNo] = mb8_WarpObjCreate(playerNo);
    PlaySound(0x47);

    for (i = 255; i >= 0; i = i - 8) { 
        Hu3DModelTPLvlSet(*warpObj[playerNo]->omObj1->model, i & 0xFF);
        Hu3DModelTPLvlSet(*warpObj[playerNo]->omObj2->model, ~i & 0xFF);
        HuPrcVSleep();
    }

    mb8_WarpObjKill(warpObj[playerNo]);
    turnPlayer->player_obj->flags |= 2;
    MBModelDispOn(turnPlayer->player_obj);
    HuPrcSleep(0xA);

    for (j = 0; j < 4; j++) {
        player = GetPlayerStruct(j);
        if (player != turnPlayer) {
            warpObj[j] = mb8_WarpObjCreate(j);
            HuVecCopyXYZ(&warpObj[j]->xScale, 0.7f, 0.7f, 0.7f);
        }
    }

    PlaySound(0x47);

    for (i = 255; i >= 0; i = i - 8) {
        for (j = 0; j < 4; j++) {
            player = GetPlayerStruct(j);
            if (player != turnPlayer) {
                Hu3DModelTPLvlSet(*warpObj[j]->omObj1->model, i);
                Hu3DModelTPLvlSet(*warpObj[j]->omObj2->model, ~i); 
            }       
        }
        HuPrcVSleep();
    }

    for (j = 0; j < 4; j++) {
        player = GetPlayerStruct(j);
        if (player != turnPlayer) {
            mb8_WarpObjKill(warpObj[j]);
            player->player_obj->flags |= 2;
            MBModelDispOn(player->player_obj);            
        }
    }
        
    EndProcess(NULL);
}

// A fork: the player chooses one of two ways.
void mb8_ForkExec(MB8Fork* fork) {
    s32 sel;
    MBArrowSel *arrow;
    s32 i;
    s32 count;

    SetPlayerAnimation(-1, -1, 2);
    HuPrcVSleep();
    mb8_HelpWinOpen();
    arrow = sMBArrowSelSpacesCreate(GwSystem.curPlayerIndex, fork->arrowTbl);
    MBArrowSelStart(arrow, GwSystem.curPlayerIndex, 0);
    
    if (PlayerIsCPU(-1) != 0) {
        count = RunDecisionTree(fork->comTree);

        for (i = 0; i < count; i++) {
            MBArrowSelMesgSend(arrow, -2);
        }
        
        MBArrowSelMesgSend(arrow, -4);
    }
    
    sel = DirectionPrompt(arrow);
    
    MBArrowSelKill(arrow);
    mb8_HelpWinClose();
    
    if (sel == 0) {
        SetNextChainAndSpace(-1, fork->link0, 0);
    } else {
        SetNextChainAndSpace(-1, fork->link1, 0);
    }
}

// Fork 1.
void mb8_Fork1Proc(void) {
    mb8_ForkExec(&mb8_Fork1);
    EndProcess(NULL);
}

// Fork 2.
void mb8_Fork2Proc(void) {
    mb8_ForkExec(&mb8_Fork2);
    EndProcess(NULL);
}

// Fork 3.
void mb8_Fork3Proc(void) {
    mb8_ForkExec(&mb8_Fork3);
    EndProcess(NULL);
}

// Fork 4.
void mb8_Fork4Proc(void) {
    mb8_ForkExec(&mb8_Fork4);
    EndProcess(NULL);
}

// Fork 5.
void mb8_Fork5Proc(void) {
    mb8_ForkExec(&mb8_Fork5);
    EndProcess(NULL);
}

// The way goes on at chain 18, third space.
void mb8_Link18Masu2(void) {
    SetNextChainAndSpace(-1, 0x12, 2);
}

// The way goes on at chain 7.
void mb8_Link7(void) {
    SetNextChainAndSpace(-1, 7, 0);
}

// A player reaches the Boo.
void mb8_BooPass(void) {
    MBPlayerTurnMasu(-1, 8, 0);
    MBExitOvlSet(0x65, 0, 1);
}

// A player reaches a star space: Baby Bowser plays for the star in his own overlay.
void mb8_StarMasuPass(void) {
    if (mb8_StarMasuCheck(GetCurrentSpaceIndex()) == 1) {
        MBExitOvlSet(0x5E, 0, 2);
        MBPlayerTurnMasu(-1, 8, mb8_BabyBowserMasuGet());
    }
}

// A player stops where the star was before: Chance Time for everyone against the player.
void mb8_StarMasuStop(void) {
    GW_PLAYER* player;
    s32 i;

    if (mb8_StarMasuCheck(GetCurrentSpaceIndex()) == 2) {
        for (i = 0; i < 4; i++) {
            player = GetPlayerStruct(i);
            player->group = i != GetCurrentPlayerIndex();
        }
        MBExitOvlDataSet(1, 0, 5, 1);
    }
}

// Event 4: show the next star.
void mb8_NextStarOvl(void) {
    InitCameras(2);
    CameraScissorSet(1, &mb8_NextStarScissor);
    mb8_BoardInit();
    MBStart(2);
    omAddPrcObj(&mb8_NextStarProc, 0x1005, 0, 0);
}
