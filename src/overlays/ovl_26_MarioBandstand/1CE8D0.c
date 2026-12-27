// Mario Bandstand: the winners, the things that the audience throws, the players, and the notes on the screen.
#include "common.h"
#include "MarioBandstand.h"

// With 0 shows the light under the winners, with 1 the name of a single winner. Returns the number of winners.
s32 marioBandstand_WinnerShow(s32 kind) {
    s16 characters[4];
    omObjData *obj;
    omObjData *winner;
    s16 no;
    s16 model;
    s32 i;

    if (kind == 0) {
        marioBandstand_LightScale = 0.025f;
        obj = marioBandstand_StageObj.obj;
        if (obj == NULL) {
            return 0;
        }
        marioBandstand_ThrowFree(marioBandstand_ThrowObj);
        if (marioBandstand_WinnerNum == 0) {
            return 0;
        }
        no = marioBandstand_ModelNum;
        for (i = 0; i < marioBandstand_WinnerNum; i++) {
            marioBandstand_IsLightGrowing = 1;
            if (i == 0) {
                model = LoadFormFile(0x210001, 0x289);
                marioBandstand_WinnerLightColorSet(model);
                Hu3DModelRemakeStatic(model);
            } else {
                model = Hu3DModelLink(marioBandstand_WinnerLights[0]);
            }
            marioBandstand_WinnerLights[i] = model;
            obj->model[no++] = model;
            winner = marioBandstand_PlayerObjs[marioBandstand_WinnerNos[i]];
            Hu3DModelScaleSet(model, marioBandstand_LightScale, 0.6f, marioBandstand_LightScale);
            if (winner->work[0] != 0) {
                Hu3DModelPosSet(model, winner->trans.x, winner->trans.y + 5.0f, winner->trans.z);
            } else {
                Hu3DModelPosSet(model, winner->trans.x, 5.0f, winner->trans.z);
            }
            model = Hu3DModelLink(marioBandstand_WinnerLights[0]);
            marioBandstand_WinnerLights2[i] = model;
            obj->model[no++] = model;
            Hu3DModelScaleSet(model, marioBandstand_LightScale * 0.8f, 0.6f, marioBandstand_LightScale * 0.8f);
            if (winner->work[0] != 0) {
                Hu3DModelPosSet(model, winner->trans.x, winner->trans.y + 5.0f, winner->trans.z);
            } else {
                Hu3DModelPosSet(model, winner->trans.x, 5.0f, winner->trans.z);
            }
        }
        for (; i < 4; i++) {
            marioBandstand_WinnerLights[i] = -1;
        }
        marioBandstand_ModelNum = no;
        marioBandstand_WinnerCoinCreate();
    } else if (kind == 1) {
        for (i = 0; i < marioBandstand_WinnerNos[4]; i++) {
            winner = marioBandstand_PlayerObjs[marioBandstand_WinnerNos[i]];
            characters[i] = marioBandstand_PlaceCharacters[winner->work[0]];
        }
        if ((marioBandstand_WinnerNum == 1) && (_CheckFlag(FLAG_ISLAND) == 0)) {
            GMesCreate(4, (u16) characters[0]);
        }
    }
    return marioBandstand_WinnerNum;
}

// Eight things fly from the audience to the winners.
void marioBandstand_WinnerCoinCreate(void) {
    s16 winners[8];
    WinnerCoin *coin;
    omObjData *obj;
    omObjData *winner;
    void *data;
    s32 i;
    s32 no;
    u16 model;
    u16 modelNo;
    s16 spr;
    s16 sprModel;

    obj = marioBandstand_StageObj.obj;
    modelNo = marioBandstand_ModelNum;
    if (marioBandstand_WinnerNum != 0) {
        no = 0;
        for (i = 0; i < 8; i++) {
            winners[i] = marioBandstand_WinnerNos[no];
            no++;
            no = (no < marioBandstand_WinnerNos[4]) ? no : 0;
        }
        coin = marioBandstand_WinnerCoins;
        for (i = 0; i < 8; i++, coin++) {
            if (i == 0) {
                data = DataRead(0x21);
                sprModel = HmfSprModelCreate(data, 0x28D, 8);
                spr = sprModel;
                HuMemDirectFree(data);
            } else {
                sprModel = HmfSprModelLink(spr, 8);
            }
            model = HmfSprData[sprModel].model;
            obj->model[(s16) modelNo] = model;
            HmfModelObjAttrSet(model, 0x70000000, 0x70000000);
            modelNo++;
            no = marioBandstand_RandNext() & 0xF;
            coin->x = marioBandstand_Audience[no].x;
            coin->y = marioBandstand_Audience[no].y;
            coin->z = marioBandstand_Audience[no].z;
            winner = marioBandstand_PlayerObjs[winners[i]];
            coin->velX = (winner->trans.x - coin->x) / 30.0f;
            coin->velY = (((winner->trans.y - coin->y) + 120.0f) / 30.0f) + 45.0f;
            coin->velZ = (winner->trans.z - coin->z) / 30.0f;
            Hu3DModelPosSet(model, coin->x, coin->y, coin->z);
            coin->model = model;
            no = marioBandstand_RandNext() & 0xF;
            coin->timer = no;
            coin->step = 0;
        }
        marioBandstand_IsWinnerCoinOn = 1;
        marioBandstand_ModelNum = modelNo;
    }
}

// Moves the things that fly to the winners.
void marioBandstand_WinnerCoinMain(void) {
    WinnerCoin *coin;
    s32 i;

    if (marioBandstand_IsWinnerCoinOn != 0) {
        coin = marioBandstand_WinnerCoins;
        for (i = 0; i < 8; coin++, i++) {
            switch (coin->step) {
            case 0:
                if (coin->timer != 0) {
                    coin->timer--;
                } else {
                    Hu3DModelAttrChange(coin->model, 4, 0);
                    coin->timer = 0x1E;
                    coin->step = 1;
                }
                break;
            case 1:
                if (coin->timer != 0) {
                    coin->timer--;
                    coin->velY -= 3.0f;
                    coin->x += coin->velX;
                    coin->y += coin->velY;
                    coin->z += coin->velZ;
                    Hu3DModelPosSet(coin->model, coin->x, coin->y, coin->z);
                } else {
                    Hu3DModelAttrChange(coin->model, 4, 4);
                    coin->step = 2;
                    PlaySound(0xFC);
                }
                break;
            case 2:
                break;
            }
        }
    }
}

// Loads the eight things that the audience can throw.
void marioBandstand_ThrowInit(omObjData *obj) {
    s16 forms[3];
    u8 kinds[8];
    ThrowItem *item;
    s32 i;
    s32 num;
    s16 no;
    s32 kind;

    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = -1;
    }
    obj->data = HuMemAllocTag(0x160, 0x7918);
    memset(obj->data, 0, 0x160);
    item = obj->data;
    num = 5;
    for (i = 0; i < num; i++) {
        kinds[i] = 0;
    }
    for (; i < 8; i++) {
        kinds[i] = 1;
    }
    i = 0x40;
    while (i != 0) {
        i--;
        kind = marioBandstand_RandNext() & 7;
        num = marioBandstand_RandNext() & 7;
        no = kinds[kind];
        kinds[kind] = kinds[num];
        kinds[num] = no;
    }
    num = 1;
    forms[2] = forms[1] = forms[0] = -1;
    for (i = 0; i < 8; i++, item++) {
        kind = kinds[i];
        item->on = 0;
        item->kind = 0;
        item->fileNo = kind;
        item->vel.x = 0.0f;
        item->vel.y = 0.0f;
        item->vel.z = 0.0f;
        item->rot.x = 0.0f;
        item->rot.y = 180.0f;
        item->rot.z = 0.0f;
        if (forms[2] < 0) {
            forms[2] = no = LoadFormFile(0x1C, 0x299);
        } else {
            no = Hu3DModelLink(forms[2]);
        }
        obj->model[num++] = no;
        item->hitModel = no;
        Hu3DModelAttrChange(no, 4, 4);
        Hu3DModelScaleSet(no, 0.3f, 0.3f, 0.3f);
        if (forms[kind] < 0) {
            forms[kind] = no = LoadFormFile(marioBandstand_ThrowFiles[kind], 0x699);
        } else {
            no = Hu3DModelLink(forms[kind]);
        }
        obj->model[num++] = no;
        item->mdl = no;
        Hu3DModelAttrChange(no, 4, 4);
        Hu3DModelScaleSet(no, 0.5f, 0.5f, 0.5f);
    }
    marioBandstand_ThrowNo = 0;
    obj->func_ptr = marioBandstand_ThrowMain;
}

