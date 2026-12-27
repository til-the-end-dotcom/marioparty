// Bowl Over, a minigame for one player against three: the start, the rules, the bowler, the ball and the camera.
// The bowler rolls a shell down the lane, and the other three stand there as pins and can jump aside. The bowler takes five coins from each player
// who falls, and there is one coin for each other pin. Mario Party 2 has the same minigame.
#include "common.h"
#include "BowlOver.h"

s16 bowlOver_IsBallGone = 0; // the ball has left the lane
s16 D_800FD2D2_BowlOver = 0;
s16 D_800FD2D4_BowlOver = 0;
s16 D_800FD2D6_BowlOver = 0;
u16 bowlOver_IsLaneViewOnly = 0; // the ball is near the pins, one camera fills the screen
u16 bowlOver_IsSplitOff = 0; // the divided screen has been switched off
u16 bowlOver_IsGutter = 0; // the ball has fallen off beside the lane
s16 D_800FD2DE_BowlOver = 0;
s8 bowlOver_IsKoopaGone = 0;
s8 bowlOver_IsKoopaShown = 0;
f32 bowlOver_KoopaSpeed = 0.0f;
s16 bowlOver_KoopaWalkTimer = 0;
s16 bowlOver_KoopaTimer = 0;
u32 bowlOver_IntroTimer = 0;
s8 bowlOver_IsExitReady = 0;
s8 bowlOver_IsResultStarted = 0;
s8 bowlOver_DownNum = 0; // pins that have fallen
s8 bowlOver_IsResultSet = 0;
s8 bowlOver_IsResultCameraSet = 0;
s8 bowlOver_IsMusicStarted = 0;
s8 bowlOver_IsFadeStarted = 0;
s8 bowlOver_Result = 0; // 0: no pin fell, 1: all six, 2: some
s32 bowlOver_EndTime = 0;
s32 bowlOver_EndTimer = 0;
s32 bowlOver_AimTime = 929; // frames left to throw the ball
s32 bowlOver_BowlerStep = 0; // BOWLER_...
s16 bowlOver_ThrowTimer = 0;
s16 bowlOver_IsBallHeld = 0;
s16 bowlOver_IsBowlerMoving = 0;

BowlRange bowlOver_BowlerRanges[] = { // how far to the sides the bowler can walk on each lane
    { -100.0f, 200.0f },
    { -200.0f, 100.0f },
    { -250.0f, 50.0f },
};

u8 bowlOver_IsStandMotion = 0;
u8 bowlOver_IsWalkMotion = 0;
u8 bowlOver_IsRunUp = 1;
u16 bowlOver_IsComLevelSet = 0;
s16 bowlOver_ComLastButtons = 0;
s32 bowlOver_ComTimer = 0;
f32 bowlOver_ComStickX = -1.0f; // -1: not touched
s8 bowlOver_RollFade = 0; // added to the volume of the ball near the pins, 0 and less
f32 bowlOver_BallFallSpeed = 2.0f;
f32 bowlOver_SpinInput = 0.0f;
f32 bowlOver_BallSpeedX = 0.0f;
f32 bowlOver_BallSpeedZ = 0.0f;
f32 bowlOver_BallSpin = 0.0f;
s8 bowlOver_IsSoundStopped = 0;
s8 bowlOver_IsBallLanded = 0;

Vec bowlOver_ViewportScales[] = {
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
};

Vec bowlOver_ViewportPos[] = {
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
};

RectF bowlOver_ScissorRects[] = {
    { 0.0f, 0.0f, 320.0f, 120.0f },
    { 0.0f, 120.0f, 320.0f, 240.0f },
};

s32 D_800FD3A4_BowlOver[3] = { 0 };
s8 bowlOver_IsExitStarted = 0;
f32 bowlOver_Gravity = 1.47f; // used for the first speed of the ball
s8 bowlOver_StickXs[8] = { 0 };
s8 bowlOver_StickYs[8] = { 0 };
s8 bowlOver_StickNo = 0;
s32 bowlOver_RandSeed = 0;
u8 bowlOver_Lane = 0; // 0 to 2
s32 bowlOver_LaneFiles[] = { 0x230003, 0x230004, 0x230005 };

// Finds the bowler, starts the minigame and adds its objects.
void bowlOver_OvlEntry(void) {
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    switch (i) {
    case 1:
        bowlOver_PlayerNos[0] = 1;
        break;
    case 2:
        bowlOver_PlayerNos[0] = 2;
        break;
    case 3:
        bowlOver_PlayerNos[0] = 3;
        break;
    case 0:
    default:
        bowlOver_PlayerNos[0] = 0;
        break;
    }
    for (i = 1, j = 0; i < 4; i++, j++) {
        if (bowlOver_PlayerNos[0] == j) {
            j++;
        }
        bowlOver_PlayerNos[i] = j;
    }
    Hu3DAnimInit(5);
    Hu3DGridHitListInit(&MgHitList, 8);
    HmfSprInit(0x20);
    omInitObjMan(20, 0);
    omSysObjInit();
    bowlOver_CameraInit();
    ScissorSet(0, 0.0f, 0.0f, 0.0f, 0.0f);
    ScissorSet(1, 0.0f, 0.0f, 319.0f, 239.0f);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, 42.0f, 90.0f, 51.0f);
    MgPlayStatInitSet();
    MgPlayStatUpdate();
    GMesPreload("\x82\x72\x82\x73\x82\x60\x82\x71\x82\x73", 1); // "ＳＴＡＲＴ"
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    bowlOver_RandNext();
    bowlOver_RandNext();
    bowlOver_Lane = bowlOver_RandNext() % 3;
    bowlOver_BallObj = omAddObj(15, 8, 0, -1, bowlOver_BallInit);
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(10, 35, 0, -1, bowlOver_LaneInit);
    bowlOver_PinStateInit();
    bowlOver_PinShuffle();
    bowlOver_PinObjs[0] = omAddObj(20, 20, 0, -1, bowlOver_PlayerPin1Init);
    bowlOver_PinObjs[1] = omAddObj(20, 20, 0, -1, bowlOver_PlayerPin2Init);
    bowlOver_PinObjs[2] = omAddObj(20, 20, 0, -1, bowlOver_PlayerPin3Init);
    bowlOver_PinObjs[3] = omAddObj(25, 10, 0, -1, bowlOver_CoinPin1Init);
    bowlOver_PinObjs[4] = omAddObj(25, 10, 0, -1, bowlOver_CoinPin2Init);
    bowlOver_PinObjs[5] = omAddObj(25, 10, 0, -1, bowlOver_CoinPin3Init);
    omAddObj(0, 0, 0, -1, bowlOver_GameMain);
    omAddObj(0, 0, 0, -1, bowlOver_ExitCheck);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(10, 2, 5, -1, bowlOver_BowlerInit);
    SetFadeInTypeAndTime(0, 16);
    bowlOver_PinView = 3;
    bowlOver_BowlerView = 2;
}

