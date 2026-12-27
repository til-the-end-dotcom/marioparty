// Bowl Over: the lane and the pins. Pins 0 to 2 are players, pins 3 to 5 carry a coin.
#include "common.h"
#include "BowlOver.h"

SidePlaces bowlOver_SidePos[] = { // for each lane, the places of the things along it
    {
        {
            { -66.5f, -940.0f },
            { 69.8f, -940.0f },
            { -14.1f, -709.0f },
            { 129.5f, -737.0f },
            { 2.45f, -588.3f },
            { 154.6f, -598.0f },
            { 9.25f, -481.0f },
            { 160.0f, -481.0f },
            { 2.82f, -392.0f },
            { 154.2f, -371.0f },
            { -13.8f, -260.5f },
            { 130.8f, -225.0f },
            { -49.8f, -40.0f },
            { 91.5f, -40.0f },
            { 0.0f, 0.0f },
            { 0.0f, 0.0f },
        },
    },
    {
        {
            { -69.7f, -940.0f },
            { 66.78f, -940.0f },
            { -129.5f, -737.0f },
            { 14.2f, -708.6f },
            { -154.4f, -597.0f },
            { -2.3f, -588.0f },
            { -160.0f, -481.0f },
            { -8.863f, -481.0f },
            { -154.0f, -370.0f },
            { -2.63f, -391.3f },
            { -129.9f, -224.5f },
            { 14.015f, -260.5f },
            { -91.5f, -40.0f },
            { 50.0f, -40.0f },
            { 0.0f, 0.0f },
            { 0.0f, 0.0f },
        },
    },
    {
        {
            { -66.2f, -940.0f },
            { 70.4f, -940.0f },
            { 8.9f, -724.0f },
            { 151.4f, -750.5f },
            { 16.17f, -631.0f },
            { 160.5f, -620.0f },
            { 0.516f, -532.1f },
            { 132.76f, -480.5f },
            { -104.8f, -434.6f },
            { 17.5f, -386.0f },
            { -160.4f, -329.4f },
            { -17.9f, -291.5f },
            { -150.3f, -181.0f },
            { -10.08f, -209.7f },
            { -104.8f, -40.0f },
            { 36.9f, -40.0f },
        },
    },
};

s16 bowlOver_PinHitCount = 0; // chooses the sound

PinPlace bowlOver_PinPos[] = {
    { 0.0f, 0.0f, -4750.0f },
    { -100.0f, 0.0f, -4950.0f },
    { 100.0f, 0.0f, -4950.0f },
    { -200.0f, 0.0f, -5150.0f },
    { 0.0f, 0.0f, -5150.0f },
    { 200.0f, 0.0f, -5150.0f },
};

s16 bowlOver_Coins[] = { 0, 0, 0, 0, -15466, 0, 0, 0 }; // coins of the players
f32 bowlOver_PinMinZ = -5200.0f;
f32 D_800FD5C0_BowlOver[] = { 300.0f, 0.0f, -5200.0f, 0.0f, 0.0f };
f32 bowlOver_PinMaxZ = -4700.0f; // the tip of the triangle where the pins stand