// A thing that is thrown at a player: it flies, hits and falls.
void marioBandstand_ThrowPlayerMain(ThrowItem *item) {
    f32 velY;
    f32 angle;
    f32 angle2;
    s16 modelId;
    s8 time;
    s8 time2;
    HmfColorMotion *colorMotion;

    switch (item->on) {
    case 1:
        Hu3DModelAttrChange(item->mdl, 4, 0);
        item->on = 2;
        return;
    case 2:
        time = item->time;
        if (time != 0) {
            item->time = time - 1;
            angle = item->rot.x + 25.0f;
            if (angle > 360.0f) {
                angle -= 360.0f;
            }
            item->rot.x = angle;
            Hu3DModelRotSet(item->mdl, angle, item->rot.y, item->rot.z);
            item->pos.x += item->vel.x;
            item->pos.y += item->vel.y;
            item->pos.z += item->vel.z;
            Hu3DModelPosSet(item->mdl, item->pos.x, item->pos.y, item->pos.z);
            item->vel.y -= 3.6f;
            return;
        }
        item->vel.x /= 2.0f;
        velY = item->vel.y;
        item->vel.y = velY + fabs(velY / 4.0f);
        item->vel.z = 0.0f - (item->vel.z / 2.0f);
        item->rot.y = 0.0f - item->rot.y;
        item->time = 0x12;
        item->on = 3;
        Hu3DMotionTimeSet(item->hitModel, 0.0f);
        colorMotion = HmfModelData[item->hitModel].hmf->colorMotion;
        if (colorMotion != NULL) {
            colorMotion->time = 0.0f;
        }
        Hu3DModelAttrChange(item->hitModel, 4, 0);
        Hu3DModelPosSet(item->hitModel, item->pos.x, item->pos.y, item->pos.z);
        marioBandstand_ThrowSoundPlay();
        omVibrate((((u8) item->kind << 0x18) >> 0x1C), 0xA, 0, 0xA);
        return;
    case 3:
        if (Hu3DModelMotionMaxTimeGet(item->hitModel) <= Hu3DMotionTimeGet(item->hitModel)) {
            Hu3DModelAttrChange(item->hitModel, 4, 4);
        }
        time2 = item->time;
        if (time2 != 0) {
            item->time = time2 - 1;
            angle2 = item->rot.x - 12.0f;
            if (angle2 < 0.0f) {
                angle2 += 360.0f;
            }
            item->rot.x = angle2;
            Hu3DModelRotSet(item->mdl, angle2, item->rot.y, item->rot.z);
            item->pos.x += item->vel.x;
            item->pos.y += item->vel.y;
            item->pos.z += item->vel.z;
            Hu3DModelPosSet(item->mdl, item->pos.x, item->pos.y, item->pos.z);
            item->vel.y -= 3.6f;
            if (item->time & 1) {
                Hu3DModelAttrChange(item->mdl, 4, 0);
                return;
            }
            Hu3DModelAttrChange(item->mdl, 4, 4);
            return;
        }
        modelId = item->mdl;
        Hu3DModelAttrChange(modelId, 4, 4);
        item->on = 0;
        return;
    case 10:
        Hu3DModelAttrChange(item->mdl, 4, 4);
        modelId = item->hitModel;
        Hu3DModelAttrChange(modelId, 4, 4);
        item->on = 0;
        return;
    }
}

// A thing that is thrown at the stage.
void marioBandstand_ThrowStageMain(ThrowItem *item) {
    f32 angle;
    s8 time;

    switch (item->on) {
    case 1:
        time = item->time;
        if (time != 0) {
            item->time = time - 1;
            return;
        }
        Hu3DModelAttrChange(item->mdl, 4, 0);
        item->on = 2;
        return;
    case 2:
        angle = item->rot.x + 25.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        item->rot.x = angle;
        Hu3DModelRotSet(item->mdl, angle, item->rot.y, item->rot.z);
        item->pos.x += item->vel.x;
        item->pos.y += item->vel.y;
        item->pos.z += item->vel.z;
        item->vel.y -= 3.6f;
        if (item->pos.z < 360.0f) {
            marioBandstand_ThrowSoundPlay();
            item->pos.z = 360.0f;
            item->on = 3;
            item->vel.x *= 0.2f;
            item->vel.z = (0.0f - item->vel.z) * 0.2f;
            if (item->vel.y > 0.0f) {
                item->vel.y = 0.0f;
            }
        }
        Hu3DModelPosSet(item->mdl, item->pos.x, item->pos.y, item->pos.z);
        return;
    case 3:
        item->rot.x -= 10.0f;
        if (item->rot.x < 0.0f) {
            item->rot.x += 360.0f;
        }
        Hu3DModelRotSet(item->mdl, item->rot.x, item->rot.y, item->rot.z);
        item->pos.x += item->vel.x;
        item->pos.y += item->vel.y;
        item->pos.z += item->vel.z;
        item->vel.y -= 3.6f;
        Hu3DModelPosSet(item->mdl, item->pos.x, item->pos.y, item->pos.z);
        item->time++;
        if (item->time & 1) {
            Hu3DModelAttrChange(item->mdl, 4, 0);
        } else {
            Hu3DModelAttrChange(item->mdl, 4, 4);
        }
        if (item->pos.y < -60.0f) {
            Hu3DModelAttrChange(item->mdl, 4, 4);
            item->on = 0;
        }
        return;
    }
}

// Removes the things that the audience throws.
void marioBandstand_ThrowFree(omObjData *obj) {
    ThrowView2 *item;
    s16 *models;
    s32 i;
    s32 j;
    s16 model1;
    s16 model2;
    s16 no;

    item = obj->data;
    for (j = 0; j < 8; j++, item++) {
        item->step = 0;
        model1 = item->model;
        model2 = item->hitModel;
        models = obj->model;
        for (i = 0; i < obj->mdlcnt; i++, models++) {
            if (*models == model1) {
                no = *models;
                *models = -1;
                Hu3DModelKill(no);
                break;
            }
        }
        models = obj->model;
        for (i = 0; i < obj->mdlcnt; i++, models++) {
            if (*models == model2) {
                no = *models;
                *models = -1;
                Hu3DModelKill(no);
                break;
            }
        }
    }
}

// Moves the things that the audience throws.
void marioBandstand_ThrowMain(omObjData *obj) {
    ThrowView1 *item;
    s32 i;

    item = obj->data;
    for (i = 0; i < 8; i++, item++) {
        if (item->step != 0) {
            switch (item->kind & 0xF) {
            case 0:
                marioBandstand_ThrowPlayerMain(item);
                break;
            case 1:
                marioBandstand_ThrowStageMain(item);
                break;
            }
        }
    }
}

