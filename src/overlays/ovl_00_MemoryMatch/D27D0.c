// Memory Match: the rays of light, the small things that fly around, and the coins that a pair gives.
#include "common.h"
#include "MemoryMatch.h"

extern u8 D_800FE1DB_MemoryMatch;
extern u16 memoryMatch_RayTexSizes[2][2];
extern f32 memoryMatch_RayTexX[];
extern f32 memoryMatch_RayTexY[];

typedef struct RayWork {
    char unk_00[5];
    u8 no;
    char unk_06[0x26];
} RayWork;

void memoryMatch_RayReset(omObjData*);
void memoryMatch_RayMain(omObjData*);
void Hu3DModelObjTexScrollSet(s16 arg0, f32 arg1, f32 arg2, u16 arg3, u16 arg4, char* arg5, u8 arg6);

f32 memoryMatch_CoinScales[] = { 3.0f, 4.0f, 3.0f, 3.0f };
u8 memoryMatch_StartText[] = "\x82\x72\x82\x73\x82\x60\x82\x71\x82\x73"; // "ＳＴＡＲＴ"
u8 memoryMatch_FinishText[] = "\x82\x65\x82\x68\x82\x6D\x82\x68\x82\x72\x82\x67"; // "ＦＩＮＩＳＨ"
u8 memoryMatch_TimeUpText[20] = "\x82\x73\x82\x68\x82\x6C\x82\x64\x82\x74\x82\x6F"; // "ＴＩＭＥＵＰ"

// Adds the rays of light, the flying things and the coins.
void memoryMatch_EffectCreate(void) {
    omObjData *obj;
    s16 i;
    s16 j;
    s16 k;
    u16 no;

    memoryMatch_FrameObj = omAddObj(0xA, 0, 0, -1, memoryMatch_FrameInit);
    memoryMatch_CoinInitNum = 0;
    memoryMatch_FlyerNum = 0;
    memoryMatch_RayNum = 0;
    MgObjNum = 0;
    memoryMatch_FlyerInitNum = 0;
    memoryMatch_RayInitNum = 0;
    for (i = 0; i < 6; i++) {
        memoryMatch_RayObjs[memoryMatch_RayNum] = omAddObj(0xB, 1, 0, -1, memoryMatch_RayInit);
        omSetStatBit(memoryMatch_RayObjs[memoryMatch_RayNum], 0xA0);
        memoryMatch_RayNum++;
    }
    for (j = 0; j < 2; j++) {
        obj = omAddObj(0xC, 2, 0, -1, memoryMatch_FlyerInit);
        no = memoryMatch_FlyerNum;
        memoryMatch_FlyerNum = no + 1;
        memoryMatch_FlyerObjs[(s16) no] = obj;
    }
    for (k = 0; k < 4; k++) {
        MgObjs[MgObjNum] = omAddObj(0xD, 7, 0, -1, memoryMatch_PairCoinInit);
        omSetStatBit(MgObjs[MgObjNum], 0xA0);
        MgObjNum++;
    }
    memoryMatch_SparkAnim = InitSprite(0x2A);
}

// Starts the frame counter.
void memoryMatch_FrameInit(omObjData *obj) {
    obj->func_ptr = memoryMatch_FrameMain;
    memoryMatch_FrameTimer = 0;
}

// Counts the frames.
void memoryMatch_FrameMain(omObjData *obj) {
    memoryMatch_FrameTimer++;
}

// Turns an angle towards another one by a step.
f32 memoryMatch_AngleTurn(f32 angle, f32 goal, f32 step) {
    if (goal != angle) {
        if ((goal - angle < -180.0f && goal - angle < 0.0f) || (goal - angle < 180.0f && goal - angle > 0.0f)) {
            angle += step;
            if ((goal - angle > -180.0f && goal - angle < 0.0f) || (goal - angle > 180.0f && goal - angle > 0.0f)) {
                angle = goal;
            }
            if (angle > 360.0) {
                angle -= 360.0;
            }
        } else {
            angle -= step;
            if ((goal - angle < -180.0f && goal - angle < 0.0f) || (goal - angle < 180.0f && goal - angle > 0.0f)) {
                angle = goal;
            }
            if (angle < 0.0) {
                angle += 360.0;
            }
        }
    }
    return angle;
}

