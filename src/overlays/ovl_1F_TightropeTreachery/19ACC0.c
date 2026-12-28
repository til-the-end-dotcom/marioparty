// Tightrope Treachery: the rope, the wind, the water, and the fish that carries a fallen player away.
#include "common.h"
#include "TightropeTreachery.h"

extern f32 tightropeTreachery_RopeSway2; // copy of RopeSway
extern s8 tightropeTreachery_RopeSwayDir;
extern f32 tightropeTreachery_RopeSway;
extern f32 tightropeTreachery_RopeBounceTime;
extern f32 tightropeTreachery_RopeOldX;
extern f32 tightropeTreachery_RopeStepX;
extern s8 tightropeTreachery_IsWindBlowing;
extern s8 tightropeTreachery_IsWindWaiting;
extern s8 tightropeTreachery_IsWindSoundFading;
extern s32 tightropeTreachery_WindWaitTimer;
extern s32 tightropeTreachery_WindTime;
extern s8 tightropeTreachery_WindNewDir;
extern s32 tightropeTreachery_WindTimer;
extern s8 tightropeTreachery_IsWindSoundStarted;
extern s16 tightropeTreachery_WindSound;
extern s8 tightropeTreachery_WindSoundVol;
extern s8 tightropeTreachery_WindLastDir;
extern omObjData *tightropeTreachery_UnusedObjs[2][4]; // only cleared

void HuMemCopy(HmfSrcVtx *, void *, s32);
typedef struct RopeVec {
    s16 x;
    s16 y;
    s16 z;
} RopeVec;
extern RopeVec *tightropeTreachery_RopeSrcPos;

f32 tightropeTreachery_WaterScrollX = 0.0f;
f32 tightropeTreachery_WaterScrollY = 0.0f;
f32 D_800FE358_TightropeTreachery = 0.0f;
s8 tightropeTreachery_IsWindSoundOn = 0;
s8 tightropeTreachery_IsWindOff = 0; // set at the goal and when the game is over
f32 tightropeTreachery_WindAngles[] = { 45.0f, 90.0f, 135.0f, 225.0f, 270.0f, 315.0f, 0.0f };
s8 tightropeTreachery_WindDir = 6; // 6: no wind
f32 tightropeTreachery_WindPower = 0.0f;
f32 tightropeTreachery_RopeX = 0.0f; // where the rope is under the player
f32 tightropeTreachery_RopeY = 0.0f;
f32 tightropeTreachery_RopeOldX = 0.0f;
f32 tightropeTreachery_RopeStepX = 0.0f;
s8 tightropeTreachery_RopeSwayDir = 1;
f32 tightropeTreachery_RopeSway = 0.0f;
f32 tightropeTreachery_RopeBounceTime = 0.0f;
s8 tightropeTreachery_IsWindSoundStarted = 0;
s8 tightropeTreachery_IsWindSoundFading = 0;
s8 tightropeTreachery_WindSoundVol = 127;
s8 tightropeTreachery_IsWindBlowing = 0;
s8 tightropeTreachery_IsWindWaiting = 1;
s8 tightropeTreachery_WindNewDir = 6;
s8 tightropeTreachery_WindLastDir = 6;
s32 tightropeTreachery_WindTimer = 0;
s32 tightropeTreachery_WindTime = 0;
s32 tightropeTreachery_WindWaitTimer = 0;
Leaf tightropeTreachery_Leaves[4] = { 0 };
LeafRange1 tightropeTreachery_LeafRangeX = { -600.0f, 600.0f };
LeafRange2 tightropeTreachery_LeafRangeZ = { -600.0f, 600.0f };
f32 tightropeTreachery_WaveAngle1 = 0.0f;
f32 tightropeTreachery_WaveAngle2 = 0.0f;

FishShape tightropeTreachery_FishShapes[] = { // the two shapes for each step of the fish
    { 5, 4 },
    { 5, 4 },
    { 0, 1 },
    { 2, 3 },
    { 5, 4 },
    { 4, 5 },
    { 4, 5 },
    { 4, 5 },
};

