// Handcar Havoc, two players against two: the whole minigame.
// Both players of a team pump their car with A, brake with B and lean with the stick in the curves. A car that is too fast in a curve tips over and
// falls. The first car at the goal wins, and its time is compared with the record. Mario Party 2 has the same minigame.
#include "HandcarHavoc.h"

s32 handcarHavoc_RiderSpriteFiles[] = { 0x43000F, 0x430010, 0x430011, 0x430012, 0x430013, 0x430014 };
f32 handcarHavoc_AxleOffset[] = { -200.0f, 200.0f };

SparkRow handcarHavoc_SparkMax[] = {
    { 4, { 0, 2 } },
    { 4, { 0, 2 } },
};

// where a player stands on the car, for each character
f32 handcarHavoc_RiderOffset[] = { 155.0f, 150.0f, 150.0f, 158.0f, 175.0f, 202.0f };
u16 handcarHavoc_JumpState = 0;
f32 handcarHavoc_JumpAngle = 0.0f;
u16 handcarHavoc_StartWait = 4;
f32 handcarHavoc_BgGoalY[5] = { 0 };
s16 handcarHavoc_IsOver = 0;

Vec handcarHavoc_WheelPos[] = {
    { -110.0f, 10.0f, -160.0f },
    { -90.0f, 10.0f, 30.0f },
    { 110.0f, 10.0f, -160.0f },
    { 90.0f, 10.0f, 30.0f },
};

f32 handcarHavoc_SparkRadius[] = { 260.0f, 200.0f, 120.0f, 200.0f, 0.0f, 0.0f, 0.0f };

