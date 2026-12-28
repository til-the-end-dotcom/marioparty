// Chance Time: the event itself, the players and the trade.
// The player hits three wheels from below. They choose two players and what goes from one to the other: coins, stars or their places. Then the coins
// or stars fly.
// Bowser's Chance Time uses the same code, with Bowser and another wheel on the right. The counterpart in Mario Party 2 is ovl_34_ChanceTime.
#include "ChanceTime.h"

extern const char chanceTime_FaceTexName3[];
extern const char chanceTime_FaceTexName2[];
extern const char chanceTime_FaceTexName1[];
extern const char chanceTime_FaceTexName0[];
extern const char chanceTime_NameDonkey[];
extern const char chanceTime_NameWario[];
extern const char chanceTime_NameYoshi[];
extern const char chanceTime_NamePeach[];
extern const char chanceTime_NameLuigi[];
extern const char chanceTime_NameMario[];
extern const char chanceTime_UnitNone[];
extern const char chanceTime_UnitCoins[];
extern const char chanceTime_UnitStars[];

s8 chanceTime_IsKoopaTime = 0; // Bowser's Chance Time
s8 chanceTime_IsHitReady = 1; // the player was on the ground since the last hit
s8 chanceTime_HostState = 0;
s8 chanceTime_IsHostReady = 0;
s8 chanceTime_IsTradeOn = 0;
s8 chanceTime_IsTradeDone = 0;
s8 chanceTime_NothingKind = 0; // 0: coins, 1: stars
s8 chanceTime_KoopaState = 0;
s8 chanceTime_IsPadLocked = 0; // the game moves the player
s8 chanceTime_IsStarGiven = 1;

Vec chanceTime_WalkPos[] = { // 0 and 1: Bowser, 2 and 3: the host, 4 and 5: the other players
    { 400.0f, 0.0f, 1520.0f },
    { 90.0f, 0.0f, 1520.0f },
    { -250.0f, 0.0f, 1700.0f },
    { -125.0f, 0.0f, 1550.0f },
    { -325.0f, 0.0f, 1300.0f },
    { -90.0f, 0.0f, 1480.0f },
};

WalkPoint chanceTime_WalkLeftPos = { -140.0f, { 0 }, 1500.0f };
u32 chanceTime_IntroTime = 0;
s32 chanceTime_IsLanded = 0;
s8 chanceTime_IsResultStart = 0;
s8 chanceTime_IsExitFadeOn = 0;
s8 chanceTime_IsExitStart = 0;
s8 chanceTime_IsTitleSoundOn = 0;
s8 chanceTime_IsTitleGrown = 0;
f32 chanceTime_TitleAngle = 0.0f;
s16 chanceTime_TitleAlpha = 255;
u16 chanceTime_IsComOrderSet = 0;
s16 chanceTime_LastButtons = 0;
u8 chanceTime_ComWheelNo = 0;
u16 chanceTime_IsUnderWheel = 0;
s8 chanceTime_WalkMiddleStep = 0;
s8 chanceTime_WalkOutStep = 0;
s8 chanceTime_WalkLeftStep = 0;
s32 chanceTime_WalkLeftTime = 0;
s32 chanceTime_HostTime = 0;
s32 chanceTime_HostStep = 0;
s8 chanceTime_IsLeftArrived = 0;
s8 chanceTime_IsRightArrived = 0;
omObjData*chanceTime_FlagObj = NULL;
u32 chanceTime_FlagModel = 0xFFFFFFFF;
s8 chanceTime_IsCoinGiveOn = 0;
f32 chanceTime_CoinGiveRot = 0.0f;
s8 chanceTime_IsCoinSwapOn = 0;
u8 D_80101295_ChanceTime = 0;
s16 D_80101296_ChanceTime = 0;
s8 chanceTime_IsRightCoinsAdded = 0;
s8 chanceTime_IsLeftCoinsAdded = 0;
f32 chanceTime_CoinSwapRot = 0.0f;
s8 chanceTime_TradeStep = 0;
s32 chanceTime_TradeWait = 0;
s32 chanceTime_KoopaTime = 0;
s32 chanceTime_KoopaStep = 0;
u16 chanceTime_IsWheelDone[3] = { 0 };
s8 chanceTime_IsWheelStart = 0;
s16 chanceTime_LeftHitItem = 0;
s16 chanceTime_MiddleHitItem = 0;
s16 chanceTime_RightHitItem = 0;
s8 chanceTime_IsWheelSoundOn[3] = { 0 };
s16 chanceTime_LeftWheelSound = 0;
s16 chanceTime_MiddleWheelSound = 0;
s16 chanceTime_RightWheelSound = 0;
WheelStateSet chanceTime_WheelStates = { 0, 0, 0 }; // 1: turns, 2: was hit
s8 chanceTime_WheelSpeedNo = 0; // wheels that were hit
f32 chanceTime_WheelSpeeds[] = { 10.0f, 20.0f };
f32 chanceTime_KoopaWheelSpeed = 40.0f;
u8 chanceTime_LeftPlayer = 255;
u8 chanceTime_RightPlayer = 255;
// 0 and 1: a star; 2, 3: 10 coins; 4: all coins; 5, 6: 20 coins; 7, 8: 30 coins; 9: places; 10: all stars. Of two numbers the first is from left to
// right
u8 chanceTime_TradeNo = 255;

s32 chanceTime_FaceTexNames[] = {
    (s32) chanceTime_FaceTexName0, (s32) chanceTime_FaceTexName1, (s32) chanceTime_FaceTexName2,
    (s32) chanceTime_FaceTexName3,
};

s16 chanceTime_IsLeftHit = 0;
s16 chanceTime_IsLeftStopped = 0;
s16 chanceTime_IsMiddleHit = 0;
s16 chanceTime_IsMiddleStopped = 0;
u8 chanceTime_Trades[] = { 3, 0, 6, 4, 8, 2, 1, 5, 7, 10, 3, 0, 6, 4, 8, 2, 1, 5, 7, 0 };
u8 chanceTime_KoopaTrades[] = { 2, 5, 7, 2, 5, 7 };
s16 chanceTime_IsRightHit = 0;
s16 chanceTime_IsRightStopped = 0;
s16 chanceTime_IsKoopaWheelHit = 0;
s16 D_8010131C_ChanceTime = 0;
s16 D_8010131E_ChanceTime = 0;
s8 chanceTime_IsMessDone = 0;
CoinChange chanceTime_CoinChanges = { 0, 0 };
StarChange chanceTime_StarChanges = { 0, 0 };
s8 chanceTime_IsExitFade = 0;

s32*chanceTime_CharacterNames[] = {
    &chanceTime_NameMario, &chanceTime_NameLuigi, &chanceTime_NamePeach, &chanceTime_NameYoshi,
    &chanceTime_NameWario, &chanceTime_NameDonkey,
};

s32 chanceTime_UnitNames = (s32) &chanceTime_UnitStars; // the next two belong to this list
void *chanceTime_UnitNameCoins = &chanceTime_UnitCoins;
void *chanceTime_UnitNameNone = &chanceTime_UnitNone;
s32 D_80101354_ChanceTime[3] = { 0 };
s8 chanceTime_IsStageSet = 0;
u8 D_80101361_ChanceTime = 0;
s16 D_80101362_ChanceTime = 0;
s32 D_80101364_ChanceTime[3] = { 0 };
s8 chanceTime_IsStarTradeDone = 0;
MBTrail *chanceTime_StarTrail = NULL;
s8 chanceTime_IsStarGiveOn = 0;
s8 chanceTime_IsStarSwapOn = 0;

// Sets up the game.
void chanceTime_OvlEntry(void) {
    s16 j;
    s16 other;

    for (j = 0; j < MAX_PLAYERS; j++) {
        if (GwPlayer[j].group == 0) {
            break;
        }
    }
    switch (j) {
        case 1:
            chanceTime_PlayerOrder[0] = 1;
            break;
        case 2:
            chanceTime_PlayerOrder[0] = 2;
            break;
        case 3:
            chanceTime_PlayerOrder[0] = 3;
            break;
        case 0:
        default:
            chanceTime_PlayerOrder[0] = 0;
            break;
    }
    for (j = 1, other = 0; j < MAX_PLAYERS; j++, other++) {
        if (chanceTime_PlayerOrder[0] == other) {
            other++;
        }
        chanceTime_PlayerOrder[j] = other;
    }
    Hu3DAnimInit(10);
    Hu3DGridHitListInit(&MgHitList, 64);
    HmfSprInit(60);
    omInitObjMan(40, 60);
    HuWinInit();
    omSysObjInit();
    MBStatusDuelMapInit(-1, -1);
    omCameraInit(1);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -72.0f, 16.0f, 94.0f);
    omSysPauseEnableFlag = 1;
    chanceTime_IsKoopaTime = _CheckFlag(FLAG_BOWSER_GAME);
    ScissorSet(0, 0.0f, 0.0f, 319.0f, 239.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 20.0f, 80.0f, 8000.0f);
    LoadBackgroundData(D_FE2310);
    MBBoardBackCreate();
    MgPlayStatInitSet();
    MgPlayStatUpdate();
    MgPhysicsInit();
    MgShadowTypeSet(1);
    GMesPreload(chanceTime_IsKoopaTime == 0 ? "\x82\x62\x82\x67\x82\x60\x82\x6D\x82\x62\x82\x64\x82\x73\x82\x68\x82\x6C\x82\x64" : "\x82\x62\x82\x67\x82\x60\x82\x6D\x82\x62\x82\x64\x82\x73\x82\x68\x82\x6C\x82\x64\x81\x48", 1); // "ＣＨＡＮＣＥＴＩＭＥ"
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    if (chanceTime_IsKoopaTime == 0) {
        omAddObj(1, 10, 5, -1, chanceTime_HostInit);
    } else {
        omAddObj(1, 10, 10, -1, chanceTime_KoopaInit);
    }
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 0, 0, -1, chanceTime_StageInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(12, 0, 0, -1, chanceTime_GroundInit);
    chanceTime_WheelModelLoad();
    chanceTime_WheelObjs[0] = omAddObj(12, 2, 0, -1, chanceTime_LeftWheelInit);
    chanceTime_WheelObjs[1] = omAddObj(12, 2, 0, -1, chanceTime_MiddleWheelInit);
    if (chanceTime_IsKoopaTime == 0) {
        chanceTime_WheelObjs[2] = omAddObj(12, 2, 0, -1, chanceTime_RightWheelInit);
    } else {
        chanceTime_WheelObjs[2] = omAddObj(12, 2, 0, -1, chanceTime_KoopaWheelInit);
    }
    omAddObj(5, 4, 0, -1, chanceTime_WheelShadowInit);
    omAddObj(0, 0, 0, -1, chanceTime_GameMain);
    chanceTime_TradeObj = omAddObj(5, 50, 0, -1, chanceTime_TradeInit);
    omAddObj(0, 0, 0, -1, chanceTime_ExitMain);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(10, 9, 43, -1, chanceTime_PlayerInit);
    SetFadeInTypeAndTime(chanceTime_IsKoopaTime == 0 ? 5 : 3, 16);
}

