// Motions of the models: loading, playing, blending. Also the free camera and an editor for the lights, both for debugging. Mario Party 2: 30560.c.

#include "common.h"
#include "engine/mallocblock.h"
#include "game/hmfman.h"
#include "game/hmf.h"

s16 HmfRecordIndexFind(HmfData*, s16);
u8* HmfChunkFind(s32, u8*, u8*);
u8* HmfChunkNext(u8*);
s16 Hu3DMotionLoad(HmfData*, u8*, s16);
s32 Hu3DMotionChunkRead(Hu3DMotionInfo*, HmfData*);
s32 Hu3DMotionTrackRead(Hu3DMotionInfo*, s16, u8*);
s32 Hu3DMotionColorRead(HmfData*, s16, u8*);
s32 Hu3DMotionFileRead(Hu3DMotionInfo*, Hu3DMotionFile*);

extern u16 Hu3DMotionTimeNum;
extern u16 Hu3DMotionValueNum;
extern Hu3DMotionInfo* Hu3DMotionData;
extern s16 Hu3DMotionMemTag;

f32 Hu3DCurveLinear(Hu3DMotionInfo *keys, HmfMotionCurve *track, f32 time);

f32 Hu3DMotionTimeNext(Hu3DMotionInfo *motion, s16 flags, f32 cur, f32 start, f32 speed);
extern s16 Hu3DMotSpeedScale;

void Hu3DMotionInit(void);

void Hu3DMotionAllKill(void);

void Hu3DMotionTimeForward(HmfData *hmf, f32 speed);

void Hu3DMotionTimeBack(HmfData *hmf, f32 speed);

void Hu3DMotionTimeEnd(HmfData *hmf);

extern HmfGridCone omOutViewDataSingle;

s32 Hu3DMotionColorExec(HmfData *hmf);

void Hu3DMotionColorNext(HmfData *hmf, f32 speed);

#include "common.h"
#include "game/mgobj.h"
#include "34D80.h"


void MgModelVtxBufCopy(s16 model);

void Hu3DShadowConform(s16 modelId, Vec *normal);

f32 Hu3DCurveBezier(Hu3DMotionInfo *keys, HmfMotionCurve *track, f32 time);

#define NODE_SET 0x80 // written by the motion

#define NODE_BLEND 0x40 // blended with a second motion; bits 0 to 2 say which axes

// Mario Party 2: Hu3DMotionInit

s16 HuDbgWinCreate(s16 prio);
void *HuDbgWinSet(s16 winNo, s16 x, s16 y, s16 width, s32 height, s32 func);
void sLightDbgMain(void);
void HuDbgWinKill(s16 winNo);
void HuDbgPrintf(const char *, ...);
void sLightDbgDirMain(void);
s16 HuDbgWinCursorMove(void);
void HmfLightStatSet(s16 lightNo, s32 clearBits, s32 setBits);
f32 HuTriHeightGet(f32 x, f32 z, HuTriS16 *table, u16 triNo);

s16 Hu3DMotionLoopF = 0;
s32 D_800C4194[3] = { 0, 0, 0 }; // Unused in the game.
s16 lightDbgLightNo = 1;
s16 lightDbgDirWinNo = 0;
s16 lightDbgWinNo = 0;

// Reset the motion table.
void Hu3DMotionInit(void) {
    s16 i;

    Hu3DMotionData = HuMemAlloc(HU3D_MOTION_MAX * sizeof(Hu3DMotionInfo));
    for (i = 0; i < HU3D_MOTION_MAX; i++) {
        Hu3DMotionData[i].length = -1;
    }
}

// Load a motion into a free entry. Returns its id or -1.
s16 Hu3DMotionEntry(u8* data, HmfData* hmf) {
    s16 i;

    for (i = 0; i < 128; i++) {
        if (Hu3DMotionData[i].length == -1) {
            break;
        }
    }

    if (i == 128) {
        return -1;
    }

    if (Hu3DMotionLoad(hmf, data, i) != 0) {
        if (hmf == NULL) {
            return i;
        }
        hmf->motionTime = 0;
        return i;
    }

    return -1;
}

// Load a motion file. Returns its id.
s32 Hu3DMotionFileEntry(void *data) {
    return Hu3DMotionEntry(data, NULL);
}

// Fill a motion entry, from a model's own data or from a prepared motion file.
s16 Hu3DMotionLoad(HmfData* hmfAddr, u8* data, s16 slot) {
    Hu3DMotionFile* buf;
    s32 size;
    s32* words;

    words = (s32*) data;

    Hu3DMotionMemTag = slot + 10356;
    Hu3DMotionData[slot].trackNum = 0;

    if (hmfAddr != NULL) {
        return Hu3DMotionChunkRead(&Hu3DMotionData[slot], hmfAddr) != 0;
    }

    size = words[1] + 4;
    buf = HuMemAllocTag(size, Hu3DMotionMemTag);

    HuMemCopy(data, buf, size);
    Hu3DMotionFileRead(&Hu3DMotionData[slot], buf);

    return 1;
}

// Free a motion.
void Hu3DMotionKill(s16 motion) {
    HuMemFreeAllWithTag((motion + 0x2874));
    Hu3DMotionData[motion].length = -1;
}

// Free all motions.
void Hu3DMotionAllKill(void) {
    s16 i;

    for (i = 0; i < HU3D_MOTION_MAX; i++) {
        if (Hu3DMotionData[i].length != -1) {
            HuMemFreeAllWithTag(HU3D_MOTION_TAG(i));
            Hu3DMotionData[i].length = -1;
        }
    }
}

