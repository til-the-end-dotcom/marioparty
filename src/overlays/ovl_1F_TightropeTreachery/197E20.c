// Tightrope Treachery, a minigame for one player against three: the start, the rules and the player on the rope.
// The single player has 60 seconds to walk over the rope to the other side. The other three float beside it and shoot balls. The winner gets 15 coins
// from the three, or each of the three gets 5.
#include "common.h"
#include "TightropeTreachery.h"

extern u16 MgObjNum;
extern omObjData *MgObjs[];
extern omObjData *tightropeTreachery_BallObjs[3];

void tightropeTreachery_ExitCheck(omObjData *obj);
void tightropeTreachery_WalkerInit(omObjData *obj);
void tightropeTreachery_Ball1Init(omObjData *obj);
void tightropeTreachery_Ball2Init(omObjData *obj);
void tightropeTreachery_Ball3Init(omObjData *obj);
void tightropeTreachery_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z);
void tightropeTreachery_BallClear(void);

s16 tightropeTreachery_IsEnd = 0;
s8 tightropeTreachery_IsStarted = 0;
s8 tightropeTreachery_IsWalkerReady = 0; // the player has reached the start of the rope
s8 tightropeTreachery_IsWaiting = 1; // the players cannot move
s8 tightropeTreachery_Result = 0; // 1: fell, 2: time is up, 3: reached the goal
s8 tightropeTreachery_IsTimerStopped = 0;
s8 tightropeTreachery_IsCameraMoving = 0;
f32 tightropeTreachery_CameraStep = 0.0f; // only set
s8 tightropeTreachery_IsResultShown = 0;
s8 tightropeTreachery_IsFallen = 0;
s8 tightropeTreachery_IsLeaning = 0; // the player stands at the edge and looks outward
s8 tightropeTreachery_WasLeaning = 0;
s8 tightropeTreachery_IsFalling = 0;
s8 tightropeTreachery_IsGoal = 0;
s8 tightropeTreachery_IsSplashDone = 0;
s8 tightropeTreachery_IsMusicStopped = 0;
s8 tightropeTreachery_IsGoalCameraDone = 0;
s8 tightropeTreachery_GoalCameraTimer = 0;
s8 tightropeTreachery_IsFallSoundDone = 0;
s32 tightropeTreachery_FallTimer = 0;
f32 tightropeTreachery_CameraNextZ = 950.0f; // when the player gets here, the camera moves on
s32 tightropeTreachery_CameraMoveTimer = 0;
f32 tightropeTreachery_ShooterMoveSpeed = 5.0f;
s16 tightropeTreachery_CameraMoveCount = 0;
u32 tightropeTreachery_IntroTimer = 0;
s8 tightropeTreachery_IsFadeStarted = 0;
s8 tightropeTreachery_IsCoinsGiven = 0;
s32 tightropeTreachery_Timer = 1829;
s32 tightropeTreachery_ExitTimer = 0;
s8 tightropeTreachery_IsExitReady = 0;
s32 tightropeTreachery_EndTime = 0;
s32 tightropeTreachery_EndTimer = 0;
s8 tightropeTreachery_IsEndTimerOn = 0;

