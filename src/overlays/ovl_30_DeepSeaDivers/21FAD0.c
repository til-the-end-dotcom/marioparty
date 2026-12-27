// Deep Sea Divers: the ropes between the boats and the divers.

#include "common.h"

typedef struct { omObjData *boat; omObjData *diver; } TeamObj;
typedef struct DiverObjWork {
    s16 unk_00;
    u16 flags;
    char unk_04[0xC];
    Vec pos;
} DiverObjWork;
typedef struct SalvageWork {
               s16 isInit;
               u16 flags;
               s16 unk04[2];
               s16 state;
               s16 workNo;
               s16 team;
    Vec pos;
               Vec unk18;
               Vec unk24;
               char unk30[0xC];
               s16 unk3C[4];
               s16 unk44[4];
               s16 unk4C[4];
               s16 unk54[4];
} SalvageWork;
typedef struct SalvageEffect {
               s16 flags;
               s16 type;
               s16 group;
               s16 param;
               Vec pos;
               f32 scaleX;
               f32 scaleY;
               s16 work[4];
               s16 unk24[4];
} SalvageEffect;
typedef struct {
    s32 obj;
    char pad_04[4];
} TeamDiverObj;

void deepSeaDivers_RopeDataInit(void);

void deepSeaDivers_RopeInit(void) {
    deepSeaDivers_RopeDataInit();
}

// Does nothing.
void deepSeaDivers_Dummy(void) {
}

typedef struct {
    s16 stat;
    s16 modelNo;
    s16 count;
    u16 waveTime;
    f32 length;
    f32 speed;
    f32 slack;
    f32 startX;
    f32 startY;
    f32 startZ;
    f32 endX;
    f32 endY;
    f32 endZ;
    void *nodes;
} RopeWork;
extern RopeWork deepSeaDivers_RopeData[];

void deepSeaDivers_RopeDataInit(void) {
    memset(deepSeaDivers_RopeData, 0, 0xC0);
}

typedef struct { s16 stat; s16 no; f32 length; f32 x; f32 y; char pad_10[0x10]; } RopeNodeInit;
s16 deepSeaDivers_RopeModelCreate(s16 arg0);

// Returns the number of the rope, or -1.
s16 deepSeaDivers_RopeCreate(void) {
    RopeWork *rope;
    RopeNodeInit *node;
    f32 y;
    s32 j;
    s32 k;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (deepSeaDivers_RopeData[i].stat == 0) {
            break;
        }
    }
    if (i >= 4) {
        return -1;
    }
    rope = &deepSeaDivers_RopeData[i];
    rope->modelNo = deepSeaDivers_RopeModelCreate(i);
    rope->nodes = HuMemAlloc(0xA0);
    rope->stat = 1;
    rope->waveTime = ((rand8() & 0xFF) << 8 | (rand8() & 0xFF)) / 2048;
    rope->count = 1;
    rope->length = 600.0f;
    rope->slack = 1.0f;
    node = rope->nodes;
    memset(node, 0, 0xA0);
    for (j = 0; j < 5; j++, node++) {
        node->no = j;
    }
    y = 0.0f;
    for (j = rope->count, k = 0; j >= 0; j--, k++) {
        node = &((RopeNodeInit *) rope->nodes)[j];
        node->stat = 1;
        if (k != 0) {
            node->length = 200.0f;
        }
        y -= node->length;
        node->y = y;
    }
    return i;
}

// Frees a rope.
void deepSeaDivers_RopeKill(s16 no) {
    RopeWork *rope;
    s16 modelNo;
    s32 nodes;

    if (no >= 0) {
        rope = &deepSeaDivers_RopeData[no];
        if (rope->stat != 0) {
            rope->stat = 0;
            nodes = rope->nodes;
            if (nodes != 0) {
                HuMemFree((void *) nodes);
            }
            rope->nodes = 0;
            modelNo = rope->modelNo;
            if (modelNo != 0) {
                Hu3DModelKill(modelNo);
            }
            rope->modelNo = 0;
        }
    }
}

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} RopeStartPos;

void deepSeaDivers_RopeStartSet(s16 no, f32 speed, void *start) {
    RopeStartPos *pos = start;
    RopeWork *rope;

    rope = &deepSeaDivers_RopeData[no];
    rope->speed = speed;
    rope->startX = pos->x;
    rope->startY = pos->y;
    rope->startZ = pos->z;
}

typedef struct { char pad_00[8]; Vec pos; char pad_14[0xC]; } RopeNode;
typedef struct { char pad_00[4]; s16 count; f32 length; f32 speed; f32 slack; Vec start; Vec end; RopeNode *nodes; } RopePullWork;

