#include "common.h"
#include "engine/mallocblock.h"

s16 HmfSkeletonLoad(HmfData*, u8*);
s16 HmfRecordIndexFind(HmfData*, s16);
void HmfVtxLoad(HmfData*);
s16 HmfMaterialLoad(HmfData*);
s16 HmfAttributeLoad(HmfData*);
s16 HmfMotionLoad(HmfData*, u16, u8*);
u8* HmfChunkFind(s32, u8*, u8*);
u8* HmfChunkNext(u8*);
void HmfFaceListLoad(HmfData*, s16, s16, s16);
s16 HmfStringGet(HmfData*, u8*, s16);
void sHmfBackLoad(HmfData*);
void Hu3DModelMtxUpdate(HmfData*);
void HuTexLoadBmp(HmfData*);
HmfTexEntry* HuTexSearchByNum(HmfData*, s16);

void Hmfload(HmfData* arg0, u8* arg1, s16 arg2) {
    s32 temp_a2;
    s16 temp_s7;
    s16 temp_v0;
    s16 var_fp;
    s16 var_s6;
    s16 temp_s0;
    u8* temp_s5;
    u8* var_s3;
    s8* var_a1;
    s16 i;
    s16 sp1E;

    var_a1 = (s8*) arg1;
    if (var_a1[0] != 70 || var_a1[1] != 79) {
        osSyncPrintf("Unknown Hmf Format!\n");
    }

    arg0->file = arg1;
    arg0->chunks = arg1 + 12;

    arg0->fileEnd = arg0->file + (arg0->file[5] << 16) + (arg0->file[6] << 8) + arg0->file[7] + 8;
    arg0->vtxChunk = HmfChunkFind(0x56545831, arg0->chunks, arg0->fileEnd);
    arg0->faceChunk = HmfChunkFind(0x46414331, arg0->chunks, arg0->fileEnd);
    arg0->objChunk = HmfChunkFind(0x4F424A31, arg0->chunks, arg0->fileEnd);
    arg0->matChunk = HmfChunkFind(0x4D415431, arg0->chunks, arg0->fileEnd);
    arg0->colChunk = HmfChunkFind(0x434F4C31, arg0->chunks, arg0->fileEnd);
    arg0->attrChunk = HmfChunkFind(0x41545231, arg0->chunks, arg0->fileEnd);
    arg0->motionChunk = HmfChunkFind(0x4D544E31, arg0->chunks, arg0->fileEnd);
    arg0->stringChunk = HmfChunkFind(0x53545247, arg0->chunks, arg0->fileEnd);
    arg0->gridData = HmfChunkFind(0x4D415031, arg0->chunks, arg0->fileEnd);
    arg0->srcVtxNum = arg0->nodeNum = 0;
    arg0->objNum = arg0->texAttrNum = 0;
    arg0->vtx = NULL;
    arg0->dispList = NULL;
    arg0->explodeGroups = NULL;
    arg0->reflectTex = NULL;
    arg0->drawnF = 0;

    sHmfBackLoad(arg0);

    if (arg0->vtxChunk != NULL) {
        HmfVtxLoad(arg0);
    }

    if (arg0->matChunk != NULL) {
        HmfMaterialLoad(arg0);
    }

    HmfLoadFlags = arg2;
    HuTexLoadBmp(arg0);

    if (arg0->attrChunk != NULL) {
        HmfAttributeLoad(arg0);
    }

    arg0->nextMotion = 0;
    arg0->motion = 0;
    arg0->colorMotion = NULL;

    var_s3 = arg0->objChunk + 8;
    temp_v0 = (var_s3[0] << 8) + var_s3[1];
    arg0->hierNum = 0;
    arg0->nodes = (HmfNodeData*) -1;

    if (temp_v0 == 0) {
        arg0->nodeNum = 0;
        arg0->objNum = 0;
        return;
    }

    arg0->objs = HuMemAllocTag(temp_v0 * sizeof(HmfObjData), Hu3DMallocTag);
    var_s3 += 4;

    for (var_fp = var_s6 = i = 0; i < temp_v0; i++) {
        switch (var_s3[2]) {
            case 58:
                sp1E = (var_s3[0] << 8) + var_s3[1];
                temp_s5 = var_s3 + 5;
                temp_s7 = (temp_s5[1] << 8) + temp_s5[2];

                arg0->objs[var_s6].nameHash = HmfStringGet(arg0, arg0->objs[var_s6].name, (var_s3[3] << 8) + var_s3[4]);
                arg0->objs[var_s6].faceNum = temp_s0 = (temp_s5[3] << 8) + temp_s5[4];
                arg0->objs[var_s6].attr = 11008;
                arg0->objs[var_s6].linkHmf = NULL;
                arg0->objs[var_s6].tpLvl = -1;

                if (arg0->srcVtxNum != 0) {
                    HmfFaceListLoad(arg0, var_s6, temp_s7, temp_s0);
                    if (temp_s0 != 0) {
                        arg0->objs[var_s6].texNo = arg0->objs[var_s6].faces->texNo;
                    } else {
                        arg0->objs[var_s6].texNo = 255;
                    }
                }

                temp_a2 = arg0->objs[var_s6].attr & 0x10000;
                if (HmfLoadExtAttrF > 0 && sp1E >= 58 && temp_s5[53] != 0 && temp_s5[54] == 0) {
                    if (sp1E == 62) {
                        arg0->objs[var_s6].attr = (temp_s5[55] << 24) | (temp_s5[57] << 8) | temp_s5[58] | temp_a2;
                    } else {
                        arg0->objs[var_s6].attr = (temp_s5[55] << 24) | temp_a2;
                    }
                    arg0->objs[var_s6].unk_06 = temp_s5[56];
                }

                var_s6++;
                break;
            case 16:
                HmfSkeletonLoad(arg0, var_s3 + 5);
                break;
            case 61:
                if (var_fp == 0) {
                    arg0->nodes = HuMemAllocTag(temp_v0 * sizeof(HmfNodeData), Hu3DMallocTag);
                }
                HmfMotionLoad(arg0, var_fp, var_s3 + 5);
                var_fp++;
                break;
        }

        var_s3 += (var_s3[0] << 8) + var_s3[1] + 2;
    }

    arg0->objNum = var_s6;
    arg0->nodeNum = var_fp;

    Hu3DModelMtxUpdate(arg0);
}