// The ball fell off the lane: a Koopa comes out of the shell and walks away. Returns 0 when that is over, or if it did not happen.
s32 bowlOver_KoopaMain(void) {
    Vec4f pos;
    s16 i;
    s32 ret;

    ret = 0;
    if (bowlOver_IsGutter == 1) {
        ret = 1;
        if (bowlOver_IsKoopaShown == 0) {
            bowlOver_CameraSet(0, 1900.0f, 348.5f, 0.0f, 0.0f, bowlOver_BallObj->trans.x, -180.0f, bowlOver_BallObj->trans.z - 1438.0f);
            bowlOver_PinView = bowlOver_BowlerView = 1;
            Hu3DModelCameraSet(MgPlayerObjs[0]->model[0], bowlOver_BowlerView);
            Hu3DModelCameraSet(MgPlayerObjs[0]->model[1], bowlOver_BowlerView);
            for (i = 0; i < 7; i++) {
                Hu3DModelCameraSet(bowlOver_BallObj->model[i], bowlOver_BowlerView);
            }
            ScissorSet(0, 0.0f, 0.0f, 319.0f, 239.0f);
            ScissorSet(1, 0.0f, 0.0f, 0.0f, 0.0f);
            Hu3DCamSetPerspective(0, 45.0f, 80.0f, 8000.0f);
            bowlOver_KoopaTimer = 0;
            bowlOver_KoopaWalkTimer = 0;
            bowlOver_IsKoopaShown = 1;
            Hu3DModelPosSet(bowlOver_BallObj->model[2], bowlOver_BallObj->trans.x, bowlOver_BallObj->trans.y, bowlOver_BallObj->trans.z);
            Hu3DModelRotSet(bowlOver_BallObj->model[2], bowlOver_BallObj->rot.x, bowlOver_BallObj->rot.y, bowlOver_BallObj->rot.z);
            Hu3DModelPosSet(bowlOver_BallObj->model[3], bowlOver_BallObj->trans.x, bowlOver_BallObj->trans.y + 70.0f, bowlOver_BallObj->trans.z + 50.0f);
            Hu3DModelScaleSet(bowlOver_BallObj->model[3], 6.0f, 6.0f, 6.0f);
            Hu3DModelAttrChange(bowlOver_BallObj->model[3], 4, 0);
            pos.x = bowlOver_BallObj->trans.x - 100.0f;
            pos.y = bowlOver_BallObj->trans.y;
            pos.z = bowlOver_BallObj->trans.z;
            pos.w = 0.0f;
            Hu3DGridHitCheck((*MgFloorObjs)->model[0], (s32) &MgHitList, (s32) MgFaceCallInsideCheck, (s32) &pos);
            if (Hu3DGridHitListNext((s32) &MgHitList) == 0) {
                bowlOver_KoopaDir = 0;
            } else {
                bowlOver_KoopaDir = 1;
            }
            PlaySound(0x25B);
        }
        if (bowlOver_IsKoopaGone == 0) {
            bowlOver_KoopaTimer++;
            if (bowlOver_KoopaTimer < 0x21) {
                if (bowlOver_KoopaTimer & 2) {
                    Hu3DModelAttrChange(bowlOver_BallObj->model[0], 4, 0);
                    Hu3DModelAttrChange(bowlOver_BallObj->model[2], 4, 4);
                } else {
                    Hu3DModelAttrChange(bowlOver_BallObj->model[0], 4, 4);
                    Hu3DModelAttrChange(bowlOver_BallObj->model[2], 4, 0);
                }
                if (bowlOver_KoopaTimer == 0x19) {
                    Hu3DModelPosSet(bowlOver_BallObj->model[4], bowlOver_BallObj->trans.x, bowlOver_BallObj->trans.y, bowlOver_BallObj->trans.z);
                    Hu3DModelScaleSet(bowlOver_BallObj->model[4], 5.0f, 5.0f, 5.0f);
                    Hu3DModelAttrChange(bowlOver_BallObj->model[4], 4, 0);
                }
            }
            if (bowlOver_KoopaTimer == 0x21) {
                Hu3DModelAttrChange(bowlOver_BallObj->model[0], 4, 4);
                Hu3DModelAttrChange(bowlOver_BallObj->model[2], 4, 4);
                Hu3DModelAttrChange(bowlOver_BallObj->model[3], 4, 4);
                Hu3DModelAttrChange(bowlOver_BallObj->model[4], 4, 4);
                Hu3DModelAttrChange(bowlOver_BallObj->model[5], 4, 0);
                bowlOver_BallObj->trans.y = 0.0f;
                Hu3DModelPosSet(bowlOver_BallObj->model[5], bowlOver_BallObj->trans.x, bowlOver_BallObj->trans.y, bowlOver_BallObj->trans.z);
                PlaySound(0x264);
            }
            if (bowlOver_KoopaTimer == 0x3F) {
                Hu3DModelAttrChange(bowlOver_BallObj->model[5], 4, 4);
                Hu3DModelAttrChange(bowlOver_BallObj->model[6], 4, 0);
                Hu3DModelPosSet(bowlOver_BallObj->model[6], bowlOver_BallObj->trans.x, bowlOver_BallObj->trans.y, bowlOver_BallObj->trans.z);
            }
            if (bowlOver_KoopaTimer >= 0x40) {
                bowlOver_KoopaSpeed += 4.0f;
                if (bowlOver_KoopaDir == 0) {
                    bowlOver_BallObj->rot.y = 90.0f;
                    bowlOver_BallObj->trans.x += bowlOver_KoopaSpeed;
                } else {
                    bowlOver_BallObj->rot.y = 270.0f;
                    bowlOver_BallObj->trans.x -= bowlOver_KoopaSpeed;
                }
                if ((bowlOver_BallObj->trans.x < 0.0f) ? (-bowlOver_BallObj->trans.x > 835.0f) : (bowlOver_BallObj->trans.x > 835.0f)) {
                    bowlOver_BallObj->rot.y = 180.0f;
                    if (bowlOver_KoopaDir == 0) {
                        bowlOver_BallObj->trans.x = 835.0f;
                    } else {
                        bowlOver_BallObj->trans.x = -835.0f;
                    }
                    bowlOver_BallObj->trans.z += bowlOver_KoopaSpeed;
                }
                Hu3DModelRotSet(bowlOver_BallObj->model[6], bowlOver_BallObj->rot.x, bowlOver_BallObj->rot.y, bowlOver_BallObj->rot.z);
                Hu3DModelPosSet(bowlOver_BallObj->model[6], bowlOver_BallObj->trans.x, bowlOver_BallObj->trans.y, bowlOver_BallObj->trans.z);
                if (bowlOver_KoopaWalkTimer++ >= 0x4A) {
                    Hu3DModelAttrChange(bowlOver_BallObj->model[0], 4, 4);
                    Hu3DModelAttrChange(bowlOver_BallObj->model[1], 4, 4);
                    Hu3DModelAttrChange(bowlOver_BallObj->model[6], 4, 4);
                    bowlOver_IsKoopaGone = 1;
                }
            }
            bowlOver_ShadowUpdate(bowlOver_BallObj);
        } else {
            ret = 0;
        }
    }
    return ret;
}

