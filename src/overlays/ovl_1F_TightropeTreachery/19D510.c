// Tightrope Treachery: the three who shoot, and their balls.
#include "common.h"
#include "TightropeTreachery.h"

extern s16 tightropeTreachery_BallModels[2];
extern f32 tightropeTreachery_RopeSway2;
extern s8 tightropeTreachery_IsShaking;
extern s16 tightropeTreachery_ShakeTimer;
extern s8 tightropeTreachery_IsBallSoundDone[];
extern s16 tightropeTreachery_BallSprite1[1];
extern s16 tightropeTreachery_BallSprite2[1];
extern s16 tightropeTreachery_BallSprite3[1];
extern u16 tightropeTreachery_BallCount;

typedef struct ShooterState {
    char unk_00[0x2A];
    s16 hitTime;
    char unk_2C[0x11];
    s8 player;
} ShooterState;
void omVibrate(s16 player, s16 duration, s16 off, s16 on);

// Returns 1 if a ball hits one of the three; that one blinks and cannot move for a while.
s8 tightropeTreachery_BallShooterCheck(omObjData *obj) {
    omObjData *other;
    ShooterState *cloud;
    f32 dx;
    f32 dy;
    f32 dz;
    s8 hit = 0;
    s8 i;

    for (i = 0; i < 3; i++) {
        other = tightropeTreachery_ShooterObjs[i];
        if (other == obj) {
            continue;
        }
        if (other == NULL) {
            continue;
        }
        dx = obj->trans.x - other->trans.x;
        dy = obj->trans.y - other->trans.y;
        dz = obj->trans.z - other->trans.z;
        if (dx * dx + dy * dy + dz * dz < 12100.0f) {
            cloud = (ShooterState *)((unkGlobalStruct_00 *)other->data)->unk_E4;
            cloud->hitTime = 50;
            omVibrate(cloud->player, 30, 0, 30);
            hit = 1;
            break;
        }
    }
    return hit;
}

typedef struct Ball {
               s8 active;
               s8 isFlying;
               u16 no;
               s16 effects[3];
               f32 angle;
               Vec dir;
               Vec pos;
               f32 velY;
               s32 timer;
               f32 speed;
} Ball;
extern Ball tightropeTreachery_Balls[3];

// Clears the data of the balls, and gives the three their places at random.
void tightropeTreachery_BallClear(void) {
    s16 i;
    u32 random;
    u16 index1;
    u16 index2;
    u8 temp;

    for (i = 0; i < 3; i++) {
        tightropeTreachery_Balls[i].active = 0;
    }
    for (i = 0; i < 8; i++) {
        tightropeTreachery_BallModels[i] = -1;
    }
    for (i = 0; i < 3; i++) {
        tightropeTreachery_CloudModels[i] = -1;
    }
    i = 0;
    tightropeTreachery_RandNext();
    tightropeTreachery_RandNext();
    for (; i < 4; i++) {
        tightropeTreachery_PlaceOrder[i] = i;
    }
    for (i = 0; i < 10; i++) {
        random = tightropeTreachery_RandNext();
        index1 = (random >> 16) & 3;
        index2 = random & 3;
        temp = tightropeTreachery_PlaceOrder[index1];
        tightropeTreachery_PlaceOrder[index1] = tightropeTreachery_PlaceOrder[index2];
        tightropeTreachery_PlaceOrder[index2] = temp;
    }
}

