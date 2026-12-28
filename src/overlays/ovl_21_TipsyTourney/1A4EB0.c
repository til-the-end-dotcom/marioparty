// Tipsy Tourney, a minigame for four players: the whole game.
// Each player walks on a floor of 5 x 5 tiles and tilts it, so that a shell slides over it. A tile below the shell turns and shows a piece of the
// picture beneath. The first player with the whole picture gets 10 coins; the game ends after 31 seconds.
// Mario Party 2 has it as ovl_2C_TipsyTourney.
#include "common.h"
#include "TipsyTourney.h"

f32 tipsyTourney_ShellSlide = 20.0f; // speed of the shells on the floor
s16 tipsyTourney_EndTime = 0; // time since the end of the game
s16 tipsyTourney_TileTurn[4][FLOOR_SIZE][FLOOR_SIZE] = { 0 }; // turn of each tile
Vec tipsyTourney_ShellPos[4] = { 0 }; // places of the shells on their floors
s8 tipsyTourney_Winner = -1; // -1: none
s32 tipsyTourney_IntroTime = 0;
s32 tipsyTourney_TimeLeft = 1860; // 60 per second
s32 tipsyTourney_ResultTime = 0;
s32 tipsyTourney_ExitTime = 0;

Gfx tipsyTourney_BackgroundDl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetCombineLERP(TEXEL0, PRIMITIVE, TEXEL0_ALPHA, PRIMITIVE, 0, TEXEL0, PRIMITIVE, TEXEL0, TEXEL0, PRIMITIVE, TEXEL0_ALPHA, PRIMITIVE, 0, TEXEL0, PRIMITIVE, TEXEL0),
    gsDPSetRenderMode(G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureFilter(G_TF_POINT),
    gsSPEndDisplayList(),
};

Vec tipsyTourney_ShellRot[4] = { 0 }; // tilt of each shell
f32 tipsyTourney_ShellSpin[4] = { 0 };
Vec tipsyTourney_ShellNormal[4] = { 0 }; // normal of the floor below each shell
f32 tipsyTourney_ComForce[4] = { 0 }; // how far each computer player pushes the stick
u16 tipsyTourney_ComWaits[4] = { 0 };
f32 tipsyTourney_ComTurns[] = { 1.0f, 1.0f, -1.0f, -1.0f }; // way around the floor: 1 or -1
s16 tipsyTourney_ComPauses[4] = { 0 };
CpuStick tipsyTourney_ComSticks[4] = { 0 }; // the stick while a computer player jumps

