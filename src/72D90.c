// Screen transitions (Wipe), minigame messages such as "START" and "FINISH" (GMes), screen captures, and the information shown on the pause screen.
// Mario Party 2: 8FBB0.c, 69950.c. Mario Party 3: wipe.c, gamemes.c.

#include "common.h"
#include "engine/mallocblock.h"
#include "engine/process.h"
#include "stdarg.h"
#include "game/gamemes.h"
#include "game/sprite.h"
#include "72D90.h"

typedef struct WipeQuadWork {
    /* 0x00 */ Vtx* vtx;
    /* 0x04 */ Gfx* dl;
} WipeQuadWork; // sizeof 8

typedef struct WipeMask {
    /* 0x00 */ s16 width;
    /* 0x02 */ s16 height;
    /* 0x04 */ s32 img;
} WipeMask; // sizeof 8

typedef struct PauseInfo {
    /* 0x00 */ u8 type; // which names the text needs: 2 for 2 against 2, 3 for 1 against 3
    /* 0x01 */ char unk01;
    /* 0x02 */ u16 mes; // message of the first window
    /* 0x04 */ u16 mes2; // message of the second window, 0 for none
} PauseInfo; // sizeof 6

u32 strlen(const char*);
void* DataReadTemp(s32);
void DataCloseTemp(void*);
void HuMemDelayedFreeAllWithTag(s16 arg0);
s32 Hu3DHookFuncCreate(s32 attr, void (*hook)(Gfx **, s32, s32), u8 mode);
void HuGfxLoadTile(Gfx**, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s16 HuWinSprAdd(s16, s32, s16, s16, s16);
s16 HuWinSprIdGet(s16, s16);
void HuWinDispOff(s16);
void HuWinDispOn(s16);
s32 WipeFadeIn(Gfx**);
s32 WipeFadeOut(Gfx**);
void WipeFillDraw(Gfx**, u8, s32*);
s32 WipeCrossFadeIn(Gfx**);
s32 WipeCrossFadeOut(Gfx**);
void WipeScreenCapture(Gfx**, s32);
void WipeCaptureDraw(Gfx**);
void WipeImageDraw(Gfx**, s32);
s32 WipeQuadsIn(Gfx**);
s32 WipeQuadsOut(Gfx**);
Gfx* WipeQuadsDraw(Gfx*, Vtx*);
s32 WipeShrinkScreen(Gfx**);
s32 WipeCircleIn(Gfx**);
s32 WipeCircleOut(Gfx**);
void *WipeMaskRead(s32);
void WipeMaskDraw(Gfx**, f32, f32);
s32 WipeMask22In(Gfx**);
s32 WipeMask22Out(Gfx**);
s32 WipeMask23In(Gfx**);
s32 WipeMask23Out(Gfx**);
s32 WipeMask24In(Gfx**);
s32 WipeMask24Out(Gfx**);
s32 WipeMask25In(Gfx**);
s32 WipeMask25Out(Gfx**);
s32 WipeMask26In(Gfx**);
s32 WipeMask26Out(Gfx**);
s32 WipeMask27In(Gfx**);
s32 WipeMask27Out(Gfx**);
s32 WipeMask51In(Gfx**);
s32 WipeMask51Out(Gfx**);
void GMesInit(void);
void GMesCall(Gfx**);
void GMesSprClose();
s32 GMesStartAExec(GAMEMES *gMes, Gfx **gfx);
s16 GMesSprLoad(s16);
s32 GMesFinishAExec(GAMEMES*, Gfx**);
s32 GMesPictureExec(GAMEMES*, s32, s16);
void GMesPictureCreate(GAMEMES*, s32);
s32 GMesWinnerExec(GAMEMES *gMes, Gfx **gfx);
s32 GMesLoserExec(GAMEMES*, Gfx**);
s32 GMesTextZoomExec(GAMEMES*, Gfx**);
s32 GMesTextExec(GAMEMES*, Gfx**);
s32 GMesTimerExec(GAMEMES *gMes, Gfx **gfx);
s32 sGMesWordExec(GAMEMES*, char*, s16);
s32 GMesMgGreatExec(GAMEMES*, Gfx**);
s32 GMesMgBravoExec(GAMEMES*, Gfx**);
s32 GMesMgStrikeExec(GAMEMES*, Gfx**);
s32 GMesRecordExec(GAMEMES*, Gfx**);
s32 GMesReadyGoExec(GAMEMES*, Gfx**);
s32 GMesGameOverExec(GAMEMES*, Gfx**);
s32 GMesWinners2Exec(GAMEMES *gMes, Gfx **gfx);
s32 GMesTimeUpExec(GAMEMES*, Gfx**);
s32 GMesDrawExec(GAMEMES*, Gfx**);
s32 GMesGoalExec(GAMEMES*, Gfx**);
s32 GMesWinners3Exec(GAMEMES*, Gfx**);
void ScreenCaptureDrawOnce(Gfx**);
void ScreenCaptureDraw(Gfx**);
void PauseInfoProc();
s32 PauseInfoWindowCreate(s32, s16);

extern u8 fadeStatus;
extern Gfx* ScreenCaptureBuf;
extern s32 ScreenCaptureImg;
extern s8 ScreenCaptureFrames;
extern Gfx* ScreenCaptureDl;
extern s16 ScreenCaptureHookNo;
extern s16 ScreenCaptureDrawHookNo;
extern s32 currFrameBuffer;
extern WipeQuadWork* wipeQuadWork;
extern TextWindow* HuWinData;
extern s16 gMesWaitTimer;
extern GAMEMES GMesData[];
extern u8 WipeColorR;
extern u16 ContBtn[];
extern Process* pauseInfoProc;
extern s8 D_800F2CB8; // only set to 0
extern s16 pauseInfoWinSprRes;
extern u8 WipeColorG;
extern s16 pauseInfoPicSprRes;
extern f32 WipeDuration;
extern u8 GMesCloseF;
extern WipeMask wipeMask;
extern u8 gMesSprKeepF;
extern s16 gMesCharAnmTbl[];
extern s8 HmfPauseF;
extern Mtx wipeQuadProjMtx[];
extern u8 WipeColorB;
extern s16 gMesCharSprTbl[];
extern s8 pauseInfoDispF;
extern s8 gMesTimerId;
extern f32 WipeTime;
extern u8 WipeCaptureKeepF;
extern Mtx wipeQuadViewMtx[];
extern s32 WipeCaptureImg;
extern s8 omSysPauseEnableFlag;
extern s16 pauseInfoWinSprRes2;
extern s16 pauseInfoPicSprGrp;

extern s16 time;

#define WIPE_TAG 28000

#define SPARE_BUFFER 0x003D0800 // holds the smaller picture in WipeShrinkScreen: the depth buffer

#define FRAME_SEGMENT ((void *)0x02000000) // the frame buffer that is being drawn


u8 WipeType = 0;
void *WipeCaptureBuf = NULL;

Gfx HuWipeFillDL[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsDPSetRenderMode(G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2),
    gsDPSetPrimColor(0, 0, 0x00, 0x00, 0x00, 0xC0),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureFilter(G_TF_POINT),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsSPEndDisplayList()
};

s32 wipeFillGfx[4] = { -1, -1, -1, -1 };
Vp WipeQuadViewport = { { { 640, 480, 511, 0 }, { 640, 480, 511, 0 } } };

Gfx WipeShrinkDL[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_FILL),
    gsDPSetRenderMode(G_RM_NOOP, G_RM_NOOP2),
    gsDPSetFillColor(0x00000000),
    gsDPFillRectangle(0, 0, 319, 239),
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPEndDisplayList()
};

// Sounds for the end of "START" and "READY GO".
s16 gMesStartSeTbl[] = { 258, 262, 263, 257 };

// Which of the sounds above each minigame uses.
u8 gMesMgStartSeTbl[] = {
    3, 3, 3, 0, 2, 3, 3, 1, 3, 1, 3, 1, 3, 1, 1, 3,
    1, 1, 3, 0, 1, 1, 0, 1, 0, 3, 2, 3, 1, 0, 2, 2,
    3, 1, 2, 3, 3, 3, 3, 0, 2, 3, 1, 2, 1, 1, 1, 3,
    3, 2, 0, 0, 2, 3, 2, 3
};

// Order of the kana in the letter pictures.
u8 gMesCharTbl[] = {
    0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9A, 0x9B, 0x9C, 0x9D, 0x9E, 0x9F, 0xA0,
    0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF, 0xB0,
    0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7, 0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0x86, 0xBD, 0x87, 0x88,
    0x89, 0x8A, 0x8B, 0x8F, 0x8C, 0x8D, 0x8E
};

// Order of the kana with a voicing mark in the letter pictures.
u8 gMesVoicedCharTbl[] = {
    0x96, 0x97, 0x98, 0x99, 0x9A, 0x9B, 0x9C, 0x9D, 0x9E, 0x9F, 0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xAA,
    0xAB, 0xAC, 0xAD, 0xAE, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE
};

// Resets the screen transition state.
void WipeInit(void) {
    fadeStatus = 0;
    WipeState = 0;
    WipeColorB = 0;
    WipeColorG = 0;
    WipeColorR = 0;
    WipeCaptureKeepF = 0;

    GMesInit();
}

// Draws the current transition each frame.
void WipeExecAlways(Gfx** dl) {
    if (WipeState == 3) {
        if (WipeType == 254) {
            WipeCaptureDraw(dl);
        } else {
            WipeFillDraw(dl, 255, wipeFillGfx);
        }
        return;
    }

    GMesCall(dl);

    if (WipeState == 0) {
        return;
    }

    switch (WipeState) {
        case 1:
            switch (WipeType) {
                case 0:
                    fadeStatus = WipeFadeIn(dl);
                    break;
                case 254:
                    fadeStatus = WipeCrossFadeIn(dl);
                    break;
                case 253:
                    fadeStatus = WipeQuadsIn(dl);
                    break;
                case 252:
                    fadeStatus = 0;
                    break;
                case 1:
                    fadeStatus = WipeCircleIn(dl);
                    break;
                case 2:
                    fadeStatus = WipeMask22In(dl);
                    break;
                case 3:
                    fadeStatus = WipeMask23In(dl);
                    break;
                case 4:
                    fadeStatus = WipeMask24In(dl);
                    break;
                case 5:
                    fadeStatus = WipeMask25In(dl);
                    break;
                case 6:
                    fadeStatus = WipeMask26In(dl);
                    break;
                case 7:
                    fadeStatus = WipeMask27In(dl);
                    break;
                case 8:
                    fadeStatus = WipeMask51In(dl);
                    break;
            }
            WipeTime += 1.0f;
            if (fadeStatus == 0) {
                WipeColorSet(0, 0, 0);
                if (WipeCaptureBuf != NULL) {
                    if (WipeCaptureKeepF == 0) {
                        HuMemDirectFree(WipeCaptureBuf);
                    }
                    WipeCaptureBuf = NULL;
                }
                HuMemDelayedFreeAllWithTag(28000);
            }
            break;
        case 2:
            switch (WipeType) {
                case 0:
                    fadeStatus = WipeFadeOut(dl);
                    break;
                case 254:
                    fadeStatus = WipeCrossFadeOut(dl);
                    break;
                case 253:
                    fadeStatus = WipeQuadsOut(dl);
                    break;
                case 252:
                    fadeStatus = WipeShrinkScreen(dl);
                    break;
                case 1:
                    fadeStatus = WipeCircleOut(dl);
                    break;
                case 2:
                    fadeStatus = WipeMask22Out(dl);
                    break;
                case 3:
                    fadeStatus = WipeMask23Out(dl);
                    break;
                case 4:
                    fadeStatus = WipeMask24Out(dl);
                    break;
                case 5:
                    fadeStatus = WipeMask25Out(dl);
                    break;
                case 6:
                    fadeStatus = WipeMask26Out(dl);
                    break;
                case 7:
                    fadeStatus = WipeMask27Out(dl);
                    break;
                case 8:
                    fadeStatus = WipeMask51Out(dl);
                    break;
            }
            WipeTime += 1.0f;
            break;
    }

    if (fadeStatus == 0) {
        if (WipeState == 2) {
            WipeState = 3;
        } else {
            WipeState = 0;
        }
        WipeTime = 0.0f;
    }
}