BowlHead bowlOver_HeadSetup[] = {
    {
        1, 9, 97, { 116, 97, 109, 97, 95, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, 99,
        { 48, 50, 53, 95, 48, 48, 48, 45, 107, 97, 111, 100, 97, 109, 121, 0, 0, 0, 0, 0, 0, 0 },
    },
    {
        2, 10, 76, { 117, 105, 103, 105, 49, 45, 97, 116, 97, 109, 97, 95, 50, 0, 0, 0, 0, 0, 0, 0 }, 99,
        { 48, 50, 54, 95, 48, 48, 48, 45, 107, 97, 111, 100, 97, 109, 121, 0, 0, 0, 0, 0, 0, 0 },
    },
    {
        3, 12, 99, { 48, 48, 51, 95, 48, 48, 48, 45, 104, 101, 97, 100, 95, 49, 0, 0, 0, 0, 0, 0 }, 99,
        { 48, 50, 56, 95, 48, 48, 48, 45, 107, 97, 111, 100, 97, 109, 121, 0, 0, 0, 0, 0, 0, 0 },
    },
    {
        4, 13, 76, { 117, 105, 103, 105, 49, 45, 97, 116, 97, 109, 97, 95, 49, 0, 0, 0, 0, 0, 0, 0 }, 99,
        { 48, 50, 57, 95, 48, 48, 48, 45, 107, 97, 111, 100, 97, 109, 121, 0, 0, 0, 0, 0, 0, 0 },
    },
    {
        5, 14, 99, { 48, 48, 53, 95, 48, 48, 48, 45, 98, 109, 101, 114, 103, 101, 49, 0, 0, 0, 0, 0 }, 99,
        { 48, 51, 48, 95, 48, 48, 48, 45, 107, 97, 111, 100, 97, 109, 121, 0, 0, 0, 0, 0, 0, 0 },
    },
    {
        6, 11, 67, { 48, 48, 50, 95, 48, 48, 48, 98, 45, 98, 109, 101, 114, 103, 101, 49, 48, 95, 49, 0 }, 99,
        { 48, 50, 55, 95, 48, 48, 48, 45, 107, 97, 111, 100, 97, 109, 121, 0, 0, 0, 0, 0, 0, 0 },
    },
};

// Turns the things along the lane to the camera.
void bowlOver_LaneMain(omObjData *obj) {
    s16 i;

    Hu3DModelCameraSet(obj->model[0], bowlOver_PinView);
    Hu3DModelCameraSet(obj->model[1], bowlOver_PinView);
    for (i = 0; i < 0x10; i++) {
        Hu3DModelRotSet(obj->model[3], 0.0f, CRotM[0].y, 0.0f);
        Hu3DModelRotSet(obj->model[i + 0x13], 0.0f, CRotM[1].y, 0.0f);
    }
}

// Loads the lane and the things along it.
void bowlOver_LaneInit(omObjData *obj) {
    LaneWork *work;
    s16 i;

    obj->model[0] = ModelRead(bowlOver_LaneFiles[bowlOver_Lane], 0x99);
    obj->model[1] = ModelRead(0x230000, 0x99);
    obj->model[2] = ModelRead(0x230001, 0x99);
    obj->model[3] = ModelRead(0x230002, 0x99);
    for (i = 0; i < 0x1F; i++) {
        obj->model[i + 4] = Hu3DModelLink(obj->model[3]);
    }
    for (i = 0; i < 0x10; i++) {
        Hu3DModelPosSet(obj->model[i + 3], bowlOver_SidePos[bowlOver_Lane].pos[i].x * 5.0f, 5.0f, bowlOver_SidePos[bowlOver_Lane].pos[i].z * 5.0f);
        Hu3DModelCameraSet(obj->model[i + 3], 1);
        Hu3DModelPosSet(obj->model[i + 0x13], bowlOver_SidePos[bowlOver_Lane].pos[i].x * 5.0f, 5.0f, bowlOver_SidePos[bowlOver_Lane].pos[i].z * 5.0f);
        Hu3DModelCameraSet(obj->model[i + 0x13], 2);
    }
    if (bowlOver_Lane != 2) {
        for (i = 0; i < 2; i++) {
            Hu3DModelCameraSet(obj->model[i + 0x11], 0);
            Hu3DModelCameraSet(obj->model[i + 0x21], 0);
        }
    }
    Hu3DModelCameraSet(obj->model[2], 2);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], 0.0f, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    work->type = 1;
    work->no = 0;
    MgObjBoxSet(obj, 0.0f, -250.0f, -5000.0f, 250.0f, 500.0f);
    obj->func_ptr = bowlOver_LaneMain;
}

// Sets the start values of all pins.
void bowlOver_PinStateInit(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        bowlOver_Pins[i].isDown = 0;
        bowlOver_Pins[i].isGone = 0;
        bowlOver_Pins[i].unk14 = 0;
        bowlOver_Pins[i].tilt = 30.0f;
        bowlOver_Pins[i].direction = 0.0f;
        bowlOver_Pins[i].maxTilt = 90.0f;
        bowlOver_Pins[i].isCoinOut = 0;
        bowlOver_Pins[i].unk11 = 0;
        bowlOver_Pins[i].coinNum = 0.0f;
        for (j = 0; j < 5; j++) {
            bowlOver_Pins[i].coinY[j] = 0.0f;
        }
    }
    for (i = 0; i < 6; i++) {
        bowlOver_PinMotions[i].speedY = 0.0f;
        bowlOver_PinMotions[i].direction = 0.0f;
        bowlOver_PinMotions[i].isJumping = 0;
        bowlOver_PinMotions[i].wobbleTime = 0;
        bowlOver_PinMotions[i].onGround = 0;
        bowlOver_PinMotions[i].isWobbling = 0;
        bowlOver_PinMotions[i].stickPos = 0;
        bowlOver_PinMotions[i].wobbleSpeed = 0.0f;
        bowlOver_PinMotions[i].wobbleSide = -1;
        bowlOver_PinMotions[i].wobbleSpeed = 0.0f;
        for (j = 0; j < 8; j++) {
            bowlOver_PinMotions[i].stickX[j] = 0;
            bowlOver_PinMotions[i].stickY[j] = 0;
        }
        bowlOver_PinMotions[i].cpuJump = 0;
        bowlOver_PinMotions[i].cpuMode = 0;
        bowlOver_PinMotions[i].oldX = 0.0f;
        bowlOver_PinMotions[i].oldZ = 0.0f;
        bowlOver_PinMotions[i].lastX = 0;
        bowlOver_PinMotions[i].lastY = -50;
    }
}

// Puts a shadow under a coin, smaller when the coin is higher.
void bowlOver_CoinShadowSet(u8 modelId, f32 x, f32 y, f32 z) {
    f32 scale;

    scale = 0.4f - (y * 0.0015f);
    Hu3DModelScaleSet(modelId, scale * 2.5, 1.0f, scale * 2.5);
    Hu3DModelPosSet(modelId, x, 5.0f, z);
}