// Finds the player who walks, starts the minigame and adds its objects.
void tightropeTreachery_OvlEntry(void) {
    s16 i;
    s16 no;

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    switch (i) {
        case 1:
            tightropeTreachery_PlayerNos[0] = 1;
            break;
        case 2:
            tightropeTreachery_PlayerNos[0] = 2;
            break;
        case 3:
            tightropeTreachery_PlayerNos[0] = 3;
            break;
        case 0:
        default:
            tightropeTreachery_PlayerNos[0] = 0;
            break;
    }
    for (i = 1, no = 0; i < 4; i++, no++) {
        if (tightropeTreachery_PlayerNos[0] == no) {
            no++;
        }
        tightropeTreachery_PlayerNos[i] = no;
    }
    Hu3DAnimInit(10);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(64);
    omInitObjMan(30, 0);
    omSysObjInit();
    MgPhysicsInit();
    MgAirStickDiv = 100.0f;
    MgShadowTypeSet(1);
    InitCameras(1);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    ScissorSet(0, 0.0f, 0.0f, 319.0f, 239.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 53.0f, 80.0f, 8000.0f);
    tightropeTreachery_CameraSet(1900.0f, 310.5f, 0.0f, 0.0f, 0.0f, -1000.0f, 85.0f);
    MgPlayStatInitSet();
    MgPlayStatUpdate();
    GMesPreload("\x82\x72\x82\x73\x82\x60\x82\x71\x82\x73", 1); // "ＳＴＡＲＴ"
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    Hu3DBGColorSet(140, 255, 255);
    MgStageObjSet(MgFloorObjNum);
    omSetStatBit(MgFloorObjs[MgFloorObjNum++] = omAddObj(30, 10, 0, -1, tightropeTreachery_WaterInit), 0xA0);
    omSetStatBit(MgFloorObjs[MgFloorObjNum++] = omAddObj(2, 3, 0, -1, tightropeTreachery_RopeInit), 0xA0);
    omAddObj(0, 0, 0, -1, tightropeTreachery_ExitCheck);
    omAddObj(0, 0, 0, -1, tightropeTreachery_GameMain);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 70, -1, tightropeTreachery_WalkerInit);
    tightropeTreachery_BallClear();
    MgPlayerObjs[MgPlayerNum++] = tightropeTreachery_ShooterObjs[0] = omAddObj(3, 5, 8, -1, tightropeTreachery_Shooter1Init);
    MgPlayerObjs[MgPlayerNum++] = tightropeTreachery_ShooterObjs[1] = omAddObj(3, 5, 8, -1, tightropeTreachery_Shooter2Init);
    MgPlayerObjs[MgPlayerNum++] = tightropeTreachery_ShooterObjs[2] = omAddObj(3, 5, 8, -1, tightropeTreachery_Shooter3Init);
    MgObjs[MgObjNum++] = tightropeTreachery_BallObjs[0] = omAddObj(20, 8, 0, -1, tightropeTreachery_Ball1Init);
    MgObjs[MgObjNum++] = tightropeTreachery_BallObjs[1] = omAddObj(20, 8, 0, -1, tightropeTreachery_Ball2Init);
    MgObjs[MgObjNum++] = tightropeTreachery_BallObjs[2] = omAddObj(20, 8, 0, -1, tightropeTreachery_Ball3Init);
    omAddObj(10, 1, 0, -1, tightropeTreachery_FishInit);
    SetFadeInTypeAndTime(0, 16);
}

// Makes the player on the rope.
void tightropeTreachery_WalkerInit(omObjData *obj) {
    s32 dir = CharFileNoTbl[GwPlayer[tightropeTreachery_PlayerNos[0]].character].motionDir;
    s32 file = CharFileNoTbl[GwPlayer[tightropeTreachery_PlayerNos[0]].character].model[0];

    tightropeTreachery_WalkerCreate(obj, dir, file, tightropeTreachery_PlayerNos[0], 0.0f, 0.0f, 1270.0f);
}