// Shoots a ball toward where the player looks.
void tightropeTreachery_BallShoot(omObjData *obj) {
    BallData *ball;
    f32 dz;
    f32 dist;
    f32 dx;
    omObjData *shooter;
    s16 i;

    ball = ((BallItemWork *) obj->data)->ball;
    shooter = tightropeTreachery_ShooterObjs[ball->no];
    for (i = 0; i < 3; i++) {
        if (obj != NULL) {
            Hu3DModelAttrChange(obj->model[i], 4, 0);
            Hu3DModelAttrChange(obj->model[1], 4, 4);
        }
    }
    ball->velY = 0.0f;
    ball->timer = 0;
    ball->angle = shooter->rot.y;
    ball->dirX = sindf(ball->angle);
    ball->dirY = 0;
    ball->dirZ = cosdf(ball->angle);
    ball->x = shooter->trans.x;
    ball->y = shooter->trans.y;
    ball->z = shooter->trans.z;
    ball->x += ball->dirX * 100.0f;
    ball->y += 50.0f;
    ball->z += ball->dirZ * 100.0f;
    obj->trans.x = ball->x;
    obj->trans.y = ball->y;
    obj->trans.z = ball->z;
    dx = ball->x - (*MgPlayerObjs)->trans.x;
    dz = ball->z - (*MgPlayerObjs)->trans.z;
    dist = sqrtf((dx * dx) + (dz * dz)) / 20.0f;
    ball->speed = (dist + (guRandom() % 10)) - 5.0f;
    HmfSprFrameSet(ball->effect1, 0);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y, obj->trans.z);
    ball->isFlying = 1;
}

typedef struct MgItemWork {
               u8 floorFlags[0x21];
               u8 sprites[0x13];
               f32 height;
               f32 velY;
               f32 rotY;
               f32 speed;
               f32 unk44;
               f32 radius;
               f32 unk4C;
               u16 flags;
               u8 type;
               s8 floorNo;
               u8 active;
               u8 sprModel;
               s16 no;
               f32 slip;
    s32 timer;
    s32 lifeTime;
    omObjData *holder;
    s32 *work;
} MgItemWork;
void HmfSprFrameSet(s16 spr, u16 frame);
s8 tightropeTreachery_BallShooterCheck(omObjData *obj);

// Moves a ball; it ends in the water, on the rope or on one of the three.
void tightropeTreachery_BallMove(omObjData *obj) {
    unkGlobalStruct_00 *walker = MgPlayerObjs[0]->data;
    Ball *ball = (Ball *)((MgItemWork *)obj->data)->work;
    f32 ropeX;
    s16 i;
    s8 isRopeHit;

    if (ball != NULL) {
        for (i = 0; i < 3; i++) {
            ((f32 *)&ball->pos)[i] += ((f32 *)&ball->dir)[i] * ball->speed;
        }
    }
    ball->pos.y += ball->velY + 108.0f;
    obj->trans.x = ball->pos.x;
    obj->trans.y = ball->pos.y;
    obj->trans.z = ball->pos.z;
    ball->velY -= 10.0f;
    for (i = 0; i < 3; i++) {
        Hu3DModelPosSet(obj->model[i], ball->pos.x, ball->pos.y, ball->pos.z);
    }
    isRopeHit = 0;
    if (obj->trans.y < -650.0f) {
        PlaySound(683);
        ball->active = 0;
        ball->isFlying = 0;
        for (i = 0; i < 6; i++) {
            Hu3DModelAttrChange(obj->model[i], 0x4, 0x4);
        }
        HmfSprFrameSet(ball->effects[1], 0);
        Hu3DModelAttrChange(obj->model[4], 0x4, 0);
        isRopeHit = 0;
        Hu3DModelPosSet(obj->model[4], obj->trans.x, obj->trans.y, obj->trans.z);
        obj->trans.x = obj->trans.y = obj->trans.z = 1000.0f;
    }
    ropeX = tightropeTreachery_Wind.x * 70.0f * cosdf((obj->trans.z - -1100.0f + 2500.0f) * 90.0 / 5000.0) + tightropeTreachery_RopeSway2;
    if (obj->trans.x < ropeX + 75.0f && obj->trans.x > ropeX + -75.0f && obj->trans.y < -30.0f && obj->trans.y > -125.0) {
        isRopeHit = 1;
    }
    if (isRopeHit == 1 || tightropeTreachery_BallShooterCheck(obj) == 1) {
        PlaySound(684);
        ball->active = 0;
        ball->isFlying = 0;
        for (i = 0; i < 6; i++) {
            Hu3DModelAttrChange(obj->model[i], 0x4, 0x4);
        }
        HmfSprFrameSet(ball->effects[2], 0);
        Hu3DModelAttrChange(obj->model[5], 0x4, 0);
        Hu3DModelPosSet(obj->model[5], obj->trans.x, obj->trans.y, obj->trans.z);
        if (isRopeHit == 1) {
            if (tightropeTreachery_IsFallen == 0) {
                omVibrate(walker->unk_58, 20, 0, 20);
            }
            tightropeTreachery_IsShaking = 1;
            tightropeTreachery_ShakeTimer = 0;
        }
        obj->trans.x = obj->trans.y = obj->trans.z = 1000.0f;
    }
}

