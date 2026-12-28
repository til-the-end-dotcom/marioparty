// Reads HMF model files: vertices, faces, materials, textures, skeleton. Mario Party 2: 1D0B0.c.

#include "common.h"
#include "engine/mallocblock.h"
#include "game/hmf.h"
#include "1B800.h"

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
void sHmfBackLoad(HmfData *hmf);
void Hu3DModelMtxUpdate(HmfData*);
void HuTexLoadBmp(HmfData*);
HmfTexEntry* HuTexSearchByNum(HmfData*, s16);

typedef struct {
    u8 vtxNum;
    s8 normal[3];
    s16 vtxNo[4];
    s32 texS[4];
    s32 texT[4];
    u8 vtxMatNo[4];
    s16 matNo;
    s16 texNo;
} HmfFaceData;

void HmfFaceLoad(HmfFaceData *face, u8 *record, HmfData *hmf, u16 *flags);

void HmfFaceNormalMake(s8 *normal, u16 *vtx, u16 *v1, u16 *v2);

u8 Hu3DBGColorR = 0;
u8 Hu3DBGColorG = 0;
u8 Hu3DBGColorB = 0;

Gfx sHmfBackDL[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, 0, TEXEL0, PRIMITIVE, TEXEL0, TEXEL0, 0, SHADE, 0, 0, TEXEL0, PRIMITIVE, TEXEL0),
    gsDPSetRenderMode(G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureFilter(G_TF_POINT),
    gsSPEndDisplayList()
};

// Parse an HMF model file into an HmfData: find its sections, allocate the object, motion, map and camera data and read every record.
void Hmfload(HmfData* hmf, u8* file, s16 flags) {
    s32 xlu;
    s16 firstFace;
    s16 recordNum;
    s16 nodeNo;
    s16 objNo;
    s16 faceNum;
    u8* data;
    u8* record;
    s8* tag;
    s16 i;
    s16 recordSize;

    tag = (s8*) file;
    if (tag[0] != 70 || tag[1] != 79) {
        osSyncPrintf("Unknown Hmf Format!\n");
    }

    hmf->file = file;
    hmf->chunks = file + 12;

    hmf->fileEnd = hmf->file + (hmf->file[5] << 16) + (hmf->file[6] << 8) + hmf->file[7] + 8;
    hmf->vtxChunk = HmfChunkFind(0x56545831, hmf->chunks, hmf->fileEnd);
    hmf->faceChunk = HmfChunkFind(0x46414331, hmf->chunks, hmf->fileEnd);
    hmf->objChunk = HmfChunkFind(0x4F424A31, hmf->chunks, hmf->fileEnd);
    hmf->matChunk = HmfChunkFind(0x4D415431, hmf->chunks, hmf->fileEnd);
    hmf->colChunk = HmfChunkFind(0x434F4C31, hmf->chunks, hmf->fileEnd);
    hmf->attrChunk = HmfChunkFind(0x41545231, hmf->chunks, hmf->fileEnd);
    hmf->motionChunk = HmfChunkFind(0x4D544E31, hmf->chunks, hmf->fileEnd);
    hmf->stringChunk = HmfChunkFind(0x53545247, hmf->chunks, hmf->fileEnd);
    hmf->gridData = HmfChunkFind(0x4D415031, hmf->chunks, hmf->fileEnd);
    hmf->srcVtxNum = hmf->nodeNum = 0;
    hmf->objNum = hmf->texAttrNum = 0;
    hmf->vtx = NULL;
    hmf->dispList = NULL;
    hmf->explodeGroups = NULL;
    hmf->reflectTex = NULL;
    hmf->drawnF = 0;

    sHmfBackLoad(hmf);

    if (hmf->vtxChunk != NULL) {
        HmfVtxLoad(hmf);
    }

    if (hmf->matChunk != NULL) {
        HmfMaterialLoad(hmf);
    }

    HmfLoadFlags = flags;
    HuTexLoadBmp(hmf);

    if (hmf->attrChunk != NULL) {
        HmfAttributeLoad(hmf);
    }

    hmf->nextMotion = 0;
    hmf->motion = 0;
    hmf->colorMotion = NULL;

    record = hmf->objChunk + 8;
    recordNum = (record[0] << 8) + record[1];
    hmf->hierNum = 0;
    hmf->nodes = (HmfNodeData*) -1;

    if (recordNum == 0) {
        hmf->nodeNum = 0;
        hmf->objNum = 0;
        return;
    }

    hmf->objs = HuMemAllocTag(recordNum * sizeof(HmfObjData), Hu3DMallocTag);
    record += 4;

    for (nodeNo = objNo = i = 0; i < recordNum; i++) {
        switch (record[2]) {
            case 58:
                recordSize = (record[0] << 8) + record[1];
                data = record + 5;
                firstFace = (data[1] << 8) + data[2];

                hmf->objs[objNo].nameHash = HmfStringGet(hmf, hmf->objs[objNo].name, (record[3] << 8) + record[4]);
                hmf->objs[objNo].faceNum = faceNum = (data[3] << 8) + data[4];
                hmf->objs[objNo].attr = 11008;
                hmf->objs[objNo].linkHmf = NULL;
                hmf->objs[objNo].tpLvl = -1;

                if (hmf->srcVtxNum != 0) {
                    HmfFaceListLoad(hmf, objNo, firstFace, faceNum);
                    if (faceNum != 0) {
                        hmf->objs[objNo].texNo = hmf->objs[objNo].faces->texNo;
                    } else {
                        hmf->objs[objNo].texNo = 255;
                    }
                }

                xlu = hmf->objs[objNo].attr & 0x10000;
                if (HmfLoadExtAttrF > 0 && recordSize >= 58 && data[53] != 0 && data[54] == 0) {
                    if (recordSize == 62) {
                        hmf->objs[objNo].attr = (data[55] << 24) | (data[57] << 8) | data[58] | xlu;
                    } else {
                        hmf->objs[objNo].attr = (data[55] << 24) | xlu;
                    }
                    hmf->objs[objNo].unk_06 = data[56];
                }

                objNo++;
                break;
            case 16:
                HmfSkeletonLoad(hmf, record + 5);
                break;
            case 61:
                if (nodeNo == 0) {
                    hmf->nodes = HuMemAllocTag(recordNum * sizeof(HmfNodeData), Hu3DMallocTag);
                }
                HmfMotionLoad(hmf, nodeNo, record + 5);
                nodeNo++;
                break;
        }

        record += (record[0] << 8) + record[1] + 2;
    }

    hmf->objNum = objNo;
    hmf->nodeNum = nodeNo;

    Hu3DModelMtxUpdate(hmf);
}