// Sets up memory, cameras and pictures and adds the objects of the minigame.
void handcarHavoc_OvlEntry(void) {
    omObjData *obj;
    s32 i;

    omInitObjMan(20, 0);
    omSysObjInit();
    HmfSprInit(16);
    Hu3DAnimInit(4);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    omCameraInitMulti(2);
    omCameraViewAddMulti(2);
    for (i = 0; i < TEAM_MAX; i++) {
        CZoomM[i] = 1100.0f;
        CRotM[i].x = -27.0f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
        CenterM[i].x = 0.0f;
        CenterM[i].y = 0.0f;
        CenterM[i].z = 0.0f;
        gCameraList[i].fov = 45.0f;
        Hu3DCamSetPerspective(i, 45.0f, 80.0f, 20000.0f);
    }
    ScissorSet(0, 0.0f, 0.0f, 144.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 320.0f, 480.0f, 511.0f);
    ScissorSet(1, 176.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 960.0f, 480.0f, 511.0f);
    Hu3DBGColorSet(0, 0, 0);
    Hu3DFogSet(970, 1000, 0, 0, 0);
    obj = omAddObj(300, 0, 0, -1, handcarHavoc_CameraMain);
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    handcarHavoc_CameraMain(obj);
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0, 0, 0);
    HmfLightColorSet(1, 0, 0, 0);
    HmfLightDirSet(1, 42.0f, -107.0f, 32.0f);
    handcarHavoc_LightDir.x = -19;
    handcarHavoc_LightDir.y = -114;
    handcarHavoc_LightDir.z = 31;
    handcarHavoc_LightRed = 215;
    HmfLightColorSet(2, handcarHavoc_LightRed, 0, 0);
    HmfLightDirSet(2, handcarHavoc_LightDir.x, handcarHavoc_LightDir.y, handcarHavoc_LightDir.z);
    HmfLightColorSet(3, 255, 255, 0);
    HmfLightDirSet(3, -114.0f, 33.0f, 16.0f);
    HmfLightStatSet(3, 1, 1);
    omMakeGroup(0, TEAM_MAX);
    handcarHavoc_CarObjs = omGetGroupMemberList(0);
    omMakeGroup(1, TEAM_MAX);
    handcarHavoc_CameraObjs = omGetGroupMemberList(1);
    omAddObj(100, 5, 15, 0, handcarHavoc_Car1Init);
    omAddObj(100, 5, 15, 0, handcarHavoc_Car2Init);
    omAddObj(200, 0, 0, 1, handcarHavoc_Camera1Init);
    omAddObj(200, 0, 0, 1, handcarHavoc_Camera2Init);
    omSetStatBit(omAddObj(500, 0, 0, -1, handcarHavoc_BgMain), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    handcarHavoc_TimeObj = omAddObj(600, 0, 0, -1, handcarHavoc_TimeInit);
    omSetStatBit(omAddObj(1000, 0, 0, -1, handcarHavoc_PadUnused), OM_STAT_NO_ALL_PAUSE);
    omAddObj(0, 0, 0, -1, handcarHavoc_GameInit);
    handcarHavoc_TrackObj = omAddObj(50, 9, 0, -1, handcarHavoc_TrackInit);
    omSetStatBit(handcarHavoc_TrackObj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omAddObj(10000, 0, 0, -1, handcarHavoc_StopCheck);
    handcarHavoc_MarkAnim1 = InitSprite(0x43000D);
    handcarHavoc_MarkAnim2 = InitSprite(0x43000E);
    handcarHavoc_MapAnim = InitSprite(0x43000B);
    handcarHavoc_MapGoalAnim = InitSprite(0x43000C);
    handcarHavoc_DigitAnim = InitSprite(0x87);
    handcarHavoc_RecordDigitAnim = InitSprite(0x87);
    espFilePaletteScale(handcarHavoc_RecordDigitAnim, 0.0f, 1.0f, 0.0f);
    GMesPreload("\x82\x60\x82\x61\x82\x62", 1); // "ＡＢＣ"
    handcarHavoc_IsIsland = _CheckFlag(FLAG_ISLAND);
    SetFadeInTypeAndTime(0, 16);
}

// A computer player pumps and leans.
void handcarHavoc_ComMain(omObjData *obj, HandcarPad *pad, u16 no) {
    HandcarWork *car;
    u8 level;
    u8 pumpRate;
    u8 limit;
    u16 leanTime;
    u8 pumpWait;
    u8 reactRate;

    pad->stickX = 0;
    pad->stickY = 0;
    pad->press = 0;
    pad->hold = 0;
    if (handcarHavoc_Phase == HANDCAR_PLAY) {
        car = obj->data;
        level = (&GwPlayer[car->playerNo[no]])->cpu_difficulty;
        switch (level) {
            case 0:
                pumpRate = 30;
                limit = rand8() % 8 + 12;
                leanTime = rand8() % 20 + 20;
                reactRate = 10;
                if (car->speed >= -5.0f) {
                    pumpWait = rand8() % 3 + 1;
                } else {
                    pumpWait = 0;
                }
                break;
            case 1:
                pumpRate = 45;
                limit = rand8() % 7 + 10;
                leanTime = rand8() % 15 + 15;
                reactRate = 15;
                if (car->speed >= -5.0f) {
                    pumpWait = rand8() % 3;
                } else {
                    pumpWait = 0;
                }
                break;
            case 2:
                pumpRate = 70;
                limit = rand8() % 5 + 5;
                leanTime = rand8() % 10 + 10;
                reactRate = 40;
                if (car->speed >= -5.0f) {
                    pumpWait = rand8() & 1;
                } else {
                    pumpWait = 0;
                }
                break;
            case 3:
                pumpRate = 92;
                limit = rand8() % 5 + 1;
                leanTime = rand8() % 5 + 5;
                reactRate = 90;
                pumpWait = 0;
                break;
        }
        if (obj->work[0] & CAR_TILTING) {
            if (rand8() % 100 < reactRate) {
                if (__builtin_fabs(car->lean) != 18.0) {
                    if (obj->work[0] & CAR_TILT_RIGHT) {
                        if (car->levelTime > limit || __builtin_fabs(car->tilt) > limit) {
                            car->comLeanTime[no] = leanTime;
                            car->comStick[no] = 80;
                        }
                    } else if (obj->work[0] & CAR_TILT_LEFT) {
                        if (car->levelTime > limit || __builtin_fabs(car->tilt) > limit) {
                            car->comLeanTime[no] = leanTime;
                            car->comStick[no] = -80;
                        }
                    }
                }
                switch (level) {
                    case 0:
                        car->comBrakeTime[no] = rand8() % 5 + 3;
                        break;
                    case 1:
                        if (__builtin_fabs(car->lean) >= 9.0) {
                            car->comBrakeTime[no] = rand8() % 4 + 2;
                        }
                        break;
                    case 2:
                        if (__builtin_fabs(car->lean) >= 9.0) {
                            car->comBrakeTime[no] = (rand8() & 1) + 1;
                        }
                        break;
                    case 3:
                        car->comBrakeTime[no] = 0;
                        break;
                }
                if (car->isAllCpu == 0) {
                    car->comBrakeTime[no] /= 2;
                }
            }
        }
        if (car->comLeanTime[no] != 0) {
            car->comLeanTime[no]--;
            pad->stickX = car->comStick[no];
        }
        if (car->comBrakeTime[no] != 0) {
            car->comBrakeTime[no]--;
            pad->hold |= PAD_BRAKE;
        }
        if (car->comPumpWait[no] == 0) {
            if (rand8() % 100 < pumpRate && !(pad->hold & PAD_BRAKE)) {
                pad->press |= PAD_PUMP;
            }
            car->comPumpWait[no] = pumpWait;
        } else {
            car->comPumpWait[no]--;
        }
    }
}

// Clears the state of the game.
void handcarHavoc_GameInit(omObjData* obj) {
    handcarHavoc_Phase = 0;
    handcarHavoc_ResultObj = 0;
    handcarHavoc_StartObj = 0;
    handcarHavoc_IsOver = 0;
    handcarHavoc_Winner = -1;
    handcarHavoc_FallenNum = 0;
    handcarHavoc_IsRecord = 0;
    handcarHavoc_SecondTimer = 30;
    handcarHavoc_TimeLeft = 300;
    obj->func_ptr = &handcarHavoc_GameMain;
}

// Phases of the game: intro, play and result.
void handcarHavoc_GameMain(omObjData *obj) {
    s32 i;

    switch (handcarHavoc_Phase) {
        case HANDCAR_INTRO:
            if (handcarHavoc_StartObj == NULL) {
                handcarHavoc_StartObj = omAddObj(40, 0, 0, -1, handcarHavoc_StartMain);
            }
            break;
        case HANDCAR_PLAY:
            for (i = 0; i < TEAM_MAX; i++) {
                if (((HandcarWork *)handcarHavoc_CarObjs[i]->data)->isGoal == 1) {
                    break;
                }
            }
            if (i != TEAM_MAX) {
                handcarHavoc_Phase = HANDCAR_RESULT;
                handcarHavoc_ResultState = RESULT_GOAL;
                handcarHavoc_Winner = handcarHavoc_WinnerGet();
                handcarHavoc_CarStopStart(handcarHavoc_CarObjs[0]);
                handcarHavoc_CarStopStart(handcarHavoc_CarObjs[1]);
                handcarHavoc_CameraEndStart(handcarHavoc_CarObjs[handcarHavoc_Winner]);
            }
            if (--handcarHavoc_SecondTimer == 0) {
                if (--handcarHavoc_TimeLeft == 30) {
                    GMesCreate(8, 30, 160, 32);
                } else if (handcarHavoc_TimeLeft == 0 && handcarHavoc_Phase == HANDCAR_PLAY) {
                    handcarHavoc_Phase = HANDCAR_RESULT;
                    handcarHavoc_ResultState = 6;
                    GMesTimerEnd();
                    for (i = 0; i < TEAM_MAX; i++) {
                        omObjData *car = handcarHavoc_CarObjs[i];

                        if (!(car->work[0] & 2) && !(car->work[0] & 4)) {
                            handcarHavoc_CarStopStart(car);
                        }
                    }
                }
                handcarHavoc_SecondTimer = 30;
            }
            GMesTimerValueSet(handcarHavoc_TimeLeft);
            break;
        case HANDCAR_RESULT:
            if (handcarHavoc_ResultObj == NULL) {
                handcarHavoc_ResultObj = omAddObj(40, 0, 0, -1, handcarHavoc_ResultMain);
            }
            break;
    }
}

// Loads the stage, the path of the rails and the background.
void handcarHavoc_TrackInit(omObjData *obj) {
    f32 angle;
    s32 j;
    s32 i;

    handcarHavoc_BgAnim = InitSprite(0x430006);
    handcarHavoc_BgSpr = InitEspriteSlot(handcarHavoc_BgAnim, 0, 1);
    espDispOff(handcarHavoc_BgSpr);
    handcarHavoc_BgInit();
    handcarHavoc_BgLayerInit(handcarHavoc_BgSpr, &handcarHavoc_BgLayer, 0.0f, 0.0f);
    handcarHavoc_BgLayerInit(handcarHavoc_BgSpr, &handcarHavoc_BgLayerEnd->nextLayer, 0.0f, 0.0f);
    handcarHavoc_BgLayer.x0 = 0;
    handcarHavoc_BgLayer.y0 = 0;
    handcarHavoc_BgLayer.x1 = 0x90;
    handcarHavoc_BgLayer.y1 = 0xF0;
    handcarHavoc_BgLayer.scaleY = 0x266;
    handcarHavoc_BgLayer.y = -70.0f;
    ((s16 *) &handcarHavoc_BgLayer)[0x19] = 0xA0;
    ((s16 *) &handcarHavoc_BgLayer)[0x1A] = 0;
    ((s16 *) &handcarHavoc_BgLayer)[0x1B] = 0x140;
    ((s16 *) &handcarHavoc_BgLayer)[0x1C] = 0xF0;
    ((s16 *) &handcarHavoc_BgLayer)[0x22] = 0x266;
    ((f32 *) &handcarHavoc_BgLayer)[0x13] = -70.0f;
    handcarHavoc_BgDraw((struct BgLayer *) ((s32) &handcarHavoc_BgLayer.x0 - 2));
    i = 0;
    do {
        for (j = 0; j < 0x28; j++) {
            handcarHavoc_BgLayerEnd[i].angle += handcarHavoc_BgLayerEnd[i].angleSpeed;
            if (handcarHavoc_BgLayerEnd[i].angle < 0.0f) {
                handcarHavoc_BgLayerEnd[i].angle += 360.0f;
            }
            angle = handcarHavoc_BgLayerEnd[i].angle;
            if (angle >= 360.0f) {
                handcarHavoc_BgLayerEnd[i].angle = angle - 360.0f;
            }
        }
        i++;
        j = 0;
    } while (i < 2);
    obj->model[0] = LoadFormFile(0x430000, 0x689);
    Hu3DModelCameraSet(obj->model[0], 1);
    obj->model[1] = Hu3DModelLink(obj->model[0]);
    Hu3DModelCameraSet(obj->model[1], 2);
    obj->model[2] = LoadFormFile(0x430008, 0x689);
    Hu3DModelCameraSet(obj->model[2], 1);
    obj->model[3] = Hu3DModelLink(obj->model[2]);
    Hu3DModelCameraSet(obj->model[3], 2);
    obj->model[4] = LoadFormFile(0x280007, 0x689);
    Hu3DModelCameraSet(obj->model[4], 1);
    Hu3DModelScaleSet(obj->model[4], 3.0f, 1.0f, 3.0f);
    obj->model[5] = LoadFormFile(0x280007, 0x689);
    Hu3DModelCameraSet(obj->model[5], 2);
    Hu3DModelScaleSet(obj->model[5], 3.0f, 1.0f, 3.0f);
    HuTexSizeGet((s8 *) "00mt037_DEF", &handcarHavoc_FloorTexSize);
    Hu3DModelVtxBufferCopy(obj->model[4]);
    Hu3DModelVtxBufferCopy(obj->model[5]);
    handcarHavoc_FloorScrollX2 = handcarHavoc_FloorScrollY1 = handcarHavoc_FloorScrollX1 = handcarHavoc_FloorScrollY1 = 0.0f;
    obj->model[7] = LoadFormFile(0x43000A, 0x689);
    Hu3DModelCameraSet(obj->model[7], 1);
    Hu3DModelScaleSet(obj->model[7], 7.5f, 1.0f, 7.5f);
    obj->model[8] = Hu3DModelLink(obj->model[7]);
    Hu3DModelCameraSet(obj->model[8], 2);
    Hu3DModelScaleSet(obj->model[8], 7.5f, 1.0f, 7.5f);
    handcarHavoc_RailModel = LoadFormFile(0x430007, 0x80D);
    handcarHavoc_Rail = (RailPos *) (&HmfModelData[handcarHavoc_RailModel])->hmf->srcVtx;
    handcarHavoc_RailNum = (&HmfModelData[handcarHavoc_RailModel])->hmf->srcVtxNum;
    handcarHavoc_RailLengthInit();
    handcarHavoc_MapCreate();
    handcarHavoc_LightAngle = 0.0f;
    omSetObjPrio((s32) obj, 0x190);
    obj->func_ptr = handcarHavoc_TrackMain;
}

// Keeps the floor under the cameras and moves its texture and the red light.
void handcarHavoc_TrackMain(omObjData *obj) {
    f32 z;
    f32 x;

    x = CenterM[0].x + (sindf(CRotM[0].y) * -2000.0f);
    z = CenterM[0].z + (cosdf(CRotM[0].y) * -2000.0f);
    Hu3DModelPosSet(obj->model[4], x, *handcarHavoc_FloorY, z);
    Hu3DModelPosSet(obj->model[7], x, *handcarHavoc_FloorY + 20.0f, z);
    x = CenterM[1].x + (sindf(CRotM[1].y) * -2000.0f);
    z = CenterM[1].z + (cosdf(CRotM[1].y) * -2000.0f);
    Hu3DModelPosSet(obj->model[5], x, handcarHavoc_FloorY[1], z);
    Hu3DModelPosSet(obj->model[8], x, handcarHavoc_FloorY[1] + 20.0f, z);
    Hu3DModelRotSet(obj->model[4], 0.0f, CRotM[0].y, 0.0f);
    Hu3DModelRotSet(obj->model[5], 0.0f, CRotM[1].y, 0.0f);
    Hu3DModelRotSet(obj->model[7], 0.0f, CRotM[0].y, 0.0f);
    Hu3DModelRotSet(obj->model[8], 0.0f, CRotM[1].y, 0.0f);
    if (((omPauseChk()) + omAllPauseF) == 0) {
        handcarHavoc_FloorScrollY1 += sindf(CRotM[0].y) * 0.7f;
        handcarHavoc_FloorScrollX1 += cosdf(CRotM[0].y) * 0.7f;
        handcarHavoc_FloorScrollY2 += sindf(CRotM[1].y) * 0.7f;
        handcarHavoc_FloorScrollX2 += cosdf(CRotM[1].y) * 0.7f;
    }
    Hu3DModelObjTexScrollSet(obj->model[4], handcarHavoc_FloorScrollX1, handcarHavoc_FloorScrollY1, handcarHavoc_FloorTexSize.width, handcarHavoc_FloorTexSize.height, (s32) ("00m_037"), 1);
    Hu3DModelObjTexScrollSet(obj->model[5], handcarHavoc_FloorScrollX2, handcarHavoc_FloorScrollY2, handcarHavoc_FloorTexSize.width, handcarHavoc_FloorTexSize.height, (s32) ("00m_037"), 1);
    handcarHavoc_LightDir.x += sindf(handcarHavoc_LightAngle) * 4.0f;
    handcarHavoc_LightDir.z += cosdf(handcarHavoc_LightAngle) * 4.0f;
    handcarHavoc_LightAngle += 10.0f;
    if (handcarHavoc_LightAngle >= 360.0f) {
        handcarHavoc_LightAngle -= 360.0f;
    }
    handcarHavoc_LightRed = (cosdf(handcarHavoc_LightAngle) * 60.0f) + 195.0f;
    HmfLightColorSet(2, handcarHavoc_LightRed, 0, 0);
    HmfLightDirSet(2, handcarHavoc_LightDir.x, handcarHavoc_LightDir.y, handcarHavoc_LightDir.z);
}

// Adds the display of the way in the middle of the screen.
void handcarHavoc_MapCreate(void) {
    s32 i;
    u16 spr;

    for (i = 0; i < 16; i++) {
        spr = InitEspriteSlot(handcarHavoc_MapAnim, 0, 1);
        espAttrSet(spr, 8);
        SetBasicSpritePos(spr, 160, i * 16);
        ShowBasicSprite(spr);
    }
    spr = InitEspriteSlot(handcarHavoc_MapGoalAnim, 0, 1);
    espAttrSet(spr, 8);
    SetBasicSpritePos(spr, 160, 24);
    ShowBasicSprite(spr);
}

// Sets up the car of the first team.
void handcarHavoc_Car1Init(omObjData *obj) {
    handcarHavoc_CarInit(obj, 0, 9870.0f, 0, 12375.0f);
}

// Sets up the car of the second team.
void handcarHavoc_Car2Init(omObjData *obj) {
    handcarHavoc_CarInit(obj, 1, 9870.0f, 0, 12375.0f);
}

// Loads a car and its two players.
void handcarHavoc_CarInit(omObjData *obj, u16 team, f32 x0, f32 y0, f32 z0) {
    Vec3f pos;
    Vec3f rot;
    s16 camera;
    HandcarWork *car;
    f32 x;
    s32 i;
    s32 file;
    u16 rider;
    u16 comNum;
    u8 character;

    rider = 0;
    if (team == 0) {
        camera = 1;
    } else {
        camera = 2;
    }
    car = obj->data = HuMemAllocTag(0xF8, 0x7918);
    car->team = team;
    car->leanTarget = 0.0f;
    car->lean = 0.0f;
    car->tilt = 0.0f;
    car->unk_00 = 0.0f;
    car->pump = 0.0f;
    car->railPoint[1] = 0;
    car->railPoint[0] = 0;
    car->distance = 0.0f;
    car->isGoal = 0;
    car->isRunSe = 0;
    car->isSparkSe = 0;
    car->sparkNum[0][0] = 0;
    car->sparkNum[0][1] = 0;
    car->sparkNum[1][0] = 0;
    car->sparkNum[1][1] = 0;
    car->isBraking = 0;
    car->unk_94 = car->tiltTime = car->levelTime = 0.0f;
    car->comLeanTime[1] = 0;
    car->comLeanTime[0] = 0;
    car->comStick[1] = 0;
    car->comStick[0] = 0;
    car->comBrakeTime[1] = 0;
    car->comBrakeTime[0] = 0;
    car->comPumpWait[1] = 0;
    car->comPumpWait[0] = 0;
    car->lastPoint = 0;
    obj->work[0] = 1;
    car->markSpr = InitEspriteSlot((team == 0) ? handcarHavoc_MarkAnim1 : handcarHavoc_MarkAnim2, 0, 1);
    espAttrSet(car->markSpr, 8);
    ShowBasicSprite(car->markSpr);
    if (team == 0) {
        obj->model[0] = LoadFormFile(0x430003, 0xA99);
        obj->model[1] = LoadFormFile(0x430002, 0x20A99);
        Hu3DMotionAttrChange(obj->model[0], 1, 1);
        Hu3DMotionAttrChange(obj->model[1], 1, 1);
        LoadFormFile(0x430005, 0x2068D);
        obj->model[2] = LoadFormFile(0x430002, 0x20A8D);
        Hu3DModelTexReplace(obj->model[2], (s32) "64mt001b2_DEF", (s32) "64mt001e_DEF");
        Hu3DModelRemakeStatic(obj->model[2]);
        Hu3DModelDynamicFree(obj->model[2]);
    } else {
        obj->model[0] = Hu3DModelLink(handcarHavoc_CarObjs[0]->model[0]);
        obj->model[1] = Hu3DModelLink(handcarHavoc_CarObjs[0]->model[1]);
        Hu3DMotionAttrChange(obj->model[0], 1, 1);
        Hu3DMotionAttrChange(obj->model[1], 1, 1);
        obj->model[2] = Hu3DModelLink(handcarHavoc_CarObjs[0]->model[2]);
    }
    Hu3DMotionAttrChange(obj->model[2], 1, 1);
    Hu3DModelCameraSet(obj->model[0], camera);
    Hu3DModelCameraSet(obj->model[1], camera);
    Hu3DModelCameraSet(obj->model[2], camera);
    car->speed = 0.0f;
    car->maxSpeed = 101.851845f;
    car->motionDir[1] = 0;
    car->motionDir[0] = 0;
    comNum = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == team) {
            if (GwPlayer[i].flags & 1) {
                switch (GwPlayer[i].cpu_difficulty) {
                case 0:
                    car->maxSpeed -= 3.7037037037037037;
                    break;
                case 1:
                    car->maxSpeed -= 2.7777777777777777;
                    break;
                case 2:
                    car->maxSpeed -= 1.8518518518518519;
                    break;
                case 3:
                    car->maxSpeed -= 0.9259259259259259;
                    break;
                }
                comNum++;
            }
            car->playerNo[rider] = i;
            character = GwPlayer[i].character;
            file = CharFileNoTbl[character].motionDir;
            obj->model[rider + 3] = LoadFormFile(file | CharFileNoTbl[character].model[0], 0xA99);
            MotionRead(obj, rider + 3, file | 0x82);
            MotionRead(obj, rider + 1, file | 0x2E);
            MotionRead(obj, rider + 5, file);
            MotionRead(obj, rider + 9, file | 1);
            MotionRead(obj, rider + 7, file | 5);
            if (rand8() & 1) {
                MotionRead(obj, rider + 11, file | 0xF);
            } else {
                MotionRead(obj, rider + 11, file | 0x38);
            }
            if (GwPlayer[i].character != 5) {
                MotionRead(obj, rider + 13, file | 0x10);
            } else {
                MotionRead(obj, rider + 13, file | 0x3C);
            }
            Hu3DMotionCopy(obj->model[rider + 3], obj->motion[rider + 1]);
            Hu3DMotionAttrChange(obj->model[rider + 3], 1, 1);
            car->riderSpr[rider] = InitEspriteSlot((s16) InitSprite(handcarHavoc_RiderSpriteFiles[character]), 0, 1);
            ShowBasicSprite(car->riderSpr[rider]);
            car->riderOfs[rider] = handcarHavoc_RiderOffset[GwPlayer[i].character];
            if (rider == 0) {
                car->motionDir[3] = 1;
                espAttrSet(car->riderSpr[0], 8);
            } else {
                s16 *p = (s16 *) car + rider;

                p[0x60] = 0;
                espAttrSet(((u16 *) p)[0x6F], 8);
                car->riderOfs[rider] = -car->riderOfs[rider];
            }
            Hu3DModelCameraSet(obj->model[rider + 3], camera);
            rider++;
        }
    }
    if (comNum < 2) {
        car->maxSpeed = 101.851845f;
        car->isAllCpu = 0;
    } else {
        car->isAllCpu = 1;
    }
    handcarHavoc_RailCenterGet(car->railPoint[1], &pos);
    omSetTra(obj, pos.x, pos.y, pos.z);
    rot.x = 0.0f;
    rot.y = 90.0f;
    rot.z = 0.0f;
    for (i = 0; i < 2; i++) {
        x = sindf(rot.y) * handcarHavoc_AxleOffset[i] + obj->trans.x;
        car->railPos[i] = handcarHavoc_RailPointDistGet(x, obj->trans.y, cosdf(rot.y) * handcarHavoc_AxleOffset[i] + obj->trans.z, car->railPoint[i]);
    }
    handcarHavoc_RailLength -= car->railPos[0];
    handcarHavoc_CarRailPosGet(obj, &rot, &pos);
    car->oldRot[0] = car->rot[0] = rot.x;
    car->oldRot[1] = car->rot[1] = rot.y;
    car->oldRot[2] = car->rot[2] = rot.z;
    omSetTra(obj, pos.x, pos.y, pos.z);
    handcarHavoc_CarModelSet(obj);
    car->oldDir[0] = car->dir[0];
    car->oldDir[1] = car->dir[1];
    car->oldDir[2] = car->dir[2];
    handcarHavoc_FloorY[team] = obj->trans.y + -1500.0f;
    handcarHavoc_CarMotionMain(obj);
    handcarHavoc_CarMarkSet(obj);
    handcarHavoc_SparkInit(team);
    obj->func_ptr = handcarHavoc_CarMain;
}