// Read the motion chunks ("MTN1") of model data into a motion entry.
s32 Hu3DMotionChunkRead(Hu3DMotionInfo* motion, HmfData* hmf) {
    HmfColorAnim* entry;
    HmfMotionCurve* tracks;
    s16 chunkNo;
    s16 id;
    s16 nchunks;
    s16 maxLen;
    s16 total;
    s16 k;
    s16 nAnim;
    s16 type;
    s16 n;
    s32* buf2;
    s16* buf1;
    u8* chunk;
    u8* p;
    s16 i;

    chunk = hmf->chunks;
    total = 0;
    nchunks = 0;

    while (TRUE) {
        chunk = HmfChunkFind(0x4D544E31, chunk, hmf->fileEnd);
        if (chunk == NULL) {
            break;
        }

        total += chunk[10];
        nchunks++;

        chunk = HmfChunkNext(chunk + 4);
    }

    if (total == 0) {
        return 0;
    }

    motion->tracks = HuMemAllocTag(total * sizeof(HmfMotionCurve*), Hu3DMotionMemTag);
    motion->trackTypes = HuMemAllocTag(total * sizeof(u8), Hu3DMotionMemTag);
    buf1 = motion->times = HuMemAllocTag(4096 * sizeof(s16), Hu3DMotionMemTag);
    buf2 = motion->values = HuMemAllocTag(4096 * sizeof(s32), Hu3DMotionMemTag);

    Hu3DMotionValueNum = 0;
    Hu3DMotionTimeNum = 0;
    maxLen = 0;

    chunk = hmf->chunks;
    for (nAnim = k = chunkNo = 0; chunkNo < nchunks; chunkNo++) {
        p = chunk = HmfChunkFind(0x4D544E31, chunk, hmf->fileEnd);
        id = HmfRecordIndexFind(hmf, (p[8] << 8) + p[9]);

        n = p[10];
        if (n != 0) {
            if ((p[11] << 8) + p[12] > maxLen) {
                maxLen = (p[11] << 8) + p[12];
            }

            p += 13;
            tracks = HuMemAllocTag(n * sizeof(HmfMotionCurve), Hu3DMotionMemTag);

            for (i = 0; i < n; i++) {
                type = p[2];

                motion->trackTypes[k] = type;
                motion->tracks[k] = &tracks[i];

                switch (type) {
                    case 78:
                        if (Hu3DMotionTrackRead(motion, k, p + 2) != 0) {
                            k++;
                        }
                        break;
                    case 13:
                        if (Hu3DMotionTrackRead(motion, k, p + 2) != 0) {
                            motion->tracks[k]->target = id;
                            if (id == -1) {
                                motion->trackTypes[k] = 78;
                            }
                            k++;
                        }
                        break;
                    case 8:
                        if (nAnim == 0) {
                            hmf->colorMotion = HuMemAllocTag(sizeof(HmfColorMotion), hmf->memTag + 1);
                        }
                        if (Hu3DMotionColorRead(hmf, nAnim, p + 4) != 0) {
                            nAnim++;
                        }
                        break;
                }

                p += (p[0] << 8) + p[1] + 2;
            }

            chunk = HmfChunkNext(chunk + 4);
        }
    }

    if (nAnim != 0) {
        hmf->colorMotion->count = nAnim;
        hmf->colorMotion->time = 0;

        for (chunkNo = i = 0; i < nAnim; i++) {
            entry = &hmf->colorMotion->entries[i];
            if (entry->length > chunkNo) {
                chunkNo = entry->length;
            }
        }

        hmf->colorMotion->length = chunkNo;
        hmf->colorMotion->attr = 0;
    }

    motion->times = HuMemAllocTag(Hu3DMotionTimeNum * sizeof(s16), Hu3DMotionMemTag);
    HuMemCopy(buf1, motion->times, Hu3DMotionTimeNum * sizeof(s16));
    HuMemFree(buf1);

    motion->values = HuMemAllocTag(Hu3DMotionValueNum * sizeof(s32), Hu3DMotionMemTag);
    HuMemCopy(buf2, motion->values, Hu3DMotionValueNum * sizeof(s32));
    HuMemFree(buf2);

    motion->length = maxLen;
    motion->trackNum = k;

    return 1;
}

// Read one curve, linear or with tangents.
s32 Hu3DMotionTrackRead(Hu3DMotionInfo *anim, s16 idx, u8 *data) {
    HmfMotionCurve *track;
    u16 temp; // holds the chunk type first, then the key time index
    s16 i;
    f32 scale;
    f32 *val;
    union {
        s32 i;
        f32 f;
    } u;

    track = anim->tracks[idx];
    temp = *data++;
    track->type = data[0];
    scale = 1.0f;
    track->flags = (data[1] << 8) + data[2];
    track->unk06 = (data[3] << 8) + data[4];
    track->axis = data[5];
    if ((s16)temp == HMF_TRACK_SKELETON) {
        track->target = data[6];
        data++;
    }
    track->interp = data[6];
    data += 7;
    if (track->interp == HMF_INTERP_LINEAR) {
        track->attr = data[0];
        track->count = data[1];
        data += 2;
        track->timeIdx = Hu3DMotionTimeNum;
        track->valueIdx = Hu3DMotionValueNum;
        for (i = 0; i < track->count; i++) {
            temp = Hu3DMotionTimeNum++;
            anim->times[temp] = (data[0] << 8) + data[1];
            u.i = (data[2] << 24) + (data[3] << 16) + (data[4] << 8) + data[5];
            anim->values[Hu3DMotionValueNum++] = scale * u.f;
            data += 6;
        }
    } else if (track->interp == HMF_INTERP_BEZIER) {
        data++;
        track->count = data[0];
        data++;
        track->timeIdx = Hu3DMotionTimeNum;
        track->valueIdx = Hu3DMotionValueNum;
        val = &anim->values[Hu3DMotionValueNum];
        for (i = 0; i < track->count; i++) {
            temp = Hu3DMotionTimeNum++;
            anim->times[temp] = (data[0] << 8) + data[1];
            ((u8 *)val)[0] = data[2];
            ((u8 *)val)[1] = data[3];
            ((u8 *)val)[2] = data[4];
            ((u8 *)val)[3] = data[5];
            ((u8 *)val)[4] = data[6];
            ((u8 *)val)[5] = data[7];
            ((u8 *)val)[6] = data[8];
            ((u8 *)val)[7] = data[9];
            ((u8 *)val)[8] = data[10];
            ((u8 *)val)[9] = data[11];
            ((u8 *)val)[10] = data[12];
            ((u8 *)val)[11] = data[13];
            val[0] = scale * val[0];
            val += 3;
            Hu3DMotionValueNum += 3;
            data += 14;
        }
    }
    return 1;
}