// Keeps a player inside the triangle where the pins stand.
void bowlOver_PinKeepInside(omObjData *obj, f32 *velX, f32 *velZ) {
    f32 dx = *velX;
    f32 dz = *velZ;
    f32 x = dx + obj->trans.x;
    f32 z = dz + obj->trans.z;
    f32 edge;

    if (z < bowlOver_PinMinZ) {
        dz = 0.0f;
        obj->trans.z = bowlOver_PinMinZ;
    } else if (z > bowlOver_PinMaxZ - 50.0f) {
        dz = 0.0f;
        obj->trans.z = bowlOver_PinMaxZ - 50.0f;
    }
    z = dz + obj->trans.z;
    edge = z - bowlOver_PinMaxZ;
    if (x < 0.0f) {
        edge /= 2.0f;
        if (x <= edge) {
            dx = 0.0f;
            x = edge;
            obj->trans.x = x;
        }
    } else {
        edge = -edge / 2.0f;
        if (x >= edge) {
            dx = 0.0f;
            x = edge;
            obj->trans.x = x;
        }
    }
    *velX = dx;
    *velZ = dz;
}

// Moves a player and pushes it out of the other players. The movement is added once for each player that is not touched.
void bowlOver_PinMove(omObjData *obj, f32 velX, f32 velZ) {
    omObjData *other;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 depth;
    s16 i;

    bowlOver_PinKeepInside(obj, &velX, &velZ);
    for (i = 0; i < 6; i++) {
        other = bowlOver_PinObjs[i];
        if (obj != other) {
            dx = obj->trans.x + velX - other->trans.x;
            dz = obj->trans.z + velZ - other->trans.z;
            dist = sqrtf(dx * dx + dz * dz);
            if (dist < 90.0f) {
                if (dist != 0.0f) {
                    depth = 90.0f - dist;
                    obj->trans.x += velX - (velX - dx / dist * depth);
                    obj->trans.z += velZ - (velZ - dz / dist * depth);
                } else {
                    velX = 0.0f;
                    velZ = 0.0f;
                }
            } else {
                obj->trans.x += velX;
                obj->trans.z += velZ;
            }
        }
    }
}

// A falling pin knocks over the pins that its head touches.
void bowlOver_PinKnock(omObjData *obj) {
    BowlPin *pin = &bowlOver_Pins[obj->work[3]];
    BowlPin *other;
    Vec dir;
    Vec head;
    Vec dist;
    f32 tilt;
    f32 yaw;
    f32 angle;
    s16 i;

    if (pin->isDown == 1) {
        tilt = pin->tilt;
        yaw = 360.0f - pin->direction;
        angle = tilt * BOWL_DTOR;
        dir.x = 0.0f;
        dir.y = cosf(angle) * 130.0f;
        dir.z = sinf(angle) * 130.0f;
        angle = yaw * BOWL_DTOR;
        head.x = sinf(angle) * dir.z;
        head.y = dir.y;
        head.z = cosf(angle) * dir.z;
        head.x += obj->trans.x;
        head.y += obj->trans.y;
        head.z += obj->trans.z;
        for (i = 0; i < 6; i++) {
            if (obj->work[3] != i) {
                other = &bowlOver_Pins[bowlOver_PinObjs[i]->work[3]];
                if (other->isDown != 1) {
                    dist.x = bowlOver_PinObjs[i]->trans.x - head.x;
                    dist.y = bowlOver_PinObjs[i]->trans.y - head.y;
                    dist.z = bowlOver_PinObjs[i]->trans.z - head.z;
                    if (sqrtf(dist.x * dist.x + dist.y * dist.y + dist.z * dist.z) < 75.0f) {
                        other->direction = pin->direction;
                        other->tilt = 40.0f;
                        bowlOver_PinObjs[i]->trans.y += 30.0;
                        Hu3DModelCameraSet(bowlOver_PinObjs[i]->model[1], 0);
                        other->isDown = 1;
                        other->isGone = 0;
                        other->maxTilt = 90.0f;
                        pin->maxTilt = 90.0f;
                        switch (bowlOver_PinHitCount) {
                            case 0:
                                PlaySound(0x25D);
                                break;
                            case 1:
                                PlaySound(0x25E);
                                break;
                            default:
                                PlaySound(0x25F);
                                break;
                        }
                        bowlOver_PinHitCount++;
                        if (bowlOver_PinObjs[0] == obj) {
                            omVibrate(bowlOver_PlayerNos[1], 20, 0, 20);
                        }
                        if (bowlOver_PinObjs[1] == obj) {
                            omVibrate(bowlOver_PlayerNos[2], 20, 0, 20);
                        }
                        if (bowlOver_PinObjs[2] == obj) {
                            omVibrate(bowlOver_PlayerNos[3], 20, 0, 20);
                        }
                        Hu3DMotionTimeSet(obj->model[5], 0.0f);
                        Hu3DModelPosSet(obj->model[5], obj->trans.x, obj->trans.y, obj->trans.z);
                        Hu3DModelScaleSet(obj->model[5], 5.0f, 5.0f, 5.0f);
                        Hu3DModelAttrChange(obj->model[5], 4, 0);
                        Hu3DMotionTimeSet(obj->model[6], 0.0f);
                        Hu3DModelPosSet(obj->model[6], obj->trans.x, obj->trans.y, obj->trans.z);
                        Hu3DModelAttrChange(obj->model[6], 4, 0);
                    }
                }
            }
        }
    }
}

