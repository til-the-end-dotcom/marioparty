// Model manager: creates, places, animates and draws the 3D models. Mario Party 2: 274D0.c.

#include "common.h"
#include "engine/mallocblock.h"
#include "game/hmfman.h"
#include "game/camera.h"

#define qu016(x) ((int)((x) * 65536.0f))

// Names of model files that no code uses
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

s32 Hu3DDrawCnt = 0;

Gfx sHu3DRdpInitDL[] = {
    gsSPSegment(0x00, 0x00000000),
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPPipelineMode(G_PM_1PRIMITIVE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTileSize(G_TX_RENDERTILE, 0, 0, 0, 0),
    gsDPSetTileSize(1, 0, 0, 0, 0),
    gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_4b, 0, 0x0000, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD),
    gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_4b, 0, 0x0000, 1, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetCombineMode(G_CC_SHADE, G_CC_SHADE),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetDepthSource(G_ZS_PIXEL),
    gsDPSetRenderMode(G_RM_OPA_SURF, G_RM_OPA_SURF2),
    gsDPNoOp(),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPPipeSync(),
    gsSPEndDisplayList()
};

Gfx sHu3DRspInitDL[] = {
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA),
    gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_OFF),
    gsSPClipRatio(FRUSTRATIO_2),
    gsSPSetGeometryMode(G_SHADE | G_SHADING_SMOOTH),
    gsSPEndDisplayList()
};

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

typedef HuMallocHeader *(*HuAllocFunc)(u32 size);

typedef void (*HuFreeFunc)(void* ptr);

void Hu3DInit(void *allocFunc, void *freeFunc, u16 vtxBufNum, u16 gfxBufNum, u16 mtxBufNum, u8 frameNum);
void Hu3DGfxInit(void* (*arg0)(s32), void (*arg1)(void*), u16 arg2, u16 arg3, u16 arg4, u8 arg5);
void Hu3DMotionInit(void);
void Hu3DFrameBufferSwap(void);
extern s32 Hu3DModelFrameCnt;
extern u8 Hu3DBGColorF;
extern void (*Hu3DLayerHookTbl[2])(Gfx **gfx, HuCamMtxs *mtxs, s16 camNo);

s16 Hu3DModelLinkLayer(s16 linkMdlId, s8 typeBits);

s32 Hu3DHookFuncCreate(s32 attr, void (*hook)(Gfx **, s32, s32), u8 mode);
s32 Hu3DDisplayListModelCreate(s32 attr, void *dl, s32 mode);

Gfx *Hu3DLayerDraw(Gfx *taskStart, s16 layer, u16 cameraMask);
extern u16 Hu3DSortNumTbl[];
extern u16 Hu3DLayerModelTbl[][128];
extern u16 Hu3DLayerModelCur;

void Hu3DModelAllAttrChange(s16 mask, s32 attr);

void Hu3DModelObjAttrChange(s16 idx, const char *objName, s32 clearBits, s32 setBits);

void Hu3DModelObjReplace(s16 modelId, const char *name, s16 modelId2);
void Hu3DObjReplaceByName(HmfData *hmf, const char *name, HmfData *other);

f32 Hu3DMotionTimeGet(s16 modelId);

f32 Hu3DMotionOverlayTimeGet(s16 model);

f32 Hu3DMotionOverlayMaxTimeGet(s16 modelId);
extern Hu3DMotionInfo* Hu3DMotionData;

void Hu3DExplodeSimple(HmfData *hmf, f32 shrink, f32 spread, s32 firstGroup, u16 groupNum);
void Hu3DExplodeScatter(HmfData *hmf, f32 shrink, f32 spread, s32 firstGroup, u16 groupNum);
void Hu3DExplodeSpin(HmfData *hmf, f32 progress, f32 distance, s32 first, u16 num);

void Hu3DModelTexReplace(s16 modelId, const char *oldName, const char *newName);
extern HmfTexEntry *HuTexTbl;
#include "common.h"
#include "24740.h"

int strcmp(const u8 *a, const u8 *b);

void Hu3DMotionOverlaySet(s16 modelId, s16 motion, s16 attr);

void Hu3DModelDataShare(s16 dst, s16 src);

void Hu3DModelHookSet(s16 modelId, s16 parentId, const char *name);

void Hu3DModelExtraTexSet(s16 modelId, char *name);
HmfTexEntry *HuTexSearchByName(HmfData *hmf, const char *name);

extern u8 Hu3DBGColorR;
extern u8 Hu3DBGColorG;
extern u8 Hu3DBGColorB;

void Hu3DLayerHookSet(s16 slot, void *func);

void Hu3DModelDynamicFree(s16 modelId);
void HuMemDelayedFreeAllWithTag(s16 tag);

void Hu3DMotionTimeSet(s16 modelId, f32 time);

void Hu3DModelTaskModeSet(s16 modelId, u32 attr);

void Hu3DModelLayerSet(s16 id, u8 layerBits);

void Hu3DReset(void);

f32 Hu3DMotionShiftTimeGet(s16 idx);

void Hu3DModelColorSet(s16 modelId, u8 r, u8 g, u8 b, u8 a);

typedef union {
    struct {
        unsigned int hi;
        unsigned int lo;
    } word;
    double d;
} du;

void Hu3DModelAllKill(void);
void HuTexKillAll(void);
void HmfAnimKillAll(void);
void Hu3DGridKillAll(void);
void Hu3DMotionAllKill(void);

void Hu3DMotionCopy(s16 modelId, s16 srcId);

f32 Hu3DModelMotionMaxTimeGet(s16 modelId);

s16 Hu3DModelCameraGet(s16 modelId);

void Hu3DModelObjExplodeSet(s16 modelId, f32 shrink, f32 spread, const char *name, s32 flags);

void Hu3DModelObjVtxColorSet(s16 modelId, const char *objName, u8 r, u8 g, u8 b, u8 reset);

void Hu3DModelFaceReverse(s16 modelId);

void Hu3DMotionOverlayClear(s16 modelId);

void Hu3DMotionSet(s16 modelId, s16 motion);

void Hu3DModelLodUpdate(s16 modelId);

#define PACK_FILL_COLOR(r, g, b, a) (GPACK_RGBA5551(r, g, b, a) << 0x10) | GPACK_RGBA5551(r, g, b, a)

void Hu3DFrameBufferClear(u32 colorBuffer, u32 depthBuffer);

extern HmfData Hu3DMotionLoadHmf; // model data that only exists while a motion is read out of a model file

s32 Hu3DMotionCreate(void *data, s32 flags);

// to load the motion of a model file
f32 Hu3DMotionTimeNext(Hu3DMotionInfo *motion, s16 flags, f32 cur, f32 start, f32 speed);

// Mario Party 2: Hu3DInit

void Hu3DFogClear(void);
void HuMemSetDirty(void);
void HuTexRelease(HmfData *hmf);
void Hu3DGridKill(s16);
void Hu3DMotionKill(s16);
void HuMtxL2F(Matrix4f, void *);
void Hu3DModelDraw(HmfData *, Matrix4f, Matrix4f);
void Hu3DSortListInit(void);
void Hu3DCamDisplayListSet(s16, Gfx **);
Gfx *Hu3DSortListDraw(s16, Gfx *, Gfx *);
s32 Hu3DMotionColorExec(HmfData *);
void Hu3DMotionColorNext(HmfData *, f32);
void Hu3DMotionNext(HmfModel *, u16);
void HmfAnimExec(u16);
void WipeExecAlways(Gfx **);
Gfx *pfDrawFonts(Gfx *);

// Start the model manager: graphics setup, then an empty model table.
void Hu3DInit(void *allocFunc, void *freeFunc, u16 vtxBufNum, u16 gfxBufNum, u16 mtxBufNum, u8 frameNum) {
    s16 modelId;

    Hu3DGfxInit(allocFunc, freeFunc, vtxBufNum, gfxBufNum, mtxBufNum, frameNum);
    Hu3DMotionInit();
    HmfModelData = HuMemAlloc(HU3D_MODEL_MAX * sizeof(HmfModel));
    for (modelId = 0; modelId < HU3D_MODEL_MAX; modelId++) {
        HmfModelData[modelId].hmf = NULL;
    }
    Hu3DFrameBufferSwap();
    Hu3DFrameCnt = 0;
    Hu3DModelFrameCnt = 0;
    Hu3DInitF = 1;
    HmfPauseF = 0;
    Hu3DBGColorF = 1;
    Hu3DLayerHookTbl[0] = Hu3DLayerHookTbl[1] = NULL;
}