// Free the arrays that loading a model allocated.
void HmfFree(HmfData* hmf) {
    s16 i;

    if (hmf->nodes != (HmfNodeData*) -1) {
        for (i = 0; i < hmf->nodeNum; i++) {
            HuMemFree(hmf->nodes[i].children);
        }
        HuMemFree(hmf->nodes);
    } else if (hmf->hierNum != 0) {
        HuMemFree(hmf->hier);
    }

    HuMemFree(hmf->objs);
}

// Load the skeleton with the number at idPtr from the SKL1 chunks.
s16 HmfSkeletonLoad(HmfData* hmf, u8* file) {
    s16 target;
    s16 count;
    u8* data;
    s16 i;

    target = (file[0] << 8) + file[1];

    for (data = hmf->chunks; data < hmf->fileEnd;) {
        data = HmfChunkFind(0x534B4C31, data, hmf->fileEnd);
        if (data == NULL) {
            return 0;
        }
        if ((data[8] << 8) + data[9] == target) {
            break;
        }
        data = HmfChunkNext(data + 4);
    }

    hmf->hierNum = count = *(data + 10);
    hmf->hier = HuMemAllocTag(count * sizeof(HmfHierNode), Hu3DMallocTag);
    data += 11;

    for (i = 0; i < count; i++) {
        HmfHierNode* node = &hmf->hier[i];
        union { s32 s; f32 f; } conv;

        node->objNo = HmfRecordIndexFind(hmf, (data[1] << 8) + data[2]);
        node->hmf = hmf;
        data += data[0] * 2 + 1;

        conv.s = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];
        node->basePos.x = conv.f;
        conv.s = (data[4] << 24) + (data[5] << 16) + (data[6] << 8) + data[7];
        node->basePos.y = conv.f;
        conv.s = (data[8] << 24) + (data[9] << 16) + (data[10] << 8) + data[11];
        node->basePos.z = conv.f;
        data += 12;

        conv.s = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];
        node->baseRot.x = conv.f;
        conv.s = (data[4] << 24) + (data[5] << 16) + (data[6] << 8) + data[7];
        node->baseRot.y = conv.f;
        conv.s = (data[8] << 24) + (data[9] << 16) + (data[10] << 8) + data[11];
        node->baseRot.z = conv.f;
        data += 12;

        conv.s = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];
        node->baseScale.x = conv.f;
        conv.s = (data[4] << 24) + (data[5] << 16) + (data[6] << 8) + data[7];
        node->baseScale.y = conv.f;
        conv.s = (data[8] << 24) + (data[9] << 16) + (data[10] << 8) + data[11];
        node->baseScale.z = conv.f;
        data += 24;

        node->next = (data[0] << 8) + data[1];
        node->child = (data[2] << 8) + data[3];
        node->pos = node->basePos;
        node->rot = node->baseRot;
        node->posDirty = node->rotDirty = 0;

        data += 5;
    }

    return count;
}