// Read one material color animation.
s32 Hu3DMotionColorRead(HmfData* hmf, s16 idx, u8* data) {
    HmfColorAnim* ent;
    s16 count;
    s16 total;
    s16 i;

    ent = &hmf->colorMotion->entries[idx];

    ent->unk_04 = (data[0] << 8) + data[1];
    ent->materialNo = (data[2] << 8) + data[3];

    hmf->materials[ent->materialNo].attr |= 5;

    count = ent->keyNum = (data[6] << 8) + data[7];
    ent->times = HuMemAllocTag(count * sizeof(u16), hmf->memTag + 1);
    ent->colors = HuMemAllocTag(count * sizeof(s32), hmf->memTag + 1);

    data += 8;

    for (total = i = 0; i < count; i++) {
        ent->colors[i][0] = data[0];
        ent->colors[i][1] = data[1];
        ent->colors[i][2] = data[2];
        ent->colors[i][3] = data[3];

        ent->times[i] = (data[4] << 8) + data[5];
        total += ent->times[i];

        data += 6;
    }

    ent->times[i - 1]++;
    ent->length = total + 1;

    return 1;
}

// Set up a motion entry that points into a prepared motion file.
s32 Hu3DMotionFileRead(Hu3DMotionInfo* motion, Hu3DMotionFile* file) {
    s32* ofs;
    s16 count;
    s16 i;

    count = motion->trackNum = file->trackNum;
    motion->length = file->length;
    motion->trackTypes = (void*) file + file->trackTypesOfs;
    motion->times = (void*) file + file->timesOfs;
    motion->values = (void*) file + file->valuesOfs;
    motion->tracks = HuMemAllocTag(count * sizeof(HmfMotionCurve*), Hu3DMotionMemTag);

    ofs = file->trackOfs;
    for (i = 0; i < count; i++) {
        motion->tracks[i] = (void*) file + *ofs;
        ofs++;
    }

    return 1;
}

// Apply a motion at a time to the model. With reset, moved values go back to rest first.
void Hu3DMotionExec(HmfData *hmf, f32 time, Hu3DMotionInfo *anim, s32 reset) {
    HmfMotionCurve *track;
    HmfHierNode *obj;
    HmfHierNode *target;
    HmfNodeData *node;
    f32 *dst;
    s16 i;
    s16 idx;
    s32 v;

    // First puts back what the last motion changed.
    if (reset) {
        if (hmf->nodes == (HmfNodeData *)-1) {
            obj = hmf->hier;
            idx = hmf->hierNum;
            for (i = 0; i < idx; i++, obj++) {
                if (obj->posDirty) {
                    obj->pos = obj->basePos;
                }
                if (obj->rotDirty) {
                    obj->rot = obj->baseRot;
                }
                obj->posDirty = 0;
                obj->rotDirty = 0;
            }
        } else {
            for (i = 0; i < hmf->nodeNum; i++) {
                node = &hmf->nodes[i];
                if (node->posDirty) {
                    node->pos = node->basePos;
                }
                if (node->rotDirty) {
                    node->rot = node->baseRot;
                }
                if (node->scaleDirty) {
                    node->scale = node->baseScale;
                }
                node->posDirty = node->rotDirty = node->scaleDirty = 0;
            }
        }
    }
    if (anim != (Hu3DMotionInfo *)-1) {
        for (i = 0; i < anim->trackNum; i++) {
            track = anim->tracks[i];
            // 0x7FFF is the root.
            v = track->target & 0x7FFF;
            idx = (v != 0x7FFF) ? v : 0;
            if (!(time < anim->times[track->timeIdx])) {
                switch (anim->trackTypes[i]) {
                    case HMF_TRACK_SKELETON:
                        switch (track->type) {
                            case HMF_CHANNEL_ROT:
                                target = &hmf->hier[idx];
                                dst = &target->rot.x;
                                if (track->axis != HMF_AXIS_X) {
                                    if (track->axis == HMF_AXIS_Y) {
                                        dst = &target->rot.y;
                                    } else {
                                        dst += 2;
                                    }
                                }
                                if (track->interp == HMF_INTERP_LINEAR) {
                                    *dst = Hu3DCurveLinear(anim, track, time);
                                } else {
                                    *dst = Hu3DCurveBezier(anim, track, time);
                                }
                                hmf->hier[idx].rotDirty = NODE_SET;
                                break;
                            case HMF_CHANNEL_SKL_POS:
                                target = &hmf->hier[idx];
                                dst = &target->pos.x;
                                if (track->axis != HMF_AXIS_X) {
                                    if (track->axis == HMF_AXIS_Y) {
                                        dst = &target->pos.y;
                                    } else {
                                        dst += 2;
                                    }
                                }
                                if (track->interp == HMF_INTERP_LINEAR) {
                                    *dst = Hu3DCurveLinear(anim, track, time);
                                } else {
                                    *dst = Hu3DCurveBezier(anim, track, time);
                                }
                                hmf->hier[idx].posDirty = NODE_SET;
                                break;
                            case HMF_CHANNEL_POS:
                                dst = &hmf->hier[idx].pos.x;
                                if (track->axis != HMF_AXIS_X) {
                                    if (track->axis == HMF_AXIS_Y) {
                                        dst += 1;
                                    } else {
                                        dst += 2;
                                    }
                                }
                                if (track->interp == HMF_INTERP_LINEAR) {
                                    *dst = Hu3DCurveLinear(anim, track, time);
                                } else {
                                    *dst = Hu3DCurveBezier(anim, track, time);
                                }
                                hmf->hier[idx].posDirty = NODE_SET;
                                break;
                        }
                        break;
                    case HMF_TRACK_GROUP:
                        node = &hmf->nodes[idx];
                        switch (track->type) {
                            case HMF_CHANNEL_POS:
                                dst = &node->pos.x;
                                if (track->axis == HMF_AXIS_Y) {
                                    dst = &node->pos.y;
                                } else if (track->axis == HMF_AXIS_Z) {
                                    dst += 2;
                                }
                                if (track->interp == HMF_INTERP_LINEAR) {
                                    *dst = Hu3DCurveLinear(anim, track, time);
                                } else {
                                    *dst = Hu3DCurveBezier(anim, track, time);
                                }
                                node->posDirty = NODE_SET;
                                break;
                            case HMF_CHANNEL_ROT:
                                dst = &node->rot.x;
                                if (track->axis == HMF_AXIS_Y) {
                                    dst = &node->rot.y;
                                } else if (track->axis == HMF_AXIS_Z) {
                                    dst += 2;
                                }
                                if (track->interp == HMF_INTERP_LINEAR) {
                                    *dst = Hu3DCurveLinear(anim, track, time);
                                } else {
                                    *dst = Hu3DCurveBezier(anim, track, time);
                                }
                                node->rotDirty = NODE_SET;
                                break;
                            case HMF_CHANNEL_SCALE:
                                dst = &node->scale.x;
                                if (track->axis == HMF_AXIS_Y) {
                                    dst = &node->scale.y;
                                } else if (track->axis == HMF_AXIS_Z) {
                                    dst += 2;
                                }
                                if (track->interp == HMF_INTERP_LINEAR) {
                                    *dst = Hu3DCurveLinear(anim, track, time);
                                } else {
                                    *dst = Hu3DCurveBezier(anim, track, time);
                                }
                                node->scaleDirty = NODE_SET;
                                break;
                        }
                        break;
                }
            }
        }
    }
}

