// Sprite models (pictures in the 3D world), baked motions, pools of small effects and the texture animations of the characters. Mario Party 2: 21920.c.

#include "common.h"
#include "game/hmfman.h"
#include "game/effect.h"

typedef struct HmfBakedMtx {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 step;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ f32 (*mtx)[4][4];
} HmfBakedMtx;

void Hu3DMotionBakeMtxGet(s16 model, HmfBakedMtx *anim, f32 mtx[4][4], s16 frame);
void guMtxCatF(f32 m[4][4], f32 n[4][4], f32 r[4][4]);

void Hu3DMotionBakeKill(HmfBakedMotion *bake);

void HuEffPoolWaitSet(HuEffPool *, s16, s16);

HmfBakedMotion *Hu3DMotionObjBake(s16 modelId, s16 step, const char *name);
extern Hu3DMotionInfo* Hu3DMotionData;
void Hu3DMotionBakeMain(s16 model, s16 step, HmfBakedMotion *anim, s16 part);

void Hu3DMotionBakeSet(s16 modelId, HmfBakedMotion *bake, s16 frame);
extern s16 Hu3DMtxBakeNum;
extern f32 (*Hu3DMtxBakeBuf)[4][4];

#define EFFPOOL_TAG 31000

HuEffPool *HuEffPoolCreate(s32 dataNum, s16 count);
void *DataReadTemp(s32 dirAndFile);
void DataCloseTemp(void *data);

void HuEffPoolKill(HuEffPool *pool);

void Hu3DModelObjLink(s16 srcModelId, const char *name1, s16 dstModelId, const char *name2);
#include "common.h"
#include "game/object.h"
#include "1EA70.h"

// names of the head and hand models, defined in 24740.c
extern const char D_800CA810[];
extern const char D_800CA81C[];
extern const char D_800CA82C[];
extern const char D_800CA83C[];
extern const char D_800CA84C[];
extern const char D_800CA85C[];
extern const char D_800CA868[];
extern const char D_800CA878[];
extern const char D_800CA888[];
extern const char D_800CA898[];
extern const char D_800CA8A8[];
extern const char D_800CA8B8[];


int strcmp(const u8 *a, const u8 *b);

void MgHitEffMain(void);

void MgHitEffInit(void);

void MgHitEffStart(s16 type, f32 x, f32 y, f32 z);
void HuEffPoolScaleSet(HuEffPool *pool, f32 x, f32 y, f32 z);
s16 HuEffPoolStart(HuEffPool *pool, s16 camera, f32 x, f32 y, f32 z, s16 mode);

extern void *Hu3DMtxBakeIdx;
void hotRopeJump_MotionBakeNode(HmfData *hmf, s16 no, s16 part);

s32 Hu3DDisplayListModelCreate(s32 attr, void *dl, s32 mode);

HmfBakedMotion *Hu3DMotionBake(s16 model, s16 step);

#define HMFSPR_TEX_MASK(n) ((n) < 3 ? 1 : (n) < 5 ? 2 : (n) < 9 ? 3 : (n) < 17 ? 4 : (n) < 33 ? 5 : (n) < 65 ? 6 : (n) < 129 ? 7 : (n) < 257 ? 8 : 9)

void HmfSprExec(s32 steps);
extern HmfAnimData *HuAnimDataTbl;
extern s8 HmfPauseF;

void HuMemDelayedFreeAllWithTag(s16 arg0);

s32 Hu3DHookFuncCreate(s32 attr, void (*hook)(Gfx **, s32, s32), u8 mode);
void sObjMtxHookExec(s32 gfx, u8 *camMtxs);

void HuEffPoolUpdate(HuEffPool *pool);
void HuMtxL2F(Matrix4f, void *);
s16 HmfAnimLink(HmfData *model, u16 player, s16 bankNo, u8 *name);
void HmfAnimKill(s16);

u8 HmfSprInitF = 0;
s16 HmfSprFilterTbl[] = { 0, 12288, 8192 };
// data directory of each character
s16 HuCharFaceDirTbl[] = { 1, 2, 6, 3, 4, 5 };

// name of the texture with the face, first the detailed models
char *HuCharFaceTexTbl[] = {
    (char *) D_800CA8B8, (char *) D_800CA8A8, (char *) D_800CA898, (char *) D_800CA888,
    (char *) D_800CA878, (char *) D_800CA868, (char *) D_800CA85C, (char *) D_800CA84C,
    (char *) D_800CA83C, (char *) D_800CA82C, (char *) D_800CA81C, (char *) D_800CA810
};

u8 MgHitEffColorKey1[] = { 0, 255, 255, 255, 255, 10, 255, 255, 60, 204, 18, 255, 40, 0, 153, 255, 60, 0, 30, 30 };

u8 MgHitEffColorKey2[] = {
      0, 255, 255, 255, 255,  10, 255, 255, 100, 204,  18, 255, 120,   0, 153, 255,
    210,   0,   0,  30
};

u8 MgHitEffColorKey3[] = { 0, 240, 255, 150, 230, 10, 117, 255, 176, 178, 18, 255, 161, 0, 128, 255, 255, 59, 5 };

u8 MgHitEffColorKey4[] = {
      0, 222, 211, 199, 191,  10, 143, 121, 107, 140,  18,  92,  69,  61, 102, 255,
     46,  30,  28,  10
};

u8 MgHitEffColorKey5[] = {
      0, 201, 255, 250, 204,  10,  99, 255, 215, 153,  18,  41, 255, 161, 102, 255,
      0, 249, 106,  50
};

