// Teetering Towers: the towers, the player, the computer player and the items on the towers.
#include "common.h"
#include "TeeteringTowers.h"

// The last platform: a player who stands on it has won.
void teeteringTowers_GoalMain(omObjData *obj) {
    GoalWork *work;

    if (teeteringTowers_GameStep == 2) {
        work = obj->data;
        if (((s8 *) teeteringTowers_PlayerObj->data)[0x53] == work->floorNo) {
            teeteringTowers_Result = 1;
        }
    }
}

// Runs a tower every frame: it shakes for 60 frames after the player landed, then falls over to the side of the player and sinks.
void teeteringTowers_TowerMain(omObjData *obj) {
    FloorWork *work;
    FloorWork *playerWork;
    omObjData *player;
    s32 no;
    s32 state;
    s32 time;
    f32 angle;
    f32 velX;
    f32 velZ;

    if (teeteringTowers_GameStep == 2) {
        work = obj->data;
        no = work->floorNo;
        player = teeteringTowers_PlayerObj;
        playerWork = player->data;
        if (playerWork->standNo == no) {
            if (obj->work[0] == 0) {
                teeteringTowers_IsFollowing = 1;
                obj->work[0] = 1;
                obj->work[1] = 60;
                obj->work[2] = 30;
            }
        }
        if (obj->work[0] != 0) {
            state = obj->work[0];
            if (obj->work[1] != 0) {
                s8 shake[33][2] = {
                    { 2, 2 }, { 2, 2 }, { 2, 2 }, { 3, 3 }, { 3, 3 }, { 3, 4 }, { 4, 4 }, { 5, 5 },
                    { 6, 5 }, { 5, 4 }, { 4, 4 }, { 3, 3 }, { 3, 3 }, { 3, 2 }, { 2, 2 }, { 2, 2 },
                    { 2, 2 }, { 2, 2 }, { 2, 2 }, { 2, 3 }, { 3, 3 }, { 3, 3 }, { 4, 4 }, { 4, 5 },
                    { 5, 6 }, { 5, 5 }, { 4, 4 }, { 4, 3 }, { 3, 3 }, { 3, 3 }, { 2, 2 }, { 2, 2 },
                    { 2, 2 },
                };

                time = obj->work[1];
                if ((time % 10 == 0) & (time != 0)) {
                    omVibrate(teeteringTowers_PlayerNo, 5, 0, 5);
                }
                angle = time * 45;
                obj->rot.x = sindf(angle) * (((s8 *) shake)[time % 30 * 2] + time / 15);
                obj->rot.z = cosdf(angle) * (((s8 *) shake)[time % 30 * 2] + time / 15);
                if ((no & 0xFE) == no - 1) {
                    obj->rot.x = -obj->rot.x;
                    obj->rot.z = -obj->rot.z;
                }
                Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
                obj->work[1]--;
                if (obj->work[1] == 0) {
                    obj->rot.x = 0.0f;
                    obj->rot.z = 0.0f;
                    MgFloorTiltScaleSet(obj, 30.0f);
                    PlaySound(0x28C);
                    obj->work[0] = teeteringTowers_FallDirGet(obj->trans.x - player->trans.x, obj->trans.z - player->trans.z);
                    if (obj->work[0] == 4) {
                        obj->work[2] = 30;
                    }
                }
            } else if (obj->work[2] != 0) {
                s32 wait = obj->work[2];

                if ((wait % 10 == 0) & (wait != 0)) {
                    if (playerWork->standNo == work->floorNo) {
                        omVibrate(teeteringTowers_PlayerNo, 5, 0, 5);
                    }
                }
                if (state == 1) {
                    obj->rot.x -= 25.0f / 30.0f;
                    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
                    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
                    velZ = 15.0f;
                    obj->trans.z -= velZ;
                    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
                    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
                    if (teeteringTowers_GameStep == 2) {
                        player->trans.z -= velZ / 2.0;
                        Hu3DModelPosSet(player->model[0], player->trans.x, player->trans.y, player->trans.z);
                    }
                } else if (state == 4) {
                    obj->rot.x -= 25.0f / 30.0f;
                    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
                    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
                    velZ = 15.0f;
                    obj->trans.z -= velZ;
                    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
                    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
                    if (teeteringTowers_GameStep == 2) {
                        player->trans.z -= velZ / 2.0;
                        Hu3DModelPosSet(player->model[0], player->trans.x, player->trans.y, player->trans.z);
                    }
                } else if (state == 2) {
                    obj->rot.x -= 0.7f;
                    obj->rot.y += 0.4f;
                    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
                    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
                    velX = 230.0f / 30.0f;
                    obj->trans.x -= velX;
                    velZ = 380.0f / 30.0f;
                    obj->trans.z -= velZ;
                    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
                    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
                    if (teeteringTowers_GameStep == 2) {
                        player->trans.x -= velX / 2.0;
                        player->trans.z -= velZ / 2.0;
                        Hu3DModelPosSet(player->model[0], player->trans.x, player->trans.y, player->trans.z);
                    }
                } else if (state == 3) {
                    obj->rot.x -= 0.7f;
                    obj->rot.y -= 0.4f;
                    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
                    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
                    velX = 230.0f / 30.0f;
                    obj->trans.x += velX;
                    velZ = 380.0f / 30.0f;
                    obj->trans.z -= velZ;
                    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
                    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
                    if (teeteringTowers_GameStep == 2) {
                        player->trans.x += velX / 2.0;
                        player->trans.z -= velZ / 2.0;
                        Hu3DModelPosSet(player->model[0], player->trans.x, player->trans.y, player->trans.z);
                    }
                } else if (state == 5) {
                    obj->rot.x -= 23.5f / 30.0f;
                    obj->rot.y += 0.2f;
                    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
                    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
                    velX = 115.0f / 30.0f;
                    obj->trans.x -= velX;
                    velZ = 415.0f / 30.0f;
                    obj->trans.z -= velZ;
                    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
                    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
                    if (teeteringTowers_GameStep == 2) {
                        player->trans.x -= velX / 2.0;
                        player->trans.z -= velZ / 2.0;
                        Hu3DModelPosSet(player->model[0], player->trans.x, player->trans.y, player->trans.z);
                    }
                } else if (state == 6) {
                    obj->rot.x -= 23.5f / 30.0f;
                    obj->rot.y -= 0.2f;
                    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
                    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
                    velX = 115.0f / 30.0f;
                    obj->trans.x += velX;
                    velZ = 415.0f / 30.0f;
                    obj->trans.z -= velZ;
                    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
                    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
                    if (teeteringTowers_GameStep == 2) {
                        player->trans.x += velX / 2.0;
                        player->trans.z -= velZ / 2.0;
                        Hu3DModelPosSet(player->model[0], player->trans.x, player->trans.y, player->trans.z);
                    }
                }
                obj->work[0] = teeteringTowers_FallDirGet(obj->trans.x - player->trans.x, obj->trans.z - player->trans.z);
                obj->work[2]--;
            } else if (obj->work[3] < 150) {
                obj->work[3]++;
                obj->trans.y -= obj->work[3] * 2;
                Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
                Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
            }
        }
    } else if (teeteringTowers_GameStep >= 3) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
    }
}