// Value of a linear curve at a time.
f32 Hu3DCurveLinear(Hu3DMotionInfo *keys, HmfMotionCurve *track, f32 time) {
    f32 *values = &keys->values[track->valueIdx];
    s16 *times;
    s16 i;
    s16 j;
    s16 dt;

    if (time == 0.0f || track->count == 1) {
        return values[0];
    }
    times = &keys->times[track->timeIdx];
    for (i = 0; i < track->count; i++) {
        if (time < times[i]) {
            break;
        }
    }
    if (i == track->count) {
        return values[track->count - 1];
    }
    j = i - 1;
    dt = times[i] - times[j];
    return (values[i] - values[j]) / dt * (time - times[j]) + values[j];
}

// Value of a curve with tangents at a time.
f32 Hu3DCurveBezier(Hu3DMotionInfo *keys, HmfMotionCurve *track, f32 time) {
    f32 *values = &keys->values[track->valueIdx];
    f32 *prev;
    f32 *next;
    s16 *times;
    s16 *cur;
    s16 nextTime;
    s16 count;
    s16 i;
    f32 t;
    f32 s;
    f32 out;
    f32 in;
    f32 result;
    f32 a;

    if (time == 0.0f || track->count == 1) {
        return values[0];
    }
    times = &keys->times[track->timeIdx];
    count = track->count;
    cur = times;
    for (i = 0; i < count; i++) {
        if (time < *cur++) {
            break;
        }
    }
    if (i != count) {
        next = &values[i * 3];
        nextTime = times[i];
        i--;
        prev = &values[i * 3];
        out = (time - times[i]) * prev[2] + prev[0];
        in = -(nextTime - time) * next[1] + next[0];
        t = (time - times[i]) / (nextTime - times[i]);
        s = 1.0f - t;
        a = s * s * (s * prev[0] + t * 3.0f * out);
        result = a + t * t * (s * 3.0f * in + t * next[0]);
    } else {
        result = values[track->count * 3 - 3];
    }
    return result;
}

// Value of a Bezier curve with four points. t: 0 to 1.
f32 sHu3DBezierCalc(f32 t, f32 a, f32 b, f32 c, f32 d) {
    f32 inv = 1.0f - t;
    f32 inv2 = inv * inv;
    f32 t2 = t * t;

    return inv2 * (inv * a + t * 3.0f * b) + t2 * (inv * 3.0f * c + t * d);
}