// The audience throws something: kind 0 at a position, 1 at the stage. The player number is in the upper half of the kind.
void marioBandstand_ThrowStart(f32 x, f32 y, f32 z, s32 kind) {
    ThrowItem *base;
    ThrowItem *item;
    s32 i;
    s32 random;
    s32 seatX;
    f32 startX;
    f32 startY;
    f32 startZ;
    f32 angle;

    base = marioBandstand_ThrowObj[0].data;
    random = marioBandstand_ThrowNo;
    for (i = 0; i < 8; i++) {
        item = &base[random];
        if (item->on == 0) {
            break;
        }
        random++;
        random = (random < 8) ? random : 0;
    }
    if (i < 8) {
        kind &= 0xFF;
        item->kind = kind;
        switch (kind & 0xF) {
        case 0:
            i = marioBandstand_RandNext() & 7;
            startX = i * 140 - 490;
            startY = -65.0f;
            startZ = 460.0f;
            item->pos.x = startX;
            item->pos.y = startY;
            item->pos.z = startZ;
            Hu3DModelPosSet(item->mdl, startX, startY, startZ);
            startY = y - startY;
            startZ = z - startZ;
            angle = atan2df(x - startX, startZ);
            item->rot.x = 0.0f;
            item->rot.y = angle;
            item->rot.z = 0.0f;
            Hu3DModelRotSet(item->mdl, item->rot.x, item->rot.y, item->rot.z);
            item->vel.x = sindf(angle) * 25.0f;
            item->vel.z = cosdf(angle) * 25.0f;
            if (startZ != 0.0f && item->vel.z != 0.0f) {
                f32 rate = startZ / item->vel.z;

                x = fabsf(rate);
                item->time = x;
                if (x != 0.0f) {
                    item->vel.y = startY / x + x * 1.8f;
                } else {
                    item->vel.y = 60.0f;
                }
            } else {
                item->time = 15;
                item->vel.y = 60.0f;
            }
            break;
        case 1:
            i = 16;
            do {
                i--;
                random = marioBandstand_RandNext() & 0xF;
                seatX = marioBandstand_Audience[random].x;
            } while ((seatX < -210 || seatX > 210) & (i != 0));
            if (i != 0) {
                item->pos.x = seatX;
                item->pos.z = marioBandstand_Audience[random].z;
            } else {
                seatX = (u32) marioBandstand_RandNext() % 210;
                item->pos.x = seatX;
                item->pos.z = 800.0f;
            }
            random = (rand8() & 7) - 54;
            item->pos.y = random;
            random = (marioBandstand_RandNext() & 0x1F) - 16;
            item->vel.x = random;
            item->vel.z = -26.6f;
            random = (rand8() & 0xF) + 40;
            item->vel.y = random;
            item->rot.y = atan2df(item->vel.x, item->vel.z);
            random = marioBandstand_RandNext() & 0x3F;
            item->time = random;
            break;
        default:
            return;
        }
        item->on = 1;
    }
}

// Gives each player a place and adds the players.
void marioBandstand_PlayerCreate(void) {
    s32 i;

    marioBandstand_LastDir = -1;
    marioBandstand_ConductorDir = -1;
    D_800FD540_MarioBandstand = -1;
    marioBandstand_ConductorStep = 0;
    marioBandstand_LastStickDir = -1;
    for (i = 0; i < 4; i++) {
        marioBandstand_PlayerPlaces[i] = (marioBandstand_Places + GwPlayer[i].group)->place;
    }
    marioBandstand_PlayerCount = 0;
    for (i = 0; i < 4; i++) {
        marioBandstand_PlayerObjs[i] = omAddObj(8, 0x12, 0x2A, -1, marioBandstand_PlayerInit);
    }
}

// Loads a player with the instrument and the motions.
void marioBandstand_PlayerInit(omObjData *obj) {
    BandPlayer *work;
    PlayWork *play;
    Vec *pos;
    s32 dir;
    s32 file;
    s32 i;
    s32 no;
    s16 model;
    u16 place;
    u8 character;

    no = marioBandstand_PlayerCount;
    character = GwPlayer[no].character;
    dir = CharFileNoTbl[character].motionDir;
    file = CharFileNoTbl[character].model[0];
    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = -1;
    }
    obj->data = HuMemAllocTag(0xE8, 0x7918);
    memset(obj->data, 0, 0xE8);
    work = obj->data;
    work->motions = HuMemAllocTag(obj->mtncnt * 4, 0x7918);
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = -1;
        work->motions[i].unk_00 = 0;
        work->motions[i].unk_02 = 0;
    }
    work->play = HuMemAllocTag(0x14, 0x7918);
    memset(work->play, 0, 0x14);
    play = work->play;
    place = marioBandstand_PlayerPlaces[no];
    obj->work[0] = place;
    obj->work[1] = 0;
    obj->work[2] = 0;
    obj->work[3] = 0;
    pos = &marioBandstand_PlacePos[place];
    marioBandstand_PlaceCharacters[place] = character;
    obj->model[0] = LoadFormFile(dir | file, 0x699);
    omSetTra(obj, pos->x, pos->y, pos->z);
    if (marioBandstand_ShadowModel < 0) {
        marioBandstand_ShadowModel = model = ModelRead2(0x20, 0x699);
    } else {
        model = Hu3DModelLink(marioBandstand_ShadowModel);
    }
    obj->model[1] = model;
    MgModelVtxBufCopy(model);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    switch ((u32) dir >> 16) {
    case 5:
        work->squashScale = 0.7f;
        break;
    case 3:
        work->squashScale = 0.9f;
        break;
    case 4:
        work->squashScale = 0.8f;
        break;
    default:
        work->squashScale = 1.0f;
        break;
    }
    model = LoadFormFile(marioBandstand_InstrumentFiles[place], 0x699);
    obj->model[2] = model;
    switch (place) {
    case 1:
        Hu3DModelPosSet(model, obj->trans.x, obj->trans.y, obj->trans.z + 70.0f);
        model = LoadFormFile(0x3A0007, 0x699);
        obj->model[4] = model;
        Hu3DModelPosSet(model, obj->trans.x, obj->trans.y, obj->trans.z);
        file = Hu3DModelLink(model);
        obj->model[3] = file;
        Hu3DModelHookSet(file, obj->model[0], (s32) "item_hook");
        Hu3DModelAttrChange(file, 0x4000, 0x4000);
        break;
    case 2:
        Hu3DModelHookSet(model, obj->model[0], (s32) "item_hook");
        Hu3DModelAttrChange(model, 0x4000, 0x4000);
        model = LoadFormFile(0x3A0004, 0x699);
        obj->model[3] = model;
        Hu3DModelPosSet(model, obj->trans.x, obj->trans.y, obj->trans.z);
        break;
    case 0:
    case 3:
        Hu3DModelHookSet(model, obj->model[0], (s32) "item_hook");
        Hu3DModelAttrChange(model, 0x4000, 0x4000);
        break;
    }
    MgPlayerMotionRegister(obj, 0, dir, 1, 0);
    switch (place) {
    case 0:
        MgPlayerMotionRegister(obj, 0x10, dir | 0x83, 1, 0);
        MgPlayerMotionRegister(obj, 0x11, dir | 0x84, 1, 0);
        MgPlayerMotionRegister(obj, 0x12, dir | 0x85, 1, 0);
        MgPlayerMotionRegister(obj, 0x13, dir | 0x86, 1, 0);
        MgPlayerMotionRegister(obj, 0x16, dir | 0x87, 1, 0);
        MgPlayerMotionRegister(obj, 0x14, dir | 0x9D, 1, 0);
        marioBandstand_DirMotions[0] = obj->motion[16];
        marioBandstand_DirMotions[3] = obj->motion[17];
        marioBandstand_DirMotions[2] = obj->motion[18];
        marioBandstand_DirMotions[1] = obj->motion[19];
        marioBandstand_DirMotions[4] = obj->motion[20];
        break;
    case 1:
        MgPlayerMotionRegister(obj, 0x10, 0x3A0009, 1, 0);
        MgPlayerMotionRegister(obj, 0x11, 0x3A0008, 1, 0);
        MgPlayerMotionRegister(obj, 0x13, dir | 0x91, 1, 0);
        MgPlayerMotionRegister(obj, 0x14, dir | 0x8C, 1, 0);
        MgPlayerMotionRegister(obj, 0x15, dir | 0x8B, 1, 0);
        break;
    case 2:
        MgPlayerMotionRegister(obj, 0x10, 0x3A0004, 1, 0);
        MgPlayerMotionRegister(obj, 0x14, dir | 0x89, 1, 0);
        MgPlayerMotionRegister(obj, 0x15, dir | 0x88, 1, 0);
        break;
    case 3:
        MgPlayerMotionRegister(obj, 0x14, dir | 0x8F, 1, 0);
        MgPlayerMotionRegister(obj, 0x15, dir | 0x8E, 1, 0);
        break;
    }
    if (place != 0) {
        marioBandstand_PlayerMotionSet(obj, 0x14, 0);
    } else {
        model = obj->model[0];
        Hu3DMotionCopy(model, obj->motion[22]);
        Hu3DMotionAttrChange(model, 8, 8);
    }
    marioBandstand_HelperCreate(obj, 7);
    work->padNo = GwPlayer[no].port;
    work->playerNo = no;
    if (GwPlayer[no].flags & 1) {
        play->padNo = work->padNo;
        play->unk_0A = 0;
        play->comLevel = GwPlayer[work->playerNo].cpu_difficulty;
    }
    play->waitTimer = 0;
    work->hitFunc = 0;
    obj->func_ptr = marioBandstand_PlayerMain;
    marioBandstand_PlayerCount++;
}