void HmfFree(HmfData* arg0) {
    s16 i;

    if (arg0->nodes != (HmfNodeData*) -1) {
        for (i = 0; i < arg0->nodeNum; i++) {
            HuMemFree(arg0->nodes[i].children);
        }
        HuMemFree(arg0->nodes);
    } else if (arg0->hierNum != 0) {
        HuMemFree(arg0->hier);
    }

    HuMemFree(arg0->objs);
}

s16 HmfSkeletonLoad(HmfData* arg0, u8* arg1) {
    s16 temp_s0;
    s16 temp_s4;
    u8* var_s1;
    s16 i;

    temp_s0 = (arg1[0] << 8) + arg1[1];

    for (var_s1 = arg0->chunks; var_s1 < arg0->fileEnd;) {
        var_s1 = HmfChunkFind(0x534B4C31, var_s1, arg0->fileEnd);
        if (var_s1 == NULL) {
            return 0;
        }
        if ((var_s1[8] << 8) + var_s1[9] == temp_s0) {
            break;
        }
        var_s1 = HmfChunkNext(var_s1 + 4);
    }

    arg0->hierNum = temp_s4 = *(var_s1 + 10);
    arg0->hier = HuMemAllocTag(temp_s4 * sizeof(HmfHierNode), Hu3DMallocTag);
    var_s1 += 11;

    for (i = 0; i < temp_s4; i++) {
        HmfHierNode* temp_s0_2 = &arg0->hier[i];
        union { s32 s; f32 f; } temp_v0;

        temp_s0_2->objNo = HmfRecordIndexFind(arg0, (var_s1[1] << 8) + var_s1[2]);
        temp_s0_2->hmf = arg0;
        var_s1 += var_s1[0] * 2 + 1;

        temp_v0.s = (var_s1[0] << 24) + (var_s1[1] << 16) + (var_s1[2] << 8) + var_s1[3];
        temp_s0_2->basePos.x = temp_v0.f;
        temp_v0.s = (var_s1[4] << 24) + (var_s1[5] << 16) + (var_s1[6] << 8) + var_s1[7];
        temp_s0_2->basePos.y = temp_v0.f;
        temp_v0.s = (var_s1[8] << 24) + (var_s1[9] << 16) + (var_s1[10] << 8) + var_s1[11];
        temp_s0_2->basePos.z = temp_v0.f;
        var_s1 += 12;

        temp_v0.s = (var_s1[0] << 24) + (var_s1[1] << 16) + (var_s1[2] << 8) + var_s1[3];
        temp_s0_2->baseRot.x = temp_v0.f;
        temp_v0.s = (var_s1[4] << 24) + (var_s1[5] << 16) + (var_s1[6] << 8) + var_s1[7];
        temp_s0_2->baseRot.y = temp_v0.f;
        temp_v0.s = (var_s1[8] << 24) + (var_s1[9] << 16) + (var_s1[10] << 8) + var_s1[11];
        temp_s0_2->baseRot.z = temp_v0.f;
        var_s1 += 12;

        temp_v0.s = (var_s1[0] << 24) + (var_s1[1] << 16) + (var_s1[2] << 8) + var_s1[3];
        temp_s0_2->baseScale.x = temp_v0.f;
        temp_v0.s = (var_s1[4] << 24) + (var_s1[5] << 16) + (var_s1[6] << 8) + var_s1[7];
        temp_s0_2->baseScale.y = temp_v0.f;
        temp_v0.s = (var_s1[8] << 24) + (var_s1[9] << 16) + (var_s1[10] << 8) + var_s1[11];
        temp_s0_2->baseScale.z = temp_v0.f;
        var_s1 += 24;

        temp_s0_2->next = (var_s1[0] << 8) + var_s1[1];
        temp_s0_2->child = (var_s1[2] << 8) + var_s1[3];
        temp_s0_2->pos = temp_s0_2->basePos;
        temp_s0_2->rot = temp_s0_2->baseRot;
        temp_s0_2->posDirty = temp_s0_2->rotDirty = 0;

        var_s1 += 5;
    }

    return temp_s4;
}