typedef struct BallState {
    s8 state;
    s8 hit;
    u16 no;
    char unk_04[0x28];
    s32 time;
} BallState;
typedef struct BallObjWork {
    char unk_00[0x68];
    BallState *ball;
} BallObjWork;
void tightropeTreachery_BallMove(omObjData *obj);

// Runs a ball every frame: shoots it, then moves it.
void tightropeTreachery_BallMain(omObjData *obj) {
    BallState *ball = ((BallObjWork *)obj->data)->ball;
    s32 no = ball->no;

    if (ball->state == 1) {
        if (ball->hit == 0) {
            if (ball->time >= 30) {
                tightropeTreachery_IsBallSoundDone[no] = 0;
                tightropeTreachery_BallShoot(obj);
                return;
            }
        } else {
            if (tightropeTreachery_IsBallSoundDone[ball->no] == 0) {
                PlaySound(682);
                tightropeTreachery_IsBallSoundDone[ball->no] = 1;
            }
            tightropeTreachery_BallMove(obj);
        }
        ball->time++;
    }
}

void HmfSprAttrChange(s16 spr, s32 clearBits, s32 setBits);
void tightropeTreachery_BallMain(omObjData *obj);

// Loads a ball and its effects.
void tightropeTreachery_BallCreate(omObjData *obj) {
    MgItemWork *work;
    s16 effects[3];
    void *file;
    u16 effect;
    s16 i;

    obj->data = HuMemAllocTag(sizeof(MgItemWork), 31000);
    memset(obj->data, 0, sizeof(MgItemWork));
    work = obj->data;
    if (tightropeTreachery_BallModels[0] < 0) {
        obj->model[0] = ModelRead(0x320004, 0x299);
        tightropeTreachery_BallModels[0] = obj->model[0];
        obj->model[1] = ModelRead2(6, 0x699);
        tightropeTreachery_BallModels[1] = obj->model[1];
        Hu3DModelAttrChange(obj->model[1], 0x4, 0x4);
    } else {
        obj->model[0] = Hu3DModelLink(tightropeTreachery_BallModels[0]);
        obj->model[1] = Hu3DModelLink(tightropeTreachery_BallModels[1]);
    }
    HmfModelObjAttrSet(obj->model[0], 0x70000000, 0x70000000);
    MgObjSpriteModelAdd(obj, 2, 0x25, 0x289, 8);
    if (tightropeTreachery_BallSprite1[0] < 0) {
        file = DataRead(38);
        effect = HmfSprModelCreate(file, 0x1E99, 8);
        HuMemDirectFree(file);
        obj->model[3] = HmfSprData[effect].model;
        effects[0] = effect;
        tightropeTreachery_BallSprite1[0] = effect;
    } else {
        effect = HmfSprModelCreate((void *)-1, 0x1E99, 8);
        HmfSprData[effect].texture = HmfSprData[tightropeTreachery_BallSprite1[0]].texture;
        obj->model[3] = HmfSprData[effect].model;
        effects[0] = effect;
    }
    HmfModelObjAttrSet(obj->model[3], 0x70000000, 0x70000000);
    HmfSprAttrChange(effects[0], 0x4, 0x4);
    Hu3DModelScaleSet(obj->model[3], 3.5f, 3.5f, 3.5f);
    Hu3DModelAttrChange(obj->model[3], 0x4, 0x4);
    if (tightropeTreachery_BallSprite2[0] < 0) {
        file = DataRead(37);
        effect = HmfSprModelCreate(file, 0x1E99, 8);
        HuMemDirectFree(file);
        HmfSprAlphaSet(effect, 150);
        obj->model[4] = HmfSprData[effect].model;
        effects[1] = effect;
        tightropeTreachery_BallSprite2[0] = effect;
    } else {
        effect = HmfSprModelCreate((void *)-1, 0x1E99, 8);
        HmfSprAlphaSet(effect, 150);
        HmfSprData[effect].texture = HmfSprData[tightropeTreachery_BallSprite2[0]].texture;
        obj->model[4] = HmfSprData[effect].model;
        effects[1] = effect;
    }
    HmfModelObjAttrSet(obj->model[4], 0x70000000, 0x70000000);
    HmfSprAttrChange(effects[1], 0x4, 0x4);
    Hu3DModelScaleSet(obj->model[4], 11.0f, 11.0f, 11.0f);
    Hu3DModelAttrChange(obj->model[4], 0x4, 0x4);
    if (tightropeTreachery_BallSprite3[0] < 0) {
        file = DataRead(38);
        effect = HmfSprModelCreate(file, 0x1E99, 8);
        HuMemDirectFree(file);
        obj->model[5] = HmfSprData[effect].model;
        effects[2] = effect;
        tightropeTreachery_BallSprite3[0] = effect;
    } else {
        effect = HmfSprModelCreate((void *)-1, 0x1E99, 8);
        HmfSprData[effect].texture = HmfSprData[tightropeTreachery_BallSprite3[0]].texture;
        obj->model[5] = HmfSprData[effect].model;
        effects[2] = effect;
    }
    HmfModelObjAttrSet(obj->model[5], 0x70000000, 0x70000000);
    HmfSprAttrChange(effects[2], 0x4, 0x4);
    Hu3DModelScaleSet(obj->model[5], 5.0f, 5.0f, 5.0f);
    Hu3DModelAttrChange(obj->model[5], 0x4, 0x4);
    for (i = 0; i < 6; i++) {
        Hu3DModelAttrChange(obj->model[i], 0x4, 0x4);
        obj->trans.x = obj->trans.y = obj->trans.z = 1000.0f;
    }
    work->unk44 = 0.1f;
    work->radius = 18.0f;
    work->height = 50.0f;
    work->rotY = 0.0f;
    work->type = 7;
    work->timer = 0;
    work->lifeTime = 0;
    work->active = 1;
    tightropeTreachery_Balls[tightropeTreachery_BallCount].active = 0;
    tightropeTreachery_Balls[tightropeTreachery_BallCount].no = tightropeTreachery_BallCount;
    tightropeTreachery_Balls[tightropeTreachery_BallCount].isFlying = 0;
    tightropeTreachery_Balls[tightropeTreachery_BallCount].timer = 30;
    for (i = 0; i < 3; i++) {
        tightropeTreachery_Balls[tightropeTreachery_BallCount].effects[i] = effects[i];
    }
    work->work = (s32 *)&tightropeTreachery_Balls[tightropeTreachery_BallCount];
    tightropeTreachery_BallCount++;
    obj->func_ptr = tightropeTreachery_BallMain;
}

