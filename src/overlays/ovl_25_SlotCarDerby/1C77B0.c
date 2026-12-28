// Slot Car Derby: the starter, the start lights, the time, the smoke and the fire.
// Flat animations in the 3D picture are also here.
#include "common.h"
#include "SlotCarDerby.h"

// Makes the starter, the lights, the balloons and the sparks.
void slotCarDerby_StageCreate(s16 course) {
    s32 i;
    SlotCarSign *sign;

    MgFloorObjs[MgFloorObjNum++] = omAddObj(10, 5, 8, -1, slotCarDerby_StarterInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(11, 0, 0, -1, slotCarDerby_SignInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(12, 0, 0, -1, slotCarDerby_EffectInit);
    slotCarDerby_Signs = HuMemDirectMalloc(SIGN_NUM * sizeof(SlotCarSign));
    for (i = 0; i < SIGN_NUM; i++) {
        sign = &((SlotCarSign *)slotCarDerby_Signs)[i];
        sign->state = 0;
        sign->flags = 0;
        sign->time = 0;
        sign->unk0C = 0;
        sign->pos.x = sign->pos.y = sign->pos.z = 0.0f;
        sign->rot.x = sign->rot.y = sign->rot.z = 0.0f;
        sign->scale.x = sign->scale.y = sign->scale.z = 0.0f;
        sign->work[0][0] = sign->work[0][1] = sign->work[0][2] = sign->work[0][3] = 0;
        sign->work[1][0] = sign->work[1][1] = sign->work[1][2] = sign->work[1][3] = 0;
        sign->work[2][0] = sign->work[2][1] = sign->work[2][2] = sign->work[2][3] = 0;
        sign->work[3][0] = sign->work[3][1] = sign->work[3][2] = sign->work[3][3] = 0;
    }
    slotCarDerby_FlatAnimInit(48);
    slotCarDerby_FlatAnimDraw();
    slotCarDerby_StageNo = course;
    if (slotCarDerby_GameMode == 2) {
        slotCarDerby_IsStarterRacing = 1;
    }
}

// Creates the starter.
void slotCarDerby_StarterInit(omObjData *obj) {
    MgPlayerData *data;

    obj->func_ptr = slotCarDerby_StarterMain;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    if (slotCarDerby_IsStarterRacing == 0) {
        obj->model[0] = LoadFormFile(0x70000, 0x499);
        obj->model[1] = ModelRead(0x39000D, 0x489);
    } else {
        obj->model[0] = LoadFormFile(0x70000, 0x49D);
        obj->model[1] = ModelRead(0x39000D, 0x48D);
    }
    obj->model[4] = ModelRead(0x39000C, 0x99);
    obj->model[2] = ModelRead(0x39000E, 0x49D);
    obj->model[3] = ModelRead(0x39000F, 0x49D);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    OBJ_WORK_ALLOC(obj, MgPlayerData);
    data = obj->data;
    // The original takes the wrong size here: the entries are MgPlayerMotion.
    data->motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(data->motions, 0, obj->mtncnt * sizeof(MgPlayerData));
    data->loopCount = 0xFFFF;
    MgPlayerMotionRegister(obj, 0, 0x390011, 1, 0);
    MgPlayerMotionRegister(obj, 1, 0x390012, 1, 0);
    obj->trans.x = slotCarDerby_StarterPos[slotCarDerby_StageNo].x * 10.0;
    obj->trans.y = slotCarDerby_StarterPos[slotCarDerby_StageNo].y * 10.0;
    obj->trans.z = slotCarDerby_StarterPos[slotCarDerby_StageNo].z * 10.0;
    obj->scale.x = obj->scale.y = obj->scale.z = 2.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelPosSet(obj->model[4], obj->trans.x, obj->trans.y - 240.0, obj->trans.z - 40.0);
    Hu3DModelScaleSet(obj->model[4], obj->scale.x, obj->scale.y, obj->scale.z);
    slotCarDerby_WorkPtrSet(obj, slotCarDerby_Signs);
}

// Creates the start lights, the time and the record.
void slotCarDerby_SignInit(omObjData *obj) {
    SlotCarSign *lamp;
    SlotCarSign *sign;
    void *file;
    s32 anim;
    s32 shadow;
    s32 mark;
    s32 mark2;
    s32 i;
    s32 time;

    obj->func_ptr = slotCarDerby_SignMain;
    lamp = &((SlotCarSign *) slotCarDerby_Signs)[1];
    slotCarDerby_WorkPtrSet(obj, lamp);
    slotCarDerby_RecordTime = GWMgRecordGet(slotCarDerby_StageNo + 1);
    slotCarDerby_RecordDigits[4] = slotCarDerby_RecordTime % 3 * 3;
    time = slotCarDerby_RecordTime / 3;
    slotCarDerby_RecordDigits[3] = time % 10;
    time /= 10;
    slotCarDerby_RecordDigits[2] = time % 10;
    time /= 10;
    slotCarDerby_RecordDigits[1] = time % 6;
    time /= 6;
    if (time >= 9) {
        slotCarDerby_RecordDigits[0] = 9;
    } else {
        slotCarDerby_RecordDigits[0] = time;
    }
    slotCarDerby_TimeSprite = SprCreate(7, 5);
    file = DataRead(0x87);
    anim = SprAnimRead(file);
    DataClose(file);
    slotCarDerby_RecordSprite = SprCreate(7, 5);
    file = DataRead(0x87);
    shadow = SprAnimRead(file);
    DataClose(file);
    slotCarDerby_PaletteTint(shadow, 0, 0x100, 0);
    SprPosSet(slotCarDerby_RecordSprite, 0, 230, 28);
    SprAnimSet(slotCarDerby_RecordSprite, 0, shadow, 0);
    HuSprAnmModeSet(slotCarDerby_RecordSprite, 0, 0);
    SprBankSet(slotCarDerby_RecordSprite, 0, slotCarDerby_RecordDigits[0]);
    SprAttrSet(slotCarDerby_RecordSprite, 0, 0x1000);
    SprPosSet(slotCarDerby_TimeSprite, 0, 230, 44);
    SprAnimSet(slotCarDerby_TimeSprite, 0, anim, 0);
    HuSprAnmModeSet(slotCarDerby_TimeSprite, 0, 0);
    SprAttrSet(slotCarDerby_TimeSprite, 0, 0x1000);
    for (i = 1; i < 7; i++) {
        SprAnimSet(slotCarDerby_TimeSprite, i, anim, 0);
        HuSprAnmModeSet(slotCarDerby_TimeSprite, i, 0);
        SprPosSet(slotCarDerby_TimeSprite, i, slotCarDerby_DigitSprX[i], 0);
        HuSprParentSet(slotCarDerby_TimeSprite, i, 0);
        SprAttrSet(slotCarDerby_TimeSprite, i, 0x1000);
        SprAnimSet(slotCarDerby_RecordSprite, i, shadow, 0);
        SprPosSet(slotCarDerby_RecordSprite, i, slotCarDerby_DigitSprX[i], 0);
        HuSprParentSet(slotCarDerby_RecordSprite, i, 0);
        SprBankSet(slotCarDerby_RecordSprite, i, slotCarDerby_RecordDigits[i]);
        HuSprAnmModeSet(slotCarDerby_RecordSprite, i, 0);
        SprAttrSet(slotCarDerby_RecordSprite, i, 0x1000);
    }
    SprBankSet(slotCarDerby_TimeSprite, 5, slotCarDerby_RecordDigits[5]);
    SprBankSet(slotCarDerby_TimeSprite, 6, slotCarDerby_RecordDigits[6]);
    file = DataRead(0x390014);
    anim = SprAnimRead(file);
    DataClose(file);
    slotCarDerby_DigitSigns = HuMemDirectMalloc(8 * sizeof(SlotCarSign));
    for (i = 0; i < 5; i++) {
        sign = &((SlotCarSign *) slotCarDerby_DigitSigns)[i];
        sign->state = 0;
        sign->flags = 0;
        sign->time = 0;
        sign->unk0C = 0;
        sign->pos.x = sign->pos.y = sign->pos.z = 0.0f;
        sign->rot.x = sign->rot.y = sign->rot.z = 0.0f;
        sign->scale.x = sign->scale.y = sign->scale.z = 0.0f;
        sign->work[0][0] = sign->work[0][1] = sign->work[0][2] = sign->work[0][3] = 0;
        sign->work[1][0] = sign->work[1][1] = sign->work[1][2] = sign->work[1][3] = 0;
        sign->work[2][0] = sign->work[2][1] = sign->work[2][2] = sign->work[2][3] = 0;
        sign->work[3][0] = sign->work[3][1] = sign->work[3][2] = sign->work[3][3] = 0;
        sign->pos.x = (slotCarDerby_DigitX[i] + 10.0) * 10.0;
        sign->pos.y = 1470.0f;
        sign->pos.z = slotCarDerby_DigitZ[slotCarDerby_StageNo] * 10.0;
        sign->work[0][0] = slotCarDerby_FlatAnimCreate(anim, 0x91);
        slotCarDerby_FlatAnimPosSet(sign->work[0][0], sign->pos.x, sign->pos.y, sign->pos.z);
        slotCarDerby_FlatAnimRotSet(sign->work[0][0], -47.0f, 0.0f, 0.0f);
        slotCarDerby_FlatAnimScaleSet(sign->work[0][0], 10.0f, 10.0f, 1.0f);
        slotCarDerby_FlatAnimBankSet(sign->work[0][0], 0);
    }
    for (i = 0; i < 2; i++) {
        file = DataRead(slotCarDerby_MarkFiles[i] | 0x390000);
        mark = SprAnimRead(file);
        DataClose(file);
        sign = &((SlotCarSign *) slotCarDerby_DigitSigns)[i + 6];
        sign->state = 0;
        sign->flags = 0;
        sign->time = 0;
        sign->unk0C = 0;
        sign->pos.x = sign->pos.y = sign->pos.z = 0.0f;
        sign->rot.x = sign->rot.y = sign->rot.z = 0.0f;
        sign->scale.x = sign->scale.y = sign->scale.z = 0.0f;
        sign->work[0][0] = sign->work[0][1] = sign->work[0][2] = sign->work[0][3] = 0;
        sign->work[1][0] = sign->work[1][1] = sign->work[1][2] = sign->work[1][3] = 0;
        sign->work[2][0] = sign->work[2][1] = sign->work[2][2] = sign->work[2][3] = 0;
        sign->work[3][0] = sign->work[3][1] = sign->work[3][2] = sign->work[3][3] = 0;
        sign->pos.x = (slotCarDerby_MarkX[i] + 10.0) * 10.0;
        sign->pos.y = 1480.0f;
        sign->pos.z = (slotCarDerby_DigitZ[slotCarDerby_StageNo] + 1.5) * 10.0;
        sign->work[0][0] = slotCarDerby_FlatAnimCreate(mark, 0x91);
        slotCarDerby_FlatAnimPosSet(sign->work[0][0], sign->pos.x, sign->pos.y, sign->pos.z);
        slotCarDerby_FlatAnimRotSet(sign->work[0][0], -43.2f, 0.0f, 0.0f);
        slotCarDerby_FlatAnimColorSet(sign->work[0][0], 0, 0, 0, 0xFE);
        slotCarDerby_FlatAnimScaleSet(sign->work[0][0], 10.0f, 10.0f, 1.0f);
        slotCarDerby_FlatAnimBankSet(sign->work[0][0], 0);
    }
    file = DataRead(0x390015);
    mark2 = SprAnimRead(file);
    DataClose(file);
    lamp->work[0][0] = slotCarDerby_FlatAnimCreate(mark2, 0x91);
    lamp->work[0][1] = slotCarDerby_FlatAnimCreate(mark2, 0x91);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    lamp->pos.x = slotCarDerby_SignPos[slotCarDerby_StageNo].x * 10.0;
    lamp->pos.y = slotCarDerby_SignPos[slotCarDerby_StageNo].y * 10.0;
    lamp->pos.z = slotCarDerby_SignPos[slotCarDerby_StageNo].z * 10.0;
    slotCarDerby_FlatAnimPosSet(lamp->work[0][0], lamp->pos.x + 72.1, lamp->pos.y, lamp->pos.z);
    slotCarDerby_FlatAnimPosSet(lamp->work[0][1], lamp->pos.x - 72.1, lamp->pos.y, lamp->pos.z);
    slotCarDerby_FlatAnimScaleSet(lamp->work[0][0], 11.25f, 14.5f, 1.0f);
    slotCarDerby_FlatAnimScaleSet(lamp->work[0][1], 11.25f, 14.5f, 1.0f);
    slotCarDerby_FlatAnimRotSet(lamp->work[0][0], 0.0f, 45.0f, 0.0f);
    slotCarDerby_FlatAnimRotSet(lamp->work[0][1], 0.0f, -45.0f, 0.0f);
}

// Makes the colors of a sprite darker; 0x100 leaves a color as it is.
void slotCarDerby_PaletteTint(s32 animNo, s32 rateR, s32 rateG, s32 rateB) {
    HuSprRes *res;
    s32 i;
    u16 *color;
    u16 a;
    u16 r;
    u16 g;
    u16 b;

    res = SprAnimGet(animNo);
    color = res->palette;
    for (i = 0; i < ((u8 *) res)[0x1A]; i++, color++) {
        r = *color >> 11;
        g = *color >> 6;
        b = *color >> 1;
        a = *color & 1;
        r = (r * rateR) >> 8;
        g &= 0x1F;
        g = (g * rateG) >> 8;
        b &= 0x1F;
        b = (b * rateB) >> 8;
        *color = a | ((r << 11) | (g << 6) | (b << 1));
    }
}

// Creates the smoke and the sparks.
void slotCarDerby_EffectInit(omObjData *obj) {
    SlotCarEffect *effect;
    HuSprRes *anim;
    void *file;
    s32 i;

    obj->func_ptr = slotCarDerby_EffectMain;
    slotCarDerby_EffectSprite = SprCreate(EFFECT_NUM, 0);
    file = DataRead(0x390017);
    slotCarDerby_EffectAnims[2] = SprAnimRead(file);
    DataClose(file);
    file = DataRead(0x390018);
    slotCarDerby_EffectAnims[0] = SprAnimRead(file);
    DataClose(file);
    file = DataRead(0x390019);
    slotCarDerby_EffectAnims[1] = SprAnimRead(file);
    DataClose(file);
    slotCarDerby_Effects = HuMemDirectMalloc(EFFECT_NUM * sizeof(SlotCarEffect));
    for (i = 0; i < EFFECT_NUM; i++) {
        effect = &slotCarDerby_Effects[i];
        effect->type = -1;
        effect->time = 0;
        effect->pattern = 0;
        effect->pos.x = effect->pos.y = effect->pos.z = 0.0f;
        effect->rot.x = effect->rot.y = effect->rot.z = 0.0f;
        effect->scale.x = effect->scale.y = effect->scale.z = 1.0f;
        effect->unk2C.x = effect->unk2C.y = effect->unk2C.z = 0.0f;
        anim = SprAnimGet(slotCarDerby_EffectAnims[0]);
        anim->images->centerX = 0;
        anim->images->centerY = 27;
        effect->animNo = slotCarDerby_FlatAnimCreate(slotCarDerby_EffectAnims[0], ANIM_FLAT | ANIM_HIDDEN | ANIM_FILTER_NO(2) | ANIM_STOP);
        SprAttrSet(slotCarDerby_EffectSprite, i, HUSPR_ATTR_BILERP | HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        HuSprAnmModeSet(slotCarDerby_EffectSprite, i, HUSPR_ANM_STOP);
    }
    slotCarDerby_FlatAnimDraw();
}

// Moves the starter.
void slotCarDerby_StarterMain(omObjData *obj) {
    SlotCarSign *sign;

    sign = slotCarDerby_WorkPtrGet(obj);
    switch (slotCarDerby_StageState) {
        case DERBY_GAME_INTRO:
        case DERBY_GAME_COUNTDOWN:
        case DERBY_GAME_RESET:
            if (sign->state == 0) {
                slotCarDerby_FlagModels[0] = obj->model[2];
                slotCarDerby_FlagModels[1] = obj->model[3];
                MgPlayerMotionSet(obj, 1);
                if (slotCarDerby_IsStarterRacing == 0) {
                    Hu3DModelAttrChange(obj->model[1], 4, 0);
                }
                HmfModelData[obj->model[0]].motionSpeed = 0.0f;
                HmfModelData[obj->model[1]].motionSpeed = 0.0f;
                sign->flags = 4;
                sign->work[0][0] = 0;
                sign->work[0][1] = 0;
                sign->state = 1;
            }
            break;
        case DERBY_GAME_RACE:
            if (sign->flags & 4) {
                if (sign->time != 0) {
                    if (sign->time >= 150) {
                        MgPlayerMotionSet(obj, 0);
                        Hu3DModelAttrChange(obj->model[1], 4, 4);
                        sign->flags = 2;
                        sign->time = 0;
                        sign->state = 0;
                        break;
                    }
                } else {
                    HmfModelData[obj->model[0]].motionSpeed = 1.0f;
                    HmfModelData[obj->model[1]].motionSpeed = 1.0f;
                    sign->work[0][0] = 0;
                    sign->work[0][1] = 0;
                }
                if (omPauseChk() + omAllPauseF == 0 && slotCarDerby_IsRecordStopped == 0) {
                    sign->time++;
                }
            }
            if (slotCarDerby_IsRecordStopped == 0) {
                break;
            }
            // fall through
        case DERBY_GAME_GOAL:
        case DERBY_GAME_END:
            if (sign->state == 0) {
                sign->flags = 4;
                MgPlayerMotionSet(obj, 1);
                if (slotCarDerby_IsStarterRacing == 0) {
                    Hu3DModelAttrChange(obj->model[1], 4, 0);
                }
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionTimeSet(obj->model[1], 0.0f);
                sign->time = 0;
                sign->work[0][0] = 0;
                sign->work[0][1] = 0;
                sign->state = 1;
                if (slotCarDerby_IsNewRecord != 0) {
                    GMesCreate(12);
                    GWMgRecordSet(slotCarDerby_StageNo + 1, (u16)slotCarDerby_RaceTime);
                } else if (slotCarDerby_GameMode == 0) {
                    GMesCreate(18);
                }
            }
            break;
        case DERBY_GAME_EXIT:
            break;
    }
    if (sign->flags == 4) {
        Hu3DModelVtxBlend(obj->model[1], slotCarDerby_FlagModels[sign->work[0][0]], 1.0f - sindf(sign->work[0][1]));
        if (omPauseChk() + omAllPauseF == 0) {
            sign->work[0][1] += 6;
        }
        if (sign->work[0][1] >= 180) {
            sign->work[0][0] ^= 1;
            sign->work[0][1] = 0;
        }
    }
    MgPlayerMotionUpdate(obj);
}

// Moves the start lights and counts the time.
void slotCarDerby_SignMain(omObjData *obj) {
    SlotCarSign *sign;
    SlotCarSign *digit;
    s32 i;
    s32 n;

    sign = slotCarDerby_WorkPtrGet(obj);
    switch (slotCarDerby_StageState) {
        case DERBY_GAME_COUNTDOWN:
            sign->time++;
            if (sign->time >= slotCarDerby_SignTimes[sign->state]) {
                if (sign->state >= 5) {
                    sign->state = 5;
                    sign->time = 0;
                } else {
                    sign->time = 0;
                    sign->state++;
                    slotCarDerby_FlatAnimBankSet(sign->work[0][0], sign->state);
                    slotCarDerby_FlatAnimBankSet(sign->work[0][1], sign->state);
                }
            }
            break;
        case DERBY_GAME_RACE:
            if (sign->state == 5) {
                sign->state = 0;
                sign->time = 0;
                slotCarDerby_FlatAnimKill(sign->work[0][0]);
                slotCarDerby_FlatAnimKill(sign->work[0][1]);
            }
            if (slotCarDerby_IsRecordStopped == 0) {
                slotCarDerby_RaceTime++;
                slotCarDerby_TimeDigits[4]++;
            }
            if (slotCarDerby_TimeDigits[4] >= 3) {
                slotCarDerby_TimeDigits[4] = 0;
                slotCarDerby_TimeDigits[3]++;
                ((SlotCarSign *)slotCarDerby_DigitSigns)[7].state ^= 1;
                if (slotCarDerby_TimeDigits[3] >= 5) {
                    ((SlotCarSign *)slotCarDerby_DigitSigns)[6].state = 1;
                }
                if (slotCarDerby_TimeDigits[3] >= 10) {
                    slotCarDerby_TimeDigits[3] = 0;
                    slotCarDerby_TimeDigits[2]++;
                    ((SlotCarSign *)slotCarDerby_DigitSigns)[6].state = 0;
                    if (slotCarDerby_TimeDigits[2] >= 10) {
                        slotCarDerby_TimeDigits[2] = 0;
                        slotCarDerby_TimeDigits[1]++;
                        if (slotCarDerby_TimeDigits[1] >= 6) {
                            slotCarDerby_TimeDigits[1] = 0;
                            slotCarDerby_TimeDigits[0]++;
                        }
                    }
                }
            }
            for (i = 0; i < 5; i++) {
                digit = &((SlotCarSign *)slotCarDerby_DigitSigns)[i];
                if (i == 4) {
                    n = rand8() % 3 + slotCarDerby_TimeDigits[i] * 3;
                    slotCarDerby_FlatAnimBankSet(digit->work[0][0], n);
                    SprBankSet(slotCarDerby_TimeSpriteLow, i, n);
                } else {
                    slotCarDerby_FlatAnimBankSet(digit->work[0][0], slotCarDerby_TimeDigits[i]);
                    SprBankSet(slotCarDerby_TimeSpriteLow, i, slotCarDerby_TimeDigits[i]);
                }
            }
            slotCarDerby_FlatAnimBankSet(((SlotCarSign *)slotCarDerby_DigitSigns)[6].work[0][0], ((SlotCarSign *)slotCarDerby_DigitSigns)[6].state);
            slotCarDerby_FlatAnimBankSet(((SlotCarSign *)slotCarDerby_DigitSigns)[7].work[0][0], ((SlotCarSign *)slotCarDerby_DigitSigns)[7].state);
            break;
        case DERBY_GAME_GOAL:
        case DERBY_GAME_NOBODY:
            if (slotCarDerby_RaceTime == slotCarDerby_RecordTime) {
                digit = &((SlotCarSign *)slotCarDerby_DigitSigns)[4];
                n = slotCarDerby_TimeDigits[4] * 3 + 1;
                slotCarDerby_FlatAnimBankSet(digit->work[0][0], n);
                SprBankSet(slotCarDerby_TimeSpriteLow, 4, n);
            } else if (slotCarDerby_RaceTime < slotCarDerby_RecordTime) {
                digit = &((SlotCarSign *)slotCarDerby_DigitSigns)[4];
                n = slotCarDerby_TimeDigits[4] * 3;
                slotCarDerby_FlatAnimBankSet(digit->work[0][0], n);
                SprBankSet(slotCarDerby_TimeSpriteLow, 4, n);
            }
            break;
        case DERBY_GAME_END:
        case DERBY_GAME_RESET:
        case DERBY_GAME_EXIT:
            break;
    }
}

// Moves the smoke and the sparks.
void slotCarDerby_EffectMain(omObjData *obj) {
    Vec pos;
    f32 screen[3];
    SlotCarEffect *effect;
    s32 i;

    slotCarDerby_AnimBufferNo = (slotCarDerby_AnimBufferNo + 1) % 3;
    if (slotCarDerby_StageState != DERBY_GAME_EXIT) {
        for (i = 0; i < EFFECT_NUM; i++) {
            effect = &slotCarDerby_Effects[i];
            if (effect->type != -1) {
                pos.x = effect->pos.x;
                pos.y = effect->pos.y + 80.0;
                pos.z = effect->pos.z;
                slotCarDerby_ScreenPosGet(0, &pos, screen);
                switch (effect->type) {
                    case EFFECT_FIRE:
                        effect->scale.x *= 0.8;
                        effect->scale.y *= 0.8;
                        slotCarDerby_FlatAnimScaleSet(effect->animNo, effect->scale.x, effect->scale.y, effect->scale.z);
                        slotCarDerby_FlatAnimBankSet(effect->animNo, effect->pattern);
                        effect->pattern++;
                        if (effect->time == 0) {
                            slotCarDerby_FlatAnimAttrSet(effect->animNo, ANIM_HIDDEN);
                            effect->type = -1;
                            effect->pattern = 0;
                            effect->time = 0;
                        }
                        break;
                    case EFFECT_SMOKE:
                        SprPosSet(slotCarDerby_EffectSprite, i, screen[0], screen[1]);
                        screen[2] += (8 - effect->time) * screen[2] * 0.05;
                        SprScaleSet(slotCarDerby_EffectSprite, i, screen[2] * effect->scale.x, screen[2] * effect->scale.y);
                        SprBankSet(slotCarDerby_EffectSprite, i, (s16)(effect->pattern + 4));
                        effect->pattern++;
                        if (effect->time == 0) {
                            SprAttrSet(slotCarDerby_EffectSprite, i, HUSPR_ATTR_DISPOFF);
                            effect->type = -1;
                        }
                        break;
                    case EFFECT_SPARK:
                        SprPosSet(slotCarDerby_EffectSprite, i, screen[0], screen[1]);
                        screen[2] += (effect->time & 3) * screen[2] * 0.25;
                        SprScaleSet(slotCarDerby_EffectSprite, i, screen[2] * effect->scale.x, screen[2] * effect->scale.y);
                        effect->pattern ^= 1;
                        SprBankSet(slotCarDerby_EffectSprite, i, effect->pattern);
                        if (effect->time == 0) {
                            SprAttrSet(slotCarDerby_EffectSprite, i, HUSPR_ATTR_DISPOFF);
                            effect->type = -1;
                        }
                        break;
                }
                effect->time--;
            }
        }
        slotCarDerby_FlatAnimDraw();
    }
}

// Starts an effect.
void slotCarDerby_EffectAdd(s32 type, Vec *pos, Vec *rot) {
    slotCarDerby_EffectStart(type, pos, rot);
}

// Starts an effect.
void slotCarDerby_EffectStart(s32 type, Vec *pos, Vec *rot) {
    SlotCarEffect *effect;
    s32 i;

    for (i = 0; i < EFFECT_NUM; i++) {
        effect = &slotCarDerby_Effects[i];
        if (effect->type == -1) {
            break;
        }
    }
    if (i != EFFECT_NUM) {
        effect->type = type;
        effect->time = 0;
        effect->pattern = 0;
        effect->pos.x = pos->x * 10.0f;
        effect->pos.y = pos->y * 10.0f;
        effect->pos.z = pos->z * 10.0f;
        effect->rot.x = rot->x;
        effect->rot.y = rot->y;
        effect->rot.z = rot->z;
        switch (effect->type) {
            case EFFECT_FIRE:
                slotCarDerby_FlatAnimAttrReset(effect->animNo, ANIM_HIDDEN);
                slotCarDerby_FlatAnimPosSet(effect->animNo, effect->pos.x, effect->pos.y, effect->pos.z);
                slotCarDerby_FlatAnimRotSet(effect->animNo, effect->rot.z, effect->rot.y - 90.0f, effect->rot.x);
                slotCarDerby_FlatAnimColorSet(effect->animNo, 255, 150, 0, 255);
                effect->scale.x = 60.0f;
                effect->scale.y = 20.0f;
                effect->scale.z = 1.0f;
                slotCarDerby_FlatAnimScaleSet(effect->animNo, effect->scale.x, effect->scale.y, effect->scale.z);
                slotCarDerby_FlatAnimSpeedSet(effect->animNo, 4.0f);
                if (slotCarDerby_StageState == 2) {
                    PlaySound(730);
                }
                effect->time = 15;
                break;
            case EFFECT_SMOKE:
                HuSprColorAlphaSet(slotCarDerby_EffectSprite, (s16)i, 0xFF, 0xFF, 0xFF, 0xFF);
                SprAnimSet(slotCarDerby_EffectSprite, i, slotCarDerby_EffectAnims[effect->type], 0);
                SprAttrReset(slotCarDerby_EffectSprite, i, HUSPR_ATTR_DISPOFF);
                effect->scale.x = 2.5f;
                effect->scale.y = 2.5f;
                effect->scale.z = 1.0f;
                effect->time = 7;
                break;
            case EFFECT_SPARK:
                effect->pos.y += 160.0f;
                HuSprColorAlphaSet(slotCarDerby_EffectSprite, (s16)i, 0, 0, 0, 0xFF);
                SprAnimSet(slotCarDerby_EffectSprite, i, slotCarDerby_EffectAnims[effect->type], 0);
                effect->scale.x = 10.0f;
                effect->scale.y = 10.0f;
                effect->scale.z = 1.0f;
                SprAttrReset(slotCarDerby_EffectSprite, i, HUSPR_ATTR_DISPOFF);
                effect->time = 7;
                break;
        }
    }
}

// Keeps a pointer in the work bytes of an object.
void slotCarDerby_WorkPtrSet(omObjData *obj, void *work) {
    LumberColor color;

    color.rgba = (u32)work;
    obj->work[0] = color.c.r;
    obj->work[1] = color.c.g;
    obj->work[2] = color.c.b;
    obj->work[3] = color.c.a;
}

// Returns the pointer that is kept in the work bytes.
SlotCarSign *slotCarDerby_WorkPtrGet(omObjData *obj) {
    return (SlotCarSign *)((obj->work[0] << 24) | (obj->work[1] << 16) | (obj->work[2] << 8) | obj->work[3]);
}

// Converts a position to the screen; the z of the result is the scale.
void slotCarDerby_ScreenPosGet(s32 camNo, Vec *pos, f32 *screen) {
    HuCamera *camera = &gCameraList[camNo];
    Mtx lookAt;
    SlotCarMtx mtx;
    Vec eye;
    Vec vec;
    Vec up;
    f32 rotX;
    f32 rotY;
    f32 viewX;
    f32 viewY;
    f32 viewZ;
    f32 depth;
    Mtx *m = &mtx.m;

    rotX = CRot.x;
    rotY = CRot.y;
    eye.x = Center.x + sindf(rotY) * cosdf(rotX) * CZoom;
    eye.y = Center.y + -sindf(rotX) * CZoom;
    eye.z = Center.z + cosdf(rotY) * cosdf(rotX) * CZoom;
    vec.x = Center.x;
    vec.y = Center.y;
    vec.z = Center.z;
    up.x = sindf(rotY) * sindf(rotX);
    up.y = cosdf(rotX);
    up.z = cosdf(rotY) * sindf(rotX);
    guLookAt(&lookAt, eye.x, eye.y, eye.z, vec.x, vec.y, vec.z, up.x, up.y, up.z);
    guTranslate(m, pos->x, pos->y, pos->z);
    guMtxCatL(m, &lookAt, m);
    viewX = ((mtx.part.i[3][0] << 16) | mtx.part.f[3][0]) >> 16;
    viewY = ((mtx.part.i[3][1] << 16) | mtx.part.f[3][1]) >> 16;
    viewZ = ((mtx.part.i[3][2] << 16) | mtx.part.f[3][2]) >> 16;
    depth = fabsf(viewZ * sindf(gCameraList[camNo].fov / 2.0) / cosdf(gCameraList[camNo].fov / 2.0));
    if (depth != 0.0) {
        screen[0] = (s16)(camera->viewports[Hu3DCamBufNo].vp.vscale[0] / 4.0 * viewX / depth / 1.3333333730697632) + camera->viewports[Hu3DCamBufNo].vp.vtrans[0] / 4.0;
        screen[1] = (s16)(camera->viewports[Hu3DCamBufNo].vp.vscale[1] / 4.0 * -viewY / depth) + camera->viewports[Hu3DCamBufNo].vp.vtrans[1] / 4.0;
        screen[2] = camera->viewports[Hu3DCamBufNo].vp.vscale[1] / 4.0 / depth;
    }
}

// Prepares memory for flat animations in the 3D picture.
void slotCarDerby_FlatAnimInit(u8 num) {
    FlatAnim *anim;
    s16 i;

    slotCarDerby_FlatAnimMax = num;
    for (i = 0; i < 3; i++) {
        slotCarDerby_FlatAnimDl[i] = HuMemDirectMalloc(slotCarDerby_FlatAnimMax * (20 * sizeof(Gfx)));
        slotCarDerby_FlatAnimMtx[i] = HuMemDirectMalloc(slotCarDerby_FlatAnimMax * sizeof(Mtx));
    }
    slotCarDerby_FlatAnimModel = Hu3DDisplayListModelCreate(0x499, slotCarDerby_FlatAnimDl[0], 4);
    D_80103298 = HuMemDirectMalloc(slotCarDerby_FlatAnimMax * sizeof(FlatAnim));
    for (i = 0; i < slotCarDerby_FlatAnimMax; i++) {
        anim = &D_80103298[i];
        anim->texDl = ANIM_FREE;
        anim->type = 0;
        anim->flags = 0;
        anim->animNo = 0;
        anim->a = anim->r = anim->g = anim->b = 255;
        anim->time = 0;
        anim->pattern = 0;
        anim->unk26 = 0;
        anim->speed = 1.0f;
        anim->pos.x = anim->pos.y = anim->pos.z = 0.0f;
        anim->scale.x = anim->scale.y = anim->scale.z = 1.0f;
        anim->rot.x = anim->rot.y = anim->rot.z = 0.0f;
    }
}

// Creates a flat animation; returns its number or -1.
s16 slotCarDerby_FlatAnimCreate(s16 animNo, u8 flags) {
    FlatAnim *anim;
    HuSprRes *data;
    HuSprBitmap *frame;
    Gfx *start;
    Gfx *gfx;
    Vtx *verts;
    Vtx *vtx;
    s32 size;
    s16 no;
    s16 w;
    s16 h;
    s16 left;
    s16 top;
    s16 bottom;
    s16 i;

    for (no = 0; no < slotCarDerby_FlatAnimMax; no++) {
        if (D_80103298[no].texDl == ANIM_FREE) {
            break;
        }
    }
    if (no == slotCarDerby_FlatAnimMax) {
        return -1;
    }
    anim = &D_80103298[no];
    anim->animNo = animNo;
    anim->flags = flags;
    start = gfx = HuMemDirectMalloc(0x10000);
    verts = vtx = HuMemDirectMalloc(8 * sizeof(Vtx));
    gDPPipeSync(gfx++);
    data = HuSprResTbl[anim->animNo];
    if (data->pixelBits & 0x8000) {
        gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_NOOP2);
        gDPSetBlendColor(gfx++, 1, 1, 1, 1);
    } else if (anim->a == 255) {
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_TEX_EDGE, G_RM_NOOP2);
        gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    } else {
        gDPSetBlendColor(gfx++, 0, 0, 0, 1);
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
        gDPSetCombineLERP(gfx++, TEXEL0, 0, TEXEL0_ALPHA, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, TEXEL0, 0, TEXEL0_ALPHA, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0);
    }
    frame = &data->images[anim->pattern];
    w = frame->width;
    h = frame->height;
    if (data->pixelBits & 0x8000) {
        gDPLoadTextureBlock_4b(gfx++, 0x02000000, G_IM_FMT_I, w, h, 0, G_TX_CLAMP, G_TX_CLAMP, TEX_MASK(w), TEX_MASK(h), G_TX_NOLOD, G_TX_NOLOD);
    } else if (data->pixelBits <= 16) {
        gDPLoadTextureBlock_4b(gfx++, 0x02000000, G_IM_FMT_CI, w, h, 0, G_TX_CLAMP, G_TX_CLAMP, TEX_MASK(w), TEX_MASK(h), G_TX_NOLOD, G_TX_NOLOD);
    } else {
        gDPLoadTextureBlock(gfx++, 0x02000000, G_IM_FMT_CI, G_IM_SIZ_8b, w, h, 0, G_TX_CLAMP, G_TX_CLAMP, TEX_MASK(w), TEX_MASK(h), G_TX_NOLOD, G_TX_NOLOD);
    }
    gSPVertex(gfx++, 0x01000000, 4, 0);
    gSP1Quadrangle(gfx++, 0, 1, 2, 3, 0);
    bottom = -h;
    left = -frame->centerX;
    top = frame->centerY;
    gSPEndDisplayList(gfx++);
    vtx->n.ob[0] = left;
    vtx->n.ob[1] = top;
    vtx->n.ob[2] = 0;
    vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = 255;
    vtx->n.tc[0] = 0;
    vtx->n.tc[1] = 0;
    vtx->n.a = 255;
    vtx++;
    vtx->n.ob[0] = left;
    vtx->n.ob[1] = bottom + top;
    vtx->n.ob[2] = 0;
    vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = 255;
    vtx->n.tc[0] = 0;
    vtx->n.tc[1] = (-bottom - 1) << 6;
    vtx->n.a = 255;
    vtx++;
    vtx->n.ob[0] = w + left;
    vtx->n.ob[1] = bottom + top;
    vtx->n.ob[2] = 0;
    vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = 255;
    vtx->n.tc[0] = (w - 1) << 6;
    vtx->n.tc[1] = (-bottom - 1) << 6;
    vtx->n.a = 255;
    vtx++;
    vtx->n.ob[0] = w + left;
    vtx->n.ob[1] = top;
    vtx->n.ob[2] = 0;
    vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = 255;
    vtx->n.tc[0] = (w - 1) << 6;
    vtx->n.tc[1] = 0;
    vtx->n.a = 255;
    size = (u32)gfx - (u32)start;
    for (i = 0; i < Hu3DBufNum; i++) {
        anim->vtx[i] = HuMemDirectMalloc(8 * sizeof(Vtx));
        HuMemCopy(verts, anim->vtx[i], 8 * sizeof(Vtx));
    }
    anim->texDl = HuMemDirectMalloc(size);
    HuMemCopy(start, anim->texDl, size);
    HuMemDirectFree(start);
    HuMemDirectFree(verts);
    start = gfx = HuMemDirectMalloc(0x10000);
    gDPPipeSync(gfx++);
    gDPSetPrimColor(gfx++, 0, 0, anim->r, anim->g, anim->b, anim->a);
    gDPSetTextureFilter(gfx++, slotCarDerby_TexFilters[(anim->flags & ANIM_FILTER) >> 3]);
    if (data->pixelBits & 0x8000) {
        gDPSetTextureLUT(gfx++, G_TT_NONE);
    } else {
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        if (data->pixelBits <= 16) {
            gDPLoadTLUT_pal16(gfx++, 0, data->palette);
        } else {
            gDPLoadTLUT_pal256(gfx++, data->palette);
        }
    }
    gSPSegment(gfx++, 0x02, osVirtualToPhysical(frame->pixels));
    gSPSegment(gfx++, 0x01, osVirtualToPhysical(anim->vtx[0]));
    gSPDisplayList(gfx++, anim->texDl);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    for (i = 0; i < Hu3DBufNum; i++) {
        anim->drawDl[i] = HuMemDirectMalloc(size);
        HuMemCopy(start, anim->drawDl[i], size);
    }
    HuMemDirectFree(start);
    return no;
}

// Sets the picture of a flat animation.
void slotCarDerby_FlatAnimBankSet(s16 id, s16 value) {
    FlatAnim *anim;

    if (id != -1) {
        anim = &D_80103298[id];
        anim->pattern = value;
        anim->time = 0;
    }
}

// Sets the speed of a flat animation.
void slotCarDerby_FlatAnimSpeedSet(s16 id, f32 value) {
    FlatAnim *anim;

    if (id != -1) {
        anim = &D_80103298[id];
        anim->speed = value;
    }
}

// Sets the place of a flat animation.
void slotCarDerby_FlatAnimPosSet(s16 id, f32 x, f32 y, f32 z) {
    FlatAnim *anim;

    if (id != -1) {
        anim = &D_80103298[id];
        anim->pos.x = x;
        anim->pos.y = y;
        anim->pos.z = z;
    }
}

// Sets the size of a flat animation.
void slotCarDerby_FlatAnimScaleSet(s16 id, f32 x, f32 y, f32 z) {
    FlatAnim *anim;

    if (id != -1) {
        anim = &D_80103298[id];
        anim->scale.x = x;
        anim->scale.y = y;
        anim->scale.z = z;
    }
}

// Sets the angle of a flat animation.
void slotCarDerby_FlatAnimRotSet(s16 id, f32 x, f32 y, f32 z) {
    FlatAnim *anim;

    if (id != -1) {
        anim = &D_80103298[id];
        anim->rot.x = x;
        anim->rot.y = y;
        anim->rot.z = z;
    }
}

// Sets flags of a flat animation.
void slotCarDerby_FlatAnimAttrSet(s16 id, s32 flags) {
    FlatAnim *anim;

    if (id != -1) {
        anim = &D_80103298[id];
        anim->flags = flags | anim->flags;
    }
}

// Clears flags of a flat animation.
void slotCarDerby_FlatAnimAttrReset(s16 id, s32 flags) {
    FlatAnim *anim;

    if (id != -1) {
        anim = &D_80103298[id];
        anim->flags &= ~flags;
    }
}

// Sets the color of a flat animation.
void slotCarDerby_FlatAnimColorSet(s16 id, u8 r, u8 g, u8 b, s32 a) {
    FlatAnim *anim;

    if (id != -1) {
        anim = &D_80103298[id];
        anim->r = r;
        anim->g = g;
        anim->b = b;
        anim->a = a;
    }
}

// Removes a flat animation.
void slotCarDerby_FlatAnimKill(s16 id) {
    FlatAnim *anim;
    s32 i;

    if (id != -1) {
        anim = &D_80103298[id];
        if (anim->texDl != ANIM_FREE) {
            for (i = 0; i < Hu3DBufNum; i++) {
                HuMemDirectFree(anim->vtx[i]);
                HuMemDirectFree(anim->drawDl[i]);
            }
            HuMemDirectFree(anim->texDl);
            anim->texDl = ANIM_FREE;
            anim->hmf = NULL;
            anim->type = 0;
            anim->flags = 0;
            anim->animNo = 0;
            anim->a = anim->r = anim->g = anim->b = 255;
            anim->time = 0;
            anim->pattern = 0;
            anim->unk26 = 0;
            anim->pos.x = anim->pos.y = anim->pos.z = 0.0f;
            anim->scale.x = anim->scale.y = anim->scale.z = 1.0f;
            anim->speed = 1.0f;
        }
    }
}

// Writes the display lists of all flat animations and goes to their next picture.
void slotCarDerby_FlatAnimMain(void) {
    FlatAnim *anim;
    HuSprRes *data;
    HuSprBitmap *frame;
    HuSprCelAnm *cel;
    Gfx *gfx;
    s32 wait;
    s32 num;
    s16 i;
    s16 j;

    for (i = 0; i < slotCarDerby_FlatAnimMax; i++) {
        anim = &D_80103298[i];
        if (anim->texDl == ANIM_FREE || anim->type != 0 || (anim->flags & ANIM_HIDDEN)) {
            continue;
        }
        gfx = anim->drawDl[Hu3DBufNo];
        gDPPipeSync(gfx++);
        gDPSetPrimColor(gfx++, 0, 0, anim->r, anim->g, anim->b, anim->a);
        gDPSetTextureFilter(gfx++, slotCarDerby_TexFilters[(anim->flags & ANIM_FILTER) >> 3]);
        data = HuSprResTbl[anim->animNo];
        frame = &data->images[anim->pattern];
        if (data->pixelBits & 0x8000) {
            gDPSetTextureLUT(gfx++, G_TT_NONE);
        } else {
            gDPSetTextureLUT(gfx++, G_TT_RGBA16);
            if (data->pixelBits <= 16) {
                gDPLoadTLUT_pal16(gfx++, 0, data->palette);
            } else {
                gDPLoadTLUT_pal256(gfx++, data->palette);
            }
        }
        gSPSegment(gfx++, 0x02, osVirtualToPhysical(frame->pixels));
        gSPSegment(gfx++, 0x01, osVirtualToPhysical(anim->vtx[Hu3DBufNo]));
        gSPDisplayList(gfx++, anim->texDl);
        gSPEndDisplayList(gfx++);
        if (anim->flags & ANIM_STOP) {
            continue;
        }
        wait = 8;
        if (data->anims != NULL) {
            cel = data->anims[0];
            wait = (s16)cel->frames[anim->pattern].time;
            num = cel->frameNum;
        } else {
            num = data->imageNum;
        }
        for (j = 0; j < 2; j++) {
            anim->time += anim->speed;
            if (anim->time >= wait) {
                anim->pattern++;
                anim->time -= wait;
                if (anim->pattern + 1 >= num) {
                    if (anim->flags & ANIM_HIDE) {
                        slotCarDerby_FlatAnimAttrSet(i, ANIM_HIDDEN);
                        break;
                    }
                    if (anim->flags & ANIM_KILL) {
                        slotCarDerby_FlatAnimKill(i);
                        break;
                    }
                    if (anim->flags & ANIM_HOLD) {
                        anim->pattern--;
                        break;
                    }
                    anim->pattern = 0;
                }
            }
        }
    }
}

// Writes the display list that shows all flat animations.
void slotCarDerby_FlatAnimDraw(void) {
    Mtx lookAt;
    Mtx camMtx;
    HuMtx4F mtx;
    HuMtx4F inverse;
    HuMtx4F scale;
    Vec eye;
    Vec vec;
    Vec up;
    FlatAnim *anim;
    HmfData *hmf;
    Gfx *gfx;
    Mtx *animMtx;
    f32 rotX;
    f32 rotY;
    s32 i;

    slotCarDerby_FlatAnimMain();
    hmf = HmfModelData[slotCarDerby_FlatAnimModel].hmf;
    hmf->dispList = (Gfx **)&slotCarDerby_FlatAnimDl[slotCarDerby_AnimBufferNo];
    gfx = hmf->dispList[0];
    animMtx = slotCarDerby_FlatAnimMtx[slotCarDerby_AnimBufferNo];
    camMtx = gCameraList->mtxs[Hu3DCamBufNo].lookAtMtx;
    rotX = CRot.x;
    rotY = CRot.y;
    eye.x = Center.x + sindf(rotY) * cosdf(rotX) * CZoom;
    eye.y = Center.y + -sindf(rotX) * CZoom;
    eye.z = Center.z + cosdf(rotY) * cosdf(rotX) * CZoom;
    vec.x = Center.x;
    vec.y = Center.y;
    vec.z = Center.z;
    up.x = sindf(rotY) * sindf(rotX);
    up.y = cosdf(rotX);
    up.z = cosdf(rotY) * sindf(rotX);
    guLookAt(&lookAt, eye.x, eye.y, eye.z, vec.x, vec.y, vec.z, up.x, up.y, up.z);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_FOG | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    gDPSetBlendColor(gfx++, 0, 0, 0, 1);
    gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    for (i = 0; i < slotCarDerby_FlatAnimMax; i++) {
        anim = &D_80103298[i];
        if (anim->texDl == (Gfx *)-1 || (anim->flags & 0x20)) {
            continue;
        }
        guMtxL2F(mtx, &lookAt);
        MtxTranslate(mtx, anim->pos.x, anim->pos.y, anim->pos.z);
        MtxRotate(mtx, anim->rot.x, anim->rot.y, anim->rot.z);
        MtxScale(mtx, anim->scale.x, anim->scale.y, anim->scale.z);
        if (!(anim->flags & 0x80)) {
            scale[0][0] = anim->scale.x;
            scale[1][1] = anim->scale.y;
            scale[2][2] = anim->scale.z;
            scale[3][3] = 1.0f;
            scale[0][1] = scale[0][2] = scale[0][3] = scale[1][0] = scale[1][2] = scale[1][3] =
                scale[2][0] = scale[2][1] = scale[2][3] = scale[3][0] = scale[3][1] = scale[3][2] = 0.0f;
            MtxReset(mtx, inverse);
            MtxMult(scale, inverse, mtx);
        }
        if (anim->type != 0) {
            gSPSegment(gfx++, 0x01, osVirtualToPhysical(anim->hmf->vtxBuf[Hu3DBufNo]));
        }
        HuMtxF2L(mtx, animMtx);
        gSPMatrix(gfx++, osVirtualToPhysical(animMtx++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPDisplayList(gfx++, anim->drawDl[Hu3DBufNo]);
    }
    gSPMatrix(gfx++, osVirtualToPhysical(&camMtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPEndDisplayList(gfx++);
}

// Removes all flat animations.
void slotCarDerby_FlatAnimClose(void) {
    s32 i;

    for (i = 0; i < slotCarDerby_FlatAnimMax; i++) {
        slotCarDerby_FlatAnimKill(i);
    }
    HuMemDirectFree(D_80103298);
    for (i = 0; i < 3; i++) {
        HuMemDirectFree(slotCarDerby_FlatAnimDl[i]);
        HuMemDirectFree(slotCarDerby_FlatAnimMtx[i]);
    }
}
