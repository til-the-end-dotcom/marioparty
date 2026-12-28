// Draws one sprite: picks the texture format, then draws the picture in strips that fit into texture memory.
// Mario Party 2: part of 84FF0.c. Mario Party 3: sprput.c.

#include "common.h"
#include "game/sprite.h"
#include "69010.h"

enum {
    SPR_LOAD_TILE_4B,
    SPR_LOAD_BLOCK_4B,
    SPR_LOAD_TILE,
    SPR_LOAD_BLOCK
};

extern s16 time;
void SprTexLoad(Gfx **gdl, HuSprite *sprite, u16 height, u16 uls, u16 ult, u16 lrs, u16 lrt, u16 cms, u16 cmt, u16 masks, u16 maskt);
void HuGfxLoadBlock4b(Gfx** arg0, s32 arg1, s32 fmt, u32 width, s32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);
void HuGfxLoadTile(Gfx** arg0, s32 timg, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);
void HuGfxLoadBlock(Gfx** arg0, s32 arg1, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);
void HuSprTexLoad2(Gfx **gdl, HuSprite *sprite, u16 height, u16 uls, u16 ult, u16 lrs, u16 lrt, u16 cms, u16 cmt, u16 masks, u16 maskt);

void HuGfxLoadBlock4bEx(Gfx** arg0, s32 arg1, s32 fmt, u32 width, s32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt, s32 rtile, s32 tmem);
void HuGfxLoadTileEx(Gfx** arg0, s32 timg, s32 fmt, s32 siz, s32 width, s32 arg5, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt, s32 rtile, s32 tmem);
void HuGfxLoadBlockEx(Gfx** arg0, s32 arg1, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt, s32 rtile, s32 tmem);
void PutSprite(Gfx **gdl, HuSprite *sprite);
void HuMtx2DSet(HuMtx2DF* arg0, f64 arg1, f64 arg2, f64 arg3);
void HuMtx2DApply(HuMtx2DOrg* arg0, HuMtx2DF* arg1, HuMtx2DL* arg2);

s32 HuSprTlutTmem = 256;
// Bit positions of the texture filter, RGB dither, cycle type and alpha compare settings in the other mode words.
s32 HuSprModeShiftTbl[4] = { 12, 6, 20, 0 };
// Alpha compare setting for bits 22 and 23 of the draw attributes: threshold, none, dither.
s32 HuSprAlphaCompareTbl[] = { 1, 0, 3 };
// Shift from texels to 8-byte words, for each texel size.
s32 HuSprWordShiftTbl[4] = { 4, 3, 2, 1 };

// For each line length in 8-byte words: how many lines can be loaded as one block without the start of a line drifting.
s16 HuSprBlockLineTbl[] = {
      0, 512, 256, 170, 128, 102,  85,  73,  64,  56,  51,  20,  42,  26,  14,  19,
     32,  13,  28,  26,   8,   9,   4,   4,   5,  20,  13,  18,   3,   6,   3,   2,
     16,   2,   2,   3,  14,   2,  13,   2,   1,  12,   4,   2,   2,   2,   2,   2,
      2,   4,  10,   0,   1,   2,   9,   0,   1,   8,   0,   2,   0,   1,   0,   1,
      8,   0,   0,   1,   0,   1,   0,   2,   0,   0,   1,   0,   6,   0,   0,   4,
      0,   0,   6,   0,   0,   0,   1,   0,   0,   0,   1,   0,   0,   0,   1,   0,
      0,   0,   2,   0,   0,   0,   0,   1,   0,   0,   0,   0,   4,   0,   0,   0,
      0,   0,   1,   0,   0,   0,   0,   0,   0,   4,   0,   0,   0,   0,   0,   0,
      0,   0,   2,   0,   0,   0,   0,   0,   0,   0,   0,   0,   1,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0
};

