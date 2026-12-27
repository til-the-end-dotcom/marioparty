// Display list commands that load pictures into the texture memory, and matrices for turned sprites.

#include "common.h"

u32 HuSprSizBytesTbl[] = { 0, 1, 2, 4 };
u32 HuGfxSizLineBytesTbl[] = { 0, 1, 2, 2 };
s32 HuSprSizLoadBlockTbl[] = { 2, 2, 2, 3 };
u32 HuSprSizIncrTbl[] = { 3, 1, 0, 0 };
u32 HuSprSizShiftTbl[] = { 2, 1 };

// Load a part of a picture.
void HuGfxLoadTile(Gfx** gfxP, s32 timg, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt) {
    Gfx* gfx = *gfxP;

    gDPSetTextureImage(gfx++, fmt, siz, width, timg);
    gDPSetTile(gfx++, fmt, siz, ((lrs - uls + 1) * HuGfxSizLineBytesTbl[siz] + 7) >> 3, 0x0000, G_TX_LOADTILE, 0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadTile(gfx++, G_TX_LOADTILE, uls * 4, ult * 4, lrs * 4, lrt * 4);
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, siz, ((lrs - uls + 1) * HuGfxSizLineBytesTbl[siz] + 7) >> 3, 0x0000, G_TX_RENDERTILE, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, G_TX_RENDERTILE, uls * 4, ult * 4, lrs * 4, lrt * 4);

    *gfxP = gfx;
}

// The same with a choice of tile and place in the texture memory.
void HuGfxLoadTileEx(Gfx** gfxP, s32 timg, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt, s32 rtile, s32 tmem) {
    Gfx* gfx = *gfxP;

    gDPSetTextureImage(gfx++, fmt, siz, width, timg);
    gDPSetTile(gfx++, fmt, siz, ((lrs - uls + 1) * HuGfxSizLineBytesTbl[siz] + 7) >> 3, tmem, G_TX_LOADTILE, 0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadTile(gfx++, G_TX_LOADTILE, uls * 4, ult * 4, lrs * 4, lrt * 4);
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, siz, ((lrs - uls + 1) * HuGfxSizLineBytesTbl[siz] + 7) >> 3, tmem, rtile, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, rtile, uls * 4, ult * 4, lrs * 4, lrt * 4);

    *gfxP = gfx;
}

// Load whole lines of a picture in one piece, which is faster.
void HuGfxLoadBlock(Gfx** gfxP, s32 data, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt) {
    Gfx* gfx = *gfxP;
    s32 timg = data + ((width * ult) << (siz - 1));

    gDPSetTextureImage(gfx++, fmt, HuSprSizLoadBlockTbl[siz], 1, timg);
    gDPSetTile(gfx++, fmt, HuSprSizLoadBlockTbl[siz], 0, 0x0000, G_TX_LOADTILE, 0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0, ((width * height + HuSprSizIncrTbl[siz]) >> HuSprSizShiftTbl[siz]) - 1, CALC_DXT(width, HuSprSizBytesTbl[siz]));
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, siz, (width * HuGfxSizLineBytesTbl[siz] + 7) >> 3, 0x0000, G_TX_RENDERTILE, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, G_TX_RENDERTILE, uls * 4, ult * 4, lrs * 4, lrt * 4);

    *gfxP = gfx;
}

// The same for pictures with 4 bits for each pixel.
void HuGfxLoadBlock4b(Gfx** gfxP, s32 data, s32 fmt, u32 width, s32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt) {
    Gfx* gfx = *gfxP;
    s32 timg = data + ((width * ult) >> 1);

    gDPSetTextureImage(gfx++, fmt, G_IM_SIZ_16b, 1, timg);
    gDPSetTile(gfx++, fmt, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0, (((width * height) + 3) >> 2) - 1, CALC_DXT_4b(width));
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, G_IM_SIZ_4b, ((width >> 1) + 7) >> 3, 0x0000, G_TX_RENDERTILE, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, G_TX_RENDERTILE, uls * 4, ult * 4, lrs * 4, lrt * 4);

    *gfxP = gfx;
}