// If the ball hits a pin, the pin falls over; also turns a falling pin.
void bowlOver_BallHitCheck(omObjData *obj) {
    Vec point;
    Vec axis;
    BowlPin *pin;
    HmfModel *model;
    omObjData *ball;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 distSq;
    f32 angle;
    f32 dir;
    f32 dir2;
    f32 dir3;
    s32 n;

    pin = &bowlOver_Pins[obj->work[3]];
    if (mgPlayStat != 1) {
        return;
    }
    model = &HmfModelData[obj->model[0]];
    if (pin->isDown == 0) {
        if (obj->trans.y <= 86.0f) {
            ball = bowlOver_BallObj;
            dx = ball->trans.x - obj->trans.x;
            dz = ball->trans.z - obj->trans.z;
            distSq = dx * dx;
            dist = sqrtf(distSq + dz * dz);
            if (dist < 88.0f) {
                pin->direction = atan2df(dx, dz);
                pin->tilt = 30.0f;
                obj->trans.y += 30.0;
                Hu3DModelCameraSet(obj->model[1], 0);
                pin->isDown = 1;
                pin->isGone = 0;
                pin->maxTilt = 90.0f;
                switch (bowlOver_PinHitCount) {
                case 0:
                    PlaySound(0x25D);
                    break;
                case 1:
                    PlaySound(0x25E);
                    break;
                default:
                    PlaySound(0x25F);
                    break;
                }
                bowlOver_PinHitCount++;
                if (bowlOver_PinObjs[0] == obj) {
                    omVibrate(bowlOver_PlayerNos[1], 0x14, 0, 0x14);
                }
                if (bowlOver_PinObjs[1] == obj) {
                    omVibrate(bowlOver_PlayerNos[2], 0x14, 0, 0x14);
                }
                if (bowlOver_PinObjs[2] == obj) {
                    omVibrate(bowlOver_PlayerNos[3], 0x14, 0, 0x14);
                }
                Hu3DMotionTimeSet(obj->model[3], 0.0f);
                Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
                Hu3DModelScaleSet(obj->model[3], 5.0f, 5.0f, 5.0f);
                Hu3DModelAttrChange(obj->model[3], 4, 0);
                Hu3DMotionTimeSet(obj->model[4], 0.0f);
                Hu3DModelPosSet(obj->model[4], obj->trans.x, obj->trans.y, obj->trans.z);
                Hu3DModelAttrChange(obj->model[4], 4, 0);
            }
        }
    } else {
        dir = pin->direction + obj->rot.y;
        dist = 360.0f;
        n = dir / dist;
        dir2 = dir - n * 360.0;
        dir3 = dist - dir2;
        point.x = 0.0f;
        point.y = 30.0f;
        point.z = 0.0f;
        angle = dir3 * 0.017453289f;
        axis.x = cosf(angle);
        axis.y = 0.0f;
        axis.z = -sinf(angle);
        if (pin->tilt < pin->maxTilt) {
            pin->tilt += 8.0f;
        } else {
            pin->tilt = bowlOver_Pins[obj->work[3]].maxTilt;
            pin->isGone = 1;
        }
        bowlOver_AxisMtxGet(&point, &axis, pin->tilt, (f32 (*)[4]) model->mtx[0]);
        bowlOver_PinKnock(obj);
    }
    MgModelMotionEndHide(obj->model[3]);
    MgModelMotionEndHide(obj->model[4]);
    MgModelMotionEndHide(obj->model[5]);
    MgModelMotionEndHide(obj->model[6]);
}