// Called when a ball hits the player on the rope: the player is thrown forward or backward, and the ball is gone.
s32 tightropeTreachery_WalkerHit(WalkerObj *walkerObj, omObjData *ballObj) {
    WalkerWork *work;
    HitBall *ball;
    s16 i;

    work = walkerObj->work;
    ball = ((HitBallWork *) ballObj->data)->ball;
    if (work->blinkTime != 0) {
        return 1;
    }
    {
        work->blinkTime = 0x3C;
        work->stateFlags &= 0x200;
        if (tightropeTreachery_IsWaiting == 1) {
            return 1;
        }
        if (tightropeTreachery_IsCameraMoving == 1) {
            return 1;
        }
        {
            if (MgDirDot(sindf(work->angle), cosdf(work->angle), ballObj->trans.x - walkerObj->x, ballObj->trans.z - walkerObj->z) > 0.0f) {
                work->angle = atan2df(ballObj->trans.x - walkerObj->x, ballObj->trans.z - walkerObj->z);
                MgPlayerMotionSet(walkerObj, 9);
                work->speed = -4.55f;
            } else {
                work->angle = atan2df(ballObj->trans.x - walkerObj->x, ballObj->trans.z - walkerObj->z);
                MgPlayerMotionSet(walkerObj, 0xA);
                work->speed = 4.55f;
            }
            omVibrate(work->playerNo, 0x1E, 0, 0x1E);
            PlaySound(0x2AC);
            ball->active = 0;
            ball->isFlying = 0;
            for (i = 0; i < 6; i++) {
                Hu3DModelAttrChange(ballObj->model[i], 4, 4);
            }
            HmfSprFrameSet(ball->effect3, 0);
            Hu3DModelAttrChange(ballObj->model[5], 4, 0);
            Hu3DModelPosSet(ballObj->model[5], ballObj->trans.x, ballObj->trans.y - 50.0f, ballObj->trans.z);
            ballObj->trans.z = 1000.0f;
            ballObj->trans.y = 1000.0f;
            ballObj->trans.x = 1000.0f;
        }
    }
    return 1;
}

// Loads the player on the rope and the motions, and makes the player slower than usual.
void tightropeTreachery_WalkerCreate(omObjData *obj, s32 dir, s32 file, u16 playerNo, f32 x, f32 y, f32 z) {
    WalkerData *work;
    s16 i;
    s32 walkFile;
    u16 sprModel;
    void *sprData;

    MgPlayerCreate(obj, dir, file, playerNo, 0x299, 0x299);
    work = obj->data;
    work->angle = 180.0f;
    work->radius = 60.0f;
    MgPlayerSeTbl[work->playerNo].unk_00 = 0xF4;
    MgPlayerSeTbl[work->playerNo].unk_02 = 0xF4;
    MgPlayerSeTbl[work->playerNo].unk_04 = 0xF4;
    MgPlayerSeTbl[work->playerNo].unk_06 = 0xF4;
    MgPlayerSeTbl[work->playerNo].unk_08 = 0xF4;
    MgPlayerSeTbl[work->playerNo].unk_0A = 0xF4;
    MgPlayerSeTbl[work->playerNo].unk_0C = 0xF4;
    MgPlayerSeTbl[work->playerNo].unk_0E = 0xF4;
    MgPlayerSeTbl[work->playerNo].unk_10 = 0x145;
    MgPlayerSeTbl[work->playerNo].unk_12 = 0x146;
    MgPlayerSeTbl[work->playerNo].unk_14 = 0xF4;
    MgPlayerSeTbl[work->playerNo].unk_16 = 0xF4;
    MgPlayerSeTbl[work->playerNo].unk_18 = 0xF4;
    MgStickSpeedDiv = 26.666666f;
    MgAccelDiv = 1.0f;
    MgJumpSpeed = 0.65333337f;
    MgGravity = 0.06666667f;
    MgFriction = 0.25f;
    MgSpeedMax = 2.25f;
    MgSpeedRun = 1.6875f;
    MgSpeedWalk = 1.125f;
    MgSpeedSlow = 0.5625f;
    obj->func_ptr = tightropeTreachery_WalkerMain;
    MgTurnDiv = 30.0f;
    work->hitFunc = (s32) tightropeTreachery_WalkerHit;
    sprData = DataRead(0x24);
    sprModel = HmfSprModelCreate(sprData, 0x1E99, 8);
    HuMemDirectFree(sprData);
    HmfSprAlphaSet(sprModel, 0x96);
    obj->model[9] = HmfSprData[sprModel].model;
    HmfModelObjAttrSet(obj->model[9], 0x70000000, 0x70000000);
    HmfSprAttrChange((s16) sprModel, 4, 4);
    Hu3DModelScaleSet(obj->model[9], 5.5f, 5.5f, 5.5f);
    Hu3DModelAttrChange(obj->model[9], 4, 4);
    MgPlayerMotionRegister(obj, 0, dir | 0x79, 1, 0);
    walkFile = dir | 0x4D;
    MgPlayerMotionRegister(obj, 1, walkFile, 1, 0);
    MgPlayerMotionRegister(obj, 2, walkFile, 1, 0);
    MgPlayerMotionRegister(obj, 0x23, dir | 0x4E, 1, 0);
    MgPlayerMotionRegisterData(obj, 6, dir | 5, 1, 0x13);
    MgPlayerMotionRegisterData(obj, 9, dir | 0xA, 1, 0x27);
    MgPlayerMotionRegisterData(obj, 0xA, dir | 0x1E, 1, 0x27);
    MgPlayerMotionRegisterData(obj, 0x10, dir | 0x17, 1, 0);
    MgPlayerMotionRegisterData(obj, 0x12, dir | 0x1C, 2, 0);
    MgPlayerMotionRegisterData(obj, 0x13, dir | 0x1D, 2, 0);
    MgPlayerMotionRegisterData(obj, 0x16, dir | 0x24, 1, 0);
    MgPlayerMotionRegister(obj, 0x15, dir | 0x62, 0, 0);
    MgPlayerMotionRegister(obj, 0x1E, dir | 0x63, 0, 0);
    MgPlayerMotionRegister(obj, 0x1F, dir | 0x64, 0, 0);
    MgPlayerMotionRegister(obj, 0x21, dir | 0x68, 2, 0);
    MgPlayerMotionRegister(obj, 0x22, dir | 0x69, 2, 0);
    guRandom();
    MgPlayerMotionRegister(obj, 0xE, dir | 0x10, 1, 0x78);
    MgPlayerMotionRegister(obj, 0xD, dir | 0xF, 1, 0x78);
    MgObjTransSet((s32) obj, x, y, z);
    Hu3DModelPosSet(obj->model[0], x, y, z);
    MgPlayerHitFlagSet((s32) obj, 0, 2);
    MgPlayerHitFlagSet((s32) obj, 1, 2);
    for (i = 2; i < 0xA; i++) {
        MgPlayerHitFlagSet((s32) obj, i, 1);
    }
}

