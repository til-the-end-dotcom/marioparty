// Bobsled Run, a minigame of two against two: two sleds with a driver and a partner race down a slope, each in its own half of the screen.
// Before the line the team presses A to push the sled; then both sticks together steer it. A sled can fall off the course. The winners get 10 coins
// each, and the losers pay up to 10.
// Mario Party 2 has it as ovl_19_BobsledRun, with another course.
#include "BobsledRun.h"

s8 bobsledRun_WinnerNo = -1; // -1: none yet
s8 bobsledRun_LoserNo = -1; // sled that fell; -1: none, -2: both, -3: the time is over
f32 bobsledRun_CameraRotX = 350.0f;

Sled bobsledRun_Sleds[] = {
    {
        0.0f, { 63, 128, 0, 0 }, { 0 }, -60.0f, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, 255, 255 }, -1, 0, 0,
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 0, 0, 0,
    },
    {
        0.0f, { 63, 128, 0, 0 }, { 0 }, -60.0f, 0, 0, { 0 }, 0, 0, { 0, 0, 0, 0, 0, 0, 255, 255 }, -1, 0, 0,
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 0, 0, 0,
    },
};

f32 bobsledRun_TopPush1 = 0.0f; // largest push of a wall, never used
f32 bobsledRun_TopPush2 = 0.0f;
f32 bobsledRun_CameraRoll[2] = { 0 };
s32 bobsledRun_IsDarkShown = 0; // one half of the screen is dark because its sled fell
s16 bobsledRun_Time = 0; // 60 for each second
s32 bobsledRun_SnowSound1 = -1;
s32 bobsledRun_SnowSound2 = -1;
f32 bobsledRun_LayerStart[] = { 0.0f, 0.0f, 0.0f, 0.25f, 0.67f, 0.8f }; // from where each part of the course is shown
f32 bobsledRun_LayerEnd[] = { 1.7f, 0.05f, 0.3f, 0.72f, 1.2f, 1.2f };
TunnelRange1 bobsledRun_Tunnel1 = { -870.0f, -3520.0f }; // height of the course at its ends
TunnelRange2 bobsledRun_Tunnel2 = { -5340.0f, -6380.0f };
u32 bobsledRun_IntroTimer = 0;
s32 bobsledRun_RaceTimer = 1860; // counted down, never used
s32 bobsledRun_ResultTimer = 0;
s32 bobsledRun_ExitTimer = 0;
s32 bobsledRun_WinnerTimer = 0;
s32 bobsledRun_Result = 0; // 0: a new record, 1: a winner, 2: no winner
s32 bobsledRun_IsMusicStarted = 0;

Vec bobsledRun_ComPoints0[] = { // way of a computer player that is ahead
    { 2998.0f, 9172.0f, 7394.0f },
    { 3567.0f, 8770.0f, 9656.0f },
    { 5815.0f, 8261.0f, 10914.0f },
    { 8110.0f, 7748.0f, 9750.0f },
    { 8736.0f, 7300.0f, 6364.0f },
    { 8560.0f, 6316.0f, -4123.0f },
    { 7028.0f, 5965.0f, -6312.0f },
    { 3444.0f, 5131.0f, -6894.0f },
    { 1036.0f, 4604.0f, -6808.0f },
    { -1706.0f, 3628.0f, -6533.0f },
    { -2450.0f, 3550.0f, -6300.0f },
    { -3523.0f, 3160.0f, -5406.0f },
    { -3638.0f, 2551.0f, -1897.0f },
    { 302.0f, 1799.0f, 2747.0f },
    { 1623.0f, 1450.0f, 4691.0f },
    { 2232.0f, 1250.0f, 6670.0f },
    { 1770.0f, 995.0f, 8561.0f },
    { 167.0f, 630.0f, 9419.0f },
    { -2156.0f, 140.0f, 8776.0f },
    { -3056.0f, -579.0f, 4934.0f },
    { -3267.0f, -3253.0f, -7520.0f },
    { -4269.0f, -3561.0f, -10094.0f },
    { -6475.0f, -3808.0f, -11557.0f },
    { -10880.0f, -4270.0f, -9834.0f },
    { -11353.0f, -4618.0f, -6280.0f },
    { -8742.0f, -4991.0f, -3400.0f },
    { -3732.0f, -5453.0f, -3056.0f },
    { -470.0f, -6259.0f, -3324.0f },
    { 2305.0f, -7015.0f, -4155.0f },
    { 3951.0f, -7451.0f, -4570.0f },
    { 5794.0f, -8053.0f, -5356.0f },
    { 11056.0f, -9561.0f, -4652.0f },
    { 11660.0f, -10310.0f, -2312.0f },
    { 10522.0f, -10720.0f, -531.0f },
    { 8569.0f, -11090.0f, 184.0f },
    { 1148.0f, -12419.0f, 299.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};

Vec bobsledRun_ComPoints1[] = { // way of a computer player that is behind
    { 3200.0f, 9096.0f, 7880.0f },
    { 4470.0f, 8560.0f, 10362.0f },
    { 6695.0f, 8100.0f, 10960.0f },
    { 8432.0f, 7650.0f, 9334.0f },
    { 8736.0f, 7300.0f, 6364.0f },
    { 8710.0f, 6420.0f, -3010.0f },
    { 8052.0f, 6232.0f, -4750.0f },
    { 7480.0f, 6053.0f, -5985.0f },
    { 5511.0f, 5592.0f, -6792.0f },
    { 428.0f, 4471.0f, -6926.0f },
    { -1706.0f, 3628.0f, -6533.0f },
    { -3210.0f, 3245.0f, -5685.0f },
    { -3777.0f, 3000.0f, -4300.0f },
    { -4126.0f, 2810.0f, -2782.0f },
    { -2114.0f, 2286.0f, 174.0f },
    { 416.0f, 1712.0f, 3383.0f },
    { 1791.0f, 1390.0f, 5313.0f },
    { 2045.0f, 1110.0f, 7950.0f },
    { -505.0f, 490.0f, 9365.0f },
    { -3120.0f, -250.0f, 6846.0f },
    { -3103.0f, -1132.0f, 2410.0f },
    { -3714.0f, -3428.0f, -8820.0f },
    { -4740.0f, -3605.0f, -10332.0f },
    { -5997.0f, -3748.0f, -11110.0f },
    { -9772.0f, -4135.0f, -10715.0f },
    { -11236.0f, -4384.0f, -8677.0f },
    { -10991.0f, -4680.0f, -5728.0f },
    { -7606.0f, -5091.0f, -3323.0f },
    { -3220.0f, -5500.0f, -3310.0f },
    { -470.0f, -6259.0f, -3324.0f },
    { 2305.0f, -7015.0f, -4155.0f },
    { 8786.0f, -8800.0f, -5688.0f },
    { 10801.0f, -9510.0f, -4660.0f },
    { 11480.0f, -10362.0f, -2100.0f },
    { 11078.0f, -10570.0f, -1073.0f },
    { 9150.0f, -11000.0f, 95.0f },
    { 1050.0f, -12431.0f, 270.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};

Vec bobsledRun_ComBrake0[] = { // where to brake: highest and lowest y, largest speed
    { 9200.0f, 8000.0f, 0.85f },
    { 6500.0f, 5800.0f, 0.8f },
    { 3800.0f, 2800.0f, 0.75f },
    { 1300.0f, 0.0f, 0.7f },
    { -8200.0f, -10200.0f, 0.6f },
    { -12500.0f, -13000.0f, 0.0f },
};

Vec bobsledRun_ComBrake1[] = {
    { 9000.0f, 8000.0f, 0.85f },
    { 6500.0f, 5800.0f, 0.98f },
    { 3500.0f, 2900.0f, 0.75f },
    { 1300.0f, 400.0f, 0.7f },
    { -8200.0f, -9700.0f, 0.6f },
    { -12500.0f, -13000.0f, 0.0f },
};

// Starts the minigame.
void bobsledRun_OvlEntry(void) {
    omObjData* Obj;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 64);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();
    MgPlayStatInitSet();
    omCameraInit(2);
    omCameraViewAddMulti(2);
    Hu3DBackClearSet(1);
    Hu3DBGColorSet(0, 0, 50);
    ScissorSet(0, 0.0f, 8.0f, 320.0f, 112.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 240.0f, 511.0f);
    Hu3DCamSetPerspective(0, 90.0f, 20.0f, 12000.0f);
    ScissorSet(1, 0.0f, 128.0f, 320.0f, 232.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 720.0f, 511.0f);
    Hu3DCamSetPerspective(1, 90.0f, 20.0f, 12000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgPhysicsInit();
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 5, 0, -1, &bobsledRun_StageInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, &bobsledRun_Course0Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, &bobsledRun_Course1Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, &bobsledRun_Course2Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, &bobsledRun_Course3Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, &bobsledRun_Course4Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, &bobsledRun_BoostInit);

    bobsledRun_TeamInit();
    bobsledRun_RecordAnimLoad();
    bobsledRun_TimerAnimLoad();
    bobsledRun_RecordSprCreate(0xF6, 0x18);
    bobsledRun_TimerSprCreate(0xF6, 0x24);
    bobsledRun_TimerDigitsSet(1, GWMgRecordGet(0));
    bobsledRun_TimerDigitsSet(0, bobsledRun_Time);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 10, 60, -1, &bobsledRun_Driver0Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 10, 60, -1, &bobsledRun_Driver1Init);
    omAddObj(2, 10, 60, -1, &bobsledRun_Partner0Init);
    omAddObj(2, 10, 60, -1, &bobsledRun_Partner1Init);
    Obj = omAddObj(0x7FDA, 0, 0, -1, &bobsledRun_CameraMain);
    Obj->work[0] = 2;
    omSetStatBit(Obj, 0xA0);
    MgAccelDiv = 10.0f;
    MgGravity = 0.06f;
    MgAirStickDiv = 5.0f;
    MgSpeedMax = 80.0f;
    Hu3DFogSet(990, 1000, 0, 0, 50);
    Hu3DClipRatioSet(4);
    GMesPreload("\x82\x71\x82\x64\x82\x60\x82\x63\x82\x78\x82\x66\x82\x6E\x82\x76\x82\x6B\x81\x49", 1); // "ＲＥＡＤＹＧＯＷＬ！"
    HmfLightColorSet(0, 128, 128, 176);
    HmfLightColorSet(1, 128, 128, 200);
    HuAudSeqVolSet(0x7F);
    HuAudFXVolSetAll(0x7F);
}

// Slows a sled down that hits a wall.
void bobsledRun_WallHit(omObjData *obj) {
    MgPlayerData *work = obj->data;
    f32 limit = work->radius * 0.8f;
    f32 push = kmc_sqrtf(MgFloorPushX * MgFloorPushX + MgFloorPushZ * MgFloorPushZ);
    f32 angle;

    if (push > limit || fabs(MgFloorPushX) > limit || fabs(MgFloorPushZ) > limit) {
        angle = work->angle;
        work->speed = MgSpeedMax / 5.0f;
        omVibrate(bobsledRun_Sleds[work->playerNo].player, 2, 2, 20);
        omVibrate(bobsledRun_Sleds[work->playerNo].partner, 2, 2, 20);
        MgFloorPushX = -sindf(angle) * work->speed;
        MgFloorPushZ = -cosdf(angle) * work->speed;
    }
    if (work->playerNo == 0) {
        if (push > bobsledRun_TopPush1) {
            bobsledRun_TopPush1 = push;
        }
    } else if (push > bobsledRun_TopPush2) {
        bobsledRun_TopPush2 = push;
    }
}

// Returns the part of the course under a sled.
void* bobsledRun_CourseGet(Object* work) {
    unkGlobalStruct_02* course;
    s32 i;

    if (work->unk_53 >= 0) {
        for (i = 0; i < MgFloorObjNum; i++) {
            course = MgFloorObjs[i]->data;
            if (work->unk_53 == course->unk_05) {
                return course;
            }
        }
    }
    return NULL;
}

// Leaves the minigame after the fade.
void bobsledRun_ExitAfterFade(void) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}

// Lets two sleds that touch push each other.
void bobsledRun_SledPush(MgPlayerData *work, f32 x, f32 z, f32 otherX, f32 otherZ) {
    f32 dx = x - otherX;
    f32 dz = z - otherZ;
    f32 distance = kmc_sqrtf(dx * dx + dz * dz);
    f32 angle = work->angle;

    angle = MgDirDot(dx, dz, sindf(angle), cosdf(angle));
    if (distance != 0.0f) {
        if (distance < work->speed * 0.4f) {
            distance *= 0.05f;
        } else if (distance < work->speed * 0.8f) {
            distance *= 0.1f;
        } else {
            distance *= 0.02f;
        }
        work->speed += distance * angle;
    }
}

