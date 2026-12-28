// Ending of Wario's Battle Canyon: the star wins the battle, fireworks and a parade follow, and Bowser is there when
// the last player is shot out of a cannon.

#include "common.h"
#include "266C80.h"

const Vec3f D_8010F0C0_YoshisTropicalIslandEndingScene[] = {
    { 0.0f, 410.0f, 1210.0f },
    { -142.5f, 0.0f, 1485.0f },
    { -345.0f, 0.0f, 1532.5f },
    { -150.0f, 130.0f, 1410.0f },
    { 135.0f, 0.0f, 1610.0f },
    { -240.0f, 0.0f, 1485.0f },
    { -100.0f, 0.0f, 1387.5f },
};

const Vec3f yoshisTropicalIslandEndingScene_WarioPlayerPosTbl[] = {
    { 0.0f, 0.0f, 1475.0f },
    { 212.5f, 0.0f, 1485.0f },
    { 312.5f, 0.0f, 1635.0f },
    { 0.0f, 820.0f, 1135.0f },
};

typedef struct SmokeSpr {
    /* 0x00 */ s16 sprite;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f rot;
    /* 0x1C */ Vec3f scale;
    /* 0x28 */ f32 time;
    /* 0x2C */ char pad_2C[0xC];
    /* 0x38 */ s32 delay;
    /* 0x3C */ char pad_3C[0xC];
} SmokeSpr; // size 0x48

extern SmokeSpr yoshisTropicalIslandEndingScene_SmokeSpr[];

void yoshisTropicalIslandEndingScene_WarioEndingExec(void);

void yoshisTropicalIslandEndingScene_SmokeMain(omObjData *arg0);

void yoshisTropicalIslandEndingScene_WarioDustMain(omObjData *arg0);

typedef struct WarioFloatWork {
/* 0x00 */ char pad_00[0x24];
/* 0x24 */ f32 time;
/* 0x28 */ f32 y;
/* 0x2C */ f32 baseY;
/* 0x30 */ char pad_30[0x1C];
/* 0x4C */ u8 no;
} WarioFloatWork;

extern Object *yoshisTropicalIslandEndingScene_ModelObj[];
void yoshisTropicalIslandEndingScene_WarioFloatMain(WarioFloatWork *arg0);
void yoshisTropicalIslandEndingScene_WarioStarFloat(omObjData *arg0);
void yoshisTropicalIslandEndingScene_WarioTeresaFloat(omObjData *arg0);
void yoshisTropicalIslandEndingScene_FireworkRepeat(omObjData *arg0);
void yoshisTropicalIslandEndingScene_FlagWaveSet(WaveModel *arg0, f32 arg1, s16 arg2);
void yoshisTropicalIslandEndingScene_WarioStarScene(void);
extern s32 D_8010F874_YoshisTropicalIslandEndingScene;
void yoshisTropicalIslandEndingScene_WarioCannonScene(void);
void yoshisTropicalIslandEndingScene_WarioFireworkScene(void);
void yoshisTropicalIslandEndingScene_WarioParadeScene(void);
void yoshisTropicalIslandEndingScene_WarioLoserScene(void);
void yoshisTropicalIslandEndingScene_WarioFinalScene(void);
void yoshisTropicalIslandEndingScene_WarioJumpStart(omObjData *arg0);
void yoshisTropicalIslandEndingScene_FlagWave(s16 arg0, f32 arg1, s8 *arg2);
void yoshisTropicalIslandEndingScene_SlotKillAll(void);
omObjData *yoshisTropicalIslandEndingScene_FireworkCreate(s32 arg0, s32 arg1, s32 arg2);
omObjData *yoshisTropicalIslandEndingScene_FireworkRepeatCreate(s32);
void HuMtxMulVecF(Matrix4f mf, Vec3f* src, Vec3f* dest);
void HuVecNormalize(Vec3f *);
omObjData *yoshisTropicalIslandEndingScene_SmokeStart(s32 count, f32 x, f32 y, f32 z);
void MBPlayerModelCreate(s16 index, void *param_2);
void guRotateF(float mf[4][4], float a, float x, float y, float z);
void guMtxCatF(float m[4][4], float n[4][4], float r[4][4]);
void Hu3DModelColorSet(s16 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);
void Hu3DMotionSpeedSet(s16 arg0, f32 arg1);
void HuGfxFrameBufferNumSet(u16 size);
void yoshisTropicalIslandEndingScene_FireworkMain(omObjData *);

void yoshisTropicalIslandEndingScene_WarioEnding(void) {
    yoshisTropicalIslandEndingScene_WarioEndingExec();
}

// work[0]: 3 dives to the cannon, 4 only turns.
void yoshisTropicalIslandEndingScene_WarioStarMain(omObjData *obj) {
    Vec3f pos;
    f32 matrix[4][4];

    switch (obj->work[0]) {
        case 0:
        case 1:
            obj->rot.x += 5.0f;
            if (obj->rot.x >= 360.0f) {
                if (obj->work[0] == 1) {
                    obj->work[0] = 2;
                }
                obj->rot.x -= 360.0f;
            }
            yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x = sinf(obj->rot.x * 0.017453292519943295) * 70.0f * 5.0f + obj->trans.x;
            yoshisTropicalIslandEndingScene_ModelObj[0]->coords.y = obj->trans.y;
            yoshisTropicalIslandEndingScene_ModelObj[0]->coords.z = obj->trans.z - 30.0f + cosf(obj->rot.x * 0.017453292519943295) * 30.0f * 5.0f;
            break;
        case 2:
            obj->rot.x += 5.0f;
            if (obj->rot.x >= 360.0f) {
                obj->rot.x -= 360.0f;
            }
            ((omObjData *) yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1)->rot.x = 90.0f;
            ((omObjData *) yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1)->rot.y = 0.0f;
            ((omObjData *) yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1)->rot.z = sinf(obj->rot.x * 0.017453292519943295) * 10.0f;
            break;
        case 3:
            yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x -= 10.0f;
            yoshisTropicalIslandEndingScene_ModelObj[0]->coords.y -= 10.0f;
            if (yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x < -75.0f || yoshisTropicalIslandEndingScene_ModelObj[0]->coords.y < 100.0f) {
                yoshisTropicalIslandEndingScene_TaskObj[0]->work[0] = 4;
            }
            /* fallthrough */
        case 4:
            HuMtxRotYF(matrix, 5.0f);
            HuMtxMulVecF(matrix, &yoshisTropicalIslandEndingScene_ModelObj[0]->rot, &pos);
            HuVecNormalize(&pos);
            yoshisTropicalIslandEndingScene_ModelObj[0]->rot.x = pos.x;
            yoshisTropicalIslandEndingScene_ModelObj[0]->rot.y = pos.y;
            yoshisTropicalIslandEndingScene_ModelObj[0]->rot.z = pos.z;
            break;
    }
}

// Dust in Wario's scene, until its time is over.
void yoshisTropicalIslandEndingScene_WarioDustMain(omObjData *obj) {
    f32 time = obj->rot.x;
    f32 scale;
    f32 move;

    if (time > 1.0f) {
        return;
    }
    time += 0.1f;
    scale = 2.3f - time * 0.4f;
    MBEffSlotScaleSet(yoshisTropicalIslandEndingScene_EffSlot, scale, scale, scale);
    move = time * 20.0f * 5.0f;
    MBEffSlotStart(yoshisTropicalIslandEndingScene_EffSlot, move + obj->trans.x, move + obj->trans.y, obj->trans.z, 1);
    obj->rot.x = time;
}

// Creates the dust at a position.
omObjData *yoshisTropicalIslandEndingScene_WarioDustCreate(f32 x, f32 y, f32 z) {
    omObjData *obj;
    s32 effSlot;

    obj = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_WarioDustMain);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetTra(obj, x, y, z);
    obj->work[0] = 0;
    effSlot = MBEffSlotCreate(0x26, 8);
    yoshisTropicalIslandEndingScene_EffSlot = effSlot;
    MBEffSlotScaleSet(effSlot, 5.0f, 5.0f, 5.0f);
    return obj;
}

void yoshisTropicalIslandEndingScene_SmokeSprHide(s16 sprNo) {
    HmfSprModel *sprite;

    sprite = &HmfSprData[sprNo];
    sprite->elapsed = 0;
    sprite->frameNo = 0;
    sprite->attr = sprite->attr & 0xFF7F;
    Hu3DModelAttrChange(sprite->model, 4, 4);
}

void HmfSprRestart(s16 index);