// Load model data into a free slot. Returns the model id, or -1 if the table is full. Data starting "MT" is motion data rather than geometry.
// Mario Party 3: Hu3DModelCreate
s32 LoadFormBinary(u8* data, u32 attr) {
    HmfData* hmf;
    HmfModel* model;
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

    model = &HmfModelData[i];
    hmf = model->hmf = HuMemAlloc(sizeof(HmfData));
    hmf->memTag = Hu3DModelMemTag;

    if (data[0] == 77 && data[1] == 84 && data[2] == 78 && data[3] == 88) {
        hmf->srcVtxNum = 0;
        hmf->texAttrs = NULL;
        hmf->gridData = NULL;
        model->motionNo = Hu3DMotionFileEntry(data);

        attr &= ~(0x10 | 0x01);
        if (hmf->srcVtxNum == 0) {
            attr |= 4;
        }
    } else {
        Hmfload(hmf, data, attr);

        if (hmf->gridData != NULL) {
            HuMemSetTag(hmf->srcVtx, Hu3DMallocTag);
            model->gridNo = Hu3DGridCreate(i);
        } else {
            model->gridNo = -1;
        }

        hmf->sortNo = (attr >> 10) & 7;
        model->attr = attr;
        model->motionNo = Hu3DMotionEntry(data, hmf);

        if (model->motionNo != -1) {
            if (hmf->srcVtxNum == 0) {
                HmfFree(hmf);
                if (hmf->srcVtxNum == 0) {
                    attr |= 4;
                }
            }
        } else {
            if (hmf->srcVtxNum == 0) {
                attr |= 4;
            }
        }
    }

    model->attr = attr;

    if (attr & 8) {
        gFreeFunc(data);
    }

    if (attr & 1) {
        Hu3DModelAttrCur = model->attr;
        Hu3DModelBuild(hmf);
    }

    hmf->linkNum = 1;

    if (attr & 0x10) {
        for (j = 0; j < hmf->objNum; j++) {
            if (hmf->objs[j].attr & 0x06000000) {
                break;
            }
        }
        if (j == hmf->objNum) {
            HuMemFreeAllWithTag(Hu3DModelMemTag);
        }
    }

    model->motionTime = model->motionAttr = model->motionStart =
        model->nextMotionTime = model->nextMotionAttr = model->nextMotionStart =
        model->layerMotionTime = model->layerMotionAttr = model->layerMotionStart = 0;
    model->motionSpeed = model->nextMotionSpeed = model->layerMotionSpeed = 1.0f;
    model->lodModelNo = model->nextMotionNo = model->layerMotionNo = -1;
    model->posX = model->posY = model->posZ = 0.0f;
    model->rotX = model->rotY = model->rotZ = 0.0f;
    model->scaleX = model->scaleY = model->scaleZ = 1.0f;
    model->cameraMask = -1;
    model->layer = 0;

    HuMtxIdentF(model->mtx);
    return i;
}

// Make another slot that shares the geometry of linkMdlId, with its own transform.
s32 Hu3DModelLink(s16 linkMdlId) {
    s16 i;
    HmfModel *dst;

    for (i = 0; i < 128; i++) {
        if (HmfModelData[i].hmf == NULL) {
            break;
        }
    }
    if (i == 128) {
        osSyncPrintf(D_800CA8C4);
        return -1;
    }
    dst = &HmfModelData[i];
    dst->hmf = HmfModelData[linkMdlId].hmf;
    dst->attr = HmfModelData[linkMdlId].attr;
    dst->layer = HmfModelData[linkMdlId].layer;
    dst->gridNo = HmfModelData[linkMdlId].gridNo;
    dst->motionNo = HmfModelData[linkMdlId].motionNo;
    dst->hmf->linkNum++;
    dst->motionTime = dst->motionAttr = dst->motionStart = dst->nextMotionTime = dst->nextMotionAttr = dst->nextMotionStart = dst->layerMotionTime = dst->layerMotionAttr = dst->layerMotionStart = 0.0f;
    dst->motionSpeed = dst->nextMotionSpeed = dst->layerMotionSpeed = 1.0f;
    dst->lodModelNo = dst->nextMotionNo = dst->layerMotionNo = -1;
    dst->posX = dst->posY = dst->posZ = 0.0f;
    dst->rotX = dst->rotY = dst->rotZ = 0.0f;
    dst->scaleX = dst->scaleY = dst->scaleZ = 1.0f;
    dst->cameraMask = -1;
    HuMtxIdentF(dst->mtx[0]);
    return i;
}

// Make a model around a display list, or with no geometry for a draw hook. mode is the draw layer. HU3D_LAYER_SORT builds one object so it can be transformed.
s32 Hu3DDisplayListModelCreate(s32 attr, void *dl, s32 mode) {
    HmfModel *modelP;
    HmfData *hmf;
    s16 modelId;

    for (modelId = 0; modelId < HU3D_MODEL_MAX; modelId++) {
        if (HmfModelData[modelId].hmf == NULL) {
            break;
        }
    }
    if (modelId == HU3D_MODEL_MAX) {
        osSyncPrintf("Model Entry Over!\n");
        return -1;
    }
    Hu3DModelMemTag = HU3D_MODEL_TAG(modelId);
    Hu3DMallocTag = HU3D_MODEL_TAG(modelId) + 1;
    modelP = &HmfModelData[modelId];
    hmf = modelP->hmf = HuMemAllocTag(sizeof(HmfData), Hu3DMallocTag);
    hmf->memTag = Hu3DModelMemTag;
    hmf->dispList = dl;
    hmf->linkNum = 1;
    hmf->sortNo = HU3D_ATTR_UCODE((u32)attr);
    modelP->drawHook = 0;
    modelP->hmf->colorMotion = NULL;
    modelP->attr = attr | HU3D_ATTR_STATIC;
    modelP->motionTime =
        modelP->motionAttr =
            modelP->motionStart =
                modelP->nextMotionTime =
                    modelP->nextMotionAttr =
                        modelP->nextMotionStart = 0;
    modelP->nextMotionSpeed = 1.0f;
    modelP->motionSpeed = 1.0f;
    modelP->nextMotionNo = -1;
    modelP->motionNo = -1;
    modelP->lodModelNo = -1;
    modelP->posX = modelP->posY = modelP->posZ = 0.0f;
    modelP->rotX = modelP->rotY = modelP->rotZ = 0.0f;
    modelP->scaleX = modelP->scaleY = modelP->scaleZ = 1.0f;
    switch (mode & HU3D_LAYER_MASK) {
        case HU3D_LAYER_SORT:
            HuMtxIdentF(modelP->mtx);
            hmf->dispList = HuMemAllocTag(sizeof(Gfx *), Hu3DMallocTag);
            hmf->dispList[0] = dl;
            hmf->objs = HuMemAllocTag(sizeof(HmfObjData), Hu3DMallocTag);
            hmf->objNum = 1;
            hmf->gridData = NULL;
            hmf->stringChunk = NULL;
            hmf->motionChunk = NULL;
            hmf->attrChunk = NULL;
            hmf->colChunk = NULL;
            hmf->matChunk = NULL;
            hmf->objChunk = NULL;
            hmf->faceChunk = NULL;
            hmf->vtxChunk = NULL;
            hmf->srcVtxNum = 1;
            hmf->objs->attr = 0;
            hmf->objs->tpLvl = -1;
            hmf->drawnF = 0;
            hmf->objs->minX = hmf->objs->minY = hmf->objs->minZ = -0x8000;
            hmf->objs->maxX = hmf->objs->maxY = hmf->objs->maxZ = -0x8000;
        case HU3D_LAYER_BACK:
        case HU3D_LAYER_FRONT:
            modelP->cameraMask = -1;
            break;
        case HU3D_LAYER_SCREEN:
            modelP->cameraMask = 0;
            break;
    }
    modelP->layer = mode | 1;
    return modelId;
}

// Link a model and set its type and layer bits.
s16 Hu3DModelLinkLayer(s16 linkMdlId, s8 typeBits) {
    s16 idx = Hu3DModelLink(linkMdlId);

    if (idx < 0) {
        return -1;
    }
    HmfModelData[idx].layer = typeBits;
    return idx;
}

// Change the draw layer. HU3D_LAYER_SCREEN is drawn once after all cameras, so its camera mask is 0.
void Hu3DModelLayerSet(s16 id, u8 layerBits) {
    HmfModel *model = &HmfModelData[id];

    u8 flags = (model->layer & (u8)~HU3D_LAYER_MASK) | 1;

    model->layer = layerBits | flags;
    if (layerBits == HU3D_LAYER_SCREEN) {
        model->cameraMask = 0;
    } else {
        model->cameraMask =-1;
    }
}

// Make a model that calls hook to add its own drawing commands.
s32 Hu3DHookFuncCreate(s32 attr, void (*hook)(Gfx **, s32, s32), u8 mode) {
    s16 idx = Hu3DDisplayListModelCreate(attr, NULL, mode);
    HmfModel *model = &HmfModelData[idx];

    model->drawHook = hook;
    return idx;
}