const char chanceTime_TitleText[] = "\x82\x62\x82\x67\x82\x60\x82\x6D\x82\x62\x82\x64\x81\x40\x82\x73\x82\x68\x82\x6C\x82\x64"; // "ＣＨＡＮＣＥ　ＴＩＭＥ"

// One step of the game: shows the title and waits for the three wheels.
void chanceTime_GameMain(void) {
    WalkPlayer *player;

    MgPlayStatUpdate();
    player = MgPlayerObjs[0]->data;
    switch (mgPlayStat) {
    case 0:
        if (chanceTime_IntroTime == 0) {
            PlayMusic(0x24);
            chanceTime_HostState = 1;
            chanceTime_KoopaState = 1;
            chanceTime_IntroTime++;
        }
        if (chanceTime_IsHostReady == 1) {
            if (chanceTime_IntroTime == 10) {
                if (chanceTime_IsKoopaTime == 0) {
                    chanceTime_TitleMessNo = GMesCreate(7, chanceTime_TitleText, 160, 100, 0.0, 0.0, 1);
                } else {
                    chanceTime_TitleMessNo = GMesCreate(7, "\x82\x62\x82\x67\x82\x60\x82\x6D\x82\x62\x82\x64\x81\x40\x82\x73\x82\x68\x82\x6C\x82\x64\x81\xF3", 160, 100, 0.0, 0.0, 1); // "ＣＨＡＮＣＥ　ＴＩＭＥ♭"
                }
                chanceTime_TitleAngle = 0.0f;
            }
            if (chanceTime_IntroTime >= 11) {
                if (GMesStatAllGet() == 0 || (GMesStatAllGet() & 2)) {
                    chanceTime_IsWheelStart = 1;
                    MgPlayStatGameSet();
                } else {
                    if (chanceTime_IsTitleSoundOn == 0) {
                        PlaySound(0x43B);
                        chanceTime_IsTitleSoundOn = 1;
                    }
                    if (GMesData[chanceTime_TitleMessNo].time + 40 < GMesData[chanceTime_TitleMessNo].maxTime) {
                        if (chanceTime_IsTitleGrown == 0) {
                            GMesData[chanceTime_TitleMessNo].scaleX += 0.3f;
                            GMesData[chanceTime_TitleMessNo].scaleY += 0.3f;
                            if (GMesData[chanceTime_TitleMessNo].scaleX > 1.2) {
                                GMesData[chanceTime_TitleMessNo].scaleX += 1.0f;
                                GMesData[chanceTime_TitleMessNo].scaleY += 1.0f;
                                chanceTime_IsTitleGrown = 1;
                            }
                        } else {
                            GMesData[chanceTime_TitleMessNo].scaleX = cosdf(chanceTime_TitleAngle) * 0.3f + 1.0f;
                            GMesData[chanceTime_TitleMessNo].scaleY = cosdf(chanceTime_TitleAngle) * 0.3f + 1.0f;
                            chanceTime_TitleAngle += 60.0f;
                        }
                    } else if (GMesData[chanceTime_TitleMessNo].time + 20 > GMesData[chanceTime_TitleMessNo].maxTime) {
                        GMesData[chanceTime_TitleMessNo].scaleX = 1.0f;
                        GMesData[chanceTime_TitleMessNo].scaleY = 1.0f;
                        GMesData[chanceTime_TitleMessNo].alpha = chanceTime_TitleAlpha;
                        chanceTime_TitleAlpha -= 12;
                        if (chanceTime_TitleAlpha < 0) {
                            chanceTime_TitleAlpha = 0;
                        }
                    } else {
                        GMesData[chanceTime_TitleMessNo].scaleX = 1.0f;
                        GMesData[chanceTime_TitleMessNo].scaleY = 1.0f;
                    }
                }
            }
            chanceTime_IntroTime++;
        }
        break;
    case 1:
        if (chanceTime_IsWheelDone[0] != 0 && chanceTime_IsWheelDone[1] != 0 && chanceTime_IsWheelDone[2] != 0 && chanceTime_IsResultStart == 0) {
            if (player->velY == 1000.0f && (player->actionFlags & 6) && chanceTime_IsLanded == 0) {
                chanceTime_IsPadLocked = 1;
                MgSeStopAll();
                player->angle = 0.0f;
                ((f32 *) player)[0x10] = 0.0f;
                chanceTime_IsLanded = 1;
            }
            if (chanceTime_IsLanded != 0) {
                chanceTime_HostState = 2;
                chanceTime_KoopaState = 2;
                chanceTime_IsResultStart = 1;
            }
        }
        break;
    case 2:
        MgPlayStatExitSet();
        break;
    case 3:
        MgSeStopAll();
        if (chanceTime_IsExitStart == 0) {
            chanceTime_IsExitStart = 1;
        } else if (chanceTime_IsExitFadeOn == 0) {
            InitFadeOut((chanceTime_IsKoopaTime == 0) ? 5 : 3, 16);
            HuAudSeqFadeOut(0x28);
            chanceTime_IsExitFadeOn = 1;
        } else if (WipeStatGet() == 0) {
            MBStatusClose();
            MBBackKill();
            MBBackClose();
            GMesSprClose();
            HuWinAllKill();
            omOvlReturnEx(1);
        }
        break;
    }
}

// One step of the player; a computer player goes from wheel to wheel.
void chanceTime_PlayerMain(omObjData *self) {
    PlayerWork *player;
    omObjData *obj[4];
    s32 rot[4];
    f32 stickAngle;
    s16 i;
    u16 btn;

    btn = 0;
    stickAngle = -1.0f;
    player = self->data;
    for (i = 0; i < 3; i++) {
        obj[i] = chanceTime_WheelObjs[i];
        rot[i] = *(s32 *) &obj[i]->rot.y;
    }
    chanceTime_SavedButtons[player->padNo] = ContBtn[player->padNo];
    chanceTime_SavedStickX[player->padNo] = ContStkX[player->padNo];
    chanceTime_SavedStickY[player->padNo] = ContStkY[player->padNo];
    chanceTime_SavedButtonsNew[player->padNo] = ContBtnTrg[player->padNo];
    if (GwPlayer[player->playerNo].flags & 1) {
        if (chanceTime_IsComOrderSet == 0) {
            if (chanceTime_IsKoopaTime == 0) {
                chanceTime_ComWheelOrder[2] = 1;
                if (!(guRandom() & 0x10)) {
                    chanceTime_ComWheelOrder[0] = 0;
                    chanceTime_ComWheelOrder[1] = 2;
                } else {
                    chanceTime_ComWheelOrder[0] = 2;
                    chanceTime_ComWheelOrder[1] = 0;
                }
            } else {
                chanceTime_ComWheelOrder[0] = 0;
                chanceTime_ComWheelOrder[1] = 1;
            }
            chanceTime_IsComOrderSet = 1;
        }
        if (mgPlayStat == 1) {
            if (chanceTime_IsKoopaTime == 0) {
                if (chanceTime_IsUnderWheel == 0) {
                    if (chanceTime_ComWheelNo < 3) {
                        s32 dist;

                        stickAngle = (self->trans.x + 1000.0f > chanceTime_WheelObjs[chanceTime_ComWheelOrder[chanceTime_ComWheelNo]]->trans.x + 1000.0f) ? 180.0f : 0.0f;
                        dist = (self->trans.x + 1000.0f) - (chanceTime_WheelObjs[chanceTime_ComWheelOrder[chanceTime_ComWheelNo]]->trans.x + 1000.0f);
                        if (((dist < 0) ? -dist : dist) < 21) {
                            stickAngle = -1.0f;
                            chanceTime_IsUnderWheel = 1;
                            chanceTime_ComWaitTime = 0;
                            chanceTime_ComWait = guRandom() % 30 + 60;
                        }
                    }
                    btn = 0;
                }
                if (chanceTime_IsUnderWheel == 1) {
                    if (chanceTime_ComWaitTime++ > chanceTime_ComWait) {
                        chanceTime_ComWheelNo++;
                        chanceTime_IsUnderWheel = 0;
                        btn = 0x8000;
                    } else {
                        player->angle = 0.0f;
                    }
                }
            } else {
                if (chanceTime_IsUnderWheel == 0) {
                    if (chanceTime_ComWheelNo < 2) {
                        s32 dist;

                        stickAngle = (self->trans.x + 1000.0f > chanceTime_WheelObjs[chanceTime_ComWheelOrder[chanceTime_ComWheelNo]]->trans.x + 1000.0f) ? 180.0f : 0.0f;
                        dist = (self->trans.x + 1000.0f) - (chanceTime_WheelObjs[chanceTime_ComWheelOrder[chanceTime_ComWheelNo]]->trans.x + 1000.0f);
                        if (((dist < 0) ? -dist : dist) < 21) {
                            stickAngle = -1.0f;
                            chanceTime_IsUnderWheel = 1;
                            chanceTime_ComWaitTime = 0;
                            chanceTime_ComWait = guRandom() % 30 + 60;
                        }
                    }
                    btn = 0;
                }
                if (chanceTime_IsUnderWheel == 1) {
                    if (chanceTime_ComWaitTime++ > chanceTime_ComWait) {
                        chanceTime_ComWheelNo++;
                        chanceTime_IsUnderWheel = 0;
                        btn = 0x8000;
                    } else {
                        player->angle = 0.0f;
                    }
                }
            }
            btn |= ContBtn[player->padNo] & 0x7FFF;
            ContBtnTrg[player->padNo] = ContBtn[player->padNo] = btn;
            ContBtnTrg[player->padNo] = btn & (btn ^ chanceTime_LastButtons);
            chanceTime_LastButtons = btn;
            if (stickAngle < 0.0f) {
                ContStkX[player->padNo] = 0;
                ContStkY[player->padNo] = 0;
            } else {
                ContStkX[player->padNo] = cosdf(stickAngle) * 40.0f;
                ContStkY[player->padNo] = -sindf(stickAngle) * 40.0f;
            }
        }
    }
    if (chanceTime_IsPadLocked == 1) {
        ContBtn[player->padNo] = chanceTime_PadButtons[player->padNo];
        ContStkX[player->padNo] = chanceTime_PadStickX[player->padNo];
        ContStkY[player->padNo] = chanceTime_PadStickY[player->padNo];
        ContBtnTrg[player->padNo] = chanceTime_PadButtonsNew[player->padNo];
    }
    MgPlayerMain(self);
    if (self->trans.y <= 0.0f) {
        chanceTime_IsHitReady = 1;
    }
    ContBtn[player->padNo] = chanceTime_SavedButtons[player->padNo];
    ContStkX[player->padNo] = chanceTime_SavedStickX[player->padNo];
    ContStkY[player->padNo] = chanceTime_SavedStickY[player->padNo];
    ContBtnTrg[player->padNo] = chanceTime_SavedButtonsNew[player->padNo];
}