s16 HmfRecordIndexFind(HmfData* arg0, s16 arg1) {
    s16 temp_v1;
    s16 var_t0;
    s16 var_a3;
    u8* temp_v0;
    u8* var_a2;
    s16 i;

    temp_v0 = arg0->objChunk;
    temp_v1 = (temp_v0[8] << 8) + temp_v0[9];
    var_a2 = temp_v0 + 12;

    for (var_a3 = var_t0 = i = 0; i < temp_v1; i++) {
        switch (var_a2[2]) {
            case 58:
                if (arg1 == (var_a2[3] << 8) + var_a2[4]) {
                    return var_t0;
                }
                var_t0++;
                break;
            case 61:
                if (arg1 == (var_a2[3] << 8) + var_a2[4]) {
                    return var_a3 | 0x8000;
                }
                var_a3++;
                break;
        }

        var_a2 += (var_a2[0] << 8) + var_a2[1] + 2;
    }

    return -1;
}

void HmfVtxLoad(HmfData* arg0) {
    union { s32 s; f32 f; } temp_a1;
    s16 temp_v0;
    s16* var_s2;
    u8* var_a0;
    u8* var_s1;
    s16 i;

    var_s1 = arg0->vtxChunk;
    arg0->srcVtxNum = temp_v0 = (var_s1[8] << 8) + var_s1[9];

    if (temp_v0 == 0) {
        return;
    }

    arg0->srcVtx = HuMemAllocTag(temp_v0 * sizeof(HmfSrcVtx), Hu3DModelMemTag);
    var_s2 = (s16*) arg0->srcVtx;

    arg0->srcNrm = HuMemAllocTag(temp_v0 * sizeof(Color_RGB8), Hu3DModelMemTag);
    var_a0 = (u8*) arg0->srcNrm;

    temp_a1.s = (var_s1[12] << 24) + (var_s1[13] << 16) + (var_s1[14] << 8) + var_s1[15];
    var_s1 += 16;

    for (i = 0; i < temp_v0; i++) {
        *var_s2 = (s16) ((var_s1[0] << 8) + var_s1[1]) * temp_a1.f;
        var_s2++;
        var_s1 += 2;

        *var_s2 = (s16) ((var_s1[0] << 8) + var_s1[1]) * temp_a1.f;
        var_s2++;
        var_s1 += 2;

        *var_s2 = (s16) ((var_s1[0] << 8) + var_s1[1]) * temp_a1.f;
        var_s2++;
        var_s1 += 2;

        *var_a0 = *var_s1;
        var_s1++;
        var_a0++;

        *var_a0 = *var_s1;
        var_s1++;
        var_a0++;

        *var_a0 = *var_s1;
        var_s1++;
        var_a0++;
    }
}