void tightropeTreachery_BallCreate(omObjData *obj);

// Makes the first ball.
void tightropeTreachery_Ball1Init(omObjData *obj) {
    tightropeTreachery_BallCreate(obj);
}

// Makes the second ball.
void tightropeTreachery_Ball2Init(omObjData *obj) {
    tightropeTreachery_BallCreate(obj);
}

// Makes the third ball.
void tightropeTreachery_Ball3Init(omObjData *obj) {
    tightropeTreachery_BallCreate(obj);
}

// Moves one of the three and pushes that one away from the others.
void tightropeTreachery_ShooterPush(omObjData *obj, f32 moveX, f32 moveZ) {
    Shooter *work;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 rest;
    s16 i;

    work = ((ShooterWork *) obj->data)->shooter;
    for (i = 0; i < 3; i++) {
        if ((obj != (tightropeTreachery_ShooterObjs)[i]) && ((tightropeTreachery_ShooterObjs)[i] != NULL)) {
            dx = (moveX + obj->trans.x) - (tightropeTreachery_ShooterObjs)[i]->trans.x;
            dz = (moveZ + obj->trans.z) - (tightropeTreachery_ShooterObjs)[i]->trans.z;
            dist = sqrtf((dx * dx) + (dz * dz));
            if (dist < 280.0f) {
                work->comStickAngle += 5.0f;
                if (dist != 0.0f) {
                    rest = 280.0f - dist;
                    obj->trans.x += moveX - (moveX - ((dx / dist) * rest));
                    obj->trans.z += moveZ - (moveZ - ((dz / dist) * rest));
                }
            } else {
                obj->trans.x += moveX;
                obj->trans.z += moveZ;
            }
        }
    }
}