// Gives a ray of light a new speed, tilt and width.
void memoryMatch_RayReset(omObjData* obj) {
    RayWork* work;

    work = obj->data;
    obj->work[1] = rand8() % 8;
    obj->rot.x = obj->rot.y = 0.0f;
    obj->rot.z = (((rand8()) * 15) >> 8) + 15.0;

    if (work->no & 1) {
        obj->rot.z = -obj->rot.z;
    }

    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    obj->scale.z = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.x = (((f32) (rand8()) / 512.0) + 0.4);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
}

// Loads a ray of light and gives it a random place.
void memoryMatch_RayInit(omObjData* obj) {
    RayWork* work;

    obj->model[0] = ModelRead(0x120007, 0xD9);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    work->no = D_800FE1DB_MemoryMatch;
    obj->func_ptr = memoryMatch_RayMain;
    obj->trans.y = 600.0f;

    //-1000 to 992
    obj->trans.x = (((rand8()) * 125) >> 4) - 1000;
    //-250 to 248
    obj->trans.z = (((rand8()) * 125) >> 6) - 250;

    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    memoryMatch_RayReset(obj);
    HuTexSizeGet("sin_dmy_DEF", memoryMatch_RayTexSizes[memoryMatch_RayInitNum]);
    memoryMatch_RayTexX[memoryMatch_RayInitNum] = memoryMatch_RayTexY[memoryMatch_RayInitNum] = 0.0f;
    memoryMatch_RayInitNum++;
}

// Moves a ray of light sideways and scrolls its picture.
void memoryMatch_RayMain(omObjData* obj) {
    RayWork* work;

    work = obj->data;
    if (((omPauseChk()) + omAllPauseF) == 0) {
        if (work->no & 1) {
            obj->trans.x -= (obj->work[1] / 16.0f) + 0.2;
        } else {
            obj->trans.x +=  ((obj->work[1] / 16.0f) + 0.2);
        }

        if (obj->trans.x < -1000.0f) {
            obj->trans.x += 2000.0f;
            memoryMatch_RayReset(obj);
        }

        if (obj->trans.x > 1000.0f) {
            obj->trans.x -= 2000.0f;
            memoryMatch_RayReset(obj);
        }

        memoryMatch_RayTexX[work->no] = sindf(obj->work[0] * 1.40625) * 4.0;
        memoryMatch_RayTexY[work->no] += 0.2f;
        obj->work[0]++;
    }
    Hu3DModelObjTexScrollSet(obj->model[0], memoryMatch_RayTexX[work->no], memoryMatch_RayTexY[work->no], memoryMatch_RayTexSizes[work->no][0], memoryMatch_RayTexSizes[work->no][1], "sin-light1", 1);
}

// Loads a small thing that flies around, and its shadow.
void memoryMatch_FlyerInit(omObjData *obj) {
    obj->model[0] = ModelRead(0x120006, 0xD9);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    HmfModelData[obj->model[0]].motionTime = (rand8() * Hu3DMotionData[HmfModelData[obj->model[0]].motionNo].frameNum) >> 8;
    HmfModelData[obj->model[0]].motionSpeed = 1.5f;
    obj->model[1] = ModelRead2(6, 0x699);
    obj->func_ptr = memoryMatch_FlyerMain;
    memoryMatch_FlyerStates[memoryMatch_FlyerInitNum] = 0;
    memoryMatch_FlyerHeights[memoryMatch_FlyerInitNum] = rand8() >> 4;
    obj->work[0] = memoryMatch_FlyerInitNum;
    obj->work[1] = 0;
    obj->trans.x = ((s32) ((u32) (rand8() * 25) >> 6) - 50.0) * 5.0;
    obj->trans.y = (memoryMatch_FlyerHeights[memoryMatch_FlyerInitNum] + 15.0) * 5.0;
    obj->trans.z = ((s32) ((u32) (rand8() * 25) >> 6) - 50.0) * 5.0;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    obj->scale.x = obj->scale.y = obj->scale.z = 0.3f;
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    memoryMatch_FlyerInitNum++;
}