// Blend a second motion into the current pose: 0 keeps the pose, 1 takes the new motion.
void Hu3DMotionBlendExec(HmfData *hmf, f32 time, f32 t) {
    Hu3DMotionInfo *keys = (Hu3DMotionInfo *)hmf->nextMotion;
    HmfMotionCurve *track;
    HmfHierNode *obj;
    HmfNodeData *node;
    f32 *dst;
    f32 inv;
    f32 val;
    s16 i;
    s16 idx;
    s32 c;
    u8 flags;
    s32 v;

    inv = 1.0f - t;
    for (i = 0; i < keys->trackNum; i++) {
        track = keys->tracks[i];
        v = track->target & 0x7FFF;
        if (v == 0x7FFF) {
            v = 0;
        }
        idx = v;
        if (!(time < keys->times[track->timeIdx])) {
            c = (track->axis != HMF_AXIS_X) ? ((track->axis == HMF_AXIS_Y) ? 1 : 2) : 0;
            switch (keys->trackTypes[i]) {
                case HMF_TRACK_SKELETON:
                    switch (track->type) {
                        case HMF_CHANNEL_ROT:
                            dst = &hmf->hier[idx].rot.x + c;
                            if (track->interp == HMF_INTERP_LINEAR) {
                                val = Hu3DCurveLinear(keys, track, time);
                            } else {
                                val = Hu3DCurveBezier(keys, track, time);
                            }
                            // Keep both angles within half a turn, so that the blend goes the short way.
                            if (val < -180.0f) {
                                val += 360.0f;
                            }
                            if (*dst < -180.0f) {
                                *dst += 360.0f;
                            }
                            if (val > 180.0f) {
                                val -= 360.0f;
                            }
                            if (*dst > 180.0f) {
                                *dst -= 360.0f;
                            }
                            *dst = inv * *dst + val * t;
                            hmf->hier[idx].rotDirty |= (1 << c) | NODE_BLEND;
                            break;
                        case HMF_CHANNEL_SKL_POS:
                            dst = &hmf->hier[idx].pos.x + c;
                            if (track->interp == HMF_INTERP_LINEAR) {
                                val = Hu3DCurveLinear(keys, track, time);
                            } else {
                                val = Hu3DCurveBezier(keys, track, time);
                            }
                            *dst = inv * *dst + val * t;
                            hmf->hier[idx].posDirty |= (1 << c) | NODE_BLEND;
                            break;
                    }
                    break;
                case HMF_TRACK_GROUP:
                    switch (track->type) {
                        case HMF_CHANNEL_POS:
                            dst = &hmf->nodes[idx].pos.x + c;
                            if (track->interp == HMF_INTERP_LINEAR) {
                                val = Hu3DCurveLinear(keys, track, time);
                            } else {
                                val = Hu3DCurveBezier(keys, track, time);
                            }
                            *dst = inv * *dst + val * t;
                            hmf->nodes[idx].posDirty |= (1 << c) | NODE_BLEND;
                            break;
                        case HMF_CHANNEL_ROT:
                            dst = &hmf->nodes[idx].rot.x + c;
                            if (track->interp == HMF_INTERP_LINEAR) {
                                val = Hu3DCurveLinear(keys, track, time);
                            } else {
                                val = Hu3DCurveBezier(keys, track, time);
                            }
                            if (val < 0.0f) {
                                val += 360.0f;
                            }
                            if (*dst < 0.0f) {
                                *dst += 360.0f;
                            }
                            // The short way round between the two angles.
                            if (val < 180.0f) {
                                if (val + 180.0f < *dst) {
                                    *dst -= 360.0f;
                                }
                            } else if (*dst < val - 180.0f) {
                                val -= 360.0f;
                            }
                            *dst = inv * *dst + val * t;
                            hmf->nodes[idx].rotDirty |= (1 << c) | NODE_BLEND;
                            break;
                        case HMF_CHANNEL_SCALE:
                            dst = &hmf->nodes[idx].scale.x + c;
                            if (track->interp == HMF_INTERP_LINEAR) {
                                val = Hu3DCurveLinear(keys, track, time);
                            } else {
                                val = Hu3DCurveBezier(keys, track, time);
                            }
                            *dst = inv * *dst + val * t;
                            hmf->nodes[idx].scaleDirty |= (1 << c) | NODE_BLEND;
                            break;
                    }
                    break;
            }
        }
    }
    if (hmf->nodes == (HmfNodeData *)-1) {
        obj = hmf->hier;
        idx = hmf->hierNum;
        idx = hmf->hierNum;
        for (i = 0; i < idx; i++, obj++) {
            if (obj->posDirty) {
                flags = obj->posDirty;
                dst = &obj->pos.x;
                if (!(flags & NODE_BLEND)) {
                    obj->pos.x = inv * obj->pos.x + t * obj->basePos.x;
                    obj->pos.y = inv * obj->pos.y + t * obj->basePos.y;
                    obj->pos.z = inv * obj->pos.z + t * obj->basePos.z;
                } else {
                    if (!(flags & 1)) {
                        dst[0] = inv * dst[0] + t * obj->basePos.x;
                    }
                    if (!(flags & 2)) {
                        dst[1] = inv * dst[1] + t * obj->basePos.y;
                    }
                    if (!(flags & 4)) {
                        dst[2] = inv * dst[2] + t * obj->basePos.z;
                    }
                }
            }
            if (obj->rotDirty) {
                flags = obj->rotDirty;
                dst = &obj->rot.x;
                if (!(flags & NODE_BLEND)) {
                    obj->rot.x = inv * obj->rot.x + t * obj->baseRot.x;
                    obj->rot.y = inv * obj->rot.y + t * obj->baseRot.y;
                    obj->rot.z = inv * obj->rot.z + t * obj->baseRot.z;
                } else {
                    if (!(flags & 1)) {
                        dst[0] = inv * dst[0] + t * obj->baseRot.x;
                    }
                    if (!(flags & 2)) {
                        dst[1] = inv * dst[1] + t * obj->baseRot.y;
                    }
                    if (!(flags & 4)) {
                        dst[2] = inv * dst[2] + t * obj->baseRot.z;
                    }
                }
            }
        }
    } else {
        for (i = 0; i < hmf->nodeNum; i++) {
            node = &hmf->nodes[i];
            if (node->posDirty) {
                flags = node->posDirty;
                dst = &node->pos.x;
                if (!(flags & NODE_BLEND)) {
                    node->pos.x = inv * node->pos.x + t * node->basePos.x;
                    node->pos.y = inv * node->pos.y + t * node->basePos.y;
                    node->pos.z = inv * node->pos.z + t * node->basePos.z;
                } else {
                    if (!(flags & 1)) {
                        dst[0] = inv * dst[0] + t * node->basePos.x;
                    }
                    if (!(flags & 2)) {
                        dst[1] = inv * dst[1] + t * node->basePos.y;
                    }
                    if (!(flags & 4)) {
                        dst[2] = inv * dst[2] + t * node->basePos.z;
                    }
                }
            }
            if (node->rotDirty) {
                flags = node->rotDirty;
                dst = &node->rot.x;
                if (!(flags & NODE_BLEND)) {
                    node->rot.x = inv * node->rot.x + t * node->baseRot.x;
                    node->rot.y = inv * node->rot.y + t * node->baseRot.y;
                    node->rot.z = inv * node->rot.z + t * node->baseRot.z;
                } else {
                    if (!(flags & 1)) {
                        dst[0] = inv * dst[0] + t * node->baseRot.x;
                    }
                    if (!(flags & 2)) {
                        dst[1] = inv * dst[1] + t * node->baseRot.y;
                    }
                    if (!(flags & 4)) {
                        dst[2] = inv * dst[2] + t * node->baseRot.z;
                    }
                }
            }
            if (node->scaleDirty) {
                flags = node->scaleDirty;
                dst = &node->scale.x;
                if (!(flags & NODE_BLEND)) {
                    node->scale.x = inv * node->scale.x + t * node->baseScale.x;
                    node->scale.y = inv * node->scale.y + t * node->baseScale.y;
                    node->scale.z = inv * node->scale.z + t * node->baseScale.z;
                } else {
                    if (!(flags & 1)) {
                        dst[0] = inv * dst[0] + t * node->baseScale.x;
                    }
                    if (!(flags & 2)) {
                        dst[1] = inv * dst[1] + t * node->baseScale.y;
                    }
                    if (!(flags & 4)) {
                        dst[2] = inv * dst[2] + t * node->baseScale.z;
                    }
                }
            }
        }
    }
}