// Sets up the player who takes part.
void chanceTime_PlayerInit(omObjData *obj) {
    s32 charNo;
    s32 dir;
    s32 model;

    charNo = GwPlayer[chanceTime_PlayerOrder[0]].character;
    dir = CharFileNoTbl[charNo].motionDir;
    model = CharFileNoTbl[charNo].model[0];

    if (chanceTime_IsKoopaTime == 0) {
        chanceTime_PlayerSetup(obj, dir, model, chanceTime_PlayerOrder[0], 0.0f, 0, 1400.0f);
    } else {
        chanceTime_PlayerSetup(obj, dir, model, chanceTime_PlayerOrder[0], -140.0f, 0, 1400.0f);
    }
}

// Creates the player at a position.
void chanceTime_PlayerSetup(omObjData *obj, s32 dir, s32 model, u16 playerNo, f32 x, f32 y, f32 z) {
    PlayerWork *work;

    MgPlayerCreate(obj, dir, model, playerNo, 0x699, 0x299);
    work = obj->data;
    switch ((u32) dir >> 0x10) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
        MgJumpSpeed = 0.9f;
        MgGravity = 0.25f;
        break;
    case 5:
        work->height += 25.0f;
        MgJumpSpeed = 0.4f;
        MgGravity = 0.25f;
        break;
    }
    if (chanceTime_IsKoopaTime != 0) {
        work->angle = 30.0f;
    }
    obj->func_ptr = chanceTime_PlayerMain;
    MgPlayerMotionRegister(obj, 0, dir, 1, 0);
    MgPlayerMotionRegister(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegister(obj, 2, dir | 3, 1, 0);
    MgPlayerMotionRegister(obj, 6, dir | 5, 1, 0x13);
    MgPlayerMotionRegister(obj, 0xE, dir | 0x10, 1, 0x78);
    MgPlayerMotionRegister(obj, 0xD, dir | 0xF, 1, 0x78);
    MgPlayerMotionRegister(obj, 0x11, dir | 0x18, 0, 0);
    MgPlayerMotionRegister(obj, 0x15, dir | 0x62, 0, 0);
    switch ((u32) dir >> 0x10) {
    case 1:
        MgPlayerMotionRegister(obj, 0x23, dir | 0x39, 1, 0x46);
        MgPlayerMotionRegister(obj, 0x26, dir | 0x3D, 1, 0x46);
        MgPlayerMotionRegister(obj, 0x27, dir | 0x3F, 1, 0x50);
        break;
    case 6:
        MgPlayerMotionRegister(obj, 0x23, dir | 0x39, 1, 0x46);
        MgPlayerMotionRegister(obj, 0x26, dir | 0x3D, 1, 0x3C);
        MgPlayerMotionRegister(obj, 0x27, dir | 0x3F, 1, 0x3C);
        break;
    default:
        MgPlayerMotionRegister(obj, 0x23, dir | 0x39, 1, 0x3C);
        MgPlayerMotionRegister(obj, 0x26, dir | 0x3D, 1, 0x3C);
        MgPlayerMotionRegister(obj, 0x27, dir | 0x3F, 1, 0x3C);
        break;
    }
    MgPlayerMotionRegister(obj, 0x24, dir | 0x3E, 1, 0x3C);
    MgPlayerMotionRegister(obj, 0x25, dir | 0xF, 1, 0x78);
    MgObjTransSet((s32) obj, x, y, z);
    Hu3DModelPosSet(obj->model[0], x, y, z);
    Hu3DModelPosSet(obj->model[1], x, y, z);
    Hu3DModelPosSet(obj->model[3], x, y, z);
    Hu3DModelPosSet(obj->model[4], x, y, z);
    obj->scale.z = 0.9f;
    obj->scale.y = 0.9f;
    obj->scale.x = 0.9f;
    obj->scale.z = 0.9f;
    obj->scale.y = 0.9f;
    obj->scale.x = 0.9f;
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 1);
}

// One step of another player: it is only moved by the game.
void chanceTime_OtherPlayerMain(omObjData *obj) {
    MgPlayerData *player = obj->data;

    chanceTime_SavedButtons[player->padNo] = ContBtn[player->padNo];
    chanceTime_SavedStickX[player->padNo] = ContStkX[player->padNo];
    chanceTime_SavedStickY[player->padNo] = ContStkY[player->padNo];
    chanceTime_SavedButtonsNew[player->padNo] = ContBtnTrg[player->padNo];
    ContBtn[player->padNo] = chanceTime_PadButtons[player->padNo];
    ContStkX[player->padNo] = chanceTime_PadStickX[player->padNo];
    ContStkY[player->padNo] = chanceTime_PadStickY[player->padNo];
    ContBtnTrg[player->padNo] = chanceTime_PadButtonsNew[player->padNo];
    MgPlayerMain(obj);
    ContBtn[player->padNo] = chanceTime_SavedButtons[player->padNo];
    ContStkX[player->padNo] = chanceTime_SavedStickX[player->padNo];
    ContStkY[player->padNo] = chanceTime_SavedStickY[player->padNo];
    ContBtnTrg[player->padNo] = chanceTime_SavedButtonsNew[player->padNo];
}

// Creates another player at a position; the player is not shown yet.
void chanceTime_OtherPlayerSetup(omObjData *obj, s32 dir, s32 model, u16 playerNo, f32 x, f32 y, f32 z) {
    OtherPlayerWork *work;

    MgPlayerCreate(obj, dir, model, playerNo, 0x699, 0x299);
    work = obj->data;
    chanceTime_SavedButtons[work->padNo] = 0;
    chanceTime_SavedStickX[work->padNo] = 0;
    chanceTime_SavedStickY[work->padNo] = 0;
    chanceTime_SavedButtonsNew[work->padNo] = 0;
    obj->func_ptr = chanceTime_OtherPlayerMain;
    MgPlayerMotionRegister(obj, 0, dir, 1, 0);
    MgPlayerMotionRegister(obj, 1, dir | 1, 1, 0);
    switch ((u32) dir >> 0x10) {
    case 1:
        MgPlayerMotionRegister(obj, 0x23, dir | 0x39, 1, 0x46);
        MgPlayerMotionRegister(obj, 0x26, dir | 0x3D, 1, 0x46);
        MgPlayerMotionRegister(obj, 0x27, dir | 0x3F, 1, 0x50);
        break;
    case 6:
        MgPlayerMotionRegister(obj, 0x23, dir | 0x39, 1, 0x46);
        MgPlayerMotionRegister(obj, 0x26, dir | 0x3D, 1, 0x3C);
        MgPlayerMotionRegister(obj, 0x27, dir | 0x3F, 1, 0x3C);
        break;
    default:
        MgPlayerMotionRegister(obj, 0x23, dir | 0x39, 1, 0x3C);
        MgPlayerMotionRegister(obj, 0x26, dir | 0x3D, 1, 0x3C);
        MgPlayerMotionRegister(obj, 0x27, dir | 0x3F, 1, 0x3C);
        break;
    }
    MgPlayerMotionRegister(obj, 0x24, dir | 0x3E, 1, 0x3C);
    MgPlayerMotionRegister(obj, 0x25, dir | 0xF, 1, 0x78);
    MgObjTransSet((s32) obj, x, y, z);
    Hu3DModelPosSet(obj->model[0], x, y, z);
    Hu3DModelPosSet(obj->model[1], x, y, z);
    Hu3DModelPosSet(obj->model[3], x, y, z);
    Hu3DModelPosSet(obj->model[4], x, y, z);
    obj->scale.z = 0.9f;
    obj->scale.y = 0.9f;
    obj->scale.x = 0.9f;
    MgPlayerHitFlagSet(obj, 0, 1);
    MgPlayerHitFlagSet(obj, 1, 2);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
}

// Sets up the second player.
void chanceTime_Player2Init(omObjData *obj) {
    u8 charNo;
    s32 dir;
    s32 model;

    charNo = GwPlayer[chanceTime_Player2No].character;
    dir = CharFileNoTbl[charNo].motionDir;
    model = CharFileNoTbl[charNo].model[0];
    chanceTime_OtherPlayerSetup(obj, dir, model, chanceTime_Player2No, -800.0f, 10.0f, 800.0f);
}

// Sets up the third player.
void chanceTime_Player3Init(omObjData *obj) {
    u8 charNo;
    s32 dir;
    s32 model;

    charNo = GwPlayer[chanceTime_Player3No].character;
    dir = CharFileNoTbl[charNo].motionDir;
    model = CharFileNoTbl[charNo].model[0];
    chanceTime_OtherPlayerSetup(obj, dir, model, chanceTime_Player3No, -700.0f, 10.0f, 800.0f);
}

// Sets up the fourth player.
void chanceTime_Player4Init(omObjData *obj) {
    u8 charNo;
    s32 dir;
    s32 model;

    charNo = GwPlayer[chanceTime_Player4No].character;
    dir = CharFileNoTbl[charNo].motionDir;
    model = CharFileNoTbl[charNo].model[0];
    chanceTime_OtherPlayerSetup(obj, dir, model, chanceTime_Player4No, -600.0f, 10.0f, 800.0f);
}

// The player walks to the middle.
void chanceTime_WalkMiddleProc(void) {
    f32 angle;
    f32 dz;
    f32 dx;

    chanceTime_WalkMiddlePlayer = (WalkPlayer *) (*MgPlayerObjs)->data;
    while (1) {
        switch (chanceTime_WalkMiddleStep) {
        case 0:
            dx = 0.0f - (*MgPlayerObjs)->trans.x;
            dz = 1400.0f - (*MgPlayerObjs)->trans.z;
            if (((dx * dx) + (dz * dz)) > 400.0f) {
                angle = atan2df(dz, dx);
                chanceTime_PadStickX[chanceTime_WalkMiddlePlayer->padNo] = cosdf(angle) * 40.0f;
                chanceTime_PadStickY[chanceTime_WalkMiddlePlayer->padNo] = -sindf(angle) * 40.0f;
                chanceTime_PadButtons[chanceTime_WalkMiddlePlayer->padNo] = 0;
                chanceTime_PadButtonsNew[chanceTime_WalkMiddlePlayer->padNo] = 0;
            } else {
                chanceTime_PadStickX[chanceTime_WalkMiddlePlayer->padNo] = 0;
                chanceTime_PadStickY[chanceTime_WalkMiddlePlayer->padNo] = -0x50;
                chanceTime_PadButtons[chanceTime_WalkMiddlePlayer->padNo] = 0;
                chanceTime_PadButtonsNew[chanceTime_WalkMiddlePlayer->padNo] = 0;
                chanceTime_WalkMiddleStep++;
            }
            break;
        case 1:
            chanceTime_WalkMiddlePlayer->angle = 0.0f;
            chanceTime_WalkMiddlePlayer->speed = 0;
            (*MgPlayerObjs)->rot.y = 0.0f;
            chanceTime_PadStickX[chanceTime_WalkMiddlePlayer->padNo] = 0;
            chanceTime_PadStickY[chanceTime_WalkMiddlePlayer->padNo] = 0;
            chanceTime_PadButtons[chanceTime_WalkMiddlePlayer->padNo] = 0;
                chanceTime_PadButtonsNew[chanceTime_WalkMiddlePlayer->padNo] = 0;
                chanceTime_WalkMiddleStep++;
        }
        HuPrcVSleep();
    }
}

