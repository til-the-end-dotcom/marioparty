// Tug o' War: camera, exit, the waving picture, the shape of the rope and the stick.

#include "common.h"

s8 tugOWar_ExitF = 0;

void tugOWar_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
}

extern s8 tugOWar_BowserGameF;
void GMesSprClose(void);

// Leaves the overlay at the end, or when the system asks for it.
void tugOWar_ExitWatch(omObjData *obj) {
    if (omSysExitReq == 1) {
        if (tugOWar_ExitF == 0) {
            if (tugOWar_BowserGameF == 0) {
                InitFadeOut(0, 20);
            } else {
                InitFadeOut(3, 20);
            }
            tugOWar_ExitF = 1;
        } else if (WipeStatGet() == 0) {
            HuAudSeqFadeOut(40);
            GMesSprClose();
            omOvlReturnEx(1);
        }
    }
}

s32 tugOWar_AnimLoad(s32 file) {
    s16 animNo;
    void *data;

    data = DataRead(file);
    animNo = SprAnimRead(data);
    DataClose(data);
    return animNo & 0xFFFF;
}

typedef struct { void *image; u16 width; u16 height; u16 centerX; u16 centerY; } WaveSpr;
s32 *SprAnimGet(s16);

// Draws a picture in thin strips that move to the left and right like a wave.
void tugOWar_WaveSprDraw(Gfx *dl, u16 animNo, s32 no, s32 x, s32 y, s32 offset, s32 step, f32 amplitude, s32 speed, s32 parts, f32 scale) {
    s32 angle = speed * offset;
    Gfx *gfx = dl;
    WaveSpr *sprite = &((WaveSpr *) *SprAnimGet(animNo))[no];
    s32 height = sprite->height / parts;
    s32 left = x - sprite->centerX * scale;
    s32 right = left + sprite->width * scale;
    s32 top = y - sprite->centerY * scale;
    s32 i;
    s32 j;
    s32 wave;

    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF);
    gDPSetTextureFilter(gfx++, G_TF_AVERAGE);
    gDPSetColorDither(gfx++, G_CD_BAYER);
    gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0);
    gDPSetPrimColor(gfx++, 0, 0, 255, 255, 0, 255);
    for (j = 0; j < parts; j++) {
        gDPLoadTextureTile_4b(gfx++, sprite->image, G_IM_FMT_I, sprite->width, sprite->height, 0, height * j, sprite->width - 1, height * (j + 1) - 1, 0, 0, 0, 0, 0, 0, 0);
        for (i = 0; i < height / step; i++) {
            wave = sindf(angle) * amplitude * 4.0f * scale;
            angle = (angle + speed) % 360;
            gSPScisTextureRectangle(gfx++, left * 4 + wave, (s16) (top + height * scale * j + step * scale * i) << 2, right * 4 + wave, (s32) (top + height * scale * j + step * scale * (i + 1)) * 4, 0, 0, (height * j + step * i) << 5, (s16) (1.0 / scale * 1024.0), (s16) (1.0 / scale * 1024.0));
        }
    }
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
}

// Shape between two models, written into a third.
void tugOWar_ModelBlend(s16 modelNo, s16 fromModel, s16 toModel, f32 rate) {
    HmfData *hmf;
    HmfVtx *vtx;

    hmf = HmfModelData[modelNo].hmf;
    vtx = hmf->vtx;
    hmf->vtx = HmfModelData[fromModel].hmf->vtx;
    Hu3DModelVtxBlend(modelNo, toModel, rate);
    HmfModelData[modelNo].hmf->vtx = vtx;
}

extern s8 ContStkY[4];

// Direction of the stick, or -1 near the middle.
f32 tugOWar_StickAngleGet(s8 padNo) {
    s8 y = ContStkY[padNo];
    s8 x = ContStkX[padNo];
    f32 fx;
    f32 fy;
    f32 angle;

    if (x > 60) {
        x = 60;
    }
    if (y > 60) {
        y = 60;
    }
    if (x < -60) {
        x = -60;
    }
    if (y < -60) {
        y = -60;
    }
    fx = x;
    fy = y;
    if (fx * fx + fy * fy > 100.0f) {
        angle = atan2df(fx, -fy) + 180.0f;
    } else {
        angle = -1.0f;
    }
    return angle;
}

// Unused in the game.
void tugOWar_MotionShiftSet(s16 modelNo, s16 motNo, s16 start, s16 time, u16 attr, u16 nextAttr) {
    s16 nextMotNo;
    HmfModel *model;

    model = &HmfModelData[modelNo];
    nextMotNo = model->nextMotionNo;
    if (nextMotNo != -1) {
        model->motionNo = nextMotNo;
        model->motionTime = model->nextMotionTime;
        model->motionAttr = (s16) (u16) model->nextMotionAttr;
        model->motionStart = model->nextMotionStart;
    }
    model->motionAttr = (s16) attr;
    model->nextMotionNo = motNo;
    model->nextMotionTime = (f32) start;
    model->blendTime = 0;
    model->blendLength = time;
    model->nextMotionAttr = (s16) nextAttr;
    model->nextMotionStart = 0.0f;
}