// Set material colors from the color animation.
s32 Hu3DMotionColorExec(HmfData *hmf) {
    HmfColorAnim *ent;
    s16 i;
    s16 j;
    s16 k;
    s16 frame;
    s16 sum;
    s16 t;
    f32 value;

    for (i = 0; i < hmf->colorMotion->count; i++) {
        ent = &hmf->colorMotion->entries[i];
        frame = hmf->colorMotion->time;
        sum = 0;
        for (j = 0; j < ent->keyNum; j++) {
            sum += ent->times[j];
            if (!(sum < frame)) {
                break;
            }
        }
        if (j < ent->keyNum - 1) {
            sum -= ent->times[j];
            t = frame - sum;
            value = ent->colors[j + 1][0] - ent->colors[j][0];
            hmf->materials[ent->materialNo].ambCol.r = ent->colors[j][0] + value / (s16)ent->times[j] * t;
            value = ent->colors[j + 1][1] - ent->colors[j][1];
            hmf->materials[ent->materialNo].ambCol.g = ent->colors[j][1] + value / (s16)ent->times[j] * t;
            value = ent->colors[j + 1][2] - ent->colors[j][2];
            hmf->materials[ent->materialNo].ambCol.b = ent->colors[j][2] + value / (s16)ent->times[j] * t;
            value = ent->colors[j + 1][3] - ent->colors[j][3];
            value = ent->colors[j][3] + value / (s16)ent->times[j] * t;
        } else {
            hmf->materials[ent->materialNo].ambCol.r = ent->colors[j][0];
            hmf->materials[ent->materialNo].ambCol.g = ent->colors[j][1];
            hmf->materials[ent->materialNo].ambCol.b = ent->colors[j][2];
            value = ent->colors[j][3];
        }
        for (k = 0; k < hmf->objNum; k++) {
            if (hmf->objs[k].matNo == ent->materialNo) {
                hmf->objs[k].tpLvl = value;
            }
        }
    }
    return 1;
}

// Advance the color animation.
void Hu3DMotionColorNext(HmfData *hmf, f32 speed) {
    if (!(hmf->colorMotion->attr & 1)) {
        hmf->colorMotion->time += speed;
        if (hmf->colorMotion->length <= hmf->colorMotion->time) {
            if (hmf->colorMotion->attr & 2) {
                hmf->colorMotion->time = 0.0f;
            } else {
                hmf->colorMotion->time = hmf->colorMotion->length;
            }
        }
    }
}

// Advance the motion time forward, wrapping or stopping at the end.
void Hu3DMotionTimeForward(HmfData *hmf, f32 speed) {
    hmf->motionTime += speed;
    if (hmf->motionTime >= hmf->motion->length) {
        if (Hu3DMotionLoopF != 0) {
            hmf->motionTime = 0.0f;
        } else {
            hmf->motionTime = hmf->motion->length;
        }
    }
}

// Advance the motion time backward.
void Hu3DMotionTimeBack(HmfData *hmf, f32 speed) {
    hmf->motionTime -= speed;
    if (hmf->motionTime < 0.0f) {
        if (Hu3DMotionLoopF != 0) {
            hmf->motionTime = hmf->motion->length;
        } else {
            hmf->motionTime = 0.0f;
        }
    }
}

// Next time of a motion for its attributes. Returns the new time.
f32 Hu3DMotionTimeNext(Hu3DMotionInfo *motion, s16 flags, f32 cur, f32 start, f32 speed) {
    speed *= Hu3DMotSpeedScale;
    if (!(flags & (HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_STOP))) {
        if (!(flags & HU3D_MOTATTR_REV)) {
            cur += speed;
            if (motion->length <= cur) {
                if (flags & HU3D_MOTATTR_LOOP) {
                    return start;
                }
                return motion->length;
            }
        } else {
            cur -= speed;
            if (cur < start) {
                if (flags & HU3D_MOTATTR_LOOP) {
                    return motion->length - speed;
                }
                return start;
            }
        }
    }
    return cur;
}

// Set the motion time to the first frame.
void Hu3DMotionTimeReset(HmfData *hmf) {
    hmf->motionTime = 0;
}

// Set the motion time to one before the end.
void Hu3DMotionTimeEnd(HmfData *hmf) {
    hmf->motionTime = hmf->motion->length - 1;
}

// Motion time as an integer.
s16 Hu3DMotionTimeGetInt(HmfData *hmf) {
    return hmf->motionTime;
}