// The player walks out of the picture.
void chanceTime_WalkOutProc(void) {
    f32 angle;
    f32 dz;
    f32 dx;

    chanceTime_WalkOutPlayer = MgPlayerObjs[0]->data;
    while (1) {
        switch (chanceTime_WalkOutStep) {
        case 0:
            dx = -250.0f - MgPlayerObjs[0]->trans.x;
            dz = 1700.0f - MgPlayerObjs[0]->trans.z;
            if (((dx * dx) + (dz * dz)) > 400.0f) {
                angle = atan2df(dz, dx);
                chanceTime_PadStickX[chanceTime_WalkOutPlayer->padNo] = cosdf(angle) * 60.0f;
                chanceTime_PadStickY[chanceTime_WalkOutPlayer->padNo] = -sindf(angle) * 60.0f;
                chanceTime_PadButtons[chanceTime_WalkOutPlayer->padNo] = 0;
                chanceTime_PadButtonsNew[chanceTime_WalkOutPlayer->padNo] = 0;
            } else {
                chanceTime_PadStickX[chanceTime_WalkOutPlayer->padNo] = 0;
                chanceTime_PadStickY[chanceTime_WalkOutPlayer->padNo] = -0x50;
                chanceTime_PadButtons[chanceTime_WalkOutPlayer->padNo] = 0;
                chanceTime_PadButtonsNew[chanceTime_WalkOutPlayer->padNo] = 0;
                chanceTime_WalkOutStep++;
            }
            break;
        case 1:
            Hu3DModelAttrChange(*MgPlayerObjs[0]->model, 4, 4);
            chanceTime_WalkOutPlayer->angle = 0.0f;
            chanceTime_WalkOutPlayer->speed = 0;
            MgPlayerObjs[0]->rot.y = 0.0f;
            chanceTime_PadStickX[chanceTime_WalkOutPlayer->padNo] = 0;
            chanceTime_PadStickY[chanceTime_WalkOutPlayer->padNo] = 0;
            chanceTime_PadButtons[chanceTime_WalkOutPlayer->padNo] = 0;
                chanceTime_PadButtonsNew[chanceTime_WalkOutPlayer->padNo] = 0;
                chanceTime_WalkOutStep++;
            break;
        }
        HuPrcVSleep();
    }
}

// Creates another player who is part of the trade.
void chanceTime_OtherPlayerCreate(s16 no) {
    switch (no) {
    case 1:
        MgPlayerObjs[1] = omAddObj(0xA, 9, 0x2B, -1, &chanceTime_Player2Init);
        return;
    case 2:
        MgPlayerObjs[2] = omAddObj(0xA, 9, 0x2B, -1, &chanceTime_Player3Init);
        return;
    case 3:
        MgPlayerObjs[3] = omAddObj(0xA, 9, 0x2B, -1, &chanceTime_Player4Init);
        return;
    }
}

// The player walks to the left wheel, for Bowser's Chance Time.
void chanceTime_WalkLeftProc(void) {
    f32 angle;
    f32 dz;
    f32 dx;

    chanceTime_WalkLeftPlayer = (WalkPlayer *) (*MgPlayerObjs)->data;
    while (1) {
        switch (chanceTime_WalkLeftStep) {
        case 0:
            chanceTime_WalkLeftPlayer = (WalkPlayer *) (*MgPlayerObjs)->data;
            dx = chanceTime_WalkLeftPos.x - (*MgPlayerObjs)->trans.x;
            dz = chanceTime_WalkLeftPos.z - (*MgPlayerObjs)->trans.z;
            if (((dx * dx) + (dz * dz)) > 400.0f) {
                angle = atan2df(dz, dx);
                chanceTime_PadStickX[chanceTime_WalkLeftPlayer->padNo] = cosdf(angle) * 40.0f;
                chanceTime_PadStickY[chanceTime_WalkLeftPlayer->padNo] = -sindf(angle) * 40.0f;
                chanceTime_PadButtons[chanceTime_WalkLeftPlayer->padNo] = 0;
                chanceTime_PadButtonsNew[chanceTime_WalkLeftPlayer->padNo] = 0;
            } else {
                chanceTime_PadStickX[chanceTime_WalkLeftPlayer->padNo] = 0;
                chanceTime_PadStickY[chanceTime_WalkLeftPlayer->padNo] = 0;
                chanceTime_PadButtons[chanceTime_WalkLeftPlayer->padNo] = 0;
                chanceTime_PadButtonsNew[chanceTime_WalkLeftPlayer->padNo] = 0;
                chanceTime_WalkLeftPlayer->speed = 0;
                chanceTime_WalkLeftPlayer->angle = 30.0f;
                    chanceTime_WalkLeftStep++;
            }
            break;
        case 1:
            chanceTime_WalkLeftPlayer = (WalkPlayer *) (*MgPlayerObjs)->data;
            chanceTime_PadStickX[chanceTime_WalkLeftPlayer->padNo] = 0;
            chanceTime_PadStickY[chanceTime_WalkLeftPlayer->padNo] = 0;
            chanceTime_PadButtons[chanceTime_WalkLeftPlayer->padNo] = 0;
            chanceTime_PadButtonsNew[chanceTime_WalkLeftPlayer->padNo] = 0;
            chanceTime_WalkLeftPlayer->angle = 30.0f;
            chanceTime_WalkLeftPlayer->speed = 0;
            if (++chanceTime_WalkLeftTime >= 0xB) {
                chanceTime_WalkLeftStep++;
            }
            break;
        }
        HuPrcVSleep();
    }
}