// Sets up the cameras and adds the objects of the minigame.
void tipsyTourney_OvlEntry(void) {
    omObjData *obj;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();
    Hu3DBackClearSet(0);
    MgPlayStatInitSet();
    omCameraInitMulti(5);
    omCameraViewAddMulti(5);
    ScissorSet(0, 0.0f, 0.0f, 156.0f, 116.0f);
    ViewportSet(0, 320.0f, 240.0f, 511.0f, 320.0f, 240.0f, 511.0f);
    Hu3DCamSetPerspective(0, 20.0f, 80.0f, 8000.0f);
    ScissorSet(1, 164.0f, 0.0f, 324.0f, 120.0f);
    ViewportSet(1, 320.0f, 240.0f, 511.0f, 960.0f, 240.0f, 511.0f);
    Hu3DCamSetPerspective(1, 20.0f, 80.0f, 8000.0f);
    ScissorSet(2, 0.0f, 124.0f, 156.0f, 240.0f);
    ViewportSet(2, 320.0f, 240.0f, 511.0f, 320.0f, 720.0f, 511.0f);
    Hu3DCamSetPerspective(2, 20.0f, 80.0f, 8000.0f);
    ScissorSet(3, 164.0f, 124.0f, 320.0f, 240.0f);
    ViewportSet(3, 320.0f, 240.0f, 511.0f, 960.0f, 720.0f, 511.0f);
    Hu3DCamSetPerspective(3, 20.0f, 80.0f, 8000.0f);
    ScissorSet(4, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(4, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(4, 25.0f, 80.0f, 8000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgPhysicsInit();
    MgFallTimeMax = 1.0f;
    MgShadowTypeSet(1);
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 1, 0, -1, tipsyTourney_StageInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 2, 0, -1, tipsyTourney_Floor1Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 2, 0, -1, tipsyTourney_Floor2Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 2, 0, -1, tipsyTourney_Floor3Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 2, 0, -1, tipsyTourney_Floor4Init);
    MgObjs[MgObjNum++] = omAddObj(400, 3, 0, -1, tipsyTourney_Shell1Init);
    MgObjs[MgObjNum++] = omAddObj(400, 3, 0, -1, tipsyTourney_Shell2Init);
    MgObjs[MgObjNum++] = omAddObj(400, 3, 0, -1, tipsyTourney_Shell3Init);
    MgObjs[MgObjNum++] = omAddObj(400, 3, 0, -1, tipsyTourney_Shell4Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(300, 10, 60, -1, tipsyTourney_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(300, 10, 60, -1, tipsyTourney_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(300, 10, 60, -1, tipsyTourney_Player3Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(300, 10, 60, -1, tipsyTourney_Player4Init);
    MgAccelDiv = 10.0f;
    omSetStatBit(omAddObj(500, 0, 0, -1, tipsyTourney_BackgroundInit), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 5;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    Hu3DClipRatioSet(1);
}

// Shows the timer.
void tipsyTourney_TimerShow(void) {
    GMesCreate(8, 30, 160, 24);
}

// Leaves the game when the picture is dark.
void tipsyTourney_ExitAfterFade(omObjData *obj) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}

// Start message and timer.
void tipsyTourney_MessageMain(omObjData *obj, u8 state, u32 time) {
    switch (state) {
        case 0:
            if (time == 0) {
                GMesCreate(0);
            }
            break;
        case 1:
            GMesTimerValueSet(time / 60);
            break;
    }
}

// Opening, game and end.
void tipsyTourney_GameMain(omObjData *obj) {
    MgPlayStatUpdate();
    switch (mgPlayStat) {
        case 0:
            if (WipeStatGet() != 0) {
                return;
            }
            tipsyTourney_MessageMain(obj, (u8)mgPlayStat, tipsyTourney_IntroTime);
            if (GMesStatAllGet() == 0 || (GMesStatAllGet() & 2)) {
                tipsyTourney_TimerShow();
                MgPlayStatGameSet();
            }
            tipsyTourney_IntroTime += 2;
            break;
        case 1:
            if (tipsyTourney_TimeLeft <= 0) {
                MgPlayStatFinishSet();
            }
            tipsyTourney_MessageMain(obj, (u8)mgPlayStat, tipsyTourney_TimeLeft);
            tipsyTourney_TimeLeft -= 2;
            break;
        case 2:
            if (tipsyTourney_ResultTime == 0) {
                GMesCreate(_CheckFlag(FLAG_ISLAND) != 0 ? 2 : (tipsyTourney_TimeLeft > 0 ? 2 : 16));
                Hu3DClipRatioSet(5);
                HuAudSeqFadeOut(40);
                tipsyTourney_TileFlipAll();
                GMesTimerEnd();
            }
            tipsyTourney_MessageMain(obj, (u8)mgPlayStat, tipsyTourney_ResultTime);
            if ((GMesStatAllGet() == 0 || (GMesStatAllGet() & 2)) && _CheckFlag(FLAG_ISLAND) == 0 && tipsyTourney_EndTime == 0) {
                PlayMusic(tipsyTourney_TimeLeft > 0 ? 50 : 52);
                tipsyTourney_EndTime++;
            }
            tipsyTourney_FloorHide();
            tipsyTourney_ResultTime += 2;
            if (tipsyTourney_EndTime != 0) {
                if (tipsyTourney_TimeLeft > 0) {
                    if (tipsyTourney_EndTime == 20) {
                        GMesCreate(4, GwPlayer[tipsyTourney_Winner].character);
                        HuAudFXPlayPlayerChecked(GwPlayer[tipsyTourney_Winner].character + 0x451, tipsyTourney_Winner);
                    } else if (tipsyTourney_EndTime >= 104 && (GMesStatAllGet() == 0 || (GMesStatAllGet() & 2))) {
                        MgPlayStatExitSet();
                    }
                } else if (tipsyTourney_EndTime == 90) {
                    MgPlayStatExitSet();
                }
                tipsyTourney_EndTime++;
            }
            if (_CheckFlag(FLAG_ISLAND) != 0 && (GMesStatAllGet() == 0 || (GMesStatAllGet() & 2))) {
                if (tipsyTourney_EndTime >= 60) {
                    MgPlayStatExitSet();
                }
                tipsyTourney_EndTime++;
            }
            break;
        case 3:
            if (tipsyTourney_ExitTime == 0) {
                HuAudSeqFadeOut(40);
            }
            InitFadeOut(0, 20);
            obj->func_ptr = tipsyTourney_ExitAfterFade;
            tipsyTourney_MessageMain(obj, (u8)mgPlayStat, tipsyTourney_ResultTime);
            tipsyTourney_ExitTime += 2;
            break;
    }
    if (omSysExitReq == 1) {
        omOvlReturnEx(1);
        MgSeStopAll();
        HuAudSeqFadeOut(40);
    }
}

// Makes the stage and sets the four cameras.
void tipsyTourney_StageInit(omObjData *obj) {
    MgObjWork *work;

    obj->model[0] = ModelRead(0x340002, 0x499);
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    obj->func_ptr = tipsyTourney_GameMain;
    work->type = 1;
    MgObjFlagSet(obj, 2, -400.0f);
    MgFloorSlowdownSet(obj, 0.6f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 0;
    SetFadeInTypeAndTime(0, 16);
    PlayMusic(29);
    CenterM[0].x = 1000.0f;
    CenterM[0].y = 500.0f;
    CenterM[0].z = 600.0f;
    CRotM[0].x = 320.0f;
    CRotM[0].y = 0.0f;
    CRotM[0].z = 0.0f;
    CZoomM[0] = 750.0f;
    CenterM[1].x = -1000.0f;
    CenterM[1].y = 500.0f;
    CenterM[1].z = 600.0f;
    CRotM[1].x = 320.0f;
    CRotM[1].y = 0.0f;
    CRotM[1].z = 0.0f;
    CZoomM[1] = 750.0f;
    CenterM[2].x = 3000.0f;
    CenterM[2].y = 500.0f;
    CenterM[2].z = 600.0f;
    CRotM[2].x = 320.0f;
    CRotM[2].y = 0.0f;
    CRotM[2].z = 0.0f;
    CZoomM[2] = 750.0f;
    CenterM[3].x = -3000.0f;
    CenterM[3].y = 500.0f;
    CenterM[3].z = 600.0f;
    CRotM[3].x = 320.0f;
    CRotM[3].y = 0.0f;
    CRotM[3].z = 0.0f;
    CZoomM[3] = 750.0f;
    CenterM[4].x = 0.0f;
    CenterM[4].y = 0.0f;
    CenterM[4].z = 0.0f;
    CRotM[4].x = 270.0f;
    CRotM[4].y = 0.0f;
    CRotM[4].z = 0.0f;
    CZoomM[4] = 180.0f;
    Hu3DModelCameraSet(obj->model[0], 0x10);
}

// Makes the floor of the first player.
void tipsyTourney_Floor1Init(omObjData *obj) {
    MgObjWork *work;

    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj->model[0] = ModelRead(0x340000, 0x208D9);
    obj->model[1] = ModelRead(0x340001, 0x889);
    obj->trans.x = 1000.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    obj->func_ptr = tipsyTourney_FloorMain;
    work->type = 1;
    MgObjBoxSet(obj, 5.0f, -250.0f, -250.0f, 250.0f, 250.0f);
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.3f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 1;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 5.0f, obj->trans.z);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    HmfModelObjAttrSet(obj->model[1], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    tipsyTourney_TileFaceFind(obj->model[1], work->no - 1);
    MgObjNoBounceSet(obj);
}

// Makes the floor of the second player.
void tipsyTourney_Floor2Init(omObjData *obj) {
    MgObjWork *work;

    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj->model[0] = ModelRead(0x340000, 0x208D9);
    obj->model[1] = ModelRead(0x340001, 0x889);
    obj->trans.x = -1000.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    obj->func_ptr = tipsyTourney_FloorMain;
    work->type = 1;
    MgObjBoxSet(obj, 5.0f, -250.0f, -250.0f, 250.0f, 250.0f);
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.3f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 2;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 5.0f, obj->trans.z);
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelCameraSet(obj->model[1], 2);
    HmfModelObjAttrSet(obj->model[1], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    tipsyTourney_TileFaceFind(obj->model[1], work->no - 1);
    MgObjNoBounceSet(obj);
}

// Makes the floor of the third player.
void tipsyTourney_Floor3Init(omObjData *obj) {
    MgObjWork *work;

    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj->model[0] = ModelRead(0x340000, 0x208D9);
    obj->model[1] = ModelRead(0x340001, 0x889);
    obj->trans.x = 3000.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    obj->func_ptr = tipsyTourney_FloorMain;
    work->type = 1;
    MgObjBoxSet(obj, 5.0f, -250.0f, -250.0f, 250.0f, 250.0f);
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.3f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 3;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 5.0f, obj->trans.z);
    Hu3DModelCameraSet(obj->model[0], 4);
    Hu3DModelCameraSet(obj->model[1], 4);
    HmfModelObjAttrSet(obj->model[1], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    tipsyTourney_TileFaceFind(obj->model[1], work->no - 1);
    MgObjNoBounceSet(obj);
}

// Makes the floor of the fourth player.
void tipsyTourney_Floor4Init(omObjData *obj) {
    MgObjWork *work;

    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj->model[0] = ModelRead(0x340000, 0x208D9);
    obj->model[1] = ModelRead(0x340001, 0x889);
    obj->trans.x = -3000.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    obj->func_ptr = tipsyTourney_FloorMain;
    work->type = 1;
    MgObjBoxSet(obj, 5.0f, -250.0f, -250.0f, 250.0f, 250.0f);
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.3f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 4;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 5.0f, obj->trans.z);
    Hu3DModelCameraSet(obj->model[0], 8);
    Hu3DModelCameraSet(obj->model[1], 8);
    HmfModelObjAttrSet(obj->model[1], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    tipsyTourney_TileFaceFind(obj->model[1], work->no - 1);
    MgObjNoBounceSet(obj);
}

// Makes a player.
void tipsyTourney_PlayerInit(omObjData *obj, s32 dir, s32 file, s32 subFile, s32 player, f32 x, f32 y, f32 z) {
    PlayerInitWork *work;
    s32 loseMotion;
    s32 winMotion;
    s32 attr;

    attr = 0x20A99;
    MgPlayerCreate(obj, dir, file, player, attr, attr);
    work = obj->data;
    obj->model[3] = LoadFormFile(0x19, 0xA8D);
    obj->model[4] = LoadFormFile(0x1A, 0xA8D);
    obj->model[5] = LoadFormFile(0x1C, 0xA8D);
    if ((rand8()) >= 0x80) {
        winMotion = 0xF;
    } else {
        winMotion = 0x38;
    }
    loseMotion = (-((rand8()) < 0x80) & 0x3C) | 0x10;
    MgPlayerMotionRegisterData(obj, 0, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, dir | 3, 1, 0);
    MgPlayerMotionRegisterData(obj, 6, dir | 5, 1, 0x13);
    MgPlayerMotionRegisterData(obj, 0xD, dir | winMotion, 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0xE, dir | loseMotion, 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0x11, dir | 0x18, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x15, dir | 0x62, 0, 0);
    MgPlayerMotionRegisterData(obj, 3, dir | 0x60, 1, 0);
    MgPlayerMotionRegisterData(obj, 4, dir | 0x61, 1, 0);
    MgPlayerMotionRegisterData(obj, 0x20, dir | 0x67, 0, 0);
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    obj->func_ptr = tipsyTourney_PlayerMain;
    work->hitFunc = (s32) tipsyTourney_ShellPush;
    MgPlayerHitFlagSet(obj, 0, 2);
}

// Makes the first player.
void tipsyTourney_Player1Init(omObjData *obj) {
    s32 file = CharFileNoTbl[GwPlayer[0].character].model[0];
    s32 dir = CharFileNoTbl[GwPlayer[0].character].motionDir;

    tipsyTourney_PlayerInit(obj, dir, file, file, 0, 1150.0f, 0.0f, 150.0f);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerHitFlagSet(obj, 2, 1);
    MgPlayerHitFlagSet(obj, 3, 1);
    MgPlayerHitFlagSet(obj, 4, 1);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    Hu3DModelCameraSet(obj->model[3], 1);
    Hu3DModelCameraSet(obj->model[4], 1);
    Hu3DModelCameraSet(obj->model[5], 1);
}

// Makes the second player.
void tipsyTourney_Player2Init(omObjData *obj) {
    s32 file = CharFileNoTbl[GwPlayer[1].character].model[0];
    s32 dir = CharFileNoTbl[GwPlayer[1].character].motionDir;

    tipsyTourney_PlayerInit(obj, dir, file, file, 1, -850.0f, 0.0f, 150.0f);
    MgPlayerHitFlagSet(obj, 1, 1);
    MgPlayerHitFlagSet(obj, 2, 2);
    MgPlayerHitFlagSet(obj, 3, 1);
    MgPlayerHitFlagSet(obj, 4, 1);
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelCameraSet(obj->model[1], 2);
    Hu3DModelCameraSet(obj->model[3], 2);
    Hu3DModelCameraSet(obj->model[4], 2);
    Hu3DModelCameraSet(obj->model[5], 2);
}

// Makes the third player.
void tipsyTourney_Player3Init(omObjData *obj) {
    s32 file = CharFileNoTbl[GwPlayer[2].character].model[0];
    s32 dir = CharFileNoTbl[GwPlayer[2].character].motionDir;

    tipsyTourney_PlayerInit(obj, dir, file, file, 2, 2850.0f, 0.0f, 150.0f);
    MgPlayerHitFlagSet(obj, 1, 1);
    MgPlayerHitFlagSet(obj, 2, 1);
    MgPlayerHitFlagSet(obj, 3, 2);
    MgPlayerHitFlagSet(obj, 4, 1);
    Hu3DModelCameraSet(obj->model[0], 4);
    Hu3DModelCameraSet(obj->model[1], 4);
    Hu3DModelCameraSet(obj->model[3], 4);
    Hu3DModelCameraSet(obj->model[4], 4);
    Hu3DModelCameraSet(obj->model[5], 4);
}

// Makes the fourth player.
void tipsyTourney_Player4Init(omObjData *obj) {
    s32 file = CharFileNoTbl[GwPlayer[3].character].model[0];
    s32 dir = CharFileNoTbl[GwPlayer[3].character].motionDir;

    tipsyTourney_PlayerInit(obj, dir, file, file, 3, -3150.0f, 0.0f, 150.0f);
    MgPlayerHitFlagSet(obj, 1, 1);
    MgPlayerHitFlagSet(obj, 2, 1);
    MgPlayerHitFlagSet(obj, 3, 1);
    MgPlayerHitFlagSet(obj, 4, 2);
    Hu3DModelCameraSet(obj->model[0], 8);
    Hu3DModelCameraSet(obj->model[1], 8);
    Hu3DModelCameraSet(obj->model[3], 8);
    Hu3DModelCameraSet(obj->model[4], 8);
    Hu3DModelCameraSet(obj->model[5], 8);
}

// Makes a shell.
void tipsyTourney_ShellInit(omObjData *obj, s32 file, f32 scale, f32 rotY, f32 x, f32 y, f32 z, s32 no) {
    MgItemWork *item;

    obj->data = HuMemAllocTag(sizeof(MgItemWork), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(MgItemWork));
    obj->func_ptr = tipsyTourney_ShellMain;
    item = obj->data;
    obj->model[0] = LoadFormFile(file, 0x899);
    obj->model[1] = 0;
    obj->model[2] = LoadFormFile(29, 0x88D);
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    item->unk44 = 0.1f;
    item->height = item->radius = 45.0f;
    item->rotY = rotY;
    item->type = 7;
    item->timer = no;
    item->active = 1;
    MgObjScaleSet(obj, scale, scale, scale);
}

// Makes the shell of the first player.
void tipsyTourney_Shell1Init(omObjData *obj) {
    tipsyTourney_ShellInit(obj, 0x340003, 1.5f, 180.0f, 1000.0f, 0.0f, 0.0f, 0);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[2], 1);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerHitFlagSet(obj, 2, 1);
    MgPlayerHitFlagSet(obj, 3, 1);
    MgPlayerHitFlagSet(obj, 4, 1);
}

// Makes the shell of the second player.
void tipsyTourney_Shell2Init(omObjData *obj) {
    tipsyTourney_ShellInit(obj, 0x340003, 1.5f, 180.0f, -1000.0f, 0.0f, 0.0f, 1);
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelCameraSet(obj->model[2], 2);
    MgPlayerHitFlagSet(obj, 1, 1);
    MgPlayerHitFlagSet(obj, 2, 2);
    MgPlayerHitFlagSet(obj, 3, 1);
    MgPlayerHitFlagSet(obj, 4, 1);
}

// Makes the shell of the third player.
void tipsyTourney_Shell3Init(omObjData *obj) {
    tipsyTourney_ShellInit(obj, 0x340003, 1.5f, 180.0f, 3000.0f, 0.0f, 0.0f, 2);
    Hu3DModelCameraSet(obj->model[0], 4);
    Hu3DModelCameraSet(obj->model[2], 4);
    MgPlayerHitFlagSet(obj, 1, 1);
    MgPlayerHitFlagSet(obj, 2, 1);
    MgPlayerHitFlagSet(obj, 3, 2);
    MgPlayerHitFlagSet(obj, 4, 1);
}

// Makes the shell of the fourth player.
void tipsyTourney_Shell4Init(omObjData *obj) {
    tipsyTourney_ShellInit(obj, 0x340003, 1.5f, 180.0f, -3000.0f, 0.0f, 0.0f, 3);
    Hu3DModelCameraSet(obj->model[0], 8);
    Hu3DModelCameraSet(obj->model[2], 8);
    MgPlayerHitFlagSet(obj, 1, 1);
    MgPlayerHitFlagSet(obj, 2, 1);
    MgPlayerHitFlagSet(obj, 3, 1);
    MgPlayerHitFlagSet(obj, 4, 2);
}

// Loads the picture behind the floors.
void tipsyTourney_BackgroundInit(omObjData *obj) {
    tipsyTourney_BackgroundSpr = InitEspriteSlot((s16)InitSprite(0x340004), 0, 1);
    espDispOff(tipsyTourney_BackgroundSpr);
    obj->work[1] = 0;
    obj->func_ptr = tipsyTourney_BackgroundDraw;
}

// Draws the background in strips of 10 lines.
void tipsyTourney_BackgroundDraw(omObjData *obj) {
    HuSprite *sprite = HuSprGet(tipsyTourney_BackgroundSpr, 0);
    HuSprBitmap *bitmap = &sprite->res->images[sprite->imageNo];
    s16 no;
    s16 x;
    s16 y;

    gSPDisplayList(gMainGfxPos++, tipsyTourney_BackgroundDl);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gMainGfxPos++, sprite->res->palette);
    for (no = 0; no < 6; no++) {
        HuGfxLoadTile(&gMainGfxPos, bitmap->pixels + no * 800, G_IM_FMT_CI, G_IM_SIZ_8b, 80, 60, 0, 0, 80, 10, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        for (y = no * 10; y < 240; y += 60) {
            for (x = 0; x < 320; x += 80) {
                gSPTextureRectangle(gMainGfxPos++, x << 2, y << 2, (x + 80) << 2, (y + 10) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
            }
        }
    }
}

// Moves a player, and its camera at the end.
void tipsyTourney_PlayerMain(omObjData *obj) {
    MgPlayerData *work = obj->data;
    s32 no;
    u16 press;
    u16 hold;
    s32 stickX;
    s32 stickY;
    f32 dx;
    f32 dy;
    f32 dz;

    switch (mgPlayStat) {
        case 1:
            if (GwPlayer[work->playerNo].flags & PLAYER_IS_CPU) {
                no = work->padNo;
                press = ContBtnTrg[no];
                hold = ContBtn[no];
                stickX = ContStkX[no];
                stickY = ContStkY[no];
                ContBtn[no] = ContBtnTrg[no] = ContStkX[no] = ContStkY[no] = 0;
                tipsyTourney_ComMain(obj);
                MgPlayerMain(obj);
                ContBtnTrg[no] = press;
                ContBtn[no] = hold;
                ContStkX[no] = stickX;
                ContStkY[no] = stickY;
                return;
            }
            break;
        case 2:
            no = work->playerNo;
            if (tipsyTourney_EndTime != 0 && _CheckFlag(FLAG_ISLAND) == 0 && work->velY == 1000.0f) {
                if (no == tipsyTourney_Winner) {
                    MgPlayerMotionSet(obj, 13);
                } else {
                    MgPlayerMotionSet(obj, 14);
                }
            }
            work->speed = MgSpeedStop;
            work->angle = 0.0f;
            CZoomM[no] -= CZoomM[no] * 0.01f;
            if (CZoomM[no] < 600.0f) {
                CZoomM[no] = 600.0f;
            }
            dx = CenterM[no].x - obj->trans.x;
            dy = CenterM[no].y - obj->trans.y;
            dz = CenterM[no].z - obj->trans.z;
            if (dx > 20.0f) {
                CenterM[no].x -= dx * 0.05f;
            } else if (dx < -20.0f) {
                CenterM[no].x -= dx * 0.05f;
            }
            if (dy > 100.0f) {
                CenterM[no].y -= dy * 0.05f;
            } else if (dy < -100.0f) {
                CenterM[no].y -= dy * 0.05f;
            }
            if (dz > 100.0f) {
                CenterM[no].z -= dz * 0.05f;
            } else if (dz < -100.0f) {
                CenterM[no].z -= dz * 0.05f;
            }
            CRotM[no].x += 0.5f;
            if (CRotM[no].x > 330.0f) {
                CRotM[no].x = 330.0f;
            }
            break;
    }
    MgPlayerMain(obj);
}

// Tilts a floor within its limits.
void tipsyTourney_FloorTilt(omObjData *obj, f32 x, f32 z) {
    if (omPauseChk() + omAllPauseF == 0) {
        obj->rot.x += x;
        obj->rot.z += z;
        if (obj->rot.x > 15.0f) {
            obj->rot.x = 15.0f;
        }
        if (obj->rot.x < -15.0f) {
            obj->rot.x = -15.0f;
        }
        if (obj->rot.z > 15.0f) {
            obj->rot.z = 15.0f;
        }
        if (obj->rot.z < -15.0f) {
            obj->rot.z = -15.0f;
        }
    }
}

// Change of the tilt of a floor around the x axis.
f32 tipsyTourney_TiltStepXGet(omObjData *obj) {
    f32 step = 0.0f;
    MgObjWork *work = obj->data;
    omObjData *playerObj;
    s32 floorNo = work->no;
    f32 inverse[4][4];
    f32 mtx[4][4];
    Vec pos;
    f32 x;
    f32 z;
    f32 rot = obj->rot.x;
    f32 dist;
    f32 angle;
    s16 i;

    for (i = 0; i < MgPlayerNum; i++) {
        playerObj = MgPlayerObjs[i];
        if (((MgPlayerData *)playerObj->data)->floorNo == floorNo) {
            pos.x = playerObj->trans.x;
            pos.y = playerObj->trans.y;
            pos.z = playerObj->trans.z;
            MgObjMtxInvGet(inverse, mtx, &pos, obj);
            x = pos.x;
            z = pos.z;
            dist = kmc_sqrtf(x * x + z * z);
            if (dist != 0.0f) {
                angle = atan2df(pos.x, -pos.z);
                if (angle > 120.0f || angle < -120.0f) {
                    step += dist / 400.0f;
                } else if (angle < 60.0f && angle > -60.0f) {
                    step += -dist / 400.0f;
                }
            }
            break;
        }
    }
    if (fabsf(rot) > 15.0f && step != 0.0f) {
        step = 0.0f;
    } else if (rot != 0.0f && step == 0.0f) {
        step = -rot / 15.0f;
    }
    return step;
}

// Change of the tilt of a floor around the z axis.
f32 tipsyTourney_TiltStepZGet(omObjData *obj) {
    f32 step = 0.0f;
    MgObjWork *work = obj->data;
    omObjData *playerObj;
    s32 floorNo = work->no;
    f32 inverse[4][4];
    f32 mtx[4][4];
    Vec pos;
    f32 x;
    f32 z;
    f32 rot = obj->rot.z;
    f32 dist;
    f32 angle;
    s16 i;

    for (i = 0; i < MgPlayerNum; i++) {
        playerObj = MgPlayerObjs[i];
        if (((MgPlayerData *)playerObj->data)->floorNo == floorNo) {
            pos.x = playerObj->trans.x;
            pos.y = playerObj->trans.y;
            pos.z = playerObj->trans.z;
            MgObjMtxInvGet(inverse, mtx, &pos, obj);
            x = pos.x;
            z = pos.z;
            dist = kmc_sqrtf(x * x + z * z);
            if (dist != 0.0f) {
                angle = atan2df(pos.x, -pos.z);
                if (angle < 150.0f && angle > 30.0f) {
                    step += -dist / 400.0f;
                } else if (angle > -150.0f && angle < -30.0f) {
                    step += dist / 400.0f;
                }
            }
            break;
        }
    }
    if (fabs(rot) > 15.0 && step != 0.0f) {
        step = 0.0f;
    } else if (rot != 0.0f && step == 0.0f) {
        step = -rot / 15.0f;
    }
    return step;
}

// Ends the game when all tiles of a floor are flipped.
void tipsyTourney_WinnerCheck(omObjData *obj) {
    MgObjWork *work = obj->data;
    omObjData *shell;
    MgItemWork *item;
    s32 no; // number of flipped tiles, then the number of the shell
    s32 i;
    s32 j;

    for (i = 0, no = 0; i < FLOOR_SIZE; i++) {
        for (j = 0; j < FLOOR_SIZE; j++) {
            no += tipsyTourney_TileTurn[work->no - 1][i][j] != 0;
        }
    }
    if (no == FLOOR_SIZE * FLOOR_SIZE) {
        MgPlayStatFinishSet();
        if (tipsyTourney_Winner == -1) {
            tipsyTourney_Winner = work->no - 1;
            GwPlayer[work->no - 1].coins_mg += 10;
            for (no = 0; no < MgObjNum; no++) {
                shell = MgObjs[no];
                item = shell->data;
                if (item->active != 0) {
                    item->active = 0;
                    Hu3DModelAttrChange(shell->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrChange(shell->model[2], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelPosSet(shell->model[2], shell->trans.x, shell->trans.y + 50.0f, shell->trans.z);
                    Hu3DMotionTimeSet(shell->model[2], 0.0f);
                }
            }
        }
    }
}

// Starts to flip the tile below the shell of a floor.
void tipsyTourney_TileFlipStart(omObjData *obj) {
    MgObjWork *work = obj->data;
    u8 floorNo = work->no;
    omObjData *shell;
    MgItemWork *item;
    Vec pos;
    f32 x;
    f32 z;
    s16 col;
    s16 row;
    s16 i;

    for (i = 0; i < MgObjNum; i++) {
        shell = MgObjs[i];
        item = shell->data;
        if (item->floorNo == floorNo) {
            pos.x = shell->trans.x;
            pos.y = shell->trans.y;
            pos.z = shell->trans.z;
            MgObjMtxInvGet(tipsyTourney_FloorInvMtx, tipsyTourney_FloorMtx, &pos, obj);
            x = (pos.x + 250.0f) / 100.0f;
            col = x;
            z = (pos.z + 250.0f) / 100.0f;
            row = z;
            x -= col;
            z -= row;
            tipsyTourney_ShellPos[item->timer].x = pos.x;
            tipsyTourney_ShellPos[item->timer].y = pos.y;
            tipsyTourney_ShellPos[item->timer].z = pos.z;
            if (x > 0.0f && x < 1.0f) {
                if (z > 0.0f && z < 1.0f) {
                    if (tipsyTourney_TileTurn[work->no - 1][row][col] == 0) {
                        tipsyTourney_TileTurn[work->no - 1][row][col]++;
                        PlaySound(0x2B7);
                    }
                }
            }
        }
    }
}

// Turns the tiles of a floor that have started to flip.
void tipsyTourney_TileFlipMain(omObjData *obj) {
    MgObjWork *work = obj->data;
    s32 i;
    s32 j;

    if (omPauseChk() + omAllPauseF == 0) {
        for (i = 0; i < FLOOR_SIZE; i++) {
            for (j = 0; j < FLOOR_SIZE; j++) {
                if (tipsyTourney_TileTurn[work->no - 1][i][j] > 0) {
                    tipsyTourney_TileTurn[work->no - 1][i][j] += 2;
                    if (tipsyTourney_TileTurn[work->no - 1][i][j] >= 55) {
                        tipsyTourney_TileTurn[work->no - 1][i][j] = TILE_FLIPPED;
                    }
                }
            }
        }
    }
}

// Starts to flip all tiles.
void tipsyTourney_TileFlipAll(void) {
    s32 no;
    s32 i;
    s32 j;

    for (no = 0; no < 4; no++) {
        for (i = 0; i < FLOOR_SIZE; i++) {
            for (j = 0; j < FLOOR_SIZE; j++) {
                if (tipsyTourney_TileTurn[no][i][j] == 0) {
                    tipsyTourney_TileTurn[no][i][j]++;
                }
            }
        }
    }
}

// Hides the floors whose tiles are all flipped.
void tipsyTourney_FloorHide(void) {
    s32 isTurning;
    s32 no;
    s32 i;
    s32 j;

    for (no = 0, isTurning = 0; no < 4; no++) {
        for (i = 0; i < FLOOR_SIZE; i++) {
            for (j = 0; j < FLOOR_SIZE; j++) {
                if (tipsyTourney_TileTurn[no][i][j] != TILE_FLIPPED) {
                    isTurning = 1;
                }
            }
        }
        if (isTurning == 0) {
            Hu3DModelAttrChange(MgFloorObjs[no + 1]->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
}

// Finds the face of each tile in the model of a floor.
void tipsyTourney_TileFaceFind(s16 model, s32 no) {
    HmfData *hmf = HmfModelData[model].hmf;
    FloorTile *tile;
    f32 minX;
    f32 minZ;
    f32 maxX;
    f32 maxZ;
    f32 width;
    f32 depth;
    s16 k;
    s16 i;
    s16 j;

    minX = minZ = 10000.0f;
    maxX = maxZ = -10000.0f;
    tile = (FloorTile *)hmf->explodeGroups + (s16)hmf->objs->polyStart;
    for (k = hmf->objs->polyStart; k < (s16)hmf->objs->polyNum; k++, tile++) {
        if (tile->center.x < minX) {
            minX = tile->center.x;
        }
        if (tile->center.z < minZ) {
            minZ = tile->center.z;
        }
        if (tile->center.x > maxX) {
            maxX = tile->center.x;
        }
        if (tile->center.z > maxZ) {
            maxZ = tile->center.z;
        }
    }
    width = (maxX - minX) / 5.0f;
    depth = (maxZ - minZ) / 5.0f;
    for (i = 0; i < FLOOR_SIZE; i++) {
        for (j = 0; j < FLOOR_SIZE; j++) {
            tile = (FloorTile *)hmf->explodeGroups + (s16)hmf->objs->polyStart;
            for (k = hmf->objs->polyStart; k < (s16)hmf->objs->polyNum; k++, tile++) {
                if (minX + width * j <= tile->center.x && tile->center.x <= minX + width * j + width && minZ + depth * i <= tile->center.z && tile->center.z <= minZ + depth * i + depth) {
                    break;
                }
            }
            if (k != (s16)hmf->objs->polyNum) {
                tipsyTourney_TileFaces[no][j][i] = k;
            }
            tipsyTourney_TileTurn[no][j][i] = 0;
        }
    }
}

// Turns and shrinks the tiles that flip. A tile that has finished lies far below.
void tipsyTourney_TileMeshSet(s16 model, s32 no) {
    HmfData *hmf;
    HmfExplodeGroup *face;
    HmfVtx *src;
    HmfVtx *dst;
    f32 turn;
    f32 rate;
    f32 angle;
    f32 dist;
    f32 dx;
    f32 dz;
    s16 i;
    s16 j;
    s16 k;

    hmf = HmfModelData[model].hmf;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (tipsyTourney_TileTurn[no][i][j] != 0) {
                face = &hmf->explodeGroups[tipsyTourney_TileFaces[no][j][i]];
                if (tipsyTourney_TileTurn[no][i][j] < 0) {
                    for (k = 0; k < face->vtxNum; k++) {
                        dst = &hmf->vtxBuf[Hu3DBufNo][((s16 *) face)[k + 1]];
                        src = &hmf->vtx[((s16 *) face)[k + 1]];
                        dst->s = src->s + 0x600;
                    }
                } else {
                    turn = tipsyTourney_TileTurn[no][i][j] * (((i | j) & 1) ? 10.0f : -10.0f);
                    rate = 1.0f - tipsyTourney_TileTurn[no][i][j] / 54.0f;
                    for (k = 0; k < face->vtxNum; k++) {
                        dst = &hmf->vtxBuf[Hu3DBufNo][((s16 *) face)[k + 1]];
                        src = &hmf->vtx[((s16 *) face)[k + 1]];
                        angle = atan2df(face->x - src->x, face->z - src->z);
                        dx = face->x - src->x;
                        dz = face->z - src->z;
                        dist = kmc_sqrtf(dx * dx + dz * dz) * rate;
                        angle += turn;
                        dst->x = sindf(angle) * dist + face->x;
                        dst->z = cosdf(angle) * dist + face->z;
                        dst->y = src->y + 1;
                    }
                }
            }
        }
    }
}

// Moves a floor.
void tipsyTourney_FloorMain(omObjData *obj) {
    MgObjWork *work = obj->data;

    if (mgPlayStat == 1) {
        tipsyTourney_TileFlipStart(obj);
        tipsyTourney_WinnerCheck(obj);
        MgFloorTiltScaleSet(obj, 30.0f);
        tipsyTourney_TiltStepX = tipsyTourney_TiltStepXGet(obj);
        tipsyTourney_TiltStepZ = tipsyTourney_TiltStepZGet(obj);
        tipsyTourney_FloorTilt(obj, tipsyTourney_TiltStepX, tipsyTourney_TiltStepZ);
        Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    } else {
        MgFloorTiltScaleSet(obj, 0.0f);
    }
    tipsyTourney_TileFlipMain(obj);
    tipsyTourney_TileMeshSet(obj->model[1], work->no - 1);
}

// Height of the floor below a shell.
f32 tipsyTourney_ShellGroundGet(omObjData *obj, f32 x, f32 y, f32 z, Vec *normal) {
    MgItemWork *item = obj->data;
    UnkSphere sphere;
    f32 floorY = -10000.0f;
    f32 newY;

    sphere.pos.x = x;
    sphere.pos.y = y;
    sphere.pos.z = z;
    sphere.radius = item->radius;
    if (item->active != 0) {
        tipsyTourney_PlayerPush(&sphere);
    }
    MgPlayerWallCheck(obj, &sphere, 0.0f);
    newY = MgFloorHeightGet(obj, x + MgFloorPushX, y, z + MgFloorPushZ, normal);
    if (newY > floorY) {
        floorY = newY;
    }
    return floorY;
}

// Brings the tilt of a shell closer to that of the floor.
void tipsyTourney_ShellTilt(omObjData *obj, Vec *normal) {
    MgItemWork *item = obj->data;
    s32 no = item->timer;
    f32 goalX = -(atan2df(normal->y, normal->z) - 90.0f);
    f32 goalZ = atan2df(normal->y, normal->x) - 90.0f;
    f32 x = tipsyTourney_ShellRot[no].x;
    f32 z = tipsyTourney_ShellRot[no].z;

    if (x < goalX) {
        x += 4.0f;
        if (x > goalX) {
            x = goalX;
        }
    } else if (x > goalX) {
        x -= 4.0f;
        if (x < goalX) {
            x = goalX;
        }
    }
    if (z < goalZ) {
        z += 4.0f;
        if (z > goalZ) {
            z = goalZ;
        }
    } else if (z > goalZ) {
        z -= 4.0f;
        if (z < goalZ) {
            z = goalZ;
        }
    }
    obj->rot.x = tipsyTourney_ShellRot[no].x = x;
    obj->rot.z = tipsyTourney_ShellRot[no].z = z;
}

// Moves a shell.
void tipsyTourney_ShellMove(omObjData *obj) {
    MgItemWork *item = obj->data;
    f32 x = obj->trans.x;
    f32 y = obj->trans.y;
    f32 z = obj->trans.z;
    f32 floorY = -10000.0f;
    s32 no = item->timer;
    f32 velY = item->velY;
    f32 rotY = item->rotY;
    f32 speed = item->speed;
    f32 newY;

    MgFloorPushX = MgFloorPushZ = 0.0f;
    if (velY < 1000.0f) {
        if (velY > 1.0f) {
            velY = 1.0f;
        }
        y += velY * velY * (velY >= 0.0f ? -35.0f : 35.0f);
        velY += 0.04f;
        x += sindf(rotY) * speed;
        z += cosdf(rotY) * speed;
        newY = tipsyTourney_ShellGroundGet(obj, x, y, z, &tipsyTourney_ShellNormal[no]);
        if (newY != -65536.0f) {
            floorY = newY;
            if (y < newY) {
                y = floorY;
                if (fabs(velY) < 0.6) {
                    velY = 1000.0f;
                } else {
                    velY = -velY * 0.2f;
                }
            } else {
                item->floorNo = -1;
            }
        } else {
            item->floorNo = -1;
        }
    } else {
        x += sindf(rotY) * speed + tipsyTourney_ShellNormal[no].x * tipsyTourney_ShellSlide;
        z += cosdf(rotY) * speed + tipsyTourney_ShellNormal[no].z * tipsyTourney_ShellSlide;
        newY = tipsyTourney_ShellGroundGet(obj, x, y, z, &tipsyTourney_ShellNormal[no]);
        if (newY != -65536.0f) {
            if (y < newY + 35.0f) {
                y = newY;
            } else {
                velY = 0.2f;
                item->floorNo = -1;
            }
        } else {
            velY = 0.2f;
        }
        floorY = y;
        rotY = atan2df(x, z);
    }
    obj->trans.x = x + MgFloorPushX;
    obj->trans.y = y;
    obj->trans.z = z + MgFloorPushZ;
    item->velY = velY;
    item->rotY = rotY;
    item->speed = speed;
    tipsyTourney_ShellSpin[no] = HuAngleWrap(tipsyTourney_ShellSpin[no] + 4.0f);
    if (obj->model[1] != 0 && floorY != -10000.0f) {
        Hu3DModelPosSet(obj->model[1], x + MgFloorPushX, floorY, z + MgFloorPushZ);
        Hu3DModelScaleSet(obj->model[1], 0.3f, 0.3f, 0.3f);
        Hu3DShadowConform(obj->model[1], &tipsyTourney_ShellNormal[no]);
    }
    tipsyTourney_ShellTilt(obj, &tipsyTourney_ShellNormal[no]);
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, tipsyTourney_ShellSpin[no], 0.0f);
}

// Moves a shell, or blows it up at the end.
void tipsyTourney_ShellMain(omObjData *obj) {
    MgItemWork *item;

    if (mgPlayStat < 2) {
        tipsyTourney_ShellSlide = 30.0f;
    } else {
        item = obj->data;
        if (item->active != 0) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y + 50.0f, obj->trans.z);
            Hu3DMotionTimeSet(obj->model[2], 0.0f);
            item->active = 0;
        }
        tipsyTourney_ShellSlide = 0.0f;
    }
    tipsyTourney_ShellMove(obj);
}

// 1 if all tiles at the edge of a floor are flipped.
s32 tipsyTourney_EdgeDoneCheck(s32 no) {
    s32 row;
    s32 col;

    row = 0;
    for (col = 0; col < FLOOR_SIZE; col++) {
        if (tipsyTourney_TileTurn[no][row][col] == 0) {
            return 0;
        }
    }
    col = 0;
    for (row = 0; row < FLOOR_SIZE; row++) {
        if (tipsyTourney_TileTurn[no][row][col] == 0) {
            return 0;
        }
    }
    row = FLOOR_SIZE - 1;
    for (col = 0; col < FLOOR_SIZE; col++) {
        if (tipsyTourney_TileTurn[no][row][col] == 0) {
            return 0;
        }
    }
    col = FLOOR_SIZE - 1;
    for (row = 0; row < FLOOR_SIZE; row++) {
        if (tipsyTourney_TileTurn[no][row][col] == 0) {
            return 0;
        }
    }
    return 1;
}

// 1 if all tiles around the middle of a floor are flipped.
s32 tipsyTourney_RingDoneCheck(s32 no) {
    if (tipsyTourney_TileTurn[no][1][1] == 0) {
        return 0;
    }
    if (tipsyTourney_TileTurn[no][1][2] == 0) {
        return 0;
    }
    if (tipsyTourney_TileTurn[no][1][3] == 0) {
        return 0;
    }
    if (tipsyTourney_TileTurn[no][2][1] == 0) {
        return 0;
    }
    if (tipsyTourney_TileTurn[no][2][3] == 0) {
        return 0;
    }
    if (tipsyTourney_TileTurn[no][3][1] == 0) {
        return 0;
    }
    if (tipsyTourney_TileTurn[no][3][2] == 0) {
        return 0;
    }
    if (tipsyTourney_TileTurn[no][3][3] == 0) {
        return 0;
    }
    return 1;
}

// Number of tiles around the middle of a floor that are not flipped.
s32 tipsyTourney_RingLeftGet(s32 no) {
    s32 count = 0;

    count += tipsyTourney_TileTurn[no][1][1] == 0;
    count += tipsyTourney_TileTurn[no][1][2] == 0;
    count += tipsyTourney_TileTurn[no][1][3] == 0;
    count += tipsyTourney_TileTurn[no][2][1] == 0;
    count += tipsyTourney_TileTurn[no][2][3] == 0;
    count += tipsyTourney_TileTurn[no][3][1] == 0;
    count += tipsyTourney_TileTurn[no][3][2] == 0;
    count += tipsyTourney_TileTurn[no][3][3] == 0;
    return count;
}

// Controls a player of the computer.
void tipsyTourney_ComMain(omObjData *obj) {
    MgPlayerData *work = obj->data;
    s32 pad = work->padNo;
    omObjData *floor;
    MgObjWork *floorWork;
    Vec pos;
    Vec dir;
    f32 level;
    f32 angle;
    f32 force;
    s32 dx;
    s32 dz;
    u8 random;

    switch (GwPlayer[work->playerNo].cpu_difficulty) {
        case 0:
            level = 0.6f;
            break;
        case 1:
            level = 0.7f;
            break;
        case 2:
            level = 0.8f;
            break;
        default:
            level = 0.9f;
            break;
    }
    if (work->floorNo >= 0) {
        floor = MgFloorObjs[work->floorNo];
        floorWork = floor->data;
        pos.x = obj->trans.x;
        pos.y = obj->trans.y;
        pos.z = obj->trans.z;
        MgObjMtxInvGet(tipsyTourney_FloorInvMtx, tipsyTourney_FloorMtx, &pos, floor);
        dir.y = 0.0f;
        if (tipsyTourney_EdgeDoneCheck(floorWork->no - 1) == 0) {
            angle = atan2df(pos.x, pos.z) + tipsyTourney_ComTurns[work->playerNo] * 15.0f;
            dir.x = sindf(angle) * 250.0f - pos.x;
            dir.z = cosdf(angle) * 250.0f - pos.z;
            HuVecNormalizeCheck(&dir);
            dir.x = level * 60.0f * dir.x;
            dir.z = level * 60.0f * dir.z;
            ContStkX[pad] = dir.x;
            ContStkY[pad] = -dir.z;
            return;
        }
        switch (GwPlayer[work->playerNo].cpu_difficulty) {
            case 2:
            case 3:
                if (tipsyTourney_RingDoneCheck(floorWork->no - 1) == 0) {
                    angle = atan2df(pos.x, pos.z) + tipsyTourney_ComTurns[work->playerNo] * 15.0f;
                    dir.x = sindf(angle) * 165.0f - pos.x;
                    dir.z = cosdf(angle) * 165.0f - pos.z;
                    HuVecNormalizeCheck(&dir);
                    if (tipsyTourney_RingLeftGet(floorWork->no - 1) >= 3) {
                        dir.x *= 39.0f;
                        dir.z *= 39.0f;
                        ContStkX[pad] = dir.x;
                        ContStkY[pad] = -dir.z;
                        return;
                    }
                }
                break;
        }
        dx = tipsyTourney_ShellPos[floorWork->no - 1].x - pos.x;
        dz = tipsyTourney_ShellPos[floorWork->no - 1].z - pos.z;
        force = kmc_sqrtf(dx * dx + dz * dz);
        if (force > 500.0f) {
            dir.x = dir.z = force = 0.0f;
        } else if (force < 150.0f && tipsyTourney_ComPauses[work->playerNo] < 0) {
            ContBtnTrg[pad] = A_BUTTON;
            tipsyTourney_ComPauses[work->playerNo] = 90;
            dir.x = sindf(work->angle);
            dir.z = -cosdf(work->angle);
            tipsyTourney_ComSticks[work->playerNo].x = dir.x *= 60.0f;
            tipsyTourney_ComSticks[work->playerNo].y = dir.z *= 60.0f;
        } else {
            angle = atan2df(pos.x, pos.z) + tipsyTourney_ComTurns[work->playerNo] * 10.0f;
            dir.x = sindf(angle) * 165.0f - pos.x;
            dir.z = cosdf(angle) * 165.0f - pos.z;
            HuVecNormalizeCheck(&dir);
            if (tipsyTourney_ComWaits[work->playerNo] == 0.0f) {
                random = rand8();
                switch (random >> 6) {
                    case 0:
                        tipsyTourney_ComForce[work->playerNo] = level * 0.9f;
                        tipsyTourney_ComWaits[work->playerNo] = level * 90.0f;
                        break;
                    case 1:
                        tipsyTourney_ComForce[work->playerNo] = level * 0.8f;
                        tipsyTourney_ComWaits[work->playerNo] = level * 90.0f;
                        break;
                    case 2:
                        tipsyTourney_ComForce[work->playerNo] = level * 0.75f;
                        tipsyTourney_ComWaits[work->playerNo] = level * 90.0f;
                        break;
                    default:
                        tipsyTourney_ComForce[work->playerNo] = 0.0f;
                        tipsyTourney_ComWaits[work->playerNo] = 45;
                        break;
                }
                if (random > 128) {
                    if (tipsyTourney_ComTurns[work->playerNo] > 0.0) {
                        tipsyTourney_ComTurns[work->playerNo] = -1.0f;
                    } else {
                        tipsyTourney_ComTurns[work->playerNo] = 1.0f;
                    }
                }
            } else {
                tipsyTourney_ComPauses[work->playerNo]--;
                tipsyTourney_ComWaits[work->playerNo]--;
            }
            force = tipsyTourney_ComForce[work->playerNo];
        }
        dir.x = force * 60.0f * dir.x;
        dir.z = force * 60.0f * dir.z;
        ContStkX[pad] = dir.x;
        ContStkY[pad] = -dir.z;
    } else {
        ContBtn[pad] = A_BUTTON;
        ContStkX[pad] = tipsyTourney_ComSticks[work->playerNo].x;
        ContStkY[pad] = tipsyTourney_ComSticks[work->playerNo].y;
    }
}

// A shell pushes the players.
void tipsyTourney_PlayerPush(UnkSphere *sphere) {
    MgPlayerData *work;
    omObjData *obj;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    s32 i;

    for (i = 0; i < MgPlayerNum; i++) {
        obj = MgPlayerObjs[i];
        work = obj->data;
        dx = obj->trans.x - sphere->pos.x;
        dy = obj->trans.y - sphere->pos.y;
        dz = obj->trans.z - sphere->pos.z;
        dist = kmc_sqrtf(dx * dx + dy * dy + dz * dz) - (sphere->radius + work->radius);
        if (dist < 0.0f && work->velY == 1000.0f) {
            MgPlayerPushAdd(dx, dz, dist);
        }
    }
}

// Pushes a player out of a shell.
s32 tipsyTourney_ShellPush(omObjData *obj, omObjData *shell) {
    MgPlayerData *work = obj->data;
    MgItemWork *item = shell->data;
    f32 speed = work->speed;
    f32 x;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;

    if (work->stateFlags & 6) {
        speed *= 0.6f;
    }
    x = sindf(work->angle) * speed + obj->trans.x;
    z = cosdf(work->angle) * speed + obj->trans.z;
    dx = shell->trans.x - x;
    dy = shell->trans.y - obj->trans.y;
    dz = shell->trans.z - z;
    dist = kmc_sqrtf(dx * dx + dy * dy + dz * dz) - (item->radius + work->radius);
    if (dist < 0.0f) {
        if (work->velY != 1000.0f) {
            MgPlayerStumble(obj, dx, dz);
            omVibrate(work->playerNo, 2, 3, 10);
            return 1;
        }
        MgPlayerPushAdd(dx, dz, dist);
    }
    return 1;
}