// for each side: x and y of the player, x where the fish swims to, and an angle that is not used; goes on in the next two
f32 tightropeTreachery_FishCarryPos[] = { -30.0f };
f32 tightropeTreachery_FishCarryPos2 = -10.0f;
f32 tightropeTreachery_FishCarryPos3[] = { 1000.0f, -90.0f, 30.0f, -10.0f, -1000.0f, 90.0f, 0.0f };

Vec3f tightropeTreachery_ShooterPos[] = {
    { -500.0f, -605.0f, 500.0f },
    { -500.0f, -605.0f, -100.0f },
    { 500.0f, -605.0f, -100.0f },
    { 500.0f, -605.0f, 500.0f },
};

ComPlace tightropeTreachery_ComPlaces[] = { // places around the walker for the computer players
    { 20.0f, { 0 } },
    { 50.0f, { 0 } },
    { 310.0f, { 0 } },
    { 340.0f, { 0 } },
};

s8 tightropeTreachery_IsBallSoundDone[4] = { 0 };
u16 tightropeTreachery_BallCount = 0;

// Keeps a copy of the points of the rope.
void tightropeTreachery_RopeCopy(s16 modelId) {
    s32 size;
    HmfSrcVtx *src;
    HmfData *hmf2;

    Hu3DModelVtxBufferCopy(modelId);
    hmf2 = HmfModelData[modelId].hmf;
    src = hmf2->srcVtx;
    size = hmf2->srcVtxNum * 6;
    tightropeTreachery_RopeSrcPos = HuMemAllocTag(size, 0x7918);
    HuMemCopy(src, tightropeTreachery_RopeSrcPos, size);
}

typedef struct RopeModel {
    void *unk_00;
    Vtx_tn *vtx;
    Vtx_tn *vtxBuf[4];
    char unk_18[0x56];
    s16 posNum;
    s16 unk_70;
    s16 vtxNum;
    s32 unk_74;
    RopeVec *pos;
} RopeModel;

