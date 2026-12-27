// Bumper Balls, a minigame of everyone for themselves: the game itself.
// The players roll on balls and push each other off the stage into the water, where a fish carries them away. The last one gets 10 coins, or nobody
// when the time is over.
// The computer players wait, avoid the others or push a target. Mario Party 2 has it as ovl_2A_BumperBalls, with three stages.
#include "BumperBalls.h"

// Starts the minigame.
void bumperBalls_OvlEntry(void) {
    void* file1;
    void* file2;
    s32 i;

    omInitObjMan(32, 0);
    omSysObjInit();
    bumperBalls_HumanNum = 4;

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].flags & 1) {
            bumperBalls_HumanNum--;
        }
    }

    Hu3DAnimInit(2);
    HmfSprInit(24);
    Hu3DGridHitListInit(&MgHitList, 64);
    Hu3DBGColorSet(0, 32, 128);
    Hu3DBackClearSet(1);
    bumperBalls_CameraSet(20.0f, 3000.0f, 328.0f, 0, 0, 0, 0, -140.0f);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, &omOutView), 160);
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 44, 44, 64);
    HmfLightColorSet(1, 96, 96, 16);
    HmfLightDirSet(1, 100.0f, 80.0f, 100.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightDirSet(2, 100.0f, 80.0f, 100.0f);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightDirSet(3, 100.0f, 80.0f, 100.0f);
    omMakeGroup(0, 4);
    bumperBalls_PlayerObjs = omGetGroupMemberList(0);
    omMakeGroup(1, 4);
    bumperBalls_FishObjs = omGetGroupMemberList(1);
    omSetStatBit(omAddObj(100, 0, 0, -1, &bumperBalls_PadUnused), 160);
    omAddObj(20, 9, 7, 0, &bumperBalls_Player1Init);
    omAddObj(20, 9, 7, 0, &bumperBalls_Player2Init);
    omAddObj(20, 9, 7, 0, &bumperBalls_Player3Init);
    omAddObj(20, 9, 7, 0, &bumperBalls_Player4Init);
    omAddObj(10, 7, 0, 1, &bumperBalls_Fish1Init);
    omAddObj(10, 7, 0, 1, &bumperBalls_Fish2Init);
    omAddObj(10, 7, 0, 1, &bumperBalls_Fish3Init);
    omAddObj(10, 7, 0, 1, &bumperBalls_Fish4Init);
    omAddObj(0, 0, 0, -1, &bumperBalls_GameInit);
    bumperBalls_StageObj = omAddObj(6, 3, 0, -1, &bumperBalls_StageInit);
    omAddObj(0x2710, 0, 0, -1, &bumperBalls_ExitMain);
    bumperBalls_UnusedSprite = InitSprite(117);
    file1 = DataRead(37);
    bumperBalls_SplashTexture1 = HuAnimDataRead(file1);
    HuMemDirectFree(file1);
    file2 = DataRead(36);
    bumperBalls_SplashTexture2 = HuAnimDataRead(file2);
    HuMemDirectFree(file2);
    GMesPreload(bumperBalls_PreloadText, 1);
    bumperBalls_IsIsland = _CheckFlag(FLAG_ISLAND);
    bumperBalls_IntroState = 0;
    SetFadeInTypeAndTime(0, 16);
}

// Clears the state of the game.
void bumperBalls_GameInit(omObjData* obj) {
    bumperBalls_Phase = 0;
    bumperBalls_EndObj = 0;
    bumperBalls_IntroObj = 0;
    bumperBalls_TimeLeft = 60;
    bumperBalls_SecondTimer = 30;
    bumperBalls_Unused2 = 0;
    bumperBalls_PlayersLeft = 4;
    obj->func_ptr = &bumperBalls_GameMain;
}

// Timer, and looks whether the game is over.
void bumperBalls_GameMain(omObjData *obj) {
    BallWork *work;
    s32 i;

    GMesTimerValueSet(bumperBalls_TimeLeft);
    switch (bumperBalls_Phase) {
        case BALL_GAME_INTRO:
            if (bumperBalls_IntroObj == NULL) {
                bumperBalls_IntroObj = omAddObj(4, 0, 0, -1, bumperBalls_IntroMain);
            }
            break;
        case BALL_GAME_PLAY:
            if (bumperBalls_PlayersLeft >= 2) {
                bumperBalls_SecondTimer--;
            }
            if (bumperBalls_SecondTimer == 0) {
                if (bumperBalls_TimeLeft != 0) {
                    bumperBalls_TimeLeft--;
                }
                bumperBalls_SecondTimer = 30;
            }
            if (bumperBalls_PlayersLeft < 2 || bumperBalls_TimeLeft == 0) {
                HuAudSeqFadeOut(40);
                if ((u16)bumperBalls_NobodyFallingCheck() == 1) {
                    if (bumperBalls_PlayersLeft == 0) {
                        bumperBalls_Phase = 2;
                        bumperBalls_EndStep = 4;
                    } else {
                        bumperBalls_Phase = 2;
                        bumperBalls_EndStep = 10;
                        for (i = 0; i < 4; i++) {
                            work = bumperBalls_PlayerObjs[i]->data;
                            if (work->state != BALL_FALL && work->state != BALL_OUT && work->state != BALL_CAUGHT) {
                                work->state = BALL_LEFT_OVER;
                            }
                        }
                    }
                }
            }
            if (bumperBalls_IsIsland != 0 && (u16)bumperBalls_NobodyFallingCheck() == 1) {
                work = bumperBalls_PlayerObjs[0]->data;
                if (work->player == 0 && (work->state == BALL_FALL || work->state == BALL_OUT || work->state == BALL_CAUGHT)) {
                    HuAudSeqFadeOut(40);
                    bumperBalls_Phase = 2;
                    bumperBalls_EndStep = 10;
                    for (i = 1; i < 4; i++) {
                        work = bumperBalls_PlayerObjs[i]->data;
                        if (work->state != BALL_FALL && work->state != BALL_OUT && work->state != BALL_CAUGHT) {
                            work->state = BALL_LEFT_OVER;
                        }
                    }
                }
            }
            break;
        case BALL_GAME_END:
            if (bumperBalls_EndObj == NULL) {
                bumperBalls_EndObj = omAddObj(4, 0, 0, -1, bumperBalls_EndMain);
            }
            break;
    }
}

// Loads the stage and makes the water.
void bumperBalls_StageInit(omObjData* obj) {
    obj->model[0] = LoadFormFile(0x310000, 0x20289);
    obj->model[1] = LoadFormFile(0x380002, 0x48D);
    obj->model[2] = LoadFormFile(0x380003, 0x48D);
    bumperBalls_WaterInit();
    obj->func_ptr = &bumperBalls_StageMain;
}

// Moves the water.
void bumperBalls_StageMain(omObjData* obj) { //unused arg?
    bumperBalls_WaterMain();
}

// Makes the first player.
void bumperBalls_Player1Init(omObjData *obj) {
    LoadFormFile(0x310002, 0x69D);
    bumperBalls_PlayerInit(obj, 0);
}

// Makes the second player.
void bumperBalls_Player2Init(s32 obj) {
    bumperBalls_PlayerInit(obj, 1);
}

// Makes the third player.
void bumperBalls_Player3Init(s32 obj) {
    bumperBalls_PlayerInit(obj, 2);
}