extern s8 ContStkY[];

// Computer: keeps to the middle of the rope and goes slower when balls are near.
void tightropeTreachery_WalkerComMain(omObjData *obj) {
    unkGlobalStruct_00 *work = obj->data;
    s16 side;
    s16 speed;
    s8 ballNum;
    s16 i;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 ropeX;

    ContStkX[work->unk_56] = 0;
    ContStkY[work->unk_56] = 0;
    speed = 0;
    ropeX = tightropeTreachery_RopeX;
    if (obj->trans.x >= ropeX + 40.0f) {
        side = 1;
    } else if (obj->trans.x >= ropeX + 15.0f) {
        side = 2;
    } else if (obj->trans.x >= ropeX + -15.0f) {
        side = 0;
    } else if (obj->trans.x >= ropeX + -40.0f) {
        side = 4;
    } else {
        side = 3;
    }
    ballNum = 0;
    for (i = 0; i < 3; i++) {
        dx = MgObjs[i]->trans.x;
        dy = MgObjs[i]->trans.y;
        dz = MgObjs[i]->trans.z;
        dx -= obj->trans.x;
        dy -= obj->trans.y;
        dz -= obj->trans.z;
        dist = sqrtf(dx * dx + dy * dy);
        if (dist * dist + dz * dz < 10000.0f) {
            ballNum++;
        }
    }
    switch (ballNum) {
        case 0:
            if (side == 1 || side == 3) {
                speed = 2;
            } else {
                speed = 1;
            }
            break;
        case 1:
            speed = 2;
            break;
        case 2:
            speed = 2;
            break;
        case 3:
            speed = 4;
            break;
    }
    switch (side) {
        case 1:
            ContStkX[work->unk_56] = -80;
            break;
        case 2:
            ContStkX[work->unk_56] = -40;
            break;
        case 3:
            ContStkX[work->unk_56] = 80;
            break;
        case 4:
            ContStkX[work->unk_56] = 40;
            break;
        default:
            ContStkX[work->unk_56] = 0;
            break;
    }
    switch (speed) {
        case 1:
            ContStkY[work->unk_56] = 80;
            break;
        case 2:
            ContStkY[work->unk_56] = 40;
            break;
        case 3:
            ContStkY[work->unk_56] = -80;
            break;
        case 4:
            ContStkY[work->unk_56] = -40;
            break;
        default:
            ContStkY[work->unk_56] = 0;
            break;
    }
}