// Bends the rope under the player and moves it to the sides with the wind.
void tightropeTreachery_RopeMain(s16 model) {
    unkGlobalStruct_00 *work = MgPlayerObjs[0]->data;
    RopeModel *shape;
    RopeModel *ropeModel;
    Vtx_tn *src;
    Vtx_tn *dst;
    s16 num;
    s16 i;
    f32 depth;
    f32 dist;
    RopeVec *posDst;
    RopeVec *posSrc;

    if (tightropeTreachery_RopeSwayDir == 1) {
        if (omPauseChk() + omAllPauseF == 0) {
            tightropeTreachery_RopeSway -= 0.6;
        }
        if (tightropeTreachery_RopeSway <= -20.0f) {
            tightropeTreachery_RopeSwayDir = 0;
        }
    } else {
        if (omPauseChk() + omAllPauseF == 0) {
            tightropeTreachery_RopeSway += 0.6;
        }
        if (tightropeTreachery_RopeSway >= 20.0f) {
            tightropeTreachery_RopeSwayDir = 1;
        }
    }
    if (work->unk_40 > 0.0f) {
        depth = cosdf(tightropeTreachery_RopeBounceTime * 18.0) * 5.0f + 35.0f;
        if (omPauseChk() + omAllPauseF == 0) {
            tightropeTreachery_RopeBounceTime += 1.0f;
        }
        if (tightropeTreachery_RopeBounceTime >= 20.0f) {
            tightropeTreachery_RopeBounceTime = 0.0f;
        }
    } else {
        tightropeTreachery_RopeBounceTime = 0.0f;
        depth = 40.0f;
    }
    tightropeTreachery_RopeY = 0.0f;
    shape = (RopeModel *)HmfModelData[model].hmf;
    src = shape->vtx;
    dst = shape->vtxBuf[Hu3DBufNo];
    num = shape->vtxNum;
    for (i = 0; i < num; i++) {
        *dst = *src;
        if (MgPlayerObjs[0]->trans.y >= tightropeTreachery_RopeY + -50.0) {
            dist = src->ob[2] + 500.0f - MgPlayerObjs[0]->trans.z;
            if (dist > -500.0f && dist < 500.0f) {
                dst->ob[1] = src->ob[1] + cosdf((dist + 500.0f) * 0.36f) * depth - depth;
            } else {
                dst->ob[1] = src->ob[1];
            }
        }
        dst->ob[0] = src->ob[0] + tightropeTreachery_Wind.x * 70.0f * cosdf((src->ob[2] + 2500) / 5000.0 * 90.0) + tightropeTreachery_RopeSway;
        dst->ob[2] = src->ob[2];
        dst->n[0] = src->n[0];
        dst->n[1] = src->n[1];
        dst->n[2] = src->n[2];
        src++;
        dst++;
    }
    ropeModel = (RopeModel *)HmfModelData[model].hmf;
    posDst = ropeModel->pos;
    posSrc = tightropeTreachery_RopeSrcPos;
    num = ropeModel->posNum;
    for (i = 0; i < num; i++) {
        posDst->x = posSrc->x + tightropeTreachery_Wind.x * 70.0f * cosdf((posSrc->z + 2500) / 5000.0 * 90.0) + tightropeTreachery_RopeSway;
        posDst->y = posSrc->y;
        posDst->z = posSrc->z;
        posDst++;
        posSrc++;
    }
    tightropeTreachery_RopeX = tightropeTreachery_Wind.x * 70.0f * cosdf((MgPlayerObjs[0]->trans.z - 500.0f + 2500.0f) * 90.0 / 5000.0) + tightropeTreachery_RopeSway;
    tightropeTreachery_RopeStepX = tightropeTreachery_RopeX - tightropeTreachery_RopeOldX;
    tightropeTreachery_RopeOldX = tightropeTreachery_RopeX;
    tightropeTreachery_RopeSway2 = tightropeTreachery_RopeSway;
    if (MgPlayerObjs[0]->trans.y >= tightropeTreachery_RopeY + -50.0 && work->unk_38 != -1.0f) {
        MgPlayerObjs[0]->trans.x += tightropeTreachery_RopeStepX;
    }
}

extern int guRandom(void);
void HuAudFXVolSet(s16 index, s8 val);

