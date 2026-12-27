// Builds and draws the display lists of the models. Mario Party 2: 30560.c.

#include "common.h"
#include "PR/os.h"
#include "engine/mallocblock.h"
#include "game/hmfman.h"
#include "2C0C0.h"

void Hu3DObjQueueMtx(HmfData *hmfAddr, s16 objIdx, Mtx *mtx);
void HuMtxL2F(Matrix4f mf, void *m);

void Hu3DHierMtxGet(HmfData *hmf, s16 target, f32 (*out)[4]);
s32 Hu3DHierMtxSearch(HmfData *, s16, s16);

void Hu3DObjReplaceByName(HmfData *hmf, const char *name, HmfData *other);

#define SET_COMBINE(a0, b0, c0, d0, Aa0, Ab0, Ac0, Ad0, a1, b1, c1, d1, Aa1, Ab1, Ac1, Ad1)                  \
    {                                                                                                         \
        cc = (u64)(_SHIFTL(G_SETCOMBINE, 24, 8) |                                                             \
                   GCCc0w0(G_CCMUX_##a0, G_CCMUX_##c0, G_ACMUX_##Aa0, G_ACMUX_##Ac0) |                        \
                   GCCc1w0(G_CCMUX_##a1, G_CCMUX_##c1))                                                       \
             << 32;                                                                                           \
        cc |= GCCc0w1(G_CCMUX_##b0, G_CCMUX_##d0, G_ACMUX_##Ab0, G_ACMUX_##Ad0) |                             \
              GCCc1w1(G_CCMUX_##b1, G_ACMUX_##Aa1, G_ACMUX_##Ac1, G_CCMUX_##d1, G_ACMUX_##Ab1, G_ACMUX_##Ad1); \
    }

#define RM_BLEND(m1b,m2a,m2b,flags,mode) ((GBL_c1(G_BL_CLR_IN, m1b, m2a, m2b) | (flags) | (mode)) | (GBL_c2(G_BL_CLR_IN, m1b, m2a, m2b) | (flags) | (mode)))

#define RM_OPA(flags,mode) RM_BLEND(G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM, flags, mode)

#define RM_XLU(flags,mode) RM_BLEND(G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA, flags, mode)

#define RM_BLEND_FOG(m1b,m2a,m2b,flags,mode) (G_RM_FOG_SHADE_A | (GBL_c2(G_BL_CLR_IN, m1b, m2a, m2b) | (flags) | (mode)))

#define RM_FOG_XLU(flags,mode) RM_BLEND_FOG(G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA, flags, mode)

#define RM_FOG_OPA(flags,mode) RM_BLEND_FOG(G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM, flags, mode)

#define RM_PASS(flags,mode) RM_BLEND(G_BL_0, G_BL_CLR_IN, G_BL_1, flags, mode)

#define RM_FOG_PASS(flags,mode) RM_BLEND_FOG(G_BL_0, G_BL_CLR_IN, G_BL_1, flags, mode)

void guLookAtHilite (Mtx*, LookAt*, Hilite*, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);

Gfx Hu3DObjStateDL[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsSPClearGeometryMode(G_CULL_BACK | G_FOG | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR),
    gsSPSetGeometryMode(G_ZBUFFER | G_LIGHTING),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsSPEndDisplayList()
};

u8 Hu3DSortListSizeTbl[] = { 0xC0, 0xC0, 0x80, 0x40, 0x40, 0x40, 0x40, 0x40 };
s16 Hu3DFilterModeTbl[] = { 0, 12288, 8192 };
s32 Hu3DClipRatioTbl[] = { 1, 0xFFFF, 2, 0xFFFE, 3, 0xFFFD, 4, 0xFFFC, 5, 0xFFFB, 6, 0xFFFA };

// Textures of the highlights, 32 x 32 points, IA8. `make setup` takes them out of the ROM.
u8 Hu3DHiliteTex2[] = {
#include "../assets/textures/D_800C3540.inc.c"
};

u8 Hu3DHiliteTex1[] = {
#include "../assets/textures/D_800C3940.inc.c"
};

u8 Hu3DHiliteTex0[] = {
#include "../assets/textures/D_800C3D40.inc.c"
};

Gfx Hu3DHiliteDL[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsSPSetGeometryMode(G_ZBUFFER | G_LIGHTING | G_TEXTURE_GEN),
    gsDPSetCombineMode(G_CC_HILITERGBDECALA, G_CC_HILITERGBDECALA),
    gsSPTexture(0x07C0, 0x07C0, 0, G_TX_RENDERTILE, G_ON),
    gsSPEndDisplayList()
};

u8 *Hu3DHiliteTexTbl[] = { Hu3DHiliteTex0, Hu3DHiliteTex1, Hu3DHiliteTex2 };

// Start the graphics memory: heap, per-frame buffers, sort lists, lights and defaults.
void Hu3DGfxInit(void* (*malloc)(s32), void (*free)(void*), u16 vtxBufNum, u16 gfxBufNum, u16 mtxBufNum, u8 frameNum) {
    s16 i;

    Hu3DBufNum = frameNum;
    Hu3DBufNo = 0;

    HuMemInit(malloc, free);

    Hu3DVtxBufNum = vtxBufNum;
    Hu3DMtxBufNum = mtxBufNum;
    Hu3DGfxBufNum = gfxBufNum;

    for (i = 0; i < frameNum; i++) {
        Hu3DVtxBufTbl[i] = HuMemAlloc(vtxBufNum * sizeof(HmfVtx));
        Hu3DMtxBufTbl[i] = HuMemAlloc(mtxBufNum * 64);
        Hu3DGfxBufTbl[i] = HuMemAlloc(gfxBufNum * sizeof(Gfx));
    }

    for (i = 0; i < 8; i++) {
        Hu3DSortList[i] = HuMemAlloc(Hu3DSortListSizeTbl[i] * sizeof(HmfSortEntry));
    }

    HmfLightInit();
    HuTexInit();

    HmfLoadExtAttrF = 1;
    D_800EC6E8 = 2;
    Hu3DFilterMode = 2;
    Hu3DMatColScale = 1.0f;
    Hu3DAmbColScale = 1.0f;
    Hu3DFogF = 0;
    Hu3DFogColB = 255;
    Hu3DFogColG = 255;
    Hu3DFogColR = 255;
    Hu3DFogMin = 950;
    Hu3DFogMax = 1000;
    Hu3DClipRatioIdx = 1;
}

// Start a new frame: switch to the next set of vertex, matrix and command buffers.
void Hu3DFrameBufferSwap(void) {
    HuMemCleanUp();

    if (Hu3DInitF != 0) {
        s32 bufNo = Hu3DBufNo;

        Hu3DVtxBuf = Hu3DVtxBufTbl[bufNo];
        MTXBuf = Hu3DMtxBufTbl[bufNo];
        Hu3DGfxStart = gMainGfxPos = Hu3DGfxBufTbl[bufNo];
        Hu3DFrameCur = &Hu3DHiliteBuf[bufNo];

        if (++Hu3DBufNo >= Hu3DBufNum) {
            Hu3DBufNo = 0;
        }

        HmfLightClose(bufNo);

        Hu3DVtxNum = 0;
        MTXBufNum = 0;
        totalPolyCnt = 0;
        totalMatCnt = 0;
        Hu3DSortCameraNo = 0;
        Hu3DStatFaceNum = 0;
        Hu3DStatNodeFaceNum = 0;
        Hu3DStatTriNum = 0;
        Hu3DStatVtxNum = 0;
        Hu3DStatVtxShareNum = 0;

        Hu3DCamBufSync();

        Hu3DFrameCnt++;
    }
}

// Empty the draw sort lists.
void Hu3DSortListInit(void) {
    HmfSortEntry** list;
    s16 i;

    for (i = 0; i < UNK_SIZE; i++) {
        Hu3DSortListNumTbl[i] = 2;

        list = &Hu3DSortList[i];
        (*list)->next = 1;
        (*list + 1)->prev = 0;
        (*list + 1)->next = 0;
        (*list + 1)->dist = 200000.0f;
    }
}

// Build the display lists and vertex data for every object of a model.
void Hu3DModelBuild(HmfData* hmf) {
    HmfVtx* vtx;
    HmfVtx* vtxBufSave;
    Gfx* gfxPosSave;
    Gfx* gfxBuf;
    s32 attr;
    s32 size;
    s16 vtxNumSave;
    s16 i;

    if (hmf->objNum == 0 || hmf->srcVtxNum == 0) {
        return;
    }

    gfxPosSave = gMainGfxPos;
    vtxBufSave = Hu3DVtxBuf;
    vtxNumSave = Hu3DVtxNum;

    hmf->dispList = HuMemAllocTag(hmf->objNum * sizeof(Gfx*), Hu3DMallocTag);

    Hu3DVtxBuf = HuMemAlloc(4096 * sizeof(HmfVtx));
    if (Hu3DVtxBuf == NULL) {
        Hu3DVtxBuf = hmf->vtx = (HmfVtx*) 0 + Hu3DVtxNum;
    }

    gfxBuf = HuMemAlloc(8192 * sizeof(Gfx));
    if (gfxBuf == NULL) {
        gfxBuf = gMainGfxPos;
    }

    Hu3DFaceGroupAlloc(hmf);

    Hu3DVtxNum = 0;
    Hu3DPolyInfoNo = 0;

    HmfLightReset();
    Hu3DTexSegmentAssign(hmf);

    for (i = 0; i < hmf->objNum; i++) {
        gMainGfxPos = gfxBuf;
        Hu3DAmbColB = 0;
        Hu3DAmbColG = 0;
        Hu3DAmbColR = 0;
        Hu3DCombineCur = Hu3DRenderModeLast = 0xFFFFFFFF;
        Hu3DTexLast = NULL;

        Hu3DLightColorApply(&gMainGfxPos, 1, 0);

        if (Hu3DModelAttrCur & 0x200) {
            gSPLight(gMainGfxPos++, Hu3DLightP, Hu3DLightWork.maxNo + 1);
            Hu3DLightColR = Hu3DLightP->l.col[0];
            Hu3DLightColG = Hu3DLightP->l.col[1];
            Hu3DLightColB = Hu3DLightP->l.col[2];
        }

        attr = hmf->objs[i].attr;

        hmf->objs[i].vtxStart = Hu3DVtxNum;
        hmf->objs[i].polyStart = Hu3DPolyInfoNo;
        hmf->objs[i].attr &= ~0x06000000;

        Hu3DObjBuild(hmf, i);

        if (attr & 0x06000000) {
            hmf->objs[i].attr |= 0x06000000;
        }

        hmf->objs[i].vtxNum = Hu3DVtxNum - hmf->objs[i].vtxStart;
        hmf->objs[i].polyNum = Hu3DPolyInfoNo - hmf->objs[i].polyStart;

        gSPEndDisplayList(gMainGfxPos++);

        size = (gMainGfxPos - gfxBuf) * sizeof(Gfx);
        hmf->dispList[i] = HuMemAllocTag(size, Hu3DMallocTag);
        HuMemCopy(gfxBuf, hmf->dispList[i], size);
    }

    hmf->vtxNum = Hu3DVtxNum;
    hmf->polyNum = Hu3DPolyInfoNo;

    vtx = HuMemAllocTag(Hu3DVtxNum * sizeof(HmfVtx), Hu3DMallocTag);
    HuMemCopy(Hu3DVtxBuf, vtx, Hu3DVtxNum * sizeof(HmfVtx));
    hmf->vtx = vtx;

    Hu3DFaceGroupCenterCalc(hmf);

    for (i = 0; i < ARRAY_COUNT(hmf->vtxBuf); i++) {
        hmf->vtxBuf[i] = vtx;
    }

    if (Hu3DVtxNum >= 4096) {
        osSyncPrintf("Vertex Over!\n");
    }

    HuMemFree(Hu3DVtxBuf);
    HuMemFree(gfxBuf);

    Hu3DVtxNum = vtxNumSave;
    Hu3DVtxBuf = vtxBufSave;
    gMainGfxPos = gfxPosSave;
}

// Allocate the face group table if any object needs it.
void Hu3DFaceGroupAlloc(HmfData* hmf) {
    u16 faceNum;
    s16 flag = 0;
    s16 i;

    for (i = 0, faceNum = 0; i < hmf->objNum; i++) {
        if (hmf->objs[i].attr & 0x20000) {
            flag = 1;
        }
        faceNum += hmf->objs[i].faceNum;
    }

    if (flag && hmf->explodeGroups == NULL) {
        hmf->explodeGroups = HuMemAllocTag(faceNum * sizeof(HmfExplodeGroup), Hu3DMallocTag);
    }
}

// Compute the center of each face group.
void Hu3DFaceGroupCenterCalc(HmfData* hmf) {
    HmfExplodeGroup* group;
    f32 sumZ;
    f32 sumX;
    f32 sumY;
    s16* idx;
    u16 n;
    s16 i;
    s16 j;

    if (hmf->explodeGroups == NULL) {
        return;
    }

    group = hmf->explodeGroups;
    for (i = 0; i < hmf->polyNum; i++, group++) {
        idx = group->vtxNo;
        n = group->vtxNum;

        sumX = sumY = sumZ = 0.0f;
        for (j = 0; j < n; j++, idx++) {
            sumX += hmf->vtx[*idx].x;
            sumY += hmf->vtx[*idx].y;
            sumZ += hmf->vtx[*idx].z;
        }

        group->x = sumX / n;
        group->y = sumY / n;
        group->z = sumZ / n;
    }
}

// Give each animated texture its segment slots. Entries with the same texture share them.
void Hu3DTexSegmentAssign(HmfData* hmf) {
    s16 textureIndex = 4;
    s16 i;
    s16 j;

    for (i = 0; i < hmf->texAttrNum; i++) {
        if (hmf->texAttrs[i].animNo == 255) {
            continue;
        }

        for (j = 0; j < i; j++) {
            if (hmf->texAttrs[i].tex == hmf->texAttrs[j].tex) {
                break;
            }
        }

        if (j != i) {
            hmf->texAttrs[i].imgSeg = hmf->texAttrs[j].imgSeg;
            hmf->texAttrs[i].palSeg = hmf->texAttrs[j].palSeg;
            continue;
        }

        hmf->texAttrs[i].imgSeg = textureIndex++;
        if (hmf->texAttrs[i].tex->palette != NULL) {
            hmf->texAttrs[i].palSeg = textureIndex++;
        }

        if (textureIndex > 16) {
            osSyncPrintf("Texture Anime Over\n");
            return;
        }
    }
}

// Free a model's vertices and display lists and build them again. Returns 1 if it had private vertex buffers.
void Hu3DModelRebuild(HmfData* hmf) {
    s16 i;

    if (hmf->vtx != NULL) {
        for (i = 0; i < 8; i++) {
            if (hmf->vtx != hmf->vtxBuf[i]) {
                if (hmf->drawnF != 0) {
                    HuMemDelayedFree(hmf->vtxBuf[i]);
                } else {
                    HuMemFree(hmf->vtxBuf[i]);
                }
            }
        }

        if (hmf->drawnF != 0) {
            HuMemDelayedFree(hmf->vtx);
        } else {
            HuMemFree(hmf->vtx);
        }
    }

    if (hmf->dispList != NULL) {
        for (i = 0; i < hmf->objNum; i++) {
            if (hmf->drawnF != 0) {
                HuMemDelayedFree(hmf->dispList[i]);
            } else {
                HuMemFree(hmf->dispList[i]);
            }
        }

        if (hmf->drawnF != 0) {
            HuMemDelayedFree(hmf->dispList);
        } else {
            HuMemFree(hmf->dispList);
        }
    }

    Hu3DModelMemTag = hmf->memTag;
    Hu3DMallocTag = hmf->memTag + 1;

    Hu3DModelBuild(hmf);
}

// Compute the matrices of one model and queue its objects for drawing.
void Hu3DModelDraw(HmfData* hmf, Matrix4f viewMtx, Matrix4f scaleMtx) {
    Matrix4f mtx;

    if (hmf->srcVtxNum != 0) {
        Hu3DMtxCopy(Hu3DMtxStack[0], viewMtx);
        Hu3DMtxStackNo = 1;
        guMtxIdentF(D_800F5500);
        Hu3DScaleMtxStackNo = 0;
        Hu3DMtxCopy(Hu3DScaleMtxStack[0], scaleMtx);

        if (hmf->layer & 4) {
            if (hmf->objs->attr & 0x70000000) {
                Hu3DBillboardMtxGet(hmf, 0, viewMtx, mtx);
                MtxMult(scaleMtx, mtx, viewMtx);
            }

            HuMtxF2L(viewMtx, MTXBuf + 0x40 * MTXBufNum);
            Hu3DObjQueue(hmf, 0, MTXBuf + 0x40 * (MTXBufNum++), viewMtx);

            return;
        }

        if (hmf->motion != 0) {
            Hu3DMotionExec(hmf, hmf->motionTime, hmf->motion, 1);
            if (hmf->nextMotion != 0) {
                Hu3DMotionBlendExec(hmf, hmf->nextMotionTime, hmf->blendRate);
            }
            if (hmf->layerMotion != 0) {
                Hu3DMotionExec(hmf, hmf->layerMotionTime, hmf->layerMotion, 0);
            }
        }

        if (hmf->nodes == (HmfNodeData*) -1) {
            if (hmf->hierNum != 0) {
                Hu3DHierDraw(hmf, 0);
                if (Hu3DMtxBufNum <= MTXBufNum) {
                    osSyncPrintf("Mtx Over\n");
                }
            }
        } else if (hmf->nodeNum != 0) {
            Hu3DNodeDraw(hmf, 0);
            if (Hu3DMtxBufNum <= MTXBufNum) {
                osSyncPrintf("Mtx Over\n");
            }
        }
    }
}

// Copy a 4x4 matrix.
void Hu3DMtxCopy(Matrix4f dst, Matrix4f src) {
    dst[0][0] = src[0][0];
    dst[0][1] = src[0][1];
    dst[0][2] = src[0][2];
    dst[0][3] = src[0][3];
    dst[1][0] = src[1][0];
    dst[1][1] = src[1][1];
    dst[1][2] = src[1][2];
    dst[1][3] = src[1][3];
    dst[2][0] = src[2][0];
    dst[2][1] = src[2][1];
    dst[2][2] = src[2][2];
    dst[2][3] = src[2][3];
    dst[3][0] = src[3][0];
    dst[3][1] = src[3][1];
    dst[3][2] = src[3][2];
    dst[3][3] = src[3][3];
}

// Walk a sibling/child hierarchy, computing matrices and queuing objects.
void Hu3DHierDraw(HmfData* hmf, s16 idx) {
    HmfHierNode* joint;
    s16 pushed;
    s16 scaled;
    s16 objNo;
    Matrix4f mtx;
    Matrix4f scaleMtx;

    joint = &hmf->hier[idx];
    objNo = joint->objNo;
    scaled = 0;
    pushed = 0;

    if (hmf->motion == 0) {
        MtxMult(joint->mtx, Hu3DMtxStack[0], mtx);
        pushed = 1;
    } else {
        HuMtxIdentF(mtx);
        if (joint->pos.x != 0.0f || joint->pos.y != 0.0f || joint->pos.z != 0.0f) {
            MtxTranslate(mtx, joint->pos.x, joint->pos.y, joint->pos.z);
            pushed = 1;
        }
        if (joint->rot.x != 0.0f || joint->rot.y != 0.0f || joint->rot.z != 0.0f) {
            MtxRotate(mtx, joint->rot.x, joint->rot.y, joint->rot.z);
            pushed = 1;
        }
        if (joint->baseScale.x != 1.0f || joint->baseScale.y != 1.0f || joint->baseScale.z != 1.0f) {
            MtxScale(mtx, joint->baseScale.x, joint->baseScale.y, joint->baseScale.z);
            HuMtxIdentF(scaleMtx);
            MtxScale(scaleMtx, joint->baseScale.x, joint->baseScale.y, joint->baseScale.z);
            Hu3DScaleMtxStackNo++;
            MtxMult(scaleMtx, D_800F3FE0[Hu3DScaleMtxStackNo], D_800F3FE0[Hu3DScaleMtxStackNo + 1]);
            scaled = 1;
            pushed = 1;
        }
        if (pushed != 0) {
            Hu3DMtxStackNo++;
            MtxMult(mtx, D_800F5480[Hu3DMtxStackNo], D_800F5480[Hu3DMtxStackNo + 1]);
        }
        MtxMult(Hu3DMtxStack[Hu3DMtxStackNo], Hu3DMtxStack[0], mtx);
    }

    if (objNo >= 0) {
        if (joint->hmf->objs[objNo].attr & 0x70000000) {
            Hu3DBillboardMtxGet(joint->hmf, objNo, mtx, scaleMtx);
            MtxMult(Hu3DScaleMtxStack[Hu3DScaleMtxStackNo], scaleMtx, mtx);
        }

        Hu3DStatNodeFaceNum += hmf->objs[objNo].faceNum;
        HuMtxF2L(mtx, MTXBuf + 0x40 * MTXBufNum);
        Hu3DObjQueue(joint->hmf, objNo, MTXBuf + 0x40 * MTXBufNum, mtx);
        MTXBufNum++;
    }

    if (joint->child != 0) {
        Hu3DHierDraw(hmf, idx + joint->child);
    }

    if (pushed != 0) {
        Hu3DMtxStackNo--;
    }

    if (scaled != 0) {
        Hu3DScaleMtxStackNo--;
    }

    if (objNo >= 0 && joint->hmf == hmf) {
        if (hmf->objs[objNo].linkHmf != 0) {
            Hu3DHierDraw(hmf->objs[objNo].linkHmf, 0);
        }
    }

    if (joint->next != 0) {
        Hu3DHierDraw(hmf, idx + joint->next);
    }
}

// Walk a node tree, computing matrices and queuing objects.
void Hu3DNodeDraw(HmfData* hmf, s32 idx) {
    HmfNodeData* node;
    s16 childNum;
    s16 child;
    s16 pushed;
    s16 scaled;
    s16 mtxNo;
    Matrix4f mtx;
    Matrix4f scaleMtx;
    s16 i;

    node = &hmf->nodes[idx & 0x7FFF];
    scaled = 0;
    pushed = 0;

    if (hmf->motion == 0) {
        MtxMult(node->mtx, Hu3DMtxStack[0], mtx);
        if (node->baseScale.x != 1.0f || node->baseScale.y != 1.0f || node->baseScale.z != 1.0f) {
            HuMtxScaleF(scaleMtx, node->baseScale.x, node->baseScale.y, node->baseScale.z);
            Hu3DScaleMtxStackNo++;
            MtxMult(scaleMtx, D_800F3FE0[Hu3DScaleMtxStackNo], D_800F3FE0[Hu3DScaleMtxStackNo + 1]);
            scaled = 1;
        }
    } else {
        if (node->pos.x != 0.0f || node->pos.y != 0.0f || node->pos.z != 0.0f) {
            if (pushed != 0) {
                MtxTranslate(mtx, node->pos.x, node->pos.y, node->pos.z);
            } else {
                HuMtxTransF(mtx, node->pos.x, node->pos.y, node->pos.z);
            }
            pushed = 1;
        }
        if (node->rot.x != 0.0f || node->rot.y != 0.0f || node->rot.z != 0.0f) {
            if (pushed != 0) {
                MtxRotate(mtx, node->rot.x, node->rot.y, node->rot.z);
            } else {
                HuMtxRotXYZF(&mtx[0], node->rot.x, node->rot.y, node->rot.z);
            }
            pushed = 1;
        }
        if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f) {
            if (pushed != 0) {
                MtxScale(mtx, node->scale.x, node->scale.y, node->scale.z);
            } else {
                HuMtxScaleF(mtx, node->scale.x, node->scale.y, node->scale.z);
            }
            HuMtxScaleF(scaleMtx, node->scale.x, node->scale.y, node->scale.z);
            Hu3DScaleMtxStackNo++;
            MtxMult(scaleMtx, D_800F3FE0[Hu3DScaleMtxStackNo], D_800F3FE0[Hu3DScaleMtxStackNo + 1]);
            scaled = 1;
            pushed = 1;
        }
        if (pushed != 0) {
            Hu3DMtxStackNo++;
            MtxMult(mtx, D_800F5480[Hu3DMtxStackNo], D_800F5480[Hu3DMtxStackNo + 1]);
        }
        MtxMult(Hu3DMtxStack[Hu3DMtxStackNo], Hu3DMtxStack[0], mtx);
    }

    HuMtxF2L(mtx, MTXBufNum * 0x40 + MTXBuf);
    mtxNo = MTXBufNum++;

    childNum = node->childNum;
    for (i = 0; i < childNum; i++) {
        child = node->children[i];
        if (child & 0x8000) {
            if (child != -1) {
                Hu3DNodeDraw(hmf, child & 0x7FFF);
            }
        } else {
            if (node->hmf->objs[child].attr & 0x70000000) {
                Hu3DBillboardMtxGet(node->hmf, child, mtx, scaleMtx);
                MtxMult(Hu3DScaleMtxStack[Hu3DScaleMtxStackNo], scaleMtx, mtx);
                HuMtxF2L(mtx, MTXBufNum * 0x40 + MTXBuf);
                mtxNo = MTXBufNum++;
            }
            Hu3DStatNodeFaceNum += hmf->objs[child].faceNum;
            Hu3DObjQueue(node->hmf, child, mtxNo * 0x40 + MTXBuf, mtx);
            if (hmf->objs[child].linkHmf != NULL) {
                if (hmf == node->hmf) {
                    Hu3DNodeDraw(hmf->objs[child].linkHmf, 0);
                }
            }
        }
    }

    if (pushed != 0) {
        Hu3DMtxStackNo--;
    }

    if (scaled != 0) {
        Hu3DScaleMtxStackNo--;
    }
}

// Draw one queued object: render state, then its display list. Highlight objects are drawn twice: first plain, then with the highlight on top.
void Hu3DObjDraw(HmfData* hmf, s16 objNo) {
    HmfObjData* obj;
    s32 attr;

    if (hmf->objs[objNo].attr & 0x06000000) {
        if (Hu3DModelAttrCur != 0) {
            Hu3DObjStateSet(hmf, hmf->objs[objNo].attr & ~0x06000000, objNo);

            gSPSegment(gMainGfxPos++, 0x01, osVirtualToPhysical(hmf->vtxBuf[Hu3DBufNo]));
            gSPDisplayList(gMainGfxPos++, hmf->dispList[objNo]);

            Hu3DObjStateSet(hmf, hmf->objs[objNo].attr, objNo);

            gSPSegment(gMainGfxPos++, 0x01, osVirtualToPhysical(Hu3DVtxBuf));

            Hu3DObjBuild(hmf, objNo);
            return;
        }

        attr = hmf->objs[objNo].attr;
        hmf->objs[objNo].attr &= ~0x06000000;

        gSPSegment(gMainGfxPos++, 0x01, osVirtualToPhysical(Hu3DVtxBuf));

        Hu3DObjDraw(hmf, objNo);

        hmf->objs[objNo].attr = attr;
    }

    obj = &hmf->objs[objNo];

    Hu3DObjStateSet(hmf, obj->attr, objNo);

    if (obj->attr & 0x40000) {
        HmfAnimSetSegments(hmf);
    }

    if (obj->tpLvl != -1 || (hmf->colorMotion != NULL && hmf->materials[obj->matNo].attr & 4)) {
        HmfMaterial* mat = &hmf->materials[obj->matNo];
        gDPSetPrimColor(gMainGfxPos++, 0, 0, mat->ambCol.r, mat->ambCol.g, mat->ambCol.b, obj->tpLvl);
    }

    if (Hu3DModelAttrCur & 0x10000) {
        gDPSetEnvColor(gMainGfxPos++, hmf->envR, hmf->envG, hmf->envB, hmf->envA);
        gDPSetPrimColor(gMainGfxPos++, 0, 0, hmf->primR, hmf->primG, hmf->primB, hmf->primA);
    }

    if (Hu3DModelAttrCur & 1) {
        if (hmf->dispList[objNo] == NULL) {
            return;
        }
        gSPSegment(gMainGfxPos++, 0x01, osVirtualToPhysical(hmf->vtxBuf[Hu3DBufNo]));
        gSPDisplayList(gMainGfxPos++, hmf->dispList[objNo]);
    } else {
        gSPSegment(gMainGfxPos++, 0x01, osVirtualToPhysical(Hu3DVtxBuf));
        Hu3DObjBuild(hmf, objNo);
    }

    if (gMainGfxPos >= &Hu3DGfxStart[Hu3DGfxBufNum * 8]) {
        osSyncPrintf("GfxMax Over\n");
    }
}

// Queue an object using a fixed point matrix only.
void Hu3DObjQueueMtx(HmfData *hmfAddr, s16 objIdx, Mtx *mtx) {
    f32 mtxCopy[4][4];

    HuMtxL2F(mtxCopy, mtx);
    Hu3DObjQueue(hmfAddr, objIdx, mtx, mtxCopy);
}

// Add an object to the draw list of its microcode. Flagged objects are sorted by distance.
void Hu3DObjQueue(HmfData *hmf, s16 objIdx, void *mtx, Matrix4f mf) {
    s16 ucode;
    u32 flags;
    s16 index;
    s16 cur;
    f32 depth;
    f32 x;
    f32 y;
    f32 z;
    HmfSortEntry *entries;
    HmfSortEntry *entry;

    ucode = hmf->sortNo;
    index = Hu3DSortListNumTbl[ucode];
    if (index >= Hu3DSortListSizeTbl[ucode]) {
        osSyncPrintf("Model Object Entry Over!! UCODE%d\n", ucode);
        return;
    }
    entries = Hu3DSortList[ucode];
    if (hmf->objs[objIdx].attr & 0x81210000) {
        x = mf[3][0];
        y = mf[3][1];
        z = mf[3][2];
        depth = x * x + y * y + z * z;
        if (depth != 0.0f) {
            depth = kmc_sqrtf(depth);
        } else {
            depth = 0.0f;
        }
        flags = hmf->objs[objIdx].attr;
        if (flags & 0x80010000) {
            depth = 100000.0f - depth;
        } else if (!(flags & 0x01000000)) {
            depth = -depth;
        }
        for (cur = entries[0].next; entries[cur].next != 0; cur = entries[cur].next) {
            if (depth < entries[cur].dist) {
                break;
            }
        }
    } else {
        cur = entries[0].next;
        depth = 0.0f;
    }
    hmf->objs[objIdx].sortNo = index;
    cur = entries[cur].prev;
    entry = &entries[index];
    entry->prev = cur;
    entry->next = entries[cur].next;
    entries[cur].next = index;
    entries[entry->next].prev = index;
    Hu3DSortListNumTbl[ucode]++;
    entry->mtx = mtx;
    entry->hmf = hmf;
    entry->objNo = objIdx;
    entry->modelAttr = Hu3DModelAttrCur;
    entry->dist = depth;
    entry->objAttr = hmf->objs[objIdx].attr;
    Hu3DStatFaceNum += hmf->objs[objIdx].faceNum;
}

// Draw the sorted lists for one camera. Returns where the last graphics task starts.
Gfx* Hu3DSortListDraw(s16 cameraNo, Gfx* setup, Gfx* init) {
    HmfSortEntry* entry;
    Gfx* start;
    s32 flush;
    s16 entryNo;
    s16 proc;
    s16 drawn;
    u8 colR;
    u8 colG;
    u8 colB;
    s16 i;
    s16 j;
    s16 k;

    proc = HuProfGfxSampleStart(0, 0, 230);
    start = gMainGfxPos;

    if (init != 0) {
        gSPDisplayList(gMainGfxPos++, init);
    }

    flush = (Hu3DSortCameraNo != 0);

    HmfLightExec(cameraNo);

    colR = Hu3DLightP->l.col[0];
    colG = Hu3DLightP->l.col[1];
    colB = Hu3DLightP->l.col[2];

    for (i = 0, drawn = 0; i < 8; i++) {
        if (Hu3DSortListNumTbl[i] == 2) {
            continue;
        }

        if (flush != 0) {
            gDPFullSync(gMainGfxPos++);
            gSPEndDisplayList(gMainGfxPos++);
            HuGfxTaskQueue(start, Hu3DSortCameraNo, 0, NULL, 0);
            start = gMainGfxPos;
        }

        Hu3DCamScissorApply(cameraNo, &gMainGfxPos);

        drawn++;
        flush = 1;
        Hu3DSortCameraNo = i;

        gSPDisplayList(gMainGfxPos++, setup);

        Hu3DRenderModeLast = 0xFFFFFFFF;
        Hu3DCombineCur = 0xFFFFFFFF;
        Hu3DObjFlagsLast = 0xFFFFFFFF;
        Hu3DTexLast = NULL;

        gSPNumLights(gMainGfxPos++, Hu3DLightWork.maxNo);

        for (j = 1; j < Hu3DLightWork.maxNo + 1; j++) {
            gSPLight(gMainGfxPos++, Hu3DLightP + j, j);
        }

        gSPLight(gMainGfxPos++, Hu3DLightP, Hu3DLightWork.maxNo + 1);

        Hu3DObjDitherModeLast = 255;
        Hu3DShadeModeLast = 255;
        Hu3DFilterModeLast = 255;

        Hu3DClipRatioApply();

        entryNo = Hu3DSortList[i]->next;
        for (k = 2; k < Hu3DSortListNumTbl[i]; k++) {
            entry = &Hu3DSortList[i][entryNo];

            Hu3DLightColR = colR;
            Hu3DLightColG = colG;
            Hu3DLightColB = colB;
            Hu3DAmbColB = 0;
            Hu3DAmbColG = 0;
            Hu3DAmbColR = 0;

            Hu3DLightColorApply(&gMainGfxPos, Hu3DLightWork.maxNo + 1, (Hu3DLightColR << 0x18) + (Hu3DLightColG << 0x10) + (Hu3DLightColB << 8));
            Hu3DLightColorApply(&gMainGfxPos, 1, 0);
            Hu3DFilterShadeSet(entry->objAttr);

            gSPMatrix(gMainGfxPos++, osVirtualToPhysical(entry->mtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

            Hu3DModelAttrCur = entry->modelAttr;
            Hu3DObjDraw(entry->hmf, entry->objNo);

            entryNo = entry->next;
            if (Hu3DSortList[i][entryNo].next == 0) {
                break;
            }
        }
    }

    if (drawn == 0) {
        gSPDisplayList(gMainGfxPos++, setup);
        gSPNumLights(gMainGfxPos++, Hu3DLightWork.maxNo);

        for (j = 1; j < Hu3DLightWork.maxNo + 1; j++) {
            gSPLight(gMainGfxPos++, Hu3DLightP + j, j);
        }

        gSPLight(gMainGfxPos++, Hu3DLightP, Hu3DLightWork.maxNo + 1);
    }

    HuProfGfxSampleEnd(proc);

    return start;
}

// Write the display list and vertices of one object from its faces.
void Hu3DObjBuild(HmfData* hmf, s16 idx) {
    s16 n;
    s16 lit;
    s16 prevLit;
    s16 j;
    s16 s;
    s16 t;
    s16 tw;
    s16 th;
    s16 vi;
    s32 attr;
    s16 faceNum;
    HmfMaterial* prevMat;
    HmfTexAttr* prevTex;
    Color_RGB8* color;
    HmfFace* face;
    HmfTexAttr* tex;
    HmfMaterial* mat;
    HmfBatchPoly* poly;
    HmfVtx* v;
    HmfSrcVtx* srcVtx;
    s16 i;

    Hu3DObjAttrCur = &hmf->objs[idx];
    faceNum = Hu3DObjAttrCur->faceNum;
    Hu3DBatchPolyNum = 0;
    Hu3DVtxStart = Hu3DVtxNum;
    face = Hu3DObjAttrCur->faces;
    prevMat = &hmf->materials[face->matNo];
    attr = Hu3DObjAttrCur->attr &= ~0x00040000;

    if ((Hu3DModelAttrCur & 0x2001) == 0x2001) {
        Hu3DObjBBoxVtxAdd(hmf, idx);
    }

    prevLit = lit = face->vtxNum & 0x80;
    if (lit != 0) {
        gSPClearGeometryMode(gMainGfxPos++, G_LIGHTING);
    } else {
        gSPSetGeometryMode(gMainGfxPos++, G_LIGHTING);
    }

    if (face->texNo >= 0) {
        prevTex = &hmf->texAttrs[face->texNo];
    } else {
        prevTex = (HmfTexAttr*) -1;
    }

    for (i = 0; i < faceNum; i++) {
        face = &hmf->objs[idx].faces[i];
        if (face->vtxNum >= 3) {
            mat = &hmf->materials[face->matNo];

            if (face->texNo >= 0) {
                tex = &hmf->texAttrs[face->texNo];
            } else {
                tex = (HmfTexAttr*) -1;
            }

            lit = face->vtxNum & 0x80;

            if (Hu3DVtxNum - Hu3DVtxStart >= 29 || prevMat != mat || prevTex != tex || Hu3DBatchPolyNum >= 48 || lit != prevLit) {
                prevMat = mat;
                prevTex = tex;
                Hu3DMaterialSet(hmf, &Hu3DObjAttrCur->attr);
                if (lit != prevLit) {
                    if (lit != 0) {
                        gSPClearGeometryMode(gMainGfxPos++, G_LIGHTING);
                    } else {
                        gSPSetGeometryMode(gMainGfxPos++, G_LIGHTING);
                    }
                    prevLit = lit;
                }
                Hu3DBatchPolyNum = 0;
            }

            poly = &Hu3DPolyBatch[Hu3DBatchPolyNum];
            n = poly->vtxNum = face->vtxNum & 0x7F;

            if (n == 2) {
                continue;
            }

            poly->mat = mat;
            poly->tex = tex;

            if (tex != (HmfTexAttr*) -1) {
                tw = tex->tex->width << 5;
                th = tex->tex->height << 5;
            } else {
                tw = th = 0;
            }

            if (attr & 0x20000) {
                hmf->explodeGroups[Hu3DPolyInfoNo].vtxNum = n;
            }

            for (j = 0; j < n; j++) {
                srcVtx = &hmf->srcVtx[face->vtxNo[j]];

                if (lit != 0) {
                    color = &hmf->materials[face->vtxMatNo[j]].ambCol;
                } else {
                    color = &hmf->srcNrm[face->vtxNo[j]];
                }

                s = face->texS[j] * tw;
                t = face->texT[j] * th;

                v = &Hu3DVtxBuf[Hu3DVtxNum - 1];
                if (attr & 0x20000) {
                    hmf->explodeGroups[Hu3DPolyInfoNo].vtxNo[j] = Hu3DVtxNum;
                    vi = Hu3DVtxStart;
                } else {
                    for (vi = Hu3DVtxNum - 1; vi >= Hu3DVtxStart; vi--, v--) {
                        if (v->x == srcVtx->x && v->y == srcVtx->y && v->z == srcVtx->z
                            && (s8) v->col.r == (s8) color->r && (s8) v->col.g == (s8) color->g && (s8) v->col.b == (s8) color->b
                            && v->s == s && v->t == t) {
                            break;
                        }
                    }
                }

                if (vi <= Hu3DVtxStart) {
                    v = &Hu3DVtxBuf[Hu3DVtxNum];
                    v->x = srcVtx->x;
                    v->y = srcVtx->y;
                    v->z = srcVtx->z;
                    v->col.r = color->r;
                    v->col.g = color->g;
                    v->col.b = color->b;
                    v->s = s;
                    v->t = t;
                    v->a = 255;
                    poly->vtxNo[j] = Hu3DVtxNum - Hu3DVtxStart;
                    poly->lit = lit;
                    Hu3DVtxNum++;
                    Hu3DStatVtxNum++;
                } else {
                    Hu3DStatVtxShareNum++;
                    poly->vtxNo[j] = vi - Hu3DVtxStart;
                }
            }

            if (attr & 0x20000) {
                Hu3DPolyInfoNo++;
            }

            Hu3DBatchPolyNum++;
        }
    }

    if (Hu3DVtxNum != Hu3DVtxStart) {
        if (lit != prevLit) {
            if (lit != 0) {
                gSPClearGeometryMode(gMainGfxPos++, G_LIGHTING);
            } else {
                gSPSetGeometryMode(gMainGfxPos++, G_LIGHTING);
            }
        }

        Hu3DMaterialSet(hmf, &Hu3DObjAttrCur->attr);
        gSPSetGeometryMode(gMainGfxPos++, G_LIGHTING);
    }
}

// Set up material and texture for the next batch of faces.
void Hu3DMaterialSet(HmfData* hmf, u32* flags) {
    HmfBatchPoly* p;
    HmfTexEntry* tex2;
    HmfMaterial* mat;
    HmfTexAttr* tex;
    u16 b;
    u16 g;
    u16 r;
    u8* img;
    s32 pal;
    s16 i;

    if (Hu3DBatchPolyNum == 0) {
        return;
    }

    mat = D_800EDA94[0];
    tex = D_800EDA94[1];

    Hu3DRenderModeSet(mat, tex, *flags);

    if (tex == (HmfTexAttr*) -1) {
        if (Hu3DModelAttrCur & 512) {
            r = mat->lightR * Hu3DMatColScale;
            if (r > 255) {
                r = 255;
            }
            g = mat->lightG * Hu3DMatColScale;
            if (g > 255) {
                g = 255;
            }
            b = mat->lightB * Hu3DMatColScale;
            if (b > 255) {
                b = 255;
            }

            if (Hu3DLightColR != r || Hu3DLightColG != g || Hu3DLightColB != b) {
                Hu3DLightColR = r;
                Hu3DLightColG = g;
                Hu3DLightColB = b;
                Hu3DLightColorApply(&gMainGfxPos, Hu3DLightWork.maxNo + 1, (Hu3DLightColR << 24) + (Hu3DLightColG << 16) + (Hu3DLightColB << 8));
            }
        }

        r = mat->ambCol.r * Hu3DAmbColScale;
        if (r > 255) {
            r = 255;
        }
        g = mat->ambCol.g * Hu3DAmbColScale;
        if (g > 255) {
            g = 255;
        }
        b = mat->ambCol.b * Hu3DAmbColScale;
        if (b > 255) {
            b = 255;
        }

        if (Hu3DAmbColR != r || Hu3DAmbColG != g || Hu3DAmbColB != b) {
            Hu3DAmbColR = r;
            Hu3DAmbColG = g;
            Hu3DAmbColB = b;
            Hu3DLightColorApply(&gMainGfxPos, 1, (Hu3DAmbColR << 24) + (Hu3DAmbColG << 16) + (Hu3DAmbColB << 8));
        }
    } else {
        switch (tex->type) {
            case 42:
            case 43:
                r = mat->lightR * Hu3DMatColScale;
                if (r > 255) {
                    r = 255;
                }
                g = mat->lightG * Hu3DMatColScale;
                if (g > 255) {
                    g = 255;
                }
                b = mat->lightB * Hu3DMatColScale;
                if (b > 255) {
                    b = 255;
                }
                break;
            case 41:
                r = Hu3DMatColScale * 255.0f;
                if (r > 255) {
                    r = 255;
                }
                g = b = r;
                break;
        }

        if ((Hu3DModelAttrCur & 0x200) && (Hu3DLightColR != r || Hu3DLightColG != g || Hu3DLightColB != b)) {
            Hu3DLightColR = r;
            Hu3DLightColG = g;
            Hu3DLightColB = b;
            Hu3DLightColorApply(&gMainGfxPos, Hu3DLightWork.maxNo + 1, (Hu3DLightColR << 24) + (Hu3DLightColG << 16) + (Hu3DLightColB << 8));
        }

        switch (tex->type) {
            case 43:
                r = tex->colR * Hu3DAmbColScale;
                if (r > 255) {
                    r = 255;
                }
                g = tex->colG * Hu3DAmbColScale;
                if (g > 255) {
                    g = 255;
                }
                b = tex->colB * Hu3DAmbColScale;
                if (b > 255) {
                    b = 255;
                }
                break;
            case 41:
                r = Hu3DAmbColScale * 255.0f;
                if (r > 255) {
                    r = 255;
                }
                b = r;
                g = b;
                break;
            default:
                r = mat->ambCol.r * Hu3DAmbColScale;
                if (r > 255) {
                    r = 255;
                }
                g = mat->ambCol.g * Hu3DAmbColScale;
                if (g > 255) {
                    g = 255;
                }
                b = mat->ambCol.b * Hu3DAmbColScale;
                if (b > 255) {
                    b = 255;
                }
                break;
        }

        if (Hu3DAmbColR != r || Hu3DAmbColG != g || Hu3DAmbColB != b) {
            Hu3DAmbColR = r;
            Hu3DAmbColG = g;
            Hu3DAmbColB = b;
            Hu3DLightColorApply(&gMainGfxPos, 1, (Hu3DAmbColR << 24) + (Hu3DAmbColG << 16) + (Hu3DAmbColB << 8));
        }

        if (tex->tex->img != Hu3DTexLast && !(*flags & 0x0E000000)) {
            totalMatCnt++;
            tex2 = tex->tex;
            Hu3DTexLast = tex2->img;

            if (tex->imgSeg != -1) {
                img = (u8*) (tex->imgSeg << 24);
                *flags |= 0x40000;
            } else {
                img = tex2->img;
            }

            if (tex2->fmt != 2) {
                gDPSetTextureLUT(gMainGfxPos++, G_TT_NONE);

                if (tex2->siz != 0) {
                    switch (tex2->siz) {
                        case G_IM_SIZ_16b:
                            Hu3DTexLoadSiz = G_IM_SIZ_16b_LOAD_BLOCK;
                            Hu3DTexLoadIncr = G_IM_SIZ_16b_INCR;
                            Hu3DTexSizBytes = G_IM_SIZ_16b_BYTES;
                            Hu3DTexLineBytes = G_IM_SIZ_16b_LINE_BYTES;
                            Hu3DTexLoadShift = G_IM_SIZ_16b_SHIFT;
                            break;
                        case G_IM_SIZ_8b:
                            Hu3DTexLoadSiz = G_IM_SIZ_8b_LOAD_BLOCK;
                            Hu3DTexLoadIncr = G_IM_SIZ_8b_INCR;
                            Hu3DTexSizBytes = G_IM_SIZ_8b_BYTES;
                            Hu3DTexLineBytes = G_IM_SIZ_8b_LINE_BYTES;
                            Hu3DTexLoadShift = G_IM_SIZ_8b_SHIFT;
                            break;
                        case G_IM_SIZ_4b:
                            Hu3DTexLoadSiz = G_IM_SIZ_4b_LOAD_BLOCK;
                            Hu3DTexLoadIncr = G_IM_SIZ_4b_INCR;
                            Hu3DTexSizBytes = G_IM_SIZ_4b_BYTES;
                            Hu3DTexLineBytes = G_IM_SIZ_4b_LINE_BYTES;
                            Hu3DTexLoadShift = G_IM_SIZ_4b_SHIFT;
                            break;
                        default:
                            Hu3DTexLoadSiz = G_IM_SIZ_32b_LOAD_BLOCK;
                            Hu3DTexLoadIncr = G_IM_SIZ_32b_INCR;
                            Hu3DTexSizBytes = G_IM_SIZ_32b_BYTES;
                            Hu3DTexLineBytes = G_IM_SIZ_32b_LINE_BYTES;
                            Hu3DTexLoadShift = G_IM_SIZ_32b_SHIFT;
                            break;
                    }

                    gDPSetTextureImage(gMainGfxPos++, tex2->fmt, Hu3DTexLoadSiz, 1, img);
                    gDPSetTile(gMainGfxPos++, tex2->fmt, Hu3DTexLoadSiz, 0, 0x0000, G_TX_LOADTILE, 0,
                        tex->wrapT, INTEGER_LOG2(tex2->height), G_TX_NOLOD,
                        tex->wrapS, INTEGER_LOG2(tex2->width), G_TX_NOLOD);
                    gDPLoadSync(gMainGfxPos++);
                    gDPLoadBlock(gMainGfxPos++, G_TX_LOADTILE, 0, 0,
                        ((tex2->width * tex2->height + Hu3DTexLoadIncr) >> Hu3DTexLoadShift) - 1,
                        CALC_DXT(tex2->width, Hu3DTexSizBytes));
                    gDPPipeSync(gMainGfxPos++);
                    gDPSetTile(gMainGfxPos++, tex2->fmt, tex2->siz,
                        (tex2->width * Hu3DTexLineBytes + 7) >> 3, 0x0000, G_TX_RENDERTILE, 0,
                        tex->wrapT, INTEGER_LOG2(tex2->height), G_TX_NOLOD,
                        tex->wrapS, INTEGER_LOG2(tex2->width), G_TX_NOLOD);
                    gDPSetTileSize(gMainGfxPos++, G_TX_RENDERTILE, 0, 0, (tex2->width - 1) * 4, (tex2->height - 1) * 4);
                } else if (tex2->width < 16) {
                    gDPLoadTextureTile_4b(gMainGfxPos++, img, tex2->fmt, tex2->width, tex2->unk_1B,
                        0, 0, tex2->width, tex2->height, 0, tex->wrapS, tex->wrapT,
                        INTEGER_LOG2(tex2->width), INTEGER_LOG2(tex2->height), G_TX_NOLOD, G_TX_NOLOD);
                } else {
                    gDPLoadTextureBlock_4b(gMainGfxPos++, img, tex2->fmt, tex2->width, tex2->height, 0,
                        tex->wrapS, tex->wrapT, INTEGER_LOG2(tex2->width), INTEGER_LOG2(tex2->height),
                        G_TX_NOLOD, G_TX_NOLOD);
                }
            } else {
                gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);

                if (tex->palSeg != -1) {
                    pal = tex->palSeg << 24;
                    *flags |= 0x40000;
                } else {
                    pal = tex2->palette->img;
                }

                if (tex2->palette->numColors < 17) {
                    gDPLoadTLUT_pal16(gMainGfxPos++, 0, pal);

                    if (tex2->width < 16) {
                        gDPLoadTextureTile_4b(gMainGfxPos++, img, tex2->fmt, tex2->width, tex2->unk_1B,
                            0, 0, tex2->width, tex2->height, 0, tex->wrapS, tex->wrapT,
                            INTEGER_LOG2(tex2->width), INTEGER_LOG2(tex2->height), G_TX_NOLOD, G_TX_NOLOD);
                    } else {
                        gDPLoadTextureBlock_4b(gMainGfxPos++, img, tex2->fmt, tex2->width, tex2->height, 0,
                            tex->wrapS, tex->wrapT, INTEGER_LOG2(tex2->width), INTEGER_LOG2(tex2->height),
                            G_TX_NOLOD, G_TX_NOLOD);
                    }
                } else {
                    gDPLoadTLUT_pal256(gMainGfxPos++, pal);

                    if (tex2->width < 8) {
                        gDPLoadTextureTile(gMainGfxPos++, img, tex2->fmt, G_IM_SIZ_8b, tex2->width, tex2->unk_1B,
                            0, 0, tex2->width, tex2->height, 0, tex->wrapS, tex->wrapT,
                            INTEGER_LOG2(tex2->width), INTEGER_LOG2(tex2->height), G_TX_NOLOD, G_TX_NOLOD);
                    } else {
                        gDPLoadTextureBlockYuv(gMainGfxPos++, img, tex2->fmt, G_IM_SIZ_8b, tex2->width, tex2->height, 0,
                            tex->wrapS, tex->wrapT, INTEGER_LOG2(tex2->width), INTEGER_LOG2(tex2->height),
                            G_TX_NOLOD, G_TX_NOLOD);
                    }
                }
            }
        }
    }

    gSPVertex(gMainGfxPos++, Hu3DVtxStart * 16 + 0x01000000, Hu3DVtxNum - Hu3DVtxStart, 0);

    for (i = 0; i < Hu3DBatchPolyNum; i++) {
        p = &Hu3DPolyBatch[i];
        if (p->vtxNum == 3) {
            Hu3DStatTriNum++;
            gSP1Triangle(gMainGfxPos++, p->vtxNo[0], p->vtxNo[1], p->vtxNo[2], 0);
        } else {
            Hu3DStatTriNum += 2;
            gSP1Quadrangle(gMainGfxPos++, p->vtxNo[0], p->vtxNo[1], p->vtxNo[2], p->vtxNo[3], 0);
        }
    }

    Hu3DVtxStart = Hu3DVtxNum;
}

// Add the eight corners of the object's bounding box, used to cull it off screen.
void Hu3DObjBBoxVtxAdd(HmfData* hmf, s16 objNo) {
    HmfVtx* vtx;

    gSPClearGeometryMode(gMainGfxPos++, G_LIGHTING);

    vtx = &Hu3DVtxBuf[Hu3DVtxNum++];
    vtx->x = hmf->objs[objNo].minX;
    vtx->y = hmf->objs[objNo].minY;
    vtx->z = hmf->objs[objNo].minZ;

    vtx = &Hu3DVtxBuf[Hu3DVtxNum++];
    vtx->x = hmf->objs[objNo].minX;
    vtx->y = hmf->objs[objNo].maxY;
    vtx->z = hmf->objs[objNo].minZ;

    vtx = &Hu3DVtxBuf[Hu3DVtxNum++];
    vtx->x = hmf->objs[objNo].maxX;
    vtx->y = hmf->objs[objNo].maxY;
    vtx->z = hmf->objs[objNo].minZ;

    vtx = &Hu3DVtxBuf[Hu3DVtxNum++];
    vtx->x = hmf->objs[objNo].maxX;
    vtx->y = hmf->objs[objNo].minY;
    vtx->z = hmf->objs[objNo].minZ;

    vtx = &Hu3DVtxBuf[Hu3DVtxNum++];
    vtx->x = hmf->objs[objNo].minX;
    vtx->y = hmf->objs[objNo].minY;
    vtx->z = hmf->objs[objNo].maxZ;

    vtx = &Hu3DVtxBuf[Hu3DVtxNum++];
    vtx->x = hmf->objs[objNo].minX;
    vtx->y = hmf->objs[objNo].maxY;
    vtx->z = hmf->objs[objNo].maxZ;

    vtx = &Hu3DVtxBuf[Hu3DVtxNum++];
    vtx->x = hmf->objs[objNo].maxX;
    vtx->y = hmf->objs[objNo].maxY;
    vtx->z = hmf->objs[objNo].maxZ;

    vtx = &Hu3DVtxBuf[Hu3DVtxNum++];
    vtx->x = hmf->objs[objNo].maxX;
    vtx->y = hmf->objs[objNo].minY;
    vtx->z = hmf->objs[objNo].maxZ;

    gSPVertex(gMainGfxPos++, Hu3DVtxStart * 16 + 0x01000000, Hu3DVtxNum - Hu3DVtxStart, 0);

    Hu3DVtxStart = Hu3DVtxNum;

    gSPCullDisplayList(gMainGfxPos++, 0, 7);
}

// Set the render mode for a material.
void Hu3DRenderModeSet(HmfMaterial *mat, HmfTexAttr *tex, u32 flags) {
    u8 mflags;
    s16 zbuf;
    u64 cc;
    u64 om;
    s16 cvg;
    s32 aa;
    Gfx *g;

    mflags = mat->attr;
    if ((Hu3DModelAttrCur & HU3D_ATTR_ZBUF_MASK) == 0x100) {
        zbuf = 0;
    } else {
        zbuf = Hu3DModelAttrCur & HU3D_ATTR_ZBUF_MASK;
    }
    if (flags & 0x6080000) {
        return;
    }
    if (Hu3DModelAttrCur & HU3D_ATTR_BLANK) {
        SET_COMBINE(0, 0, 0, 0, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0);
    } else if (Hu3DModelAttrCur & HU3D_ATTR_COLOR) {
        SET_COMBINE(TEXEL0, ENVIRONMENT, SHADE, PRIMITIVE, 0, 0, 0, TEXEL0,
                    TEXEL0, ENVIRONMENT, SHADE, PRIMITIVE, 0, 0, 0, TEXEL0);
    } else if (flags & HMF_OBJATTR_VTXCOLOR) {
        SET_COMBINE(0, 0, 0, SHADE, 0, 0, 0, SHADE,
                    0, 0, 0, SHADE, 0, 0, 0, SHADE);
    } else if (tex == (HmfTexAttr *)-1) {
        if (mat->attr & 1) {
            SET_COMBINE(0, 0, 0, SHADE, 0, 0, 0, PRIMITIVE,
                        0, 0, 0, SHADE, 0, 0, 0, PRIMITIVE);
        } else if (!Hu3DFogF) {
            SET_COMBINE(0, 0, 0, SHADE, 0, 0, 0, SHADE,
                        0, 0, 0, SHADE, 0, 0, 0, SHADE);
        } else {
            SET_COMBINE(0, 0, 0, SHADE, 0, 0, 0, 1,
                        0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
        }
    } else if (tex->tex->fmt == G_IM_FMT_IA) {
        if (!Hu3DFogF) {
            SET_COMBINE(TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0,
                        TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0);
        } else {
            SET_COMBINE(TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0,
                        0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
        }
        mflags |= 1;
    } else if (tex->tex->fmt == G_IM_FMT_I) {
        if (!Hu3DFogF) {
            SET_COMBINE(0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0,
                        0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
        } else {
            SET_COMBINE(0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0,
                        0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
        }
        mflags |= 1;
    } else if (tex->tex->siz == G_IM_SIZ_32b) {
        if (!Hu3DFogF) {
            SET_COMBINE(TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0,
                        TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0);
        } else {
            SET_COMBINE(TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0,
                        0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
        }
        mflags |= 1;
    } else if (mflags & 1) {
        if (!Hu3DFogF) {
            SET_COMBINE(TEXEL0, 0, SHADE, 0, 0, TEXEL0, PRIMITIVE, TEXEL0,
                        TEXEL0, 0, SHADE, 0, 0, TEXEL0, PRIMITIVE, TEXEL0);
        } else {
            SET_COMBINE(TEXEL0, 0, SHADE, 0, 0, TEXEL0, PRIMITIVE, TEXEL0,
                        0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
        }
    } else {
        if (!Hu3DFogF) {
            SET_COMBINE(TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0,
                        TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0);
        } else {
            SET_COMBINE(TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0,
                        0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
        }
    }
    // Only send what changed since the last material.
    if (Hu3DCombineCur != cc) {
        gDPPipeSync(gMainGfxPos++);
        Hu3DCombineCur = cc;
        g = gMainGfxPos++;
        g->words.w0 = cc >> 32;
        g->words.w1 = cc;
    }
    // The level of antialiasing.
    aa = Hu3DModelAttrCur & HU3D_ATTR_AA_MASK;
    if (aa == HU3D_ATTR_AA_FULL) {
        cvg = IM_RD | AA_EN;
    } else if (aa == HU3D_ATTR_AA_EDGE) {
        cvg = AA_EN;
    } else {
        cvg = 0;
    }
    if (Hu3DModelAttrCur & HU3D_ATTR_BLANK) {
        om = RM_OPA(FORCE_BL | CVG_X_ALPHA | CVG_DST_SAVE | CLR_ON_CVG | IM_RD | Z_UPD | Z_CMP, 0);
    } else if (flags & HMF_OBJATTR_CUTOUT) {
        gDPSetBlendColor(gMainGfxPos++, 0, 0, 0, 1);
        gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
        if (!(mflags & 4)) {
            gDPSetPrimColor(gMainGfxPos++, 0, 0, mat->ambCol.r, mat->ambCol.g, mat->ambCol.b, mat->tpLvl);
        }
        om = tex == (HmfTexAttr *)-1 ? RM_XLU(IM_RD | Z_UPD | Z_CMP | AA_EN, G_AC_DITHER)
                                     : RM_XLU(ALPHA_CVG_SEL | CVG_X_ALPHA | IM_RD | Z_UPD | Z_CMP | AA_EN, G_AC_DITHER);
        Hu3DRenderModeLast = 0;
    } else if (flags & HMF_OBJATTR_VTXCOLOR) {
        om = RM_XLU(FORCE_BL | ALPHA_CVG_SEL | CVG_X_ALPHA | ZMODE_XLU | IM_RD | Z_CMP | AA_EN, 0);
    } else if ((s32)flags < 0) {
        if (mflags & 1) {
            gDPSetBlendColor(gMainGfxPos++, 0, 0, 0, 1);
            gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
            if (!(mflags & 4)) {
                gDPSetPrimColor(gMainGfxPos++, 0, 0, mat->ambCol.r, mat->ambCol.g, mat->ambCol.b, mat->tpLvl);
            }
            if (!Hu3DFogF) {
                om = RM_XLU(FORCE_BL | ZMODE_DEC | CVG_DST_WRAP | CLR_ON_CVG | IM_RD | Z_CMP | AA_EN, 0);
            } else {
                om = RM_FOG_XLU(FORCE_BL | ZMODE_DEC | CVG_DST_WRAP | CLR_ON_CVG | IM_RD | Z_CMP | AA_EN, 0);
            }
        } else {
            gDPSetAlphaCompare(gMainGfxPos++, G_AC_NONE);
            if (!Hu3DFogF) {
                om = RM_OPA(ALPHA_CVG_SEL | CVG_X_ALPHA | ZMODE_DEC | CVG_DST_WRAP | Z_CMP, cvg);
            } else {
                om = RM_FOG_OPA(ALPHA_CVG_SEL | CVG_X_ALPHA | ZMODE_DEC | CVG_DST_WRAP | Z_CMP, cvg);
            }
        }
        Hu3DObjAttrCur->matNo = (u8)mat->no;
    } else if (mflags & 1) {
        gDPSetBlendColor(gMainGfxPos++, 0, 0, 0, 1);
        gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
        if (!(mflags & 4)) {
            gDPSetPrimColor(gMainGfxPos++, 0, 0, mat->ambCol.r, mat->ambCol.g, mat->ambCol.b, mat->tpLvl);
        }
        if (cvg != 0) {
            cvg |= CVG_DST_WRAP | CLR_ON_CVG;
        } else {
            cvg |= CVG_DST_FULL;
        }
        if (zbuf) {
            if (!Hu3DFogF) {
                om = RM_XLU(FORCE_BL | ZMODE_XLU | IM_RD | Z_CMP, cvg);
            } else {
                om = RM_FOG_XLU(FORCE_BL | ZMODE_XLU | IM_RD | Z_CMP, cvg);
            }
        } else {
            if (!Hu3DFogF) {
                om = RM_XLU(FORCE_BL | IM_RD, cvg);
            } else {
                om = RM_FOG_XLU(FORCE_BL | IM_RD, cvg);
            }
        }
        Hu3DObjAttrCur->matNo = (u8)mat->no;
    } else {
        gDPSetAlphaCompare(gMainGfxPos++, G_AC_NONE);
        if (tex == (HmfTexAttr *)-1) {
            if (cvg == 0) {
                cvg |= CVG_DST_FULL;
            }
            if (zbuf) {
                if (!Hu3DFogF) {
                    om = RM_OPA(ALPHA_CVG_SEL | Z_UPD | Z_CMP, cvg);
                } else {
                    om = RM_FOG_OPA(ALPHA_CVG_SEL | Z_UPD | Z_CMP, cvg);
                }
            } else {
                if (!Hu3DFogF) {
                    om = RM_OPA(ALPHA_CVG_SEL, cvg);
                } else {
                    om = RM_FOG_OPA(ALPHA_CVG_SEL, cvg);
                }
            }
        } else if (Hu3DModelAttrCur & HU3D_ATTR_TEX_OPAQUE) {
            if (cvg == 0) {
                cvg |= CVG_DST_FULL;
            }
            if (zbuf) {
                if (!Hu3DFogF) {
                    om = RM_OPA(ALPHA_CVG_SEL | Z_UPD | Z_CMP, cvg);
                } else {
                    om = RM_FOG_OPA(ALPHA_CVG_SEL | Z_UPD | Z_CMP, cvg);
                }
            } else {
                if (!Hu3DFogF) {
                    om = RM_OPA(ALPHA_CVG_SEL, cvg);
                } else {
                    om = RM_FOG_OPA(ALPHA_CVG_SEL, cvg);
                }
            }
        } else {
            if (zbuf) {
                if (!Hu3DFogF) {
                    om = RM_OPA(ALPHA_CVG_SEL | CVG_X_ALPHA | Z_UPD | Z_CMP | AA_EN, cvg);
                } else {
                    om = RM_FOG_OPA(ALPHA_CVG_SEL | CVG_X_ALPHA | Z_UPD | Z_CMP | AA_EN, cvg);
                }
            } else {
                if (!Hu3DFogF) {
                    om = RM_PASS(FORCE_BL | ALPHA_CVG_SEL | CVG_X_ALPHA | AA_EN, cvg);
                } else {
                    om = RM_FOG_PASS(FORCE_BL | ALPHA_CVG_SEL | CVG_X_ALPHA | AA_EN, cvg);
                }
            }
        }
    }
    if (Hu3DRenderModeLast != om) {
        gDPPipeSync(gMainGfxPos++);
        gSPSetOtherMode(gMainGfxPos++, G_SETOTHERMODE_L, G_MDSFT_RENDERMODE, 29, om);
        Hu3DRenderModeLast = om;
    }
}

// Set texture filter and shading when they change.
void Hu3DFilterShadeSet(u16 flags) {
    u8 mode;

    mode = (flags >> 7) & 3;
    if (mode != Hu3DFilterModeLast) {
        Hu3DFilterModeLast = mode;
        gDPSetTextureFilter(gMainGfxPos++, G_TF_POINT | Hu3DFilterModeTbl[mode]);
    }

    if (Hu3DShadeModeCur != Hu3DShadeModeLast) {
        Hu3DShadeModeLast = Hu3DShadeModeCur;
        if (Hu3DShadeModeCur == 0) {
            gSPSetGeometryMode(gMainGfxPos++, G_SHADING_SMOOTH);
        } else {
            gSPClearGeometryMode(gMainGfxPos++, G_SHADING_SMOOTH);
        }
    }

    mode = (flags >> 9) & 3;
    if (mode != Hu3DObjDitherModeLast) {
        Hu3DObjDitherModeLast = mode;
        switch (mode) {
            case 0:
                gDPSetColorDither(gMainGfxPos++, G_CD_DISABLE);
                break;
            case 1:
                gDPSetColorDither(gMainGfxPos++, G_CD_NOISE);
                break;
            case 2:
                gDPSetColorDither(gMainGfxPos++, G_CD_BAYER);
                break;
            case 3:
                gDPSetColorDither(gMainGfxPos++, G_CD_MAGICSQ);
                break;
            }
    }

    if (Hu3DFogF != 0) {
        gSPFogFactor(gMainGfxPos++, 500 * 256 / (Hu3DFogMax - Hu3DFogMin), (500 - Hu3DFogMin) * 256 / (Hu3DFogMax - Hu3DFogMin));
        gDPSetFogColor(gMainGfxPos++, Hu3DFogColR, Hu3DFogColG, Hu3DFogColB, 255);
    }
}

// Set the clip ratio.
void Hu3DClipRatioApply(void) {
    gMoveWd(gMainGfxPos++, G_MW_CLIP, G_MWO_CLIP_RNX, *(Hu3DClipRatioIdx * 2 + &Hu3DClipRatioTbl[0]));
    gMoveWd(gMainGfxPos++, G_MW_CLIP, G_MWO_CLIP_RNY, *(Hu3DClipRatioIdx * 2 + &Hu3DClipRatioTbl[0]));
    gMoveWd(gMainGfxPos++, G_MW_CLIP, G_MWO_CLIP_RPX, *(Hu3DClipRatioIdx * 2 + &Hu3DClipRatioTbl[1]));
    gMoveWd(gMainGfxPos++, G_MW_CLIP, G_MWO_CLIP_RPY, *(Hu3DClipRatioIdx * 2 + &Hu3DClipRatioTbl[1]));
}

// Set the render state for an object's flags, if they changed.
void Hu3DObjStateSet(HmfData* hmfAddr, s32 flags, s16 objIdx) {
    if (Hu3DObjFlagsLast != flags || flags & 0x0E000000) {
        Hu3DObjFlagsLast = flags;

        gSPDisplayList(gMainGfxPos++, Hu3DObjStateDL);

        if (flags & 0x2000) {
            gSPSetGeometryMode(gMainGfxPos++, G_CULL_BACK);
        }

        if (Hu3DFogF != 0) {
            gDPSetCycleType(gMainGfxPos++, G_CYC_2CYCLE);
            gSPSetGeometryMode(gMainGfxPos++, G_FOG);
        }

        if (flags & 0x06000000) {
            Hu3DHiliteSet(hmfAddr, objIdx);
        } else if (flags & 0x08000000) {
            Hu3DReflectSet(hmfAddr, objIdx);
        }
    }
}

// Set up reflection mapping with the object's or model's texture.
void Hu3DReflectSet(HmfData* hmf, s16 index) {
    Mtx mtx;
    HmfTexEntry* tex;

    if (hmf->objs[index].texNo != 255) {
        gDPPipeSync(gMainGfxPos++);

        guLookAtReflect(&mtx, &Hu3DFrameCur->lookat, 0, 40.0f, 200.0f, 0, 0, 0, 0, -1.0f, 0);

        gSPLookAt(gMainGfxPos++, &Hu3DFrameCur->lookat);
        gSPTexture(gMainGfxPos++, 1984, 1984, 0, G_TX_RENDERTILE, G_ON);

        if (hmf->reflectTex == 0) {
            tex = hmf->texAttrs[hmf->objs[index].texNo].tex;
        } else {
            tex = hmf->reflectTex;
        }

        Hu3DTexLoad(tex, 0, 0);

        gSPSetGeometryMode(gMainGfxPos++, G_LIGHTING | G_TEXTURE_GEN);
    }
}

// Load a texture and its palette.
void Hu3DTexLoad(HmfTexEntry* tex, s32 cms, s32 cmt) {
    if (tex->fmt != 2) {
        gDPSetTextureLUT(gMainGfxPos++, G_TT_NONE);

        switch (tex->siz) {
            case G_IM_SIZ_16b:
                Hu3DTexLoadSiz = G_IM_SIZ_16b_LOAD_BLOCK;
                Hu3DTexLoadIncr = G_IM_SIZ_16b_INCR;
                Hu3DTexSizBytes = G_IM_SIZ_16b_BYTES;
                Hu3DTexLineBytes = G_IM_SIZ_16b_LINE_BYTES;
                Hu3DTexLoadShift = G_IM_SIZ_16b_SHIFT;
                break;
            case G_IM_SIZ_8b:
                Hu3DTexLoadSiz = G_IM_SIZ_8b_LOAD_BLOCK;
                Hu3DTexLoadIncr = G_IM_SIZ_8b_INCR;
                Hu3DTexSizBytes = G_IM_SIZ_8b_BYTES;
                Hu3DTexLineBytes = G_IM_SIZ_8b_LINE_BYTES;
                Hu3DTexLoadShift = G_IM_SIZ_8b_SHIFT;
                break;
            case G_IM_SIZ_4b:
                Hu3DTexLoadSiz = G_IM_SIZ_4b_LOAD_BLOCK;
                Hu3DTexLoadIncr = G_IM_SIZ_4b_INCR;
                Hu3DTexSizBytes = G_IM_SIZ_4b_BYTES;
                Hu3DTexLineBytes = G_IM_SIZ_4b_LINE_BYTES;
                Hu3DTexLoadShift = G_IM_SIZ_4b_SHIFT;
                break;
            default:
                Hu3DTexLoadSiz = G_IM_SIZ_32b_LOAD_BLOCK;
                Hu3DTexLoadIncr = G_IM_SIZ_32b_INCR;
                Hu3DTexSizBytes = G_IM_SIZ_32b_BYTES;
                Hu3DTexLineBytes = G_IM_SIZ_32b_LINE_BYTES;
                Hu3DTexLoadShift = G_IM_SIZ_32b_SHIFT;
                break;
        }

        gDPSetTextureImage(gMainGfxPos++, tex->fmt, Hu3DTexLoadSiz, 1, tex->img);
        gDPSetTile(gMainGfxPos++, tex->fmt, Hu3DTexLoadSiz, 0, 0x0000, G_TX_LOADTILE, 0,
            cmt, INTEGER_LOG2(tex->height), G_TX_NOLOD, cms, INTEGER_LOG2(tex->width), G_TX_NOLOD);
        gDPLoadSync(gMainGfxPos++);
        gDPLoadBlock(gMainGfxPos++, G_TX_LOADTILE, 0, 0,
            ((tex->width * tex->height + Hu3DTexLoadIncr) >> Hu3DTexLoadShift) - 1,
            CALC_DXT(tex->width, Hu3DTexSizBytes));
        gDPPipeSync(gMainGfxPos++);
        gDPSetTile(gMainGfxPos++, tex->fmt, tex->siz, (tex->width * Hu3DTexLineBytes + 7) >> 3, 0x0000, G_TX_RENDERTILE, 0,
            cmt, INTEGER_LOG2(tex->height), G_TX_NOLOD, cms, INTEGER_LOG2(tex->width), G_TX_NOLOD);
        gDPSetTileSize(gMainGfxPos++, G_TX_RENDERTILE, 0, 0, (tex->width - 1) * 4, (tex->height - 1) * 4);
    } else {
        gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);

        if (tex->palette->numColors < 17) {
            gDPLoadTLUT_pal16(gMainGfxPos++, 0, tex->palette->img);
            gDPLoadTextureBlock_4b(gMainGfxPos++, tex->img, tex->fmt, tex->width, tex->height, 0,
                cms, cmt, INTEGER_LOG2(tex->width), INTEGER_LOG2(tex->height), 0, 0);
        } else {
            gDPLoadTLUT_pal256(gMainGfxPos++, tex->palette->img);
            gDPLoadTextureBlockYuv(gMainGfxPos++, tex->img, tex->fmt, G_IM_SIZ_8b, tex->width, tex->height, 0,
                cms, cmt, INTEGER_LOG2(tex->width), INTEGER_LOG2(tex->height), 0, 0);
        }
    }
}
// Set up a highlight from the current light and camera.
void Hu3DHiliteSet(HmfData* hmf, s16 index) {
    HmfMaterial* mat;
    s32 timg;
    Mtx mtx;

    gDPPipeSync(gMainGfxPos++);
    guLookAtHilite(&mtx, &Hu3DFrameCur->lookat, &Hu3DFrameCur->hilite,
        Hu3DCameraCur->pos.x, Hu3DCameraCur->pos.y, Hu3DCameraCur->pos.z,
        Hu3DCameraCur->at.x, Hu3DCameraCur->at.y, Hu3DCameraCur->at.z,
        Hu3DCameraCur->up.x, Hu3DCameraCur->up.y, Hu3DCameraCur->up.z, 0, 0, 115.0f, 0, 0, 115.0f, 32, 32);
    gSPLookAt(gMainGfxPos++, &Hu3DFrameCur->lookat);

    mat =  &hmf->materials[hmf->objs[index].faces->matNo];
    gDPSetPrimColor(gMainGfxPos++, 0, 0, mat->hiliteR, mat->hiliteG, mat->hiliteB, 255);
    gDPSetEnvColor(gMainGfxPos++, 64, 64, 64, 128);
    gSPDisplayList(gMainGfxPos++, Hu3DHiliteDL);

    timg = (s32) Hu3DHiliteTexTbl[(hmf->objs[index].attr >> 25) % 4 - 1];
    gDPLoadTextureBlock(gMainGfxPos++, timg, G_IM_FMT_IA, G_IM_SIZ_8b, 32, 32, 0,
        G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetTileSize(gMainGfxPos++, G_TX_RENDERTILE, Hu3DFrameCur->hilite.h.x1, Hu3DFrameCur->hilite.h.y1,
        Hu3DFrameCur->hilite.h.x1 + 124, Hu3DFrameCur->hilite.h.y1 + 124);

    if (hmf->objs[index].attr & 0x10000) {
        gDPSetRenderMode(gMainGfxPos++, G_RM_ZB_CLD_SURF, G_RM_ZB_CLD_SURF2);
    } else {
        gDPSetRenderMode(gMainGfxPos++, G_RM_ZB_OVL_SURF, G_RM_ZB_OVL_SURF2);
    }

    Hu3DTexLast = NULL;
    Hu3DRenderModeLast = 0xFFFFFFFF;
    Hu3DCombineCur = 0xFFFFFFFF;
}

// For a billboard object, give the matrix that keeps only the translation. Returns 0 for other objects.
s32 Hu3DBillboardMtxGet(HmfData* hmf, s16 objIdx, Matrix4f mtx, Matrix4f out) {
    if (!(hmf->objs[objIdx].attr & 0x70000000)) {
        return 0;
    }

    MtxReset(mtx, out);
    return 1;
}

int abs(int value);

// 1 if the ball around an object is inside the view of the camera. Unused in the game.
s32 Hu3DObjCullCheck(HmfData *hmf, s16 objNo, Matrix4f mtx) {
    s32 size;
    f32 distance;
    s16 *min;
    s16 *max;
    f32 sizeX;
    f32 sizeY;
    f32 sizeZ;
    f32 x;
    f32 y;
    f32 z;
    f32 radius;
    f32 height;
    f32 slope;
    f32 width;

    min = (s16 *) ((u8 *) &hmf->objs[objNo] + 0x4A);
    max = (s16 *) ((u8 *) &hmf->objs[objNo] + 0x50);
    size = abs(min[0]);
    sizeX = ABS_LESS(size, max[0]) ? max[0] : min[0];
    size = abs(min[1]);
    sizeY = ABS_LESS(size, max[1]) ? max[1] : min[1];
    size = abs(min[2]);
    sizeZ = ABS_LESS(size, max[2]) ? max[2] : min[2];
    radius = kmc_sqrtf(sizeX * sizeX + sizeY * sizeY + sizeZ * sizeZ);
    x = mtx[3][0];
    y = mtx[3][1];
    z = -mtx[3][2];
    if (z + radius < Hu3DCameraCur->near || z - radius > Hu3DCameraCur->far) {
        return 0;
    }
    slope = sindf(Hu3DCameraCur->fov / 2.0f) / cosdf(Hu3DCameraCur->fov / 2.0f);
    height = slope * z;
    width = height * 1.3333334f;
    if (x < 0.0f) {
        x += radius;
    } else {
        x -= radius;
    }
    if (y < 0.0f) {
        y += radius;
    } else {
        y -= radius;
    }
    distance = x;
    if (distance < 0.0f) {
        distance = -distance;
    }
    if ((width < 0.0f) ? (distance < -width) : (distance < width)) {
        distance = y;
        if (distance < 0.0f) {
            distance = -distance;
        }
        if ((height < 0.0f) ? (distance < -height) : (distance < height)) {
            return 1;
        }
    }
    return 0;
}

// Matrix of one entry in a sibling/child hierarchy.
void Hu3DHierMtxGet(HmfData *hmf, s16 target, f32 (*out)[4]) {
    Hu3DMtxStackNo = 0;
    guMtxIdentF(Hu3DMtxStack[0]);
    if (hmf->nodes == (HmfNodeData *)-1 && hmf->hierNum != 0) {
        Hu3DHierMtxSearch(hmf, 0, target);
        Hu3DMtxCopy(out, Hu3DMtxStack[Hu3DMtxStackNo]);
    }
}

// Search for Hu3DHierMtxGet. Returns 0 when the target was reached.
s32 Hu3DHierMtxSearch(HmfData *hmf, s16 idx, s16 target) {
    f32 mtx[4][4];
    HmfHierNode *joint = &hmf->hier[idx];
    s8 pushed = 0;

    guMtxIdentF(mtx);
    if (joint->basePos.x != 0.0f || joint->basePos.y != 0.0f || joint->basePos.z != 0.0f) {
        MtxTranslate(mtx, joint->basePos.x, joint->basePos.y, joint->basePos.z);
        pushed = 1;
    }
    if (joint->baseRot.x != 0.0f || joint->baseRot.y != 0.0f || joint->baseRot.z != 0.0f) {
        MtxRotate(mtx, joint->baseRot.x, joint->baseRot.y, joint->baseRot.z);
        pushed = 1;
    }
    if (joint->baseScale.x != 1.0f || joint->baseScale.y != 1.0f || joint->baseScale.z != 1.0f) {
        MtxScale(mtx, joint->baseScale.x, joint->baseScale.y, joint->baseScale.z);
        pushed = 1;
    }
    if (pushed) {
        Hu3DMtxStackNo++;
        MtxMult(mtx, Hu3DMtxStack[Hu3DMtxStackNo - 1], Hu3DMtxStack[Hu3DMtxStackNo]);
    }
    if (target == idx) {
        return 0;
    }
    if (joint->child != 0 && Hu3DHierMtxSearch(hmf, idx + joint->child, target) == 0) {
        return 0;
    }
    if (pushed) {
        Hu3DMtxStackNo--;
    }
    if (joint->next != 0 && Hu3DHierMtxSearch(hmf, idx + joint->next, target) == 0) {
        return 0;
    }
    return 1;
}

// Index of the object with this name, or -1.
s16 Hu3DObjIndexGet(HmfData* hmf, char* name) {
    s16 id;
    s16 i;

    id = HmfStringHash(name);
    for (i = 0; i < hmf->objNum; i++) {
        if (hmf->objs[i].nameHash == id) {
            break;
        }
    }

    if (i == hmf->objNum) {
        osSyncPrintf("Can't find ObjName %s\n", name);
        return -1;
    }

    return i;
}

void Hu3DObjReplace(HmfData *hmf, s16 objNo, HmfData *other);

// Hu3DObjReplace with the object given by name.
void Hu3DObjReplaceByName(HmfData *hmf, const char *name, HmfData *other) {
    s16 index = Hu3DObjIndexGet(hmf, name);

    if (index != -1) {
        Hu3DObjReplace(hmf, index, other);
    }
}

// Point the hierarchy at the object of the same name in another model's data.
void Hu3DObjReplace(HmfData *hmf, s16 objNo, HmfData *other) {
    s16 i;
    s16 nameHash = hmf->objs[objNo].nameHash;

    for (i = 0; i < other->objNum; i++) {
        if (other->objs[i].nameHash == nameHash) {
            break;
        }
    }
    if (i != other->objNum) {
        s16 j;

        for (j = 0; j < hmf->hierNum; j++) {
            HmfHierNode *node = &hmf->hier[j];

            if (node->objNo == objNo) {
                node->hmf = other;
                node->objNo = i;
            }
        }
    }
}

// Update the node matrices without drawing.
void Hu3DModelMtxUpdate(HmfData* hmf) {
    if (hmf->srcVtxNum != 0) {
        Hu3DScaleMtxStackNo = 0;
        Hu3DMtxStackNo = 0;

        HuMtxIdentF(Hu3DMtxStack[0]);
        HuMtxIdentF(Hu3DScaleMtxStack[0]);

        if (hmf->nodes == (HmfNodeData*)-1) {
            if (hmf->hierNum != 0) {
                Hu3DHierMtxUpdate(hmf, 0);
            }
        } else if (hmf->nodeNum != 0) {
            Hu3DNodeMtxUpdate(hmf, 0);
        }
    }
}

// Matrix walk of a sibling/child hierarchy, without drawing.
void Hu3DHierMtxUpdate(HmfData* hmf, s16 idx) {
    HmfHierNode* joint = &hmf->hier[idx];
    s16 scaled = 0;
    s16 pushed = 0;
    Matrix4f mtx;
    Matrix4f scaleMtx;

    HuMtxIdentF(mtx);

    if (hmf->motion == 0) {
        if (joint->basePos.x != 0.0f || joint->basePos.y != 0.0f || joint->basePos.z != 0.0f) {
            MtxTranslate(mtx, joint->basePos.x, joint->basePos.y, joint->basePos.z);
            pushed = 1;
        }

        if (joint->baseRot.x != 0.0f || joint->baseRot.y != 0.0f || joint->baseRot.z != 0.0f) {
            MtxRotate(mtx, joint->baseRot.x, joint->baseRot.y, joint->baseRot.z);
            pushed = 1;
        }
    }

    if (joint->baseScale.x != 1.0f || joint->baseScale.y != 1.0f || joint->baseScale.z != 1.0f) {
        MtxScale(mtx, joint->baseScale.x, joint->baseScale.y, joint->baseScale.z);
        HuMtxIdentF(scaleMtx);
        MtxScale(scaleMtx, joint->baseScale.x, joint->baseScale.y, joint->baseScale.z);

        Hu3DScaleMtxStackNo++;
        MtxMult(scaleMtx, D_800F3FE0[Hu3DScaleMtxStackNo], D_800F3FE0[Hu3DScaleMtxStackNo + 1]);

        scaled = 1;
        pushed = 1;
    }

    if (pushed != 0) {
        Hu3DMtxStackNo++;
        MtxMult(mtx, D_800F5480[Hu3DMtxStackNo], D_800F5480[Hu3DMtxStackNo + 1]);
    }

    Hu3DMtxCopy(joint->mtx, Hu3DMtxStack[Hu3DMtxStackNo]);

    if (joint->child != 0) {
        Hu3DHierMtxUpdate(hmf, idx + joint->child);
    }

    if (pushed) {
        Hu3DMtxStackNo--;
    }

    if (scaled) {
        Hu3DScaleMtxStackNo--;
    }

    if (joint->next != 0) {
        Hu3DHierMtxUpdate(hmf, idx + joint->next);
    }
}

// Matrix walk of a node tree, without drawing.
void Hu3DNodeMtxUpdate(HmfData* hmf, s16 idx) {
    HmfNodeData* node = &hmf->nodes[idx];
    s16 scaled = 0;
    s16 pushed = 0;
    s16 i;
    Matrix4f mtx;
    Matrix4f scaleMtx;

    HuMtxIdentF(mtx);

    if (node->basePos.x != 0.0f || node->basePos.y != 0.0f || node->basePos.z != 0.0f) {
        MtxTranslate(mtx, node->basePos.x, node->basePos.y, node->basePos.z);
        pushed = 1;
    }

    if (node->baseRot.x != 0.0f || node->baseRot.y != 0.0f || node->baseRot.z != 0.0f) {
        MtxRotate(mtx, node->baseRot.x, node->baseRot.y, node->baseRot.z);
        pushed = 1;
    }

    if (node->baseScale.x != 1.0f || node->baseScale.y != 1.0f || node->baseScale.z != 1.0f) {
        MtxScale(mtx, node->baseScale.x, node->baseScale.y, node->baseScale.z);
        HuMtxIdentF(scaleMtx);
        MtxScale(scaleMtx, node->baseScale.x, node->baseScale.y, node->baseScale.z);

        Hu3DScaleMtxStackNo++;
        MtxMult(scaleMtx, D_800F3FE0[Hu3DScaleMtxStackNo], D_800F3FE0[Hu3DScaleMtxStackNo + 1]);

        scaled = 1;
        pushed = 1;
    }

    if (pushed) {
        Hu3DMtxStackNo++;
        MtxMult(mtx, D_800F5480[Hu3DMtxStackNo], D_800F5480[Hu3DMtxStackNo + 1]);
    }

    Hu3DMtxCopy(node->mtx, Hu3DMtxStack[Hu3DMtxStackNo]);

    for (i = 0; i < node->childNum; i++) {
        if ((node->children[i] & 0x8000) && (node->children[i] != -1)) {
            Hu3DNodeMtxUpdate(hmf, node->children[i] & ~0x8000);
        }
    }

    if (pushed) {
        Hu3DMtxStackNo--;
    }

    if (scaled) {
        Hu3DScaleMtxStackNo--;
    }
}

// Set the color of light n.
void Hu3DLightColorApply(Gfx** gfx, s16 n, s32 col) {
    switch (n) {
        case 0:
        case 1:
            gSPLightColor((*gfx)++, LIGHT_1, col);
            break;
        case 2:
            gSPLightColor((*gfx)++, LIGHT_2, col);
            break;
        case 3:
            gSPLightColor((*gfx)++, LIGHT_3, col);
            break;
        case 4:
            gSPLightColor((*gfx)++, LIGHT_4, col);
            break;
        case 5:
            gSPLightColor((*gfx)++, LIGHT_5, col);
            break;
        case 6:
            gSPLightColor((*gfx)++, LIGHT_6, col);
            break;
        case 7:
            gSPLightColor((*gfx)++, LIGHT_7, col);
            break;
        default:
            gSPLightColor((*gfx)++, LIGHT_8, col);
            break;
    }
}
