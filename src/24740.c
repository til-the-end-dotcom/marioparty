#include "common.h"
#include "engine/mallocblock.h"

extern Gfx sHu3DRspInitDL[];
extern Gfx sHu3DRdpInitDL[];

#define qu016(x) ((int)((x) * 65536.0f))

Gfx sHu3DInitDL[] = {
    gsSPDisplayList(sHu3DRspInitDL),
    gsSPDisplayList(sHu3DRdpInitDL),
    gsSPEndDisplayList()
};

Gfx sHu3DCameraDL[] = {
    gsDPPipeSync(),
    gsSPDisplayList(sHu3DInitDL),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPSetGeometryMode(G_ZBUFFER | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH),
    gsDPSetBlendColor(0x00, 0x00, 0x00, 0x00),
    gsDPSetPrimColor(0, 0, 0x00, 0x00, 0x00, 0xFF),
    gsSPTexture(qu016(0.999985), qu016(0.999985), 0, G_TX_RENDERTILE, G_ON),
    gsSPEndDisplayList()
};

Gfx D_800C3408[] = {
    gsDPPipeSync(),
    gsSPDisplayList(sHu3DRspInitDL),
    gsSPDisplayList(sHu3DRdpInitDL),
    gsDPFullSync(),
    gsSPEndDisplayList()
};

Gfx D_800C3430[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_FILL),
    gsDPSetRenderMode(G_RM_NOOP, G_RM_NOOP2),
    gsDPSetFillColor(0xFFFCFFFC),
    gsDPFillRectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1),
    gsSPEndDisplayList()
};

Gfx D_800C3460[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_FILL),
    gsDPSetRenderMode(G_RM_NOOP, G_RM_NOOP2),
    gsDPFillRectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1),
    gsDPNoOp(),
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPEndDisplayList(),
};

s16 Hu3DMotSpeedScale = 1;
f32 Hu3DExplodeSpinAngle = 0.0f;
//padding?
f32 D_800C34A8[] = {0.0f, 0.0f};

extern const char D_800CA8C4[];
extern s32 Hu3DModelAttrCur;

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DInit);

