// Box Mountain Mayhem: the coins that lie on the ground, and what they hit.
#include "common.h"
#include "BoxMountainMayhem.h"

// Lets a coin fly from a place.
void boxMountainMayhem_CoinStart(omObjData *obj, Vec3f *pos, f32 angle) {
    CoinWork *work;
    CoinData *coin;

    if (obj != NULL) {
        work = obj->data;
        coin = work->coin;
        MgObjTransSet((s32) obj, pos->x, pos->y, pos->z);
        work->angle = HuAngleWrap(angle);
        work->speed = 13.5f;
        work->isActive = 1;
        coin->velY = 5.0f;
        coin->gravity = -0.8f;
        work->unk_38 = 0;
        work->wallTimer = 0xA;
        work->isHidden = 1;
    }
}

// Finds the nearest coin and returns how many there are.
s32 boxMountainMayhem_NearestCoinGet(Vec3f *pos, Vec3f *coinPos, f32 *minDist) {
    f32 dz;
    f32 dx;
    f32 dist;
    f32 dy;
    omObjData *coin;
    s32 i;
    s32 num;

    num = 0;
    *minDist = 6.4e7f;
    for (i = 0; i < 0xC; i++) {
        coin = boxMountainMayhem_CoinObjs[i];
        if ((coin != NULL) && (((u8 *) coin->data)[0x54] != 0)) {
            dx = pos->x - coin->trans.x;
            dy = pos->y - coin->trans.y;
            dz = pos->z - coin->trans.z;
            dist = (dx * dx) + (dy * dy) + (dz * dz);
            num++;
            if (dist < *minDist) {
                *minDist = dist;
                coinPos->x = coin->trans.x;
                coinPos->y = coin->trans.y;
                coinPos->z = coin->trans.z;
            }
        }
    }
    return num;
}

// Returns 0 when all coins have been thrown and picked up.
s32 boxMountainMayhem_CoinLeftGet(void) {
    omObjData *coin;
    s32 left;
    s32 usedNum;
    s32 coinNum;
    s32 i;

    if (_CheckFlag(FLAG_ISLAND) != 0) {
        coinNum = 0xC;
    } else {
        coinNum = 6;
    }
    usedNum = boxMountainMayhem_CoinUsedNum;
    left = usedNum < coinNum;
    for (i = 0; i < coinNum; i++) {
        coin = boxMountainMayhem_CoinObjs[i];
        if (coin != NULL) {
            left += ((u8 *) coin->data)[0x54] != 0;
        }
    }
    return left;
}

// Keeps a coin out of the walls and the stacks. Returns the height of the ground; the flags tell what was hit.
f32 boxMountainMayhem_StackHitCheck(omObjData *obj, Vec *pos, f32 radius, s32 *flags) {
    typedef struct { omObjData *box[4]; } BoxRow;
    FloorWork *floor;
    omObjData *box;
    f32 x;
    f32 y;
    f32 z;
    f32 ground;
    f32 x0;
    f32 x1;
    f32 z0;
    f32 z1;
    f32 ex0;
    f32 ex1;
    f32 ez0;
    f32 ez1;
    f32 dy;
    f32 dx;
    f32 dz;
    f32 nx;
    f32 nz;
    s32 hit;
    s32 i;
    s32 flag;
    s32 kind;
    s32 j;
    s32 iMin;
    s32 iMax;
    s32 jMin;
    s32 jMax;

    flag = 0;
    ((u8 *) obj->data)[0x53] = 0xFF;
    x = pos->x;
    y = pos->y;
    z = pos->z;
    box = boxMountainMayhem_StageObj;
    floor = box->data;
    ground = floor->top;
    if (floor->flag & 8) {
        if (y <= ground) {
            flag = 1;
            y = ground;
        }
        ex0 = radius + floor->x0;
        ex1 = floor->x1 - radius;
        if (x < ex0) {
            flag |= 2;
            x = ex0;
        }
        if (x > ex1) {
            flag |= 4;
            x = ex1;
        }
        ez0 = radius + floor->z0;
        ez1 = floor->z1 - radius;
        if (z < ez0) {
            flag |= 8;
            z = ez0;
        }
        if (z > ez1) {
            flag |= 0x10;
            z = ez1;
        }
    }
    iMin = (s32) ((750.0f - x - radius) / 150.0f) - 1;
    iMin = (iMin < 0) ? 0 : iMin;
    iMax = (s32) ((750.0f - x + radius) / 150.0f) + 1;
    if (iMax >= 4) {
        iMax = 3;
    }
    jMin = (s32) ((z + 750.0f - radius) / 150.0f) - 1;
    jMin = (jMin < 0) ? 0 : jMin;
    jMax = (s32) ((z + 750.0f + radius) / 150.0f) + 1;
    if (jMax >= 4) {
        jMax = 3;
    }
    for (j = jMin; j <= jMax; j++) {
        for (i = iMin; i <= iMax; i++) {
            box = ((BoxRow *) boxMountainMayhem_StackObjs + j)->box[i];
            if (box == NULL || box->work[0] == 0) {
                continue;
            }
            floor = box->data;
            if (!(floor->flag & 0x10) || floor->top <= 0.0f) {
                continue;
            }
            hit = 0;
            x0 = floor->x0 + box->trans.x;
            x1 = floor->x1 + box->trans.x;
            if (x1 < x0) {
                dx = x1;
                x1 = x0;
                x0 = dx;
            }
            z0 = floor->z0 + box->trans.z;
            z1 = floor->z1 + box->trans.z;
            if (z1 < z0) {
                dz = z1;
                z1 = z0;
                z0 = dz;
            }
            dy = y - floor->top;
            ex0 = x0 - radius;
            ex1 = x1 + radius;
            ez0 = z0 - radius;
            ez1 = z1 + radius;
            if (((x0 < x) & (x < x1)) && ((z0 < z) & (z < z1))) {
                kind = 3;
            } else if (((ex0 < x) & (x < ex1)) && ((ez0 < z) & (z < ez1))) {
                kind = 2;
            } else {
                kind = 0;
            }
            if (dy > 5.0) {
                if ((kind & 1) && ground < floor->top) {
                    ground = floor->top;
                }
            } else if (dy >= -35.0f) {
                if (kind & 2) {
                    y = floor->top;
                    flag |= 1;
                    if (ground < y) {
                        ground = y;
                    }
                }
            } else if (!(kind & 1)) {
                if (kind & 2) {
                    nx = x;
                    nz = z;
                    dx = dz = -1.0f;
                    if (x < x0) {
                        hit |= 4;
                        nx = ex0;
                        dx = x0 - x;
                    } else if (x > x1) {
                        hit |= 2;
                        dx = x - x1;
                        nx = ex1;
                    }
                    if (z < z0) {
                        hit |= 0x10;
                        nz = ez0;
                        dz = z0 - z;
                    } else if (z > z1) {
                        hit |= 8;
                        dz = z - z1;
                        nz = ez1;
                    }
                    if ((dx > 0.0f) & (dz > 0.0f)) {
                        dx = box->trans.x - ex0;
                        dz = box->trans.z - z0;
                        ex1 = dx * dx + dz * dz;
                        dx = box->trans.x - x;
                        dz = box->trans.z - z;
                        ez1 = dx * dx + dz * dz;
                        if (ez1 < ex1) {
                            x1 = kmc_sqrtf(ex1);
                            z1 = kmc_sqrtf(ez1);
                            if (z1 != 0.0f) {
                                x1 /= z1;
                                x = box->trans.x - dx * x1;
                                z = box->trans.z - dz * x1;
                            } else {
                                x = nx;
                                z = nz;
                            }
                        } else {
                            hit &= ~0x1E;
                        }
                    } else {
                        x = nx;
                        z = nz;
                    }
                }
            }
            flag |= hit;
        }
    }
    *flags = flag;
    pos->x = x;
    pos->y = y;
    pos->z = z;
    return ground;
}