// Delete a model. Shared data is freed only when its last user goes.
void Hu3DModelKill(s16 id) {

    HmfData *form;

    if (HmfModelData[id].hmf == NULL) {
        return;
    }
    if (HmfModelData[id].lodModelNo != -1 && HmfModelData[id].lodDistance != 0.0f) {
        form = HmfModelData[id].lodHmf;
    } else {
        form = HmfModelData[id].hmf;
    }
    HmfModelData[id].hmf = NULL;
    if (HmfModelData[id].layer & 1) {
        if (--form->linkNum == 0) {
            HuMemDelayedFreeAllWithTag(form->memTag);
            HuMemDelayedFreeAllWithTag(form->memTag + 1);
        }
    } else if ((u8) HmfModelData[id].layer == 0) {
        if (--form->linkNum == 0) {
            HuMemDelayedFreeAllWithTag(form->memTag);
            HuMemDelayedFreeAllWithTag(form->memTag + 1);
            HuTexRelease(form);
            if (form->gridData != NULL) {
                Hu3DGridKill(HmfModelData[id].gridNo);
            }
            HuMemDelayedFree(form);
            if (HmfModelData[id].motionNo != -1) {
                Hu3DMotionKill(HmfModelData[id].motionNo);
            }
        }
    }
}

// Delete every model and reset the systems that go with them.
void Hu3DModelAllKill(void) {
    s16 i;

    for (i = 0; i < HU3D_MODEL_MAX; i++) {
        if (HmfModelData[i].hmf != NULL) {
            Hu3DModelKill(i);
        }
    }
    HuTexKillAll();
    HmfAnimKillAll();
    Hu3DGridKillAll();
    Hu3DMotionAllKill();
    Hu3DFogClear();
    Hu3DLayerHookTbl[0] = Hu3DLayerHookTbl[1] = NULL;
}

void guMtxL2F(float mf[4][4], Mtx *m);
void guMtxCatF(float mf[4][4], float nf[4][4], float res[4][4]);