// Moves one of the three with the stick and the wind, and shoots with A.
void tightropeTreachery_ShooterMove(omObjData *obj) {
    f32 move[2];
    f32 moveX;
    f32 moveZ;
    Shooter *shooter = ((ShooterWork *) obj->data)->shooter;
    f32 stickX;
    f32 stickY;
    f32 angle;
    f32 dist;
    f32 distSq;
    f32 diff;
    f32 speed;
    f32 dx;
    f32 dz;
    s16 i;

    moveX = moveZ = stickY = stickX = 0.0f;
    shooter->isLocked = 0;
    if (shooter->hitTimer != 0) {
        if (shooter->hitTimer & 1) {
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            Hu3DModelAttrChange(obj->model[1], 4, 0);
        } else {
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            Hu3DModelAttrChange(obj->model[1], 4, 4);
        }
        shooter->hitTimer--;
        shooter->isLocked = 1;
    } else {
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        Hu3DModelAttrChange(obj->model[1], 4, 0);
    }
    if (shooter->bobDir == 1) {
        shooter->bobAngle++;
        if (shooter->bobAngle > 8) {
            shooter->bobDir = 0;
        }
    } else {
        shooter->bobAngle--;
        if (shooter->bobAngle < -8) {
            shooter->bobDir = 1;
        }
    }
    obj->rot.x = shooter->bobAngle * 0.4166666;
    if (obj->rot.x < 0.0f) {
        obj->rot.x += 360.0f;
    }
    if (obj->rot.x > 360.0f) {
        obj->rot.x -= 360.0f;
    }
    Hu3DModelRotSet(obj->model[1], shooter->bobAngle, 0.0f, 0.0f);
    if (mgPlayStat != 1) {
        shooter->isLocked = 1;
    }
    if (tightropeTreachery_IsWaiting == 1) {
        shooter->isLocked = 1;
    }
    if (shooter->isLocked == 0) {
        stickX = ContStkX[shooter->padNo];
        stickY = ContStkY[shooter->padNo];
    }
    distSq = stickX * stickX;
    dist = distSq + stickY * stickY;
    moveX = moveZ = 0.0f;
    if (dist > 100.0f) {
        angle = atan2df(stickX, -stickY);
        diff = angle - shooter->angle;
        if (((diff < 0.0f) ? -diff : diff) >= 180.0f) {
            diff = (diff <= 0.0f) ? diff + 360.0f : diff - 360.0f;
        }
        if (((diff < 0.0f) ? -diff : diff) < 20.0f) {
            shooter->angle += diff;
        } else {
            shooter->angle += (diff <= 0.0f) ? -20.0f : 20.0f;
        }
        obj->rot.y = shooter->angle;
        if (shooter->angle - angle < 5.0) {
            if (shooter->straightTimer++ > 30) {
                speed = 3.0f;
            } else {
                speed = 1.0f;
            }
        } else {
            shooter->straightTimer = 0;
            speed = 1.0f;
        }
        moveX += sindf(obj->rot.y) * 3.0f * speed;
        moveZ += cosdf(obj->rot.y) * 3.0f * speed;
    }
    obj->rot.y = shooter->angle;
    if (shooter->isResultMotion != 1) {
        switch (tightropeTreachery_Result) {
        case 1:
            Hu3DMotionCopy(obj->model[0], obj->motion[2]);
            ContStkX[shooter->padNo] = 0;
            ContStkY[shooter->padNo] = 0;
            shooter->angle = 0.0f;
            shooter->isResultMotion = 1;
            break;
        case 2:
            Hu3DMotionCopy(obj->model[0], obj->motion[2]);
            ContStkX[shooter->padNo] = 0;
            ContStkY[shooter->padNo] = 0;
            shooter->angle = 0.0f;
            shooter->isResultMotion = 1;
            break;
        case 3:
            Hu3DMotionCopy(obj->model[0], obj->motion[1]);
            ContStkX[shooter->padNo] = 0;
            ContStkY[shooter->padNo] = 0;
            shooter->angle = 0.0f;
            shooter->isResultMotion = 1;
            break;
        }
    }
    moveX += sindf(obj->rot.y) * 0.5f;
    moveZ += cosdf(obj->rot.y) * 0.5f;
    for (i = 0; i < 2; i++) {
        if (((((f32 *) shooter)[i] < 0.0f) ? -((f32 *) shooter)[i] : ((f32 *) shooter)[i]) > 30.0f) {
            if (((f32 *) shooter)[i] < 0.0f) {
                move[i] = ((f32 *) shooter)[i] + 30.0f;
                ((f32 *) shooter)[i] = -30.0f;
            } else {
                move[i] = ((f32 *) shooter)[i] - 30.0f;
                ((f32 *) shooter)[i] = 30.0f;
            }
        }
        move[i] = ((f32 *) shooter)[i] * 0.1f;
        ((f32 *) shooter)[i] *= 0.9f;
        ((f32 *) shooter)[i] += ((f32 *) &tightropeTreachery_Wind)[i];
    }
    dist = move[0];
    moveX += dist;
    dist = move[1];
    moveZ += dist;
    tightropeTreachery_AreaLimit(obj, &moveX, &moveZ);
    tightropeTreachery_ShooterPush(obj, moveX, moveZ);
    dx = sindf(obj->rot.y) * 10.0f;
    dz = cosdf(obj->rot.y) * 10.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x - dx, obj->trans.y - 80.0f, obj->trans.z - dz);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    if (shooter->isLocked == 0 && (ContBtnTrg[shooter->padNo] & A_BUTTON) && tightropeTreachery_Balls[shooter->no].active == 0) {
        tightropeTreachery_Balls[shooter->no].active = 1;
    }
}