// The phases of the game: start, race, end, exit. Also moves the marks on the little map.
void bobsledRun_GameMain(omObjData *gameObj) {
    SledGameWork *work;
    s32 winNo;
    omObjData **obj;
    s16 state0;
    s16 state1;
    s32 coins;
    s32 loseNo;
    f32 mapX0;
    f32 mapX1;

    if (omPauseChk() + omAllPauseF == 0) {
        MgPlayStatUpdate();
        if (mgPlayStat == 1) {
            bobsledRun_Time += 2;
        }
        switch (mgPlayStat) {
        case 0:
            if (bobsledRun_IntroTimer == 5) {
                SetFadeInTypeAndTime(0, 0x10);
            }
            if (bobsledRun_IntroTimer >= 6) {
                if (WipeStatGet() != 0) {
                    return;
                }
                if (bobsledRun_IsMusicStarted == 0) {
                    PlayMusic(0x23);
                    bobsledRun_IsMusicStarted++;
                }
                if (bobsledRun_IntroTimer == 30) {
                    GMesCreate(0xD);
                }
                if (bobsledRun_IntroTimer > 80) {
                    MgPlayStatGameSet();
                }
            }
            bobsledRun_IntroTimer++;
            break;
        case 1:
            state0 = bobsledRun_Sleds[0].state;
            state1 = bobsledRun_Sleds[1].state;
            if (bobsledRun_Time > 18000) {
                bobsledRun_LoserNo = -3;
                MgPlayStatFinishSet();
            } else if (bobsledRun_WinnerNo == -1 && bobsledRun_LoserNo != -2) {
                if ((state0 == 2) | (state1 == 2)) {
                    if ((state0 == 2) & (state1 == 2)) {
                        if (MgPlayerObjs[0]->trans.x < MgPlayerObjs[1]->trans.x) {
                            winNo = 0;
                            work = MgPlayerObjs[winNo]->data;
                            work->speed = MgSpeedMax;
                            bobsledRun_WinnerNo = work->playerNo;
                            work = MgPlayerObjs[winNo + 1]->data;
                            work->speed = MgSpeedMax * 0.8f;
                        } else {
                            obj = &MgPlayerObjs[1];
                            work = (*obj--)->data;
                            work->speed = MgSpeedMax;
                            bobsledRun_WinnerNo = work->playerNo;
                            work = (*obj)->data;
                            work->speed = MgSpeedMax * 0.8f;
                        }
                    } else if (state0 == 2) {
                        work = MgPlayerObjs[0]->data;
                        work->speed = MgSpeedMax;
                        bobsledRun_WinnerNo = work->playerNo;
                    } else if (state1 == 2) {
                        work = MgPlayerObjs[1]->data;
                        work->speed = MgSpeedMax;
                        bobsledRun_WinnerNo = work->playerNo;
                    }
                    MgPlayStatFinishSet();
                }
                if (_CheckFlag(FLAG_ISLAND) != 0 && bobsledRun_Sleds[0].state == 3) {
                    bobsledRun_WinnerNo = ((SledGameWork *) MgPlayerObjs[1]->data)->playerNo;
                    MgPlayStatFinishSet();
                }
            } else {
                MgPlayStatFinishSet();
            }
            bobsledRun_RaceTimer -= 2;
            break;
        case 2:
            if (bobsledRun_ResultTimer == 0) {
                HuAudSeqFadeOut(0x28);
                if (bobsledRun_SnowSound1 != -1) {
                    HuAudFXStop(bobsledRun_SnowSound1);
                }
                if (bobsledRun_SnowSound2 != -1) {
                    HuAudFXStop(bobsledRun_SnowSound2);
                }
                if (bobsledRun_Sleds[0].seNo != -1) {
                    HuAudFXStop(bobsledRun_Sleds[0].seNo);
                }
                if (bobsledRun_Sleds[1].seNo != -1) {
                    HuAudFXStop(bobsledRun_Sleds[1].seNo);
                }
                if (_CheckFlag(FLAG_ISLAND) != 0) {
                    GMesCreate(2);
                } else if (bobsledRun_LoserNo == -2) {
                    GMesCreate(0x11);
                } else if (bobsledRun_LoserNo == -3) {
                    GMesCreate(0x10);
                } else {
                    GMesCreate(0x12);
                }
            }
            if (bobsledRun_WinnerTimer == 0) {
                if (GMesStatAllGet() == 0 || (GMesStatAllGet() & 2)) {
                    if (bobsledRun_LoserNo >= -1) {
                        GwPlayer[bobsledRun_Sleds[bobsledRun_WinnerNo].player].coins_mg += 10;
                        GwPlayer[bobsledRun_Sleds[bobsledRun_WinnerNo].partner].coins_mg += 10;
                        loseNo = bobsledRun_WinnerNo == 0;
                        coins = GwPlayer[bobsledRun_Sleds[loseNo].player].coins;
                        if (coins > 10) {
                            coins = 10;
                        }
                        GwPlayer[bobsledRun_Sleds[loseNo].player].coins_mg -= coins;
                        coins = GwPlayer[bobsledRun_Sleds[loseNo].partner].coins;
                        if (coins > 10) {
                            coins = 10;
                        }
                        GwPlayer[bobsledRun_Sleds[loseNo].partner].coins_mg -= coins;
                        if (GWMgRecordGet(0) > bobsledRun_Time && (!(GwPlayer[bobsledRun_Sleds[bobsledRun_WinnerNo].player].flags & 1) || !(GwPlayer[bobsledRun_Sleds[bobsledRun_WinnerNo].partner].flags & 1))) {
                            if (_CheckFlag(FLAG_ISLAND) != 0) {
                                if (bobsledRun_Sleds[0].state != 3) {
                                    GWMgRecordSet(0, (u16) bobsledRun_Time);
                                }
                            } else {
                                GWMgRecordSet(0, (u16) bobsledRun_Time);
                                PlayMusic(0x37);
                            }
                        } else {
                            if (_CheckFlag(FLAG_ISLAND) == 0) {
                                PlayMusic(0x36);
                            }
                            bobsledRun_Result = 1;
                        }
                    } else {
                        if (_CheckFlag(FLAG_ISLAND) == 0) {
                            PlayMusic(0x35);
                        }
                        bobsledRun_Result = 2;
                    }
                    bobsledRun_WinnerTimer++;
                }
            } else {
                switch (bobsledRun_Result) {
                case 0:
                    if (bobsledRun_WinnerTimer == 30) {
                        if (_CheckFlag(FLAG_ISLAND) == 0 || bobsledRun_Sleds[0].state != 3) {
                            GMesCreate(0xC);
                        }
                    }
                    if (bobsledRun_WinnerTimer == 120) {
                        MgPlayStatExitSet();
                    }
                    break;
                case 1:
                    if (bobsledRun_WinnerTimer == 105) {
                        MgPlayStatExitSet();
                    }
                    break;
                case 2:
                    if (bobsledRun_WinnerTimer == 90) {
                        MgPlayStatExitSet();
                    }
                    break;
                }
                bobsledRun_WinnerTimer++;
            }
            bobsledRun_ResultTimer += 2;
            break;
        case 3:
            if (GMesWait() != 1) {
                InitFadeOut(0, 0x14);
                gameObj->func_ptr = bobsledRun_ExitAfterFade;
            }
            bobsledRun_ExitTimer += 2;
            break;
        }
    }
    mapX0 = bobsledRun_Sleds[0].progress * 262.0f + 20.0f;
    mapX1 = bobsledRun_Sleds[1].progress * 262.0f + 20.0f;
    SetBasicSpritePos(bobsledRun_MapSledSprite1, mapX0 - 2.0f, 0x68);
    SetBasicSpritePos(bobsledRun_MapSledSprite2, mapX1 - 2.0f, 0x6C);
    SetBasicSpritePos(bobsledRun_Sleds[0].sprite, mapX0 + 12.0f, 0x5A);
    SetBasicSpritePos(bobsledRun_Sleds[1].sprite, mapX1 + 12.0f, 0x5E);
    SetBasicSpritePos(bobsledRun_Sleds[0].partnerSprite, mapX0 + 2.0f, 0x5A);
    SetBasicSpritePos(bobsledRun_Sleds[1].partnerSprite, mapX1 + 2.0f, 0x5E);
    if (bobsledRun_Sleds[0].progress > bobsledRun_Sleds[1].progress) {
        bobsledRun_Sleds[0].isAhead = 1;
        bobsledRun_Sleds[1].isAhead = 0;
    } else {
        bobsledRun_Sleds[0].isAhead = 0;
        bobsledRun_Sleds[1].isAhead = 1;
    }
    bobsledRun_TimerDigitsSet(0, bobsledRun_Time);
    bobsledRun_CourseLayerSet();
    if (omSysExitReq == 1) {
        omOvlReturnEx(1);
        HuAudSeqFadeOut(0x28);
        HuAudFXStopAll();
    }
}