// One step of the host with the flag. State 1: comes and explains the game. State 2: tells what is traded, and the players come.
void chanceTime_HostMain(omObjData *obj) {
    MgPlayerData *player;
    f32 dx;
    f32 dz;
    f32 angle;

    switch (chanceTime_HostState) {
        case 1:
        switch (chanceTime_HostStep) {
            case 0:
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
            Hu3DMotionCopy(obj->model[0], obj->motion[2]);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            chanceTime_HostSound = PlaySound(0x55);
            obj->rot.y = 170.0f;
            chanceTime_HostStep++;
            break;
            case 1:
            if (chanceTime_HostTime < 16) {
                chanceTime_HostTime++;
                obj->trans.x += (chanceTime_WalkPos[3].x - chanceTime_WalkPos[2].x) / 16.0f;
                obj->trans.y += (chanceTime_WalkPos[3].y - chanceTime_WalkPos[2].y) / 16.0f;
                obj->trans.z += (chanceTime_WalkPos[3].z - chanceTime_WalkPos[2].z) / 16.0f;
            } else {
                chanceTime_HostStep++;
            }
            break;
            case 2:
            if (obj->rot.y > 14.0f) {
                obj->rot.y -= 6.0f;
            } else {
                obj->rot.y = 14.0f;
                chanceTime_HostStep++;
            }
            break;
            case 3:
            HuAudFXStop(chanceTime_HostSound);
            Hu3DMotionCopy(obj->model[0], obj->motion[0]);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            obj->rot.y = 14.0f;
            chanceTime_HostStep++;
            break;
            case 4:
            omAddPrcObj(chanceTime_IntroMessProc, 0x3F00, 0x800, 0);
            chanceTime_HostStep++;
            break;
            case 5:
            if (chanceTime_IsMessDone == 1) {
                chanceTime_HostSound = PlaySound(0x55);
                chanceTime_HostStep++;
                chanceTime_HostTime = 0;
            }
            break;
            case 6:
            if (obj->rot.y < 350.0f) {
                obj->rot.y -= 6.0f;
                if (obj->rot.y < 0.0f) {
                    obj->rot.y += 360.0f;
                }
            } else {
                obj->rot.y = 350.0f;
                chanceTime_HostStep++;
            }
            break;
            case 7:
            chanceTime_IsHostReady = 1;
            Hu3DMotionCopy(obj->model[0], obj->motion[2]);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            obj->rot.y = 350.0f;
            chanceTime_HostStep++;
            break;
            case 8:
            if (chanceTime_HostTime < 16) {
                chanceTime_HostTime++;
                obj->trans.x -= (chanceTime_WalkPos[3].x - chanceTime_WalkPos[2].x) / 16.0f;
                obj->trans.y -= (chanceTime_WalkPos[3].y - chanceTime_WalkPos[2].y) / 16.0f;
                obj->trans.z -= (chanceTime_WalkPos[3].z - chanceTime_WalkPos[2].z) / 16.0f;
            } else {
                HuAudFXStop(chanceTime_HostSound);
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                chanceTime_HostStep++;
            }
            break;
            case 9:
            chanceTime_HostState = 0;
            chanceTime_HostTime = 0;
            chanceTime_HostStep = 0;
            break;
        }
        break;
        case 2:
        switch (chanceTime_HostStep) {
            case 0:
            chanceTime_HostSound = PlaySound(0x55);
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
            Hu3DMotionCopy(obj->model[0], obj->motion[2]);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            obj->rot.y = 170.0f;
            omAddPrcObj(chanceTime_WalkMiddleProc, 0x3F00, 0x800, 0);
            chanceTime_HostTime = 0;
            chanceTime_HostStep++;
            break;
            case 1:
            if (chanceTime_HostTime < 16) {
                chanceTime_HostTime++;
                obj->trans.x += (chanceTime_WalkPos[3].x - chanceTime_WalkPos[2].x) / 16.0f;
                obj->trans.y += (chanceTime_WalkPos[3].y - chanceTime_WalkPos[2].y) / 16.0f;
                obj->trans.z += (chanceTime_WalkPos[3].z - chanceTime_WalkPos[2].z) / 16.0f;
            } else {
                chanceTime_HostStep++;
            }
            break;
            case 2:
            if (obj->rot.y > 14.0f) {
                obj->rot.y -= 6.0f;
            } else {
                obj->rot.y = 14.0f;
                chanceTime_HostStep++;
            }
            break;
            case 3:
            HuAudFXStop(chanceTime_HostSound);
            Hu3DMotionCopy(obj->model[0], obj->motion[0]);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            obj->rot.y = 14.0f;
            chanceTime_HostStep++;
            break;
            case 4:
            omAddPrcObj(chanceTime_ResultMessProc, 0x3F00, 0x800, 0);
            chanceTime_HostStep++;
            break;
            case 5:
            if (chanceTime_IsMessDone == 1) {
                chanceTime_HostStep++;
                chanceTime_HostTime = 0;
                if (chanceTime_TradeNo == 9) {
                    chanceTime_HostState = 0;
                    chanceTime_HostStep = 0;
                    MgPlayStatFinishSet();
                } else {
                    chanceTime_HostSound = PlaySound(0x55);
                }
            }
            break;
            case 6:
            if (chanceTime_LeftPlayer != chanceTime_PlayerOrder[0] && chanceTime_RightPlayer != chanceTime_PlayerOrder[0]) {
                omAddPrcObj(chanceTime_WalkOutProc, 0x3F00, 0x800, 0);
            }
            chanceTime_HostStep++;
            break;
            case 7:
            if (obj->rot.y < 350.0f) {
                obj->rot.y -= 6.0f;
                if (obj->rot.y < 0.0f) {
                    obj->rot.y += 360.0f;
                }
            } else {
                obj->rot.y = 350.0f;
                chanceTime_HostStep++;
            }
            break;
            case 8:
            Hu3DMotionCopy(obj->model[0], obj->motion[2]);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
            obj->rot.y = 350.0f;
            chanceTime_HostTime = 0;
            chanceTime_HostStep++;
            break;
            case 9:
            if (chanceTime_HostTime < 16) {
                chanceTime_HostTime++;
                obj->trans.x -= (chanceTime_WalkPos[3].x - chanceTime_WalkPos[2].x) / 16.0f;
                obj->trans.y -= (chanceTime_WalkPos[3].y - chanceTime_WalkPos[2].y) / 16.0f;
                obj->trans.z -= (chanceTime_WalkPos[3].z - chanceTime_WalkPos[2].z) / 16.0f;
            } else {
                HuAudFXStop(chanceTime_HostSound);
                Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                if (chanceTime_LeftPlayer != chanceTime_PlayerOrder[0] && chanceTime_RightPlayer != chanceTime_PlayerOrder[0]) {
                    chanceTime_HostTime = 0;
                } else {
                    chanceTime_HostTime = 30;
                }
                chanceTime_HostStep++;
            }
            break;
            case 10:
            chanceTime_HostTime++;
            if (chanceTime_HostTime > 30) {
                if (chanceTime_TradeObjNos[0] != 0) {
                    chanceTime_OtherPlayerCreate(chanceTime_TradeObjNos[0]);
                }
                chanceTime_HostStep++;
            }
            break;
            case 11:
            chanceTime_HostTime++;
            if (chanceTime_HostTime > 8) {
                chanceTime_HostStep++;
            }
            break;
            case 12:
            if (chanceTime_TradeObjNos[1] != 0) {
                chanceTime_OtherPlayerCreate(chanceTime_TradeObjNos[1]);
            }
            chanceTime_HostTime = 0;
            chanceTime_HostStep++;
            break;
            case 13:
            chanceTime_HostTime++;
            if (chanceTime_HostTime > 8) {
                MBStatusDuelPlayerSet(chanceTime_LeftPlayer, chanceTime_RightPlayer);
                MBStatusShowAll();
                if (chanceTime_TradeObjNos[0] != 0) {
                    MgPlayerObjs[chanceTime_TradeObjNos[0]]->trans.x = chanceTime_WalkPos[4].x;
                    MgPlayerObjs[chanceTime_TradeObjNos[0]]->trans.y = chanceTime_WalkPos[4].y;
                    MgPlayerObjs[chanceTime_TradeObjNos[0]]->trans.z = chanceTime_WalkPos[4].z;
                    MgPlayerHitFlagSet(MgPlayerObjs[chanceTime_TradeObjNos[0]], 0, 2);
                    MgPlayerHitFlagSet(MgPlayerObjs[chanceTime_TradeObjNos[0]], 1, 1);
                    Hu3DModelAttrChange(MgPlayerObjs[chanceTime_TradeObjNos[0]]->model[0], HU3D_ATTR_DISPOFF, 0);
                }
                if (chanceTime_TradeObjNos[1] != 0) {
                    MgPlayerObjs[chanceTime_TradeObjNos[1]]->trans.x = -chanceTime_WalkPos[4].x;
                    MgPlayerObjs[chanceTime_TradeObjNos[1]]->trans.y = chanceTime_WalkPos[4].y;
                    MgPlayerObjs[chanceTime_TradeObjNos[1]]->trans.z = chanceTime_WalkPos[4].z;
                    MgPlayerHitFlagSet(MgPlayerObjs[chanceTime_TradeObjNos[1]], 0, 2);
                    MgPlayerHitFlagSet(MgPlayerObjs[chanceTime_TradeObjNos[1]], 1, 1);
                    Hu3DModelAttrChange(MgPlayerObjs[chanceTime_TradeObjNos[1]]->model[0], HU3D_ATTR_DISPOFF, 0);
                }
                chanceTime_HostStep++;
            }
            break;
            case 14:
            player = MgPlayerObjs[chanceTime_TradeObjNos[0]]->data;
            dx = chanceTime_WalkPos[5].x - MgPlayerObjs[chanceTime_TradeObjNos[0]]->trans.x;
            dz = chanceTime_WalkPos[5].z - MgPlayerObjs[chanceTime_TradeObjNos[0]]->trans.z;
            if (dx * dx + dz * dz > 400.0f) {
                angle = atan2df(dz, dx);
                chanceTime_PadStickX[player->padNo] = cosdf(angle) * 40.0f;
                chanceTime_PadStickY[player->padNo] = -sindf(angle) * 40.0f;
                chanceTime_PadButtons[player->padNo] = 0;
                chanceTime_PadButtonsNew[player->padNo] = 0;
            } else {
                chanceTime_PadStickX[player->padNo] = 0;
                chanceTime_PadStickY[player->padNo] = 0;
                chanceTime_PadButtons[player->padNo] = 0;
                chanceTime_PadButtonsNew[player->padNo] = 0;
                player->speed = 0.0f;
                player->angle = 30.0f;
                if (chanceTime_IsLeftArrived == 0) {
                    MBStatusTradeFirstMove();
                    chanceTime_IsLeftArrived = 1;
                }
            }
            player = MgPlayerObjs[chanceTime_TradeObjNos[1]]->data;
            dx = -chanceTime_WalkPos[5].x - MgPlayerObjs[chanceTime_TradeObjNos[1]]->trans.x;
            dz = chanceTime_WalkPos[5].z - MgPlayerObjs[chanceTime_TradeObjNos[1]]->trans.z;
            if (dx * dx + dz * dz > 400.0f) {
                angle = atan2df(dz, dx);
                chanceTime_PadStickX[player->padNo] = cosdf(angle) * 40.0f;
                chanceTime_PadStickY[player->padNo] = -sindf(angle) * 40.0f;
                chanceTime_PadButtons[player->padNo] = 0;
                chanceTime_PadButtonsNew[player->padNo] = 0;
            } else {
                chanceTime_PadStickX[player->padNo] = 0;
                chanceTime_PadStickY[player->padNo] = 0;
                chanceTime_PadButtons[player->padNo] = 0;
                chanceTime_PadButtonsNew[player->padNo] = 0;
                player->speed = 0.0f;
                player->angle = 330.0f;
                if (chanceTime_IsRightArrived == 0) {
                    MBStatusTradeSecondMove();
                    chanceTime_IsRightArrived = 1;
                }
            }
            if (chanceTime_IsLeftArrived == 1 && chanceTime_IsRightArrived == 1) {
                chanceTime_HostTime = 0;
                chanceTime_HostStep++;
            }
            break;
            case 15:
            player = MgPlayerObjs[chanceTime_TradeObjNos[0]]->data;
            chanceTime_PadStickX[player->padNo] = 0;
            chanceTime_PadStickY[player->padNo] = 0;
            chanceTime_PadButtons[player->padNo] = 0;
            chanceTime_PadButtonsNew[player->padNo] = 0;
            player->angle = 30.0f;
            player->speed = 0.0f;
            player = MgPlayerObjs[chanceTime_TradeObjNos[1]]->data;
            chanceTime_PadStickX[player->padNo] = 0;
            chanceTime_PadStickY[player->padNo] = 0;
            chanceTime_PadButtons[player->padNo] = 0;
            chanceTime_PadButtonsNew[player->padNo] = 0;
            player->angle = 330.0f;
            player->speed = 0.0f;
            if (chanceTime_HostTime++ > 20) {
                chanceTime_HostTime = 0;
                chanceTime_HostStep++;
            }
            break;
            case 16:
            chanceTime_IsTradeOn = 1;
            chanceTime_HostStep++;
            break;
            case 17:
            if (chanceTime_IsTradeDone == 1) {
                chanceTime_HostStep++;
            }
            break;
            case 18:
            chanceTime_HostState = 0;
            chanceTime_HostTime = 0;
            chanceTime_HostStep = 0;
            MgPlayStatFinishSet();
            break;
        }
        break;
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
}

// Waves the flag of the host.
void chanceTime_FlagMain(omObjData* obj) {
    Hu3DModelObjVtxBlendEx(obj->mdlcnt, obj->mtncnt, (sinf(obj->trans.x * (M_PI/180)) / 2.0f) + 0.5f, "030-hata1", "hata2", 0);
    obj->trans.x += 20.0f;
    if (obj->trans.x >= 360.0f) {
        obj->trans.x -= 360.0f;
    }
}

// Loads the second shape of the flag.
void chanceTime_FlagInit(s32 modelId) {
    chanceTime_FlagModel = LoadFormFile(0xA0076, 0x2AD);
    Hu3DModelVtxBufferCopy(modelId);
    chanceTime_FlagObj = omAddObj(0x1000, 0, 0, -1, &chanceTime_FlagMain);
    chanceTime_FlagObj->trans.x = 0.0f;
    chanceTime_FlagObj->mdlcnt = modelId;
    chanceTime_FlagObj->mtncnt = (u16)chanceTime_FlagModel;
    omSetStatBit(chanceTime_FlagObj, 0xA0);
}

// Object function: creates the host.
void chanceTime_HostInit(omObjData* obj) {
    f32 x = chanceTime_WalkPos[2].x;
    f32 y = chanceTime_WalkPos[2].y;
    f32 z = chanceTime_WalkPos[2].z;

    obj->model[0] = LoadFormFile(0xA0072, 0x689);
    obj->model[1] = ModelRead2(0x20, 0x299);
    Hu3DModelScaleSet(obj->model[1], 1.3f, 1.0f, 1.3f);
    MotionRead(obj, 0, 0xA0072);
    MotionRead(obj, 1, 0xA0073);
    MotionRead(obj, 2, 0xA0074);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    obj->rot.y = 0.0f;
    Hu3DModelPosSet(obj->model[1], x, obj->rot.y, z);
    obj->scale.x = obj->scale.y = obj->scale.z = 0.9f;
    chanceTime_FlagInit(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    obj->func_ptr = &chanceTime_HostMain;
}

// Shows the message that there is nothing to trade.
void chanceTime_NothingMessProc(void) {
    s16 win;

    win = CreateTextWindow(0x46, 0x3C, 0x10, 4);

    ShowTextWindow(win);
    if (chanceTime_IsNothingReverse == 0) {
        HuWinInsertMesSet(win, chanceTime_CharacterNames[GwPlayer[chanceTime_LeftPlayer].character], 0);
        HuWinInsertMesSet(win, chanceTime_CharacterNames[GwPlayer[chanceTime_RightPlayer].character], 1);
    } else {
        HuWinInsertMesSet(win, chanceTime_CharacterNames[GwPlayer[chanceTime_RightPlayer].character], 0);
        HuWinInsertMesSet(win, chanceTime_CharacterNames[GwPlayer[chanceTime_LeftPlayer].character], 1);
    }

    if (chanceTime_NothingKind == 0) {
        HuWinInsertMesSet(win, "Coins", 2);
    } else {
        HuWinInsertMesSet(win, "Stars", 2);
    }

    switch(chanceTime_TradeNo)
    {
        case 4:
            LoadStringIntoWindow(win, (void*)0xF0, -1, -1);
            break;
        case 0:
        case 1:
            LoadStringIntoWindow(win, (void*)0xEE, -1, -1);
            break;
        case 10:
            LoadStringIntoWindow(win, (void*)0xF4, -1, -1);
            break;
        default:
            LoadStringIntoWindow(win, (void*)0xED, -1, -1);
            break;
    }

    HuWinMesSpeedSet(win, 0);
    WaitForTextConfirmation(win);
    HideTextWindow(win);
    chanceTime_IsTradeDone = 1;

    while (1) {
        HuPrcVSleep();
    }
}

// Starts the next coin; returns its number or -1.
s16 chanceTime_CoinAdd(s8 no) {
    s16 i;

    for (i = 0; i < COIN_MAX; i++) {
        if (chanceTime_FlyItems[i].active == 0 && chanceTime_FlyItems[i].done == 1) {
            chanceTime_FlyItems[i].pos.x = MgPlayerObjs[chanceTime_TradeObjNos[no]]->trans.x;
            chanceTime_FlyItems[i].pos.y = 180.0f;
            chanceTime_FlyItems[i].pos.z = MgPlayerObjs[chanceTime_TradeObjNos[no]]->trans.z;
            chanceTime_FlyItems[i].height = 0.0f;
            chanceTime_FlyItems[i].angle = 0.0f;
            chanceTime_FlyItems[i].active = 1;
            chanceTime_FlyItems[i].done = 0;
            return i;
        }
    }
    return -1;
}

// Clears the coins.
void chanceTime_CoinClear(omObjData *obj) {
    s16 i;

    for (i = 0; i < COIN_MAX; i++) {
        chanceTime_FlyItems[i].model = obj->model[i + 1];
        chanceTime_FlyItems[i].pos.x = -500.0f;
        chanceTime_FlyItems[i].pos.y = 0.0f;
        chanceTime_FlyItems[i].pos.z = 0.0f;
        chanceTime_FlyItems[i].height = 0.0f;
        chanceTime_FlyItems[i].angle = 0.0f;
        chanceTime_FlyItems[i].active = 0;
        chanceTime_FlyItems[i].done = 1;
    }
}

// Coins fly from one player to the other; returns 1 at the end.
s32 chanceTime_CoinGiveMain(omObjData *obj, s8 from, s16 num) {
    s32 result = 0;
    s16 i;
    u8 player;

    if (chanceTime_IsCoinGiveOn == 0) {
        chanceTime_CoinClear(obj);
        chanceTime_CoinGiveNum = num;
        chanceTime_CoinStartCount = 0;
        chanceTime_CoinDoneCount = 0;
        chanceTime_CoinRate = 0.0f;
        chanceTime_CoinGiver = from;
        chanceTime_IsCoinPause = 0;
        if (from == 0) {
            player = chanceTime_LeftPlayer;
        } else {
            player = chanceTime_RightPlayer;
        }
        if (chanceTime_CoinGiveNum >= 30) {
            omVibrate(player, 2, 2, 20);
        } else if (chanceTime_CoinGiveNum >= 20) {
            omVibrate(player, 20, 0, 20);
        } else {
            omVibrate(player, 10, 0, 10);
        }
        chanceTime_IsCoinGiveOn = 1;
        return result;
    }
    if (chanceTime_IsCoinPause == 0 && chanceTime_CoinStartCount < (s32)chanceTime_CoinRate) {
        chanceTime_CoinAdd(chanceTime_CoinGiver);
        chanceTime_CoinStartCount++;
        if (chanceTime_CoinStartCount >= chanceTime_CoinGiveNum) {
            chanceTime_IsCoinPause = 1;
        }
    }
    for (i = 0; i < COIN_MAX; i++) {
        if (chanceTime_FlyItems[i].done == 0 && chanceTime_FlyItems[i].active == 1) {
            Hu3DModelAttrChange(chanceTime_FlyItems[i].model, HU3D_ATTR_DISPOFF, 0);
            if (chanceTime_CoinGiver == 0) {
                chanceTime_FlyItems[i].pos.x += 13.0f;
                if (chanceTime_FlyItems[i].pos.x > MgPlayerObjs[chanceTime_TradeObjNos[1]]->trans.x) {
                    chanceTime_FlyItems[i].done = 1;
                    chanceTime_FlyItems[i].active = 0;
                    MBCoinTakeCreateSound(chanceTime_LeftPlayer, -1, 0);
                    MBCoinTakeCreate(chanceTime_RightPlayer, 1);
                    Hu3DModelAttrChange(chanceTime_FlyItems[i].model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    chanceTime_CoinDoneCount++;
                }
            } else {
                chanceTime_FlyItems[i].pos.x -= 13.0f;
                if (chanceTime_FlyItems[i].pos.x < MgPlayerObjs[chanceTime_TradeObjNos[0]]->trans.x) {
                    chanceTime_FlyItems[i].done = 1;
                    chanceTime_FlyItems[i].active = 0;
                    MBCoinTakeCreate(chanceTime_LeftPlayer, 1);
                    MBCoinTakeCreateSound(chanceTime_RightPlayer, -1, 0);
                    Hu3DModelAttrChange(chanceTime_FlyItems[i].model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    chanceTime_CoinDoneCount++;
                }
            }
            chanceTime_FlyItems[i].height = sindf(chanceTime_FlyItems[i].angle) * 100.0f * 0.9;
            chanceTime_FlyItems[i].angle += 13.0;
            Hu3DModelRotSet(chanceTime_FlyItems[i].model, 0.0f, chanceTime_CoinGiveRot, 0.0f);
            Hu3DModelPosSet(chanceTime_FlyItems[i].model, chanceTime_FlyItems[i].pos.x, chanceTime_FlyItems[i].pos.y + chanceTime_FlyItems[i].height, chanceTime_FlyItems[i].pos.z);
        }
    }
    chanceTime_CoinGiveRot += 50.0f;
    if (chanceTime_CoinGiveRot >= 360.0f) {
        chanceTime_CoinGiveRot -= 360.0f;
    }
    chanceTime_CoinRate += 0.2;
    if ((s32)chanceTime_CoinRate >= chanceTime_CoinGiveNum) {
        chanceTime_CoinRate = chanceTime_CoinGiveNum;
    }
    if (chanceTime_CoinDoneCount >= chanceTime_CoinGiveNum) {
        result = 1;
    }
    return result;
}

// Both players trade all their coins; returns 1 at the end.
s32 chanceTime_CoinSwapMain(omObjData *obj, s16 left, s16 right) {
    s32 result = 0;
    s16 count;
    s16 i;

    if (chanceTime_IsCoinSwapOn == 0) {
        if (left > 10) {
            chanceTime_SwapCoinNums[0] = 10;
        } else {
            chanceTime_SwapCoinNums[0] = left;
        }
        if (right > 10) {
            chanceTime_SwapCoinNums[1] = 10;
        } else {
            chanceTime_SwapCoinNums[1] = right;
        }
        chanceTime_SwapCoinRates[0] = chanceTime_SwapCoinRates[1] = 0.0f;
        for (i = 0; i < chanceTime_SwapCoinNums[0]; i++) {
            chanceTime_FlyItems[i].model = obj->model[i + 1];
            chanceTime_FlyItems[i].pos.x = MgPlayerObjs[chanceTime_TradeObjNos[0]]->trans.x;
            chanceTime_FlyItems[i].pos.y = 180.0f;
            chanceTime_FlyItems[i].pos.z = MgPlayerObjs[chanceTime_TradeObjNos[0]]->trans.z;
            chanceTime_FlyItems[i].height = 0.0f;
            chanceTime_FlyItems[i].angle = 0.0f;
            chanceTime_FlyItems[i].active = 1;
            chanceTime_FlyItems[i].done = 0;
        }
        for (i = chanceTime_SwapCoinNums[0]; i < chanceTime_SwapCoinNums[0] + chanceTime_SwapCoinNums[1]; i++) {
            chanceTime_FlyItems[i].model = obj->model[i + 1];
            chanceTime_FlyItems[i].pos.x = MgPlayerObjs[chanceTime_TradeObjNos[1]]->trans.x;
            chanceTime_FlyItems[i].pos.y = 180.0f;
            chanceTime_FlyItems[i].pos.z = MgPlayerObjs[chanceTime_TradeObjNos[1]]->trans.z;
            chanceTime_FlyItems[i].height = 0.0f;
            chanceTime_FlyItems[i].angle = 0.0f;
            chanceTime_FlyItems[i].active = 1;
            chanceTime_FlyItems[i].done = 0;
        }
        chanceTime_SwapCoins[0] = GwPlayer[chanceTime_LeftPlayer].coins;
        chanceTime_SwapCoins[1] = GwPlayer[chanceTime_RightPlayer].coins;
        if (chanceTime_SwapCoins[0] != chanceTime_SwapCoins[1]) {
            if (chanceTime_SwapCoins[0] > chanceTime_SwapCoins[1]) {
                omVibrate(chanceTime_LeftPlayer, 2, 2, 20);
            } else {
                omVibrate(chanceTime_RightPlayer, 2, 2, 20);
            }
        }
        GwPlayer[chanceTime_LeftPlayer].coins = 0;
        GwPlayer[chanceTime_RightPlayer].coins = 0;
        chanceTime_IsCoinSwapOn = 1;
        return result;
    }
    count = 0;
    for (i = 0; i < (s32)chanceTime_SwapCoinRates[0]; i++) {
        if (chanceTime_FlyItems[i].done == 0) {
            if (chanceTime_FlyItems[i].active == 1) {
                Hu3DModelAttrChange(chanceTime_FlyItems[i].model, HU3D_ATTR_DISPOFF, 0);
                chanceTime_FlyItems[i].pos.x += 10.0f;
                if (chanceTime_FlyItems[i].pos.x > MgPlayerObjs[chanceTime_TradeObjNos[1]]->trans.x) {
                    if (chanceTime_IsRightCoinsAdded == 0) {
                        if ((s16)(chanceTime_SwapCoins[0] - chanceTime_SwapCoins[1]) >= 0) {
                            MBCoinTakeCreate(chanceTime_RightPlayer, chanceTime_SwapCoins[0]);
                        } else {
                            MBCoinTakeCreateSound(chanceTime_RightPlayer, chanceTime_SwapCoins[0], 0);
                        }
                        chanceTime_IsRightCoinsAdded = 1;
                    }
                    chanceTime_FlyItems[i].done = 1;
                    Hu3DModelAttrChange(chanceTime_FlyItems[i].model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
                chanceTime_FlyItems[i].height = sindf(chanceTime_FlyItems[i].angle) * 90.0;
                chanceTime_FlyItems[i].angle += 10.0;
                Hu3DModelRotSet(chanceTime_FlyItems[i].model, 0.0f, chanceTime_CoinSwapRot, 0.0f);
                Hu3DModelPosSet(chanceTime_FlyItems[i].model, chanceTime_FlyItems[i].pos.x, chanceTime_FlyItems[i].pos.y + chanceTime_FlyItems[i].height, chanceTime_FlyItems[i].pos.z);
            }
        } else {
            count++;
        }
    }
    for (i = chanceTime_SwapCoinNums[0]; i < (s32)chanceTime_SwapCoinRates[1] + chanceTime_SwapCoinNums[0]; i++) {
        if (chanceTime_FlyItems[i].done == 0) {
            if (chanceTime_FlyItems[i].active == 1) {
                Hu3DModelAttrChange(chanceTime_FlyItems[i].model, HU3D_ATTR_DISPOFF, 0);
                chanceTime_FlyItems[i].pos.x -= 10.0f;
                if (chanceTime_FlyItems[i].pos.x < MgPlayerObjs[chanceTime_TradeObjNos[0]]->trans.x) {
                    if (chanceTime_IsLeftCoinsAdded == 0) {
                        if ((s16)(chanceTime_SwapCoins[1] - chanceTime_SwapCoins[0]) > 0) {
                            MBCoinTakeCreate(chanceTime_LeftPlayer, chanceTime_SwapCoins[1]);
                        } else {
                            MBCoinTakeCreateSound(chanceTime_LeftPlayer, chanceTime_SwapCoins[1], 0);
                        }
                        chanceTime_IsLeftCoinsAdded = 1;
                    }
                    chanceTime_FlyItems[i].done = 1;
                    Hu3DModelAttrChange(chanceTime_FlyItems[i].model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
                chanceTime_FlyItems[i].height = sindf(chanceTime_FlyItems[i].angle) * 45.0;
                chanceTime_FlyItems[i].angle += 10.0;
                Hu3DModelRotSet(chanceTime_FlyItems[i].model, 0.0f, chanceTime_CoinSwapRot, 0.0f);
                Hu3DModelPosSet(chanceTime_FlyItems[i].model, chanceTime_FlyItems[i].pos.x, chanceTime_FlyItems[i].pos.y + chanceTime_FlyItems[i].height, chanceTime_FlyItems[i].pos.z);
            }
        } else {
            count++;
        }
    }
    chanceTime_CoinSwapRot += 50.0f;
    if (chanceTime_CoinSwapRot >= 360.0f) {
        chanceTime_CoinSwapRot -= 360.0f;
    }
    chanceTime_SwapCoinRates[0] += 0.8 / (11 - chanceTime_SwapCoinNums[0]);
    if ((s32)chanceTime_SwapCoinRates[0] >= chanceTime_SwapCoinNums[0]) {
        chanceTime_SwapCoinRates[0] = chanceTime_SwapCoinNums[0];
    }
    chanceTime_SwapCoinRates[1] += 0.8 / (11 - chanceTime_SwapCoinNums[1]);
    if ((s32)chanceTime_SwapCoinRates[1] >= chanceTime_SwapCoinNums[1]) {
        chanceTime_SwapCoinRates[1] = chanceTime_SwapCoinNums[1];
    }
    if (count >= chanceTime_SwapCoinNums[0] + chanceTime_SwapCoinNums[1]) {
        result = 1;
    }
    return result;
}

// Runs the trade that the wheels chose; returns 1 at the end.
s32 chanceTime_TradeMain(omObjData *obj) {
    s16 coins[2];
    s16 stars[2];
    s8 ret;

    coins[0] = coins[1] = 0;
    stars[0] = stars[1] = 0;
    ret = 1;
    switch (chanceTime_TradeNo) {
    case 0:
        ret = chanceTime_StarGiveStart(chanceTime_RightPlayer, chanceTime_LeftPlayer);
        break;
    case 1:
        ret = chanceTime_StarGiveStart(chanceTime_LeftPlayer, chanceTime_RightPlayer);
        break;
    case 4:
        coins[0] = GwPlayer[chanceTime_LeftPlayer].coins;
        coins[1] = GwPlayer[chanceTime_RightPlayer].coins;
        ret = chanceTime_CoinSwapMain(obj, coins[0], coins[1]);
        break;
    case 2:
    case 5:
    case 7:
        ret = chanceTime_CoinGiveMain(obj, 0, chanceTime_CoinChanges.right);
        break;
    case 3:
    case 6:
    case 8:
        ret = chanceTime_CoinGiveMain(obj, 1, chanceTime_CoinChanges.left);
        break;
    case 10:
        stars[0] = GwPlayer[chanceTime_LeftPlayer].stars;
        stars[1] = GwPlayer[chanceTime_RightPlayer].stars;
        if (stars[0] >= 11) {
            stars[0] = 10;
        }
        if (stars[1] >= 11) {
            stars[1] = 10;
        }
        ret = chanceTime_StarSwapStart(stars[0], stars[1]);
        break;
    }
    return ret;
}

// The trade, then the motions and voices of the two players.
void chanceTime_TradeObjMain(omObjData *obj) {
    void *players[2];

    if (chanceTime_IsTradeOn == 1) {
        players[0] = MgPlayerObjs[chanceTime_TradeObjNos[0]]->data;
        players[1] = MgPlayerObjs[chanceTime_TradeObjNos[1]]->data;
        switch (chanceTime_TradeStep) {
        case 0:
            switch (chanceTime_TradeNo) {
            case 0:
                if (GwPlayer[chanceTime_LeftPlayer].stars == 0) {
                MgPlayerObjs[chanceTime_TradeObjNos[0]]->rot.y = 0.0f;
                MgPlayerObjs[chanceTime_TradeObjNos[1]]->rot.y = 0.0f;
                ((f32 *) players[0])[0xF] = 0.0f;
                ((f32 *) players[1])[0xF] = 0.0f;
                chanceTime_IsTradeOn = 0;
                chanceTime_NothingKind = 1;
                chanceTime_IsNothingReverse = 0;
                MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[0]], 0x27);
                MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[1]], 0x27);
                omAddPrcObj(chanceTime_NothingMessProc, 0x3F00, 0x800, 0);
                }
                break;
            case 1:
                if (GwPlayer[chanceTime_RightPlayer].stars == 0) {
                MgPlayerObjs[chanceTime_TradeObjNos[0]]->rot.y = 0.0f;
                MgPlayerObjs[chanceTime_TradeObjNos[1]]->rot.y = 0.0f;
                ((f32 *) players[0])[0xF] = 0.0f;
                ((f32 *) players[1])[0xF] = 0.0f;
                chanceTime_IsTradeOn = 0;
                chanceTime_NothingKind = 1;
                chanceTime_IsNothingReverse = 1;
                MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[0]], 0x27);
                MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[1]], 0x27);
                omAddPrcObj(chanceTime_NothingMessProc, 0x3F00, 0x800, 0);
                }
                break;
            case 4:
                if (GwPlayer[chanceTime_LeftPlayer].coins == 0 && GwPlayer[chanceTime_RightPlayer].coins == 0) {
                MgPlayerObjs[chanceTime_TradeObjNos[0]]->rot.y = 0.0f;
                MgPlayerObjs[chanceTime_TradeObjNos[1]]->rot.y = 0.0f;
                ((f32 *) players[0])[0xF] = 0.0f;
                ((f32 *) players[1])[0xF] = 0.0f;
                chanceTime_IsTradeOn = 0;
                chanceTime_NothingKind = 0;
                chanceTime_IsNothingReverse = 0;
                MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[0]], 0x27);
                MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[1]], 0x27);
                omAddPrcObj(chanceTime_NothingMessProc, 0x3F00, 0x800, 0);
                }
                break;
            case 2:
            case 5:
            case 7:
                if (GwPlayer[chanceTime_LeftPlayer].coins == 0) {
                MgPlayerObjs[chanceTime_TradeObjNos[0]]->rot.y = 0.0f;
                MgPlayerObjs[chanceTime_TradeObjNos[1]]->rot.y = 0.0f;
                ((f32 *) players[0])[0xF] = 0.0f;
                ((f32 *) players[1])[0xF] = 0.0f;
                chanceTime_IsTradeOn = 0;
                chanceTime_NothingKind = 0;
                chanceTime_IsNothingReverse = 0;
                MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[0]], 0x27);
                MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[1]], 0x27);
                omAddPrcObj(chanceTime_NothingMessProc, 0x3F00, 0x800, 0);
                }
                break;
            case 3:
            case 6:
            case 8:
                if (GwPlayer[chanceTime_RightPlayer].coins == 0) {
                MgPlayerObjs[chanceTime_TradeObjNos[0]]->rot.y = 0.0f;
                MgPlayerObjs[chanceTime_TradeObjNos[1]]->rot.y = 0.0f;
                ((f32 *) players[0])[0xF] = 0.0f;
                ((f32 *) players[1])[0xF] = 0.0f;
                chanceTime_IsTradeOn = 0;
                chanceTime_NothingKind = 0;
                chanceTime_IsNothingReverse = 1;
                MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[0]], 0x27);
                MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[1]], 0x27);
                omAddPrcObj(chanceTime_NothingMessProc, 0x3F00, 0x800, 0);
                }
                break;
            case 10:
                if (GwPlayer[chanceTime_LeftPlayer].stars == 0 && GwPlayer[chanceTime_RightPlayer].stars == 0) {
                MgPlayerObjs[chanceTime_TradeObjNos[0]]->rot.y = 0.0f;
                MgPlayerObjs[chanceTime_TradeObjNos[1]]->rot.y = 0.0f;
                ((f32 *) players[0])[0xF] = 0.0f;
                ((f32 *) players[1])[0xF] = 0.0f;
                chanceTime_IsTradeOn = 0;
                chanceTime_NothingKind = 1;
                chanceTime_IsNothingReverse = 0;
                MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[0]], 0x27);
                MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[1]], 0x27);
                omAddPrcObj(chanceTime_NothingMessProc, 0x3F00, 0x800, 0);
                }
                break;
            }
            chanceTime_TradeStep++;
            break;
        case 1:
            if ((s8) ((s32 (*)()) chanceTime_TradeMain)() == 1) {
                chanceTime_TradeStep++;
            }
            break;
        case 2:
            chanceTime_TradeStep++;
            break;
        case 3:
            if (chanceTime_TradeWait++ >= 31) {
                chanceTime_TradeWait = 0;
                chanceTime_TradeStep++;
            }
            break;
        case 4:
            ((f32 *) players[0])[0xF] = 0.0f;
            ((f32 *) players[1])[0xF] = 0.0f;
            MgPlayerObjs[chanceTime_TradeObjNos[0]]->rot.y = 0.0f;
            MgPlayerObjs[chanceTime_TradeObjNos[1]]->rot.y = 0.0f;
            ((f32 *) players[0])[0x10] = 0.0f;
            ((f32 *) players[1])[0x10] = 0.0f;
            switch (chanceTime_TradeNo) {
            case 0:
                MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[0]], 0x26);
                MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[1]], 0x25);
                break;
            case 1:
                MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[0]], 0x25);
                MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[1]], 0x26);
                break;
            case 4:
                if (GwPlayer[chanceTime_LeftPlayer].coins != GwPlayer[chanceTime_RightPlayer].coins) {
                    if (GwPlayer[chanceTime_LeftPlayer].coins > GwPlayer[chanceTime_RightPlayer].coins) {
                        CharFXPlayPlayer(0x451, chanceTime_LeftPlayer);
                        MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[0]], 0x23);
                        MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[1]], 0x24);
                    } else {
                        MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[0]], 0x24);
                        CharFXPlayPlayer(0x451, chanceTime_RightPlayer);
                        MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[1]], 0x23);
                    }
                } else {
                    MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[0]], 0x27);
                    MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[1]], 0x27);
                }
                break;
            case 2:
            case 5:
            case 7:
                MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[0]], 0x24);
                CharFXPlayPlayer(0x451, chanceTime_RightPlayer);
                MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[1]], 0x23);
                break;
            case 3:
            case 6:
            case 8:
                CharFXPlayPlayer(0x451, chanceTime_LeftPlayer);
                MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[0]], 0x23);
                MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[1]], 0x24);
                break;
            case 10:
                if (GwPlayer[chanceTime_LeftPlayer].stars != GwPlayer[chanceTime_RightPlayer].stars) {
                    if (GwPlayer[chanceTime_LeftPlayer].stars > GwPlayer[chanceTime_RightPlayer].stars) {
                        MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[0]], 0x25);
                        MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[1]], 0x26);
                    } else {
                        MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[0]], 0x26);
                        MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[1]], 0x25);
                    }
                } else {
                    MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[0]], 0x27);
                    MgPlayerMotionSet(MgPlayerObjs[chanceTime_TradeObjNos[1]], 0x27);
                }
                break;
            }
            chanceTime_TradeStep++;
            break;
        case 5:
            if (chanceTime_IsStarGiven == 1 && Hu3DMotionTimeGet(MgPlayerObjs[chanceTime_TradeObjNos[0]]->model[0]) >= Hu3DModelMotionMaxTimeGet(MgPlayerObjs[chanceTime_TradeObjNos[0]]->model[0]) && Hu3DMotionTimeGet(MgPlayerObjs[chanceTime_TradeObjNos[1]]->model[0]) >= Hu3DModelMotionMaxTimeGet(MgPlayerObjs[chanceTime_TradeObjNos[1]]->model[0])) {
                chanceTime_IsTradeOn = 0;
                chanceTime_IsTradeDone = 1;
                chanceTime_TradeStep++;
            }
            break;
        }
    }
}