// Find the OBJ1 record with id recordId and return its index among records of its own kind.
s16 HmfRecordIndexFind(HmfData* unused, s16 recordId) {
    s16 recordCount;
    s16 modelCount;
    s16 motionCount;
    u8* base;
    u8* data;
    s16 i;

    base = unused->objChunk;
    recordCount = (base[8] << 8) + base[9];
    data = base + 12;

    for (motionCount = modelCount = i = 0; i < recordCount; i++) {
        switch (data[2]) {
            case 58:
                if (recordId == (data[3] << 8) + data[4]) {
                    return modelCount;
                }
                modelCount++;
                break;
            case 61:
                if (recordId == (data[3] << 8) + data[4]) {
                    return motionCount | 0x8000;
                }
                motionCount++;
                break;
        }

        data += (data[0] << 8) + data[1] + 2;
    }

    return -1;
}

// Load vertex positions and normals from VTX1.
void HmfVtxLoad(HmfData* hmf) {
    union { s32 s; f32 f; } scale;
    s16 vtxNum;
    s16* coords;
    u8* nrm;
    u8* data;
    s16 i;

    data = hmf->vtxChunk;
    hmf->srcVtxNum = vtxNum = (data[8] << 8) + data[9];

    if (vtxNum == 0) {
        return;
    }

    hmf->srcVtx = HuMemAllocTag(vtxNum * sizeof(HmfSrcVtx), Hu3DModelMemTag);
    coords = (s16*) hmf->srcVtx;

    hmf->srcNrm = HuMemAllocTag(vtxNum * sizeof(Color_RGB8), Hu3DModelMemTag);
    nrm = (u8*) hmf->srcNrm;

    scale.s = (data[12] << 24) + (data[13] << 16) + (data[14] << 8) + data[15];
    data += 16;

    for (i = 0; i < vtxNum; i++) {
        *coords = (s16) ((data[0] << 8) + data[1]) * scale.f;
        coords++;
        data += 2;

        *coords = (s16) ((data[0] << 8) + data[1]) * scale.f;
        coords++;
        data += 2;

        *coords = (s16) ((data[0] << 8) + data[1]) * scale.f;
        coords++;
        data += 2;

        *nrm = *data;
        data++;
        nrm++;

        *nrm = *data;
        data++;
        nrm++;

        *nrm = *data;
        data++;
        nrm++;
    }
}