// The steps of the game: start, throw, result and end.
void bowlOver_GameMain(void) {
    s16 i;
    s16 line;
    u16 busy;

    MgPlayStatUpdate();
    switch (mgPlayStat) {
        case 0:
            if (bowlOver_IsMusicStarted == 0) {
                PlayMusic(30);
                bowlOver_IsMusicStarted = 1;
            }
            if (bowlOver_IntroTimer < 30) {
                bowlOver_CameraSet(1, 1900.0f, 360.5f, 0.0f, 0.0f, 0.0f, 1240.0 - (f32) bowlOver_IntroTimer * 29.666666666666668, (f32) bowlOver_IntroTimer * 150.0 + -5360.0);
            }
            if (bowlOver_IntroTimer == 30) {
                bowlOver_CameraSet(1, 1900.0f, 360.5f, 0.0f, 0.0f, 0.0f, 350.0f, -860.0f);
            }
            if (bowlOver_IntroTimer == 43) {
                GMesCreate(0);
            }
            if (bowlOver_IntroTimer - 30 < 60) {
                line = (bowlOver_IntroTimer - 30) * 2.0;
                ScissorSet(0, 0.0f, 0.0f, 319.0f, line);
                ScissorSet(1, 0.0f, line + 1, 319.0f, 239.0f);
            }
            if (bowlOver_IntroTimer >= 90) {
                ScissorSet(0, 0.0f, 0.0f, 319.0f, 119.0f);
                ScissorSet(1, 0.0f, 121.0f, 319.0f, 239.0f);
                if (GMesStatAllGet() == 0 || (GMesStatAllGet() & 2)) {
                    GMesCreate(8, 30, 160, 24);
                    GMesTimerValueSet(30);
                    MgPlayStatGameSet();
                    bowlOver_IsResultSet = 0;
                    bowlOver_IsResultCameraSet = 0;
                }
            }
            bowlOver_IntroTimer++;
            break;
        case 1:
            if (bowlOver_IsLaneViewOnly == 1 && bowlOver_IsSplitOff == 0) {
                ScissorSet(0, 0.0f, 0.0f, 319.0f, 239.0f);
                ScissorSet(1, 0.0f, 0.0f, 0.0f, 0.0f);
                bowlOver_PinView = 1;
                bowlOver_IsSplitOff = 1;
            }
            if (bowlOver_IsBallGone == 1) {
                busy = 0;
                for (i = 0; i < 6; i++) {
                    if (bowlOver_Pins[i].isDown == 1 && bowlOver_Pins[i].isGone == 0) {
                        busy = 1;
                        break;
                    }
                    if (bowlOver_PinMotions[i].isWobbling != 0) {
                        busy = 1;
                        break;
                    }
                    if (bowlOver_PinMotions[i].isJumping != 0) {
                        busy = 1;
                        break;
                    }
                }
                if (busy != 1) {
                    for (i = 0; i < 6; i++) {
                        if (bowlOver_Pins[i].isDown == 1) {
                            bowlOver_DownNum++;
                        }
                    }
                    if (bowlOver_IsGutter == 1 || bowlOver_DownNum == 0) {
                        if (_CheckFlag(FLAG_ISLAND)) {
                            GMesCreate(2);
                        } else {
                            GMesCreate(14);
                        }
                    } else if (bowlOver_DownNum >= 6) {
                        if (_CheckFlag(FLAG_ISLAND)) {
                            GMesCreate(2);
                        } else {
                            GMesCreate(11);
                        }
                    } else {
                        GMesCreate(2);
                    }
                    HuAudSeqFadeOut(40);
                    HuAudFXStopAll();
                    MgPlayStatFinishSet();
                }
            }
            break;
        case 2:
            if ((s8) bowlOver_KoopaMain() == 0) {
                if (bowlOver_IsResultSet == 0) {
                    if (bowlOver_IsResultCameraSet == 0) {
                        bowlOver_CameraSet(0, 1900.0f, 350.5f, 0.0f, 0.0f, MgPlayerObjs[0]->trans.x, 20.0f, -830.0f);
                        bowlOver_BowlerView = 1;
                        bowlOver_PinView = 1;
                        Hu3DModelCameraSet(MgPlayerObjs[0]->model[0], 1);
                        Hu3DModelCameraSet(MgPlayerObjs[0]->model[1], bowlOver_BowlerView);
                        ScissorSet(0, 0.0f, 0.0f, 319.0f, 239.0f);
                        ScissorSet(1, 0.0f, 0.0f, 0.0f, 0.0f);
                        Hu3DCamSetPerspective(0, 20.0f, 80.0f, 8000.0f);
                        MgPlayerObjs[0]->rot.y = 0.0f;
                        bowlOver_IsResultCameraSet = 1;
                        Hu3DMotionCopy(MgPlayerObjs[0]->model[0], MgPlayerObjs[0]->motion[4]);
                    } else {
                        for (i = 0; i < 4; i++) {
                            GwPlayer[bowlOver_PlayerNos[i]].coins_mg += bowlOver_Coins[bowlOver_PlayerNos[i]] - GwPlayer[bowlOver_PlayerNos[i]].coins;
                        }
                        if (bowlOver_IsGutter == 1 || bowlOver_DownNum == 0) {
                            bowlOver_Result = 0;
                        } else {
                            if (bowlOver_DownNum >= 6) {
                                bowlOver_Result = 1;
                            } else {
                                bowlOver_Result = 2;
                            }
                        }
                        bowlOver_IsResultSet = 1;
                    }
                } else if (bowlOver_IsResultStarted == 0) {
                    if (GMesStatAllGet() == 0 || (GMesStatAllGet() & 2)) {
                        if (_CheckFlag(FLAG_ISLAND)) {
                            bowlOver_EndTime = 0x39;
                            bowlOver_IsResultStarted = 1;
                        } else {
                            switch (bowlOver_Result) {
                                case 1:
                                    Hu3DMotionCopy(MgPlayerObjs[0]->model[0], MgPlayerObjs[0]->motion[1]);
                                    PlayMusic(0x37);
                                    bowlOver_EndTime = 0x48;
                                    bowlOver_IsResultStarted = 1;
                                    break;
                                case 2:
                                    Hu3DMotionCopy(MgPlayerObjs[0]->model[0], MgPlayerObjs[0]->motion[1]);
                                    PlayMusic(0x33);
                                    bowlOver_EndTime = 0x39;
                                    bowlOver_IsResultStarted = 1;
                                    break;
                                case 0:
                                    PlayMusic(0x34);
                                    Hu3DMotionCopy(MgPlayerObjs[0]->model[0], MgPlayerObjs[0]->motion[0]);
                                    bowlOver_EndTime = 0x4D;
                                    bowlOver_IsResultStarted = 1;
                                    break;
                            }
                        }
                        bowlOver_EndTimer = 0;
                    }
                } else if (bowlOver_EndTimer < bowlOver_EndTime) {
                    if (_CheckFlag(FLAG_ISLAND) == 0) {
                        switch (bowlOver_Result) {
                            case 1:
                            case 2:
                                if (GwPlayer[bowlOver_PlayerNos[0]].coins_mg >= 10 && bowlOver_EndTimer == 0x24) {
                                    CharFXPlayPlayer(0x451, bowlOver_PlayerNos[0]);
                                }
                                break;
                            case 0:
                                if (bowlOver_EndTimer == 0x12) {
                                    CharFXPlayPlayer(0x44A, bowlOver_PlayerNos[0]);
                                }
                                break;
                        }
                    }
                    bowlOver_EndTimer++;
                } else if (_CheckFlag(FLAG_ISLAND) || Hu3DMotionTimeGet(MgPlayerObjs[0]->model[0]) >= Hu3DModelMotionMaxTimeGet(MgPlayerObjs[0]->model[0])) {
                    MgPlayStatExitSet();
                }
            }
            break;
        case 3:
            if (bowlOver_IsExitReady == 0) {
                if (GMesWait() == 0) {
                    bowlOver_IsExitReady = 1;
                }
            } else if (bowlOver_IsFadeStarted == 0) {
                InitFadeOut(0, 20);
                bowlOver_IsFadeStarted = 1;
            } else if (WipeStatGet() == 0) {
                GMesSprClose();
                omOvlReturnEx(1);
            }
            break;
    }
}