// Makes the fourth player.
void bumperBalls_Player4Init(s32 obj) {
    bumperBalls_PlayerInit(obj, 3);
}

Vec3f bumperBalls_StartPos[4] = {
    { -300.0f, 220.0f, -300.0f },
    { 300.0f, 220.0f, -300.0f },
    { -300.0f, 220.0f, 300.0f },
    { 300.0f, 220.0f, 300.0f },
};
char *bumperBalls_BallTexNames[6] = { "38mt001_DEF", "38mt002_DEF", "38mt003_DEF", "38mt004_DEF", "38mt005_DEF", "38mt006_DEF" };
u8 bumperBalls_IsPlaceUsed[4] = { 0, 0, 0, 0 };
u8 bumperBalls_PlayerCount = 0;
u16 bumperBalls_WinnerCount = 0;
u16 bumperBalls_Winners[4] = { 10, 10, 10, 10 };
u16 bumperBalls_ComTable1[8] = { 1, 2, 3, 4, 1, 2, 3, 4 }; // what a computer player does, chosen by chance
u16 bumperBalls_ComTable2[8] = { 1, 2, 3, 4, 1, 2, 3, 2 }; // used when no person is left
u16 bumperBalls_ComTable3[12] = { 1, 3, 3, 4, 1, 1, 3, 4 }; // used at the start and by strong players

// Makes a player on a ball, at one of the four places by chance.
void bumperBalls_PlayerInit(omObjData *obj, s32 no) {
    BallInitWork *work;
    f32 zero;
    s32 i;
    s32 dir;
    u8 pos;
    s8 character;

    if (bumperBalls_PlayerCount == 3) {
        for (i = 0; i < 4; i++) {
            if (bumperBalls_IsPlaceUsed[i] == 0) {
                pos = i;
                break;
            }
        }
    } else {
        do {
            pos = rand8() & 3;
        } while (bumperBalls_IsPlaceUsed[pos] != 0);
    }
    bumperBalls_IsPlaceUsed[pos] = 1;
    work = obj->data = HuMemAllocTag(0x5C, 0x7918);
    ((s16 *) work)[0] = 0;
    ((s16 *) work)[2] = no;
    ((f32 *) work)[8] = 50.0f;
    ((f32 *) work)[7] = 0.0f;
    zero = ((f32 *) work)[7];
    ((f32 *) work)[9] = ((f32 *) work)[0xB] = zero;
    ((f32 *) work)[0xC] = ((f32 *) work)[0xD] = ((f32 *) work)[0xE] = zero;
    ((s16 *) work)[0x1E] = 0;
    ((s16 *) work)[0x21] = 0;
    ((s32 *) work)[0x15] = 0;
    ((s16 *) work)[0x23] = 0;
    ((s16 *) work)[0x25] = 0;
    ((s16 *) work)[0x22] = 0;
    ((s16 *) work)[0x26] = 0;
    ((s16 *) work)[0x24] = 0;
    ((f32 *) work)[0x14] = zero;
    ((s16 *) work)[0x1F] = 0;
    work->first = 1;
    work->waitCount = 0;
    for (i = 0; i < 2; i++) {
        work->unk_04[0x3C + i] = 0;
    }
    character = GwPlayer[no].character;
    ((s16 *) work)[1] = character;
    dir = CharFileNoTbl[character].motionDir;
    obj->model[0] = LoadFormFile(dir | CharFileNoTbl[character].model[0], 0x20699);
    omSetTra(obj, bumperBalls_StartPos[pos].x, bumperBalls_StartPos[pos].y, bumperBalls_StartPos[pos].z);
    if (CharFileNoTbl[character].charNo == 5) {
        ((f32 *) work)[2] = 10.0f;
        omSetSca(obj, 0.95f, 0.95f, 0.95f);
        omSetTra(obj, bumperBalls_StartPos[pos].x, bumperBalls_StartPos[pos].y - 10.0f, bumperBalls_StartPos[pos].z);
    } else {
        ((f32 *) work)[2] = 0.0f;
        omSetSca(obj, 1.0f, 1.0f, 1.0f);
    }
    obj->model[1] = ModelRead2(0x20, 0x689);
    MgModelVtxBufCopy(obj->model[1]);
    Hu3DModelScaleSet(obj->model[1], 1.25f, 1.25f, 1.25f);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 120.0f, obj->trans.z);
    obj->model[5] = LoadFormFile(0x1A, 0x68D);
    for (i = 0; i < 2; i++) {
        if (no == 0 && i == 0) {
            obj->model[i + 6] = LoadFormFile(0x19, 0x68D);
        } else {
            obj->model[i + 6] = Hu3DModelLink(bumperBalls_PlayerObjs[0]->model[6]);
        }
    }
    MotionRead(obj, 0, dir);
    MotionRead(obj, 1, dir | 1);
    MotionRead(obj, 2, dir | 3);
    if (rand8() & 1) {
        MotionRead(obj, 3, dir | 0xF);
    } else {
        MotionRead(obj, 3, dir | 0x38);
    }
    MotionRead(obj, 4, dir | 0x17);
    MotionRead(obj, 5, dir | 0x11);
    MotionRead(obj, 6, dir | 0x10);
    obj->model[4] = HmfSprModelCreate((void *) -1, 0x68D, 8);
    HmfSprData[obj->model[4]].texture = bumperBalls_SplashTexture2;
    HmfModelObjAttrSet(HmfSprData[obj->model[4]].model, 0x40000000, 0x40000000);
    HmfSprAttrChange(obj->model[4], 4, 4);
    obj->model[3] = HmfSprModelCreate((void *) -1, 0x68D, 8);
    HmfSprData[obj->model[3]].texture = bumperBalls_SplashTexture1;
    HmfModelObjAttrSet(HmfSprData[obj->model[3]].model, 0x40000000, 0x40000000);
    HmfSprAttrChange(obj->model[3], 4, 4);
    obj->model[2] = LoadFormFile(0x310001, 0x20689);
    Hu3DModelTexReplace(obj->model[2], (s32) "38mt001_DEF", (s32) bumperBalls_BallTexNames[character]);
    Hu3DModelRemakeStatic(obj->model[2]);
    ((f32 *) work)[3] = atan2df(-obj->trans.x, -obj->trans.z);
    if (((f32 *) work)[3] < 0.0f) {
        ((f32 *) work)[3] += 360.0f;
    }
    ((f32 *) work)[0xD] = ((f32 *) work)[5] = ((f32 *) work)[4] = ((f32 *) work)[3];
    omSetRot(obj, 0.0f, ((f32 *) work)[3], 0.0f);
    Hu3DModelRotSet(obj->model[2], ((f32 *) work)[0xC], ((f32 *) work)[0xD], ((f32 *) work)[0xE]);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y + -50.0f + ((f32 *) work)[2], obj->trans.z);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    obj->func_ptr = bumperBalls_PlayerMain;
}

const char bumperBalls_PreloadText[] = "\x82\x60\x82\x61\x82\x62"; // "ＡＢＣ"