// Loads the helpers who play beside a player.
s32 marioBandstand_HelperCreate(omObjData *obj, s32 modelNo) {
    HelperMotion *view;
    Vec *pos;
    s32 num;
    s32 i;
    s16 model;
    s16 no;
    u16 place;

    place = obj->work[0];
    if (place == 0) {
        return modelNo;
    }
    place--;
    num = 2;
    if (place != 0) {
        num = 1;
    }
    for (i = 0; i < num; i++) {
        view = &marioBandstand_HelperMotions[place];
        if (i == 0) {
            model = LoadFormFile(0x3A000D, 0x699);
            MotionRead(obj, 0x17, view->start);
            MotionRead(obj, 0x18, view->play);
            MotionRead(obj, 0x19, view->end);
        } else {
            model = Hu3DModelLink(obj->model[5]);
        }
        obj->model[i + 5] = model;
        pos = &marioBandstand_HelperPos[place][i];
        Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
        Hu3DMotionCopy(model, obj->motion[23]);
        Hu3DMotionAttrChange(model, 2, 2);
        if (marioBandstand_ShadowModel >= 0) {
            no = Hu3DModelLink(marioBandstand_ShadowModel);
            obj->model[modelNo++] = no;
            MgModelVtxBufCopy(no);
            Hu3DModelPosSet(no, pos->x, pos->y, pos->z);
            Hu3DModelScaleSet(no, 0.8f, 0.8f, 0.8f);
        }
        switch (place) {
        case 0:
            no = Hu3DModelLink(obj->model[2]);
            obj->model[modelNo++] = no;
            Hu3DModelPosSet(no, pos->x, pos->y, pos->z + 60.0f);
            Hu3DModelScaleSet(no, 0.8f, 0.8f, 0.8f);
            no = Hu3DModelLink(obj->model[3]);
            obj->model[modelNo++] = no;
            Hu3DModelHookSet(no, model, (s32) "129_000-i-hook-R");
            Hu3DModelAttrChange(no, 0x4000, 0x4000);
            no = Hu3DModelLink(obj->model[3]);
            obj->model[modelNo++] = no;
            Hu3DModelHookSet(no, model, (s32) "129_000-i-hook-L");
            Hu3DModelAttrChange(no, 0x4000, 0x4000);
            break;
        case 1:
            no = Hu3DModelLink(obj->model[2]);
            obj->model[modelNo++] = no;
            Hu3DModelHookSet(no, model, (s32) "129_000-i-hook-R");
            Hu3DModelAttrChange(no, 0x4000, 0x4000);
            no = LoadFormFile(0x3A0003, 0x699);
            obj->model[modelNo++] = no;
            Hu3DModelHookSet(no, model, (s32) "129_000-i-hook-L");
            Hu3DModelAttrChange(no, 0x4000, 0x4000);
            break;
        case 2:
            no = LoadFormFile(0x3A000C, 0x699);
            obj->model[modelNo++] = no;
            Hu3DModelHookSet(no, model, (s32) "129_000-i-hook-R");
            Hu3DModelAttrChange(no, 0x4000, 0x4000);
            break;
        }
    }
    return modelNo;
}

// Direction of the stick: 0 up, 1 left, 2 down, 3 right, 4 center, -1 between two.
s32 marioBandstand_StickDirGet(omObjData *obj) {
    s8 padNo;
    s32 x;
    s32 y;
    s32 absX;
    s32 absY;
    s32 dir;

    padNo = ((BandPlayer *) obj->data)->padNo;
    x = ContStkX[padNo];
    y = ContStkY[padNo];
    absX = (x >= 0) ? x : -x;
    absY = (y >= 0) ? y : -y;
    dir = -1;
    if ((absX < 0x10) & (absY < 0x10)) {
        dir = 4;
    } else if (absX > absY) {
        if ((absY < 0x20) & (absX >= 0x20)) {
            dir = (x >= 0) ? 3 : 1;
        }
    } else if ((absX < 0x20) & (absY >= 0x20)) {
        dir = (y < 0) ? 2 : 0;
    }
    return dir;
}

// Motions of the conductor.
void marioBandstand_ConductorMotionMain(omObjData *obj) {
    f32 motionTime;
    u16 modelId;
    HmfModel *model;

    modelId = obj->model[0];
    switch (marioBandstand_ConductorStep) {
    case 0:
        if (marioBandstand_SongFlagGet(0x2000) != 0) {
            Hu3DMotionCopy(modelId, obj->motion[22]);
            marioBandstand_IsInPhrase = 1;
            marioBandstand_IsBeatOn = 0;
            marioBandstand_ConductorStep++;
            return;
        }
        return;
    case 1:
        motionTime = Hu3DMotionTimeGet(modelId);
        if (Hu3DModelMotionMaxTimeGet(modelId) <= motionTime) {
            Hu3DMotionCopy(modelId, obj->motion[20]);
            Hu3DMotionAttrChange(modelId, 2, 2);
            marioBandstand_LastDir = 4;
            marioBandstand_ConductorDir = 4;
            marioBandstand_ConductorStep++;
            return;
        }
        break;
    case 2:
        if (marioBandstand_SongFlagGet(0x4000) != 0) {
            model = &HmfModelData[(s16) modelId];
            if (model->nextMotionNo != -1) {
                model->nextMotionNo = -1;
            }
            Hu3DMotionCopy(modelId, obj->motion[22]);
            Hu3DMotionTimeSet(modelId, Hu3DModelMotionMaxTimeGet(modelId) - 1.0f);
            Hu3DMotionAttrChange(modelId, 4, 4);
            marioBandstand_ConductorStep++;
            return;
        }
        if (marioBandstand_IsInPhrase != 0) {
            if (marioBandstand_SongFlagGet(0x800) == 0) {
                marioBandstand_IsInPhrase = 0;
                return;
            }
        } else if (marioBandstand_SongFlagGet(0x800) != 0) {
            if (marioBandstand_IsBeatOn != 0) {
                Hu3DMotionCopy(modelId, marioBandstand_DirMotions[marioBandstand_ConductorDir]);
                Hu3DMotionShiftSet(modelId, Hu3DModelMotionGet(obj->motion[20]), 0, 0xF, 2);
                marioBandstand_LastDir = marioBandstand_ConductorDir;
                marioBandstand_ConductorDir = 4;
                marioBandstand_LastStickDir = 4;
            } else {
                marioBandstand_IsBeatOn = 1;
            }
            marioBandstand_IsInPhrase = 1;
        }
        break;
    }
}