// Object function: places cameras 0 and 1 on a ball around Center, at the angles CRot and the distance CZoom.
void Hu3DOutViewPair(void) {
    Vec pos, at, up;
    f32 rot_x = CRot.x;
    f32 rot_y = CRot.y;

    pos.x = Center.x + sindf(rot_y) * cosdf(rot_x) * CZoom;
    pos.y = Center.y + -sindf(rot_x) * CZoom;
    pos.z = Center.z + cosdf(rot_y) * cosdf(rot_x) * CZoom;
    at.x = Center.x;
    at.y = Center.y;
    at.z = Center.z;
    up.x = sindf(rot_y) * sindf(rot_x);
    up.y = cosdf(rot_x);
    up.z = cosdf(rot_y) * sindf(rot_x);
    omOutViewDataSingle.x = pos.x;
    omOutViewDataSingle.z = pos.z;
    omOutViewDataSingle.rot = CRot.y;
    omOutViewDataSingle.fov = gCameraList->fov;
    omOutViewDataSingle.len = 20000.0f;
    omOutViewDataSingle.dist = 10000.0f;
    Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
    Hu3DCamUpdateMtx(0);
    Hu3DCamSetPositionOrientation(1, &pos, &at, &up);
    Hu3DCamUpdateMtx(1);
}

// Moves the free camera with the first controller: the stick turns it, the buttons change distance and center. Unused in the game.
void Hu3DOutViewDebugMove(void) {
    f32 rotX;
    f32 rotY;
    f32 dx;
    f32 scale;

    if (HuPadBtn & 0x2020) {
        CZoom += 20.0f;
    }
    if (HuPadBtn & 0x10) {
        if (CZoom - 10.0f != 0.0f) {
            CZoom -= 20.0f;
        }
    }
    rotX = CRot.x;
    rotY = CRot.y;
    rotY += -HuPadStkX / 10;
    if (rotY >= 360.0f) {
        rotY -= 360.0f;
    } else if (rotY < 0.0f) {
        rotY += 360.0f;
    }
    CRot.y = rotY;
    rotX += (s8) HuPadStkY / 10;
    if (rotX >= 360.0f) {
        rotX -= 360.0f;
    } else if (rotX < 0.0f) {
        rotX += 360.0f;
    }
    CRot.x = rotX;
    if (HuPadBtn & 0x800) {
        Center.x += sindf(rotY) * sindf(rotX) * -10.0f;
        Center.y += cosdf(rotX) * -2.0f;
        Center.z += cosdf(rotY) * sindf(rotX) * -10.0f;
    } else if (HuPadBtn & 0x400) {
        Center.x += sindf(rotY) * sindf(rotX) * 10.0f;
        Center.y += cosdf(rotX) * 2.0f;
        Center.z += cosdf(rotY) * sindf(rotX) * 10.0f;
    } else if (HuPadBtn & 0x200) {
        rotX = gCameraList->pos.z - Center.z;
        dx = -(gCameraList->pos.x - Center.x);
        scale = 1.0f / kmc_sqrtf(rotX * rotX + dx * dx);
        Center.x += rotX * scale * 10.0f;
        Center.y += 0.0f;
        Center.z += dx * scale * 10.0f;
    } else if (HuPadBtn & 0x100) {
        rotX = -(gCameraList->pos.z - Center.z);
        dx = gCameraList->pos.x - Center.x;
        scale = 1.0f / kmc_sqrtf(rotX * rotX + dx * dx);
        Center.x += rotX * scale * 10.0f;
        Center.y += 0.0f;
        Center.z += dx * scale * 10.0f;
    }
}

// Copies the vertices of a model to the buffers of all frames
void MgModelVtxBufCopy(s16 model) {
    HmfData *hmf;
    s16 i;

    Hu3DModelVtxBufferCopy(model);
    hmf = HmfModelData[model].hmf;
    for (i = 0; i < Hu3DBufNum; i++) {
        HuMemCopy(hmf->vtx, hmf->vtxBuf[i], hmf->vtxNum * sizeof(Vtx));
    }
}

// Lays the vertices of a model on a plane through its position
void Hu3DShadowConform(s16 modelId, Vec *normal) {
    HmfModel *model = &HmfModelData[modelId];
    Vtx *vtx = model->hmf->vtxBuf[Hu3DBufNo];
    f32 d = normal->x * model->posX + normal->y * model->posY + normal->z * model->posZ;
    f32 x;
    f32 z;
    s16 i;

    for (i = 0; i < model->hmf->vtxNum; i++, vtx++) {
        x = vtx->v.ob[0] + model->posX;
        z = vtx->v.ob[2] + model->posZ;
        vtx->v.ob[1] = (d - x * normal->x - z * normal->z) / normal->y - model->posY + 0.5f;
    }
}

// Height of the plane of a triangle at (x, z).
f32 HuTriHeightGet(f32 x, f32 z, HuTriS16 *table, u16 triNo) {
    Vec3f n;
    f32 t;
    HuTriS16 *tri = &table[triNo];
    f32 ax = tri->x1 - tri->x0;
    f32 ay = tri->y1 - tri->y0;
    f32 az = tri->z1 - tri->z0;
    f32 bx = tri->x2 - tri->x0;
    f32 by = tri->y2 - tri->y0;
    f32 bz = tri->z2 - tri->z0;

    n.x = ay * bz - az * by;
    n.y = az * bx - ax * bz;
    n.z = ax * by - ay * bx;
    t = tri->x0;
    bx = t * n.x;
    t = tri->y0;
    bx += t * n.y;
    t = tri->z0;
    bx += t * n.z;
    ax = bx - x * n.x - z * n.z;
    return ax / n.y;
}

