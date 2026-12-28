// Hammer Drop, a minigame for four players on a round stage over water.
// A Hammer Bro on a cloud throws coins, coin bags and hammers. The players collect the coins; a hammer knocks them back, and who falls off the stage
// is out. It ends after 30 seconds, or when nobody is left.
#include "HammerDrop.h"

extern s32 hammerDrop_Phase; // 0: wait, 1: start message, 2: play, 3: time over, 4: result; -1 while an object waits
extern s16 hammerDrop_TimeLeft;
extern s16 hammerDrop_SecondTimer;
extern Vtx *hammerDrop_WaterVtx1[];
extern Vtx *hammerDrop_WaterVtx2[];
extern Gfx *hammerDrop_WaterGfx[];
extern f32 hammerDrop_WaterAngles[6 * 2][6][2];
extern s32 hammerDrop_WaterModel;
extern f32 hammerDrop_WaterTexLeft;
extern f32 hammerDrop_WaterTexTop;
extern f32 hammerDrop_WaterTexRight;
extern f32 hammerDrop_WaterTexBottom;
extern f32 hammerDrop_WaterStepX;
extern f32 hammerDrop_WaterStepY;

s32 hammerDrop_ComAimTime[] = { 15, 10, 5, 1 }; // frames until a computer player turns, by its strength
f32 hammerDrop_WaterTexLeft = 0.0f;
f32 hammerDrop_WaterTexTop = 0.0f;
f32 hammerDrop_WaterTexRight = 1024.0f;
f32 hammerDrop_WaterTexBottom = 1024.0f;
f32 hammerDrop_WaterStepX = 12.8f;
f32 hammerDrop_WaterStepY = 12.8f;

// Starts the minigame.
void hammerDrop_OvlEntry(void) {
    hammerDrop_GameInit();
    Hu3DAnimInit(0x32);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    MgPhysicsInit();
    HmfSprInit(0x42);
    omInitObjMan(0x28, 0);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    hammerDrop_CameraInit(2370.0f, 324.0f, 0.0f, 0.0f, 0.0f, 205.0f, 0.0f);
    omMakeGroup(4, 4);
    omAddObj(0xA, 0, 0, -1, &hammerDrop_ExitMain);
    omAddObj(2, 2, 0, -1, &hammerDrop_StageInit);
    omAddObj(2, 3, 0, -1, &hammerDrop_WaterCreate);
    omAddObj(4, 0xA, 0x32, -1, &hammerDrop_Player1Init);
    omAddObj(4, 0xA, 0x32, -1, &hammerDrop_Player2Init);
    omAddObj(4, 0xA, 0x32, -1, &hammerDrop_Player3Init);
    omAddObj(4, 0xA, 0x32, -1, &hammerDrop_Player4Init);
    GMesPreload("\x82\x60\x82\x61\x82\x62", 1); // "ＡＢＣ"
    hammerDrop_GameCreate();
    hammerDrop_ItemInit();
    hammerDrop_BroInit();
    SetFadeInTypeAndTime(0, 0x10);
}

// Clears the state of the game.
void hammerDrop_GameInit(void) {
    MgFloorObjNum = 0;
    MgPlayerNum = 0;
    MgObjNum = 0;
    hammerDrop_PlayersLeft = 4;
    hammerDrop_LostNum = 0;
    hammerDrop_IsTimeOver = 0;
    hammerDrop_IsIsland = _CheckFlag(FLAG_ISLAND);
}

// Leaves the minigame when the system asks for it.
void hammerDrop_ExitMain(void) {
    if (omSysExitReq != 0) {
        HuAudSeqFadeOut(40);
        omOvlReturnEx(1);
    }
}

// Sets the camera.
void hammerDrop_CameraInit(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    omCameraInit(1);
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
    hammerDrop_CameraFov = 25.0f;
    Hu3DCamSetPerspective(0, 25.0f, gCameraList->near, gCameraList->far);
}

// Loads the stage.
void hammerDrop_StageInit(omObjData* obj) {
    unkGlobalStruct_02* work;

    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    work = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    obj->data = work;
    obj->model[0] = ModelRead(0x330001, 0x69D);
    obj->model[1] = ModelRead(0x170000, 0x699);
    obj->model[2] = ModelRead(0x170006, 0x699);
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = obj;
    memset(obj->data, 0, sizeof(unkGlobalStruct_02));
    work->unk_04 = 1;
    work->unk_05 = 0;
    obj->func_ptr = &hammerDrop_StageMain;
}

// Loads the textures of the water and makes it.
void hammerDrop_WaterCreate(omObjData* obj) {
    obj->data = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    obj->model[0] = LoadFormFile(0x380002, 0x48D);
    obj->model[1] = LoadFormFile(0x380003, 0x48D);
    omSetTra(obj, 0.0f, 1000.0f, 1000.0f);
    hammerDrop_WaterInit();
    obj->func_ptr = &hammerDrop_WaterObjMain;
}

// Moves the water.
void hammerDrop_WaterObjMain(void) {
    hammerDrop_WaterMain();
}

// Loads a player, the motions and the data of the computer player.
void hammerDrop_PlayerInit(omObjData *obj, s32 playerNo) {
    f32 startX[4] = { -3e+02f, 0.0f, 3e+02f, 0.0f };
    f32 startZ[4] = { 0.0f, 3e+02f, 0.0f, -3e+02f };
    f32 startAngle[4] = { 9e+01f, 1.8e+02f, 2.7e+02f, 0.0f };
    PlayerWork *work;
    PlayerData *player;
    s32 dir;
    s32 file;

    hammerDrop_CharacterNo = GwPlayer[playerNo].character;
    hammerDrop_PlayerFlags[playerNo] = 0;
    dir = CharFileNoTbl[hammerDrop_CharacterNo].motionDir;
    file = CharFileNoTbl[hammerDrop_CharacterNo].model[0];
    MgPlayerCreate(obj, dir, file, playerNo, 0x699, 0x699);
    work = obj->data;
    player = work->player = HuMemAllocTag(0x60, 0x7918);
    player->padNo = work->padNo;
    obj->model[3] = LoadFormFile(0x19, 0x68D);
    obj->model[4] = LoadFormFile(0x1A, 0x68D);
    MgPlayerMotionRegisterData(obj, 0, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, dir | 3, 1, 0);
    MgPlayerMotionRegisterData(obj, 6, dir | 5, 1, 0x13);
    MgPlayerMotionRegisterData(obj, 8, dir | 9, 1, 0x1D);
    if (rand8() & 1) {
        MgPlayerMotionRegisterData(obj, 0xD, dir | 0xF, 1, 0x78);
    } else {
        MgPlayerMotionRegisterData(obj, 0xD, dir | 0x38, 1, 0x78);
    }
    if (rand8() & 1) {
        MgPlayerMotionRegisterData(obj, 0xE, dir | 0x10, 1, 0x78);
    } else {
        MgPlayerMotionRegisterData(obj, 0xE, dir | 0x3C, 1, 0x78);
    }
    MgPlayerMotionRegisterData(obj, 0x12, dir | 0x1C, 2, 0);
    MgPlayerMotionRegisterData(obj, 0x13, dir | 0x1D, 2, 0);
    MgPlayerMotionRegisterData(obj, 0x15, dir | 0x62, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x20, dir | 0x67, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x21, dir | 0x68, 2, 0);
    MgPlayerMotionRegisterData(obj, 0x22, dir | 0x69, 2, 0);
    obj->trans.x = startX[playerNo];
    obj->trans.y = 0.0f;
    obj->trans.z = startZ[playerNo];
    work->radius = 50.0f;
    work->velY = 1000.0f;
    work->stateFlags = 0;
    work->unk_B1 = -1;
    work->hitFunc = (s32) hammerDrop_ItemHit;
    work->angle = startAngle[playerNo];
    MgPlayerPunchReachSet((s32) obj, 25.0f);
    ((s32 *) player)[9] = playerNo;
    player->unk_40 = 1000.0f;
    player->unk_0C = 0;
    player->unk_10 = 0;
    player->unk_14 = 0;
    player->targetNo = -1;
    player->stickAngle = 0.0f;
    player->turnTimer = 0x1E;
    player->aimTime = 1;
    player->isScreamed = 0;
    if (!(GwPlayer[playerNo].flags & 1)) {
        player->level = 1;
    } else {
        switch (GwPlayer[playerNo].cpu_difficulty) {
        case 0:
            player->level = 0;
            break;
        case 1:
            player->level = 1;
            break;
        case 2:
            player->level = 2;
            break;
        case 3:
            player->level = 3;
            break;
        }
    }
    hammerDrop_PlayerObjs[playerNo] = obj;
    MgPlayerHitFlagSet((s32) obj, 0, 2);
    MgPlayerObjs[MgPlayerNum++] = obj;
    MgPlayerMotionSet(obj, 0);
    mgPlayStat = 0;
    obj->func_ptr = hammerDrop_PlayerMain;
}