// Lets a model use the motion of another model from the start.
void marioBandstand_MotionStart(s16 modelId, s16 srcId, s16 attr, f32 speed) {
    HmfModel *model = &HmfModelData[modelId];

    model->motionNo = HmfModelData[srcId].motionNo;
    model->motionStart = model->motionTime = 0.0f;
    model->motionAttr = attr;
    model->motionSpeed = speed;
}

// Starts a motion of a player and of the instrument.
void marioBandstand_PlayerMotionSet(omObjData *obj, s32 motionNo, s32 isSlow) {
    f32 speed;
    s16 model;
    u8 place;

    place = obj->work[0];
    speed = 1.0f;
    if (isSlow != 0) {
        speed = 0.5f;
    }
    switch (motionNo) {
    case 0x15:
    case 0x16:
        obj->work[2] = 1;
        break;
    case 0x14:
        obj->work[2] = 0;
        break;
    }
    model = obj->model[0];
    switch (place) {
    case 0:
        break;
    case 1:
        switch (motionNo) {
        case 0x15:
            if (obj->work[3] != 0) {
                marioBandstand_MotionStart(model, obj->motion[21], 0, speed);
                marioBandstand_MotionStart(obj->model[4], obj->motion[16], 0, speed);
            } else {
                marioBandstand_MotionStart(model, obj->motion[19], 0, speed);
                marioBandstand_MotionStart(obj->model[4], obj->motion[17], 0, speed);
            }
            obj->work[3] ^= 1;
            break;
        case 0x14:
        default:
            marioBandstand_MotionStart(model, obj->motion[20], 2, 1.0f);
            marioBandstand_MotionStart(obj->model[4], obj->motion[16], 2, 0.5f);
            break;
        }
        break;
    case 2:
        switch (motionNo) {
        case 0x15:
            marioBandstand_MotionStart(model, obj->motion[21], 0, speed);
            marioBandstand_MotionStart(obj->model[3], obj->motion[16], 0, speed);
            break;
        case 0x14:
        default:
            Hu3DMotionCopy(model, obj->motion[20]);
            Hu3DMotionAttrChange(model, 2, 2);
            marioBandstand_MotionStart(obj->model[3], obj->motion[16], 2, 0.5f);
            break;
        }
        break;
    case 3:
        switch (motionNo) {
        case 0x15:
            marioBandstand_MotionStart(model, obj->motion[21], 0, speed);
            break;
        case 0x14:
        default:
            Hu3DMotionCopy(model, obj->motion[20]);
            Hu3DMotionAttrChange(model, 2, 2);
            break;
        }
        break;
    }
}

// Motions of the players and the helpers.
void marioBandstand_PlayerMotionMain(omObjData *obj) {
    f32 motionTime;
    s32 motion;
    s16 modelId;
    s16 model;

    switch (obj->work[1]) {
    case 0:
        if (marioBandstand_SongFlagGet(0x2000) != 0) {
            motion = obj->motion[24];
            obj->work[1] = 1;
            model = obj->model[5];
            if (model > 0) {
                Hu3DMotionShiftSet(model, Hu3DModelMotionGet(motion), 0, 0x1E, 2);
            }
            model = obj->model[6];
            if (model > 0) {
                Hu3DMotionShiftSet(model, Hu3DModelMotionGet(motion), 0, 0x1E, 2);
            }
        }
        break;
    case 1:
        if (marioBandstand_SongFlagGet(0x1000) != 0) {
            obj->work[1] = 2;
        }
        break;
    case 2:
        if (marioBandstand_SongFlagGet(0x4000) != 0) {
            motion = obj->motion[25];
            obj->work[1] = 3;
            model = obj->model[5];
            if (model > 0) {
                Hu3DMotionCopy(model, motion);
            }
            model = obj->model[6];
            if (model > 0) {
                Hu3DMotionCopy(model, motion);
            }
        }
        break;
    }
    if (obj->work[0] != 0) {
        if (obj->work[2] != 0) {
            modelId = obj->model[0];
            motionTime = Hu3DMotionTimeGet(modelId);
            if (Hu3DModelMotionMaxTimeGet(modelId) <= motionTime) {
                marioBandstand_PlayerMotionSet(obj, 0x14, 0);
            }
        }
    } else {
        marioBandstand_ConductorMotionMain(obj);
    }
}

// Checks when a player presses, and counts how far that is from the note.
void marioBandstand_PlayerMain(omObjData *obj) {
    NoteInfo noteInfo;
    BandPlayer *work;
    PlayWork *play;
    u16 place;
    s32 pad;
    s32 note;
    s32 dist;

    work = obj->data;
    play = work->play;
    place = obj->work[0];
    marioBandstand_PlayerMotionMain(obj);
    if (mgPlayStat != 1) {
        return;
    }
    noteInfo.idx = play->noteIdx;
    note = marioBandstand_NoteGet(place, &noteInfo);
    play->noteIdx = noteInfo.idx;
    if (note != play->note) {
        if ((play->note != 0) && (play->lastNote != play->note)) {
            play->mistakes += 10;
            marioBandstand_ThrowStart(obj->trans.x, obj->trans.y + 100.0f, obj->trans.z + 50.0f, work->playerNo * 16);
        }
        play->note = note;
    }
    if (play->waitTimer != 0) {
        play->waitTimer--;
        return;
    }
    if (place != 0) {
        if (GwPlayer[work->playerNo].flags & 1) {
            pad = marioBandstand_ComButtonGet(obj, note, noteInfo.dist);
        } else {
            pad = ContBtnTrg[work->padNo];
        }
        if (pad & 0x8000) {
            if (note != 0) {
            play->waitTimer = 10;
            play->dist = noteInfo.dist;
            play->lastNote = note;
            PlaySound((s16) note);
            dist = abs(noteInfo.dist);
            play->mistakes += dist;
            if (dist < 5) {
                marioBandstand_NoteMarkSet(place, (NoteInfo2 *) &noteInfo);
                marioBandstand_PlayerMotionSet(obj, 0x15, (u32) (noteInfo.length - 8) >= 16);
            } else {
                marioBandstand_ThrowStart(obj->trans.x, obj->trans.y + 100.0f, obj->trans.z + 50.0f, work->playerNo * 16);
            }
            }
        }
    } else {
        if (GwPlayer[work->playerNo].flags & 1) {
            pad = marioBandstand_ComStickGet(obj, note, noteInfo.dist);
        } else {
            pad = marioBandstand_StickDirGet(obj);
        }
        if ((u32) pad < 4) {
            if (note != 0) {
                if (marioBandstand_LastStickDir != pad) {
                    play->waitTimer = 10;
                    marioBandstand_LastStickDir = pad;
                    PlaySound(0x2DE);
                    place = obj->model[0];
                    play->lastNote = note;
                    note--;
                    dist = abs(noteInfo.dist);
                    if ((dist < 7) & (note == pad)) {
                        marioBandstand_GuideDirSet(note);
                        play->dist = noteInfo.dist;
                        dist -= dist >= 2;
                    } else {
                        marioBandstand_ThrowStart(obj->trans.x, obj->trans.y + 100.0f, obj->trans.z + 50.0f, work->playerNo * 16);
                        dist = 10;
                    }
                    play->mistakes += dist;
                    Hu3DMotionCopy(place, marioBandstand_DirMotions[marioBandstand_ConductorDir]);
                    Hu3DMotionShiftSet(place, Hu3DModelMotionGet(marioBandstand_DirMotions[pad]), 0, 15, 2);
                    marioBandstand_LastDir = marioBandstand_ConductorDir;
                    marioBandstand_ConductorDir = pad;
                }
            } else {
                marioBandstand_LastStickDir = 4;
            }
        }
    }
}

