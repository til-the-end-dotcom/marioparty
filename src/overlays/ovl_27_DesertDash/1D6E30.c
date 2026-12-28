// Desert Dash: the track, the sky, the scenery and the crushers.
#include "common.h"
#include "DesertDash.h"

extern void *desertDash_SunDls[2];
extern u32 desertDash_RandomSeed;
extern omObjData *MgFloorObjs[];

u32 desertDash_RandomSeed = 0x19971204;
u32 desertDash_StageTimer = 0;
u32 desertDash_CrusherTimer = 0;
s16 desertDash_SkyZoomTime = 60;
s16 desertDash_SkySlideTime = 20;
s16 desertDash_IsLineHidden = 0;
s16 desertDash_IsLineShown = 0;
f64 desertDash_SunWaveTime = 0.0;

// Sets the light and the fog and creates the stage.
void desertDash_StageInit(omObjData *obj) {
    obj->func_ptr = desertDash_StageMain;
    HmfLightColorSet(0, 0xA0, 0x50, 0x50);
    HmfLightColorSet(1, 0xFF, 0x80, 0x80);
    HmfLightDirSet(1, -96.0f, 100.0f, 26.0f);
    Hu3DFogSet(0x3B4, 0x40C, 0xFF, 0x55, 0x55);
    desertDash_RandomSeedSet(rand8());
    desertDash_StageObjCreate();
    desertDash_IsCrusherOn = 1;
    desertDash_IsCrusherShownAll = 1;
    desertDash_IsStageReady = 0;
}

// Runs the crushers. After 80 frames each one starts at its own time.
void desertDash_StageMain(omObjData *obj) {
    u16 i;

    desertDash_CrusherMain();
    if (desertDash_StageTimer < 0x50) {
        desertDash_StageTimer++;
        if (desertDash_StageTimer == 0x50) {
            desertDash_IsCrusherOn = 1;
            desertDash_IsCrusherShownAll = 0;
            for (i = 0; i < 5; i++) {
                desertDash_CrusherDelays[i] = desertDash_Random(0x78);
            }
        }
    } else if (desertDash_CrusherTimer < 0x78) {
        for (i = 0; i < 5; i++) {
            if ((desertDash_CrusherTimer == desertDash_CrusherDelays[i]) && (desertDash_Crushers[i].hold != 0) && (desertDash_Crushers[i].active != 0)) {
                desertDash_Crushers[i].hold = 0;
            }
        }
        desertDash_CrusherTimer++;
    }
}

// Frees the display lists of the sun.
void desertDash_SunKill(void) {
    HuMemDirectFree(desertDash_SunDls[0]);
    HuMemDirectFree(desertDash_SunDls[1]);
}