// Flies around at random, and around the player when close.
void memoryMatch_FlyerMain(omObjData *flyerObj) {
    omObjData *player;
    f32 dx;
    f32 dz;
    f32 dist;
    s16 no;

    no = flyerObj->work[0];
    player = MgPlayerObjs[0];
    switch (memoryMatch_FlyerStates[no] & 0x7FFF) {
    case 0:
        if (rand8() == 0) {
            memoryMatch_FlyerStates[no] = 1;
            if (flyerObj->trans.y < (memoryMatch_FlyerHeights[no] + 25.0) * 5.0) {
                memoryMatch_FlyerFlags[no] &= 0xFFFE;
            } else {
                memoryMatch_FlyerFlags[no] |= 1;
            }
        }
        break;
    case 1:
        if ((memoryMatch_FlyerFlags[no] & 1) == 0) {
            flyerObj->trans.y += 5.0;
            if (flyerObj->trans.y >= (memoryMatch_FlyerHeights[no] + 25.0) * 5.0) {
                memoryMatch_FlyerStates[no] = 0;
            }
        } else {
            flyerObj->trans.y -= 5.0;
            if (flyerObj->trans.y <= (memoryMatch_FlyerHeights[no] + 15.0) * 5.0) {
                memoryMatch_FlyerStates[no] = 0;
            }
        }
        break;
    }
    flyerObj->rot.y = memoryMatch_AngleTurn(flyerObj->rot.y, atan2df(memoryMatch_FlyerGoals[no].x - flyerObj->trans.x, memoryMatch_FlyerGoals[no].z - flyerObj->trans.z) + 180.0, 4.0f);
    flyerObj->trans.x -= sindf(flyerObj->rot.y) * 4.0;
    flyerObj->trans.z -= cosdf(flyerObj->rot.y) * 4.0;
    dx = player->trans.x - flyerObj->trans.x;
    dz = player->trans.z - flyerObj->trans.z;
    dist = sqrtf(dx * dx + dz * dz);
    if (memoryMatch_IsFlyerHidden != 0) {
        Hu3DModelAttrChange(flyerObj->model[0], 4, 4);
        Hu3DModelAttrChange(flyerObj->model[1], 4, 4);
    }
    if (memoryMatch_FlyerFlags[no] < 0) {
        if (dist >= 256.0) {
            memoryMatch_FlyerGoals[no].x = ((s32) ((u32) (rand8() * 25) >> 6) - 50.0) * 5.0;
            memoryMatch_FlyerGoals[no].z = ((s32) ((u32) (rand8() * 25) >> 6) - 50.0) * 5.0;
            memoryMatch_FlyerFlags[no] &= 0x7FFF;
        } else if (flyerObj->work[1] == 0) {
            memoryMatch_FlyerGoals[no].x = (rand8() >> 2) + player->trans.x - 32.0;
            memoryMatch_FlyerGoals[no].z = (rand8() >> 2) + player->trans.z - 32.0;
            flyerObj->work[1] = rand8() | 0xC0;
        } else {
            flyerObj->work[1]--;
        }
    } else {
        if (dist < 256.0) {
            memoryMatch_FlyerGoals[no].x = (rand8() >> 2) + player->trans.x - 32.0;
            memoryMatch_FlyerGoals[no].z = (rand8() >> 2) + player->trans.z - 32.0;
            memoryMatch_FlyerFlags[no] |= 0x8000;
        } else if (flyerObj->work[1] == 0) {
            memoryMatch_FlyerGoals[no].x = ((s32) ((u32) (rand8() * 25) >> 6) - 50.0) * 5.0;
            memoryMatch_FlyerGoals[no].z = ((s32) ((u32) (rand8() * 25) >> 6) - 50.0) * 5.0;
            flyerObj->work[1] = rand8() | 0xC0;
        } else {
            flyerObj->work[1]--;
        }
    }
    Hu3DModelPosSet(flyerObj->model[1], flyerObj->trans.x, memoryMatch_PanelHeightGet(flyerObj->trans.x, flyerObj->trans.z), flyerObj->trans.z);
    dist = 75.0 / flyerObj->trans.y * 0.0625 + 0.0625;
    Hu3DModelScaleSet(flyerObj->model[1], dist, 1.0f, dist);
}