// Starts uncovering the screen over `duration` frames. Type 0xFF reuses the last type.
// Mario Party 3: WipeCreateIn
// Mario Party 2: InitFadeIn
void SetFadeInTypeAndTime(s16 a, s16 b) {
    if (fadeStatus == 0) {
        WipeState = 1;
        fadeStatus = 1;
        if (a != 255) {
            WipeType = a;
        }
        WipeDuration = b;
        WipeTime = 0.0f;
    }
}

// Starts covering the screen over `duration` frames. Type 0xFF reuses the last type.
// Mario Party 3: WipeCreateOut
void InitFadeOut(s16 a, s16 b) {
    if (fadeStatus == 0) {
        WipeState = 2;
        fadeStatus = 1;
        if (a != 255) {
            WipeType = a;
        }
        WipeDuration = b;
        WipeTime = 0.0f;
    }
}

// Non-zero while a transition is running.
s32 WipeStatGet(void) {
    return fadeStatus;
}

// Sets the transition color. It goes back to black after a wipe in.
void WipeColorSet(u8 r, u8 g, u8 b) {
    WipeColorR = r;
    WipeColorG = g;
    WipeColorB = b;
}

// Color fade from covered to clear.
s32 WipeFadeIn(Gfx** dl) {
    if (WipeDuration == 0.0f) {
        return 0;
    }

    WipeFillDraw(dl, 255.0f - WipeTime / WipeDuration * 255.0f, wipeFillGfx);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

// Color fade from clear to covered.
s32 WipeFadeOut(Gfx** dl) {
    if (WipeDuration == 0.0f) {
        return 0;
    }

    WipeFillDraw(dl, WipeTime / WipeDuration * 255.0f, wipeFillGfx);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

// Fills the screen with the transition color at the given alpha.
void WipeFillDraw(Gfx** dl, u8 alpha, s32* unused) {
    gSPDisplayList((*dl)++, HuWipeFillDL);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombineMode((*dl)++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetPrimColor((*dl)++, 0, 0, WipeColorR, WipeColorG, WipeColorB, alpha);
    gDPFillRectangle((*dl)++, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
}

// Fades out the saved picture of the old screen over the new one, then frees it.
s32 WipeCrossFadeIn(Gfx **dl) {
    u8 alpha;

    if (WipeCaptureBuf == NULL) {
        return 0;
    }
    if (WipeDuration == 0.0f) {
        if (WipeCaptureKeepF == FALSE) {
            HuMemDirectFree(WipeCaptureBuf);
        }
        WipeCaptureBuf = NULL;
        return 0;
    }
    alpha = 255.0f - WipeTime / WipeDuration * 255.0f;
    gSPDisplayList((*dl)++, HuWipeFillDL);
    gDPSetCombineMode((*dl)++, G_CC_MODULATEI_PRIM, G_CC_MODULATEI_PRIM);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetPrimColor((*dl)++, 0, 0, 255, 255, 255, alpha);
    WipeImageDraw(dl, WipeCaptureImg);
    if (WipeTime >= WipeDuration) {
        if (WipeCaptureKeepF == FALSE) {
            HuMemDirectFree(WipeCaptureBuf);
        }
        WipeCaptureBuf = NULL;
        return 0;
    }
    return 1;
}

// Saves a picture of the current screen (first frame) and keeps showing it.
s32 WipeCrossFadeOut(Gfx** dl) {
    gSPDisplayList((*dl)++, HuWipeFillDL);

    if (WipeTime == 0.0f) {
        WipeCaptureBuf = HuMemDirectMalloc(153664);
        WipeCaptureImg = (s32) (WipeCaptureBuf + 63) & ~63;
        WipeScreenCapture(dl, WipeCaptureImg);
        return 1;
    }

    WipeImageDraw(dl, WipeCaptureImg);

    if (WipeTime > 1.0f) {
        return 0;
    }

    return 1;
}

// Draws the current frame into the image at `img`, in 64x16 tiles.
void WipeScreenCapture(Gfx** dl, s32 img) {
    s16 i;
    s16 j;

    gDPSetColorImage((*dl)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, img);

    for (i = 0; i < SCREEN_HEIGHT; i += 16) {
        for (j = 0; j < SCREEN_WIDTH; j += 64) {
            HuGfxLoadTile(dl, ((j + (i * SCREEN_WIDTH)) * 2) + 0x02000000, 0, 2, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0, 64, 16, 0, 2, 2, 0, 0, 0, 0);
            gSPTextureRectangle((*dl)++, j * 4, i * 4, (j + 64) * 4, (i + 16) * 4, G_TX_RENDERTILE, 0, 0, 0x0400, 0x0400);
        }
    }

    gDPSetColorImage((*dl)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, 0x02000000);
}

// Draws the saved screen picture while the screen is held covered.
void WipeCaptureDraw(Gfx** dl) {
    gSPDisplayList((*dl)++, HuWipeFillDL);
    WipeImageDraw(dl, WipeCaptureImg);
}

// Draws a 320x240 16-bit image to the screen in 64x16 tiles.
void WipeImageDraw(Gfx** dl, s32 img) {
    s16 i;
    s16 j;

    for (i = 0; i < SCREEN_HEIGHT; i += 16) {
        for (j = 0; j < SCREEN_WIDTH; j += 64) {
            HuGfxLoadTile(dl, img + (j + i * SCREEN_WIDTH) * 2, 0, 2, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0, 64, 16, 0, 2, 2, 0, 0, 0, 0);
            gSPTextureRectangle((*dl)++, j * 4, i * 4, (j + 64) * 4, (i + 16) * 4, G_TX_RENDERTILE, 0, 0, 0x0400, 0x0400);
        }
    }
}

// Shows the old picture as many small squares for 60 frames, then the new one.
s32 WipeQuadsIn(Gfx** dl) {
    WipeQuadWork* work;

    if (WipeTime == 0.0f) {
        work = wipeQuadWork = HuMemAllocTag(sizeof(WipeQuadWork), 28000);
        work->vtx = HuMemAllocTag(400 * sizeof(Vtx), 28000);
        work->dl = HuMemAllocTag(1000 * sizeof(Gfx), 28000);
        WipeQuadsDraw(work->dl, work->vtx);
    }

    work = wipeQuadWork;

    gSPDisplayList((*dl)++, work->dl);

    if (WipeTime >= 60.0f) {
        return 0;
    }

    return 1;
}

// Covering for the transition of squares: saves the picture that WipeQuadsIn cuts up.
s32 WipeQuadsOut(Gfx** dl) {
    return WipeCrossFadeOut(dl);
}

// Draws the picture cut into small squares in 3D.
Gfx* WipeQuadsDraw(Gfx* dl, Vtx* vtxBuf) {
    Gfx* gfx = dl;
    Vtx* vtx = vtxBuf;
    u16 perspNorm;
    s16 i;
    s16 j;

    gSPDisplayList(gfx++, HuWipeFillDL);
    gDPSetCombineMode(gfx++, G_CC_DECALRGB, G_CC_DECALRGB);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gSPTexture(gfx++, -1, -1, 0, G_TX_RENDERTILE, G_ON);

    guPerspective(&wipeQuadProjMtx[Hu3DCamBufNo], &perspNorm, 20.0f, 1.3333334f, 80.0f, 8000.0f, 1.0f);
    guLookAt(&wipeQuadViewMtx[Hu3DCamBufNo], 0.0f, 0.0f, 3000.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);

    gSPPerspNormalize(gfx++, &perspNorm);
    gSPViewport(gfx++, &WipeQuadViewport);
    gSPMatrix(gfx++, osVirtualToPhysical(&wipeQuadProjMtx[Hu3DCamBufNo]), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPMatrix(gfx++, VIRTUAL_TO_PHYSICAL(&wipeQuadViewMtx[Hu3DCamBufNo]), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);

    for (i = 96; i >= -120; i -= 24) {
        for (j = -160; j < 160; j += 32) {
            s32 ofs = (96 - i) * SCREEN_WIDTH + 160;

            HuGfxLoadTile(&gfx, WipeCaptureImg + (j + ofs) * 2, 0, 2, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0, 32, 24, 0, 2, 2, 5, 5, 0, 0);

            gSPVertex(gfx++, osVirtualToPhysical(vtx), 4, 0);
            gSP1Quadrangle(gfx++, 0, 1, 2, 3, 0);

            vtx->n.ob[0] = j * 10;
            vtx->n.ob[1] = i * 10;
            vtx->n.ob[2] = 0;
            vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
            vtx->n.tc[0] = 0;
            vtx->n.tc[1] = 768;
            vtx->n.a = 255;
            vtx++;

            vtx->n.ob[0] = j * 10;
            vtx->n.ob[1] = i * 10 + SCREEN_HEIGHT;
            vtx->n.ob[2] = 0;
            vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
            vtx->n.tc[0] = 0;
            vtx->n.tc[1] = 0;
            vtx->n.a = 255;
            vtx++;

            vtx->n.ob[0] = j * 10 + SCREEN_WIDTH;
            vtx->n.ob[1] = i * 10 + SCREEN_HEIGHT;
            vtx->n.ob[2] = 0;
            vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
            vtx->n.tc[0] = 1024;
            vtx->n.tc[1] = 0;
            vtx->n.a = 255;
            vtx++;

            vtx->n.ob[0] = j * 10 + SCREEN_WIDTH;
            vtx->n.ob[1] = i * 10;
            vtx->n.ob[2] = 0;
            vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = -1;
            vtx->n.tc[0] = 1024;
            vtx->n.tc[1] = 768;
            vtx->n.a = 255;
            vtx++;
        }
    }

    gSPEndDisplayList(gfx++);
    return gfx;
}

// Matches without --vr4300mul-off
s32 WipeShrinkScreen(Gfx **dl) {
    f32 scale;
    f32 inv;
    void *img;
    s16 y;
    s16 x;

    if (WipeDuration - 1.0f <= WipeTime) {
        WipeFillDraw(dl, 255, wipeFillGfx);
        return 0;
    }
    scale = 1.0f - WipeTime / WipeDuration;
    inv = 1.0f / scale;
    gSPDisplayList((*dl)++, HuWipeFillDL);
    gDPSetAlphaCompare((*dl)++, G_AC_THRESHOLD);
    gDPSetBlendColor((*dl)++, 0, 0, 0, 0);
    gDPSetTextureFilter((*dl)++, G_TF_BILERP);
    gDPSetScissor((*dl)++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
    img = currFrameBuffer;
    gDPSetColorImage((*dl)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, SPARE_BUFFER);
    gSPDisplayList((*dl)++, WipeShrinkDL);
    gDPSetCombineMode((*dl)++, G_CC_DECALRGB, G_CC_DECALRGB);
    gDPSetRenderMode((*dl)++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    for (y = 0; y < 240; y += 16) {
        for (x = 0; x < 320; x += 64) {
            HuGfxLoadTile(dl, (u8 *)img + (x + y * 320) * 2, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, 240, 0, 0, 64, 16, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
            gSPTextureRectangle((*dl)++, x * scale * 4.0f, y * scale * 4.0f, (x * scale + scale * 64.0f) * 4.0f,
                                (y * scale + scale * 16.0f) * 4.0f, G_TX_RENDERTILE, 0, 0, inv * 1024.0f, inv * 1024.0f);
        }
    }
    gDPSetColorImage((*dl)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, FRAME_SEGMENT);
    img = (void *)0x803D0800;
    for (y = 0; y < scale * 240.0f + 15.0f; y += 16) {
        for (x = 0; x < scale * 320.0f + 31.0f; x += 32) {
            HuGfxLoadTile(dl, (u8 *)img + (x + y * 320) * 2, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, 240, 0, 0, 32, 16, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
            gSPTextureRectangle((*dl)++, x * inv * 4.0f, y * inv * 4.0f, (x + 32) * inv * 4.0f, (y + 16) * inv * 4.0f,
                                G_TX_RENDERTILE, 0, 0, scale * 1024.0f, scale * 1024.0f);
        }
    }
    gDPPipeSync((*dl)++);
    gDPSetCombineMode((*dl)++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetRenderMode((*dl)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetPrimColor((*dl)++, 0, 0, 0, 0, 0, 8);
    gDPFillRectangle((*dl)++, 0, 0, 320, 240);
    return 1;
}

// Opens the screen from a growing circle.
s32 WipeCircleIn(Gfx** dl) {
    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(44);
    }

    WipeMaskDraw(dl, WipeTime / WipeDuration, 1.0f);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

// Closes the screen to a shrinking circle.
s32 WipeCircleOut(Gfx** dl) {
    f32 t;

    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(44);
    }

    t = (1.0f - WipeTime / WipeDuration) * 1.1f;
    WipeMaskDraw(dl, t, 1.0f);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

// Loads a mask picture from data file fileNo and records its size.
void *WipeMaskRead(s32 fileNo) {
    u8 *data = DataRead(fileNo);
    u8 *p = data + (data[2] << 8) + data[3];

    wipeMask.width = (p[4] << 8) + p[5];
    wipeMask.height = (p[6] << 8) + p[7];
    p = data + (p[2] << 8) + p[3];
    wipeMask.img = HuMemAllocTag(wipeMask.width * wipeMask.height, WIPE_TAG);
    HuMemCopy(p, wipeMask.img, wipeMask.width * wipeMask.height);
    DataClose(data);
    return data;
}

// Draws the mask centered at the size given by progress (1.0 = 320 wide) and fills the area outside it.
void WipeMaskDraw(Gfx** dl, f32 progress, f32 alpha) {
    s16 y0;
    s16 y1;
    s16 x0;
    s16 x1;
    f32 scale;

    if (progress == 0) {
        WipeFillDraw(dl, 255, wipeFillGfx);
        return;
    }

    gSPDisplayList((*dl)++, HuWipeFillDL);
    gDPSetAlphaCompare((*dl)++, G_AC_THRESHOLD);
    gDPSetBlendColor((*dl)++, 0, 0, 0, 1);
    gDPSetScissor((*dl)++, G_SC_NON_INTERLACE, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    gDPSetTextureFilter((*dl)++, G_TF_BILERP);
    gDPSetRenderMode((*dl)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCombineLERP((*dl)++, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0);
    gDPLoadTextureBlock((*dl)++, wipeMask.img, G_IM_FMT_I, G_IM_SIZ_8b, wipeMask.width, wipeMask.height, 0,
        G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetPrimColor((*dl)++, 0, 0, WipeColorR, WipeColorG, WipeColorB, alpha * 255.0f);

    x0 = 160.0f - progress * 160.0f;
    y0 = 120.0f - progress * 160.0f;
    x1 = 160.0f + progress * 160.0f;
    y1 = 120.0f + progress * 160.0f;
    scale = ((f32) x1 - x0) / wipeMask.width;

    gSPScisTextureRectangle((*dl)++, x0 * 4, y0 * 4, x1 * 4, y1 * 4, 0, 0, 0,
        (1.0f / scale) * 1024.0f, (1.0f / scale) * 1024.0f);
    gDPSetRenderMode((*dl)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCombineMode((*dl)++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetPrimColor((*dl)++, 0, 0, WipeColorR, WipeColorG, WipeColorB, alpha * 255.0f);

    if (y0 > 0) {
        gDPScisFillRectangle((*dl)++, 0, 0, SCREEN_WIDTH, y0);
    } else {
        y0 = 0;
    }

    if (y1 < SCREEN_HEIGHT) {
        gDPScisFillRectangle((*dl)++, 0, y1, SCREEN_WIDTH, SCREEN_HEIGHT);
    } else {
        y1 = SCREEN_HEIGHT;
    }

    if (x0 > 0) {
        gDPScisFillRectangle((*dl)++, 0, y0, x0, y1);
    }

    if (x1 < SCREEN_WIDTH) {
        gDPScisFillRectangle((*dl)++, x1, y0, SCREEN_WIDTH, y1);
    }
}

// Uncovers the screen through the growing shape of picture 22.
s32 WipeMask22In(Gfx** dl) {
    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(45);
    }

    WipeMaskDraw(dl, WipeTime / WipeDuration * 2.0f, 1.0f);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

// Covers the screen through the shrinking shape of picture 22.
s32 WipeMask22Out(Gfx** dl) {
    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(45);
    }

    WipeMaskDraw(dl, (1.0f - WipeTime / WipeDuration) * 2.0f, 1.0f);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

// Uncovers the screen through the growing shape of picture 23. In the second half, the color around it fades away.
s32 WipeMask23In(Gfx** dl) {
    f32 progress;
    f32 half;
    f32 alpha;

    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(46);
    }

    progress = WipeTime / WipeDuration * 2.0f;
    half = WipeDuration * 0.5f;
    if (half < WipeTime) {
        alpha = 1.0f - (WipeTime - half) / half;
    } else {
        alpha = 1.0f;
    }

    WipeMaskDraw(dl, progress, alpha);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

// Covers the screen through the shrinking shape of picture 23. In the first half, the color around it fades in.
s32 WipeMask23Out(Gfx** dl) {
    f32 progress;
    f32 half;
    f32 alpha;

    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(46);
    }

    progress = (1.0f - WipeTime / WipeDuration) * 2.0f;
    half = WipeDuration * 0.5f;
    if (half > WipeTime) {
        alpha = WipeTime / half;
    } else {
        alpha = 1.0f;
    }

    WipeMaskDraw(dl, progress, alpha);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

// Uncovers the screen through the growing shape of picture 24. In the second half, the color around it fades away.
s32 WipeMask24In(Gfx** dl) {
    f32 progress;
    f32 half;
    f32 alpha;

    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(47);
    }

    progress = WipeTime / WipeDuration * 2.0f;
    half = WipeDuration * 0.5f;
    if (half < WipeTime) {
        alpha = 1.0f - (WipeTime - half) / half;
    } else {
        alpha = 1.0f;
    }

    WipeMaskDraw(dl, progress, alpha);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

// Covers the screen through the shrinking shape of picture 24. In the first half, the color around it fades in.
s32 WipeMask24Out(Gfx** dl) {
    f32 progress;
    f32 half;
    f32 alpha;

    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(47);
    }

    progress = (1.0f - WipeTime / WipeDuration) * 2.0f;
    half = WipeDuration * 0.5f;
    if (half > WipeTime) {
        alpha = WipeTime / half;
    } else {
        alpha = 1.0f;
    }

    WipeMaskDraw(dl, progress, alpha);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

// Uncovers the screen through the growing shape of picture 25. In the second half, the color around it fades away.
s32 WipeMask25In(Gfx** dl) {
    f32 progress;
    f32 half;
    f32 alpha;

    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(48);
    }

    progress = WipeTime / WipeDuration * 2.0f;
    half = WipeDuration * 0.5f;
    if (half < WipeTime) {
        alpha = 1.0f - (WipeTime - half) / half;
    } else {
        alpha = 1.0f;
    }

    WipeMaskDraw(dl, progress, alpha);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

// Covers the screen through the shrinking shape of picture 25. In the first half, the color around it fades in.
s32 WipeMask25Out(Gfx** dl) {
    f32 progress;
    f32 half;
    f32 alpha;

    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(48);
    }

    progress = (1.0f - WipeTime / WipeDuration) * 2.0f;
    half = WipeDuration * 0.5f;
    if (half > WipeTime) {
        alpha = WipeTime / half;
    } else {
        alpha = 1.0f;
    }

    WipeMaskDraw(dl, progress, alpha);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

// Uncovers the screen through the growing shape of picture 26.
s32 WipeMask26In(Gfx** dl) {
    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(49);
    }

    WipeMaskDraw(dl, WipeTime / WipeDuration * 2.0f, 1.0f);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

// Covers the screen through the shrinking shape of picture 26.
s32 WipeMask26Out(Gfx** dl) {
    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(49);
    }

    WipeMaskDraw(dl, (1.0f - WipeTime / WipeDuration) * 2.0f, 1.0f);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

// Uncovers the screen through the growing shape of picture 27.
s32 WipeMask27In(Gfx** dl) {
    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(50);
    }

    WipeMaskDraw(dl, WipeTime / WipeDuration * 2.0f, 1.0f);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

// Covers the screen through the shrinking shape of picture 27.
s32 WipeMask27Out(Gfx** dl) {
    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(50);
    }

    WipeMaskDraw(dl, (1.0f - WipeTime / WipeDuration) * 2.0f, 1.0f);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

// Uncovers the screen through the growing shape of picture 51. In the second half, the color around it fades away.
s32 WipeMask51In(Gfx** dl) {
    f32 progress;
    f32 half;
    f32 alpha;

    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(51);
    }

    progress = WipeTime / WipeDuration * 2.0f;
    half = WipeDuration * 0.5f;
    if (half < WipeTime) {
        alpha = 1.0f - (WipeTime - half) / half;
    } else {
        alpha = 1.0f;
    }

    WipeMaskDraw(dl, progress, alpha);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

// Covers the screen through the shrinking shape of picture 51. In the first half, the color around it fades in.
s32 WipeMask51Out(Gfx** dl) {
    f32 progress;
    f32 half;
    f32 alpha;

    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(51);
    }

    progress = (1.0f - WipeTime / WipeDuration) * 2.0f;
    half = WipeDuration * 0.5f;
    if (half > WipeTime) {
        alpha = WipeTime / half;
    } else {
        alpha = 1.0f;
    }

    WipeMaskDraw(dl, progress, alpha);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

// Clear the message slots and mark every cached letter sprite as not loaded.
void GMesInit(void) {
    s16 i;

    D_800F2CB8 = 0;

    for (i = 0; i < 8; i++) {
        GMesData[i].mesNo = 0;
    }

    for (i = 0; i < 8; i++) {
        gMesCharSprTbl[i] = gMesCharAnmTbl[i] = -1;
    }

    GMesCloseF = 0;
    gMesTimerId = -1;
    gMesSprKeepF = 0;
}

// Runs every active message for one frame. When the last one ends, the letter sprites are freed.
void GMesCall(Gfx** gfx) {
    GAMEMES* gMes;
    s16 result = 0;
    s16 i;
    s16 j;

    if (HmfPauseF != 0 && GMesCloseF == 0) {
        return;
    }

    for (i = 0; i < 8; i++) {
        if (GMesData[i].stat == 0) {
            continue;
        }

        gMes = &GMesData[i];

        switch (gMes->mesNo) {
            case GMES_MES_START_A:
                result = GMesStartAExec(gMes, gfx);
                break;
            case GMES_MES_FINISH_A:
                result = GMesFinishAExec(gMes, gfx);
                break;
            case GMES_MES_WINNER:
                result = GMesWinnerExec(gMes, gfx);
                break;
            case GMES_MES_LOSER:
                result = GMesLoserExec(gMes, gfx);
                break;
            case GMES_MES_TEXT_ZOOM:
                result = GMesTextZoomExec(gMes, gfx);
                break;
            case GMES_MES_TEXT:
                result = GMesTextExec(gMes, gfx);
                break;
            case GMES_MES_TIMER:
                result = GMesTimerExec(gMes, gfx);
                break;
            case GMES_MES_GREAT:
                result = GMesMgGreatExec(gMes, gfx);
                break;
            case GMES_MES_BRAVO:
                result = GMesMgBravoExec(gMes, gfx);
                break;
            case GMES_MES_STRIKE:
                result = GMesMgStrikeExec(gMes, gfx);
                break;
            case GMES_MES_RECORD:
                result = GMesRecordExec(gMes, gfx);
                break;
            case GMES_MES_TIME_UP:
                result = GMesTimeUpExec(gMes, gfx);
                break;
            case GMES_MES_GOAL:
                result = GMesGoalExec(gMes, gfx);
                break;
            case GMES_MES_GAME_OVER:
                result = GMesGameOverExec(gMes, gfx);
                break;
            case GMES_MES_READY_GO:
                result = GMesReadyGoExec(gMes, gfx);
                break;
            case GMES_MES_WINNERS_2:
                result = GMesWinners2Exec(gMes, gfx);
                break;
            case GMES_MES_DRAW:
                result = GMesDrawExec(gMes, gfx);
                break;
            case GMES_MES_WINNERS_3:
                result = GMesWinners3Exec(gMes, gfx);
                break;
        }

        gMes->time++;
        if (gMes->time >= 16384) {
            gMes->time = 8192;
        }

        if (result == 0) {
            gMes->stat = 0;

            if (gMesSprKeepF == 0) {
                for (j = 0; j < 8; j++) {
                    if (GMesData[j].stat != 0 && GMesData[j].mesNo != GMES_MES_TIMER) {
                        break;
                    }
                }

                if (j == 8) {
                    GMesSprClose();
                }
            }
        }
    }
}

// Starts a message (GMES_MES_*). The other arguments depend on the message. Returns its slot, or -1.
s32 GMesCreate(s16 mesNo, ...) {
    GAMEMES* gMes;
    va_list args;
    s16 mesId;
    s32 chr; // required to match
    s16 i;

    va_start(args, mesNo);

    for (mesId = 0; mesId < 8; mesId++) {
        if (GMesData[mesId].stat == 0) {
            break;
        }
    }

    if (mesId == 8) {
        return -1;
    }

    gMes = &GMesData[mesId];
    gMes->stat = 1;
    gMes->mesNo = mesNo;
    gMes->time = 0;
    gMes->x = 160.0f;
    gMes->y = 120.0f;
    gMes->scaleY = 1.0f;
    gMes->scaleX = 1.0f;
    gMes->rot = 0.0f;
    gMes->alpha = 255;
    gMes->maxTime = 60;

    for (i = 0; i < 16; i++) {
        gMes->strGId[i] = -1;
        gMes->strSprId[i] = -1;
    }

    switch (mesNo) {
        case GMES_MES_WINNER:
        case GMES_MES_LOSER:
            gMes->step = chr = va_arg(args, s32);
            break;
        case GMES_MES_TEXT_ZOOM:
        case GMES_MES_TEXT:
            gMes->str = va_arg(args, s32);
            gMes->x = va_arg(args, s32);
            gMes->y = va_arg(args, s32);
            gMes->scaleX = va_arg(args, f64);
            gMes->scaleY = va_arg(args, f64);
            gMes->color = va_arg(args, s32);
            break;
        case GMES_MES_TIMER:
            gMesTimerId = mesId;
            gMes->step = va_arg(args, s32);
            gMes->x = va_arg(args, s32);
            gMes->y = va_arg(args, s32);
            gMes->x = 160.0f;
            gMes->y = 28.0f;
            break;
        case GMES_MES_WINNERS_2:
            gMes->step = chr = va_arg(args, s32);
            gMes->angle = chr = va_arg(args, s32);
            break;
        case GMES_MES_WINNERS_3:
            gMes->step = chr = va_arg(args, s32);
            gMes->angle = chr = va_arg(args, s32);
            gMes->alphaAngle = chr = va_arg(args, s32);
            gMes->y = 160.0f;
            break;
        case GMES_MES_START_A:
        case GMES_MES_FINISH_A:
        case GMES_MES_GAME_OVER:
        case GMES_MES_TIME_UP:
        case GMES_MES_GOAL:
            gMes->maxTime = 45;
            break;
    }

    gMesWaitTimer = 90;
    return mesId;
}

// OR of the states of all messages except the timer.
// Mario Party 2: GMesStatGet
s32 GMesStatAllGet(void) {
    s16 stat;
    s16 i;

    for (i = 0, stat = 0; i < 8; i++) {
        if (GMesData[i].mesNo != GMES_MES_TIMER) {
            stat |= GMesData[i].stat;
        }
    }

    return stat;
}

// State of one message.
s32 GMesStatGet(s16 mesId) {
    return GMesData[mesId].stat;
}

// Sets how long a message stays, although the name says Get.
void GMesMaxTimeGet(s16 mesId, s16 maxTime) {
    GMesData[mesId].maxTime = maxTime;
}

// Set a message's position.
void GMesPosSet(s16 mesId, f32 x, f32 y) {
    GMesData[mesId].x = x;
    GMesData[mesId].y = y;
}

// Asks a message to end.
void GMesKill(s16 mesId) {
    if (GMesData[mesId].stat != 0) {
        GMesData[mesId].stat = GMES_STAT_KILL;
    }
}

// End every message now.
void GMesClose(void) {
    gMesTimerId = -1;
    GMesCloseF = 1;
    GMesCall(&gMainGfxPos);
    GMesCloseF = 0;
    GMesSprClose();
    gMesSprKeepF = 0;
}

// Returns 1 while the game should still wait: it is paused, a message is running, or the delay after it has not passed and no player pressed A or B.
s32 GMesWait(void) {
    s32 stat;
    s32 i;

    if (HmfPauseF == 0 && omSysExitReq == 0) {
        stat = GMesStatAllGet();

        if (stat == 0 || stat & 2) {
            if (_CheckFlag(FLAG_ISLAND)) {
                return 0;
            }

            gMesWaitTimer--;
            if (gMesWaitTimer < 0) {
                return 0;
            }

            for (i = 0; i < MAX_PLAYERS; i++) {
                if (ContBtn[GwPlayer[i].port] & 0xC000) {
                    return 0;
                }
            }
        }
    }

    return 1;
}

// Sets the delay, in frames, used by GMesWait.
void GMesMaxWaitSet(s16 time) {
    gMesWaitTimer = time;
}

// Free the cached letter sprites, keeping the digits while a timer is shown.
// Mario Party 2: GMesGlyphKill
void GMesSprClose(void) {
    s16 i;

    for (i = 0; i < 8; i++) {
        if (i == 2 && gMesTimerId != -1) {
            continue;
        }
        if (gMesCharSprTbl[i] != -1) {
            SprAnimKill(gMesCharSprTbl[i]);
        }
        if (gMesCharAnmTbl[i] != -1) {
            SprAnimKill(gMesCharAnmTbl[i]);
        }
        gMesCharSprTbl[i] = gMesCharAnmTbl[i] = -1;
    }
}

// Free the sprite groups of one message.
void GMesSprKill(GAMEMES* gMes) {
    s16 i;

    for (i = 0; i < 16; i++) {
        if (gMes->strGId[i] != -1) {
            SprKill(gMes->strGId[i]);
        }
        if (gMes->strSprId[i] != -1) {
            SprAnimKill(gMes->strSprId[i]);
        }
    }
}

// "START": the letters grow and turn in, hold, then shrink away. The sound at the end depends on the minigame.
s32 GMesStartAExec(GAMEMES *gMes, Gfx **gfx) {
    f32 i;
    f32 time;
    f32 length;

    length = strlen("START");
    if (gMes->time == 0) {
        GMesFontCreate(gMes, "START", 1, -12, 0);
        SprPosSet(gMes->strGId[0], 0, 83, gMes->y);
    }
    if (gMes->time > gMes->maxTime || GMesCloseF != 0 || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        omSysPauseEnableFlag = 0;
        return 0;
    }
    if (gMes->time == 10) {
        PlaySound(0x41A);
    }
    if (gMes->time == 38) {
        PlaySound(gMesStartSeTbl[gMesMgStartSeTbl[GwSystem.mgNo]]);
    }
    if (gMes->time > gMes->maxTime - 10) {
        gMes->stat = GMES_STAT_DONE;
        time = gMes->time - (gMes->maxTime - 10);
        SprRotSet(gMes->strGId[0], 0, time * 5.0f);
        for (i = 0.0f; i < length; i += 1.0f) {
            SprScaleSet(gMes->strGId[0], i + 1.0f, 1.0f - time / 10.0f, 1.0f - time / 10.0f);
            HuSprAlphaSet(gMes->strGId[0], i + 1.0f, 255.0f - time * 25.5f);
        }
        return 1;
    }
    if (gMes->time >= 10) {
        return 1;
    }
    SprRotSet(gMes->strGId[0], 0, 180.0f - gMes->time * 20.0f);
    for (i = 0.0f; i < length; i += 1.0f) {
        SprScaleSet(gMes->strGId[0], i + 1.0f, gMes->time / 7.0f, gMes->time / 7.0f);
    }
    return 1;
}

// Mark all 16 strings of a message empty, then add the first one.
// Mario Party 2: GMesStrCreateFirst
s16 GMesFontMesCreate(GAMEMES* gMes, char* str, u8 flags, s16 x, s16 y) {
    s16 i;

    for (i = 0; i < 16; i++) {
        gMes->strGId[i] = -1;
        gMes->strSprId[i] = -1;
    }

    return GMesFontCreate(gMes, str, flags, x, y);
}

s32 GMesCharSprGet(u8 *arg0, s32 attr);

s16 HuWinStrLen(u8* str);

// Adds a text as a sprite group, one sprite for each letter. Returns the number of the text. Flag 1 selects the large font.
s16 GMesFontCreate(GAMEMES *mes, u8 *str, u8 flags, s16 x, s16 y) {
    u8 *c;
    s16 charWidth;
    u32 tile;
    s16 bank;
    s16 length;
    s16 group;
    s16 slot;
    s16 width;
    s16 i;
    s16 offset;

    length = HuWinStrLen(str);
    for (slot = 0; slot < 16; slot++) {
        if (mes->strSprId[slot] == -1 && mes->strGId[slot] == -1) {
            break;
        }
    }
    group = mes->strGId[slot] = SprCreate((u16) (length + 1), 5);
    charWidth = 15;
    if (flags & 1) {
        charWidth = 22;
    }
    c = str;
    width = 0;
    for (; *c != 0; c++) {
        if (*c >= 'a' && *c <= 'z') {
            width += 10;
        } else if (*c == '\\') {
            width += (charWidth == 15) ? 4 : 8;
        } else if (*c == 0x10 || *c == 0x20) {
            width += (charWidth == 15) ? 8 : 11;
        } else {
            width = charWidth + width;
        }
    }
    if (x == -1) {
        x = -(width / 2) + charWidth / 2;
    } else {
        x = -x;
    }
    if (y == -1) {
        y = 0;
    } else {
        y = -y;
    }
    for (i = 1; *str != 0; str++, i++) {
        tile = GMesCharSprGet(str, flags);
        bank = tile >> 16;
        SprAnimSet(group, i, bank, tile & 0xFF);
        offset = (*str >= 'a' && *str <= 'z') ? 1 : 0;
        SprPosSet(group, i, x, offset);
        HuSprAlphaSet(group, i, 255);
        SprPrioSet(group, i, 5);
        SprAttrReset(group, i, 0xFFFF);
        SprAttrSet(group, i, 0x1008);
        if (*str >= 'a' && *str <= 'z') {
            x += 10;
        } else if (*str == '\\') {
            x += (charWidth == 15) ? 8 : 12;
        } else if (*str == 0x10 || *str == 0x20) {
            x += (charWidth == 15) ? 8 : 11;
        } else {
            x = charWidth + x;
        }
        HuSprParentSet(group, i, 0);
        if (str[1] == 0x80 || str[1] == 0x81) {
            str++;
        }
    }
    SprAnimSet(group, 0, bank, 0);
    SprAttrSet(group, 0, HUSPR_ATTR_DISPOFF);
    HuSprParentSet(group, 0, -1);
    return slot;
}

// Sprite resource (upper 16 bits) and picture (lower 16 bits) for the character at str. The letter pictures are loaded on first use.
s32 GMesCharSprGet(u8* str, s32 attr) {
    u16 index;
    u16 anim;
    s16 flags;
    u8 c;
    u16 i;

    flags = attr;
    c = str[0];

    if (c >= 'A' && c <= 'Z') {
        if (flags & 1) {
            if (gMesCharAnmTbl[0] == -1) {
                anim = gMesCharAnmTbl[0] = GMesSprLoad(0x7D);
            } else {
                anim = gMesCharAnmTbl[0];
            }
        } else {
            if (gMesCharSprTbl[0] == -1) {
                anim = gMesCharSprTbl[0] = GMesSprLoad(0x7B);
            } else {
                anim = gMesCharSprTbl[0];
            }
        }
        index = c - 'A';
    } else if (c >= 'a' && c <= 'z') {
        if (!(flags & 1)) {
            if (gMesCharSprTbl[1] == -1) {
                anim = gMesCharSprTbl[1] = GMesSprLoad(0x88);
            } else {
                anim = gMesCharSprTbl[1];
            }
        }
        index = c - 'a';
    } else if (c >= '0' && c <= '9') {
        if (flags & 1) {
            if (gMesCharAnmTbl[2] == -1) {
                anim = gMesCharAnmTbl[2] = GMesSprLoad(0x7E);
            } else {
                anim = gMesCharAnmTbl[2];
            }
        } else {
            if (gMesCharSprTbl[2] == -1) {
                anim = gMesCharSprTbl[2] = GMesSprLoad(0x7C);
            } else {
                anim = gMesCharSprTbl[2];
            }
        }
        index = ASCII_DIGIT_TO_INT(c);
    } else if (c >= 134 && c <= 189) {
        if (flags & 1) {
            return 0;
        }

        if (str[1] == 128 || str[1] == 129) {
            if (gMesCharSprTbl[5] == -1) {
                anim = gMesCharSprTbl[5] = GMesSprLoad(0x82);
            } else {
                anim = gMesCharSprTbl[5];
            }
            for (i = 0; i < 20; i++) {
                if (c == gMesVoicedCharTbl[i]) {
                    break;
                }
            }
            if (str[1] == 129) {
                i += 5;
            }
        } else {
            if (gMesCharSprTbl[4] == -1) {
                anim = gMesCharSprTbl[4] = GMesSprLoad(0x81);
            } else {
                anim = gMesCharSprTbl[4];
            }
            for (i = 0; i < 55; i++) {
                if (c == gMesCharTbl[i]) {
                    break;
                }
            }
        }
        index = i;
    } else if (c >= 198 && c <= 253) {
        if (flags & 1) {
            return 0;
        }

        if (str[1] == 128 || str[1] == 129) {
            if (gMesCharSprTbl[7] == -1) {
                anim = gMesCharSprTbl[7] = GMesSprLoad(0x84);
            } else {
                anim = gMesCharSprTbl[7];
            }
            c -= 'A' - 1;
            for (i = 0; i < 20; i++) {
                if (c == gMesVoicedCharTbl[i]) {
                    break;
                }
            }
            if (str[1] == 129) {
                i += 5;
            }
        } else {
            if (gMesCharSprTbl[6] == -1) {
                anim = gMesCharSprTbl[6] = GMesSprLoad(0x83);
            } else {
                anim = gMesCharSprTbl[6];
            }
            c -= 'A' - 1;
            for (i = 0; i < 55; i++) {
                if (c == gMesCharTbl[i]) {
                    break;
                }
            }
        }
        index = i;
    } else {
        if (flags & 1) {
            if (gMesCharAnmTbl[3] == -1) {
                anim = gMesCharAnmTbl[3] = GMesSprLoad(0x80);
            } else {
                anim = gMesCharAnmTbl[3];
            }
        } else {
            if (gMesCharSprTbl[3] == -1) {
                anim = gMesCharSprTbl[3] = GMesSprLoad(0x7F);
            } else {
                anim = gMesCharSprTbl[3];
            }
        }

        switch (c) {
            case 132:
                index = 2;
                break;
            case 194:
            case 196:
                index = 1;
                break;
            case 195:
            case 197:
                index = 3;
                break;
            case 61:
                index = 4;
                break;
            case 92:
                index = 5;
                break;
            case 0:
            case 32:
            default:
                index = 0;
                break;
        }
    }

    return (anim << 16) | index;
}

// Load a letter sprite from the message data.
s16 GMesSprLoad(s16 fileNum) {
    void* data = DataReadTemp(fileNum);
    s16 ret = SprAnimRead(data);

    DataCloseTemp(data);
    return ret;
}

// Free one message's sprites and the cached letters.
void GMesKillAllSpr(GAMEMES* gMes) {
    GMesSprKill(gMes);
    GMesSprClose();
}

// The "FINISH" picture.
s32 GMesFinishAExec(GAMEMES* gMes, Gfx** gfx) {
    return GMesPictureExec(gMes, 720984, 1057);
}

// Show a given string with a sound. Over the last 10 frames it shrinks and fades while it hops up and falls.
s32 GMesStrExec(GAMEMES* gMes, char* str, s16 seNo) {
    f64 len;
    f32 t;
    f32 length;
    f32 i;

    len = strlen(str);
    length = len;

    if (gMes->time == 0) {
        GMesFontCreate(gMes, str, 1, -1, -1);
        SprPosSet(gMes->strGId[0], 0, 160, gMes->y);
        gMes->step = -1000;
        gMes->angle = 300;
        PlaySound(seNo);
        omSysPauseEnableFlag = 1;
    }

    if (gMes->time > gMes->maxTime || GMesCloseF != 0 || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        return 0;
    }

    if (gMes->time > gMes->maxTime - 10) {
        gMes->stat = GMES_STAT_DONE;
        t = gMes->time - (gMes->maxTime - 10);

        for (i = 0.0f; i < length; i++) {
            SprScaleSet(gMes->strGId[0], i + 1.0f, 1.8f - t / 6.0f, 1.8f - t / 6.0f);
            HuSprAlphaSet(gMes->strGId[0], i + 1.0f, 255.0f - t * 25.5f);
        }

        gMes->step += gMes->angle;
        gMes->y += gMes->step / 100.0f;

        SprPosSet(gMes->strGId[0], 0, 160, gMes->y);
    } else {
        for (i = 0.0f; i < length; i++) {
            SprScaleSet(gMes->strGId[0], i + 1.0f, 1.8f, 1.8f);
        }
    }

    return 1;
}

// Shows a word picture with a sound. Over the last 10 frames it shrinks and fades while it hops up and falls.
s32 GMesPictureExec(GAMEMES* gMes, s32 dataNum, s16 seNo) {
    f32 t;
    s16 i;

    if (gMes->time == 0) {
        GMesPictureCreate(gMes, dataNum);
        gMes->step = -1000;
        gMes->angle = 300;
        PlaySound(seNo);
        omSysPauseEnableFlag = 1;
    }

    if (gMes->time > gMes->maxTime || GMesCloseF != 0 || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        return 0;
    }

    if (gMes->time > gMes->maxTime - 10) {
        gMes->stat = GMES_STAT_DONE;
        t = gMes->time - (gMes->maxTime - 10);

        for (i = 0; i < 2; i++) {
            SprScaleSet(gMes->strGId[0], i, 1.0f - t / 10.0f, 1.0f - t / 10.0f);
            HuSprAlphaSet(gMes->strGId[0], i, 255.0f - t * 25.5f);
        }

        gMes->step += gMes->angle;
        gMes->y += gMes->step / 100.0f;

        SprPosSet(gMes->strGId[0], 0, 0xA0, gMes->y);
    } else {
        for (i = 0; i < 2; i++) {
            SprScaleSet(gMes->strGId[0], i, 1.0f, 1.0f);
        }
    }

    return 1;
}

// Make a sprite group from two pictures (dataNum and the one after it), the second drawn as a shine.
void GMesPictureCreate(GAMEMES* gMes, s32 dataNum) {
    void* data;
    s16 res;
    s16 res2;
    s16 group;

    data = DataReadTemp(dataNum);
    gMes->strSprId[0] = res = SprAnimRead(data);
    DataCloseTemp(data);

    data = DataReadTemp(dataNum + 1);
    gMes->strSprId[1] = res2 = SprAnimRead(data);
    DataCloseTemp(data);

    gMes->strGId[0] = group = SprCreate(2, 5);

    SprAnimSet(group, 0, res, 0);
    HuSprAlphaSet(group, 0, 0xFF);
    SprPrioSet(group, 0, 5);
    SprAttrReset(group, 0, 0xFFFF);
    SprAttrSet(group, 0, 0x1008);
    SprPosSet(group, 0, 0xA0, gMes->y);
    HuSprParentSet(group, 0, -1);
    SprAnimSet(group, 1, res2, 0);
    HuSprAlphaSet(group, 1, 0xFF);
    SprPrioSet(group, 1, 6);
    SprAttrReset(group, 1, 0xFFFF);
    SprAttrSet(group, 1, 0x1008);
    HuSprColorSet(group, 1, 0x45, 2, 0x85);
    HuSprParentSet(group, 1, 0);
}

char *gMesCharNameTbl[] = {
    "MARIO",
    "LUIGI",
    "PEACH",
    "YOSHI",
    "WARIO",
    "DK",
    "ALL"
};

// What the pause screen shows for each minigame.
PauseInfo pauseInfoTbl[] = {
    { 0, 0, 922, 0 },
    { 0, 0, 923, 0 },
    { 0, 0, 924, 0 },
    { 1, 0, 925, 0 },
    { 1, 0, 926, 0 },
    { 0, 0, 927, 0 },
    { 0, 0, 928, 0 },
    { 1, 0, 929, 0 },
    { 1, 0, 930, 0 },
    { 3, 0, 931, 0 },
    { 0, 0, 932, 0 },
    { 1, 0, 933, 0 },
    { 0, 0, 934, 0 },
    { 1, 0, 935, 0 },
    { 1, 0, 936, 0 },
    { 0, 0, 937, 0 },
    { 3, 0, 938, 939 },
    { 3, 0, 940, 941 },
    { 0, 0, 942, 0 },
    { 1, 0, 943, 0 },
    { 1, 0, 944, 0 },
    { 3, 0, 945, 946 },
    { 1, 0, 947, 0 },
    { 1, 0, 948, 0 },
    { 1, 0, 949, 0 },
    { 0, 0, 950, 0 },
    { 1, 0, 951, 0 },
    { 0, 0, 952, 0 },
    { 1, 0, 953, 0 },
    { 2, 0, 954, 0 },
    { 1, 0, 955, 0 },
    { 3, 0, 956, 957 },
    { 0, 0, 958, 0 },
    { 1, 0, 959, 0 },
    { 1, 0, 960, 0 },
    { 3, 0, 961, 962 },
    { 1, 0, 963, 0 },
    { 1, 0, 964, 0 },
    { 1, 0, 965, 0 },
    { 2, 0, 966, 0 },
    { 1, 0, 967, 0 },
    { 0, 0, 968, 0 },
    { 2, 0, 969, 970 },
    { 1, 0, 971, 0 },
    { 1, 0, 972, 0 },
    { 1, 0, 973, 974 },
    { 1, 0, 975, 0 },
    { 2, 0, 976, 0 },
    { 1, 0, 977, 0 },
    { 2, 0, 978, 979 },
    { 3, 0, 980, 981 },
    { 3, 0, 982, 0 },
    { 3, 0, 983, 0 },
    { 0, 0, 984, 0 },
    { 3, 0, 985, 986 },
    { 1, 0, 987, 0 }
};

// One winner: the character's name and "WINS!".
s32 GMesWinnerExec(GAMEMES *gMes, Gfx **gfx) {
    char text[] = "WINS\xC4";
    f32 length0 = strlen(gMesCharNameTbl[gMes->step]);
    f32 length1 = strlen(text);
    f32 width;
    f32 x;
    f32 scale;
    f32 time;
    f32 i;

    if (gMes->time == 0) {
        GMesFontCreate(gMes, (u8 *) gMesCharNameTbl[gMes->step], 1, -1, -1);
        GMesFontCreate(gMes, (u8 *) text, 1, -1, -1);
        width = length0 + length1 + 1.0f;
        x = (320.0f - width * 24.0f) / 2.0f;
        x += strlen(gMesCharNameTbl[gMes->step]) * 12;
        SprPosSet(gMes->strGId[0], 0, x, gMes->y + 40.0f);
        x = 320.0f - (320.0f - width * 24.0f) / 2.0f;
        x -= strlen(text) * 12;
        SprPosSet(gMes->strGId[1], 0, x, gMes->y + 40.0f);
        for (i = 0.0f; i < length0; i += 1.0f) {
            SprAttrSet(gMes->strGId[0], i + 1.0f, HUSPR_ATTR_DISPOFF);
        }
        for (i = 0.0f; i < length1; i += 1.0f) {
            SprAttrSet(gMes->strGId[1], i + 1.0f, HUSPR_ATTR_DISPOFF);
        }
    }
    if (GMesCloseF != 0 || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        return 0;
    }
    time = gMes->time - 20;
    scale = sindf(time * 10.0f) / 8.0f + 1.0f;
    for (i = 0.0f; i < length0; i += 1.0f) {
        SprScaleSet(gMes->strGId[0], i + 1.0f, scale, scale);
    }
    for (i = 0.0f; i < length1; i += 1.0f) {
        SprScaleSet(gMes->strGId[1], i + 1.0f, scale, scale);
    }
    if (gMes->time > 50) {
        gMes->stat = GMES_STAT_DONE;
    }
    if (gMes->time > 20) {
        return 1;
    }
    time = gMes->time;
    if (time <= 15.0f) {
        for (i = 0.0f; i < length0; i += 1.0f) {
            SprAttrReset(gMes->strGId[0], i + 1.0f, HUSPR_ATTR_DISPOFF);
            SprScaleSet(gMes->strGId[0], i + 1.0f, 5.0f - time / 15.0f * 4.0f, 5.0f - time / 15.0f * 4.0f);
            HuSprAlphaSet(gMes->strGId[0], i + 1.0f, time * 17.0f);
        }
    }
    time = gMes->time - 5;
    if (time <= 15.0f && time > 0.0f) {
        for (i = 0.0f; i < length1; i += 1.0f) {
            SprAttrReset(gMes->strGId[1], i + 1.0f, HUSPR_ATTR_DISPOFF);
            SprScaleSet(gMes->strGId[1], i + 1.0f, 5.0f - time / 15.0f * 4.0f, 5.0f - time / 15.0f * 4.0f);
            HuSprAlphaSet(gMes->strGId[1], i + 1.0f, time * 17.0f);
        }
    }
    return 1;
}

// The character's name and "LOSES", which appear one after the other and then pulse.
s32 GMesLoserExec(GAMEMES* gMes, Gfx** gfx) {
    char buf[] = "LOSES";
    f64 len;
    f32 x;
    f32 alpha;
    f32 t;
    f32 len2;
    f32 len1;
    s16 i;

    len = strlen(gMesCharNameTbl[gMes->step]);
    len1 = len;

    len = strlen(buf);
    len2 = len;

    if (gMes->time == 0) {
        GMesFontCreate(gMes, gMesCharNameTbl[gMes->step], 1, -1, -1);
        GMesFontCreate(gMes, buf, 1, -1, -1);

        x = (320.0f - (len1 + len2 + 1.0f) * 24.0f) / 2.0f;

        SprPosSet(gMes->strGId[0], 0, x + len1 * 24.0f / 2.0f, gMes->y + 40.0f);
        SprPosSet(gMes->strGId[1], 0, (320.0f - x) - len2 * 24.0f / 2.0f, gMes->y + 40.0f);

        for (i = 0; i < len1; i++) {
            SprAttrSet(gMes->strGId[0], i + 1, HUSPR_ATTR_DISPOFF);
        }

        for (i = 0; i < len2; i++) {
            SprAttrSet(gMes->strGId[1], i + 1, HUSPR_ATTR_DISPOFF);
        }

        gMes->angle = 0;
    }

    if (GMesCloseF != 0 || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        return 0;
    }

    if (gMes->time >= 81) {
        gMes->stat = GMES_STAT_DONE;
    }

    if (gMes->time >= 51) {
        gMes->angle++;
        if (gMes->angle & 0x40) {
            t = (u16) gMes->angle % 32;
            alpha = cosdf(t * (360.0f / 31)) * 55.0f + 200.0f;

            for (i = 0; i < len1; i++) {
                HuSprAlphaSet(gMes->strGId[0], i + 1, alpha);
            }

            for (i = 0; i < len2; i++) {
                HuSprAlphaSet(gMes->strGId[1], i + 1, alpha);
            }
        }

        return 1;
    }

    t = gMes->time;
    if (t <= 30.0f) {
        for (i = 0; i < len1; i++) {
            SprAttrReset(gMes->strGId[0], i + 1, HUSPR_ATTR_DISPOFF);
            HuSprAlphaSet(gMes->strGId[0], i + 1, t * 8.5f);
        }
    }

    t = gMes->time - 20;
    if (t <= 30.0f && t > 0.0f) {
        for (i = 0; i < len2; i++) {
            SprAttrReset(gMes->strGId[1], i + 1, HUSPR_ATTR_DISPOFF);
            HuSprAlphaSet(gMes->strGId[1], i + 1, t * 8.5f);
        }
    }

    return 1;
}

// Custom text that stretches in and shrinks out.
s32 GMesTextZoomExec(GAMEMES* gMes, Gfx** gfx) {
    f32 s;
    f32 i;

    if (gMes->time == 0) {
        char* buf = HuMemDirectMalloc(256);

        HuWinStrConvert((u8*) buf, gMes->str);
        GMesFontCreate(gMes, buf, gMes->color, -1, -1);
        gMes->step = strlen(buf);
        SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);

        HuMemDirectFree(buf);
    }

    if (gMes->time > gMes->maxTime || GMesCloseF != 0 || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        return 0;
    }

    if (gMes->time < 14) {
        s = sindf(gMes->time * 10.0f) + (1.0f - sindf(130.0f));

        for (i = 0.0f; i < gMes->step; i++) {
            SprScaleSet(gMes->strGId[0], i + 1.0f, gMes->scaleX, s * gMes->scaleY);
        }
    }

    if (gMes->time > gMes->maxTime - 10) {
        gMes->stat = GMES_STAT_DONE;
        s = cosdf((gMes->time - (gMes->maxTime - 10)) * 9.0f);

        for (i = 0.0f; i < gMes->step; i++) {
            SprScaleSet(gMes->strGId[0], i + 1.0f, gMes->scaleX, s * gMes->scaleY);
        }
    }

    return 1;
}

// Custom text, shown still.
s32 GMesTextExec(GAMEMES* gMes, Gfx** gfx) {
    f32 i;

    if (gMes->time == 0) {
        char* buf = HuMemDirectMalloc(256);

        HuWinStrConvert((u8*) buf, gMes->str);
        GMesFontCreate(gMes, buf, gMes->color, -1, -1);
        gMes->step = strlen(buf);

        HuMemDirectFree(buf);
    }

    if (gMes->time > gMes->maxTime || GMesCloseF != 0 || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        return 0;
    }

    SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
    SprRotSet(gMes->strGId[0], 0, gMes->rot);

    for (i = 0.0f; i < gMes->step; i++) {
        SprScaleSet(gMes->strGId[0], i + 1.0f, gMes->scaleX, gMes->scaleY);
        HuSprAlphaSet(gMes->strGId[0], i + 1.0f, gMes->alpha);
    }

    return 1;
}

// Matches without --vr4300mul-off
s32 GMesTimerExec(GAMEMES *gMes, Gfx **gfx) {
    f32 scale;
    u8 value;
    u8 digit;

    if (gMes->time == 0) {
        GMesFontCreate(gMes, "99", 0, -1, -1);
        SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
        HuSprAlphaSet(gMes->strGId[0], 1,0xE6);
        HuSprAlphaSet(gMes->strGId[0], 2,0xE6);
        gMes->angle = 0;
    }
    value = gMes->step % 100;
    digit = value / 10;
    if (digit == 0) {
        SprAttrSet(gMes->strGId[0], 1, HUSPR_ATTR_DISPOFF);
    } else {
        SprAttrReset(gMes->strGId[0], 1, HUSPR_ATTR_DISPOFF);
    }
    HuSprAnmSet(gMes->strGId[0], 1, digit, 0);
    HuSprAnmModeSet(gMes->strGId[0], 1, HUSPR_ANM_FRAMES);
    digit = value % 10;
    HuSprAnmSet(gMes->strGId[0], 2, digit, 0);
    HuSprAnmModeSet(gMes->strGId[0], 2, HUSPR_ANM_FRAMES);
    switch (gMes->angle) {
        case 0:
            if (gMes->time < 14) {
                scale = sindf(gMes->time * 10.0f) * 5.0f + (1.0f - sindf(130.0f) * 5.0f);
                SprScaleSet(gMes->strGId[0], 1, scale, scale);
                SprScaleSet(gMes->strGId[0], 2, scale, scale);
            } else {
                gMes->angle = 1;
            }
            break;
        case 1:
            if (gMes->angleSpeed != gMes->step && gMes->step < 6) {
                gMes->alphaAngle = 0;
                gMes->angle = 3;
                if (gMes->step != 0) {
                    PlaySound(251);
                }
            }
            break;
        case 2:
            if (gMes->alphaAngle < 10) {
                HuSprAlphaSet(gMes->strGId[0], 1, 230 - gMes->alphaAngle * 23);
                HuSprAlphaSet(gMes->strGId[0], 2, 230 - gMes->alphaAngle * 23);
            } else {
                gMes->angle = 1;
                gMes->stat = GMES_STAT_KILL;
            }
            gMes->alphaAngle++;
            break;
        case 3:
            if (gMes->alphaAngle < 11) {
                scale = 1.0f + sindf(gMes->alphaAngle * 18.0f);
                SprScaleSet(gMes->strGId[0], 1, scale, scale);
                SprScaleSet(gMes->strGId[0], 2, scale, scale);
                scale = 230.0f - sindf(gMes->alphaAngle * 18.0f) * 60.0f;
                HuSprAlphaSet(gMes->strGId[0], 1, scale);
                HuSprAlphaSet(gMes->strGId[0], 2, scale);
            } else {
                gMes->angle = 1;
            }
            gMes->alphaAngle++;
            break;
    }
    gMes->angleSpeed = gMes->step;
    if (GMesCloseF || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        gMesTimerId = -1;
        return FALSE;
    }
    return TRUE;
}

// Sets the number that the timer message shows.
void GMesTimerValueSet(s16 value) {
    // Checks if both sign bits are zero. Seems some kind of compiler optimization.
    if ((((u32) gMesTimerId >> 31) | ((u32) (value << 16) >> 31)) == 0) {
        GMesData[gMesTimerId].step = value;
    }
}

// Put the timer into its closing step.
void GMesTimerEnd(void) {
    if (gMesTimerId >= 0) {
        GMesData[gMesTimerId].angle = 2;
        GMesData[gMesTimerId].alphaAngle = 0;
    }
}

// Message "GREAT!".
s32 GMesMgGreatExec(GAMEMES* gMes, Gfx** gfx) {
    return sGMesWordExec(gMes, "GREAT\xC4", -1);
}

// Shows a word whose letters come in one after the other. seId is the sound, or -1.
s32 sGMesWordExec(GAMEMES *gMes, char *str, s16 seId) {
    f32 scaleX;
    f32 scaleY;
    f32 x;
    f32 x2;
    f32 x3;
    f32 y2;
    f32 ofs2;
    s32 ang;
    f32 neg;
    f32 y;
    f32 ofs;
    s16 time;
    s16 i;

    if (gMes->time == 0) {
        GMesFontCreate(gMes, str, 1, -1, -1);
        SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
        gMes->step = strlen(str);
        for (i = 0; i < gMes->step; i++) {
            SprAttrSet(gMes->strGId[0], i + 1, HUSPR_ATTR_DISPOFF);
        }
        omSysPauseEnableFlag = 1;
    }
    if (GMesCloseF != 0 || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        return 0;
    }
    if (gMes->time == 20 && seId != -1) {
        PlaySound(seId);
    }
    if (gMes->time >= 69) {
        gMes->stat = GMES_STAT_DONE;
    }
    // All letters jump out once.
    if (gMes->time > 20 && gMes->time < 39) {
        time = gMes->time - 20;
        for (i = 0; i < gMes->step; i++) {
            scaleX = sindf(time * 10) * 0.5f + 1.0;
            scaleY = sindf(time * 10) * 0.5f + 1.0;
            SprScaleSet(gMes->strGId[0], i + 1, scaleX, scaleY);
        }
    } else if (gMes->time < 16) {
        // The letters fly in, the odd ones from one side and the even ones from the other.
        for (i = 0; i < gMes->step; i++) {
            time = gMes->time;
            if (time < 0 || time >= 15) {
                SprPosSet(gMes->strGId[0], i + 1, -(gMes->step * 22) / 2 + i * 22 + 12, 0);
            } else {
                ofs = sindf(i * 10 + 430) * 100.0f;
                x2 = gMes->step * -11 + 12;
                if (!(i & 1)) {
                    ofs = -ofs;
                }
                x = x2 - ofs;
                y = -(cosdf(i * 20 + 430) * 50.0f);
                SprAttrReset(gMes->strGId[0], i + 1, HUSPR_ATTR_DISPOFF);
                ofs2 = (15 - time) * 10 + sindf(time * 20 + (ang = i * 10 + 130)) * 100.0f;
                x3 = x + i * 22;
                if (!(i & 1)) {
                    neg = -ofs2;
                    x = x3 + neg;
                } else {
                    x = x3 + ofs2;
                }
                y2 = y + cosdf(time * 20 - -(i * 20 + 130)) * 50.0f;
                SprPosSet(gMes->strGId[0], i + 1, x, y2);
            }
        }
    }
    return 1;
}

// Message "BRAVO!".
s32 GMesMgBravoExec(GAMEMES* gMes, Gfx** gfx) {
    return sGMesWordExec(gMes, "BRAVO\xC4", -1);
}

// Message "STRIKE!".
s32 GMesMgStrikeExec(GAMEMES* gMes, Gfx** gfx) {
    return sGMesWordExec(gMes, "STRIKE\xC4", 0x41D);
}

// "NEW RECORD": the letters stretch open.
s32 GMesRecordExec(GAMEMES* gMes, Gfx** gfx) {
    f32 scale;
    s16 length = 10;
    s16 i;

    if (gMes->time == 0) {
        GMesFontCreate(gMes, "NEW RECORD", 1, -1, -1);
        for (i = 0; i < length; i++) {
            SprAttrSet(gMes->strGId[0], i + 1, HUSPR_ATTR_DISPOFF);
            SprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
        }
        SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
        omSysPauseEnableFlag = 1;
    }

    if (GMesCloseF != 0 || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        return 0;
    }

    if (gMes->time == 10) {
        PlaySound(0x41E);
    }

    if (gMes->time < 20) {
        scale = sindf(gMes->time * 7) * 1.5f;
        for (i = 0; i < length; i++) {
            SprScaleSet(gMes->strGId[0], i + 1, 1.0f, scale);
            SprAttrReset(gMes->strGId[0], i + 1, HUSPR_ATTR_DISPOFF);
        }
    } else if (gMes->time >= 31) {
        gMes->stat = GMES_STAT_DONE;
    }

    return 1;
}

// The "TIME UP" picture.
s32 GMesTimeUpExec(GAMEMES* gMes, Gfx** gfx) {
    return GMesPictureExec(gMes, 0xB005A, 0x425);
}

// The "GOAL" picture.
s32 GMesGoalExec(GAMEMES* gMes, Gfx** gfx) {
    return GMesPictureExec(gMes, 0xB005C, 0x420);
}

// The "GAME OVER" picture: fades in, then pulses.
s32 GMesGameOverExec(GAMEMES* gMes, Gfx** gfx) {
    f32 alpha;
    s16 i;

    if (gMes->time == 0) {
        GMesPictureCreate(gMes, 0xB0060);
        for (i = 0; i < 2; i++) {
            SprScaleSet(gMes->strGId[0], i, 1.0f, 1.0f);
        }
        SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
        gMes->step = 0;
        omSysPauseEnableFlag = 1;
    }

    if (GMesCloseF != 0 || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        return 0;
    }

    if (gMes->time == 30) {
        PlaySound(0x422);
    }

    if (gMes->time == 50) {
        gMes->stat = GMES_STAT_DONE;
    }

    if (gMes->time < 50) {
        alpha = gMes->time * 5.1f;
        for (i = 0; i < 2; i++) {
            HuSprAlphaSet(gMes->strGId[0], i, alpha);
        }
    } else if (gMes->time > 120) {
        gMes->step += 20;
        alpha = cosdf(gMes->step) * 55.0f + 200.0f;
        for (i = 0; i < 2; i++) {
            HuSprAlphaSet(gMes->strGId[0], i, alpha);
        }
    }

    return 1;
}

// "READY", then "GO!".
s32 GMesReadyGoExec(GAMEMES* gMes, Gfx** gfx) {
    f32 alpha;
    f32 scale;
    s16 length0;
    s16 length1;
    s16 i;

    length0 = 5;
    length1 = 3;

    if (gMes->time == 0) {
        GMesFontCreate(gMes, "READY", 1, -1, -1);
        GMesFontCreate(gMes, "GO\xC4", 1, -1, -1);

        for (i = 0; i < length0; i++) {
            SprScaleSet(gMes->strGId[0], i + 1, 5.0f, 5.0f);
        }
        for (i = 0; i < length1; i++) {
            SprAttrSet(gMes->strGId[1], i + 1, HUSPR_ATTR_DISPOFF);
        }

        SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
        SprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);

        gMes->step = gMes->angle = 0;
    }

    if (gMes->time >= 56 || GMesCloseF != 0 || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        omSysPauseEnableFlag = 0;
        return 0;
    }

    if (gMes->time == 10) {
        PlaySound(0x41B);
    }

    if (gMes->time <= 10) {
        scale = (10 - gMes->time) * 0.4f + 1.5f;
        alpha = gMes->time * 25;

        for (i = 0; i < length0; i++) {
            HuSprAlphaSet(gMes->strGId[0], i + 1, alpha);
            SprScaleSet(gMes->strGId[0], i + 1, scale, scale);
        }

        return 1;
    }

    if (gMes->time == 35) {
        PlaySound(0x41C);
    }

    if (gMes->time == 50) {
        PlaySound(gMesStartSeTbl[gMesMgStartSeTbl[GwSystem.mgNo]]);
    }

    if (gMes->time >= 31 && gMes->time <= 40) {
        gMes->scaleX = gMes->scaleY = sindf(gMes->step * 15) * 3.0f;
        alpha = (10 - gMes->step) * 25;

        for (i = 0; i < length0; i++) {
            if (alpha < 10.0f) {
                SprAttrSet(gMes->strGId[0], i + 1, HUSPR_ATTR_DISPOFF);
            } else {
                HuSprAlphaSet(gMes->strGId[0], i + 1, alpha);
            }
        }

        for (i = 0; i < length1; i++) {
            SprAttrReset(gMes->strGId[1], i + 1, HUSPR_ATTR_DISPOFF);
            SprScaleSet(gMes->strGId[1], i + 1, gMes->scaleX, gMes->scaleY);
        }

        gMes->step++;
    } else if (gMes->time >= 51) {
        gMes->stat = GMES_STAT_DONE;
        gMes->scaleX += 0.2f;
        gMes->scaleY += 0.2f;
        alpha = (5 - gMes->angle) * 51;

        for (i = 0; i < length1; i++) {
            HuSprAlphaSet(gMes->strGId[1], i + 1, alpha);
            SprScaleSet(gMes->strGId[1], i + 1, gMes->scaleX, gMes->scaleY);
        }

        gMes->angle++;
    }

    return 1;
}

// Two winners' names and "WINS!".
s32 GMesWinners2Exec(GAMEMES *gMes, Gfx **gfx) {
    s16 length0 = strlen(gMesCharNameTbl[gMes->step]);
    s16 length1 = strlen(gMesCharNameTbl[gMes->angle]);
    s16 length2 = 5;
    s16 i;
    f32 alpha;
    f32 scale;
    f32 x;

    if (gMes->time == 0) {
        GMesFontCreate(gMes, (u8 *) gMesCharNameTbl[gMes->step], 1, -1, -1);
        GMesFontCreate(gMes, (u8 *) gMesCharNameTbl[gMes->angle], 1, -1, -1);
        GMesFontCreate(gMes, (u8 *) "WINS\xC4", 1, -1, -1);
        for (i = 0; i < length0; i++) {
            SprScaleSet(gMes->strGId[0], i + 1, 5.0f, 5.0f);
        }
        for (i = 0; i < length1; i++) {
            SprScaleSet(gMes->strGId[1], i + 1, 5.0f, 5.0f);
        }
        for (i = 0; i < length2; i++) {
            SprAttrSet(gMes->strGId[2], i + 1, HUSPR_ATTR_DISPOFF);
        }
        SprPosSet(gMes->strGId[0], 0, 288, gMes->y);
        SprPosSet(gMes->strGId[1], 0, 32, gMes->y);
        SprPosSet(gMes->strGId[2], 0, 160, gMes->y + 40.0f);
    }
    if (GMesCloseF != 0 || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        return 0;
    }
    if (gMes->time <= 20) {
        scale = (20 - gMes->time) * 0.4f + 1.0f;
        alpha = gMes->time * 12;
        x = gMes->time * 10;
        SprPosSet(gMes->strGId[0], 0, 320.0f - (x + 32.0f), gMes->y);
        for (i = 0; i < length0; i++) {
            HuSprAlphaSet(gMes->strGId[0], i + 1, alpha);
            SprScaleSet(gMes->strGId[0], i + 1, scale, scale);
        }
        SprPosSet(gMes->strGId[1], 0, x + 32.0f, gMes->y);
        for (i = 0; i < length1; i++) {
            HuSprAlphaSet(gMes->strGId[1], i + 1, alpha);
            SprScaleSet(gMes->strGId[1], i + 1, scale, scale);
        }
    } else if (gMes->time > 30 && gMes->time <= 50) {
        if (gMes->time <= 40) {
            alpha = (gMes->time - 30) * 25;
            SprRotSet(gMes->strGId[2], 0, (gMes->time - 30) * 36);
        for (i = 0; i < length2; i++) {
            SprAttrReset(gMes->strGId[2], i + 1, HUSPR_ATTR_DISPOFF);
            HuSprAlphaSet(gMes->strGId[2], i + 1, alpha);
        }
        } else {
            scale = sindf((gMes->time - 40) * 18) + 1.0f;
            for (i = 0; i < length2; i++) {
                SprScaleSet(gMes->strGId[2], i + 1, scale, scale);
            }
        }
    } else if (gMes->time > 80) {
        gMes->stat = GMES_STAT_DONE;
    }
    return 1;
}

// The "DRAW" picture.
s32 GMesDrawExec(GAMEMES* gMes, Gfx** gfx) {
    f32 scale;
    s16 i;

    if (gMes->time == 0) {
        GMesPictureCreate(gMes, 0xB005E);
        for (i = 0; i < 2; i++) {
            SprAttrSet(gMes->strGId[0], i, HUSPR_ATTR_DISPOFF);
            SprScaleSet(gMes->strGId[0], i, 1.0f, 1.0f);
        }
        SprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
        omSysPauseEnableFlag = 1;
    }

    if (GMesCloseF != 0 || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        return 0;
    }

    if (gMes->time == 10) {
        PlaySound(0x423);
    }

    if (gMes->time < 20) {
        scale = sindf(gMes->time * 7) * 1.5f;
        for (i = 0; i < 2; i++) {
            SprScaleSet(gMes->strGId[0], i, 1.0f, scale);
            SprAttrReset(gMes->strGId[0], i, HUSPR_ATTR_DISPOFF);
        }
    } else if (gMes->time >= 51) {
        gMes->stat = GMES_STAT_DONE;
    }

    return 1;
}

// Three winners' names and "WINS!".
s32 GMesWinners3Exec(GAMEMES* gMes, Gfx** gfx) {
    f32 alpha;
    f32 scale;
    f32 x;
    s16 length1;
    s16 length0;
    s16 length2;
    s16 length3;
    s16 i;

    length0 = strlen(gMesCharNameTbl[gMes->step]);
    length1 = strlen(gMesCharNameTbl[gMes->angle]);
    length2 = strlen(gMesCharNameTbl[gMes->alphaAngle]);
    length3 = 5;

    if (gMes->time == 0) {
        GMesFontCreate(gMes, gMesCharNameTbl[gMes->step], 1, -1, -1);
        GMesFontCreate(gMes, gMesCharNameTbl[gMes->angle], 1, -1, -1);
        GMesFontCreate(gMes, gMesCharNameTbl[gMes->alphaAngle], 1, -1, -1);
        GMesFontCreate(gMes, "WINS\xC4", 1, -1, -1);

        for (i = 0; i < length0; i++) {
            SprScaleSet(gMes->strGId[0], i + 1, 5.0f, 5.0f);
        }
        for (i = 0; i < length1; i++) {
            SprScaleSet(gMes->strGId[1], i + 1, 5.0f, 5.0f);
        }
        for (i = 0; i < length2; i++) {
            SprScaleSet(gMes->strGId[2], i + 1, 5.0f, 5.0f);
        }
        for (i = 0; i < length3; i++) {
            SprAttrSet(gMes->strGId[3], i + 1, HUSPR_ATTR_DISPOFF);
        }

        SprPosSet(gMes->strGId[0], 0, 0x120, gMes->y - 48.0f);
        SprPosSet(gMes->strGId[1], 0, 0xA0, gMes->y - 24.0f);
        SprPosSet(gMes->strGId[2], 0, 0x20, gMes->y);
        SprPosSet(gMes->strGId[3], 0, 0xA0, gMes->y + 24.0f);
    }

    if (GMesCloseF != 0 || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        return 0;
    }

    if (gMes->time < 21) {
        scale = (20 - gMes->time) * 0.4f + 1.0f;
        x = alpha = gMes->time * 12;

        SprPosSet(gMes->strGId[0], 0, 320.0f - alpha, gMes->y - 48.0f);

        for (i = 0; i < length0; i++) {
            HuSprAlphaSet(gMes->strGId[0], i + 1, alpha);
            SprScaleSet(gMes->strGId[0], i + 1, scale, scale);
        }
        for (i = 0; i < length1; i++) {
            HuSprAlphaSet(gMes->strGId[1], i + 1, alpha);
            SprScaleSet(gMes->strGId[1], i + 1, scale, scale);
        }

        SprPosSet(gMes->strGId[2], 0, x, gMes->y);

        for (i = 0; i < length2; i++) {
            HuSprAlphaSet(gMes->strGId[2], i + 1, alpha);
            SprScaleSet(gMes->strGId[2], i + 1, scale, scale);
        }
    } else if (gMes->time >= 41 && gMes->time <= 60) {
        if (gMes->time < 51) {
            alpha = (gMes->time - 40) * 25;

            SprRotSet(gMes->strGId[3], 0, (gMes->time - 40) * 36);

            for (i = 0; i < length3; i++) {
                SprAttrReset(gMes->strGId[3], i + 1, HUSPR_ATTR_DISPOFF);
                HuSprAlphaSet(gMes->strGId[3], i + 1, alpha);
            }
        } else {
            scale = sindf((gMes->time - 50) * 18) + 1.0f;

            for (i = 0; i < length3; i++) {
                SprScaleSet(gMes->strGId[3], i + 1, scale, scale);
            }
        }
    } else if (gMes->time >= 81) {
        gMes->stat = GMES_STAT_DONE;
    }

    return 1;
}

// Loads the letter pictures for a text, and keeps them until GMesClose.
void GMesPreload(u8* str, u8 flags) {
    u8* buf;
    u8* p;

    p = buf = HuMemDirectMalloc(512);
    HuWinStrConvert(buf, str);

    for (; *p != 0; p++) {
        GMesCharSprGet(p, flags);
        if (p[1] == 128 || p[1] == 129) {
            p++;
        }
    }

    gMesSprKeepF = 1;
    HuMemDirectFree(buf);
}

// Allocates a picture buffer and adds a draw callback that copies the screen into it.
void ScreenCaptureStart(void) {
    Gfx* gfx;

    ScreenCaptureBuf = HuMemAlloc(153664);
    gfx = ScreenCaptureDl = HuMemAlloc(6400);

    ScreenCaptureImg = ((s32) ScreenCaptureBuf + 63) & ~63;
    ScreenCaptureHookNo = Hu3DHookFuncCreate(0, &ScreenCaptureDrawOnce, 6);

    gSPDisplayList(gfx++, HuWipeFillDL);
    WipeScreenCapture(&gfx, ScreenCaptureImg);
    gSPEndDisplayList(gfx);

    ScreenCaptureFrames = 0;
}

// Returns 1 once the capture has run for 3 frames, and removes the capture callback.
s32 ScreenCaptureCheck(void) {
    if (ScreenCaptureFrames >= 0 && ScreenCaptureFrames < 3) {
        return 0;
    }

    HuMemDelayedFree(ScreenCaptureDl);
    Hu3DModelKill(ScreenCaptureHookNo);

    return 1;
}

// Draws the saved picture half transparent behind the scene every frame.
void ScreenCaptureShow(void) {
    Gfx* gfx;

    gfx = ScreenCaptureDl = HuMemAlloc(6400);
    ScreenCaptureDrawHookNo = Hu3DHookFuncCreate(0, &ScreenCaptureDraw, 0);

    gSPDisplayList(gfx++, HuWipeFillDL);
    gDPSetCombineMode(gfx++, G_CC_MODULATEI_PRIM, G_CC_MODULATEI_PRIM);
    gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, 128);

    WipeImageDraw(&gfx, ScreenCaptureImg);
    gSPEndDisplayList(gfx);
}

// Frees the saved picture and its callback.
void ScreenCaptureKill(void) {
    HuMemDelayedFree(ScreenCaptureDl);
    HuMemDelayedFree(ScreenCaptureBuf);
    Hu3DModelKill(ScreenCaptureDrawHookNo);
}

// Capture callback. Counts the frames it has run.
void ScreenCaptureDrawOnce(Gfx** gfx) {
    gSPDisplayList((*gfx)++, ScreenCaptureDl);
    ScreenCaptureFrames++;
}

// Draw callback for the saved picture.
void ScreenCaptureDraw(Gfx** gfx) {
    gSPDisplayList((*gfx)++, ScreenCaptureDl);
}

// Takes over the cross fade's saved picture, and stops the wipe from freeing it.
void ScreenCaptureFromWipe(void) {
    ScreenCaptureBuf = WipeCaptureBuf;
    ScreenCaptureImg = WipeCaptureImg;
    WipeCaptureKeepF = 1;
}

// Frees a picture taken over by ScreenCaptureFromWipe.
void ScreenCaptureFromWipeKill(void) {
    HuMemDelayedFree(ScreenCaptureDl);
    HuMemDirectFree(ScreenCaptureBuf);
    Hu3DModelKill(ScreenCaptureDrawHookNo);
    WipeCaptureKeepF = 0;
}

// Starts the process that shows the minigame's information on the pause screen.
// Mario Party 2: PauseInfoCreate
void GamePauseStart(void) {
    pauseInfoProc = omAddPrcObj(PauseInfoProc, 0x3FFF, 0x800, 0);
    omPrcSetStatBit(pauseInfoProc, 0xA0);
}

// Process that shows the minigame's goal on the pause screen. The names of the players are put into the text by team.
void PauseInfoProc(void) {
    void* data;
    s16 mgNo;
    s16 y;
    s16 win;
    s16 win2;
    s16 maxGroup;
    s8 slot2;
    s8 slot;
    s16 i;

    HuPrcSleep(2);

    HuWinPauseF = 1;
    mgNo = GwSystem.mgNo;
    y = pauseInfoTbl[GwSystem.mgNo].mes2 == 0 ? 110 : 70;
    win = PauseInfoWindowCreate(60, y);
    pauseInfoWinSprRes = HuWinSprIdGet(win, HuWinData[win].imageSlot);

    if (pauseInfoTbl[mgNo].mes2 != 0) {
        win2 = PauseInfoWindowCreate(60, y + 70);
        pauseInfoWinSprRes2 = HuWinSprIdGet(win2, HuWinData[win2].imageSlot);

        if (pauseInfoTbl[mgNo].type == 2) {
            for (i = 0, maxGroup = 0; i < MAX_PLAYERS; i++) {
                if (maxGroup < GwPlayer[i].group) {
                    maxGroup = GwPlayer[i].group;
                }
            }

            if (maxGroup < 2) {
                slot = 0;
                slot2 = 2;
                for (i = 0; i < MAX_PLAYERS; i++) {
                    if (GwPlayer[i].group == 0) {
                        HuWinInsertMesSet(win, (void*) (s32) GwPlayer[i].character + 44, slot);
                        HuWinInsertMesSet(win2, (void*) (s32) GwPlayer[i].character + 44, slot++);
                    } else {
                        HuWinInsertMesSet(win, (void*) (s32) GwPlayer[i].character + 44, slot2);
                        HuWinInsertMesSet(win2, (void*) (s32) GwPlayer[i].character + 44, slot2++);
                    }
                }
            } else {
                for (i = 0; i < MAX_PLAYERS; i++) {
                    HuWinInsertMesSet(win, (void*) (s32) GwPlayer[i].character + 44, GwPlayer[i].group);
                    HuWinInsertMesSet(win2, (void*) (s32) GwPlayer[i].character + 44, GwPlayer[i].group);
                }
            }
        } else {
            if (pauseInfoTbl[mgNo].type == 3) {
                slot = 0;
                slot2 = 1;
                for (i = 0; i < MAX_PLAYERS; i++) {
                    if (GwPlayer[i].group == 0) {
                        HuWinInsertMesSet(win, (void*) (s32) GwPlayer[i].character + 44, slot++);
                    } else {
                        HuWinInsertMesSet(win2, (void*) (s32) GwPlayer[i].character + 44, slot2++);
                    }
                }
            } else {
                for (i = 0; i < MAX_PLAYERS; i++) {
                    HuWinInsertMesSet(win, (void*) (s32) GwPlayer[i].character + 44, i);
                }
            }
        }

        LoadStringIntoWindow(win2, (void*) (s32) pauseInfoTbl[mgNo].mes2, -1, -1);
    } else {
        pauseInfoWinSprRes2 = -1;
        win2 = -1;
    }

    LoadStringIntoWindow(win, (void*) (s32) pauseInfoTbl[mgNo].mes, -1, -1);

    data = DataRead(0xB001B);
    pauseInfoPicSprRes = SprAnimRead(data);
    pauseInfoPicSprGrp = SprCreate(1, 5);
    DataClose(data);

    SprAnimSet(pauseInfoPicSprGrp, 0, pauseInfoPicSprRes, 0);
    SprAttrSet(pauseInfoPicSprGrp, 0, 0x01001000);
    SprPosSet(pauseInfoPicSprGrp, 0, 0xA0, y - 20);
    SprPrioSet(pauseInfoPicSprGrp, 0, 1);
    HuWinDispOff(win);
    SprAttrSet(HuWinData[win].sprGrp, HuWinData[win].imageSlot, HUSPR_ATTR_DISPOFF);
    SprAttrSet(pauseInfoPicSprGrp, 0, HUSPR_ATTR_DISPOFF);

    if (win2 != -1) {
        HuWinDispOff(win2);
        SprAttrSet(HuWinData[win2].sprGrp, HuWinData[win2].imageSlot, HUSPR_ATTR_DISPOFF);
    }

    HuPrcVSleep();
    PlaySound(0xFA);
    HuWinDispOn(win);
    SprAttrReset(HuWinData[win].sprGrp, HuWinData[win].imageSlot, HUSPR_ATTR_DISPOFF);
    SprAttrReset(pauseInfoPicSprGrp, 0, HUSPR_ATTR_DISPOFF);

    if (win2 != -1) {
        HuWinDispOn(win2);
        SprAttrReset(HuWinData[win2].sprGrp, HuWinData[win2].imageSlot, HUSPR_ATTR_DISPOFF);
    }

    pauseInfoDispF = 1;

    while (omPauseChk()) {
        HuPrcVSleep();
    }

    while (TRUE) {
        HuPrcVSleep();
    }
}

// Removes the sprites and the process of the pause information.
void GamePauseEnd(void) {
    if (pauseInfoWinSprRes2 != -1) {
        SprAnimKill(pauseInfoWinSprRes2);
    }
    SprAnimKill(pauseInfoWinSprRes);
    SprKill(pauseInfoPicSprGrp);
    SprAnimKill(pauseInfoPicSprRes);
    EndProcess(pauseInfoProc);
}

// Creates one of the pause screen's text windows and returns its id.
s32 PauseInfoWindowCreate(s32 x, s16 y) {
    TextWindow* window;
    s16 win;
    s16 sprite;

    win = HuWinCreate(x, y, 200, 60, 0, 0);
    HuWinPriSet(win, 0);

    window = &HuWinData[win];
    window->spaceX = 0;
    window->spaceY = 1;

    HuWinMesSpeedSet(win, 0);
    HuWinBGTPLvlSet(win, 0);

    window->imageSlot = sprite = HuWinSprAdd(win, 0xB001A, 0, 0, 0);

    SprPrioSet(window->sprGrp, sprite, 1);
    SprScaleSet(window->sprGrp, sprite, 3.325f, 3.75f);
    SprAttrSet(window->sprGrp, sprite, 0x01001008);
    HuSprAlphaSet(window->sprGrp, sprite, 192);
    HuSprColorSet(window->sprGrp, sprite, 16, 16, 64);

    return win;
}