s32 LoadFormBinary(u8* arg0, u32 arg1) {
    HmfData* temp_v0;
    HmfModel* temp_s0;
    s16 i;
    s16 j;

    for (i = 0; i < 128; i++) {
        if (HmfModelData[i].hmf == NULL) {
            break;
        }
    }

    if (i == 128) {
        osSyncPrintf(D_800CA8C4);
        return -1;
    }

    Hu3DModelMemTag = i * 2 + 10000;
    Hu3DMallocTag = i * 2 + 10001;

    temp_s0 = &HmfModelData[i];
    temp_v0 = temp_s0->hmf = HuMemAlloc(sizeof(HmfData));
    temp_v0->memTag = Hu3DModelMemTag;

    if (arg0[0] == 77 && arg0[1] == 84 && arg0[2] == 78 && arg0[3] == 88) {
        temp_v0->srcVtxNum = 0;
        temp_v0->texAttrs = NULL;
        temp_v0->gridData = NULL;
        temp_s0->motionNo = Hu3DMotionFileEntry(arg0);

        arg1 &= ~(0x10 | 0x01);
        if (temp_v0->srcVtxNum == 0) {
            arg1 |= 4;
        }
    } else {
        Hmfload(temp_v0, arg0, arg1);

        if (temp_v0->gridData != NULL) {
            HuMemSetTag(temp_v0->srcVtx, Hu3DMallocTag);
            temp_s0->gridNo = Hu3DGridCreate(i);
        } else {
            temp_s0->gridNo = -1;
        }

        temp_v0->sortNo = (arg1 >> 10) & 7;
        temp_s0->attr = arg1;
        temp_s0->motionNo = Hu3DMotionEntry(arg0, temp_v0);

        if (temp_s0->motionNo != -1) {
            if (temp_v0->srcVtxNum == 0) {
                HmfFree(temp_v0);
                if (temp_v0->srcVtxNum == 0) {
                    arg1 |= 4;
                }
            }
        } else {
            if (temp_v0->srcVtxNum == 0) {
                arg1 |= 4;
            }
        }
    }

    temp_s0->attr = arg1;

    if (arg1 & 8) {
        gFreeFunc(arg0);
    }

    if (arg1 & 1) {
        Hu3DModelAttrCur = temp_s0->attr;
        Hu3DModelBuild(temp_v0);
    }

    temp_v0->linkNum = 1;

    if (arg1 & 0x10) {
        for (j = 0; j < temp_v0->objNum; j++) {
            if (temp_v0->objs[j].attr & 0x06000000) {
                break;
            }
        }
        if (j == temp_v0->objNum) {
            HuMemFreeAllWithTag(Hu3DModelMemTag);
        }
    }

    temp_s0->motionTime = temp_s0->motionAttr = temp_s0->motionStart =
        temp_s0->nextMotionTime = temp_s0->nextMotionAttr = temp_s0->nextMotionStart =
        temp_s0->layerMotionTime = temp_s0->layerMotionAttr = temp_s0->layerMotionStart = 0;
    temp_s0->motionSpeed = temp_s0->nextMotionSpeed = temp_s0->layerMotionSpeed = 1.0f;
    temp_s0->lodModelNo = temp_s0->nextMotionNo = temp_s0->layerMotionNo = -1;
    temp_s0->posX = temp_s0->posY = temp_s0->posZ = 0.0f;
    temp_s0->rotX = temp_s0->rotY = temp_s0->rotZ = 0.0f;
    temp_s0->scaleX = temp_s0->scaleY = temp_s0->scaleZ = 1.0f;
    temp_s0->cameraMask = -1;
    temp_s0->layer = 0;

    HuMtxIdentF(temp_s0->mtx);
    return i;
}

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelLink);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DDisplayListModelCreate);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelLinkLayer);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelLayerSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DHookFuncCreate);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelKill);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelAllKill);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DExec);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DLayerDraw);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DReset);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DFrameBufferClear);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DBackClearSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelPosSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelRotSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelScaleSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelAllAttrChange);

void Hu3DModelAttrChange(s16 arg0, s32 arg1, s32 arg2) {
    HmfModel* temp_a0 = &HmfModelData[arg0];

    if (temp_a0->hmf != NULL) {
        temp_a0->attr &= ~arg1;
        temp_a0->attr |= arg2;
    }
}

INCLUDE_ASM("asm/nonmatchings/24740", HmfModelObjAttrSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelObjAttrChange);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelObjReplace);

void Hu3DModelRemakeStatic(s16 arg0) {
    Hu3DModelAttrChange(arg0, 1, 1);
    Hu3DModelAttrCur = HmfModelData[arg0].attr;
    Hu3DModelRebuild(HmfModelData[arg0].hmf);
}


INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelDynamicFree);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DMotionCopy);

void Hu3DMotionShiftSet(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    HmfModel* temp_a0 = &HmfModelData[arg0];

    if (temp_a0->nextMotionNo != -1) {
        temp_a0->motionNo = temp_a0->nextMotionNo;
        temp_a0->motionTime = temp_a0->nextMotionTime;
        temp_a0->motionAttr = temp_a0->nextMotionAttr;
        temp_a0->motionStart = temp_a0->nextMotionStart;
    }

    temp_a0->nextMotionNo = arg1;
    temp_a0->nextMotionTime = arg2;
    temp_a0->blendTime = 0;
    temp_a0->blendLength = arg3;
    temp_a0->nextMotionAttr = arg4;
    temp_a0->nextMotionStart = 0.0f;
}

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DMotionTimeSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DMotionTimeGet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelMotionMaxTimeGet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DMotionOverlayTimeGet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DMotionOverlayMaxTimeGet);