// A coin flies and bounces off the walls.
void boxMountainMayhem_CoinMain(omObjData *obj) {
    Vec pos;
    s32 hit;
    f32 *work;
    f32 *coin;
    f32 speed;
    f32 angle;
    f32 ground;
    s32 kind;
    s16 shadow;

    work = obj->data;
    coin = ((f32 **) work)[0x1A];
    if ((mgPlayStat == 1) && (((u8 *) work)[0x54] != 0)) {
        if (((s32 *) work)[0x18] != 0) {
            MgPlayerModelDispSet((s32) obj, 0, 1);
            MgPlayerModelDispSet((s32) obj, 1, 1);
            (work)[0x18] = 0;
        }
        pos.x = obj->trans.x;
        pos.y = obj->trans.y;
        pos.z = obj->trans.z;
        pos.y += coin[0];
        angle = work[0xF];
        speed = work[0x10];
        if (speed > 9.0f) {
            speed -= 0.8f;
            if (speed < 9.0f) {
                speed = 9.0f;
            }
            work[0x10] = speed;
        }
        pos.x += sindf(angle) * speed;
        pos.z += cosdf(angle) * speed;
        ground = boxMountainMayhem_StackHitCheck(obj, &pos, work[0x12], &hit);
        if (hit & 1) {
            coin[0] = 0.0f;
            if (!(boxMountainMayhem_LastHit & 1)) {
                PlaySound(0x108);
            }
        } else {
            coin[0] += coin[1];
            if (coin[0] > 35.0f) {
                coin[0] = 35.0f;
            } else if (coin[0] < -35.0f) {
                coin[0] = -35.0f;
            }
        }
        if (((s32 *) work)[0x17] != 0) {
            ((s32 *) work)[0x17] -= 2;
            if (((s32 *) work)[0x17] < 0) {
                (work)[0x17] = 0;
            }
        }
        if (((s32 *) work)[0x17] == 0) {
            if (hit & 0x1E) {
                kind = 0;
                if (hit & 6) {
                    kind |= 1;
                }
                if (hit & 0x18) {
                    kind |= 2;
                }
                switch (kind) {
                case 2:
                    angle += 180.0f;
                case 1:
                    angle = 0.0f - angle;
                    break;
                case 3:
                    angle += 180.0f;
                    break;
                }
                if (angle > 180.0f) {
                    angle -= 360.0f;
                } else if (angle < -180.0f) {
                    angle += 360.0f;
                }
            }
        }
        obj->trans.x = pos.x;
        obj->trans.y = pos.y;
        obj->trans.z = pos.z;
        work[0xF] = angle;
        boxMountainMayhem_LastHit = hit;
        shadow = obj->model[1];
        if ((shadow != 0) & (ground != -10000.0f)) {
            Hu3DModelPosSet(shadow, pos.x, ground, pos.z);
            if (fabs(pos.y - ground) < 50.0) {
                Hu3DModelScaleSet(shadow, 0.8f, 0.8f, 0.8f);
            } else {
                Hu3DModelScaleSet(shadow, 0.6f, 0.6f, 0.6f);
            }
        }
    }
}