// Runs a player: who falls off is out, and at the end each player lands and shows if there were coins.
void hammerDrop_PlayerMain(omObjData *obj) {
    PlayerWork *work;
    PlayerData *player;
    f32 motionTime;
    s32 *flags;
    s32 flag;

    work = obj->data;
    player = work->player;
    player->prevVelY = work->velY;
    MgPlayerStateGet((s32) obj);
    if ((hammerDrop_FlagCheck(hammerDrop_PlayerFlags[((s32 *) player)[9]], 1) == 0) && (hammerDrop_FlagCheck(hammerDrop_PlayerFlags[((s32 *) player)[9]], 2) == 0)) {
        if (GwPlayer[((s32 *) player)[9]].flags & 1) {
            ContStkX[work->padNo] = 0;
            ContStkY[work->padNo] = 0;
            ContBtn[work->padNo] = 0;
            ContBtnTrg[work->padNo] = 0;
            hammerDrop_ComMain(obj);
        }
        if ((work->velY != 1000.0f) && ((hammerDrop_FlagCheck(hammerDrop_PlayerFlags[((s32 *) player)[9]], 0x400) != 0) || (hammerDrop_FlagCheck(hammerDrop_PlayerFlags[((s32 *) player)[9]], 0x1000) != 0))) {
            hammerDrop_ResultStickSet(obj);
        }
        MgPlayerMain(obj);
        if ((obj->trans.y < -500.0f) && (player->isScreamed == 0)) {
            CharFXPlayPlayer(0x45F, player->playerNo);
            player->isScreamed++;
        }
        if (obj->trans.y < -2000.0f) {
            hammerDrop_FlagSet((ItemData *) &hammerDrop_PlayerFlags[((s32 *) player)[9]], 1, 1);
            hammerDrop_PlayersLeft--;
            PlaySound(0x294);
            if ((hammerDrop_IsIsland != 0) && (((s32 *) player)[9] == 0) && (hammerDrop_Phase == 2)) {
                hammerDrop_Phase = 3;
            }
        }
        if (work->velY == 1000.0f) {
            if (hammerDrop_FlagCheck(hammerDrop_PlayerFlags[((s32 *) player)[9]], 0x200) != 0) {
                work->angle = 0.0f;
                motionTime = Hu3DMotionTimeGet(obj->model[0]);
                if (Hu3DModelMotionMaxTimeGet(obj->model[0]) <= motionTime) {
                    hammerDrop_FlagSet((ItemData *) &hammerDrop_PlayerFlags[((s32 *) player)[9]], 0x200, 0);
                    flags = &hammerDrop_PlayerFlags[((s32 *) player)[9]];
                    flag = 2;
                    hammerDrop_FlagSet((ItemData *) flags, flag, 1);
                }
            } else if (hammerDrop_FlagCheck(hammerDrop_PlayerFlags[((s32 *) player)[9]], 0x400) != 0) {
                work->speed = MgSpeedStop;
                if (GwPlayer[((s32 *) player)[9]].coins_mg != 0) {
                    MgPlayerMotionForce((s32) obj, 0xD);
                } else {
                    MgPlayerMotionForce((s32) obj, 0xE);
                }
                hammerDrop_FlagSet((ItemData *) &hammerDrop_PlayerFlags[((s32 *) player)[9]], 0x400, 0);
                flags = &hammerDrop_PlayerFlags[((s32 *) player)[9]];
                flag = 0x200;
                hammerDrop_FlagSet((ItemData *) flags, flag, 1);
            }
        }
        if (mgPlayStat == 2) {
            work->stateFlags |= 0x200;
        }
    }
}

// Steers a player in circles who is still in the air at the end.
void hammerDrop_ResultStickSet(omObjData *obj) {
    PlayerWork *work;
    PlayerData *player;
    f32 angle;
    f32 power;
    f32 newAngle;

    work = obj->data;
    player = work->player;
    power = 60.0f;
    ContStkX[work->padNo] = sindf(player->stickAngle) * power;
    ContStkY[work->padNo] = cosdf(player->stickAngle) * -power;
    player->turnTimer--;
    if (player->turnTimer == 0) {
        angle = player->stickAngle + 30.0f;
        if (angle >= 360.0f) {
            newAngle = angle - 360.0f;
        } else {
            newAngle = player->stickAngle + 30.0f;
            if (newAngle < 0.0f) {
                newAngle += 360.0f;
            }
        }
        player->stickAngle = newAngle;
        player->turnTimer = 0x1E;
    }
}

// Makes the first player.
void hammerDrop_Player1Init(omObjData* obj) {
    hammerDrop_PlayerInit(obj, 0);
}

// Makes the second player.
void hammerDrop_Player2Init(omObjData* obj) {
    hammerDrop_PlayerInit(obj, 1);
}

// Makes the third player.
void hammerDrop_Player3Init(omObjData* obj) {
    hammerDrop_PlayerInit(obj, 2);
}

// Makes the fourth player.
void hammerDrop_Player4Init(omObjData* obj) {
    hammerDrop_PlayerInit(obj, 3);
}

// Computer: chooses an item to run to. Strong players see it higher in the air and avoid the hammers more often.
void hammerDrop_ComTargetSet(omObjData *obj) {
    f32 heightMax[4] = { 500.0f, 650.0f, 700.0f, 1200.0f };
    PlayerData *player;
    ItemData *item;
    omObjData *itemObj;
    f32 dist;
    s32 targetNo;
    s32 i;
    s32 isSearching;
    s32 itemNum;
    s32 isUsed;

    player = ((PlayerWork *) obj->data)->player;
    itemNum = 0;
    isSearching = 0;
    targetNo = -1;
    switch (mgPlayStat) {
        case 1:
            // isSearching is always 0 here, so this never runs. Both arms end the same, but the registers differ without the if.
            if (isSearching) {
                if (player->targetNo == -1) {
                    dist = 0.0f;
                    isSearching = 1;
                } else {
                    dist = sqrtf((MgObjs[player->targetNo]->trans.x * MgObjs[player->targetNo]->trans.x) + (MgObjs[player->targetNo]->trans.z * MgObjs[player->targetNo]->trans.z));
                    if (dist >= 400.0f) {
                        isSearching = 1;
                    } else {
                        item = ((void **) MgObjs[player->targetNo]->data)[0x1A];
                        if (hammerDrop_FlagCheck(item->flags, 1) == 0) {
                            isSearching = 1;
                        }
                    }
                }
            } else {
                if (player->targetNo == -1) {
                    dist = 0.0f;
                    isSearching = 1;
                } else {
                    dist = sqrtf((MgObjs[player->targetNo]->trans.x * MgObjs[player->targetNo]->trans.x) + (MgObjs[player->targetNo]->trans.z * MgObjs[player->targetNo]->trans.z));
                    if (dist >= 400.0f) {
                        isSearching = 1;
                    } else {
                        item = ((void **) MgObjs[player->targetNo]->data)[0x1A];
                        if (hammerDrop_FlagCheck(item->flags, 1) == 0) {
                            isSearching = 1;
                        }
                    }
                }
            }
            if (isSearching != 1) {
                return;
            }
            for (i = 0; i < 6; i++) {
                item = ((void **) MgObjs[i]->data)[0x1A];
                isUsed = hammerDrop_FlagCheck(item->flags, 1);
                if (dist < 400.0f) {
                    itemNum += isUsed;
                }
            }
            if (itemNum == 0) {
                targetNo = -1;
            } else {
                targetNo = rand8() % 6;
                itemObj = MgObjs[targetNo];
                item = ((void **) itemObj->data)[0x1A];
                if (itemObj->trans.y > heightMax[player->level]) {
                    targetNo = -1;
                }
                if (((s32 *) item)[0xE] == 2) {
                    if ((rand8() & 3) < player->level + 1) {
                        targetNo = -1;
                    }
                }
                if (targetNo == -1 || hammerDrop_FlagCheck(item->flags, 1) == 0) {
                    targetNo = -1;
                } else {
                    if (sqrtf((MgObjs[targetNo]->trans.x * MgObjs[targetNo]->trans.x) + (MgObjs[targetNo]->trans.z * MgObjs[targetNo]->trans.z)) >= 400.0f) {
                        targetNo = -1;
                    }
                }
            }
            break;
    }
    player->targetNo = targetNo;
}