// Computer players: where to run, and when to jump. They choose again when the ball is near, or at random.
void bowlOver_PinComMain(omObjData *obj, BowlPinMotion *motion, s8 *stickX, s8 *stickY) {
    MgPlayerData *data = obj->data;
    s32 range = 0;
    u32 rnd;
    f32 dx;
    f32 dz;
    f32 dist;

    if (motion->onGround == 1) {
        dx = bowlOver_BallObj->trans.x - obj->trans.x;
        dz = bowlOver_BallObj->trans.z - obj->trans.z;
        dx = dx * dx + dz * dz;
        rnd = guRandom() & 3;
        switch (GwPlayer[data->playerNo].cpu_difficulty) {
            case 0:
                range = 80 * 80;
                break;
            case 1:
                range = 70 * 70;
                break;
            case 2:
                range = 60 * 60;
                break;
            case 3:
                range = 50 * 50;
                break;
        }
        if (rnd == 0 || dx <= range) {
            if (obj->trans.x < motion->oldX + 30.0f && obj->trans.x > motion->oldX - 30.0f && obj->trans.z < motion->oldZ + 30.0f && obj->trans.z > motion->oldZ - 30.0f) {
                motion->cpuMode = guRandom() & 3;
            }
            rnd = guRandom();
            switch (motion->cpuMode) {
                case 0: // bends slowly away from the ball
                    if (bowlOver_BallObj->trans.z < obj->trans.z) {
                        *stickY = motion->lastY - (rnd & 7);
                    } else {
                        *stickY = motion->lastY + ((rnd >> 3) & 7);
                    }
                    if (bowlOver_BallObj->trans.x + 1000.0f < obj->trans.x + 1000.0f) {
                        *stickX = motion->lastX - ((rnd >> 6) & 7);
                    } else {
                        *stickX = motion->lastX + ((rnd >> 9) & 7);
                    }
                    break;
                case 1: // the same, but to the other half of the lane
                    if (bowlOver_BallObj->trans.z < obj->trans.z) {
                        *stickY = motion->lastY - (rnd & 7);
                    } else {
                        *stickY = motion->lastY + ((rnd >> 3) & 7);
                    }
                    if (bowlOver_BallObj->trans.x > 0.0f) {
                        *stickX = motion->lastX - ((rnd >> 6) & 7);
                    } else {
                        *stickX = motion->lastX + ((rnd >> 9) & 7);
                    }
                    break;
                case 2: // away from the ball at once, in x and z
                    if (bowlOver_BallObj->trans.z < obj->trans.z) {
                        *stickY = -((rnd & 0x1F) + 20);
                    } else {
                        *stickY = ((rnd >> 5) & 0x1F) + 20;
                    }
                    if (bowlOver_BallObj->trans.x + 1000.0f < obj->trans.x + 1000.0f) {
                        *stickX = -(((rnd >> 10) & 0x1F) + 20);
                    } else {
                        *stickX = ((rnd >> 15) & 0x1F) + 20;
                    }
                    break;
                case 3: // straight away from the ball
                    dx = obj->trans.x - bowlOver_BallObj->trans.x;
                    dz = -(obj->trans.z - bowlOver_BallObj->trans.z);
                    dist = sqrtf(dx * dx + dz * dz);
                    if (dist != 0.0f) {
                        *stickX = dx / dist * 50.0f;
                        *stickY = dz / dist * -50.0f;
                    } else {
                        *stickX = rnd & 0x3F;
                        *stickY = -((rnd >> 6) & 0x3F);
                    }
                    break;
            }
            motion->oldX = obj->trans.x;
            motion->oldZ = obj->trans.z;
            motion->lastX = *stickX;
            motion->lastY = *stickY;
            if (((rnd >> 20) & 3) == 0) {
                motion->cpuJump = 1;
            }
        } else {
            *stickX = motion->lastX;
            *stickY = motion->lastY;
        }
    }
}