// Object function: loads 20 coins and 20 stars.
void chanceTime_TradeInit(omObjData *obj) {
    s16 i;
    u16 coinModel;
    u16 starModel;
    u16 no;
    s16 isLoaded;

    coinModel = 0;
    starModel = 0;
    for (i = 0; i < 0x14; i++) {
        chanceTime_FlyItems[i].model = -1;
        chanceTime_FlyItems[i].pos.x = 0.0f;
        chanceTime_FlyItems[i].pos.y = 0.0f;
        chanceTime_FlyItems[i].pos.z = 0.0f;
        chanceTime_FlyItems[i].height = 0.0f;
        chanceTime_FlyItems[i].angle = 0.0f;
        chanceTime_FlyItems[i].active = 0;
        chanceTime_FlyItems[i].done = 0;
    }
    obj->model[0] = -1;
    isLoaded = 0;
    for (i = 1; i < 0x15; i++) {
        if (isLoaded == 0) {
            no = LoadFormFile(0x1F0001, 0x6B9);
            coinModel = no;
            isLoaded = 1;
        } else {
            no = Hu3DModelLink(coinModel);
        }
        obj->model[i] = no;
        Hu3DModelScaleSet(obj->model[i], 0.135f, 0.135f, 0.135f);
        Hu3DModelAttrChange(obj->model[i], 4, 4);
    }
    isLoaded = 0;
    for (i = 0x15; i < 0x29; i++) {
        if (isLoaded == 0) {
            obj->model[i] = starModel = MBStarModelCreate();
        } else {
            obj->model[i] = Hu3DModelLink(starModel);
        }
        Hu3DModelScaleSet(obj->model[i], 0.5f, 0.5f, 0.5f);
        Hu3DModelAttrChange(obj->model[i], 4, 4);
    }
    obj->func_ptr = chanceTime_TradeObjMain;
}