s16 HmfMaterialLoad(HmfData* arg0) {
    s16 temp_v0;
    u8 var_v0;
    u8* temp_a0;
    u8* temp_v0_2;
    u8* var_a2;
    s16 i;

    temp_v0_2 = arg0->matChunk;
    temp_v0 = (temp_v0_2[8] << 8) + temp_v0_2[9];

    if (temp_v0 == 0) {
        arg0->matChunk = NULL;
        return 0;
    }

    arg0->matNum = temp_v0;
    arg0->materials = HuMemAllocTag(temp_v0 * sizeof(HmfMaterial), Hu3DMallocTag);
    var_a2 = arg0->matChunk + 0xA;

    for (i = 0; i < temp_v0; i++) {
        HmfMaterial* temp_a1 = &arg0->materials[i];

        temp_a1->no = i;
        temp_a1->attr = 0;
        temp_a0 = ((var_a2[0] << 8) + var_a2[1]) * 4 + 0xA + arg0->colChunk;

        temp_a1->lightR = (255.0f < temp_a0[0]) ? 255.0f : temp_a0[0];
        temp_a1->lightG = (255.0f < temp_a0[1]) ? 255.0f : temp_a0[1];
        temp_a1->lightB = (255.0f < temp_a0[2]) ? 255.0f : temp_a0[2];

        temp_a1->lightA = temp_a0[3];
        temp_a0 = ((var_a2[2] << 8) + var_a2[3]) * 4 + 0xA + arg0->colChunk;

        temp_a1->ambCol.r = (255.0f < temp_a0[0]) ? 255.0f : temp_a0[0];
        temp_a1->ambCol.g = (255.0f < temp_a0[1]) ? 255.0f : temp_a0[1];
        temp_a1->ambCol.b = (255.0f < temp_a0[2]) ? 255.0f : temp_a0[2];

        temp_a1->ambA = temp_a0[3];
        if (temp_a1->ambA != 255) {
            temp_a1->attr |= 1;
            temp_a1->tpLvl = 255 - temp_a1->ambA;
        } else {
            temp_a1->tpLvl = 255;
        }

        temp_a0 = ((var_a2[4] << 8) + var_a2[5]) * 4 + 0xA + arg0->colChunk;
        temp_a1->hiliteR = temp_a0[0];
        temp_a1->hiliteG = temp_a0[1];
        temp_a1->hiliteB = temp_a0[2];

        var_a2 += 12;
    }

    return temp_v0;
}