// Runs a player pin every frame: hops, and loses up to five coins when it falls.
void bowlOver_PlayerPinMain(omObjData *obj) {
    s8 stickX;
    s8 stickY;
    BallWork *work;
    BowlPin *pin;
    BowlPinMotion *motion;
    f32 moveX;
    f32 moveZ;
    s16 stickPos;
    s16 i;
    s16 j;
    s16 k;
    f32 coinX;
    f32 coinY;
    f32 coinZ;
    s16 isIdle;

    work = obj->data;
    pin = &bowlOver_Pins[obj->work[3]];
    bowlOver_ShadowUpdate(obj);
    Hu3DModelCameraSet(obj->model[0], bowlOver_PinView);
    Hu3DModelCameraSet(obj->model[1], bowlOver_PinView);
    motion = &bowlOver_PinMotions[obj->work[3]];
    if (motion->isJumping == 0) {
        if ((mgPlayStat > 0) && (bowlOver_IsBallGone != 1) && (pin->isDown != 1)) {
            if (!(GwPlayer[((s8 *) work)[0x58]].flags & 1)) {
                if (ContBtnTrg[work->padNo] & A_BUTTON) {
                    motion->speedY = 40.0f;
                    motion->isJumping = 1;
                    motion->onGround = 0;
                    motion->wobbleTime = 0;
                    motion->wobbleSpeed = 2.5f;
                    motion->wobbleSide = -1;
                    PlaySound(0x263);
                }
            } else {
                if (motion->cpuJump == 1) {
                    motion->speedY = 40.0f;
                    motion->isJumping = 1;
                    motion->onGround = 0;
                    motion->wobbleTime = 0;
                    motion->wobbleSpeed = 2.5f;
                    motion->wobbleSide = -1;
                    motion->cpuJump = 0;
                    PlaySound(0x263);
                }
            }
        }
    } else if (motion->onGround == 1) {
        if (motion->wobbleTime > 20) {
            motion->isWobbling = 0;
            motion->isJumping = 0;
            obj->rot.x = 0.0f;
        } else {
            motion->isWobbling = 1;
            if (motion->wobbleSide < 0) {
                if (obj->rot.x > 8.0f) {
                    motion->wobbleSpeed = -4.1f;
                    motion->wobbleSide = ~motion->wobbleSide;
                }
            } else {
                if (obj->rot.x < -8.0f) {
                    motion->wobbleSpeed = 4.1f;
                    motion->wobbleSide = ~motion->wobbleSide;
                }
            }
            obj->rot.x += motion->wobbleSpeed / ((motion->wobbleTime / 5.0f) + 1.0);
        }
        motion->wobbleTime++;
    }
    obj->trans.y += motion->speedY;
    motion->speedY -= 9.8f;
    if (obj->trans.y < 0.0f) {
        motion->onGround = 1;
        obj->trans.y = motion->speedY = 0.0f;
    }
    if (motion->isWobbling == 0) {
        stickPos = motion->stickPos;
        stickX = stickY = 0;
        isIdle = 1;
        if ((mgPlayStat > 0) && (motion->onGround == 1) && (bowlOver_IsBallGone != 1) && (pin->isDown != 1)) {
            if (!(GwPlayer[((s8 *) work)[0x58]].flags & 1)) {
                motion->lastX = stickX = ContStkX[work->padNo];
                motion->lastY = stickY = ContStkY[work->padNo];
            } else {
                bowlOver_PinComMain(obj, motion, &stickX, &stickY);
            }
            isIdle = 0;
        }
        if (isIdle == 1) {
            stickX = motion->lastX;
            stickY = motion->lastY;
        }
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
        motion->stickX[stickPos] = stickX;
        motion->stickY[stickPos] = stickY;
        moveX = moveZ = 0.0f;
        for (j = 0; j < 8; j++) {
            moveX += motion->stickX[j];
            moveZ += motion->stickY[j];
        }
        moveX /= 8.0f;
        moveZ /= 8.0f;
        motion->stickPos = (motion->stickPos + 1) & 7;
        if (((moveX * moveX) + (moveZ * moveZ)) > 100.0f) {
            obj->rot.y = motion->direction = atan2df(moveX, -moveZ);
        }
        if (motion->isJumping == 1) {
            bowlOver_PinMove(obj, moveX / 40.0f, -moveZ / 40.0f);
        }
    }
    if (pin->isDown == 1) {
        obj->rot.y = motion->direction = 180.0f;
    }
    bowlOver_BallHitCheck(obj);
    if (pin->isDown == 1) {
        if (pin->isCoinOut != 1) {
            if (bowlOver_Coins[((s8 *) work)[0x58]] > 5) {
                pin->coinNum = 5.0f;
                bowlOver_Coins[bowlOver_PlayerNos[0]] += 5;
                bowlOver_Coins[((s8 *) work)[0x58]] -= 5;
            } else {
                pin->coinNum = bowlOver_Coins[((s8 *) work)[0x58]];
                bowlOver_Coins[bowlOver_PlayerNos[0]] += pin->coinNum;
                bowlOver_Coins[((s8 *) work)[0x58]] = 0;
            }
            for (i = 0; i < pin->coinNum; i++) {
                (&pin->coinY[0])[i] = i * 5;
                (&pin->coinVelY)[i] = 18.5 - ((&pin->coinY[0])[i] * 1.12f);
                (&pin->coinDirX)[i] = ((guRandom() % 200) - 100.0f) / 100.0f;
                (&pin->coinDirZ)[i] = ((guRandom() % 200) - 100.0f) / 100.0f;
                (&pin->coinDist)[i] = 50.0f;
                (&pin->coinBounce)[i] = 1.0f;
                Hu3DModelAttrChange(obj->model[i + 7], 4, 0);
                Hu3DModelAttrChange(obj->model[i + 12], 4, 0);
            }
            pin->isCoinOut = 1;
        }
        for (k = 0; k < pin->coinNum; k++) {
            coinX = ((&pin->coinDirX)[k] * (&pin->coinDist)[k]) + obj->trans.x;
            coinY = (&pin->coinY[0])[k] + 10.0f;
            coinZ = obj->trans.z + 20.0f + ((&pin->coinDirZ)[k] * (&pin->coinDist)[k]);
            if (coinZ < -5200.0f) {
                coinZ = -5200.0f;
            }
            Hu3DModelPosSet(obj->model[k + 7], coinX, coinY, coinZ);
            Hu3DModelCameraSet(obj->model[k + 7], bowlOver_PinView);
            bowlOver_CoinShadowSet(obj->model[k + 12], coinX, coinY, coinZ);
            Hu3DModelCameraSet(obj->model[k + 12], bowlOver_PinView);
            (&pin->coinY[0])[k] += (&pin->coinVelY)[k];
            (&pin->coinVelY)[k] -= 1.12f;
            (&pin->coinDist)[k] += (&pin->coinBounce)[k] * 5.0;
            if ((&pin->coinY[0])[k] <= 0.0f) {
                (&pin->coinY[0])[k] = 0.0f;
                (&pin->coinVelY)[k] = (&pin->coinBounce)[k] * 18.5;
                (&pin->coinBounce)[k] -= 0.173;
                if ((&pin->coinBounce)[k] < 0.0f) {
                    (&pin->coinBounce)[k] = 0.0f;
                }
            }
        }
    }
}