// One step of Bowser. State 1: comes and explains the game. State 2: comes for the coins.
void chanceTime_KoopaMain(omObjData *obj) {
    switch (chanceTime_KoopaState) {
    case 1:
        switch (chanceTime_KoopaStep) {
        case 0:
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            Hu3DModelAttrChange(obj->model[1], 4, 0);
            obj->rot.y = 0.0f;
            chanceTime_KoopaTime = 0;
            chanceTime_KoopaStep++;
            break;
        case 1:
            if (chanceTime_KoopaTime > 10) {
                Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[3]), 0, 0x1E, 2);
                chanceTime_KoopaStep++;
            }
            chanceTime_KoopaTime++;
            break;
        case 2:
            omAddPrcObj(chanceTime_KoopaIntroMessProc, 0x3F00, 0x800, 0);
            chanceTime_KoopaTime = 0;
            chanceTime_KoopaStep++;
            break;
        case 3:
            chanceTime_KoopaTime++;
            if (chanceTime_KoopaTime > 20) {
                chanceTime_KoopaStep++;
            }
            break;
        case 4:
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[0]), 0, 0x1E, 2);
            chanceTime_KoopaStep++;
            break;
        case 5:
            if (chanceTime_IsMessDone == 1) {
                chanceTime_KoopaStep++;
            }
            break;
        case 6:
            if (obj->rot.y < 90.0f) {
                obj->rot.y += 6.0f;
                if (obj->rot.y >= 90.0f) {
                    obj->rot.y = 90.0f;
                    chanceTime_KoopaStep++;
                }
            }
            break;
        case 7:
            chanceTime_IsHostReady = 1;
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[1]), 0, 0x1E, 2);
            chanceTime_KoopaTime = 0;
            chanceTime_KoopaStep++;
            break;
        case 8:
            if (chanceTime_KoopaTime < 30) {
                chanceTime_KoopaTime++;
                obj->trans.x -= (chanceTime_WalkPos[1].x - chanceTime_WalkPos[0].x) / 30.0f;
                obj->trans.y -= (chanceTime_WalkPos[1].y - chanceTime_WalkPos[0].y) / 30.0f;
                obj->trans.z -= (chanceTime_WalkPos[1].z - chanceTime_WalkPos[0].z) / 30.0f;
            } else {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
                chanceTime_KoopaStep++;
            }
            break;
        case 9:
            chanceTime_KoopaState = 0;
            chanceTime_KoopaTime = 0;
            chanceTime_KoopaStep = 0;
            break;
        }
        break;
    case 2:
        switch (chanceTime_KoopaStep) {
        case 0:
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            Hu3DModelAttrChange(obj->model[1], 4, 0);
            Hu3DMotionCopy(obj->model[0], obj->motion[1]);
            Hu3DMotionAttrChange(obj->model[0], 2, 2);
            obj->rot.y = -90.0f;
            MBStatusDuelPlayerSet(chanceTime_LeftPlayer, chanceTime_LeftPlayer);
            MBStatusShowAll();
            omAddPrcObj(chanceTime_WalkLeftProc, 0x3F00, 0x800, 0);
            chanceTime_KoopaTime = 0;
            chanceTime_KoopaStep++;
            break;
        case 1:
            if (chanceTime_KoopaTime > 30) {
                chanceTime_KoopaTime = 0;
                chanceTime_KoopaStep++;
            }
            chanceTime_KoopaTime++;
            break;
        case 2:
            if (chanceTime_KoopaTime < 30) {
                chanceTime_KoopaTime++;
                obj->trans.x += (chanceTime_WalkPos[1].x - chanceTime_WalkPos[0].x) / 30.0f;
                obj->trans.y += (chanceTime_WalkPos[1].y - chanceTime_WalkPos[0].y) / 30.0f;
                obj->trans.z += (chanceTime_WalkPos[1].z - chanceTime_WalkPos[0].z) / 30.0f;
            } else {
                chanceTime_KoopaStep++;
            }
            break;
        case 3:
            if (obj->rot.y < 0.0f) {
                obj->rot.y += 6.0f;
                if (obj->rot.y >= 0.0f) {
                    obj->rot.y = 0.0f;
                    chanceTime_KoopaStep++;
                }
            }
            break;
        case 4:
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[0]), 0, 0x1E, 2);
            MBStatusTradeFirstMove();
            chanceTime_KoopaStep++;
            break;
        case 5:
            omAddPrcObj(chanceTime_PayMessProc, 0x3F00, 0x800, 0);
            chanceTime_KoopaStep++;
            break;
        case 6:
            if (chanceTime_IsMessDone == 1) {
                chanceTime_KoopaStep++;
                chanceTime_KoopaTime = 0;
            }
            break;
        case 7:
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[3]), 0, 0x1E, 2);
            chanceTime_KoopaTime = 0;
            chanceTime_KoopaStep++;
            break;
        case 8:
            chanceTime_KoopaTime++;
            if (chanceTime_KoopaTime > 30) {
                chanceTime_KoopaStep++;
            }
            break;
        case 9:
            chanceTime_KoopaState = 0;
            chanceTime_KoopaTime = 0;
            chanceTime_KoopaStep = 0;
            MgPlayStatFinishSet();
            break;
        }
        break;
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
}

