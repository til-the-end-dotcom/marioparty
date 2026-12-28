// Knock Block Tower: the sky.
#include "common.h"
#include "KnockBlockTower.h"

u16 knockBlockTower_SkyDlNo = 0;

// Writes the display list for the sky: strips of clouds in three colors that move at different speeds.
void knockBlockTower_SkyDraw(SkyDl *dl, s16 sprite, s16 step, s32 posX, s32 posY, u16 count, f32 scaleX, f32 scaleY) {
    SprImage *image;
    Gfx *gfx;
    s32 i;
    s32 j;
    s32 n;
    s16 w;
    s16 h;
    s16 width;
    s16 x;
    s16 y;
    s16 shiftX;
    s16 shiftY;
    s32 cx;
    s32 data;
    s32 tileH;
    s32 height;

    image = *HuSprResTbl[sprite];
    data = image->data;
    gfx = (Gfx *) dl;
    h = image->height;
    width = image->width * scaleX;
    cx = image->centerX * scaleX;
    y = posY - (s32) (image->centerY * scaleY);
    x = posX - cx;
    shiftX = scaleX / 2.0f;
    shiftY = scaleY / 2.0f;
    w = image->width;
    if (w <= 80) {
        n = h / 40;
    } else if (w <= 160) {
        n = h / 20;
    } else if (w <= 320) {
        n = h / 10;
    } else if (w <= 640) {
        n = h / 5;
    } else {
        n = h;
    }
    if (n <= 0) {
        n = 1;
    }
    tileH = h / n;
    height = tileH * scaleY;
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, G_RM_NOOP2);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetColorDither(gfx++, G_CD_MAGICSQ);
    gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0);
    for (i = 0; i < count; i++) {
        switch (i % 3) {
            case 0:
                gDPSetPrimColor(gfx++, 0, 0, 0xD3, 0x98, 0x96, 0xFF);
                break;
            case 1:
                gDPSetPrimColor(gfx++, 0, 0, 0xF7, 0xFF, 0xC9, 0xFF);
                break;
            case 2:
                gDPSetPrimColor(gfx++, 0, 0, 0xDA, 0xBF, 0xBF, 0xFF);
                break;
        }
        for (j = 0; j < n; j++) {
            gDPLoadTextureTile(gfx++, data + w * tileH * j, G_IM_FMT_I, G_IM_SIZ_8b, w, tileH, 0, 0, w - 1, tileH - 1, 0, 0, 0, 0, 0, 0, 0);
            gSPScisTextureRectangle(gfx++, x << 2, (y + height * j) << 2, (x + width) << 2, (y + height * (j + 1)) << 2, 0, knockBlockTower_SkyStrips[i].pos, 0, 0x400 >> shiftX, 0x400 >> shiftY);
        }
        knockBlockTower_SkyStrips[i].pos -= knockBlockTower_SkyStrips[i].speed;
        if (knockBlockTower_SkyStrips[i].pos < -0xA00) {
            knockBlockTower_SkyStrips[i].pos += 0x1400;
        } else if (knockBlockTower_SkyStrips[i].pos > 0xA00) {
            knockBlockTower_SkyStrips[i].pos -= 0x1400;
        }
        y += step;
    }
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
}

// Draws the sky in the next display list.
void knockBlockTower_SkyMain(omObjData *obj) {
    SkyDl *dl;

    knockBlockTower_SkyDlNo++;
    if (knockBlockTower_SkyDlNo >= Hu3DBufNum) {
        knockBlockTower_SkyDlNo = 0;
    }
    dl = knockBlockTower_SkyDls[knockBlockTower_SkyDlNo];
    knockBlockTower_SkyDraw(dl, knockBlockTower_SkyAnims, 0x14, 0xA0, 0xA, 0xB, 2.0f, 2.0f);
    HmfModelData[knockBlockTower_SkyModel].hmf->dispList = (Gfx **) dl;
}

// Loads a sprite animation.
s32 knockBlockTower_AnimLoad(s32 file) {
    s16 anim;
    void *data;

    data = DataRead(file);
    anim = SprAnimRead(data);
    DataClose(data);
    return anim & 0xFFFF;
}

// Frees the display lists.
void knockBlockTower_SkyKill(void) {
    s32 i;

    for (i = 0; i < Hu3DBufNum; i++) {
        HuMemDirectFree(knockBlockTower_SkyDls[i]);
    }
}

// Creates the sky.
void knockBlockTower_SkyInit(omObjData *obj) {
    u16 i;

    obj->func_ptr = knockBlockTower_SkyMain;
    knockBlockTower_SkyAnims = knockBlockTower_AnimLoad(0x17000A);
    for (i = 0; i < Hu3DBufNum; i++) {
        knockBlockTower_SkyDls[i] = HuMemDirectMalloc(0x1900);
    }
    for (i = 0; i < 0xB; i++) {
        knockBlockTower_SkyStrips[i].speed = i * 4;
        knockBlockTower_SkyStrips[i].pos = (i * 0xA) - 0x50;
    }
    for (i = 0; i < Hu3DBufNum; i++) {
        knockBlockTower_SkyDraw(knockBlockTower_SkyDls[i], knockBlockTower_SkyAnims, 0x14, 0xA0, 0xA, 0xB, 2.0f, 2.0f);
    }
    knockBlockTower_SkyModel = Hu3DDisplayListModelCreate(0x99, (s32) *knockBlockTower_SkyDls, 0);
    (&knockBlockTower_SkyAnims)[1] = knockBlockTower_AnimLoad(0x170009);
    knockBlockTower_BackSpr = SprCreate(1, 0);
    SprAnimSet(knockBlockTower_BackSpr, 0, (&knockBlockTower_SkyAnims)[1], 0);
    SprAttrSet(knockBlockTower_BackSpr, 0, 0x02004000);
    SprPosSet(knockBlockTower_BackSpr, 0, 0xA0, 0x78);
    HuSprColorSet(knockBlockTower_BackSpr, 0, 0xED, 0xE6, 0xC1);
    SprScaleSet(knockBlockTower_BackSpr, 0, 160.0f, 120.0f);
    SprPrioSet(knockBlockTower_BackSpr, 0, 0x20);
}