// One step of a car: pads, pumping, leaning, rails and sound.
void handcarHavoc_CarMain(omObjData *obj) {
    Vec3f rot;
    Vec pos;
    struct {
        s8 x;
        s8 y;
        u16 trg;
        u16 btn;
    } pad[2];
    HandcarWork *car;
    f32 step;
    u16 team;
    u16 playerNo;
    u16 port;
    s16 i;

    car = obj->data;
    team = car->team;
    if (handcarHavoc_Phase == 0) {
        return;
    }
    if (handcarHavoc_Phase == 1) {
        for (i = 0; i < 2; i++) {
            playerNo = (&car->playerNo[0])[i];
            port = GwPlayer[playerNo].port;
            if (!(GwPlayer[playerNo].flags & 1)) {
                pad[i].x = ContStkX[port];
                pad[i].y = ContStkY[port];
                pad[i].trg = ContBtnTrg[port];
                pad[i].btn = ContBtn[port];
            } else {
                handcarHavoc_ComMain(obj, (struct HandcarPad *) &pad[i], i);
            }
        }
        car->leanTarget = 0.0f;
        for (i = 0; i < 2; i++) {
            if (pad[i].trg & 0x8000) {
                car->pump += 0.3f;
                if (car->pump > 5.0f) {
                    car->pump = 5.0f;
                }
                car->speed -= 2.5f;
            }
            car->leanTarget += handcarHavoc_LeanGet(pad[i].x);
        }
        step = 0.2f;
        if (car->speed < 0.0f) {
            car->speed += step;
            if (car->speed > 0.0f) {
                car->speed = 0.0f;
            }
        } else {
            car->speed -= step;
            if (car->speed < 0.0f) {
                car->speed = 0.0f;
            }
        }
        car->speed += -car->dir[1] * 5.0f;
        car->isBraking = 0;
        for (i = 0; i < 2; i++) {
            if (pad[i].btn & 0x4000) {
                car->speed *= 0.97f;
                car->isBraking = 1;
            }
        }
    }
    if (car->speed > car->maxSpeed) {
        car->speed = car->maxSpeed;
    }
    if (-car->maxSpeed > car->speed) {
        car->speed = -car->maxSpeed;
    }
    if ((car->speed != 0.0f) && (car->isRunSe == 0)) {
        car->runSe = HuAudFXPlayPlayerChecked(team + 0x33D, team);
        car->isRunSe = 1;
    }
    if (car->isRunSe == 1) {
        HuAudFXPitchSet(car->runSe, (s16) (fabs(car->speed) * 5.40000057220459));
        if (fabs(car->speed) <= 0.5) {
            HuAudFXStop(car->runSe);
            car->isRunSe = 0;
        }
    }
    if (((u16) handcarHavoc_CarRailMove(obj) == 1) && (handcarHavoc_Phase != 2)) {
        car->isGoal = 1;
    }
    handcarHavoc_CarRailPosGet(obj, &rot, &pos);
    car->rot[0] = rot.x;
    car->rot[1] = rot.y;
    car->rot[2] = rot.z;
    if (car->rot[0] < 0.0f) {
        car->rot[0] += 360.0f;
    }
    if (car->rot[0] >= 360.0f) {
        car->rot[0] -= 360.0f;
    }
    if (car->rot[1] < 0.0f) {
        car->rot[1] += 360.0f;
    }
    if (car->rot[1] >= 360.0f) {
        car->rot[1] -= 360.0f;
    }
    if (car->rot[2] < 0.0f) {
        car->rot[2] += 360.0f;
    }
    if (car->rot[2] >= 360.0f) {
        car->rot[2] -= 360.0f;
    }
    if (car->lean > car->leanTarget) {
        car->lean -= 2.0f;
        if (car->lean < car->leanTarget) {
            car->lean = car->leanTarget;
        }
    } else if (car->lean < car->leanTarget) {
        car->lean += 2.0f;
        if (car->lean > car->leanTarget) {
            car->lean = car->leanTarget;
        }
    }
    handcarHavoc_CarTiltMain(obj);
    omSetTra(obj, pos.x, pos.y, pos.z);
    handcarHavoc_CarModelSet(obj);
    handcarHavoc_CarMarkSet(obj);
    handcarHavoc_CarMotionMain(obj);
    if (car->pump >= 0.1f) {
        car->pump -= 0.06f;
    } else {
        car->pump = 0.0f;
    }
    for (i = 0; i < 3; i++) {
        (&car->oldDir[0])[i] = (&car->dir[0])[i];
        (&car->oldRot[0])[i] = (&car->rot[0])[i];
    }
    handcarHavoc_FloorY[team] = obj->trans.y + -1500.0f;
    handcarHavoc_SparkMain(car);
}