// Runs one of the three every frame. A computer player chooses a place around the walker, flies there, turns to the walker and shoots.
void tightropeTreachery_ShooterMain(omObjData *obj) {
    Shooter *shooter = ((ShooterWork *) obj->data)->shooter;
    f32 dx;
    f32 dz;
    f32 x;
    f32 z;
    f32 angle;
    s16 i;
    s32 time = 0;

    if (GwPlayer[shooter->playerNo].flags & 1) {
        shooter->comButtons = 0;
        if (shooter->isComPlaceSet == 0) {
            shooter->comPlace = tightropeTreachery_RandNext() & 3;
            if (tightropeTreachery_ComPlaces[shooter->comPlace].isTaken[0] == 1) {
                for (i = 0; i < 4; i++) {
                    if (tightropeTreachery_ComPlaces[i].isTaken[0] == 0) {
                        break;
                    }
                }
                if (i >= 4) {
                    shooter->comPlace = tightropeTreachery_RandNext() & 3;
                } else {
                    shooter->comPlace = i;
                }
            }
            tightropeTreachery_ComPlaces[shooter->comPlace].isTaken[0] = 1;
            shooter->comTimer = 0;
            shooter->unk_10 = 0;
            shooter->unk_14 = 0;
            shooter->isComAiming = 0;
            shooter->isComPlaceSet = 1;
        } else if (shooter->isComAiming == 0) {
            dx = sindf(tightropeTreachery_ComPlaces[shooter->comPlace].angle) * -885.0f;
            dz = cosdf(tightropeTreachery_ComPlaces[shooter->comPlace].angle) * -885.0f;
            x = dx + (*MgPlayerObjs)->trans.x;
            z = dz + (*MgPlayerObjs)->trans.z;
            dx = x - obj->trans.x;
            dz = z - obj->trans.z;
            shooter->comStickAngle = atan2df(dz, dx);
            if (shooter->comStickAngle < 0.0f) {
                shooter->comStickAngle += 360.0f;
            }
            dx = x - obj->trans.x;
            dz = z - obj->trans.z;
            if (dx * dx + dz * dz < 2500.0f) {
                shooter->isComAiming = 1;
                shooter->comTimer = 0;
                shooter->comAimError = guRandom() % 20 - 10;
                switch (GwPlayer[shooter->playerNo].cpu_difficulty) {
                case 0:
                    shooter->comAimError = guRandom() % 40 - 20;
                    break;
                case 1:
                    shooter->comAimError = guRandom() % 30 - 15;
                    break;
                case 2:
                    shooter->comAimError = guRandom() % 20 - 10;
                    break;
                case 3:
                    shooter->comAimError = 0.0f;
                    break;
                }
            }
        } else {
            dx = (*MgPlayerObjs)->trans.x - obj->trans.x;
            dz = (*MgPlayerObjs)->trans.z - obj->trans.z;
            angle = atan2df(dz, dx) + shooter->comAimError;
            if (angle < 0.0f) {
                angle += 360.0f;
            }
            if (angle > 360.0f) {
                angle -= 360.0f;
            }
            shooter->comStickAngle = angle;
            switch (GwPlayer[shooter->playerNo].cpu_difficulty) {
            case 0:
            case 1:
                time = 40;
                break;
            case 2:
            case 3:
                time = 80;
                break;
            }
            if (shooter->comTimer > time) {
                shooter->isComAiming = 0;
                shooter->isComPlaceSet = 0;
                tightropeTreachery_ComPlaces[shooter->comPlace].isTaken[0] = 0;
                shooter->comButtons &= 0x7FFF;
            } else if (shooter->comTimer > 10 && shooter->isComAiming == 1 && (shooter->comTimer & 0xF) == 0) {
                shooter->comButtons |= 0x8000;
            }
            shooter->comTimer++;
        }
        if (ContBtn[shooter->padNo] & 0x1000) {
            shooter->comButtons |= 0x1000;
        }
        ContBtn[shooter->padNo] = shooter->comButtons;
        ContBtnTrg[shooter->padNo] = shooter->comButtons & (shooter->comButtons ^ shooter->comOldButtons);
        shooter->comOldButtons = shooter->comButtons;
        if (shooter->comStickAngle < 0.0f) {
            ContStkX[shooter->padNo] = 0;
            ContStkY[shooter->padNo] = 0;
        } else {
            ContStkX[shooter->padNo] = cosdf(shooter->comStickAngle) * 80.0f;
            ContStkY[shooter->padNo] = -sindf(shooter->comStickAngle) * 80.0f;
        }
    }
    tightropeTreachery_ShooterMove(obj);
}