// The smoke and the flash of a cannon shot.
void yoshisTropicalIslandEndingScene_SmokeMain(omObjData *obj) {
    SmokeSpr *effect;
    u16 sprite;
    f32 time;
    f32 scale;
    f32 remain;
    s32 i;

    if (obj->work[0] != 0) {
        if (obj->work[1] != 0) {
            obj->work[1]--;
        } else {
            obj->work[1] = 1;
            obj->work[0]--;
            effect = &yoshisTropicalIslandEndingScene_SmokeSpr[obj->work[0]];
            HuVecCopyXYZ(&effect->pos, effect->pos.x, effect->pos.y, effect->pos.z);
            HuVecCopyXYZ(&effect->scale, effect->scale.x, effect->scale.y, effect->scale.z);
            HuVecCopyXYZ(&effect->rot, effect->rot.x, effect->rot.y, effect->rot.z);
            effect->time = 0.1f;
            effect->pos.x += obj->scale.x;
            effect->pos.y += obj->scale.y;
            effect->pos.z += obj->scale.z;
        }
    }
    for (i = 0; i < obj->work[2]; i++) {
        effect = &yoshisTropicalIslandEndingScene_SmokeSpr[i];
        sprite = HmfSprData[effect->sprite].model;
        time = effect->time;
        if (time > 1.0f) {
            time = 1.0f;
            continue;
        }
        HmfSprAlphaSet(effect->sprite, ((0.601f - time * 0.6f) * 255.0f));
        scale = (time * 0.6f + 0.4f) * obj->rot.x;
        Hu3DModelScaleSet(sprite, scale, scale, scale);
        Hu3DModelPosSet(sprite, effect->pos.x, effect->pos.y, effect->pos.z);
        time += 0.05f;
        if (time > 1.0f) {
            yoshisTropicalIslandEndingScene_SmokeSprHide(effect->sprite);
        }
        effect->time = time;
    }
    i = 16;
    effect = &yoshisTropicalIslandEndingScene_SmokeSpr[i];
    sprite = HmfSprData[effect->sprite].model;
    time = effect->time;
    HmfSprAlphaSet(effect->sprite, ((1.0f - kmc_sqrtf(time)) * 255.0f));
    remain = 1.01f - kmc_sqrtf(time);
    Hu3DModelScaleSet(sprite, effect->scale.x * (remain * 0.4 + 0.6f), remain * effect->scale.y, effect->scale.z);
    Hu3DModelPosSet(sprite, effect->pos.x, effect->pos.y, effect->pos.z);
    Hu3DModelRotSet(sprite, effect->rot.x, effect->rot.y, effect->rot.z);
    if (effect->delay != 0) {
        effect->delay--;
        if (effect->delay == 0) {
            HmfSprRestart(effect->sprite);
        }
    }
    if (time > 1.0f) {
        time = 1.0f;
        yoshisTropicalIslandEndingScene_SmokeSprHide(effect->sprite);
    }
    effect->time = time + 0.05f;
}

// Starts one cloud of smoke.
omObjData *yoshisTropicalIslandEndingScene_SmokeStart(s32 count, f32 x, f32 y, f32 z) {
    omObjData *obj;
    s32 i;
    u16 model;
    HmfSprModel *sprite;

    obj = omAddObj(0x1000, 0, 0, -1, &yoshisTropicalIslandEndingScene_SmokeMain);
    obj->work[2] = obj->work[0] = count;
    obj->work[1] = 0;
    omSetRot(obj, 16.0f, 0.01f, 0.0f);
    omSetTra(obj, x + 35.0f, y + 35.0f, z + 200.0f);
    omSetSca(obj, 0.099999994f, 0.099999994f, 0.0f);
    for (i = 0; i < count; i++) {
        sprite = &HmfSprData[yoshisTropicalIslandEndingScene_SmokeSpr[i].sprite];
        model = sprite->model;
        HmfSprRestart(yoshisTropicalIslandEndingScene_SmokeSpr[i].sprite);
        HmfSprAlphaSet(yoshisTropicalIslandEndingScene_SmokeSpr[i].sprite, 0);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_SmokeSpr[i].pos, x + 35.0f, y + 35.0f, z + 200.0f);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_SmokeSpr[i].scale, 10.0f, 10.0f, 10.0f);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_SmokeSpr[i].rot, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(model, yoshisTropicalIslandEndingScene_SmokeSpr[i].scale.x, yoshisTropicalIslandEndingScene_SmokeSpr[i].scale.y, yoshisTropicalIslandEndingScene_SmokeSpr[i].scale.z);
        Hu3DModelRotSet(model, yoshisTropicalIslandEndingScene_SmokeSpr[i].rot.x, yoshisTropicalIslandEndingScene_SmokeSpr[i].rot.y, yoshisTropicalIslandEndingScene_SmokeSpr[i].rot.z);
        Hu3DModelPosSet(model, yoshisTropicalIslandEndingScene_SmokeSpr[i].pos.x, yoshisTropicalIslandEndingScene_SmokeSpr[i].pos.y, yoshisTropicalIslandEndingScene_SmokeSpr[i].pos.z);
    }
    i = 16;
    model = HmfSprData[yoshisTropicalIslandEndingScene_SmokeSpr[i].sprite].model;
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_SmokeSpr[i].pos, x, y, z);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_SmokeSpr[i].scale, 5.0f, 5.0f, 5.0f);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_SmokeSpr[i].rot, 0.0f, 0.0f, -45.0f);
    HmfSprAlphaSet(yoshisTropicalIslandEndingScene_SmokeSpr[i].sprite, 255);
    Hu3DModelScaleSet(model, yoshisTropicalIslandEndingScene_SmokeSpr[i].scale.x, yoshisTropicalIslandEndingScene_SmokeSpr[i].scale.y, yoshisTropicalIslandEndingScene_SmokeSpr[i].scale.z);
    Hu3DModelRotSet(model, yoshisTropicalIslandEndingScene_SmokeSpr[i].rot.x, yoshisTropicalIslandEndingScene_SmokeSpr[i].rot.y, yoshisTropicalIslandEndingScene_SmokeSpr[i].rot.z);
    Hu3DModelPosSet(model, yoshisTropicalIslandEndingScene_SmokeSpr[i].pos.x, yoshisTropicalIslandEndingScene_SmokeSpr[i].pos.y, yoshisTropicalIslandEndingScene_SmokeSpr[i].pos.z);
    yoshisTropicalIslandEndingScene_SmokeSpr[i].time = 0;
    yoshisTropicalIslandEndingScene_SmokeSpr[i].delay = 4;
    return obj;
}

// Loads the sprites of the smoke.
void yoshisTropicalIslandEndingScene_SmokeInit(s32 count) {
    void *data;
    s16 sprite;
    s16 model;
    s32 i;

    data = DataRead(0xA0152);
    for (i = 0; i < count; i++) {
        sprite = HmfSprModelCreate(data, 0xA80, 8);
        yoshisTropicalIslandEndingScene_SmokeSprHide(sprite);
        model = HmfSprData[sprite].model;
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(model, 0.01f, 0.01f, 0.01f);
        Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
        yoshisTropicalIslandEndingScene_SmokeSpr[i].sprite = sprite;
    }
    DataClose(data);
    data = DataRead(0xA014F);
    sprite = HmfSprModelCreate(data, 0xA80, 8);
    yoshisTropicalIslandEndingScene_SmokeSprHide(sprite);
    model = HmfSprData[sprite].model;
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_FlashPos, 0.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_FlashScale, 7.0f, 7.0f, 7.0f);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_FlashRot, 0.0f, 0.0f, -45.0f);
    Hu3DModelPosSet(model, -25.0f, 275.0f, 1075.0f);
    Hu3DModelScaleSet(model, 0.01f, 0.01f, 0.01f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, -45.0f);
    yoshisTropicalIslandEndingScene_FlashSpr = sprite;
    DataClose(data);
}

void HmfSprKill(s32 index);

void yoshisTropicalIslandEndingScene_SmokeKill(omObjData *obj) {
    s32 count = obj->work[2];
    s32 i;

    omDelObj(obj);
    for (i = 0; i < count; i++) {
        HmfSprKill(yoshisTropicalIslandEndingScene_SmokeSpr[i].sprite);
    }
    HmfSprKill(yoshisTropicalIslandEndingScene_FlashSpr);
}

// Waves a flag.
void yoshisTropicalIslandEndingScene_WarioFlagMain(omObjData *obj) {
    f32 time = obj->trans.x;

    if (time > 1.0f) {
        time -= 1.0f;
    }
    yoshisTropicalIslandEndingScene_FlagWave(*yoshisTropicalIslandEndingScene_ModelObj[obj->work[0]]->omObj1->model, time, "wario_b5-grid6_5_2");
    time += 0.02f;
    if (time > 1.0f) {
        time -= 1.0f;
    }
    obj->trans.x = time;
}

// Moves a model up and down.
void yoshisTropicalIslandEndingScene_WarioFloatMain(WarioFloatWork *work) {
    f32 offset;
    f32 time;
    f32 nextTime;
    u8 no;

    no = work->no;
    time = work->time;
    offset = sindf(time * 360.0f) * 4.0f * 5.0f;
    yoshisTropicalIslandEndingScene_ModelObj[no]->coords.y = work->baseY;
    yoshisTropicalIslandEndingScene_ModelObj[no]->height = (offset + work->y) - work->baseY;
    nextTime = time + 0.01f;
    if (nextTime > 1.0f) {
        nextTime -= 1.0f;
    }
    work->time = nextTime;
}

omObjData *yoshisTropicalIslandEndingScene_WarioFloatCreate(u8 no, f32 y, f32 baseY) {
    omObjData *obj;

    obj = omAddObj(0x800, 0, 0, -1, yoshisTropicalIslandEndingScene_WarioFloatMain);
    obj->work[0] = no;
    omSetRot(obj, 0.0f, y, baseY);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    return obj;
}