// Fits the sky, the sun and the line between the two pictures to the width of the left picture.
void desertDash_SplitSet(s16 width) {
    f32 ratio;
    f32 rate;
    f32 scale;
    f32 markY;
    omObjData *ground;
    u16 i;
    s16 *pos;

    markY = 0.0f;
    if (desertDash_IsStageReady != 0) {
        scale = width / 160.0f;
        if (desertDash_SkyZoomTime > 0) {
            if (desertDash_SkyZoomTime == 0x3C) {
                ground = desertDash_StageObjs[1];
                for (i = 0; i < 4; i++) {
                    Hu3DModelAttrChange(ground->model[i], 4, 4);
                }
            } else if (desertDash_SkyZoomTime == 1) {
                ground = desertDash_StageObjs[1];
                for (i = 0; i < 4; i++) {
                    Hu3DModelAttrChange(ground->model[i], 4, 0);
                }
            }
            rate = desertDash_SkyZoomTime / 60.0f;
            scale = rate + 2.0;
            if (WipeStatGet() == 0) {
                desertDash_SkyZoomTime--;
            }
        } else if (desertDash_SkySlideTime > 0) {
            rate = desertDash_SkySlideTime / 20.0f;
            markY = (1.0 - rate) * 200.0;
            desertDash_SkySlideTime--;
        }
        if (desertDash_SkyZoomTime > 0) {
            SprRotSet(desertDash_SkySprs[0], 0, 360.0f);
        } else {
            SprRotSet(desertDash_SkySprs[0], 0, 0.0f);
        }
        ratio = width / 160.0f;
        HuSprRectSet(*desertDash_SkySprs, 0, (s16) (-desertDash_SkyZoomTime * 4), (s16) (-desertDash_SkyZoomTime * 2), (s16) (width + desertDash_SkyZoomTime * 4), (s16) ((ratio * ratio * 66.0) + desertDash_SkyZoomTime * 4));
        HuSprRectSet(desertDash_SkySprs[1], 0, width, 0, 0x141, (s16) (ratio * ratio * 66.0));
        if (width >= 0x13E) {
            SprAttrSet(desertDash_SkySprs[1], 0, 0x8000);
        } else {
            SprAttrReset(desertDash_SkySpr2, 0, 0x8000);
        }
        SprPos3DSet(*desertDash_SunPosSpr, 0, 0, -markY, 600.0f, (f32) *desertDash_TeamZ + -7000.0);
        pos = (s16 *) HuSprGet(*desertDash_SunPosSpr, 0);
        desertDash_SunData[0].x = pos[0x20];
        desertDash_SunData[0].y = pos[0x21];
        if (WipeStatGet() != 0) {
            desertDash_SunData[0].x = 160.0f;
            desertDash_SunData[0].y = 200.0f;
        }
        SprPos3DSet(*desertDash_SunPosSpr, 0, 1, 0.0f, 600.0f, (f32) desertDash_TeamZ[1] + -7000.0);
        pos = (s16 *) HuSprGet(*desertDash_SunPosSpr, 0);
        desertDash_SunData[1].x = pos[0x20];
        desertDash_SunData[1].y = pos[0x21];
        desertDash_SunData[0].scaleX = desertDash_SunData[0].scaleY = scale;
        desertDash_SunData[1].scaleX = desertDash_SunData[1].scaleY = scale;
        SprPosSet(desertDash_SunPosSpr[-1], 0, width, 0x78);
        if (width == 0x140) {
            if (desertDash_IsLineHidden == 0) {
                SprAttrSet(desertDash_SunPosSpr[-1], 0, 0x9000);
                desertDash_IsLineHidden = 1;
                return;
            }
        }
        if ((width < 0x140) && (desertDash_IsLineShown == 0)) {
            SprAttrReset(desertDash_LineSpr[0], 0, 0x8000);
            desertDash_IsLineShown = 1;
        }
    }
}

// Returns a random number below range, or any number for 0.
u16 desertDash_Random(u16 range) {
    desertDash_RandomSeed = (desertDash_RandomSeed * 0x19971204 + 0x19760831) >> 16;
    if (range == 0) {
        return desertDash_RandomSeed;
    }
    return desertDash_RandomSeed % range;
}

// Changes the seed of the random numbers.
void desertDash_RandomSeedSet(s32 seed) {
    s32 add;

    add = seed & 0xFF;
    desertDash_RandomSeed = add + (add * desertDash_RandomSeed);
}

// Sets a crusher to the state of waiting at the top.
void desertDash_CrusherReset(DashCrusher *crusher) {
    // Never used. Only the size of the stack frame in the ROM asks for it; without it, 3 plain rewrites do not match either.
    Vec vec;

    crusher->state = 3;
    crusher->time = 30.0f;
}

// Loads a sprite animation.
s32 desertDash_AnimLoad(s32 file) {
    s16 anim;
    void *data;

    data = DataRead(file);
    anim = SprAnimRead(data);
    DataClose(data);
    return anim & 0xFFFF;
}

typedef struct SprAnim {
    char unk_00[8];
    s16 unk_08;
    s16 unk_0A;
} SprAnim;
extern SprAnim **HuSprResTbl[];

// Adds the objects for the ground of both pictures and the scenery, and loads the sprites.
void desertDash_StageObjCreate(void) {
    SprAnim *anim;

    desertDash_StageObjs[0] = MgFloorObjs[0] = omAddObj(2, 5, 0, -1, desertDash_GroundInit);
    omSetStatBit(desertDash_StageObjs[0], 0xA0);
    desertDash_StageObjs[0]->work[0] = 1;
    desertDash_StageObjs[0]->work[1] = 0;
    desertDash_StageObjs[1] = MgFloorObjs[1] = omAddObj(3, 5, 0, -1, desertDash_GroundInit);
    omSetStatBit(desertDash_StageObjs[1], 0xA0);
    desertDash_StageObjs[1]->work[0] = 2;
    desertDash_StageObjs[1]->work[1] = 1;
    desertDash_StageObjs[2] = MgFloorObjs[2] = omAddObj(4, 22, 0, -1, desertDash_SceneryInit);
    omSetStatBit(desertDash_StageObjs[2], 0xA0);
    desertDash_Anims[0] = desertDash_AnimLoad(0x3B000B);
    anim = *HuSprResTbl[desertDash_Anims[0]];
    anim->unk_08 = 0;
    anim->unk_0A = 0;
    desertDash_Anims[1] = desertDash_AnimLoad(0x3B000C);
    desertDash_Anims[2] = desertDash_AnimLoad(0x3B000E);
    desertDash_TeamZ[0] = desertDash_TeamZ[1] = 0.0;
    desertDash_SunPosSpr[0] = SprCreate(1, 0);
    SprAnimSet(desertDash_SunPosSpr[0], 0, desertDash_Anims[1], 0);
    SprAttrSet(desertDash_SunPosSpr[0], 0, 0x8000);
}