// Computer: runs to an item, jumps at times, and stomps on a player below.
void hammerDrop_ComMain(omObjData *obj) {
    Vec pos;
    Vec target;
    Vec3f polar;
    PlayerWork *work;
    PlayerData *player;
    f32 dz;
    f32 dx;
    s16 offsetX;
    s16 offsetZ;
    s32 nearestNo;

    work = obj->data;
    player = work->player;
    hammerDrop_ComTargetSet(obj);
    if (player->targetNo != -1) {
        pos.x = obj->trans.x;
        pos.y = obj->trans.y;
        pos.z = obj->trans.z;
        offsetX = (((rand8()) % (player->level + 1)) * 0x1E) - ((player->level + 1) * 0xF);
        offsetZ = (((rand8()) % (player->level + 1)) * 0x1E) - ((player->level + 1) * 0xF);
        dx = offsetX;
        dz = offsetZ;
        target.x = dx + MgObjs[player->targetNo]->trans.x;
        target.y = pos.y;
        target.z = dz + MgObjs[player->targetNo]->trans.z;
        hammerDrop_VecPolarGet(&pos, &target, &polar);
        if ((MgObjs[player->targetNo]->trans.y < 600.0f) || (polar.x >= 150.0f) || (rand8() & 0xF)) {
            if (work->velY == 1000.0f) {
                player->aimTime--;
                if (player->aimTime != 0) {
                    polar.z = player->stickAngle;
                } else {
                    player->aimTime = hammerDrop_ComAimTime[player->level];
                }
                work->angle = polar.z;
                hammerDrop_ComStickSet(obj);
                player->stickAngle = polar.z;
            }
        } else {
            hammerDrop_ComJump(obj);
        }
        if (work->velY != 1000.0f) {
            nearestNo = hammerDrop_NearestPlayerGet(obj, 100.0f);
            if ((nearestNo != -1) && (hammerDrop_PlayerObjs[nearestNo]->trans.y < obj->trans.y) && !(rand8() & 0x7F)) {
                hammerDrop_ComHipDrop(obj);
            }
        }
    }
}

// Computer: pushes the stick into the direction of the player.
void hammerDrop_ComStickSet(omObjData *obj) {
    f32 angle;
    f32 power;
    unkGlobalStruct_00* work = obj->data;
    unk_Struct01* player = work->unk_E4;
    angle = work->unk_3C;
    (void) player->unk_50;
    if (player->unk_50 && work->unk_E4) {}
    rand8();
    power = 70.0f;
    ContStkX[work->unk_56] = sindf(angle) * power;
    ContStkY[work->unk_56] = cosdf(angle) * -power;
}

// Computer: presses A.
void hammerDrop_ComJump(omObjData* obj) {
    unkGlobalStruct_00* work;
    s32 button = 0x8000;

    work = obj->data;
    ContBtnTrg[work->unk_56] |= button;
    ContBtn[work->unk_56] |= button;
}

// Computer: presses Z.
void hammerDrop_ComHipDrop(omObjData* obj) {
    unkGlobalStruct_00* work;

    work = obj->data;
    ContBtnTrg[work->unk_56] |= 0x2000;
    ContBtn[work->unk_56] |= 0x2000;
}

// Returns the nearest other player within a distance, or -1.
s32 hammerDrop_NearestPlayerGet(omObjData* obj, f32 maxDist) {
    omObjData* other;
    f32 dz2, dist, dx2, minDist;
    s32 isInside, isNearer;
    s32 i;
    unk_Struct01* player;

    hammerDrop_NearestNo = -1;
    minDist = 50000.0f;
    player = ((unkGlobalStruct_00*) obj->data)->unk_E4;

    for (i = 0; i < 4; i++) {
         if (i != player->unk_24) {
            other = hammerDrop_PlayerObjs[i];
            dx2 = (obj->trans.x - other->trans.x) * (obj->trans.x - other->trans.x);
            dz2 = (obj->trans.z - other->trans.z) * (obj->trans.z - other->trans.z);
            dist = sqrtf(dx2  + dz2);

            if (!(dist < maxDist)) {
                isInside = 0;
            } else {
                isInside = 1;
            }

            if (!(dist < minDist)) {
                isNearer = 0;
            } else {
                isNearer = 1;
            }

            if (isInside & isNearer) {
                minDist = dist;
                hammerDrop_NearestNo = i;
            }
        }
    }
    return hammerDrop_NearestNo;
}

// Adds the object of the rules.
void hammerDrop_GameCreate(void) {
    omAddObj(0, 0, 0, -1, hammerDrop_GameMain);
    hammerDrop_Phase = 0;
}

void hammerDrop_WaitStart(void);

// The rules: start, 30 seconds of play, end and result.
void hammerDrop_GameMain(void) {
    switch (hammerDrop_Phase) {
        case 0:
            hammerDrop_WaitStart();
            mgPlayStat = 0;
            break;
        case 1:
            hammerDrop_StartMesCreate();
            break;
        case 2:
            hammerDrop_TimerMain();
            break;
        case 3:
            hammerDrop_EndStart();
            break;
        case 4:
            hammerDrop_ResultStart();
            break;
        case 5:
            break;
    }
}

// Shows the clock.
void hammerDrop_TimerInit(void) {
    hammerDrop_TimeLeft = 0x1E;
    hammerDrop_SecondTimer = 0x1E;
    GMesCreate(8, 0x1E, 0xA0, 0x20);
}

// Counts the time down and looks if the game is over.
void hammerDrop_TimerMain(void) {
    hammerDrop_SecondTimer--;
    if (*(u16 *) &hammerDrop_SecondTimer == 0) {
        hammerDrop_SecondTimer = 0x1E;
        hammerDrop_TimeLeft = *(u16 *) &hammerDrop_TimeLeft - 1;
    }
    if ((*(u16 *) &hammerDrop_TimeLeft == 0) && (hammerDrop_Phase == 2)) {
        if (hammerDrop_PlayersLeft != 0) {
            GMesTimerEnd();
            hammerDrop_Phase = 3;
        }
    }
    if (hammerDrop_PlayersLeft == 0) {
        if (hammerDrop_Phase == 2) {
            hammerDrop_Phase = 4;
        }
    }
    GMesTimerValueSet(hammerDrop_TimeLeft);
}

// Begins the wait before the start.
void hammerDrop_WaitStart(void) {
    omObjData *obj;
    s32 *timer;

    obj = omAddObj(0x10, 0, 0, -1, &hammerDrop_WaitMain);
    timer = HuMemAllocTag(4, 0x7918);
    obj->data = timer;
    *timer = 0x3C;
    hammerDrop_Phase = -1;
}

// Waits before the start.
void hammerDrop_WaitMain(WaitObj *obj) {
    s32 *timer;
    s32 time;

    timer = obj->timer;
    time = *timer - 1;
    *timer = time;
    if (time == 0) {
        hammerDrop_Phase = 1;
        omDelObj(obj);
    }
}

// Shows the start message.
void hammerDrop_StartMesCreate(void) {
    omObjData *obj;
    s32 *timer;

    GMesCreate(0);
    obj = omAddObj(0x10, 0, 0, -1, hammerDrop_StartMesMain);
    timer = HuMemAllocTag(4, 0x7918);
    obj->data = timer;
    *timer = 0x1E;
    hammerDrop_Phase = -1;
}

// Waits for the start message and starts the play.
void hammerDrop_StartMesMain(StartMesObj *obj) {
    s32 *timer;
    s32 time;

    timer = obj->timer;
    if ((GMesStatAllGet() == 0) || (GMesStatAllGet() & 2)) {
        time = *timer - 1;
        *timer = time;
        if (time == 0) {
            hammerDrop_TimerInit();
            hammerDrop_Phase = 2;
            mgPlayStat = 1;
            omDelObj(obj);
        }
    }
}