// Moves the star up and down.
void yoshisTropicalIslandEndingScene_WarioStarFloat(omObjData *obj) {
    s32 index = obj->work[0];
    f32 angle = obj->rot.x;
    f32 y;

    angle += 5.0f;
    if (angle < 360.0f) {
        angle -= 360.0f;
    }
    y = -sindf(angle);
    yoshisTropicalIslandEndingScene_ModelObj[index]->height = y * 5.0f * 5.0f;
    obj->rot.x = angle;
}

omObjData *yoshisTropicalIslandEndingScene_WarioStarFloatCreate(s32 no) {
    omObjData *obj;
    Object *model;

    model = yoshisTropicalIslandEndingScene_ModelObj[no];
    obj = omAddObj(0x600, 0, 0, -1, yoshisTropicalIslandEndingScene_WarioStarFloat);
    obj->work[0] = no;
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, model->coords.x, model->coords.y, model->coords.z);
    return obj;
}

// Moves the Boo up and down.
void yoshisTropicalIslandEndingScene_WarioTeresaFloat(omObjData *obj) {
    s32 index = obj->work[0];
    f32 angle = obj->rot.x;
    f32 y;

    angle += 5.0f;
    if (angle < 360.0f) {
        angle -= 360.0f;
    }
    y = sindf(angle) * 25.0f;
    yoshisTropicalIslandEndingScene_ModelObj[index]->coords.y = obj->rot.z;
    yoshisTropicalIslandEndingScene_ModelObj[index]->height = y + obj->rot.y - obj->rot.z;
    obj->rot.x = angle;
}

omObjData *yoshisTropicalIslandEndingScene_WarioTeresaFloatCreate(s32 no, f32 y, f32 baseY) {
    omObjData *obj;

    obj = omAddObj(0x600, 0, 0, -1, yoshisTropicalIslandEndingScene_WarioTeresaFloat);
    obj->work[0] = no;
    omSetRot(obj, 0.0f, y, baseY);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    return obj;
}

void yoshisTropicalIslandEndingScene_WarioJumpWait(omObjData *obj) {
    Object *model = yoshisTropicalIslandEndingScene_ModelObj[obj->work[0]];

    if (model->height == 0.0f) {
        model->height = model->velY = model->gravity = 0.0f;
        obj->func_ptr = yoshisTropicalIslandEndingScene_WarioJumpStart;
    }
}

// Lets a soldier jump again and again after a random time.
void yoshisTropicalIslandEndingScene_WarioJumpStart(omObjData *obj) {
    u8 index = obj->work[0];
    f32 time = obj->trans.x;

    if (time > 1.0f) {
        obj->func_ptr = yoshisTropicalIslandEndingScene_WarioJumpWait;
        obj->trans.x = obj->trans.y = obj->trans.z = obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
        yoshisTropicalIslandEndingScene_ModelObj[index]->height = yoshisTropicalIslandEndingScene_ModelObj[index]->gravity = -1.5f;
        yoshisTropicalIslandEndingScene_ModelObj[index]->velY = 20.0f;
        time = 0.0f;
    }
    time += rand8() * 0.000039215687f;
    obj->trans.x = time;
}

s16 yoshisTropicalIslandEndingScene_FireworkModelCreate(s32 file) {
    s16 model;

    model = LoadFormFile(file, 0x6AD);
    HmfModelObjAttrSet(model, 0x22000, 0x20000);
    Hu3DModelRemakeStatic(model);
    Hu3DModelVtxBufferCopy(model);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(model, 0.001f, 0.001f, 0.001f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    return model;
}

// Lets the firework burst, and hides it when it is over.
void yoshisTropicalIslandEndingScene_FireworkMain(omObjData *obj) {
    s32 no = obj->work[0];
    s32 group = obj->work[2];
    s32 index = obj->work[3];
    Firework *table = (Firework *) yoshisTropicalIslandEndingScene_FireworkGroupTbl[group];
    Vec3f *pos = &table[index].pos;
    Vec3f *scale = &table[index].scale;
    f32 height;

    Hu3DExplodeSpinAngle = obj->rot.x;
    if (obj->rot.y > 1.0f) {
        Hu3DModelAttrChange(yoshisTropicalIslandEndingScene_ModelNo[no], 4, 4);
        obj->work[1] = 0;
        omSetRot(obj, 79.0f, 0.29f, 1.0f);
        return;
    }
    Hu3DModelExplodeSet(yoshisTropicalIslandEndingScene_ModelNo[no], obj->rot.y, obj->rot.z, 2);
    obj->rot.x += 23.0f;
    if (obj->rot.x > 360.0f) {
        obj->rot.x -= 360.0f;
    }
    obj->rot.y += 0.0125f;
    obj->rot.z += (10.0f - obj->rot.z) / 67.0f;
    height = obj->rot.y * obj->rot.y * 30.0f * 5.0f;
    Hu3DModelPosSet(yoshisTropicalIslandEndingScene_ModelNo[no], pos->x, pos->y - height, pos->z);
    Hu3DModelScaleSet(yoshisTropicalIslandEndingScene_ModelNo[no], scale->x, scale->y, scale->z);
    Hu3DModelRotSet(yoshisTropicalIslandEndingScene_ModelNo[no], 0.0f, 0.0f, 0.0f);
}

// Starts a firework from the loaded models.
omObjData *yoshisTropicalIslandEndingScene_FireworkCreate(s32 no, s32 group, s32 index) {
    s16 model = yoshisTropicalIslandEndingScene_ModelNo[no];
    Firework *table = (Firework *) yoshisTropicalIslandEndingScene_FireworkGroupTbl[group];
    omObjData *obj = omAddObj(0x800, 0, 0, -1, yoshisTropicalIslandEndingScene_FireworkMain);
    Vec3f *pos;
    Vec3f *scale;

    obj->work[0] = no;
    obj->work[1] = 1;
    obj->work[2] = group;
    obj->work[3] = index;
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DMotionAttrChange(model, 2, 2);
    Hu3DModelCameraSet(model, 1);
    pos = &table[index].pos;
    scale = &table[index].scale;
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    Hu3DModelScaleSet(model, scale->x, scale->y, scale->z);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    omSetTra(obj, 0.0f, 0.0f, 1.0f);
    omSetSca(obj, 0.0f, 0.0f, 1.0f);
    omSetRot(obj, 0.0f, 0.0f, 1.0f);
    Hu3DModelPosSet(yoshisTropicalIslandEndingScene_ModelNo[no], pos->x, pos->y, pos->z);
    Hu3DModelScaleSet(yoshisTropicalIslandEndingScene_ModelNo[no], scale->x, scale->y, scale->z);
    Hu3DModelRotSet(yoshisTropicalIslandEndingScene_ModelNo[no], 0.0f, 0.0f, 0.0f);
    return obj;
}

void yoshisTropicalIslandEndingScene_FireworkKill(s32 taskNo) {
    s32 no = yoshisTropicalIslandEndingScene_TaskObj[taskNo]->work[0];

    Hu3DModelKill(yoshisTropicalIslandEndingScene_ModelNo[no]);
    yoshisTropicalIslandEndingScene_ModelNo[no] = -1;
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj[taskNo]);
    yoshisTropicalIslandEndingScene_TaskObj[taskNo] = NULL;
}

// Starts the firework again at a random place when it is over.
void yoshisTropicalIslandEndingScene_FireworkRepeat(omObjData *repeat) {
    omObjData *firework = yoshisTropicalIslandEndingScene_TaskObj[repeat->work[0]];
    s32 modelId = yoshisTropicalIslandEndingScene_ModelNo[firework->work[0]];
    u8 no = firework->work[2];
    Firework *table;
    s32 i;

    if (firework->work[1] == 0) {
        if (yoshisTropicalIslandEndingScene_FireworkSoundF != 0) {
            if (yoshisTropicalIslandEndingScene_FireworkSeF != 0) {
                PlaySound(0x62);
            } else {
                PlaySound(0x64);
            }
            yoshisTropicalIslandEndingScene_FireworkSeF = ~yoshisTropicalIslandEndingScene_FireworkSeF;
        }
        firework->work[1] = 1;
        Hu3DModelAttrChange(modelId, 4, 0);
        omSetRot(firework, 79.0f, 0.29f, 1.0f);
        table = (Firework *) yoshisTropicalIslandEndingScene_FireworkGroupTbl[no];
        for (i = 0; table[i].model != -1; i++) {
        }
        firework->work[3] = (i - 1) * rand8() / 255;
    }
}

omObjData *yoshisTropicalIslandEndingScene_FireworkRepeatCreate(s32 taskNo) {
    omObjData *obj = omAddObj(0x800, 0, 0, -1, yoshisTropicalIslandEndingScene_FireworkRepeat);

    obj->work[0] = taskNo & 0xFF;
    return obj;
}

Object *yoshisTropicalIslandEndingScene_WarioGuestCreate(WarioGuest *guest) {
    Object *obj = MBModelCreate(guest->model, guest->motions);

    if (guest->freeF != 0) {
        MBModelTempAllocFree(obj);
    }
    HuVecCopy3F(&obj->coords, &guest->pos);
    return obj;
}