// Tilts a car that is too fast in a curve. It tips over when it tilts far for 15 frames; when both players lean, it only loses speed.
void handcarHavoc_CarTiltMain(omObjData *obj) {
    HandcarWork *car = obj->data;
    f32 step;

    if (car->tilt != 0.0f) {
        step = car->leanTarget * 0.021f;
        if (car->tilt < 0.0f) {
            if (step > 0.0f) {
                car->tilt += step;
                if (car->tilt > 0.0f) {
                    car->tilt = 0.0f;
                }
            }
        } else if (step < 0.0f) {
            car->tilt += step;
            if (car->tilt < 0.0f) {
                car->tilt = 0.0f;
            }
        }
    }
    switch (handcarHavoc_CarTurnGet(obj)) {
        case 0:
            obj->work[0] &= ~(CAR_TILTING | CAR_LEVEL | CAR_TILT_RIGHT | CAR_TILT_LEFT);
            if (car->tilt > 0.0f) {
                car->tilt -= 2.0f;
                if (car->tilt < 0.0f) {
                    car->tilt = 0.0f;
                }
            } else {
                car->tilt += 2.0f;
                if (car->tilt > 0.0f) {
                    car->tilt = 0.0f;
                }
            }
            if (car->tiltTime != 0.0f) {
                car->tiltTime -= 1.0f;
            }
            if (car->levelTime != 0.0f) {
                car->levelTime -= 1.0f;
            }
            break;
        case 1:
            obj->work[0] |= CAR_TILTING;
            if (__builtin_fabs(car->tilt) >= 21.0) {
                car->tiltTime += 1.0f;
            } else {
                car->tiltTime = 0.0f;
            }
            omVibrate(car->playerNo[0], 5, 0, 5);
            omVibrate(car->playerNo[1], 5, 0, 5);
            if (obj->work[0] & CAR_TILT_RIGHT) {
                car->tilt += 1.25f;
                if (car->tilt >= 25.0f) {
                    car->tilt = 25.0f;
                }
            } else {
                car->tilt -= 1.25f;
                if (car->tilt <= -25.0f) {
                    car->tilt = -25.0f;
                }
            }
            if (car->tiltTime >= 15.0f) {
                obj->func_ptr = handcarHavoc_CarTipMain;
            }
            break;
        case 2:
            obj->work[0] |= CAR_LEVEL;
            car->levelTime += 1.0f;
            if (car->levelTime >= 15.0f) {
                car->speed *= 0.5f;
                car->levelTime = 0.0f;
            }
            break;
    }
}

// Returns 0 when a car is slow enough for the curve, 1 when it tilts, and 2 when the players hold it by leaning. Also sets the side.
u16 handcarHavoc_CarTurnGet(omObjData *obj) {
    f32 angle;
    f32 angle2;
    f32 turn;
    f32 *work;
    s32 result;

    work = obj->data;
    if (work[2] == 0.0f) {
        return 0;
    }
    if (work[0xF] == work[0xC]) {
        return 0;
    }
    angle = work[15];
    angle2 = work[12];
    if (angle > 180.0f) {
        angle -= 360.0f;
    }
    if (angle2 > 180.0f) {
        angle2 -= 360.0f;
    }
    turn = angle - angle2;
    if (work[2] > 0.0f) {
        turn = -turn;
    }
    angle = fabsf(turn);
    if (angle < 1.0f) {
        return 0;
    }
    angle2 = ((turn > 0.0f) ? work[5] : -work[5]) * 0.085f;
    angle = (angle + angle2) * 10.0f;
    if (angle + fabs(work[2]) < 80.0) {
        return 0;
    }
    if (fabs(work[5]) != 18.0) {
        result = 1;
        if (turn > 0.0f) {
            handcarHavoc_CarSparkAdd(obj, 0);
            obj->work[0] |= 0x20;
        } else {
            handcarHavoc_CarSparkAdd(obj, 1);
            obj->work[0] |= 0x40;
        }
    } else {
        result = 2;
        if (work[6] == 0.0f) {
            if (turn > 0.0f) {
                handcarHavoc_CarSparkAdd(obj, 1);
                obj->work[0] |= 0x20;
            } else {
                handcarHavoc_CarSparkAdd(obj, 0);
                obj->work[0] |= 0x40;
            }
        }
    }
    return result;
}

// Places the models of a car and its players.
void handcarHavoc_CarModelSet(omObjData *obj) {
    HandcarWork *car = obj->data;
    Vec pos;
    f32 tiltX = sindf(car->rot[1]) * car->tilt;
    f32 tiltZ = cosdf(car->rot[1]) * car->tilt;
    f32 leanX = sindf(car->rot[1]) * car->lean + tiltX;
    f32 leanZ = cosdf(car->rot[1]) * car->lean + tiltZ;
    f32 height = __builtin_fabs(sindf(car->tilt)) * 75.0;

    omSetTra(obj, obj->trans.x, height + obj->trans.y, obj->trans.z);
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, car->rot[1], 0.0f);
    omSetRot(obj, tiltX + car->rot[0], 0.0f, tiltZ + car->rot[2]);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    HuMtxRotXYZF(HmfModelData[obj->model[1]].mtx, 0.0f, car->rot[1], 0.0f);
    Hu3DModelRotSet(obj->model[1], leanX + car->rot[0], 0.0f, leanZ + car->rot[2]);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    HuMtxRotXYZF(HmfModelData[obj->model[2]].mtx, 0.0f, car->rot[1], 0.0f);
    Hu3DModelRotSet(obj->model[2], leanX + car->rot[0], 0.0f, leanZ + car->rot[2]);
    if (car->isBraking == 0) {
        Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
    } else {
        Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    handcarHavoc_RiderPosGet(obj, 0, &pos);
    Hu3DModelPosSet(obj->model[3], pos.x, pos.y, pos.z);
    HuMtxRotXYZF(HmfModelData[obj->model[3]].mtx, 0.0f, car->rot[1] + 180.0f, 0.0f);
    Hu3DModelRotSet(obj->model[3], leanX + car->rot[0], 0.0f, leanZ + car->rot[2]);
    handcarHavoc_RiderPosGet(obj, 1, &pos);
    Hu3DModelPosSet(obj->model[4], pos.x, pos.y, pos.z);
    HuMtxRotXYZF(HmfModelData[obj->model[4]].mtx, 0.0f, car->rot[1], 0.0f);
    Hu3DModelRotSet(obj->model[4], leanX + car->rot[0], 0.0f, leanZ + car->rot[2]);
}

// How far a player leans, from the stick.
f32 handcarHavoc_LeanGet(s8 stick) {
    s8 value = stick;
    f32 lean;

    if (stick < 0.0f) {
        lean = 1.0f;
    } else {
        lean = -1.0f;
    }

    value = fabs(value);

    if (value == 0.0f) {
        lean *= 0.0f;
    } else {
        if (value >= 0x46) {
            lean =  lean* 9.0f;
        } else {
            lean *= 4.5f;
        }
    }
    return lean;
}

// A car tips over; at 60 degrees the players are thrown off and it falls.
void handcarHavoc_CarTipMain(omObjData *obj) {
    Vec3f rot;
    Vec pos;
    HandcarWork *car;
    f32 tilt;
    f32 tilt2;
    f32 angle2;
    f32 angle4;
    f32 angle6;
    f32 angle;
    f32 angle3;
    f32 angle5;
    s32 i;

    car = obj->data;
    if (obj->work[0] & 0x20) {
        tilt = car->tilt + 4.0f;
        car->tilt = tilt;
        if (tilt >= 60.0f) {
            handcarHavoc_RiderThrow(obj);
            obj->func_ptr = handcarHavoc_CarFallMain;
        }
    } else if (obj->work[0] & 0x40) {
        tilt2 = car->tilt - 4.0f;
        car->tilt = tilt2;
        if (tilt2 <= -60.0f) {
            handcarHavoc_RiderThrow(obj);
            obj->func_ptr = handcarHavoc_CarFallMain;
        }
    }
    car->isBraking = 0;
    handcarHavoc_CarRailMove(obj);
    handcarHavoc_CarRailPosGet(obj, &rot, &pos);
    car->rot[0] = rot.x;
    car->rot[1] = rot.y;
    car->rot[2] = rot.z;
    angle = car->rot[0];
    if (angle < 0.0f) {
        car->rot[0] = angle + 360.0f;
    }
    angle2 = car->rot[0];
    if (angle2 >= 360.0f) {
        car->rot[0] = angle2 - 360.0f;
    }
    angle3 = car->rot[1];
    if (angle3 < 0.0f) {
        car->rot[1] = angle3 + 360.0f;
    }
    angle4 = car->rot[1];
    if (angle4 >= 360.0f) {
        car->rot[1] = angle4 - 360.0f;
    }
    angle5 = car->rot[2];
    if (angle5 < 0.0f) {
        car->rot[2] = angle5 + 360.0f;
    }
    angle6 = car->rot[2];
    if (angle6 >= 360.0f) {
        car->rot[2] = angle6 - 360.0f;
    }
    if (car->lean > car->leanTarget) {
        car->lean -= 2.0f;
        if (car->lean < car->leanTarget) {
            car->lean = car->leanTarget;
        }
    } else if (car->lean < car->leanTarget) {
        car->lean += 2.0f;
        if (car->leanTarget < car->lean) {
            car->lean = car->leanTarget;
        }
    }
    omSetTra(obj, pos.x, pos.y, pos.z);
    handcarHavoc_CarModelSet(obj);
    handcarHavoc_CarMarkSet(obj);
    for (i = 0; i < 3; i++) {
        car->oldDir[i] = car->dir[i];
        car->oldRot[i] = car->rot[i];
    }
    handcarHavoc_FloorY[car->team] = obj->trans.y + -1500.0f;
    obj->work[0] |= 2;
}