// Ends the play when the time is over.
void hammerDrop_EndStart(void) {
    omObjData *obj;
    s32 *timer;

    GMesCreate(2);
    HuAudSeqFadeOut(0x28);
    obj = omAddObj(0x10, 0, 0, -1, hammerDrop_EndMain);
    timer = HuMemAllocTag(4, 0x7918);
    obj->data = timer;
    *timer = 0x1E;
    mgPlayStat = 2;
    hammerDrop_Phase = -1;
    ((f32 *) ((void **) hammerDrop_BroObj->data)[0x1A])[0xC] = -15.0f;
    HuAudSeqFadeOut(0x28);
    hammerDrop_IsTimeOver++;
}

// Waits until each player on the stage has shown the last motion.
void hammerDrop_EndMain(omObjData *obj) {
    ItemData *flags;
    s32 *timer;
    s32 i;
    s32 doneNum;

    timer = obj->data;
    if (*timer > 0) {
        if ((--*timer == 0) && (hammerDrop_IsIsland == 0)) {
            PlayMusic(0x36);
        }
    }
    if ((GMesStatAllGet() == 0) || (GMesStatAllGet() & 2)) {
        doneNum = 0;
        if (hammerDrop_IsIsland != 0) {
            if (GMesWait() == 0) {
                InitFadeOut(0, 0x14);
                *timer = 2;
                obj->func_ptr = hammerDrop_FadeOutMain;
            }
        } else {
            for (i = 0; i < 4; i++) {
                doneNum += hammerDrop_FlagCheck(hammerDrop_PlayerFlags[i], 2);
            }
            if (doneNum != hammerDrop_PlayersLeft) {
                for (i = 0; i < 4; i++) {
                    flags = (ItemData *) &hammerDrop_PlayerFlags[i];
                    if ((hammerDrop_FlagCheck(flags->bits, 1) == 0) && (hammerDrop_FlagCheck(flags->bits, 0x400) == 0) && (hammerDrop_FlagCheck(flags->bits, 0x200) == 0)) {
                        hammerDrop_FlagSet(flags, 0x400, 1);
                    }
                }
                return;
            }
            hammerDrop_Phase = 4;
            *timer = 0;
            omDelObj(obj);
        }
    }
}

// Begins the result.
void hammerDrop_ResultStart(void) {
    s32 *timer;

    timer = omAddObj(0x10, 0, 0, -1, hammerDrop_ResultMain)->data = HuMemAllocTag(4, 0x7918);
    if ((hammerDrop_PlayersLeft == 0) && (hammerDrop_IsTimeOver == 0)) {
        *timer = 0x3C;
        GMesCreate(0xE);
        HuAudSeqFadeOut(0x28);
    } else {
        if (hammerDrop_LostNum == 0) {
            *timer = 0x54;
        } else {
            *timer = 0x69;
        }
    }
    hammerDrop_Phase = -1;
}

// Plays the music for the result, then fades out.
void hammerDrop_ResultMain(omObjData *obj) {
    s16 i;
    s32 *timer;
    s16 coins;

    timer = obj->data;
    if (*timer > 0) {
        if (--*timer == 0) {
            if (hammerDrop_PlayersLeft == 0) {
                coins = 0;
                for (i = 0; i < 4; i++) {
                    coins += GwPlayer[i].coins_mg;
                }
                if (coins != 0) {
                    PlayMusic(0x35);
                } else {
                    PlayMusic(0x34);
                }
            } else {
                InitFadeOut(0, 0x14);
                *timer = 2;
                obj->func_ptr = hammerDrop_FadeOutMain;
            }
        }
    }
    if (GMesWait() == 0) {
        InitFadeOut(0, 0x14);
        *timer = 2;
        obj->func_ptr = hammerDrop_FadeOutMain;
    }
}

// Leaves the minigame after the fade.
void hammerDrop_FadeOutMain(omObjData *obj) {
    s32 *timer;
    s32 time;

    timer = obj->data;
    time = *timer;
    if (time > 0) {
        *timer = time - 1;
    }
    if ((*timer == 0) && (WipeStatGet() == 0)) {
        HuAudSeqFadeOut(0x28);
        omDelObj(obj);
        omOvlReturnEx(1);
    }
}

typedef struct BroInitWork {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ s32 speed;
    /* 0x44 */ char unk_44[0x4];
    /* 0x48 */ f32 radius;
    /* 0x4C */ f32 airSpeedScale;
    /* 0x50 */ char unk_50[0x8];
    /* 0x58 */ f32 unk_58;
} BroInitWork;

// BroData as BroInit uses it.
typedef struct BroInitData {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ f32 targetRotY;
    /* 0x08 */ f32 rotStep;
    /* 0x0C */ s32 dist;
    /* 0x10 */ f32 distStep;
    /* 0x14 */ f32 targetDist;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 angleStep;
    /* 0x20 */ f32 targetAngle;
    /* 0x24 */ s32 angle;
    /* 0x28 */ f32 angleLeft;
    /* 0x2C */ char unk_2C[0x4];
    /* 0x30 */ f32 velY;
} BroInitData;

// Loads the Hammer Bro, the cloud and the shadow.
void hammerDrop_BroInit(void) {
    f32 rotY;
    f32 angle;
    f32 random;
    f32 targetRotY;
    f32 targetAngle;
    omObjData *obj;
    BroInitData *bro;
    BroInitWork *work;

    obj = omAddObj(5, 3, 3, -1, hammerDrop_BroMain);
    hammerDrop_BroObj = obj;
    obj->data = HuMemAllocTag(0x6C, 0x7918);
    obj->model[0] = LoadFormFile(0x2E0002, 0x699);
    obj->model[1] = LoadFormFile(0x2E0000, 0x699);
    obj->model[2] = LoadFormFile(6, 0x699);
    obj->trans.x = 0.0f;
    obj->trans.y = 2330.0f;
    obj->trans.z = 0.0f;
    obj->rot.x = 0.0f;
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    obj->scale.x = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.z = 1.0f;
    work = obj->data;
    ((void **) work)[0x1A] = HuMemAllocTag(0x34, 0x7918);
    work->radius = 40.0f;
    work->height = 40.0f;
    work->velY = 1000.0f;
    work->angle = 180.0f;
    work->unk_58 = 0.8f;
    work->airSpeedScale = 0.5f;
    work->speed = 0;
    bro = ((void **) work)[0x1A];
    bro->rotStep = 12.0f;
    rotY = obj->rot.y + 180.0f;
    if (rotY >= 360.0f) {
        targetRotY = rotY - 360.0f;
    } else {
        targetRotY = obj->rot.y + 180.0f;
        if (targetRotY < 0.0f) {
            targetRotY += 360.0f;
        }
    }
    bro->targetRotY = targetRotY;
    bro->dist = 0;
    bro->distStep = 1.0f;
    random = (((rand8()) * 2) % 350);
    bro->targetDist = random;
    bro->unk_18 = 0;
    bro->angleStep = 5.0f;
    random = (((rand8()) * 2) % 360);
    angle = random + obj->rot.y;
    if (angle >= 360.0f) {
        targetAngle = angle - 360.0f;
    } else {
        targetAngle = random + obj->rot.y;
        if (targetAngle < 0.0f) {
            targetAngle += 360.0f;
        }
    }
    bro->targetAngle = targetAngle;
    bro->angleLeft = targetAngle + 180.0f;
    bro->angle = 0;
    omSetTra(obj, obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x - 50.0f, obj->trans.y + 50.0f, obj->trans.z + 100.0f);
    Hu3DModelScaleSet(obj->model[1], 0.4f, 0.4f, 0.4f);
    MgModelVtxBufCopy(obj->model[2]);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 2.0f, 2.0f);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, 0.0f, obj->trans.z);
    hammerDrop_BroFlags.bits = 0;
    MotionRead(obj, 0, 0x2E0002);
    MotionRead(obj, 1, 0x2E0003);
    MotionRead(obj, 2, 0x2E0004);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    *(s16 *) bro = 0;
    bro->velY = -60.0f;
    hammerDrop_FlagSet((ItemData *) &hammerDrop_PlayerFlags[4], 2, 1);
}