// Loads the ground and the sky for one of the two pictures. work[0] is the camera, work[1] the team.
void desertDash_GroundInit(omObjData *obj) {
    s16 sprite;
    s32 no;
    u16 i;
    u16 team;
    void *mem;

    obj->func_ptr = desertDash_GroundMain;
    obj->trans.x = obj->trans.y = 0.0f;
    obj->model[0] = LoadFormFile(0x3B0000, 0x99);
    for (i = 1; i < 4; i++) {
        obj->model[i] = Hu3DModelLink(obj->model[0]);
    }
    obj->model[4] = Hu3DModelLink(obj->model[0]);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    for (i = 0; i < 5; i++) {
        Hu3DModelCameraSet(obj->model[i], obj->work[0]);
    }
    team = obj->work[1];
    sprite = SprCreate(1, 0);
    no = team;
    *(&desertDash_SkySprs[no]) = sprite;
    SprAnimSet(sprite, 0, *desertDash_Anims, 0);
    SprAttrSet(*(&desertDash_SkySprs[no]), 0, 0x1403C);
    HuSprRectSet(*(&desertDash_SkySprs[no]), 0, 0xA0, 0, 0x140, 0xF0);
    SprPrioSet(*(&desertDash_SkySprs[no]), 0, team - 0x10);
    mem = HuMemDirectMalloc(0x1000);
    *(&desertDash_SunDls[no]) = mem;
    desertDash_SunModels[no] = Hu3DDisplayListModelCreate(0xA0, (s32) mem, 0);
    Hu3DModelCameraSet(desertDash_SunModels[no], obj->work[0]);
    desertDash_SunDraw((SunDl **) (&desertDash_SunDls[no]), desertDash_Anims[2], 0, 0xA0, 0x1E0, 0, 1, 1.0f, 0, 1, 1.0f, 1.0f);
    desertDash_SunData[no].y = 480.0f;
    desertDash_SunData[no].speed = 0;
    desertDash_SunData[no].time = 160.0f;
    desertDash_SunData[no].x = (obj->work[1] * 0xA0) + 0x30;
    desertDash_SunData[no].scaleY = desertDash_SunData[no].scaleX = 1.0f;
}

// Moves the ground with the team, so that the track does not end, and draws the sun.
void desertDash_GroundMain(omObjData *obj) {
    s16 i;
    f32 scroll;
    s16 no;

    no = obj->work[1];
    obj->trans.z = desertDash_TeamZ[no];
    if (((omPauseChk()) + omAllPauseF) == 0) {
        desertDash_SunWaveTime += 0.25;
    }
    desertDash_SunDraw((SunDl **) &desertDash_SunDls[no], desertDash_Anims[2], 0, desertDash_SunData[no].x, desertDash_SunData[no].y, desertDash_SunWaveTime, 1, 0.75f, 0x28, 1, desertDash_SunData[no].scaleX, desertDash_SunData[no].scaleY);
    if (desertDash_SunData[no].time != 0.0f) {
        desertDash_SunData[no].y -= desertDash_SunData[no].speed;
        desertDash_SunData[no].time -= 1.0;
    }
    for (i = 1; i < 4; i++) {
        Hu3DModelPosSet(obj->model[i], obj->trans.x, obj->trans.y, obj->trans.z - (i * 0x834));
    }
    if ((desertDash_IsCrusherOn == 0) && (desertDash_IsCrusherShownAll == 0)) {
        Hu3DModelAttrChange(obj->model[4], 4, 0);
        Hu3DModelPosSet(obj->model[4], obj->trans.x, obj->trans.y, obj->trans.z + 2100.0f);
    }
    scroll = obj->trans.z / 16.0;
    Hu3DModelTexScrollSet(obj->model[0], 0.0f, scroll, 0x40, 0x40);
}