s16 HmfAttributeLoad(HmfData* arg0) {
    s32 var_v0;
    s16 temp_s0;
    u8* temp_v0;
    u8* temp_v1;
    u8* var_s1;
    void* sp14;
    s16 i;

    temp_v0 = arg0->attrChunk;
    temp_s0 = (temp_v0[8] << 8) + temp_v0[9];

    arg0->texAttrs = HuMemAllocTag(temp_s0 * sizeof(HmfTexAttr), Hu3DMallocTag);
    sp14 = HuMemAlloc(temp_s0 * 2);

    var_s1 = arg0->attrChunk + 0xA;
    arg0->texAttrNum = temp_s0;

    for (i = 0; i < temp_s0; i++) {
        HmfTexAttr* temp_s0_2 = &arg0->texAttrs[i];

        temp_s0_2->type = var_s1[2];
        temp_v1 = ((var_s1[3] << 8) + var_s1[4]) * 4 + 0xA + arg0->colChunk;

        if (temp_s0_2->type == 43) {
            temp_s0_2->colR = temp_v1[0];
            temp_s0_2->colG = temp_v1[1];
            temp_s0_2->colB = temp_v1[2];
            temp_s0_2->colA = temp_v1[3];
        } else {
            temp_s0_2->colA = 0;
            temp_s0_2->colB = 0;
            temp_s0_2->colG = 0;
            temp_s0_2->colR = 0;
        }

        switch (var_s1[5]) {
            case 45:
                temp_s0_2->wrapS = 0;
                break;
            case 46:
                temp_s0_2->wrapS = 2;
                break;
            default:
                temp_s0_2->wrapS = 1;
                break;
        }

        switch (var_s1[6]) {
            case 45:
                temp_s0_2->wrapT = 0;
                break;
            case 46:
                temp_s0_2->wrapT = 2;
                break;
            default:
                temp_s0_2->wrapT = 1;
                break;
        }

        temp_s0_2->tex = HuTexSearchByNum(arg0, (var_s1[10] << 8) + var_s1[11]);
        temp_s0_2->imgSeg = -1;
        temp_s0_2->palSeg = -1;
        temp_s0_2->animNo = 255;

        var_s1 += (var_s1[0] << 8) + var_s1[1] + 2;
    }

    HuMemFree(sp14);
    return temp_s0;
}

s16 HmfMotionLoad(HmfData* arg0, u16 arg1, u8* arg2) {
    HmfNodeData* temp_s2;
    union { s32 s; f32 f; } temp_v0;
    s16 temp_s0;
    s16 i;

    temp_s2 = &arg0->nodes[arg1];

    temp_s0 = temp_s2->childNum = (arg2[0] << 8) + arg2[1];
    temp_s2->children = HuMemAllocTag(temp_s0 * sizeof(s16), Hu3DMallocTag);
    arg2 += 2;

    for (i = 0; i < temp_s0; i++) {
        temp_s2->children[i] = HmfRecordIndexFind(arg0, (arg2[0] << 8) + arg2[1]);
        arg2 += 2;
    }

    temp_s2->hmf = arg0;

    temp_v0.s = (arg2[0] << 24) + (arg2[1] << 16) + (arg2[2] << 8) + arg2[3];
    temp_s2->basePos.x = temp_v0.f;
    temp_v0.s = (arg2[4] << 24) + (arg2[5] << 16) + (arg2[6] << 8) + arg2[7];
    temp_s2->basePos.y = temp_v0.f;
    temp_v0.s = (arg2[8] << 24) + (arg2[9] << 16) + (arg2[10] << 8) + arg2[11];
    temp_s2->basePos.z = temp_v0.f;
    arg2 += 12;

    temp_v0.s = (arg2[0] << 24) + (arg2[1] << 16) + (arg2[2] << 8) + arg2[3];
    temp_s2->baseRot.x = temp_v0.f;
    temp_v0.s = (arg2[4] << 24) + (arg2[5] << 16) + (arg2[6] << 8) + arg2[7];
    temp_s2->baseRot.y = temp_v0.f;
    temp_v0.s = (arg2[8] << 24) + (arg2[9] << 16) + (arg2[10] << 8) + arg2[11];
    temp_s2->baseRot.z = temp_v0.f;
    arg2 += 12;

    temp_v0.s = (arg2[0] << 24) + (arg2[1] << 16) + (arg2[2] << 8) + arg2[3];
    temp_s2->baseScale.x = temp_v0.f;
    temp_v0.s = (arg2[4] << 24) + (arg2[5] << 16) + (arg2[6] << 8) + arg2[7];
    temp_s2->baseScale.y = temp_v0.f;
    temp_v0.s = (arg2[8] << 24) + (arg2[9] << 16) + (arg2[10] << 8) + arg2[11];
    temp_s2->baseScale.z = temp_v0.f;
    arg2 += 12;

    temp_v0.s = (arg2[0] << 24) + (arg2[1] << 16) + (arg2[2] << 8) + arg2[3];
    temp_s2->unk_2C.x = temp_v0.f;
    temp_v0.s = (arg2[4] << 24) + (arg2[5] << 16) + (arg2[6] << 8) + arg2[7];
    temp_s2->unk_2C.y = temp_v0.f;
    temp_v0.s = (arg2[8] << 24) + (arg2[9] << 16) + (arg2[10] << 8) + arg2[11];
    temp_s2->unk_2C.z = temp_v0.f;

    temp_s2->pos = temp_s2->basePos;
    temp_s2->rot = temp_s2->baseRot;
    temp_s2->scale = temp_s2->baseScale;
    temp_s2->posDirty = temp_s2->rotDirty = temp_s2->scaleDirty = 0;

    return temp_s0;
}