// Throws both players off a car and starts its fall.
void handcarHavoc_RiderThrow(omObjData *obj) {
    Vec3f pos;
    CarBytes *car;
    f32 angle2;
    f32 carAngle;
    f32 angle;
    omObjData *riderObj;
    s32 i;
    u16 no;
    FallWork *fall;

    car = obj->data;
    for (i = 0; i < 2; i++) {
        riderObj = omAddObj(0x64, 1, 1, -1, handcarHavoc_RiderFallMain);
        fall = riderObj->data = HuMemAllocTag(0x18, 0x7918);
        if (obj->work[0] & 0x20) {
            angle = ((f32 *) car)[0xC] - 90.0f;
            goto block_5;
        }
        if (obj->work[0] & 0x40) {
            angle = ((f32 *) car)[0xC] + 90.0f;
block_5:
            fall->angle = angle;
        }
        angle2 = fall->angle;
        if (angle2 < 0.0f) {
            fall->angle = angle2 + 360.0f;
        }
        if (fall->angle >= 360.0f) {
            fall->angle = fall->angle - 360.0f;
        }
        carAngle = ((f32 *) car)[0xC];
        riderObj->model[0] = obj->model[i + 3];
        riderObj->motion[0] = obj->motion[i + 3];
        handcarHavoc_RiderPosGet(obj, i, &pos);
        omSetTra(riderObj, pos.x, pos.y, pos.z);
        omSetRot(riderObj, 0.0f, carAngle, 0.0f);
        Hu3DMotionCopy(riderObj->model[0], riderObj->motion[0]);
        fall->velY = fall->startAngle = 10.0f;
        fall->time = 0.0f;
        fall->gravity = 2.5f;
        fall->speed = 40.0f;
        CharFXPlayPlayer(0x45F, *(s16 *) ((s32) car + (i * 2) + 0xB2));
        no = ((u16 *) car)[0x58];
        handcarHavoc_TimeObj->work[no] = 0;
    }
    if (((u16 *) car)[0x69] == 1) {
        HuAudFXStop(((s16 *) car)[0x6A]);
        ((u16 *) car)[0x69] = 0;
    }
    ((f32 *) car)[0x29] = 10.0f;
    ((f32 *) car)[0x26] = 10.0f;
    ((s32 *) car)[0x27] = 0;
    ((f32 *) car)[0x28] = 2.5f;
    ((f32 *) car)[0x2A] = 40.0f;
    handcarHavoc_CameraFallStart(obj);
    handcarHavoc_FallenNum++;
}

// A car falls down beside the rails. The game ends when both cars have fallen.
void handcarHavoc_CarFallMain(omObjData *obj) {
    HandcarWork *car;
    f32 time;
    f32 moveY;
    f32 leanZ;
    f32 moveX;
    f32 leanX;
    f32 tiltZ;
    f32 tiltX;
    f32 moveZ;
    f32 angle;
    omObjData *otherCar;

    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    car = obj->data;
    if (obj->work[0] & 0x20) {
        angle = car->rot[1] - 90.0f;
        car->tilt += 1.0f;
    } else {
        angle = car->rot[1] + 90.0f;
        car->tilt -= 1.0f;
    }
    moveX = sindf(angle) * car->fallSpeed;
    moveY = (sindf(car->fallAngle) * car->fallSpeedY * (car->fallTime)) - (car->fallGravity * (car->fallTime) * (car->fallTime));
    moveZ = cosdf(angle) * car->fallSpeed;
    omSetTra(obj, moveX + obj->trans.x, moveY + obj->trans.y, moveZ + obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    tiltX = sindf(car->rot[1]) * car->tilt;
    tiltZ = cosdf(car->rot[1]) * car->tilt;
    leanX = (sindf(car->rot[1]) * car->lean) + tiltX;
    leanZ = (cosdf(car->rot[1]) * car->lean) + tiltZ;
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx[0], 0.0f, car->rot[1], 0.0f);
    omSetRot(obj, tiltX + car->rot[0], 0.0f, tiltZ + car->rot[2]);
    HuMtxRotXYZF(HmfModelData[obj->model[1]].mtx[0], 0.0f, car->rot[1], 0.0f);
    Hu3DModelRotSet(obj->model[1], leanX + car->rot[0], 0.0f, leanZ + car->rot[2]);
    HuMtxRotXYZF(HmfModelData[obj->model[2]].mtx[0], 0.0f, car->rot[1], 0.0f);
    Hu3DModelRotSet(obj->model[2], leanX + car->rot[0], 0.0f, leanZ + car->rot[2]);
    handcarHavoc_SparkMain(car);
    time = car->fallTime + 1.0f;
    car->fallTime = time;
    if (time >= 30.0f) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        Hu3DModelAttrChange(obj->model[2], 4, 4);
        obj->func_ptr = NULL;
        if ((handcarHavoc_FallenNum == 2) && (handcarHavoc_Phase != handcarHavoc_FallenNum) && (handcarHavoc_ResultState != 6)) {
            HuAudSeqFadeOut(0x28);
            handcarHavoc_Phase = 2;
            handcarHavoc_ResultState = 6;
        }
        obj->work[0] |= 4;
        if (((car->playerNo[0] == 0) || (car->playerNo[1] == 0)) && (handcarHavoc_Phase != 2) && (handcarHavoc_IsIsland != 0)) {
            handcarHavoc_Phase = 2;
            handcarHavoc_ResultState = 8;
            otherCar = handcarHavoc_CarObjs[car->team ^ 1];
            if (!(((s32 *) otherCar)[0x13] & 0x06000000)) {
                handcarHavoc_CarStopStart(otherCar);
            }
        }
    }
}

// A player who was thrown off falls down.
void handcarHavoc_RiderFallMain(omObjData *obj) {
    FallWork *fall;
    f32 x;
    f32 moveY;

    fall = obj->data;
    moveY = (sindf(fall->startAngle) * fall->velY * fall->time) - (fall->gravity * fall->time * fall->time);
    x = (sindf(fall->angle) * fall->speed) + obj->trans.x;
    omSetTra(obj, x, moveY + obj->trans.y, (cosdf(fall->angle) * fall->speed) + obj->trans.z);
    fall->time += 1.0f;
    if (fall->time >= 30.0f) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        omDelObj(obj);
    }
}

// Lets a car stop after the end.
void handcarHavoc_CarStopStart(omObjData *obj) {
    HandcarWork *car = obj->data;

    if (!(obj->work[0] & 2) && !(obj->work[0] & 4)) {
        if (__builtin_fabs(car->speed) < 60.0 && car->team == handcarHavoc_Winner) {
            car->speed = -60.0f;
        }
        car->brake = __builtin_fabs(car->speed) / 30.0;
        car->stopTime = 30;
        car->leanTarget = 0.0f;
        obj->func_ptr = handcarHavoc_CarStopMain;
    }
}