// Chooses places beside the track for 16 models and creates the crushers.
void desertDash_SceneryInit(omObjData *obj) {
    SceneryData *data;
    u16 i;
    u16 ofs;
    s32 z;

    obj->func_ptr = desertDash_SceneryMain;
    data = desertDash_Scenery;
    for (i = 0; i < 0x10; i++, data++) {
        data->pos.x = desertDash_Random(0x190) + 0x258;
        data->pos.y = 0.0f;
        ofs = desertDash_Random(0x190);
        z = i * 0x320 - 0xC8;
        z += ofs;
        data->pos.z = -z;
        if (i * 0x320 > 0x1770 && (i & 3) != 0) {
            data->pos.x *= 1.5;
        }
        if (i & 1) {
            data->pos.x = -data->pos.x;
        }
        data->kind = i % 3;
    }
    obj->model[0] = LoadFormFile(0x3B0001, 0x99);
    obj->model[1] = LoadFormFile(0x3B0002, 0x99);
    obj->model[2] = LoadFormFile(0x3B0003, 0x99);
    obj->model[3] = LoadFormFile(0x3B0004, 0x99);
    obj->model[4] = LoadFormFile(0x3B0005, 0x99);
    obj->model[5] = Hu3DModelLink(obj->model[4]);
    data = desertDash_Scenery;
    for (i = 0; i < 0x10; i++, data++) {
        obj->model[i + 6] = Hu3DModelLink(obj->model[data->kind]);
    }
    for (i = 0; i < 3; i++) {
        Hu3DModelAttrChange(obj->model[i], 4, 4);
    }
    desertDash_CrusherCreate();
    desertDash_CrusherPlace(desertDash_CrusherNum);
    desertDash_LineSpr[0] = SprCreate(1, 0);
    SprAnimSet(desertDash_LineSpr[0], 0, desertDash_Anims[1], 0);
    SprAttrSet(desertDash_LineSpr[0], 0, 0x1000);
    SprScaleSet(desertDash_LineSpr[0], 0, 1.0f, 1.0f);
    SprPosSet(desertDash_LineSpr[0], 0, 0xA0, 0x78);
    SprPrioSet(desertDash_LineSpr[0], 0, 0x7FF0);
    desertDash_IsStageReady = 1;
}

// Places the scenery.
void desertDash_SceneryMain(omObjData *obj) {
    SceneryData *data;
    u16 i;

    Hu3DModelPosSet(obj->model[3], 0.0f, 0.0f, -6000.0f);
    Hu3DModelPosSet(obj->model[4], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[5], 0.0f, 0.0f, -6000.0f);
    data = desertDash_Scenery;
    for (i = 0; i < 0x10; i++) {
        Hu3DModelPosSet(obj->model[i + 6], data->pos.x, data->pos.y, data->pos.z);
        data++;
    }
}

// Tells the stage where a team is. Returns 1 when the team has reached the goal.
s32 desertDash_TeamPosSet(s32 team, f32 z) {
    if ((u16) team >= 2) {
        return 0;
    }
    desertDash_TeamZ[(u16) team] = z;
    desertDash_CrusherViewSet((u16) team, z);
    if (z <= -6000.0f) {
        desertDash_IsCrusherOn = 0;
        return 1;
    }
    return 0;
}

// Lets the sun rise in the given time.
void desertDash_SunMoveSet(u16 team, f32 time) {
    desertDash_SunData[team].speed = 64.0 / time;
    desertDash_SunData[team].time = time;
}

// Loads the crushers.
void desertDash_CrusherCreate(void) {
    DashCrusher *crusher;
    s32 i;
    s16 *firstModels;

    crusher = desertDash_Crushers;
    i = 0;
    firstModels = desertDash_CrusherModels;
    do {
        crusher->active = 0;
        crusher->hold = 1;
        if (!(i & 0xFFFF)) {
            crusher->model = LoadFormFile(0x3B0006, 0x99);
            crusher->shadowModel = LoadFormFile(0x3B000A, 0x99);
        } else {
            crusher->model = Hu3DModelLink(firstModels[0]);
            crusher->shadowModel = Hu3DModelLink(firstModels[1]);
        }
        crusher->dustModel = LoadFormFile(0x1D, 0x99);
        desertDash_CrusherReset(crusher);
        crusher->y = 0.0f;
        crusher->z = -(((i & 0xFFFF) + 1) * 0x3E8);
        Hu3DModelCameraSet(crusher->model, 3);
        Hu3DModelCameraSet(crusher->shadowModel, 3);
        HmfModelData[crusher->dustModel].motionSpeed = 1.0f;
        Hu3DModelAttrChange(crusher->model, 4, 4);
        Hu3DModelAttrChange(crusher->shadowModel, 4, 4);
        Hu3DModelAttrChange(crusher->dustModel, 4, 4);
        i++;
        crusher++;
    } while ((u32) (i & 0xFFFF) < 5);
}