// The Hammer Bro comes down, flies around the stage, turns and throws, and flies away at the end.
void hammerDrop_BroMain(omObjData *obj) {
    BroData *bro;
    f32 rotY;
    f32 halfTurn;
    f32 angle;
    f32 nextAngle;
    f32 motionTime;
    f32 newRotY;
    f32 newTarget;
    f32 newAngle;
    u8 random;

    bro = ((BroWork *) obj->data)->bro;
    if (hammerDrop_FlagCheck(hammerDrop_BroFlags.bits, 2) != 0) {
        obj->trans.y += bro->velY;
        bro->velY += 1.0f;
        omSetTra(obj, obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x - 50.0f, obj->trans.y + 50.0f, obj->trans.z + 100.0f);
        Hu3DModelPosSet(obj->model[2], obj->trans.x, 0.0f, obj->trans.z);
        if (bro->velY == 0.0f) {
            hammerDrop_FlagSet((ItemData *) &hammerDrop_PlayerFlags[4], 2, 0);
            PlayMusic(0x1D);
        }
    } else if (hammerDrop_FlagCheck(hammerDrop_BroFlags.bits, 4) != 0) {
        obj->trans.y += bro->velY;
        bro->velY += 1.0f;
        omSetTra(obj, obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x - 50.0f, obj->trans.y + 50.0f, obj->trans.z + 100.0f);
        Hu3DModelPosSet(obj->model[2], obj->trans.x, 0.0f, obj->trans.z);
        if (bro->velY == 70.0f) {
            hammerDrop_FlagSet((ItemData *) &hammerDrop_PlayerFlags[4], 4, 0);
            omDelObj(obj);
            return;
        }
    } else {
        if (mgPlayStat == 1) {
            rotY = obj->rot.y + bro->rotStep;
            if (rotY >= 360.0f) {
                newRotY = rotY - 360.0f;
            } else {
                newRotY = obj->rot.y + bro->rotStep;
                if (newRotY < 0.0f) {
                    newRotY += 360.0f;
                }
            }
            obj->rot.y = newRotY;
            if (newRotY == bro->targetRotY) {
                halfTurn = newRotY + 180.0f;
                if (halfTurn >= 360.0f) {
                    newTarget = halfTurn - 360.0f;
                } else {
                    newTarget = obj->rot.y + 180.0f;
                    if (newTarget < 0.0f) {
                        newTarget += 360.0f;
                    }
                }
                bro->targetRotY = newTarget;
                bro->rotStep = 12.0f;
                if (rand8() & 1) {
                    bro->rotStep = -12.0f;
                }
            }
        }
        angle = bro->angle + bro->angleStep;
        if (angle >= 360.0f) {
            newAngle = angle - 360.0f;
        } else {
            newAngle = bro->angle + bro->angleStep;
            if (newAngle < 0.0f) {
                newAngle += 360.0f;
            }
        }
        bro->angle = newAngle;
        bro->angleLeft -= abs(bro->angleStep);
        if (bro->angleLeft <= 0.0f) {
            random = (((rand8()) % 72) * 5);
            nextAngle = random;
            if (nextAngle >= 360.0f) {
                bro->targetAngle = nextAngle - 360.0f;
            } else {
                bro->targetAngle = random;
                if (bro->targetAngle < 0.0f) {
                    bro->targetAngle += 360.0f;
                }
            }
            bro->angleLeft = bro->targetAngle + 180.0f;
            bro->angleStep = 5.0f;
            if (bro->angle > bro->targetAngle) {
                bro->angleStep = -5.0f;
            }
        }
        bro->dist += bro->distStep;
        if (((bro->distStep > 0.0f) && (bro->targetDist <= bro->dist)) || ((bro->distStep < 0.0f) && (bro->dist <= bro->targetDist))) {
            random = ((rand8()) * 2) % 350;
            bro->targetDist = random;
            if (bro->dist <= bro->targetDist) {
                bro->distStep = 1.0f;
            } else {
                bro->distStep = -1.0f;
            }
        }
        obj->trans.x = sindf(bro->angle) * bro->dist;
        obj->trans.z = cosdf(bro->angle) * bro->dist;
        omSetTra(obj, obj->trans.x, obj->trans.y, obj->trans.z);
        omSetRot(obj, 0.0f, obj->rot.y, 0.0f);
        Hu3DModelPosSet(obj->model[1], obj->trans.x - 50.0f, obj->trans.y + 50.0f, obj->trans.z + 100.0f);
        Hu3DModelPosSet(obj->model[2], obj->trans.x, 0.0f, obj->trans.z);
        if (mgPlayStat == 1) {
            hammerDrop_FlagSet((ItemData *) &hammerDrop_PlayerFlags[4], 1, 1);
        }
        if (hammerDrop_FlagCheck(hammerDrop_BroFlags.bits, 1) != 0) {
            if (bro->isThrowing == 0) {
                Hu3DMotionCopy(obj->model[0], obj->motion[2]);
                bro->isThrowing = 2;
                hammerDrop_ItemThrow();
            } else if ((Hu3DMotionTimeGet(obj->model[0]) == 40.0f) || (Hu3DMotionTimeGet(obj->model[0]) == 41.0f)) {
                hammerDrop_FlagSet(((s32 *) MgObjs[bro->itemNo]->data)[0x1A] + 0x44, 2, 0);
                PlaySound(0x295);
            } else {
                motionTime = Hu3DMotionTimeGet(obj->model[0]);
                if (Hu3DModelMotionMaxTimeGet(obj->model[0]) <= motionTime) {
                    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
                    Hu3DMotionAttrChange(obj->model[0], 2, 2);
                    hammerDrop_FlagSet((ItemData *) &hammerDrop_PlayerFlags[4], 1, 0);
                    bro->isThrowing = 0;
                    if (mgPlayStat == 2) {
                        hammerDrop_FlagSet((ItemData *) &hammerDrop_PlayerFlags[4], 4, 1);
                    }
                }
            }
        }
    }
    if (obj->trans.y < 2330.0f) {
        Hu3DModelScaleSet(obj->model[2], (2330.0f - obj->trans.y) / 915.0f, (2330.0f - obj->trans.y) / 915.0f, (2330.0f - obj->trans.y) / 915.0f);
    } else {
        Hu3DModelScaleSet(obj->model[2], 0.0f, 0.0f, 0.0f);
    }
}

// Chooses an item that is free: a coin in 21 of 40 cases, a coin bag in 9 and a hammer in 10.
void hammerDrop_ItemThrow(void) {
    omObjData *obj;
    s32 random;
    s32 tries;
    s32 type;

    tries = 0;
    while (1) {
        random = (rand8()) % 40;
        if (random < 0x15) {
            type = 0;
        } else {
            if (random < 0x1E) {
                type = 1;
            } else {
                type = 2;
            }
        }
        obj = MgObjs[type];
        if (hammerDrop_FlagCheck(((s32 *) ((void **) obj->data)[0x1A])[0x11], 1) == 0) {
            break;
        }
        obj = (&MgObjs[3])[type];
        if (hammerDrop_FlagCheck(((s32 *) ((void **) obj->data)[0x1A])[0x11], 1) == 0) {
            break;
        }
        if (++tries > 0xFFFE) {
            osSyncPrintf((s8 *) "No Item Process.");
            while (1) {
            }
        }
    }
    hammerDrop_ItemStart(obj);
}

typedef struct ItemInitWork {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ u8 sprite;
    /* 0x25 */ char unk_25[0xF];
    /* 0x34 */ f32 height;
    /* 0x38 */ char unk_38[0x10];
    /* 0x48 */ f32 radius;
    /* 0x4C */ char unk_4C[0x4];
    /* 0x50 */ s16 stateFlags;
    /* 0x52 */ u8 type;
    /* 0x53 */ char unk_53[0x1];
    /* 0x54 */ s8 isActive;
} ItemInitWork;

typedef struct ItemInitData {
    /* 0x00 */ char unk_00[0x38];
    /* 0x38 */ s32 type;
    /* 0x3C */ f32 floorY;
    /* 0x40 */ char unk_40[0x4];
    /* 0x44 */ s32 flags;
    /* 0x48 */ char unk_48[0x4];
    /* 0x4C */ s32 no;
} ItemInitData;