// Computer: decides if the button is pressed; the chance depends on the level and the time to the note.
s32 marioBandstand_ComButtonGet(omObjData *obj, s32 note, s32 dist) {
    PlayWork *play;
    ComRate *rates;
    s32 buttons;
    s32 isHit;
    u32 random;

    play = ((BandPlayer *) obj->data)->play;
    rates = &marioBandstand_ComRates[play->comLevel];
    buttons = 0;
    if (play->lastNote != note) {
        random = marioBandstand_RandNext() & 0xFF;
        if ((u32) (dist + 7) >= 0x12) {
            isHit = random < rates->far;
        } else if (dist < -3) {
            isHit = random < rates->early3;
        } else if (dist < -1) {
            isHit = random < rates->early2;
        } else if (dist <= 0) {
            isHit = random < rates->early1;
        } else if (dist < 4) {
            isHit = random < rates->late1;
        } else {
            isHit = random < rates->late2;
        }
        if (isHit != 0) {
            buttons |= 0x8000;
        }
    }
    return buttons;
}

// Computer: the direction of the conductor.
s32 marioBandstand_ComStickGet(omObjData *obj, s32 note, s32 dist) {
    PlayWork *play;
    ComRate *rates;
    s32 dir;
    s32 isHit;
    u32 random;

    play = ((BandPlayer *) obj->data)->play;
    rates = &marioBandstand_ComRates[play->comLevel];
    dir = 4;
    if (play->lastNote != note) {
        random = marioBandstand_RandNext() & 0xFF;
        if ((u32) (dist + 7) >= 0x12) {
            isHit = random < rates->far;
        } else if (dist < -3) {
            isHit = random < rates->early3;
        } else if (dist < -1) {
            isHit = random < rates->early2;
        } else if (dist <= 0) {
            isHit = random < rates->early1;
        } else if (dist < 4) {
            isHit = random < rates->late1;
        } else {
            isHit = random < rates->late2;
        }
        if (isHit != 0) {
            dir = note - 1;
        }
    }
    return dir;
}

// Adds the notes on the screen.
void marioBandstand_ScoreCreate(void) {
    marioBandstand_SongFlags = 0;
    marioBandstand_ScoreObj = omAddObj(8, 0, 0, -1, marioBandstand_ScoreInit);
}

// Chooses one of the three songs and starts it.
void marioBandstand_SongStart(void) {
    Part *part;
    s32 i;
    s32 no;

    marioBandstand_SongNo = no = (u32) marioBandstand_RandNext() % 3;
    switch (no) {
    case 0:
        for (i = 0; i < 4; i++) {
            marioBandstand_SongStarts[i] = marioBandstand_Song1Parts[i].starts;
            marioBandstand_SongEnds[i] = marioBandstand_Song1Parts[i].ends;
        }
        marioBandstand_SongNotes = marioBandstand_Song1Notes;
        marioBandstand_SongDirs = marioBandstand_Song1Dirs;
        PlayMusic(0x17);
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            marioBandstand_SongStarts[i] = marioBandstand_Song2Parts[i].starts;
            marioBandstand_SongEnds[i] = marioBandstand_Song2Parts[i].ends;
        }
        marioBandstand_SongNotes = marioBandstand_Song2Notes;
        marioBandstand_SongDirs = marioBandstand_Song2Dirs;
        PlayMusic(0x2D);
        break;
    case 2:
        for (i = 0; i < 4; i++) {
            marioBandstand_SongStarts[i] = marioBandstand_Song3Parts[i].starts;
            marioBandstand_SongEnds[i] = marioBandstand_Song3Parts[i].ends;
        }
        marioBandstand_SongNotes = marioBandstand_Song3Notes;
        marioBandstand_SongDirs = marioBandstand_Song3Dirs;
        PlayMusic(0x2E);
        break;
    }
    marioBandstand_SongFlags = 0x2000;
    marioBandstand_ScoreSprInit();
    marioBandstand_WasPaused = omPauseChk() + omAllPauseF;
    part = marioBandstand_Parts;
    for (i = 0; i < 4; i++, part++) {
        part->markNum = 0;
        part->time = 0x96;
        part->phraseTime = 0;
        part->phraseNo = 0;
        part->noteNo = -1;
        part->sprNum = 0;
        part->bigSpr1 = 0;
        part->bigSpr2 = 0;
        part->bigSpr3 = 0;
        part->flags = 0;
    }
    for (i = 0; i < 4; i++) {
        marioBandstand_NoteNums[i] = marioBandstand_SongNotes[i].num;
    }
    if (no == 2) {
        marioBandstand_NoteNums[2] -= 3;
    }
}

// Follows the marks in the music and finds the notes of every part.
void marioBandstand_SongMain(void) {
    typedef struct { PhraseEnd note[16]; } PhraseList;
    struct {
        s32 unk_00;
        u8 unk_04;
        u8 unk_05;
        u8 unk_06;
        u8 unk_07;
    } pos;
    Part *part;
    PhraseEnd *mark;
    s32 i;
    s32 bit;
    u16 noteNo;

    if (marioBandstand_SongFlags & 0x4000) {
        return;
    }
    if ((omPauseChk() + omAllPauseF) != marioBandstand_WasPaused) {
        if ((omPauseChk() + omAllPauseF) != 0) {
            HuSndMusPause();
            marioBandstand_PauseWait = 8;
        } else {
            HuSndMusResume(0);
        }
        marioBandstand_WasPaused = omPauseChk() + omAllPauseF;
    }
    bit = HuSndMusStateGet();
    switch (bit) {
    case 1:
        break;
    case 0x100:
        return;
    default:
        if (marioBandstand_SongFlags & 0x8000) {
            marioBandstand_ScoreSprKill();
            marioBandstand_SongFlags = (marioBandstand_SongFlags & ~0x8000) | 0x4000;
        }
        return;
    }
    if ((omPauseChk() + omAllPauseF) != 0) {
        return;
    }
    if (marioBandstand_PauseWait != 0) {
        marioBandstand_PauseWait--;
        return;
    }
    part = marioBandstand_Parts;
    for (i = 0; i < 4; i++, part++) {
        part->time++;
        part->phraseTime++;
        switch (i) {
        case 0:
            if (part->time == -4) {
                marioBandstand_SongFlags &= ~0x1000;
            }
            HuSndMusChannelGet(7, (s32) &pos);
            noteNo = pos.unk_05;
            break;
        case 1:
            HuSndMusChannelGet(4, (s32) &pos);
            noteNo = pos.unk_04;
            break;
        case 2:
            HuSndMusChannelGet(6, (s32) &pos);
            noteNo = pos.unk_06;
            break;
        case 3:
            HuSndMusChannelGet(5, (s32) &pos);
            noteNo = pos.unk_05;
            break;
        }
        bit = 1 << i;
        if (noteNo != part->noteNo) {
            marioBandstand_SongFlags |= bit;
            part->flags |= 1;
            part->noteNo = noteNo;
            if (i == 0) {
                marioBandstand_SongFlags |= 0x400;
            }
        } else {
            marioBandstand_SongFlags &= ~bit;
            part->flags &= ~1;
            if (i == 0) {
                marioBandstand_SongFlags &= ~0x400;
            }
        }
        if (part->flags & 2) {
            part->markTimer++;
            if (part->flags & 1) {
                mark = (PhraseEnd *) part + part->markNum;
                mark->note = noteNo;
                mark->length = part->phraseTime;
                part->markNum++;
                part->markTimer = 0;
            }
            mark = marioBandstand_SongEnds[i] + part->phraseNo;
            if (noteNo == mark->note) {
                part->time = mark->length;
                part->time = -mark->length;
                part->phraseNo++;
                if (i == 0) {
                    marioBandstand_SongFlags &= ~0x800;
                }
                part->flags &= ~2;
                part->firstNote = noteNo + 1;
            }
        } else if (noteNo == marioBandstand_SongStarts[i][part->phraseNo]) {
            part->markTimer = 0;
            if (!(marioBandstand_SongFlags & 0x1000)) {
                marioBandstand_SongFlags |= 0x9800;
            }
            part->flags |= 2;
            part->markNum = 0;
            part->phraseTime = 0;
            ((PhraseList *) part)->note[part->markNum].note = part->noteNo;
            ((PhraseList *) part)->note[part->markNum].length = part->phraseTime;
            part->markNum++;
        }
    }
}