// Moves the crushers: wait at the top, fall in 5 frames, lie on the ground, go up again.
void desertDash_CrusherMain(void) {
    DashCrusher *crusher;
    u16 i;
    u16 j;
    s32 mask;
    f32 dist;
    f32 rate;
    s16 snd;
    s8 level;

    crusher = desertDash_Crushers;
    for (i = 0; i < 5; i++, crusher++) {
        if (crusher->active != 0) {
            switch (crusher->state) {
            case 2:
                crusher->y = 0.0f;
                if (crusher->time == 0.0f) {
                    crusher->time = 180.0f;
                    crusher->state = 0;
                }
                if (crusher->hold == 0) {
                    crusher->time -= 1.0f;
                }
                break;
            case 0:
                crusher->y = 440.0f - ((crusher->time / 180.0f) * 440.0f);
                if (crusher->time == 0.0f) {
                    crusher->time = 30.0f;
                    crusher->state = 3;
                }
                if (crusher->hold == 0) {
                    crusher->time -= 1.0f;
                }
                break;
            case 3:
                crusher->y = 440.0f;
                if (crusher->time == 0.0f) {
                    crusher->time = 5.0f;
                    crusher->state = 1;
                }
                if ((crusher->hold == 0) && (desertDash_IsCrusherOn != 0)) {
                    crusher->time -= 1.0f;
                }
                break;
            case 1:
                crusher->y = (crusher->time / 5.0f) * 440.0f;
                if (crusher->time == 0.0f) {
                    crusher->y = 0.0f;
                    crusher->time = 30.0f;
                    crusher->state = 2;
                    for (j = 0; j < 2; j++) {
                        mask = 1 << j;
                        if (mask & (u16) HmfModelData[crusher->model].cameraMask) {
                            dist = fabs((desertDash_TeamZ[j] + 200.0) - crusher->z);
                            rate = 1.0 - dist / 3000.0;
                            if (rate > 1.0) {
                                rate = 1.0f;
                            } else if (rate < 0.0) {
                                rate = 0.0f;
                            }
                            level = (rate * 57.0) + 70.0;
                            if (j == 0) {
                                snd = HuAudFXPlayPlayerChecked(0x2E9, 3);
                            } else {
                                snd = HuAudFXPlayPlayerChecked(0x2EA, 4);
                            }
                            if (snd != -1) {
                                HuAudFXVolSet(snd, level);
                            }
                        }
                    }
                    desertDash_DustStart(crusher->dustModel);
                }
                if (crusher->hold == 0) {
                    crusher->time -= 1.0f;
                }
                break;
            }
            Hu3DModelPosSet(crusher->model, 0.0f, crusher->y, crusher->z);
            Hu3DModelScaleSet(crusher->model, 2.0f, 2.0f, 1.0f);
            Hu3DModelPosSet(crusher->shadowModel, 0.0f, 2.0f, crusher->z);
            rate = 1.0 - (crusher->y / 440.0f) / 3.0;
            Hu3DModelScaleSet(crusher->shadowModel, rate * 2.0, 1.0f, rate);
            Hu3DModelPosSet(crusher->dustModel, 0.0f, 0.0f, crusher->z);
            Hu3DModelScaleSet(crusher->dustModel, 3.0f, 3.0f, 3.0f);
        }
    }
    desertDash_DustMain();
}

// Spreads the crushers over the track.
void desertDash_CrusherPlace(u16 num) {
    DashCrusher *crusher;
    u16 i;

    crusher = desertDash_Crushers;
    if (num >= 6) {
        num = 5;
    }
    for (i = 0; i < num; crusher++, i++) {
        crusher->z = -((0x1770 / (num + 1)) * (i + 1));
        Hu3DModelAttrChange(crusher->model, 4, 0);
        Hu3DModelAttrChange(crusher->shadowModel, 4, 0);
        crusher->active = 1;
    }
}