// Loads the six items: two coins, two coin bags and two hammers.
void hammerDrop_ItemInit(void) {
    s32 files[3] = { 33, 55, 0x2E0001 };
    s16 types[3] = { 3, 4, 7 };
    omObjData *obj;
    s32 type;
    s32 i;
    u16 no;
    u16 modelId;
    ItemInitWork *work;
    ItemInitData *item;

    modelId = 0;
    MgObjNum = 0;
    for (i = 0; i < 6; i++) {
        obj = omAddObj(0xC, 4, 0, -1, hammerDrop_ItemMain);
        work = obj->data = HuMemAllocTag(0x6C, 0x7918);
        item = ((void **) work)[0x1A] = HuMemAllocTag(0x54, 0x7918);
        no = MgObjNum;
        MgObjNum = no + 1;
        MgObjs[no] = obj;
        type = i % 3;
        if (type < 2) {
            MgObjSpriteModelSet((s32) obj, files[type], 0xA89, 8);
            MgObjSpriteModelAdd(obj, 3, 0x2A, 0x68D, 8);
            HmfSprAlphaSet(work->sprite, 0xF0);
            HmfSprColorSet(work->sprite, 0xFF, 0xFF, 0xBE);
        } else {
            obj->model[0] = LoadFormFile(files[type], 0x69D);
        }
        if (i == 0) {
            obj->model[1] = LoadFormFile(6, 0x69D);
            modelId = obj->model[1];
        } else {
            obj->model[1] = Hu3DModelLink(modelId);
        }
        MgModelVtxBufCopy(obj->model[1]);
        omSetTra(obj, 1000.0f, 5000.0f, 0.0f);
        work->radius = 30.0f;
        work->height = 30.0f;
        work->type = types[type];
        work->stateFlags = 0;
        work->isActive = 1;
        if (type < 2) {
            omSetSca(obj, 3.0f, 3.0f, 3.0f);
            ((s32 *) item)[0xF] = 0;
        } else {
            omSetSca(obj, 1.0f, 1.0f, 1.0f);
            item->floorY = work->radius;
        }
        item->type = type;
        item->flags = 0;
        item->no = i;
    }
}

// Puts an item into the hand of the Hammer Bro.
void hammerDrop_ItemStart(omObjData *obj) {
    s16 types[3] = { 3, 6, 7 };
    ItemWork *work;
    ItemData *item;
    s32 *flags;

    work = obj->data;
    item = work->item;
    omSetTra(obj, hammerDrop_BroObj->trans.x, hammerDrop_BroObj->trans.y, hammerDrop_BroObj->trans.z);
    obj->trans.x = hammerDrop_BroObj->trans.x;
    obj->trans.y = hammerDrop_BroObj->trans.y;
    obj->trans.z = hammerDrop_BroObj->trans.z;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    work->angle = hammerDrop_BroObj->rot.y;
    work->speed = 5.0f;
    work->radius = 30.0f;
    work->height = 30.0f;
    work->type = *(u8 *) ((s32) types + (item->type * 2) + 1);
    item->gravity = 4.9f;
    item->bounceSpeed = 50.0f;
    item->velY = 50.0f;
    item->bounceNum = 0;
    item->shakeTimer = 0;
    if (item->type < 2) {
        work->isActive = 1;
    }
    Hu3DModelAttrChange(obj->model[0], 4, 0);
    flags = &item->flags;
    hammerDrop_FlagSet((ItemData *) flags, 1, 1);
    hammerDrop_FlagSet((ItemData *) flags, 2, 1);
    work = hammerDrop_BroObj->data;
    ((s32 *) work->item)[0xB] = item->no;
}

// An item flies, bounces on the stage and falls into the water.
void hammerDrop_ItemMain(omObjData *obj) {
    ItemMoveData *item;
    ItemMoveWork *work;
    f32 rotX;
    f32 x;
    f32 newRotX;

    work = obj->data;
    item = work->item;
    if (hammerDrop_FlagCheck(item->flags, 1) != 0) {
        omSetTra(obj, obj->trans.x, obj->trans.y, obj->trans.z);
        omSetRot(obj, obj->rot.x, obj->rot.y, obj->rot.z);
        if (hammerDrop_FlagCheck(item->flags, 2) != 0) {
            obj->trans.x = hammerDrop_BroObj->trans.x + (sindf(hammerDrop_BroObj->rot.y - 45.0f) * 100.0f);
            obj->trans.y = hammerDrop_BroObj->trans.y + 50.0f + (sindf(item->shakeTimer * 4.0f) * 100.0f);
            obj->trans.z = hammerDrop_BroObj->trans.z + (cosdf(hammerDrop_BroObj->rot.y - 30.0f) * 100.0f);
            Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
            item->shakeTimer++;
            return;
        }
        if (item->type == 2) {
            rotX = obj->rot.x + 30.0f;
            if (rotX >= 360.0f) {
                newRotX = rotX - 360.0f;
            } else {
                newRotX = obj->rot.x + 30.0f;
                if (newRotX < 0.0f) {
                    newRotX += 360.0f;
                }
            }
            obj->rot.x = newRotX;
            obj->rot.y = work->angle;
        }
        item->unk_40 = 0;
        obj->trans.x += sindf(work->angle) * work->speed;
        item->velY -= item->gravity;
        obj->trans.y += item->velY;
        x = obj->trans.x;
        if (sqrtf((x * x) + (obj->trans.z * obj->trans.z)) < 450.0f) {
            if (obj->trans.y < item->floorY) {
                obj->trans.y = item->floorY;
                if (item->bounceNum < 3) {
                    switch (item->type) {
                    case 0:
                        PlaySound(0x108);
                        break;
                    case 1:
                        PlaySound(0x10A);
                        break;
                    }
                }
                if (item->type != 2) {
                    item->bounceSpeed *= 0.9f;
                }
                if (item->bounceSpeed < 0.1f) {
                    item->bounceSpeed = 0.0f;
                }
                item->velY = item->bounceSpeed;
                item->bounceNum++;
                if (item->type != 2) {
                    if (item->bounceNum == 2) {
                        item->bounceSpeed = 0.0f;
                    }
                } else {
                    work->speed = 10.0f;
                }
            }
            Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
        } else if (obj->trans.y < 0.0f) {
            Hu3DModelAttrChange(obj->model[1], 4, 4);
        }
        obj->trans.z += cosdf(work->angle) * work->speed;
        if ((obj->trans.y <= -1600.0f) || (work->isActive == 0)) {
            hammerDrop_FlagSet((ItemData *) &item->flags, 1, 0);
        }
        if ((obj->trans.y <= -1600.0f) && (mgPlayStat == 1)) {
            PlaySound(0x293);
            if (item->type != 2) {
                hammerDrop_LostNum++;
            }
        }
    }
}

// A player is hit by a hammer.
s32 hammerDrop_ItemHit(omObjData* obj, omObjData* itemObj) {
    unkGlobalStruct_00* work;
    HammerItem* item;
    unk_Struct01* player;
    f32 dot;
    f32 dz;
    f32 dx;

    hammerDrop_HitResult = 0;
    work = obj->data;
    player = work->unk_E4;
    item = (HammerItem*) ((unkGlobalStruct_00*) itemObj->data)->unk_68; // probably not an unkGlobalStruct_00*

    if (work->unkAE != 0) {
        return 0;
    }

    if (item->type == 2) {
        HuAudFXPlayPlayerChecked(0x296, player->unk_24);

        if (obj->trans.y < itemObj->trans.y - item->floorY) {
            MgPlayerSquashStart(obj, 1);
        }

        if (work->unkAE != 0) {
            mgBlinkHoldCnt++;
            return 1;
        }

        dx = itemObj->trans.x - (obj->trans.x + MgFloorPushX);
        dz = itemObj->trans.z - (obj->trans.z + MgFloorPushZ);

        if (work->unk_50 & 0x200) {
            return 1;
        }

        dot = MgDirDot(sindf(work->unk_3C), cosdf(work->unk_3C), dx, dz);

        if (work->unk_50 & 0x20) {
            MgPlayerThrow(obj, MgSpeedWalk);
        }

        if (dot > 0.0f) {
            MgPlayerMotionSet(obj, 9);
            work->unk_40 = -MgSpeedMax;
        } else {
            MgPlayerMotionSet(obj, 10);
            work->unk_40 = MgSpeedMax;
        }

        work->unk_38 = -MgJumpSpeed * 0.7f;
        work->unkAE = 105;

        MgPlayerEffectPlay(obj, 5, itemObj->trans.x, obj->trans.y, itemObj->trans.z, 0, atan2df(dx, dz) + 180.0f);
        omVibrate(work->unk_58, 2, 2, 20);
    }

    return hammerDrop_HitResult;
}