// Runs the player on the rope: walks onto it at the start, moves the camera on, and checks the goal and the fall.
void tightropeTreachery_WalkerMain(omObjData *obj) {
    WalkerData *work;
    s16 i;

    tightropeTreachery_CameraStep = 0.0f;
    work = obj->data;
    if (tightropeTreachery_IsFalling == 1) {
        if (tightropeTreachery_FallTimer++ > 60) {
            tightropeTreachery_IsEnd = 1;
            tightropeTreachery_Result = 1;
            tightropeTreachery_IsTimerStopped = 1;
        }
    }
    if (tightropeTreachery_IsStarted == 1) {
        if ((tightropeTreachery_IsEnd != tightropeTreachery_IsStarted) && (obj->trans.y >= tightropeTreachery_RopeY + -50.0)) {
            tightropeTreachery_IsLeaning = 0;
            if (obj->trans.x < tightropeTreachery_RopeX + -12.0f && work->angle < -45.0 && work->angle > -135.0f) {
                tightropeTreachery_IsLeaning = 1;
            }
            if (obj->trans.x > tightropeTreachery_RopeX + 12.0f && work->angle > 45.0f && work->angle < 135.0f) {
                tightropeTreachery_IsLeaning = 1;
            }
            if (tightropeTreachery_WasLeaning != tightropeTreachery_IsLeaning) {
                MgPlayerMotionSwap(obj, 0, 0x23);
                MgPlayerMotionForce((s32) obj, 0);
            }
            tightropeTreachery_WasLeaning = tightropeTreachery_IsLeaning;
        }
        if ((tightropeTreachery_IsFalling != 1) && (tightropeTreachery_IsGoal != 1)) {
            if (tightropeTreachery_IsCameraMoving == 0) {
                if (obj->trans.z + 120.0f < tightropeTreachery_CameraNextZ && tightropeTreachery_CameraMoveCount++ < 5) {
                    tightropeTreachery_CameraNextZ -= 350.0f;
                    tightropeTreachery_IsCameraMoving = 1;
                    tightropeTreachery_CameraMoveTimer = 0;
                }
                if (tightropeTreachery_IsEnd != 1) {
                    obj->trans.x += tightropeTreachery_Wind.x / 12.0f;
                    obj->trans.z += tightropeTreachery_Wind.y / 12.0f;
                }
            } else {
                if (tightropeTreachery_CameraMoveTimer++ >= 15.0f) {
                    tightropeTreachery_AreaMove(*MgFloorObjs, 350.0f);
                    tightropeTreachery_IsCameraMoving = 0;
                    tightropeTreachery_IsAreaMoving = 1;
                    tightropeTreachery_CameraMoveTimer = 0;
                    tightropeTreachery_ShooterMoveSpeed = 5.0f;
                } else {
                    tightropeTreachery_CameraZ -= 23.333334f;
                    tightropeTreachery_CameraStep = 23.333334f;
                }
            }
        }
        if (tightropeTreachery_IsAreaMoving == 1) {
            if (tightropeTreachery_CameraMoveTimer++ < 15.0f) {
                tightropeTreachery_ShooterMoveSpeed -= 0.22222f;
                for (i = 0; i < 3; i++) {
                    if (tightropeTreachery_ShooterObjs[i] != NULL) {
                        tightropeTreachery_ShooterObjs[i]->trans.z -= tightropeTreachery_ShooterMoveSpeed + 20.0f;
                        HmfModelData[tightropeTreachery_ShooterObjs[i]->model[1]].posZ -= tightropeTreachery_ShooterMoveSpeed + 20.0f;
                    }
                }
            } else {
                tightropeTreachery_IsAreaMoving = 0;
            }
        }
        if (GwPlayer[work->playerNo].flags & 1) {
            tightropeTreachery_WalkerComMain(obj);
        }
        if (tightropeTreachery_IsFalling == 1) {
            tightropeTreachery_WalkerPadClear(obj->data);
        }
    } else {
        if (obj->trans.z < 1100.0f) {
            tightropeTreachery_IsWalkerReady = 1;
            ContStkY[work->padNo] = 0;
            MgPlayerHitFlagSet((s32) obj, 0, 2);
        } else {
            tightropeTreachery_IsWaiting = 1;
            ContStkY[work->padNo] = 50;
            MgPlayerHitFlagSet((s32) obj, 0, 1);
        }
        ContStkX[work->padNo] = 0;
    }
    if (((obj->trans.z <= -900.0f) && (obj->trans.y >= tightropeTreachery_RopeY + -20.0) && (obj->trans.x < tightropeTreachery_RopeX + 60.0f) && (obj->trans.x > tightropeTreachery_RopeX + -60.0f)) || (tightropeTreachery_IsGoal == 1)) {
        if (tightropeTreachery_IsWindOff == 0) {
            if (tightropeTreachery_IsMusicStopped == 0) {
                HuAudSeqFadeOut(0x28);
                tightropeTreachery_IsMusicStopped = 1;
            }
            tightropeTreachery_IsTimerStopped = 1;
            tightropeTreachery_IsWaiting = 1;
            tightropeTreachery_IsGoal = 1;
            atan2df(-50.0f, -obj->trans.x + tightropeTreachery_RopeX);
            MgObjBoxSet(MgFloorObjs[1], tightropeTreachery_RopeY, -4000.0f, -4000.0f, 4000.0f, 4000.0f);
            MgObjNoBounceSet(MgFloorObjs[1]);
            MgPlayerHitFlagSet((s32) obj, 0, 1);
            MgPlayerHitFlagSet((s32) obj, 1, 2);
            HmfModelData[(*MgPlayerObjs)->model[1]].posX = tightropeTreachery_RopeX;
            ContStkX[work->padNo] = 0;
            ContStkY[work->padNo] = 0;
            if (obj->trans.z < -350.0f) {
                work->angle = 0.0f;
                work->speed = 0.0f;
                tightropeTreachery_IsWindOff = 1;
            }
        } else {
            ContStkX[work->padNo] = 0;
            ContStkY[work->padNo] = 0;
            tightropeTreachery_IsEnd = 1;
            tightropeTreachery_Result = 3;
            if (tightropeTreachery_IsResultShown == 1) {
                if (tightropeTreachery_IsGoalCameraDone == 0) {
                    if (tightropeTreachery_GoalCameraTimer++ < 20) {
                        tightropeTreachery_CameraRotX += 0.11111111f;
                        tightropeTreachery_CameraY -= 3.6666667f;
                        tightropeTreachery_CameraZ -= 11.074074f;
                        HmfModelData[MgFloorObjs[1]->model[1]].posY += 3.7037036f;
                    } else {
                        tightropeTreachery_IsGoalCameraDone = 1;
                    }
                } else if (_CheckFlag(FLAG_ISLAND) == 0) {
                    MgPlayerMotionSet(*MgPlayerObjs, 0xD);
                    MgPlayerMotionUpdate(*MgPlayerObjs);
                    work->angle = 0.0f;
                    work->speed = 0.0f;
                }
            }
        }
    }
    if (work->blinkTime == 0) {
        if (work->speed >= MgSpeedMax) {
            work->speed = MgSpeedMax;
        }
    } else if (tightropeTreachery_IsGoal != 1) {
        ContStkX[work->padNo] = 0;
    }
    ContBtn[work->padNo] &= 0x7FFF;
    ContBtnTrg[work->padNo] &= 0x7FFF;
    (HuPadBtnRep)[work->padNo] &= 0x7FFF;
    MgPlayerMain(obj);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    if ((tightropeTreachery_IsGoal != 1) && (obj->trans.y < (tightropeTreachery_RopeY + -50.0))) {
        if (tightropeTreachery_IsMusicStopped == 0) {
            HuAudSeqFadeOut(0x28);
            tightropeTreachery_IsMusicStopped = 1;
        }
        if (tightropeTreachery_IsFallSoundDone == 0) {
            CharFXPlayPlayer(0x45F, *tightropeTreachery_PlayerNos);
            tightropeTreachery_IsFalling = 1;
            tightropeTreachery_IsFallen = 1;
            tightropeTreachery_IsTimerStopped = 1;
            tightropeTreachery_IsWaiting = 1;
            tightropeTreachery_IsFallSoundDone = 1;
            MgAirStickDiv = 7.0f;
        }
        if (obj->trans.x > 0.0f) {
            ContStkX[work->padNo] = 60;
        } else {
            ContStkX[work->padNo] = -60;
        }
    }
    if ((tightropeTreachery_IsSplashDone == 0) && (obj->trans.y <= -600.0f)) {
        Hu3DModelPosSet(obj->model[9], obj->trans.x, -600.0f, obj->trans.z + 50.0f);
        Hu3DModelAttrChange(obj->model[9], 4, 0);
        MgPlayerMotionForce((s32) obj, 0x10);
        tightropeTreachery_Result = 1;
        PlaySound(0x2AF);
        omVibrate(*tightropeTreachery_PlayerNos, 0x14, 0, 0x14);
        tightropeTreachery_IsSplashDone = 1;
    }
}