// Swings the star from side to side.
void yoshisTropicalIslandEndingScene_WarioStarSwing(omObjData *obj) {
    f32 time;
    f32 scale;

    obj->rot.x += 5.0f;
    time = obj->rot.z;
    if (time > 1.0f) {
        time = 1.0f;
        obj->work[1] = 0;
    }
    scale = (1.0f - time) * 0.2f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.x = scale * sinf(obj->rot.x * 0.017453292519943295);
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.z = 1.0f;
    time += 0.005f;
    obj->rot.z = time;
}

// Moves the small stars around the star.
void yoshisTropicalIslandEndingScene_WarioStarRing(omObjData *obj) {
    s32 count = yoshisTropicalIslandEndingScene_StarNumTbl[GwSystem.unk_00];
    f32 angle;
    s32 i;

    for (i = 0; i < obj->trans.y; i++) {
        angle = (360 / count) * i;
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, sinf((angle + obj->rot.y) * 0.017453292519943295) * obj->trans.x + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y, cosf((angle + obj->rot.y) * 0.017453292519943295) * obj->trans.x + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->xScale, obj->scale.x, obj->scale.x, obj->scale.x);
    }
    obj->rot.y -= 2.0f;
    if (obj->rot.y <= 0.0f) {
        obj->rot.y += 360.0f;
    }
    obj->work[0]++;
}

// First scene of Wario's Battle Canyon: the star.
void yoshisTropicalIslandEndingScene_WarioStarScene(void) {
    omObjData *obj;
    f32 radius;
    f32 angle;
    f32 x;
    f32 scale;
    f32 time;
    s32 count = yoshisTropicalIslandEndingScene_StarNumTbl[GwSystem.unk_00];
    s32 i;

    radius = yoshisTropicalIslandEndingScene_StarRadiusTbl[yoshisTropicalIslandEndingScene_BoardNo];
    for (i = 0; i < count; i++) {
        yoshisTropicalIslandEndingScene_ModelObj[i] = MBModelCreate(0x25, NULL);
        angle = 360 / count * i * 0.017453292519943295;
        x = sinf(angle) * radius + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x;
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, x, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y, cosf(angle) * radius + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo], yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo], yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo]);
        yoshisTropicalIslandEndingScene_Trail[i] = MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj[i], 1);
    }
    obj = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_WarioStarRing);
    obj->rot.y = 0.0f;
    obj->trans.x = radius;
    obj->trans.y = count;
    obj->scale.x = yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo];
    LoadBackgroundIndex(yoshisTropicalIslandEndingScene_StarBackTbl[yoshisTropicalIslandEndingScene_BoardNo]);
    WipeColorSet(255, 255, 255);
    SetFadeInTypeAndTime(2, 24);
    PlaySound(0x48);
    HuPrcSleep(54);
    for (; radius >= 350.0f; radius -= 10.0f) {
        obj->trans.x = radius;
        if (radius - 10.0f < 350.0f) {
            WipeColorSet(255, 255, 255);
            InitFadeOut(0, 0);
            PlaySound(0x4B);
        }
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    for (i = 0; i < count; i++) {
        MBModelKill(yoshisTropicalIslandEndingScene_ModelObj[i]);
        yoshisTropicalIslandEndingScene_ModelObj[i] = NULL;
        MBTrailStop(yoshisTropicalIslandEndingScene_Trail[i]);
        yoshisTropicalIslandEndingScene_Trail[i] = NULL;
    }
    yoshisTropicalIslandEndingScene_ModelObj[0] = MBModelCreate(0x25, NULL);
    yoshisTropicalIslandEndingScene_Trail[0] = MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj[0], 1);
    Hu3DModelAttrChange(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, 0x10000, 0x10000);
    Hu3DModelRemakeStatic(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model);
    Hu3DModelColorSet(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, 255, 255, 255, 255);
    yoshisTropicalIslandEndingScene_ModelObj[0]->xScale = 2.0f * yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo];
    yoshisTropicalIslandEndingScene_ModelObj[0]->yScale = 2.0f * yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo];
    yoshisTropicalIslandEndingScene_ModelObj[0]->zScale = 2.0f * yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo];
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x = yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.y = yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.z = yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z;
    omDelObj(obj);
    obj = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_WarioStarSwing);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    obj->work[1] = 1;
    HuPrcSleep(5);
    SetFadeInTypeAndTime(0, 16);
    HuPrcSleep(16);
    for (i = 248; i >= 0; i -= 4) {
        Hu3DModelColorSet(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, i, i, i, 255);
        HuPrcVSleep();
    }
    while (obj->work[1] == 0) {
        HuPrcSleep(0);
    }
    InitFadeOut(0, 36);
    for (i = 0; i < 37; i++) {
        time = i * (1.0f / 36.0f);
        yoshisTropicalIslandEndingScene_ModelObj[0]->coords.z -= 30.0f;
        scale = 2.0f * yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo] * (1.0 - time * 0.7);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->xScale, scale, scale, scale);
        HuPrcSleep(0);
    }
    omDelObj(obj);
    MBModelKill(yoshisTropicalIslandEndingScene_ModelObj[0]);
    yoshisTropicalIslandEndingScene_ModelObj[0] = NULL;
    MBTrailStop(yoshisTropicalIslandEndingScene_Trail[0]);
    yoshisTropicalIslandEndingScene_Trail[0] = NULL;
    MBBackKill();
    HuPrcSleep(10);
}

// Loads the pictures in front of the scene.
void yoshisTropicalIslandEndingScene_WarioFrontCreate(s32 *group, s32 *anims) {
    Vec2f pos[5] = { { 16.0f, 160.0f }, { 68.0f, 152.0f }, { 160.0f, 140.0f }, { 252.0f, 152.0f }, { 304.0f, 160.0f } };
    void *data;
    s32 i;

    group[0] = SprCreate(5, 0);
    data = DataRead(0xA0154);
    anims[0] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group[0], 0, anims[0], 0);
    data = DataRead(0xA0155);
    anims[1] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group[0], 1, anims[1], 0);
    data = DataRead(0xA0156);
    anims[2] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group[0], 2, anims[2], 0);
    data = DataRead(0xA0157);
    anims[3] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group[0], 3, anims[3], 0);
    data = DataRead(0xA0158);
    anims[4] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group[0], 4, anims[4], 0);
    for (i = 0; i < 5; i++) {
        SprPrioSet(group[0], i, 0x47F4);
        SprAttrSet(group[0], i, 0xD000);
        SprPosSet(group[0], i, pos[i].x, pos[i].y);
    }
}

// The first parameter is the group number, although its type is another one.
void yoshisTropicalIslandEndingScene_WarioFrontShow(omObjData *group, s32 *anims) {
    s32 i;

    for (i = 0; i < 5; i++) {
        SprAttrReset(group->next_idx_alloc, i, 0x8000);
    }
}

// Hides sprite 0 five times instead of all five sprites.
void yoshisTropicalIslandEndingScene_WarioFrontHide(omObjData *group, s32 *anims) {
    s32 i;

    for (i = 0; i < 5; i++) {
        SprAttrSet(group->next_idx_alloc, 0, 0x8000);
    }
}

void yoshisTropicalIslandEndingScene_WarioFrontKill(s16 *group, s16 *anims) {
    s32 i;

    SprKill(group[1]);
    for (i = 0; i < 5; i++) {
        SprAnimKill(anims[i * 2 + 1]);
    }
}

// Moves the points of a flag as a wave.
void yoshisTropicalIslandEndingScene_FlagWaveSet(WaveModel *model, f32 time, s16 objNo) {
    s16 pos[3];
    f32 length = 190.0f;
    f32 start = -910.0f;
    f32 turn = 1080.0f;
    s32 first = model->objs[objNo].vtxStart;
    Vtx_t *src = &model->srcVtx[first];
    Vtx_t *dst = &model->vtxBuf[Hu3DBufNo][first];
    s16 count;
    f32 x;
    f32 base;
    f32 limit;
    f32 height;
    s16 i;

    count = model->objs[objNo].vtxNum;
    for (i = 0; i < count; i++) {
        pos[0] = src->ob[0];
        pos[1] = src->ob[1];
        pos[2] = src->ob[2];
        x = pos[0] - start;
        limit = length + 190.0f / length * x;
        base = cosdf(-time * 360.0f);
        height = (x / length * 60.0f + 30.0f) * (cosdf(x * turn / limit - time * 360.0f) - base);
        *dst = *src;
        dst->ob[0] = pos[0];
        dst->ob[1] = pos[1];
        dst->ob[2] = pos[2] + height;
        dst->cn[0] = src->cn[0];
        dst->cn[1] = src->cn[1];
        dst->cn[2] = src->cn[2];
        src++;
        dst++;
    }
}

void yoshisTropicalIslandEndingScene_FlagWave(s16 modelNo, f32 time, s8 *objName) {
    s8 objNo;
    HmfData *model;

    model = HmfModelData[modelNo].hmf;
    objNo = Hu3DObjIndexGet(model, objName);
    if (objNo != -1) {
        yoshisTropicalIslandEndingScene_FlagWaveSet(model, time, objNo);
    }
}
/* Warning: struct Hu3DMotionInfo is not defined (only forward-declared) */

void yoshisTropicalIslandEndingScene_WarioStarSceneExec(void) {
    yoshisTropicalIslandEndingScene_WarioStarScene();
}