s16 Hu3DModelMotionGet(s16 arg0) {
    return HmfModelData[arg0].motionNo;
}

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DMotionShiftTimeGet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DMotionAttrChange);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelCameraSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelCameraGet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelTaskModeSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DMotionStartSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DMotionShiftStartSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DMotionSpeedSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelVtxBufferCopy);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelVtxBlend);

void Hu3DModelObjVtxBlend(s16 arg0, s16 arg1, f32 arg2, char* arg3, s32 arg4) {
    s16 temp_s0;
    s16 temp_v0;
    HmfData* temp_s2;
    HmfData* temp_s3;

    temp_s3 = HmfModelData[arg0].hmf;
    temp_s2 = HmfModelData[arg1].hmf;
    temp_s0 = Hu3DObjIndexGet(temp_s3, arg3);
    temp_v0 = Hu3DObjIndexGet(temp_s2, arg3);

    if (temp_s0 == -1 || temp_v0 == -1) {
        return;
    }

    Hu3DObjVtxBlend(temp_s3, temp_s2, arg2, temp_s0, temp_v0, arg4);
}

void Hu3DModelObjVtxBlendEx(s16 arg0, s16 arg1, f32 arg2, char* arg3, char* arg4, s32 arg5) { //arg4 is char array string ptr?
    s16 temp_s0;
    s16 temp_v0;
    HmfData* temp_s2;
    HmfData* temp_s3;

    temp_s3 = HmfModelData[arg0].hmf;
    temp_s2 = HmfModelData[arg1].hmf;
    temp_s0 = Hu3DObjIndexGet(temp_s3, arg3);
    temp_v0 = Hu3DObjIndexGet(temp_s2, arg4);

    if (temp_s0 == -1 || temp_v0 == -1) {
        return;
    }

    Hu3DObjVtxBlend(temp_s3, temp_s2, arg2, temp_s0, temp_v0, arg5);
}

void Hu3DObjVtxBlend(HmfData* arg0, HmfData* arg1, f32 arg2, s16 arg3, s16 arg4, s32 arg5) {
    HmfVtx* var_a2;
    HmfVtx* var_a3;
    HmfVtx* var_t0;
    s16 temp_v1;
    s16 temp_t3;
    s16 var_t4;
    s16 i;

    var_t4 = 0;

    if (arg5 != 0) {
        var_t0 = arg0->vtx;
        var_a2 = arg0->vtxBuf[Hu3DBufNo];
        var_t4 = arg0->objs[arg3].vtxStart;

        for (i = 0; i < var_t4; i++) {
            *var_a2 = *var_t0;
            var_t0++;
            var_a2++;
        }
    }

    var_t0 = &arg0->vtx[arg0->objs[arg3].vtxStart];
    var_a3 = &arg1->vtx[arg1->objs[arg4].vtxStart];
    var_a2 = &arg0->vtxBuf[Hu3DBufNo][arg0->objs[arg3].vtxStart];

    temp_t3 = arg0->objs[arg3].vtxNum;
    for (i = 0; i < temp_t3; i++) {
        *var_a2 = *var_t0;
        if (var_t0->x != var_a3->x || var_t0->y != var_a3->y || var_t0->z != var_a3->z) {
            var_a2->x = var_t0->x * arg2 + var_a3->x * (1.0f - arg2);
            var_a2->y = var_t0->y * arg2 + var_a3->y * (1.0f - arg2);
            var_a2->z = var_t0->z * arg2 + var_a3->z * (1.0f - arg2);
            var_a2->col.r = (s32) ((s8) var_t0->col.r * arg2 + (s8) var_a3->col.r * (1.0f - arg2));
            var_a2->col.g = (s32) ((s8) var_t0->col.g * arg2 + (s8) var_a3->col.g * (1.0f - arg2));
            var_a2->col.b = (s32) ((s8) var_t0->col.b * arg2 + (s8) var_a3->col.b * (1.0f - arg2));
        }
        var_t0++;
        var_a3++;
        var_a2++;
    }

    if (arg5 != 0) {
        temp_v1 = var_t4 + temp_t3;
        temp_t3 = arg0->vtxNum;
        for (i = temp_v1; i < temp_t3; i++) {
            *var_a2 = *var_t0;
            var_t0++;
            var_a2++;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DMotionSpeedScaleSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelObjGroupGet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelExplodeSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelObjExplodeSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DExplodeSimple);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DExplodeScatter);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DExplodeSpin);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelTexReplace);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelTexScrollSet);