// Returns the direction in which a tower falls.
s32 teeteringTowers_FallDirGet(f32 dx, f32 dz) {
    u8 dir;

    if (dx >= 50.0) {
        dir = 2;
    } else if (dx <= -50.0) {
        dir = 3;
    } else if (dz <= -50.0) {
        dir = 4;
    } else if (dx >= 30.0) {
        dir = 5;
    } else if (dx <= -30.0) {
        dir = 6;
    } else {
        dir = 1;
    }
    return dir;
}

// Moves the stick to one of 8 directions.
void teeteringTowers_StickSnap(s8 *stickX, s8 *stickY) {
    s32 x;
    s32 y;
    s32 ax;
    s32 ay;

    x = *stickX;
    y = *stickY;
    ax = (x >= 0) ? x : -x;
    ay = (y >= 0) ? y : -y;
    if (ax > ay) {
        if (ay > ax / 2) {
            if (y > 0) {
                y = ax;
            } else {
                y = -ax;
            }
        } else {
            y = 0;
        }
    } else {
        if (ax > ay / 2) {
            if (x > 0) {
                x = ay;
            } else {
                x = -ay;
            }
        } else {
            x = 0;
        }
    }
    *stickX = x;
    *stickY = y;
}

// Mixes the items, sets the light and adds the platforms and the items.
void teeteringTowers_StageCreate(void) {
    s32 i;
    for (i = 0; i < 14; i++) {
        // Exchange the items of two platforms
        teeteringTowers_Swap(&teeteringTowers_ItemTypes[i], &teeteringTowers_ItemTypes[rand8() % 14]);
    }

    teeteringTowers_PlatformNo = 0;

    MgStageObjSet(MgFloorObjNum);
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0xFF, 0xFF, 0xFF);
    HmfLightStatSet(0, 1, 1);
    HmfLightColorSet(1, 0, 0, 0xC8);
    HmfLightStatSet(1, 1, 0);
    HmfLightDirSet(1, 0.0f, 36.0f, -114.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightDirSet(2, 0.0f, 100.0f, 65.0f);
    HmfLightStatSet(2, 1, 0);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightDirSet(3, 0.0f, -35.0f, 114.0f);
    HmfLightStatSet(3, 1, 0);
    for (i = 0; teeteringTowers_Platforms[i].kind != 0; i++) {
        omAddObj(5, 3, 1, -1, &teeteringTowers_PlatformInit);
    }

    // There are 3 items: 2 coins and a money bag
    for (i = 0; i < 3; i++) {
        MgObjs[MgObjNum++] = omAddObj(6, 3, 0, -1, &teeteringTowers_ItemInit);
    }

}