// Unused in the game: time since the nearest note of a part.
s32 marioBandstand_NoteDistGet(s32 place) {
    typedef struct {
        struct { u8 no; u8 pos; } key[16];
        s16 max; s16 unk_22; s16 unk_24; char pad26[4]; s16 unk_2A; s16 unk_2C; char pad2E[0xA];
    } PartKey;
    PartKey *part;
    s32 dist;
    s32 no;
    s32 idx;
    s32 nextDist;
    s16 time;

    dist = 0;
    if (!(marioBandstand_SongFlags & 0x8000)) {
        return 0;
    }
    part = (PartKey *) marioBandstand_Parts;
    if (part->unk_22 >= -0x13 && part->unk_22 < 0x62) {
        part += place;
        no = part->unk_2A;
        idx = no - part->unk_2C;
        time = part->unk_22;
        dist = time - part->key[idx].pos;
        idx++;
        if (idx < part->max) {
            nextDist = time - part->key[idx].pos;
            if (nextDist >= -7) {
                dist = nextDist;
            }
        }
    }
    return dist;
}

// Finds the nearest note of a part: how far away it is and which sound it has.
s32 marioBandstand_NoteGet(s32 place, NoteInfo *out) {
    typedef struct {
        struct { u8 no; u8 pos; } key[16];
        s16 max; s16 unk_22; s16 unk_24; char pad26[4]; s16 unk_2A; s16 unk_2C; char pad2E[0xA];
    } PartKey;
    PartKey *part;
    BandNote *note;
    s32 sound;
    s32 no;
    s32 idx;
    s32 curPos;
    s32 nextPos;
    s32 dist;

    sound = 0;
    if (!(marioBandstand_SongFlags & 0x8000)) {
        return 0;
    }
    part = (PartKey *) marioBandstand_Parts;
    if (part->unk_22 >= -0x13 && part->unk_22 < 0x62) {
        part += place;
        no = part->unk_2A;
        idx = no - part->unk_2C;
        curPos = part->key[idx].pos;
        out->dist = part->unk_22 - curPos;
        idx++;
        if (idx < part->max) {
            nextPos = part->key[idx].pos;
            dist = part->unk_22 - nextPos;
            out->length = nextPos - curPos;
            if (dist >= -7) {
                no++;
                out->dist = dist;
            }
        } else {
            out->length = marioBandstand_SongEnds[place][part->unk_24].length;
        }
        out->markNo = no - part->unk_2C;
        dist = *(s32 *) &(marioBandstand_SongNotes + place)->numHigh;
        idx = out->idx;
        note = &(marioBandstand_SongNotes + place)->notes[idx];
        while (idx < dist) {
            if (note->noteNo >= no) {
                break;
            }
            idx++;
            note++;
        }
        out->idx = idx;
        if (idx < dist) {
            if (place != 0) {
                sound = note->sound;
            } else {
                sound = marioBandstand_SongDirs[note->sound];
                sound++;
            }
        }
    }
    return sound;
}

// Loads the lines of the notes and the faces of the players.
void marioBandstand_ScoreSprInit(void) {
    s16 anim;
    s16 sprite;
    s16 sprite2;
    s32 i;
    s32 sprNo;
    s32 j;
    void *data;

    D_800FD6B4_MarioBandstand = 0;
    sprite = SprCreate(3, 0);
    *marioBandstand_ScoreSprs = sprite;
    for (j = 0; j < 3; j++) {
        sprNo = j;
        SprAnimSet(sprite, sprNo, *marioBandstand_MarkAnims, 0);
        HuSprAnmModeSet(sprite, sprNo, 0);
        SprAttrSet(sprite, sprNo, 0x1000);
        SprAttrReset(sprite, sprNo, 0xA);
        SprPosSet(sprite, sprNo, 0x9C, marioBandstand_RowY[j]);
        HuSprAlphaSet(sprite, sprNo, 0xB4);
    }
    marioBandstand_GuideMark1 = 0;
    marioBandstand_GuideMark2 = 0;
    marioBandstand_GuideMark3 = 0;
    i = 0;
    marioBandstand_GuideInit();
    marioBandstand_BeatNo = 0;
    D_800FD6B9_MarioBandstand = 0;
    sprite2 = SprCreate(4, 0);
    marioBandstand_FaceSpr = sprite2;
    do {
        data = DataRead(marioBandstand_FaceFiles[marioBandstand_PlaceCharacters[i]]);
        anim = SprAnimRead(data);
        HuMemDirectFree(data);
        SprAnimSet(sprite2, i, anim, 0);
        HuSprAnmModeSet(sprite2, i, 0);
        SprAttrSet(sprite2, i, 0xC);
        SprPosSet(sprite2, i, marioBandstand_FacePos[i].x, marioBandstand_FacePos[i].y);
        i++;
    } while (i < 4);
}

// Removes the notes from the screen.
void marioBandstand_ScoreSprKill(void) {
    s16 *spr;
    s16 no;
    s32 i;

    i = 0;
    do {
        spr = &marioBandstand_ScoreSprs[i];
        no = *spr;
        i++;
        if (no >= 0) {
            SprKill(no);
            *spr = -1;
        }
    } while (i < 9);
}

// Moves the mark that shows the conductor where to go next.
void marioBandstand_BatonMain(omObjData *obj) {
    Part *part;
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
    s32 beat;
    s32 start;
    s32 time;
    s16 idx;
    s16 spr;
    BatonPlace pos;
    s32 dir;

    part = marioBandstand_Parts;
    spr = marioBandstand_BatonSpr;
    if ((part->time >= -0x13) && (part->time < 0x62)) {
        beat = part->noteNo;
        idx = beat;
        start = part->firstNote - 1;
        beat -= start;
        if (beat < part->markNum) {
            beat = ((u8 (*)[2]) part)[beat][1];
        } else {
            start = part->markNum - 1;
            beat = ((BandNotes *) part)->note[start][1] + 0x1E;
        }
        time = beat - part->time;
        dir = marioBandstand_BeatNos[idx + 1];
        if (dir < 0) {
            dir = 4;
        } else {
            dir = marioBandstand_SongDirs[dir];
        }
        x = marioBandstand_BatonPos[dir].x;
        y = marioBandstand_BatonPos[dir].y;
        if (time > 0) {
            dx = x - marioBandstand_BatonX;
            dy = y - marioBandstand_BatonY;
            dx /= time;
            dy /= time;
            marioBandstand_BatonX += dx;
            marioBandstand_BatonY += dy;
        } else {
            marioBandstand_BatonX = x;
            marioBandstand_BatonY = y;
        }
        SprPosSet(spr, 0, marioBandstand_BatonX, marioBandstand_BatonY);
    } else {
        SprPosSet(spr, 0, 0x154, 0xC7);
        marioBandstand_BatonX = 56.0f;
        marioBandstand_BatonY = 48.0f;
    }
}