// Loads the bowler at the place for the lane.
void bowlOver_BowlerInit(omObjData *obj) {
    f32 startX;
    s32 charNo;
    s32 dir;
    s32 file;

    startX = 0.0f;
    charNo = GwPlayer[*bowlOver_PlayerNos].character;
    dir = CharFileNoTbl[charNo].motionDir;
    file = CharFileNoTbl[charNo].model[1];
    switch (bowlOver_Lane) {
    case 0:
        startX = 35.0f;
        break;
    case 1:
        startX = -200.0f;
        break;
    case 2:
        startX = -235.0f;
        break;
    }
    bowlOver_BowlerCreate(obj, dir, file, *bowlOver_PlayerNos, startX, 0.0f, 300.0f);
}

// Sets the size and place of the shadow of the bowler.
void bowlOver_BowlerShadowSet(omObjData *obj) {
    f32 size;

    size = 0.0f;
    switch (*(u16 *) &CharFileNoTbl[GwPlayer[*bowlOver_PlayerNos].character].motionDir) {
    case 1:
    case 2:
        size = 0.6f;
        break;
    case 5:
        size = 1.0f;
        break;
    case 3:
        size = 0.9f;
        break;
    case 4:
    case 6:
        size = 0.8f;
        break;
    }
    Hu3DModelScaleSet(obj->model[1], size * 2.5, 1.0f, size * 2.5);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 8.0f, obj->trans.z);
}