// Loads a platform and notes its item.
void teeteringTowers_PlatformInit(omObjData *obj) {
    PlatformWork *work;
    s32 item;
    u16 floorNo;
    u16 floorNo2;
    u16 floorNo3;

    obj->trans.x = teeteringTowers_Platforms[teeteringTowers_PlatformNo].posX;
    obj->trans.y = teeteringTowers_Platforms[teeteringTowers_PlatformNo].posY;
    obj->trans.z = teeteringTowers_Platforms[teeteringTowers_PlatformNo].posZ;
    obj->func_ptr = teeteringTowers_Platforms[teeteringTowers_PlatformNo].func;
    obj->work[3] = 0;
    obj->work[2] = 0;
    obj->work[1] = 0;
    obj->work[0] = 0;
    obj->model[0] = -1;
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    work->unk_04 = 1;
    work->floorNo = teeteringTowers_PlatformNo;
    Hu3DMatColScale = 0.0f;
    switch (teeteringTowers_Platforms[teeteringTowers_PlatformNo].kind) {
    case 1:
        obj->model[0] = ModelRead(0x2B0000, 0x299);
        obj->model[1] = ModelRead(0x2B0001, 0x299);
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelScaleSet(obj->model[0], 1.5f, 1.5f, 1.5f);
        MgObjTiltStandSet(obj);
        MgObjFlagSet(obj, 4, obj->trans.y);
        obj->rot.x = 0.0f;
        obj->rot.y = 0.0f;
        obj->rot.z = 0.0f;
        Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
        Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
        MgFloorSlowdownSet(obj, 0.5f);
        MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
        MgFloorTiltScaleSet(obj, 0.0f);
        floorNo = MgFloorObjNum;
        MgFloorObjNum = floorNo + 1;
        MgFloorObjs[floorNo] = obj;
        break;
    case 2:
    case 3:
        floorNo2 = MgFloorObjNum;
        MgFloorObjNum = floorNo2 + 1;
        MgFloorObjs[floorNo2] = obj;
        obj->model[0] = ModelRead(0x2B0002, 0x99);
        MgObjFlagSet(obj, 4, obj->trans.y);
        MgFloorSlowdownSet(obj, 0.8f);
        MgFloorTiltScaleSet(obj, 20.0f);
        MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
        break;
    case 4:
        Hu3DMatColScale = 1.0f;
        obj->model[0] = ModelRead(0x2B0003, 0xB9);
        floorNo3 = MgFloorObjNum;
        MgFloorObjNum = floorNo3 + 1;
        MgFloorObjs[floorNo3] = obj;
        MgObjFlagSet(obj, 2, -10000.0f);
        Hu3DMatColScale = 0.0f;
        break;
    }
    if (teeteringTowers_Platforms[teeteringTowers_PlatformNo].hasItem != 0) {
        item = teeteringTowers_ItemTypes[teeteringTowers_ItemPlaceNo];
        if (item != 0) {
            teeteringTowers_Items[teeteringTowers_ItemNum].type = item;
            teeteringTowers_Items[teeteringTowers_ItemNum].pos.x = teeteringTowers_Platforms[teeteringTowers_PlatformNo].posX;
            teeteringTowers_Items[teeteringTowers_ItemNum].pos.y = teeteringTowers_Platforms[teeteringTowers_PlatformNo].posY;
            teeteringTowers_Items[teeteringTowers_ItemNum].pos.z = teeteringTowers_Platforms[teeteringTowers_PlatformNo].posZ;
            teeteringTowers_ItemNum++;
            teeteringTowers_Platforms[teeteringTowers_PlatformNo].hasItem = 1;
        } else {
            teeteringTowers_Platforms[teeteringTowers_PlatformNo].hasItem = 0;
        }
        teeteringTowers_ItemPlaceNo++;
    }
    Hu3DMatColScale = 1.0f;
    teeteringTowers_PlatformNo++;
}