void MBEffSlotKill(s32 index);

// The star destroys the cannon.
void yoshisTropicalIslandEndingScene_WarioCannonScene(void) {
    f32 middle;
    omObjData *obj1;
    omObjData *obj2;

    LoadBackgroundIndex(0x23);
    yoshisTropicalIslandEndingScene_ModelObj[0] = MBModelCreate(0x40, NULL);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, 275.0f, 550.0f, 1050.0f);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->rot, 0.0f, 0.0f, 1.0f);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->xScale, 0.75f, 0.75f, 0.75f);
    yoshisTropicalIslandEndingScene_TaskObj[0] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_WarioStarMain);
    omSetTra(yoshisTropicalIslandEndingScene_TaskObj[0], 0.0f, 0.0f, 0.0f);
    omSetRot(yoshisTropicalIslandEndingScene_TaskObj[0], 0.0f, 0.0f, 0.0f);
    omSetSca(yoshisTropicalIslandEndingScene_TaskObj[0], 0.75f, 0.75f, 0.75f);
    yoshisTropicalIslandEndingScene_TaskObj[0]->work[0] = 3;
    yoshisTropicalIslandEndingScene_Trail[0] = MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj[0], 1);
    yoshisTropicalIslandEndingScene_ModelObj[1] = MBModelCreate(0x2E, NULL);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[1]->coords, -150.0f, 0.0f, 1050.0f);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[1]->rot, 1.0f, 0.0f, 0.0f);
    MBEffSlotKill(yoshisTropicalIslandEndingScene_EffSlot);
    yoshisTropicalIslandEndingScene_SmokeInit(8);
    SetFadeInTypeAndTime(0, 16);
    HuPrcSleep(16);
    PlaySound(0x5E);
    middle = (-75.0f - yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x) * 0.5f + yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x;
    do {
        HuPrcSleep(0);
    } while (!(yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x < middle));
    MBTrailStop(yoshisTropicalIslandEndingScene_Trail[0]);
    yoshisTropicalIslandEndingScene_Trail[0] = NULL;
    while (yoshisTropicalIslandEndingScene_TaskObj[0]->work[0] != 4) {
        HuPrcSleep(0);
    }
    HuPrcSleep(20);
    PlaySound(0x5F);
    obj1 = yoshisTropicalIslandEndingScene_WarioDustCreate(-25.0f, 175.0f, 1050.0f);
    obj2 = yoshisTropicalIslandEndingScene_SmokeStart(8, -25.0f, 275.0f, 1075.0f);
    do {
        HuPrcSleep(0);
        yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x += 50.0f;
        yoshisTropicalIslandEndingScene_ModelObj[0]->coords.y += 50.0f;
    } while (!(yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x > 750.0f) && !(yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x > 850.0f));
    HuPrcSleep(8);
    InitFadeOut(0, 20);
    HuPrcSleep(20);
    yoshisTropicalIslandEndingScene_SmokeKill(obj2);
    omDelObj(obj1);
    MBEffSlotKill(yoshisTropicalIslandEndingScene_EffSlot);
    MBBackKill();
    yoshisTropicalIslandEndingScene_SlotKillAll();
}

void MBBackTPLvlSet(s32 arg0);

// Wario's Battle Canyon: the fireworks.
void yoshisTropicalIslandEndingScene_WarioFireworkScene(void) {
    LoadBackgroundIndex(0x25);
    MBBackTPLvlSet(0x60);
    Hu3DBackClearSet(0);
    yoshisTropicalIslandEndingScene_ModelNo[yoshisTropicalIslandEndingScene_FireworkSlot] = yoshisTropicalIslandEndingScene_FireworkModelCreate(yoshisTropicalIslandEndingScene_FireworkTbl1[0].model);
    yoshisTropicalIslandEndingScene_ModelNo[yoshisTropicalIslandEndingScene_FireworkSlot + 1] = yoshisTropicalIslandEndingScene_FireworkModelCreate(yoshisTropicalIslandEndingScene_FireworkTbl1[1].model);
    yoshisTropicalIslandEndingScene_ModelNo[yoshisTropicalIslandEndingScene_FireworkSlot + 2] = yoshisTropicalIslandEndingScene_FireworkModelCreate(yoshisTropicalIslandEndingScene_FireworkTbl1[2].model);
    yoshisTropicalIslandEndingScene_TaskObj[yoshisTropicalIslandEndingScene_FireworkSlot] = yoshisTropicalIslandEndingScene_FireworkCreate(yoshisTropicalIslandEndingScene_FireworkSlot, 0, 0);
    yoshisTropicalIslandEndingScene_TaskObj[yoshisTropicalIslandEndingScene_FireworkSlot + 1] = yoshisTropicalIslandEndingScene_FireworkCreate(yoshisTropicalIslandEndingScene_FireworkSlot + 1, 0, 1);
    yoshisTropicalIslandEndingScene_TaskObj[yoshisTropicalIslandEndingScene_FireworkSlot + 2] = yoshisTropicalIslandEndingScene_FireworkCreate(yoshisTropicalIslandEndingScene_FireworkSlot + 2, 0, 2);
    PlaySound(0x64);
    yoshisTropicalIslandEndingScene_TaskObj[yoshisTropicalIslandEndingScene_FireworkSlot + 3] = yoshisTropicalIslandEndingScene_FireworkRepeatCreate(yoshisTropicalIslandEndingScene_FireworkSlot);
    yoshisTropicalIslandEndingScene_TaskObj[yoshisTropicalIslandEndingScene_FireworkSlot + 4] = yoshisTropicalIslandEndingScene_FireworkRepeatCreate(yoshisTropicalIslandEndingScene_FireworkSlot + 1);
    yoshisTropicalIslandEndingScene_TaskObj[yoshisTropicalIslandEndingScene_FireworkSlot + 5] = yoshisTropicalIslandEndingScene_FireworkRepeatCreate(yoshisTropicalIslandEndingScene_FireworkSlot + 2);
    SetFadeInTypeAndTime(0, 16);
    HuPrcSleep(6);
    HuPrcSleep(48);
    yoshisTropicalIslandEndingScene_FireworkSeF = 0;
    PlayMusic(2);
    HuPrcSleep(72);
    InitFadeOut(0, 20);
    HuPrcSleep(20);
    yoshisTropicalIslandEndingScene_FireworkKill(yoshisTropicalIslandEndingScene_FireworkSlot);
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj[yoshisTropicalIslandEndingScene_FireworkSlot + 3]);
    yoshisTropicalIslandEndingScene_TaskObj[yoshisTropicalIslandEndingScene_FireworkSlot + 3] = NULL;
    yoshisTropicalIslandEndingScene_FireworkKill(yoshisTropicalIslandEndingScene_FireworkSlot + 1);
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj[yoshisTropicalIslandEndingScene_FireworkSlot + 4]);
    yoshisTropicalIslandEndingScene_TaskObj[yoshisTropicalIslandEndingScene_FireworkSlot + 4] = NULL;
    yoshisTropicalIslandEndingScene_FireworkKill(yoshisTropicalIslandEndingScene_FireworkSlot + 2);
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj[yoshisTropicalIslandEndingScene_FireworkSlot + 5]);
    yoshisTropicalIslandEndingScene_TaskObj[yoshisTropicalIslandEndingScene_FireworkSlot + 5] = NULL;
    MBBackTPLvlSet(0xFF);
    Hu3DBackClearSet(1);
    MBBackKill();
    yoshisTropicalIslandEndingScene_SlotKillAll();
}

// Start and goal of the four soldiers.
const Vec3f yoshisTropicalIslandEndingScene_WarioMarchPosTbl[] = {
    { 500.0f, 0.0f, 1485.0f },
    { 650.0f, 0.0f, 1485.0f },
    { 975.0f, 0.0f, 1485.0f },
    { 1125.0f, 0.0f, 1485.0f },
    { -325.0f, 0.0f, 1485.0f },
    { -175.0f, 0.0f, 1485.0f },
    { 175.0f, 0.0f, 1485.0f },
    { 325.0f, 0.0f, 1485.0f },
};

const Vec3f yoshisTropicalIslandEndingScene_WarioMarchGoal = { 0.0f, 0.0f, 1475.0f };

const LoserPosList yoshisTropicalIslandEndingScene_WarioLoserPosTbl = { {
    { 165.0f, 200.0f, 1000.0f },
    { 125.0f, 175.0f, 1000.0f },
    { 165.0f, 225.0f, 1000.0f },
    { 125.0f, 195.0f, 1000.0f },
    { 165.0f, 155.0f, 1000.0f },
    { 125.0f, 150.0f, 1000.0f },
} };
const LoserAngleList yoshisTropicalIslandEndingScene_WarioLoserAngleTbl = { { 30.0f, -30.0f, 30.0f, 30.0f, 30.0f, 30.0f } };
const Vec3f yoshisTropicalIslandEndingScene_WarioStarGoal = { 0.0f, 310.0f, 2165.0f };