// Rolls the ball.
void bumperBalls_PlayerMain(omObjData *obj) {
    s8 stickX;
    s8 stickY;
    BallWork *work = obj->data;
    f32 angle;
    f32 accel;
    f32 height;
    f32 roll;
    f32 turn;
    f32 dustX;
    f32 dustZ;
    s16 port;

    if (bumperBalls_Phase != BALL_GAME_PLAY) {
        return;
    }
    port = GwPlayer[work->player].port;
    if (!(GwPlayer[work->player].flags & PLAYER_IS_CPU)) {
        stickX = ContStkX[port];
        stickY = ContStkY[port];
    } else {
        if (work->cpuState == BALL_COM_NONE) {
            bumperBalls_ComStateSet(obj);
        }
        bumperBalls_ComMain(obj, &stickX, &stickY);
    }
    if (stickX != 0 || stickY != 0) {
        angle = atan2df(stickX, -stickY);
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        work->targetRotY = angle;
    }
    if (work->rotY != work->targetRotY) {
        angle = work->targetRotY - work->rotY;
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        if (angle < 180.0f) {
            turn = 30.0f;
            if (angle > turn) {
                work->rotY += turn;
            } else {
                turn = angle;
                work->rotY += turn;
            }
        } else {
            if (360.0f - angle > 30.0f) {
                turn = 30.0f;
            } else {
                turn = 360.0f;
                turn -= angle;
            }
            work->rotY -= turn;
        }
        if (work->rotY < 0.0f) {
            work->rotY += 360.0f;
        }
        if (work->rotY >= 360.0f) {
            work->rotY -= 360.0f;
        }
        omSetRot(obj, obj->rot.x, work->rotY, obj->rot.z);
        work->ballRot.y = work->rotY;
        Hu3DModelRotSet(obj->model[2], work->ballRot.x, work->ballRot.y, work->ballRot.z);
    }
    accel = kmc_sqrtf(stickX * stickX + stickY * stickY) / 100.0f;
    work->vel.x += sindf(work->rotY) * accel;
    work->vel.z += cosdf(work->rotY) * accel;
    work->vel.x *= 0.96f;
    if (fabs(work->vel.x) < 0.01f) {
        work->vel.x = 0.0f;
    }
    work->vel.z *= 0.96f;
    if (fabs(work->vel.z) < 0.01f) {
        work->vel.z = 0.0f;
    }
    height = bumperBalls_GroundGet(obj->trans.x, obj->trans.y + PLAYER_BOTTOM, obj->trans.z);
    if (height == -10000.0f) {
        work->state = 3;
        work->vel.x *= 1.2f;
        work->vel.z *= 1.2f;
        if (kmc_sqrtf(work->vel.x * work->vel.x + work->vel.z * work->vel.z) < 15.0f) {
            angle = atan2df(obj->trans.x, obj->trans.z);
            work->vel.x += sindf(angle) * 9.0f;
            work->vel.z += cosdf(angle) * 9.0f;
        }
        work->vel.y = -10.0f;
        bumperBalls_PlayersLeft--;
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[4]), 0, 30, 2);
        CharFXPlayPlayer(0x45F, work->player);
        if (!(GwPlayer[work->player].flags & PLAYER_IS_CPU)) {
            bumperBalls_HumanNum--;
        }
        obj->func_ptr = bumperBalls_PlayerFallWater;
        return;
    }
    if (height < obj->trans.y + PLAYER_BOTTOM) {
        obj->trans.y -= 10.0f;
    }
    if (obj->trans.y + PLAYER_BOTTOM < height) {
        obj->trans.y = height - PLAYER_BOTTOM;
    }
    if ((u16)bumperBalls_BallHit(obj) == 1) {
        work->cpuState = BALL_COM_NONE;
    }
    if (work->vel.z != 0.0f || work->vel.x != 0.0f) {
        roll = kmc_sqrtf(work->vel.x * work->vel.x + work->vel.z * work->vel.z) / BALL_BOTTOM / M_PI * 180.0;
        work->ballRot.x -= roll;
        if (work->ballRot.x >= 360.0f) {
            work->ballRot.x -= 360.0f;
        }
        if (work->ballRot.x < 0.0f) {
            work->ballRot.x += 360.0f;
        }
    }
    if (fabs(work->vel.z) + fabs(work->vel.x) > 8.0) {
        if (work->state != BALL_RUN) {
            work->state = BALL_RUN;
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[2]), 0, 10, 2);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV);
        }
    } else if (fabs(work->vel.z) + fabs(work->vel.x) > 1.0 || stickX != 0 || stickY != 0) {
        if (work->state != BALL_WALK) {
            work->state = BALL_WALK;
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[1]), 0, 10, 2);
            Hu3DMotionAttrChange(obj->model[0], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV);
        }
    } else if (work->state == BALL_WALK || work->state == BALL_RUN) {
        work->state = BALL_STAND;
        Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[0]), 0, 30, 2);
    }
    if (work->dustTimer == 0) {
        if (fabs(work->vel.z) + fabs(work->vel.x) > 8.0) {
            bumperBalls_DustAdd(obj);
            work->dustTimer = 3;
        }
    } else {
        work->dustTimer--;
    }
    if (fabs(work->targetRotY - work->prevRotY) > 90.0) {
        dustX = sindf(work->prevRotY) * 18.0f;
        dustZ = cosdf(work->prevRotY) * 18.0f;
        Hu3DModelAttrChange(obj->model[5], 4, 0);
        Hu3DModelPosSet(obj->model[5], dustX + obj->trans.x, 120.0f, dustZ + obj->trans.z);
        Hu3DModelRotSet(obj->model[5], obj->rot.x, obj->rot.y, 0.0f);
        if (HmfModelData[obj->model[5]].hmf->colorMotion != NULL) {
            HmfModelData[obj->model[5]].hmf->colorMotion->time = 0.0f;
        }
        Hu3DMotionTimeSet(obj->model[5], 0.0f);
    }
    omSetTra(obj, obj->trans.x + work->vel.x, obj->trans.y, obj->trans.z + work->vel.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y + BALL_BOTTOM + work->height, obj->trans.z);
    Hu3DModelRotSet(obj->model[2], work->ballRot.x, work->ballRot.y, work->ballRot.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 120.0f, obj->trans.z);
    work->prevRotY = work->rotY;
}

// A player falls into the water.
void bumperBalls_PlayerFallWater(omObjData *obj) {
    BallWork *work = obj->data;
    omObjData *ball;
    s16 model;

    if (bumperBalls_Phase == BALL_GAME_PLAY) {
        obj->trans.y += work->vel.y;
        work->vel.y -= fabs(work->vel.y / 100.0f) + 5.0;
        omSetTra(obj, obj->trans.x + work->vel.x, obj->trans.y, obj->trans.z + work->vel.z);
        Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y + BALL_BOTTOM + work->height, obj->trans.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 120.0f, obj->trans.z);
        Hu3DModelRotSet(obj->model[2], work->ballRot.x, work->ballRot.y, work->ballRot.z);
        if (bumperBalls_OutPlayerHit(obj) == 1) {
            work->vel.y = -work->vel.y;
            work->vel.x *= 1.1f;
            work->vel.z *= 1.1f;
        }
        if (obj->trans.y < -20.0f && work->splashed == 0) {
            work->splashed = 1;
            model = HmfSprData[obj->model[4]].model;
            Hu3DModelPosSet(model, obj->trans.x, 0.0f, obj->trans.z + 80.0f);
            Hu3DModelScaleSet(model, 5.0f, 5.0f, 5.0f);
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
            omVibrate(work->player, 20, 0, 20);
        }
        if (obj->trans.y < -80.0f) {
            omSetTra(obj, obj->trans.x, -80.0f, obj->trans.z);
            model = HmfSprData[obj->model[3]].model;
            Hu3DModelPosSet(model, obj->trans.x, -60.0f, obj->trans.z + 160.0f);
            Hu3DModelScaleSet(model, 10.0f, 10.0f, 10.0f);
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
            ball = omAddObj(20, 1, 0, -1, bumperBalls_BallFall);
            ball->model[0] = obj->model[2];
            omSetTra(ball, obj->trans.x, obj->trans.y + BALL_BOTTOM + work->height, obj->trans.z);
            omSetRot(ball, work->ballRot.x, work->ballRot.y, work->ballRot.x); // the game gives x twice and leaves z out
            work->state = BALL_OUT;
            work->angle = 0.0f;
            PlaySound(0x2A8);
            obj->func_ptr = bumperBalls_PlayerSwim;
        }
    }
}