// The wind: waits, then blows from one side for a while.
void tightropeTreachery_WindMain(void) {
    if (tightropeTreachery_IsWindOff == 1) {
        tightropeTreachery_IsWindBlowing = 0;
        tightropeTreachery_IsWindWaiting = 0;
        tightropeTreachery_IsWindSoundFading = 1;
    }
    if (tightropeTreachery_IsWindWaiting == 1) {
        if (tightropeTreachery_WindWaitTimer++ > 90) {
            tightropeTreachery_WindTime = guRandom() % 120 / 2 + 30;
            tightropeTreachery_WindDir = tightropeTreachery_WindNewDir = guRandom() % 5;
            tightropeTreachery_WindTimer = 0;
            tightropeTreachery_IsWindWaiting = 0;
            tightropeTreachery_IsWindBlowing = 1;
        } else {
            tightropeTreachery_WindDir = tightropeTreachery_WindNewDir = 6;
        }
    }
    if (tightropeTreachery_IsWindBlowing == 1) {
        if (tightropeTreachery_WindTimer++ < tightropeTreachery_WindTime) {
            if (tightropeTreachery_IsWindSoundStarted == 0) {
                tightropeTreachery_WindSound = PlaySound(686);
                tightropeTreachery_IsWindSoundOn = 1;
                tightropeTreachery_WindSoundNo = tightropeTreachery_WindSound;
                tightropeTreachery_WindSoundVol = 0x60;
                HuAudFXVolSet(tightropeTreachery_WindSound, tightropeTreachery_WindSoundVol);
                tightropeTreachery_IsWindSoundFading = 0;
                tightropeTreachery_IsWindSoundStarted = 1;
            }
            tightropeTreachery_WindPower += 0.012f;
            if (tightropeTreachery_WindPower > 0.4f) {
                tightropeTreachery_WindPower = 0.4f;
            }
        } else {
            tightropeTreachery_IsWindBlowing = 0;
            tightropeTreachery_IsWindWaiting = 1;
            tightropeTreachery_WindWaitTimer = 0;
            tightropeTreachery_WindDir = tightropeTreachery_WindNewDir = 6;
            tightropeTreachery_IsWindSoundFading = 1;
        }
    }
    if (tightropeTreachery_IsWindSoundFading == 1 && tightropeTreachery_IsWindSoundStarted == 1) {
        tightropeTreachery_WindSoundVol -= 3;
        if (tightropeTreachery_WindSoundVol > 0) {
            HuAudFXVolSet(tightropeTreachery_WindSound, tightropeTreachery_WindSoundVol);
        } else {
            tightropeTreachery_WindSoundVol = 0x7F;
            HuAudFXStop(tightropeTreachery_WindSound);
            tightropeTreachery_IsWindSoundOn = 0;
            tightropeTreachery_IsWindSoundFading = 0;
            tightropeTreachery_IsWindSoundStarted = 0;
        }
    }
    tightropeTreachery_WindPower -= 0.006666667f;
    if (tightropeTreachery_WindPower < 0.0f) {
        tightropeTreachery_WindPower = 0.0f;
    }
    if (tightropeTreachery_WindNewDir != 6) {
        tightropeTreachery_Wind.x = sindf(tightropeTreachery_WindAngles[tightropeTreachery_WindNewDir]) * tightropeTreachery_WindPower * 5.0f;
        tightropeTreachery_Wind.y = cosdf(tightropeTreachery_WindAngles[tightropeTreachery_WindNewDir]) * tightropeTreachery_WindPower * 5.0f;
        tightropeTreachery_WindLastDir = tightropeTreachery_WindNewDir;
    } else {
        tightropeTreachery_Wind.x = sindf(tightropeTreachery_WindAngles[tightropeTreachery_WindLastDir]) * tightropeTreachery_WindPower * 5.0f;
        tightropeTreachery_Wind.y = cosdf(tightropeTreachery_WindAngles[tightropeTreachery_WindLastDir]) * tightropeTreachery_WindPower * 5.0f;
    }
}

