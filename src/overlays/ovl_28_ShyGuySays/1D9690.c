// Shy Guy Says, a minigame for four players: a Shy Guy captain raises a white or a red flag, and the players have to raise the same one, A for white
// and B for red.
// Now and then the captain raises both and lowers one. A wrong flag or none in time: the rope of the raft is shot through. The last player gets 10
// coins.
// Mario Party 2 has it as ovl_31_ShyGuySays.
#include "common.h"
#include "ShyGuySays.h"

u32 shyGuySays_RandomSeed = 0x19971204;
u16 shyGuySays_StartStep = 0;
s16 shyGuySays_EndStep = 0;
s16 shyGuySays_EndTimer = 0;
s16 shyGuySays_IsCameraMoving = 0; // never set
s16 shyGuySays_CameraTime = 0;
s16 shyGuySays_IslandEndStep = 0;
f32 shyGuySays_WaveAngle = 0.0f;
f32 shyGuySays_WaterScrollX = 0.0f;
f32 shyGuySays_WaterScrollY = 0.0f;
u16 shyGuySays_BirdAngles[] = { 0, 180 };
u32 shyGuySays_CaptainAngle = 180; // the captain floats up and down
u32 shyGuySays_FlagAngle = 0;
s16 shyGuySays_Answer = 0; // the right flag of this turn. 1: red (B), 2: white (A)
u16 shyGuySays_HitPlayerNo = 0;
f32 shyGuySays_TurnWait = 60.0f; // frames before the next turn, gets shorter