// Wario's Battle Canyon: the parade.
void yoshisTropicalIslandEndingScene_WarioParadeScene(void) {
    s32 saved[16];
    s32 view[2];
    Vec3f look;
    f32 x;
    f32 endX;
    s32 i;

    LoadBackgroundIndex(34);
    yoshisTropicalIslandEndingScene_WarioFrontCreate(view, saved);
    look = yoshisTropicalIslandEndingScene_WarioMarchGoal;
    MBPlayerModelCreate(GwCommon.boardWork[0], (void *) yoshisTropicalIslandEndingScene_WarioCharMotTbl[GwPlayer[GwCommon.boardWork[0]].character]);
    MBMotionSet(GwPlayer[GwCommon.boardWork[0]].player_obj, 0, 2);
    GwPlayer[GwCommon.boardWork[0]].flags |= 2;
    HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[0]].player_obj->coords, 812.5f, 0.0f, 1475.0f);
    MBVecDirGet(&GwPlayer[GwCommon.boardWork[0]].player_obj->coords, &look, &GwPlayer[GwCommon.boardWork[0]].player_obj->rot);
    yoshisTropicalIslandEndingScene_ModelObj6[0] = MBModelCreate(15, NULL);
    yoshisTropicalIslandEndingScene_ModelObj6[1] = MBModelCreate(14, NULL);
    yoshisTropicalIslandEndingScene_ModelObj6[2] = MBModelCreate(15, NULL);
    yoshisTropicalIslandEndingScene_ModelObj6[3] = MBModelCreate(14, NULL);
    for (i = 0; i < 4; i++) {
        Hu3DMotionSpeedSet(*yoshisTropicalIslandEndingScene_ModelObj6[i]->omObj1->model, 2.0f);
    }
    Hu3DMotionSpeedSet(*GwPlayer[GwCommon.boardWork[0]].player_obj->omObj1->model, 2.0f);
    for (i = 0; i < 4; i++) {
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj6[i]->coords, yoshisTropicalIslandEndingScene_WarioMarchPosTbl[i].x, yoshisTropicalIslandEndingScene_WarioMarchPosTbl[i].y, yoshisTropicalIslandEndingScene_WarioMarchPosTbl[i].z);
        MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj6[i]->coords, &yoshisTropicalIslandEndingScene_WarioMarchPosTbl[i + 4], &yoshisTropicalIslandEndingScene_ModelObj6[i]->rot);
    }
    yoshisTropicalIslandEndingScene_ModelObj1[0] = MBModelCreate(50, NULL);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj1[0]->coords, -100.0f, 0.0f, 1237.5f);
    Hu3DModelVtxBufferCopy(*yoshisTropicalIslandEndingScene_ModelObj1[0]->omObj1->model);
    yoshisTropicalIslandEndingScene_TaskObj1[0] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_WarioFlagMain);
    yoshisTropicalIslandEndingScene_TaskObj1[0]->trans.x = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj1[0]->work[0] = 1;
    HuGfxFrameBufferNumSet(2);
    MBBackTPLvlSet(192);
    Hu3DBackClearSet(0);
    yoshisTropicalIslandEndingScene_ModelNo10.no0 = yoshisTropicalIslandEndingScene_FireworkModelCreate(yoshisTropicalIslandEndingScene_FireworkTbl2[0].model);
    yoshisTropicalIslandEndingScene_ModelNo10.no1 = yoshisTropicalIslandEndingScene_FireworkModelCreate(yoshisTropicalIslandEndingScene_FireworkTbl2[1].model);
    yoshisTropicalIslandEndingScene_ModelNo10.no2 = yoshisTropicalIslandEndingScene_FireworkModelCreate(yoshisTropicalIslandEndingScene_FireworkTbl2[2].model);
    SetFadeInTypeAndTime(0, 16);
    HuPrcSleep(6);
    yoshisTropicalIslandEndingScene_TaskObj1[9] = yoshisTropicalIslandEndingScene_FireworkCreate(10, 1, 0);
    yoshisTropicalIslandEndingScene_TaskObj1[10] = yoshisTropicalIslandEndingScene_FireworkCreate(11, 1, 1);
    yoshisTropicalIslandEndingScene_TaskObj1[11] = yoshisTropicalIslandEndingScene_FireworkCreate(12, 1, 2);
    yoshisTropicalIslandEndingScene_TaskObj1[12] = yoshisTropicalIslandEndingScene_FireworkRepeatCreate(10);
    yoshisTropicalIslandEndingScene_TaskObj1[13] = yoshisTropicalIslandEndingScene_FireworkRepeatCreate(11);
    yoshisTropicalIslandEndingScene_TaskObj1[14] = yoshisTropicalIslandEndingScene_FireworkRepeatCreate(12);
    HuPrcSleep(10);
    yoshisTropicalIslandEndingScene_WarioFrontShow((omObjData *) view, saved);
    x = yoshisTropicalIslandEndingScene_WarioMarchPosTbl[0].x - yoshisTropicalIslandEndingScene_WarioMarchPosTbl[4].x;
    if (yoshisTropicalIslandEndingScene_ModelObj6[0]->coords.x >= yoshisTropicalIslandEndingScene_WarioMarchPosTbl[4].x) {
        do {
            HuPrcSleep(0);
            yoshisTropicalIslandEndingScene_ModelObj6[0]->coords.x = x + (endX = yoshisTropicalIslandEndingScene_WarioMarchPosTbl[4].x);
            yoshisTropicalIslandEndingScene_ModelObj6[1]->coords.x = x + yoshisTropicalIslandEndingScene_WarioMarchPosTbl[5].x;
            yoshisTropicalIslandEndingScene_ModelObj6[2]->coords.x = x + yoshisTropicalIslandEndingScene_WarioMarchPosTbl[6].x;
            yoshisTropicalIslandEndingScene_ModelObj6[3]->coords.x = x + yoshisTropicalIslandEndingScene_WarioMarchPosTbl[7].x;
            GwPlayer[GwCommon.boardWork[0]].player_obj->coords.x = x + 0.0f;
            x -= 6.5f;
        } while (yoshisTropicalIslandEndingScene_ModelObj6[0]->coords.x >= endX);
    }
    MBMotionShiftSet(GwPlayer[GwCommon.boardWork[0]].player_obj, -1, 0, 8, 2);
    HuPrcSleep(8);
    MBTweenTurnCreate(GwCommon.boardWork[0], Hu3DCameraCur, 8, NULL);
    for (i = 0; i < 4; i++) {
        Hu3DMotionSpeedSet(*yoshisTropicalIslandEndingScene_ModelObj6[i]->omObj1->model, 1.0f);
    }
    Hu3DMotionSpeedSet(*GwPlayer[GwCommon.boardWork[0]].player_obj->omObj1->model, 1.0f);
    for (i = 0; i < 4; i++) {
        MBTweenTurnCreate(0, Hu3DCameraCur, 8, yoshisTropicalIslandEndingScene_ModelObj6[i]);
    }
    HuPrcSleep(20);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 1, 2);
    yoshisTropicalIslandEndingScene_TaskObj6[0] = omAddObj(0x400, 0, 0, -1, yoshisTropicalIslandEndingScene_WarioJumpStart);
    yoshisTropicalIslandEndingScene_TaskObj6[0]->work[0] = 6;
    yoshisTropicalIslandEndingScene_TaskObj6[1] = omAddObj(0x400, 0, 0, -1, yoshisTropicalIslandEndingScene_WarioJumpStart);
    yoshisTropicalIslandEndingScene_TaskObj6[1]->work[0] = 7;
    yoshisTropicalIslandEndingScene_TaskObj6[2] = omAddObj(0x400, 0, 0, -1, yoshisTropicalIslandEndingScene_WarioJumpStart);
    yoshisTropicalIslandEndingScene_TaskObj6[2]->work[0] = 8;
    yoshisTropicalIslandEndingScene_TaskObj6[3] = omAddObj(0x400, 0, 0, -1, yoshisTropicalIslandEndingScene_WarioJumpStart);
    yoshisTropicalIslandEndingScene_TaskObj6[3]->work[0] = 9;
    HuPrcSleep(57);
    MBBackTPLvlSet(255);
    Hu3DBackClearSet(1);
    HuPrcSleep(3);
    HuGfxFrameBufferNumSet(3);
    yoshisTropicalIslandEndingScene_WarioFrontHide((omObjData *) view, saved);
    yoshisTropicalIslandEndingScene_WarioFrontKill((s16 *) view, (s16 *) saved);
    InitFadeOut(1, 20);
    HuPrcSleep(20);
    yoshisTropicalIslandEndingScene_FireworkKill(10);
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj6[7]);
    yoshisTropicalIslandEndingScene_TaskObj6[7] = NULL;
    yoshisTropicalIslandEndingScene_FireworkKill(11);
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj6[8]);
    yoshisTropicalIslandEndingScene_TaskObj6[8] = NULL;
    yoshisTropicalIslandEndingScene_FireworkKill(12);
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj6[9]);
    yoshisTropicalIslandEndingScene_TaskObj6[9] = NULL;
    MBBackKill();
    yoshisTropicalIslandEndingScene_SlotKillAll();
}