// Draw one frame: for each camera, place and animate every visible model and build its display list. Then advance motion times and add the wipe and debug text.
void Hu3DExec(OSMesgQueue *doneQueue, u16 frames) {
    f32 mtx[4][4];
    f32 scaleMtx[4][4];
    f32 mf[4][4];
    HmfModel *model;
    Gfx *gfx;
    Gfx *gfx2;
    Gfx *dl;
    s16 i;
    s16 j;
    s16 mask;
    s16 sample;
    HmfSortEntry **nodes;

    nodes = Hu3DSortList;
    if (Hu3DInitF != 0) {
        gSPEndDisplayList(gMainGfxPos++);
        Hu3DSortNumTbl[0] = Hu3DSortNumTbl[1] = Hu3DSortNumTbl[2] = Hu3DSortNumTbl[3] = 0;
        for (i = 0; i < HU3D_MODEL_MAX; i++) {
            model = &HmfModelData[i];
            if (model->hmf != NULL && !(model->attr & 4) && (u8) model->layer != 0) {
                j = 0;
                switch (model->layer & HU3D_LAYER_MASK) {
                    case HU3D_LAYER_SCREEN:
                        j++;
                    case HU3D_LAYER_SORT:
                        j++;
                    case HU3D_LAYER_FRONT:
                        j++;
                    case HU3D_LAYER_BACK:
                        Hu3DLayerModelTbl[j][Hu3DSortNumTbl[j]] = i;
                        Hu3DSortNumTbl[j]++;
                        break;
                }
            }
        }
        dl = Hu3DGfxStart;
        Hu3DSortCameraNo = 0;
        for (j = 0; j < Hu3DCamNum; j++) {
            if (dl == NULL) {
                gfx = Hu3DLayerDraw(gfx, 1, mask);
                gDPFullSync(gMainGfxPos++);
                gSPEndDisplayList(gMainGfxPos++);
                HuGfxTaskQueue(gfx, Hu3DSortCameraNo, 0, NULL, 0);
            }
            Hu3DSortListInit();
            Hu3DCameraCur = &gCameraList[j];
            Hu3DCamMtxP = (Mtx *) &Hu3DCameraCur->mtxs[Hu3DCamBufNo];
            gfx = gMainGfxPos;
            Hu3DCamDisplayListSet(j, &gMainGfxPos);
            Hu3DCamScissorApply(j, &gMainGfxPos);
            mask = 1 << j;
            gSPDisplayList(gMainGfxPos++, sHu3DCameraDL);
            gSPEndDisplayList(gMainGfxPos++);
            gfx2 = gMainGfxPos;
            if (dl != NULL) {
                gSPDisplayList(gMainGfxPos++, dl);
            }
            Hu3DCamScissorApply(j, &gMainGfxPos);
            if (Hu3DCameraCur->preDrawHook != NULL) {
                Hu3DCameraCur->preDrawHook(j);
            }
            if (Hu3DLayerHookTbl[0] != NULL) {
                Hu3DLayerHookTbl[0](&gMainGfxPos, Hu3DCamMtxP, (u8) j);
            }
            if (Hu3DLayerHookTbl[1] != NULL) {
                Hu3DLayerHookTbl[1](&gMainGfxPos, Hu3DCamMtxP, (u8) j);
            }
            gfx2 = Hu3DLayerDraw(gfx2, 0, mask);
            gSPEndDisplayList(gMainGfxPos++);
            sample = HuProfGfxSampleStart(0, 200, 0);
            for (i = 0; i < HU3D_MODEL_MAX; i++) {
                model = &HmfModelData[i];
                if (model->hmf == NULL || (model->attr & 4) || !(model->cameraMask & mask)) {
                    continue;
                }
                if ((u8) model->layer != 0 && (model->layer & HU3D_LAYER_MASK) != HU3D_LAYER_SORT) {
                    continue;
                }
                if (model->hmf->gridData != 0 && Hu3DCameraCur->modelHook != NULL) {
                    Hu3DCameraCur->modelHook(Hu3DCameraCur->modelHookData, model);
                    continue;
                }
                if (model->lodModelNo != -1) {
                    Hu3DModelLodUpdate(i);
                }
                model->hmf->drawnF = 1;
                model->hmf->layer = model->layer;
                Hu3DModelAttrCur = model->attr;
                if (!(model->attr & 0x40000)) {
                    guMtxL2F(mf, (Mtx *) &Hu3DCamMtxP[1]);
                    if (model->posX != 0.0f || model->posY != 0.0f || model->posZ != 0.0f) {
                        MtxTranslate(mf, model->posX, model->posY, model->posZ);
                    }
                    if (model->rotX != 0.0f || model->rotY != 0.0f || model->rotZ != 0.0f) {
                        MtxRotate(mf, model->rotX, model->rotY, model->rotZ);
                    }
                    if (model->scaleX != 1.0f || model->scaleY != 1.0f || model->scaleZ != 1.0f) {
                        MtxScale(mf, model->scaleX, model->scaleY, model->scaleZ);
                        scaleMtx[0][0] = model->scaleX;
                        scaleMtx[1][1] = model->scaleY;
                        scaleMtx[2][2] = model->scaleZ;
                        scaleMtx[3][3] = 1.0f;
                        scaleMtx[0][1] = scaleMtx[0][2] = scaleMtx[0][3] = scaleMtx[1][0] = scaleMtx[1][2] = scaleMtx[1][3] =
                            scaleMtx[2][0] = scaleMtx[2][1] = scaleMtx[2][3] = scaleMtx[3][0] = scaleMtx[3][1] = scaleMtx[3][2] = 0.0f;
                    } else {
                        HuMtxIdentF(scaleMtx);
                    }
                    guMtxCatF(model->mtx, mf, mtx);
                } else {
                    Hu3DMtxCopy(mtx, model->mtx);
                    if (model->posX != 0.0f || model->posY != 0.0f || model->posZ != 0.0f) {
                        MtxTranslate(mtx, model->posX, model->posY, model->posZ);
                    }
                    if (model->rotX != 0.0f || model->rotY != 0.0f || model->rotZ != 0.0f) {
                        MtxRotate(mtx, model->rotX, model->rotY, model->rotZ);
                    }
                    if (model->scaleX != 1.0f || model->scaleY != 1.0f || model->scaleZ != 1.0f) {
                        MtxScale(mtx, model->scaleX, model->scaleY, model->scaleZ);
                        scaleMtx[0][0] = model->scaleX;
                        scaleMtx[1][1] = model->scaleY;
                        scaleMtx[2][2] = model->scaleZ;
                        scaleMtx[3][3] = 1.0f;
                        scaleMtx[0][1] = scaleMtx[0][2] = scaleMtx[0][3] = scaleMtx[1][0] = scaleMtx[1][2] = scaleMtx[1][3] =
                            scaleMtx[2][0] = scaleMtx[2][1] = scaleMtx[2][3] = scaleMtx[3][0] = scaleMtx[3][1] = scaleMtx[3][2] = 0.0f;
                    } else {
                        HuMtxIdentF(scaleMtx);
                    }
                }
                if (model->motionNo != -1) {
                    model->hmf->motion = &Hu3DMotionData[model->motionNo];
                    model->hmf->motionTime = model->motionTime;
                    if (model->layerMotionNo != -1) {
                        model->hmf->layerMotion = &Hu3DMotionData[model->layerMotionNo];
                        model->hmf->layerMotionTime = model->layerMotionTime;
                    } else {
                        model->hmf->layerMotion = NULL;
                    }
                    if (model->nextMotionNo != -1 && model->blendLength != 0) {
                        model->hmf->nextMotion = &Hu3DMotionData[model->nextMotionNo];
                        model->hmf->nextMotionTime = model->nextMotionTime;
                        model->hmf->blendRate = model->blendTime / (f32) model->blendLength;
                        if (HmfPauseF == 0) {
                            model->blendTime += frames;
                        }
                        if (model->blendTime >= model->blendLength) {
                            model->motionNo = model->nextMotionNo;
                            model->motionTime = model->nextMotionTime;
                            model->motionAttr = model->nextMotionAttr;
                            model->motionStart = model->nextMotionStart;
                            model->nextMotionNo = -1;
                        }
                    } else {
                        model->hmf->nextMotion = NULL;
                    }
                } else {
                    model->hmf->motion = model->hmf->nextMotion = model->hmf->layerMotion = NULL;
                }
                if (Hu3DModelAttrCur & 0x4000) {
                    HuMtxL2F(mtx, nodes[model->hookHmf->sortNo][model->hookHmf->objs[model->hookObjNo].sortNo].mtx);
                }
                Hu3DModelDraw(model->hmf, mtx, scaleMtx);
                if (model->hmf->colorMotion != NULL) {
                    Hu3DMotionColorExec(model->hmf);
                }
            }
            HuProfGfxSampleEnd(sample);
            gfx = Hu3DSortListDraw(j, gfx, gfx2);
            dl = NULL;
            if (Hu3DCameraCur->postDrawHook != NULL) {
                Hu3DCameraCur->postDrawHook(j);
            }
        }
        for (i = 0; i < HU3D_MODEL_MAX; i++) {
            model = &HmfModelData[i];
            if (model->hmf == NULL || (model->attr & 4)) {
                continue;
            }
            if (HmfPauseF != 0 && !(model->attr & 0x8000)) {
                continue;
            }
            if (model->hmf->colorMotion != NULL && (u8) model->layer == 0) {
                Hu3DMotionColorNext(model->hmf, frames * model->motionSpeed);
            }
            if (model->motionNo != -1) {
                Hu3DMotionNext(model, frames);
            }
        }
        if (HmfPauseF == 0) {
            HmfAnimExec(frames);
        }
        gfx = Hu3DLayerDraw(gfx, 1, mask);
        gDPSetScissor(gMainGfxPos++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
        gfx = Hu3DLayerDraw(gfx, 3, 0);
        gDPSetScissor(gMainGfxPos++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
        WipeExecAlways(&gMainGfxPos);
        gMainGfxPos = pfDrawFonts(gMainGfxPos);
        gDPFullSync(gMainGfxPos++);
        gSPEndDisplayList(gMainGfxPos++);
        HuGfxTaskQueue(gfx, Hu3DSortCameraNo, 1, doneQueue, 0x309);
        Hu3DDrawCnt++;
    }
}

// Add the models of one draw layer that the camera mask can see. A mask of 0 takes them all. Ends the graphics task first when a model needs another task type.
Gfx *Hu3DLayerDraw(Gfx *taskStart, s16 layer, u16 cameraMask) {
    s16 i;

    for (i = 0; i < Hu3DSortNumTbl[layer]; i++) {
        HmfModel *model = &HmfModelData[Hu3DLayerModelTbl[layer][i]];

        if (!(model->cameraMask & cameraMask) && cameraMask != 0) {
            continue;
        }
        Hu3DLayerModelCur = Hu3DLayerModelTbl[layer][i];
        if (model->hmf->sortNo != Hu3DSortCameraNo) {
            gDPFullSync(gMainGfxPos++);
            gSPEndDisplayList(gMainGfxPos++);
            HuGfxTaskQueue(taskStart, Hu3DSortCameraNo, 0, NULL, 0);
            Hu3DSortCameraNo = model->hmf->sortNo;
            taskStart = gMainGfxPos;
        }
        if (model->drawHook != NULL) {
            model->drawHook(&gMainGfxPos, (s32)Hu3DCamMtxP, (s32)Hu3DCameraCur);
        } else if (model->hmf->dispList != NULL) {
            gSPDisplayList(gMainGfxPos++, model->hmf->dispList);
        }
    }
    return taskStart;
}

// Forget all models and cameras without freeing them one by one.
void Hu3DReset(void) {
    s16 i;

    HuMemSetDirty();
    for (i = 0; i < HU3D_MODEL_MAX; i++) {
        HmfModelData[i].hmf = NULL;
    }
    gCameraList = NULL;
    Hu3DCamNum = 0;
    Hu3DBufNo = 0;
    Hu3DInitF = 0;
}

// Clear the depth buffer and set up the color buffer for a new frame.
void Hu3DFrameBufferClear(u32 colorBuffer, u32 depthBuffer) {
    gSPSegment(gMainGfxPos++, 0x00, 0x00000000);
    gSPDisplayList(gMainGfxPos++, sHu3DInitDL);
    gDPSetDepthImage(gMainGfxPos++, depthBuffer);
    gDPSetColorImage(gMainGfxPos++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, depthBuffer);
    gSPDisplayList(gMainGfxPos++, D_800C3430);
    gDPSetColorImage(gMainGfxPos++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, colorBuffer);
    if (Hu3DBGColorF != 0) {
        gDPSetFillColor(gMainGfxPos++, PACK_FILL_COLOR(Hu3DBGColorR, Hu3DBGColorG, Hu3DBGColorB, 1));
        gSPDisplayList(gMainGfxPos++, D_800C3460);
    }
}

// Sets whether the screen is filled with the background color at the start of each frame.
void Hu3DBackClearSet(s32 index) {
    Hu3DBGColorF = index;
}

// Moves a model
void Hu3DModelPosSet(s16 idx, f32 x, f32 y, f32 z) {
    if (HmfModelData[idx].hmf != NULL) {
        HmfModelData[idx].posX = x;
        HmfModelData[idx].posY = y;
        HmfModelData[idx].posZ = z;
    }
}

// Set a model rotation.
void Hu3DModelRotSet(s16 idx, f32 x, f32 y, f32 z) {
    if (HmfModelData[idx].hmf != NULL) {
        HmfModelData[idx].rotX = x;
        HmfModelData[idx].rotY = y;
        HmfModelData[idx].rotZ = z;
    }
}

// Set a model scale.
void Hu3DModelScaleSet(s16 idx, f32 x, f32 y, f32 z) {
    if (HmfModelData[idx].hmf != NULL) {
        HmfModelData[idx].scaleX = x;
        HmfModelData[idx].scaleY = y;
        HmfModelData[idx].scaleZ = z;
    }
}

// Change attribute bits on every model.
void Hu3DModelAllAttrChange(s16 mask, s32 attr) {
    s16 i;

    for (i = 0; i < HU3D_MODEL_MAX; i++) {
        HmfModel *model = &HmfModelData[i];

        if (model->hmf != NULL) {
            model->attr = attr | (model->attr & ~mask);
        }
    }
}

// Clear then set attribute bits on one model.
void Hu3DModelAttrChange(s16 modelId, s32 mask, s32 attr) {
    HmfModel* model = &HmfModelData[modelId];

    if (model->hmf != NULL) {
        model->attr &= ~mask;
        model->attr |= attr;
    }
}

// Clear then set flag bits on every object in a model.
// Mario Party 3: Hu3DModelObjAllAttrChange
void HmfModelObjAttrSet(s16 idx, s32 clearBits, s32 setBits) {
    HmfData *hmf = HmfModelData[idx].hmf;
    s16 i;

    for (i = 0; i < hmf->objNum; i++) {
        hmf->objs[i].attr &= ~clearBits;
        hmf->objs[i].attr |= setBits;
    }
}

// Clear then set flag bits on one object, found by name.
void Hu3DModelObjAttrChange(s16 idx, const char *objName, s32 clearBits, s32 setBits) {
    HmfData *hmf = HmfModelData[idx].hmf;
    s16 objIdx = Hu3DObjIndexGet(hmf, objName);

    if (objIdx >= 0) {
        hmf->objs[objIdx].attr &= ~clearBits;
        hmf->objs[objIdx].attr |= setBits;
    }
}

// Replaces the named object of a model with another model.
void Hu3DModelObjReplace(s16 modelId, const char *name, s16 modelId2) {
    Hu3DObjReplaceByName(HmfModelData[modelId].hmf, name, HmfModelData[modelId2].hmf);
}

// Rebuild a model's static vertices and display lists from its loaded data. If it had private vertex buffers, they are made again too.
void Hu3DModelRemakeStatic(s16 modelId) {
    Hu3DModelAttrChange(modelId, 1, 1);
    Hu3DModelAttrCur = HmfModelData[modelId].attr;
    Hu3DModelRebuild(HmfModelData[modelId].hmf);
}

// Free the loaded coordinates and face lists, which only a rebuild needs.
void Hu3DModelDynamicFree(s16 modelId) {
    if (HmfModelData[modelId].hmf->drawnF != 0) {
        HuMemDelayedFreeAllWithTag(HmfModelData[modelId].hmf->memTag);
    } else {
        HuMemFreeAllWithTag(HmfModelData[modelId].hmf->memTag);
    }
}

// Play the motion that another model is using, from the start.
void Hu3DMotionCopy(s16 modelId, s16 srcId) {
    HmfModel *model = &HmfModelData[modelId];

    model->motionNo = HmfModelData[srcId].motionNo;
    model->motionAttr = 0;
    model->motionStart = model->motionTime = 0.0f;
    model->motionSpeed = 1.0f;
}

// Blend to another motion over blendTime. A blend already running is finished first.
void Hu3DMotionShiftSet(s16 modelId, s16 motion, s16 start, s16 blendTime, s16 attr) {
    HmfModel* model = &HmfModelData[modelId];

    if (model->nextMotionNo != -1) {
        model->motionNo = model->nextMotionNo;
        model->motionTime = model->nextMotionTime;
        model->motionAttr = model->nextMotionAttr;
        model->motionStart = model->nextMotionStart;
    }

    model->nextMotionNo = motion;
    model->nextMotionTime = start;
    model->blendTime = 0;
    model->blendLength = blendTime;
    model->nextMotionAttr = attr;
    model->nextMotionStart = 0.0f;
}

// Set the motion time, capped at the motion length.
void Hu3DMotionTimeSet(s16 modelId, f32 time) {
    HmfModel *model = &HmfModelData[modelId];
    f32 max = Hu3DMotionData[model->motionNo].length;

    if (max < time) {
        model->motionTime = max;
    } else {
        model->motionTime = time;
    }
}

// Current frame of the model's motion.
f32 Hu3DMotionTimeGet(s16 modelId) {
    return HmfModelData[modelId].motionTime;
}

// Length of the motion of a model
f32 Hu3DModelMotionMaxTimeGet(s16 modelId) {
    return Hu3DMotionData[HmfModelData[modelId].motionNo].length;
}

// Time of the overlay motion, never below 0.
f32 Hu3DMotionOverlayTimeGet(s16 model) {
    if (HmfModelData[model].layerMotionTime < 0.0f) {
        return 0.0f;
    }
    return HmfModelData[model].layerMotionTime;
}

// Length of the overlay motion.
f32 Hu3DMotionOverlayMaxTimeGet(s16 modelId) {
    if (HmfModelData[modelId].layerMotionTime < 0.0f) {
        return 0.0f;
    }
    return Hu3DMotionData[HmfModelData[modelId].layerMotionNo].length;
}

// Number of the motion that the model plays.
s16 Hu3DModelMotionGet(s16 modelId) {
    return HmfModelData[modelId].motionNo;
}

// Time of the motion being blended to, or -1 if there is no blend.
f32 Hu3DMotionShiftTimeGet(s16 idx) {
    if (HmfModelData[idx].nextMotionNo ==-1) {
        return -1.0f;
    }
    return HmfModelData[idx].nextMotionTime;
}

// Clear then set motion attribute bits.
void Hu3DMotionAttrChange(s16 modelId, s32 mask, s32 attr) {
    s32 keepMask;
    HmfModel *model;

    model = &HmfModelData[modelId];
    keepMask = ~mask;
    model->motionAttr = attr | (model->motionAttr & keepMask);
    if (model->nextMotionNo != -1) {
        model->nextMotionAttr = attr | (model->nextMotionAttr & keepMask);
    }
}

// Sets the cameras that draw the model (a bit mask)
void Hu3DModelCameraSet(s16 modelId, s32 mask) {
    HmfModelData[modelId].cameraMask = mask;
}

// Which cameras draw the model.
s16 Hu3DModelCameraGet(s16 modelId) {
    return HmfModelData[modelId].cameraMask;
}

// Choose the microcode that draws the model, as attribute bits (HU3D_ATTR_UCODE_MASK).
void Hu3DModelTaskModeSet(s16 modelId, u32 attr) {
    Hu3DModelAttrChange(modelId, HU3D_ATTR_UCODE_MASK, attr);
    HmfModelData[modelId].hmf->sortNo = HU3D_ATTR_UCODE(attr);
}

// Sets the frame that the model's motion goes on from when it starts again.
void Hu3DMotionStartSet(s16 modelId, f32 start) {
    HmfModelData[modelId].motionStart = start;
}

// The same for the motion that the model changes to.
void Hu3DMotionShiftStartSet(s16 modelId, f32 start) {
    HmfModelData[modelId].nextMotionStart = start;
}

// Set the motion speed.
void Hu3DMotionSpeedSet(s16 modelId, f32 speed) {
    HmfModel *model = &HmfModelData[modelId];

    model->motionSpeed = speed;
}

// Give a model vertex buffers of its own, one for each frame buffer, so that its vertices can be moved.
void Hu3DModelVtxBufferCopy(s16 modelId) {
    HmfData *form = HmfModelData[modelId].hmf;
    HmfVtx *src;
    HmfVtx *dst;
    s16 count;
    s16 i;
    s16 j;

    for (i = 0; i < Hu3DBufNum; i++) {
        count = form->vtxNum;
        dst = form->vtxBuf[i] = HuMemAllocTag(count * sizeof(HmfVtx), form->memTag + 1);
        src = form->vtx;
        for (j = 0; j < count; j++) {
            *dst++ = *src++;
        }
    }
}

// Blend all vertices with another model's: t of this one and 1 - t of the other.
void Hu3DModelVtxBlend(s16 idx, s16 other, f32 t) {
    HmfData *hmf = HmfModelData[idx].hmf;
    Vtx_tn *src = hmf->vtx;
    Vtx_tn *src2 = HmfModelData[other].hmf->vtx;
    Vtx_tn *dst = (Vtx_tn *)hmf->vtxBuf[Hu3DBufNo];
    s16 count;
    s16 i;

    count = hmf->vtxNum;
    for (i = 0; i < count; i++, dst++) {
        *dst = *src;
        if (src->ob[0] != src2->ob[0] || src->ob[1] != src2->ob[1] || src->ob[2] != src2->ob[2]) {
            dst->ob[0] = src->ob[0] * t + src2->ob[0] * (1.0f - t);
            dst->ob[1] = src->ob[1] * t + src2->ob[1] * (1.0f - t);
            dst->ob[2] = src->ob[2] * t + src2->ob[2] * (1.0f - t);
            dst->n[0] = src->n[0] * t + src2->n[0] * (1.0f - t);
            dst->n[1] = src->n[1] * t + src2->n[1] * (1.0f - t);
            dst->n[2] = src->n[2] * t + src2->n[2] * (1.0f - t);
        }
        src++;
        src2++;
    }
}

// Vertex blend for the object with the same name in two models.
void Hu3DModelObjVtxBlend(s16 modelId, s16 modelId2, f32 rate, char* name, s32 allF) {
    s16 objNo;
    s16 objNo2;
    HmfData* hmf2;
    HmfData* hmf;

    hmf = HmfModelData[modelId].hmf;
    hmf2 = HmfModelData[modelId2].hmf;
    objNo = Hu3DObjIndexGet(hmf, name);
    objNo2 = Hu3DObjIndexGet(hmf2, name);

    if (objNo == -1 || objNo2 == -1) {
        return;
    }

    Hu3DObjVtxBlend(hmf, hmf2, rate, objNo, objNo2, allF);
}

// Vertex blend between a named object in each of two models.
void Hu3DModelObjVtxBlendEx(s16 modelId, s16 modelId2, f32 rate, char* name, char* name2, s32 allF) { //name2 is char array string ptr?
    s16 objNo;
    s16 objNo2;
    HmfData* hmf2;
    HmfData* hmf;

    hmf = HmfModelData[modelId].hmf;
    hmf2 = HmfModelData[modelId2].hmf;
    objNo = Hu3DObjIndexGet(hmf, name);
    objNo2 = Hu3DObjIndexGet(hmf2, name2);

    if (objNo == -1 || objNo2 == -1) {
        return;
    }

    Hu3DObjVtxBlend(hmf, hmf2, rate, objNo, objNo2, allF);
}

// Blend one object's vertices. If all is set, the other vertices are copied across.
void Hu3DObjVtxBlend(HmfData* hmf, HmfData* other, f32 t, s16 idx0, s16 idx1, s32 all) {
    HmfVtx* dst;
    HmfVtx* src2;
    HmfVtx* src;
    s16 end;
    s16 count;
    s16 start;
    s16 i;

    start = 0;

    if (all != 0) {
        src = hmf->vtx;
        dst = hmf->vtxBuf[Hu3DBufNo];
        start = hmf->objs[idx0].vtxStart;

        for (i = 0; i < start; i++) {
            *dst = *src;
            src++;
            dst++;
        }
    }

    src = &hmf->vtx[hmf->objs[idx0].vtxStart];
    src2 = &other->vtx[other->objs[idx1].vtxStart];
    dst = &hmf->vtxBuf[Hu3DBufNo][hmf->objs[idx0].vtxStart];

    count = hmf->objs[idx0].vtxNum;
    for (i = 0; i < count; i++) {
        *dst = *src;
        if (src->x != src2->x || src->y != src2->y || src->z != src2->z) {
            dst->x = src->x * t + src2->x * (1.0f - t);
            dst->y = src->y * t + src2->y * (1.0f - t);
            dst->z = src->z * t + src2->z * (1.0f - t);
            dst->col.r = (s32) ((s8) src->col.r * t + (s8) src2->col.r * (1.0f - t));
            dst->col.g = (s32) ((s8) src->col.g * t + (s8) src2->col.g * (1.0f - t));
            dst->col.b = (s32) ((s8) src->col.b * t + (s8) src2->col.b * (1.0f - t));
        }
        src++;
        src2++;
        dst++;
    }

    if (all != 0) {
        end = start + count;
        count = hmf->vtxNum;
        for (i = end; i < count; i++) {
            *dst = *src;
            src++;
            dst++;
        }
    }
}

// Set a speed factor applied to all motions.
void Hu3DMotionSpeedScaleSet(s16 scale) {
    Hu3DMotSpeedScale = scale;
}

// Find the group entry (nodes or hier) that contains an object, or -1.
HmfNodeData *Hu3DModelObjGroupGet(s16 model, s8 *name) {
    HmfData *form = HmfModelData[model].hmf;
    s16 index = Hu3DObjIndexGet(form, name);
    s16 count;
    s16 i;
    s16 j;

    if (form->nodes != (HmfNodeData *) -1) {
        for (i = 0; i < form->nodeNum; i++) {
            count = form->nodes[i].childNum;
            for (j = 0; j < count; j++) {
                if (form->nodes[i].children[j] == index) {
                    break;
                }
            }
            if (j != count) {
                break;
            }
        }
        if (i == form->nodeNum) {
            return (HmfNodeData *) -1;
        }
        return &form->nodes[i];
    }
    return (HmfNodeData *) -1;
}

// Break a whole model into its face groups. shrink 0 to 1 shrinks each group, spread scales its center away from the origin.
void Hu3DModelExplodeSet(s16 modelId, f32 shrink, f32 spread, s32 type) {
    HmfData *hmf = HmfModelData[modelId].hmf;

    if (hmf != NULL) {
        switch (type & 0xF) {
            case 0:
                Hu3DExplodeSimple(hmf, shrink, spread, 0, hmf->polyNum);
                break;
            case 1:
                Hu3DExplodeScatter(hmf, shrink, spread, 0, hmf->polyNum);
                break;
            case 2:
                Hu3DExplodeSpin(hmf, shrink, spread, 0, hmf->polyNum);
                break;
        }
    }
}

// Moves the groups of faces of one named object apart.
void Hu3DModelObjExplodeSet(s16 modelId, f32 shrink, f32 spread, const char *name, s32 flags) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Vtx_t *src;
    Vtx_t *dst;
    s16 idx;
    s16 i;
    s16 n;
    u8 mode = flags;

    if (hmf == NULL) {
        return;
    }
    idx = Hu3DObjIndexGet(hmf, name);
    if (idx == -1) {
        return;
    }
    if (flags & 0x80) {
        src = hmf->vtx;
        dst = (Vtx_t *)hmf->vtxBuf[Hu3DBufNo];
        n = hmf->vtxNum;
        for (i = 0; i < n; i++) {
            *dst++ = *src++;
        }
    }
    switch (mode & 0xF) {
        case 0:
            Hu3DExplodeSimple(hmf, shrink, spread, (u16)hmf->objs[idx].polyStart, hmf->objs[idx].polyNum);
            break;
        case 1:
            Hu3DExplodeScatter(hmf, shrink, spread, (u16)hmf->objs[idx].polyStart, hmf->objs[idx].polyNum);
            break;
        case 2:
            Hu3DExplodeSpin(hmf, shrink, spread, (u16)hmf->objs[idx].polyStart, hmf->objs[idx].polyNum);
            break;
    }
}

// Face-group effect, type 0: shrink each group and scale its center.
void Hu3DExplodeSimple(HmfData *hmf, f32 shrink, f32 spread, s32 firstGroup, u16 groupNum) {
    HmfExplodeGroup *grp = hmf->explodeGroups + (u16)firstGroup;
    Vtx_t *src;
    Vtx_t *dst;
    f32 scale = 1.0f - shrink;
    s16 cx;
    s16 cy;
    s16 cz;
    s16 ox;
    s16 oy;
    s16 oz;
    s16 n;
    s16 idx;
    s16 *p;
    s16 i;
    s16 j;

    for (i = 0; i < groupNum; i++) {
        cx = grp->x;
        cy = grp->y;
        cz = grp->z;
        ox = cx * spread;
        oy = cy * spread;
        oz = cz * spread;
        n = grp->vtxNum & 0x7F;
        p = grp->vtxNo;
        for (j = 0; j < n; j++) {
            idx = *p;
            src = (Vtx_t *)hmf->vtx + idx;
            dst = (Vtx_t *)&hmf->vtxBuf[Hu3DBufNo][idx];
            dst->ob[0] = (src->ob[0] - cx) * scale + ox;
            dst->ob[1] = (src->ob[1] - cy) * scale + oy;
            dst->ob[2] = (src->ob[2] - cz) * scale + oz;
            p++;
        }
        grp++;
    }
}

// Face-group effect, type 1: as type 0 with an uneven spread from a fixed table.
void Hu3DExplodeScatter(HmfData *hmf, f32 shrink, f32 spread, s32 firstGroup, u16 groupNum) {
    f32 jitter[8] = {1.0f, 0.8f, 1.1f, 1.3f, 0.5f, 1.2f, 0.9f, 1.5f};
    HmfExplodeGroup *grp = hmf->explodeGroups + (u16)firstGroup;
    Vtx_t *src;
    Vtx_t *dst;
    f32 scale = 1.0f - shrink;
    s16 cx;
    s16 cy;
    s16 cz;
    s16 ox;
    s16 oy;
    s16 oz;
    s16 n;
    s16 idx;
    s16 *p;
    s16 i;
    s16 j;

    for (i = 0; i < groupNum; i++) {
        cx = grp->x;
        cy = grp->y;
        cz = grp->z;
        if (spread == 1.0f) {
            ox = cx * spread;
            oy = cy * spread;
            oz = cz * spread;
        } else {
            ox = cx * spread * jitter[i & 7];
            oy = cy * spread * jitter[i & 7];
            oz = cz * spread * jitter[i & 7];
        }
        n = grp->vtxNum & 0x7F;
        p = grp->vtxNo;
        for (j = 0; j < n; j++) {
            idx = *p;
            src = (Vtx_t *)hmf->vtx + idx;
            dst = (Vtx_t *)&hmf->vtxBuf[Hu3DBufNo][idx];
            dst->ob[0] = (src->ob[0] - cx) * scale + ox;
            dst->ob[1] = (src->ob[1] - cy) * scale + oy;
            dst->ob[2] = (src->ob[2] - cz) * scale + oz;
            p++;
        }
        grp++;
    }
}

// Moves groups of faces apart and turns each group as it flies. num groups starting at first are moved.
void Hu3DExplodeSpin(HmfData *hmf, f32 progress, f32 distance, s32 first, u16 num) {
    f32 jitter[8] = {1.0f, 0.8f, 1.1f, 1.3f, 0.5f, 1.2f, 0.9f, 1.5f};
    HmfExplodeGroup *grp = hmf->explodeGroups + (u16)first;
    f32 scale = 1.0f - progress;
    f32 sin = sindf(Hu3DExplodeSpinAngle);
    f32 cos = cosdf(Hu3DExplodeSpinAngle);
    Vtx_t *src;
    Vtx_t *dst;
    s16 idx;
    s16 *p;
    f32 vx;
    f32 vy;
    f32 vz;
    s16 x;
    s16 y;
    s16 z;
    s16 dx;
    s16 dy;
    s16 dz;
    s16 count;
    s16 i;
    s16 j;

    for (i = 0; i < num; i++) {
        x = grp->x;
        y = grp->y;
        z = grp->z;
        if (distance == 1.0f) {
            dx = x * distance;
            dy = y * distance;
            dz = z * distance;
        } else {
            dx = x * distance * jitter[i & 7];
            dy = y * distance * jitter[i & 7];
            dz = z * distance * jitter[i & 7];
        }
        count = grp->vtxNum & 0x7F;
        p = grp->vtxNo;
        switch (i & 3) {
            case 0:
            case 2:
                for (j = 0; j < count; j++) {
                    idx = *p;
                    src = (Vtx_t *)hmf->vtx + idx;
                    dst = (Vtx_t *)&hmf->vtxBuf[Hu3DBufNo][idx];
                    vx = src->ob[0] - x;
                    vy = src->ob[1] - y;
                    vz = src->ob[2] - z;
                    dst->ob[0] = vx * scale + dx;
                    dst->ob[1] = (vy * cos + vz * sin) * scale + dy;
                    dst->ob[2] = (-vy * sin + vz * cos) * scale + dz;
                    p++;
                }
                break;
            case 1:
                for (j = 0; j < count; j++) {
                    idx = *p;
                    src = (Vtx_t *)hmf->vtx + idx;
                    dst = (Vtx_t *)&hmf->vtxBuf[Hu3DBufNo][idx];
                    vx = src->ob[0] - x;
                    vy = src->ob[1] - y;
                    vz = src->ob[2] - z;
                    dst->ob[0] = (vx * cos - vz * sin) * scale + dx;
                    dst->ob[1] = vy * scale + dy;
                    dst->ob[2] = (vx * sin + vz * cos) * scale + dz;
                    p++;
                }
                break;
            case 3:
                for (j = 0; j < count; j++) {
                    idx = *p;
                    src = (Vtx_t *)hmf->vtx + idx;
                    dst = (Vtx_t *)&hmf->vtxBuf[Hu3DBufNo][idx];
                    vx = src->ob[0] - x;
                    vy = src->ob[1] - y;
                    vz = src->ob[2] - z;
                    dst->ob[0] = (vx * cos + vy * sin) * scale + dx;
                    dst->ob[1] = (-vx * sin + vy * cos) * scale + dy;
                    dst->ob[2] = vz * scale + dz;
                    p++;
                }
                break;
        }
        grp++;
    }
}

// Make every use of one texture in the model point at another, both found by name.
void Hu3DModelTexReplace(s16 modelId, const char *oldName, const char *newName) {
    HmfTexEntry *found = NULL;
    HmfData *hmf = HmfModelData[modelId].hmf;
    u16 hash;
    s16 i;

    hash = HmfStringHash(newName);
    for (i = 0; i < 128; i++) {
        if (HuTexTbl[i].nameHash != 0 && HuTexTbl[i].nameHash == hash && strcmp(HuTexTbl[i].name, newName) == 0) {
            found = &HuTexTbl[i];
            break;
        }
    }
    hash = HmfStringHash(oldName);
    for (i = 0; i < hmf->texAttrNum; i++) {
        if (hmf->texAttrs[i].tex->nameHash == hash) {
            hmf->texAttrs[i].tex = found;
        }
    }
}

// Offset the texture coordinates of all vertices, wrapping at the texture size.
void Hu3DModelTexScrollSet(s16 modelId, f32 du, f32 dv, s32 w, s32 h) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Vtx_t *src;
    Vtx_t *dst;
    u16 u;
    u16 v;
    u16 ws;
    u16 hs;
    s16 i;
    s16 n;

    if (hmf == NULL) {
        return;
    }
    src = hmf->vtx;
    dst = (Vtx_t *)hmf->vtxBuf[Hu3DBufNo];
    n = hmf->vtxNum;
    ws = w << 5;
    hs = h << 5;
    u = du * 32.0f;
    v = dv * 32.0f;
    if (du < 0.0f) {
        du = -du;
    }
    if (dv < 0.0f) {
        dv = -dv;
    }
    if (du * 32.0f > ws) {
        u %= ws;
    }
    if (dv * 32.0f > hs) {
        v %= hs;
    }
    for (i = 0; i < n; i++) {
        dst->tc[0] = u + src->tc[0];
        dst->tc[1] = v + src->tc[1];
        src++;
        dst++;
    }
}