// A car brakes until it stands.
void handcarHavoc_CarStopMain(omObjData *obj) {
    Vec pos;
    Vec rot;
    HandcarWork *car = obj->data;
    s32 i;

    if (car->speed < 0.0f) {
        car->speed += car->brake;
    } else {
        car->speed -= car->brake;
    }
    handcarHavoc_CarRailMove(obj);
    if (car->speed != 0.0f && car->isRunSe == 0) {
        car->runSe = HuAudFXPlayPlayerChecked(car->team + 0x33D, car->team);
        car->isRunSe = 1;
    }
    if (car->isRunSe == 1) {
        HuAudFXPitchSet(car->runSe, (s16)(__builtin_fabs(car->speed) * 5.4000006f));
        if (__builtin_fabs(car->speed) <= 0.5) {
            HuAudFXStop(car->runSe);
            car->isRunSe = 0;
        }
    }
    handcarHavoc_CarRailPosGet(obj, &rot, &pos);
    car->rot[0] = rot.x;
    car->rot[1] = rot.y;
    car->rot[2] = rot.z;
    WRAP_ANGLE(car->rot[0]);
    WRAP_ANGLE(car->rot[1]);
    WRAP_ANGLE(car->rot[2]);
    if (car->lean > car->leanTarget) {
        car->lean -= 2.0f;
        if (car->lean < car->leanTarget) {
            car->lean = car->leanTarget;
        }
    } else if (car->lean < car->leanTarget) {
        car->lean += 2.0f;
        if (car->lean > car->leanTarget) {
            car->lean = car->leanTarget;
        }
    }
    if (car->tilt > 0.0f) {
        car->tilt -= 4.0f;
        if (car->tilt < 0.0f) {
            car->tilt = 0.0f;
        }
    } else {
        car->tilt += 4.0f;
        if (car->tilt > 0.0f) {
            car->tilt = 0.0f;
        }
    }
    omSetTra(obj, pos.x, pos.y, pos.z);
    handcarHavoc_CarModelSet(obj);
    handcarHavoc_SparkMain(car);
    handcarHavoc_CarMarkSet(obj);
    for (i = 0; i < 3; i++) {
        car->oldDir[i] = car->dir[i];
        car->oldRot[i] = car->rot[i];
    }
    if (--car->stopTime == 0) {
        if (car->isRunSe == 1) {
            HuAudFXStop(car->runSe);
            car->isRunSe = 0;
        }
        if (handcarHavoc_IsIsland == 0) {
            if (car->team == handcarHavoc_Winner) {
                for (i = 0; i < 2; i++) {
                    Hu3DMotionShiftSet(obj->model[i + 3], Hu3DModelMotionGet(obj->motion[i + 9]), 0, 20, 0);
                    Hu3DMotionAttrChange(obj->model[i + 3], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                }
                obj->func_ptr = handcarHavoc_CarJumpMain;
            } else {
                obj->func_ptr = NULL;
            }
        } else {
            obj->func_ptr = NULL;
            if ((handcarHavoc_ResultState < RESULT_TIME_UP || handcarHavoc_ResultState > RESULT_TIME_UP_WAIT) && handcarHavoc_ResultState != 6) {
                handcarHavoc_ResultState = RESULT_STOPPED;
            }
        }
    } else if (car->team == handcarHavoc_Winner && __builtin_fabs(car->speed) > 60.0) {
        handcarHavoc_CarSparkAdd(obj, 0);
        handcarHavoc_CarSparkAdd(obj, 1);
    }
}

// The players jump off a car that stopped: turn, fly and land.
void handcarHavoc_CarJumpMain(omObjData *obj) {
    HandcarWork *car = obj->data;
    f32 angle;
    f32 height;
    s32 i;

    handcarHavoc_SparkMain(car);
    switch (handcarHavoc_JumpState) {
        case JUMP_TURN:
            angle = handcarHavoc_JumpAngle;
            for (i = 0; i < 2; i++) {
                if (i == 0) {
                    angle = -angle;
                }
                HuMtxRotXYZF(HmfModelData[obj->model[i + 3]].mtx, 0.0f, car->rot[1] - angle, 0.0f);
                if (handcarHavoc_JumpAngle >= 90.0f) {
                    handcarHavoc_JumpState = JUMP_FLY;
                    Hu3DMotionCopy(obj->model[i + 3], obj->motion[i + 7]);
                    handcarHavoc_RiderPosGet(obj, i, &handcarHavoc_JumpStart[i]);
                    handcarHavoc_JumpGoal[i].x = sindf(car->rot[1] - handcarHavoc_JumpAngle) * 300.0f + handcarHavoc_JumpStart[i].x;
                    handcarHavoc_JumpGoal[i].y = obj->trans.y;
                    handcarHavoc_JumpGoal[i].z = cosdf(car->rot[1] - handcarHavoc_JumpAngle) * 300.0f + handcarHavoc_JumpStart[i].z;
                    handcarHavoc_JumpSpeedY[i] = (handcarHavoc_JumpGoal[i].y - handcarHavoc_JumpStart[i].y + 562.5f) / (sindf(70.0f) * 15.0f);
                    handcarHavoc_JumpStepX[i] = sindf(car->rot[1] + 90.0f) * 300.0f / 15.0f;
                    handcarHavoc_JumpStepZ[i] = cosdf(car->rot[1] + 90.0f) * 300.0f / 15.0f;
                    handcarHavoc_JumpTime = 0.0f;
                    handcarHavoc_CameraObjs[car->team]->func_ptr = handcarHavoc_CameraEndSlide;
                }
            }
            handcarHavoc_JumpAngle += 9.0f;
            break;
        case JUMP_FLY:
            handcarHavoc_JumpTime += 1.0f;
            for (i = 0; i < 2; i++) {
                height = sindf(70.0f) * handcarHavoc_JumpSpeedY[i] * handcarHavoc_JumpTime - handcarHavoc_JumpTime * 2.5f * handcarHavoc_JumpTime;
                Hu3DModelPosSet(obj->model[i + 3], handcarHavoc_JumpStart[i].x + handcarHavoc_JumpStepX[i] * handcarHavoc_JumpTime,
                                    handcarHavoc_JumpStart[i].y + height, handcarHavoc_JumpStart[i].z + handcarHavoc_JumpStepZ[i] * handcarHavoc_JumpTime);
            }
            if (handcarHavoc_JumpTime >= 15.0f) {
                for (i = 0; i < 2; i++) {
                    Hu3DMotionShiftSet(obj->model[i + 3], Hu3DModelMotionGet(obj->motion[i + 9]), 0, 20, 0);
                    Hu3DMotionAttrChange(obj->model[i + 3], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                }
                handcarHavoc_JumpState = JUMP_TURN_BACK;
                handcarHavoc_JumpAngle = 90.0f;
            }
            break;
        case JUMP_TURN_BACK:
            angle = handcarHavoc_JumpAngle;
            for (i = 0; i < 2; i++) {
                if (i == 0) {
                    angle = -angle;
                }
                HuMtxRotXYZF(HmfModelData[obj->model[i + 3]].mtx, 0.0f, car->rot[1] - angle, 0.0f);
                if (handcarHavoc_JumpAngle >= 180.0f) {
                    Hu3DMotionShiftSet(obj->model[i + 3], Hu3DModelMotionGet(obj->motion[i + 5]), 0, 20, 0);
                    Hu3DMotionAttrChange(obj->model[i + 3], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                    handcarHavoc_ResultState = RESULT_STOPPED;
                    obj->func_ptr = NULL;
                }
            }
            handcarHavoc_JumpAngle += 18.0f;
            break;
    }
}

// The players of the winning team cheer.
void handcarHavoc_WinnerPoseStart(omObjData *obj) {
    s32 i;

    for (i = 0; i < 2; i++) {
        Hu3DMotionShiftSet(obj->model[i + 3], Hu3DModelMotionGet(obj->motion[i + 11]), 0, 0x14, 0);
    }
    obj->func_ptr = NULL;
}

// The players of the other team are sad.
void handcarHavoc_LoserPoseStart(omObjData *obj) {
    s32 i;

    for (i = 0; i < 2; i++) {
        Hu3DMotionShiftSet(obj->model[i + 3], Hu3DModelMotionGet(obj->motion[i + 0xD]), 0, 0x14, 0);
    }
    obj->func_ptr = NULL;
}

// Sets up the camera of the first team.
void handcarHavoc_Camera1Init(omObjData *obj) {
    handcarHavoc_CameraInit(obj, 0);
}

// Sets up the camera of the second team.
void handcarHavoc_Camera2Init(s32 obj) {
    handcarHavoc_CameraInit(obj, 1);
}

// Places a camera behind a car.
void handcarHavoc_CameraInit(omObjData *obj, u16 team) {
    HandcarCamera *camera = obj->data = HuMemAllocTag(sizeof(HandcarCamera) + 4, HEAP_TAG);
    HandcarWork *car;

    camera->team = team;
    car = handcarHavoc_CarObjs[team]->data;
    CRotM[team].x = camera->rotX = car->rot[0] + car->rot[2] - 25.0f;
    CRotM[team].y = camera->rotY = car->rot[1];
    CenterM[team].x = handcarHavoc_CarObjs[team]->trans.x - sindf(CRotM[team].y) * 300.0f;
    CenterM[team].y = handcarHavoc_CarObjs[team]->trans.y;
    CenterM[team].z = handcarHavoc_CarObjs[team]->trans.z - cosdf(CRotM[team].y) * 300.0f;
    obj->func_ptr = handcarHavoc_CameraFollow;
}

// A camera follows a car.
void handcarHavoc_CameraFollow(omObjData *obj) {
    f32 turnY;
    f32 turnX;
    HandcarCamera *camera = obj->data;
    u16 team = camera->team;
    omObjData *carObj = handcarHavoc_CarObjs[team];
    HandcarWork *car = carObj->data;
    f32 targetX;
    f32 targetY;
    f32 angle;

    targetX = -handcarHavoc_Asin(car->dir[1]) - 25.0f;
    turnX = targetX - camera->rotX;
    targetY = car->rot[1];
    if (targetY > 180.0f) {
        targetY -= 360.0f;
    }
    turnY = targetY - camera->rotY;
    WRAP_ANGLE(turnX);
    WRAP_ANGLE(turnY);
    handcarHavoc_AngleLimit(&turnY, fmod(__builtin_fabs(car->rot[1] - camera->rotY), 3.0) + 1.0);
    handcarHavoc_AngleLimit(&turnX, 1.0f);
    CRotM[team].x += turnX;
    if (turnX > 0.0f) {
        if (CRotM[team].x > targetX) {
            CRotM[team].x = targetX;
        }
    } else {
        if (CRotM[team].x < targetX) {
            CRotM[team].x = targetX;
        }
    }
    CRotM[team].y += turnY;
    angle = CRotM[team].y;
    if (angle > 180.0f) {
        angle -= 360.0f;
    }
    if (turnY > 0.0f) {
        if (angle > targetY) {
            CRotM[team].y = targetY;
        }
    } else {
        if (angle < targetY) {
            CRotM[team].y = targetY;
        }
    }
    WRAP_ANGLE(CRotM[team].x);
    WRAP_ANGLE(CRotM[team].y);
    camera->rotX = CRotM[team].x;
    camera->rotY = CRotM[team].y;
    CenterM[team].x = carObj->trans.x - sindf(CRotM[team].y) * 300.0f;
    CenterM[team].y = carObj->trans.y;
    CenterM[team].z = carObj->trans.z - cosdf(CRotM[team].y) * 300.0f;
}

// Shows a falling car from the side.
void handcarHavoc_CameraFallStart(omObjData *obj) {
    u16 team = ((HandcarWork *)obj->data)->team;
    omObjData *camera = handcarHavoc_CameraObjs[team];

    CZoomM[team] = 2000.0f;
    if (obj->work[0] & CAR_TILT_RIGHT) {
        CRotM[team].y -= 90.0f;
    } else {
        CRotM[team].y += 90.0f;
    }
    WRAP_ANGLE(CRotM[team].y);
    CenterM[team].x = obj->trans.x - sindf(CRotM[team].y) * 0.0f;
    CenterM[team].y = obj->trans.y;
    CenterM[team].z = obj->trans.z - cosdf(CRotM[team].y) * 0.0f;
    camera->func_ptr = handcarHavoc_CameraFallMain;
}

// The camera stands still while a car falls.
void handcarHavoc_CameraFallMain(void) {
}

// Starts the turn of the camera at the end.
void handcarHavoc_CameraEndStart(omObjData* obj) {
    omObjData* camera;

    camera = handcarHavoc_CameraObjs[((unkGlobalStruct_00*) obj->data)->unk_B0];
    ((unkGlobalStruct_00*) camera->data)->unk_02 = 30;
    camera->func_ptr = &handcarHavoc_CameraEndTurn;
}

// The camera turns around a car at the end.
void handcarHavoc_CameraEndTurn(omObjData *obj) {
    HandcarCamera *camera = obj->data;
    u16 team = camera->team;
    omObjData *car = handcarHavoc_CarObjs[team];

    CRotM[team].y += 6.0f;
    CRotM[team].x += 0.16666667f;
    CenterM[team].x = car->trans.x - sindf(CRotM[team].y) * 300.0f;
    CenterM[team].y = car->trans.y;
    CenterM[team].z = car->trans.z - cosdf(CRotM[team].y) * 300.0f;
    CZoomM[team] += 6.6666665f;
    if (--camera->time == 0) {
        camera->time = 15;
        obj->func_ptr = NULL;
    }
}

// The camera slides to the side at the end.
void handcarHavoc_CameraEndSlide(omObjData *obj) {
    HandcarCamera *camera = obj->data;
    u16 team = camera->team;

    CenterM[team].x += sindf(CRotM[team].y - 90.0f) * 20.0f;
    CenterM[team].z += cosdf(CRotM[team].y - 90.0f) * 20.0f;
    if (--camera->time == 0) {
        obj->func_ptr = NULL;
    }
}

// Shows the start text and starts the clock.
void handcarHavoc_StartMain(omObjData *obj) {
    s32 i;

    switch (handcarHavoc_StartState) {
        case 0:
            if (WipeStatGet() == 0) {
                handcarHavoc_StartState = 1;
                GMesCreate(13);
            }
            break;
        case 1:
            if (GMesStatAllGet() == 0 || (GMesStatAllGet() & 2)) {
                handcarHavoc_Phase = HANDCAR_PLAY;
                omDelObj(obj);
                handcarHavoc_StartObj = NULL;
                for (i = 0; i < 2; i++) {
                    handcarHavoc_TimeObj->work[i] = 1;
                }
            }
            break;
    }
    if (handcarHavoc_StartWait == 0) {
        PlayMusic(38);
    }
    handcarHavoc_StartWait--;
}

// End of the game: goal, winner, record, coins and exit.
void handcarHavoc_ResultMain(void) {
    s32 no[2];
    CarBytes *car;
    omObjData **loser;
    omObjData **list;
    s32 other;
    s32 i;

    switch (handcarHavoc_ResultState) {
        case 0:
            handcarHavoc_ResultState = 1;
            HuAudSeqFadeOut(40);
            if (handcarHavoc_IsIsland == 0) {
                GMesCreate(18);
            } else if (handcarHavoc_IsRecord == 0) {
                GMesCreate(2);
            } else {
                GMesCreate(12);
            }
            break;
        case 2:
            if (GMesStatAllGet() == 0 || (GMesStatAllGet() & 2)) {
                car = handcarHavoc_CarObjs[handcarHavoc_Winner]->data;
                for (i = 0; i < 2; i++) {
                    no[i] = ((u16 *) car)[i + 0x59];
                }
                GwPlayer[no[0]].coins_mg += 10;
                GwPlayer[no[1]].coins_mg += 10;
                other = handcarHavoc_Winner ^ 1;
                list = handcarHavoc_CarObjs;
                loser = (omObjData **) (other * 4 + (s32) list);
                car = (*loser)->data;
                if (handcarHavoc_IsIsland == 0) {
                    handcarHavoc_CarObjs[handcarHavoc_Winner]->func_ptr = handcarHavoc_WinnerPoseStart;
                    (*loser)->func_ptr = handcarHavoc_LoserPoseStart;
                    for (i = 0; i < 2; i++) {
                        if (GwPlayer[((u16 *) car)[i + 0x59]].coins < 10) {
                            GwPlayer[((u16 *) car)[i + 0x59]].coins_mg -= GwPlayer[((u16 *) car)[i + 0x59]].coins;
                        } else {
                            GwPlayer[((u16 *) car)[i + 0x59]].coins_mg -= 10;
                        }
                    }
                    handcarHavoc_ResultTimer = 105;
                    if (handcarHavoc_IsRecord == 1) {
                        handcarHavoc_RecordTimer = 30;
                        PlayMusic(55);
                    } else {
                        handcarHavoc_RecordTimer = 0;
                        PlayMusic(54);
                    }
                    handcarHavoc_ResultState = 4;
                } else {
                    handcarHavoc_ResultState = 9;
                }
            }
            break;
        case 3:
            if (GMesStatAllGet() & 2) {
                PlayMusic(52);
                handcarHavoc_ResultState = 4;
            }
            break;
        case 4:
            if (handcarHavoc_RecordTimer != 0) {
                if (--handcarHavoc_RecordTimer == 0) {
                    GMesCreate(12);
                    handcarHavoc_ResultTimer = 120;
                }
            }
            if (--handcarHavoc_ResultTimer == 0) {
                handcarHavoc_ResultState = 5;
                InitFadeOut(0, 20);
            }
            break;
        case 5:
            if (WipeStatGet() == 0) {
                handcarHavoc_IsOver = 1;
            }
            break;
        case 6:
            if (handcarHavoc_IsIsland == 0) {
                GMesCreate(17);
                handcarHavoc_ResultTimer = 90;
                handcarHavoc_ResultState = 3;
            } else {
                GMesCreate(2);
                handcarHavoc_ResultState = 9;
            }
            break;
        case 7:
            if (handcarHavoc_IsIsland == 0) {
                GMesCreate(16);
                handcarHavoc_ResultTimer = 120;
                handcarHavoc_ResultState = 3;
            } else {
                GMesCreate(2);
                handcarHavoc_ResultState = 9;
            }
            break;
        case 8:
            GMesCreate(2);
            handcarHavoc_ResultState = 9;
            break;
        case 9:
            if (GMesWait() != 1) {
                handcarHavoc_ResultState = 5;
                InitFadeOut(0, 20);
            }
            break;
    }
}

// Leaves when the game is over or asked to stop.
void handcarHavoc_StopCheck(void) {
    if ((*(u16 *) &handcarHavoc_IsOver != 0) || (omSysExitReq != 0)) {
        ((void (*)()) handcarHavoc_GameExit)(0x83);
        HuAudSeqFadeOut(0x28);
    }
}

// Limits an angle to both sides.
void handcarHavoc_AngleLimit(f32 *angle, f32 max) {
    if (*angle < 0.0f) {
        *angle += 360.0f;
    }
    if (*angle < 180.0f) {
        if (*angle > max) {
            *angle = max;
        }
    } else {
        if (360.0f - *angle > max) {
            *angle = -max;
        } else {
            *angle = -(360.0f - *angle);
        }
    }
}

// Works out the length of the path.
void handcarHavoc_RailLengthInit(void) {
    s32 i;

    handcarHavoc_RailLength = 0.0f;
    for (i = 0; i < (handcarHavoc_RailNum - 1); i++) {
        handcarHavoc_RailLength += handcarHavoc_RailPointLengthGet(i);
    }
}

// Returns a point of the rails.
void handcarHavoc_RailPointGet(u16 point, Vec3f *out) {
    RailPos *rail;

    rail = &handcarHavoc_Rail[point];
    out->x = rail->x;
    out->y = rail->y;
    out->z = rail->z;
}

// The middle between a point of the rails and the next one.
void handcarHavoc_RailCenterGet(u16 point, Vec3f *center) {
    Vec3f pos;
    Vec3f nextPos;

    handcarHavoc_RailPointGet(point, &pos);
    handcarHavoc_RailPointGet((point + 1), &nextPos);
    center->x = (pos.x + nextPos.x) * 0.5f;
    center->y = (pos.y + nextPos.y) * 0.5f;
    center->z = (pos.z + nextPos.z) * 0.5f;
}

// Distance from a point of the rails to the next one.
f32 handcarHavoc_RailPointLengthGet(u16 point) {
    Vec3f pos;
    Vec3f nextPos;
    f32 dx;

    handcarHavoc_RailPointGet(point, &pos);
    handcarHavoc_RailPointGet((point + 1), &nextPos);
    dx = nextPos.x - pos.x;
    return kmc_sqrtf((dx * dx) + ((nextPos.y - pos.y) * (nextPos.y - pos.y)) + ((nextPos.z - pos.z) * (nextPos.z - pos.z)));
}

// Distance from a position to a point of the rails.
f32 handcarHavoc_RailPointDistGet(f32 x, f32 y, f32 z, u16 point) {
    Vec3f pos;
    f32 dx;

    handcarHavoc_RailPointGet(point, &pos);
    dx = pos.x - x;
    return kmc_sqrtf((dx * dx) + ((pos.y - y) * (pos.y - y)) + ((pos.z - z) * (pos.z - z)));
}

// Direction from a point of the rails to the next one.
void handcarHavoc_RailDirGet(u16 point, Vec3f *dir) {
    Vec3f pos;
    Vec3f nextPos;
    f32 length;
    u16 no;

    no = point;
    handcarHavoc_RailPointGet(no, &pos);
    handcarHavoc_RailPointGet((point + 1), &nextPos);
    length = handcarHavoc_RailPointLengthGet(no);
    dir->x = (nextPos.x - pos.x) / length;
    dir->y = (nextPos.y - pos.y) / length;
    dir->z = (nextPos.z - pos.z) / length;
}

// Position and rotation of a car from the places of its axles on the rails.
void handcarHavoc_CarRailPosGet(omObjData *obj, Vec *rot, Vec *center) {
    Vec3f axle[2];
    Vec3f dir;
    Vec3f pos;
    CarBytes *car;
    f32 dist;
    f32 slope;
    s32 i;
    u16 point;

    car = obj->data;
    for (i = 0; i < 2; i++) {
        point = ((u16 *) ((s32) car + 0xC4))[i];
        handcarHavoc_RailPointGet(point, &pos);
        handcarHavoc_RailDirGet(point, &axle[i]);
        dist = ((f32 *) ((s32) car + 0x68))[i];
        axle[i].x = (axle[i].x * dist) + pos.x;
        axle[i].y = (axle[i].y * dist) + pos.y;
        axle[i].z = (dist * axle[i].z) + pos.z;
    }
    for (i = 0; i < 3; i++) {
        ((f32 *) ((s32) car + 0x44))[i] = ((f32 *) &dir)[i] = (((f32 *) &axle[1])[i] - ((f32 *) &axle[0])[i]) / 400.0f;
        ((f32 *) center)[i] = (((f32 *) &axle[1])[i] + ((f32 *) &axle[0])[i]) / 2.0f;
    }
    rot->y = atan2df(dir.x, dir.z);
    slope = handcarHavoc_Asin(dir.y);
    rot->x = slope * -dir.z;
    rot->z = slope * dir.x;
}

// Moves both axles of a car along the rails; returns 1 when it reaches the goal.
s32 handcarHavoc_CarRailMove(omObjData *obj) {
    Vec3f pos;
    Vec3f pointPos;
    HandcarWork *car;
    f32 speed;
    f32 length;
    s32 i;
    u16 flag;

    car = obj->data;
    speed = car->speed;
    flag = 0;
    if (speed == 0.0f) {
        return 0;
    }
    car->distance -= speed;
    for (i = 0; i < 2; i++) {
        car->railPos[i] -= speed;
        handcarHavoc_RailDirGet(car->railPoint[i], &pos);
        handcarHavoc_RailPointGet(car->railPoint[i], &pointPos);
        pos.x = (pos.x * car->railPos[i]) + pointPos.x;
        pos.y = (pos.y * car->railPos[i]) + pointPos.y;
        pos.z = (pos.z * car->railPos[i]) + pointPos.z;
        if (speed < 0.0f) {
            length = handcarHavoc_RailPointLengthGet(car->railPoint[i]);
            while (length < car->railPos[i]) {
                car->railPoint[i]++;
                if (car->railPoint[i] == handcarHavoc_RailNum - 2) {
                    handcarHavoc_TimeObj->work[0] = 0;
                    handcarHavoc_TimeObj->work[1] = 0;
                    flag = 1;
                }
                car->railPos[i] -= length;
                length = handcarHavoc_RailPointLengthGet(car->railPoint[i]);
                handcarHavoc_RailDirGet(car->railPoint[i], &pos);
                handcarHavoc_RailPointGet(car->railPoint[i], &pointPos);
                pos.x = (pos.x * car->railPos[i]) + pointPos.x;
                pos.y = (pos.y * car->railPos[i]) + pointPos.y;
                pos.z = (pos.z * car->railPos[i]) + pointPos.z;
            }
        } else {
            length = handcarHavoc_RailPointLengthGet(car->railPoint[i] - 1);
            while (car->railPos[i] < 0.0f) {
                car->railPoint[i]--;
                car->railPos[i] += length;
                length = handcarHavoc_RailPointLengthGet(car->railPoint[i]);
                handcarHavoc_RailDirGet(car->railPoint[i], &pos);
                handcarHavoc_RailPointGet(car->railPoint[i], &pointPos);
                pos.x = (pos.x * car->railPos[i]) + pointPos.x;
                pos.y = (pos.y * car->railPos[i]) + pointPos.y;
                pos.z = (pos.z * car->railPos[i]) + pointPos.z;
            }
        }
    }
    return flag;
}

// Arc sine in degrees.
f32 handcarHavoc_Asin(f32 x) {
    f32 angle;

    if (x > 1.0f) {
        x = 1.0f;
    } else if (x < -1.0f) {
        x = -1.0f;
    }
    angle = kmc_asin(x);
    return angle / 3.14159265358979323846 * 180.0;
}

// The car that is further ahead; also compares the time with the record.
s32 handcarHavoc_WinnerGet(void) {
    f32 dist[2];
    HandcarWork *car;
    u16 *timer;
    omObjData *obj;
    f32 x;
    f32 z;
    s32 i;
    u16 no;

    for (i = 0; i < 2; i++) {
        car = handcarHavoc_CarObjs[i]->data;
        x = sindf(car->rot[1]);
        obj = handcarHavoc_CarObjs[i];
        x = (x * handcarHavoc_AxleOffset[0]) + obj->trans.x;
        z = cosdf(car->rot[1]);
        obj = handcarHavoc_CarObjs[i];
        dist[i] = handcarHavoc_RailPointDistGet(x, obj->trans.y, (z * handcarHavoc_AxleOffset[0]) + obj->trans.z, handcarHavoc_RailNum - 2);
        if (car->railPoint[0] < handcarHavoc_RailNum - 2) {
            dist[i] = -dist[i];
        }
    }
    if (dist[0] > dist[1]) {
        no = 0;
    } else if (dist[0] < dist[1]) {
        no = 1;
    } else {
        no = 0;
    }
    timer = handcarHavoc_TimeObj->data;
    if (timer[0xF] > timer[0xE]) {
        timer[0xF] = timer[0xE];
        car = handcarHavoc_CarObjs[no]->data;
        if (!(GwPlayer[car->playerNo[0]].flags & 1) || !(GwPlayer[car->playerNo[1]].flags & 1)) {
            GWMgRecordSet(3, timer[0xF]);
            handcarHavoc_IsRecord = 1;
        }
    }
    return no;
}

// Adds sparks at the wheels on one side.
void handcarHavoc_CarSparkAdd(omObjData *obj, u16 side) {
    typedef struct { u16 cell[2]; } SparkCountRow;
    Vec3f wheelPos[2];
    HandcarWork *car;
    s16 model;
    s32 i;

    car = obj->data;
    handcarHavoc_WheelPosGet(obj, side, wheelPos);
    for (i = 0; i < 2; i++) {
        if (((SparkCountRow *) ((u8 *) car + 0xC8) + side)->cell[i] < ((SparkCountRow *) handcarHavoc_SparkMax + side)->cell[i]) {
            model = handcarHavoc_SparkAdd(car->team, side, i);
            ((SparkCountRow *) ((u8 *) car + 0xC8) + side)->cell[i]++;
            if (model != -1) {
                Hu3DModelPosSet(model, (wheelPos + i)->x, (wheelPos + i)->y, (wheelPos + i)->z);
                HuMtxRotXYZF(HmfModelData[model].mtx[0], 0.0f, car->rot[1], 0.0f);
                Hu3DModelRotSet(model, car->rot[0], 0.0f, car->rot[2]);
            }
        }
    }
}

// Moves the mark of a car on the display of the way.
void handcarHavoc_CarMarkSet(omObjData *obj) {
    HandcarWork *car = obj->data;
    s32 x = 168;
    u32 y;

    if (car->team == 0) {
        x = 152;
    }
    y = 176.0f - car->distance / handcarHavoc_RailLength * 144.0f;
    SetBasicSpritePos(car->markSpr, x, y + 8);
    SetBasicSpritePos(car->riderSpr[0], x, y + 18);
    SetBasicSpritePos(car->riderSpr[1], x, y - 2);
}

// Moves the background up and down with the cameras and draws it.
void handcarHavoc_BgMain(void) {
    f32 angle;
    s32 i;

    for (i = 0; i < 2; i++) {
        angle = CRotM[i].x;
        if (angle <= 180.0f) {
            angle += 360.0f;
        }
        handcarHavoc_BgGoalY[i] = ((angle - 335.0f) * 2.5f) - 70.0f;
        if (handcarHavoc_BgLayerEnd[i].y[0] < handcarHavoc_BgGoalY[i]) {
            handcarHavoc_BgLayerEnd[i].y[0] += 1.5f;
            if (handcarHavoc_BgGoalY[i] < handcarHavoc_BgLayerEnd[i].y[0]) {
                handcarHavoc_BgLayerEnd[i].y[0] = handcarHavoc_BgGoalY[i];
            }
        }
        if (handcarHavoc_BgGoalY[i] < handcarHavoc_BgLayerEnd[i].y[0]) {
            handcarHavoc_BgLayerEnd[i].y[0] -= 1.5f;
        }
        if (handcarHavoc_BgLayerEnd[i].y[0] < handcarHavoc_BgGoalY[i]) {
            handcarHavoc_BgLayerEnd[i].y[0] = handcarHavoc_BgGoalY[i];
        }
    }
    handcarHavoc_BgDraw(&handcarHavoc_BgLayer);
}

// Loads the displays of the time and the record.
void handcarHavoc_TimeInit(omObjData *obj) {
    HandcarTimer *timer = obj->data = HuMemAllocTag(sizeof(HandcarTimer), HEAP_TAG);
    s32 x;
    s32 i;

    timer->record = GWMgRecordGet(3);
    timer->time = 0;
    obj->work[1] = 0;
    obj->work[0] = 0;
    x = 127;
    for (i = 0; i < 7; i++) {
        timer->timeSpr[i] = InitEspriteSlot(handcarHavoc_DigitAnim, 0, 1);
        SetBasicSpritePos(timer->timeSpr[i], x, 220);
        espSpeedSet(timer->timeSpr[i], 0.0f);
        timer->recordSpr[i] = InitEspriteSlot(handcarHavoc_RecordDigitAnim, 0, 1);
        SetBasicSpritePos(timer->recordSpr[i], x, 208);
        espSpeedSet(timer->recordSpr[i], 0.0f);
        if (i == 0) {
            x += 8;
        } else {
            x += 12;
        }
    }
    espAnimFrameSet(timer->timeSpr[1], 10, 0);
    espAnimFrameSet(timer->timeSpr[4], 11, 0);
    espAnimFrameSet(timer->recordSpr[1], 10, 0);
    espAnimFrameSet(timer->recordSpr[4], 11, 0);
    handcarHavoc_TimeShow(timer->record, timer->recordSpr);
    obj->func_ptr = handcarHavoc_TimeMain;
}

// Counts the time while the game runs.
void handcarHavoc_TimeMain(omObjData *obj) {
    HandcarTimer *timer = obj->data;

    if (obj->work[0] == 1 || obj->work[1] == 1) {
        timer->time += 2;
        handcarHavoc_TimeShow(timer->time, timer->timeSpr);
    }
}

// Writes a time into its digits.
void handcarHavoc_TimeShow(u16 time, u16 *spr) {
    u16 value;
    u16 digit;

    digit = time / 3600;
    espAnimFrameSet(*spr, digit, 0);
    spr += 2;
    time %= 3600;
    value = time / 60;
    digit = value / 10;
    espAnimFrameSet(*spr, digit, 0);
    spr++;
    digit = value % 10;
    espAnimFrameSet(*spr, digit, 0);
    spr += 2;
    time %= 60;
    value = time * 1.6666666f;
    digit = value / 10;
    espAnimFrameSet(*spr, digit, 0);
    digit = value % 10;
    espAnimFrameSet(spr[1], digit, 0);
}