// Wario's Battle Canyon: the last player.
void yoshisTropicalIslandEndingScene_WarioLoserScene(void) {
    Mat4 mtx;
    LoserPosList positions;
    LoserAngleList angles;
    omObjData *obj;
    s16 model;

    LoadBackgroundIndex(0x23);
    positions = yoshisTropicalIslandEndingScene_WarioLoserPosTbl;
    angles = yoshisTropicalIslandEndingScene_WarioLoserAngleTbl;
    MBPlayerModelCreate(GwCommon.boardWork[3], (void *) yoshisTropicalIslandEndingScene_WarioCharMotTbl2[GwPlayer[GwCommon.boardWork[3]].character]);
    GwPlayer[GwCommon.boardWork[3]].flags |= 2;
    HuVecCopy3F(&GwPlayer[GwCommon.boardWork[3]].player_obj->coords, &positions.pos[GwPlayer[GwCommon.boardWork[3]].character]);
    HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[3]].player_obj->rot, -1.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[3]].player_obj->xScale, 0.55f, 0.55f, 0.55f);
    GwPlayer[GwCommon.boardWork[3]].player_obj->flags |= 1;
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[3]].player_obj, 0, 2);
    model = *GwPlayer[GwCommon.boardWork[3]].player_obj->omObj1->model;
    guRotateF(mtx, angles.angle[GwPlayer[GwCommon.boardWork[3]].character], 1.0f, 0.0f, 0.0f);
    guMtxCatF(mtx, HmfModelData[model].mtx, HmfModelData[model].mtx);
    yoshisTropicalIslandEndingScene_ModelObj1[0] = MBModelCreate(0x2F, NULL);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj1[0]->coords, 25.0f, 0.0f, 1050.0f);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj1[0]->rot, 1.0f, 0.0f, 0.0f);
    yoshisTropicalIslandEndingScene_ModelObj1[1] = MBModelCreate(6, yoshisTropicalIslandEndingScene_WarioKoopaMotTbl);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj1[1]->coords, -240.0f, 0.0f, 945.0f);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj1[1]->rot, 1.0f, 0.0f, 0.0f);
    MBEffSlotKill(yoshisTropicalIslandEndingScene_EffSlot);
    yoshisTropicalIslandEndingScene_SmokeInit(8);
    SetFadeInTypeAndTime(1, 16);
    HuPrcSleep(36);
    MBMotionShiftSet(yoshisTropicalIslandEndingScene_ModelObj1[1], 4, 0, 10, 0);
    MBModelMotionWait(yoshisTropicalIslandEndingScene_ModelObj1[1]);
    MBMotionShiftSet(yoshisTropicalIslandEndingScene_ModelObj1[1], 2, 0, 20, 2);
    PlaySound(0x5F);
    yoshisTropicalIslandEndingScene_TaskObj1[0] = yoshisTropicalIslandEndingScene_WarioDustCreate(125.0f, 175.0f, 1050.0f);
    obj = yoshisTropicalIslandEndingScene_SmokeStart(8, 150.0f, 275.0f, 1075.0f);
    do {
        HuPrcSleep(0);
        GwPlayer[GwCommon.boardWork[3]].player_obj->coords.x += 40.0f;
        GwPlayer[GwCommon.boardWork[3]].player_obj->coords.y += 40.0f;
    } while (!(GwPlayer[GwCommon.boardWork[3]].player_obj->coords.x > 750.0f) && !(GwPlayer[GwCommon.boardWork[3]].player_obj->coords.x > 850.0f));
    HuPrcSleep(30);
    InitFadeOut(1, 20);
    MBEffSlotKill(yoshisTropicalIslandEndingScene_EffSlot);
    HuPrcSleep(20);
    yoshisTropicalIslandEndingScene_SmokeKill(obj);
    MBBackKill();
    yoshisTropicalIslandEndingScene_SlotKillAll();
}

