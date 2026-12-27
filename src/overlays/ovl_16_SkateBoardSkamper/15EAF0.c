// Skateboard Scamper, a minigame for four players: the players ride on skateboards along a road that breaks away behind them. Who falls into the
// water is out; the first player at the goal gets 10 coins.
// Mario Party 2 has the same minigame.
#include "common.h"
#include "SkateBoardSkamper.h"

u32 skateBoardSkamper_IntroTimer = 0;
s16 skateBoardSkamper_BreakSound = -1;
u8 skateBoardSkamper_Ranks[4] = { 0 }; // 0: still in the game; at the goal counted from 0, in the water from 4 down
u8 skateBoardSkamper_GoalCount = 0;
u8 skateBoardSkamper_FallRank = 4; // rank for the next player who falls; 0: all fell
u8 skateBoardSkamper_IsIslandLost = 0; // Minigame Island: the player fell
s8 skateBoardSkamper_Winner = -1; // -1: nobody
f32 skateBoardSkamper_CameraZ = 9500.0f; // the camera moves by itself
f32 skateBoardSkamper_JumpTilts[4] = { 0 };
f32 skateBoardSkamper_Road1Z[] = { 8500.0f, 2200.0f, -4100.0f, 0.0f };
f32 skateBoardSkamper_Road2Z[] = { 7500.0f, 1200.0f, -5100.0f, 0.0f };
f32 skateBoardSkamper_Road3Z[] = { 6500.0f, 50.0f, -6100.0f, 0.0f };
f32 skateBoardSkamper_Road4Z[] = { 5350.0f, -950.0f, -7100.0f, 0.0f };
f32 skateBoardSkamper_Road5Z[] = { 4350.0f, -2100.0f, -8100.0f, 0.0f };
f32 skateBoardSkamper_Road6Z[] = { 3200.0f, -3100.0f, -9100.0f, 0.0f };
f32 skateBoardSkamper_Hurdle1Z[] = { 5200.0f, 1550.0f, -3100.0f, -5100.0f };
f32 skateBoardSkamper_Hurdle2Z[] = { 4200.0f, -2100.0f, -4100.0f };
f32 skateBoardSkamper_Hurdle3Z[] = { 5925.0f, 3775.0f, 625.0f, -1525.0f };
s32 skateBoardSkamper_Order[4] = { 0 }; // numbers of the players, the first one in front
f32 skateBoardSkamper_PushSpeed[] = { 4.0f, 4.6f, 5.0f, 6.0f }; // for each rank; players who are behind get more
f32 skateBoardSkamper_SpeedLoss[] = { -0.04f, -0.03f, -0.025f, -0.02f }; // for each rank
Vec skateBoardSkamper_WinnerPos = { 0.0f, 0.0f, 0.0f };
s32 skateBoardSkamper_ResultTimer = 0;
f32 skateBoardSkamper_WaterScrollX = 0.0f;
f32 skateBoardSkamper_WaterScrollY = 0.0f;
f32 skateBoardSkamper_WaveTime = 0.0f; // PlayerInit counts from here to reach BoardTextures
s32 skateBoardSkamper_PlayTime = 3600; // never changes
u32 skateBoardSkamper_EndTimer = 0;
s32 skateBoardSkamper_UnusedTimer = 0; // only counted
u8 skateBoardSkamper_IsWinnerFound = 0;