// Loads a player pin and puts the head of the character on it.
void bowlOver_PlayerPinCreate(omObjData *obj, u32 dir, s32 file, u16 playerNo, u16 place, u16 pin) {
    BallWork *work;
    s16 i;
    u16 sprite;
    u32 dirNo;
    u32 speed;

    obj->data = HuMemAllocTag(0xE8, 0x7918);
    memset(obj->data, 0, 0xE8);
    work = obj->data;
    work->motions = HuMemAllocTag(obj->mtncnt * 4, 0x7918);
    work->padNo = GwPlayer[playerNo].port;
    ((s8 *) work)[0x58] = playerNo;
    dirNo = dir >> 0x10;
    for (i = 0; i < 6; i++) {
        if (bowlOver_HeadSetup[i].dirNo == dirNo) {
            break;
        }
    }
    obj->model[0] = LoadFormFile(bowlOver_HeadSetup[i].file | 0x230000, 0x699);
    obj->model[1] = ModelRead2(6, 0x699);
    obj->model[2] = LoadFormFile(dir | file, 0x699);
    Hu3DModelObjLink(obj->model[2], (s32) ((u8 *) &bowlOver_HeadSetup[i] + 8), obj->model[0], (s32) ((u8 *) &bowlOver_HeadSetup[i] + 0x1D));
    obj->model[3] = LoadFormFile(0x19, 0x68D);
    obj->model[4] = LoadFormFile(0x1C, 0x68D);
    obj->model[5] = LoadFormFile(0x19, 0x68D);
    obj->model[6] = LoadFormFile(0x1C, 0x68D);
    for (i = 0; i < 5; i++) {
        sprite = ReadImgPackand(0x21, 0x289, 8);
        obj->model[i + 7] = HmfSprData[sprite].model;
        HmfModelObjAttrSet(obj->model[i + 7], 0x70000000, 0x70000000);
        dirNo = (u32) guRandom() >> 4;
        speed = (dirNo % 300) / 100;
        HmfAnimSpeedSet(HmfSprData[sprite].texture, speed);
        Hu3DModelScaleSet(obj->model[i + 7], 2.0f, 2.0f, 2.0f);
        Hu3DModelAttrChange(obj->model[i + 7], 4, 4);
        obj->model[i + 0xC] = Hu3DModelLink(obj->model[1]);
        Hu3DModelAttrChange(obj->model[i + 0xC], 4, 4);
    }
    Hu3DModelCameraSet(obj->model[2], 0);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    Hu3DModelAttrChange(obj->model[5], 4, 4);
    Hu3DModelAttrChange(obj->model[6], 4, 4);
    obj->work[3] = pin;
    obj->trans.x = bowlOver_PinPos[place].x;
    obj->trans.y = bowlOver_PinPos[place].y;
    obj->trans.z = bowlOver_PinPos[place].z;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    bowlOver_ShadowUpdate(obj);
    obj->func_ptr = bowlOver_PlayerPinMain;
}

// Runs a pin with a coin every frame.
void bowlOver_CoinPinMain(omObjData *obj) {
    f32 ofsX;
    BowlPin *pin;
    f32 bounce;
    f32 coinY;
    f32 coinX;
    f32 coinZ;
    u8 isDown;

    pin = &bowlOver_Pins[obj->work[3]];
    Hu3DModelCameraSet(obj->model[0], bowlOver_PinView);
    Hu3DModelCameraSet(obj->model[1], bowlOver_PinView);
    bowlOver_BallHitCheck(obj);
    bowlOver_ShadowUpdate(obj);
    isDown = pin->isDown;
    if (isDown == 1) {
        if (pin->isCoinOut != isDown) {
            *(&bowlOver_Coins[*bowlOver_PlayerNos]) = *(&bowlOver_Coins[*bowlOver_PlayerNos]) + 1;
            pin->coinY[0] = 32.5f;
            pin->coinDirX = (((guRandom() % 200) - 100.0f) / 100.0f);
            pin->coinDirZ = (((guRandom() % 200) - 100.0f) / 100.0f);
            pin->coinDist = 50.0f;
            pin->coinBounce = 1.0f;
            Hu3DModelAttrChange(obj->model[7], 4, 0);
            Hu3DModelAttrChange(obj->model[8], 4, 0);
            pin->isCoinOut = 1;
        }
        ofsX = pin->coinDirX * (pin->coinDist);
        coinX = ofsX + obj->trans.x;
        coinY = pin->coinY[0] + 10.0f;
        coinZ = obj->trans.z + 20.0f + (pin->coinDirZ * (pin->coinDist));
        if (coinZ < -5200.0f) {
            coinZ = -5200.0f;
        }
        Hu3DModelPosSet(obj->model[7], coinX, coinY, coinZ);
        Hu3DModelCameraSet(obj->model[7], bowlOver_PinView);
        bowlOver_CoinShadowSet(((u8 *) obj->model)[0x11], coinX, coinY, coinZ);
        Hu3DModelCameraSet(obj->model[8], bowlOver_PinView);
        pin->coinY[0] += pin->coinVelY;
        pin->coinVelY = pin->coinVelY - 1.12f;
        pin->coinDist = (pin->coinDist + (pin->coinBounce * 5.0));
        if (pin->coinY[0] <= 0.0f) {
            pin->coinY[0] = 0.0f;
            pin->coinVelY = pin->coinBounce * 18.5;
            bounce = pin->coinBounce - 0.173;
            pin->coinBounce = bounce;
            if (bounce < 0.0f) {
                pin->coinBounce = 0.0f;
            }
        }
    }
}