// For each line length in 8-byte words: how many lines fit into texture memory.
s16 HuSprTmemLineTbl[] = {
      0, 512, 256, 170, 128, 102,  85,  73,  64,  56,  51,  46,  42,  39,  36,  34,
     32,  30,  28,  26,  25,  24,  23,  22,  21,  20,  19,  19,  18,  18,  17,  17,
     16,  16,  15,  15,  14,  14,  13,  13,  13,  12,  12,  12,  11,  11,  11,  10,
     10,  10,  10,  10,   9,   9,   9,   9,   9,   8,   8,   8,   8,   8,   8,   8,
      8,   7,   7,   7,   7,   7,   7,   7,   7,   7,   6,   6,   6,   6,   6,   6,
      6,   6,   6,   6,   6,   6,   5,   5,   5,   5,   5,   5,   5,   5,   5,   5,
      5,   5,   5,   5,   5,   5,   5,   4,   4,   4,   4,   4,   4,   4,   4,   4,
      4,   4,   4,   4,   4,   4,   4,   4,   4,   4,   3,   3,   3,   3,   3,   3,
      3,   3,   3,   3,   3,   3,   3,   3,   3,   3,   3,   3,   3,   3,   3,   3,
      3,   3,   3,   3,   3,   3,   3,   3,   3,   3,   3
};