// Loads a coin with its shadow, trail and sparks.
void memoryMatch_PairCoinInit(omObjData *obj) {
    CoinWork *work2;
    s16 i;

    obj->data = HuMemAllocTag(0x6C, 0x7918);
    memset(obj->data, 0, 0x6C);
    obj->func_ptr = memoryMatch_PairCoinMain;
    work2 = obj->data;
    MgObjSpriteModelSet((s32) obj, memoryMatch_CoinFiles[memoryMatch_CoinInitNum], 0x68D, 8);
    MgObjScaleSet(obj, memoryMatch_CoinScales[memoryMatch_CoinInitNum], memoryMatch_CoinScales[memoryMatch_CoinInitNum], memoryMatch_CoinScales[memoryMatch_CoinInitNum]);
    i = 0;
    obj->model[3] = Hu3DModelLink(obj->model[0]);
    Hu3DModelScaleSet(obj->model[3], memoryMatch_CoinScales[memoryMatch_CoinInitNum], memoryMatch_CoinScales[memoryMatch_CoinInitNum], memoryMatch_CoinScales[memoryMatch_CoinInitNum]);
    obj->model[1] = ModelRead2(6, 0x29D);
    obj->model[4] = Hu3DModelLink(obj->model[1]);
    obj->rot.x = -60.0f;
    obj->rot.y = 180.0f;
    obj->work[0] = 0xFF;
    obj->work[3] = memoryMatch_CoinInitNum;
    obj->model[2] = ModelRead2(0x120009, 0x29D);
    obj->model[5] = ModelRead2(0x120009, 0x29D);
    Hu3DModelVtxBufferCopy(obj->model[2]);
    Hu3DModelVtxBufferCopy(obj->model[5]);
    Hu3DModelPosSet(obj->model[2], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[5], 0.0f, 0.0f, 0.0f);
    MgObjSpriteModelAdd(obj, 6, 0x2A, 0x68D, 8);
    HmfSprAlphaSet(work2->sprModel, 0xFF);
    HmfSprColorSet(work2->sprModel, 0xFF, 0xFF, 0xBE);
    obj->work[2] = SprCreate(8, 0);
    do {
        SprAttrReset(obj->work[2], i, -1);
        SprAttrSet(obj->work[2], i, 0x903C);
        SprAnimSet(obj->work[2], i, memoryMatch_SparkAnim, 0);
        HuSprColorSet(obj->work[2], i, 0xFF, 0xFF, 0xBE);
        HuSprAnmModeSet(obj->work[2], i, 1);
        SprScaleSet(obj->work[2], i, 1.6f, 1.6f);
        HuSprAnmSpeedSet(obj->work[2], i, 0.0f);
        SprPrioSet(obj->work[2], i, 0x9000);
        i++;
    } while (i < 8);
    memoryMatch_CoinInitNum++;
}

// Puts all points of a trail at one place.
void memoryMatch_TrailReset(s16 modelId, Vec3f *pos1, Vec3f *pos2) {
    HmfVtx *vtx;
    HmfData *hmf;
    s16 i;
    s16 j;

    for (i = 0; i < Hu3DBufNum; i++) {
        vtx = ((HmfVtx **) ((u8 *) (hmf = HmfModelData[modelId].hmf) + 8))[i];
        for (j = 0; j < HmfModelData[modelId].hmf->vtxNum; j++, vtx++) {
            if (!(j & 2)) {
                vtx->x = pos1->x;
                vtx->y = pos1->y;
                vtx->z = pos1->z;
            } else {
                vtx->x = pos2->x;
                vtx->y = pos2->y;
                vtx->z = pos2->z;
            }
        }
    }
}

// Moves the points of a trail on and adds a new pair of points.
void memoryMatch_TrailMain(s16 modelId, Vec3f *pos1, Vec3f *pos2) {
    HmfVtx *dst;
    HmfVtx *src;
    s16 i;

    dst = HmfModelData[modelId].hmf->vtxBuf[Hu3DBufNo];
    i = Hu3DBufNo - 1;
    if (i < 0) {
        i = Hu3DBufNum - 1;
    }
    if ((omPauseChk() + omAllPauseF) != 0) {
        src = HmfModelData[modelId].hmf->vtxBuf[i];
        for (i = 0; i < HmfModelData[modelId].hmf->vtxNum; i++, src++) {
            dst->x = src->x;
            dst->y = src->y;
            dst->z = src->z;
            dst++;
        }
        return;
    }
    if (!(memoryMatch_FrameTimer & 1)) {
        src = &HmfModelData[modelId].hmf->vtxBuf[i][4];
        for (i = 0; i < HmfModelData[modelId].hmf->vtxNum - 4; i++, src++) {
            dst->x = src->x;
            dst->y = src->y;
            dst->z = src->z;
            dst++;
        }
        dst->x = dst[3].x;
        dst->y = dst[3].y;
        dst->z = dst[3].z;
        dst++;
        dst->x = dst[1].x;
        dst->y = dst[1].y;
        dst->z = dst[1].z;
        dst++;
    } else {
        src = HmfModelData[modelId].hmf->vtxBuf[i];
        for (i = 0; i < HmfModelData[modelId].hmf->vtxNum - 2; i++, src++) {
            dst->x = src->x;
            dst->y = src->y;
            dst->z = src->z;
            dst++;
        }
    }
    dst->x = pos1->x;
    dst->y = pos1->y;
    dst->z = pos1->z;
    dst++;
    dst->x = pos2->x;
    dst->y = pos2->y;
    dst->z = pos2->z;
}