// Sets up Bowser, who holds Bowser's Chance Time.
void chanceTime_KoopaInit(omObjData *obj) {
    f32 x = chanceTime_WalkPos[1].x;
    f32 y = chanceTime_WalkPos[1].y;
    f32 z = chanceTime_WalkPos[1].z;

    obj->model[0] = LoadFormFile(0xA0068, 0x689);
    obj->model[1] = ModelRead2(0x20, 0x299);
    Hu3DModelScaleSet(obj->model[1], 2.6999998f, 1.0f, 2.6999998f);
    MotionRead(obj, 0, 0xA0068);
    MotionRead(obj, 2, 0xA0069);
    MotionRead(obj, 3, 0xA006A);
    MotionRead(obj, 4, 0xA006B);
    MotionRead(obj, 5, 0xA006C);
    MotionRead(obj, 6, 0xA006D);
    MotionRead(obj, 1, 0xA006E);
    MotionRead(obj, 7, 0xA006F);
    Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    obj->rot.y = 0.0f;
    Hu3DModelPosSet(obj->model[1], x, obj->rot.y, z);
    obj->scale.x = obj->scale.y = obj->scale.z = 1.3499999f;
    obj->func_ptr = chanceTime_KoopaMain;
}

const char chanceTime_FaceTexName3[] = "tex3_DEF";

const char chanceTime_FaceTexName2[] = "tex2_DEF";

const char chanceTime_FaceTexName1[] = "tex1_DEF";

const char chanceTime_FaceTexName0[] = "tex0_DEF";