// A player swims until the fish comes.
void bumperBalls_PlayerSwim(omObjData* obj) {
    BallStateWork* work = obj->data;
    s32 signals = obj->signals;

    if (signals != 0) {
        obj->signals = 0;
        if (signals == 1) {
            work->state = 5;
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[5]), 0, 15, 0);
        }
    }
    if (work->state != 5) {
        omSetTra(obj, obj->trans.x, (2.0f * sindf(work->angle)) + obj->trans.y, obj->trans.z);
        work->angle += 8.0f;

        if (work->angle >= 360.0f) {
            work->angle -= 360.0f;
        }
    }
}

// A ball without a player falls.
void bumperBalls_BallFall(omObjData *obj) {
    omSetTra(obj, obj->trans.x, obj->trans.y - 20.0f, obj->trans.z);
    if (obj->trans.y < -3000.0f) {
        Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        omDelObj(obj);
    }
}

// Makes dust behind a fast ball.
void bumperBalls_DustAdd(omObjData *obj) {
    BallWork *work = obj->data;
    omObjData *dust;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (work->dust[i] == 0) {
            break;
        }
    }
    if (i != 2) {
        work->dust[i] = 1;
        dust = omAddObj(40, 0, 0, -1, bumperBalls_DustMain);
        dust->work[0] = obj->model[i + 6];
        dust->work[1] = work->player;
        dust->work[2] = i;
        Hu3DModelPosSet(dust->work[0], obj->trans.x, 120.0f, obj->trans.z);
        Hu3DModelRotSet(dust->work[0], obj->rot.x, obj->rot.y, 0.0f);
        Hu3DModelAttrChange(dust->work[0], HU3D_ATTR_DISPOFF, 0);
        if (HmfModelData[dust->work[0]].hmf->colorMotion != NULL) {
            HmfModelData[dust->work[0]].hmf->colorMotion->time = 0.0f;
        }
        Hu3DMotionTimeSet(dust->work[0], 0.0f);
    }
}