// Offset the texture coordinates of one named object.
void Hu3DModelObjTexScrollSet(s16 modelId, f32 du, f32 dv, u16 w, u16 h, char* name, u8 reset) {
    s16 i;
    u16 u;
    u16 v;
    s16 n;
    HmfData* hmf;
    HmfVtx* src;
    HmfVtx* dst;
    s32 idx;

    hmf = HmfModelData[modelId].hmf;
    if (hmf != NULL) {
        if (reset != 0) {
            src = hmf->vtx;
            dst = hmf->vtxBuf[Hu3DBufNo];
            n = hmf->vtxNum;
            for (i = 0; i < n; i++) {
                *dst++ = *src++;
            }
        }
        idx = Hu3DObjIndexGet(hmf, name);
        n = hmf->objs[idx].vtxNum;
        src = &hmf->vtx[hmf->objs[idx].vtxStart];
        dst = &hmf->vtxBuf[Hu3DBufNo][hmf->objs[idx].vtxStart];
        w = w << 5;
        h = h << 5;
        u = du * 32.0f;
        v = dv * 32.0f;
        
        if (du < 0.0f) {
            du = -du;
        }
        if (dv < 0.0f) {
            dv = -dv;
        }

        if ((du * 32.0f) > w) {
            u = u % w;
        }

        if ((dv * 32.0f) > h) {
            v = v % h;
        }

        for (i = 0; i < n; i++) {
            dst->s = u + src->s;
            dst->t = v + src->t;
            src++;
            dst++;
        }
    }
}