// Load the materials from MAT1, taking their colors from COL1.
s16 HmfMaterialLoad(HmfData* hmf) {
    s16 count;
    u8* src;
    u8* chunk;
    u8* records;
    s16 i;

    chunk = hmf->matChunk;
    count = (chunk[8] << 8) + chunk[9];

    if (count == 0) {
        hmf->matChunk = NULL;
        return 0;
    }

    hmf->matNum = count;
    hmf->materials = HuMemAllocTag(count * sizeof(HmfMaterial), Hu3DMallocTag);
    records = hmf->matChunk + 0xA;

    for (i = 0; i < count; i++) {
        HmfMaterial* entry = &hmf->materials[i];

        entry->no = i;
        entry->attr = 0;
        src = ((records[0] << 8) + records[1]) * 4 + 0xA + hmf->colChunk;

        entry->lightR = (255.0f < src[0]) ? 255.0f : src[0];
        entry->lightG = (255.0f < src[1]) ? 255.0f : src[1];
        entry->lightB = (255.0f < src[2]) ? 255.0f : src[2];

        entry->lightA = src[3];
        src = ((records[2] << 8) + records[3]) * 4 + 0xA + hmf->colChunk;

        entry->ambCol.r = (255.0f < src[0]) ? 255.0f : src[0];
        entry->ambCol.g = (255.0f < src[1]) ? 255.0f : src[1];
        entry->ambCol.b = (255.0f < src[2]) ? 255.0f : src[2];

        entry->ambA = src[3];
        if (entry->ambA != 255) {
            entry->attr |= 1;
            entry->tpLvl = 255 - entry->ambA;
        } else {
            entry->tpLvl = 255;
        }

        src = ((records[4] << 8) + records[5]) * 4 + 0xA + hmf->colChunk;
        entry->hiliteR = src[0];
        entry->hiliteG = src[1];
        entry->hiliteB = src[2];

        records += 12;
    }

    return count;
}

// Load the texture attributes from ATR1.
s16 HmfAttributeLoad(HmfData* hmf) {
    s16 count;
    u8* chunk;
    u8* colorData;
    u8* data;
    void* buf;
    s16 i;

    chunk = hmf->attrChunk;
    count = (chunk[8] << 8) + chunk[9];

    hmf->texAttrs = HuMemAllocTag(count * sizeof(HmfTexAttr), Hu3DMallocTag);
    buf = HuMemAlloc(count * 2);

    data = hmf->attrChunk + 0xA;
    hmf->texAttrNum = count;

    for (i = 0; i < count; i++) {
        HmfTexAttr* entry = &hmf->texAttrs[i];

        entry->type = data[2];
        colorData = ((data[3] << 8) + data[4]) * 4 + 0xA + hmf->colChunk;

        if (entry->type == 43) {
            entry->colR = colorData[0];
            entry->colG = colorData[1];
            entry->colB = colorData[2];
            entry->colA = colorData[3];
        } else {
            entry->colA = 0;
            entry->colB = 0;
            entry->colG = 0;
            entry->colR = 0;
        }

        switch (data[5]) {
            case 45:
                entry->wrapS = 0;
                break;
            case 46:
                entry->wrapS = 2;
                break;
            default:
                entry->wrapS = 1;
                break;
        }

        switch (data[6]) {
            case 45:
                entry->wrapT = 0;
                break;
            case 46:
                entry->wrapT = 2;
                break;
            default:
                entry->wrapT = 1;
                break;
        }

        entry->tex = HuTexSearchByNum(hmf, (data[10] << 8) + data[11]);
        entry->imgSeg = -1;
        entry->palSeg = -1;
        entry->animNo = 255;

        data += (data[0] << 8) + data[1] + 2;
    }

    HuMemFree(buf);
    return count;
}

// Load a group object: its children, its position, rotation and scale.
s16 HmfMotionLoad(HmfData* hmf, u16 motion, u8* data) {
    HmfNodeData* node;
    union { s32 s; f32 f; } conv;
    s16 childNum;
    s16 i;

    node = &hmf->nodes[motion];

    childNum = node->childNum = (data[0] << 8) + data[1];
    node->children = HuMemAllocTag(childNum * sizeof(s16), Hu3DMallocTag);
    data += 2;

    for (i = 0; i < childNum; i++) {
        node->children[i] = HmfRecordIndexFind(hmf, (data[0] << 8) + data[1]);
        data += 2;
    }

    node->hmf = hmf;

    conv.s = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];
    node->basePos.x = conv.f;
    conv.s = (data[4] << 24) + (data[5] << 16) + (data[6] << 8) + data[7];
    node->basePos.y = conv.f;
    conv.s = (data[8] << 24) + (data[9] << 16) + (data[10] << 8) + data[11];
    node->basePos.z = conv.f;
    data += 12;

    conv.s = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];
    node->baseRot.x = conv.f;
    conv.s = (data[4] << 24) + (data[5] << 16) + (data[6] << 8) + data[7];
    node->baseRot.y = conv.f;
    conv.s = (data[8] << 24) + (data[9] << 16) + (data[10] << 8) + data[11];
    node->baseRot.z = conv.f;
    data += 12;

    conv.s = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];
    node->baseScale.x = conv.f;
    conv.s = (data[4] << 24) + (data[5] << 16) + (data[6] << 8) + data[7];
    node->baseScale.y = conv.f;
    conv.s = (data[8] << 24) + (data[9] << 16) + (data[10] << 8) + data[11];
    node->baseScale.z = conv.f;
    data += 12;

    conv.s = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];
    node->unk_2C.x = conv.f;
    conv.s = (data[4] << 24) + (data[5] << 16) + (data[6] << 8) + data[7];
    node->unk_2C.y = conv.f;
    conv.s = (data[8] << 24) + (data[9] << 16) + (data[10] << 8) + data[11];
    node->unk_2C.z = conv.f;

    node->pos = node->basePos;
    node->rot = node->baseRot;
    node->scale = node->baseScale;
    node->posDirty = node->rotDirty = node->scaleDirty = 0;

    return childNum;
}