// Hides the dust when its motion is over.
void bumperBalls_DustMain(omObjData *obj) {
    if (Hu3DMotionTimeGet(obj->work[0]) >= Hu3DModelMotionMaxTimeGet(obj->work[0])) {
        ((BallWork *)bumperBalls_PlayerObjs[obj->work[1]]->data)->dust[obj->work[2]] = 0;
        Hu3DModelAttrChange(obj->work[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        omDelObj(obj);
    }
}

// Makes the fish for the first player.
void bumperBalls_Fish1Init(omObjData *obj) {
    bumperBalls_FishInit(obj, 0);
}

// Makes the fish for the second player.
void bumperBalls_Fish2Init(omObjData *obj) {
    bumperBalls_FishInit(obj, 1);
}

// Makes the fish for the third player.
void bumperBalls_Fish3Init(omObjData *obj) {
    bumperBalls_FishInit(obj, 2);
}

// Makes the fish for the fourth player.
void bumperBalls_Fish4Init(omObjData *obj) {
    bumperBalls_FishInit(obj, 3);
}

// Makes a fish.
void bumperBalls_FishInit(omObjData *obj, s32 player) {
    FishWork *work;
    s32 i;

    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    work = HuMemAllocTag(sizeof(FishWork), OM_OBJ_TAG);
    obj->data = work;
    work->player = player;
    work->state = FISH_WAIT;
    work->modelA = 1;
    work->modelB = 2;
    work->angle = 0.0f;
    work->angleStep = 10.0f;
    obj->model[0] = -1;
    if (player == 0) {
        obj->model[1] = LoadFormFile(0x310003, 0x69D);
        obj->model[2] = LoadFormFile(0x310004, 0x69D);
        obj->model[3] = LoadFormFile(0x310005, 0x69D);
        obj->model[4] = LoadFormFile(0x310006, 0x69D);
        obj->model[5] = LoadFormFile(0x310007, 0x69D);
        obj->model[6] = LoadFormFile(0x310008, 0x69D);
    } else {
        obj->model[1] = Hu3DModelLink(bumperBalls_FishObjs[0]->model[1]);
        obj->model[2] = Hu3DModelLink(bumperBalls_FishObjs[0]->model[2]);
        obj->model[3] = Hu3DModelLink(bumperBalls_FishObjs[0]->model[3]);
        obj->model[4] = Hu3DModelLink(bumperBalls_FishObjs[0]->model[4]);
        obj->model[5] = Hu3DModelLink(bumperBalls_FishObjs[0]->model[5]);
        obj->model[6] = Hu3DModelLink(bumperBalls_FishObjs[0]->model[6]);
    }
    for (i = 1; i < 7; i++) {
        Hu3DModelScaleSet(obj->model[i], 0.7f, 0.7f, 0.7f);
    }
    Hu3DModelVtxBufferCopy(obj->model[1]);
    Hu3DModelVtxBufferCopy(obj->model[3]);
    Hu3DModelVtxBufferCopy(obj->model[5]);
    obj->func_ptr = bumperBalls_FishMain;
}

// A fish comes and carries a player away.
void bumperBalls_FishMain(omObjData *obj) {
    FishWork *work = obj->data;
    omObjData *target = bumperBalls_PlayerObjs[work->player];
    BallWork *ball = target->data;
    f32 x;

    if (ball->state != BALL_OUT && ball->state != BALL_CAUGHT) {
        return;
    }
    if ((u16)omPauseChk() + omAllPauseF != 0) {
        Hu3DModelVtxBlend(obj->model[work->modelA], obj->model[work->modelB], sindf(work->angle));
        return;
    }
    switch (work->state) {
        case FISH_WAIT:
            work->state = FISH_COME;
            if (target->trans.x < 0.0f) {
                work->fromLeft = 1;
                work->speed = 10.0f;
                x = -1200.0f;
                if (target->trans.x <= x) {
                    x = -1360.0f;
                }
            } else {
                work->fromLeft = 0;
                work->speed = -10.0f;
                x = 1200.0f;
                if (target->trans.x >= x) {
                    x = 1360.0f;
                }
            }
            omSetTra(obj, x, -150.0f, target->trans.z);
            work->startX = x;
            Hu3DModelAttrChange(obj->model[work->modelA], HU3D_ATTR_DISPOFF, 0);
            break;
        case FISH_COME:
            obj->trans.x += sindf(work->angle) * 4.0f + work->speed;
            if (kmc_sqrtf((target->trans.x - obj->trans.x) * (target->trans.x - obj->trans.x) +
                              (target->trans.z - obj->trans.z) * (target->trans.z - obj->trans.z)) <= 80.0f) {
                work->state = FISH_BITE;
                if (work->fromLeft == 1) {
                    work->modelB = 3;
                } else {
                    work->modelB = 5;
                }
                work->angle = 0.0f;
                work->angleStep = 5.0f;
                omSetObjFlagBit(target, 1);
                work->rise = (target->trans.y - obj->trans.y) / (90.0f / work->angleStep);
            }
            break;
        case FISH_BITE:
            if (work->fromLeft == 1) {
                omSetTra(target, obj->trans.x + 80.0f, obj->trans.y + work->rise, obj->trans.z);
            } else {
                omSetTra(target, obj->trans.x - 80.0f, obj->trans.y + work->rise, obj->trans.z);
            }
            if (work->angle + work->angleStep >= 90.0f) {
                work->state = FISH_LEAVE_START;
                Hu3DModelAttrChange(obj->model[work->modelA], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                if (work->fromLeft == 1) {
                    work->modelA = 3;
                    work->modelB = 4;
                } else {
                    work->modelA = 5;
                    work->modelB = 6;
                }
                work->angle = 0.0f;
                work->angleStep = 15.0f;
                obj->trans.y += 20.0f;
                Hu3DModelAttrChange(obj->model[work->modelA], HU3D_ATTR_DISPOFF, 0);
            }
            break;
        case FISH_LEAVE_START:
            work->state = FISH_LEAVE;
            if (work->fromLeft == 1) {
                omSetTra(target, obj->trans.x + 80.0f, obj->trans.y, obj->trans.z);
            } else {
                omSetTra(target, obj->trans.x - 80.0f, obj->trans.y, obj->trans.z);
            }
            break;
        case FISH_LEAVE:
            obj->trans.x -= sindf(work->angle) * 4.0f + work->speed;
            if (work->fromLeft == 1) {
                omSetTra(target, obj->trans.x + 80.0f, obj->trans.y, obj->trans.z);
            } else {
                omSetTra(target, obj->trans.x - 80.0f, obj->trans.y, obj->trans.z);
            }
            if (work->fromLeft == 1) {
                if (obj->trans.x < work->startX) {
                    Hu3DModelAttrChange(obj->model[work->modelA], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    work->state = FISH_GONE;
                }
            } else {
                if (obj->trans.x > work->startX) {
                    Hu3DModelAttrChange(obj->model[work->modelA], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    work->state = FISH_GONE;
                }
            }
            break;
        case FISH_GONE:
            return;
    }
    Hu3DModelVtxBlend(obj->model[work->modelA], obj->model[work->modelB], sindf(work->angle));
    Hu3DModelPosSet(obj->model[work->modelA], obj->trans.x, obj->trans.y, obj->trans.z);
    work->angle += work->angleStep;
    if (work->angle >= 360.0f) {
        work->angle -= 360.0f;
    }
}

// Start message and music.
void bumperBalls_IntroMain(omObjData *obj) {
    switch (bumperBalls_IntroState) {
        case 0:
            bumperBalls_IntroState = 1;
            break;
        case 1:
            if (WipeStatGet() == 0) {
                bumperBalls_IntroState = 2;
                GMesCreate(GMES_MES_START_A);
                PlayMusic(27);
            }
            break;
        case 2:
            if (GMesStatAllGet() == 0) {
                bumperBalls_Phase = BALL_GAME_PLAY;
                omDelObj(obj);
                bumperBalls_IntroObj = NULL;
                GMesCreate(8, bumperBalls_TimeLeft, 160, 32);
            }
            break;
    }
}

// The winner turns to the camera and cheers.
void bumperBalls_EndMain(omObjData *obj) {
    BallWork *work;
    s32 i;

    switch (bumperBalls_EndStep) {
        case BALL_END_RESULT:
            if (bumperBalls_PlayersLeft == 1) {
                for (i = 0; i < 4; i++) {
                    work = bumperBalls_PlayerObjs[i]->data;
                    if (work->state == BALL_LEFT_OVER) {
                        bumperBalls_Winner = i;
                    }
                }
                GwPlayer[bumperBalls_Winner].coins_mg += 10;
                GMesCreate(2);
                if (bumperBalls_IsIsland == 0) {
                    bumperBalls_EndStep = BALL_END_TURN_START;
                } else {
                    bumperBalls_EndStep = BALL_END_COASTER;
                    Hu3DMotionShiftSet(bumperBalls_PlayerObjs[bumperBalls_Winner]->model[0], Hu3DModelMotionGet(bumperBalls_PlayerObjs[bumperBalls_Winner]->motion[0]), 0, 20, 2);
                }
            } else {
                if (bumperBalls_IsIsland == 0) {
                    GMesCreate(0x11);
                    bumperBalls_EndStep = BALL_END_MESSAGE;
                } else {
                    GMesCreate(2);
                    bumperBalls_EndStep = BALL_END_COASTER;
                }
                for (i = 0; i < 4; i++) {
                    work = bumperBalls_PlayerObjs[i]->data;
                    if (work->state == BALL_LEFT_OVER) {
                        Hu3DMotionShiftSet(bumperBalls_PlayerObjs[i]->model[0], Hu3DModelMotionGet(bumperBalls_PlayerObjs[i]->motion[0]), 0, 20, 2);
                    }
                }
            }
            GMesTimerEnd();
            break;
        case BALL_END_TURN_START:
            for (i = 0; i < 4; i++) {
                work = bumperBalls_PlayerObjs[i]->data;
                if (work->state == BALL_LEFT_OVER) {
                    bumperBalls_WinnerObj = bumperBalls_PlayerObjs[i];
                }
            }
            work = bumperBalls_WinnerObj->data;
            if (work->rotY > 180.0f) {
                work->rotY -= 360.0f;
            }
            if (fabs(work->rotY) > 7.0) {
                if (work->rotY < 0.0f) {
                    bumperBalls_WinnerTurnSpeed = 7.0f;
                } else {
                    bumperBalls_WinnerTurnSpeed = -7.0f;
                }
            } else {
                bumperBalls_WinnerTurnSpeed = work->rotY;
            }
            bumperBalls_EndStep = BALL_END_TURN;
            Hu3DMotionShiftSet(bumperBalls_WinnerObj->model[0], Hu3DModelMotionGet(bumperBalls_WinnerObj->motion[1]), 0, 10, 2);
            Hu3DMotionAttrChange(bumperBalls_WinnerObj->model[0], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV);
            break;
        case BALL_END_TURN:
            work = bumperBalls_WinnerObj->data;
            work->rotY += bumperBalls_WinnerTurnSpeed;
            if (bumperBalls_WinnerTurnSpeed < 0.0f) {
                if (work->rotY <= 0.0f) {
                    work->rotY = 0.0f;
                    Hu3DMotionShiftSet(bumperBalls_WinnerObj->model[0], Hu3DModelMotionGet(bumperBalls_WinnerObj->motion[0]), 0, 20, 2);
                    bumperBalls_EndStep = BALL_END_MESSAGE;
                }
            } else {
                if (work->rotY >= 0.0f) {
                    work->rotY = 0.0f;
                    Hu3DMotionShiftSet(bumperBalls_WinnerObj->model[0], Hu3DModelMotionGet(bumperBalls_WinnerObj->motion[0]), 0, 20, 2);
                    bumperBalls_EndStep = BALL_END_MESSAGE;
                }
            }
            omSetRot(bumperBalls_WinnerObj, 0.0f, work->rotY, 0.0f);
            break;
        case BALL_END_MESSAGE:
            if (GMesStatAllGet() & 2) {
                bumperBalls_EndStep = BALL_END_CHEER;
            }
            break;
        case BALL_END_CHEER:
            for (i = 0; i < 4; i++) {
                work = bumperBalls_PlayerObjs[i]->data;
                if (work->state == BALL_LEFT_OVER) {
                    if (bumperBalls_PlayersLeft == 1) {
                        Hu3DMotionShiftSet(bumperBalls_PlayerObjs[i]->model[0], Hu3DModelMotionGet(bumperBalls_PlayerObjs[i]->motion[3]), 0, 30, 0);
                        bumperBalls_Winner = work->player;
                    } else {
                        Hu3DMotionShiftSet(bumperBalls_PlayerObjs[i]->model[0], Hu3DModelMotionGet(bumperBalls_PlayerObjs[i]->motion[6]), 0, 30, 0);
                    }
                    bumperBalls_Winners[bumperBalls_WinnerCount++] = work->player;
                }
            }
            if (bumperBalls_PlayersLeft == 1) {
                PlayMusic(0x32);
                bumperBalls_EndStep = 5;
                bumperBalls_EndTimer = 21;
            } else {
                PlayMusic(0x35);
                bumperBalls_EndTimer = 90;
                bumperBalls_EndStep = BALL_END_LEAVE;
            }
            bumperBalls_Unused1 = 0;
            break;
        case 4:
            if (bumperBalls_IsIsland == 0) {
                GMesCreate(0x11);
                bumperBalls_EndStep = BALL_END_MESSAGE;
            } else {
                GMesCreate(2);
                bumperBalls_EndStep = BALL_END_COASTER;
            }
            GMesTimerEnd();
            break;
        case 5:
            if (--bumperBalls_EndTimer == 0) {
                GMesCreate(4, GwPlayer[bumperBalls_Winner].character);
                bumperBalls_EndTimer = 84;
                bumperBalls_EndStep = BALL_END_LEAVE;
                CharFXPlayPlayer(0x451, bumperBalls_Winner);
            }
            break;
        case 6:
            if (GMesStatAllGet() & 2) {
                bumperBalls_EndStep = 7;
            }
            break;
        case BALL_END_LEAVE:
            if (--bumperBalls_EndTimer == 0) {
                InitFadeOut(0, 20);
                bumperBalls_EndStep = 9;
            }
            break;
        case 9:
            if (WipeStatGet() == 0) {
                bumperBalls_IsLeaving = 1;
            }
            break;
        case BALL_END_COASTER:
            if (GMesWait() != 1) {
                bumperBalls_EndTimer = 1;
                bumperBalls_EndStep = BALL_END_LEAVE;
            }
            break;
        case 7:
            bumperBalls_EndStep = BALL_END_LEAVE;
            break;
    }
}

// Leaves the minigame.
void bumperBalls_ExitMain(void) {
    if ((bumperBalls_IsLeaving != 0) || (omSysExitReq != 0)) {
        ((void (*)()) bumperBalls_GameExit)(0x83);
        HuAudSeqFadeOut(0x28);
    }
}

// Two balls push each other.
u16 bumperBalls_BallHit(omObjData *obj) {
    BallWork *work = obj->data;
    BallWork *otherWork;
    omObjData *other;
    f32 x = obj->trans.x + work->vel.x;
    f32 z = obj->trans.z + work->vel.z;
    f32 dist;
    f32 dist2;
    f32 otherSpeed;
    f32 length;
    f32 dirX;
    f32 dirZ;
    s32 i;

    for (i = 0; i < 4; i++) {
        other = bumperBalls_PlayerObjs[i];
        if (other != obj) {
            otherWork = other->data;
            if (otherWork->state == BALL_WALK || otherWork->state == BALL_RUN) {
                dist = kmc_sqrtf((other->trans.x - x) * (other->trans.x - x) + (other->trans.z - z) * (other->trans.z - z));
                if (dist <= kmc_sqrtf((work->radius + otherWork->radius) * (work->radius + otherWork->radius))) {
                    dist2 = kmc_sqrtf(work->vel.x * work->vel.x + work->vel.z * work->vel.z);
                    otherSpeed = kmc_sqrtf(otherWork->vel.x * otherWork->vel.x + otherWork->vel.z * otherWork->vel.z);
                    if (dist2 >= otherSpeed) {
                        bumperBalls_BallHitSound(dist2, work->player);
                    } else {
                        bumperBalls_BallHitSound(otherSpeed, otherWork->player);
                    }
                    omVibrate(work->player, 10, 0, 10);
                    omVibrate(otherWork->player, 10, 0, 10);
                    x = otherWork->vel.x;
                    z = otherWork->vel.z;
                    otherWork->vel.x = work->vel.x * 1.1f - x * 0.4f;
                    otherWork->vel.z = work->vel.z * 1.1f - otherWork->vel.z * 0.4f;
                    work->vel.x = x * 1.1f - work->vel.x * 0.4f;
                    work->vel.z = z * 1.1f - work->vel.z * 0.4f;
                    if (bumperBalls_HumanNum == 0) {
                        otherWork->vel.x *= 1.01f;
                        otherWork->vel.z *= 1.01f;
                    }
                    length = kmc_sqrtf(otherWork->vel.x * otherWork->vel.x + otherWork->vel.z * otherWork->vel.z);
                    if (length > 22.0f) {
                        dirX = otherWork->vel.x / length;
                        dirZ = otherWork->vel.z / length;
                        otherWork->vel.x = dirX * 22.0f;
                        otherWork->vel.z = dirZ * 22.0f;
                    }
                    length = kmc_sqrtf(work->vel.x * work->vel.x + work->vel.z * work->vel.z);
                    if (length > 22.0f) {
                        dirX = work->vel.x / length;
                        dirZ = work->vel.z / length;
                        work->vel.x = dirX * 22.0f;
                        work->vel.z = dirZ * 22.0f;
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

// Sound of two balls, by their speed.
void bumperBalls_BallHitSound(f32 speed, u16 player) {
    s16 se;
    s16 pitch;
    s16 volume;

    if (speed < 8.0f) {
        se = HuAudFXPlayPlayerChecked(0x2A7, player);
        if (speed < 4.0f) {
            pitch = speed * -25.0f;
        } else {
            pitch = (speed - 4.0f) * 75.0f;
        }
        if (pitch > 300) {
            pitch = 300;
        }
    } else {
        se = HuAudFXPlayPlayerChecked(0x2A6, player);
        if (speed < 12.0f) {
            pitch = (speed - 8.0f) * -25.0f;
        } else {
            pitch = (speed - 12.0f) * 150.0f;
        }
        if (pitch > 600) {
            pitch = 600;
        }
    }
    volume = speed * 1.9375f;
    if (volume > 31) {
        volume = 31;
    }
    HuAudFXPitchSet(se, pitch);
    HuAudFXVolSet(se, volume + 96);
}

// Height of the stage, or -10000 if there is no stage.
f32 bumperBalls_GroundGet(f32 x, f32 startY, f32 z) {
    Vec vec;
    f32 y;
    f32 best;
    s16 model;
    HmfSrcVtx *verts;
    s32 face;

    best = -10000.0f;
    vec.x = x;
    vec.y = startY;
    vec.z = z;
    model = bumperBalls_StageObj->model[0];
    verts = HmfModelData[model].hmf->srcVtx;
    Hu3DGridHitCheck(model, (s32) &MgHitList, (s32) bumperBalls_PointInFaceCallback, (s32) &vec);
    face = Hu3DGridHitListNext((s32) &MgHitList);
    while (face != 0) {
        y = ((f32 (*)(f32, f32, f32, s32, s32)) HuFaceHeightGet)(x, startY, z, (s32) verts, face);
        if (best < y) {
            best = y;
        }
        face = Hu3DGridHitListNext((s32) &MgHitList);
    }
    return best;
}

// A falling ball bounces off a player in the water.
u16 bumperBalls_OutPlayerHit(omObjData *obj) {
    omObjData *other;
    BallWork *work;
    f32 x;
    f32 y;
    f32 z;
    f32 top;
    f32 bottom;
    s32 i;

    for (i = 0; i < 4; i++) {
        other = bumperBalls_PlayerObjs[i];
        if (obj != other) {
            work = other->data;
            if (work->state == BALL_OUT || work->state == BALL_CAUGHT) {
                x = other->trans.x;
                y = other->trans.y;
                z = other->trans.z;
                if ((kmc_sqrtf((x - obj->trans.x) * (x - obj->trans.x) + (z - obj->trans.z) * (z - obj->trans.z))) <= kmc_sqrtf(10000.0f)) {
                    top = y + BALL_RADIUS;
                    bottom = obj->trans.y + BALL_BOTTOM;
                    if (bottom <= top) {
                        obj->trans.y += fabs(top - bottom);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

// Passes a face of the stage to the test of the point.
void bumperBalls_PointInFaceCallback(s32 no, s32 indices, s32 verts, s32 pos) {
    bumperBalls_PointInFace(pos, indices - 2);
}

// Whether a point is above a face.
s32 bumperBalls_PointInFace(Vec *pos, s16 *indices, MinigameVtx16 *verts) {
    f32 x = pos->x;
    f32 z = pos->z;
    s32 count = ((u16)*indices >> 14) + 2;
    MinigameVtx16 *a;
    MinigameVtx16 *b;
    s32 next;
    s32 i;

    indices++;

    if (HuTriSideXZ(x, z, &verts[indices[0]], &verts[indices[1]]) > 0.0f) {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            a = &verts[indices[i]];
            b = &verts[indices[next]];
            if (HuTriSideXZ(x, z, a, b) < 0.0f) {
                return 0;
            }
        }
    } else {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            a = &verts[indices[i]];
            b = &verts[indices[next]];
            if (HuTriSideXZ(x, z, a, b) > 0.0f) {
                return 0;
            }
        }
    }
    return 1;
}

// Returns 1 if no player is falling now.
s32 bumperBalls_NobodyFallingCheck(void) {
    u16 count = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (((unkGlobalStruct_00*) bumperBalls_PlayerObjs[i]->data)->unk_00 != 3) {
            count++;
        }
    }

    return (count < 4) ^ 1;
}

// Chooses what a computer player does next.
void bumperBalls_ComStateSet(omObjData *obj) {
    u16 list[4];
    BallWork *work = obj->data;
    BallWork *other;
    u16 *table;
    u16 range;
    u16 count;
    s32 i;

    work->cpuWait = 0;
    if (bumperBalls_HumanNum != 0) {
        switch (GwPlayer[work->player].cpu_difficulty) {
            case 0:
                table = bumperBalls_ComTable1;
                range = 5;
                break;
            case 1:
                table = bumperBalls_ComTable1;
                range = 4;
                break;
            case 2:
                table = bumperBalls_ComTable3;
                range = 3;
                break;
            case 3:
                table = bumperBalls_ComTable3;
                range = 2;
                break;
        }
    } else {
        switch (GwPlayer[work->player].cpu_difficulty) {
            case 0:
                table = bumperBalls_ComTable2;
                range = 4;
                break;
            case 1:
                table = bumperBalls_ComTable2;
                range = 3;
                break;
            case 2:
                table = bumperBalls_ComTable3;
                range = 2;
                break;
            case 3:
                table = bumperBalls_ComTable3;
                range = 2;
                break;
        }
    }
    if (work->first == 1) {
        work->first = 0;
        table = bumperBalls_ComTable3;
    }
    work->cpuState = table[rand8() & 7];
    while (TRUE) {
        switch (work->cpuState) {
            case BALL_COM_PUSH_EDGE:
                work->cpuTime = (rand8() % 180 + 180) / 2;
                work->cpuRange = range;
                work->aimTime = 1;
                work->waitCount = 0;
                return;
            case BALL_COM_WAIT:
                if (work->waitCount < 3) {
                    work->cpuTime = (rand8() % 21 + 20) / 2;
                    work->waitCount++;
                    return;
                }
                work->cpuState = BALL_COM_PUSH_EDGE;
                break;
            case BALL_COM_PUSH_TARGET:
                work->cpuTime = (rand8() % 180 + 180) / 2;
                count = 0;
                for (i = 0; i < 4; i++) {
                    if (obj != bumperBalls_PlayerObjs[i]) {
                        other = bumperBalls_PlayerObjs[i]->data;
                        if (other->state != BALL_FALL && other->state != BALL_OUT && other->state != BALL_CAUGHT && other->state != BALL_LEFT_OVER) {
                            list[count++] = i;
                        }
                    }
                }
                work->waitCount = 0;
                if (count == 0) {
                    work->cpuState = BALL_COM_WAIT;
                    break;
                }
                work->target = bumperBalls_PlayerObjs[list[rand8() % count]];
                work->cpuRange = range;
                work->aimTime = 1;
                return;
            case BALL_COM_AVOID:
                work->cpuTime = (rand8() % 180 + 60) / 2;
                work->waitCount = 0;
                return;
        }
    }
}

// Returns 1 if a player has fallen.
s32 bumperBalls_PlayerOutCheck(omObjData* obj) {
    unkGlobalStruct_00* work = obj->data;

    if (work->unk_00 == 3 || work->unk_00 == 4 || work->unk_00 == 5) {
        return 1;
    } else {
        return 0;
    }
}

// Whether a computer player stays on the stage at its speed.
u16 bumperBalls_ComSafeCheck(omObjData *obj, f32 scale) {
    BallWork *work = obj->data;
    f32 dist;
    f32 x;
    f32 z;

    switch (GwPlayer[work->player].cpu_difficulty) {
        case 0:
            scale *= 0.65f;
            break;
        case 1:
            scale *= 0.8f;
            break;
        case 2:
            scale *= 0.95f;
            break;
    }
    if (bumperBalls_HumanNum == 0) {
        scale *= 0.8f;
    }
    dist = kmc_sqrtf(work->vel.x * work->vel.x + work->vel.z * work->vel.z) * scale;
    x = dist * work->vel.x + obj->trans.x;
    z = dist * work->vel.z + obj->trans.z;
    if (bumperBalls_GroundGet(x, obj->trans.y + -100.0f, z) == -10000.0f) {
        return 0;
    }
    return 1;
}

// Stick of a computer player.
void bumperBalls_ComMain(omObjData* obj, s8* stickX, s8* stickY) {
    switch (((BallStateWork*) obj->data)->cpuState) {
    case 1:
        bumperBalls_ComPushEdge(obj, stickX, stickY);
        return;
    case 2:
        bumperBalls_ComWait(obj, stickX, stickY);
        return;
    case 3:
        bumperBalls_ComPushTarget(obj, stickX, stickY);
        return;
    case 4:
        bumperBalls_ComAvoid(obj, stickX, stickY);
        return;
    }
}

// Rolls against the player nearest to the edge.
void bumperBalls_ComPushEdge(omObjData *obj, s8 *stickX, s8 *stickY) {
    f32 best = -100000.0f;
    f32 dist;
    BallWork *work = obj->data;
    BallWork *otherWork;
    omObjData *other;
    omObjData *target;
    s32 i;

    if (work->cpuWait != 0) {
        SET_STICK(work->angle, stickX, stickY);
        work->cpuWait--;
        return;
    }
    if (--work->cpuTime == 0) {
        work->cpuState = BALL_COM_NONE;
        bumperBalls_ComStateSet(obj);
        return;
    }
    for (i = 0; i < 4; i++) {
        other = bumperBalls_PlayerObjs[i];
        if (other != obj) {
            otherWork = other->data;
            if (otherWork->state != BALL_FALL && otherWork->state != BALL_OUT && otherWork->state != BALL_CAUGHT) {
                dist = kmc_sqrtf(other->trans.x * other->trans.x + other->trans.z * other->trans.z);
                if (dist > best) {
                    target = other;
                    best = dist;
                }
            }
        }
    }
    if (best == -100000.0f) {
        *stickX = *stickY = 0;
        return;
    }
    if (--work->aimTime == 0) {
        work->angle = atan2df(target->trans.z - obj->trans.z, target->trans.x - obj->trans.x);
        if (work->cpuRange < 2) {
            work->aimTime = 1;
        } else {
            work->aimTime = rand8() % work->cpuRange + 1;
        }
    }
    if (bumperBalls_ComSafeCheck(obj, 1.05f) == 0) {
        work->angle = atan2df(-obj->trans.z, -obj->trans.x) - 45.0f;
        work->angle = rand8() % 90 + work->angle;
        SET_STICK(work->angle, stickX, stickY);
        work->cpuWait = rand8() % 15 + 15;
    } else {
        SET_STICK(work->angle, stickX, stickY);
    }
}

// Stays where it is, but rolls to the middle if it would fall.
void bumperBalls_ComWait(omObjData *obj, s8 *stickX, s8 *stickY) {
    BallWork *work;
    f32 angle;
    u16 wait;
    u16 time;

    work = obj->data;
    if (work->cpuWait != 0) {
        *stickX = (cosdf(work->angle) * 80.0f);
        *stickY = (-sindf(work->angle) * 80.0f);
        wait = work->cpuWait - 1;
        work->cpuWait = wait;
        if (!wait) {
            work->cpuState = 0;
            return;
        }
        return;
    }
    time = work->cpuTime - 1;
    work->cpuTime = time;
    if (!time) {
        work->cpuState = 0;
        bumperBalls_ComStateSet(obj);
        return;
    }
    if (!(bumperBalls_ComSafeCheck(obj, 1.2f))) {
    work->angle = atan2df(-obj->trans.z, -obj->trans.x) - 45.0f;
    angle = ((rand8()) % 90) + work->angle;
    work->angle = angle;
    *stickX = cosdf(angle) * 80.0f;
    *stickY = (-sindf(work->angle) * 80.0f);
    work->cpuWait = (((rand8()) % 15) + 0xF);
    } else {
        *stickY = 0;
        *stickX = 0;
    }
}

// Rolls against one player.
void bumperBalls_ComPushTarget(omObjData *obj, s8 *stickX, s8 *stickY) {
    BallWork *work = obj->data;

    if (work->cpuWait != 0) {
        SET_STICK(work->angle, stickX, stickY);
        work->cpuWait--;
        return;
    }
    if (--work->cpuTime == 0) {
        work->cpuState = BALL_COM_NONE;
        bumperBalls_ComStateSet(obj);
        return;
    }
    if ((u16)bumperBalls_PlayerOutCheck(work->target) == 1) {
        bumperBalls_ComStateSet(obj);
        bumperBalls_ComMain(obj, stickX, stickY);
        return;
    }
    if (--work->aimTime == 0) {
        work->angle = atan2df(work->target->trans.z - obj->trans.z, work->target->trans.x - obj->trans.x);
        if (work->cpuRange < 2) {
            work->aimTime = 1;
        } else {
            work->aimTime = rand8() % work->cpuRange + 1;
        }
    }
    if (bumperBalls_ComSafeCheck(obj, 1.1f) == 0) {
        work->angle = atan2df(-obj->trans.z, -obj->trans.x) - 45.0f;
        work->angle = rand8() % 90 + work->angle;
        SET_STICK(work->angle, stickX, stickY);
        work->cpuWait = rand8() % 15 + 15;
    } else {
        SET_STICK(work->angle, stickX, stickY);
    }
}

// Rolls into a direction without other players.
void bumperBalls_ComAvoid(omObjData *obj, s8 *stickX, s8 *stickY) {
    f32 angles[4];
    BallWork *work = obj->data;
    BallWork *otherWork;
    omObjData *other;
    u16 count;
    u16 i;
    u16 n;

    if (work->cpuWait != 0) {
        SET_STICK(work->angle, stickX, stickY);
        work->cpuWait--;
        return;
    }
    if (--work->cpuTime == 0) {
        work->cpuState = BALL_COM_NONE;
        bumperBalls_ComStateSet(obj);
        return;
    }
    count = 0;
    for (i = 0; i < 4; i++) {
        other = bumperBalls_PlayerObjs[i];
        if (obj != other) {
            otherWork = other->data;
            if (otherWork->state == BALL_WALK || otherWork->state == BALL_RUN) {
                angles[count++] = atan2df(other->trans.z - obj->trans.z, other->trans.x - obj->trans.x);
            }
        }
    }
    if (count == 0) {
        work->cpuState = BALL_COM_NONE;
        return;
    }
    n = 0;
    do {
        for (i = 0; i < count; i++) {
            if (__builtin_fabsf(angles[i] - work->angle) <= 20.0f) {
                break;
            }
        }
        if (i == count) {
            break;
        }
        work->angle += 20.0f;
    } while (++n < 18);
    if (bumperBalls_ComSafeCheck(obj, 1.3f) == 0) {
        work->angle = atan2df(-obj->trans.z, -obj->trans.x) - 45.0f;
        work->angle = rand8() % 90 + work->angle;
        SET_STICK(work->angle, stickX, stickY);
        work->cpuWait = rand8() % 15 + 15;
    } else {
        SET_STICK(work->angle, stickX, stickY);
    }
}