// The background: follows the start scene and gets dark when the player falls.
void teeteringTowers_BackMain(s32 obj) {
    if (teeteringTowers_GameStep == 4) {
        teeteringTowers_FallLight -= 0x14;
        if (teeteringTowers_FallLight < 0) {
            teeteringTowers_FallLight = 0;
        }
        HmfLightColorSet(2, teeteringTowers_FallLight, teeteringTowers_FallLight, teeteringTowers_FallLight);
        return;
    }
    if (teeteringTowers_GameStep == 2) {
        ((s32 *) obj)[6] = 0;
        ((f32 *) obj)[8] = -15632.0f;
        ((f32 *) obj)[7] = -1600.0f;
        if (teeteringTowers_IsFollowing == 1) {
            HmfLightDirSet(0, Center.x, Center.y, Center.z);
        }
    } else if (teeteringTowers_IsBackMoving == 1) {
        ((f32 *) obj)[7] = ((f32 *) obj)[7] + 100.0f;
        ((f32 *) obj)[8] = ((f32 *) obj)[8] - 50.0f;
    }
}

// Finds the player of this game and adds the object.
void teeteringTowers_PlayerCreate(void) {
    omObjData *obj;
    s32 i;
    u16 playerNum;

    MgPhysicsInit();
    MgShadowTypeSet(1);
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            teeteringTowers_PlayerNo = i;
            break;
        }
    }
    obj = omAddObj(2, 9, 0x46, -1, teeteringTowers_PlayerInit);
    playerNum = MgPlayerNum;
    MgPlayerNum = playerNum + 1;
    MgPlayerObjs[playerNum] = obj;
}

// Loads the model and motions of the player.
void teeteringTowers_PlayerLoad(omObjData *obj, s32 dir, s32 file, u16 playerNo, f32 x, f32 y, f32 z) {
    s32 i;
    s32 attr;

    attr = 0x699;
    Hu3DMatColScale = 0.0f;
    MgPlayerCreate(obj, dir, file, playerNo, attr, attr);
    Hu3DMatColScale = 1.0f;
    obj->func_ptr = teeteringTowers_PlayerMain;
    ((PlayerWork *) obj->data)->angle = 180.0f;
    MgJumpSpeed = 1.76f;
    MgPlayerMotionRegisterData(obj, 0, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, dir | 3, 1, 0);
    MgPlayerMotionRegisterData(obj, 6, dir | 5, 1, 0x13);
    if (!(rand8() & 1)) {
        MgPlayerMotionRegister(obj, 0xD, dir | 0xF, 1, 0x78);
    } else {
        MgPlayerMotionRegister(obj, 0xD, dir | 0x38, 1, 0x78);
    }
    MgPlayerMotionRegister(obj, 0x11, dir | 0x18, 0, 0);
    MgPlayerMotionRegister(obj, 0x15, dir | 0x62, 0, 0);
    MgPlayerMotionRegister(obj, 0x20, dir | 0x67, 0, 0);
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    obj->scale.x = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.z = 1.0f;
    MtxRotate((f32 (*)[4]) HmfModelData[obj->model[0]].mtx[0], 0.0f, 180.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y - 20.0f, obj->trans.z);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    for (i = 0; i < 0x1D; i++) {
        MgPlayerHitFlagSet((s32) obj, i, 2);
    }
}

// Sets up the player.
void teeteringTowers_PlayerInit(omObjData *obj) {
    s32 dir;
    s32 file;

    file = CharFileNoTbl[GwPlayer[teeteringTowers_PlayerNo].character].model[0];
    dir = CharFileNoTbl[GwPlayer[teeteringTowers_PlayerNo].character].motionDir;
    obj->model[0] = -1;
    teeteringTowers_PlayerObj = obj;
    teeteringTowers_PlayerLoad(obj, dir, file, teeteringTowers_PlayerNo, -300.0f, 51.0f, -977.0f);
    ((PlayerWork *) obj->data)->flags = 0x200;
}