// Runs a sled during the race: steering, speed, falling, and its camera.
void bobsledRun_SledMain(omObjData *obj) {
    s16 stickX;
    s16 stickY;
    MgPlayerData *work;
    CourseWork *hit;
    f32 x;
    f32 y;
    f32 z;
    f32 accel;
    f32 fall;
    f32 turn;
    f32 yaw;
    f32 dist;
    f32 height;
    f32 time;
    f32 fallSpeed;
    u32 stick;
    s32 motion;
    s32 level;
    u16 model;
    u16 button;
    s16 oldFloor;
    s16 steer;
    s16 push;
    s8 port;
    s8 partnerPort;

    accel = 0.0f;
    work = obj->data;
    x = obj->trans.x;
    y = obj->trans.y;
    z = obj->trans.z;
    dist = 0.0f;
    MgPlayerPosSave(obj);
    model = obj->model[0];
    MgFloorPushZ = 0.0f;
    MgFloorPushX = 0.0f;
    mgBlinkHoldCnt = 0;
    stickX = stickY = 0;
    port = bobsledRun_Sleds[work->playerNo].playerPort;
    partnerPort = bobsledRun_Sleds[work->playerNo].partnerPort;
    oldFloor = work->floorNo;
    turn = 0.0f;
    if (mgPlayStat == 1 && !(work->stateFlags & 1)) {
        stickX = (ContStkX[port] + ContStkX[partnerPort]) / 2;
        stickY = (ContStkY[port] + ContStkY[partnerPort]) / 2;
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
        MgStickClamp(&stickX, &stickY);
        if (!(work->stateFlags & 6)) {
            button = ContBtnTrg[port] | ContBtnTrg[partnerPort];
        } else {
            button = 0;
        }
    } else {
        stickX = stickY = 0;
        button = 0;
    }
    bobsledRun_SpeedLimit(work);
    fallSpeed = work->velY;
    if (fallSpeed != 1000.0f) {
        fall = fallSpeed;
        if (fall > MgFallTimeMax) {
            fall = MgFallTimeMax;
        }
        fallSpeed = fall * fall;
        fall = fallSpeed * (work->velY >= 0.0f ? -35.0f : 35.0f);
        height = y + fall;
        if (!(work->stateFlags & 0x80)) {
            work->velY += MgGravity;
            if (work->speed > MgSpeedMax * 0.6f) {
                work->speed += -1.6f;
            }
        } else {
            work->velY += 2.0f * MgGravity;
        }
        if (abs(stickX) > 8) {
            if (work->speed < MgSpeedMax / 3.0f) {
                turn = -(f32) stickX / 20.0f;
            } else if (work->speed < MgSpeedMax / 2.0f) {
                turn = -(f32) stickX / 30.0f;
            } else {
                turn = -(f32) stickX / 40.0f;
            }
        }
        work->angle += turn;
        dist = work->speed;
        dist *= dist;
        turn = kmc_sqrtf(dist);
        dist = turn / kmc_sqrtf(dist + fall * fall);
        if (dist != 0.0f) {
            work->airSpeedScale = dist * 0.9f;
        }
        y = bobsledRun_SledFloorFallCheck(obj, x, height, z, y);
        bobsledRun_SnowSet(obj, 0, 24.0f, work->angle, x, y, z);
        if (work->velY == 1000.0f) {
            if (!(work->stateFlags & 0x80)) {
                work->velY = -MgJumpSpeed * 0.5f;
                work->stateFlags |= 0x80;
            } else {
                work->stateFlags &= ~0x80;
                MgPlayerMotionSet(obj, 0);
            }
            bobsledRun_Sleds[work->playerNo].fallTimer = 0;
            PlaySound(0x29C);
            omVibrate(bobsledRun_Sleds[work->playerNo].player, 20, 0, 20);
            omVibrate(bobsledRun_Sleds[work->playerNo].partner, 20, 0, 20);
            *(s16 *) &work->soundState = 0;
        } else {
            bobsledRun_Sleds[work->playerNo].fallTimer++;
            *(s16 *) &work->soundState = 0;
        }
    } else {
        work->airSpeedScale = 1.0f;
        motion = MgPlayerStateGet(obj);
        bobsledRun_Sleds[work->playerNo].mode = 0;
        if (motion & 0x20) {
            bobsledRun_Sleds[work->playerNo].mode = 2;
            time = Hu3DMotionShiftTimeGet(model);
            if (time == -1.0f) {
                time = Hu3DMotionTimeGet(model);
            }
            if (time > 44.0f) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                obj->model[0] = bobsledRun_Sleds[work->playerNo].rideModel;
                MgPlayerMotionSwap(obj, 0x23, 0);
                MgPlayerMotionSet(obj, 0);
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                bobsledRun_Sleds[work->playerNo].mode = 3;
                HuAudFXPlayPlayerChecked(0x2A1, work->playerNo);
            }
        }
        stick = MgStickSmooth(obj, stickX, stickY);
        steer = stick >> 16;
        push = stick;
        if (bobsledRun_SledDirs[work->playerNo].y >= 0.0f) {
            if (bobsledRun_Sleds[work->playerNo].boostTimer != 0) {
                work->speed += bobsledRun_SledDirs[work->playerNo].y * 4.0f;
            } else {
                work->speed += bobsledRun_SledDirs[work->playerNo].y;
            }
        } else {
            work->speed += bobsledRun_SledDirs[work->playerNo].y * 4.0f;
        }
        if (bobsledRun_Sleds[work->playerNo].state == 0) {
            if (button & 0x8000) {
                accel = 1.0f;
                if (MgPlayerMotionSet(obj, 1) == 1) {
                    MgPlayerSePlay(work, 1);
                }
                bobsledRun_Sleds[work->playerNo].mode = 1;
            }
        } else {
            if (push > 8) {
                accel = push / 60.0f;
            } else if (push < -8) {
                accel = push / 48.0f;
            }
            if (bobsledRun_Sleds[work->playerNo].mode == 0) {
                bobsledRun_Sleds[work->playerNo].mode = 4;
            }
        }
        hit = bobsledRun_CourseGet(work);
        if (hit != NULL) {
            accel -= hit->slowdown;
        }
        work->speed += accel;
        if (work->speed > MgSpeedMax) {
            work->speed = MgSpeedMax;
        }
        if (work->speed < 0.0f) {
            work->speed = 0.0f;
        }
        if (bobsledRun_Sleds[work->playerNo].state != 0 && bobsledRun_Sleds[work->playerNo].progress >= 0.005f) {
            if (work->speed < MgSpeedMax / 3.0f) {
                turn = -(f32) steer / 15.0f;
            } else if (work->speed < MgSpeedMax / 2.0f) {
                turn = -(f32) steer / 20.0f;
            } else {
                turn = -(f32) steer / 30.0f;
            }
            if (bobsledRun_Sleds[work->playerNo].state == 1 && bobsledRun_WinnerNo == -1 && work->speed != 0.0f && mgPlayStat == 1) {
                if (bobsledRun_Sleds[work->playerNo].seNo == -1) {
                    bobsledRun_Sleds[work->playerNo].seNo = PlaySound(work->playerNo + 0x2A4);
                }
                HuAudFXPitchSet(bobsledRun_Sleds[work->playerNo].seNo, work->speed * 6.0f);
            }
        }
        bobsledRun_SledTurn(obj, (Vec *) &work->slopeX, turn);
        height = bobsledRun_SledFloorStandCheck(obj, work->angle, x, y, z);
        if (height != 65536.0f) {
            y = height;
            bobsledRun_SnowSet(obj, steer < 0 ? -steer : steer, 24.0f, work->angle, x, height, z);
            if (oldFloor != work->floorNo && oldFloor == 1) {
                MgPlayerMotionForce(obj, 6);
                bobsledRun_Sleds[work->playerNo].mode = 2;
                MgPlayerSePlay2(work, 3);
            }
        } else {
            work->stateFlags &= ~0x80;
            HuAudFXStop(bobsledRun_Sleds[work->playerNo].seNo);
            bobsledRun_Sleds[work->playerNo].seNo = -1;
        }
    }
    dist = work->speed;
    if (work->velY != 1000.0f) {
        dist *= work->airSpeedScale;
    }
    x += sindf(work->angle) * dist + MgFloorPushX;
    z += cosdf(work->angle) * dist + MgFloorPushZ;
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx[0], 0.0f, work->angle, 0.0f);
    HuMtxRotXYZF(HmfModelData[obj->model[4]].mtx[0], 0.0f, work->angle, 0.0f);
    Hu3DModelRotSet(obj->model[4], obj->rot.x, obj->rot.y, obj->rot.z);
    if (work->speed == MgSpeedStop || work->velY != 1000.0f) {
        bobsledRun_SledDirs[work->playerNo].x = bobsledRun_SledDirs[work->playerNo].y = bobsledRun_SledDirs[work->playerNo].z = 0.0f;
    } else {
        bobsledRun_SledDirs[work->playerNo].x = obj->trans.x - x;
        bobsledRun_SledDirs[work->playerNo].y = obj->trans.y - y;
        bobsledRun_SledDirs[work->playerNo].z = obj->trans.z - z;
        HuVecNormalizeCheck(&bobsledRun_SledDirs[work->playerNo]);
    }
    MgObjTransSet(obj, x, y, z);
    Hu3DModelPosSet(obj->model[4], x, y, z);
    dist = kmc_sqrtf(MgFloorPushX * MgFloorPushX + MgFloorPushZ * MgFloorPushZ);
    if (dist != 0.0f) {
        if (dist < work->speed * 0.4f) {
            work->speed += -dist * 0.1f;
            level = 0;
        } else if (dist < work->speed * 0.8f) {
            level = 1;
            work->speed += -dist * 0.15f;
        } else {
            work->speed += -dist * 0.2f;
            level = 2;
        }
        if (mgPlayStat == 1 && bobsledRun_Sleds[work->playerNo].bumpTimer == 0) {
            PlaySound(0x29E);
            switch (level) {
            case 0:
                omVibrate(bobsledRun_Sleds[work->playerNo].player, 5, 0, 5);
                omVibrate(bobsledRun_Sleds[work->playerNo].partner, 5, 0, 5);
            case 1:
                omVibrate(bobsledRun_Sleds[work->playerNo].player, 2, 3, 10);
                omVibrate(bobsledRun_Sleds[work->playerNo].partner, 2, 3, 10);
            default:
                omVibrate(bobsledRun_Sleds[work->playerNo].player, 10, 0, 10);
                omVibrate(bobsledRun_Sleds[work->playerNo].partner, 10, 0, 10);
                break;
            }
        }
        bobsledRun_Sleds[work->playerNo].bumpTimer++;
        if (bobsledRun_Sleds[work->playerNo].bumpTimer > 10) {
            bobsledRun_Sleds[work->playerNo].bumpTimer = 0;
        }
    } else {
        bobsledRun_Sleds[work->playerNo].bumpTimer = 0;
    }
    if (work->playerNo == 0) {
        if (dist > bobsledRun_TopPush1) {
            bobsledRun_TopPush1 = dist;
        }
    } else {
        if (dist > bobsledRun_TopPush2) {
            bobsledRun_TopPush2 = dist;
        }
    }
    turn = (bobsledRun_StickSmooth(obj) >> 16) / 60.0f * 15.0f * (work->speed / (MgSpeedMax * 0.7));
    yaw = bobsledRun_TurnAverage(work->playerNo, turn);
    if (bobsledRun_Sleds[work->playerNo].fallTimer < 30) {
        CRotM[work->playerNo].y = yaw + work->angle + 180.0f;
        bobsledRun_CameraRoll[work->playerNo] = yaw * work->speed * -0.003f;
        fall = 200.0f - work->speed;
        dist = 2.0f * work->speed - bobsledRun_Sleds[work->playerNo].turn;
        CenterM[work->playerNo].x = obj->trans.x - sindf(yaw + work->angle) * dist;
        CenterM[work->playerNo].y = fall + obj->trans.y + 2.0f * bobsledRun_Sleds[work->playerNo].turn;
        CenterM[work->playerNo].z = obj->trans.z - cosdf(yaw + work->angle) * dist;
        CZoomM[work->playerNo] = work->speed + 300.0f;
        if (bobsledRun_Sleds[work->playerNo].turn != 0.0f) {
            CRotM[work->playerNo].y += bobsledRun_Sleds[work->playerNo].turn;
            if (bobsledRun_Sleds[work->playerNo].state != 0) {
                bobsledRun_Sleds[work->playerNo].turn *= 0.98f;
            }
        }
        if (work->velY != 1000.0f) {
            CRotM[work->playerNo].x += 2.0f * work->velY;
            if (CRotM[work->playerNo].x < 320.0f) {
                CRotM[work->playerNo].x = 320.0f;
            }
            if (CRotM[work->playerNo].x > 350.0f) {
                CRotM[work->playerNo].x = 350.0f;
            }
            fall = 200.0f - work->speed * work->velY;
            CenterM[work->playerNo].y = fall + obj->trans.y;
        }
        height = 1.0 - (y + 12500.0f) / 23000.0f;
        if (bobsledRun_Sleds[work->playerNo].progress < height) {
            bobsledRun_Sleds[work->playerNo].progress = height;
        }
    } else if (bobsledRun_Sleds[work->playerNo].fallTimer > 40) {
        obj->func_ptr = NULL;
        if (work->playerNo == 0) {
            espTPLvlFadeSet(bobsledRun_MapSledSprite1, 0, 0xFF, -0x10);
        } else {
            espTPLvlFadeSet(bobsledRun_MapSledSprite2, 0, 0xFF, -0x10);
        }
        espTPLvlFadeSet(bobsledRun_Sleds[work->playerNo].sprite, 0, 0xFF, -0x10);
        espTPLvlFadeSet(bobsledRun_Sleds[work->playerNo].partnerSprite, 0, 0xFF, -0x10);
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        Hu3DModelAttrChange(obj->model[4], 4, 4);
        Hu3DModelAttrChange(obj->model[3], 4, 4);
        obj->model[3] = 0;
        if (bobsledRun_IsDarkShown == 0) {
            ShowBasicSprite(bobsledRun_DarkSprite);
            espTPLvlSet(bobsledRun_DarkSprite, 2);
            espTPLvlFadeSet(bobsledRun_DarkSprite, 0xFF, 0, 8);
            if (work->playerNo == 0) {
                SetBasicSpritePos(bobsledRun_DarkSprite, 0, 0);
            } else {
                SetBasicSpritePos(bobsledRun_DarkSprite, 0, 0x78);
            }
            bobsledRun_IsDarkShown++;
        }
    }
    bobsledRun_StateSet(obj);
    if (bobsledRun_Sleds[work->playerNo].state == 2) {
        work->angle = 270.0f;
        obj->func_ptr = bobsledRun_SledEnd;
        bobsledRun_Sleds[work->playerNo].turn = 1.0f;
    }
    MgPlayerMotionUpdate(obj);
    bobsledRun_SnowLoop(work->playerNo, obj->model[3]);
    bobsledRun_SledLayerSet(obj);
}

// Lets a sled push the other one when they touch.
s32 bobsledRun_SledHit(omObjData *obj, f32 x, f32 y, f32 z) {
    MgPlayerData *work = obj->data;
    MgPlayerData *other;
    omObjData *otherObj;
    f32 speed = work->speed;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 distance;
    u16 i;

    if (work->stateFlags & 6) {
        speed *= 0.6f;
    }
    if (work->velY != VEL_Y_GROUNDED) {
        speed *= work->airSpeedScale * work->speedScale;
    } else {
        speed *= work->speedScale;
    }
    x += sindf(work->angle) * speed;
    z += cosdf(work->angle) * speed;
    y += work->radius;
    for (i = 0; i < 2; i++) {
        otherObj = MgPlayerObjs[i];
        other = otherObj->data;
        if (work != other) {
            dx = otherObj->trans.x - (x + MgFloorPushX);
            dy = otherObj->trans.y + other->radius - y;
            dz = otherObj->trans.z - (z + MgFloorPushZ);
            // the first two results are not used, as in the game
            distance = kmc_sqrtf(dx * dx + dz * dz);
            distance = kmc_sqrtf(dx * dx + dy * dy + dz * dz);
            distance = kmc_sqrtf(dx * dx + dy * dy + dz * dz) - (other->radius + work->radius);
            if (distance < 0.0f) {
                if (other->velY != VEL_Y_GROUNDED && work->velY == VEL_Y_GROUNDED) {
                    continue;
                }
                MgPlayerPushAdd(dx, dz, distance);
                bobsledRun_SledPush(work, x, z, otherObj->trans.x, otherObj->trans.z);
                work->hitObjNo = i;
            }
        }
    }
    return 0;
}