// Starts the minigame and adds its objects.
void skateBoardSkamper_OvlEntry(void) {
    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();
    MgPlayStatInitSet();
    omCameraInit(1);
    ((void (*)(s32))omCameraViewAdd)(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 20.0f, 80.0f, 8000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    Hu3DBackClearSet(1);
    MgPhysicsInit();
    mgAirSpeedScaleDef = 1.0f;
    MgSpeedMax = 24.0f;
    MgSpeedSlow = 6.0f;
    MgSpeedWalk = 12.0f;
    MgSpeedRun = 18.0f;
    MgShadowTypeSet(0);
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 1, 0, -1, skateBoardSkamper_StageInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 1, 0, -1, skateBoardSkamper_StartInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 1, 0, -1, skateBoardSkamper_GoalInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 4, 0, -1, skateBoardSkamper_Hurdle1Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 4, 0, -1, skateBoardSkamper_Hurdle2Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 4, 0, -1, skateBoardSkamper_Hurdle3Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 1, 0, -1, skateBoardSkamper_Road1Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 1, 0, -1, skateBoardSkamper_Road2Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 1, 0, -1, skateBoardSkamper_Road3Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 1, 0, -1, skateBoardSkamper_Road4Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 1, 0, -1, skateBoardSkamper_Road5Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(200, 1, 0, -1, skateBoardSkamper_Road6Init);
    MgObjs[MgObjNum++] = omAddObj(400, 4, 0, -1, skateBoardSkamper_Coin1Init);
    MgObjs[MgObjNum++] = omAddObj(400, 4, 0, -1, skateBoardSkamper_Coin2Init);
    MgObjs[MgObjNum++] = omAddObj(400, 4, 0, -1, skateBoardSkamper_Coin3Init);
    MgObjs[MgObjNum++] = omAddObj(400, 4, 0, -1, skateBoardSkamper_Coin4Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(300, 11, 60, -1, skateBoardSkamper_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(300, 11, 60, -1, skateBoardSkamper_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(300, 11, 60, -1, skateBoardSkamper_Player3Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(300, 11, 60, -1, skateBoardSkamper_Player4Init);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, skateBoardSkamper_OutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    Hu3DClipRatioSet(5);
    GMesPreload("\x82\x71\x82\x64\x82\x60\x82\x63\x82\x78\x82\x66\x82\x6e\x82\x76\x82\x6b\x81\x49", 1); // "READYGOWL!" in full width letters (Shift-JIS)
}

// Object function: sets camera 0 from CZoom, CRot and Center. When the camera looks down, its upper side is turned.
void skateBoardSkamper_OutView(omObjData *obj) {
    Vec pos, vec, up;
    f32 angle;
    f32 rotX = CRot.x;
    f32 rotY = CRot.y;

    pos.x = Center.x + sindf(rotY) * cosdf(rotX) * CZoom;
    pos.y = Center.y + -sindf(rotX) * CZoom;
    pos.z = Center.z + cosdf(rotY) * cosdf(rotX) * CZoom;
    vec.x = Center.x;
    vec.y = Center.y;
    vec.z = Center.z;
    if (CRot.x == 325.0f) {
        up.x = 0.0f;
        up.y = 1.0f;
    } else {
        angle = 55.0 - __builtin_fabs(270.0f - CRot.x);
        up.x = sindf(angle);
        up.y = cosdf(angle);
    }
    up.z = 0.0f;
    omOutViewDataSingle.x = pos.x;
    omOutViewDataSingle.z = pos.z;
    omOutViewDataSingle.rot = CRot.y;
    omOutViewDataSingle.fov = gCameraList->fov;
    omOutViewDataSingle.len = 20000.0f;
    omOutViewDataSingle.dist = 10000.0f;
    Hu3DCamSetPositionOrientation(0, &pos, &vec, &up);
    Hu3DCamUpdateMtx(0);
}

// Keeps the water moving until the fade is over, then leaves the minigame.
void skateBoardSkamper_ExitWait(omObjData *obj) {
    if (WipeStatGet() != 0) {
        skateBoardSkamper_CameraMain(obj);
        skateBoardSkamper_WaterWave(obj);
        obj->trans.z = Center.z;
        return;
    }
    omOvlReturnEx(1);
}

// Shows the messages, plays the music and gives the coins.
void skateBoardSkamper_MessageMain(omObjData *obj, u8 state, s32 time) {
    s32 resultTime;

    switch (state) {
    case 0:
        if (time == 0) {
            PlaySound(0x27B);
            HuAudSeqVolSet(0x7F);
            HuAudFXVolSetAll(0x7F);
        }
        if (time == 0x64) {
            GMesCreate(0xD);
            return;
        }
    case 1:
        return;
    case 2:
        if (_CheckFlag(FLAG_ISLAND) != 0) {
            if (time == 0) {
                if (skateBoardSkamper_Winner >= 0) {
                    GwPlayer[skateBoardSkamper_Winner].coins_mg += 0xA;
                }
                GMesCreate(2);
                return;
            }
            if (((GMesStatAllGet() == 0) || (GMesStatAllGet() & 2)) && ((u32) time > 0x50)) {
                MgPlayStatExitSet();
                return;
            }
        } else {
            if (time == 0) {
                if (skateBoardSkamper_FallRank == 0) {
                    GMesCreate(0x11);
                    return;
                }
                GMesCreate(0x12);
                return;
            }
            if (skateBoardSkamper_ResultTimer == 0) {
                if (skateBoardSkamper_Winner >= 0) {
                    if ((GMesStatAllGet() == 0) || (GMesStatAllGet() & 2)) {
                        PlayMusic(0x32);
                        resultTime = 1;
                        skateBoardSkamper_ResultTimer = resultTime;
                    }
                } else if ((GMesStatAllGet() == 0) || (GMesStatAllGet() & 2)) {
                    PlayMusic(0x34);
                    resultTime = 1;
                    skateBoardSkamper_ResultTimer = resultTime;
                }
            } else {
                if (skateBoardSkamper_Winner >= 0) {
                    if (skateBoardSkamper_ResultTimer >= 0x19) {
                        GwPlayer[skateBoardSkamper_Winner].coins_mg += 0xA;
                        GMesCreate(4, GwPlayer[skateBoardSkamper_Winner].character);
                        HuAudFXPlayPlayerChecked(skateBoardSkamper_WinSounds[skateBoardSkamper_Winner], skateBoardSkamper_Winner);
                        MgPlayStatExitSet();
                    }
                } else if (skateBoardSkamper_ResultTimer >= 0x5B) {
                    MgPlayStatExitSet();
                }
                resultTime = skateBoardSkamper_ResultTimer + 1;
                skateBoardSkamper_ResultTimer = resultTime;
            }
        }
        break;
    }
}

// Moves the camera and the texture of the water.
void skateBoardSkamper_CameraMain(omObjData *obj) {
    if (((omPauseChk()) + omAllPauseF) == 0) {
        skateBoardSkamper_WaterScrollX += 0.2f;
        skateBoardSkamper_WaterScrollY -= (Center.z - obj->trans.z) * (skateBoardSkamper_WaterTexSize.height / 800.0f);
        switch (mgPlayStat) {
        case 0:
            if (skateBoardSkamper_IntroTimer >= 0x15) {
                if (skateBoardSkamper_IntroTimer == 0x32) {
                    PlayMusic(0x21);
                } else if (skateBoardSkamper_IntroTimer >= 0x33) {
                    CRot.y -= CRot.y * 0.002;
                    if (CRot.y < 135.0f) {
                        CRot.y = 135.0f;
                    }
                    Center.x -= 5.0f;
                    if (Center.x < 0.0f) {
                        Center.x = 0.0f;
                    }
                    Center.y -= Center.y * 0.01f;
                    if (Center.y < 350.0f) {
                        Center.y = 350.0f;
                    }
                    Center.z += 2.0f;
                    if (Center.z > 9500.0f) {
                        Center.z = 9500.0f;
                    }
                    CZoom += CZoom * 0.02f;
                    if (CZoom > 2400.0f) {
                        CZoom = 2400.0f;
                    }
                } else {
                    Center.x += 10.0f;
                    if (Center.x > 225.0f) {
                        Center.x = 225.0f;
                    }
                    CRot.y -= CRot.y * 0.001;
                    if (CRot.y < 135.0f) {
                        CRot.y = 135.0f;
                    }
                }
            }
            break;
        case 1:
            if (Center.z > -5100.0f) {
                CRot.y = (((Center.z - 7000.0f) / 2500.0f) * 45.0f) + 90.0f;
                if (CRot.y > 135.0f) {
                    CRot.y = 135.0f;
                }
                if (CRot.y < 45.0f) {
                    CRot.y = 45.0f;
                }
            } else {
                CRot.y -= 0.22f;
                if (CRot.y < 0.0f) {
                    CRot.y = 0.0f;
                }
            }
            break;
        case 2:
            if ((skateBoardSkamper_FallRank != 0) && (skateBoardSkamper_IsIslandLost == 0)) {
                CRot.x -= CRot.x * 0.01;
                if (CRot.x < 215.0f) {
                    CRot.x = 215.0f;
                }
                if (skateBoardSkamper_WinnerPos.x < 0.0f) {
                    Center.x -= 5.0f;
                    if (Center.x < skateBoardSkamper_WinnerPos.x) {
                        Center.x = skateBoardSkamper_WinnerPos.x;
                    }
                } else {
                    Center.x += 5.0f;
                    if (skateBoardSkamper_WinnerPos.x < Center.x) {
                        Center.x = skateBoardSkamper_WinnerPos.x;
                    }
                }
                CZoom -= CZoom * 0.01;
                if (CZoom < 1600.0f) {
                    CZoom = 1600.0f;
                }
            }
            break;
        }
    }
    Hu3DModelObjTexScrollSet(obj->model[0], skateBoardSkamper_WaterScrollX, skateBoardSkamper_WaterScrollY, skateBoardSkamper_WaterTexSize.width, (u16) skateBoardSkamper_WaterTexSize.height, (s32) "00m_037", 1);
}

// Moves the points of the water near the camera up and down and colors them by their height.
void skateBoardSkamper_WaterWave(omObjData *obj) {
    HmfData *model;
    u8 *group;
    HmfVtx *src;
    HmfVtx *dst;
    s32 i;
    s32 j;
    s32 no;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dz;
    f32 height;

    model = HmfModelData[obj->model[0]].hmf;
    for (i = 0; i < model->polyNum; i++) {
        group = (u8 *) model->explodeGroups + i * 0x18;
        for (j = 0; j < group[0]; j++) {
            no = ((s16 *) group)[j + 1];
            dst = &model->vtxBuf[Hu3DBufNo][no];
            src = &model->vtx[no];
            x = src->x;
            y = src->y;
            z = src->z;
            if (kmc_sqrtf((x * x) + (z * z)) < 500.0f) {
                dx = x - 1000.0f;
                dz = z + obj->trans.z;
                // Both arms are the same, but the registers differ without the if.
                if (obj) {
                    height = sindf(((skateBoardSkamper_WaveTime / 0.4) - (kmc_sqrtf((dx * dx) + (dz * dz)) / 28.0f)) * 6.283185307179586) * 128.0f;
                } else {
                    height = sindf(((skateBoardSkamper_WaveTime / 0.4) - (kmc_sqrtf((dx * dx) + (dz * dz)) / 28.0f)) * 6.283185307179586) * 128.0f;
                }
                dx = x + 1000.0f;
                dz = (z + obj->trans.z) - 2000.0f;
                height += sindf(((skateBoardSkamper_WaveTime / 0.4) - (kmc_sqrtf((dx * dx) + (dz * dz)) / 28.0f)) * 6.283185307179586) * 128.0f;
                height *= 0.5f;
            } else {
                height = 0.0f;
            }
            dst->y = height;
            if (height > 0.0) {
                height = 256.0f - height;
                dst->col.r = height;
                dst->col.g = 0xA0;
                dst->col.b = 0xA0;
            } else {
                height = 176.0f - height;
                if (255.0f < height) {
                    height = 255.0f;
                }
                dst->col.r = 0xFF;
                dst->col.g = height;
                dst->col.b = height;
            }
        }
    }
    if (((omPauseChk()) + omAllPauseF) == 0) {
        skateBoardSkamper_WaveTime += 0.1f;
    }
}

// Whether a player has no rank yet.
s32 skateBoardSkamper_UnrankedCheck(s32 count, s32 player) {
    s32 i;

    for (i = 0; i < count; i++) {
        if (skateBoardSkamper_Order[i] == player) {
            return 0;
        }
    }
    return 1;
}

// Rank of a player.
s32 skateBoardSkamper_RankGet(s32 player) {
    if (player == skateBoardSkamper_Order[0]) {
        return 0;
    }
    if (player == skateBoardSkamper_Order[1]) {
        return 1;
    }
    if (player == skateBoardSkamper_Order[2]) {
        return 2;
    }
    if (player == skateBoardSkamper_Order[3]) {
        return 3;
    }
    return 3;
}

// Sorts the players by how far they are.
void skateBoardSkamper_RankSet(void) {
    s32 i;
    s32 j;
    f32 min;
    f32 prev;
    omObjData *obj;
    MgPlayerData *work;

    skateBoardSkamper_Order[0] = skateBoardSkamper_Order[1] = skateBoardSkamper_Order[2] = skateBoardSkamper_Order[3] = -1;
    prev = -10000.0f;
    for (i = 0; i < 4; i++) {
        min = 10000.0f;
        for (j = 0; j < MgPlayerNum; j++) {
            obj = MgPlayerObjs[j];
            work = obj->data;
            if (obj->trans.z < min && obj->trans.z >= prev && skateBoardSkamper_UnrankedCheck(i, work->playerNo) == 1) {
                min = obj->trans.z;
                skateBoardSkamper_Order[i] = work->playerNo;
            }
        }
        prev = min;
    }
}

// The steps of the game: start, play, end and result.
void skateBoardSkamper_GameMain(omObjData *obj) {
    s32 i;
    omObjData *player;

    MgPlayStatUpdate();
    switch (mgPlayStat) {
        case 0:
            if (WipeStatGet()) {
                return;
            }
            if (skateBoardSkamper_IntroTimer > 140) {
                Hu3DClipRatioSet(3);
                MgPlayStatGameSet();
            }
            skateBoardSkamper_MessageMain(obj, mgPlayStat, skateBoardSkamper_IntroTimer);
            if (omPauseChk() + omAllPauseF == 0) {
                skateBoardSkamper_IntroTimer++;
            }
            break;
        case 1:
            skateBoardSkamper_MessageMain(obj, mgPlayStat, skateBoardSkamper_PlayTime);
            if (skateBoardSkamper_Ranks[0] != 0 && skateBoardSkamper_Ranks[1] != 0 && skateBoardSkamper_Ranks[2] != 0 && skateBoardSkamper_Ranks[3] != 0) {
                MgPlayStatFinishSet();
            }
            if (_CheckFlag(FLAG_ISLAND) && skateBoardSkamper_Ranks[0] != 0) {
                MgPlayStatFinishSet();
                skateBoardSkamper_IsIslandLost = 1;
            }
            if (skateBoardSkamper_IsWinnerFound == 0 && skateBoardSkamper_Winner >= 0 && skateBoardSkamper_GoalCount != 0) {
                for (i = 0; i < MgPlayerNum; i++) {
                    player = MgPlayerObjs[i];
                    if (skateBoardSkamper_WinnerPos.z > player->trans.z) {
                        skateBoardSkamper_Winner = i;
                        skateBoardSkamper_WinnerPos.x = player->trans.x;
                        skateBoardSkamper_WinnerPos.y = player->trans.y;
                        skateBoardSkamper_WinnerPos.z = player->trans.z;
                    }
                }
                skateBoardSkamper_IsWinnerFound = 1;
                MgPlayStatFinishSet();
            }
            skateBoardSkamper_RankSet();
            if (omPauseChk() + omAllPauseF == 0) {
                skateBoardSkamper_CameraZ -= 20.0f;
            }
            if (skateBoardSkamper_CameraZ < -10000.0f) {
                skateBoardSkamper_CameraZ = -10000.0f;
            }
            Center.z = skateBoardSkamper_CameraZ;
            break;
        case 2:
            if (skateBoardSkamper_EndTimer == 0) {
                Hu3DClipRatioSet(5);
                HuAudSeqFadeOut(40);
                HuAudFXStop(skateBoardSkamper_BreakSound);
            }
            skateBoardSkamper_MessageMain(obj, mgPlayStat, skateBoardSkamper_EndTimer);
            skateBoardSkamper_EndTimer += 2;
            if (skateBoardSkamper_EndTimer > 450) {
                skateBoardSkamper_EndTimer = 450;
            }
            if (omPauseChk() + omAllPauseF == 0 && skateBoardSkamper_FallRank != 0 && skateBoardSkamper_IsIslandLost == 0) {
                skateBoardSkamper_CameraZ -= 20.0f;
            }
            if (skateBoardSkamper_CameraZ < -10000.0f) {
                skateBoardSkamper_CameraZ = -10000.0f;
            }
            Center.z = skateBoardSkamper_CameraZ;
            break;
        case 3:
            if (GMesWait() != 1) {
                InitFadeOut(0, 20);
                obj->func_ptr = skateBoardSkamper_ExitWait;
            }
            skateBoardSkamper_MessageMain(obj, mgPlayStat, skateBoardSkamper_EndTimer);
            skateBoardSkamper_UnusedTimer += 2;
            if (omPauseChk() + omAllPauseF == 0 && skateBoardSkamper_FallRank != 0 && skateBoardSkamper_IsIslandLost == 0) {
                skateBoardSkamper_CameraZ -= 20.0f;
            }
            if (skateBoardSkamper_CameraZ < -10000.0f) {
                skateBoardSkamper_CameraZ = -10000.0f;
            }
            Center.z = skateBoardSkamper_CameraZ;
            break;
    }
    skateBoardSkamper_CameraMain(obj);
    skateBoardSkamper_WaterWave(obj);
    obj->trans.z = Center.z;
    if (omSysExitReq == 1) {
        omOvlReturnEx(1);
        HuAudSeqFadeOut(40);
        ((void (*)())HuAudFXStopAll)();
    }
}

// Loads the water and the pieces that fly off when the road breaks, and sets the camera.
void skateBoardSkamper_StageInit(omObjData *obj) {
    StageWork *work;

    obj->model[0] = ModelRead(0x280007, 0x20889);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = skateBoardSkamper_GameMain;
    work->type = 1;
    MgObjFlagSet(obj, 2, 0.0f);
    MgFloorSlowdownSet(obj, 0.6f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 0;
    SetFadeInTypeAndTime(0, 0x10);
    Center.x = -225.0f;
    Center.y = 525.0f;
    Center.z = 9400.0f;
    CRot.x = 325.0f;
    CRot.y = 150.0f;
    CRot.z = 0.0f;
    CZoom = 1000.0f;
    obj->trans.x = -600.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 9500.0f;
    HuTexSizeGet((s8 *) "00mt037_DEF", &skateBoardSkamper_WaterTexSize);
    HmfModelObjAttrSet(obj->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    omSetStatBit(obj, 0xA0);
    skateBoardSkamper_BreakEffect2 = ModelRead(0x280001, 0x899);
    skateBoardSkamper_BreakEffect4 = ModelRead(0x280001, 0x899);
    skateBoardSkamper_BreakEffect6 = ModelRead(0x280001, 0x899);
    skateBoardSkamper_BreakEffect1 = ModelRead(0x280002, 0x899);
    skateBoardSkamper_BreakEffect3 = ModelRead(0x280002, 0x899);
    skateBoardSkamper_BreakEffect5 = ModelRead(0x280002, 0x899);
    skateBoardSkamper_UnusedModel = LoadFormFile(0x280006, 0x20A8D);
}

// Loads the platform at the start.
void skateBoardSkamper_StartInit(omObjData *obj) {
    StartWork *work;

    obj->model[0] = ModelRead(0x280004, 0x20499);
    obj->trans.x = 0.0f;
    obj->trans.y = 300.0f;
    obj->trans.z = 9600.0f;
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = skateBoardSkamper_StartMain;
    work->type = 1;
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.3f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    work->no = 1;
}

// Loads the platform at the goal.
void skateBoardSkamper_GoalInit(omObjData *obj) {
    GoalWork *work;

    obj->model[0] = ModelRead(0x280005, 0x2049D);
    obj->trans.x = 0.0f;
    obj->trans.y = 300.0f;
    obj->trans.z = -10000.0f;
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = skateBoardSkamper_GoalMain;
    work->type = 1;
    MgObjBoxWallSet(obj, 0.0f, 300.0f, -300.0f, -900.0f, 300.0f, 400.0f);
    MgFloorSlowdownSet(obj, 0.3f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    work->no = 2;
}

// Loads the first piece of the road.
void skateBoardSkamper_Road1Init(omObjData *obj) {
    Road1Work *work;

    obj->model[0] = ModelRead(0x280000, 0x20889);
    obj->trans.x = 0.0f;
    obj->trans.y = 300.0f;
    obj->trans.z = *skateBoardSkamper_Road1Z;
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = skateBoardSkamper_RoadMain;
    work->type = 1;
    MgObjBoxWallSet(obj, 0.0f, 100.0f, -300.0f, -500.0f, 300.0f, 500.0f);
    MgFloorSlowdownSet(obj, 0.3f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 6;
    HmfModelObjAttrSet(obj->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    omSetStatBit(obj, 0xA0);
}

// Loads the second piece of the road.
void skateBoardSkamper_Road2Init(omObjData *obj) {
    Road2Work *work;

    obj->model[0] = ModelRead(0x280000, 0x20889);
    obj->trans.x = 0.0f;
    obj->trans.y = 300.0f;
    obj->trans.z = *skateBoardSkamper_Road2Z;
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = NULL;
    work->type = 1;
    MgObjBoxWallSet(obj, 0.0f, 100.0f, -300.0f, -500.0f, 300.0f, 500.0f);
    MgFloorSlowdownSet(obj, 0.3f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    work->no = 7;
    HmfModelObjAttrSet(obj->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    omSetStatBit(obj, 0xA0);
}

// Loads the third piece of the road.
void skateBoardSkamper_Road3Init(omObjData *obj) {
    Road3Work *work;

    obj->model[0] = ModelRead(0x280000, 0x20889);
    obj->trans.x = 0.0f;
    obj->trans.y = 300.0f;
    obj->trans.z = *skateBoardSkamper_Road3Z;
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = NULL;
    work->type = 1;
    MgObjBoxWallSet(obj, 0.0f, 100.0f, -300.0f, -500.0f, 300.0f, 500.0f);
    MgFloorSlowdownSet(obj, 0.3f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    work->no = 8;
    HmfModelObjAttrSet(obj->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    omSetStatBit(obj, 0xA0);
}

// Loads the fourth piece of the road.
void skateBoardSkamper_Road4Init(omObjData *obj) {
    Road4Work *work;

    obj->model[0] = ModelRead(0x280000, 0x20889);
    obj->trans.x = 0.0f;
    obj->trans.y = 300.0f;
    obj->trans.z = *skateBoardSkamper_Road4Z;
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = NULL;
    work->type = 1;
    MgObjBoxWallSet(obj, 0.0f, 100.0f, -300.0f, -500.0f, 300.0f, 500.0f);
    MgFloorSlowdownSet(obj, 0.3f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    work->no = 9;
    HmfModelObjAttrSet(obj->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    omSetStatBit(obj, 0xA0);
}

// Loads the fifth piece of the road.
void skateBoardSkamper_Road5Init(omObjData *obj) {
    Road5Work *work;

    obj->model[0] = ModelRead(0x280000, 0x20889);
    obj->trans.x = 0.0f;
    obj->trans.y = 300.0f;
    obj->trans.z = *skateBoardSkamper_Road5Z;
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = NULL;
    work->type = 1;
    MgObjBoxWallSet(obj, 0.0f, 100.0f, -300.0f, -500.0f, 300.0f, 500.0f);
    MgFloorSlowdownSet(obj, 0.3f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    work->no = 0xA;
    HmfModelObjAttrSet(obj->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    omSetStatBit(obj, 0xA0);
}

// Loads the sixth piece of the road.
void skateBoardSkamper_Road6Init(omObjData *obj) {
    Road6Work *work;

    obj->model[0] = ModelRead(0x280000, 0x20889);
    obj->trans.x = 0.0f;
    obj->trans.y = 300.0f;
    obj->trans.z = *skateBoardSkamper_Road6Z;
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = NULL;
    work->type = 1;
    MgObjBoxWallSet(obj, 0.0f, 100.0f, -300.0f, -500.0f, 300.0f, 500.0f);
    MgFloorSlowdownSet(obj, 0.3f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    work->no = 0xB;
    HmfModelObjAttrSet(obj->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    omSetStatBit(obj, 0xA0);
}

// Loads the first hurdle. It has four parts.
void skateBoardSkamper_Hurdle1Init(omObjData *obj) {
    Hurdle1Work *work;

    obj->model[0] = ModelRead(0x280008, 0x20899);
    obj->model[1] = ModelRead(0x280008, 0x20899);
    obj->model[2] = ModelRead(0x280008, 0x20899);
    obj->model[3] = ModelRead(0x280008, 0x20899);
    obj->trans.x = 225.0f;
    obj->trans.y = 300.0f;
    obj->trans.z = *skateBoardSkamper_Hurdle1Z;
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = skateBoardSkamper_Hurdle1Main;
    work->type = 1;
    MgObjBoxWallSet(obj, 150.0f, 200.0f, -500.0f, -100.0f, 500.0f, 100.0f);
    MgFloorSlowdownSet(obj, 0.3f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 3;
    Hu3DModelPosSet(obj->model[1], obj->trans.x - 150.0f, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x - 300.0f, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[3], obj->trans.x - 450.0f, obj->trans.y, obj->trans.z);
}

// Loads the second hurdle.
void skateBoardSkamper_Hurdle2Init(omObjData *obj) {
    Hurdle2Work *work;

    obj->model[0] = ModelRead(0x280008, 0x20899);
    obj->model[1] = ModelRead(0x280008, 0x20899);
    obj->model[2] = ModelRead(0x280008, 0x20899);
    obj->model[3] = ModelRead(0x280008, 0x20899);
    obj->trans.x = 225.0f;
    obj->trans.y = 300.0f;
    obj->trans.z = *skateBoardSkamper_Hurdle2Z;
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = skateBoardSkamper_Hurdle2Main;
    work->type = 1;
    MgObjBoxWallSet(obj, 150.0f, 200.0f, -500.0f, -100.0f, 500.0f, 100.0f);
    MgFloorSlowdownSet(obj, 0.3f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 4;
    Hu3DModelPosSet(obj->model[1], obj->trans.x - 150.0f, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x - 300.0f, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[3], obj->trans.x - 450.0f, obj->trans.y, obj->trans.z);
}

// Loads the third hurdle.
void skateBoardSkamper_Hurdle3Init(omObjData *obj) {
    Hurdle3Work *work;

    obj->model[0] = ModelRead(0x280008, 0x20899);
    obj->model[1] = ModelRead(0x280008, 0x20899);
    obj->model[2] = ModelRead(0x280008, 0x20899);
    obj->model[3] = ModelRead(0x280008, 0x20899);
    obj->trans.x = 225.0f;
    obj->trans.y = 200.0f;
    obj->trans.z = *skateBoardSkamper_Hurdle3Z;
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = skateBoardSkamper_Hurdle3Main;
    work->type = 1;
    MgObjBoxWallSet(obj, 150.0f, 200.0f, -500.0f, -100.0f, 500.0f, 100.0f);
    MgFloorSlowdownSet(obj, 0.3f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 5;
    Hu3DModelPosSet(obj->model[1], obj->trans.x - 150.0f, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x - 300.0f, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[3], obj->trans.x - 450.0f, obj->trans.y, obj->trans.z);
}

// names of the skateboard textures
void *skateBoardSkamper_BoardTextures[] = { "27mt003_DEF", "27mt004_DEF", "27mt005_DEF", "27mt006_DEF", "27mt007_DEF", "27mt008_DEF" };
s32 skateBoardSkamper_RoadStep = 10;
s32 skateBoardSkamper_BreakEffectNo = 1;
s32 skateBoardSkamper_RoadRound = 0; // how often the six pieces have been used
u8 skateBoardSkamper_IsStartShown = 1;
u8 skateBoardSkamper_IsGoalHidden = 1;
f32 skateBoardSkamper_Hurdle1Speed0 = 0.0f;
f32 skateBoardSkamper_Hurdle1Speed1 = 0.0f;
f32 skateBoardSkamper_Hurdle1Speed2 = 0.0f;
f32 skateBoardSkamper_Hurdle1Speed3 = 0.0f;
f32 skateBoardSkamper_Hurdle1Y1 = 300.0f;
f32 skateBoardSkamper_Hurdle1Y2 = 300.0f;
f32 skateBoardSkamper_Hurdle1Y3 = 300.0f;
f32 skateBoardSkamper_Hurdle1Rot1 = 0.0f;
f32 skateBoardSkamper_Hurdle1Rot2 = 0.0f;
f32 skateBoardSkamper_Hurdle1Rot3 = 0.0f;
s32 skateBoardSkamper_Hurdle1Count = 1;
f32 skateBoardSkamper_Hurdle2Speed0 = 0.0f;
f32 skateBoardSkamper_Hurdle2Speed1 = 0.0f;
f32 skateBoardSkamper_Hurdle2Speed2 = 0.0f;
f32 skateBoardSkamper_Hurdle2Speed3 = 0.0f;
f32 skateBoardSkamper_Hurdle2Y1 = 300.0f;
f32 skateBoardSkamper_Hurdle2Y2 = 300.0f;
f32 skateBoardSkamper_Hurdle2Y3 = 300.0f;
f32 skateBoardSkamper_Hurdle2Rot1 = 0.0f;
f32 skateBoardSkamper_Hurdle2Rot2 = 0.0f;
f32 skateBoardSkamper_Hurdle2Rot3 = 0.0f;
s32 skateBoardSkamper_Hurdle2Count = 1;
f32 skateBoardSkamper_Hurdle3Speed0 = 0.0f;
f32 skateBoardSkamper_Hurdle3Speed1 = 0.0f;
f32 skateBoardSkamper_Hurdle3Speed2 = 0.0f;
f32 skateBoardSkamper_Hurdle3Speed3 = 0.0f;
f32 skateBoardSkamper_Hurdle3Y1 = 200.0f;
f32 skateBoardSkamper_Hurdle3Y2 = 200.0f;
f32 skateBoardSkamper_Hurdle3Y3 = 200.0f;
f32 skateBoardSkamper_Hurdle3Rot1 = 0.0f;
f32 skateBoardSkamper_Hurdle3Rot2 = 0.0f;
f32 skateBoardSkamper_Hurdle3Rot3 = 0.0f;
s32 skateBoardSkamper_Hurdle3Count = 1;

// Loads a player, the skateboard and the motions.
void skateBoardSkamper_PlayerInit(omObjData *obj, s32 dir, s32 file, s32 headFile, u16 no, f32 x, f32 y, f32 z) {
    PlayerWork *work;
    s32 loseFile;
    s32 boardNo;
    s32 winFile;

    MgPlayerCreate(obj, dir, file, no, 0x20A99, 0x20A99);
    work = obj->data;
    obj->model[9] = LoadFormFile(0x280003, 0xA89);
    MgPlayerSubModelCreate(obj, 0xA, dir | headFile, 0x20AD9, 1700.0f);
    winFile = 0x38;
    if ((rand8()) >= 0x80) {
        winFile = 0xF;
    }
    loseFile = (-((rand8()) < 0x80) & 0x3C) | 0x10;
    MgPlayerMotionRegisterData(obj, 0, dir | 0x4A, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 0x4B, 2, 0);
    MgPlayerMotionRegisterData(obj, 6, dir | 0x4C, 1, 0x18);
    MgPlayerMotionRegisterData(obj, 0xD, dir | winFile, 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0xE, dir | loseFile, 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0x10, dir | 0x49, 1, 0);
    MgPlayerMotionRegisterData(obj, 0x1F, dir | 0x64, 1, 0);
    MgPlayerMotionRegisterData(obj, 0x15, dir | 0x6E, 0, 0);
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z + 200.0f;
    obj->func_ptr = skateBoardSkamper_PlayerMain;
    work->airSpeedScale = 0.7f;
    work->angle = 180.0f;
    switch ((u32) dir >> 0x10) {
    case 1:
        boardNo = 0;
        skateBoardSkamper_WinSounds[no] = 0x451;
        break;
    case 2:
        boardNo = 1;
        skateBoardSkamper_WinSounds[no] = 0x452;
        break;
    case 6:
        boardNo = 2;
        skateBoardSkamper_WinSounds[no] = 0x453;
        break;
    case 3:
        boardNo = 3;
        skateBoardSkamper_WinSounds[no] = 0x454;
        break;
    case 4:
        boardNo = 4;
        skateBoardSkamper_WinSounds[no] = 0x455;
        break;
    default:
        boardNo = 5;
        skateBoardSkamper_WinSounds[no] = 0x456;
        break;
    }
    Hu3DModelTexReplace(obj->model[9], ((s32 *) &skateBoardSkamper_WaveTime)[5], ((s32 *) &skateBoardSkamper_WaveTime)[boardNo + 5]);
    Hu3DModelRemakeStatic(obj->model[9]);
}

// Makes the first player. The flags tell which floors the player can stand on.
void skateBoardSkamper_Player1Init(omObjData *obj) {
    s32 dir;
    s32 file;
    s32 headFile;

    file = CharFileNoTbl[GwPlayer->character].model[0];
    dir = CharFileNoTbl[GwPlayer->character].motionDir;
    headFile = CharFileNoTbl[GwPlayer->character].model[1];
    skateBoardSkamper_PlayerInit(obj, dir, file, headFile, 0, -225.0f, 595.0f, 9500.0f);
    MgPlayerHitFlagSet((s32) obj, 0, 2);
    MgPlayerHitFlagSet((s32) obj, 1, 2);
    MgPlayerHitFlagSet((s32) obj, 2, 1);
    MgPlayerHitFlagSet((s32) obj, 6, 2);
    MgPlayerHitFlagSet((s32) obj, 7, 2);
    MgPlayerHitFlagSet((s32) obj, 8, 2);
    MgPlayerHitFlagSet((s32) obj, 9, 2);
    MgPlayerHitFlagSet((s32) obj, 0xA, 2);
    MgPlayerHitFlagSet((s32) obj, 0xB, 2);
    MgPlayerHitFlagSet((s32) obj, 3, 2);
    MgPlayerHitFlagSet((s32) obj, 4, 2);
    MgPlayerHitFlagSet((s32) obj, 5, 2);
}

// Makes the second player.
void skateBoardSkamper_Player2Init(omObjData *obj) {
    s32 dir;
    s32 file;
    s32 headFile;

    file = CharFileNoTbl[GwPlayer[1].character].model[0];
    dir = CharFileNoTbl[GwPlayer[1].character].motionDir;
    headFile = CharFileNoTbl[GwPlayer[1].character].model[1];
    skateBoardSkamper_PlayerInit(obj, dir, file, headFile, 1, -75.0f, 595.0f, 9500.0f);
    MgPlayerHitFlagSet((s32) obj, 0, 2);
    MgPlayerHitFlagSet((s32) obj, 1, 2);
    MgPlayerHitFlagSet((s32) obj, 2, 1);
    MgPlayerHitFlagSet((s32) obj, 6, 2);
    MgPlayerHitFlagSet((s32) obj, 7, 2);
    MgPlayerHitFlagSet((s32) obj, 8, 2);
    MgPlayerHitFlagSet((s32) obj, 9, 2);
    MgPlayerHitFlagSet((s32) obj, 0xA, 2);
    MgPlayerHitFlagSet((s32) obj, 0xB, 2);
    MgPlayerHitFlagSet((s32) obj, 3, 2);
    MgPlayerHitFlagSet((s32) obj, 4, 2);
    MgPlayerHitFlagSet((s32) obj, 5, 2);
}

// Makes the third player.
void skateBoardSkamper_Player3Init(omObjData *obj) {
    s32 dir;
    s32 file;
    s32 headFile;

    file = CharFileNoTbl[GwPlayer[2].character].model[0];
    dir = CharFileNoTbl[GwPlayer[2].character].motionDir;
    headFile = CharFileNoTbl[GwPlayer[2].character].model[1];
    skateBoardSkamper_PlayerInit(obj, dir, file, headFile, 2, 75.0f, 595.0f, 9500.0f);
    MgPlayerHitFlagSet((s32) obj, 0, 2);
    MgPlayerHitFlagSet((s32) obj, 1, 2);
    MgPlayerHitFlagSet((s32) obj, 2, 1);
    MgPlayerHitFlagSet((s32) obj, 6, 2);
    MgPlayerHitFlagSet((s32) obj, 7, 2);
    MgPlayerHitFlagSet((s32) obj, 8, 2);
    MgPlayerHitFlagSet((s32) obj, 9, 2);
    MgPlayerHitFlagSet((s32) obj, 0xA, 2);
    MgPlayerHitFlagSet((s32) obj, 0xB, 2);
    MgPlayerHitFlagSet((s32) obj, 3, 2);
    MgPlayerHitFlagSet((s32) obj, 4, 2);
    MgPlayerHitFlagSet((s32) obj, 5, 2);
}

// Makes the fourth player.
void skateBoardSkamper_Player4Init(omObjData *obj) {
    s32 dir;
    s32 file;
    s32 headFile;

    file = CharFileNoTbl[GwPlayer[3].character].model[0];
    dir = CharFileNoTbl[GwPlayer[3].character].motionDir;
    headFile = CharFileNoTbl[GwPlayer[3].character].model[1];
    skateBoardSkamper_PlayerInit(obj, dir, file, headFile, 3, 225.0f, 595.0f, 9500.0f);
    MgPlayerHitFlagSet((s32) obj, 0, 2);
    MgPlayerHitFlagSet((s32) obj, 1, 2);
    MgPlayerHitFlagSet((s32) obj, 2, 1);
    MgPlayerHitFlagSet((s32) obj, 6, 2);
    MgPlayerHitFlagSet((s32) obj, 7, 2);
    MgPlayerHitFlagSet((s32) obj, 8, 2);
    MgPlayerHitFlagSet((s32) obj, 9, 2);
    MgPlayerHitFlagSet((s32) obj, 0xA, 2);
    MgPlayerHitFlagSet((s32) obj, 0xB, 2);
    MgPlayerHitFlagSet((s32) obj, 3, 2);
    MgPlayerHitFlagSet((s32) obj, 4, 2);
    MgPlayerHitFlagSet((s32) obj, 5, 2);
}

// Makes a coin.
MgItemWork *skateBoardSkamper_CoinInit(omObjData *obj, s32 file, f32 x, f32 y, f32 z, s32 type, s32 flags) {
    MgItemWork *work;

    OBJ_WORK_ALLOC(obj, MgItemWork);
    obj->func_ptr = NULL;
    work = obj->data;
    work->work = HuMemAllocTag(4, OM_OBJ_TAG);
    MgObjSpriteModelSet(obj, file, 0xA89, 8);
    obj->model[1] = ModelRead2(0x6, 0xA99);
    MgObjSpriteModelAdd(obj, 3, 0x2A, 0xA89, 8);
    HmfSprAlphaSet(work->sprites[3], 0xF0);
    HmfSprColorSet(work->sprites[3], 0xFF, 0xFF, 0x86);
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 300.0f, z);
    work->unk44 = 0.1f;
    work->radius = 20.0f;
    work->height = 50.0f;
    work->rotY = 0.0f;
    work->timer = 0;
    work->type = type;
    work->lifeTime = 0;
    work->flags = flags;
    work->active = 1;
    MgObjScaleSet(obj, 2.0f, 2.0f, 2.0f);
    return work;
}

// Makes the first coin.
void skateBoardSkamper_Coin1Init(omObjData *obj) {
    *skateBoardSkamper_CoinInit(obj, 0x37, 225.0f, 600.0f, 0.0f, 6, 1)->work = 0;
}

// Makes the second coin.
void skateBoardSkamper_Coin2Init(omObjData *obj) {
    *skateBoardSkamper_CoinInit(obj, 0x37, 75.0f, 600.0f, 0.0f, 6, 2)->work = 1;
}

// Makes the third coin.
void skateBoardSkamper_Coin3Init(omObjData *obj) {
    *skateBoardSkamper_CoinInit(obj, 0x37, -75.0f, 600.0f, 0.0f, 6, 3)->work = 2;
}

// Makes the fourth coin.
void skateBoardSkamper_Coin4Init(omObjData *obj) {
    *skateBoardSkamper_CoinInit(obj, 0x37, -225.0f, 600.0f, 0.0f, 6, 4)->work = 3;
}

// The piece of the road behind the players: it gets shorter in ten steps. Then it becomes the piece at the far end, and the next one starts to break.
void skateBoardSkamper_RoadMain(omObjData *obj) {
    s8 *work;
    s32 step;
    u8 next;
    s32 effect;
    s32 isGone;
    u8 i;
    f32 z;

    work = obj->data;
    isGone = 0;
    if ((obj->trans.z + 500.0f) < skateBoardSkamper_CameraZ) {
        skateBoardSkamper_RoadStepSet(obj->model[0], 10);
        return;
    }
    step = (obj->trans.z + 500.0f) - skateBoardSkamper_CameraZ;
    step = 10 - (step / 100);
    if (step <= 0) {
        next = work[5] + 1;
        if (next >= 12) {
            next = 6;
        }
        for (i = 0; i < MgFloorObjNum; i++) {
            if (next == ((u8 *) MgFloorObjs[i]->data)[5]) {
                MgFloorObjs[i]->func_ptr = skateBoardSkamper_RoadMain;
                obj->func_ptr = skateBoardSkamper_RoadReset;
                MgObjBoxWallSet(obj, 0.0f, 100.0f, -300.0f, -500.0f, 300.0f, 500.0f);
                isGone = 1;
                break;
            }
        }
    }
    if ((step != skateBoardSkamper_RoadStep) && (skateBoardSkamper_RoadStep > 0)) {
        switch (skateBoardSkamper_BreakEffectNo) {
        case 0:
            effect = skateBoardSkamper_BreakEffect1;
            break;
        case 1:
            effect = skateBoardSkamper_BreakEffect2;
            break;
        case 2:
            effect = skateBoardSkamper_BreakEffect3;
            break;
        case 3:
            effect = skateBoardSkamper_BreakEffect4;
            break;
        case 4:
            effect = skateBoardSkamper_BreakEffect5;
            break;
        case 5:
        default:
            effect = skateBoardSkamper_BreakEffect6;
            break;
        }
        if (++skateBoardSkamper_BreakEffectNo >= 6) {
            skateBoardSkamper_BreakEffectNo = 0;
        }
        Hu3DModelAttrChange(effect, 4, 0);
        Hu3DModelPosSet(effect, obj->trans.x, obj->trans.y, (obj->trans.z + ((skateBoardSkamper_RoadStep * 100.0) - 500.0)) - 50.0);
        Hu3DMotionTimeSet(effect, 0.0f);
        if (skateBoardSkamper_BreakSound < 0) {
            skateBoardSkamper_BreakSound = PlaySound(0x27A);
        }
    }
    skateBoardSkamper_BreakEffectMain(obj);
    if (isGone == 0) {
        skateBoardSkamper_RoadStepSet(obj->model[0], step);
        MgObjBoxWallSet(obj, 0.0f, 100.0f, -300.0f, -500.0f, 300.0f, (step * 100) + -500.0f + 150.0f);
    } else {
        switch ((u8) work[5]) {
        case 6:
            if (skateBoardSkamper_RoadRound < 4) {
                skateBoardSkamper_RoadRound++;
            }
            z = skateBoardSkamper_Road1Z[skateBoardSkamper_RoadRound];
            break;
        case 7:
            z = skateBoardSkamper_Road2Z[skateBoardSkamper_RoadRound];
            break;
        case 8:
            z = skateBoardSkamper_Road3Z[skateBoardSkamper_RoadRound];
            break;
        case 9:
            z = skateBoardSkamper_Road4Z[skateBoardSkamper_RoadRound];
            break;
        case 10:
            z = skateBoardSkamper_Road5Z[skateBoardSkamper_RoadRound];
            break;
        case 11:
        default:
            z = skateBoardSkamper_Road6Z[skateBoardSkamper_RoadRound];
            break;
        }
        if (z != 0.0f) {
            obj->trans.z = z;
        } else {
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            for (i = 0; i < MgPlayerNum; i++) {
                MgPlayerHitFlagSet((s32) MgPlayerObjs[i], work[5], 1);
            }
        }
    }
    skateBoardSkamper_RoadStep = step;
}

// Hides the platform at the start when the camera is far enough away.
void skateBoardSkamper_StartMain(omObjData *obj) {
    s32 state;
    s32 i;

    state = mgPlayStat;
    if (state == 1) {
        MgFloorTiltScaleSet(obj, 20.0f);
        if ((skateBoardSkamper_IsStartShown == state) && (skateBoardSkamper_CameraZ < (obj->trans.z - 2000.0f))) {
            for (i = 0; i < MgPlayerNum; i++) {
                MgPlayerHitFlagSet(MgPlayerObjs[i], 1, 1);
            }
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            skateBoardSkamper_IsStartShown = 0;
        }
    } else {
        MgFloorTiltScaleSet(obj, 0.0f);
    }
}

// Shows the platform at the goal when the camera gets near.
void skateBoardSkamper_GoalMain(omObjData *obj) {
    s32 i;

    if ((mgPlayStat == 1) && ((&skateBoardSkamper_IsStartShown)[1] == mgPlayStat) && (skateBoardSkamper_CameraZ < (obj->trans.z + 3000.0f))) {
        for (i = 0; i < MgPlayerNum; i++) {
            MgPlayerHitFlagSet(MgPlayerObjs[i], 2, 2);
        }
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        (&skateBoardSkamper_IsStartShown)[1] = 0;
    }
}

// A hurdle that the camera has passed falls down part by part, then stands at its next place.
void skateBoardSkamper_Hurdle1Main(omObjData *obj) {
    Hurdle1Work *work;
    f32 rotX;
    f32 speed0;
    f32 speed1;
    f32 speed2;
    f32 step;
    f32 speed3;
    s32 placeNo;
    s32 isAgain;
    s32 i;
    s32 j;

    if ((skateBoardSkamper_CameraZ + 50.0f) < obj->trans.z) {
        if (skateBoardSkamper_Hurdle1Speed0 > MgFallTimeMax) {
            skateBoardSkamper_Hurdle1Speed0 = MgFallTimeMax;
        }
        work = obj->data;
        speed0 = skateBoardSkamper_Hurdle1Speed0;
        step = speed0 * speed0 * -35.0f;
        obj->trans.y += step;
        obj->rot.x -= step * 0.05f;
        skateBoardSkamper_Hurdle1Speed0 = (MgGravity * 0.5f) + speed0;
        if (MgGravity < skateBoardSkamper_Hurdle1Speed0) {
            if (skateBoardSkamper_Hurdle1Speed1 > MgFallTimeMax) {
                skateBoardSkamper_Hurdle1Speed1 = MgFallTimeMax;
            }
            speed1 = skateBoardSkamper_Hurdle1Speed1;
            step = speed1 * speed1 * -35.0f;
            skateBoardSkamper_Hurdle1Y1 += step;
            skateBoardSkamper_Hurdle1Rot1 -= step * 0.05f;
            skateBoardSkamper_Hurdle1Speed1 = (MgGravity * 0.4f) + speed1;
            Hu3DModelPosSet(obj->model[1], obj->trans.x - 150.0f, skateBoardSkamper_Hurdle1Y1, obj->trans.z);
            Hu3DModelRotSet(obj->model[1], skateBoardSkamper_Hurdle1Rot1, skateBoardSkamper_Hurdle1Rot1, obj->rot.z);
        }
        if (skateBoardSkamper_Hurdle1Speed1 > MgGravity) {
            if (skateBoardSkamper_Hurdle1Speed2 > MgFallTimeMax) {
                skateBoardSkamper_Hurdle1Speed2 = MgFallTimeMax;
            }
            speed2 = skateBoardSkamper_Hurdle1Speed2;
            step = speed2 * speed2 * -35.0f;
            skateBoardSkamper_Hurdle1Y2 += step;
            skateBoardSkamper_Hurdle1Rot2 -= step * 0.05f;
            skateBoardSkamper_Hurdle1Speed2 = (MgGravity * 0.5f) + speed2;
            Hu3DModelPosSet(obj->model[2], obj->trans.x - 300.0f, skateBoardSkamper_Hurdle1Y2, obj->trans.z);
            Hu3DModelRotSet(obj->model[2], skateBoardSkamper_Hurdle1Rot2, -skateBoardSkamper_Hurdle1Rot2, obj->rot.z);
        }
        if (skateBoardSkamper_Hurdle1Speed2 > MgGravity) {
            if (skateBoardSkamper_Hurdle1Speed3 > MgFallTimeMax) {
                skateBoardSkamper_Hurdle1Speed3 = MgFallTimeMax;
            }
            speed3 = skateBoardSkamper_Hurdle1Speed3;
            step = speed3 * speed3 * -35.0f;
            skateBoardSkamper_Hurdle1Y3 += step;
            skateBoardSkamper_Hurdle1Rot3 -= step * 0.05f;
            skateBoardSkamper_Hurdle1Speed3 = (MgGravity * 0.4f) + speed3;
            Hu3DModelPosSet(obj->model[3], obj->trans.x - 450.0f, skateBoardSkamper_Hurdle1Y3, obj->trans.z);
            Hu3DModelRotSet(obj->model[3], skateBoardSkamper_Hurdle1Rot3, -skateBoardSkamper_Hurdle1Rot3, obj->rot.z);
        }
        rotX = obj->rot.x;
        if (rotX < -25.0f) {
            if (rotX < -90.0f) {
                obj->rot.x = -90.0f;
            }
            if (skateBoardSkamper_Hurdle1Rot1 < -90.0f) {
                skateBoardSkamper_Hurdle1Rot1 = -90.0f;
            }
            if (skateBoardSkamper_Hurdle1Rot2 < -90.0f) {
                skateBoardSkamper_Hurdle1Rot2 = -90.0f;
            }
            if (skateBoardSkamper_Hurdle1Rot3 < -90.0f) {
                skateBoardSkamper_Hurdle1Rot3 = -90.0f;
            }
            for (i = 0; i < MgPlayerNum; i++) {
                MgPlayerHitFlagSet(MgPlayerObjs[i], work->no, 1);
            }
        }
        if (obj->trans.y < -800.0f) {
            isAgain = 1;
            if (skateBoardSkamper_Hurdle1Count >= 4) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
                Hu3DModelAttrChange(obj->model[2], 4, 4);
                Hu3DModelAttrChange(obj->model[3], 4, 4);
                obj->func_ptr = NULL;
                isAgain = 0;
            } else {
                placeNo = skateBoardSkamper_Hurdle1Count;
                skateBoardSkamper_Hurdle1Count = placeNo + 1;
                obj->trans.z = skateBoardSkamper_Hurdle1Z[placeNo];
            }
            if (isAgain == 1) {
                skateBoardSkamper_Hurdle1Y1 = skateBoardSkamper_Hurdle1Y2 = skateBoardSkamper_Hurdle1Y3 = obj->trans.y = 300.0f;
                skateBoardSkamper_Hurdle1Speed1 = skateBoardSkamper_Hurdle1Speed2 = skateBoardSkamper_Hurdle1Speed3 = skateBoardSkamper_Hurdle1Speed0 = skateBoardSkamper_Hurdle1Rot1 = skateBoardSkamper_Hurdle1Rot2 = skateBoardSkamper_Hurdle1Rot3 = obj->rot.x = 0.0f;
                j = 0;
                Hu3DModelPosSet(obj->model[1], obj->trans.x - 150.0f, 300.0f, obj->trans.z);
                Hu3DModelRotSet(obj->model[1], skateBoardSkamper_Hurdle1Rot1, obj->rot.y, obj->rot.z);
                Hu3DModelPosSet(obj->model[2], obj->trans.x - 300.0f, skateBoardSkamper_Hurdle1Y2, obj->trans.z);
                Hu3DModelRotSet(obj->model[2], skateBoardSkamper_Hurdle1Rot2, obj->rot.y, obj->rot.z);
                Hu3DModelPosSet(obj->model[3], obj->trans.x - 450.0f, skateBoardSkamper_Hurdle1Y3, obj->trans.z);
                Hu3DModelRotSet(obj->model[3], skateBoardSkamper_Hurdle1Rot3, obj->rot.y, obj->rot.z);
                while (j < MgPlayerNum) {
                    MgPlayerHitFlagSet(MgPlayerObjs[j], work->no, 2);
                    j++;
                }
            }
        }
    }
}

// The same as Hurdle1Main for the second hurdle.
void skateBoardSkamper_Hurdle2Main(omObjData *obj) {
    Hurdle2Work *work;
    f32 rotX;
    f32 step;
    s32 placeNo;
    s32 isAgain;
    s32 i;
    s32 j;

    if ((skateBoardSkamper_CameraZ + 50.0f) < obj->trans.z) {
        if (skateBoardSkamper_Hurdle2Speed0 > MgFallTimeMax) {
            skateBoardSkamper_Hurdle2Speed0 = MgFallTimeMax;
        }
        work = obj->data;
        step = skateBoardSkamper_Hurdle2Speed0 * skateBoardSkamper_Hurdle2Speed0 * -35.0f;
        obj->trans.y += step;
        obj->rot.x -= step * 0.05f;
        skateBoardSkamper_Hurdle2Speed0 = (MgGravity * 0.5f) + skateBoardSkamper_Hurdle2Speed0;
        if (MgGravity < skateBoardSkamper_Hurdle2Speed0) {
            if (skateBoardSkamper_Hurdle2Speed1 > MgFallTimeMax) {
                skateBoardSkamper_Hurdle2Speed1 = MgFallTimeMax;
            }
            step = skateBoardSkamper_Hurdle2Speed1 * skateBoardSkamper_Hurdle2Speed1 * -35.0f;
            skateBoardSkamper_Hurdle2Y1 += step;
            skateBoardSkamper_Hurdle2Rot1 -= step * 0.05f;
            skateBoardSkamper_Hurdle2Speed1 += MgGravity * 0.4f;
            Hu3DModelPosSet(obj->model[1], obj->trans.x - 150.0f, skateBoardSkamper_Hurdle2Y1, obj->trans.z);
            Hu3DModelRotSet(obj->model[1], skateBoardSkamper_Hurdle2Rot1, skateBoardSkamper_Hurdle2Rot1, obj->rot.z);
        }
        if (skateBoardSkamper_Hurdle2Speed1 > MgGravity) {
            if (skateBoardSkamper_Hurdle2Speed2 > MgFallTimeMax) {
                skateBoardSkamper_Hurdle2Speed2 = MgFallTimeMax;
            }
            step = skateBoardSkamper_Hurdle2Speed2 * skateBoardSkamper_Hurdle2Speed2 * -35.0f;
            skateBoardSkamper_Hurdle2Y2 += step;
            skateBoardSkamper_Hurdle2Rot2 -= step * 0.05f;
            skateBoardSkamper_Hurdle2Speed2 += MgGravity * 0.5f;
            Hu3DModelPosSet(obj->model[2], obj->trans.x - 300.0f, skateBoardSkamper_Hurdle2Y2, obj->trans.z);
            Hu3DModelRotSet(obj->model[2], skateBoardSkamper_Hurdle2Rot2, -skateBoardSkamper_Hurdle2Rot2, obj->rot.z);
        }
        if (skateBoardSkamper_Hurdle2Speed2 > MgGravity) {
            if (skateBoardSkamper_Hurdle2Speed3 > MgFallTimeMax) {
                skateBoardSkamper_Hurdle2Speed3 = MgFallTimeMax;
            }
            step = skateBoardSkamper_Hurdle2Speed3 * skateBoardSkamper_Hurdle2Speed3 * -35.0f;
            skateBoardSkamper_Hurdle2Y3 += step;
            skateBoardSkamper_Hurdle2Rot3 -= step * 0.05f;
            skateBoardSkamper_Hurdle2Speed3 += MgGravity * 0.4f;
            Hu3DModelPosSet(obj->model[3], obj->trans.x - 450.0f, skateBoardSkamper_Hurdle2Y3, obj->trans.z);
            Hu3DModelRotSet(obj->model[3], skateBoardSkamper_Hurdle2Rot3, -skateBoardSkamper_Hurdle2Rot3, obj->rot.z);
        }
        rotX = obj->rot.x;
        if (rotX < -25.0f) {
            if (rotX < -90.0f) {
                obj->rot.x = -90.0f;
            }
            if (skateBoardSkamper_Hurdle2Rot1 < -90.0f) {
                skateBoardSkamper_Hurdle2Rot1 = -90.0f;
            }
            if (skateBoardSkamper_Hurdle2Rot2 < -90.0f) {
                skateBoardSkamper_Hurdle2Rot2 = -90.0f;
            }
            if (skateBoardSkamper_Hurdle2Rot3 < -90.0f) {
                skateBoardSkamper_Hurdle2Rot3 = -90.0f;
            }
            for (i = 0; i < MgPlayerNum; i++) {
                MgPlayerHitFlagSet(MgPlayerObjs[i], work->no, 1);
            }
        }
        if (obj->trans.y < -800.0f) {
            isAgain = 1;
            if (skateBoardSkamper_Hurdle2Count >= 3) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
                Hu3DModelAttrChange(obj->model[2], 4, 4);
                Hu3DModelAttrChange(obj->model[3], 4, 4);
                obj->func_ptr = NULL;
                isAgain = 0;
            } else {
                placeNo = skateBoardSkamper_Hurdle2Count;
                skateBoardSkamper_Hurdle2Count = placeNo + 1;
                obj->trans.z = skateBoardSkamper_Hurdle2Z[placeNo];
            }
            if (isAgain == 1) {
                skateBoardSkamper_Hurdle2Y1 = skateBoardSkamper_Hurdle2Y2 = skateBoardSkamper_Hurdle2Y3 = obj->trans.y = 300.0f;
                skateBoardSkamper_Hurdle2Rot1 = skateBoardSkamper_Hurdle2Rot2 = skateBoardSkamper_Hurdle2Rot3 = obj->rot.x = 0.0f;
                skateBoardSkamper_Hurdle2Speed1 = skateBoardSkamper_Hurdle2Speed2 = skateBoardSkamper_Hurdle2Speed3 = skateBoardSkamper_Hurdle2Speed0 = 0.0f;
                j = 0;
                Hu3DModelPosSet(obj->model[1], obj->trans.x - 150.0f, 300.0f, obj->trans.z);
                Hu3DModelRotSet(obj->model[1], skateBoardSkamper_Hurdle2Rot1, obj->rot.y, obj->rot.z);
                Hu3DModelPosSet(obj->model[2], obj->trans.x - 300.0f, skateBoardSkamper_Hurdle2Y2, obj->trans.z);
                Hu3DModelRotSet(obj->model[2], skateBoardSkamper_Hurdle2Rot2, obj->rot.y, obj->rot.z);
                Hu3DModelPosSet(obj->model[3], obj->trans.x - 450.0f, skateBoardSkamper_Hurdle2Y3, obj->trans.z);
                Hu3DModelRotSet(obj->model[3], skateBoardSkamper_Hurdle2Rot3, obj->rot.y, obj->rot.z);
                while (j < MgPlayerNum) {
                    MgPlayerHitFlagSet(MgPlayerObjs[j], work->no, 2);
                    j++;
                }
            }
        }
    }
}

// The same as Hurdle1Main for the third hurdle.
void skateBoardSkamper_Hurdle3Main(omObjData *obj) {
    f32 rotX;
    f32 step;
    s32 i;
    s32 j;

    if ((skateBoardSkamper_CameraZ + 50.0f) < obj->trans.z) {
        if (skateBoardSkamper_Hurdle3Speed0 > MgFallTimeMax) {
            skateBoardSkamper_Hurdle3Speed0 = MgFallTimeMax;
        }
        step = skateBoardSkamper_Hurdle3Speed0 * skateBoardSkamper_Hurdle3Speed0 * -35.0f;
        obj->trans.y += step;
        obj->rot.x -= step * 0.05f;
        skateBoardSkamper_Hurdle3Speed0 = (MgGravity * 0.5f) + skateBoardSkamper_Hurdle3Speed0;
        if (MgGravity < skateBoardSkamper_Hurdle3Speed0) {
            if (skateBoardSkamper_Hurdle3Speed1 > MgFallTimeMax) {
                skateBoardSkamper_Hurdle3Speed1 = MgFallTimeMax;
            }
            step = skateBoardSkamper_Hurdle3Speed1 * skateBoardSkamper_Hurdle3Speed1 * -35.0f;
            skateBoardSkamper_Hurdle3Y1 += step;
            skateBoardSkamper_Hurdle3Rot1 -= step * 0.05f;
            skateBoardSkamper_Hurdle3Speed1 += MgGravity * 0.4f;
            Hu3DModelPosSet(obj->model[1], obj->trans.x - 150.0f, skateBoardSkamper_Hurdle3Y1, obj->trans.z);
            Hu3DModelRotSet(obj->model[1], skateBoardSkamper_Hurdle3Rot1, skateBoardSkamper_Hurdle3Rot1, obj->rot.z);
        }
        if (skateBoardSkamper_Hurdle3Speed1 > MgGravity) {
            if (skateBoardSkamper_Hurdle3Speed2 > MgFallTimeMax) {
                skateBoardSkamper_Hurdle3Speed2 = MgFallTimeMax;
            }
            step = skateBoardSkamper_Hurdle3Speed2 * skateBoardSkamper_Hurdle3Speed2 * -35.0f;
            skateBoardSkamper_Hurdle3Y2 += step;
            skateBoardSkamper_Hurdle3Rot2 -= step * 0.05f;
            skateBoardSkamper_Hurdle3Speed2 += MgGravity * 0.5f;
            Hu3DModelPosSet(obj->model[2], obj->trans.x - 300.0f, skateBoardSkamper_Hurdle3Y2, obj->trans.z);
            Hu3DModelRotSet(obj->model[2], skateBoardSkamper_Hurdle3Rot2, -skateBoardSkamper_Hurdle3Rot2, obj->rot.z);
        }
        if (skateBoardSkamper_Hurdle3Speed2 > MgGravity) {
            if (skateBoardSkamper_Hurdle3Speed3 > MgFallTimeMax) {
                skateBoardSkamper_Hurdle3Speed3 = MgFallTimeMax;
            }
            step = skateBoardSkamper_Hurdle3Speed3 * skateBoardSkamper_Hurdle3Speed3 * -35.0f;
            skateBoardSkamper_Hurdle3Y3 += step;
            skateBoardSkamper_Hurdle3Rot3 -= step * 0.05f;
            skateBoardSkamper_Hurdle3Speed3 += MgGravity * 0.4f;
            Hu3DModelPosSet(obj->model[3], obj->trans.x - 450.0f, skateBoardSkamper_Hurdle3Y3, obj->trans.z);
            Hu3DModelRotSet(obj->model[3], skateBoardSkamper_Hurdle3Rot3, -skateBoardSkamper_Hurdle3Rot3, obj->rot.z);
        }
        rotX = obj->rot.x;
        if (rotX < -25.0f) {
            if (rotX < -90.0f) {
                obj->rot.x = -90.0f;
            }
            if (skateBoardSkamper_Hurdle3Rot1 < -90.0f) {
                skateBoardSkamper_Hurdle3Rot1 = -90.0f;
            }
            if (skateBoardSkamper_Hurdle3Rot2 < -90.0f) {
                skateBoardSkamper_Hurdle3Rot2 = -90.0f;
            }
            if (skateBoardSkamper_Hurdle3Rot3 < -90.0f) {
                skateBoardSkamper_Hurdle3Rot3 = -90.0f;
            }
            for (i = 0; i < MgPlayerNum; i++) {
                    MgPlayerHitFlagSet(MgPlayerObjs[i], 5, 1);
            }
        }
        if (obj->trans.y < -800.0f) {
            if (skateBoardSkamper_Hurdle3Count >= 4) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
                Hu3DModelAttrChange(obj->model[2], 4, 4);
                Hu3DModelAttrChange(obj->model[3], 4, 4);
                return;
            }
            obj->trans.z = skateBoardSkamper_Hurdle3Z[skateBoardSkamper_Hurdle3Count];
            skateBoardSkamper_Hurdle3Count++;
            skateBoardSkamper_Hurdle3Y1 = skateBoardSkamper_Hurdle3Y2 = skateBoardSkamper_Hurdle3Y3 = obj->trans.y = 200.0f;
            skateBoardSkamper_Hurdle3Rot1 = skateBoardSkamper_Hurdle3Rot2 = skateBoardSkamper_Hurdle3Rot3 = obj->rot.x = 0.0f;
            skateBoardSkamper_Hurdle3Speed1 = skateBoardSkamper_Hurdle3Speed2 = skateBoardSkamper_Hurdle3Speed3 = skateBoardSkamper_Hurdle3Speed0 = 0.0f;
            j = 0;
            Hu3DModelPosSet(obj->model[1], obj->trans.x - 150.0f, 200.0f, obj->trans.z);
            Hu3DModelRotSet(obj->model[1], skateBoardSkamper_Hurdle3Rot1, obj->rot.y, obj->rot.z);
            Hu3DModelPosSet(obj->model[2], obj->trans.x - 300.0f, skateBoardSkamper_Hurdle3Y2, obj->trans.z);
            Hu3DModelRotSet(obj->model[2], skateBoardSkamper_Hurdle3Rot2, obj->rot.y, obj->rot.z);
            Hu3DModelPosSet(obj->model[3], obj->trans.x - 450.0f, skateBoardSkamper_Hurdle3Y3, obj->trans.z);
            Hu3DModelRotSet(obj->model[3], skateBoardSkamper_Hurdle3Rot3, obj->rot.y, obj->rot.z);
            while (j < MgPlayerNum) {
                MgPlayerHitFlagSet(MgPlayerObjs[j], 5, 2);
                j++;
            }
        }
    }
}

// Runs a player every frame.
void skateBoardSkamper_PlayerMain(omObjData *obj) {
    PlayerWork *work;
    s32 no;

    work = obj->data;
    switch (mgPlayStat) {
    case 0:
        if (skateBoardSkamper_IntroTimer < 0xA) {
            obj->trans.z -= 10.0f;
        }
        break;
    case 1:
        if (GwPlayer[work->playerNo].flags & 1) {
            skateBoardSkamper_ComMain(obj);
        }
        break;
    case 2:
        if (_CheckFlag(FLAG_ISLAND) == 0) {
            no = work->playerNo;
            if ((work->velY == 1000.0f) && (CRot.x <= 215.0f)) {
                if (no == skateBoardSkamper_Winner) {
                    MgPlayerMotionSet(obj, 0xD);
                } else if (work->floorNo == 2) {
                    MgPlayerMotionSet(obj, 0xE);
                }
            }
        }
        break;
    }
    skateBoardSkamper_PlayerMove(obj);
}

// Gives a piece of the road the length of a step, from 0 (gone) to 10 (whole).
void skateBoardSkamper_RoadStepSet(s16 modelId, s16 step) {
    HmfData *hmf;
    HmfExplodeGroup *group;
    HmfVtx *vtx;
    s16 i;
    s16 j;

    hmf = HmfModelData[modelId].hmf;
    for (i = 0; i < hmf->polyNum; i++) {
        group = &hmf->explodeGroups[i];
        for (j = 0; j < group->vtxNum; j++) {
            vtx = &hmf->vtxBuf[Hu3DBufNo][group->vtxNo[j]];
            if (hmf->vtx[group->vtxNo[j]].z > 400) {
                vtx->z = (step * 100) - 500;
                switch (i) {
                case 0:
                    vtx->t = (10 - step) * 512;
                    break;
                case 2:
                    vtx->s = (10 - step) * 1024;
                    break;
                }
            }
        }
    }
}

// Makes a piece of the road whole again.
void skateBoardSkamper_RoadReset(omObjData *obj) {
    skateBoardSkamper_RoadStepSet(obj->model[0], 0xA);
}

// Hides the flying pieces whose motion is over.
void skateBoardSkamper_BreakEffectMain(omObjData *obj) {
    f32 motionTime;
    s16 effect;
    s32 i;

    if ((omPauseChk() + omAllPauseF) == 0) {
        for (i = 0; i < 6; i++) {
            switch (i) {
            case 0:
                effect = skateBoardSkamper_BreakEffect1;
                break;
            case 1:
                effect = skateBoardSkamper_BreakEffect2;
                break;
            case 2:
                effect = skateBoardSkamper_BreakEffect3;
                break;
            case 3:
                effect = skateBoardSkamper_BreakEffect4;
                break;
            case 4:
                effect = skateBoardSkamper_BreakEffect5;
                break;
            case 5:
            default:
                effect = skateBoardSkamper_BreakEffect6;
                break;
            }
            if (effect > 0) {
                motionTime = Hu3DMotionTimeGet(effect);
                if (!(motionTime < 30.0f) && (motionTime >= 60.0f)) {
                    Hu3DModelAttrChange(effect, 4, 4);
                }
            }
        }
    }
}

// Tilts a player like the ground.
void skateBoardSkamper_PlayerTiltUpdate(omObjData *obj, Vec *normal) {
    MgPlayerData *work = obj->data;
    f32 rotX = -(atan2df(normal->y, normal->z) - 90.0f);
    f32 rotZ = atan2df(normal->y, normal->x) - 90.0f;
    f32 curX = work->tiltX;
    f32 curZ = work->tiltZ;

    if (curX < rotX) {
        work->tiltX += 4.0f;
        if (work->tiltX > rotX) {
            work->tiltX = rotX;
        }
    } else if (curX > rotX) {
        work->tiltX -= 4.0f;
        if (work->tiltX < rotX) {
            work->tiltX = rotX;
        }
    }
    if (curZ < rotZ) {
        work->tiltZ += 4.0f;
        if (work->tiltZ > rotZ) {
            work->tiltZ = rotZ;
        }
    } else if (curZ > rotZ) {
        work->tiltZ -= 4.0f;
        if (work->tiltZ < rotZ) {
            work->tiltZ = rotZ;
        }
    }
    obj->rot.x = work->tiltX;
    obj->rot.z = work->tiltZ;
}

// Moves a player on the ground and gives the height of the ground.
f32 skateBoardSkamper_PlayerFloorStandCheck(omObjData *obj, f32 angle, f32 x, f32 y, f32 z) {
    s8 index = -1;
    f32 pos[4];
    Vec faceNormal;
    Vec wallNormal;
    MgPlayerData *work = obj->data;
    MgObjWork *floor;
    MgObjWork *standing;
    s16 (*verts)[3];
    s16 *face;
    Vec *normal = NULL;
    f32 ceiling;
    f32 top;
    f32 height;
    f32 speed;
    f32 rate;
    f32 power;
    f32 newZ;
    s16 model;

    work->floorNo = work->hitObjNo = -1;
    if (fabs(work->slopeX) > 1.0) {
        MgFloorPushX += work->slopeX;
    }
    if (fabs(work->slopeZ) > 1.0) {
        MgFloorPushZ += work->slopeZ;
    }
    // the results are not used
    sindf(angle);
    cosdf(angle);
    top = ceiling = -65536.0f;
    speed = work->speed;
    rate = work->speedScale;
    if (work->stateFlags & 6) {
        power = speed * 0.6f * rate;
    } else {
        power = speed * rate;
    }
    x += sindf(angle) * power;
    newZ = z + cosdf(angle) * power;
    pos[0] = x + MgFloorPushX;
    pos[1] = y;
    pos[2] = newZ + MgFloorPushZ;
    pos[3] = work->radius;
    MgPlayerWallCheck(obj, pos, 0.0f);
    if (!(work->hitFlags[MgStageObjNo] & 1)) {
        floor = MgFloorObjs[MgStageObjNo]->data;
        if (floor->flags & 0x1A) {
            if (MgPlayerAreaCheck((Vec *)pos, floor) == 1) {
                height = floor->topY;
                if (height > top && height < y + 150.0f) {
                    top = height;
                    index = MgStageObjNo;
                    if (top > ceiling && ceiling < y + 35.0f) {
                        ceiling = top;
                        faceNormal.x = 0.0f;
                        faceNormal.y = 1.0f;
                        faceNormal.z = 0.0f;
                        normal = &faceNormal;
                    }
                }
            }
        } else {
            model = MgFloorObjs[MgStageObjNo]->model[0];
            verts = HmfModelData[model].hmf->srcVtx;
            Hu3DGridHitCheck(model, &MgHitList, MgFaceCallInsideCheck, (Vec *)pos);
            face = Hu3DGridHitListNext(&MgHitList);
            while (face != NULL) {
                height = HuFaceHeightGet(x, y, newZ, verts, face);
                if (height > top) {
                    top = height;
                    index = MgStageObjNo;
                }
                if (height > ceiling && ceiling < y + 35.0f) {
                    ceiling = height;
                    HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], &faceNormal);
                    normal = &faceNormal;
                }
                face = Hu3DGridHitListNext(&MgHitList);
            }
            if (top == -65536.0f) {
                top = -65536.0f;
            }
        }
    }
    height = MgFloorHeightGet(obj, x + MgFloorPushX, y, newZ + MgFloorPushZ, &wallNormal);
    if (height > top && height < y + 35.0f) {
        index = MgFloorNoCur;
        top = height;
    } else {
        if (height < y + 150.0f && height > y + 35.0f) {
            top = 65536.0f;
        }
        work->floorNo = -1;
    }
    if (height > ceiling && height < y + 35.0f) {
        ceiling = height;
        normal = &wallNormal;
    }
    if (top > y - 35.0f && top < y + 35.0f) {
        if (index != -1) {
            work->floorNo = index;
        }
        y = top;
        if (work->hitFlags[index] & 8) {
            MgPlayStatFinishSet();
        }
        work->velY = 1000.0f;
    } else {
        MgPlayerMotionForce(obj, 6);
        work->velY = -MgJumpSpeed * 0.1f;
        work->floorNo = -1;
        return 65536.0f;
    }
    if (obj->model[1] != 0) {
        if (ceiling != -65536.0f) {
            if (MgShadowType == 1) {
                ceiling += 2.0f;
            }
            Hu3DModelPosSet(obj->model[1], x, ceiling, newZ);
            Hu3DShadowConform(obj->model[1], normal);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
        } else {
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
    if (work->floorNo >= 0) {
        standing = MgFloorObjs[work->floorNo]->data;
        work->slopeX = normal->x * standing->tiltScale;
        work->slopeY = normal->y;
        work->slopeZ = normal->z * standing->tiltScale;
        skateBoardSkamper_PlayerTiltUpdate(obj, normal);
    } else {
        work->slopeX = work->slopeY = work->slopeZ = 0.0f;
        work->tiltX = work->tiltZ = 0.0f;
        obj->rot.x = obj->rot.z = 0.0f;
    }
    return y;
}

// Moves a player: riding, pushing with B, jumping with A, falling into the water.
void skateBoardSkamper_PlayerMove(omObjData *obj) {
    s16 stickX;
    s16 stickY;
    MgPlayerData *work;
    s8 padNo;
    s32 motionState;
    s32 isIdle;
    u16 btnTrg;
    u16 model;
    f32 value;
    f32 x;
    f32 y;
    f32 z;
    f32 shadowY;
    f32 rotX;
    f32 turnSpeed;
    f32 fall;
    f32 fall2;

    work = obj->data;
    padNo = work->padNo;
    value = 0.0f;
    x = obj->trans.x;
    y = obj->trans.y;
    z = obj->trans.z;
    MgPlayerPosSave((s32) obj);
    model = obj->model[0];
    rotX = obj->rot.x;
    shadowY = obj->trans.y;
    MgFloorPushX = MgFloorPushZ = 0.0f;
    mgBlinkHoldCnt = 0;
    work->wallNo = -1;
    if (mgPlayStat == 1 && padNo >= 0 && work->floorNo != 2) {
        stickX = ContStkX[padNo];
        stickY = ContStkY[padNo];
        if (stickX > 60) {
            stickX = 60;
        }
        if (stickY > 60) {
            stickY = 60;
        }
        if (stickX < -60) {
            stickX = -60;
        }
        if (stickY < -60) {
            stickY = -60;
        }
        MgStickClamp((s32) &stickX, (s32) &stickY);
        btnTrg = 0;
        if ((work->stateFlags & 6) == 0) {
            btnTrg = ContBtnTrg[padNo];
        }
    } else {
        btnTrg = stickX = stickY = 0;
    }
    motionState = MgPlayerStateGet((s32) obj);
    if (motionState & 1) {
        isIdle = 1;
        if (work->velY == 1000.0f) {
            if (skateBoardSkamper_PlayerFloorStandCheck(obj, work->angle, x, y, z) != 65536.0f && (btnTrg & 0x8000)) {
                if (MgPlayerMotionSet(obj, 6) == 1) {
                    work->velY = -MgJumpSpeed;
                    MgPlayerSePlay2((unkGlobalStruct_00 *) work, 3);
                    isIdle = 0;
                }
            }
        } else {
            fall = work->velY;
            if (fall > MgFallTimeMax) {
                fall = MgFallTimeMax;
            }
            value = y + fall * fall * (work->velY >= 0.0f ? -35.0f : 35.0f);
            work->velY += MgGravity;
            if (MgPlayerMotionSet(obj, 6) == 1) {
                MgPlayerSePlay2((unkGlobalStruct_00 *) work, 3);
                isIdle = 0;
            }
            y = MgFloorFallCheck((s32) obj, x, value, z, y);
            if (work->velY == 1000.0f) {
                if (work->floorNo == 0) {
                    if (skateBoardSkamper_Ranks[work->playerNo] == 0) {
                        skateBoardSkamper_Ranks[work->playerNo] = skateBoardSkamper_FallRank--;
                    }
                    MgPlayerMotionSet(obj, 0x10);
                    CharFXPlayPlayer(0x45F, work->playerNo);
                    Hu3DModelAttrChange(obj->model[1], 4, 4);
                    Hu3DModelAttrChange(obj->model[9], 4, 4);
                    omVibrate(work->playerNo, 10, 0, 10);
                } else {
                    MgPlayerMotionSet(obj, 0x15);
                    MgPlayerSePlay2((unkGlobalStruct_00 *) work, 4);
                }
            }
        }
        if (isIdle == 1) {
            MgPlayerMotionSet(obj, 0);
        }
        shadowY = y;
    } else if (motionState & 0x18C18) {
        fall2 = work->velY;
        if (fall2 == 1000.0f) {
            if (motionState & 0x10) {
                if (work->speed > MgSpeedMax) {
                    work->angle = -(f32) stickX / MgTurnDiv + work->angle;
                } else {
                    turnSpeed = work->speed <= MgSpeedSlow ? MgSpeedSlow : work->speed;
                    work->angle = -(stickX / MgTurnDiv) * (turnSpeed / MgSpeedMax) + work->angle;
                }
            }
            value = skateBoardSkamper_PlayerFloorStandCheck(obj, work->angle, x, y, z);
            if (value != 65536.0f) {
                y = value;
                if (motionState & 0x10000) {
                    if (btnTrg & 0x8000) {
                        MgPlayerMotionSet(obj, 6);
                        work->velY = -MgJumpSpeed;
                        skateBoardSkamper_JumpTilts[work->playerNo] = 0.0f;
                        MgPlayerSePlay2((unkGlobalStruct_00 *) work, 3);
                    }
                    if (skateBoardSkamper_JumpTilts[work->playerNo] != 0.0f) {
                        skateBoardSkamper_JumpTilts[work->playerNo] *= 0.7f;
                    }
                } else if (work->speed == MgSpeedStop) {
                    MgPlayerMotionSet(obj, 0);
                } else {
                    if (work->speed < MgSpeedStop) {
                        work->speed = 2.0f * MgFriction + work->speed;
                        if (work->speed >= MgSpeedStop) {
                            work->speed = MgSpeedStop;
                        }
                    } else if (work->speed >= MgSpeedStop) {
                        work->speed = 2.0f * -MgFriction + work->speed;
                        if (work->speed <= MgSpeedStop) {
                            work->speed = MgSpeedStop;
                        }
                    }
                }
            }
        } else {
            if (fall2 > MgFallTimeMax) {
                fall2 = MgFallTimeMax;
            }
            value = y + fall2 * fall2 * (work->velY >= 0.0f ? -35.0f : 35.0f);
            work->velY += MgGravity;
            y = MgFloorFallCheck((s32) obj, x, value, z, y);
            if (work->velY == 1000.0f) {
                if (work->floorNo == 0) {
                    if (skateBoardSkamper_Ranks[work->playerNo] == 0) {
                        skateBoardSkamper_Ranks[work->playerNo] = skateBoardSkamper_FallRank--;
                    }
                    MgPlayerMotionSet(obj, 0x10);
                    CharFXPlayPlayer(0x45F, work->playerNo);
                    Hu3DModelAttrChange(obj->model[1], 4, 4);
                    Hu3DModelAttrChange(obj->model[9], 4, 4);
                    omVibrate(work->playerNo, 10, 0, 10);
                } else {
                    MgPlayerMotionSet(obj, 0);
                    MgPlayerSePlay2((unkGlobalStruct_00 *) work, 4);
                }
            }
        }
        shadowY = y;
    } else if (motionState & 0x20) {
        if (Hu3DMotionShiftTimeGet(model) == -1.0f) {
            Hu3DMotionTimeGet(model);
        }
        fall = work->velY;
        if (fall > MgFallTimeMax) {
            fall = MgFallTimeMax;
        }
        value = y + fall * fall * (work->velY >= 0.0f ? -35.0f : 35.0f);
        work->velY += MgGravity;
        skateBoardSkamper_JumpTilts[work->playerNo] += 3.5f;
        if (skateBoardSkamper_JumpTilts[work->playerNo] > 45.0f) {
            skateBoardSkamper_JumpTilts[work->playerNo] = 45.0f;
        }
        rotX = skateBoardSkamper_JumpTilts[work->playerNo];
        work->speed += -0.12f;
        if (work->speed < MgSpeedStop) {
            work->speed = MgSpeedStop;
        }
        y = MgFloorFallCheck((s32) obj, x, value, z, y);
        if (work->velY == 1000.0f) {
            if (work->floorNo == 0) {
                if (skateBoardSkamper_Ranks[work->playerNo] == 0) {
                    skateBoardSkamper_Ranks[work->playerNo] = skateBoardSkamper_FallRank--;
                }
                MgPlayerMotionSet(obj, 0x10);
                CharFXPlayPlayer(0x45F, work->playerNo);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
                Hu3DModelAttrChange(obj->model[9], 4, 4);
                omVibrate(work->playerNo, 10, 0, 10);
            } else {
                MgPlayerMotionSet(obj, 0x15);
                MgPlayerSePlay2((unkGlobalStruct_00 *) work, 4);
            }
        } else if (MgFloorPushZ > 0.0f) {
            if (y > 350.0f) {
                MgPlayerMotionSet(obj, 0x1F);
                work->speed = MgSpeedRun;
                work->velY = -MgJumpSpeed * 0.8;
            }
        }
        shadowY = y;
    } else if (motionState & 6) {
        MgStickSmooth(obj, stickX, stickY);
        if (work->floorNo == 1 && mgPlayStat == 1) {
            work->speed += 1.0f;
        }
        if (btnTrg & 0x4000) {
            work->speed += skateBoardSkamper_PushSpeed[skateBoardSkamper_RankGet(work->playerNo)];
            if (MgPlayerMotionSet(obj, 1) == 1) {
                HuAudFXPlayPlayerChecked(GwPlayer[work->playerNo].character + 0x274, work->playerNo);
            }
        } else if (work->speed > 5.0f) {
            work->speed = work->speed * skateBoardSkamper_SpeedLoss[skateBoardSkamper_RankGet(work->playerNo)] + work->speed;
        } else {
            work->speed += -0.5f;
        }
        if (work->speed > MgSpeedMax) {
            work->speed = MgSpeedMax;
        }
        if (work->speed < MgSpeedStop) {
            work->speed = MgSpeedStop;
        }
        skateBoardSkamper_JumpTilts[work->playerNo] = 0.0f;
        value = skateBoardSkamper_PlayerFloorStandCheck(obj, work->angle, x, y, z);
        if (value != 65536.0f) {
            y = value;
            if ((MgPlayerStateGet((s32) obj) & 0xC00) == 0 && work->floorNo != 1 && (btnTrg & 0x8000)) {
                MgPlayerMotionForce(obj, 6);
                work->velY = -MgJumpSpeed;
                MgPlayerSePlay2((unkGlobalStruct_00 *) work, 3);
            }
        }
        shadowY = y;
    } else if (motionState & 0x20000) {
        work->speed = MgSpeedStop;
        fall = work->velY;
        if (fall > MgFallTimeMax) {
            fall = MgFallTimeMax;
        }
        y += fall * fall * (work->velY >= 0.0f ? -35.0f : 35.0f);
        work->velY = MgGravity / 2.0f + work->velY;
        if (work->speed != 0.0f) {
            work->speed = MgSpeedStop;
        }
        if (y < 0.0f) {
            work->velY = -MgJumpSpeed;
        }
        if (z - 2000.0f > skateBoardSkamper_CameraZ || fabs(x) > 2000.0) {
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            obj->func_ptr = NULL;
        }
        if (work->playerNo & 1) {
            x += 8.0f;
        } else {
            x -= 8.0f;
        }
        shadowY = y;
    } else if (motionState & 0x1000) {
        work->speed = -work->speed * 0.15f + work->speed;
        if (work->speed < MgSpeedStop) {
            work->speed = MgSpeedStop;
        }
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        y = 320.0f;
        shadowY = 300.0f;
    }
    value = work->speed;
    if (work->stateFlags & 6) {
        value *= 0.6f;
    }
    z += cosdf(work->angle) * value + MgFloorPushZ;
    if (z < skateBoardSkamper_CameraZ - 300.0f && z > -8100.0f) {
        z = skateBoardSkamper_CameraZ - 300.0f;
    }
    if (z < -9600.0f) {
        if (skateBoardSkamper_GoalCount == 0) {
            skateBoardSkamper_Winner = work->playerNo;
        }
        if (skateBoardSkamper_Ranks[work->playerNo] == 0) {
            skateBoardSkamper_Ranks[work->playerNo] = skateBoardSkamper_GoalCount++;
        }
    }
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx[0], 0.0f, work->angle, 0.0f);
    MgObjTransSet((s32) obj, x, y, z);
    Hu3DModelPosSet(obj->model[9], obj->trans.x, shadowY, obj->trans.z);
    Hu3DModelRotSet(obj->model[9], rotX, obj->rot.y, obj->rot.z);
    HuMtxRotXYZF(HmfModelData[obj->model[9]].mtx[0], 0.0f, work->angle, 0.0f);
    MgPlayerMotionUpdate(obj);
    work->cameraYaw = CRot.y;
}

// Computer: jumps over hurdles and to the coin, else pushes. A stronger player does so more often.
void skateBoardSkamper_ComMain(omObjData *self) {
    PlayerWork *work;
    omObjData *obj;
    u8 *floorWork;
    f32 dist;
    s32 i;
    u32 limit;
    u8 padNo;
    u8 random;

    work = self->data;
    padNo = work->padNo;
    ContBtnTrg[padNo] &= 0x3FFF;
    random = rand8();
    switch (GwPlayer[work->playerNo].cpu_difficulty) {
    case 0:
        if (self->trans.z < -8100.0f) {
            limit = 0xD8;
        } else {
            limit = 0xB8;
        }
        break;
    case 1:
        limit = 0xB8;
        break;
    case 2:
        limit = 0x90;
        break;
    default:
        limit = 0x60;
        break;
    }
    if (work->velY == 1000.0f) {
        for (i = 0; i < MgFloorObjNum; i++) {
            obj = MgFloorObjs[i];
            floorWork = obj->data;
            dist = self->trans.z - obj->trans.z;
            if ((floorWork[5] == 3) || (floorWork[5] == 4) || (floorWork[5] == 5)) {
                if ((dist < 250.0f) & (dist > 0.0f)) {
                    if (random > limit) {
                        ContBtnTrg[padNo] |= 0x8000;
                    }
                }
            }
        }
        dist = self->trans.z - MgObjs[work->playerNo]->trans.z;
        if ((dist < 250.0f) & (dist > 0.0f)) {
            if (random > limit) {
                ContBtnTrg[padNo] |= 0x8000;
            } else {
                return;
            }
        }
        if (random > limit) {
            ContBtnTrg[padNo] |= 0x4000;
        }
    }
}