// Allocate room for count sprite models and their vertex and display list buffers.
void HmfSprInit(s16 num) {
    s16 i;
    HmfSprModel* spr;

    HmfSprMax = num;
    for (i = 0; i < Hu3DBufNum; i++) {
        *(&HmfSprBufTbl + i) = HuMemAllocTag(num << 7, 0x7530);
        *(&HmfSprGfxBufTbl + i) = HuMemAllocTag(num << 8, 0x7530);
    }
    HmfSprData = HuMemAllocTag(num * 0x24, 0x7530);
    for (i = 0; i < num; i++) {
        spr = &HmfSprData[i];
        spr->model = -1;
    }
    HmfSprInitF = 1;
    HmfSprBufferSet();
}

// Point at this frame's vertex and display list buffers.
void HmfSprBufferSet() {
    u8 bufNo;

    if (HmfSprInitF != 0) {
        bufNo = Hu3DBufNo;
        HmfSprVtxP = *(&HmfSprBufTbl + bufNo);
        HmfSprGfxP = *(&HmfSprGfxBufTbl + bufNo);
    }
}

// Make a sprite model from sprite animation data (-1 for none). Returns 0xFFFF on failure.
u16 HmfSprModelCreate(void *data, s32 attr, u8 sprAttr) {
    s16 i;
    s16 id;

    for (i = 0; i < HmfSprMax; i++) {
        if (HmfSprData[i].model == -1) {
            break;
        }
    }
    if (i == HmfSprMax) {
        return 0xFFFF;
    }
    id = Hu3DDisplayListModelCreate(attr, NULL, 4);
    if (id == -1) {
        return 0xFFFF;
    }
    HmfSprData[i].model = id;
    if (data != (void *)-1) {
        id = HuAnimDataRead(data);
        if (id == -1) {
            Hu3DModelKill(HmfSprData[i].model);
            HmfSprData[i].model = -1;
        }
    } else {
        id = -1;
    }
    HmfSprData[i].texture = id;
    HmfSprData[i].attr = sprAttr;
    HmfSprData[i].alpha = HmfSprData[i].r = HmfSprData[i].g = HmfSprData[i].b = 0xFF;
    HmfSprData[i].time = HmfSprData[i].elapsed = 0;
    HmfSprData[i].frame = HmfSprData[i].frameNo = 0;
    HmfSprData[i].colorKeys = NULL;
    return i;
}

// Make a second sprite model that shares another's animation.
u16 HmfSprModelLink(s16 index, s32 flags) {
    s16 id;

    id = HmfSprModelCreate((void*) -1, HmfModelData[HmfSprData[index].model].attr, flags);
    HmfSprData[id].texture = HmfSprData[index].texture;
    return id;
}

// Clear then set flags of a sprite model.
void HmfSprAttrChange(s16 index, u8 clearBits, u8 setBits) {
    HmfSprModel* spr;

    spr = &HmfSprData[index];
    spr->attr = spr->attr & ~clearBits;
    spr->attr = setBits | spr->attr;
}

// Set the current frame.
void HmfSprFrameSet(s16 index, u16 frame) {
    HmfSprData[index].frameNo = frame;
}

// Current frame.
u16 HmfSprFrameGet(s16 index) {
    return HmfSprData[index].frameNo;
}

// Set opacity (0xFF is solid).
void HmfSprAlphaSet(s16 index, u8 alpha) {
    s32 flag;

    if (index != -1) {
        HmfSprData[index].alpha = alpha;
        flag = (alpha != 0xFF) << 0x10;
        HmfModelObjAttrSet(HmfSprData[index].model, 0x10000, flag);
    }
}

// Set the color used by intensity images.
void HmfSprColorSet(s16 index, u8 r, u8 g, u8 b) {
    if (index != -1) {
        HmfSprData[index].r = r;
        HmfSprData[index].g = g;
        HmfSprData[index].b = b;
    }
}

// Restart the animation and show the model.
void HmfSprRestart(s16 index) {
    HmfSprModel* p;

    p = &HmfSprData[index];
    p->elapsed = 0;
    p->frameNo = 0;
    p->attr = p->attr & 0xFF7F;
    Hu3DModelAttrChange(p->model, 4, 0);
}

// Fade from one color and opacity to another over the length of the animation.
void HmfSprColorFadeSet(s16 index, s8 r0, s8 g0, s8 b0, u8 a0, u8 r1, u8 g1, u8 b1, u8 a1) {
    if (index != -1) {
        HmfSprAttrChange(index, 0x40, 0x40);
        HmfSprData[index].startR = r0;
        HmfSprData[index].startG = g0;
        HmfSprData[index].startB = b0;
        HmfSprData[index].startA = a0;
        HmfSprData[index].endR = r1;
        HmfSprData[index].endG = g1;
        HmfSprData[index].endB = b1;
        HmfSprData[index].endA = a1;
    }
}

// Drive color and opacity from a table of (time, r, g, b, a) bytes, ended by 0xFF.
void HmfSprColorKeySet(s16 index, s32 table) {
    if (index != -1) {
        HmfSprAttrChange(index, 0x40, 0x40);
        HmfSprData[index].colorKeys = table;
        HmfSprData[index].colorKeyTime = 0;
        HmfSprData[index].colorKeyNo = 0;
    }
}