// Function of the light editor: shows a light and changes the selected value with the controller.
void sLightDbgMain(void) {
    char *stat[2] = { "Stat", "Came" };
    HuDbgWin *win;
    char *name;

    name = stat[(Hu3DLightWork.params[lightDbgLightNo].stat ^ 1) & 1];
    HuDbgPrintf("[[Light%1d]] [[Dir]]%4d,%4d,%4d  [[Stat %s]]\n", lightDbgLightNo, Hu3DLightWork.params[lightDbgLightNo].dirX, Hu3DLightWork.params[lightDbgLightNo].dirY, Hu3DLightWork.params[lightDbgLightNo].dirZ, name);
    HuDbgPrintf("Color    [[Red %3d]] [[Green %3d]] [[Blue %3d]]\n", Hu3DLightWork.params[lightDbgLightNo].r, Hu3DLightWork.params[lightDbgLightNo].g, Hu3DLightWork.params[lightDbgLightNo].b);
    win = &HuDbgWinTbl[HuDbgWinNo];
    if (HuDbgWinTbl[win->next].next == 0) {
        if (win->fieldNo == -1) {
            win->fieldNo = 0;
            return;
        }
        win->fieldNo = HuDbgWinCursorMove();
        switch (win->fieldNo) {
            case 0:
                if ((HuPadBtnRep & 4) && lightDbgLightNo >= 2) {
                    lightDbgLightNo--;
                }
                if ((HuPadBtnRep & 8) && lightDbgLightNo < Hu3DLightWork.maxNo) {
                    lightDbgLightNo++;
                }
                break;
            case 1:
                if (ContBtnTrg[0] & 0x8000) {
                    lightDbgDirWinNo = HuDbgWinCreate(0x5A);
                    HuDbgWinSet(lightDbgDirWinNo, 0xF0, 0x30, 0x40, 0xC, (s32) sLightDbgDirMain);
                }
                break;
            case 2:
                if (HuPadBtnRep & 0x800C) {
                    if (Hu3DLightWork.params[lightDbgLightNo].stat & 1) {
                        HmfLightStatSet(lightDbgLightNo, 1, 0);
                    } else {
                        HmfLightStatSet(lightDbgLightNo, 1, 1);
                    }
                }
                break;
            case 3:
                if (HuPadBtnRep & 4) {
                    Hu3DLightWork.params[lightDbgLightNo].r -= 1;
                }
                if (HuPadBtnRep & 8) {
                    Hu3DLightWork.params[lightDbgLightNo].r += 1;
                }
                if (HuPadBtnRep & 2) {
                    Hu3DLightWork.params[lightDbgLightNo].r -= 5;
                }
                if (HuPadBtnRep & 1) {
                    Hu3DLightWork.params[lightDbgLightNo].r += 5;
                }
                break;
            case 4:
                if (HuPadBtnRep & 4) {
                    Hu3DLightWork.params[lightDbgLightNo].g -= 1;
                }
                if (HuPadBtnRep & 8) {
                    Hu3DLightWork.params[lightDbgLightNo].g += 1;
                }
                if (HuPadBtnRep & 2) {
                    Hu3DLightWork.params[lightDbgLightNo].g -= 5;
                }
                if (HuPadBtnRep & 1) {
                    Hu3DLightWork.params[lightDbgLightNo].g += 5;
                }
                break;
            case 5:
                if (HuPadBtnRep & 4) {
                    Hu3DLightWork.params[lightDbgLightNo].b -= 1;
                }
                if (HuPadBtnRep & 8) {
                    Hu3DLightWork.params[lightDbgLightNo].b += 1;
                }
                if (HuPadBtnRep & 2) {
                    Hu3DLightWork.params[lightDbgLightNo].b -= 5;
                }
                if (HuPadBtnRep & 1) {
                    Hu3DLightWork.params[lightDbgLightNo].b += 5;
                }
                break;
        }
    }
}

// Second window of the light editor: the stick turns the direction of the light, the B button closes it.
void sLightDbgDirMain(void) {
    f32 x = Hu3DLightWork.params[lightDbgLightNo].dirX;
    f32 y = Hu3DLightWork.params[lightDbgLightNo].dirY;
    f32 z = Hu3DLightWork.params[lightDbgLightNo].dirZ;
    f32 rotX;
    f32 rotY;
    f32 sinX;
    f32 cosX;
    f32 sinY;
    f32 cosY;

    rotY = -ContStkX[0] / 10;
    if (rotY >= 360.0f) {
        rotY -= 360.0f;
    } else if (rotY < 0.0f) {
        rotY += 360.0f;
    }
    rotX = ContStkY[0] / 10;
    if (rotX >= 360.0f) {
        rotX -= 360.0f;
    } else if (rotX < 0.0f) {
        rotX += 360.0f;
    }
    sinX = sindf(rotX);
    cosX = cosdf(rotX);
    sinY = sindf(rotY);
    cosY = cosdf(rotY);
    x = x * cosY - z * sinY;
    y = x * sinX * sinY + y * cosX + z * sinX * cosY;
    z = x * cosX * sinY - y * sinX + z * cosX * cosY;
    HmfLightDirSet(lightDbgLightNo, x, y, z);
    HuDbgPrintf("DirMode", rotX, rotY);
    if (ContBtnTrg[0] & 0x4000) {
        HuDbgWinKill(lightDbgDirWinNo);
    }
}

// Opens the light editor.
void Hu3DLightDbgCreate(void) {
    s16 winNo;

    winNo = HuDbgWinCreate(0x64);
    lightDbgWinNo = winNo;
    HuDbgWinSet(winNo, 0x10, 0x10, 0x120, 0x18, sLightDbgMain);
}

// Closes the light editor.
void Hu3DLightDbgKill(void) {
    HuDbgWinKill(lightDbgWinNo);
    lightDbgWinNo = 0;
    if (lightDbgDirWinNo != 0) {
        HuDbgWinKill(lightDbgDirWinNo);
        lightDbgDirWinNo = 0;
    }
}