// Find the next chunk with this tag between start and end, or NULL.
u8* HmfChunkFind(s32 tag, u8* cur, u8* end) {
    while (cur < end) {
        if (tag == (cur[0] << 24) + (cur[1] << 16) + (cur[2] << 8) + cur[3]) {
            return cur;
        }
        cur += 4;
        cur += (cur[0] << 24) + (cur[1] << 16) + (cur[2] << 8) + cur[3] + 4;
        cur += (s32) cur & 1;
    }

    return NULL;
}

// Return the address after the chunk whose size field starts at sizePtr.
u8* HmfChunkNext(u8* chunk) {
    chunk += (chunk[1] << 16) + (chunk[2] << 8) + chunk[3] + 4;
    chunk += (s32) chunk & 1;

    return chunk;
}

// Unpack an object's faces from FAC1 and work out its bounding box.
void HmfFaceListLoad(HmfData *hmf, s16 objectIndex, s16 linkIndex, s16 faceCount) {
    u8 *record;
    u8 *next;
    HmfFaceData *faces;
    s16 *p;
    s16 *bounds;
    s16 pointCount;
    u16 flags;
    s16 v;
    s16 minX;
    s16 minY;
    s16 minZ;
    s16 maxX;
    s16 maxY;
    s16 maxZ;
    s16 i;
    s16 j;

    if (hmf->srcVtxNum == 0) {
        return;
    }

    hmf->objs[objectIndex].faces = HuMemAllocTag(faceCount * sizeof(HmfFace), Hu3DModelMemTag);
    faces = (HmfFaceData *)hmf->objs[objectIndex].faces;
    record = (u8 *)hmf->faceChunk + 0x10;
    // Skip the faces of the objects before this one. A record's size depends on its type.
    for (i = 0; i < linkIndex; i++) {
        if (record[0] == HMF_FACE_TRIANGLE) {
            next = record + 0x2A;
        } else if (record[0] != HMF_FACE_QUAD) {
            next = record + 0xC;
        } else {
            next = record + 0x36;
        }
        record = next;
    }

    minX = minY = minZ = 0x7FFF;
    maxX = maxY = maxZ = -0x8000;
    flags = 0;

    for (i = 0; i < faceCount; i++) {
        HmfFaceLoad(&faces[i], record, hmf, &flags);
        if (record[0] == HMF_FACE_TRIANGLE) {
            pointCount = 3;
        } else if (record[0] == HMF_FACE_QUAD) {
            pointCount = 4;
        } else {
            pointCount = 2;
        }

        for (j = 0; j < pointCount; j++) {
            p = &((s16 *)hmf->srcVtx)[faces[i].vtxNo[j] * 3];
            v = p[0];
            if (minX > v) {
                minX = v;
            }
            if (maxX < v) {
                maxX = v;
            }
            v = p[1];
            if (minY > v) {
                minY = v;
            }
            if (maxY < v) {
                maxY = v;
            }
            v = p[2];
            if (minZ > v) {
                minZ = v;
            }
            if (maxZ < v) {
                maxZ = v;
            }
        }
        switch (record[0]) {
            case HMF_FACE_QUAD:
                next = record + 0x36;
                break;
            case HMF_FACE_TRIANGLE:
                next = record + 0x2A;
                break;
            default:
                next = record + 0xC;
                break;
        }
        record = next;
    }

    hmf->objs[objectIndex].attr =
        (flags & 1) ? (hmf->objs[objectIndex].attr | 0x10000) : hmf->objs[objectIndex].attr;
    // Smallest and largest corner of the box around the object.
    bounds = &hmf->objs[objectIndex].minX;
    bounds[0] = minX;
    bounds[1] = minY;
    bounds[2] = minZ;
    bounds = &hmf->objs[objectIndex].maxX;
    bounds[0] = maxX;
    bounds[1] = maxY;
    bounds[2] = maxZ;
}