u8* HmfChunkFind(s32 arg0, u8* arg1, u8* arg2) {
    while (arg1 < arg2) {
        if (arg0 == (arg1[0] << 24) + (arg1[1] << 16) + (arg1[2] << 8) + arg1[3]) {
            return arg1;
        }
        arg1 += 4;
        arg1 += (arg1[0] << 24) + (arg1[1] << 16) + (arg1[2] << 8) + arg1[3] + 4;
        arg1 += (s32) arg1 & 1;
    }

    return NULL;
}

u8* HmfChunkNext(u8* arg0) {
    arg0 += (arg0[1] << 16) + (arg0[2] << 8) + arg0[3] + 4;
    arg0 += (s32) arg0 & 1;

    return arg0;
}

INCLUDE_ASM("asm/nonmatchings/1B800", HmfFaceListLoad);

INCLUDE_ASM("asm/nonmatchings/1B800", HmfFaceLoad);

INCLUDE_ASM("asm/nonmatchings/1B800", HmfFaceNormalMake);

s16 HmfStringGet(HmfData* arg0, u8* arg1, s16 arg2) {
    s16 var_a0_2;
    s16 var_t0;
    s16 temp_v0;
    u8* var_a0;
    u8* var_a2;
    u8* var_a3;
    s16 i;

    var_a0 = arg0->stringChunk;
    var_t0 = (var_a0[8] << 8) + var_a0[9];

    if (var_t0 == 0) {
        *arg1 = 0;
        return 0;
    }

    var_a0 = var_a0 + 0xA;
    var_a3 = var_a0 + var_t0;

    for (i = 0; i < arg2; i++) {
        var_a3 += *var_a0;
        var_a0++;
    }

    temp_v0 = *var_a0;
    var_a2 = arg1;

    for (var_a0_2 = var_t0 = i = 0; i < temp_v0; i++) {
        if (var_a0_2 >= 23) {
            break;
        }

        if (*var_a3 == 47) {
            var_a2 = arg1;
            var_t0 = 0;
            var_a0_2 = 0;
            var_a3++;
        } else {
            *var_a2 = *var_a3;
            var_a3++;
            var_t0 += (var_a0_2 + 1) * *var_a2;
            var_a2++;
            var_a0_2++;
        }
    }

    *var_a2 = 0;
    return var_t0;
}

s16 HmfStringHash(u8* arg0) {
    s16 var_a3 = 0;
    s16 i;
    u8* temp = (u8*)arg0;

    for (i = 1; *temp != 0 && i < 24; i++) {
        var_a3 += i * (*temp);
        temp++;
    }

    return var_a3;
}


INCLUDE_ASM("asm/nonmatchings/1B800", sHmfBackLoad);

INCLUDE_ASM("asm/nonmatchings/1B800", HmfBackDraw);