// Moves a sled on the ground.
f32 bobsledRun_SledFloorStandCheck(omObjData *obj, f32 angle, f32 x, f32 y, f32 z) {
    s8 index = -1;
    f32 pos[4];
    Vec faceNormal;
    Vec wallNormal;
    Vec *normal = NULL;
    MgPlayerData *work = obj->data;
    MgObjWork *floor;
    MgObjWork *standing;
    s16 (*verts)[3];
    s16 *face;
    f32 nx;
    f32 nz;
    f32 ceiling;
    f32 top;
    f32 height;
    f32 speed;
    s16 model;

    work->floorNo = work->hitObjNo = index;
    speed = work->speed * work->speedScale;
    nx = x + sindf(angle) * speed + MgFloorPushX;
    nz = z + cosdf(angle) * speed + MgFloorPushZ;
    ceiling = top = -65536.0f;
    if (bobsledRun_SledHit(obj, nx, y, nz) != 2) {
        bobsledRun_WallHit(obj);
        speed = work->speed;
        nx = x + sindf(angle) * speed;
        nz = z + cosdf(angle) * speed;
        pos[0] = nx + MgFloorPushX;
        pos[1] = y + work->radius;
        pos[2] = nz + MgFloorPushZ;
        pos[3] = work->radius;
        MgPlayerWallCheck(obj, pos, 0.0f);
        bobsledRun_WallHit(obj);
        if (!(work->hitFlags[MgStageObjNo] & 1)) {
            floor = MgFloorObjs[MgStageObjNo]->data;
            if (floor->flags & 0x1A) {
                if (MgPlayerAreaCheck((Vec *)pos, floor) == 1) {
                    height = floor->topY;
                    if (height > top && height < y + 150.0f) {
                        top = height;
                        index = MgStageObjNo;
                        if (top > ceiling && ceiling < y + 50.0f) {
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
                    height = HuFaceHeightGet(nx, y, nz, verts, face);
                    if (height > top && height < y + 150.0f) {
                        top = height;
                        index = MgStageObjNo;
                    }
                    if (height > ceiling && height < y + 150.0f) {
                        ceiling = height;
                        bobsledRun_FloorVtxNo1 = face[1];
                        bobsledRun_FloorVtxNo2 = face[2];
                        bobsledRun_FloorVtxNo3 = face[3];
                        bobsledRun_FloorVtx1 = verts[bobsledRun_FloorVtxNo1];
                        bobsledRun_FloorVtx2 = verts[bobsledRun_FloorVtxNo2];
                        bobsledRun_FloorVtx3 = verts[bobsledRun_FloorVtxNo3];
                        HuVecFaceNormal(bobsledRun_FloorVtx1, bobsledRun_FloorVtx2, bobsledRun_FloorVtx3, &faceNormal);
                        normal = &faceNormal;
                    }
                    face = Hu3DGridHitListNext(&MgHitList);
                }
                if (top == -65536.0f) {
                    top = -65536.0f;
                }
            }
        }
        height = MgFloorHeightGet(obj, nx + MgFloorPushX, y, nz + MgFloorPushZ, &wallNormal);
        if (height > top && height < y + 50.0f) {
            index = MgFloorNoCur;
            top = height;
        } else {
            if (height < y + 150.0f && height > y + 50.0f) {
                top = 65536.0f;
            }
            work->floorNo = -1;
        }
        if (height > ceiling && height < y + 50.0f) {
            ceiling = height;
            normal = &wallNormal;
        }
        if (top > y - 50.0f && top < y + 50.0f) {
            if (index != -1) {
                work->floorNo = index;
            }
            y = top;
            work->velY = 1000.0f;
        } else {
            work->velY = MgJumpSpeed * 0.1f;
            work->floorNo = -1;
            PlaySound(0x29A);
            return 65536.0f;
        }
    } else {
        pos[0] = nx + MgFloorPushX;
        pos[1] = y;
        pos[2] = nz + MgFloorPushZ;
        pos[3] = work->radius;
        MgPlayerWallCheck(obj, pos, 0.0f);
    }
    if (obj->model[1] != 0) {
        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    }
    if (work->floorNo >= 0) {
        standing = MgFloorObjs[work->floorNo]->data;
        work->slopeX = normal->x * standing->tiltScale;
        work->slopeY = normal->y;
        work->slopeZ = normal->z * standing->tiltScale;
        bobsledRun_SledTiltUpdate(obj, normal);
        bobsledRun_CameraTilt(work->playerNo, normal);
    } else {
        work->slopeX = work->slopeY = work->slopeZ = 0.0f;
        work->tiltX = work->tiltZ = 0.0f;
        obj->rot.x = obj->rot.z = 0.0f;
    }
    return y;
}

// Moves a sled in the air.
f32 bobsledRun_SledFloorFallCheck(omObjData *obj, f32 x, f32 y, f32 z, f32 oldY) {
    f32 pos[4];
    Vec faceNormal;
    Vec wallNormal;
    MgPlayerData *work = obj->data;
    MgObjWork *floor;
    s16 (*verts)[3];
    s16 *face;
    Vec *normal;
    f32 nx;
    f32 nz;
    f32 ceiling;
    f32 top;
    f32 height;
    f32 speed;
    f32 scale;
    s16 model;

    work->floorNo = work->hitObjNo = -1;
    speed = work->speed * work->airSpeedScale;
    nx = x + sindf(work->angle) * speed + MgFloorPushX;
    nz = z + cosdf(work->angle) * speed + MgFloorPushZ;
    top = ceiling = -65536.0f;
    if (bobsledRun_SledHit(obj, nx, y, nz) != 2) {
        speed = work->speed;
        nx = x + sindf(work->angle) * speed;
        nz = z + cosdf(work->angle) * speed;
        pos[0] = nx + MgFloorPushX;
        pos[1] = y;
        pos[2] = nz + MgFloorPushZ;
        pos[3] = work->radius;
        MgPlayerWallCheck(obj, pos, 0.0f);
        pos[0] = nx + MgFloorPushX;
        pos[1] = y;
        pos[2] = nz + MgFloorPushZ;
        if (!(work->hitFlags[MgStageObjNo] & 1)) {
            floor = MgFloorObjs[MgStageObjNo]->data;
            if (floor->flags & 0x1A) {
                if (MgPlayerAreaCheck((Vec *)pos, floor) == 1) {
                    height = floor->topY;
                    if (height > top && height < y + 150.0f) {
                        top = height;
                        MgFloorNoCur = MgStageObjNo;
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
                    height = HuFaceHeightGet(nx + MgFloorPushX, y, nz + MgFloorPushZ, verts, face);
                    if (height > top && height < y + 150.0f) {
                        top = height;
                        MgFloorNoCur = MgStageObjNo;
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
        height = MgFloorHeightGet(obj, nx + MgFloorPushX, y, nz + MgFloorPushZ, &wallNormal);
        if (height > top && height < y + 150.0f) {
            top = height;
        } else {
            work->floorNo = -1;
        }
        if (height > ceiling && height < y + 150.0f) {
            ceiling = height;
            normal = &wallNormal;
        }
        if (top == -65536.0f) {
            ceiling = -65536.0f;
            work->airSpeedScale = 0.5f;
            if (work->velY < 0.0f) {
                work->velY = 0.0f;
            }
            work->floorNo = -1;
        } else if (top > y) {
            work->floorNo = MgFloorNoCur;
            y = MgFloorHeightSelect(obj, top);
            work->velY = 1000.0f;
            work->stateFlags &= ~0x10;
        } else {
            work->floorNo = -1;
        }
    } else {
        pos[0] = nx + MgFloorPushX;
        pos[1] = y;
        pos[2] = nz + MgFloorPushZ;
        pos[3] = work->radius;
        MgPlayerWallCheck(obj, pos, 0.0f);
    }
    if (obj->model[1] != 0) {
        if (ceiling != -65536.0f) {
            Hu3DModelPosSet(obj->model[1], nx, ceiling, nz);
            ceiling = y - ceiling;
            if (ceiling > 200.0f) {
                scale = 1.5f;
            } else {
                scale = 2.0f - __builtin_fabsf(ceiling) / 2000.0f;
            }
            Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
            Hu3DShadowConform(obj->model[1], normal);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
        } else {
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
    work->slopeX = work->slopeY = work->slopeZ = 0.0f;
    return y;
}

// Tilts a camera with the slope.
void bobsledRun_CameraTilt(s8 player, Vec *normal) {
    f32 rotX = bobsledRun_CameraRotX - (1.0f - normal->y) * 500.0f;

    if (CRotM[player].x < rotX) {
        CRotM[player].x += 0.5f;
        if (CRotM[player].x > rotX) {
            CRotM[player].x = rotX;
        }
    } else {
        CRotM[player].x -= 0.5f;
        if (CRotM[player].x < rotX) {
            CRotM[player].x = rotX;
        }
    }
}

// Sets up the data and the models of a player on a sled.
void bobsledRun_SledPlayerInit(omObjData *obj, s32 dir, s32 file, u16 playerNo, u16 attr1, u16 attr2) {
    SledPlayerWork *work;
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    obj->data = HuMemAllocTag(0xE8, 0x7918);
    memset(obj->data, 0, 0xE8);
    work = obj->data;
    ((void **) work)[0x36] = HuMemAllocTag(obj->mtncnt * 4, 0x7918);
    obj->model[0] = LoadFormFile(dir | file, attr1);
    obj->model[1] = ModelRead2((MgShadowType == 0) ? 6 : 0x20, attr2);
    MgModelVtxBufCopy(obj->model[1]);
    for (j = 0; j < obj->mtncnt; j++) {
        obj->motion[j] = -1;
    }
    for (k = 0; k < obj->mtncnt; k++) {
        ((s16 (*)[2]) ((void **) work)[0x36])[k][0] = 0;
        ((s16 (*)[2]) ((void **) work)[0x36])[k][1] = 0;
    }
    work->padNo = GwPlayer[playerNo].port;
    obj->func_ptr = MgPlayerMain;
    work->motionLockF = 0;
    work->speedScale = 1.0f;
    work->loopCount = 0xFFFF;
    work->airSpeedScale = 0.5f;
    work->throwScale = 1.0f;
    work->cameraYaw = 0;
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet((s32) obj, 150.0f);
    MgPlayerPunchReachSet((s32) obj, 20.0f);
    MgPlayerHitReachSet((s32) obj, 30.0f);
    MgPlayerFallSpeedSet((s32) obj, 1000.0f);
    work->tiltX = work->tiltY = work->tiltZ = 0.0f;
    work->playerNo = playerNo;
    work->unk_B1 = -1;
    work->unk_B2 = -1;
}

// Stick and buttons of a computer player.
void bobsledRun_ComMain(omObjData *obj, s8 player, s8 pad) {
    MgPlayerData *work = obj->data;
    f32 x;
    f32 y;
    f32 z;
    f32 angle;
    f32 level;
    u32 wait;
    s32 i;

    switch (GwPlayer[player].cpu_difficulty) {
        case 0:
            level = 0.7f;
            wait = 0xD8;
            break;
        case 1:
            level = 0.8f;
            wait = 0xB8;
            break;
        case 2:
            level = 0.9f;
            wait = 0x90;
            break;
        default:
            wait = 0x60;
            level = 1.0f;
            break;
    }
    switch (bobsledRun_Sleds[work->playerNo].state) {
        case SLED_PUSH:
            if (rand8() > wait) {
                ContBtnTrg[pad] |= A_BUTTON;
            }
            break;
        case SLED_GOAL:
            ContStkY[pad] = -60;
            break;
        default:
            for (i = 0; i < 42; i++) {
                if (bobsledRun_Sleds[work->playerNo].isAhead != 0) {
                    x = bobsledRun_ComPoints0[i].x;
                    y = bobsledRun_ComPoints0[i].y;
                    z = bobsledRun_ComPoints0[i].z;
                } else {
                    x = bobsledRun_ComPoints1[i].x;
                    y = bobsledRun_ComPoints1[i].y;
                    z = bobsledRun_ComPoints1[i].z;
                }
                if (x == 0.0f) {
                    break;
                }
                if (y < obj->trans.y) {
                    x -= obj->trans.x;
                    z -= obj->trans.z;
                    angle = work->angle - 90.0f;
                    ContStkX[pad] = MgDirDot(x, z, sindf(angle), cosdf(angle)) * 120.0f * level;
                    break;
                }
            }
            ContStkY[pad] = level * 60.0f;
            for (i = 0; i < 6; i++) {
                if (bobsledRun_Sleds[work->playerNo].isAhead != 0) {
                    x = bobsledRun_ComBrake0[i].x;
                    y = bobsledRun_ComBrake0[i].y;
                    z = bobsledRun_ComBrake0[i].z;
                } else {
                    x = bobsledRun_ComBrake1[i].x;
                    y = bobsledRun_ComBrake1[i].y;
                    z = bobsledRun_ComBrake1[i].z;
                }
                if (obj->trans.y <= x && obj->trans.y >= y) {
                    if (work->speed > z * 80.0f) {
                        ContStkY[pad] = level * -60.0f;
                    }
                    break;
                }
            }
            break;
    }
}

// Loads the ground far below the course. A sled under its height is lost.
void bobsledRun_StageInit(omObjData *obj) {
    MgObjWork *work;

    Hu3DMatColScale = Hu3DAmbColScale = 0.8f;
    obj->model[0] = ModelRead(0x300006, 0x2299);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    obj->func_ptr = NULL;
    work->type = 1;
    MgObjFlagSet(obj, 2, -18000.0f);
    work->no = 0;
    HmfModelObjAttrSet(obj->model[0], 0x600, 0x600);
}

// First part of the course and the sprites.
void bobsledRun_Course0Init(omObjData *obj) {
    MgObjWork *work;
    s16 anim;
    s16 x;

    Hu3DMatColScale = Hu3DAmbColScale = 0.8f;
    obj->model[0] = ModelRead(0x300000, 0x22099);
    Hu3DMatColScale = Hu3DAmbColScale = 1.0f;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    obj->func_ptr = bobsledRun_GameMain;
    work->type = 1;
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.2f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 1;
    CenterM[0].x = 8.0f;
    CenterM[0].y = 110.0f;
    CenterM[0].z = -86.0f;
    CRotM[0].x = bobsledRun_CameraRotX;
    CZoomM[0] = 600.0f;
    CenterM[1].x = 8.0f;
    CenterM[1].y = 110.0f;
    CenterM[1].z = -86.0f;
    CRotM[1].x = bobsledRun_CameraRotX;
    CZoomM[1] = 600.0f;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    Hu3DModelCameraSet(obj->model[0], 3);
    anim = InitSprite(0x300039);
    x = 8;
    while (x < 288) {
        bobsledRun_MapLineSprite = InitEspriteSlot(anim, 0, 1);
        SetBasicSpritePos(bobsledRun_MapLineSprite, x, 112);
        espPriSet(bobsledRun_MapLineSprite, 16);
        x += 16;
    }
    bobsledRun_MapLineSprite = InitEspriteSlot(anim, 0, 1);
    SetBasicSpritePos(bobsledRun_MapLineSprite, 304, 112);
    espPriSet(bobsledRun_MapLineSprite, 16);
    anim = InitSprite(0x30003B);
    bobsledRun_MapGoalSprite1 = InitEspriteSlot(anim, 0, 1);
    SetBasicSpritePos(bobsledRun_MapGoalSprite1, 288, 112);
    espPriSet(bobsledRun_MapGoalSprite1, 16);
    anim = InitSprite(0x30003A);
    bobsledRun_MapGoalSprite2 = InitEspriteSlot(anim, 0, 1);
    SetBasicSpritePos(bobsledRun_MapGoalSprite2, 288, 96);
    espPriSet(bobsledRun_MapGoalSprite2, 16);
    anim = ((s16 (*)(s32))InitSprite)(0x300036);
    bobsledRun_MapSledSprite1 = InitEspriteSlot(anim, 0, 1);
    SetBasicSpriteSize(bobsledRun_MapSledSprite1, 1.0f, 1.0f);
    espPriSet(bobsledRun_MapSledSprite1, 8);
    anim = ((s16 (*)(s32))InitSprite)(0x300037);
    bobsledRun_MapSledSprite2 = InitEspriteSlot(anim, 0, 1);
    SetBasicSpriteSize(bobsledRun_MapSledSprite2, 1.0f, 1.0f);
    espPriSet(bobsledRun_MapSledSprite2, 6);
    SetBasicSpritePos(bobsledRun_MapSledSprite1, 18, 104);
    SetBasicSpritePos(bobsledRun_MapSledSprite2, 18, 108);
    anim = ((s16 (*)(s32))InitSprite)(0x300038);
    bobsledRun_DarkSprite = InitEspriteSlot(anim, 0, 1);
    SetBasicSpriteSize(bobsledRun_DarkSprite, 40.0f, 14.0f);
    espPriSet(bobsledRun_DarkSprite, 32);
    espDispOff(bobsledRun_DarkSprite);
}

// Second part of the course.
void bobsledRun_Course1Init(omObjData *obj) {
    MgObjWork *work;

    Hu3DMatColScale = Hu3DAmbColScale = 0.8f;
    obj->model[0] = ModelRead(0x300001, 0x220D9);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    obj->func_ptr = NULL;
    work->type = 1;
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.1f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 2;
}

// Third part of the course.
void bobsledRun_Course2Init(omObjData *obj) {
    MgObjWork *work;

    Hu3DMatColScale = Hu3DAmbColScale = 0.8f;
    obj->model[0] = ModelRead(0x300002, 0x20D9);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    obj->func_ptr = NULL;
    work->type = 1;
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.1f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 3;
}

// Fourth part of the course.
void bobsledRun_Course3Init(omObjData *obj) {
    MgObjWork *work;

    Hu3DMatColScale = Hu3DAmbColScale = 0.8f;
    obj->model[0] = ModelRead(0x300003, 0x220D9);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    obj->func_ptr = NULL;
    work->type = 1;
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.1f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 4;
}

// Fifth part of the course, where the goal is.
void bobsledRun_Course4Init(omObjData *obj) {
    MgObjWork *work;

    Hu3DMatColScale = Hu3DAmbColScale = 0.8f;
    obj->model[0] = ModelRead(0x300004, 0x20099);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    obj->func_ptr = NULL;
    work->type = 1;
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 5;
}

// Loads the parts of the course that make a sled faster.
void bobsledRun_BoostInit(omObjData *obj) {
    MgObjWork *work;

    Hu3DMatColScale = Hu3DAmbColScale = 1.0f;
    obj->model[0] = ModelRead(0x300005, 0x2209D);
    obj->trans.x = 0.0f;
    obj->trans.y = 10.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    obj->data = work;
    memset(work, 0, sizeof(MgObjWork));
    obj->func_ptr = NULL;
    work->type = 1;
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.1f);
    MgFloorTiltScaleSet(obj, 25.0f);
    work->no = 6;
}

// Sets up the player that steers a sled, the sled and its snow. The dark copies are for the tunnels.
void bobsledRun_DriverInit(omObjData *obj, s32 dir, s32 modelFile, u16 team) {
    s32 *work;
    s32 flags;
    u16 sledNo;
    s32 file;
    s32 motion;
    s32 sprite;

    flags = 0x22A99;
    switch ((u32) dir >> 16) {
    case 1:
        file = 0xC;
        motion = 0x12;
        sprite = 0x30;
        break;
    case 2:
        file = 0xD;
        motion = 0x17;
        sprite = 0x31;
        break;
    case 6:
        file = 0xE;
        motion = 0x1C;
        sprite = 0x32;
        break;
    case 3:
        file = 0xF;
        motion = 0x21;
        sprite = 0x33;
        break;
    case 4:
        file = 0x10;
        motion = 0x26;
        sprite = 0x34;
        break;
    default:
        file = 0x11;
        motion = 0x2B;
        sprite = 0x35;
        break;
    }
    Hu3DAmbColScale = 0.8f;
    Hu3DMatColScale = 0.8f;
    sledNo = team;
    bobsledRun_SledPlayerInit(obj, 0x300000, file, sledNo, flags | 4, flags);
    work = obj->data;
    bobsledRun_Sleds[sledNo].rideModel = obj->model[0];
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    bobsledRun_Sleds[sledNo].playerModel = obj->model[0] = LoadFormFile(dir | modelFile, 0x2A99);
    Hu3DAmbColScale = 0.4f;
    Hu3DMatColScale = 0.4f;
    bobsledRun_Sleds[sledNo].rideDarkModel = LoadFormFile(file | 0x300000, flags | 4);
    Hu3DAmbColScale = 0.8f;
    Hu3DMatColScale = 0.8f;
    MgPlayerMotionRegisterData(obj, 0x23, motion | 0x300000, 1, 0);
    MgPlayerMotionRegisterData(obj, 0, (motion + 1) | 0x300000, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, (motion + 2) | 0x300000, 2, 0);
    MgPlayerMotionRegisterData(obj, 6, (motion + 3) | 0x300000, 0, 0);
    MgPlayerMotionRegisterData(obj, 0xD, (motion + 4) | 0x300000, 0, 0);
    MgPlayerMotionRegisterData(obj, 9, dir | 0xA, 0, 0);
    MgPlayerMotionRegisterData(obj, 0xE, dir | 0x2F, 1, 0);
    obj->func_ptr = bobsledRun_DriverMain;
    MgPlayerRadiusSet(obj, 100.0f);
    work[0xF] = 0;
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerHitFlagSet(obj, 2, 2);
    MgPlayerHitFlagSet(obj, 3, 2);
    MgPlayerHitFlagSet(obj, 4, 2);
    MgPlayerHitFlagSet(obj, 5, 2);
    MgPlayerHitFlagSet(obj, 6, 2);
    bobsledRun_TurnClear();
    bobsledRun_Sleds[sledNo].snowModel = obj->model[3] = LoadFormFile(0x30000B, 0x889);
    Hu3DAmbColScale = 0.2f;
    Hu3DMatColScale = 0.2f;
    bobsledRun_Sleds[sledNo].snowDarkModel = LoadFormFile(0x30000B, 0x88D);
    Hu3DAmbColScale = 0.8f;
    Hu3DMatColScale = 0.8f;
    bobsledRun_Sleds[sledNo].sprite = InitEspriteSlot((s16) InitSprite(sprite | 0x300000), 0, 1);
}

// Sets up the player that sits at the back of a sled.
void bobsledRun_PartnerInit(omObjData *obj, s32 dir, s32 modelFile, u16 player, u16 team) {
    PartnerWork *work;
    s32 flags;
    s32 file;
    s32 motion;
    s32 sprite;

    flags = 0x22A99;
    switch ((u32) dir >> 0x10) {
    case 1:
        file = 0xC;
        motion = 0x12;
        sprite = 0x30;
        break;
    case 2:
        file = 0xD;
        motion = 0x17;
        sprite = 0x31;
        break;
    case 6:
        file = 0xE;
        motion = 0x1C;
        sprite = 0x32;
        break;
    case 3:
        file = 0xF;
        motion = 0x21;
        sprite = 0x33;
        break;
    case 4:
        file = 0x10;
        motion = 0x26;
        sprite = 0x34;
        break;
    default:
        file = 0x11;
        motion = 0x2B;
        sprite = 0x35;
        break;
    }
    Hu3DAmbColScale = 0.8f;
    Hu3DMatColScale = 0.8f;
    MgPlayerCreate(obj, 0x300000, file, player, flags | 4, flags | 4);
    bobsledRun_Sleds[team].partnerRideModel = obj->model[0];
    work = obj->data;
    bobsledRun_Sleds[team].partnerModel = obj->model[0] = LoadFormFile(dir | modelFile, 0x2A99);
    Hu3DAmbColScale = 0.4f;
    Hu3DMatColScale = 0.4f;
    bobsledRun_Sleds[team].partnerDarkModel = LoadFormFile(file | 0x300000, flags | 4);
    Hu3DAmbColScale = 0.8f;
    Hu3DMatColScale = 0.8f;
    MgPlayerMotionRegisterData(obj, 0x23, motion | 0x300000, 1, 0);
    MgPlayerMotionRegisterData(obj, 0, (motion + 1) | 0x300000, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, (motion + 2) | 0x300000, 0, 0);
    MgPlayerMotionRegisterData(obj, 6, (motion + 3) | 0x300000, 0, 0);
    MgPlayerMotionRegisterData(obj, 0xD, (motion + 4) | 0x300000, 0, 0);
    MgPlayerMotionRegisterData(obj, 9, dir | 0xA, 0, 0);
    MgPlayerMotionRegisterData(obj, 0xE, dir | 0x2F, 1, 0);
    obj->func_ptr = bobsledRun_PartnerMain;
    work->playerNo = team;
    bobsledRun_Sleds[team].partnerSprite = InitEspriteSlot((s16) InitSprite(sprite | 0x300000), 0, 1);
}

// Shows a sled in the other half of the screen only when it is near.
void bobsledRun_SledLayerSet(omObjData *obj) {
    f32 dx;
    f32 dy;
    f32 dz;
    s16 layer = 2;

    if (((s8 *) obj->data)[0x58] == 0) {
        layer = 1;
        dx = obj->trans.x - CenterM[1].x;
        dy = obj->trans.y - CenterM[1].y;
        dz = obj->trans.z - CenterM[1].z;
    } else {
        dx = obj->trans.x - CenterM[0].x;
        dy = obj->trans.y - CenterM[0].y;
        dz = obj->trans.z - CenterM[0].z;
    }
    if (kmc_sqrtf(dx * dx + dy * dy + dz * dz) < 5000.0f) {
        layer = 3;
    }
    Hu3DModelCameraSet(obj->model[0], layer);
    Hu3DModelCameraSet(obj->model[1], layer);
    Hu3DModelCameraSet(obj->model[4], layer);
}

// The same for the player at the back.
void bobsledRun_PartnerLayerSet(omObjData *obj) {
    MgPlayerData *work = obj->data;
    s16 layer;
    f32 dx;
    f32 dy;
    f32 dz;

    if (work->playerNo == 0) {
        layer = 1;
        dx = obj->trans.x - CenterM[1].x;
        dy = obj->trans.y - CenterM[1].y;
        dz = obj->trans.z - CenterM[1].z;
    } else {
        layer = 2;
        dx = obj->trans.x - CenterM[0].x;
        dy = obj->trans.y - CenterM[0].y;
        dz = obj->trans.z - CenterM[0].z;
    }
    if (kmc_sqrtf(dx * dx + dy * dy + dz * dz) < 5000.0f) {
        layer = 3;
    }
    Hu3DModelCameraSet(obj->model[0], layer);
}

// Driver of the first sled.
void bobsledRun_Driver0Init(omObjData *obj) {
    s8 *player = &bobsledRun_Sleds->player;
    u8 character;

    character = GwPlayer[*player].character;
    bobsledRun_DriverInit(obj, CharFileNoTbl[character].motionDir, CharFileNoTbl[character].model[0], 0);
    bobsledRun_Sleds->sledModel = obj->model[4] = LoadFormFile(0x300007, 0x20AC9);
    Hu3DMatColScale = Hu3DAmbColScale = 0.4f;
    bobsledRun_Sleds->sledDarkModel = LoadFormFile(0x300007, 0x20ACD);
    Hu3DMatColScale = Hu3DAmbColScale = 1.0f;
    MgPlayerMotionSet(obj, 0);
    obj->trans.x = 2800.0f;
    obj->trans.y = 10500.0f;
    obj->trans.z = -4000.0f;
    Hu3DModelPosSet(obj->model[4], obj->trans.x, obj->trans.y, obj->trans.z);
    espPriSet(bobsledRun_Sleds->sprite, 9);
    SetBasicSpritePos(bobsledRun_Sleds->sprite, 0x20, 0x5A);
}

// Driver of the second sled.
void bobsledRun_Driver1Init(omObjData *obj) {
    u16 model;
    u8 character;

    character = GwPlayer[bobsledRun_Sleds[1].player].character;
    bobsledRun_DriverInit(obj, CharFileNoTbl[character].motionDir, CharFileNoTbl[character].model[0], 1);
    model = LoadFormFile(0x300008, 0x20AC9);
    obj->model[4] = model;
    bobsledRun_Sleds[1].sledModel = model;
    Hu3DAmbColScale = 0.4f;
    Hu3DMatColScale = 0.4f;
    bobsledRun_Sleds[1].sledDarkModel = LoadFormFile(0x300008, 0x20ACD);
    Hu3DAmbColScale = 1.0f;
    Hu3DMatColScale = 1.0f;
    MgPlayerMotionSet(obj, 0);
    obj->trans.x = 3200.0f;
    obj->trans.y = 10500.0f;
    obj->trans.z = -4000.0f;
    Hu3DModelPosSet(obj->model[4], obj->trans.x, obj->trans.y, -4000.0f);
    espPriSet(bobsledRun_Sleds[1].sprite, 7);
    SetBasicSpritePos(bobsledRun_Sleds[1].sprite, 0x20, 0x5E);
}

// Second player of the first sled.
void bobsledRun_Partner0Init(omObjData *obj) {
    s32 character = GwPlayer[bobsledRun_Sleds[0].partner].character;
    s32 file = CharFileNoTbl[character].model[0];
    u32 dir = CharFileNoTbl[character].motionDir;

    bobsledRun_PartnerInit(obj, dir, file, bobsledRun_Sleds[0].partner, 0);
    MgPlayerMotionSet(obj, 0);
    espPriSet(bobsledRun_Sleds[0].partnerSprite, 9);
    SetBasicSpritePos(bobsledRun_Sleds[0].partnerSprite, 22, 90);
}

// Second player of the second sled.
void bobsledRun_Partner1Init(omObjData *obj) {
    s32 character = GwPlayer[bobsledRun_Sleds[1].partner].character;
    s32 file = CharFileNoTbl[character].model[0];
    u32 dir = CharFileNoTbl[character].motionDir;

    bobsledRun_PartnerInit(obj, dir, file, bobsledRun_Sleds[1].partner, 1);
    MgPlayerMotionSet(obj, 0);
    espPriSet(bobsledRun_Sleds[1].partnerSprite, 7);
    SetBasicSpritePos(bobsledRun_Sleds[1].partnerSprite, 22, 94);
}

// Tilts a sled with the slope.
void bobsledRun_SledTiltUpdate(omObjData *obj, Vec *normal) {
    MgPlayerData *work = obj->data;
    f32 rotX = -(atan2df(normal->y, normal->z) - 90.0f);
    f32 rotZ = atan2df(normal->y, normal->x) - 90.0f;
    f32 curX = work->tiltX;
    f32 curZ = work->tiltZ;

    if (curX < rotX) {
        work->tiltX += 0.8f;
        if (work->tiltX > rotX) {
            work->tiltX = rotX;
        }
    } else if (curX > rotX) {
        work->tiltX -= 0.8f;
        if (work->tiltX < rotX) {
            work->tiltX = rotX;
        }
    }
    if (curZ < rotZ) {
        work->tiltZ += 0.8f;
        if (work->tiltZ > rotZ) {
            work->tiltZ = rotZ;
        }
    } else if (curZ > rotZ) {
        work->tiltZ -= 0.8f;
        if (work->tiltZ < rotZ) {
            work->tiltZ = rotZ;
        }
    }
    obj->rot.x = work->tiltX;
    obj->rot.z = work->tiltZ;
}

// Matrix for a rotation around an axis that goes through a point.
void bobsledRun_MtxRotAxis(f32 (*mtx)[4], Vec *point, Vec *axis, f32 angle) {
    f32 sin;
    f32 cos;
    f32 t;
    f32 x;
    f32 y;
    f32 axisX;
    f32 axisY;
    f32 axisZ;
    f32 xy;
    f32 yz;
    f32 zx;
    f32 xx;
    f32 yy;
    f32 zz;

    sincosdf(angle, &sin, &cos);
    t = 1.0f - cos;
    x = point->z; // z is taken for x below too, as in the game
    y = point->y;
    axisX = axis->x;
    axisY = axis->y;
    axisZ = axis->z;
    xy = axisX * axisY;
    yz = axisY * axisZ;
    zx = axisZ * axisX;
    xx = axisX * axisX;
    yy = axisY * axisY;
    zz = axisZ * axisZ;
    axisX *= sin;
    axisY *= sin;
    axisZ *= sin;
    mtx[3][3] = 1.0f;
    mtx[0][3] = mtx[1][3] = mtx[2][3] = 0.0f;
    mtx[0][0] = t * xx + cos;
    mtx[0][1] = t * xy + axisZ;
    mtx[0][2] = t * zx - axisY;
    mtx[1][0] = t * xy - axisZ;
    mtx[1][1] = t * yy + cos;
    mtx[1][2] = t * yz + axisX;
    mtx[2][0] = t * zx + axisY;
    mtx[2][1] = t * yz - axisX;
    mtx[2][2] = t * zz + cos;
    mtx[3][0] = x * t * (1.0f - xx) + y * (axisZ - t * xy) - x * (t * zx + axisY);
    mtx[3][1] = -x * (t * xy + axisZ) + y * t * (1.0f - yy) + x * (axisX - t * yz);
    mtx[3][2] = x * (axisY - t * zx) - y * (t * yz + axisX) + x * t * (1.0f - zz);
}

// Puts the two cameras behind the sleds.
void bobsledRun_CameraMain(CameraObj *obj) {
    Vec eye;
    Vec center;
    Vec up;
    f32 mtx[4][4];
    Vec dir;
    f32 rotX;
    f32 rotY;
    f32 dist;
    f32 x;
    f32 y;
    u8 i;

    y = 1.0f;
    x = 0.0f;
    for (i = 0; i < obj->cameraNum; i++) {
        if (((s8 *) MgPlayerObjs[i]->data)[0x53] == 5) {
            dist = 700.0f;
        } else {
            dist = 350.0f;
        }
        rotX = CRotM[i].x;
        rotY = CRotM[i].y;
        eye.x = sindf(rotY) * cosdf(rotX) * CZoomM[i] + CenterM[i].x;
        eye.y = -sindf(rotX) * CZoomM[i] + CenterM[i].y;
        eye.z = cosdf(rotY) * cosdf(rotX) * CZoomM[i] + CenterM[i].z;
        center.x = CenterM[i].x;
        center.y = CenterM[i].y;
        center.z = CenterM[i].z;
        dir.x = center.x - eye.x;
        dir.y = center.y - eye.y;
        dir.z = center.z - eye.z;
        HuVecNormalizeCheck((s32) &dir);
        bobsledRun_MtxRotAxis(mtx, &center, &dir, bobsledRun_CameraRoll[i]);
        up.x = x * mtx[0][0] + y * mtx[1][0];
        up.y = x * mtx[0][1] + y * mtx[1][1];
        up.z = x * mtx[0][2] + y * mtx[1][2];
        HuVecNormalizeCheck((s32) &up);
        omOutViewData[i].x = eye.x;
        omOutViewData[i].z = eye.z;
        omOutViewData[i].rotY = CRotM[i].y;
        omOutViewData[i].fov = gCameraList[i].fov;
        omOutViewData[i].far = 20000.0f;
        omOutViewData[i].unk_14 = dist * 20.0f;
        Hu3DCamSetPositionOrientation(i, &eye, &center, &up);
        Hu3DCamUpdateMtx(i);
    }
}

// Sets the top speed of a sled. It is higher for 150 frames after a boost, and a little higher for the sled that is behind.
void bobsledRun_SpeedLimit(MgPlayerData *work) {
    f32 boost;
    f32 radius;
    f32 radiusMin;
    f32 speedMax;
    f32 bonus;
    s32 playerNo;
    s32 other;
    s8 boostPlayerNo;
    u8 boostTimer;

    bonus = 0.0f;
    if (((s8 *) work)[0x53] == 6) {
        bobsledRun_Sleds[((s8 *) work)[0x58]].boostTimer = 0x96;
        HuAudFXPlayPlayerChecked(0x29F, ((s8 *) work)[0x58]);
    }
    playerNo = ((s8 *) work)[0x58];
    other = playerNo == 0;
    if ((bobsledRun_Sleds[playerNo].progress < bobsledRun_Sleds[other].progress) && ((bobsledRun_Sleds[other].progress - bobsledRun_Sleds[playerNo].progress) > 0.001f)) {
        bonus = 5.0f;
    }
    boostTimer = bobsledRun_Sleds[((s8 *) work)[0x58]].boostTimer;
    if (boostTimer != 0) {
        boost = 0x96 - boostTimer;
        MgSpeedMax = boost + 80.0f;
        ((f32 *) work)[0x12] = boost + 100.0f;
        bobsledRun_Sleds[(((s8 *) work)[0x58])].boostTimer--;
        if (MgSpeedMax > 100.0f) {
            MgSpeedMax = 100.0f;
        }
        if (((f32 *) work)[0x12] > 120.0f) {
            ((f32 *) work)[0x12] = 120.0f;
        }
        boostPlayerNo = ((s8 *) work)[0x58];
        if (bobsledRun_Sleds[boostPlayerNo].isBoosting == 0) {
            omVibrate(bobsledRun_Sleds[boostPlayerNo].player, 0xA, 0, 0xA);
            omVibrate(bobsledRun_Sleds[((s8 *) work)[0x58]].partner, 0xA, 0, 0xA);
        }
        bobsledRun_Sleds[((s8 *) work)[0x58]].isBoosting = 1;
        return;
    }
    if ((bonus + 80.0f) < (((f32 *) work)[0x10])) {
        speedMax = (((f32 *) work)[0x10]) * 0.98f;
    } else {
        speedMax = bonus + 80.0f;
    }
    MgSpeedMax = speedMax;
    radius = ((f32 *) work)[0x12];
    if (radius > 100.0f) {
        ((f32 *) work)[0x12] = radius * 0.98f;
    }
    radiusMin = bonus + 100.0f;
    if (((f32 *) work)[0x12] < radiusMin) {
        ((f32 *) work)[0x12] = radiusMin;
    }
    bobsledRun_Sleds[((s8 *) work)[0x58]].isBoosting = 0;
}

// Sets the state of a sled from the part of the course that it is on.
void bobsledRun_StateSet(omObjData *obj) {
    SledPlayerWork *work;
    s8 playerNo;

    work = obj->data;
    if ((work->floorNo) == 1) {
        bobsledRun_Sleds[work->playerNo].state = 0;
        return;
    }
    if ((work->floorNo) == 5) {
        bobsledRun_Sleds[work->playerNo].state = 2;
        return;
    }
    playerNo = work->playerNo;
    if (bobsledRun_Sleds[playerNo].fallTimer >= 0x29) {
        bobsledRun_Sleds[playerNo].state = 3;
        if (bobsledRun_LoserNo == -1) {
            bobsledRun_LoserNo = work->playerNo;
        } else {
            bobsledRun_LoserNo = -2;
        }
        PlaySound(0x2A0);
        CharFXPlayPlayer(0x45F, bobsledRun_Sleds[work->playerNo].player);
        CharFXPlayPlayer(0x45F, bobsledRun_Sleds[work->playerNo].partner);
        return;
    }
    bobsledRun_Sleds[work->playerNo].state = 1;
}

// Puts the players of each team on a sled.
void bobsledRun_TeamInit(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            if (i == GwPlayer[j].group) {
                if (bobsledRun_Sleds[i].player < 0) {
                    bobsledRun_Sleds[i].player = j;
                    bobsledRun_Sleds[i].playerPort = GwPlayer[j].port;
                } else if (bobsledRun_Sleds[i].partner < 0) {
                    bobsledRun_Sleds[i].partner = j;
                    bobsledRun_Sleds[i].partnerPort = GwPlayer[j].port;
                }
            }
        }
    }
}

// Clears the last turns of the cameras.
void bobsledRun_TurnClear(void) {
    s32 i;

    bobsledRun_Turns1.next = 0;
    bobsledRun_Turns0.next = 0;
    for (i = 0; i < 20; i++) {
        bobsledRun_Turns1.turn[i] = bobsledRun_Turns0.turn[i] = 0.0f;
    }
}

// The average of the last 20 turns of the camera.
f32 bobsledRun_TurnAverage(s32 team, f32 value) {
    SledTurns *turns = &bobsledRun_Turns1;
    f32 sum;
    s32 i;

    if (team == 0) {
        turns = &bobsledRun_Turns0;
    }
    turns->turn[turns->next++] = value;
    if (turns->next >= 20) {
        turns->next = 0;
    }
    sum = 0.0f;
    for (i = 0; i < 20; i++) {
        sum += turns->turn[i];
    }
    return sum / 20.0f;
}

// The average of the last six places of the stick.
s32 bobsledRun_StickSmooth(omObjData *obj) {
    BobsledStickWork *work = obj->data;
    s32 sumX;
    s16 sumY;
    s16 x;
    u8 i;

    sumY = 0;
    sumX = 0;
    for (i = 0; i < 6; i++) {
        sumX += work->history[i] >> 16;
        sumY += work->history[i];
    }
    sumX <<= 16;
    x = (sumX >> 16) / 6;
    sumY /= 6;
    return (x << 16) | (sumY & 0xFFFF);
}

// Shows the parts of the course in the half of the screen whose sled is near.
void bobsledRun_CourseLayerSet(void) {
    s32 masks[2] = { 1, 2 };
    omObjData *course;
    omObjData *sled;
    f32 start;
    f32 end;

    f32 position;
    s32 isAfter;
    s32 isBefore;
    s16 layer;
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        course = MgFloorObjs[i];
        layer = 0;
        start = bobsledRun_LayerStart[i];
        end = bobsledRun_LayerEnd[i];
        for (j = 0; j < 2; j++) {
            sled = MgPlayerObjs[j];
            position = bobsledRun_Sleds[j].progress;
            isAfter = position >= start;
            isBefore = position < end;
            if (isAfter & isBefore) {
                // always true: the progress is between 0 and 1
                if (bobsledRun_Sleds[j].progress < 50.0f) {
                    MgPlayerHitFlagSet(sled, i, 2);
                    layer |= masks[j];
                }
            } else {
                MgPlayerHitFlagSet(sled, i, 1);
            }
        }
        Hu3DModelCameraSet(course->model[0], layer);
    }
}

// Turns a sled and keeps it on the slope.
void bobsledRun_SledTurn(omObjData *obj, Vec *normal, f32 turn) {
    MgPlayerData *work = obj->data;
    s32 team = work->playerNo;
    f32 angle;

    work->angle += turn;
    angle = work->angle - 90.0f;
    angle = MgDirDot(normal->x, normal->z, sindf(angle), cosdf(angle));
    if (angle > 0.7f) {
        turn += 1.0f;
        work->angle -= turn;
    } else if (angle < -0.7f) {
        turn = fabs(turn) + 1.0;
        work->angle += turn;
    }
    work->angle = HuAngleWrap(work->angle);
    bobsledRun_Sleds[team].unk08[0] = angle;
}

// Shows a time: minutes, seconds and hundredths.
void bobsledRun_TimerDigitsSet(s16 index, s16 time) {
    s16 grp = bobsledRun_TimerGroups[index];
    s16 digit;
    s16 rem;

    SprAttrReset(grp, 0, HUSPR_ATTR_DISPOFF);
    digit = time / 3600;
    HuSprAnmSet(grp, 0, digit, 0);
    HuSprAnmModeSet(grp, 0, HUSPR_ANM_FRAMES);
    time -= digit * 3600;
    SprAttrReset(grp, 1, HUSPR_ATTR_DISPOFF);
    HuSprAnmSet(grp, 1, 10, 0);
    HuSprAnmModeSet(grp, 1, HUSPR_ANM_FRAMES);
    SprAttrReset(grp, 2, HUSPR_ATTR_DISPOFF);
    digit = time / 600;
    HuSprAnmSet(grp, 2, digit, 0);
    HuSprAnmModeSet(grp, 2, HUSPR_ANM_FRAMES);
    time -= digit * 600;
    digit = time / 60;
    rem = digit;
    SprAttrReset(grp, 3, HUSPR_ATTR_DISPOFF);
    HuSprAnmSet(grp, 3, rem, 0);
    HuSprAnmModeSet(grp, 3, HUSPR_ANM_FRAMES);
    rem = time * 100 / 60 - digit * 100;
    SprAttrReset(grp, 4, HUSPR_ATTR_DISPOFF);
    HuSprAnmSet(grp, 4, 11, 0);
    HuSprAnmModeSet(grp, 4, HUSPR_ANM_FRAMES);
    SprAttrReset(grp, 5, HUSPR_ATTR_DISPOFF);
    digit = rem / 10;
    HuSprAnmSet(grp, 5, digit, 0);
    HuSprAnmModeSet(grp, 5, HUSPR_ANM_FRAMES);
    digit = rem % 10;
    SprAttrReset(grp, 6, HUSPR_ATTR_DISPOFF);
    HuSprAnmSet(grp, 6, digit, 0);
    HuSprAnmModeSet(grp, 6, HUSPR_ANM_FRAMES);
}

// Loads the digits.
void bobsledRun_TimerAnimLoad(void) {
    void *data;

    data = DataRead(0x87);
    bobsledRun_TimerAnim = SprAnimRead(data);
    DataClose(data);
}

// Loads the green digits for the record.
void bobsledRun_RecordAnimLoad(void) {
    void *data;

    data = DataRead(0x87);
    bobsledRun_RecordAnim = SprAnimRead(data);
    DataClose(data);
    espFilePaletteScale(bobsledRun_RecordAnim, 0.0f, 1.0f, 0.0f);
}

// Makes the sprites of the time.
s16 bobsledRun_TimerSprCreate(s32 x, s32 y) {
    s16 grp;
    s16 pos;
    s16 i;

    grp = bobsledRun_TimerGroups[0] = SprCreate(7, 5);
    SprAnimSet(grp, 0, bobsledRun_TimerAnim, 0);
    SprAttrReset(grp, 0, 0xFFFF);
    SprAttrSet(grp, 0, 0x8000);
    SprPosSet(grp, 0, x - 16, y);
    SprPrioSet(grp, 0, 1);
    pos = 4;
    for (i = 1; i < 7; i++) {
        SprPrioSet(grp, i, 1);
        SprAnimSet(grp, i, bobsledRun_TimerAnim, 0);
        SprPosSet(grp, i, pos, 0);
        SprAttrReset(grp, i, 0xFFFF);
        SprAttrSet(grp, i, 0x8000);
        if (i == 3) {
            pos += 8;
        } else {
            pos += 12;
        }
        HuSprParentSet(grp, i, 0);
    }
    SprAttrReset(grp, 2, 0x8000);
    return grp;
}

// Makes the sprites of the record.
s16 bobsledRun_RecordSprCreate(s32 x, s32 y) {
    s16 grp;
    s16 pos;
    s16 i;

    grp = bobsledRun_TimerGroups[1] = SprCreate(7, 5);
    SprAnimSet(grp, 0, bobsledRun_RecordAnim, 0);
    SprAttrReset(grp, 0, 0xFFFF);
    SprAttrSet(grp, 0, 0x8000);
    SprPosSet(grp, 0, x - 16, y);
    SprPrioSet(grp, 0, 1);
    pos = 4;
    for (i = 1; i < 7; i++) {
        SprPrioSet(grp, i, 1);
        SprAnimSet(grp, i, bobsledRun_RecordAnim, 0);
        SprPosSet(grp, i, pos, 0);
        SprAttrReset(grp, i, 0xFFFF);
        SprAttrSet(grp, i, 0x8000);
        if (i == 3) {
            pos += 8;
        } else {
            pos += 12;
        }
        HuSprParentSet(grp, i, 0);
    }
    SprAttrReset(grp, 2, 0x8000);
    return grp;
}

// Reads the input of both players of a sled, or makes it for computer players, and runs the sled. In the tunnels the dark models are shown.
void bobsledRun_DriverMain(omObjData *obj) {
    s32 no;
    s32 port1;
    s32 port2;
    s32 button1;
    s32 trigger1;
    s32 stickX1;
    s32 stickY1;
    s32 button2;
    s32 trigger2;
    s32 stickX2;
    s32 stickY2;
    s32 player1;
    s32 player2;

    no = ((s8 *) obj->data)[0x58];
    port1 = bobsledRun_Sleds[no].playerPort;
    port2 = bobsledRun_Sleds[no].partnerPort;
    trigger1 = ContBtnTrg[port1];
    button1 = ContBtn[port1];
    stickX1 = ContStkX[port1];
    stickY1 = ContStkY[port1];
    trigger2 = ContBtnTrg[port2];
    button2 = ContBtn[port2];
    stickX2 = ContStkX[port2];
    stickY2 = ContStkY[port2];
    switch (mgPlayStat) {
    case 0:
    case 1:
        player1 = bobsledRun_Sleds[no].player;
        player2 = bobsledRun_Sleds[no].partner;
        if (GwPlayer[player1].flags & 1) {
            ContStkY[port1] = 0;
            ContStkX[port1] = 0;
            ContBtnTrg[port1] = 0;
            ContBtn[port1] = 0;
            bobsledRun_ComMain(obj, player1, port1);
        }
        if (GwPlayer[player2].flags & 1) {
            ContStkY[port2] = 0;
            ContStkX[port2] = 0;
            ContBtnTrg[port2] = 0;
            ContBtn[port2] = 0;
            bobsledRun_ComMain(obj, player2, port2);
        }
        if (bobsledRun_Sleds[no].mode == 4) {
            if (bobsledRun_Tunnel1.top > obj->trans.y && bobsledRun_Tunnel1.bottom < obj->trans.y) {
                if (obj->model[0] != bobsledRun_Sleds[no].rideDarkModel) {
                    obj->model[0] = bobsledRun_Sleds[no].rideDarkModel;
                    Hu3DModelAttrChange(bobsledRun_Sleds[no].rideModel, 4, 4);
                    Hu3DModelAttrChange(bobsledRun_Sleds[no].rideDarkModel, 4, 0);
                    MgPlayerMotionForce((s32) obj, 0);
                    obj->model[4] = bobsledRun_Sleds[no].sledDarkModel;
                    Hu3DModelAttrChange(bobsledRun_Sleds[no].sledModel, 4, 4);
                    Hu3DModelAttrChange(bobsledRun_Sleds[no].sledDarkModel, 4, 0);
                    obj->model[3] = bobsledRun_Sleds[no].snowDarkModel;
                    Hu3DModelAttrChange(bobsledRun_Sleds[no].snowModel, 4, 4);
                    Hu3DModelAttrChange(bobsledRun_Sleds[no].snowDarkModel, 4, 0);
                    Hu3DMotionTimeSet(bobsledRun_Sleds[no].snowDarkModel, Hu3DMotionTimeGet(bobsledRun_Sleds[no].snowModel));
                    HmfModelData[bobsledRun_Sleds[no].snowDarkModel].hmf->colorMotion->time = HmfModelData[bobsledRun_Sleds[no].snowModel].hmf->colorMotion->time;
                }
            } else if (bobsledRun_Tunnel2.top > obj->trans.y && bobsledRun_Tunnel2.bottom < obj->trans.y) {
                if (obj->model[0] != bobsledRun_Sleds[no].rideDarkModel) {
                    obj->model[0] = bobsledRun_Sleds[no].rideDarkModel;
                    Hu3DModelAttrChange(bobsledRun_Sleds[no].rideModel, 4, 4);
                    Hu3DModelAttrChange(bobsledRun_Sleds[no].rideDarkModel, 4, 0);
                    MgPlayerMotionForce((s32) obj, 0);
                    obj->model[4] = bobsledRun_Sleds[no].sledDarkModel;
                    Hu3DModelAttrChange(bobsledRun_Sleds[no].sledModel, 4, 4);
                    Hu3DModelAttrChange(bobsledRun_Sleds[no].sledDarkModel, 4, 0);
                    obj->model[3] = bobsledRun_Sleds[no].snowDarkModel;
                    Hu3DModelAttrChange(bobsledRun_Sleds[no].snowModel, 4, 4);
                    Hu3DModelAttrChange(bobsledRun_Sleds[no].snowDarkModel, 4, 0);
                    Hu3DMotionTimeSet(bobsledRun_Sleds[no].snowDarkModel, Hu3DMotionTimeGet(bobsledRun_Sleds[no].snowModel));
                    HmfModelData[bobsledRun_Sleds[no].snowDarkModel].hmf->colorMotion->time = HmfModelData[bobsledRun_Sleds[no].snowModel].hmf->colorMotion->time;
                }
            } else if (obj->model[0] == bobsledRun_Sleds[no].rideDarkModel) {
                obj->model[0] = bobsledRun_Sleds[no].rideModel;
                Hu3DModelAttrChange(bobsledRun_Sleds[no].rideModel, 4, 0);
                Hu3DModelAttrChange(bobsledRun_Sleds[no].rideDarkModel, 4, 4);
                MgPlayerMotionForce((s32) obj, 0);
                obj->model[4] = bobsledRun_Sleds[no].sledModel;
                Hu3DModelAttrChange(bobsledRun_Sleds[no].sledModel, 4, 0);
                Hu3DModelAttrChange(bobsledRun_Sleds[no].sledDarkModel, 4, 4);
                obj->model[3] = bobsledRun_Sleds[no].snowModel;
                Hu3DModelAttrChange(bobsledRun_Sleds[no].snowModel, 4, 0);
                Hu3DModelAttrChange(bobsledRun_Sleds[no].snowDarkModel, 4, 4);
                Hu3DMotionTimeSet(bobsledRun_Sleds[no].snowModel, Hu3DMotionTimeGet(bobsledRun_Sleds[no].snowDarkModel));
                HmfModelData[bobsledRun_Sleds[no].snowModel].hmf->colorMotion->time = HmfModelData[bobsledRun_Sleds[no].snowDarkModel].hmf->colorMotion->time;
            }
        }
    case 2:
    case 3:
        bobsledRun_SledMain(obj);
        break;
    }
    ContBtnTrg[port1] = trigger1;
    ContBtn[port1] = button1;
    ContStkX[port1] = stickX1;
    ContStkY[port1] = stickY1;
    ContBtnTrg[port2] = trigger2;
    ContBtn[port2] = button2;
    ContStkX[port2] = stickX2;
    ContStkY[port2] = stickY2;
}

// Lets snow fly up behind a sled.
void bobsledRun_SnowSet(omObjData *obj, s16 power, f32 minSpeed, f32 angle, f32 x, f32 y, f32 z) {
    MgPlayerData *work = obj->data;
    s32 model = obj->model[3];
    f32 scale;
    f32 rate;

    if (power > 20 && work->speed > minSpeed) {
        x += bobsledRun_SledDirs[work->playerNo].x * 220.0f;
        y += bobsledRun_SledDirs[work->playerNo].y * 220.0f;
        z += bobsledRun_SledDirs[work->playerNo].z * 220.0f;
        scale = work->speed / 100.0f;
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        rate = 2.0f * power / 60.0f;
        if (rate > 2.0f) {
            rate = 2.0f;
        }
        HmfModelData[model].motionSpeed = rate;
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(model, x, y + 30.0f, z);
        Hu3DModelRotSet(model, 0.0f, angle, 0.0f);
        Hu3DModelScaleSet(model, scale, scale, scale);
        if (work->playerNo == 0) {
            if (bobsledRun_SnowSound1 == -1) {
                bobsledRun_SnowSound1 = HuAudFXPlayPlayerChecked(0x299, work->padNo);
            }
        } else {
            if (bobsledRun_SnowSound2 == -1) {
                bobsledRun_SnowSound2 = HuAudFXPlayPlayerChecked(0x299, work->padNo);
            }
        }
    } else {
        if (Hu3DMotionTimeGet(model) > 32.0f) {
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DMotionTimeSet(model, 0.0f);
            if (HmfModelData[model].hmf->colorMotion != NULL) {
                HmfModelData[model].hmf->colorMotion->time = 0.0f;
            }
        }
        if (work->playerNo == 0) {
            if (bobsledRun_SnowSound1 != -1) {
                HuAudFXStop((s16)bobsledRun_SnowSound1);
                bobsledRun_SnowSound1 = -1;
            }
        } else {
            if (bobsledRun_SnowSound2 != -1) {
                HuAudFXStop((s16)bobsledRun_SnowSound2);
                bobsledRun_SnowSound2 = -1;
            }
        }
    }
}

// Lets the snow start again.
void bobsledRun_SnowLoop(s32 unused, u8 model) {
    if (model != 0) {
        if (Hu3DMotionTimeGet(model) >= Hu3DModelMotionMaxTimeGet(model)) {
            Hu3DMotionTimeSet(model, 32.0f);
            if (HmfModelData[model].hmf->colorMotion != NULL) {
                HmfModelData[model].hmf->colorMotion->time = HmfModelData[model].hmf->colorMotion->length * 0.6f;
            }
        }
    }
}

// MgPlayerData as SledEnd uses it.
typedef struct SledEndWork {
    /* 0x00 */ char unk_00[0x38];
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk_44[0xC];
    /* 0x50 */ u16 stateFlags;
    /* 0x52 */ char unk_52[0x6];
    /* 0x58 */ s8 playerNo;
} SledEndWork;

// A sled after the race: the winner turns and stops, the loser slides on and bumps into the wall.
void bobsledRun_SledEnd(omObjData *obj) {
    SledEndWork *work;
    f32 x;
    f32 y;
    f32 z;
    f32 speed;
    f32 tilt;
    f32 fall;
    f32 height;
    omObjData *otherObj;
    s32 no;

    work = obj->data;
    no = work->playerNo;
    x = obj->trans.x;
    y = obj->trans.y;
    z = obj->trans.z;
    tilt = MgFloorPushX = MgFloorPushZ = 0.0f;
    if (bobsledRun_WinnerNo == no) {
        speed = work->speed;
        tilt = -bobsledRun_Sleds[no].turn * 3.0f;
        if (speed != MgSpeedStop) {
            speed -= bobsledRun_Sleds[no].turn * 0.06f;
            if (speed < 1.0f) {
                work->speed = MgSpeedStop;
                speed = MgSpeedStop;
            }
            work->speed = speed;
        }
        height = bobsledRun_SledFloorStandCheck(obj, work->angle, x, y, z);
        if (height != 65536.0f) {
            y = height;
            bobsledRun_SnowSet(obj, 100, 60.0f, tilt + work->angle, x, height, z);
        }
        x += sindf(work->angle) * speed + MgFloorPushX;
        z += cosdf(work->angle) * speed + MgFloorPushZ;
        HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx[0], 0.0f, tilt + work->angle, 0.0f);
        HuMtxRotXYZF(HmfModelData[obj->model[4]].mtx[0], 0.0f, tilt + work->angle, 0.0f);
        Hu3DModelRotSet(obj->model[4], obj->rot.x, obj->rot.y, obj->rot.z);
        bobsledRun_SledDirs[no].x = sindf(work->angle + 180.0f - tilt);
        bobsledRun_SledDirs[no].y = 0.0f;
        bobsledRun_SledDirs[no].z = cosdf(work->angle + 180.0f - tilt);
        HuVecNormalizeCheck((s32) &bobsledRun_SledDirs[no]);
        MgObjTransSet((s32) obj, x, y, z);
        Hu3DModelPosSet(obj->model[4], x, y, z);
        height = obj->trans.y + (200.0f - (bobsledRun_Sleds[no].turn * 5.0f + work->speed));
        speed = work->speed * 2.0f;
        CRotM[no].y = work->angle + bobsledRun_Sleds[no].turn + 180.0f;
        CenterM[no].x = obj->trans.x - sindf(work->angle) * speed;
        CenterM[no].z = obj->trans.z - cosdf(work->angle) * speed;
        if (speed != 0.0f) {
            CenterM[no].y = height;
            CZoomM[no] = work->speed + 300.0f + bobsledRun_Sleds[no].turn;
        }
        bobsledRun_Sleds[no].turn *= 1.15f;
        if (bobsledRun_Sleds[no].turn > 30.0f) {
            MgPlayerMotionSet(obj, 0xD);
            bobsledRun_Sleds[no].mode = 5;
            bobsledRun_Sleds[no].turn = 30.0f;
        }
    } else {
        speed = work->speed;
        switch (bobsledRun_Sleds[no].mode) {
        case 6:
            fall = work->velY;
            if (fall > MgFallTimeMax) {
                fall = MgFallTimeMax;
            }
            y += fall * fall * ((work->velY >= 0.0f) ? -35.0f : 35.0f);
            if (!(work->stateFlags & 0x80)) {
                work->velY += 0.16f;
                if (work->velY >= MgJumpSpeed * 0.6f) {
                    work->stateFlags |= 0x80;
                    work->velY = -MgJumpSpeed * 0.6f;
                }
            } else {
                work->velY += 0.16f;
                if (work->velY >= MgJumpSpeed * 0.6f) {
                    bobsledRun_Sleds[no].mode = 7;
                    work->speed = MgSpeedStop;
                    MgPlayerMotionSet(obj, 0xE);
                    work->angle += -240.0f;
                }
            }
            break;
        case 7:
            break;
        default:
            tilt = -bobsledRun_Sleds[no].turn;
            if (speed != MgSpeedStop) {
                if (bobsledRun_Sleds[no].turn < 8.0f) {
                    if (bobsledRun_WinnerNo != -1) {
                        otherObj = MgPlayerObjs[bobsledRun_WinnerNo];
                    } else if (no != 0) {
                        otherObj = MgPlayerObjs[0];
                    } else {
                        otherObj = MgPlayerObjs[1];
                    }
                    if (otherObj->trans.z < obj->trans.z) {
                        work->angle += bobsledRun_Sleds[no].turn;
                    } else {
                        work->angle -= bobsledRun_Sleds[no].turn;
                    }
                }
                speed -= bobsledRun_Sleds[no].turn * 0.02f;
                if (speed < 1.0f) {
                    work->speed = MgSpeedStop;
                    speed = MgSpeedStop;
                }
                work->speed = speed;
            }
            height = bobsledRun_SledFloorStandCheck(obj, work->angle, x, y, z);
            if (height != 65536.0f) {
                y = height;
                if (MgWallHitNum != 0) {
                    Hu3DModelAttrChange(obj->model[0], 4, 4);
                    obj->model[0] = bobsledRun_Sleds[no].playerModel;
                    Hu3DModelAttrChange(obj->model[0], 4, 0);
                    MgPlayerMotionSet(obj, 9);
                    work->angle += 60.0f;
                    work->speed = -14.0f;
                    work->velY = -MgJumpSpeed * 0.6f;
                    bobsledRun_Sleds[no].mode = 6;
                }
            }
            break;
        }
        bobsledRun_SnowSet(obj, 30, 50.0f, work->angle - tilt, x, y, z);
        x += sindf(work->angle) * speed + MgFloorPushX;
        z += cosdf(work->angle) * speed + MgFloorPushZ;
        HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx[0], 0.0f, work->angle, 0.0f);
        bobsledRun_SledDirs[no].x = sindf(work->angle + 180.0f);
        bobsledRun_SledDirs[no].y = 0.0f;
        bobsledRun_SledDirs[no].z = cosdf(work->angle + 180.0f);
        HuVecNormalizeCheck((s32) &bobsledRun_SledDirs[no]);
        MgObjTransSet((s32) obj, x, y, z);
        if (bobsledRun_Sleds[no].mode == 4) {
            HuMtxRotXYZF(HmfModelData[obj->model[4]].mtx[0], 0.0f, work->angle, 0.0f);
            Hu3DModelRotSet(obj->model[4], obj->rot.x, obj->rot.y, obj->rot.z);
            Hu3DModelPosSet(obj->model[4], x, y, z);
            height = obj->trans.y + (200.0f - (bobsledRun_Sleds[no].turn * 3.0f + work->speed));
            speed = work->speed * 2.0f;
            CRotM[no].y = work->angle + 180.0f;
            CenterM[no].x = obj->trans.x - sindf(work->angle) * speed;
            CenterM[no].z = obj->trans.z - cosdf(work->angle) * speed;
            if (speed != 0.0f) {
                CenterM[no].y = height;
                CZoomM[no] = work->speed + 300.0f + bobsledRun_Sleds[no].turn * 3.0f;
            }
        } else if (bobsledRun_Sleds[no].mode == 6) {
            HmfModelData[obj->model[4]].posY = obj->trans.y;
        }
        bobsledRun_Sleds[no].turn *= 1.07;
        if (bobsledRun_Sleds[no].turn > 40.0f) {
            bobsledRun_Sleds[no].turn = 40.0f;
        }
    }
    MgPlayerMotionUpdate(obj);
    bobsledRun_SnowLoop(no, obj->model[3]);
    bobsledRun_SledLayerSet(obj);
}

// Runs the player at the back of a sled.
void bobsledRun_PartnerMain(omObjData *obj) {
    f32 *work;
    omObjData *other;
    s32 no;
    f32 angle;
    f32 dist;
    f32 time;

    work = obj->data;
    no = ((s8 *) work)[0x58];
    if (no == 0) {
        other = MgPlayerObjs[0];
    } else {
        other = MgPlayerObjs[1];
    }
    work = other->data;
    angle = work[0xF];
    switch (bobsledRun_Sleds[no].mode) {
    case 2:
        MgPlayerMotionSet(obj, 6);
        break;
    case 3:
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        obj->model[0] = bobsledRun_Sleds[no].partnerRideModel;
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        MgPlayerMotionSwap(obj, 0x23, 0);
        MgPlayerMotionSet(obj, 0);
        break;
    case 1:
        MgPlayerMotionSet(obj, 1);
        break;
    case 5:
        MgPlayerMotionSet(obj, 0xD);
        break;
    case 6:
        Hu3DModelAttrChange(bobsledRun_Sleds[no].partnerRideModel, 4, 4);
        obj->model[0] = bobsledRun_Sleds[no].partnerModel;
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        MgPlayerMotionSet(obj, 9);
        obj->trans.y = other->trans.y;
        break;
    case 7:
        obj->trans.y = other->trans.y;
        MgPlayerMotionSet(obj, 0xE);
        break;
    case 4:
        if ((bobsledRun_Tunnel1.top > obj->trans.y) && (bobsledRun_Tunnel1.bottom < obj->trans.y)) {
            obj->model[0] = bobsledRun_Sleds[no].partnerDarkModel;
            Hu3DModelAttrChange(bobsledRun_Sleds[no].partnerRideModel, 4, 4);
            Hu3DModelAttrChange(bobsledRun_Sleds[no].partnerDarkModel, 4, 0);
        } else if ((bobsledRun_Tunnel2.top > obj->trans.y) && (bobsledRun_Tunnel2.bottom < obj->trans.y)) {
            obj->model[0] = bobsledRun_Sleds[no].partnerDarkModel;
            Hu3DModelAttrChange(bobsledRun_Sleds[no].partnerRideModel, 4, 4);
            Hu3DModelAttrChange(bobsledRun_Sleds[no].partnerDarkModel, 4, 0);
        } else {
            obj->model[0] = bobsledRun_Sleds[no].partnerRideModel;
            Hu3DModelAttrChange(bobsledRun_Sleds[no].partnerRideModel, 4, 0);
            Hu3DModelAttrChange(bobsledRun_Sleds[no].partnerDarkModel, 4, 4);
        }
        break;
    }
    if ((bobsledRun_Sleds[no].state == 2) && (bobsledRun_WinnerNo == no)) {
        angle -= bobsledRun_Sleds[no].turn * 4.0f;
    }
    if (bobsledRun_Sleds[no].mode >= 6) {
        obj->trans.x += sindf(work[0xF] + 200.0f) * work[0x10];
        obj->trans.z += cosdf(work[0xF] + 200.0f) * work[0x10];
        HuMtxRotXYZF(&HmfModelData[obj->model[0]].mtx, 0.0f, angle, 0.0f);
    } else {
        dist = -80.0f;
        if (bobsledRun_Sleds[no].mode == 2) {
            time = Hu3DMotionShiftTimeGet(obj->model[0]);
            if (time == -1.0f) {
                time = Hu3DMotionTimeGet(obj->model[0]);
            }
            dist = time + -120.0f;
            if (dist < -80.0f) {
                dist = -80.0f;
            }
        } else if (bobsledRun_Sleds[no].mode < 2) {
            dist = -120.0f;
        }
        obj->trans.x = (sindf(angle) * dist) + other->trans.x;
        obj->trans.y = (work[0x22] * 10.0f) + other->trans.y;
        obj->trans.z = (cosdf(angle) * dist) + other->trans.z;
        obj->rot.x = work[0x24];
        obj->rot.z = work[0x26];
        HuMtxRotXYZF(&HmfModelData[obj->model[0]].mtx, 0.0f, angle, 0.0f);
        if (bobsledRun_Sleds[((s8 *) work)[0x58]].fallTimer > 40) {
            obj->func_ptr = NULL;
            Hu3DModelAttrChange(obj->model[0], 4, 4);
        }
    }
    MgPlayerMotionUpdate(obj);
    bobsledRun_PartnerLayerSet(obj);
}