// Unpack one face record (line, triangle or quad): vertex numbers, texture coordinates and material.
void HmfFaceLoad(HmfFaceData *face, u8 *record, HmfData *hmf, u16 *flags) {
    s32 *values1;
    s32 *values2;
    HmfTexEntry *tex;
    s16 count;
    s16 i;
    s16 hasColor;
    s16 step;
    s32 value;

    switch (record[0]) {
        case HMF_FACE_QUAD:
            count = 4;
            step = 0xC;
            break;
        case HMF_FACE_TRIANGLE:
            count = 3;
            step = 0xC;
            break;
        default:
            count = 2;
            step = 4;
            break;
    }
    face->vtxNum = count;
    record++;
    values1 = &face->texS[0];
    values2 = &face->texT[0];
    i = 0;
    hasColor = 0;
    while (i < count) {
        face->vtxNo[i] = (record[0] << 8) + record[1];
        if (record[3] != 0xFF) {
            hasColor = -1;
        }
        face->vtxMatNo[i] = record[3];
        value = record[4];
        value <<= 0x18;
        value += record[5] << 0x10;
        value += record[6] << 8;
        *values1++ = value + record[7];
        value = record[8];
        value <<= 0x18;
        value += record[9] << 0x10;
        value += record[0xA] << 8;
        *values2++ = value + record[0xB];
        face->vtxNo[i] = (record[0] << 8) + record[1];
        i++;
        record += step;
    }
    face->matNo = (record[0] << 8) + record[1];
    if (hasColor != 0) {
        face->vtxNum |= 0x80;
    }
    HmfFaceNormalMake(face->normal, &((u16 *)hmf->srcVtx)[face->vtxNo[0] * 3], &((u16 *)hmf->srcVtx)[face->vtxNo[1] * 3], &((u16 *)hmf->srcVtx)[face->vtxNo[2] * 3]);
    if (hmf->matChunk != NULL) {
        *flags |= (u8)hmf->materials[face->matNo].attr;
        if (count == 2) {
            face->texNo = -1;
        } else {
            face->texNo = (record[2] << 8) + record[3];
            if (face->texNo != -1) {
                tex = hmf->texAttrs[face->texNo].tex;
                if (tex->fmt == G_IM_FMT_IA || tex->siz == G_IM_SIZ_32b) {
                    *flags |= 1;
                }
            }
        }
    }
}

// Face normal of three points, scaled to signed bytes.
void HmfFaceNormalMake(s8 *normal, u16 *vtx, u16 *v1, u16 *v2) {
    s32 diffX1;
    s32 diffX2;
    s32 diffY1;
    s32 diffY2;
    s32 diffZ1;
    s32 diffZ2;
    f32 crossX;
    f32 crossY;
    f32 crossZ;
    f32 scale;
    s32 a;

    a = vtx[0];
    diffX1 = a - v1[0];
    diffX2 = v2[0] - a;
    a = vtx[1];
    diffY1 = a - v1[1];
    diffY2 = v2[1] - a;
    a = vtx[2];
    diffZ1 = a - v1[2];
    diffZ2 = v2[2] - a;

    crossX = (s16)diffX1 * (s16)diffY2 - (s16)diffY1 * (s16)diffX2;
    crossY = (s16)diffY1 * (s16)diffZ2 - (s16)diffZ1 * (s16)diffY2;
    crossZ = (s16)diffZ1 * (s16)diffX2 - (s16)diffX1 * (s16)diffZ2;

    scale = 127.0f / sqrtf(crossX * crossX + crossY * crossY + crossZ * crossZ);

    normal[0] = (crossX != 0.0f) ? (crossX * scale) : 0;
    normal[1] = (crossY != 0.0f) ? (crossY * scale) : 0;
    normal[2] = (crossZ != 0.0f) ? (crossZ * scale) : 0.0f;
}