// Set the vertex colors of one named object.
void Hu3DModelObjVtxColorSet(s16 modelId, const char *objName, u8 r, u8 g, u8 b, u8 reset) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Vtx_t *src;
    Vtx_t *dst;
    s16 i;
    s16 n;

    if (hmf == NULL) {
        return;
    }
    if (reset) {
        src = hmf->vtx;
        dst = (Vtx_t *)hmf->vtxBuf[Hu3DBufNo];
        n = hmf->vtxNum;
        for (i = 0; i < n; i++) {
            *dst++ = *src++;
        }
    }
    i = Hu3DObjIndexGet(hmf, objName);
    n = hmf->objs[i].vtxNum;
    src = (Vtx_t *)&hmf->vtxBuf[Hu3DBufNo][hmf->objs[i].vtxStart];
    for (i = 0; i < n; i++) {
        src->cn[0] = r;
        src->cn[1] = g;
        src->cn[2] = b;
        src++;
    }
}

// Reverse the vertex order of every face.
void Hu3DModelFaceReverse(s16 modelId) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    HmfObjData *obj;
    HmfFace *entry;
    s16 i, j, k;
    s16 n;
    u16 tmp16;
    f32 tmpf;

    for (i = 0; i < hmf->objNum; i++) {
        obj = &hmf->objs[i];
        for (j = 0; j < (s16)obj->faceNum; j++) {
            entry = &obj->faces[j];
            n = entry->vtxNum & 0x7F;
            for (k = 0; k < n / 2; k++) {
                tmp16 = entry->vtxNo[k];
                entry->vtxNo[k] = entry->vtxNo[n - k - 1];
                entry->vtxNo[n - k - 1] = tmp16;
                tmpf = entry->texS[k];
                entry->texS[k] = entry->texS[n - k - 1];
                entry->texS[n - k - 1] = tmpf;
                tmpf = entry->texT[k];
                entry->texT[k] = entry->texT[n - k - 1];
                entry->texT[n - k - 1] = tmpf;
            }
        }
    }
}