// Moves the four things that fly with the wind.
void tightropeTreachery_LeafMain(omObjData *obj) {
    f32 offset[2];
    s16 i;
    s16 j;
    f32 angle;
    f32 swingX;
    f32 swingY;
    f32 middleZ;

    for (i = 0; i < 4; i++) {
        if (tightropeTreachery_Leaves[i].isActive == 0) {
            if (tightropeTreachery_WindDir == 6) {
                continue;
            }
            if ((guRandom() & 0x1F) == 0) {
                continue;
            }
            for (j = 0; j < 2; j++) {
                offset[j] = (guRandom() % 100) - 50.0f;
            }
            angle = guRandom() % 90;
            angle -= 45.0;
            angle += tightropeTreachery_WindAngles[tightropeTreachery_WindDir];
            angle -= angle / 360.0f * angle;
            tightropeTreachery_Leaves[i].swingAngle = guRandom() % 180;
            tightropeTreachery_Leaves[i].x = sindf(angle) * (offset[0] + -450.0f);
            tightropeTreachery_Leaves[i].y = (guRandom() % 50) + 150.0f;
            tightropeTreachery_Leaves[i].z = tightropeTreachery_CameraZ - 85.0f + 1150.0f - 200.0f + cosdf(angle) * (offset[1] + -450.0f);
            tightropeTreachery_Leaves[i].speedX = tightropeTreachery_Leaves[i].speedZ = 0.0f;
            tightropeTreachery_Leaves[i].tilt = guRandom() % 60 - 30;
            tightropeTreachery_Leaves[i].tiltDir = guRandom() & 1;
            tightropeTreachery_Leaves[i].rotY = guRandom() % 360 - 180;
            Hu3DModelAttrChange(obj->model[i + 4], 4, 0);
            Hu3DModelPosSet(obj->model[i + 4], tightropeTreachery_Leaves[i].x, tightropeTreachery_Leaves[i].y, tightropeTreachery_Leaves[i].z);
            tightropeTreachery_Leaves[i].isActive = 1;
        } else {
            tightropeTreachery_Leaves[i].swingAngle %= 360;
            swingY = sindf(tightropeTreachery_Leaves[i].swingAngle);
            tightropeTreachery_Leaves[i].x += tightropeTreachery_Leaves[i].speedX += sindf(tightropeTreachery_WindAngles[tightropeTreachery_WindDir]) * (tightropeTreachery_WindPower / 2.0f);
            tightropeTreachery_Leaves[i].z += tightropeTreachery_Leaves[i].speedZ += cosdf(tightropeTreachery_WindAngles[tightropeTreachery_WindDir]) * (tightropeTreachery_WindPower / 2.0f);
            swingX = 0.0f;
            swingY *= 40.0f;
            if (tightropeTreachery_Leaves[i].tiltDir == 1) {
                tightropeTreachery_Leaves[i].tilt -= 3.0f;
                if (tightropeTreachery_Leaves[i].tilt < -30.0f) {
                    tightropeTreachery_Leaves[i].tiltDir = 0;
                    tightropeTreachery_Leaves[i].tilt = -30.0f;
                }
            } else {
                tightropeTreachery_Leaves[i].tilt += 3.0f;
                if (tightropeTreachery_Leaves[i].tilt > 30.0f) {
                    tightropeTreachery_Leaves[i].tiltDir = 1;
                    tightropeTreachery_Leaves[i].tilt = 30.0f;
                }
            }
            Hu3DModelRotSet(obj->model[i + 4], 0.0f, tightropeTreachery_Leaves[i].rotY, tightropeTreachery_Leaves[i].tilt);
            Hu3DModelPosSet(obj->model[i + 4], swingX + tightropeTreachery_Leaves[i].x, swingY + tightropeTreachery_Leaves[i].y, tightropeTreachery_Leaves[i].z);
            middleZ = tightropeTreachery_CameraZ - 85.0f + 1150.0f - 200.0f;
            if (!(tightropeTreachery_LeafRangeX.min < tightropeTreachery_Leaves[i].x && tightropeTreachery_Leaves[i].x < tightropeTreachery_LeafRangeX.max) && !(middleZ + tightropeTreachery_LeafRangeZ.min < tightropeTreachery_Leaves[i].z && tightropeTreachery_Leaves[i].z < middleZ + tightropeTreachery_LeafRangeZ.max)) {
                tightropeTreachery_Leaves[i].isActive = 0;
                Hu3DModelAttrChange(obj->model[i + 4], 4, 4);
            }
            tightropeTreachery_Leaves[i].swingAngle += 5;
        }
    }
}

// Moves the texture of one part of a model.
void tightropeTreachery_TexScroll(s16 modelId, f32 x, f32 y, u16 width, u16 height, s32 objName) {
    HmfData *hmf;
    HmfVtx *src;
    HmfVtx *dst;
    u16 w;
    u16 h;
    u16 s;
    u16 t;
    s16 vtxNum;
    s16 i;
    s32 objNo;

    hmf = HmfModelData[modelId].hmf;
    if (hmf != NULL) {
        objNo = Hu3DObjIndexGet(hmf, objName);
        vtxNum = hmf->objs[objNo].vtxNum;
        dst = src = &hmf->vtxBuf[Hu3DBufNo][hmf->objs[objNo].vtxStart];
        w = width << 5;
        h = height << 5;
        s = x * 32.0f;
        t = y * 32.0f;
        if (x < 0.0f) {
            x = -x;
        }
        if (y < 0.0f) {
            y = -y;
        }
        if (x * 32.0f > w) {
            s = s % w;
        }
        if (y * 32.0f > h) {
            t = t % h;
        }
        for (i = 0; i < vtxNum; i++) {
            dst->s = s + src->s;
            dst->t = t + src->t;
            src++;
            dst++;
        }
    }
}