// HuGfxLoadBlock with a choice of tile and place in the texture memory.
void HuGfxLoadBlockEx(Gfx** gfxP, s32 data, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt, s32 rtile, s32 tmem) {
    Gfx* gfx = *gfxP;
    s32 timg = data + ((width * ult) << (siz - 1));

    gDPSetTextureImage(gfx++, fmt, HuSprSizLoadBlockTbl[siz], 1, timg);
    gDPSetTile(gfx++, fmt, HuSprSizLoadBlockTbl[siz], 0, tmem, G_TX_LOADTILE, 0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0, ((width * height + HuSprSizIncrTbl[siz]) >> HuSprSizShiftTbl[siz]) - 1, CALC_DXT(width, HuSprSizBytesTbl[siz]));
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, siz, (width * HuGfxSizLineBytesTbl[siz] + 7) >> 3, tmem, rtile, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, rtile, uls * 4, ult * 4, lrs * 4, lrt * 4);

    *gfxP = gfx;
}

// HuGfxLoadBlock4b with a choice of tile and place in the texture memory.
void HuGfxLoadBlock4bEx(Gfx** gfxP, s32 data, s32 fmt, u32 width, s32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt, s32 rtile, s32 tmem) {
    Gfx* gfx = *gfxP;
    s32 timg = data + ((width * ult) >> 1);

    gDPSetTextureImage(gfx++, fmt, G_IM_SIZ_16b, 1, timg);
    gDPSetTile(gfx++, fmt, G_IM_SIZ_16b, 0, tmem, G_TX_LOADTILE, 0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0, (((width * height) + 3) >> 2) - 1, CALC_DXT_4b(width));
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, G_IM_SIZ_4b, ((width >> 1) + 7) >> 3, tmem, rtile, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, rtile, uls * 4, ult * 4, lrs * 4, lrt * 4);

    *gfxP = gfx;
}

// Matrix that turns by rot degrees and moves to x, y.
void HuMtx2DSet(HuMtx2DF* mf, f64 x, f64 y, f64 rot) {
    f32 angle = (rot - ((s32) (rot / 360.0) * 360)) * 3.14158999999999988 / 180.0;

    mf->m00 = cosf(angle);
    mf->m01 = sinf(angle);
    mf->m10 = -sinf(angle);
    mf->m11 = cosf(angle);
    mf->m30 = x;
    mf->m31 = y;
}

// Move the matrix by the turned org and turn it into the format of the graphics chip.
void HuMtx2DApply(HuMtx2DOrg* org, HuMtx2DF* mf, HuMtx2DL* mtx) {
    mf->m30 = org->x * mf->m00 + mf->m30 + org->y * mf->m10;
    mf->m31 = org->x * mf->m01 + mf->m31 + org->y * mf->m11;
    mtx->unk_00 = (s32) (mf->m00 * 65536.0f) >> 16;
    mtx->unk_02 = (s32) (mf->m01 * 65536.0f) >> 16;
    mtx->unk_08 = (s32) (mf->m10 * 65536.0f) >> 16;
    mtx->unk_0A = (s32) (mf->m11 * 65536.0f) >> 16;
    mtx->unk_18 = (s32) (mf->m30 * 65536.0f) >> 16;
    mtx->unk_1A = (s32) (mf->m31 * 65536.0f) >> 16;
    mtx->unk_20 = mf->m00 * 65536;
    mtx->unk_22 = mf->m01 * 65536;
    mtx->unk_28 = mf->m10 * 65536;
    mtx->unk_2A = mf->m11 * 65536;
    mtx->unk_38 = mf->m30 * 65536;
    mtx->unk_3A = mf->m31 * 65536;
}