void Hu3DModelObjTexScrollSet(s16 arg0, f32 arg1, f32 arg2, u16 arg3, u16 arg4, char* arg5, u8 arg6) {
    s16 i;
    u16 var_a0;
    u16 var_a0_2;
    s16 temp_t2;
    HmfData* temp_s0;
    HmfVtx* var_t0;
    HmfVtx* var_t1;
    s32 temp2;

    temp_s0 = HmfModelData[arg0].hmf;
    if (temp_s0 != NULL) {
        if (arg6 != 0) {
            var_t0 = temp_s0->vtx;
            var_t1 = temp_s0->vtxBuf[Hu3DBufNo];
            temp_t2 = temp_s0->vtxNum;
            for (i = 0; i < temp_t2; i++) {
                *var_t1++ = *var_t0++;
            }
        }
        temp2 = Hu3DObjIndexGet(temp_s0, arg5);
        temp_t2 = temp_s0->objs[temp2].vtxNum;
        var_t0 = &temp_s0->vtx[temp_s0->objs[temp2].vtxStart];
        var_t1 = &temp_s0->vtxBuf[Hu3DBufNo][temp_s0->objs[temp2].vtxStart];
        arg3 = (arg3 << 5);
        arg4 = (arg4 << 5);
        var_a0 = arg1 * 32.0f;
        var_a0_2 = arg2 * 32.0f;
        
        if (arg1 < 0.0f) {
            arg1 = -arg1;
        }
        if (arg2 < 0.0f) {
            arg2 = -arg2;
        }

        if ((arg1 * 32.0f) > arg3) {
            var_a0 = var_a0 % arg3;
        }

        if ((arg2 * 32.0f) > arg4) {
            var_a0_2 = var_a0_2 % arg4;
        }

        for (i = 0; i < temp_t2; i++) {
            var_t1->s = var_a0 + var_t0->s;
            var_t1->t = var_a0_2 + var_t0->t;
            var_t0++;
            var_t1++;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelObjVtxColorSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelFaceReverse);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DMotionOverlaySet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DMotionOverlayClear);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DFogSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DFogClear);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelDataShare);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelHookSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelExtraTexSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DMotionNext);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DMotionCreate);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DMotionSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DMotionMaxTimeGet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DBGColorSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DMotionAttrSetMulti);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelLodSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelLodUpdate);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DClipRatioSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelPrimColorSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelEnvColorSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelColorSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DLayerHookSet);

INCLUDE_ASM("asm/nonmatchings/24740", Hu3DModelTexRotSet);

const char D_800CA810[] = "donky4_DEF";
const char D_800CA81C[] = "wario_kao_DEF";
const char D_800CA82C[] = "c003t000._DEF";
const char D_800CA83C[] = "pe_lod1c_DEF";
const char D_800CA84C[] = "luigi_kao_DEF";
const char D_800CA85C[] = "ma_l_3a_DEF";
const char D_800CA868[] = "donky_kao_3_DEF";
const char D_800CA878[] = "wario_kao2_DEF";
const char D_800CA888[] = "c003_400b_DEF";
const char D_800CA898[] = "pe_lod1a_DEF";
const char D_800CA8A8[] = "luigi_lod_DEF";
const char D_800CA8B8[] = "ma_l_3_DEF";
const char D_800CA8C4[] = "Model Entry Over!\n";

const f32 D_800CA8D8[] = {
    1.0f, 0.8f, 1.1f, 1.3f, 0.5f, 1.2f
};