// Hides the crushers that are already behind a team in the picture of that team.
void desertDash_CrusherViewSet(s32 team, f32 z) {
    DashCrusher *crusher = desertDash_Crushers;
    u16 i;
    u16 bit;

    for (i = 0; i < 5; i++, crusher++) {
        if (desertDash_IsCrusherShownAll == 0 && crusher->active != 0) {
            if (crusher->z > z + 200.0) {
                bit = 1 << team;
                if (HmfModelData[crusher->model].cameraMask & bit) {
                    HmfModelData[crusher->model].cameraMask = bit ^ HmfModelData[crusher->model].cameraMask;
                    HmfModelData[crusher->shadowModel].cameraMask = bit ^ HmfModelData[crusher->shadowModel].cameraMask;
                }
            } else {
                bit = 1 << team;
                HmfModelData[crusher->model].cameraMask |= bit;
                HmfModelData[crusher->shadowModel].cameraMask |= bit;
            }
        }
    }
}

f32 Hu3DMotionTimeGet(s16);
f32 Hu3DModelMotionMaxTimeGet(s16);

// Starts the dust of a crusher.
void desertDash_DustStart(s16 modelId) {
    f32 motionTime;
    HmfColorMotion *temp_v0;

    motionTime = Hu3DMotionTimeGet(modelId);
    if (Hu3DModelMotionMaxTimeGet(modelId) <= motionTime) {
        temp_v0 = HmfModelData[modelId].hmf->colorMotion;
        if (temp_v0 != NULL) {
            temp_v0->time = 0;
        }
        Hu3DMotionTimeSet(modelId, 0);
    }
    Hu3DModelAttrChange(modelId, 4, 0);
}

// Hides the dust when its motion is over.
void desertDash_DustMain(void) {
    s16 model;
    u16 i;
    DashCrusher *crusher = desertDash_Crushers;

    for (i = 0; i < 5; i++, crusher++) {
        if (crusher->active != 0) {
            model = crusher->dustModel;
            if (Hu3DMotionTimeGet(model) >= Hu3DModelMotionMaxTimeGet(model)) {
                Hu3DModelAttrChange(model, 4, 4);
            }
        }
    }
}

typedef struct SprBitmap {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ u16 centerX;
    /* 0x0A */ u16 centerY;
} SprBitmap;

// Writes the display list for the yellow sun behind the goal. Its lines wave like hot air.
void desertDash_SunDraw(SunDl **dl, s16 anim, s32 bank, s32 x, s32 y, s32 time, s32 lineH, f32 wave, s32 waveStep, s32 tileNum, f32 scaleX, f32 scaleY) {
    Gfx *gfx;
    SprBitmap *bmp;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 ofs;
    s32 tileH;
    s32 angle;
    s32 i;
    s32 j;

    angle = waveStep * time;
    gfx = (Gfx *) *dl;
    bmp = (void *) (bank * 12 + *(s32 *) SprAnimGet(anim));
    tileH = bmp->height / tileNum;
    x0 = x - bmp->centerX * scaleX;
    x1 = x0 + bmp->width * scaleX;
    y0 = y - bmp->centerY * scaleY;
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    gDPSetRenderMode(gfx++, 0x4041C8, 0);
    gDPSetTextureFilter(gfx++, G_TF_AVERAGE);
    gDPSetColorDither(gfx++, G_CD_BAYER);
    gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0);
    gDPSetPrimColor(gfx++, 0, 0, 255, 255, 0, 255);
    for (i = 0; i < tileNum; i++) {
        gDPLoadTextureTile_4b(gfx++, *(s32 *) bmp, G_IM_FMT_I, bmp->width, (bmp)[3], 0, tileH * i, bmp->width - 1, tileH * (i + 1) - 1, 0, 0, 0, 0, 0, 0, 0);
        for (j = 0; j < tileH / lineH; j++) {
            ofs = sindf(angle) * wave * 4.0f * scaleX;
            angle = (angle + waveStep) % 360;
            gSPScisTextureRectangle(gfx++, x0 * 4 + ofs, (s16) (y0 + tileH * scaleY * i + lineH * scaleY * j) << 2, x1 * 4 + ofs, (s16) (y0 + tileH * scaleY * i + lineH * scaleY * (j + 1)) << 2, 0, 0, (tileH * i + lineH * j) << 5, (s32) (1.0 / scaleX * 1024.0), (s32) (1.0 / scaleY * 1024.0));
        }
    }
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
}