// Copy the name with this index from STRG into out, keeping only the part after the last '/' and at most 27 characters. Returns the name's hash.
s16 HmfStringGet(HmfData* hmf, u8* out, s16 index) {
    s16 j;
    s16 sum;
    s16 len;
    u8* data;
    u8* dst;
    u8* src;
    s16 i;

    data = hmf->stringChunk;
    sum = (data[8] << 8) + data[9];

    if (sum == 0) {
        *out = 0;
        return 0;
    }

    data = data + 0xA;
    src = data + sum;

    for (i = 0; i < index; i++) {
        src += *data;
        data++;
    }

    len = *data;
    dst = out;

    for (j = sum = i = 0; i < len; i++) {
        if (j >= 23) {
            break;
        }

        if (*src == 47) {
            dst = out;
            sum = 0;
            j = 0;
            src++;
        } else {
            *dst = *src;
            src++;
            sum += (j + 1) * *dst;
            dst++;
            j++;
        }
    }

    *dst = 0;
    return sum;
}

// Hash of a name: the sum of each character times its position.
s16 HmfStringHash(u8* name) {
    s16 sum = 0;
    s16 i;
    u8* c = (u8*)name;

    for (i = 1; *c != 0 && i < 24; i++) {
        sum += i * (*c);
        c++;
    }

    return sum;
}


// Reads the background that a model file may bring along (VIEW, BACK): a color or a picture.
void sHmfBackLoad(HmfData *hmf) {
    u8 *view;
    u8 *data;
    s32 size;

    HmfBackType = 0;
    view = HmfChunkFind(0x56494557, hmf->chunks, hmf->fileEnd);
    if (view != NULL) {
        HmfBackType = 1;
        data = HmfChunkFind(0x4241434B, view + 8, view + (view[5] << 16) + (view[6] << 8) + view[7] + 8);
        if (data != NULL) {
            HmfBackType = 2;
            if (data[8] == 0) {
                HmfBackType = 3;
                Hu3DBGColorR = data[9];
                Hu3DBGColorG = data[10];
                Hu3DBGColorB = data[11];
            } else {
                HmfBackType = 4;
                HmfBackWidth = (data[11] << 8) + data[12];
                HmfBackHeight = (data[13] << 8) + data[14];
                size = (data[16] << 16) + (data[17] << 8) + data[18];
                HmfBackImage = (s32) HuMemAlloc(size);
                HuMemCopy(data + 19, (void *) HmfBackImage, size);
            }
        }
    }
}

// Fills the screen with the background picture of a model file, repeated as often as needed. Unused in the game.
void HmfBackDraw(void) {
    s16 x;
    s16 y;
    s16 width;
    s16 height;
    s16 xOffset;
    s16 yOffset;

    if (HmfBackType == 4) {
        gSPDisplayList(gMainGfxPos++, sHmfBackDL);
        height = 16;
        for (y = 0; y < (s16) HmfBackHeight; y += 16) {
            if (y >= (s16) HmfBackHeight - 16) {
                height = HmfBackHeight - y;
            }
            width = 64;
            for (x = 0; x < (s16) HmfBackWidth; x += 64) {
                if (x >= (s16) HmfBackWidth - 64) {
                    width = HmfBackWidth - x;
                }
                gDPLoadTextureTile(gMainGfxPos++, (x + y * (s16) HmfBackWidth) * 2 + HmfBackImage, G_IM_FMT_RGBA, G_IM_SIZ_16b, (s16) HmfBackWidth, 0, 0, 0, 64, height, 0, G_TX_WRAP, G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                for (yOffset = 0; yOffset < 240; yOffset += HmfBackHeight) {
                    for (xOffset = 0; xOffset < 320; xOffset += HmfBackWidth) {
                        gSPTextureRectangle(gMainGfxPos++, (x + xOffset) << 2, (y + yOffset) << 2, (x + xOffset + width) << 2, (y + yOffset + height) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
                    }
                }
            }
        }
    }
}