// Draws one sprite. Skips it if it is outside of the screen, sets up the texture format, blending and color, then PutSprite draws it.
void SprDisp(Gfx **gdl, HuSprite *sprite) {
    f32 quad[4][2];
    Gfx *gfx;
    HuSprBitmap *cel;
    f32 maxX;
    f32 maxY;
    f32 minX;
    f32 minY;
    f32 sx;
    f32 sy;
    f32 sinVal;
    f32 cosVal;
    s32 w;
    s32 idx;
    s32 i;
    s32 dsdx;
    u16 bits;

    maxX = maxY = -1.0f;
    minX = 321.0f;
    minY = 241.0f;
    if (sprite->res == NULL) {
        return;
    }
    sx = sprite->scaleX;
    sy = sprite->scaleY;
    if (!(sx > 0.0f) || !(sy > 0.0f)) {
        return;
    }
    cel = &sprite->res->images[sprite->imageNo];
    sinVal = sindf(sprite->rot);
    cosVal = cosdf(sprite->rot);
    quad[0][0] = sprite->x - (cel->centerX * sx * cosVal + cel->centerY * sy * -sinVal);
    quad[0][1] = sprite->y - (cel->centerX * sx * sinVal + cel->centerY * sy * cosVal);
    quad[1][0] = sprite->x + ((cel->width - cel->centerX) * sx * cosVal + cel->centerY * sy * -sinVal);
    quad[1][1] = sprite->y - ((cel->width - cel->centerX) * sx * sinVal + cel->centerY * sy * cosVal);
    quad[2][0] = sprite->x - (cel->centerX * sx * cosVal + (cel->height - cel->centerY) * sy * -sinVal);
    quad[2][1] = sprite->y + (cel->centerX * sx * sindf(sprite->rot) + (cel->height - cel->centerY) * sy * cosVal);
    quad[3][0] = sprite->x - ((cel->width - cel->centerX) * sx * cosVal + (cel->height - cel->centerY) * sy * -sinVal);
    quad[3][1] = sprite->y + ((cel->width - cel->centerX) * sx * sinVal + (cel->height - cel->centerY) * sy * cosVal);
    for (i = 0; i < 4; i++) {
        if (quad[i][0] >= maxX) {
            maxX = quad[i][0];
        }
        if (quad[i][0] <= minX) {
            minX = quad[i][0];
        }
        if (quad[i][1] >= maxY) {
            maxY = quad[i][1];
        }
        if (quad[i][1] <= minY) {
            minY = quad[i][1];
        }
    }
    if (maxX < 0.0f) {
        return;
    }
    if (minX > 320.0) {
        return;
    }
    if (maxY < 0.0f) {
        return;
    }
    if (minY > 240.0) {
        return;
    }
    gfx = *gdl;
    switch (sprite->res->pixelBits) {
        case 4:
            HuSprTexSiz = G_IM_SIZ_4b;
            if (sprite->res->palColorNum == 1) {
                HuSprTexFmt = G_IM_FMT_IA;
                gDPSetTextureLUT(gfx++, G_TT_NONE);
            } else {
                HuSprTexFmt = G_IM_FMT_CI;
                                    gDPLoadTLUT_pal16(gfx++, 0, sprite->res->palette);
                gDPSetTextureLUT(gfx++, G_TT_RGBA16);
                HuSprTlutTmem = 0x80;
            }
            HuSprTexLoadType = SPR_LOAD_TILE_4B;
            break;
        case 8:
            HuSprTexSiz = G_IM_SIZ_8b;
            if (sprite->res->palColorNum == 1) {
                HuSprTexFmt = G_IM_FMT_IA;
                gDPSetTextureLUT(gfx++, G_TT_NONE);
            } else {
                HuSprTexFmt = G_IM_FMT_CI;
                                    gDPLoadTLUT_pal256(gfx++, sprite->res->palette);
                gDPSetTextureLUT(gfx++, G_TT_RGBA16);
                HuSprTlutTmem = 0x80;
            }
            HuSprTexLoadType = SPR_LOAD_TILE;
            break;
        case 16:
            HuSprTexSiz = G_IM_SIZ_16b;
            if (sprite->res->palColorNum == 1) {
                HuSprTexFmt = G_IM_FMT_IA;
            } else {
                HuSprTexFmt = G_IM_FMT_RGBA;
            }
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            HuSprTlutTmem = 0x100;
            HuSprTexLoadType = SPR_LOAD_TILE;
            break;
        case 32:
            HuSprTexSiz = G_IM_SIZ_32b;
            HuSprTexFmt = G_IM_FMT_RGBA;
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            HuSprTlutTmem = 0x100;
            HuSprTexLoadType = SPR_LOAD_TILE;
            break;
        case 0x8000 | 4:
            HuSprTexSiz = G_IM_SIZ_4b;
            HuSprTexFmt = G_IM_FMT_I;
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            HuSprTlutTmem = 0x100;
            HuSprTexLoadType = SPR_LOAD_TILE_4B;
            break;
        case 0x8000 | 8:
            HuSprTexSiz = G_IM_SIZ_8b;
            HuSprTexFmt = G_IM_FMT_I;
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            HuSprTlutTmem = 0x100;
            HuSprTexLoadType = SPR_LOAD_TILE;
            break;
    }
    // The width in texture memory, rounded up to whole 8-byte words.
    w = (((cel->width << HuSprTexSiz) >> 4) << 4) >> HuSprTexSiz;
    if (w < cel->width) {
        w += 16 >> HuSprTexSiz;
    }
    // How many lines fit into texture memory. A palette takes half of it.
    switch (HuSprTexFmt) {
        case G_IM_FMT_CI:
            if ((0x1000 >> HuSprTexSiz) >= cel->height * w) {
                HuSprStripLineNum = cel->height;
            } else {
                HuSprStripLineNum = (0x1000 >> HuSprTexSiz) / w;
            }
            break;
        case G_IM_FMT_I:
            if (cel->height * w <= 0x1000) {
                HuSprStripLineNum = cel->height;
            } else {
                HuSprStripLineNum = 0x1000 / w;
            }
            break;
        default:
            if ((0x1000 * 2 >> HuSprTexSiz) >= cel->height * w) {
                HuSprStripLineNum = cel->height;
            } else {
                HuSprStripLineNum = (0x1000 * 2 >> HuSprTexSiz) / w;
            }
            break;
    }
    HuSprStripNum = cel->height / HuSprStripLineNum;
    HuSprStripRestNum = cel->height - HuSprStripNum * HuSprStripLineNum;
    // Load as one block if the length of a line allows it, which is faster.
    if (cel->width % (16 >> HuSprTexSiz) == 0 && ((cel->width * HuSprStripLineNum) << HuSprTexSiz) <= 0x1000) {
        idx = cel->width >> HuSprWordShiftTbl[HuSprTexSiz];
        if (HuSprBlockLineTbl[idx] >= HuSprStripLineNum || HuSprStripLineNum == HuSprTmemLineTbl[idx]) {
            HuSprTexLoadType++; // TILE to BLOCK
        }
    }
    dsdx = 4;
    gDPPipeSync(gfx++);
    gSPSetOtherMode(gfx++, G_SETOTHERMODE_H, HuSprModeShiftTbl[0], 2,
                    (((u32)sprite->drawAttr >> 2) & 3) << HuSprModeShiftTbl[0]);
    gSPSetOtherMode(gfx++, G_SETOTHERMODE_H, HuSprModeShiftTbl[1], 2,
                    ((((u32)sprite->drawAttr >> 4) ^ 3) & 3) << HuSprModeShiftTbl[1]);
    gSPSetOtherMode(gfx++, G_SETOTHERMODE_H, HuSprModeShiftTbl[2], 2,
                    (((u32)sprite->drawAttr >> 6) & 3) << HuSprModeShiftTbl[2]);
    gSPSetOtherMode(gfx++, G_SETOTHERMODE_L, HuSprModeShiftTbl[3], 2, HuSprAlphaCompareTbl[((u32)sprite->drawAttr >> 22) & 3]);
    // Copy mode: no alpha and no scaling, four pixels at a time.
    if (((u32) sprite->drawAttr >> 6) & 2) {
        gDPSetRenderMode(gfx++, 0, 0);
        gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
        HuSprTexStep = dsdx;
    } else {
        bits = sprite->res->pixelBits;
        switch (((u32) sprite->drawAttr >> 10) & 3) {
            case 0:
                if (sprite->drawAttr & HUSPR_ATTR_XLU) {
                    if (sprite->alpha == 0x100 && !(bits & 0x8000)) {
                        gDPSetRenderMode(gfx++, G_RM_TEX_EDGE, 0);
                    } else {
                        gDPSetRenderMode(gfx++, G_RM_XLU_SURF, 0);
                    }
                } else {
                    gDPSetRenderMode(gfx++, G_RM_OPA_SURF, 0);
                }
                break;
            case 1:
                if (sprite->drawAttr & HUSPR_ATTR_XLU) {
                    if (sprite->alpha == 0x100 && !(bits & 0x8000)) {
                        gDPSetRenderMode(gfx++, G_RM_AA_TEX_EDGE, 0);
                    } else {
                        gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, 0);
                    }
                } else {
                    gDPSetRenderMode(gfx++, G_RM_RA_OPA_SURF, G_RM_RA_OPA_SURF2);
                }
                break;
            case 2:
                if (sprite->drawAttr & HUSPR_ATTR_XLU) {
                    if (sprite->alpha == 0x100 && !(bits & 0x8000)) {
                        gDPSetRenderMode(gfx++, G_RM_AA_TEX_EDGE, 0);
                    } else {
                        gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, 0);
                    }
                } else {
                    gDPSetRenderMode(gfx++, G_RM_AA_OPA_SURF, 0);
                }
                break;
        }
        if (bits & 0x8000) {
            if (sprite->alpha == 0x100) {
                gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0);
            } else {
                gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
            }
        } else if (sprite->alpha == 0x100) {
            if (sprite->drawAttr & HUSPR_ATTR_ADDCOL) {
                gDPSetCombineLERP(gfx++, 1, PRIMITIVE, TEXEL0, PRIMITIVE, 0, 0, 0, TEXEL0, 1, PRIMITIVE, TEXEL0, PRIMITIVE, 0, 0, 0, TEXEL0);
            } else {
                gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
            }
        } else if (sprite->drawAttr & HUSPR_ATTR_ADDCOL) {
            gDPSetCombineLERP(gfx++, 1, PRIMITIVE, TEXEL0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 1, PRIMITIVE, TEXEL0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
        } else {
            gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        }
        gDPSetPrimColor(gfx++, 0, 0, sprite->color[0], sprite->color[1], sprite->color[2], sprite->alpha);
        HuSprTexStep = 1;
    }
    PutSprite(&gfx, sprite);
    *gdl = gfx;
}