// Another view of a sprite of a group.
typedef struct SparkMember {
    /* 0x00 */ char unk_00[0xA];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ char unk_0C[0x44];
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ char unk_52[0x6];
    /* 0x58 */ s32 unk_58;
} SparkMember;

// Two coins jump from the panels of a pair to the middle and become one.
void memoryMatch_PairCoinMain(omObjData *obj) {
    CoinWork *work;
    Vec pos1;
    Vec pos2;
    f32 rate;
    f32 height;
    f32 x;
    f32 z;
    f32 d;
    s32 no;
    s16 sprNo;
    s16 frame;
    s16 k;
    SparkMember *member;

    height = 0.0f;
    work = obj->data;
    no = obj->work[3];
    rate = 0.0f;
    if (obj->work[0] != 0xFF) {
        if (!(obj->work[0] & 0x80)) {
            obj->work[0] = (obj->work[0] + 1) | 0x80;
            obj->work[1] = 16;
            work->velY = 4.0f;
            HmfModelData[obj->model[0]].attr &= ~4;
            HmfModelData[obj->model[3]].attr &= ~4;
            HmfModelData[obj->model[1]].attr &= ~4;
            HmfModelData[obj->model[4]].attr &= ~4;
            HmfModelData[obj->model[2]].attr &= ~4;
            HmfModelData[obj->model[5]].attr &= ~4;
            HmfSprData[work->sprModel].frameNo = 0;
        }
        switch (obj->work[0] & 0x7F) {
        case 1:
            rate = (16.0 - (f32) obj->work[1]) / 32.0;
            obj->trans.x = rate * (memoryMatch_CoinPos2[no].x - memoryMatch_CoinPos1[no].x) + memoryMatch_CoinPos1[no].x;
            obj->trans.z = rate * (memoryMatch_CoinPos2[no].z - memoryMatch_CoinPos1[no].z) + memoryMatch_CoinPos1[no].z;
            height = sindf(rate * 180.0) * 120.0;
            obj->trans.y = height;
            break;
        case 2:
            if (omPauseChk() + omAllPauseF == 0) {
                work->velY += 0.25;
                obj->trans.y += work->velY;
            }
        case 3:
            height = 120.0f;
            rate = 0.5f;
            break;
        }
        pos1.x = obj->trans.x + memoryMatch_TrailWidths[no].x;
        pos1.z = obj->trans.z + memoryMatch_TrailWidths[no].z;
        pos1.y = height;
        pos2.x = obj->trans.x - memoryMatch_TrailWidths[no].x;
        pos2.z = obj->trans.z - memoryMatch_TrailWidths[no].z;
        pos2.y = height;
        if (rate == 0.0) {
            memoryMatch_TrailReset(obj->model[2], &pos1, &pos2);
        }
        memoryMatch_TrailMain(obj->model[2], &pos1, &pos2);
        d = rate * (memoryMatch_CoinPos1[no].x - memoryMatch_CoinPos2[no].x);
        x = d + memoryMatch_CoinPos2[no].x;
        d = rate * (memoryMatch_CoinPos1[no].z - memoryMatch_CoinPos2[no].z);
        z = d + memoryMatch_CoinPos2[no].z;
        Hu3DModelPosSet(obj->model[3], x, height, z);
        pos1.x = x + memoryMatch_TrailWidths[no].x;
        pos1.z = z + memoryMatch_TrailWidths[no].z;
        pos1.y = height;
        pos2.x = x - memoryMatch_TrailWidths[no].x;
        pos2.z = z - memoryMatch_TrailWidths[no].z;
        pos2.y = height;
        if (rate == 0.0) {
            memoryMatch_TrailReset(obj->model[5], &pos1, &pos2);
        }
        memoryMatch_TrailMain(obj->model[5], &pos1, &pos2);
        if (obj->work[1] == 0) {
            switch (obj->work[0] & 0x7F) {
            case 1:
                obj->work[0]++;
                obj->work[1] = 16;
                HmfModelData[obj->model[3]].attr |= 4;
                break;
            case 2:
                obj->work[0]++;
                obj->work[1] = 16;
                HmfModelData[obj->model[0]].attr |= 4;
                HmfModelData[obj->model[1]].attr |= 4;
                HmfModelData[obj->model[4]].attr |= 4;
                HmfModelData[obj->model[6]].attr &= ~4;
                Hu3DModelPosSet(obj->model[6], obj->trans.x, obj->trans.y, obj->trans.z);
                Hu3DModelScaleSet(obj->model[6], 12.0f, 12.0f, 12.0f);
                if (obj->work[3] == 0) {
                    PlaySound(0xFC);
                } else {
                    PlaySound(0xFD);
                }
                break;
            case 3:
                obj->work[0] = 0xFF;
                HmfModelData[obj->model[2]].attr |= 4;
                HmfModelData[obj->model[5]].attr |= 4;
                work->active = 0;
                break;
            }
        } else if (omPauseChk() + omAllPauseF == 0) {
            obj->work[1]--;
        }
        if (omPauseChk() + omAllPauseF == 0) {
            frame = ++memoryMatch_SparkTimers[no];
            if (!(frame & 3)) {
                sprNo = (frame >> 2) & 3;
                if ((obj->work[0] & 0x7F) == 1) {
                    for (k = 0; k < 2; k++) {
                        if (k == 0) {
                            SprPos3DSet(obj->work[2], sprNo, 0, obj->trans.x, obj->trans.y, obj->trans.z);
                        } else {
                            SprPos3DSet(obj->work[2], sprNo + k * 4, 0, x, height, z);
                        }
                        SprAttrReset(obj->work[2], sprNo + k * 4, 0x8000);
                        HuSprAnmSpeedSet(obj->work[2], sprNo + k * 4, 1.0f);
                        member = *(void **) ((s32) HuSprGrpData[obj->work[2]] + k * 16 + sprNo * 4 + 0xC);
                        member->unk_58 = 0;
                        member->unk_50 = 0;
                        member->unk_0A = 1;
                    }
                } else {
                    SprAttrSet(obj->work[2], sprNo, 0x8000);
                    SprAttrSet(obj->work[2], sprNo + 4, 0x8000);
                }
            }
        }
        Hu3DModelPosSet(obj->model[1], obj->trans.x, memoryMatch_PanelHeightGet(obj->trans.x, obj->trans.z), obj->trans.z);
        Hu3DModelPosSet(obj->model[4], x, memoryMatch_PanelHeightGet(x, z), z);
        rate = (obj->trans.y > 0.0) ? 75.0 / obj->trans.y * 0.03125 + 0.125 : 0.0f;
        Hu3DModelScaleSet(obj->model[1], rate, 1.0f, rate);
        Hu3DModelScaleSet(obj->model[4], rate, 1.0f, rate);
    }
}

// Starts the coins between the two panels of a pair.
void memoryMatch_PairCoinStart(omObjData *panel1, omObjData *panel2) {
    f32 x;
    f32 z;
    f32 dist;
    s16 no;

    no = 0;
    memoryMatch_CoinPos1->x = panel1->trans.x;
    memoryMatch_CoinPos1->z = panel1->trans.z;
    memoryMatch_CoinPos2->x = panel2->trans.x;
    memoryMatch_CoinPos2->z = panel2->trans.z;
    x = panel2->trans.x - panel1->trans.x;
    z = panel2->trans.z - panel1->trans.z;
    dist = sqrtf((x * x) + (z * z));
    if (dist != 0.0) {
        x /= dist;
        z /= dist;
    }
    x *= 60.0;
    z *= 60.0;
    memoryMatch_TrailWidths[no].x = -z;
    memoryMatch_TrailWidths[no].z = x;
    memoryMatch_SparkTimers[no] = 0;
    MgObjs[no]->work[0] = 0;
}