// Moves the points of the water up and down.
void tightropeTreachery_WaterWave(omObjData *obj) {
    HmfData *hmf;
    HmfVtx *src;
    HmfVtx *dst;
    f32 dx;
    f32 dz;
    f32 wave1;
    f32 dist2;
    f32 wave2;
    s16 i;
    s16 vtxNum;

    hmf = HmfModelData[obj->model[0]].hmf;
    src = hmf->vtx;
    dst = hmf->vtxBuf[Hu3DBufNo];
    vtxNum = hmf->vtxNum;
    for (i = 0; i < vtxNum; i++, dst++) {
        *dst = *src;
        dx = src->x;
        dx -= 4000.0f;
        dz = src->z + 4000.0f;
        wave1 = sqrtf((dx * dx) + (dz * dz)) / 30.0f;
        dx = src->x;
        dx -= 4000.0f;
        dz = src->z - 4000.0f;
        dist2 = (sqrtf((dx * dx) + (dz * dz)) / 12.0f) * 12.0f;
        wave1 = src->y + (sindf((wave1 * 12.0f) + tightropeTreachery_WaveAngle1) * 30.0f);
        wave2 = src->y + (cosdf(tightropeTreachery_WaveAngle2 + (dist2 * 30.0)) * 8.0f);
        if (wave2 < wave1) {
            dst->y = wave1;
        } else {
            dst->y = wave2;
        }
        dst->x = src->x;
        dst->z = src->z;
        dst->col.r = src->col.r;
        dst->col.g = src->col.g;
        dst->col.b = src->col.b;
        src++;
    }
    if ((omPauseChk() + omAllPauseF) == 0) {
        tightropeTreachery_WaveAngle1 += 6.0f;
        tightropeTreachery_WaveAngle2 += 2.3f;
        if (tightropeTreachery_WaveAngle1 >= 360.0f) {
            tightropeTreachery_WaveAngle1 -= 360.0f;
        }
        if (tightropeTreachery_WaveAngle2 >= 360.0f) {
            tightropeTreachery_WaveAngle2 -= 360.0f;
        }
    }
}

// Runs the wind, the camera, the flying things and the water every frame.
void tightropeTreachery_WaterMain(omObjData *obj) {
    if (((omPauseChk()) + omAllPauseF) == 0) {
        if (mgPlayStat == 1) {
            tightropeTreachery_WindMain();
        }
        tightropeTreachery_CameraMain();
        tightropeTreachery_LeafMain(obj);
        tightropeTreachery_WaterScrollX += 0.3f;
        tightropeTreachery_WaterScrollY += 0.3f;
    }
    tightropeTreachery_WaterWave(obj);
    tightropeTreachery_TexScroll(obj->model[0], tightropeTreachery_WaterScrollX, tightropeTreachery_WaterScrollY, tightropeTreachery_WaterTexSize.width, tightropeTreachery_WaterTexSize.height, (s32) "00m_005-water");
}

// Loads the water and the things that fly with the wind.
void tightropeTreachery_WaterInit(omObjData *obj) {
    WaterWork *work;

    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    work->type = 2;
    work->no = 0;
    obj->model[0] = ModelRead(8, 0x1A99);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    obj->model[4] = ModelRead(0x320002, 0x299);
    Hu3DModelScaleSet(obj->model[4], 0.8f, 0.8f, 0.8f);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    obj->model[5] = Hu3DModelLink(obj->model[4]);
    Hu3DModelScaleSet(obj->model[5], 0.8f, 0.8f, 0.8f);
    Hu3DModelAttrChange(obj->model[5], 4, 4);
    obj->model[6] = Hu3DModelLink(obj->model[4]);
    Hu3DModelScaleSet(obj->model[6], 0.8f, 0.8f, 0.8f);
    Hu3DModelAttrChange(obj->model[6], 4, 4);
    obj->model[7] = Hu3DModelLink(obj->model[4]);
    Hu3DModelScaleSet(obj->model[7], 0.8f, 0.8f, 0.8f);
    Hu3DModelAttrChange(obj->model[7], 4, 4);
    HuTexSizeGet((s8 *) "05mt000_DEF", &tightropeTreachery_WaterTexSize);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    obj->trans.x = tightropeTreachery_WaterScrollX = tightropeTreachery_WaterScrollY = 0.0f;
    obj->trans.z = -800.0f;
    obj->trans.y = -600.0f;
    obj->scale.z = 1.22f;
    obj->scale.y = 1.22f;
    obj->scale.x = 1.22f;
    tightropeTreachery_AreaMove(obj, 0.0f);
    obj->func_ptr = tightropeTreachery_WaterMain;
}