// Makes the rope shorter and keeps the diver within its length.
void deepSeaDivers_RopePull(s16 no, Vec *pos, Vec *newPos) {
    RopePullWork *rope = &((RopePullWork *) deepSeaDivers_RopeData)[no];
    RopeNode *first;
    RopeNode *last;
    f32 total;
    f32 sum;
    f32 slack;
    f32 d;
    f32 rate;

    rope->end.x = pos->x;
    rope->end.y = pos->y;
    rope->end.z = pos->z;
    d = rope->start.x - rope->end.x;
    total = d * d;
    d = rope->start.y - rope->end.y;
    total += d * d;
    d = rope->start.z - rope->end.z;
    total += d * d;
    total = sqrtf(total);
    first = rope->nodes;
    last = &rope->nodes[rope->count];
    d = rope->start.x - first->pos.x;
    sum = d * d;
    d = rope->start.y - first->pos.y;
    sum += d * d;
    d = rope->start.z - first->pos.z;
    sum += d * d;
    slack = total - sqrtf(sum);
    if (slack < 0.0) {
        slack = 0.0f;
    }
    d = rope->length - rope->speed;
    if (d < 200.0) {
        d = 200.0f;
    }
    rope->length = d;
    if (d < total) {
        sum = rope->length = slack + d;
    } else {
        sum = total;
    }
    if (rope->speed != 0.0f && total + 10.0 > rope->length) {
        rope->slack -= 0.05;
        if (rope->slack < 0.0) {
            rope->slack = 0.0f;
        }
    } else {
        rope->slack += 0.05;
        if (rope->slack > 1.0) {
            rope->slack = 1.0f;
        }
    }
    rate = 1.0 / total * sum;
    first->pos.x = rope->end.x = (rope->end.x - rope->start.x) * rate + rope->start.x;
    first->pos.y = rope->end.y = (rope->end.y - rope->start.y) * rate + rope->start.y;
    first->pos.z = rope->end.z = (rope->end.z - rope->start.z) * rate + rope->start.z;
    last->pos.x = rope->start.x;
    last->pos.y = rope->start.y;
    last->pos.z = rope->start.z;
    newPos->x = first->pos.x;
    newPos->y = first->pos.y;
    newPos->z = first->pos.z;
}

typedef struct { char pad_00[4]; s16 count; s16 waveTime; f32 length; f32 speed; f32 slack; Vec start; Vec end; RopeNode *nodes; } RopeMoveWork;

// Puts the ends of a rope at the boat and at the diver.
void deepSeaDivers_RopeMain(s16 no, Vec *startPos, Vec *endPos) {
    RopeMoveWork *rope = &((RopeMoveWork *) deepSeaDivers_RopeData)[no];
    RopeNode *first = rope->nodes;
    RopeNode *last = &rope->nodes[rope->count];
    f32 d;
    f32 dist;

    d = startPos->x - endPos->x;
    dist = d * d;
    d = startPos->y - endPos->y;
    dist += d * d;
    d = startPos->z - endPos->z;
    dist += d * d;
    dist = sqrtf(dist);
    if (rope->length < dist) {
        rope->length = dist;
    }
    rope->start.x = last->pos.x = startPos->x;
    rope->start.y = last->pos.y = startPos->y;
    rope->start.z = last->pos.z = startPos->z;
    rope->end.x = first->pos.x = endPos->x;
    rope->end.y = first->pos.y = endPos->y;
    rope->end.z = first->pos.z = endPos->z;
    rope->waveTime++;
    if (rope->waveTime >= 0x7000) {
        rope->waveTime -= 0x800;
    }
}

s32 Hu3DHookFuncCreate(s32 attr, void (*hook)(Gfx **, s32, s32), u8 mode);
void deepSeaDivers_RopeDraw(Gfx **arg0);

s16 deepSeaDivers_RopeModelCreate(s16 no) {
    s32 id = Hu3DHookFuncCreate(0x1080, (void (*)(Gfx **, s32, s32)) deepSeaDivers_RopeDraw, 2);
    HmfData *hmf = HmfModelData[id].hmf;
    s32 i;

    for (i = 0; i < Hu3DBufNum; i++) {
        hmf->vtxBuf[i] = HuMemAllocTag(0x280, hmf->memTag);
        memset(hmf->vtxBuf[i], 0, 0x280);
    }
    return id;
}