// Runs the player every frame. Falling below the towers ends the game.
void teeteringTowers_PlayerMain(omObjData *obj) {
    PlayerWork *work;
    s32 port;

    if ((((teeteringTowers_GameStep == 2) | (teeteringTowers_GameStep == 4)) != 0) || (teeteringTowers_GameStep == 3)) {
        work = obj->data;
        port = work->port;
        teeteringTowers_Coins = GwPlayer[teeteringTowers_PlayerNo].coins_mg;
        if (obj->trans.y < (-((s32) ((obj->trans.z + 200.0f) / -977.0f) * 0xC8) - 0x12C)) {
            teeteringTowers_Result = 2;
        }
        if ((GwPlayer[teeteringTowers_PlayerNo].flags & 1) || (teeteringTowers_PlayTime < 0xAA)) {
            teeteringTowers_ComMain(obj);
        }
        if (teeteringTowers_PlayTime == 0x78) {
            GMesCreate(0);
        }
        if (work->unk_5C & 0x20) {
            teeteringTowers_StickSnap(&ContStkX[port], &ContStkY[port]);
        }
        if (teeteringTowers_GameStep != 2) {
            ContStkX[port] = 0;
            ContStkY[port] = 0;
            ContBtn[port] = 0;
            ContBtnTrg[port] = 0;
        }
        MgPlayerMain(obj);
        teeteringTowers_PlayTime++;
    }
}

// Controls the player for the computer, and in the first 170 frames for everybody. It goes to the side with an item.
void teeteringTowers_ComMain(omObjData *obj) {
    PlayerWork *work = obj->data;
    s32 playerNo = teeteringTowers_PlayerNo;
    s32 jumpTime = 3;
    s32 skill = 90;
    s32 nextTowers[30][2] = { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 12, 13 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 15, 16 }, { 16, 17 }, { 0, 0 }, { 18, 19 }, { 19, 20 }, { 20, 21 }, { 0, 22 }, { 22, 23 }, { 23, 24 }, { 24, 0 }, { 0, 25 }, { 25, 26 }, { 26, 0 }, { 0, 27 }, { 27, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } };
    s32 port;
    s32 floorNo;
    omObjData *tower;

    switch (GwPlayer[playerNo].cpu_difficulty) {
    case 0:
        skill = 80;
        break;
    case 1:
        skill = 90;
        break;
    case 2:
        skill = 95;
        break;
    case 3:
        skill = 100;
        break;
    }
    port = work->port;
    floorNo = work->floorNo;
    if (floorNo != -1) {
        tower = MgFloorObjs[floorNo];
        if (floorNo < 6) {
            if (tower->work[2] < jumpTime && tower->work[2] != 0) {
                teeteringTowers_ComAngle = 180;
                teeteringTowers_ComBtn = 0x8000;
                teeteringTowers_ComSide = -1;
            } else {
                if (tower->trans.z - 130.0f < obj->trans.z) {
                    teeteringTowers_ComAngle = 180;
                } else {
                    teeteringTowers_ComAngle = -1;
                }
                teeteringTowers_ComBtn = 0;
            }
        } else {
            tower = MgFloorObjs[floorNo];
            if (skill < (rand8() % 100)) {
                jumpTime = 4;
            }
            if (tower->work[2] < jumpTime) {
                if (tower->work[1] == 2) {
                    teeteringTowers_ComAngle = 220;
                } else if (tower->work[1] == 3) {
                    teeteringTowers_ComAngle = 140;
                }
                teeteringTowers_ComBtn = 0x8000;
                teeteringTowers_ComSide = -1;
                if (skill < (rand8() % 100)) {
                    teeteringTowers_ComAngle = -1;
                }
            } else {
                teeteringTowers_ComAngle = -1;
                if (teeteringTowers_ComSide == -1) {
                    if (((floorNo == 14) | (floorNo == 17)) || ((floorNo == 21) | (floorNo == 24)) || floorNo == 26) {
                        teeteringTowers_ComSide = 0;
                    } else if (((floorNo == 11) | (floorNo == 15)) || ((floorNo == 18) | (floorNo == 22)) || floorNo == 25) {
                        teeteringTowers_ComSide = 1;
                    } else if (teeteringTowers_Platforms[nextTowers[floorNo][0]].hasItem == 1) {
                        teeteringTowers_ComSide = 0;
                    } else if (teeteringTowers_Platforms[nextTowers[floorNo][1]].hasItem == 1) {
                        teeteringTowers_ComSide = 1;
                    } else {
                        teeteringTowers_ComSide = rand8() & 1;
                    }
                }
                if (teeteringTowers_ComSide == 0) {
                    if (tower->trans.x - 110.0f < obj->trans.x) {
                        teeteringTowers_ComAngle = 225;
                    } else if (tower->trans.z - 110.0f < obj->trans.z) {
                        teeteringTowers_ComAngle = 180;
                    }
                } else {
                    if (obj->trans.x < tower->trans.x + 110.0f) {
                        teeteringTowers_ComAngle = 135;
                    } else if (tower->trans.z - 110.0f < obj->trans.z) {
                        teeteringTowers_ComAngle = 180;
                    }
                }
                teeteringTowers_ComBtn = 0;
            }
        }
    }
    if (teeteringTowers_ComAngle != -1) {
        ContStkX[port] = sindf(teeteringTowers_ComAngle) * 60.0f;
        ContStkY[port] = -(cosdf(teeteringTowers_ComAngle) * 60.0f);
    } else {
        ContStkX[port] = 0;
        ContStkY[port] = 0;
    }
    ContBtnTrg[port] = ContBtn[port] = teeteringTowers_ComBtn;
}