typedef struct WalkerSpeed {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ s32 angle;
    /* 0x40 */ s32 speed;
} WalkerSpeed;

// The steps of the game: start, play, coins, result and exit.
void tightropeTreachery_GameMain(void) {
    s8 i;
    WalkerSpeed *work;

    MgPlayStatUpdate();
    work = (*MgPlayerObjs)->data;
    switch (mgPlayStat) {
    case 0:
        PlayMusic(0x27);
        MgPlayStatGameSet();
        break;
    case 1:
        if (tightropeTreachery_IsEnd == 0) {
            if (tightropeTreachery_IsStarted == 0) {
                if (tightropeTreachery_IntroTimer == 0x2B) {
                    GMesCreate(0);
                }
                if ((tightropeTreachery_IntroTimer >= 0x2C) && (tightropeTreachery_IsWalkerReady == 1) && ((GMesStatAllGet() == 0) || (GMesStatAllGet() & 2))) {
                    GMesCreate(8, 0x3C, 0xA0, 0x18);
                    GMesTimerValueSet(0x3C);
                    tightropeTreachery_IsStarted = 1;
                    tightropeTreachery_IsWaiting = 0;
                }
                tightropeTreachery_IntroTimer++;
            } else if (tightropeTreachery_IsTimerStopped == 0) {
                GMesTimerValueSet(tightropeTreachery_Timer / 30);
                tightropeTreachery_Timer--;
                if (tightropeTreachery_Timer == 0) {
                    if (tightropeTreachery_IsEnd != 1) {
                        tightropeTreachery_IsWaiting = 1;
                        tightropeTreachery_Result = 2;
                        tightropeTreachery_IsEnd = 1;
                        HuAudSeqFadeOut(0x28);
                    }
                }
            }
        }
        if (tightropeTreachery_IsEnd == 1) {
            MgPlayStatFinishSet();
        }
        break;
    case 2:
        if (tightropeTreachery_IsCoinsGiven == 0) {
            if (tightropeTreachery_Result == 3) {
                GwPlayer[tightropeTreachery_PlayerNos[0]].coins_mg += 0xF;
                for (i = 1; i < 4; i++) {
                    if (GwPlayer[tightropeTreachery_PlayerNos[i]].coins >= 5) {
                        GwPlayer[tightropeTreachery_PlayerNos[i]].coins_mg -= 5;
                    } else {
                        GwPlayer[tightropeTreachery_PlayerNos[i]].coins_mg -= GwPlayer[tightropeTreachery_PlayerNos[i]].coins;
                    }
                }
            } else {
                for (i = 1; i < 4; i++) {
                    GwPlayer[tightropeTreachery_PlayerNos[i]].coins_mg += 5;
                }
                if (GwPlayer[tightropeTreachery_PlayerNos[0]].coins >= 0xF) {
                    GwPlayer[tightropeTreachery_PlayerNos[0]].coins_mg -= 0xF;
                } else {
                    GwPlayer[tightropeTreachery_PlayerNos[0]].coins_mg -= GwPlayer[tightropeTreachery_PlayerNos[0]].coins;
                }
            }
            GMesTimerEnd();
            tightropeTreachery_IsWindOff = 1;
            if (tightropeTreachery_IsWindSoundOn == 1) {
                HuAudFXStop(tightropeTreachery_WindSoundNo);
            }
            switch (tightropeTreachery_Result) {
            case 1:
                if (_CheckFlag(FLAG_ISLAND) == 0) {
                    GMesCreate(0xE);
                    tightropeTreachery_EndTime = 0x5A;
                } else {
                    GMesCreate(2);
                    tightropeTreachery_EndTime = 0x39;
                }
                break;
            case 2:
                if (_CheckFlag(FLAG_ISLAND) == 0) {
                    GMesCreate(0x10);
                    tightropeTreachery_EndTime = 0x5A;
                } else {
                    GMesCreate(2);
                    tightropeTreachery_EndTime = 0x39;
                }
                break;
            case 3:
                GMesCreate(2);
                tightropeTreachery_EndTime = 0x39;
                break;
            }
            tightropeTreachery_EndTimer = 0;
            tightropeTreachery_IsEndTimerOn = 1;
            tightropeTreachery_IsCoinsGiven = 1;
        } else if ((GMesStatAllGet() == 0) || (GMesStatAllGet() & 2)) {
            tightropeTreachery_IsResultShown = 1;
            if (_CheckFlag(FLAG_ISLAND) == 0) {
                switch (tightropeTreachery_Result) {
                case 2:
                    PlayMusic(0x34);
                    MgPlayerMotionForce((s32) *MgPlayerObjs, 0xE);
                    MgPlayerMotionUpdate(*MgPlayerObjs);
                    work->angle = 0;
                    work->speed = 0;
                    break;
                case 1:
                    PlayMusic(0x34);
                    break;
                case 3:
                    PlayMusic(0x33);
                    break;
                }
            }
            MgPlayStatExitSet();
            tightropeTreachery_ExitTimer = 0;
        }
        break;
    case 3:
        if (tightropeTreachery_IsExitReady == 0) {
            if (_CheckFlag(FLAG_ISLAND) == 0) {
                switch (tightropeTreachery_Result) {
                case 1:
                    if (tightropeTreachery_ExitTimer > 0x5A) {
                        tightropeTreachery_IsExitReady = 1;
                    }
                    break;
                case 2:
                    if (tightropeTreachery_ExitTimer == 0x12) {
                        CharFXPlayPlayer(0x44A, tightropeTreachery_PlayerNos[0]);
                    }
                    if (tightropeTreachery_ExitTimer > 0x5A) {
                        tightropeTreachery_IsExitReady = 1;
                    }
                    break;
                case 3:
                    if (tightropeTreachery_ExitTimer == 0x38) {
                        CharFXPlayPlayer(0x451, tightropeTreachery_PlayerNos[0]);
                    }
                    if (tightropeTreachery_ExitTimer > 0x4D) {
                        tightropeTreachery_IsExitReady = 1;
                    }
                    break;
                }
            } else {
                tightropeTreachery_IsExitReady = 1;
            }
            tightropeTreachery_ExitTimer++;
        } else if (tightropeTreachery_IsFadeStarted != 1) {
            if (tightropeTreachery_EndTimer > tightropeTreachery_EndTime) {
                InitFadeOut(0, 0x14);
                tightropeTreachery_IsFadeStarted = 1;
            }
        } else if (WipeStatGet() == 0) {
            HuAudSeqFadeOut(0x28);
            GMesSprClose();
            omOvlReturnEx(1);
        }
        break;
    }
    if (tightropeTreachery_IsEndTimerOn == 1) {
        tightropeTreachery_EndTimer++;
    }
}