typedef struct {
    char pad_00[8];
    Vec pos;
    char pad_14[0xC];
} RopeDrawNode;
extern u16 Hu3DLayerModelCur;
extern Gfx deepSeaDivers_RopeInitDl[];
extern Gfx deepSeaDivers_RopeLineDl[];
void Hu3DCamDisplayListSet(s16 index, Gfx **gfx);

// Draws the rope as a curve of 16 lines that hangs lower the longer it is.
void deepSeaDivers_RopeDraw(Gfx **gfx) {
    f32 points[3][3];
    Vec mid;
    Vec diff;
    RopeWork *rope;
    RopeDrawNode *start;
    RopeDrawNode *end;
    Vtx *vtx;
    HmfData *model;
    f32 slack;
    f32 t;
    f32 u;
    f32 phase;
    f32 c1;
    f32 c2;
    f32 amp;
    s32 i;
    s32 j;
    u8 shade;

    for (i = 0; i < 4; i++) {
        if (deepSeaDivers_RopeData[i].modelNo == Hu3DLayerModelCur) {
            break;
        }
    }
    if (i < 4) {
        rope = &deepSeaDivers_RopeData[i];
        if (!((u16) rope->stat & 0x80)) {
            rope->stat |= 0x80;
            return;
        }
        gSPDisplayList((*gfx)++, osVirtualToPhysical(deepSeaDivers_RopeInitDl));
        Hu3DCamDisplayListSet(0, gfx);
        gSPDisplayList((*gfx)++, osVirtualToPhysical(deepSeaDivers_RopeLineDl));
        model = HmfModelData[Hu3DLayerModelCur].hmf;
        start = (RopeDrawNode *) rope->nodes;
        end = (RopeDrawNode *) (rope->nodes + rope->count * 0x20);
        vtx = (Vtx *) model->vtxBuf[Hu3DBufNo];
        diff.x = end->pos.x - start->pos.x;
        diff.y = end->pos.y - start->pos.y;
        diff.z = end->pos.z - start->pos.z;
        slack = (-sindf(atan2df(diff.y, sqrtf(diff.x * diff.x + diff.z * diff.z))) + 1.0) * 0.5;
        mid.x = slack * diff.x + start->pos.x;
        mid.y = slack * diff.y + start->pos.y;
        mid.z = slack * diff.z + start->pos.z;
        slack = rope->length - sqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (slack < 0.0) {
            slack = 0.0f;
        }
        mid.y = mid.y - slack - 50.0;
        gSPSegment((*gfx)++, 1, osVirtualToPhysical(vtx));
        gSPVertex((*gfx)++, 0x01000000, 17, 0);
        points[0][0] = start->pos.x - mid.x + start->pos.x;
        points[0][1] = start->pos.y - mid.y + start->pos.y;
        points[0][2] = start->pos.z - mid.z + start->pos.z;
        points[1][0] = mid.x;
        points[1][1] = mid.y;
        points[1][2] = mid.z;
        points[2][0] = end->pos.x - mid.x + end->pos.x;
        points[2][1] = end->pos.y - mid.y + end->pos.y;
        points[2][2] = end->pos.z - mid.z + end->pos.z;
        t = 0.0f;
        phase = (rope->waveTime & 0x7F) * 360.0 / 128.0;
        for (i = 0; i < 17; i++) {
            u = 1.0 - t;
            slack = u * u * 0.5;
            c1 = u * t + 0.5;
            c2 = t * t * 0.5;
            for (j = 0; j < 3; j++) {
                vtx->v.ob[j] = slack * points[0][j] + c1 * points[1][j] + c2 * points[2][j];
                if (j == 0) {
                    amp = sindf(i * 180.0 / 16.0) * (rope->length / 3000.0);
                    vtx->v.ob[0] = vtx->v.ob[0] + sindf(phase) * 100.0 * amp * rope->slack;
                }
            }
            if (vtx->v.ob[1] < 1250) {
                j = (1.0 - (sindf(phase) < 0.0f ? -sindf(phase) : sindf(phase))) * 127.0;
                if (j < 72) {
                    // Both arms are the same; the compiler merges them after it has chosen the registers, and it chooses others without the if.
                    if (c2) {
                        j = j * 0.25 + 24.0;
                    } else {
                        j = j * 0.25 + 24.0;
                    }
                }
                shade = j + 128;
            } else {
                shade = 255;
            }
            vtx->v.cn[0] = vtx->v.cn[1] = shade;
            vtx->v.cn[2] = vtx->v.cn[3] = 255;
            vtx++;
            t += 0.0625;
            phase += 15.0;
            if (i < 16) {
                gSPLine3D((*gfx)++, i, i + 1, 0);
            }
        }
        gDPPipeSync((*gfx)++);
    }
}