void guMtxIdent(Mtx *m);

// Draws the picture of a sprite strip by strip: as rectangles, or as quads if it is rotated, wrapped or tiled.
void PutSprite(Gfx **gdl, HuSprite *sprite) {
    f32 mf[4][4];
    f32 org[2];
    Gfx *gfx;
    s32 cms;
    s32 cmt;
    s32 masks;
    s32 maskt;
    HuSprBitmap *cel = &sprite->res->images[sprite->imageNo];
    Vtx *vtx = NULL;
    f32 sx = sprite->scaleX;
    f32 sy = sprite->scaleY;
    s32 x0 = 0;
    s32 x1 = 0;
    f32 step = 0.0f;
    s32 texS = 0;
    s32 y0 = 0;
    f32 s0;
    f32 s1;
    Mtx *mtx;
    s32 dirS;
    s32 dirT;
    s32 flipT;
    s32 t;
    s32 i;
    s32 j;
    s32 k;

    gfx = *gdl;
    // Two cycle mode with half as many lines in each strip.
    if (sprite->drawAttr & HUSPR_ATTR_BLEND) {
        gDPSetCycleType(gfx++, G_CYC_2CYCLE);
        gDPPipeSync(gfx++);
        gDPSetCombineLERP(gfx++, TEXEL1, TEXEL0, PRIMITIVE_ALPHA, TEXEL0, TEXEL1, TEXEL0, PRIMITIVE, TEXEL0, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
        gDPSetRenderMode(gfx++, G_RM_PASS, G_RM_AA_XLU_SURF2);
        gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, sprite->alpha);
        HuSprStripNum *= 2;
        HuSprStripLineNum >>= 1;
    }
    // Repeat the picture to fill the rectangle.
    if ((sprite->drawAttr & HUSPR_ATTR_TILE) == HUSPR_ATTR_TILE) {
        sprite->texScaleX.f = (sprite->rectX1 - sprite->rectX0) / (cel->width * sx);
        sprite->texScaleY.f = (sprite->rectY1 - sprite->rectY0) / (cel->height * sy);
    }
    if (SPR_IS_TURNED(sprite)) {
        vtx = HuSprVtxBufPtr;
        mtx = (Mtx *) (vtx + (HuSprStripNum + 2) * 2);
        HuSprVtxBufPtr = (Vtx *) (mtx + 1);
        dirS = 0;
        if (sprite->drawAttr & HUSPR_ATTR_FLIP_X) {
            s0 = cel->width * 63.999;
            s1 = 0.0f;
        } else {
            s0 = 0.0f;
            s1 = cel->width * 63.999;
            dirS = 1;
        }
        for (i = 0; i < HuSprStripNum + 1; i++) {
            if (sprite->drawAttr & HUSPR_ATTR_FLIP_Y) {
                k = HuSprStripNum - i;
                dirT = 1;
            } else {
                k = i;
                dirT = 0;
            }
            if (sprite->drawAttr & HUSPR_ATTR_RECT) {
                vtx[k * 2].v.ob[0] = 0;
                vtx[k * 2 + 1].v.ob[0] = (sprite->rectX1 - sprite->rectX0) / sprite->texScaleX.f;
                vtx[k * 2].v.ob[1] = vtx[k * 2 + 1].v.ob[1] =
                    -(i * (sprite->rectY1 - sprite->rectY0 - HuSprStripRestNum) / HuSprStripNum + dirT * HuSprStripRestNum) / sprite->texScaleY.f;
            } else {
                vtx[k * 2].v.ob[0] = -cel->width * sx * (sprite->texScaleX.f - 1.0f) * (dirS ^ 1);
                vtx[k * 2 + 1].v.ob[0] = cel->width * sx;
                vtx[k * 2].v.ob[1] = vtx[k * 2 + 1].v.ob[1] = -(i * HuSprStripLineNum + dirT * HuSprStripRestNum) * sy;
            }
            vtx[i * 2].v.tc[0] = s0;
            vtx[i * 2 + 1].v.tc[0] = s1;
            vtx[i * 2].v.tc[1] = (i * HuSprStripLineNum) << 7;
            vtx[i * 2 + 1].v.tc[1] = (i * HuSprStripLineNum) << 7;
            if ((sprite->drawAttr & HUSPR_ATTR_WRAP_S) && sprite->maskS != 0) {
                vtx[k * 2 + 1].v.ob[0] += vtx[k * 2 + 1].v.ob[0] * (sprite->texScaleX.f - 1.0f) * dirS;
                vtx[i * 2].v.tc[0] *= sprite->texScaleX.f;
                vtx[i * 2 + 1].v.tc[0] *= sprite->texScaleX.f;
            }
            if ((sprite->drawAttr & HUSPR_ATTR_WRAP_T) && sprite->maskS != 0) {
                vtx[k * 2].v.ob[1] = vtx[k * 2].v.ob[1] * sprite->texScaleY.f + cel->height * (sprite->texScaleY.f - 1.0f) * dirT;
                vtx[k * 2 + 1].v.ob[1] = vtx[k * 2 + 1].v.ob[1] * sprite->texScaleY.f + cel->height * (sprite->texScaleY.f - 1.0f) * dirT;
                vtx[i * 2].v.tc[1] *= sprite->texScaleY.f;
                vtx[i * 2 + 1].v.tc[1] *= sprite->texScaleY.f;
            }
            for (j = 0; j < 2; j++) {
                vtx[i * 2 + j].v.ob[2] = -1;
                vtx[i * 2 + j].v.cn[0] = 0;
                vtx[i * 2 + j].v.cn[1] = 0;
                vtx[i * 2 + j].v.cn[2] = 0;
                vtx[i * 2 + j].v.cn[3] = 0xFF;
            }
        }
        if (HuSprStripRestNum != 0) {
            if (sprite->drawAttr & HUSPR_ATTR_RECT) {
                vtx[i * 2].v.ob[0] = 0;
                vtx[i * 2 + 1].v.ob[0] = (sprite->rectX1 - sprite->rectX0) / sprite->texScaleX.f;
                if (sprite->drawAttr & HUSPR_ATTR_FLIP_Y) {
                    dirT = 1;
                    vtx[i * 2].v.ob[1] = vtx[i * 2 + 1].v.ob[1] = 0;
                } else {
                    dirT = 0;
                    vtx[i * 2].v.ob[1] = vtx[i * 2 + 1].v.ob[1] = (sprite->rectY0 - sprite->rectY1) / sprite->texScaleY.f;
                }
            } else {
                vtx[i * 2].v.ob[0] = -cel->width * sx * (sprite->texScaleX.f - 1.0f) * (dirS ^ 1);
                vtx[i * 2 + 1].v.ob[0] = cel->width * sx;
                if (sprite->drawAttr & HUSPR_ATTR_FLIP_Y) {
                    dirT = 1;
                    vtx[i * 2].v.ob[1] = vtx[i * 2 + 1].v.ob[1] = 0;
                } else {
                    dirT = 0;
                    vtx[i * 2].v.ob[1] = vtx[i * 2 + 1].v.ob[1] = -cel->height * sy;
                }
            }
            vtx[i * 2].v.tc[0] = s0;
            vtx[i * 2 + 1].v.tc[0] = s1;
            vtx[i * 2].v.tc[1] = cel->height << 7;
            vtx[i * 2 + 1].v.tc[1] = cel->height << 7;
            if ((sprite->drawAttr & HUSPR_ATTR_WRAP_S) && sprite->maskS != 0) {
                vtx[i * 2 + 1].v.ob[0] += vtx[i * 2 + 1].v.ob[0] * (sprite->texScaleX.f - 1.0f) * dirS;
                vtx[i * 2].v.tc[0] *= sprite->texScaleX.f;
                vtx[i * 2 + 1].v.tc[0] *= sprite->texScaleX.f;
            }
            if ((sprite->drawAttr & HUSPR_ATTR_WRAP_T) && sprite->maskS != 0) {
                vtx[i * 2].v.ob[1] = vtx[i * 2].v.ob[1] * sprite->texScaleY.f + cel->height * (sprite->texScaleY.f - 1.0f) * dirT;
                vtx[i * 2 + 1].v.ob[1] = vtx[i * 2 + 1].v.ob[1] * sprite->texScaleY.f + cel->height * (sprite->texScaleY.f - 1.0f) * dirT;
                vtx[i * 2].v.tc[1] *= sprite->texScaleY.f;
                vtx[i * 2 + 1].v.tc[1] *= sprite->texScaleY.f;
            }
            for (j = 0; j < 2; j++) {
                vtx[i * 2 + j].v.ob[2] = -1;
                vtx[i * 2 + j].v.cn[0] = 0;
                vtx[i * 2 + j].v.cn[1] = 0;
                vtx[i * 2 + j].v.cn[2] = 0;
                vtx[i * 2 + j].v.cn[3] = 0xFF;
            }
        }
        if (sprite->drawAttr & HUSPR_ATTR_RECT) {
            org[0] = (sprite->rectX0 - sprite->rectX1) * cel->centerX / cel->width;
            org[1] = (sprite->rectY1 - sprite->rectY0) * cel->centerY / cel->height;
            sprite->x = sprite->rectX0 + (sprite->rectX1 - sprite->rectX0) * cel->centerX / cel->width;
            sprite->y = sprite->rectY0 + (sprite->rectY1 - sprite->rectY0) * cel->centerY / cel->height;
        } else {
            org[0] = -cel->centerX * sx;
            org[1] = cel->centerY * sy;
        }
        HuMtx2DSet(mf, sprite->x - 160, 120 - sprite->y, sprite->rot);
        guMtxIdent(mtx);
        HuMtx2DApply(org, mf, mtx);
        gSPMatrix(gfx++, osVirtualToPhysical(mtx), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    } else {
        if (sprite->drawAttr & HUSPR_ATTR_RECT) {
            x0 = sprite->rectX0;
            x1 = sprite->rectX1;
            y0 = sprite->rectY0;
            sx = (f32) (x1 - x0) / cel->width;
            sy = (f32) (sprite->rectY1 - y0) / cel->height;
            step = (sprite->rectY1 - y0) / HuSprStripNum;
        } else {
            x0 = sprite->x - cel->centerX * sx;
            x1 = x0 + cel->width * sx;
            y0 = sprite->y - cel->centerY * sy;
            step = HuSprStripLineNum * sy;
        }
        if (sprite->drawAttr & HUSPR_ATTR_FLIP_X) {
            texS = cel->width;
            dirS = -1;
        } else {
            texS = 0;
            dirS = 1;
        }
    }
    if (sprite->drawAttr & HUSPR_ATTR_WRAP_S) {
        masks = sprite->maskS;
        cms = (u32) sprite->drawAttr >> 18;
        cms--;
    } else {
        masks = 0;
        cms = 0;
    }
    if (sprite->drawAttr & HUSPR_ATTR_WRAP_T) {
        maskt = sprite->maskT;
        cmt = (u32) sprite->drawAttr >> 20;
        cmt--;
    } else {
        maskt = 0;
        cmt = 0;
    }
    // One strip for each part that fits into texture memory.
    for (i = 0; i < HuSprStripNum; i++) {
        SprTexLoad(&gfx, sprite, HuSprStripLineNum, 0, i * HuSprStripLineNum, cel->width - 1, (i + 1) * HuSprStripLineNum - 1, cms, cmt, masks, maskt);
        if (SPR_IS_TURNED(sprite)) {
            gSPVertex(gfx++, &vtx[i * 2], 4, 0);
            gSP2Triangles(gfx++, 0, 2, 3, 0, 0, 3, 1, 0);
        } else {
            if (sprite->drawAttr & HUSPR_ATTR_FLIP_Y) {
                dirT = -1;
                k = HuSprStripNum - 1;
                k -= i;
                flipT = 1;
                t = (i + 1) * (step / sy) - 1.0f;
            } else {
                k = i;
                dirT = 1;
                flipT = 0;
                t = k * (step / sy);
            }
            gSPScisTextureRectangle(gfx++, x0 << 2, (s16) (y0 + k * step + flipT * HuSprStripRestNum) << 2, x1 << 2,
                                    (s16) (y0 + (k + 1) * step + flipT * HuSprStripRestNum) << 2, G_TX_RENDERTILE, texS << 5, t << 5,
                                    (s32) (HuSprTexStep / sx * 1024.0f * dirS), (s32) (1.0f / sy * 1024.0f * dirT));
        }
    }
    if (HuSprStripRestNum != 0) {
        SprTexLoad(&gfx, sprite, HuSprStripRestNum, 0, i * HuSprStripLineNum, cel->width - 1, cel->height - 1, cms, cmt, masks, maskt);
        if (SPR_IS_TURNED(sprite)) {
            gSPVertex(gfx++, &vtx[i * 2], 4, 0);
            gSP2Triangles(gfx++, 0, 2, 3, 0, 0, 3, 1, 0);
        } else if (sprite->drawAttr & HUSPR_ATTR_FLIP_Y) {
            dirT = -1;
            t = cel->height - 1;
            gSPScisTextureRectangle(gfx++, x0 << 2, (s16) y0 << 2, x1 << 2, (s16) (y0 + HuSprStripRestNum * sy) << 2, G_TX_RENDERTILE,
                                    texS << 5, t << 5,
                                    (s32) (HuSprTexStep / sx * 1024.0f * dirS), (s32) (1.0f / sy * 1024.0f * dirT));
        } else {
            k = i;
            dirT = 1;
            t = k * (step / sy);
            gSPScisTextureRectangle(gfx++, x0 << 2, (s16) (y0 + k * step) << 2, x1 << 2, (s16) (y0 + cel->height * sy) << 2,
                                    G_TX_RENDERTILE, texS << 5, t << 5,
                                    (s32) (HuSprTexStep / sx * 1024.0f * dirS), (s32) (1.0f / sy * 1024.0f * dirT));
        }
    }
    gDPPipeSync(gfx++);
    *gdl = gfx;
}

// Load one piece of the cell's image, with the load command that fits its texel size.
// Mario Party 3: HuSprTexLoad
void SprTexLoad(Gfx **gdl, HuSprite *sprite, u16 height, u16 uls, u16 ult, u16 lrs, u16 lrt, u16 cms,
                        u16 cmt, u16 masks, u16 maskt) {
    HuSprBitmap *tex = &sprite->res->images[sprite->imageNo];
    Gfx *gfx = *gdl;

    switch (HuSprTexLoadType) {
        case SPR_LOAD_TILE_4B:
            gDPLoadTextureTile_4b(gfx++, tex->pixels, HuSprTexFmt, tex->width, height, uls, ult, lrs, lrt, 0, cms,
                                  cmt, masks, maskt, 0, 0);
            break;
        case SPR_LOAD_BLOCK_4B:
            HuGfxLoadBlock4b(&gfx, tex->pixels, HuSprTexFmt, tex->width, height, uls, ult, lrs, lrt, 0,
                               cms, cmt, masks, maskt, 0, 0);
            break;
        case SPR_LOAD_TILE:
            HuGfxLoadTile(&gfx, tex->pixels, HuSprTexFmt, HuSprTexSiz, tex->width, tex->height, uls,
                               ult, lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0);
            break;
        case SPR_LOAD_BLOCK:
            HuGfxLoadBlock(&gfx, tex->pixels, HuSprTexFmt, HuSprTexSiz, tex->width, height, uls,
                               ult, lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0);
            break;
    }
    if (sprite->drawAttr & HUSPR_ATTR_BLEND) {
        HuSprTexLoad2(&gfx, sprite, height, uls, ult, lrs, lrt, cms, cmt, masks, maskt);
    }
    *gdl = gfx;
}

// Loads the second tile used by two-cycle sprites (attribute BLEND).
void HuSprTexLoad2(Gfx **gdl, HuSprite *sprite, u16 height, u16 uls, u16 ult, u16 lrs, u16 lrt, u16 cms,
                        u16 cmt, u16 masks, u16 maskt) {
    HuSprBitmap *tex = &sprite->res->images[sprite->imageNo];
    Gfx *gfx = *gdl;

    switch (HuSprTexLoadType) {
        case SPR_LOAD_TILE_4B:
            gDPLoadMultiTile_4b(gfx++, tex->pixels, HuSprTlutTmem, 1, HuSprTexFmt, tex->width, height, uls, ult,
                                lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0);
            break;
        case SPR_LOAD_BLOCK_4B:
            HuGfxLoadBlock4bEx(&gfx, tex->pixels, HuSprTexFmt, tex->width, height, uls, ult, lrs, lrt, 0,
                               cms, cmt, masks, maskt, 0, 0, 1, HuSprTlutTmem);
            break;
        case SPR_LOAD_TILE:
            HuGfxLoadTileEx(&gfx, tex->pixels, HuSprTexFmt, HuSprTexSiz, tex->width, tex->height, uls,
                               ult, lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0, 1, HuSprTlutTmem);
            break;
        case SPR_LOAD_BLOCK:
            HuGfxLoadBlockEx(&gfx, tex->pixels, HuSprTexFmt, HuSprTexSiz, tex->width, height, uls,
                               ult, lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0, 1, HuSprTlutTmem);
            break;
    }
    *gdl = gfx;
}