// Each frame: build the display list and quad of every sprite model and advance it.
void HmfSprExec(s32 steps) {
    s16 i;
    s16 j;
    HmfSprModel *p;
    HmfData *hmf;
    HmfAnimData *anim;
    HmfAnimBank *entry;
    HmfAnimBmp *tex;
    u8 *key;
    u16 end;
    u8 *prev;
    s16 num;
    s16 den;
    f32 t;
    s16 w;
    s16 h;
    s16 x;
    s16 y;
    s16 nh;

    if (HmfSprInitF == 0) {
        return;
    }
    for (i = 0; i < HmfSprMax; i++) {
        if (HmfSprData[i].model == -1) {
            continue;
        }
        p = &HmfSprData[i];
        if (HmfModelData[p->model].attr & HU3D_ATTR_DISPOFF) {
            continue;
        }
        if ((u16)p->texture == 0xFFFF) {
            continue;
        }
        // The animation ended with the last frame: hide the model.
        if (p->attr & HMFSPR_ATTR_ENDED) {
            Hu3DModelAttrChange(p->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            p->attr &= (u16)~HMFSPR_ATTR_ENDED;
            continue;
        }
        hmf = HmfModelData[p->model].hmf;
        *hmf->dispList = HmfSprGfxP;
        anim = &HuAnimDataTbl[(u16)p->texture];
        entry = &anim->banks[p->frame];
        gDPSetCycleType(HmfSprGfxP++, G_CYC_1CYCLE);
        if (p->attr & HMFSPR_ATTR_COLOR) {
            // Color keys: time, red, green, blue, alpha. The list ends with 0xFF.
            if (p->colorKeys != NULL) {
                key = p->colorKeys;
                for (; *key != 0xFF; key += 5) {
                    if (p->elapsed < *key) {
                        break;
                    }
                }
                if (*key == 0xFF) {
                    end = entry->totalTime;
                } else {
                    end = *key;
                }
                prev = key - 5;
                num = p->elapsed - prev[0];
                den = end - prev[0];
                t = num / (f32)den;
                p->r = prev[1] + (key[1] - prev[1]) * t;
                p->g = prev[2] + (key[2] - prev[2]) * t;
                p->b = prev[3] + (key[3] - prev[3]) * t;
                p->alpha = prev[4] + (key[4] - prev[4]) * t;
            } else {
                t = p->elapsed / (f32)entry->totalTime;
                p->r = p->startR + (p->endR - p->startR) * t;
                p->g = p->startG + (p->endG - p->startG) * t;
                p->b = p->startB + (p->endB - p->startB) * t;
                p->alpha = p->startA + (p->endA - p->startA) * t;
            }
        }
        if (anim->colorNum == 1) {
            if (anim->flags & 0x8000) {
                gDPSetCombineLERP(HmfSprGfxP++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
            } else {
                gDPSetCombineMode(HmfSprGfxP++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
            }
            hmf->objs->attr |= HMF_OBJATTR_XLU;
            if (p->attr & HMFSPR_ATTR_NO_ZBUF) {
                gDPSetRenderMode(HmfSprGfxP++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
            } else {
                gDPSetRenderMode(HmfSprGfxP++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
            }
            gDPSetAlphaCompare(HmfSprGfxP++, G_AC_THRESHOLD);
            gDPSetBlendColor(HmfSprGfxP++, 0, 0, 0, 1);
            gDPSetPrimColor(HmfSprGfxP++, 0, 0, p->r, p->g, p->b, p->alpha);
        } else if (p->alpha == 0xFF) {
            if (p->attr & HMFSPR_ATTR_NO_ZBUF) {
                gDPSetRenderMode(HmfSprGfxP++, G_RM_AA_TEX_EDGE, G_RM_AA_TEX_EDGE2);
            } else {
                gDPSetRenderMode(HmfSprGfxP++, G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2);
            }
            gDPSetCombineMode(HmfSprGfxP++, G_CC_DECALRGBA, G_CC_DECALRGBA);
        } else {
            hmf->objs->attr |= HMF_OBJATTR_XLU;
            gDPSetAlphaCompare(HmfSprGfxP++, G_AC_THRESHOLD);
            gDPSetBlendColor(HmfSprGfxP++, 0, 0, 0, 1);
            gDPSetPrimColor(HmfSprGfxP++, 0, 0, 0, 0, 0, p->alpha);
            if (p->attr & HMFSPR_ATTR_NO_ZBUF) {
                gDPSetRenderMode(HmfSprGfxP++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
            } else {
                gDPSetRenderMode(HmfSprGfxP++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
            }
            gDPSetCombineLERP(HmfSprGfxP++, TEXEL0, 0, SHADE, 0, 0, TEXEL0, PRIMITIVE, TEXEL0, TEXEL0, 0, SHADE, 0, 0, TEXEL0, PRIMITIVE, TEXEL0);
        }
        gDPSetTextureFilter(HmfSprGfxP++, HmfSprFilterTbl[(p->attr & HMFSPR_ATTR_FILTER_MASK) >> 3]);
        gSPClearGeometryMode(HmfSprGfxP++, G_LIGHTING | G_CULL_BACK);
        gSPSetGeometryMode(HmfSprGfxP++, G_ZBUFFER);
        tex = &anim->images[entry->frames[p->frameNo].imageNo];
        w = tex->width;
        h = tex->height;
        if (anim->colorNum == 1) {
            gDPSetTextureLUT(HmfSprGfxP++, G_TT_NONE);
            if ((u8)anim->flags == 4) {
                gDPLoadTextureBlock_4b(HmfSprGfxP++, tex->data, G_IM_FMT_I, w, h, 0, G_TX_CLAMP,
                                       G_TX_CLAMP, HMFSPR_TEX_MASK((s16)tex->width),
                                       HMFSPR_TEX_MASK((s16)tex->height), G_TX_NOLOD, G_TX_NOLOD);
            } else {
                gDPLoadTextureBlock(HmfSprGfxP++, tex->data, G_IM_FMT_IA, G_IM_SIZ_8b, w, h, 0,
                                    G_TX_CLAMP, G_TX_CLAMP,
                                    HMFSPR_TEX_MASK((s16)tex->width), HMFSPR_TEX_MASK((s16)tex->height), G_TX_NOLOD,
                                    G_TX_NOLOD);
            }
        } else {
            gDPSetTextureLUT(HmfSprGfxP++, G_TT_RGBA16);
            if (anim->colorNum < 17) {
                gDPLoadTLUT_pal16(HmfSprGfxP++, 0, anim->palette);
                gDPLoadTextureBlock_4b(HmfSprGfxP++, tex->data, G_IM_FMT_CI, w, h, 0, G_TX_CLAMP,
                                       G_TX_CLAMP, HMFSPR_TEX_MASK((s16)tex->width),
                                       HMFSPR_TEX_MASK((s16)tex->height), G_TX_NOLOD, G_TX_NOLOD);
            } else {
                gDPLoadTLUT_pal256(HmfSprGfxP++, anim->palette);
                gDPLoadTextureBlock(HmfSprGfxP++, tex->data, G_IM_FMT_CI, G_IM_SIZ_8b, w, h, 0,
                                    G_TX_CLAMP, G_TX_CLAMP,
                                    HMFSPR_TEX_MASK((s16)tex->width), HMFSPR_TEX_MASK((s16)tex->height), G_TX_NOLOD,
                                    G_TX_NOLOD);
            }
        }
        gSPVertex(HmfSprGfxP++, osVirtualToPhysical(HmfSprVtxP), 4, 0);
        gSP1Quadrangle(HmfSprGfxP++, 0, 1, 2, 3, 0);
        // Four corners around the center of the picture.
        nh = -h;
        x = -tex->centerX;
        y = tex->centerY;
        HmfSprVtxP->v.ob[0] = x;
        HmfSprVtxP->v.ob[1] = y;
        HmfSprVtxP->v.ob[2] = 0;
        HmfSprVtxP->n.n[0] = HmfSprVtxP->n.n[1] = HmfSprVtxP->n.n[2] = -1;
        HmfSprVtxP->v.tc[0] = 0;
        HmfSprVtxP->v.tc[1] = 0;
        HmfSprVtxP->n.a = 255;
        HmfSprVtxP++;
        HmfSprVtxP->v.ob[0] = x;
        HmfSprVtxP->v.ob[1] = nh + y;
        HmfSprVtxP->v.ob[2] = 0;
        HmfSprVtxP->n.n[0] = HmfSprVtxP->n.n[1] = HmfSprVtxP->n.n[2] = -1;
        HmfSprVtxP->v.tc[0] = 0;
        HmfSprVtxP->v.tc[1] = (-nh - 1) << 5;
        HmfSprVtxP->n.a = 255;
        HmfSprVtxP++;
        HmfSprVtxP->v.ob[0] = w + x;
        HmfSprVtxP->v.ob[1] = nh + y;
        HmfSprVtxP->v.ob[2] = 0;
        HmfSprVtxP->n.n[0] = HmfSprVtxP->n.n[1] = HmfSprVtxP->n.n[2] = -1;
        HmfSprVtxP->v.tc[0] = (w - 1) << 5;
        HmfSprVtxP->v.tc[1] = (-nh - 1) << 5;
        HmfSprVtxP->n.a = 255;
        HmfSprVtxP++;
        HmfSprVtxP->v.ob[0] = w + x;
        HmfSprVtxP->v.ob[1] = y;
        HmfSprVtxP->v.ob[2] = 0;
        HmfSprVtxP->n.n[0] = HmfSprVtxP->n.n[1] = HmfSprVtxP->n.n[2] = -1;
        HmfSprVtxP->v.tc[0] = (w - 1) << 5;
        HmfSprVtxP->v.tc[1] = 0;
        HmfSprVtxP->n.a = 255;
        HmfSprVtxP++;
        gSPEndDisplayList(HmfSprGfxP++);
        // The next frame, unless the animation is stopped.
        if (!(p->attr & HMFSPR_ATTR_STOP) && (HmfPauseF == 0 || (HmfModelData[p->model].attr & HU3D_ATTR_NOPAUSE))) {
            for (j = 0; j < steps; j++) {
                p->time++;
                p->elapsed++;
                if (p->time >= entry->frames[p->frameNo].time) {
                    p->frameNo++;
                    p->time = 0;
                    if (entry->frameNum <= p->frameNo) {
                        if (p->attr & HMFSPR_ATTR_HIDE_END) {
                            p->attr |= HMFSPR_ATTR_ENDED;
                        }
                        // Stay on the last frame. With a time of -1 the animation starts again.
                        if ((p->attr & HMFSPR_ATTR_HOLD) || entry->frames[p->frameNo - 1].time != -1) {
                            p->frameNo--;
                            p->elapsed--;
                            break;
                        }
                        p->frameNo = 0;
                        p->elapsed = 0;
                    }
                }
            }
        }
    }
}

// Delete a sprite model.
void HmfSprKill(s32 index) {
    if (HmfSprInitF != 0) {
        if ((u16) HmfSprData[index].texture != 0xFFFF) {
            HuAnimDataRelease(HmfSprData[index].texture);
        }
        Hu3DModelKill(HmfSprData[index].model);
        HmfSprData[index].model = -1;
    }
}

// Delete all sprite models and free their memory.
void HmfSprClose() {
    s16 i;

    if (HmfSprInitF != 0) {
        for (i = 0; i < HmfSprMax; i++) {
            if (HmfSprData[i].model != -1) {
                HuAnimDataRelease(HmfSprData[i].texture);
            }
        }
        HuMemDelayedFreeAllWithTag(0x7530);
        HmfSprInitF = 0;
    }
}

// Bakes the matrices of a motion
HmfBakedMotion *Hu3DMotionBake(s16 model, s16 step) {
    HmfData *hmf = HmfModelData[model].hmf;
    Hu3DMotionInfo *s = &Hu3DMotionData[HmfModelData[model].motionNo];
    HmfBakedMotion *p = HuMemDirectMalloc(sizeof(HmfBakedMotion));

    p->mtx = HuMemDirectMalloc(((s->length + step) / step) * sizeof(Mtx) * hmf->nodeNum);
    p->mtxNo = HuMemDirectMalloc(hmf->nodeNum * sizeof(s16));
    p->length = s->length;
    p->step = step;
    Hu3DMotionBakeMain(model, step, p, -1);
    return p;
}

// Bake the motion for one named object only.
HmfBakedMotion *Hu3DMotionObjBake(s16 modelId, s16 step, const char *name) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    Hu3DMotionInfo *s = &Hu3DMotionData[HmfModelData[modelId].motionNo];
    s16 idx = Hu3DObjIndexGet(hmf, name);
    HmfBakedMotion *p = HuMemDirectMalloc(sizeof(HmfBakedMotion));

    p->mtx = HuMemDirectMalloc((s->length + step) / step * sizeof(Mtx));
    p->mtxNo = HuMemDirectMalloc(hmf->nodeNum * sizeof(s16));
    p->length = s->length;
    p->step = step;
    Hu3DMotionBakeMain(modelId, step, p, idx);
    return p;
}

// Bakes the matrices of a motion, for one node or for all (-1)
void Hu3DMotionBakeMain(s16 model, s16 step, HmfBakedMotion *anim, s16 part) {
    HmfData *hmf = HmfModelData[model].hmf;
    Hu3DMotionInfo *s = &Hu3DMotionData[HmfModelData[model].motionNo];
    s16 i;

    Hu3DMtxBakeBuf = anim->mtx;
    Hu3DMtxBakeIdx = anim->mtxNo;
    Hu3DMtxBakeNum = 0;
    for (i = 0; i < s->length; i += step) {
        Hu3DMotionExec(hmf, i, s, 1);
        Hu3DMtxStackNo = 0;
        hotRopeJump_MotionBakeNode(hmf, 0, part);
    }
}

// Works out the motion of one part of a model.
void hotRopeJump_MotionBakeNode(HmfData *hmf, s16 no, s16 part) {
    HmfNodeData *node = &hmf->nodes[no];
    f32 mtx[4][4];
    s8 changed = 0;
    s16 i;

    HuMtxIdentF(mtx);
    if (node->pos.x != 0.0f || node->pos.y != 0.0f || node->pos.z != 0.0f) {
        MtxTranslate(mtx, node->pos.x, node->pos.y, node->pos.z);
        changed = 1;
    }
    if (node->rot.x != 0.0f || node->rot.y != 0.0f || node->rot.z != 0.0f) {
        MtxRotate(mtx, node->rot.x, node->rot.y, node->rot.z);
        changed = 1;
    }
    if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f) {
        MtxScale(mtx, node->scale.x, node->scale.y, node->scale.z);
        changed = 1;
    }
    if (changed) {
        Hu3DMtxStackNo++;
        MtxMult(mtx, Hu3DMtxStack[Hu3DMtxStackNo - 1], Hu3DMtxStack[Hu3DMtxStackNo]);
    }
    if (Hu3DMtxBakeNum < hmf->nodeNum) {
        ((s16 *)Hu3DMtxBakeIdx)[no] = Hu3DMtxBakeNum;
    }
    if (part == -1 || part == no) {
        Hu3DMtxCopy((f32(*)[4])((Mtx *)Hu3DMtxBakeBuf + Hu3DMtxBakeNum++), Hu3DMtxStack[Hu3DMtxStackNo]);
    }
    for (i = 0; i < node->childNum; i++) {
        if ((node->children[i] & 0x8000) && node->children[i] != -1) {
            hotRopeJump_MotionBakeNode(hmf, node->children[i] & 0x7FFF, part);
        }
    }
    if (changed) {
        Hu3DMtxStackNo--;
    }
}

// Pose a model from a baked table at the given frame, and stop its own motion.
void Hu3DMotionBakeSet(s16 modelId, HmfBakedMotion *bake, s16 frame) {
    HmfData *hmf;
    s16 i;
    s16 idx;

    if (frame >= bake->length) {
        frame = bake->length - 1;
    }
    if (frame < 0) {
        frame = 0;
    }
    hmf = HmfModelData[modelId].hmf;
    HmfModelData[modelId].motionNo =-1;
    idx = hmf->nodeNum * (frame / bake->step);
    Hu3DMtxBakeNum = 0;
    Hu3DMtxBakeBuf = &bake->mtx[idx];
    for (i = 0; i < hmf->nodeNum; i++) {
        Hu3DMtxCopy(hmf->nodes[i].mtx, Hu3DMtxBakeBuf[bake->mtxNo[i]]);
    }
}

// Build a world matrix from the model's transform and one baked matrix.
void Hu3DMotionBakeMtxGet(s16 model, HmfBakedMtx *anim, f32 mtx[4][4], s16 frame) {
    HmfModel *m = &HmfModelData[model];

    if (frame >= anim->count) {
        frame = anim->count - 1;
    }
    if (frame < 0) {
        frame = 0;
    }
    HuMtxIdentF(mtx);
    if (m->posX != 0.0f || m->posY != 0.0f || m->posZ != 0.0f) {
        MtxTranslate(mtx, m->posX, m->posY, m->posZ);
    }
    if (m->rotX != 0.0f || m->rotY != 0.0f || m->rotZ != 0.0f) {
        MtxRotate(mtx, m->rotX, m->rotY, m->rotZ);
    }
    if (m->scaleX != 1.0f || m->scaleY != 1.0f || m->scaleZ != 1.0f) {
        MtxScale(mtx, m->scaleX, m->scaleY, m->scaleZ);
    }
    guMtxCatF(anim->mtx[frame / anim->step], mtx, mtx);
}

// Free a baked table.
void Hu3DMotionBakeKill(HmfBakedMotion *bake) {
    HuMemDirectFree(bake->mtx);
    HuMemDirectFree(bake->mtxNo);
    HuMemDirectFree(bake);
}

// Follows one object of a model: from now on its matrix without the camera is kept up to date. Returns the work, the matrix is at 0x04. Unused in the game.
void *Hu3DObjMtxHookCreate(s16 modelId, s8 *name) {
    s16 hookId;
    HmfModel *model;
    HmfObjMtxHook *work;

    model = &HmfModelData[modelId];
    work = HuMemAllocTag(0x48, (model->hmf->memTag + 1));
    hookId = Hu3DHookFuncCreate(0, sObjMtxHookExec, 2);
    work->hookId = hookId;
    HmfModelData[hookId].hookData = work;
    work->hmf = (HmfData *) model->hmf;
    work->objNo = Hu3DObjIndexGet(model->hmf, name);
    HuMtxIdentF((u8 *) work + 4);
    return work;
}

void HuMtxInverseAffineF(f32 m[4][4], f32 out[4][4]);

// Takes the camera out of the matrix that the object was drawn with.
void sObjMtxHookExec(s32 gfx, u8 *camMtxs) {
    Matrix4f mtx;
    Matrix4f invMtx;
    HmfObjMtxHook *work = HmfModelData[Hu3DLayerModelCur].hookData;

    HuMtxL2F(mtx, camMtxs + 0x40);
    HuMtxInverseAffineF(mtx, invMtx);
    HuMtxL2F(mtx, Hu3DSortList[work->hmf->sortNo][work->hmf->objs[work->objNo].sortNo].mtx);
    MtxMult(mtx, invMtx, work->mtx);
}

// Lets an object of one model be drawn in the place of an object of another model.
void Hu3DModelObjLink(s16 srcModelId, const char *name1, s16 dstModelId, const char *name2) {
    HmfData *src;
    HmfData *dst;
    s16 key;
    s16 key2;
    s16 i;
    s16 j;
    s16 k;
    s16 m;
    HmfHierNode *entry;
    HmfNodeData *node;

    src = HmfModelData[srcModelId].hmf;
    dst = HmfModelData[dstModelId].hmf;
    key = HmfStringHash(name1);
    for (i = 0; i < src->objNum; i++) {
        if (src->objs[i].nameHash == key && strcmp(dst->objs[i].name, &name1) != 0) {
            break;
        }
    }
    if (i == src->objNum) {
        osSyncPrintf("Can't find ObjName %s\n", name1);
        return;
    }
    key2 = HmfStringHash(name2);
    for (j = 0; j < dst->objNum; j++) {
        if (dst->objs[j].nameHash == key2 && strcmp(dst->objs[j].name, &name2) != 0) {
            break;
        }
    }
    if (j == dst->objNum) {
        osSyncPrintf("Can't find ObjName %s\n", name2);
        return;
    }
    if (dst->nodes == (HmfNodeData *)-1) {
        for (k = 0; k < dst->hierNum; k++) {
            entry = &dst->hier[k];
            if (entry->objNo == j) {
                entry->hmf = src;
                entry->objNo = i;
                return;
            }
        }
    } else {
        for (k = 0; k < dst->nodeNum; k++) {
            node = &dst->nodes[k];
            for (m = 0; m < node->childNum; m++) {
                if (node->children[m] == j) {
                    node->hmf = src;
                    node->children[m] = i;
                    break;
                }
            }
        }
    }
}

// Set the opacity of every object in the model.
void Hu3DModelTPLvlSet(s16 index, u8 alpha) {
    s16 i;
    HmfData* hmf;

    hmf = HmfModelData[index].hmf;
    for (i = 0; i < hmf->objNum; i++) {
        hmf->objs[i].tpLvl = alpha;
    }
}

// Prepare all objects and materials so their colors can be changed.
void Hu3DModelColorChangeInit(s16 index) {
    s16 i;
    HmfMaterial* material;
    HmfData* hmf;

    hmf = HmfModelData[index].hmf;
    HmfModelObjAttrSet(index, 0x110000, 0x110000);
    for (i = 0; i < hmf->matNum; i++) {
        hmf->materials[i].tpLvl = 0xFF;
        material = &hmf->materials[i];
        material->attr = material->attr | 5;
    }
    Hu3DModelRemakeStatic(index);
}

// Creates a pool of count sprite models that all show the picture dataNum.
HuEffPool *HuEffPoolCreate(s32 dataNum, s16 count) {
    HuEffPool *pool;
    void *data;
    s16 anim;
    s16 model;
    s16 i;

    pool = HuMemAllocTag(sizeof(HuEffPool), EFFPOOL_TAG);
    pool->count = count;
    pool->particles = HuMemAllocTag(count * sizeof(HuEffParticle), EFFPOOL_TAG);
    pool->modes = HuMemAllocTag(count, EFFPOOL_TAG);
    data = DataReadTemp(dataNum);
    anim = HuAnimDataRead(data);
    DataCloseTemp(data);
    for (i = 0; i < count; i++) {
        model = HmfSprModelCreate((void *)-1, 0x284, 8);
        pool->particles[i].model = model;
        HmfSprData[model].texture = anim;
        HmfSprAttrChange(model, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
        pool->modes[i] = 0;
    }
    pool->scale.x = pool->scale.y = pool->scale.z = 1.0f;
    pool->r = pool->g = pool->b = 0xFF;
    return pool;
}

// Removes every sprite model of the pool and frees it.
void HuEffPoolKill(HuEffPool *pool) {
    s16 i;

    for (i = 0; i < pool->count; i++) {
        HmfSprKill(pool->particles[i].model);
    }
    HuMemFree(pool->modes);
    HuMemFree(pool->particles);
    HuMemFree(pool);
}

// Moves and fades the effects of the pool. An effect is free again when its animation has ended.
void HuEffPoolUpdate(HuEffPool *pool) {
    HuEffParticle *particle;
    HmfAnimData *image;
    s16 model;
    s16 i;

    for (i = 0; i < pool->count; i++) {
        if (pool->modes[i] != 0) {
            particle = &pool->particles[i];
            model = HmfSprData[particle->model].model;
            image = &HuAnimDataTbl[(u16) HmfSprData[particle->model].texture];
            if (particle->wait != 0) {
                particle->wait--;
                if (particle->wait != 0) {
                    continue;
                }
                Hu3DModelAttrChange(model, 4, 0);
                HmfSprData[pool->particles[i].model].frameNo = 0;
            }
            switch (pool->modes[i]) {
                case 1:
                    if (image->colorNum != 1) {
                        HmfSprAlphaSet(particle->model, particle->fade.b[1]);
                    } else {
                        HmfSprAlphaSet(particle->model, ~particle->fade.b[1]);
                    }
                    break;
                case 2:
                    particle->pos.y += particle->speed;
                    particle->speed -= 0.3f;
                    Hu3DModelPosSet(model, particle->pos.x, particle->pos.y, particle->pos.z);
                    if (image->colorNum != 1) {
                        HmfSprAlphaSet(particle->model, particle->fade.b[1]);
                    } else {
                        HmfSprAlphaSet(particle->model, ~particle->fade.b[1]);
                    }
                    break;
                case 3:
                    particle->pos.y += particle->speed;
                    particle->speed -= 0.3f;
                    Hu3DModelPosSet(model, particle->pos.x, particle->pos.y, particle->pos.z);
                    break;
            }
            particle->fade.h += 15;
            if (HmfModelData[model].attr & 4) {
                pool->modes[i] = 0;
            }
        }
    }
}

// Starts a free effect of the pool at a position. mode picks how it moves. Returns its number or -1.
s16 HuEffPoolStart(HuEffPool *pool, s16 camera, f32 x, f32 y, f32 z, s16 mode) {
    HmfSprModel *anim;
    s16 model;
    HmfAnimData *image;
    s16 i;

    for (i = 0; i < pool->count; i++) {
        if (pool->modes[i] == 0) {
            break;
        }
    }
    if (i == pool->count) {
        return -1;
    }
    model = HmfSprData[pool->particles[i].model].model;
    pool->particles[i].pos.x = x;
    pool->particles[i].pos.y = y;
    pool->particles[i].pos.z = z;
    pool->particles[i].speed = 0.0f;
    pool->particles[i].fade.h = 0;
    pool->modes[i] = mode;
    pool->particles[i].camera = camera;
    pool->particles[i].wait = 0;
    image = &HuAnimDataTbl[(u16) HmfSprData[pool->particles[i].model].texture];
    if (image->colorNum != 1) {
        HmfSprAlphaSet(pool->particles[i].model, 0);
    } else {
        HmfSprAlphaSet(pool->particles[i].model, 0xFF);
    }
    Hu3DModelAttrChange(model, 4, 0);
    anim = &HmfSprData[pool->particles[i].model];
    anim->frameNo = anim->elapsed = 0;
    HmfSprColorSet(pool->particles[i].model, pool->r, pool->g, pool->b);
    Hu3DModelPosSet(model, x, y, z);
    Hu3DModelScaleSet(model, pool->scale.x, pool->scale.y, pool->scale.z);
    Hu3DModelCameraSet(model, (s16) (1 << camera));
    return i;
}

// Hides an effect for some frames before it starts.
void HuEffPoolWaitSet(HuEffPool *pool, s16 index, s16 wait) {
    s16 model;

    if (index != -1) {
        model = HmfSprData[pool->particles[index].model].model;
        if (wait == 0) {
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
            HmfSprData[pool->particles[index].model].frameNo = 0;
            pool->particles[index].wait = 0;
        } else {
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            pool->particles[index].wait = wait;
        }
    }
}

// Sets the size of the effects that are started next.
void HuEffPoolScaleSet(HuEffPool *pool, f32 x, f32 y, f32 z) {
    pool->scale.x = x;
    pool->scale.y = y;
    pool->scale.z = z;
}

// Sets the color of the effects that are started next.
void HuEffPoolColorSet(HuEffPool *pool, s8 r, s8 g, s8 b) {
    pool->r = r;
    pool->g = g;
    pool->b = b;
}

s32 HuCharFaceDataNoGet(s16 chr, s16 offset, s16 no);

// Loads a face animation of a character. flags: number of the animation, 0x80 for the head of the detailed model.
void HuCharFaceMotionLoad(s16 modelId, s16 chr, s32 flags) {
    s16 i;
    s32 offset;
    s16 no;
    void *data;

    for (i = 0; i < 4; i++) {
        HuCharFaceAnimTbl[chr][i] = -1;
    }
    offset = 6;
    if (flags & 0x80) {
        offset = 0;
    }
    no = flags & 0xF;
    data = DataRead(HuCharFaceDataNoGet(chr, (u8) offset, no));
    i = no;
    HuCharFaceAnimTbl[chr][i] = HmfAnimCreate(HmfModelData[modelId].hmf, data, 0, HuCharFaceTexTbl[chr + (u8) offset]);
    DataClose(data);
    Hu3DModelRemakeStatic(modelId);
    Hu3DModelDynamicFree(modelId);
}

// File number of a character's face animation.
s32 HuCharFaceDataNoGet(s16 chr, s16 offset, s16 no) {
    switch (no) {
        case 0:
            if (offset == 0) {
                return (HuCharFaceDirTbl[chr] << 16) | 0xA0;
            }
            return (HuCharFaceDirTbl[chr] << 16) | 0xA1;
        case 1:
            if (offset == 0) {
                return (HuCharFaceDirTbl[chr] << 16) | 0xA2;
            }
            return (HuCharFaceDirTbl[chr] << 16) | 0xA1;
    }
    return 0;
}

// Loads a face animation, or links the one that is already loaded to another model.
void HuCharFaceMotionLink(s16 modelId, s16 chr, s32 flags) {
    u8 offset = (flags & 0x80) ? 0 : 6;
    s16 no = flags & 0xF;
    void *data;
    s16 old;

    if (HuCharFaceAnimTbl[chr][no] == -1) {
        data = DataRead(HuCharFaceDataNoGet(chr, offset, no));
        HuCharFaceAnimTbl[chr][no] = HmfAnimCreate(HmfModelData[modelId].hmf, data, 0, HuCharFaceTexTbl[chr + offset]);
        DataClose(data);
    } else {
        old = HuCharFaceAnimTbl[chr][no];
        HuCharFaceAnimTbl[chr][no] = HmfAnimLink(HmfModelData[modelId].hmf, old, 0, HuCharFaceTexTbl[chr + offset]);
        HmfAnimKill(old);
    }
}

// Creates the pool of hit effects shared by the minigames.
void MgHitEffInit(void) {
    omAddObj(0x7F76, 0, 0, -1, (omObjFunc)MgHitEffMain);
    HuHitEffPool = HuEffPoolCreate(0x29, 10);
}

// Object function: updates the pool of hit effects.
void MgHitEffMain() {
    HuEffPoolUpdate(HuHitEffPool);
}

// Starts a hit effect at a position. type 0 and 1 are single flashes, the others are four flashes around the point.
void MgHitEffStart(s16 type, f32 x, f32 y, f32 z) {
    f32 posX;
    f32 posY;
    f32 posZ;
    s16 index;
    s16 slot;
    s16 model;
    s16 size;
    s16 i;

    if (type == 0) {
        HuEffPoolScaleSet(HuHitEffPool, 12.0f, 12.0f, 12.0f);
        index = HuEffPoolStart(HuHitEffPool, 0, x, y, z, 4);
        model = HuHitEffPool->particles[index].model;
        HmfModelObjAttrSet(HmfSprData[model].model, HMF_OBJATTR_BILLBOARD, HMF_OBJATTR_BILLBOARD);
        Hu3DModelTaskModeSet(HmfSprData[model].model, 0x1400);
        HmfSprColorKeySet(model, (s32)MgHitEffColorKey2);
        HmfSprData[model].attr |= HMFSPR_ATTR_NO_ZBUF;
    } else if (type == 1) {
        HuEffPoolScaleSet(HuHitEffPool, 12.0f, 12.0f, 12.0f);
        index = HuEffPoolStart(HuHitEffPool, 0, x, y, z, 4);
        model = HuHitEffPool->particles[index].model;
        HmfModelObjAttrSet(HmfSprData[model].model, HMF_OBJATTR_BILLBOARD, HMF_OBJATTR_BILLBOARD);
        Hu3DModelTaskModeSet(HmfSprData[model].model, 0x1400);
        HmfSprColorKeySet(model, (s32)MgHitEffColorKey5);
        HmfSprData[model].attr |= HMFSPR_ATTR_NO_ZBUF;
    } else {
        for (i = 0; i < 4; i++) {
            if (i == 0 || i == 3) {
                posX = x;
                posY = y;
                posZ = z;
            } else {
                posX = x + ((rand8() & 0x1F) - 16) * 12.0f;
                posY = y + ((rand8() & 0x1F) - 16) * 12.0f;
                posZ = z + ((rand8() & 0x1F) - 16) * 1.2f;
            }
            size = i * 2.4f + 12.0f;
            HuEffPoolScaleSet(HuHitEffPool, size, size, size);
            slot = HuEffPoolStart(HuHitEffPool, 0, posX, posY, posZ, 4);
            if (slot == -1) {
                break;
            }
            model = HuHitEffPool->particles[slot].model;
            HmfModelObjAttrSet(HmfSprData[model].model, HMF_OBJATTR_BILLBOARD, HMF_OBJATTR_BILLBOARD);
            Hu3DModelTaskModeSet(HmfSprData[model].model, 0x1400);
            switch (i) {
                case 0:
                    HmfSprColorKeySet(model, (s32)MgHitEffColorKey1);
                    break;
                case 1:
                    HmfSprColorKeySet(model, (s32)MgHitEffColorKey2);
                    break;
                case 2:
                    HmfSprColorKeySet(model, (s32)MgHitEffColorKey3);
                    break;
                case 3:
                    HmfSprColorKeySet(model, (s32)MgHitEffColorKey4);
                    break;
            }
            HuEffPoolWaitSet(HuHitEffPool, slot, i * 4);
            HmfSprData[model].attr |= HMFSPR_ATTR_NO_ZBUF;
        }
    }
}