void tightropeTreachery_RopeMain(s16 model);

// Moves the rope every frame.
void tightropeTreachery_RopeObjMain(omObjData* obj) {
    tightropeTreachery_RopeMain(obj->model[0]);
}

// Loads the rope and the thing at its end.
void tightropeTreachery_RopeInit(omObjData *obj) {
    RopeWork *work;
    s32 gridOfs;

    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    work->type = 1;
    work->no = 1;
    obj->model[0] = ModelRead(0x320000, 0x299);
    tightropeTreachery_RopeCopy(obj->model[0]);
    obj->model[1] = ModelRead(0x320003, 0x299);
    MgFloorTiltScaleSet(obj, 25.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    obj->trans.x = obj->trans.y = 0.0f;
    obj->trans.z = 500.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, 500.0f);
    Hu3DModelPosSet(obj->model[1], 0.0f, 100.0f, -900.0f);
    Hu3DModelScaleSet(obj->model[1], 0.5f, 0.5f, 0.5f);
    gridOfs = HmfModelData[obj->model[0]].gridNo * sizeof(*Hu3DGridTbl);
    ((f32 *) (gridOfs + (s32) Hu3DGridTbl))[2] = 500.0f;
    obj->func_ptr = tightropeTreachery_RopeObjMain;
}

// Returns the angle of a direction, from 0 to 360.
f32 tightropeTreachery_AngleGet(f32 x, f32 y) {
    f32 angle = atan2df(y, x);

    if (angle < 0.0) {
        angle += 360.0;
    } else if (angle >= 360.0) {
        angle -= 360.0;
    }
    return angle;
}

// Mixes the shapes of two models of the fish.
void tightropeTreachery_FishBlend(s16 modelId, s16 modelId2, s16 modelId3, f32 rate) {
    HmfData *hmf2;
    HmfVtx *savedVtx;

    hmf2 = HmfModelData[modelId].hmf;
    savedVtx = hmf2->vtx;
    hmf2->vtx = HmfModelData[modelId2].hmf->vtx;
    Hu3DModelVtxBlend(modelId, modelId3, rate);
    HmfModelData[modelId].hmf->vtx = savedVtx;
}