// Wario's Battle Canyon: the last picture.
void yoshisTropicalIslandEndingScene_WarioFinalScene(void) {
    s32 saved[16];
    s32 view[2];
    Mat4 mtx;
    Vec3f target;
    Vec3f center;
    Vec3f from;
    Vec3f to;
    Vec3f pos;
    Vec3f goal;
    Vec3f from2;
    Vec3f to2;
    f32 time;
    f32 rate;
    f32 value;
    s16 model;
    s32 i;

    LoadBackgroundIndex(0x22);
    yoshisTropicalIslandEndingScene_WarioFrontCreate(view, saved);
    for (i = 0; i < 4; i++) {
        if (GwCommon.boardWork[0] == i) {
            MBPlayerModelCreate(i, (void *) yoshisTropicalIslandEndingScene_WarioCharMotTbl3[GwPlayer[i].character]);
        } else if (GwCommon.boardWork[3] == i) {
            MBPlayerModelCreate(i, (void *) yoshisTropicalIslandEndingScene_WarioCharMotTbl4[GwPlayer[i].character]);
        } else {
            MBPlayerModelDefaultCreate(i);
        }
        GwPlayer[i].flags |= 2;
        HuCharFaceMotionLoad(*GwPlayer[i].player_obj->omObj1->model, GwPlayer[i].character, 0);
    }
    for (i = 0; i < 4; i++) {
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[i]].player_obj->coords, yoshisTropicalIslandEndingScene_WarioPlayerPosTbl[i].x, yoshisTropicalIslandEndingScene_WarioPlayerPosTbl[i].y, yoshisTropicalIslandEndingScene_WarioPlayerPosTbl[i].z);
    }
    model = *GwPlayer[GwCommon.boardWork[3]].player_obj->omObj1->model;
    MBMotionSet(GwPlayer[GwCommon.boardWork[3]].player_obj, 0, 2);
    MBModelDispOff(GwPlayer[GwCommon.boardWork[3]].player_obj);
    GwPlayer[GwCommon.boardWork[3]].player_obj->flags |= 1;
    HuVecCopyXYZ(&target, 400.0f, 300.0f, 1160.0f);
    MBVecDirGet(&GwPlayer[GwCommon.boardWork[3]].player_obj->coords, &target, &GwPlayer[GwCommon.boardWork[3]].player_obj->rot);
    guRotateF(mtx, 25.0f, 1.0f, 0.0f, 0.0f);
    guMtxCatF(mtx, HmfModelData[model].mtx, HmfModelData[model].mtx);
    HuVecCopyXYZ(&center, -500.0f, 600.0f, 1160.0f);
    HuVecCopy3F(&GwPlayer[GwCommon.boardWork[3]].player_obj->coords, &center);
    yoshisTropicalIslandEndingScene_ModelObj[0] = yoshisTropicalIslandEndingScene_WarioGuestCreate(&yoshisTropicalIslandEndingScene_WarioGuestTbl[0]);
    yoshisTropicalIslandEndingScene_ModelObj[1] = yoshisTropicalIslandEndingScene_WarioGuestCreate(&yoshisTropicalIslandEndingScene_WarioGuestTbl[1]);
    yoshisTropicalIslandEndingScene_ModelObj[5] = yoshisTropicalIslandEndingScene_WarioGuestCreate(&yoshisTropicalIslandEndingScene_WarioGuestTbl[5]);
    yoshisTropicalIslandEndingScene_ModelObj[6] = yoshisTropicalIslandEndingScene_WarioGuestCreate(&yoshisTropicalIslandEndingScene_WarioGuestTbl[6]);
    yoshisTropicalIslandEndingScene_ModelObj[2] = yoshisTropicalIslandEndingScene_WarioGuestCreate(&yoshisTropicalIslandEndingScene_WarioGuestTbl[2]);
    MBVecDirGet(&GwPlayer[GwCommon.boardWork[0]].player_obj->coords, &center, &GwPlayer[GwCommon.boardWork[0]].player_obj->rot);
    MBVecDirGet(&GwPlayer[GwCommon.boardWork[1]].player_obj->coords, &center, &GwPlayer[GwCommon.boardWork[1]].player_obj->rot);
    MBVecDirGet(&GwPlayer[GwCommon.boardWork[2]].player_obj->coords, &center, &GwPlayer[GwCommon.boardWork[2]].player_obj->rot);
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &center, &yoshisTropicalIslandEndingScene_ModelObj[0]->rot);
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[5]->coords, &center, &yoshisTropicalIslandEndingScene_ModelObj[5]->rot);
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[6]->coords, &center, &yoshisTropicalIslandEndingScene_ModelObj[6]->rot);
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[2]->coords, &center, &yoshisTropicalIslandEndingScene_ModelObj[2]->rot);
    Hu3DModelVtxBufferCopy(*yoshisTropicalIslandEndingScene_ModelObj[1]->omObj1->model);
    yoshisTropicalIslandEndingScene_TaskObj[1] = omAddObj(0x800, 0, 0, -1, yoshisTropicalIslandEndingScene_WarioFlagMain);
    yoshisTropicalIslandEndingScene_TaskObj[1]->trans.x = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj[1]->work[0] = 1;
    yoshisTropicalIslandEndingScene_ModelNo[11] = yoshisTropicalIslandEndingScene_FireworkModelCreate(yoshisTropicalIslandEndingScene_FireworkTbl3[0].model);
    yoshisTropicalIslandEndingScene_ModelNo[12] = yoshisTropicalIslandEndingScene_FireworkModelCreate(yoshisTropicalIslandEndingScene_FireworkTbl3[1].model);
    HuPrcSleep(3);
    SetFadeInTypeAndTime(1, 16);
    HuPrcSleep(16);
    yoshisTropicalIslandEndingScene_WarioFrontShow((omObjData *) view, saved);
    HuGfxFrameBufferNumSet(2);
    MBBackTPLvlSet(0xC0);
    Hu3DBackClearSet(0);
    HuVecCopyXYZ(&from, -500.0f, 600.0f, 1160.0f);
    HuVecCopyXYZ(&to, 850.0f, 250.0f, 1160.0f);
    MBModelDispOn(GwPlayer[GwCommon.boardWork[3]].player_obj);
    GwPlayer[GwCommon.boardWork[3]].player_obj->flags |= 1;
    MBVecDirGet(&GwPlayer[GwCommon.boardWork[3]].player_obj->coords, &to, &GwPlayer[GwCommon.boardWork[3]].player_obj->rot);
    time = 0.0f;
    do {
        HuPrcSleep(0);
        if (time > 100.0f) {
            time = 100.0f;
        }
        HuVecCopyXYZ(&pos, (to.x - from.x) * 0.01f * time + from.x, (to.y - from.y) * 0.01f * time + from.y, (to.z - from.z) * 0.01f * time + from.z);
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[3]].player_obj->coords, pos.x, pos.y, pos.z);
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[3]].player_obj->xScale, 0.001f, 0.001f, 0.001f);
        for (i = 0; i < 3; i++) {
            MBVecDirGet(&GwPlayer[GwCommon.boardWork[i]].player_obj->coords, &GwPlayer[GwCommon.boardWork[3]].player_obj->coords, &GwPlayer[GwCommon.boardWork[i]].player_obj->rot);
        }
        MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[5]->coords, &GwPlayer[GwCommon.boardWork[3]].player_obj->coords, &yoshisTropicalIslandEndingScene_ModelObj[5]->rot);
        MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[6]->coords, &GwPlayer[GwCommon.boardWork[3]].player_obj->coords, &yoshisTropicalIslandEndingScene_ModelObj[6]->rot);
        MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[2]->coords, &GwPlayer[GwCommon.boardWork[3]].player_obj->coords, &yoshisTropicalIslandEndingScene_ModelObj[2]->rot);
        if (time > 30.0f && yoshisTropicalIslandEndingScene_TaskObj[11] == NULL) {
            HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_FireworkTbl3[0].pos, pos.x, pos.y, pos.z);
            yoshisTropicalIslandEndingScene_TaskObj[11] = yoshisTropicalIslandEndingScene_FireworkCreate(11, 2, 0);
        } else if (time > 60.0f && yoshisTropicalIslandEndingScene_TaskObj[12] == NULL) {
            HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_FireworkTbl3[1].pos, pos.x, pos.y, pos.z);
            yoshisTropicalIslandEndingScene_TaskObj[12] = yoshisTropicalIslandEndingScene_FireworkCreate(12, 2, 1);
        }
        time += 2.5f;
    } while (time <= 100.0f);
    do {
        HuPrcSleep(0);
    } while (yoshisTropicalIslandEndingScene_TaskObj[12]->work[1] != 0);
    yoshisTropicalIslandEndingScene_FireworkKill(11);
    yoshisTropicalIslandEndingScene_FireworkKill(12);
    MBPlayerModelKill(GwCommon.boardWork[3]);
    MBBackTPLvlSet(0xFF);
    Hu3DBackClearSet(1);
    yoshisTropicalIslandEndingScene_WarioFrontHide((omObjData *) view, saved);
    HuPrcSleep(3);
    yoshisTropicalIslandEndingScene_WarioFrontKill((s16 *) view, (s16 *) saved);
    HuPrcSleep(1);
    HuGfxFrameBufferNumSet(3);
    for (i = 0; i < 3; i++) {
        MBTweenTurnCreate(GwCommon.boardWork[i], &Hu3DCameraCur->pos, 8, NULL);
    }
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 8, yoshisTropicalIslandEndingScene_ModelObj[5]);
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 8, yoshisTropicalIslandEndingScene_ModelObj[6]);
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 8, yoshisTropicalIslandEndingScene_ModelObj[2]);
    HuPrcSleep(8);
    yoshisTropicalIslandEndingScene_ModelObj[7] = yoshisTropicalIslandEndingScene_WarioGuestCreate(&yoshisTropicalIslandEndingScene_WarioGuestTbl[7]);
    yoshisTropicalIslandEndingScene_ModelObj[3] = yoshisTropicalIslandEndingScene_WarioGuestCreate(&yoshisTropicalIslandEndingScene_WarioGuestTbl[3]);
    yoshisTropicalIslandEndingScene_ModelObj[4] = yoshisTropicalIslandEndingScene_WarioGuestCreate(&yoshisTropicalIslandEndingScene_WarioGuestTbl[4]);
    MBMotionSet(yoshisTropicalIslandEndingScene_ModelObj[3], 0, 2);
    MBFlagCreate(*yoshisTropicalIslandEndingScene_ModelObj[3]->omObj1->model);
    yoshisTropicalIslandEndingScene_TaskObj[4] = yoshisTropicalIslandEndingScene_WarioFloatCreate(4, yoshisTropicalIslandEndingScene_WarioGuestTbl[4].pos.y, 0.0f);
    yoshisTropicalIslandEndingScene_TaskObj[4]->work[0] = 4;
    yoshisTropicalIslandEndingScene_TaskObj[7] = yoshisTropicalIslandEndingScene_WarioTeresaFloatCreate(7, yoshisTropicalIslandEndingScene_WarioGuestTbl[7].pos.y, 0.0f);
    yoshisTropicalIslandEndingScene_TaskObj[7]->work[0] = 7;
    yoshisTropicalIslandEndingScene_ModelObj[7]->flags |= 1;
    Hu3DModelColorChangeInit(*yoshisTropicalIslandEndingScene_ModelObj[7]->omObj1->model);
    yoshisTropicalIslandEndingScene_ModelObj[3]->coords.x = yoshisTropicalIslandEndingScene_WarioGuestTbl[3].pos.x - 400.0f;
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[3]->coords, &yoshisTropicalIslandEndingScene_WarioGuestTbl[3].pos, &yoshisTropicalIslandEndingScene_ModelObj[3]->rot);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 0, 2);
    goal = yoshisTropicalIslandEndingScene_WarioStarGoal;
    MBTweenMoveCreate(0, &goal, 80, yoshisTropicalIslandEndingScene_ModelObj[0]);
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 80, yoshisTropicalIslandEndingScene_ModelObj[0]);
    yoshisTropicalIslandEndingScene_Trail[0] = MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj[0], 1);
    HuVecCopyXYZ(&from2, GwPlayer[GwCommon.boardWork[0]].player_obj->coords.x, GwPlayer[GwCommon.boardWork[0]].player_obj->coords.y, GwPlayer[GwCommon.boardWork[0]].player_obj->coords.z);
    HuVecCopyXYZ(&to2, 0.0f, 0.0f, 2165.0f);
    for (i = 0; i < 81; i++) {
        rate = i * 0.0125f;
        value = (1.0f - rate) * 255.0f;
        Hu3DModelTPLvlSet(*yoshisTropicalIslandEndingScene_ModelObj[7]->omObj1->model, value);
        value = (1.0f - kmc_sqrtf(rate)) * 500.0f;
        yoshisTropicalIslandEndingScene_TaskObj[4]->rot.y = value + yoshisTropicalIslandEndingScene_WarioGuestTbl[4].pos.y;
        value = (1.0f - rate) * -400.0f;
        yoshisTropicalIslandEndingScene_ModelObj[3]->coords.x = value + yoshisTropicalIslandEndingScene_WarioGuestTbl[3].pos.x;
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[0]].player_obj->coords, (to2.x - from2.x) * rate + from2.x, (to2.y - from2.y) * rate + from2.y, (to2.z - from2.z) * rate + from2.z);
        HuPrcSleep(0);
    }
    yoshisTropicalIslandEndingScene_TaskObj[0] = yoshisTropicalIslandEndingScene_WarioStarFloatCreate(0);
    MBMotionShiftSet(yoshisTropicalIslandEndingScene_ModelObj[3], -1, 0, 8, 2);
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 8, yoshisTropicalIslandEndingScene_ModelObj[3]);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 1, 0);
}

// Plays the scenes of Wario's Battle Canyon one after another.
void yoshisTropicalIslandEndingScene_WarioEndingExec(void) {
    yoshisTropicalIslandEndingScene_FireworkSoundF = 1;
    HuPrcSleep(3);
    yoshisTropicalIslandEndingScene_WarioStarSceneExec();
    HuPrcSleep(3);
    yoshisTropicalIslandEndingScene_WarioCannonScene();
    yoshisTropicalIslandEndingScene_FireworkSoundF = 0;
    D_8010F874_YoshisTropicalIslandEndingScene = 0;
    HuPrcSleep(3);
    yoshisTropicalIslandEndingScene_WarioFireworkScene();
    HuPrcSleep(3);
    yoshisTropicalIslandEndingScene_WarioParadeScene();
    HuPrcSleep(3);
    yoshisTropicalIslandEndingScene_WarioLoserScene();
    HuPrcSleep(3);
    yoshisTropicalIslandEndingScene_WarioFinalScene();
}