// Draws the notes of the three instruments, the line that moves over them, and the directions for the conductor.
void marioBandstand_ScoreMain(omObjData *obj) {
    Part *part;
    s16 *sprNo;
    s16 no;
    s16 i;
    s16 row;
    s16 animNo;
    s32 x;
    s32 y;

    if (marioBandstand_SongFlags & 0x8000) {
        part = marioBandstand_Parts;
        sprNo = &marioBandstand_LineSpr;
        no = *sprNo;
        if (part->time >= -0x13 && part->time < 0x62) {
            if (no < 0) {
                no = SprCreate(1, 0);
                *sprNo = no;
                SprAnimSet(no, 0, marioBandstand_LineAnim, 0);
                HuSprAnmModeSet(no, 0, 0);
                SprAttrSet(no, 0, 0xC);
                SprScaleSet(no, 0, 0.5f, 1.1f);
            }
            x = part->time;
            y = x * 13;
            x = y >> 3;
            x += 0x58;
            SprPosSet(no, 0, x, 0xC7);
        } else if (no >= 0) {
            SprKill(no);
            marioBandstand_LineSpr = -1;
            for (i = 1, part = &marioBandstand_Parts[1]; i < 4; i++, part++) {
                row = marioBandstand_RowSprs[i];
                if (part->sprNum != 0) {
                    sprNo = &marioBandstand_ScoreSprs[row];
                    if (*sprNo >= 0) {
                        SprKill(*sprNo);
                        *sprNo = -1;
                    }
                    part->sprNum = 0;
                }
                part->bigSpr1 = 0;
                part->bigSpr2 = 0;
                part->bigSpr3 = 0;
            }
        }
        marioBandstand_BatonMain(obj);
        for (part = marioBandstand_Parts, i = 0; i < 4; i++, part++) {
            row = marioBandstand_RowSprs[i];
            animNo = marioBandstand_RowAnims[i];
            if (marioBandstand_SongFlags & 0x1000) {
                if (part->flags & 1) {
                    part->flags &= ~1;
                    if (i == 0) {
                        marioBandstand_GuideBeatSet(marioBandstand_BeatNo);
                        marioBandstand_BeatNo++;
                    } else if (marioBandstand_SongNo == 2 && i == 2 && (part->noteNo == 1 || part->noteNo == 0x19 || part->noteNo == 0x1C)) {
                    } else {
                        sprNo = &marioBandstand_ScoreSprs[row];
                        if (*sprNo < 0) {
                            no = SprCreate(0x10, 0);
                            *sprNo = no;
                        } else {
                            no = marioBandstand_ScoreSprs[row];
                        }
                        SprAnimSet(no, part->sprNum, marioBandstand_MarkAnims[animNo], 0);
                        HuSprAnmModeSet(no, part->sprNum, 0);
                        SprAttrSet(no, part->sprNum, 0xC);
                        SprAttrReset(no, part->sprNum, 0xA);
                        part->bigSpr1 = part->sprNum + 1;
                        x = part->phraseTime;
                        y = x * 13;
                        x = y >> 3;
                        x += 0x58;
                        SprPosSet(no, part->sprNum, x, marioBandstand_RowY[i - 1]);
                        part->sprNum++;
                    }
                }
            }
            if (i == 0) {
                no = marioBandstand_GuideSprs.dirs;
                if (no >= 0) {
                    if (marioBandstand_GuideMark3 != 0) {
                        SprScaleSet(no, marioBandstand_GuideMark3 - 1, 1.0f, 1.0f);
                        marioBandstand_GuideMark3 = 0;
                    }
                    if (marioBandstand_GuideMark2 != 0) {
                        marioBandstand_GuideMark3 = marioBandstand_GuideMark2;
                        SprScaleSet(no, marioBandstand_GuideMark2 - 1, 1.3f, 1.3f);
                        marioBandstand_GuideMark2 = 0;
                    }
                    if (marioBandstand_GuideMark1 != 0) {
                        marioBandstand_GuideMark2 = marioBandstand_GuideMark1;
                        SprScaleSet(no, marioBandstand_GuideMark1 - 1, 1.7f, 1.7f);
                        marioBandstand_GuideMark1 = 0;
                    }
                }
            } else {
                no = marioBandstand_ScoreSprs[row];
                if (no >= 0) {
                    if (((u16 *) part)[0x1A] != 0) {
                        SprScaleSet(no, ((u16 *) part)[0x1A] - 1, 0.5f, 0.5f);
                        part->bigSpr3 = 0;
                    }
                    if (part->bigSpr2 != 0) {
                        part->bigSpr3 = part->bigSpr2;
                        SprScaleSet(no, part->bigSpr2 - 1, 0.72f, 0.72f);
                        part->bigSpr2 = 0;
                    }
                    if (part->bigSpr1 != 0) {
                        part->bigSpr2 = part->bigSpr1;
                        SprScaleSet(no, part->bigSpr1 - 1, 0.85f, 0.85f);
                        part->bigSpr1 = 0;
                    }
                }
            }
        }
    }
}

// Loads the four directions for the conductor.
void marioBandstand_GuideInit(void) {
    void *data;
    s16 tex;
    s16 spr;
    s32 i;

    data = DataRead(0x3A001A);
    tex = SprAnimRead(data);
    HuMemDirectFree(data);
    spr = SprCreate(1, 0);
    marioBandstand_GuideSprs.back = spr;
    SprAnimSet(spr, 0, tex, 0);
    HuSprAnmModeSet(spr, 0, 0);
    SprAttrSet(spr, 0, 0x100C);
    SprPosSet(spr, 0, 0x38, 0x30);
    HuSprAlphaSet(spr, 0, 0xB4);
    data = DataRead(0x3A0026);
    tex = SprAnimRead(data);
    HuMemDirectFree(data);
    spr = SprCreate(4, 0);
    marioBandstand_GuideSprs.dirs = spr;
    for (i = 0; i < 4; i++) {
        SprAnimSet(spr, i, tex, 0);
        HuSprAnmModeSet(spr, i, 0);
        SprAttrSet(spr, i, 0x100C);
        SprPosSet(spr, i, marioBandstand_GuidePos[i].x, marioBandstand_GuidePos[i].y);
        HuSprAlphaSet(spr, i, 0xB4);
        SprScaleSet(spr, i, 1.0f, 1.0f);
    }
    data = DataRead(0x3A0027);
    tex = SprAnimRead(data);
    HuMemDirectFree(data);
    spr = SprCreate(1, 0);
    marioBandstand_BatonSpr = spr;
    SprAnimSet(spr, 0, tex, 0);
    HuSprAnmModeSet(spr, 0, 0);
    SprAttrSet(spr, 0, 0xC);
    SprPosSet(spr, 0, 0x154, 0xC7);
    SprScaleSet(spr, 0, 1.0f, 1.0f);
}

// Loads the pictures of the notes.
void marioBandstand_ScoreInit(omObjData *obj) {
    s32 i;
    s32 no;
    void *data;

    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = -1;
    }
    for (i = 0; i < 9; i++) {
        marioBandstand_ScoreSprs[i] = -1;
    }
    for (no = 0, i = 0; (u32) i < 5; no++) {
        data = DataRead(marioBandstand_MarkFiles[i++]);
        marioBandstand_MarkAnims[(s16) no] = SprAnimRead(data);
        HuMemDirectFree(data);
    }
    obj->func_ptr = marioBandstand_ScoreMain;
}

// Unused in the game: returns the direction of a beat.
s32 marioBandstand_BeatDirGet(s8 beat) {
    return marioBandstand_SongDirs[beat];
}

// Makes one of the four directions bigger for a moment.
void marioBandstand_GuideDirSet(s32 dir) {
    marioBandstand_GuideMark1 = dir + 1;
}

// Makes the direction of a beat bigger for a moment.
void marioBandstand_GuideBeatSet(s32 beat) {
    marioBandstand_GuideMark1 = marioBandstand_SongDirs[beat] + 1;
}

// Returns the given flags of the song.
s32 marioBandstand_SongFlagGet(s32 flags) {
    return flags & marioBandstand_SongFlags;
}

// Makes a note on the screen bigger when a player has hit it.
void marioBandstand_NoteMarkSet(s32 place, NoteInfo2 *noteInfo) {
    Part *part;

    part = &marioBandstand_Parts[place];
    if ((place != 0) && (part->sprNum != 0)) {
        part->bigSpr1 = noteInfo->markNo + 1;
        if ((marioBandstand_SongNo == 2) & (place == 2)) {
            part->bigSpr1 = marioBandstand_Song3MarkNos[noteInfo->idx] + 1;
        }
    }
}