// A fish swims to the player who has fallen and carries the player away.
void tightropeTreachery_FishMain(omObjData *obj) {
    Vec3f step;
    omObjData *player;
    f32 dx;
    f32 dz;
    f32 angle;
    f32 sin;
    s16 side;
    s16 model1;
    s16 model2;
    s16 isShown;

    isShown = 1;
    switch (obj->work[0]) {
    case 0:
        if (MgPlayerObjs[0]->trans.y <= -600.0f) {
            obj->work[0]++;
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            Hu3DModelAttrChange(MgPlayerObjs[0]->model[1], 4, 4);
            obj->work[3] = (MgPlayerObjs[0]->trans.x >= 0.0) ? 1 : 0;
        } else {
            isShown = 0;
            Hu3DModelAttrChange(obj->model[0], 4, 4);
        }
        obj->trans.x = (obj->work[3] == 1) ? 900.0f : -900.0f;
        obj->trans.z = MgPlayerObjs[0]->trans.z - (guRandom() % 200);
        break;
    case 1:
        player = *MgPlayerObjs;
        dx = player->trans.x - obj->trans.x;
        dz = player->trans.z - obj->trans.z;
        angle = tightropeTreachery_AngleGet(dx, dz);
        sin = sindf((f32) obj->work[2] / 256.0 * 360.0) * 0.5 + 0.5;
        obj->trans.x += cosdf(angle) * (sin * 0.1 + 0.05) * 20.0 * 8.0;
        obj->trans.z += sindf(angle) * (sin * 0.1 + 0.05) * 20.0 * 8.0;
        if (sqrtf(dx * dx + dz * dz) < 20.0f) {
            player->work[3] = 1;
            obj->work[0] = !(player->trans.x > 0.0) ? 3 : 2;
        }
        tightropeTreachery_FishGoalZ = (*MgPlayerObjs)->trans.z - 20.0f;
        break;
    case 2:
    case 3:
        player = *MgPlayerObjs;
        side = (obj->work[0] - 2) * 4;
        sin = sindf((f32) obj->work[2] / 256.0 * 360.0) * 0.5 + 0.5;
        dx = tightropeTreachery_FishCarryPos[side + 2] - obj->trans.x;
        dz = tightropeTreachery_FishGoalZ - obj->trans.z;
        angle = tightropeTreachery_AngleGet(dx, dz);
        obj->trans.x += cosdf(angle) * (sin * 0.1 + 0.05) * 20.0 * 6.0;
        obj->trans.z += sindf(angle) * (sin * 0.1 + 0.05) * 20.0 * 6.0;
        if (sqrtf(dx * dx + dz * dz) < 10.0) {
            obj->work[0] = 4;
            player->work[3] = 2;
        }
        step.x = (obj->trans.x + tightropeTreachery_FishCarryPos[side] - player->trans.x) * 0.2;
        step.y = (obj->trans.y + tightropeTreachery_FishCarryPos[side + 1] - player->trans.y) * 0.2;
        step.z = (obj->trans.z - player->trans.z) * 0.2;
        player->trans.x += step.x;
        player->trans.y += step.y;
        player->trans.z += step.z;
        break;
    default:
        isShown = 0;
        player = *MgPlayerObjs;
        Hu3DModelAttrChange(player->model[0], 4, 4);
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        break;
    }
    obj->work[2] += 8;
    if (isShown) {
        model1 = tightropeTreachery_FishModels[tightropeTreachery_FishShapes[obj->work[0]].no1];
        model2 = tightropeTreachery_FishModels[tightropeTreachery_FishShapes[obj->work[0]].no2];
        tightropeTreachery_FishBlend(obj->model[0], model1, model2, sindf((f32) obj->work[2] / 256.0 * 360.0) * 0.5 + 0.5);
    }
}

// Loads the shapes of the fish.
void tightropeTreachery_FishModelLoad(void) {
    u16 files[7] = { 8, 9, 10, 11, 12, 13, 0xFFFF };
    s32 dir = 0x350000;
    s32 i;

    for (i = 0; files[i] != 0xFFFF; i++) {
        tightropeTreachery_FishModels[i] = ModelRead2(dir | files[i], 0x9D);
    }
    for (i = 0; i < 4; i++) {
        tightropeTreachery_UnusedObjs[0][i] = NULL;
        tightropeTreachery_UnusedObjs[1][i] = NULL;
    }
}

// Loads the fish.
void tightropeTreachery_FishInit(omObjData *obj) {
    obj->data = HuMemAllocTag(0x6C, 0x7918);
    memset(obj->data, 0, 0x6C);
    tightropeTreachery_FishModelLoad();
    obj->model[0] = ModelRead2(0x350008, 0x299);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    obj->trans.x = 1000.0f;
    obj->trans.y = -700.0f;
    obj->scale.z = 0.6f;
    obj->scale.y = 0.6f;
    obj->scale.x = 0.6f;
    obj->work[3] = 0;
    obj->work[2] = 0;
    obj->work[1] = 0;
    obj->work[0] = 0;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    obj->func_ptr = tightropeTreachery_FishMain;
}