// Returns 1 if one of the bits is set.
s32 hammerDrop_FlagCheck(s32 flags, s32 mask) {
    return (flags & mask) != 0;
}

// Sets or clears bits.
void hammerDrop_FlagSet(ItemData *flags, s32 mask, s32 isOn) {
    if (isOn != 0) {
        flags->bits |= mask;
    } else {
        flags->bits = ~mask & flags->bits;
    }
}

f32 hammerDrop_Atan(f32 x);

// Distance and angle from one place to another: x of the result is the distance, z the angle.
void hammerDrop_VecPolarGet(Vec *from, Vec *to, Vec *out) {
    Vec diff;
    Vec vec;
    Vec b;
    f32 len;
    f32 yaw;
    f32 pitch;

    vec.x = from->x;
    vec.y = from->y;
    vec.z = from->z;
    b.x = to->x;
    b.y = to->y;
    b.z = to->z;
    diff.x = b.x - vec.x;
    diff.y = b.y - vec.y;
    diff.z = b.z - vec.z;
    len = sqrtf(diff.x * diff.x + diff.z * diff.z);
    if ((len <= 0.002f) & (len >= -0.002f)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(diff.y > 0.0001f) && diff.y < 0.0001f) { pitch = 0.0f; } else { pitch = 180.0f; }
    } else {
        yaw = hammerDrop_Atan(diff.x / diff.z) * 57.29577951308232;
        if (diff.z < 0.0f) {
            yaw -= 180.0f;
        }
        pitch = hammerDrop_Atan(diff.y / len) * 57.29577951308232;
        yaw = yaw >= 360.0f ? yaw - 360.0f : (yaw < 0.0f ? yaw + 360.0f : yaw);
        pitch = (pitch + 90.0f) >= 360.0f ? (pitch + 90.0f) - 360.0f : ((pitch + 90.0f) < 0.0f ? (pitch + 90.0f) + 360.0f : (pitch + 90.0f));
    }
    if ((pitch <= 0.002f) & (pitch >= -0.002f)) {
        pitch = 0.0f;
    }
    len = sqrtf(diff.y * diff.y + len * len);
    out->z = yaw;
    out->x = len;
}

// Arc tangent.
f32 hammerDrop_Atan(f32 x) {
    s32 region;
    s32 n;
    f32 t;

    if (x > 1.0f) {
        region = 1;
        x = 1.0f / x;
    } else if (x < -1.0f) {
        region = -1;
        x = 1.0f / x;
    } else {
        region = 0;
    }
    t = 0.0f;
    for (n = 6; n > 0; n--) {
        t = n * n * x * x / (n * 2 + 1 + t);
    }
    if (region > 0) {
        return 1.5707963267948966 - x / (t + 1.0f);
    }
    if (region < 0) {
        return -1.5707963267948966 - x / (t + 1.0f);
    }
    return x / (t + 1.0f);
}

// Has no code in it.
void hammerDrop_StageMain(void) {
}

typedef struct LocalHmfPalette {
    char name[0x18];
    u8 refCount;
    s16 numColors;
    s16 nameHash;
    void *file;
    u16 *img;
} LocalHmfPalette;
typedef struct LocalHmfTexEntry {
    char name[0x18];
    u8 fmt;
    u8 siz;
    u8 width;
    u8 height;
    s16 unk1C;
    s16 paletteNo;
    u16 nameHash;
    s16 unk22;
    void *img;
    void *file;
    LocalHmfPalette *palette;
} LocalHmfTexEntry;
extern LocalHmfTexEntry *HuTexTbl;
int strcmp(const char *, const char *);
extern LocalHmfTexEntry *hammerDrop_WaterTex1;
extern LocalHmfTexEntry *hammerDrop_WaterTex2;
void hammerDrop_WaterGfxMake(void);
s32 Hu3DDisplayListModelCreate(s32 attr, void *dl, s32 mode);

// Makes the water surface.
void hammerDrop_WaterInit(void) {
    Vtx *verts;
    Vtx *vtx;
    Vtx *src;
    s32 row;
    s32 col;
    u16 i;
    u16 j;
    u16 id;
    f32 angle;
    f32 next;
    f32 below;
    f32 opposite;
    f32 rowAngle;

    for (i = 0; i < Hu3DBufNum; i++) {
        hammerDrop_WaterVtx1[i] = HuMemAllocTag(144 * sizeof(Vtx), 31000);
        hammerDrop_WaterVtx2[i] = HuMemAllocTag(144 * sizeof(Vtx), 31000);
        hammerDrop_WaterGfx[i] = HuMemAllocTag(0x4000, 31000);
    }
    rowAngle = 0.0f;
    for (row = 0; row < 6; row++) {
        angle = rowAngle;
        for (col = 0; col < 6; col++) {
            f32 (*top)[2];
            f32 (*bottom)[2];

            next = angle + 90.0f;
            if (next >= 360.0f) {
                next -= 360.0f;
            }
            below = angle + 90.0f;
            if (below >= 360.0f) {
                below -= 360.0f;
            }
            opposite = angle + 180.0f;
            if (opposite >= 360.0f) {
                opposite -= 360.0f;
            }
            top = hammerDrop_WaterAngles[row * 2];
            top[col][0] = angle;
            top[col][1] = next;
            bottom = hammerDrop_WaterAngles[(row << 1) + 1];
            bottom[col][0] = below;
            bottom[col][1] = opposite;
            angle += 90.0f;
            if (angle >= 360.0f) {
                angle -= 360.0f;
            }
        }
        rowAngle += 90.0f;
        if (rowAngle >= 360.0f) {
            rowAngle -= 360.0f;
        }
    }
    verts = hammerDrop_WaterVtx1[Hu3DBufNo];
    for (row = 0; row < 6; row++) {
        for (col = 0; col < 6; col++) {
            s32 index = col * 2 + row * 2 * 12;
            f32 (*top)[2] = hammerDrop_WaterAngles[row * 2];
            f32 (*bottom)[2];

            vtx = &verts[index];
            vtx->n.ob[0] = col * 800.0f - 2400.0f;
            vtx->n.ob[1] = sindf(top[col][0]) * 40.0f;
            vtx->n.ob[2] = row * 820.0f - 2460.0f + -1600.0f;
            // These two assignments do nothing, but the compiler orders the loop in another way without them.
            j = 0;
            i = 0;
            vtx->n.n[0] = 0;
            vtx->n.n[1] = -128;
            vtx->n.n[2] = 0;
            vtx->n.tc[0] = 0x400;
            vtx->n.tc[1] = 0;
            vtx->n.a = 0x90;
            vtx = &verts[(col * 2 + 1) + row * 2 * 12];
            vtx->n.ob[0] = (col + 1) * 800.0f - 2400.0f;
            vtx->n.ob[1] = sindf(top[col][1]) * 40.0f;
            vtx->n.ob[2] = row * 820.0f - 2460.0f + -1600.0f;
            vtx->n.n[0] = 0;
            vtx->n.n[1] = -128;
            vtx->n.n[2] = 0;
            vtx->n.tc[0] = 0;
            vtx->n.tc[1] = 0;
            vtx->n.a = 0x90;
            vtx = &verts[col * 2 + (row * 2 + 1) * 12];
            vtx->n.ob[0] = col * 800.0f - 2400.0f;
            bottom = hammerDrop_WaterAngles[(row << 1) + 1];
            vtx->n.ob[1] = sindf(bottom[col][0]) * 40.0f;
            vtx->n.ob[2] = (row + 1) * 820.0f - 2460.0f + -1600.0f;
            vtx->n.n[0] = 0;
            vtx->n.n[1] = -128;
            vtx->n.n[2] = 0;
            vtx->n.tc[0] = 0x400;
            vtx->n.tc[1] = 0x400;
            vtx->n.a = 0x90;
            vtx = &verts[(col * 2 + 1) + (row * 2 + 1) * 12];
            vtx->n.ob[0] = (col + 1) * 800.0f - 2400.0f;
            vtx->n.ob[1] = sindf(bottom[col][1]) * 40.0f;
            vtx->n.ob[2] = (row + 1) * 820.0f - 2460.0f + -1600.0f;
            vtx->n.n[0] = 0;
            vtx->n.n[1] = -128;
            vtx->n.n[2] = 0;
            vtx->n.tc[0] = 0;
            vtx->n.tc[1] = 0x400;
            vtx->n.a = 0x90;
        }
    }
    for (i = 0; i < Hu3DBufNum; i++) {
        if (i != Hu3DBufNo) {
            src = verts;
            vtx = hammerDrop_WaterVtx1[i];
            for (j = 0; j < 144; j++) {
                *vtx++ = *src++;
            }
        }
    }
    for (i = 0; i < Hu3DBufNum; i++) {
        src = verts;
        vtx = hammerDrop_WaterVtx2[i];
        for (j = 0; j < 144; j++) {
            *vtx++ = *src++;
        }
    }
    id = HmfStringHash("47mt003_DEF");
    for (i = 0; i < 128; i++) {
        if (HuTexTbl[i].nameHash == id && strcmp(HuTexTbl[i].name, "47mt003_DEF") == 0) {
            break;
        }
    }
    hammerDrop_WaterTex1 = &HuTexTbl[i];
    id = HmfStringHash("47mt002_IA44");
    for (i = 0; i < 128; i++) {
        if (HuTexTbl[i].nameHash == id && strcmp(HuTexTbl[i].name, "47mt002_IA44") == 0) {
            break;
        }
    }
    hammerDrop_WaterTex2 = &HuTexTbl[i];
    hammerDrop_WaterGfxMake();
    hammerDrop_WaterModel = Hu3DDisplayListModelCreate(0x681, hammerDrop_WaterGfx[Hu3DBufNo], 4);
}