typedef struct ShooterBytes {
    /* 0x00 */ char unk_00[0x2C];
    /* 0x2C */ s8 unk_2C;
    /* 0x2D */ char unk_2D[0x7];
    /* 0x34 */ s8 unk_34;
} ShooterBytes;

// Loads one of the three.
void tightropeTreachery_ShooterCreate(omObjData *obj, s32 dir, s32 file, u16 playerNo, f32 x, f32 y, f32 z, s16 no) {
    ShooterWork *work;
    Shooter *shooter;
    s16 i;
    s32 random2;
    s32 random;
    ShooterBytes *bytes;

    obj->data = HuMemAllocTag(0xE8, 0x7918);
    memset(obj->data, 0, 0xE8);
    work = obj->data;
    shooter = work->shooter = &tightropeTreachery_Shooters[(u16) no];
    work->motionLockF = 0;
    work->speedScale = 1.0f;
    work->loopCount = -1;
    work->airSpeedScale = 0.5f;
    work->throwScale = 1.0f;
    work->cameraYaw = 0;
    MgPlayerRadiusSet(obj, 70.0f);
    MgPlayerHeightSet((s32) obj, 150.0f);
    MgPlayerPunchReachSet((s32) obj, 20.0f);
    MgPlayerFallSpeedSet((s32) obj, 1000.0f);
    shooter->padNo = GwPlayer[playerNo].port;
    shooter->playerNo = playerNo;
    shooter->velX = 0.0f;
    shooter->no = no;
    random = guRandom();
    random2 = random;
    if (random2 < 0) {
        random = random2 + 7;
    }
    shooter->bobAngle = random2 - ((random >> 3) * 8);
    shooter->bobDir = 1;
    shooter->isLocked = 0;
    shooter->isComPlaceSet = 0;
    shooter->comPlace = 0;
    shooter->comTimer = 0;
    shooter->isComAiming = 0;
    shooter->straightTimer = 0;
    shooter->isResultMotion = 0;
    shooter->comAimError = 0.0f;
    shooter->isComPlaceSet = 1;
    shooter->comPlace = tightropeTreachery_PlaceOrder[(u16) no];
    tightropeTreachery_ComPlaces->isTaken[(shooter->comPlace << 0x18) >> 0x15] = 1;
    obj->model[0] = LoadFormFile(dir | file, 0x299);
    if (*tightropeTreachery_CloudModels < 0) {
        obj->model[1] = LoadFormFile(0x320001, 0x299);
        *tightropeTreachery_CloudModels = obj->model[1];
    } else {
        obj->model[1] = Hu3DModelLink(*tightropeTreachery_CloudModels);
    }
    MotionRead(obj, 0, dir);
    guRandom();
    MotionRead(obj, 1, dir | 0x10);
    guRandom();
    MotionRead(obj, 2, dir | 0xF);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    shooter->angle = 0.0f;
    shooter->unk_3E = 0;
    for (i = 0; i < 8; i++) {
        bytes = (s32 *) ((s32) shooter + i);
        bytes->unk_2C = 0;
        bytes->unk_34 = 0;
    }
    shooter->comStickAngle = -1.0f;
    shooter->comButtons = 0;
    shooter->comOldButtons = 0;
    shooter->hitTimer = 0;
    obj->trans.x = x;
    obj->trans.y = y + 80.0f;
    obj->trans.z = z + 10.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], x, y, z);
    obj->func_ptr = tightropeTreachery_ShooterMain;
}

