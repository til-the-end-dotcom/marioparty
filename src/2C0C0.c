#include "common.h"
#include "PR/os.h"
#include "engine/mallocblock.h"

extern u8 *D_800C4174[]; // one before Hu3DHiliteTexTbl

void Hu3DGfxInit(void* (*arg0)(s32), void (*arg1)(void*), u16 arg2, u16 arg3, u16 arg4, u8 arg5) {
    s16 i;

    Hu3DBufNum = arg5;
    Hu3DBufNo = 0;

    HuMemInit(arg0, arg1);

    Hu3DVtxBufNum = arg2;
    Hu3DMtxBufNum = arg4;
    Hu3DGfxBufNum = arg3;

    for (i = 0; i < arg5; i++) {
        Hu3DVtxBufTbl[i] = HuMemAlloc(arg2 * sizeof(HmfVtx));
        Hu3DMtxBufTbl[i] = HuMemAlloc(arg4 * 64);
        Hu3DGfxBufTbl[i] = HuMemAlloc(arg3 * sizeof(Gfx));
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

void Hu3DFrameBufferSwap(void) {
    HuMemCleanUp();

    if (Hu3DInitF != 0) {
        s32 temp_v0 = Hu3DBufNo;

        Hu3DVtxBuf = Hu3DVtxBufTbl[temp_v0];
        MTXBuf = Hu3DMtxBufTbl[temp_v0];
        Hu3DGfxStart = gMainGfxPos = Hu3DGfxBufTbl[temp_v0];
        Hu3DFrameCur = &Hu3DHiliteBuf[temp_v0];

        if (++Hu3DBufNo >= Hu3DBufNum) {
            Hu3DBufNo = 0;
        }

        HmfLightClose(temp_v0);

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

void Hu3DSortListInit(void) {
    HmfSortEntry** temp_v1;
    s16 i;

    for (i = 0; i < UNK_SIZE; i++) {
        Hu3DSortListNumTbl[i] = 2;

        temp_v1 = &Hu3DSortList[i];
        (*temp_v1)->next = 1;
        (*temp_v1 + 1)->prev = 0;
        (*temp_v1 + 1)->next = 0;
        (*temp_v1 + 1)->dist = 200000.0f;
    }
}

const f32 D_800CA8F0 = 0.9f;
const f32 D_800CA8F4 = 1.5f;

void Hu3DModelBuild(HmfData* arg0) {
    HmfVtx* temp_v0;
    HmfVtx* temp_s7;
    Gfx* temp_fp;
    Gfx* var_s4;
    s32 temp_s0;
    s32 temp_s0_2;
    s16 temp_s6;
    s16 i;

    if (arg0->objNum == 0 || arg0->srcVtxNum == 0) {
        return;
    }

    temp_fp = gMainGfxPos;
    temp_s7 = Hu3DVtxBuf;
    temp_s6 = Hu3DVtxNum;

    arg0->dispList = HuMemAllocTag(arg0->objNum * sizeof(Gfx*), Hu3DMallocTag);

    Hu3DVtxBuf = HuMemAlloc(4096 * sizeof(HmfVtx));
    if (Hu3DVtxBuf == NULL) {
        Hu3DVtxBuf = arg0->vtx = (HmfVtx*) 0 + Hu3DVtxNum;
    }

    var_s4 = HuMemAlloc(8192 * sizeof(Gfx));
    if (var_s4 == NULL) {
        var_s4 = gMainGfxPos;
    }

    Hu3DFaceGroupAlloc(arg0);

    Hu3DVtxNum = 0;
    Hu3DPolyInfoNo = 0;

    HmfLightReset();
    Hu3DTexSegmentAssign(arg0);

    for (i = 0; i < arg0->objNum; i++) {
        gMainGfxPos = var_s4;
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

        temp_s0 = arg0->objs[i].attr;

        arg0->objs[i].vtxStart = Hu3DVtxNum;
        arg0->objs[i].polyStart = Hu3DPolyInfoNo;
        arg0->objs[i].attr &= ~0x06000000;

        Hu3DObjBuild(arg0, i);

        if (temp_s0 & 0x06000000) {
            arg0->objs[i].attr |= 0x06000000;
        }

        arg0->objs[i].vtxNum = Hu3DVtxNum - arg0->objs[i].vtxStart;
        arg0->objs[i].polyNum = Hu3DPolyInfoNo - arg0->objs[i].polyStart;

        gSPEndDisplayList(gMainGfxPos++);

        temp_s0_2 = (gMainGfxPos - var_s4) * sizeof(Gfx);
        arg0->dispList[i] = HuMemAllocTag(temp_s0_2, Hu3DMallocTag);
        HuMemCopy(var_s4, arg0->dispList[i], temp_s0_2);
    }

    arg0->vtxNum = Hu3DVtxNum;
    arg0->polyNum = Hu3DPolyInfoNo;

    temp_v0 = HuMemAllocTag(Hu3DVtxNum * sizeof(HmfVtx), Hu3DMallocTag);
    HuMemCopy(Hu3DVtxBuf, temp_v0, Hu3DVtxNum * sizeof(HmfVtx));
    arg0->vtx = temp_v0;

    Hu3DFaceGroupCenterCalc(arg0);

    for (i = 0; i < ARRAY_COUNT(arg0->vtxBuf); i++) {
        arg0->vtxBuf[i] = temp_v0;
    }

    if (Hu3DVtxNum >= 4096) {
        osSyncPrintf("Vertex Over!\n");
    }

    HuMemFree(Hu3DVtxBuf);
    HuMemFree(var_s4);

    Hu3DVtxNum = temp_s6;
    Hu3DVtxBuf = temp_s7;
    gMainGfxPos = temp_fp;
}

void Hu3DFaceGroupAlloc(HmfData* arg0) {
    u16 var_a2;
    s16 var_a3 = 0;
    s16 i;

    for (i = 0, var_a2 = 0; i < arg0->objNum; i++) {
        if (arg0->objs[i].attr & 0x20000) {
            var_a3 = 1;
        }
        var_a2 += arg0->objs[i].faceNum;
    }

    if (var_a3 && arg0->explodeGroups == NULL) {
        arg0->explodeGroups = HuMemAllocTag(var_a2 * sizeof(HmfExplodeGroup), Hu3DMallocTag);
    }
}

void Hu3DFaceGroupCenterCalc(HmfData* arg0) {
    HmfExplodeGroup* var_a3;
    f32 var_f4;
    f32 var_f6;
    f32 var_f8;
    s16* var_a1;
    u16 temp_t2;
    s16 i;
    s16 j;

    if (arg0->explodeGroups == NULL) {
        return;
    }

    var_a3 = arg0->explodeGroups;
    for (i = 0; i < arg0->polyNum; i++, var_a3++) {
        var_a1 = var_a3->vtxNo;
        temp_t2 = var_a3->vtxNum;

        var_f6 = var_f8 = var_f4 = 0.0f;
        for (j = 0; j < temp_t2; j++, var_a1++) {
            var_f6 += arg0->vtx[*var_a1].x;
            var_f8 += arg0->vtx[*var_a1].y;
            var_f4 += arg0->vtx[*var_a1].z;
        }

        var_a3->x = var_f6 / temp_t2;
        var_a3->y = var_f8 / temp_t2;
        var_a3->z = var_f4 / temp_t2;
    }
}

void Hu3DTexSegmentAssign(HmfData* arg0) {
    s16 var_t1 = 4;
    s16 i;
    s16 j;

    for (i = 0; i < arg0->texAttrNum; i++) {
        if (arg0->texAttrs[i].animNo == 255) {
            continue;
        }

        for (j = 0; j < i; j++) {
            if (arg0->texAttrs[i].tex == arg0->texAttrs[j].tex) {
                break;
            }
        }

        if (j != i) {
            arg0->texAttrs[i].imgSeg = arg0->texAttrs[j].imgSeg;
            arg0->texAttrs[i].palSeg = arg0->texAttrs[j].palSeg;
            continue;
        }

        arg0->texAttrs[i].imgSeg = var_t1++;
        if (arg0->texAttrs[i].tex->palette != NULL) {
            arg0->texAttrs[i].palSeg = var_t1++;
        }

        if (var_t1 > 16) {
            osSyncPrintf("Texture Anime Over\n");
            return;
        }
    }
}

void Hu3DModelRebuild(HmfData* arg0) {
    s16 i;

    if (arg0->vtx != NULL) {
        for (i = 0; i < 8; i++) {
            if (arg0->vtx != arg0->vtxBuf[i]) {
                if (arg0->drawnF != 0) {
                    HuMemDelayedFree(arg0->vtxBuf[i]);
                } else {
                    HuMemFree(arg0->vtxBuf[i]);
                }
            }
        }

        if (arg0->drawnF != 0) {
            HuMemDelayedFree(arg0->vtx);
        } else {
            HuMemFree(arg0->vtx);
        }
    }

    if (arg0->dispList != NULL) {
        for (i = 0; i < arg0->objNum; i++) {
            if (arg0->drawnF != 0) {
                HuMemDelayedFree(arg0->dispList[i]);
            } else {
                HuMemFree(arg0->dispList[i]);
            }
        }

        if (arg0->drawnF != 0) {
            HuMemDelayedFree(arg0->dispList);
        } else {
            HuMemFree(arg0->dispList);
        }
    }

    Hu3DModelMemTag = arg0->memTag;
    Hu3DMallocTag = arg0->memTag + 1;

    Hu3DModelBuild(arg0);
}

void Hu3DModelDraw(HmfData* arg0, Matrix4f arg1, Matrix4f arg2) {
    Matrix4f sp10;

    if (arg0->srcVtxNum != 0) {
        Hu3DMtxCopy(Hu3DMtxStack[0], arg1);
        Hu3DMtxStackNo = 1;
        guMtxIdentF(D_800F5500);
        Hu3DScaleMtxStackNo = 0;
        Hu3DMtxCopy(Hu3DScaleMtxStack[0], arg2);

        if (arg0->layer & 4) {
            if (arg0->objs->attr & 0x70000000) {
                Hu3DBillboardMtxGet(arg0, 0, arg1, sp10);
                MtxMult(arg2, sp10, arg1);
            }

            HuMtxF2L(arg1, MTXBuf + 0x40 * MTXBufNum);
            Hu3DObjQueue(arg0, 0, MTXBuf + 0x40 * (MTXBufNum++), arg1);

            return;
        }

        if (arg0->motion != 0) {
            Hu3DMotionExec(arg0, arg0->motionTime, arg0->motion, 1);
            if (arg0->nextMotion != 0) {
                Hu3DMotionBlendExec(arg0, arg0->nextMotionTime, arg0->blendRate);
            }
            if (arg0->layerMotion != 0) {
                Hu3DMotionExec(arg0, arg0->layerMotionTime, arg0->layerMotion, 0);
            }
        }

        if (arg0->nodes == (HmfNodeData*) -1) {
            if (arg0->hierNum != 0) {
                Hu3DHierDraw(arg0, 0);
                if (Hu3DMtxBufNum <= MTXBufNum) {
                    osSyncPrintf("Mtx Over\n");
                }
            }
        } else if (arg0->nodeNum != 0) {
            Hu3DNodeDraw(arg0, 0);
            if (Hu3DMtxBufNum <= MTXBufNum) {
                osSyncPrintf("Mtx Over\n");
            }
        }
    }
}

void Hu3DMtxCopy(Matrix4f arg0, Matrix4f arg1) {
    arg0[0][0] = arg1[0][0];
    arg0[0][1] = arg1[0][1];
    arg0[0][2] = arg1[0][2];
    arg0[0][3] = arg1[0][3];
    arg0[1][0] = arg1[1][0];
    arg0[1][1] = arg1[1][1];
    arg0[1][2] = arg1[1][2];
    arg0[1][3] = arg1[1][3];
    arg0[2][0] = arg1[2][0];
    arg0[2][1] = arg1[2][1];
    arg0[2][2] = arg1[2][2];
    arg0[2][3] = arg1[2][3];
    arg0[3][0] = arg1[3][0];
    arg0[3][1] = arg1[3][1];
    arg0[3][2] = arg1[3][2];
    arg0[3][3] = arg1[3][3];
}

void Hu3DHierDraw(HmfData* arg0, s16 arg1) {
    HmfHierNode* temp_s1;
    s16 var_s3;
    s16 var_s5;
    s16 temp_s4;
    Matrix4f sp10;
    Matrix4f sp50;

    temp_s1 = &arg0->hier[arg1];
    temp_s4 = temp_s1->objNo;
    var_s5 = 0;
    var_s3 = 0;

    if (arg0->motion == 0) {
        MtxMult(temp_s1->mtx, Hu3DMtxStack[0], sp10);
        var_s3 = 1;
    } else {
        HuMtxIdentF(sp10);
        if (temp_s1->pos.x != 0.0f || temp_s1->pos.y != 0.0f || temp_s1->pos.z != 0.0f) {
            MtxTranslate(sp10, temp_s1->pos.x, temp_s1->pos.y, temp_s1->pos.z);
            var_s3 = 1;
        }
        if (temp_s1->rot.x != 0.0f || temp_s1->rot.y != 0.0f || temp_s1->rot.z != 0.0f) {
            MtxRotate(sp10, temp_s1->rot.x, temp_s1->rot.y, temp_s1->rot.z);
            var_s3 = 1;
        }
        if (temp_s1->baseScale.x != 1.0f || temp_s1->baseScale.y != 1.0f || temp_s1->baseScale.z != 1.0f) {
            MtxScale(sp10, temp_s1->baseScale.x, temp_s1->baseScale.y, temp_s1->baseScale.z);
            HuMtxIdentF(sp50);
            MtxScale(sp50, temp_s1->baseScale.x, temp_s1->baseScale.y, temp_s1->baseScale.z);
            Hu3DScaleMtxStackNo++;
            MtxMult(sp50, D_800F3FE0[Hu3DScaleMtxStackNo], D_800F3FE0[Hu3DScaleMtxStackNo + 1]);
            var_s5 = 1;
            var_s3 = 1;
        }
        if (var_s3 != 0) {
            Hu3DMtxStackNo++;
            MtxMult(sp10, D_800F5480[Hu3DMtxStackNo], D_800F5480[Hu3DMtxStackNo + 1]);
        }
        MtxMult(Hu3DMtxStack[Hu3DMtxStackNo], Hu3DMtxStack[0], sp10);
    }

    if (temp_s4 >= 0) {
        if (temp_s1->hmf->objs[temp_s4].attr & 0x70000000) {
            Hu3DBillboardMtxGet(temp_s1->hmf, temp_s4, sp10, sp50);
            MtxMult(Hu3DScaleMtxStack[Hu3DScaleMtxStackNo], sp50, sp10);
        }

        Hu3DStatNodeFaceNum += arg0->objs[temp_s4].faceNum;
        HuMtxF2L(sp10, MTXBuf + 0x40 * MTXBufNum);
        Hu3DObjQueue(temp_s1->hmf, temp_s4, MTXBuf + 0x40 * MTXBufNum, sp10);
        MTXBufNum++;
    }

    if (temp_s1->child != 0) {
        Hu3DHierDraw(arg0, arg1 + temp_s1->child);
    }

    if (var_s3 != 0) {
        Hu3DMtxStackNo--;
    }

    if (var_s5 != 0) {
        Hu3DScaleMtxStackNo--;
    }

    if (temp_s4 >= 0 && temp_s1->hmf == arg0) {
        if (arg0->objs[temp_s4].linkHmf != 0) {
            Hu3DHierDraw(arg0->objs[temp_s4].linkHmf, 0);
        }
    }

    if (temp_s1->next != 0) {
        Hu3DHierDraw(arg0, arg1 + temp_s1->next);
    }
}

void Hu3DNodeDraw(HmfData* arg0, s32 arg1) {
    HmfNodeData* temp_s1;
    s16 temp_v0;
    s16 temp_v1;
    s16 var_s4;
    s16 var_s7;
    s16 var_s3;
    Matrix4f sp10;
    Matrix4f sp50;
    s16 i;

    temp_s1 = &arg0->nodes[arg1 & 0x7FFF];
    var_s7 = 0;
    var_s4 = 0;

    if (arg0->motion == 0) {
        MtxMult(temp_s1->mtx, Hu3DMtxStack[0], sp10);
        if (temp_s1->baseScale.x != 1.0f || temp_s1->baseScale.y != 1.0f || temp_s1->baseScale.z != 1.0f) {
            HuMtxScaleF(sp50, temp_s1->baseScale.x, temp_s1->baseScale.y, temp_s1->baseScale.z);
            Hu3DScaleMtxStackNo++;
            MtxMult(sp50, D_800F3FE0[Hu3DScaleMtxStackNo], D_800F3FE0[Hu3DScaleMtxStackNo + 1]);
            var_s7 = 1;
        }
    } else {
        if (temp_s1->pos.x != 0.0f || temp_s1->pos.y != 0.0f || temp_s1->pos.z != 0.0f) {
            if (var_s4 != 0) {
                MtxTranslate(sp10, temp_s1->pos.x, temp_s1->pos.y, temp_s1->pos.z);
            } else {
                HuMtxTransF(sp10, temp_s1->pos.x, temp_s1->pos.y, temp_s1->pos.z);
            }
            var_s4 = 1;
        }
        if (temp_s1->rot.x != 0.0f || temp_s1->rot.y != 0.0f || temp_s1->rot.z != 0.0f) {
            if (var_s4 != 0) {
                MtxRotate(sp10, temp_s1->rot.x, temp_s1->rot.y, temp_s1->rot.z);
            } else {
                HuMtxRotXYZF(&sp10[0], temp_s1->rot.x, temp_s1->rot.y, temp_s1->rot.z);
            }
            var_s4 = 1;
        }
        if (temp_s1->scale.x != 1.0f || temp_s1->scale.y != 1.0f || temp_s1->scale.z != 1.0f) {
            if (var_s4 != 0) {
                MtxScale(sp10, temp_s1->scale.x, temp_s1->scale.y, temp_s1->scale.z);
            } else {
                HuMtxScaleF(sp10, temp_s1->scale.x, temp_s1->scale.y, temp_s1->scale.z);
            }
            HuMtxScaleF(sp50, temp_s1->scale.x, temp_s1->scale.y, temp_s1->scale.z);
            Hu3DScaleMtxStackNo++;
            MtxMult(sp50, D_800F3FE0[Hu3DScaleMtxStackNo], D_800F3FE0[Hu3DScaleMtxStackNo + 1]);
            var_s7 = 1;
            var_s4 = 1;
        }
        if (var_s4 != 0) {
            Hu3DMtxStackNo++;
            MtxMult(sp10, D_800F5480[Hu3DMtxStackNo], D_800F5480[Hu3DMtxStackNo + 1]);
        }
        MtxMult(Hu3DMtxStack[Hu3DMtxStackNo], Hu3DMtxStack[0], sp10);
    }

    HuMtxF2L(sp10, MTXBufNum * 0x40 + MTXBuf);
    var_s3 = MTXBufNum++;

    temp_v0 = temp_s1->childNum;
    for (i = 0; i < temp_v0; i++) {
        temp_v1 = temp_s1->children[i];
        if (temp_v1 & 0x8000) {
            if (temp_v1 != -1) {
                Hu3DNodeDraw(arg0, temp_v1 & 0x7FFF);
            }
        } else {
            if (temp_s1->hmf->objs[temp_v1].attr & 0x70000000) {
                Hu3DBillboardMtxGet(temp_s1->hmf, temp_v1, sp10, sp50);
                MtxMult(Hu3DScaleMtxStack[Hu3DScaleMtxStackNo], sp50, sp10);
                HuMtxF2L(sp10, MTXBufNum * 0x40 + MTXBuf);
                var_s3 = MTXBufNum++;
            }
            Hu3DStatNodeFaceNum += arg0->objs[temp_v1].faceNum;
            Hu3DObjQueue(temp_s1->hmf, temp_v1, var_s3 * 0x40 + MTXBuf, sp10);
            if (arg0->objs[temp_v1].linkHmf != NULL) {
                if (arg0 == temp_s1->hmf) {
                    Hu3DNodeDraw(arg0->objs[temp_v1].linkHmf, 0);
                }
            }
        }
    }

    if (var_s4 != 0) {
        Hu3DMtxStackNo--;
    }

    if (var_s7 != 0) {
        Hu3DScaleMtxStackNo--;
    }
}

void Hu3DObjDraw(HmfData* arg0, s16 arg1) {
    HmfObjData* temp_s0;
    s32 temp_v1;

    if (arg0->objs[arg1].attr & 0x06000000) {
        if (Hu3DModelAttrCur != 0) {
            Hu3DObjStateSet(arg0, arg0->objs[arg1].attr & ~0x06000000, arg1);

            gSPSegment(gMainGfxPos++, 0x01, osVirtualToPhysical(arg0->vtxBuf[Hu3DBufNo]));
            gSPDisplayList(gMainGfxPos++, arg0->dispList[arg1]);

            Hu3DObjStateSet(arg0, arg0->objs[arg1].attr, arg1);

            gSPSegment(gMainGfxPos++, 0x01, osVirtualToPhysical(Hu3DVtxBuf));

            Hu3DObjBuild(arg0, arg1);
            return;
        }

        temp_v1 = arg0->objs[arg1].attr;
        arg0->objs[arg1].attr &= ~0x06000000;

        gSPSegment(gMainGfxPos++, 0x01, osVirtualToPhysical(Hu3DVtxBuf));

        Hu3DObjDraw(arg0, arg1);

        arg0->objs[arg1].attr = temp_v1;
    }

    temp_s0 = &arg0->objs[arg1];

    Hu3DObjStateSet(arg0, temp_s0->attr, arg1);

    if (temp_s0->attr & 0x40000) {
        HmfAnimSetSegments(arg0);
    }

    if (temp_s0->tpLvl != -1 || (arg0->colorMotion != NULL && arg0->materials[temp_s0->matNo].attr & 4)) {
        HmfMaterial* temp_a0 = &arg0->materials[temp_s0->matNo];
        gDPSetPrimColor(gMainGfxPos++, 0, 0, temp_a0->ambCol.r, temp_a0->ambCol.g, temp_a0->ambCol.b, temp_s0->tpLvl);
    }

    if (Hu3DModelAttrCur & 0x10000) {
        gDPSetEnvColor(gMainGfxPos++, arg0->envR, arg0->envG, arg0->envB, arg0->envA);
        gDPSetPrimColor(gMainGfxPos++, 0, 0, arg0->primR, arg0->primG, arg0->primB, arg0->primA);
    }

    if (Hu3DModelAttrCur & 1) {
        if (arg0->dispList[arg1] == NULL) {
            return;
        }
        gSPSegment(gMainGfxPos++, 0x01, osVirtualToPhysical(arg0->vtxBuf[Hu3DBufNo]));
        gSPDisplayList(gMainGfxPos++, arg0->dispList[arg1]);
    } else {
        gSPSegment(gMainGfxPos++, 0x01, osVirtualToPhysical(Hu3DVtxBuf));
        Hu3DObjBuild(arg0, arg1);
    }

    if (gMainGfxPos >= &Hu3DGfxStart[Hu3DGfxBufNum * 8]) {
        osSyncPrintf("GfxMax Over\n");
    }
}

INCLUDE_ASM("asm/nonmatchings/2C0C0", Hu3DObjQueueMtx);

// Matches without --vr4300mul-off
#ifdef NON_MATCHING
void Hu3DObjQueue(HmfData* arg0, s16 arg1, void* arg2, Matrix4f arg3) {
    f32 temp_f4;
    f32 temp_f0;
    f32 temp_f2;
    f32 var_f12;
    u32 temp_v1;
    s16 temp_v0;
    s16 var_a2;
    s16 temp_s4;
    HmfSortEntry* temp_a0;
    HmfSortEntry* temp_s0;

    temp_s4 = arg0->unk_28;
    temp_v0 = Hu3DSortListNumTbl[temp_s4];

    if (temp_v0 >= Hu3DSortListSizeTbl[temp_s4]) {
        osSyncPrintf(D_800CA938, temp_s4);
        return;
    }

    temp_s0 = Hu3DSortList[temp_s4];

    if (arg0->unk_80[arg1].unk_14 & 0x81210000) {
        temp_f4 = arg3[3][0];
        temp_f0 = arg3[3][1];
        temp_f2 = arg3[3][2];

        var_f12 = SQ(temp_f4) + SQ(temp_f0) + SQ(temp_f2);
        if (var_f12 != 0.0f) {
            var_f12 = kmc_sqrtf(var_f12);
        } else {
            var_f12 = 0.0f;
        }

        temp_v1 = arg0->unk_80[arg1].unk_14;
        if (temp_v1 & 0x80010000) {
            var_f12 = 100000.0f - var_f12;
        } else if (!(temp_v1 & 0x01000000)) {
            var_f12 = -var_f12;
        }

        for (var_a2 = temp_s0->unk_57; temp_s0[var_a2].unk_57 != 0; var_a2 = temp_s0[var_a2].unk_57) {
            if (var_f12 < temp_s0[var_a2].unk_40) {
                break;
            }
        }
    } else {
        var_a2 = temp_s0->unk_57;
        var_f12 = 0.0f;
    }

    arg0->unk_80[arg1].unk_12 = temp_v0;
    var_a2 = temp_s0[var_a2].unk_58;

    temp_a0 = &temp_s0[temp_v0];
    temp_a0->unk_58 = var_a2;
    temp_a0->unk_57 = temp_s0[var_a2].unk_57;

    temp_s0[var_a2].unk_57 = temp_v0;
    temp_s0[temp_a0->unk_57].unk_58 = temp_v0;

    Hu3DSortListNumTbl[temp_s4]++;

    temp_a0->unk_44 = arg2;
    temp_a0->unk_48 = arg0;
    temp_a0->unk_54 = arg1;
    temp_a0->unk_50 = Hu3DModelAttrCur;
    temp_a0->unk_40 = var_f12;
    temp_a0->unk_4C = arg0->unk_80[arg1].unk_14;

    Hu3DStatFaceNum += arg0->unk_80[arg1].unk_04;
}
#else
INCLUDE_ASM("asm/nonmatchings/2C0C0", Hu3DObjQueue);
#endif

Gfx* Hu3DSortListDraw(s16 arg0, Gfx* arg1, Gfx* arg2) {
    HmfSortEntry* temp_s0;
    Gfx* var_s7;
    s32 var_fp;
    s32 var_v1;
    s16 var_a1;
    s16 sp2E;
    s16 sp36;
    u8 sp3F;
    u8 sp47;
    u8 sp4F;
    s16 i;
    s16 j;
    s16 k;

    sp2E = HuProfGfxSampleStart(0, 0, 230);
    var_s7 = gMainGfxPos;

    if (arg2 != 0) {
        gSPDisplayList(gMainGfxPos++, arg2);
    }

    var_fp = (Hu3DSortCameraNo != 0);

    HmfLightExec(arg0);

    sp3F = Hu3DLightP->l.col[0];
    sp47 = Hu3DLightP->l.col[1];
    sp4F = Hu3DLightP->l.col[2];

    for (i = 0, sp36 = 0; i < 8; i++) {
        if (Hu3DSortListNumTbl[i] == 2) {
            continue;
        }

        if (var_fp != 0) {
            gDPFullSync(gMainGfxPos++);
            gSPEndDisplayList(gMainGfxPos++);
            HuGfxTaskQueue(var_s7, Hu3DSortCameraNo, 0, NULL, 0);
            var_s7 = gMainGfxPos;
        }

        Hu3DCamScissorApply(arg0, &gMainGfxPos);

        sp36++;
        var_fp = 1;
        Hu3DSortCameraNo = i;

        gSPDisplayList(gMainGfxPos++, arg1);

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

        var_a1 = Hu3DSortList[i]->next;
        for (k = 2; k < Hu3DSortListNumTbl[i]; k++) {
            temp_s0 = &Hu3DSortList[i][var_a1];

            Hu3DLightColR = sp3F;
            Hu3DLightColG = sp47;
            Hu3DLightColB = sp4F;
            Hu3DAmbColB = 0;
            Hu3DAmbColG = 0;
            Hu3DAmbColR = 0;

            Hu3DLightColorApply(&gMainGfxPos, Hu3DLightWork.maxNo + 1, (Hu3DLightColR << 0x18) + (Hu3DLightColG << 0x10) + (Hu3DLightColB << 8));
            Hu3DLightColorApply(&gMainGfxPos, 1, 0);
            Hu3DFilterShadeSet(temp_s0->objAttr);

            gSPMatrix(gMainGfxPos++, osVirtualToPhysical(temp_s0->mtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

            Hu3DModelAttrCur = temp_s0->modelAttr;
            Hu3DObjDraw(temp_s0->hmf, temp_s0->objNo);

            var_a1 = temp_s0->next;
            if (Hu3DSortList[i][var_a1].next == 0) {
                break;
            }
        }
    }

    if (sp36 == 0) {
        gSPDisplayList(gMainGfxPos++, arg1);
        gSPNumLights(gMainGfxPos++, Hu3DLightWork.maxNo);

        for (j = 1; j < Hu3DLightWork.maxNo + 1; j++) {
            gSPLight(gMainGfxPos++, Hu3DLightP + j, j);
        }

        gSPLight(gMainGfxPos++, Hu3DLightP, Hu3DLightWork.maxNo + 1);
    }

    HuProfGfxSampleEnd(sp2E);

    return var_s7;
}

void Hu3DObjBuild(HmfData* arg0, s16 arg1) {
    s16 temp_v0_2;
    s16 var_s4;
    s16 var_s6;
    s16 var_t1;
    s16 temp_f2;
    s16 temp_f2_2;
    s16 var_a1;
    s16 var_a2;
    s16 var_a1_2;
    s32 temp_v0;
    s16 sp16;
    HmfMaterial* sp1C;
    HmfTexAttr* sp24;
    Color_RGB8* var_a3;
    HmfFace* temp_s1;
    HmfTexAttr* var_s0;
    HmfMaterial* temp_s2;
    HmfBatchPoly* temp_t2;
    HmfVtx* var_a0;
    HmfSrcVtx* temp_t0;
    s16 i;

    Hu3DObjAttrCur = &arg0->objs[arg1];
    sp16 = Hu3DObjAttrCur->faceNum;
    Hu3DBatchPolyNum = 0;
    Hu3DVtxStart = Hu3DVtxNum;
    temp_s1 = Hu3DObjAttrCur->faces;
    sp1C = &arg0->materials[temp_s1->matNo];
    temp_v0 = Hu3DObjAttrCur->attr &= ~0x00040000;

    if ((Hu3DModelAttrCur & 0x2001) == 0x2001) {
        Hu3DObjBBoxVtxAdd(arg0, arg1);
    }

    var_s6 = var_s4 = temp_s1->vtxNum & 0x80;
    if (var_s4 != 0) {
        gSPClearGeometryMode(gMainGfxPos++, G_LIGHTING);
    } else {
        gSPSetGeometryMode(gMainGfxPos++, G_LIGHTING);
    }

    if (temp_s1->texNo >= 0) {
        sp24 = &arg0->texAttrs[temp_s1->texNo];
    } else {
        sp24 = (HmfTexAttr*) -1;
    }

    for (i = 0; i < sp16; i++) {
        temp_s1 = &arg0->objs[arg1].faces[i];
        if (temp_s1->vtxNum >= 3) {
            temp_s2 = &arg0->materials[temp_s1->matNo];

            if (temp_s1->texNo >= 0) {
                var_s0 = &arg0->texAttrs[temp_s1->texNo];
            } else {
                var_s0 = (HmfTexAttr*) -1;
            }

            var_s4 = temp_s1->vtxNum & 0x80;

            if (Hu3DVtxNum - Hu3DVtxStart >= 29 || sp1C != temp_s2 || sp24 != var_s0 || Hu3DBatchPolyNum >= 48 || var_s4 != var_s6) {
                sp1C = temp_s2;
                sp24 = var_s0;
                Hu3DMaterialSet(arg0, &Hu3DObjAttrCur->attr);
                if (var_s4 != var_s6) {
                    if (var_s4 != 0) {
                        gSPClearGeometryMode(gMainGfxPos++, G_LIGHTING);
                    } else {
                        gSPSetGeometryMode(gMainGfxPos++, G_LIGHTING);
                    }
                    var_s6 = var_s4;
                }
                Hu3DBatchPolyNum = 0;
            }

            temp_t2 = &Hu3DPolyBatch[Hu3DBatchPolyNum];
            temp_v0_2 = temp_t2->vtxNum = temp_s1->vtxNum & 0x7F;

            if (temp_v0_2 == 2) {
                continue;
            }

            temp_t2->mat = temp_s2;
            temp_t2->tex = var_s0;

            if (var_s0 != (HmfTexAttr*) -1) {
                var_a1 = var_s0->tex->width << 5;
                var_a2 = var_s0->tex->height << 5;
            } else {
                var_a1 = var_a2 = 0;
            }

            if (temp_v0 & 0x20000) {
                arg0->explodeGroups[Hu3DPolyInfoNo].vtxNum = temp_v0_2;
            }

            for (var_t1 = 0; var_t1 < temp_v0_2; var_t1++) {
                temp_t0 = &arg0->srcVtx[temp_s1->vtxNo[var_t1]];

                if (var_s4 != 0) {
                    var_a3 = &arg0->materials[temp_s1->vtxMatNo[var_t1]].ambCol;
                } else {
                    var_a3 = &arg0->srcNrm[temp_s1->vtxNo[var_t1]];
                }

                temp_f2 = temp_s1->texS[var_t1] * var_a1;
                temp_f2_2 = temp_s1->texT[var_t1] * var_a2;

                var_a0 = &Hu3DVtxBuf[Hu3DVtxNum - 1];
                if (temp_v0 & 0x20000) {
                    arg0->explodeGroups[Hu3DPolyInfoNo].vtxNo[var_t1] = Hu3DVtxNum;
                    var_a1_2 = Hu3DVtxStart;
                } else {
                    for (var_a1_2 = Hu3DVtxNum - 1; var_a1_2 >= Hu3DVtxStart; var_a1_2--, var_a0--) {
                        if (var_a0->x == temp_t0->x && var_a0->y == temp_t0->y && var_a0->z == temp_t0->z
                            && (s8) var_a0->col.r == (s8) var_a3->r && (s8) var_a0->col.g == (s8) var_a3->g && (s8) var_a0->col.b == (s8) var_a3->b
                            && var_a0->s == temp_f2 && var_a0->t == temp_f2_2) {
                            break;
                        }
                    }
                }

                if (var_a1_2 <= Hu3DVtxStart) {
                    var_a0 = &Hu3DVtxBuf[Hu3DVtxNum];
                    var_a0->x = temp_t0->x;
                    var_a0->y = temp_t0->y;
                    var_a0->z = temp_t0->z;
                    var_a0->col.r = var_a3->r;
                    var_a0->col.g = var_a3->g;
                    var_a0->col.b = var_a3->b;
                    var_a0->s = temp_f2;
                    var_a0->t = temp_f2_2;
                    var_a0->a = 255;
                    temp_t2->vtxNo[var_t1] = Hu3DVtxNum - Hu3DVtxStart;
                    temp_t2->lit = var_s4;
                    Hu3DVtxNum++;
                    Hu3DStatVtxNum++;
                } else {
                    Hu3DStatVtxShareNum++;
                    temp_t2->vtxNo[var_t1] = var_a1_2 - Hu3DVtxStart;
                }
            }

            if (temp_v0 & 0x20000) {
                Hu3DPolyInfoNo++;
            }

            Hu3DBatchPolyNum++;
        }
    }

    if (Hu3DVtxNum != Hu3DVtxStart) {
        if (var_s4 != var_s6) {
            if (var_s4 != 0) {
                gSPClearGeometryMode(gMainGfxPos++, G_LIGHTING);
            } else {
                gSPSetGeometryMode(gMainGfxPos++, G_LIGHTING);
            }
        }

        Hu3DMaterialSet(arg0, &Hu3DObjAttrCur->attr);
        gSPSetGeometryMode(gMainGfxPos++, G_LIGHTING);
    }
}

void Hu3DMaterialSet(HmfData* arg0, u32* arg1) {
    HmfBatchPoly* temp_a1;
    HmfTexEntry* temp_a3;
    HmfMaterial* temp_s3;
    HmfTexAttr* temp_s4;
    u16 var_s0;
    u16 var_s1;
    u16 var_s2;
    u8* var_t0;
    s32 var_a0;
    s16 i;

    if (Hu3DBatchPolyNum == 0) {
        return;
    }

    temp_s3 = D_800EDA94[0];
    temp_s4 = D_800EDA94[1];

    Hu3DRenderModeSet(temp_s3, temp_s4, *arg1);

    if (temp_s4 == (HmfTexAttr*) -1) {
        if (Hu3DModelAttrCur & 512) {
            var_s2 = temp_s3->lightR * Hu3DMatColScale;
            if (var_s2 > 255) {
                var_s2 = 255;
            }
            var_s1 = temp_s3->lightG * Hu3DMatColScale;
            if (var_s1 > 255) {
                var_s1 = 255;
            }
            var_s0 = temp_s3->lightB * Hu3DMatColScale;
            if (var_s0 > 255) {
                var_s0 = 255;
            }

            if (Hu3DLightColR != var_s2 || Hu3DLightColG != var_s1 || Hu3DLightColB != var_s0) {
                Hu3DLightColR = var_s2;
                Hu3DLightColG = var_s1;
                Hu3DLightColB = var_s0;
                Hu3DLightColorApply(&gMainGfxPos, Hu3DLightWork.maxNo + 1, (Hu3DLightColR << 24) + (Hu3DLightColG << 16) + (Hu3DLightColB << 8));
            }
        }

        var_s2 = temp_s3->ambCol.r * Hu3DAmbColScale;
        if (var_s2 > 255) {
            var_s2 = 255;
        }
        var_s1 = temp_s3->ambCol.g * Hu3DAmbColScale;
        if (var_s1 > 255) {
            var_s1 = 255;
        }
        var_s0 = temp_s3->ambCol.b * Hu3DAmbColScale;
        if (var_s0 > 255) {
            var_s0 = 255;
        }

        if (Hu3DAmbColR != var_s2 || Hu3DAmbColG != var_s1 || Hu3DAmbColB != var_s0) {
            Hu3DAmbColR = var_s2;
            Hu3DAmbColG = var_s1;
            Hu3DAmbColB = var_s0;
            Hu3DLightColorApply(&gMainGfxPos, 1, (Hu3DAmbColR << 24) + (Hu3DAmbColG << 16) + (Hu3DAmbColB << 8));
        }
    } else {
        switch (temp_s4->type) {
            case 42:
            case 43:
                var_s2 = temp_s3->lightR * Hu3DMatColScale;
                if (var_s2 > 255) {
                    var_s2 = 255;
                }
                var_s1 = temp_s3->lightG * Hu3DMatColScale;
                if (var_s1 > 255) {
                    var_s1 = 255;
                }
                var_s0 = temp_s3->lightB * Hu3DMatColScale;
                if (var_s0 > 255) {
                    var_s0 = 255;
                }
                break;
            case 41:
                var_s2 = Hu3DMatColScale * 255.0f;
                if (var_s2 > 255) {
                    var_s2 = 255;
                }
                var_s1 = var_s0 = var_s2;
                break;
        }

        if ((Hu3DModelAttrCur & 0x200) && (Hu3DLightColR != var_s2 || Hu3DLightColG != var_s1 || Hu3DLightColB != var_s0)) {
            Hu3DLightColR = var_s2;
            Hu3DLightColG = var_s1;
            Hu3DLightColB = var_s0;
            Hu3DLightColorApply(&gMainGfxPos, Hu3DLightWork.maxNo + 1, (Hu3DLightColR << 24) + (Hu3DLightColG << 16) + (Hu3DLightColB << 8));
        }

        switch (temp_s4->type) {
            case 43:
                var_s2 = temp_s4->colR * Hu3DAmbColScale;
                if (var_s2 > 255) {
                    var_s2 = 255;
                }
                var_s1 = temp_s4->colG * Hu3DAmbColScale;
                if (var_s1 > 255) {
                    var_s1 = 255;
                }
                var_s0 = temp_s4->colB * Hu3DAmbColScale;
                if (var_s0 > 255) {
                    var_s0 = 255;
                }
                break;
            case 41:
                var_s2 = Hu3DAmbColScale * 255.0f;
                if (var_s2 > 255) {
                    var_s2 = 255;
                }
                var_s0 = var_s2;
                var_s1 = var_s0;
                break;
            default:
                var_s2 = temp_s3->ambCol.r * Hu3DAmbColScale;
                if (var_s2 > 255) {
                    var_s2 = 255;
                }
                var_s1 = temp_s3->ambCol.g * Hu3DAmbColScale;
                if (var_s1 > 255) {
                    var_s1 = 255;
                }
                var_s0 = temp_s3->ambCol.b * Hu3DAmbColScale;
                if (var_s0 > 255) {
                    var_s0 = 255;
                }
                break;
        }

        if (Hu3DAmbColR != var_s2 || Hu3DAmbColG != var_s1 || Hu3DAmbColB != var_s0) {
            Hu3DAmbColR = var_s2;
            Hu3DAmbColG = var_s1;
            Hu3DAmbColB = var_s0;
            Hu3DLightColorApply(&gMainGfxPos, 1, (Hu3DAmbColR << 24) + (Hu3DAmbColG << 16) + (Hu3DAmbColB << 8));
        }

        if (temp_s4->tex->img != Hu3DTexLast && !(*arg1 & 0x0E000000)) {
            totalMatCnt++;
            temp_a3 = temp_s4->tex;
            Hu3DTexLast = temp_a3->img;

            if (temp_s4->imgSeg != -1) {
                var_t0 = (u8*) (temp_s4->imgSeg << 24);
                *arg1 |= 0x40000;
            } else {
                var_t0 = temp_a3->img;
            }

            if (temp_a3->fmt != 2) {
                gDPSetTextureLUT(gMainGfxPos++, G_TT_NONE);

                if (temp_a3->siz != 0) {
                    switch (temp_a3->siz) {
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

                    gDPSetTextureImage(gMainGfxPos++, temp_a3->fmt, Hu3DTexLoadSiz, 1, var_t0);
                    gDPSetTile(gMainGfxPos++, temp_a3->fmt, Hu3DTexLoadSiz, 0, 0x0000, G_TX_LOADTILE, 0,
                        temp_s4->wrapT, INTEGER_LOG2(temp_a3->height), G_TX_NOLOD,
                        temp_s4->wrapS, INTEGER_LOG2(temp_a3->width), G_TX_NOLOD);
                    gDPLoadSync(gMainGfxPos++);
                    gDPLoadBlock(gMainGfxPos++, G_TX_LOADTILE, 0, 0,
                        ((temp_a3->width * temp_a3->height + Hu3DTexLoadIncr) >> Hu3DTexLoadShift) - 1,
                        CALC_DXT(temp_a3->width, Hu3DTexSizBytes));
                    gDPPipeSync(gMainGfxPos++);
                    gDPSetTile(gMainGfxPos++, temp_a3->fmt, temp_a3->siz,
                        (temp_a3->width * Hu3DTexLineBytes + 7) >> 3, 0x0000, G_TX_RENDERTILE, 0,
                        temp_s4->wrapT, INTEGER_LOG2(temp_a3->height), G_TX_NOLOD,
                        temp_s4->wrapS, INTEGER_LOG2(temp_a3->width), G_TX_NOLOD);
                    gDPSetTileSize(gMainGfxPos++, G_TX_RENDERTILE, 0, 0, (temp_a3->width - 1) * 4, (temp_a3->height - 1) * 4);
                } else if (temp_a3->width < 16) {
                    gDPLoadTextureTile_4b(gMainGfxPos++, var_t0, temp_a3->fmt, temp_a3->width, temp_a3->unk_1B,
                        0, 0, temp_a3->width, temp_a3->height, 0, temp_s4->wrapS, temp_s4->wrapT,
                        INTEGER_LOG2(temp_a3->width), INTEGER_LOG2(temp_a3->height), G_TX_NOLOD, G_TX_NOLOD);
                } else {
                    gDPLoadTextureBlock_4b(gMainGfxPos++, var_t0, temp_a3->fmt, temp_a3->width, temp_a3->height, 0,
                        temp_s4->wrapS, temp_s4->wrapT, INTEGER_LOG2(temp_a3->width), INTEGER_LOG2(temp_a3->height),
                        G_TX_NOLOD, G_TX_NOLOD);
                }
            } else {
                gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);

                if (temp_s4->palSeg != -1) {
                    var_a0 = temp_s4->palSeg << 24;
                    *arg1 |= 0x40000;
                } else {
                    var_a0 = temp_a3->palette->img;
                }

                if (temp_a3->palette->numColors < 17) {
                    gDPLoadTLUT_pal16(gMainGfxPos++, 0, var_a0);

                    if (temp_a3->width < 16) {
                        gDPLoadTextureTile_4b(gMainGfxPos++, var_t0, temp_a3->fmt, temp_a3->width, temp_a3->unk_1B,
                            0, 0, temp_a3->width, temp_a3->height, 0, temp_s4->wrapS, temp_s4->wrapT,
                            INTEGER_LOG2(temp_a3->width), INTEGER_LOG2(temp_a3->height), G_TX_NOLOD, G_TX_NOLOD);
                    } else {
                        gDPLoadTextureBlock_4b(gMainGfxPos++, var_t0, temp_a3->fmt, temp_a3->width, temp_a3->height, 0,
                            temp_s4->wrapS, temp_s4->wrapT, INTEGER_LOG2(temp_a3->width), INTEGER_LOG2(temp_a3->height),
                            G_TX_NOLOD, G_TX_NOLOD);
                    }
                } else {
                    gDPLoadTLUT_pal256(gMainGfxPos++, var_a0);

                    if (temp_a3->width < 8) {
                        gDPLoadTextureTile(gMainGfxPos++, var_t0, temp_a3->fmt, G_IM_SIZ_8b, temp_a3->width, temp_a3->unk_1B,
                            0, 0, temp_a3->width, temp_a3->height, 0, temp_s4->wrapS, temp_s4->wrapT,
                            INTEGER_LOG2(temp_a3->width), INTEGER_LOG2(temp_a3->height), G_TX_NOLOD, G_TX_NOLOD);
                    } else {
                        gDPLoadTextureBlockYuv(gMainGfxPos++, var_t0, temp_a3->fmt, G_IM_SIZ_8b, temp_a3->width, temp_a3->height, 0,
                            temp_s4->wrapS, temp_s4->wrapT, INTEGER_LOG2(temp_a3->width), INTEGER_LOG2(temp_a3->height),
                            G_TX_NOLOD, G_TX_NOLOD);
                    }
                }
            }
        }
    }

    gSPVertex(gMainGfxPos++, Hu3DVtxStart * 16 + 0x01000000, Hu3DVtxNum - Hu3DVtxStart, 0);

    for (i = 0; i < Hu3DBatchPolyNum; i++) {
        temp_a1 = &Hu3DPolyBatch[i];
        if (temp_a1->vtxNum == 3) {
            Hu3DStatTriNum++;
            gSP1Triangle(gMainGfxPos++, temp_a1->vtxNo[0], temp_a1->vtxNo[1], temp_a1->vtxNo[2], 0);
        } else {
            Hu3DStatTriNum += 2;
            gSP1Quadrangle(gMainGfxPos++, temp_a1->vtxNo[0], temp_a1->vtxNo[1], temp_a1->vtxNo[2], temp_a1->vtxNo[3], 0);
        }
    }

    Hu3DVtxStart = Hu3DVtxNum;
}


void Hu3DObjBBoxVtxAdd(HmfData* arg0, s16 arg1) {
    HmfVtx* temp_t2;

    gSPClearGeometryMode(gMainGfxPos++, G_LIGHTING);

    temp_t2 = &Hu3DVtxBuf[Hu3DVtxNum++];
    temp_t2->x = arg0->objs[arg1].minX;
    temp_t2->y = arg0->objs[arg1].minY;
    temp_t2->z = arg0->objs[arg1].minZ;

    temp_t2 = &Hu3DVtxBuf[Hu3DVtxNum++];
    temp_t2->x = arg0->objs[arg1].minX;
    temp_t2->y = arg0->objs[arg1].maxY;
    temp_t2->z = arg0->objs[arg1].minZ;

    temp_t2 = &Hu3DVtxBuf[Hu3DVtxNum++];
    temp_t2->x = arg0->objs[arg1].maxX;
    temp_t2->y = arg0->objs[arg1].maxY;
    temp_t2->z = arg0->objs[arg1].minZ;

    temp_t2 = &Hu3DVtxBuf[Hu3DVtxNum++];
    temp_t2->x = arg0->objs[arg1].maxX;
    temp_t2->y = arg0->objs[arg1].minY;
    temp_t2->z = arg0->objs[arg1].minZ;

    temp_t2 = &Hu3DVtxBuf[Hu3DVtxNum++];
    temp_t2->x = arg0->objs[arg1].minX;
    temp_t2->y = arg0->objs[arg1].minY;
    temp_t2->z = arg0->objs[arg1].maxZ;

    temp_t2 = &Hu3DVtxBuf[Hu3DVtxNum++];
    temp_t2->x = arg0->objs[arg1].minX;
    temp_t2->y = arg0->objs[arg1].maxY;
    temp_t2->z = arg0->objs[arg1].maxZ;

    temp_t2 = &Hu3DVtxBuf[Hu3DVtxNum++];
    temp_t2->x = arg0->objs[arg1].maxX;
    temp_t2->y = arg0->objs[arg1].maxY;
    temp_t2->z = arg0->objs[arg1].maxZ;

    temp_t2 = &Hu3DVtxBuf[Hu3DVtxNum++];
    temp_t2->x = arg0->objs[arg1].maxX;
    temp_t2->y = arg0->objs[arg1].minY;
    temp_t2->z = arg0->objs[arg1].maxZ;

    gSPVertex(gMainGfxPos++, Hu3DVtxStart * 16 + 0x01000000, Hu3DVtxNum - Hu3DVtxStart, 0);

    Hu3DVtxStart = Hu3DVtxNum;

    gSPCullDisplayList(gMainGfxPos++, 0, 7);
}

INCLUDE_ASM("asm/nonmatchings/2C0C0", Hu3DRenderModeSet);

void Hu3DFilterShadeSet(u16 arg0) {
    u8 temp_v1;

    temp_v1 = (arg0 >> 7) & 3;
    if (temp_v1 != Hu3DFilterModeLast) {
        Hu3DFilterModeLast = temp_v1;
        gDPSetTextureFilter(gMainGfxPos++, G_TF_POINT | Hu3DFilterModeTbl[temp_v1]);
    }

    if (Hu3DShadeModeCur != Hu3DShadeModeLast) {
        Hu3DShadeModeLast = Hu3DShadeModeCur;
        if (Hu3DShadeModeCur == 0) {
            gSPSetGeometryMode(gMainGfxPos++, G_SHADING_SMOOTH);
        } else {
            gSPClearGeometryMode(gMainGfxPos++, G_SHADING_SMOOTH);
        }
    }

    temp_v1 = (arg0 >> 9) & 3;
    if (temp_v1 != Hu3DObjDitherModeLast) {
        Hu3DObjDitherModeLast = temp_v1;
        switch (temp_v1) {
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

void Hu3DClipRatioApply(void) {
    gMoveWd(gMainGfxPos++, G_MW_CLIP, G_MWO_CLIP_RNX, *(Hu3DClipRatioIdx * 2 + &Hu3DClipRatioTbl[0]));
    gMoveWd(gMainGfxPos++, G_MW_CLIP, G_MWO_CLIP_RNY, *(Hu3DClipRatioIdx * 2 + &Hu3DClipRatioTbl[0]));
    gMoveWd(gMainGfxPos++, G_MW_CLIP, G_MWO_CLIP_RPX, *(Hu3DClipRatioIdx * 2 + &Hu3DClipRatioTbl[1]));
    gMoveWd(gMainGfxPos++, G_MW_CLIP, G_MWO_CLIP_RPY, *(Hu3DClipRatioIdx * 2 + &Hu3DClipRatioTbl[1]));
}

void Hu3DObjStateSet(HmfData* arg0, s32 arg1, s16 arg2) {
    if (Hu3DObjFlagsLast != arg1 || arg1 & 0x0E000000) {
        Hu3DObjFlagsLast = arg1;

        gSPDisplayList(gMainGfxPos++, Hu3DObjStateDL);

        if (arg1 & 0x2000) {
            gSPSetGeometryMode(gMainGfxPos++, G_CULL_BACK);
        }

        if (Hu3DFogF != 0) {
            gDPSetCycleType(gMainGfxPos++, G_CYC_2CYCLE);
            gSPSetGeometryMode(gMainGfxPos++, G_FOG);
        }

        if (arg1 & 0x06000000) {
            Hu3DHiliteSet(arg0, arg2);
        } else if (arg1 & 0x08000000) {
            Hu3DReflectSet(arg0, arg2);
        }
    }
}

void Hu3DReflectSet(HmfData* arg0, s16 arg1) {
    Mtx sp30;
    HmfTexEntry* var_a0;

    if (arg0->objs[arg1].texNo != 255) {
        gDPPipeSync(gMainGfxPos++);

        guLookAtReflect(&sp30, &Hu3DFrameCur->lookat, 0, 40.0f, 200.0f, 0, 0, 0, 0, -1.0f, 0);

        gSPLookAt(gMainGfxPos++, &Hu3DFrameCur->lookat);
        gSPTexture(gMainGfxPos++, 1984, 1984, 0, G_TX_RENDERTILE, G_ON);

        if (arg0->reflectTex == 0) {
            var_a0 = arg0->texAttrs[arg0->objs[arg1].texNo].tex;
        } else {
            var_a0 = arg0->reflectTex;
        }

        Hu3DTexLoad(var_a0, 0, 0);

        gSPSetGeometryMode(gMainGfxPos++, G_LIGHTING | G_TEXTURE_GEN);
    }
}

void Hu3DTexLoad(HmfTexEntry* arg0, s32 arg1, s32 arg2) {
    if (arg0->fmt != 2) {
        gDPSetTextureLUT(gMainGfxPos++, G_TT_NONE);

        switch (arg0->siz) {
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

        gDPSetTextureImage(gMainGfxPos++, arg0->fmt, Hu3DTexLoadSiz, 1, arg0->img);
        gDPSetTile(gMainGfxPos++, arg0->fmt, Hu3DTexLoadSiz, 0, 0x0000, G_TX_LOADTILE, 0,
            arg2, INTEGER_LOG2(arg0->height), G_TX_NOLOD, arg1, INTEGER_LOG2(arg0->width), G_TX_NOLOD);
        gDPLoadSync(gMainGfxPos++);
        gDPLoadBlock(gMainGfxPos++, G_TX_LOADTILE, 0, 0,
            ((arg0->width * arg0->height + Hu3DTexLoadIncr) >> Hu3DTexLoadShift) - 1,
            CALC_DXT(arg0->width, Hu3DTexSizBytes));
        gDPPipeSync(gMainGfxPos++);
        gDPSetTile(gMainGfxPos++, arg0->fmt, arg0->siz, (arg0->width * Hu3DTexLineBytes + 7) >> 3, 0x0000, G_TX_RENDERTILE, 0,
            arg2, INTEGER_LOG2(arg0->height), G_TX_NOLOD, arg1, INTEGER_LOG2(arg0->width), G_TX_NOLOD);
        gDPSetTileSize(gMainGfxPos++, G_TX_RENDERTILE, 0, 0, (arg0->width - 1) * 4, (arg0->height - 1) * 4);
    } else {
        gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);

        if (arg0->palette->numColors < 17) {
            gDPLoadTLUT_pal16(gMainGfxPos++, 0, arg0->palette->img);
            gDPLoadTextureBlock_4b(gMainGfxPos++, arg0->img, arg0->fmt, arg0->width, arg0->height, 0,
                arg1, arg2, INTEGER_LOG2(arg0->width), INTEGER_LOG2(arg0->height), 0, 0);
        } else {
            gDPLoadTLUT_pal256(gMainGfxPos++, arg0->palette->img);
            gDPLoadTextureBlockYuv(gMainGfxPos++, arg0->img, arg0->fmt, G_IM_SIZ_8b, arg0->width, arg0->height, 0,
                arg1, arg2, INTEGER_LOG2(arg0->width), INTEGER_LOG2(arg0->height), 0, 0);
        }
    }
}
void guLookAtHilite (Mtx*, LookAt*, Hilite*, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
void Hu3DHiliteSet(HmfData* arg0, s16 arg1) {
    HmfMaterial* temp_a0;
    s32 timg;
    Mtx sp50;

    gDPPipeSync(gMainGfxPos++);
    guLookAtHilite(&sp50, &Hu3DFrameCur->lookat, &Hu3DFrameCur->hilite,
        Hu3DCameraCur->pos.x, Hu3DCameraCur->pos.y, Hu3DCameraCur->pos.z,
        Hu3DCameraCur->at.x, Hu3DCameraCur->at.y, Hu3DCameraCur->at.z,
        Hu3DCameraCur->up.x, Hu3DCameraCur->up.y, Hu3DCameraCur->up.z, 0, 0, 115.0f, 0, 0, 115.0f, 32, 32);
    gSPLookAt(gMainGfxPos++, &Hu3DFrameCur->lookat);

    temp_a0 =  &arg0->materials[arg0->objs[arg1].faces->matNo];
    gDPSetPrimColor(gMainGfxPos++, 0, 0, temp_a0->hiliteR, temp_a0->hiliteG, temp_a0->hiliteB, 255);
    gDPSetEnvColor(gMainGfxPos++, 64, 64, 64, 128);
    gSPDisplayList(gMainGfxPos++, Hu3DHiliteDL);

    timg = D_800C4174[(arg0->objs[arg1].attr >> 25) % 4];
    gDPLoadTextureBlock(gMainGfxPos++, timg, G_IM_FMT_IA, G_IM_SIZ_8b, 32, 32, 0,
        G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetTileSize(gMainGfxPos++, G_TX_RENDERTILE, Hu3DFrameCur->hilite.h.x1, Hu3DFrameCur->hilite.h.y1,
        Hu3DFrameCur->hilite.h.x1 + 124, Hu3DFrameCur->hilite.h.y1 + 124);

    if (arg0->objs[arg1].attr & 0x10000) {
        gDPSetRenderMode(gMainGfxPos++, G_RM_ZB_CLD_SURF, G_RM_ZB_CLD_SURF2);
    } else {
        gDPSetRenderMode(gMainGfxPos++, G_RM_ZB_OVL_SURF, G_RM_ZB_OVL_SURF2);
    }

    Hu3DTexLast = NULL;
    Hu3DRenderModeLast = 0xFFFFFFFF;
    Hu3DCombineCur = 0xFFFFFFFF;
}

s32 Hu3DBillboardMtxGet(HmfData* arg0, s16 arg1, Matrix4f arg2, Matrix4f arg3) {
    if (!(arg0->objs[arg1].attr & 0x70000000)) {
        return 0;
    }

    MtxReset(arg2, arg3);
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/2C0C0", Hu3DObjCullCheck);

INCLUDE_ASM("asm/nonmatchings/2C0C0", Hu3DHierMtxGet);

INCLUDE_ASM("asm/nonmatchings/2C0C0", Hu3DHierMtxSearch);

s16 Hu3DObjIndexGet(HmfData* arg0, char* arg1) {
    s16 temp_a1;
    s16 i;

    temp_a1 = HmfStringHash(arg1);
    for (i = 0; i < arg0->objNum; i++) {
        if (arg0->objs[i].nameHash == temp_a1) {
            break;
        }
    }

    if (i == arg0->objNum) {
        osSyncPrintf("Can't find ObjName %s\n", arg1);
        return -1;
    }

    return i;
}

INCLUDE_ASM("asm/nonmatchings/2C0C0", Hu3DObjReplaceByName);

INCLUDE_ASM("asm/nonmatchings/2C0C0", Hu3DObjReplace);

void Hu3DModelMtxUpdate(HmfData* arg0) {
    if (arg0->srcVtxNum != 0) {
        Hu3DScaleMtxStackNo = 0;
        Hu3DMtxStackNo = 0;

        HuMtxIdentF(Hu3DMtxStack[0]);
        HuMtxIdentF(Hu3DScaleMtxStack[0]);

        if (arg0->nodes == (HmfNodeData*)-1) {
            if (arg0->hierNum != 0) {
                Hu3DHierMtxUpdate(arg0, 0);
            }
        } else if (arg0->nodeNum != 0) {
            Hu3DNodeMtxUpdate(arg0, 0);
        }
    }
}

void Hu3DHierMtxUpdate(HmfData* arg0, s16 arg1) {
    HmfHierNode* temp_s1 = &arg0->hier[arg1];
    s16 var_s3 = 0;
    s16 var_s0 = 0;
    Matrix4f sp10;
    Matrix4f sp50;

    HuMtxIdentF(sp10);

    if (arg0->motion == 0) {
        if (temp_s1->basePos.x != 0.0f || temp_s1->basePos.y != 0.0f || temp_s1->basePos.z != 0.0f) {
            MtxTranslate(sp10, temp_s1->basePos.x, temp_s1->basePos.y, temp_s1->basePos.z);
            var_s0 = 1;
        }

        if (temp_s1->baseRot.x != 0.0f || temp_s1->baseRot.y != 0.0f || temp_s1->baseRot.z != 0.0f) {
            MtxRotate(sp10, temp_s1->baseRot.x, temp_s1->baseRot.y, temp_s1->baseRot.z);
            var_s0 = 1;
        }
    }

    if (temp_s1->baseScale.x != 1.0f || temp_s1->baseScale.y != 1.0f || temp_s1->baseScale.z != 1.0f) {
        MtxScale(sp10, temp_s1->baseScale.x, temp_s1->baseScale.y, temp_s1->baseScale.z);
        HuMtxIdentF(sp50);
        MtxScale(sp50, temp_s1->baseScale.x, temp_s1->baseScale.y, temp_s1->baseScale.z);

        Hu3DScaleMtxStackNo++;
        MtxMult(sp50, D_800F3FE0[Hu3DScaleMtxStackNo], D_800F3FE0[Hu3DScaleMtxStackNo + 1]);

        var_s3 = 1;
        var_s0 = 1;
    }

    if (var_s0 != 0) {
        Hu3DMtxStackNo++;
        MtxMult(sp10, D_800F5480[Hu3DMtxStackNo], D_800F5480[Hu3DMtxStackNo + 1]);
    }

    Hu3DMtxCopy(temp_s1->mtx, Hu3DMtxStack[Hu3DMtxStackNo]);

    if (temp_s1->child != 0) {
        Hu3DHierMtxUpdate(arg0, arg1 + temp_s1->child);
    }

    if (var_s0) {
        Hu3DMtxStackNo--;
    }

    if (var_s3) {
        Hu3DScaleMtxStackNo--;
    }

    if (temp_s1->next != 0) {
        Hu3DHierMtxUpdate(arg0, arg1 + temp_s1->next);
    }
}


void Hu3DNodeMtxUpdate(HmfData* arg0, s16 arg1) {
    HmfNodeData* temp_s1 = &arg0->nodes[arg1];
    s16 var_s5 = 0;
    s16 var_s2 = 0;
    s16 i;
    Matrix4f sp10;
    Matrix4f sp50;

    HuMtxIdentF(sp10);

    if (temp_s1->basePos.x != 0.0f || temp_s1->basePos.y != 0.0f || temp_s1->basePos.z != 0.0f) {
        MtxTranslate(sp10, temp_s1->basePos.x, temp_s1->basePos.y, temp_s1->basePos.z);
        var_s2 = 1;
    }

    if (temp_s1->baseRot.x != 0.0f || temp_s1->baseRot.y != 0.0f || temp_s1->baseRot.z != 0.0f) {
        MtxRotate(sp10, temp_s1->baseRot.x, temp_s1->baseRot.y, temp_s1->baseRot.z);
        var_s2 = 1;
    }

    if (temp_s1->baseScale.x != 1.0f || temp_s1->baseScale.y != 1.0f || temp_s1->baseScale.z != 1.0f) {
        MtxScale(sp10, temp_s1->baseScale.x, temp_s1->baseScale.y, temp_s1->baseScale.z);
        HuMtxIdentF(sp50);
        MtxScale(sp50, temp_s1->baseScale.x, temp_s1->baseScale.y, temp_s1->baseScale.z);

        Hu3DScaleMtxStackNo++;
        MtxMult(sp50, D_800F3FE0[Hu3DScaleMtxStackNo], D_800F3FE0[Hu3DScaleMtxStackNo + 1]);

        var_s5 = 1;
        var_s2 = 1;
    }

    if (var_s2) {
        Hu3DMtxStackNo++;
        MtxMult(sp10, D_800F5480[Hu3DMtxStackNo], D_800F5480[Hu3DMtxStackNo + 1]);
    }

    Hu3DMtxCopy(temp_s1->mtx, Hu3DMtxStack[Hu3DMtxStackNo]);

    for (i = 0; i < temp_s1->childNum; i++) {
        if ((temp_s1->children[i] & 0x8000) && (temp_s1->children[i] != -1)) {
            Hu3DNodeMtxUpdate(arg0, temp_s1->children[i] & ~0x8000);
        }
    }

    if (var_s2) {
        Hu3DMtxStackNo--;
    }

    if (var_s5) {
        Hu3DScaleMtxStackNo--;
    }
}

void Hu3DLightColorApply(Gfx** arg0, s16 arg1, s32 arg2) {
    switch (arg1) {
        case 0:
        case 1:
            gSPLightColor((*arg0)++, LIGHT_1, arg2);
            break;
        case 2:
            gSPLightColor((*arg0)++, LIGHT_2, arg2);
            break;
        case 3:
            gSPLightColor((*arg0)++, LIGHT_3, arg2);
            break;
        case 4:
            gSPLightColor((*arg0)++, LIGHT_4, arg2);
            break;
        case 5:
            gSPLightColor((*arg0)++, LIGHT_5, arg2);
            break;
        case 6:
            gSPLightColor((*arg0)++, LIGHT_6, arg2);
            break;
        case 7:
            gSPLightColor((*arg0)++, LIGHT_7, arg2);
            break;
        default:
            gSPLightColor((*arg0)++, LIGHT_8, arg2);
            break;
    }
}