// Makes the drawing commands of the water.
void hammerDrop_WaterGfxMake(void) {
    Gfx *gfx;
    s32 i;
    s32 row;
    s32 col;

    for (i = 0; i < Hu3DBufNum; i++) {
        gfx = hammerDrop_WaterGfx[i];
        gDPPipeSync(gfx++);
        gDPSetRenderMode(gfx++, 0x552230, 0);
        gSPClearGeometryMode(gfx++, G_LIGHTING);
        gDPSetTextureFilter(gfx++, G_TF_BILERP);
        gSPTexture(gfx++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
        gDPPipeSync(gfx++);
        gDPSetPrimColor(gfx++, 0, 0, 0xB2, 0xB2, 0xB2, 0xA0);
        gDPSetCombineMode(gfx++, G_CC_MODULATEI_PRIM, G_CC_MODULATEI_PRIM);
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        gDPLoadTLUT_pal16(gfx++, 0, hammerDrop_WaterTex1->palette->img);
        gDPLoadTextureBlock_4b(gfx++, hammerDrop_WaterTex1->img, hammerDrop_WaterTex1->fmt, hammerDrop_WaterTex1->width, hammerDrop_WaterTex1->height, 0,
                               G_TX_WRAP, G_TX_WRAP, hammerDrop_WaterTex1->width <= 2 ? 1 : hammerDrop_WaterTex1->width <= 4 ? 2 : hammerDrop_WaterTex1->width <= 8 ? 3 : hammerDrop_WaterTex1->width <= 16 ? 4 : hammerDrop_WaterTex1->width <= 32 ? 5 : hammerDrop_WaterTex1->width <= 64 ? 6 : hammerDrop_WaterTex1->width <= 128 ? 7 : hammerDrop_WaterTex1->width <= 256 ? 8 : 9, hammerDrop_WaterTex1->height <= 2 ? 1 : hammerDrop_WaterTex1->height <= 4 ? 2 : hammerDrop_WaterTex1->height <= 8 ? 3 : hammerDrop_WaterTex1->height <= 16 ? 4 : hammerDrop_WaterTex1->height <= 32 ? 5 : hammerDrop_WaterTex1->height <= 64 ? 6 : hammerDrop_WaterTex1->height <= 128 ? 7 : hammerDrop_WaterTex1->height <= 256 ? 8 : 9, 0, 0);
        for (row = 0; row < 6; row++) {
            gSPVertex(gfx++, &hammerDrop_WaterVtx1[i][row * 24], 24, 0);
            for (col = 0; col < 6; col++) {
                gSP2Triangles(gfx++, col * 2, col * 2 + 1, col * 2 + 12, 0, col * 2 + 1, col * 2 + 13, col * 2 + 12, 0);
            }
        }
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
}

void HuVecFaceNormal(s16 *a, s16 *b, s16 *c, Vec *out);
double fmod(double x, double y);

// Moves the water surface.
void hammerDrop_WaterMain(void) {
    f32 normal[3];
    Vtx *verts;
    Vtx *vtx0;
    Vtx *vtx1;
    Vtx *vtx2;
    Vtx *vtx3;
    f32 *angle;
    s32 row;
    s32 col;
    s32 i;

    *(Gfx **)HmfModelData[hammerDrop_WaterModel].hmf->dispList = hammerDrop_WaterGfx[Hu3DBufNo];
    verts = hammerDrop_WaterVtx1[Hu3DBufNo];
    for (row = 0; row < 6; row++) {
        for (col = 0; col < 6; col++) {
            angle = hammerDrop_WaterAngles[row * 2][col];
            *angle += 4.0f;
            if (*angle >= 360.0f) {
                *angle -= 360.0f;
            }
            vtx0 = &verts[col * 2 + row * 2 * 12];
            vtx0->n.ob[1] = sindf(*angle) * 40.0f + -1000.0f;
            vtx0->n.tc[0] = hammerDrop_WaterTexLeft;
            vtx0->n.tc[1] = hammerDrop_WaterTexTop;
            angle++;
            *angle += 4.0f;
            if (*angle >= 360.0f) {
                *angle -= 360.0f;
            }
            vtx1 = vtx0 + 1;
            vtx1->n.ob[1] = sindf(*angle) * 40.0f + -1000.0f;
            vtx1->n.tc[0] = hammerDrop_WaterTexRight;
            vtx1->n.tc[1] = hammerDrop_WaterTexTop;
            angle = hammerDrop_WaterAngles[row * 2 + 1][col];
            *angle += 4.0f;
            if (*angle >= 360.0f) {
                *angle -= 360.0f;
            }
            vtx2 = &verts[col * 2 + (row * 2 + 1) * 12];
            vtx2->n.ob[1] = sindf(*angle) * 40.0f + -1000.0f;
            vtx2->n.tc[0] = hammerDrop_WaterTexLeft;
            vtx2->n.tc[1] = hammerDrop_WaterTexBottom;
            angle++;
            *angle += 4.0f;
            if (*angle >= 360.0f) {
                *angle -= 360.0f;
            }
            vtx3 = vtx2 + 1;
            vtx3->n.ob[1] = sindf(*angle) * 40.0f + -1000.0f;
            vtx3->n.tc[0] = hammerDrop_WaterTexRight;
            vtx3->n.tc[1] = hammerDrop_WaterTexBottom;
            HuVecFaceNormal(vtx0->n.ob, vtx1->n.ob, vtx2->n.ob, (Vec *)normal);
            for (i = 0; i < 3; i++) {
                vtx0->n.n[i] = normal[i] * 127.0f;
                vtx1->n.n[i] = normal[i] * 127.0f;
                vtx2->n.n[i] = normal[i] * 127.0f;
                vtx3->n.n[i] = normal[i] * 127.0f;
            }
        }
    }
    hammerDrop_WaterTexLeft += hammerDrop_WaterStepX;
    hammerDrop_WaterTexTop += hammerDrop_WaterStepY;
    hammerDrop_WaterTexLeft = fmod(hammerDrop_WaterTexLeft, 1024.0);
    hammerDrop_WaterTexTop = fmod(hammerDrop_WaterTexTop, 1024.0);
    hammerDrop_WaterTexRight = hammerDrop_WaterTexLeft + 1024.0f;
    hammerDrop_WaterTexBottom = hammerDrop_WaterTexTop + 1024.0f;
    vtx0 = hammerDrop_WaterVtx1[Hu3DBufNo];
    vtx1 = hammerDrop_WaterVtx2[Hu3DBufNo];
    for (i = 0; i < 144; i++) {
        vtx1->n.ob[1] = vtx0->n.ob[1];
        vtx1->n.n[0] = vtx0->n.n[0];
        vtx1->n.n[1] = vtx0->n.n[1];
        vtx1->n.n[2] = vtx0->n.n[2];
        vtx0++;
        vtx1++;
    }
}