// Makes the first of the three.
void tightropeTreachery_Shooter1Init(omObjData *obj) {
    s32 playerNo = tightropeTreachery_PlayerNos[1];
    s32 dir = CharFileNoTbl[GwPlayer[playerNo].character].motionDir;
    s32 file = CharFileNoTbl[GwPlayer[playerNo].character].model[0];

    tightropeTreachery_ShooterCreate(obj, dir, file, playerNo, tightropeTreachery_ShooterPos[*tightropeTreachery_PlaceOrder].x, tightropeTreachery_ShooterPos[*tightropeTreachery_PlaceOrder].y, tightropeTreachery_ShooterPos[*tightropeTreachery_PlaceOrder].z, 0);
}

// Makes the second of the three.
void tightropeTreachery_Shooter2Init(omObjData *obj) {
    s32 playerNo = tightropeTreachery_PlayerNos[2];
    s32 dir = CharFileNoTbl[GwPlayer[playerNo].character].motionDir;
    s32 file = CharFileNoTbl[GwPlayer[playerNo].character].model[0];

    tightropeTreachery_ShooterCreate(obj, dir, file, playerNo, tightropeTreachery_ShooterPos[tightropeTreachery_PlaceOrder[1]].x, tightropeTreachery_ShooterPos[tightropeTreachery_PlaceOrder[1]].y, tightropeTreachery_ShooterPos[tightropeTreachery_PlaceOrder[1]].z, 1);
}

// Makes the third of the three.
void tightropeTreachery_Shooter3Init(omObjData *obj) {
    s32 playerNo = tightropeTreachery_PlayerNos[3];
    s32 dir = CharFileNoTbl[GwPlayer[playerNo].character].motionDir;
    s32 file = CharFileNoTbl[GwPlayer[playerNo].character].model[0];

    tightropeTreachery_ShooterCreate(obj, dir, file, playerNo, tightropeTreachery_ShooterPos[tightropeTreachery_PlaceOrder[2]].x, tightropeTreachery_ShooterPos[tightropeTreachery_PlaceOrder[2]].y, tightropeTreachery_ShooterPos[tightropeTreachery_PlaceOrder[2]].z, 2);
}