// Loads a pin with a coin.
void bowlOver_CoinPinCreate(omObjData *obj, u16 place, s8 pin) {
    BallWork *work;
    s32 placeNo;

    obj->model[0] = LoadFormFile(0x230006, 0x699);
    obj->model[1] = ModelRead2(6, 0x699);
    obj->model[3] = LoadFormFile(0x19, 0x68D);
    obj->model[4] = LoadFormFile(0x1C, 0x68D);
    obj->model[5] = LoadFormFile(0x19, 0x68D);
    obj->model[6] = LoadFormFile(0x1C, 0x68D);
    obj->model[7] = HmfSprData[ReadImgPackand(0x21, 0x289, 8)].model;
    HmfModelObjAttrSet(obj->model[7], 0x70000000, 0x70000000);
    Hu3DModelScaleSet(obj->model[7], 2.0f, 2.0f, 2.0f);
    Hu3DModelAttrChange(obj->model[7], 4, 4);
    placeNo = place;
    obj->model[8] = Hu3DModelLink(obj->model[1]);
    Hu3DModelAttrChange(obj->model[8], 4, 4);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    Hu3DModelAttrChange(obj->model[5], 4, 4);
    Hu3DModelAttrChange(obj->model[6], 4, 4);
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    work->unk_00[4] = 1;
    obj->work[3] = pin;
    obj->trans.x = bowlOver_PinPos[placeNo].x;
    obj->trans.y = bowlOver_PinPos[placeNo].y;
    obj->trans.z = bowlOver_PinPos[placeNo].z;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    bowlOver_ShadowUpdate(obj);
    obj->func_ptr = bowlOver_CoinPinMain;
}

// Puts the pins in a random order.
void bowlOver_PinShuffle(void) {
    s16 i;
    u32 a;
    u32 b;
    u32 rnd;
    u16 temp;

    for (i = 0; i < 6; i++) {
        bowlOver_PinOrder[i] = i;
    }
    for (i = 0; i < 10; i++) {
        rnd = guRandom();
        a = rnd & 7;
        if (a >= 6) {
            a = (rnd >> 3) & 3;
        }
        b = (rnd >> 5) & 7;
        if (b >= 6) {
            b = (rnd >> 8) & 3;
        }
        temp = bowlOver_PinOrder[a];
        bowlOver_PinOrder[a] = bowlOver_PinOrder[b];
        bowlOver_PinOrder[b] = temp;
    }
}

// Loads the first player pin.
void bowlOver_PlayerPin1Init(omObjData *obj) {
    s32 dir;
    s32 file;

    dir = CharFileNoTbl[GwPlayer[bowlOver_PlayerNos[1]].character].motionDir;
    file = CharFileNoTbl[GwPlayer[bowlOver_PlayerNos[1]].character].model[0];
    bowlOver_Coins[bowlOver_PlayerNos[1]] = GwPlayer[bowlOver_PlayerNos[1]].coins;
    bowlOver_PlayerPinCreate(obj, dir, file, bowlOver_PlayerNos[1], *bowlOver_PinOrder, 0);
}

// Loads the second player pin.
void bowlOver_PlayerPin2Init(omObjData *obj) {
    s32 dir;
    s32 file;

    dir = CharFileNoTbl[GwPlayer[bowlOver_PlayerNos[2]].character].motionDir;
    file = CharFileNoTbl[GwPlayer[bowlOver_PlayerNos[2]].character].model[0];
    bowlOver_Coins[bowlOver_PlayerNos[2]] = GwPlayer[bowlOver_PlayerNos[2]].coins;
    bowlOver_PlayerPinCreate(obj, dir, file, bowlOver_PlayerNos[2], bowlOver_PinOrder[1], 1);
}

// Loads the third player pin.
void bowlOver_PlayerPin3Init(omObjData *obj) {
    s32 dir;
    s32 file;

    dir = CharFileNoTbl[GwPlayer[bowlOver_PlayerNos[3]].character].motionDir;
    file = CharFileNoTbl[GwPlayer[bowlOver_PlayerNos[3]].character].model[0];
    bowlOver_Coins[bowlOver_PlayerNos[3]] = GwPlayer[bowlOver_PlayerNos[3]].coins;
    bowlOver_PlayerPinCreate(obj, dir, file, bowlOver_PlayerNos[3], bowlOver_PinOrder[2], 2);
}

// Loads the first other pin.
void bowlOver_CoinPin1Init(omObjData *obj) {
    bowlOver_CoinPinCreate(obj, bowlOver_PinOrder[3], 3);
}

// Loads the second other pin.
void bowlOver_CoinPin2Init(omObjData *obj) {
    bowlOver_CoinPinCreate(obj, bowlOver_PinOrder[4], 4);
}

// Loads the third other pin.
void bowlOver_CoinPin3Init(omObjData *obj) {
    bowlOver_CoinPinCreate(obj, bowlOver_PinOrder[5], 5);
}