// Start an overlay motion at time 0 and speed 1.
void Hu3DMotionOverlaySet(s16 modelId, s16 motion, s16 attr) {
    HmfModel *model = &HmfModelData[modelId];

    model->layerMotionNo = motion;
    model->layerMotionStart = model->layerMotionTime = 0.0f;
    model->layerMotionAttr = attr;
    model->layerMotionSpeed = 1.0f;
}

// Takes the second motion off a model
void Hu3DMotionOverlayClear(s16 modelId) {
    HmfModelData[modelId].layerMotionNo = -1;
}

// Turn fog on with a range and color.
void Hu3DFogSet(s32 fogMin, s32 fogMax, s32 r, s32 g, u8 b) {
    Hu3DFogF = 1;
    Hu3DFogMin = fogMin;
    Hu3DFogMax = fogMax;
    Hu3DFogColR = r;
    Hu3DFogColG = g;
    Hu3DFogColB = b;
}

// Turn fog off.
void Hu3DFogClear(void) {
    Hu3DFogF = 0;
}

// Lets one model draw the data of another.
void Hu3DModelDataShare(s16 dst, s16 src) {
    HmfModelData[dst].hmf = HmfModelData[src].hmf;
}

// Choose the object of another model to attach to. Only used while HU3D_ATTR_HOOK is set.
void Hu3DModelHookSet(s16 modelId, s16 parentId, const char *name) {
    HmfData *hmf = HmfModelData[parentId].hmf;
    s16 index = Hu3DObjIndexGet(hmf, name);

    HmfModelData[modelId].hookHmf = hmf;
    HmfModelData[modelId].hookObjNo = index;
}