// The bowler steps to the side, runs up and throws.
void bowlOver_BowlerMove(omObjData *obj) {
    s8 port;

    if (bowlOver_IsBallHeld == 0) {
        bowlOver_BallHold(obj, bowlOver_BallObj);
        bowlOver_IsBallHeld = 1;
    }
    bowlOver_BowlerShadowSet(obj);
    Hu3DModelCameraSet(MgPlayerObjs[0]->model[BOWLER_MODEL], bowlOver_BowlerView);
    Hu3DModelCameraSet(MgPlayerObjs[0]->model[BOWLER_MODEL_SHADOW], bowlOver_BowlerView);
    if (mgPlayStat == MG_PLAY_GAME) {
        if (CenterM[1].z < -1900.0f) {
            Hu3DModelCameraSet(obj->model[BOWLER_MODEL], 0);
            Hu3DModelCameraSet(obj->model[BOWLER_MODEL_SHADOW], 0);
        }
        port = ((MgPlayerData *)obj->data)->padNo;
        switch (bowlOver_BowlerStep) {
            case BOWLER_AIM:
                GMesTimerValueSet(bowlOver_AimTime / 30);
                if (bowlOver_AimTime > 0) {
                    bowlOver_AimTime--;
                }
                if (ContStkX[port] > 50) {
                    obj->trans.x += 5.0f;
                    if (obj->trans.x > bowlOver_BowlerRanges[bowlOver_Lane].max) {
                        obj->trans.x = bowlOver_BowlerRanges[bowlOver_Lane].max;
                    }
                    bowlOver_IsBowlerMoving = 1;
                } else if (ContStkX[port] < -50) {
                    obj->trans.x -= 5.0f;
                    if (obj->trans.x < bowlOver_BowlerRanges[bowlOver_Lane].min) {
                        obj->trans.x = bowlOver_BowlerRanges[bowlOver_Lane].min;
                    }
                    bowlOver_IsBowlerMoving = 1;
                } else {
                    bowlOver_IsBowlerMoving = 0;
                }
                if (bowlOver_IsBowlerMoving == 0) {
                    if (bowlOver_IsStandMotion == 0) {
                        Hu3DMotionCopy(obj->model[BOWLER_MODEL], obj->motion[BOWLER_MOTION_WALK]);
                        Hu3DMotionAttrChange(obj->model[BOWLER_MODEL], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
                        bowlOver_IsStandMotion = 1;
                        bowlOver_IsWalkMotion = 0;
                    }
                } else if (bowlOver_IsWalkMotion == 0) {
                    Hu3DMotionCopy(obj->model[BOWLER_MODEL], obj->motion[BOWLER_MOTION_WALK]);
                    Hu3DMotionAttrChange(obj->model[BOWLER_MODEL], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                    bowlOver_IsStandMotion = 0;
                    bowlOver_IsWalkMotion = 1;
                }
                if ((ContBtnTrg[port] & A_BUTTON) || bowlOver_AimTime == 0) {
                    Hu3DMotionCopy(obj->model[BOWLER_MODEL], obj->motion[BOWLER_MOTION_THROW]);
                    bowlOver_BowlerStep++;
                    bowlOver_ThrowTimer = 0;
                    GMesTimerEnd();
                }
                Hu3DMotionTimeReset(HmfModelData[obj->model[BOWLER_MODEL]].hmf);
                break;
            case BOWLER_THROW:
                if (bowlOver_IsRunUp == 1) {
                    obj->trans.z -= 6.0f;
                    Hu3DModelPosSet(obj->model[BOWLER_MODEL], obj->trans.x, obj->trans.y, obj->trans.z);
                } else {
                    bowlOver_BowlerStep++;
                }
                if (bowlOver_ThrowTimer++ == 55) {
                    bowlOver_IsRunUp = 0;
                    bowlOver_BallRelease(obj, obj->trans.x + 100.0f, obj->trans.y + 50.0f, obj->trans.z - 10.0f);
                    PlaySound(0x257);
                }
                break;
        }
    }
}

// Runs the bowler every frame. A computer player throws after a fixed time, steers along the lane with fixed movements, and then toward the middle of
// the three players.
void bowlOver_BowlerMain(omObjData *obj) {
    BowlerWork *work;
    s8 padNo;
    u16 btn;
    s16 i;
    f32 middleX;

    work = obj->data;
    padNo = work->padNo;
    btn = 0;
    if (GwPlayer[work->playerNo].flags & 1) {
        if (bowlOver_IsComLevelSet == 0) {
            switch (GwPlayer[work->playerNo].cpu_difficulty) {
            case 0:
                bowlOver_ComPower = -10.0f;
                break;
            case 1:
                bowlOver_ComPower = 0.0f;
                break;
            case 2:
                bowlOver_ComPower = 3.0f;
                break;
            case 3:
                bowlOver_ComPower = 5.0f;
                break;
            }
            switch (bowlOver_Lane) {
            case 0:
                bowlOver_ComWalkStart = 90;
                bowlOver_ComWalkEnd = 100;
                bowlOver_ComThrowTime.time = 120;
                bowlOver_ComSteerTime = 280;
                bowlOver_ComAimStart = 350;
                break;
            case 1:
                bowlOver_ComWalkStart = 100;
                bowlOver_ComWalkEnd = 120;
                bowlOver_ComThrowTime.time = 125;
                bowlOver_ComSteerTime = 205;
                bowlOver_ComAimStart = 290;
                break;
            case 2:
                bowlOver_ComWalkStart = 90;
                bowlOver_ComWalkEnd = 118;
                bowlOver_ComThrowTime.time = 120;
                bowlOver_ComSteerTime = 194;
                bowlOver_ComAimStart = 346;
                break;
            }
            switch (GwPlayer[work->playerNo].cpu_difficulty) {
            case 0:
                bowlOver_ComSteerTime -= guRandom() % 30;
                break;
            case 1:
                bowlOver_ComSteerTime -= guRandom() % 10;
                break;
            case 2:
            case 3:
                break;
            }
            bowlOver_IsComLevelSet = 1;
        }
        middleX = 0.0f;
        for (i = 0; i < 3; i++) {
            middleX += bowlOver_PinObjs[i]->trans.x;
        }
        middleX /= 3.0f;
        if (bowlOver_ComTimer == bowlOver_ComWalkStart) {
            switch (bowlOver_Lane) {
            case 0:
                bowlOver_ComStickX = 0.0f;
                break;
            case 1:
                bowlOver_ComStickX = -50.0f;
                break;
            case 2:
                bowlOver_ComStickX = -50.0f;
                break;
            }
        }
        if (bowlOver_ComTimer == bowlOver_ComWalkEnd) {
            bowlOver_ComStickX = 0.0f;
        }
        if (bowlOver_ComTimer == bowlOver_ComThrowTime.time) {
            btn = 0x8000;
        }
        if (bowlOver_ComSteerTime < bowlOver_ComTimer && bowlOver_ComTimer < bowlOver_ComSteerTime + 10) {
            switch (bowlOver_Lane) {
            case 0:
                bowlOver_ComStickX = -5.0f;
                break;
            case 1:
                bowlOver_ComStickX = -20.0f;
                break;
            case 2:
                bowlOver_ComStickX = -10.0f;
                break;
            }
        }
        switch (bowlOver_Lane) {
        case 0:
            if (bowlOver_ComTimer == 282) {
                bowlOver_ComStickX = 0.0f;
            }
            break;
        case 1:
            if (bowlOver_ComTimer == 220) {
                bowlOver_ComStickX = 0.0f;
            }
            break;
        case 2:
            if (bowlOver_ComTimer > 230 && bowlOver_ComTimer < 249) {
                bowlOver_ComStickX = 70.0f;
            }
            if (bowlOver_ComTimer > 264 && bowlOver_ComTimer < 300) {
                bowlOver_ComStickX = -70.0f;
            }
            if (bowlOver_ComTimer == 301) {
                bowlOver_ComStickX = 0.0f;
            }
            break;
        }
        if (bowlOver_ComTimer > bowlOver_ComAimStart) {
            switch (bowlOver_Lane) {
            case 0:
                if (bowlOver_BallObj->trans.x < middleX) {
                    bowlOver_ComStickX = bowlOver_ComPower + 40.0f;
                } else {
                    bowlOver_ComStickX = -40.0f - bowlOver_ComPower;
                }
                break;
            case 1:
                if (bowlOver_BallObj->trans.x < middleX) {
                    bowlOver_ComStickX = bowlOver_ComPower + 16.0f;
                } else {
                    bowlOver_ComStickX = -16.0f - bowlOver_ComPower;
                }
                break;
            case 2:
                if (bowlOver_BallObj->trans.x < middleX) {
                    bowlOver_ComStickX = bowlOver_ComPower + 40.0f;
                } else {
                    bowlOver_ComStickX = -40.0f - bowlOver_ComPower;
                }
                break;
            }
        }
        if (ContBtn[padNo] & 0x1000) {
            btn |= 0x1000;
        }
        ContBtnTrg[padNo] = ContBtn[padNo] = btn;
        ContBtnTrg[padNo] = btn & (btn ^ bowlOver_ComLastButtons);
        bowlOver_ComLastButtons = btn;
        if (bowlOver_ComStickX == -1.0f) {
            ContStkX[padNo] = 0;
            ContStkY[padNo] = 0;
        } else {
            ContStkX[padNo] = bowlOver_ComStickX;
            ContStkY[padNo] = 0;
        }
    }
    bowlOver_ComTimer++;
    bowlOver_BowlerMove(obj);
}

// Loads the models and motions of the bowler.
void bowlOver_BowlerCreate(omObjData *obj, s32 dir, s32 file, u16 playerNo, f32 x, f32 y, f32 z) {
    BowlerWork *work;
    u32 dirNo;

    obj->data = HuMemAllocTag(0xE8, 0x7918);
    memset(obj->data, 0, 0xE8);
    work = obj->data;
    work->motions = HuMemAllocTag(obj->mtncnt * 4, 0x7918);
    work->padNo = GwPlayer[playerNo].port;
    obj->model[0] = LoadFormFile(dir | file, 0x699);
    obj->model[1] = ModelRead2(6, 0x699);
    guRandom();
    MotionRead(obj, 0, dir | 0x10);
    guRandom();
    MotionRead(obj, 1, dir | 0xF);
    MotionRead(obj, 2, dir | 0x75);
    MotionRead(obj, 3, dir | 0x6A);
    MotionRead(obj, 4, dir);
    MgObjTransSet((s32) obj, x, y, z);
    dirNo = (u32) dir >> 0x10;
    Hu3DModelPosSet(obj->model[0], x, y, z);
    ((void (*)(omObjData *, f32, f32, f32)) MgObjRotSet)(obj, 0.0f, 180.0f, 0.0f);
    obj->scale.x = 1.5f;
    obj->scale.y = 1.5f;
    obj->scale.z = 1.5f;
    obj->func_ptr = bowlOver_BowlerMain;
    work->motionLockF = 0;
    work->speedScale = 1.0f;
    work->loopCount = -1;
    work->velY = 1000.0f;
    work->stateFlags = 0;
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet((s32) obj, 150.0f);
    MgPlayerPunchReachSet((s32) obj, 20.0f);
    MgPlayerHitFlagSet((s32) obj, 0, 2);
    switch (dirNo) {
    case 5:
        work->squashScale = 0.7f;
        break;
    case 3:
        work->squashScale = 0.9f;
        break;
    case 4:
        work->squashScale = 0.8f;
        break;
    default:
        work->squashScale = 1.0f;
        break;
    }
    work->playerNo = playerNo;
    Hu3DMotionCopy(obj->model[0], obj->motion[2]);
    Hu3DMotionAttrChange(obj->model[0], 1, 1);
    bowlOver_Coins[*bowlOver_PlayerNos] = GwPlayer[*bowlOver_PlayerNos].coins;
}

// Runs the shell: it falls onto the lane, rolls, turns with the stick and drops at the end.
void bowlOver_BallMain(omObjData *obj) {
    BallWork *work;
    f32 spin;
    f32 turn;
    s8 vol;
    s8 rollVol;
    s8 spinVol;
    s16 pitch;

    work = obj->data;
    if ((mgPlayStat == 1) && !(work->flags & 0x20)) {
        Hu3DModelCameraSet(obj->model[1], bowlOver_PinView);
        bowlOver_ShadowUpdate(obj);
        if (bowlOver_IsBallGone != 1) {
            if (obj->trans.z > -5450.0f) {
                if (obj->trans.y <= 0.0f) {
                    obj->trans.y = 0.0f;
                    if (bowlOver_IsBallLanded == 0) {
                        bowlOver_BallSounds.roll = PlaySound(0x258);
                        bowlOver_BallSounds.spin = PlaySound(0x25A);
                        HuAudFXVolSet(bowlOver_BallSounds.spin, 0);
                        bowlOver_IsBallLanded = 1;
                    }
                } else {
                    obj->trans.y -= bowlOver_BallFallSpeed;
                    bowlOver_BallFallSpeed *= 1.2f;
                }
                bowlOver_BallSpeedZ = 25.0f;
                bowlOver_SpinInput = ContStkX[((s8 *) (*MgPlayerObjs)->data)[0x56]] * 1.6;
                bowlOver_BallSpin -= bowlOver_SpinInput;
                spin = bowlOver_BallSpin / 9.0f;
                if (((spin < 0.0f) ? -spin : spin) < 263.0f) {
                    turn = spin;
                } else {
                    turn = 263.0f;
                }
                obj->rot.y += turn;
                bowlOver_BallSpeedX -= bowlOver_BallSpin / 1700.0f;
                bowlOver_BallSpin *= 0.9;
                vol = fabs((turn / 263.0f) * 200.0f);
                if (vol > 0x5E) {
                    vol = 0x5E;
                }
                pitch = (fabs(turn / 120.0f) * 500.0) + -500.0;
                if (pitch > 0) {
                    pitch = 0;
                }
                if (bowlOver_IsSoundStopped == 0) {
                    if (bowlOver_IsLaneViewOnly == 1) {
                        bowlOver_RollFade -= 2;
                        rollVol = bowlOver_RollFade + 0x7F;
                        if (rollVol < 0) {
                            rollVol = 0;
                        }
                        spinVol = vol + bowlOver_RollFade;
                        if (spinVol < 0) {
                            spinVol = 0;
                        }
                        HuAudFXVolSet(bowlOver_BallSounds.roll, rollVol);
                        HuAudFXVolSet(bowlOver_BallSounds.spin, spinVol);
                    } else {
                        HuAudFXVolSet(bowlOver_BallSounds.spin, vol);
                    }
                    HuAudFXPitchSet(bowlOver_BallSounds.spin, pitch);
                }
                obj->trans.x += bowlOver_BallSpeedX;
                bowlOver_BallSpeedZ *= 0.95;
                obj->trans.z -= bowlOver_BallSpeedZ;
                CenterM[1].z -= bowlOver_BallSpeedZ;
                CenterM[1].x += bowlOver_BallSpeedX;
                ((void (*)()) bowlOver_BallWallCheck)(obj, &bowlOver_BallSpeedX, &bowlOver_BallSpeedZ);
                if (bowlOver_IsGutter == 0) {
                    if ((bowlOver_IsLaneViewOnly == 0) && (obj->trans.z < -4300.0f)) {
                        bowlOver_IsLaneViewOnly = 1;
                    }
                } else if (bowlOver_IsSoundStopped == 0) {
                    HuAudFXStop(bowlOver_BallSounds.roll);
                    HuAudFXStop(bowlOver_BallSounds.spin);
                    bowlOver_IsSoundStopped = 1;
                }
            } else {
                bowlOver_BallSpeedZ = 25.0f;
                obj->trans.y -= 10.0f;
                if (obj->trans.y < -100.0f) {
                    if (bowlOver_IsSoundStopped == 0) {
                        HuAudFXStop(bowlOver_BallSounds.roll);
                        HuAudFXStop(bowlOver_BallSounds.spin);
                        bowlOver_IsSoundStopped = 1;
                    }
                    bowlOver_IsBallGone = 1;
                }
            }
        }
    }
}

// Loads the shell and the models of the Koopa.
void bowlOver_BallInit(omObjData *obj) {
    BallWork *work;
    u16 sprite;

    work = HuMemAllocTag(0x6C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x6C);
    obj->model[0] = ModelRead2(0x11, 0x499);
    obj->model[1] = ModelRead2(6, 0x699);
    obj->model[2] = ModelRead2(0x11, 0x489);
    bowlOver_ModelColorSet(obj->model[2], 0xFF, 0xC0, 0x20);
    Hu3DModelDynamicFree(obj->model[2]);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    sprite = ReadImgPackand(0x23000F, 0xA89, 8);
    obj->model[3] = HmfSprData[sprite].model;
    HmfModelObjAttrSet(obj->model[3], 0x70000000, 0x70000000);
    HmfSprColorSet(sprite, 0xB4, 0xC8, 0xFF);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    obj->model[4] = ModelRead2(0x19, 0x68D);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    obj->model[5] = ModelRead2(0x230007, 0x68D);
    Hu3DModelAttrChange(obj->model[5], 4, 4);
    obj->model[6] = ModelRead2(0x230008, 0x68D);
    Hu3DModelAttrChange(obj->model[6], 4, 4);
    work->lifeTime = 0;
    work->unk_52[2] = 1;
    work->unk_44 = 0.1f;
    work->radius = 30.0f;
    work->height = 50.0f;
    work->rotY = 0;
    work->timer = 0;
    work->velY = 1000.0f;
    work->unk_52[0] = 3;
    work->holdSpeedScale = 0.5f;
    work->flags = 0x40;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelCameraSet(obj->model[1], 0);
    obj->func_ptr = bowlOver_BallMain;
}

// Sets up the two cameras: 0 shows the pins, 1 follows the bowler and the ball.
void bowlOver_CameraInit(void) {
    omObjData *camera;
    s16 i;

    InitCameras(2);
    camera = omAddObj(0x7FDA, 0, 0, -1, bowlOver_CameraUpdate);
    omSetStatBit(camera, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    for (i = 0; i < 2; i++) {
        Hu3DCamSetPerspective(i, 53.0f, 80.0f, 8000.0f);
        CameraViewportSet(i, &bowlOver_ViewportScales[i], &bowlOver_ViewportPos[i]);
        CameraScissorSet(i, &bowlOver_ScissorRects[i]);
    }
    bowlOver_CameraSet(0, 939.0f, 326.0f, 0.0f, 0.0f, 0.0f, -86.8f, -4828.6f);
    bowlOver_CameraSet(1, 1900.0f, 360.5f, 0.0f, 0.0f, 0.0f, 350.0f, -860.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    bowlOver_CameraUpdate(camera);
}

// Moves the camera each frame.
void bowlOver_CameraUpdate(omObjData *obj) {
    s16 i;

    for (i = 0; i < 2; i++) {
        Vec pos, vec, up;
        f32 rotX = CRotM[i].x;
        f32 rotY = CRotM[i].y;

        pos.x = CenterM[i].x + sindf(rotY) * cosdf(rotX) * CZoomM[i];
        pos.y = CenterM[i].y + -sindf(rotX) * CZoomM[i];
        pos.z = CenterM[i].z + cosdf(rotY) * cosdf(rotX) * CZoomM[i];
        vec.x = CenterM[i].x;
        vec.y = CenterM[i].y;
        vec.z = CenterM[i].z;
        up.x = sindf(rotY) * sindf(rotX);
        up.y = cosdf(rotX);
        up.z = cosdf(rotY) * sindf(rotX);
        Hu3DCamSetPositionOrientation(i, &pos, &vec, &up);
        Hu3DCamUpdateMtx(i);
    }
}

// Takes the textures off a model and gives it one color.
void bowlOver_ModelColorSet(s16 modelId, u8 r, u8 g, u8 b) {
    s16 i;
    s16 j;
    s32 faceNo;
    HmfFace *face;
    HmfObjData *object;
    HmfData *hmf2;

    hmf2 = HmfModelData[modelId].hmf;
    j = 0;
    if (hmf2->objNum > 0) {
        do {
            object = &hmf2->objs[j];
            for (i = 0; i < (s16) object->faceNum; i++) {
                faceNo = i;
                (&object->faces[faceNo])->vtxNum |= 0x80;
                face = &object->faces[faceNo];
                face->vtxMatNo[3] = 0;
                face->vtxMatNo[2] = 0;
                face->vtxMatNo[1] = 0;
                face->vtxMatNo[0] = 0;
            }
            j++;
        } while (j < hmf2->objNum);
    }
    Hu3DModelRemakeStatic(modelId);
    bowlOver_ModelVtxColorSet(modelId, r, g, b);
}

// Gives all points of a model one color.
void bowlOver_ModelVtxColorSet(s16 modelId, s32 r, s32 g, s32 b) {
    s16 i;
    s16 j;
    u16 vtxNum;
    HmfData *hmf2;
    HmfVtx *vtx;

    hmf2 = HmfModelData[modelId].hmf;
    if (hmf2 != NULL) {
        j = 0;
        if (hmf2->objNum > 0) {
            do {
                vtxNum = (&hmf2->objs[j])->vtxNum;
                vtx = &hmf2->vtxBuf[Hu3DBufNo][(&hmf2->objs[j])->vtxStart];
                for (i = 0; i < (s16) vtxNum; i++) {
                    vtx->col.r = r;
                    vtx->col.g = g;
                    vtx->col.b = b;
                    vtx++;
                }
                j++;
            } while (j < hmf2->objNum);
        }
    }
}

// Sets the camera.
void bowlOver_CameraSet(s16 camera, f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    CZoomM[camera] = zoom;
    CRotM[camera].x = rotX;
    CRotM[camera].y = rotY;
    CRotM[camera].z = rotZ;
    CenterM[camera].x = x;
    CenterM[camera].y = y;
    CenterM[camera].z = z;
}

// Leaves the game early.
void bowlOver_ExitCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        if (bowlOver_IsExitStarted == 0) {
            InitFadeOut(0, 20);
            bowlOver_IsExitStarted = 1;
        } else if (WipeStatGet() == 0) {
            HuAudSeqFadeOut(40);
            GMesSprClose();
            omOvlReturnEx(1);
        }
    }
}

// Keeps the shadow under a pin, smaller when it jumps.
void bowlOver_ShadowUpdate(omObjData *obj) {
    f32 size = 0.4f - obj->trans.y * 0.0015f;

    Hu3DModelScaleSet(obj->model[1], size * 2.5, 1.0f, size * 2.5);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 3.0f, obj->trans.z);
}

// The bowler lets the shell go.
void bowlOver_BallRelease(omObjData *obj, f32 x, f32 y, f32 z) {
    MgPlayerData *data = obj->data;
    omObjData *ball = data->holdObj;
    MgItemWork *ballWork = ball->data;

    data->stateFlags &= ~32;
    ballWork->flags &= ~32;
    Hu3DModelAttrChange(ball->model[0], HU3D_ATTR_HOOK, 0);
    Hu3DMotionOverlayClear(obj->model[0]);
    ballWork->velY = -bowlOver_Gravity * 0.8f;
    ballWork->rotY = data->angle;
    ball->trans.x = x;
    ball->trans.y = y;
    ball->trans.z = z;
    data->holdObj = NULL;
    data->speedScale = 1.0f;
}

// The bowler holds the shell.
s32 bowlOver_BallHold(omObjData *obj, omObjData *other) {
    MgPlayerData *work = obj->data;
    MgItemWork *otherWork = other->data;

    if (!(otherWork->flags & 64)) {
        return FALSE;
    }
    if (otherWork->flags & 32) {
        return FALSE;
    }
    if (work->stateFlags & 32) {
        return FALSE;
    }
    work->stateFlags |= 32;
    otherWork->flags |= 32;
    work->holdObj = other;
    Hu3DModelHookSet(other->model[0], obj->model[0], "item_hook");
    Hu3DModelAttrChange(other->model[0], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    work->speedScale = otherWork->holdSpeedScale;
    return TRUE;
}

// Direction of the control stick averaged over eight frames, or -1 when it is near the centre. Nothing calls it.
f32 bowlOver_StickDirGet(void) {
    s8 port = ((MgPlayerData *)MgPlayerObjs[0]->data)->padNo;
    s8 y = ContStkY[port];
    s8 x = ContStkX[port];
    f32 sumX;
    f32 sumY;
    f32 direction;
    s16 i;

    if (x > 60) {
        x = 60;
    }
    if (y > 60) {
        y = 60;
    }
    if (x < -60) {
        x = -60;
    }
    if (y < -60) {
        y = -60;
    }
    bowlOver_StickXs[bowlOver_StickNo] = (f32)x;
    bowlOver_StickYs[bowlOver_StickNo] = (f32)y;
    bowlOver_StickNo = (bowlOver_StickNo + 1) & 7;
    sumX = 0.0f;
    sumY = 0.0f;
    for (i = 0; i < 8; i++) {
        sumX += bowlOver_StickXs[i];
        sumY += bowlOver_StickYs[i];
    }
    sumX /= 8.0f;
    sumY /= 8.0f;
    if (sumX * sumX + sumY * sumY > 100.0f) {
        direction = atan2df(sumX, -sumY) + 180.0f;
    } else {
        direction = -1.0f;
    }
    return direction;
}

// Direction of the control stick, or -1 when it is near the centre. Nothing calls it.
f32 bowlOver_StickDirGet2(void) {
    s8 port = ((MgPlayerData *)MgPlayerObjs[0]->data)->padNo;
    s8 y = ContStkY[port];
    s8 x = ContStkX[port];
    f32 stickX;
    f32 stickY;
    f32 direction;

    if (x > 60) {
        x = 60;
    }
    if (y > 60) {
        y = 60;
    }
    if (x < -60) {
        x = -60;
    }
    if (y < -60) {
        y = -60;
    }
    stickX = x;
    stickY = y;
    if (stickX * stickX + stickY * stickY > 100.0f) {
        direction = atan2df(stickX, -stickY) + 180.0f;
    } else {
        direction = -1.0f;
    }
    return direction;
}

// Checks if the ball has left the lane, and keeps it between the walls beside the pins.
s32 bowlOver_BallWallCheck(omObjData *obj, f32 *speedX) {
    HitPos hitPos;
    s32 isHit;

    isHit = 0;
    if (obj->trans.z > -4700.0f) {
        hitPos.pos.x = obj->trans.x;
        hitPos.pos.y = obj->trans.y;
        hitPos.pos.z = obj->trans.z;
        hitPos.unk_0C = 0;
        Hu3DGridHitCheck(MgFloorObjs[0]->model[0], (s32) &MgHitList, (s32) MgFaceCallInsideCheck, (s32) &hitPos);
        if (Hu3DGridHitListNext((s32) &MgHitList) == 0) {
            bowlOver_IsBallGone = 1;
            bowlOver_IsGutter = 1;
            PlaySound(0x25B);
        }
    } else {
        if (obj->trans.x < -250.0f) {
            obj->trans.x = -250.0f;
            *speedX = 20.0f;
            isHit = 1;
            PlaySound(0x265);
        }
        if (obj->trans.x > 250.0f) {
            obj->trans.x = 250.0f;
            *speedX = -20.0f;
            isHit = 1;
            PlaySound(0x265);
        }
    }
    return isHit;
}

// Matrix for a rotation around an axis that goes through a point.
void bowlOver_AxisMtxGet(Vec *point, Vec *axis, f32 angle, f32 (*mtx)[4]) {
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
    x = point->z;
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

// One step of the random numbers.
s32 bowlOver_RandStep(u32 seed) {
    u32 hi;
    u32 lo;

    if (seed == 0) {
        seed = rand8();
        seed ^= guRandom();
        seed ^= 0xD826BC89;
    }
    hi = seed / 127773;
    lo = seed % 127773;
    seed = hi * 2836;
    return seed - lo * 16807;
}

// Next random number.
u32 bowlOver_RandNext(void) {
    bowlOver_RandSeed = bowlOver_RandStep(bowlOver_RandSeed);
}