// Loads a coin or a money bag.
void teeteringTowers_ItemInit(omObjData* obj) {
    ItemWork* work;

    obj->trans.x = teeteringTowers_Items[teeteringTowers_ItemNo].pos.x;
    obj->trans.y = teeteringTowers_Items[teeteringTowers_ItemNo].pos.y + 50.0f;
    obj->trans.z = teeteringTowers_Items[teeteringTowers_ItemNo].pos.z;
    obj->func_ptr = &teeteringTowers_ItemMain;
    obj->work[3] = 0;
    obj->work[2] = 0;
    obj->work[1] = 0;
    obj->work[0] = 0;
    obj->model[0] = -1;
    work = obj->data = HuMemAllocTag(sizeof(ItemWork), 0x7918);
    memset(work, 0, 0x6C);
    if (teeteringTowers_Items[teeteringTowers_ItemNo].type == PLATFORM_ITEM_MONEY_BAG) {
        MgObjSpriteModelSet(obj, 0x37, 0x289, 8);
        MgObjSpriteModelAdd(obj, 2, 0x25, 0x289, 8);
        MgObjSpriteModelAdd(obj, 3, 0x2A, 0x689, 8);
        HmfSprColorSet(work->sprite2, 0xFF, 0xFF, 0xBE);
        MgObjScaleSet(obj, 4.5f, 4.5f, 4.5f);
        Hu3DModelScaleSet(obj->model[3], 2.0f, 2.0f, 2.0f);
        work->kind = 6;
    } else {
        MgObjSpriteModelSet(obj, 0x21, 0x289, 8);
        MgObjSpriteModelAdd(obj, 2, 0x25, 0x289, 8);
        MgObjSpriteModelAdd(obj, 3, 0x2A, 0x689, 8);
        HmfSprColorSet(work->sprite2, 0xFF, 0xFF, 0xBE);
        MgObjScaleSet(obj, 4.5f, 4.5f, 4.5f);
        Hu3DModelScaleSet(obj->model[3], 2.0f, 2.0f, 2.0f);
        work->kind = 3;
    }
    obj->model[1] = ModelRead2(0x2B0004, 0xA99);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y - 35.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 1.5f, 1.5f, 1.5f);
    Hu3DModelTPLvlSet(obj->model[1], 0x32);
    work->timer = 0;
    work->interval = 60;
    work->friction = 0.1f;
    work->unk_48 = 200.0f;
    work->unk_34 = 50.0f;
    work->angle = 0;
    work->isActive = 1;
    teeteringTowers_ItemNo++;
}

// Hides the item when the game is over.
void teeteringTowers_ItemMain(omObjData *obj) {
    ItemWork2 *work = obj->data;
    if (teeteringTowers_GameStep >= 3) {
        work->isActive = 0;
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        Hu3DModelAttrChange(obj->model[0], 4, 4);
    }
}

// Returns 0: still in the game, 1: goal, 2: fell.
s32 teeteringTowers_ResultGet(void) {
    return teeteringTowers_Result;
}