// Set the texture for the model's reflection mapping by name.
void Hu3DModelExtraTexSet(s16 modelId, char *name) {
    HmfData *hmf = HmfModelData[modelId].hmf;

    hmf->reflectTex = HuTexSearchByName(hmf, name);
}

// Moves the motions of a model on by a number of frames
void Hu3DMotionNext(HmfModel *model, u16 frames) {
    model->motionTime = Hu3DMotionTimeNext(&Hu3DMotionData[model->motionNo], model->motionAttr, model->motionTime, model->motionStart, model->motionSpeed * frames);
    if (model->nextMotionNo != -1) {
        model->nextMotionTime = Hu3DMotionTimeNext(&Hu3DMotionData[model->nextMotionNo], model->nextMotionAttr, model->nextMotionTime, model->nextMotionStart, model->nextMotionSpeed * frames);
    }
    if (model->layerMotionNo != -1) {
        model->layerMotionTime = Hu3DMotionTimeNext(&Hu3DMotionData[model->layerMotionNo], model->layerMotionAttr, model->layerMotionTime, model->layerMotionStart, model->layerMotionSpeed * frames);
    }
}

// Load motion data, from a motion file or from inside a model file. Returns the motion id. HU3D_ATTR_FREE_FILE frees the data afterward.
s32 Hu3DMotionCreate(void *data, s32 flags) {
    s16 ret;

    if (((u8 *)data)[0] != 'M' || ((u8 *)data)[1] != 'T' || ((u8 *)data)[2] != 'N' || ((u8 *)data)[3] != 'X') {
        Hu3DModelMemTag = HU3D_MODEL_TAG(HU3D_MODEL_MAX);
        Hu3DMallocTag = HU3D_MODEL_TAG(HU3D_MODEL_MAX) + 1;
        Hu3DMotionLoadHmf.memTag = HU3D_MODEL_TAG(HU3D_MODEL_MAX);
        Hmfload(&Hu3DMotionLoadHmf, data, flags);
        ret = Hu3DMotionEntry(data, &Hu3DMotionLoadHmf);
        HuMemFreeAllWithTag(Hu3DModelMemTag);
        HuMemFreeAllWithTag(Hu3DMallocTag);
    } else {
        ret = Hu3DMotionFileEntry(data);
    }
    if (flags & HU3D_ATTR_FREE_FILE) {
        gFreeFunc(data);
    }
    return ret;
}

// Switch to a motion at once, from time 0.
void Hu3DMotionSet(s16 modelId, s16 motion) {
    HmfModel *model;

    model = &HmfModelData[modelId];
    model->motionNo = motion;
    model->motionAttr = 0;
    model->motionStart =
        model->motionTime = 0.0f;
    model->motionSpeed = 1.0f;
}

// Length of a motion
f32 Hu3DMotionMaxTimeGet(s16 motion) {
    return Hu3DMotionData[motion].length;
}

// Set the color that the screen is cleared to.
void Hu3DBGColorSet(s32 r, s32 g, s32 b) {
    Hu3DBGColorR = r;
    Hu3DBGColorG = g;
    Hu3DBGColorB = b;
}

// Change motion attributes. flags: 1 main motion, plus 2 for the blend target and 4 for the overlay motion.
void Hu3DMotionAttrSetMulti(s16 modelId, s16 flags, s16 clearBits, s16 setBits) {
    HmfModel *model = &HmfModelData[modelId];

    if (flags & 1) {
        if (model->motionNo >= 0) {
            model->motionAttr = (model->motionAttr & ~clearBits) | setBits;
            if (flags & 2) {
                if (model->nextMotionNo >= 0) {
                    model->nextMotionAttr = (model->nextMotionAttr & ~clearBits) | setBits;
                }
            }
            if (flags & 4) {
                if (model->layerMotionNo >= 0) {
                    model->layerMotionAttr = (model->layerMotionAttr & ~clearBits) | setBits;
                }
            }
        }
    }
}

// Pairs two models: from this distance on nearId is shown instead of modelId.
void Hu3DModelLodSet(s16 modelId, s16 nearId, f32 distance) {
    HmfModel *p = &HmfModelData[modelId];

    p->lodModelNo = nearId;
    p->lodHmf = p->hmf;
    p->lodDistance = distance;
    p = &HmfModelData[nearId];
    p->lodModelNo = modelId;
    p->lodHmf = NULL;
    p->lodDistance = 0.0f;
    p->attr |= 4;
}

// Pick the geometry by distance from the camera: the model's own when far, the paired one when near.
void Hu3DModelLodUpdate(s16 modelId) {
    HmfModel *model = &HmfModelData[modelId];
    HmfData *hmf;
    s16 i;
    f32 dx, dy, dz;

    dx = Hu3DCameraCur->pos.x - model->posX;
    dy = Hu3DCameraCur->pos.y - model->posY;
    dz = Hu3DCameraCur->pos.z - model->posZ;
    if (model->lodDistance < kmc_sqrtf(dx * dx + dy * dy + dz * dz)) {
        hmf = model->lodHmf;
    } else {
        hmf = HmfModelData[model->lodModelNo].hmf;
    }
    if (hmf != model->hmf) {
        model->hmf = hmf;
        for (i = 0; i < HU3D_MODEL_MAX; i++) {
            if (HmfModelData[i].hmf == NULL && !(HmfModelData[i].attr & HU3D_ATTR_DISPOFF)) {
                if (HmfModelData[i].attr & HU3D_ATTR_HOOK) {
                    if (model->hmf == HmfModelData[i].hookHmf || HmfModelData[model->lodModelNo].hmf == HmfModelData[i].hookHmf) {
                        HmfModelData[i].hookHmf = hmf;
                    }
                }
            }
        }
    }
    HmfModelData[model->lodModelNo].attr |= HU3D_ATTR_DISPOFF;
}

// Choose which clip ratio setting is used.
void Hu3DClipRatioSet(s32 index) {
    Hu3DClipRatioIdx = index;
}

// Set the model's primitive color.
void Hu3DModelPrimColorSet(s16 modelId, u8 r, u8 g, u8 b, u8 a) {
    HmfData *hmf;

    hmf = HmfModelData[modelId].hmf;
    hmf->primR = r;
    hmf->primG = g;
    hmf->primB = b;
    hmf->primA = a;
}

// Set the model's environment color.
void Hu3DModelEnvColorSet(s16 modelId, u8 r, u8 g, u8 b, u8 a) {
    HmfData *hmf;

    hmf = HmfModelData[modelId].hmf;
    hmf->envR = r;
    hmf->envG = g;
    hmf->envB = b;
    hmf->envA = a;
}

// Set the primitive color, and the environment color to half of it.
void Hu3DModelColorSet(s16 modelId, u8 r, u8 g, u8 b, u8 a) {
    Hu3DModelPrimColorSet(modelId, r, g, b, a);
    Hu3DModelEnvColorSet(modelId, (r * 0.5f), (g * 0.5f), (b * 0.5f), (a * 0.5f));
}

// Set one of the two extra draw callbacks run for each camera.
void Hu3DLayerHookSet(s16 slot, void *func) {
    Hu3DLayerHookTbl[slot] = func;
}

// Turns the texture of a whole model around its middle by an angle in degrees. Unused in the game.
void Hu3DModelTexRotSet(s16 modelId, f32 rot) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    HmfVtx *src = hmf->vtx;
    HmfVtx *dst = hmf->vtxBuf[Hu3DBufNo];
    f32 x;
    f32 y;
    f32 dist;
    s16 angle;
    s16 i;

    for (i = 0; i < hmf->vtxNum; i++) {
        x = src->s - 0x200;
        y = src->t - 0x200;
        angle = atan2df(y, x);
        dist = kmc_sqrtf(x * x + y * y);
        angle += rot;
        angle %= 360;
        dst->s = cosdf(angle) * dist + 512.0f;
        dst->t = sindf(angle) * dist + 512.0f;
        src++;
        dst++;
    }
}