// Sets up the camera and the light and starts the minigame.
void shyGuySays_OvlEntry(void) {
    u8 view;

    Hu3DAnimInit(50);
    omInitObjMan(50, 0);
    omSysObjInit();
    HmfSprInit(64);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, &omOutView), 0xA0);
    HmfLightColorSet(0U, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(1U, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, -96.0f, 100.0f, 26.0f);
    omCameraInit(1);
    view = omCameraViewAdd();
    ScissorSet(view, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(view, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 4000.0f);
    shyGuySays_CameraInit();
    shyGuySays_RandomSeedSet((rand8() << 8) | rand8());
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgObjNum = 0;
    shyGuySays_AliveNum = 0;
    shyGuySays_RankNum = 0;
    shyGuySays_TurnNum = 0;
    shyGuySays_StepTime = 0;
    shyGuySays_GameStep = 0;
    shyGuySays_IsWinnerMotion = 0;
    shyGuySays_IsIsland = 0;
    shyGuySays_HumanNo = 0;
    shyGuySays_MusicTempo = 1;
    shyGuySays_CaptainObj = NULL;
    shyGuySays_GameObj = omAddObj(0x20, 0, 0, -1, &shyGuySays_GameInit);
    GMesPreload("\x82\x72\x82\x73\x82\x60\x82\x71\x82\x73\x00", 1);
    PlaySound(0x1A5);
}

// Makes the objects of the game.
void shyGuySays_GameInit(omObjData* obj) {
    obj->func_ptr = &shyGuySays_GameMain;
    shyGuySays_InverseTableCreate();
    shyGuySays_RaftLoad();
    shyGuySays_CaptainObj = omAddObj(1, 7, 0, -1, &shyGuySays_CaptainInit);
    omSetStatBit(shyGuySays_CaptainObj, 0xA0);
    shyGuySays_PlayerCreate();
    MgFloorObjs[MgFloorObjNum] = omAddObj(0, 0, 0, -1, &shyGuySays_StageInit);
    MgFloorObjNum++;
    MgFloorObjs[MgFloorObjNum] = omAddObj(0, 0, 0, -1, &shyGuySays_BirdInit);
    MgFloorObjNum++;
    shyGuySays_SparkCreate();
    shyGuySays_SoundClear();
    shyGuySays_GameStep = 1;
    PlayMusic(0x19);
    if (_CheckFlag(FLAG_ISLAND) != 0) {
        shyGuySays_IsIsland = 1;
    }
}

// Runs the start of the game and the sparks.
void shyGuySays_GameMain(omObjData* obj) {
    shyGuySays_StopCheck(obj);
    shyGuySays_SoundMain();
    switch (shyGuySays_StartStep) {
    case 0:
        if (WipeStatGet() == 0) {
            shyGuySays_MusicTempo = HuAudSeqTempoGet();
            GMesCreate(0);
            shyGuySays_StartStep = 1;
            return;
        }
        return;
    case 1:
        if (GMesStatAllGet() == 0) {
            shyGuySays_GameStep = 2;
            shyGuySays_StartStep = 2;
            return;
        }
        break;
    case 2:
        shyGuySays_SparkMain();
        break;
    }
}

// Frees the memory and leaves the overlay.
void shyGuySays_GameExit(void) {
    shyGuySays_InverseTableKill();
    shyGuySays_WaterKill();
    HuAudSeqStop();
    HuAudSeqTempoSet(shyGuySays_MusicTempo);
    omOvlReturnEx(1);
}

// The end of the game: message, name of the winner, 10 coins.
void shyGuySays_EndMain(omObjData *obj) {
    s16 voices[6] = { 0x451, 0x452, 0x453, 0x454, 0x455, 0x456 };
    s16 ranks[4];
    f32 rate;
    s16 done;
    s16 i;

    shyGuySays_StopCheck(obj);
    shyGuySays_SoundMain();
    if (shyGuySays_IsCameraMoving != 0) {
        if (shyGuySays_AliveNum == 1) {
            rate = (f32) shyGuySays_CameraTime / 30.0;
            if (rate > 1.0) {
                rate = 1.0f;
                shyGuySays_IsCameraMoving = 0;
            }
            shyGuySays_RankGet(ranks);
            for (i = 0; i < 4; i++) {
                if (ranks[i] == 1) {
                    break;
                }
            }
            shyGuySays_CameraWinnerMove(MgPlayerObjs[i], rate);
        }
        shyGuySays_CameraTime++;
    }
    switch (shyGuySays_EndStep) {
    case 0:
        if (++shyGuySays_EndTimer >= 0) {
            GMesCreate((shyGuySays_AliveNum == 0) ? 0x11 : 2);
            shyGuySays_EndTimer = 0;
            shyGuySays_EndStep = 1;
        }
        break;
    case 1:
        if ((++shyGuySays_EndTimer >= 0) && (GMesStatAllGet() == 2)) {
            PlayMusic((shyGuySays_AliveNum == 0) ? 0x34 : 0x32);
            shyGuySays_EndTimer = 0;
            shyGuySays_EndStep = 2;
        }
        break;
    case 2:
        if (++shyGuySays_EndTimer >= 0) {
            shyGuySays_IsWinnerMotion = 1;
            shyGuySays_EndTimer = 0;
            shyGuySays_EndStep = 3;
        }
        break;
    case 3:
        shyGuySays_EndTimer++;
        if (shyGuySays_AliveNum != 0) {
            if (shyGuySays_EndTimer < 0x15) {
                break;
            }
            shyGuySays_RankGet(ranks);
            for (i = 0; i < 4; i++) {
                if (ranks[i] == 1) {
                    break;
                }
            }
            GMesCreate(4, shyGuySays_Characters[i]);
            PlaySound(voices[shyGuySays_Characters[i]]);
            GwPlayer[i].coins_mg += 0xA;
        }
        shyGuySays_EndTimer = 0;
        shyGuySays_EndStep = 4;
        break;
    case 4:
        shyGuySays_EndTimer++;
        if (shyGuySays_AliveNum != 0) {
            done = shyGuySays_EndTimer > 0x53;
        } else {
            done = shyGuySays_EndTimer >= 0x5A;
        }
        if (done && (GMesWait() == 0)) {
            InitFadeOut(0, 0x14);
            HuAudSeqFadeOut(0x28);
            shyGuySays_EndTimer = 0;
            shyGuySays_EndStep = 5;
        }
        break;
    case 5:
        if (WipeStatGet() == 0) {
            obj->func_ptr = shyGuySays_GameExit;
        }
        break;
    }
}

// The end of a game in the Minigame Island.
void shyGuySays_IslandEndMain(omObjData* obj) {
    ShyPlayerData* player;

    shyGuySays_StopCheck(obj);
    shyGuySays_SoundMain();
    switch (shyGuySays_IslandEndStep) {
    case 0:
        GMesCreate(2);
        player = &shyGuySays_Players[shyGuySays_HumanNo];
        if ((player->inGame != 0) && (player->answer != 0x200)) {
            GwPlayer[shyGuySays_HumanNo].coins_mg += 10;
        }
        shyGuySays_IslandEndStep++;
        return;
    case 1:
        if (GMesStatAllGet() != 2) {
            return;
        }
        shyGuySays_IslandEndStep++;
        return;
    case 2:
        if (GMesWait() == 0) {
            InitFadeOut(0, 20);
            HuAudFXAllFadeOut(40);
            shyGuySays_IslandEndStep++;
            return;
        }
        return;
    default:
        if (WipeStatGet() == 0) {
            obj->func_ptr = &shyGuySays_GameExit;
        }
        break;
    }
}

// Leaves when the game is stopped.
void shyGuySays_StopCheck(omObjData* obj) {
    if (omSysExitReq == 1) {
        obj->func_ptr = &shyGuySays_GameExit;
    }
}

// Places the camera.
void shyGuySays_CameraInit(void) {
    CRot.x = -14.5f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 191.2f;
    Center.z = 0.2f;
    CZoom = 1069.0f;
}

// Moves the camera to the winner; rate goes from 0 to 1. The game never turns it on.
void shyGuySays_CameraWinnerMove(omObjData* obj, f32 rate) {
    s16 group = (MgFloorObjs[0]->work[0] << 8) | MgFloorObjs[0]->work[1];

    if (rate == 0.0) {
        shyGuySays_CameraGoal.x = obj->trans.x;
        shyGuySays_CameraGoal.y = 100.0f;
        shyGuySays_CameraGoal.z = obj->trans.z;
        shyGuySays_CameraStart.x = Center.x;
        shyGuySays_CameraStart.y = Center.y;
        shyGuySays_CameraStart.z = Center.z;
        return;
    }

    Center.x = shyGuySays_CameraStart.x + (rate * (shyGuySays_CameraGoal.x - shyGuySays_CameraStart.x));
    Center.y = shyGuySays_CameraStart.y + (rate * (shyGuySays_CameraGoal.y - shyGuySays_CameraStart.y));
    Center.z = shyGuySays_CameraStart.z + (rate * (shyGuySays_CameraGoal.z - shyGuySays_CameraStart.z));
    CZoom = 1069.0 - (rate * 400.0);
    SprPosSet(group, 0, shyGuySays_InverseTbl->rate[2] * 320.0f, 60.0 - (rate * 4.0) + 2.0 * sindf(rate * 180.0));
}

// Clears the list of delayed sounds.
void shyGuySays_SoundClear(void) {
    s16 i;

    for (i = 0; i < 10; i++) {
        shyGuySays_Sounds[i].no = shyGuySays_Sounds[i].time = -1;
    }
}

// Plays a sound after a delay.
void shyGuySays_SoundAdd(s16 sound, s16 delay) {
    s16 i;

    for (i = 0; i < 10; i++) {
        if (shyGuySays_Sounds[i].no == -1) {
            shyGuySays_Sounds[i].no = sound;
            shyGuySays_Sounds[i].time = delay;
            return;
        }
    }
}

// Plays the delayed sounds.
void shyGuySays_SoundMain(void) {
    s16 i;

    for (i = 0; i < 10; i++) {
        if (shyGuySays_Sounds[i].no != -1) {
            shyGuySays_Sounds[i].time -= 1;
            if (shyGuySays_Sounds[i].time <= 0) {
                PlaySound(shyGuySays_Sounds[i].no);
                shyGuySays_Sounds[i].no = shyGuySays_Sounds[i].time = -1;
            }
        }
    }
}

// Makes a table of 1 / i.
void shyGuySays_InverseTableCreate(void) {
    u16 i;

    shyGuySays_InverseTbl = HuMemDirectMalloc(sizeof(InverseTableMem));
    shyGuySays_InverseTbl->rate[0] = 1.0f;

    for (i = 1; i < 100; i++) {
        shyGuySays_InverseTbl->rate[i] = 1.0 / (f32) i;
    }
}

// Frees the table of 1 / i.
void shyGuySays_InverseTableKill(void) {
    HuMemDirectFree(shyGuySays_InverseTbl);
}

// Returns a random number below max, or any number for 0.
u16 shyGuySays_Random(u16 max) {
    shyGuySays_RandomSeed *= 0x19971204;
    shyGuySays_RandomSeed = (shyGuySays_RandomSeed + 0x19760831) >> 0x10;
    if (max == 0) {
        return shyGuySays_RandomSeed;
    } else {
        return (shyGuySays_RandomSeed % max);
    }
}

// Changes the seed of the random numbers.
void shyGuySays_RandomSeedSet(u16 seed) {
    shyGuySays_RandomSeed = seed + (seed * shyGuySays_RandomSeed);
}

// Returns the step from one angle to another, at most speed degrees.
f32 shyGuySays_AngleStep(f32 target, f32 current, f32 speed) {
    f32 diff;
    f32 to;
    f32 from;

    to = target;
    from = current;

    if (to >= 360.0) {
        to -= 360.0;
    } else if (to < 0.0) {
        to += 360.0;
    }

    if (from >= 360.0) {
        from -= 360.0;
    } else if (from < 0.0) {
        from += 360.0;
    }

    diff = fmod(to - from + 360.0, 360.0);
    if (diff < 180.0) {
        if (diff <= speed) {
            return diff;
        } else {
            return speed;
        }
    } else {
        if (360.0 - diff <= speed) {
            return -(360.0 - diff);
        } else {
            return -speed;
        }
    }
}

// Returns a direction in degrees.
f32 shyGuySays_AngleGet(f32 x, f32 z) {
    f32 angle = atan2df(x, z);

    if (angle > 360.0) {
        angle -= 360.0;
    } else if (angle < 0.0) {
        angle += 360.0;
    }

    return angle;
}

// Sorts a list, smallest number first.
void shyGuySays_ListSort(s16 *list, u16 num) {
    u16 i;
    u16 j;
    s16 temp;

    for (i = 0; i < num - 1; i++) {
        for (j = i + 1; j < num; j++) {
            if (list[i] > list[j]) {
                temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }
}

// Returns a point of a curve through three points, for one axis.
f32 shyGuySays_CurveGet(f32 t, f32 a, f32 b, f32 c) {
    f32 inv = 1.0 - t;

    return inv * inv * a + 2.0 * (inv * t * b) + t * t * c;
}

// Returns a point of a curve through three points.
void shyGuySays_CurvePosGet(f32 t, Vec3f* a, Vec3f* b, Vec3f* c, Vec3f* out) {
    f32* pa = &a->x;
    f32* pb = &b->x;
    f32* pc = &c->x;
    f32* pout = &out->x;
    s32 i;

    for (i = 0; i < 3; i++) {
        *(pout++) = shyGuySays_CurveGet(t, *(pa++), *(pb++), *(pc++));
    }
}

// Returns the slope of the curve, for one axis.
f32 shyGuySays_CurveSlopeGet(f32 t, f32 a, f32 b, f32 c) {
    return ((t - 1.0) * a + (1.0 - t * 2.0) * b + t * c) * 2.0;
}

// Returns the direction of the curve as a vector of length 1.
void shyGuySays_CurveDirGet(f32 t, Vec3f* a, Vec3f* b, Vec3f* c, Vec3f* out) {
    f32* pa = &a->x;
    f32* pb = &b->x;
    f32* pc = &c->x;
    f32* pout = &out->x;
    f32 length;
    f32 dir[3];
    s32 i;

    for (i = 0; i < 3; i++) {
        dir[i] = shyGuySays_CurveSlopeGet(t, *(pa++), *(pb++), *(pc++));
    }

    length = sqrtf(SQ(dir[0]) + SQ(dir[1]) + SQ(dir[2]));

    if (length != 0.0f) {
        length = 1.0 / length;
        for (i = 0; i < 3; i++) {
            *(pout++) = length * dir[i];
        }
    } else {
        *(pout++) = 0.0f;
        *(pout++) = 0.0f;
        *(pout++) = 1.0f;
    }
}

// Starts a motion: forward, or backward if direction is below 0.
void shyGuySays_MotionStart(s16 modelId, ShyMotionTime* motion, s16 direction) {
    HmfModelData[modelId].motionNo = motion->no;
    HmfModelData[modelId].motionSpeed = 1.0f;

    if (direction >= 0) {
        HmfModelData[modelId].motionAttr = 0;
        HmfModelData[modelId].motionTime = 0;
        HmfModelData[modelId].motionStart = motion->time;
    } else {
        HmfModelData[modelId].motionAttr = 4;
        HmfModelData[modelId].motionTime = motion->time;
        HmfModelData[modelId].motionStart = 0;
    }
}

// Places a model at its object.
void shyGuySays_ModelPosSet(s16 modelId, omObjData* obj) {
    Hu3DModelPosSet(modelId, obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(modelId, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(modelId, obj->scale.x, obj->scale.y, obj->scale.z);
}

// Returns the step from a value to its goal, at most step.
f32 shyGuySays_ValueStep(f32 goal, f32 value, f32 step) {
    if (value < goal) {
        if (fabs(goal - value) > step) {
            return step;
        }
        return fabsf(goal - value);
    }
    if (fabs(value - goal) > step) {
        return -step;
    }
    return -fabs(value - goal);
}

// Loads a motion of a player.
void shyGuySays_PlayerMotionLoad(omObjData *obj, ShyPlayer *player, u16 no, s32 file) {
    obj->motion[no] = MotionModelRead(file);
    player->motion[no].motion = Hu3DModelMotionGet(obj->motion[no]);
    player->motion[no].length = Hu3DModelMotionMaxTimeGet(obj->motion[no]);
}

// Puts a part of a model in the place of the same part of another model.
void shyGuySays_ModelPartSet(s16 modelId, s16 *dstModel, u16 partNo) {
    HmfData *src;
    HmfData *dst;
    HmfHierNode *hier;
    HmfNodeData *node;
    u16 i;
    u16 j;

    src = HmfModelData[modelId].hmf;
    dst = HmfModelData[(s16) dstModel].hmf;
    if (partNo < src->objNum && partNo < dst->objNum) {
        if (dst->nodes == (HmfNodeData *) -1) {
            for (j = 0; j < src->hierNum; j++) {
                hier = &dst->hier[j];
                if (hier->objNo == partNo) {
                    hier->hmf = dst;
                    hier->objNo = partNo;
                    return;
                }
            }
        } else {
            for (i = 0; i < dst->nodeNum; i++) {
                node = &dst->nodes[i];
                for (j = 0; j < node->childNum; j++) {
                    if (node->children[j] == partNo) {
                        node->hmf = src;
                        node->children[j] = partNo;
                        break;
                    }
                }
            }
        }
    }
}

// Mixes the shape of a part of two models. The flags of the players wave with it.
void shyGuySays_ModelPartBlend(s16 modelId, s16 modelId2, u16 part, f32 rate) {
    HmfData* hmf2;
    HmfData* hmf;
    HmfVtx* src;
    HmfVtx* src2;
    HmfVtx* dst;
    s16 partNo = part;
    s16 num;
    s16 i;

    hmf = HmfModelData[modelId].hmf;
    hmf2 = HmfModelData[modelId2].hmf;

    if (~partNo == 0) {
        return;
    }

    src = &hmf->vtx[hmf->objs[partNo].vtxStart];
    src2 = &hmf2->vtx[hmf2->objs[partNo].vtxStart];
    dst = &hmf->vtxBuf[Hu3DBufNo][hmf->objs[partNo].vtxStart];

    num = hmf->objs[partNo].vtxNum;
    for (i = 0; i < num; i++) {
        *dst = *src;
        if (src->x != src2->x || src->y != src2->y || src->z != src2->z) {
            dst->x = src->x * rate + src2->x * (1.0f - rate);
            dst->y = src->y * rate + src2->y * (1.0f - rate);
            dst->z = src->z * rate + src2->z * (1.0f - rate);
            dst->col.r = (s32) ((s8) src->col.r * rate + (s8) src2->col.r * (1.0f - rate));
            dst->col.g = (s32) ((s8) src->col.g * rate + (s8) src2->col.g * (1.0f - rate));
            dst->col.b = (s32) ((s8) src->col.b * rate + (s8) src2->col.b * (1.0f - rate));
        }
        src++;
        src2++;
        dst++;
    }
}

// Loads the models of the raft and the rope.
void shyGuySays_RaftLoad(void) {
    shyGuySays_RaftModels.rope = ModelRead(0x3C0004, 0x99);
    shyGuySays_RaftModels.raft = ModelRead(0x3C0005, 0x99);
    shyGuySays_RaftModels.ropeEnd = ModelRead(0x3C0004, 0x499);
    Hu3DModelAttrChange(shyGuySays_RaftModels.rope, 4, 4);
    Hu3DModelAttrChange(shyGuySays_RaftModels.raft, 4, 4);
    Hu3DModelAttrChange(shyGuySays_RaftModels.ropeEnd, 4, 4);
}

// Makes one more model of the raft or the rope. 2: rope, 3: raft, 4: rope near the captain.
s32 shyGuySays_RaftLink(s16 kind) {
    s16 id;

    switch (kind) {
    case 2:
        id = Hu3DModelLink(shyGuySays_RaftModels.rope);
        break;
    case 3:
        id = Hu3DModelLink(shyGuySays_RaftModels.raft);
        break;
    case 4:
        id = Hu3DModelLink(shyGuySays_RaftModels.ropeEnd);
        break;
    default:
        return -1;
    }
    Hu3DModelAttrChange(id, 4, 0);
    return id;
}

// Makes the players.
void shyGuySays_PlayerCreate(void) {
    u16 i;

    for (i = 0; i < 5; i++) {
        shyGuySays_Characters[i] = 0;
    }
    for (i = 0; i < SHY_PLAYER_MAX; i++) {
        omObjData *obj;

        MgPlayerObjs[MgPlayerNum] = obj = omAddObj(3, 16, 4, -1, shyGuySays_PlayerInit);
        obj->work[0] = i;
        omSetStatBit(MgPlayerObjs[MgPlayerNum], OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
        MgPlayerNum++;
        shyGuySays_AliveNum++;
        shyGuySays_RankNum++;
    }
}

// Sets up a player with the hands and flags, the raft and the rope.
void shyGuySays_PlayerInit(omObjData *obj) {
    s16 handParts[6][2] = { { 9, 12 }, { 9, 12 }, { 5, 8 }, { 4, 7 }, { 9, 11 }, { 5, 8 } };
    ShyPlayerData *player;
    s32 no;
    s32 dir;
    s32 model;
    s32 flagFile;
    s32 flagFile2;
    s32 i;
    s32 character;

    flagFile = 0;
    flagFile2 = 0;
    obj->func_ptr = shyGuySays_PlayerMain;
    no = 0;
    switch (obj->work[0]) {
    case 0:
        no = 0;
        break;
    case 1:
        no = 1;
        break;
    case 2:
        no = 2;
        break;
    case 3:
        no = 3;
        break;
    }
    shyGuySays_Characters[obj->work[0]] = character = GwPlayer[no].character;
    dir = CharFileNoTbl[character].motionDir;
    model = CharFileNoTbl[character].model[0];
    switch (character) {
    case 0:
        flagFile = 0x3C000B;
        flagFile2 = 0x3C0011;
        break;
    case 1:
        flagFile = 0x3C000C;
        flagFile2 = 0x3C0012;
        break;
    case 2:
        flagFile = 0x3C000D;
        flagFile2 = 0x3C0013;
        break;
    case 3:
        flagFile = 0x3C000E;
        flagFile2 = 0x3C0014;
        break;
    case 4:
        flagFile = 0x3C000F;
        flagFile2 = 0x3C0015;
        break;
    case 5:
        flagFile = 0x3C0010;
        flagFile2 = 0x3C0016;
        break;
    }
    obj->model[0] = LoadFormFile(dir | model, 0xA99);
    if (character == 4) {
        obj->model[1] = LoadFormFile(flagFile, 0xA8D);
        obj->model[2] = LoadFormFile(flagFile2, 0xA8D);
        HmfModelObjAttrSet(obj->model[1], 0x20000, 0x20000);
        HmfModelObjAttrSet(obj->model[2], 0x20000, 0x20000);
        Hu3DModelRemakeStatic(obj->model[1]);
        Hu3DModelRemakeStatic(obj->model[2]);
        Hu3DModelDynamicFree(obj->model[1]);
        Hu3DModelDynamicFree(obj->model[2]);
        Hu3DModelAttrChange(obj->model[1], 0x10, 0x10);
        Hu3DModelAttrChange(obj->model[2], 0x10, 0x10);
    } else {
        obj->model[1] = LoadFormFile(flagFile, 0xA9D);
        obj->model[2] = LoadFormFile(flagFile2, 0xA9D);
    }
    obj->model[3] = shyGuySays_RaftLink(3);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    for (i = 0; i < 8; i++) {
        obj->model[i + 4] = shyGuySays_RaftLink(2);
    }
    for (i = 0; i < 4; i++) {
        obj->model[i + 12] = shyGuySays_RaftLink(4);
    }
    player = &shyGuySays_Players[obj->work[0]];
    shyGuySays_PlayerClear((ShyPlayerStart *) player, obj->work[0]);
    switch (GwPlayer[no].cpu_difficulty) {
    case 0:
        player->mistakes = 4;
        break;
    case 3:
        player->mistakes = 1;
        break;
    case 2:
        player->mistakes = 2;
        break;
    case 1:
    default:
        player->mistakes = 3;
        break;
    }
    player->port = GwPlayer[no].port;
    if (GwPlayer[no].flags & 1) {
        player->port = -1;
    } else {
        shyGuySays_HumanNo = no;
    }
    shyGuySays_ModelPartSet(obj->model[1], (s16 *) (s32) obj->model[0], handParts[character][0]);
    shyGuySays_ModelPartSet(obj->model[1], (s16 *) (s32) obj->model[0], handParts[character][1]);
    shyGuySays_PlayerMotionLoad(obj, (ShyPlayer *) player, 0, dir | 0x5C);
    shyGuySays_PlayerMotionLoad(obj, (ShyPlayer *) player, 1, dir | 0x5D);
    shyGuySays_PlayerMotionLoad(obj, (ShyPlayer *) player, 2, dir | 0x94);
    shyGuySays_PlayerMotionLoad(obj, (ShyPlayer *) player, 3, dir | 0x80);
    shyGuySays_MotionStart(obj->model[0], &player->motionB, -1);
    HmfModelData[obj->model[0]].motionTime = 0.0f;
    obj->work[1] = 1;
    obj->trans.x = player->baseX = (obj->work[0] * 300.0) + -450.0;
    obj->trans.y = 0.0f;
    obj->trans.z = -1000.0f;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
}

// Runs a player every frame: reads the buttons, lets the flags wave and the raft float. A player who is out drifts away.
void shyGuySays_PlayerMain(omObjData* obj) {
    s16 handParts[6][2] = { { 9, 12 }, { 9, 12 }, { 5, 8 }, { 4, 7 }, { 9, 11 }, { 5, 8 } };
    ShyPlayerData* player;
    s32 down;
    u16 i;

    player = &shyGuySays_Players[obj->work[0]];

    if (omPauseChk() + omAllPauseF == 0) {
        player->flagAngle += 10;
        if (player->flagAngle >= 180) {
            player->flagAngle -= 180;
        }
    }

    shyGuySays_ModelPartBlend(obj->model[1], obj->model[2], handParts[shyGuySays_Characters[obj->work[0]]][0], sindf(player->flagAngle));
    shyGuySays_ModelPartBlend(obj->model[1], obj->model[2], handParts[shyGuySays_Characters[obj->work[0]]][1], sindf(player->flagAngle));

    if (omPauseChk() + omAllPauseF != 0 || player->inGame == 0) {
        return;
    }

    if (player->answer != 0x200 && (shyGuySays_TurnStep > 0 && shyGuySays_TurnStep < 5) && player->flagB == 1 && player->flagA == 1) {
        down = player->flagA;
        player->answer = 0;
        if (player->port != -1) {
            if (ContBtnTrg[player->port] & B_BUTTON) {
                shyGuySays_PlayerActionStart(obj, 1);
                player->answer = down;
            } else if (ContBtnTrg[player->port] & A_BUTTON) {
                shyGuySays_PlayerActionStart(obj, 2);
                player->answer = 2;
            }
        } else {
            shyGuySays_ComMain(obj);
        }
    } else if (shyGuySays_TurnStep == 6) {
        shyGuySays_PlayerActionStart(obj, 6);
    }

    if ((player->answer & 0x200) && player->time != 0) {
        shyGuySays_PlayerActionStart(obj, 11);
        obj->scale.x -= 0.025 / 3;
        obj->scale.y -= 0.025 / 3;
        obj->scale.z -= 0.025 / 3;
        obj->trans.z -= 20.0f;
        player->ropePos.x += shyGuySays_ValueStep(obj->trans.x, player->ropePos.x, 6.0f);
        player->ropePos.y -= shyGuySays_ValueStep(-40.0f, player->ropePos.y, 6.0f);
        player->ropePos.z -= 20.0f;
        player->time--;
        if (player->time == 0) {
            for (i = 0; i < 12; i++) {
                Hu3DModelAttrChange(obj->model[i], 4, 4);
            }
            player->inGame = 0;
        }
    } else if (shyGuySays_GameStep == 3 && shyGuySays_IsWinnerMotion == 1) {
        shyGuySays_PlayerActionStart(obj, 10);
    }

    shyGuySays_RopeMain(obj, &obj->model[4], 8);
    shyGuySays_RopeEndMain(obj, &obj->model[12], 4);

    obj->trans.y -= 20.0f;
    obj->trans.y = shyGuySays_ValueStep(shyGuySays_WaterHeightGet(obj->trans.x, obj->trans.z), obj->trans.y, 2.0f) + obj->trans.y + 20.0f;

    player->swayAngle += shyGuySays_Random(0) & 7;
    if (player->swayAngle >= 360) {
        player->swayAngle -= 360;
    }

    obj->trans.x = sindf(player->swayAngle) * 20.0f + player->baseX;
    obj->trans.y -= 20.0f;

    if (shyGuySays_Characters[obj->work[0]] == 4) {
        obj->trans.z += 20.0f;
    }

    shyGuySays_ModelPosSet(obj->model[3], obj);

    obj->trans.y += 20.0f;
    if (shyGuySays_Characters[obj->work[0]] == 4) {
        obj->trans.z -= 20.0f;
    }
}

// A computer player watches the captain and picks a flag. After some turns it makes more mistakes.
void shyGuySays_ComMain(omObjData* obj) {
    ShyPlayerData* player;
    s32 limit;
    s16 chance;

    player = &shyGuySays_Players[obj->work[0]];
    if (player->deciding == 0) {
        player->deciding = 1;
        player->waited = 0;
        limit = MIN(20, shyGuySays_AnswerTime);
        player->time = player->delay + shyGuySays_Random(limit + 5);
    }

    switch ( shyGuySays_CaptainFlagGet() ) {
    case 0:
        break;
    case 1:
        if (shyGuySays_TurnStep < 3) {
            return;
        }
        if (shyGuySays_TurnStep == 3 && shyGuySays_CaptainFrameGet() < 20.0) {
            return;
        }
        player->waited++;
        if (player->waited < player->time) {
            return;
        }
        chance = 100 - (player->mistakes * (shyGuySays_TurnNum - 4));
        chance &= ~chance >> 0x1F;
        if (shyGuySays_TurnNum < 5) {
            chance = 100;
        }
        if (shyGuySays_Random(100) >= chance) {
            shyGuySays_PlayerActionStart(obj, 1);
            player->answer = 1;
            player->deciding = 0;
        } else {
            shyGuySays_PlayerActionStart(obj, 2);
            player->answer = 2;
            player->deciding = 0;
        }
        break;
    case 2:
        if (shyGuySays_TurnStep < 3) {
            return;
        }
        if (shyGuySays_TurnStep == 3 && shyGuySays_CaptainFrameGet() < 20.0) {
            return;
        }
        player->waited++;
        if (player->waited < player->time) {
            return;
        }
        chance = 100 - (player->mistakes * (shyGuySays_TurnNum - 4));
        chance &= ~chance >> 0x1F;
        if (shyGuySays_TurnNum < 5) {
            chance = 100;
        }
        if (shyGuySays_Random(100) < chance) {
            shyGuySays_PlayerActionStart(obj, 1);
            player->answer = 1;
            player->deciding = 0;
        } else {
            shyGuySays_PlayerActionStart(obj, 2);
            player->answer = 2;
            player->deciding = 0;
        }
        break;
    case 3:
        if (shyGuySays_TurnStep <= 0 || shyGuySays_StepTime < 0xA) {
            return;
        }
        if ((player->delay >= 4) && (shyGuySays_Random(0) & 3)) {
            if ((shyGuySays_Random(0) & 1) != 0) {
                shyGuySays_PlayerActionStart(obj, 1);
                player->answer = 1;
                player->deciding = 0;
            } else {
                shyGuySays_PlayerActionStart(obj, 2);
                player->answer = 2;
                player->deciding = 0;
            }
        }
        break;
    }

    if (player->time >= shyGuySays_AnswerTime + 4.0f) {
        player->time = shyGuySays_AnswerTime + 4.0f;
    }
}

// Starts an action of a player. 1: red flag up, 2: white flag up, 6: flag down, 10: winner, 11: out.
void shyGuySays_PlayerActionStart(omObjData* obj, s16 action) {
    HmfModel* model;
    ShyPlayerData* player;
    s16 sound;
    s16 pan;

    model = &HmfModelData[obj->model[0]];
    player = &shyGuySays_Players[obj->work[0]];

    switch (obj->work[0]) {
        case 0:
            pan = 0x20;
            break;
        case 1:
            pan = 0x30;
            break;
        case 2:
            pan = 0x50;
            break;
        default:
            pan = 0x60;
            break;
    }

    if (model->motionTime < model->motionStart && (action != 10 || action != 11)) {
        return;
    }

    switch (action) {
        case 1:
            if (player->flagB == 1 && player->flagA == 1) {
                sound = HuAudFXPlayPlayerChecked(0x2F9, obj->work[0]);
                if (sound != -1) {
                    HuAudFXPanSet(sound, pan);
                }
                player->flagB = 2;
                shyGuySays_MotionStart(obj->model[0], &player->motionB, 1);
            }
            break;
        case 2:
            if (player->flagB == 1 && player->flagA == 1) {
                sound = HuAudFXPlayPlayerChecked(0x2FA, obj->work[0]);
                if (sound != -1) {
                    HuAudFXPanSet(sound, pan);
                }
                player->flagA = 2;
                shyGuySays_MotionStart(obj->model[0], &player->motionA, 1);
            }
            break;
        case 6:
            if (player->flagB == 2 && player->flagA == 1) {
                player->flagB = 1;
                shyGuySays_MotionStart(obj->model[0], &player->motionB, -1);
            } else if (player->flagB == 1 && player->flagA == 2) {
                player->flagA = 1;
                shyGuySays_MotionStart(obj->model[0], &player->motionA, -1);
            }
            break;
        case 10:
            if (player->isResultMotion == 0 && model->motionTime >= model->motionStart) {
                shyGuySays_MotionStart(obj->model[0], &player->winMotion, 1);
                shyGuySays_MotionStart(obj->model[0], &player->motionA, -1);
                model->motionTime = 0.0f;
                Hu3DMotionShiftSet(obj->model[0], player->winMotion.no, 0, 0xA, 0);
                player->isResultMotion++;
            } else if (model->nextMotionNo == -1 && model->motionTime >= model->motionStart) {
                shyGuySays_MotionStart(obj->model[0], &player->winMotion, 1);
            }
            break;
        case 11:
            if (player->isResultMotion == 0 && model->motionTime >= model->motionStart) {
                shyGuySays_MotionStart(obj->model[0], &player->loseMotion, 1);
                shyGuySays_MotionStart(obj->model[0], &player->motionA, -1);
                model->motionTime = 0.0f;
                Hu3DMotionShiftSet(obj->model[0], player->loseMotion.no, 0, 0xA, 0);
                player->isResultMotion++;
            } else if (model->nextMotionNo == -1 && model->motionTime >= model->motionStart) {
                shyGuySays_MotionStart(obj->model[0], &player->loseMotion, 1);
            }
            break;
    }
}

// The computer players that have not picked a flag yet pick one by chance.
void shyGuySays_ComAnswer(void) {
    omObjData *obj;
    s32 flagB;
    s32 flagA;
    s32 i;
    ShyPlayerData *player;

    player = shyGuySays_Players;
    i = 0;
    do {
        obj = MgPlayerObjs[i & 0xFFFF];
        if ((player->inGame != 0) && (player->answer != 0x200) && (player->port == -1)) {
            flagA = player->flagB;
            if (flagA == 1) {
                flagB = player->flagA;
                if (flagB == flagA) {
                    if (shyGuySays_Random(0) & 1) {
                        shyGuySays_PlayerActionStart(obj, 1);
                        player->answer = flagB;
                    } else {
                        shyGuySays_PlayerActionStart(obj, 2);
                        player->answer = 2;
                    }
                    player->deciding = 0;
                }
            }
        }
        i++;
        player++;
    } while ((u32) (i & 0xFFFF) < 4);
}

// The persons that have not picked a flag yet get one by chance.
void shyGuySays_PlayerLateAnswer(void) {
    omObjData *obj;
    s32 flagB;
    s32 flagA;
    s32 i;
    ShyPlayerData *player;

    player = shyGuySays_Players;
    i = 0;
    do {
        obj = MgPlayerObjs[i & 0xFFFF];
        if ((player->inGame != 0) && (player->answer != 0x200) && (player->port != -1)) {
            flagA = player->flagB;
            if (flagA == 1) {
                flagB = player->flagA;
                if (flagB == flagA) {
                    if (shyGuySays_Random(0) & 1) {
                        shyGuySays_PlayerActionStart(obj, 1);
                        player->answer = flagB;
                    } else {
                        shyGuySays_PlayerActionStart(obj, 2);
                        player->answer = 2;
                    }
                    player->answered = 1;
                    player->deciding = 0;
                }
            }
        }
        i++;
        player++;
    } while ((u32) (i & 0xFFFF) < 4);
}

// Stops the flags that came too late.
void shyGuySays_PlayerStop(void) {
    s16 i;
    s32 no;
    ShyPlayerData *player;
    HmfModel *model;

    for (i = 0; i < 4; i++) {
        no = i;
        model = &HmfModelData[*MgPlayerObjs[no]->model];
        player = &shyGuySays_Players[no];
        if (shyGuySays_Players[no].inGame != 0) {
            if (shyGuySays_Players[no].answer != 0x200) {
                if (player->answered != 0) {
                    model->motionSpeed = 0.0f;
                    model->motionStart = model->motionTime;
                    player->answer = 0;
                    player->flagB = 1;
                    player->flagA = 1;
                }
            }
        }
    }
}

// Have all players lowered their flags?
s16 shyGuySays_FlagsDownCheck(void) {
    ShyPlayerData *player = shyGuySays_Players;
    u16 i;

    for (i = 0; i < SHY_PLAYER_MAX; i++, player++) {
        if (player->inGame && shyGuySays_Players[i].answer != SHY_ANSWER_OUT) {
            if (player->flagB != SHY_FLAG_DOWN || player->flagA != SHY_FLAG_DOWN) {
                return 0;
            }
        }
    }
    return 1;
}

// Have all players finished their motions?
s16 shyGuySays_PlayerMotionCheck(void) {
    HmfModel *model;
    s16 i;

    for (i = 0; i < 4; i++) {
        model = &HmfModelData[*MgPlayerObjs[i]->model];
        if (shyGuySays_Players[i].inGame != 0 && shyGuySays_Players[i].answer != 0x200 && model->motionTime != model->motionStart) {
            return 0;
        }
    }
    return 1;
}

// Lets the players that were stopped go back.
void shyGuySays_PlayerRestart(void) {
    HmfModel *model;
    s16 i;

    for (i = 0; i < 4; i++) {
        model = &HmfModelData[*MgPlayerObjs[i]->model];
        if (shyGuySays_Players[i].inGame != 0 && shyGuySays_Players[i].answer != 0x200) {
            if (model->motionSpeed == 0.0f) {
                model->motionAttr = 4;
                model->motionSpeed = 1.0f;
                model->motionStart = 0.0f;
            }
        }
    }
}

// Are the players that are out nearly gone?
s16 shyGuySays_PlayerOutCheck(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        if (shyGuySays_Players[i].inGame != 0 && shyGuySays_Players[i].answer == 512) {
            if (shyGuySays_Players[i].time > 60.0) {
                return 0;
            }
        }
    }

    return 1;
}

// Is the player out, or holding up the right flag?
s16 shyGuySays_PlayerAnswerCheck(u16 playerNo, s16 answer) {
    s32 no;

    no = playerNo;
    if ((shyGuySays_Players[no].inGame == 0) || (shyGuySays_Players[no].answer == 0x200)) {
        return 1;
    }
    return shyGuySays_Players[playerNo].answer == answer;
}

// A player is out: spark, sound, vibration and a cry.
void shyGuySays_PlayerHit(u16 playerNo) {
    s16 voices[6] = { 0x45F, 0x460, 0x461, 0x462, 0x463, 0x464 };
    s16 sparkNo;
    ShyPlayerData *player;
    player = &shyGuySays_Players[playerNo];
    player->time = 0x78;
    player->answer = 0x200;
    sparkNo = shyGuySays_SparkAdd(player->ropePos.x, player->ropePos.y, player->ropePos.z, 2, 3);
    HuSprAnmSpeedSet(shyGuySays_Sparks[sparkNo].group, 0, 1.0f);
    shyGuySays_Sparks[sparkNo].time = 4;
    PlaySound(0x2FB);
    if (player->port != -1) {
        omVibrate(playerNo, 0x14, 0, 0x14);
    }
    shyGuySays_SoundAdd(voices[shyGuySays_Characters[playerNo]], 0xA);
}

// Works out the ranks.
void shyGuySays_RankGet(u16 ranks[]) {
    u16 i;

    if (--shyGuySays_RankNum > 0) {
        for (i = 0; i < 4; i++) {
            shyGuySays_PlayerRank[i].inGame -= shyGuySays_RankNum;
        }
    }

    for (i = 0; i < 4; i++) {
        ranks[i] = shyGuySays_PlayerRank[i].inGame;
    }

}

// Sets the rank of the players that are still in the game.
void shyGuySays_RankSet(s16 rank) {
    u16 i;

    for (i = 0; i < 4; i++) {
        if ((shyGuySays_Players[i].inGame != 0) && (shyGuySays_Players[i].answer != 0x200)) {
            shyGuySays_PlayerRank[i].inGame = rank;
        }
    }
}

// Clears the data of a player and places the ends of the rope.
void shyGuySays_PlayerClear(ShyPlayerStart* player, u16 playerIndex) {
    memset((unkGlobalStruct_00* ) player, 0, 0x94);
    player->inGame = 1;
    player->answer = 0;
    player->port = -1;
    player->delay = -1;
    player->mistakes = 0;
    player->rank = 4;
    player->flagB = 1;
    player->flagA = 1;
    player->delay = shyGuySays_Random(5U) + 1;
    player->time = player->delay + (shyGuySays_Random(0x19U));
    switch (playerIndex) {
    case 0:
        player->ropeX = -110.0f;
        player->ropeZ = 220.0f;
        player->startX = -110.0f;
        player->startZ = 250.0f;
        break;
    case 1:
        player->ropeX = -70.0f;
        player->ropeZ = 150.0f;
        player->startX = -70.0f;
        player->startZ = 170.0f;
        break;
    case 2:
        player->ropeX = 70.0f;
        player->ropeZ = 150.0f;
        player->startX = 70.0f;
        player->startZ = 170.0f;
        break;
    case 3:
        player->ropeX = 110.0f;
        player->ropeZ = 220.0f;
        player->startX = 110.0f;
        player->startZ = 250.0f;
    }
    player->ropeY = 90.0f;
    player->startY = 50.0f;
    player->ropeAngle = shyGuySays_Random(0x168U);
    player->baseX = 0;
    player->swayAngle = shyGuySays_Random(0x168U);
    player->waited = 0;
    player->deciding = 0;
    player->answered = 0;
    player->flagAngle = 0;
    player->isResultMotion = 0;
}

// Places the pieces of the rope between the raft and its joint.
void shyGuySays_RopeMain(omObjData *obj, s16 *models, u16 num) {
    f32 rot[3];
    ShyPlayerData *player;
    f32 y;
    f32 t;
    u16 i;

    player = &shyGuySays_Players[obj->work[0]];
    if (shyGuySays_CaptainObj == NULL) {
        y = 0.0f;
    } else {
        y = shyGuySays_CaptainObj->trans.y;
    }
    if (obj->trans.y == 1.0f || obj->trans.y == 2.0f) {
        player->ropePos.y = y - 0.0;
    } else {
        player->ropePos.y = y - 4.0;
    }
    rot[0] = shyGuySays_AngleGet(obj->trans.y - player->ropePos.y, obj->trans.z - player->ropePos.z);
    rot[1] = shyGuySays_AngleGet(obj->trans.x - player->ropePos.x, obj->trans.z - player->ropePos.z);
    rot[2] = 0.0f;
    player->ropeAngle = (shyGuySays_Random(0) & 7) + player->ropeAngle;
    if (player->ropeAngle > 360) {
        player->ropeAngle -= 360;
    }
    player->curveEnd.x = obj->trans.x;
    player->curveEnd.y = obj->trans.y;
    player->curveEnd.z = obj->trans.z;
    player->curveMid.x = sindf(rot[1]) * 20.0f * 20.0f + player->ropePos.x + sindf(player->ropeAngle) * 20.0f * 2.0f;
    player->curveMid.y = obj->trans.y - 40.0f;
    player->curveMid.z = cosdf(rot[1]) * 20.0f * 20.0f + player->ropePos.z;
    for (i = 1; i < num + 1; i++) {
        t = i * shyGuySays_InverseTbl->rate[num];
        shyGuySays_CurvePosGet(t, &player->ropePos, &player->curveMid, &player->curveEnd, &player->curvePos);
        shyGuySays_CurveDirGet(t, &player->ropePos, &player->curveMid, &player->curveEnd, &player->curveDir);
        Hu3DModelPosSet(models[i], player->curvePos.x, player->curvePos.y, player->curvePos.z);
        rot[0] = shyGuySays_AngleGet(player->curveDir.y, -player->curveDir.z);
        rot[1] = shyGuySays_AngleGet(-player->curveDir.x, -player->curveDir.z);
        rot[2] = 0.0f;
        Hu3DModelRotSet(models[i], rot[0], rot[1], rot[2]);
        Hu3DModelScaleSet(models[i], 1.0f, 1.0f, 1.9f);
        if (i == 1) {
            player->ropeJoint.x = player->curvePos.x;
            player->ropeJoint.y = player->curvePos.y + 8.0;
            player->ropeJoint.z = player->curvePos.z + 20.0f;
        }
    }
}

// Places the pieces of the rope between the joint and the captain. They vanish when the player is out.
void shyGuySays_RopeEndMain(omObjData *obj, s16 *models, u16 num) {
    ShyPlayerData *player;
    f32 sway;
    Vec3f rot;
    u16 i;

    sway = 0.0f;
    player = &shyGuySays_Players[obj->work[0]];
    if (shyGuySays_CaptainObj == NULL) {
        player->ropeStart.y = -90.0f;
    } else {
        player->ropeStart.y = shyGuySays_CaptainObj->trans.y - 90.0;
    }
    if (player->answer & 0x200) {
        for (i = 0; i < num; i++) {
            Hu3DModelAttrChange(models[i], 4, 4);
        }
    }
    switch (obj->work[0]) {
    case 0:
        sway = sindf(player->ropeAngle) * 20.0f * 0.5;
        if (sway > 0.0f) {
            sway = 0.0f;
        }
        break;
    case 1:
    case 2:
        sway = sindf(player->ropeAngle) * 20.0f * 0.5;
        break;
    case 3:
        sway = sindf(player->ropeAngle) * 20.0f * 0.5;
        if (sway < 0.0f) {
            sway = 0.0f;
        }
        break;
    }
    player->curveMid.x = player->ropeStart.x + (player->ropePos.x - player->ropeStart.x) * 0.5 - sway;
    switch (obj->work[0]) {
    case 0:
    case 3:
        player->curveMid.y = player->ropePos.y + 40.0;
        player->ropeJoint.y *= 0.8;
        player->ropeJoint.x *= 0.9;
        break;
    case 1:
    case 2:
        player->curveMid.y = player->ropePos.y + 28.0;
        break;
    }
    player->curveMid.z = player->ropeStart.z + 15.0;
    for (i = 0; i < num; i++) {
        sway = i * *(num + shyGuySays_InverseTbl->rate);
        shyGuySays_CurvePosGet(sway, &player->ropeStart, &player->curveMid, &player->ropeJoint, &player->curvePos);
        shyGuySays_CurveDirGet(sway, &player->ropeStart, &player->curveMid, &player->ropeJoint, &player->curveDir);
        Hu3DModelPosSet(models[i], player->curvePos.x, player->curvePos.y, player->curvePos.z);
        rot.x = shyGuySays_AngleGet(player->curveDir.y, -player->curveDir.z);
        rot.y = shyGuySays_AngleGet(-player->curveDir.x, -player->curveDir.z);
        rot.z = 0.0f;
        Hu3DModelRotSet(models[i], rot.x, rot.y, rot.z);
        Hu3DModelScaleSet(models[i], 1.0f, 1.0f, 0.5f);
    }
}

// Makes the water and the picture of the sky.
void shyGuySays_StageInit(StageWork *obj) {
    s16 sprite;

    obj->func = 0;
    shyGuySays_WaterObj = omAddObj(1, 1, 0, -1, shyGuySays_WaterInit);
    omSetStatBit(shyGuySays_WaterObj, 0xA0);
    shyGuySays_Anims[0] = shyGuySays_AnimLoad(0x350013);
    sprite = SprCreate(1, 0);
    SprAnimSet(sprite, 0, shyGuySays_Anims[0], 0);
    SprAttrSet(sprite, 0, 0x4000);
    SprPosSet(sprite, 0, shyGuySays_InverseTbl->rate[2] * 320.0f, 0x3C);
    SprScaleSet(sprite, 0, 2.0f, 2.0f);
    SprAttrSet(sprite, 0, 0x503C);
    SprPrioSet(sprite, 0, 0xFFFF);
    obj->groupHigh = sprite >> 8;
    obj->groupLow = sprite;
    SetFadeInTypeAndTime(0, 0x10);
}

// Frees the memory of the water.
void shyGuySays_WaterKill(void)
{
    HuMemDirectFree(shyGuySays_WaterPoints);
}

// Makes the water surface.
void shyGuySays_WaterInit(omObjData *obj) {
    obj->func_ptr = shyGuySays_WaterMain;
    obj->model[0] = ModelRead(0x350001, 0x99);
    shyGuySays_WaterModel = obj->model[0];
    Hu3DModelVtxBufferCopy(obj->model[0]);
    shyGuySays_WaterGridInit(obj->model[0]);
}

// Moves the water.
void shyGuySays_WaterMain(omObjData *obj) {
    f64 angle;

    if (((omPauseChk()) + omAllPauseF) == 0) {
        shyGuySays_WaterScrollY -= 1.0;
    }
    Hu3DModelTexScrollSet(obj->model[0], shyGuySays_WaterScrollX, shyGuySays_WaterScrollY, 0x20, 0x20);
    if (((omPauseChk()) + omAllPauseF) == 0) {
        shyGuySays_WaveAngle += 1.5;
    }
    angle = shyGuySays_WaveAngle;
    if (angle > 360.0) {
        shyGuySays_WaveAngle = angle - 360.0;
    }
    shyGuySays_WaterWave(obj->model[0], shyGuySays_WaveAngle);
}

// Finds the column and row of every vertex of the water surface.
void shyGuySays_WaterGridInit(s16 model) {
    s16 xs[32];
    s16 zs[32];
    HmfData *hmf = HmfModelData[model].hmf;
    Vtx *vtx = hmf->vtx;
    s16 rows = 0;
    s16 columns = 0;
    s16 count = hmf->vtxNum;
    s16 i;
    s16 j;

    for (i = 0; i < count; i++, vtx++) {
        for (j = 0; j < columns; j++) {
            if (xs[j] == vtx->v.ob[0]) {
                break;
            }
        }
        if (j >= columns) {
            xs[columns] = vtx->v.ob[0];
            columns++;
        }
        for (j = 0; j < rows; j++) {
            if (zs[j] == vtx->v.ob[2]) {
                break;
            }
        }
        if (j >= rows) {
            zs[rows] = vtx->v.ob[2];
            rows++;
        }
    }
    shyGuySays_ListSort(xs, columns);
    shyGuySays_ListSort(zs, rows);
    shyGuySays_WaterPoints = HuMemDirectMalloc(count * sizeof(WavePoint));
    for (i = 0; i < count; i++) {
        shyGuySays_WaterPoints[i].isMoving = TRUE;
    }
    vtx = hmf->vtx;
    for (i = 0; i < count; i++, vtx++) {
        for (j = 0; j < columns; j++) {
            if (xs[j] == vtx->v.ob[0]) {
                break;
            }
        }
        if (j >= columns) {
            j = columns - 1;
        }
        shyGuySays_WaterPoints[i].column = j;
        if (j == 0 || j == columns - 1) {
            shyGuySays_WaterPoints[i].isMoving = FALSE;
        }
    }
    vtx = hmf->vtx;
    for (i = 0; i < count; i++, vtx++) {
        for (j = 0; j < rows; j++) {
            if (zs[j] == vtx->v.ob[2]) {
                break;
            }
        }
        if (j >= rows) {
            j = rows - 1;
        }
        shyGuySays_WaterPoints[i].row = j;
        if (j == 0 || j == rows - 1) {
            shyGuySays_WaterPoints[i].isMoving = FALSE;
        }
    }
    shyGuySays_WaterStep.width = abs(xs[0] - xs[1]);
    shyGuySays_WaterStep.depth = abs(zs[0] - zs[1]);
}

// Moves the vertices of the water up and down and sideways. The ones at the edge stay.
void shyGuySays_WaterWave(s16 modelId, s32 angle) {
    HmfData *hmf;
    HmfVtx *src;
    HmfVtx *dst;
    WavePoint *point;
    f32 sin;
    f32 sin2;
    f32 ampX;
    f32 ampY;
    s16 isStart;
    u16 num;
    u16 i;

    hmf = HmfModelData[modelId].hmf;
    point = shyGuySays_WaterPoints;
    src = hmf->vtx;
    dst = hmf->vtxBuf[Hu3DBufNo];
    num = hmf->vtxNum;
    isStart = 0;
    sin = sindf(angle);
    sin2 = sindf(angle * 2);
    ampX = shyGuySays_WaterStep.width * shyGuySays_InverseTbl->rate[6] * HmfModelData[modelId].scaleX;
    ampY = shyGuySays_WaterStep.width * shyGuySays_InverseTbl->rate[9] * HmfModelData[modelId].scaleY;
    if (angle == 0) {
        isStart++;
    }
    for (i = 0; i < num; src++, dst++, i++, point++) {
        if (point->isMoving != 0) {
            if (point->row & 1) {
                dst->x = src->x + (sin * ampX);
            } else {
                dst->x = src->x - (sin * ampX);
            }
            if (isStart != 0) {
                if ((point->column & 1) && (point->row & 1)) {
                    dst->y = src->y + (sin2 * ampY);
                } else if ((point->column + point->row) & 1) {
                    dst->y = src->y - (sin2 * ampY);
                } else {
                    dst->y = src->y;
                }
            } else {
                if (!(point->column & 1) && !(point->row & 1)) {
                    dst->y = src->y + (sin2 * ampY);
                } else if ((point->column & 1) && (point->row & 1)) {
                    dst->y = src->y - (sin2 * ampY);
                } else {
                    dst->y = src->y;
                }
            }
        } else {
            dst->x = src->x;
            dst->y = src->y;
            dst->z = src->z;
        }
    }
}

// Returns the height of the water at a place.
f32 shyGuySays_WaterHeightGet(f32 x, f32 z) {
    HmfData *hmf;
    HmfVtx *vtx;
    f64 sum;
    f32 dx;
    f32 dz;
    u16 i;
    u16 num;
    u16 max;

    hmf = HmfModelData[shyGuySays_WaterModel].hmf;
    vtx = hmf->vtxBuf[Hu3DBufNo];
    max = hmf->vtxNum;
    num = 0;
    sum = 0.0;
    for (i = 0; i < max; i++, vtx++) {
            dx = fabsf(vtx->x - x);
            dz = fabsf(vtx->z - z);
            if ((dx < shyGuySays_WaterStep.width * 1.5) && (dz < shyGuySays_WaterStep.width * 1.5)) {
                sum += vtx->y;
                num++;
                if (num >= 0xA) {
                    break;
                }
            }
        }
    return -(sum * ((f32 *) *(void **) &shyGuySays_InverseTbl)[num]);
}

// Loads a sprite animation.
s32 shyGuySays_AnimLoad(s32 file) {
    s16 anim;
    void *data;

    data = DataRead(file);
    anim = SprAnimRead(data);
    DataClose(data);
    return anim & 0xFFFF;
}

// Makes the sparks.
void shyGuySays_SparkCreate(void) {
    ShySpark *spark;
    u16 i;

    shyGuySays_Anims[2] = shyGuySays_AnimLoad(0x3C0017);
    spark = shyGuySays_Sparks;
    for (i = 0; i < 6; i++, spark++) {
        spark->inUse = 0;
        spark->group = SprCreate(1, 0);
        SprAnimSet(spark->group, 0, shyGuySays_Anims[2], 0);
        SprAttrSet(spark->group, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        SprPosSet(spark->group, 0, 0, 0);
        SprScaleSet(spark->group, 0, 1.0f, 1.0f);
        SprPrioSet(spark->group, 0, i - 16);
        HuSprAnmModeSet(spark->group, 0, HUSPR_ANM_STOP);
        spark->time = 0;
        spark->pos.x = spark->pos.y = spark->pos.z = 0.0f;
        spark->flags = 0;
    }
}

// Moves the sparks.
void shyGuySays_SparkMain(void) {
    ShySpark *spark = shyGuySays_Sparks;
    u16 i;

    for (i = 0; i < 6; i++, spark++) {
        if (spark->inUse) {
            if (spark->flags & 1) {
                SprPos3DSet(spark->group, 0, 0, spark->pos.x, spark->pos.y, spark->pos.z);
            } else {
                SprPosSet(spark->group, 0, spark->pos.x, spark->pos.y);
            }
            if (spark->time > 0) {
                spark->time--;
                if (spark->time <= 0) {
                    SprAttrSet(spark->group, 0, HUSPR_ATTR_DISPOFF);
                    spark->flags = 0;
                    spark->time = 0;
                    spark->inUse = 0;
                }
            }
        }
    }
}

// Shows a spark. Returns its number or -1.
s16 shyGuySays_SparkAdd(f32 x, f32 y, f32 z, s16 anim, u16 flags) {
    ShySpark *spark = shyGuySays_Sparks;
    u16 i;

    for (i = 0; i < 6; i++, spark++) {
        if (spark->inUse == 0) {
            spark->inUse = 1;
            spark->pos.x = x;
            spark->pos.y = y;
            spark->pos.z = z;
            spark->time = 0;
            spark->flags = flags;
            SprAnimSet(spark->group, 0, shyGuySays_Anims[anim], 0);
            SprBankSet(spark->group, 0, 0);
            SprAttrReset(spark->group, 0, HUSPR_ATTR_DISPOFF);
            if (flags & 1) {
                SprPos3DSet(spark->group, 0, 0, x, y, z);
            } else {
                SprPosSet(spark->group, 0, x, y);
            }
            if (flags & 2) {
                HuSprAnmModeSet(spark->group, 0, 2);
            } else if (flags & 4) {
                HuSprAnmModeSet(spark->group, 0, 3);
            } else if (flags & 8) {
                HuSprAnmModeSet(spark->group, 0, 1);
            } else {
                HuSprAnmModeSet(spark->group, 0, 0);
            }
            return i;
        }
    }
    return -1;
}

// Makes two small sprites that fly in the sky, probably gulls.
void shyGuySays_BirdInit(omObjData *obj) {
    s16 groups[2];
    u16 i;

    obj->func_ptr = shyGuySays_BirdMain;
    shyGuySays_BirdAnim = shyGuySays_AnimLoad(0x350011);
    for (i = 0; i < 2; i++) {
        groups[i] = SprCreate(1, 0);
        SprAnimSet(groups[i], 0, shyGuySays_BirdAnim, 0);
        SprAttrSet(groups[i], 0, 0x4000);
        SprPosSet(groups[i], 0, (i * 0x32) + 0x87, 0x1E);
        SprScaleSet(groups[i], 0, 1.0f, 1.0f);
        SprAttrSet(groups[i], 0, 0x503C);
        SprPrioSet(groups[i], 0, 0xFFF0);
    }
    obj->work[0] = groups[0] >> 8;
    obj->work[1] = ((u8 *) groups)[1];
    obj->work[2] = groups[1] >> 8;
    obj->work[3] = ((u8 *) groups)[3];
}

// Moves them on a path like an eight.
void shyGuySays_BirdMain(omObjData* obj) {
    u16 angle;
    s32 sin, cos;
    f32 sin2;
    s16 groups[2];
    u16 i;
    u16* angleP;

    groups[0] = (obj->work[0] << 8) | obj->work[1];
    groups[1] = (obj->work[2] << 8) | obj->work[3];

    for (i = 0; i < ARRAY_COUNT(shyGuySays_BirdAngles); i++) {
        angle = shyGuySays_Random(0);
        angleP = &shyGuySays_BirdAngles[i];
        angle = (*angleP) + (angle & 0x3);
        *angleP = angle;

        if (angle >= 0x169) {
            *angleP = angle - 0x168;
        }

        if (i == 0) {
            sin = sindf(shyGuySays_BirdAngles[i] * 2) * 10.0f + 120.0f;
            cos = cosdf(shyGuySays_BirdAngles[i]) * 6.0f + 15.0f;
        } else {
            sin = sindf(shyGuySays_BirdAngles[i] * 2) * 10.0f + 160.0f;
            cos = cosdf(shyGuySays_BirdAngles[i]) * 6.0f + 30.0f;
        }

        if (shyGuySays_BirdAngles[i] < 0xB4) {
            HuSprAnmModeSet(groups[i], 0, 3);
        } else {
            HuSprAnmModeSet(groups[i], 0, 0);
            SprBankSet(groups[i], 0, 3);
        }

        sin2 = sindf(shyGuySays_BirdAngles[i]) * 0.2 + 0.5;
        SprPosSet(groups[i], 0, sin, cos);
        SprScaleSet(groups[i], 0, sin2, sin2);
    }
}

// Sets up the captain.
void shyGuySays_CaptainInit(omObjData *obj) {
    u16 i;
    HmfData *hmf;

    obj->func_ptr = shyGuySays_CaptainMain;
    obj->model[0] = ModelRead(0x3C0006, 0x499);
    obj->model[1] = ModelRead(0x3C0007, 0x499);
    obj->model[2] = ModelRead(0x3C0008, 0x499);
    obj->model[3] = ModelRead(0x3C0009, 0x499);
    obj->model[4] = ModelRead(0x3C000A, 0x499);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    obj->model[5] = ModelRead(6, 0x499);
    obj->model[6] = ModelRead(0x3C0001, 0x499);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    for (i = 0; i < 5; i++) {
        HmfModelData[obj->model[i]].motionSpeed = 0.0f;
        shyGuySays_CaptainMotions[i].motion = Hu3DModelMotionGet(obj->model[i]);
        shyGuySays_CaptainMotions[i].length = Hu3DModelMotionMaxTimeGet(obj->model[i]);
    }
    HmfModelData[obj->model[3]].motionTime = shyGuySays_ShotMotion.length;
    HmfModelData[obj->model[3]].motionStart = shyGuySays_ShotMotion.length;
    HmfModelData[obj->model[4]].motionTime = (&shyGuySays_ShotMotion)[1].length;
    HmfModelData[obj->model[4]].motionStart = (&shyGuySays_ShotMotion)[1].length;
    shyGuySays_CaptainPose.flagA = 1;
    shyGuySays_CaptainPose.flagB = 1;
    shyGuySays_CaptainPose.mode = 1;
    shyGuySays_CaptainPose.swapTime = 0;
    obj->trans.x = 0.0f;
    obj->trans.y = 100.0f;
    obj->trans.z = 100.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.8f;
    obj->rot.y = 180.0f;
    shyGuySays_TurnStep = 0;
    shyGuySays_AnswerTime = 30.0f;
    obj->work[0] = 3;
    obj->work[1] = 4;
    obj->work[2] = 5;
    obj->work[3] = 6;
    hmf = HmfModelData[obj->model[0]].hmf;
    shyGuySays_FlagParts[0] = Hu3DObjIndexGet(hmf, "sentyo_r2-hata_r");
    shyGuySays_FlagParts[1] = Hu3DObjIndexGet(hmf, "sentyo_r2-hata_w");
}

// Runs the captain every frame: the turns, the flags, and the shot at everybody who was wrong.
void shyGuySays_CaptainMain(omObjData* obj) {
    u16 vtxA[] = { 9, 10, 16, 19 };
    u16 vtxB[] = { 8, 11, 17, 18 };
    u16 tempos[] = { 136, 140, 144, 148, 152, 156, 160, 164, 168, 172, 176, 180, 184, 187, 187, 187, 187, 187 };
    f64 angle;
    f32 goalRot;
    u16 action;
    u32 turn2;
    u32 turn3;
    u16 i;

    action = 0;

    if (omPauseChk() + omAllPauseF == 0) {
        shyGuySays_FlagAngle += 15 + (shyGuySays_Random(0) & 0xF);
        if (shyGuySays_FlagAngle < 0 || shyGuySays_FlagAngle >= 360) {
            shyGuySays_FlagAngle -= 360;
        }
    }

    angle = shyGuySays_FlagAngle;
    shyGuySays_CaptainFlagWave(obj->model[0], shyGuySays_FlagParts[0], sindf(angle), vtxA, vtxB);

    angle = shyGuySays_FlagAngle;
    shyGuySays_CaptainFlagWave(obj->model[0], shyGuySays_FlagPart2, cosdf(angle), vtxA, vtxB);

    if (omPauseChk() + omAllPauseF != 0) {
        return;
    }

    if (shyGuySays_GameStep == 2) {
        switch (shyGuySays_TurnStep) {
            case 0:
                if (shyGuySays_StepTime <= shyGuySays_TurnWait && shyGuySays_PlayerOutCheck() == 1) {
                    shyGuySays_StepTime = 0;
                    shyGuySays_TurnNum++;
                    action = shyGuySays_Random(2);
                    obj->work[shyGuySays_TurnNum % 4] = action;
                    turn2 = obj->work[2];
                    turn3 = obj->work[3];
                    if (obj->work[0] == obj->work[1] ? (turn2 == 1 ? turn3 == 1 : turn3 == 0)
                                                           : (turn2 == 0 ? turn3 == 1 : turn3 == 0)) {
                        if (action == 0) {
                            obj->work[shyGuySays_TurnNum % 4] = 1;
                            action = 1;
                        } else {
                            obj->work[shyGuySays_TurnNum % 4] = 0;
                            action = 0;
                        }
                    }
                    if (shyGuySays_TurnNum < 3) {
                        shyGuySays_TurnWait -= 2.5;
                    } else {
                        shyGuySays_TurnWait -= 5.0;
                        if (shyGuySays_TurnWait < 27.5) {
                            shyGuySays_TurnWait = 27.5f;
                            if (6.0 < shyGuySays_AnswerTime) {
                                shyGuySays_AnswerTime -= 3.0;
                            }
                        }
                        if (!shyGuySays_Random(4)) {
                            action = 2;
                        }
                    }
                    if (shyGuySays_TurnNum < 16) {
                        HuAudSeqTempoSet(tempos[shyGuySays_TurnNum - 1]);
                    }
                    PlaySound(0x2FC);
                    switch (action) {
                        case 0:
                            action = 1;
                            shyGuySays_TurnStep = 3;
                            break;
                        case 1:
                            action = 2;
                            shyGuySays_TurnStep = 3;
                            break;
                        default:
                            action = 3;
                            shyGuySays_TurnStep = 1;
                            break;
                    }
                    shyGuySays_Answer = action;
                }
                break;
            case 1:
                if (shyGuySays_CaptainMotionCheck(obj) == 1) {
                    shyGuySays_StepTime = 0;
                    shyGuySays_TurnStep = 2;
                }
                break;
            case 2:
                if (shyGuySays_StepTime > 0) {
                    if (obj->work[shyGuySays_TurnNum % 4] == 0) {
                        action = 4;
                        shyGuySays_Answer = 2;
                        obj->work[shyGuySays_TurnNum % 4] = 1;
                    } else {
                        action = 5;
                        shyGuySays_Answer = 1;
                        obj->work[shyGuySays_TurnNum % 4] = 0;
                    }
                    shyGuySays_StepTime = 0;
                    shyGuySays_TurnStep = 3;
                }
                break;
            case 3:
                if (shyGuySays_CaptainMotionCheck(obj) == 1) {
                    shyGuySays_StepTime = 0;
                    shyGuySays_TurnStep = 4;
                }
                break;
            case 4:
                if (shyGuySays_AnswerTime <= shyGuySays_StepTime) {
                    shyGuySays_ComAnswer();
                    shyGuySays_StepTime = 0;
                    shyGuySays_TurnStep = 5;
                }
                break;
            case 5:
                if (shyGuySays_StepTime >= 8) {
                    shyGuySays_PlayerStop();
                    shyGuySays_PlayerRestart();
                    for (i = 0; i < 4; i++) {
                        if (shyGuySays_PlayerAnswerCheck(i, shyGuySays_Answer) == 0) {
                            break;
                        }
                    }
                    shyGuySays_StepTime = 0;
                    shyGuySays_TurnStep = 6;
                } else {
                    shyGuySays_PlayerLateAnswer();
                    action = 6;
                }
                break;
            case 6:
                if (shyGuySays_CaptainMotionCheck(obj) != 0 && shyGuySays_FlagsDownCheck() != 0 && shyGuySays_PlayerMotionCheck() != 0) {
                    shyGuySays_StepTime = 0;
                    shyGuySays_TurnStep = 7;
                }
                break;
            case 7:
                for (i = 0; i < 4; i++) {
                    if (shyGuySays_PlayerAnswerCheck(i, shyGuySays_Answer) != 0) {
                        continue;
                    }
                    if (shyGuySays_CaptainMode == 2) {
                        if (i == 0) {
                            goalRot = 325.0f;
                        } else if (i == 1) {
                            goalRot = 340.0f;
                        } else if (i == 2) {
                            goalRot = 20.0f;
                        } else {
                            goalRot = 45.0f;
                        }
                        if (obj->rot.y == goalRot) {
                            shyGuySays_TurnStep = 9;
                            shyGuySays_StepTime = 0;
                            shyGuySays_HitPlayerNo = i;
                            action = 8;
                        } else {
                            obj->rot.y += shyGuySays_AngleStep(goalRot, obj->rot.y, 20.0f);
                            if (360.0 < obj->rot.y) {
                                obj->rot.y -= 360.0;
                            } else if (obj->rot.y < 0.0) {
                                obj->rot.y += 360.0;
                            }
                            shyGuySays_StepTime = 0;
                        }
                    } else {
                        action = 7;
                        shyGuySays_TurnStep = 8;
                        shyGuySays_StepTime = 0;
                    }
                    i = 5;
                }
                if (i == 4) {
                    if (shyGuySays_CaptainMode == 1) {
                        shyGuySays_StepTime = 0;
                        shyGuySays_TurnStep = 0;
                    } else if (obj->rot.y == 180.0) {
                        if (shyGuySays_AliveNum != 0) {
                            shyGuySays_RankNum = shyGuySays_AliveNum;
                        }
                        shyGuySays_RankSet(shyGuySays_RankNum);
                        if (shyGuySays_IsIsland == 0) {
                            if (shyGuySays_AliveNum < 2) {
                                shyGuySays_GameStep = 3;
                                shyGuySays_GameObj->func_ptr = &shyGuySays_EndMain;
                                HuAudSeqFadeOut(40);
                            }
                        } else {
                            if (shyGuySays_Players[shyGuySays_HumanNo].inGame != 0 && shyGuySays_Players[shyGuySays_HumanNo].answer != 512) {
                                if (shyGuySays_AliveNum < 2) {
                                    shyGuySays_GameStep = 3;
                                    shyGuySays_GameObj->func_ptr = &shyGuySays_IslandEndMain;
                                    HuAudSeqFadeOut(40);
                                }
                            } else {
                                shyGuySays_GameStep = 3;
                                shyGuySays_GameObj->func_ptr = &shyGuySays_IslandEndMain;
                                HuAudSeqFadeOut(40);
                            }
                        }
                        shyGuySays_StepTime = 0;
                        shyGuySays_TurnStep = 8;
                        action = 9;
                    } else {
                        shyGuySays_StepTime = 0;
                        obj->rot.y += shyGuySays_AngleStep(180.0f, obj->rot.y, 20.0f);
                    }
                }
                break;
            case 8:
                if (shyGuySays_CaptainMotionCheck(obj) == 1) {
                    shyGuySays_StepTime = 0;
                    shyGuySays_TurnStep = 7;
                }
                break;
            case 9:
                if (shyGuySays_StepTime != 10) {
                    if (shyGuySays_StepTime >= 15) {
                        shyGuySays_StepTime = 0;
                        shyGuySays_TurnStep = 8;
                        shyGuySays_AliveNum--;
                        shyGuySays_PlayerHit(shyGuySays_HitPlayerNo);
                    }
                }
                break;
        }

        shyGuySays_CaptainPoseMain(obj, action);
        shyGuySays_StepTime++;
    } else {
        shyGuySays_CaptainPoseMain(obj, 0);
    }

    shyGuySays_ModelPosSet(obj->model[3], obj);
    shyGuySays_ModelPosSet(obj->model[4], obj);
    shyGuySays_ModelPosSet(obj->model[5], obj);
    Hu3DModelPosSet(obj->model[6], obj->trans.x, obj->trans.y, obj->trans.z);

    shyGuySays_CaptainAngle++;
    if (shyGuySays_TurnWait > 360.0f) {
        shyGuySays_CaptainAngle -= 360;
    }

    angle = shyGuySays_CaptainAngle;
    obj->trans.y = sindf(angle) * 24.0 + 100.0;
}

// Moves the two flags and the cannon of the captain.
void shyGuySays_CaptainPoseMain(omObjData *obj, u16 action) {
    HmfModel *model;
    HmfModel *model2;
    s16 modelId;
    s16 turnModel;
    s16 cannonModel;

    modelId = obj->model[0];
    turnModel = obj->model[3];
    cannonModel = obj->model[4];
    if (shyGuySays_CaptainPose.mode == 1) {
        model = &HmfModelData[modelId];
        if (shyGuySays_CaptainPose.swapTime != 0) {
            if (--shyGuySays_CaptainPose.swapTime == 0) {
                model->motionAttr = 0;
                model->motionTime = shyGuySays_RedMotion.length;
                model->motionStart = shyGuySays_RedMotion.length;
            }
        } else if (model->motionTime == model->motionStart) {
            switch (action) {
            case 2:
                if (shyGuySays_CaptainPose.flagA & 1) {
                    shyGuySays_CaptainPose.flagA = 2;
                    shyGuySays_MotionStart(modelId, (ShyMotionTime *) shyGuySays_CaptainMotions, 1);
                }
                break;
            case 5:
                if ((shyGuySays_CaptainPose.flagA & 2) && (shyGuySays_CaptainPose.flagB & 2)) {
                    shyGuySays_CaptainPose.swapTime = shyGuySays_RedMotion.length * 0.5;
                    shyGuySays_CaptainPose.flagA = 1;
                    shyGuySays_CaptainPose.flagB = 2;
                    Hu3DMotionShiftSet(modelId, shyGuySays_RedMotion.motion, shyGuySays_RedMotion.length * 0.5, shyGuySays_RedMotion.length * 0.5, 0);
                } else if (shyGuySays_CaptainPose.flagA & 2) {
                    shyGuySays_CaptainPose.flagA = 1;
                    shyGuySays_MotionStart(modelId, (ShyMotionTime *) shyGuySays_CaptainMotions, -1);
                }
                break;
            case 1:
                if (shyGuySays_CaptainPose.flagB & 1) {
                    shyGuySays_CaptainPose.flagB = 2;
                    shyGuySays_MotionStart(modelId, (ShyMotionTime *) &shyGuySays_RedMotion, 1);
                }
                break;
            case 4:
                if ((shyGuySays_CaptainPose.flagA & 2) && (shyGuySays_CaptainPose.flagB & 2)) {
                    shyGuySays_CaptainPose.swapTime = shyGuySays_CaptainMotions[0].length * 0.5;
                    shyGuySays_CaptainPose.flagB = 1;
                    shyGuySays_CaptainPose.flagA = 2;
                    Hu3DMotionShiftSet(modelId, shyGuySays_CaptainMotions[0].motion, shyGuySays_CaptainMotions[0].length * 0.5, shyGuySays_CaptainMotions[0].length * 0.5, 0);
                } else if (shyGuySays_CaptainPose.flagB & 2) {
                    shyGuySays_CaptainPose.flagB = 1;
                    shyGuySays_MotionStart(modelId, (ShyMotionTime *) &shyGuySays_RedMotion, -1);
                }
                break;
            case 3:
                if ((shyGuySays_CaptainPose.flagA & 1) && (shyGuySays_CaptainPose.flagB & 1)) {
                    shyGuySays_CaptainPose.flagA = 2;
                    shyGuySays_CaptainPose.flagB = 2;
                    shyGuySays_MotionStart(modelId, (ShyMotionTime *) &shyGuySays_BothMotion, 1);
                }
                break;
            case 6:
                if ((shyGuySays_CaptainPose.flagA & 2) && (shyGuySays_CaptainPose.flagB & 2)) {
                    shyGuySays_CaptainPose.flagA = 1;
                    shyGuySays_CaptainPose.flagB = 1;
                    shyGuySays_MotionStart(modelId, (ShyMotionTime *) &shyGuySays_BothMotion, -1);
                } else if (shyGuySays_CaptainPose.flagA & 2) {
                    shyGuySays_CaptainPose.flagA = 1;
                    shyGuySays_MotionStart(modelId, (ShyMotionTime *) shyGuySays_CaptainMotions, -1);
                } else if (shyGuySays_CaptainPose.flagB & 2) {
                    shyGuySays_CaptainPose.flagB = 1;
                    shyGuySays_MotionStart(modelId, (ShyMotionTime *) &shyGuySays_RedMotion, -1);
                }
                break;
            case 7:
                if ((shyGuySays_CaptainPose.flagA & 1) && (shyGuySays_CaptainPose.flagB & 1)) {
                    shyGuySays_CaptainPose.mode = 2;
                    Hu3DModelAttrChange(modelId, 4, 4);
                    Hu3DModelAttrChange(cannonModel, 4, 0);
                    shyGuySays_MotionStart(cannonModel, (ShyMotionTime *) &shyGuySays_CannonMotion, 1);
                    PlaySound(0x2FD);
                }
                break;
            }
        }
    } else {
        model = &HmfModelData[turnModel];
        model2 = &HmfModelData[cannonModel];
        if (shyGuySays_CaptainPose.swapTime != 0) {
            if (--shyGuySays_CaptainPose.swapTime == 0) {
                shyGuySays_CaptainPose.mode = 1;
                Hu3DModelAttrChange(modelId, 4, 0);
                Hu3DModelAttrChange(cannonModel, 4, 4);
            }
        } else if (model->motionTime == model->motionStart && model2->motionTime == model2->motionStart) {
            switch (action) {
            case 8:
                Hu3DModelAttrChange(turnModel, 4, 0);
                Hu3DModelAttrChange(cannonModel, 4, 4);
                shyGuySays_MotionStart(turnModel, (ShyMotionTime *) &shyGuySays_ShotMotion, 1);
                HmfModelData[turnModel].motionSpeed = 2.0f;
                break;
            case 9:
                Hu3DModelAttrChange(turnModel, 4, 4);
                Hu3DModelAttrChange(cannonModel, 4, 0);
                shyGuySays_MotionStart(cannonModel, (ShyMotionTime *) &shyGuySays_CannonMotion, -1);
                shyGuySays_CaptainPose.swapTime = shyGuySays_CannonMotion.length * 0.5;
                break;
            }
        }
    }
}

// Have the models of the captain finished their motions?
s16 shyGuySays_CaptainMotionCheck(omObjData *obj) {
    s16 *models;
    HmfModel *cannon;
    HmfModel *turn;
    HmfModel *model2;

    models = obj->model;
    model2 = &HmfModelData[*models];
    turn = &HmfModelData[models[3]];
    cannon = &HmfModelData[models[4]];
    if ((shyGuySays_CaptainPose.swapTime == 0) && (model2->motionTime == model2->motionStart) && (turn->motionTime == turn->motionStart) && (cannon->motionTime == cannon->motionStart)) {
        return 1;
    }
    return 0;
}

// Returns the frame of the motion of the flags.
f32 shyGuySays_CaptainFrameGet(void) {
    HmfModel *model = &HmfModelData[shyGuySays_CaptainObj->model[0]];

    return model->motionTime;
}

// Returns the flags that the captain has raised. 1: white (A), 2: red (B), 3: both.
s16 shyGuySays_CaptainFlagGet(void) {
    if (shyGuySays_CaptainPose.flagA == SHY_FLAG_UP && shyGuySays_CaptainPose.flagB == SHY_FLAG_DOWN) {
        return 1;
    }
    if (shyGuySays_CaptainPose.flagA == SHY_FLAG_DOWN && shyGuySays_CaptainPose.flagB == SHY_FLAG_UP) {
        return 2;
    }
    if (shyGuySays_CaptainPose.flagA == SHY_FLAG_UP && shyGuySays_CaptainPose.flagB == SHY_FLAG_UP) {
        return 3;
    }
    return 0;
}

// Lets a flag of the captain wave.
void shyGuySays_CaptainFlagWave(s16 modelId, s16 partNo, f32 wave, u16* vtxA, u16* vtxB) {
    HmfData* hmf;
    HmfVtx* dstStart;
    HmfVtx* dst;
    HmfVtx* src;
    s16 points[10][4];
    s16 num;
    s16 pointNum;
    s16 i;
    s16 j;

    hmf = HmfModelData[modelId].hmf;
    pointNum = 0;
    src = &hmf->vtx[hmf->objs[partNo].vtxStart];
    dst = &hmf->vtxBuf[Hu3DBufNo][hmf->objs[partNo].vtxStart];

    num = hmf->objs[partNo].vtxNum;
    for (i = 0; i < num; src++, dst++, i++) {
        if (i == *vtxA) {
            dst->y = src->y + wave * 20.0f * 0.2;
            dst->z = src->z - wave * 20.0f * 1.2;
            points[pointNum][0] = src->x;
            points[pointNum][1] = src->y;
            points[pointNum][2] = src->z;
            points[pointNum][3] = i;
            vtxA++;
            pointNum++;
        } else if (i == *vtxB) {
            dst->y = src->y - wave * 20.0f * 0.2;
            dst->z = src->z + wave * 20.0f * 1.2;
            points[pointNum][0] = src->x;
            points[pointNum][1] = src->y;
            points[pointNum][2] = src->z;
            points[pointNum][3] = i;
            vtxB++;
            pointNum++;
        } else {
            dst->y = src->y;
        }
    }

    for (j = 0; j < pointNum; j++) {
        src = &hmf->vtx[hmf->objs[partNo].vtxStart];
        dst = &hmf->vtxBuf[Hu3DBufNo][hmf->objs[partNo].vtxStart];
        dstStart = dst;

        for (i = 0; i < num; src++, dst++, i++) {
            if (points[j][0] == src->x && points[j][1] == src->y && points[j][2] == src->z) {
                dst->x = dstStart[points[j][3]].x;
                dst->y = dstStart[points[j][3]].y;
                dst->z = dstStart[points[j][3]].z;
            }
        }
    }
}
