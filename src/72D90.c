#include "common.h"
#include "engine/mallocblock.h"
#include "engine/process.h"
#include "stdarg.h"

typedef struct unk72D90Struct0 {
    /* 0x00 */ Vtx* unk_00;
    /* 0x04 */ Gfx* unk_04;
} unk72D90Struct0; //sizeof 8

typedef struct unk72D90Struct1 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s32 unk_04;
} unk72D90Struct1; //sizeof unknown

typedef struct unk72D90Struct2 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ char unk_01;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ u16 unk_04;
} unk72D90Struct2; //sizeof 6

extern void guLookAt(Mtx*, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void guPerspective(Mtx*, u16*, f32, f32, f32, f32, f32);
void* HuMemAlloc(s32);
u32 osVirtualToPhysical(void*);
u32 strlen(const char*);
void* DataReadTemp(s32);
void DataCloseTemp(void*);
void HuMemDelayedFreeAllWithTag(s32);
s32 Hu3DHookFuncCreate(s32, void (*)(Gfx**), s32);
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
void WipeMaskRead(s32);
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
s32 GMesStartAExec(GAMEMES*, Gfx**);
s16 GMesSprLoad(s16);
s32 GMesFinishAExec(GAMEMES*, Gfx**);
s32 GMesPictureExec(GAMEMES*, s32, s16);
void GMesPictureCreate(GAMEMES*, s32);
s32 GMesWinnerExec(GAMEMES*, Gfx**);
s32 GMesLoserExec(GAMEMES*, Gfx**);
s32 GMesTextZoomExec(GAMEMES*, Gfx**);
s32 GMesTextExec(GAMEMES*, Gfx**);
s32 GMesTimerExec(GAMEMES*, Gfx**);
s32 GMesMgGreatExec(GAMEMES*, Gfx**);
s32 sGMesWordExec(GAMEMES*, char*, s16);
s32 GMesMgBravoExec(GAMEMES*, Gfx**);
s32 GMesMgStrikeExec(GAMEMES*, Gfx**);
s32 GMesRecordExec(GAMEMES*, Gfx**);
s32 GMesReadyGoExec(GAMEMES*, Gfx**);
s32 GMesGameOverExec(GAMEMES*, Gfx**);
s32 GMesWinners2Exec(GAMEMES*, Gfx**);
s32 GMesTimeUpExec(GAMEMES*, Gfx**);
s32 GMesDrawExec(GAMEMES*, Gfx**);
s32 GMesGoalExec(GAMEMES*, Gfx**);
s32 GMesWinners3Exec(GAMEMES*, Gfx**);
void ScreenCaptureDrawOnce(Gfx**);
void ScreenCaptureDraw(Gfx**);
void PauseInfoProc();
s32 PauseInfoWindowCreate(s32, s16);

extern u8 fadeStatus;
extern u8 WipeType;
extern void* WipeCaptureBuf;
extern Gfx HuWipeFillDL[];
extern s32 wipeFillGfx;
extern Vp WipeQuadViewport;
extern Gfx WipeShrinkDL;
extern s16 gMesStartSeTbl[];
extern u8 gMesMgStartSeTbl[];
extern u8 gMesCharTbl[];
extern u8 gMesVoicedCharTbl[];
extern char* gMesCharNameTbl[];
extern unk72D90Struct2 pauseInfoTbl[];
extern f64 D_800CBA78;
extern f64 D_800CBA80;
extern f64 D_800CBA88;
extern f64 D_800CBA90;
extern f64 D_800CBAA0;
extern f64 D_800CBAA8;
extern char D_800CBAB0[];
extern char D_800CBAD0[];
extern char D_800CBAD8[];
extern char D_800CBAE4[];
extern Gfx* ScreenCaptureBuf;
extern s32 ScreenCaptureImg;
extern s8 ScreenCaptureFrames;
extern Gfx* ScreenCaptureDl;
extern s16 ScreenCaptureHookNo;
extern s16 ScreenCaptureDrawHookNo;
extern s32 D_800ECB1C;
extern unk72D90Struct0* wipeQuadWork;
extern TextWindow* HuWinData;
extern s16 gMesWaitTimer;
extern GAMEMES GMesData[];
extern u8 WipeColorR;
extern u16 ContBtn[];
extern Process* pauseInfoProc;
extern s8 D_800F2CB8;
extern s16 pauseInfoWinSprRes;
extern u8 WipeColorG;
extern s16 pauseInfoPicSprRes;
extern f32 WipeDuration;
extern u8 GMesCloseF;
extern unk72D90Struct1 wipeMask;
extern u8 gMesSprKeepF;
extern s16 gMesCharAnmTbl[];
extern Gfx* gMainGfxPos;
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

void WipeInit(void) {
    fadeStatus = 0;
    WipeState = 0;
    WipeColorB = 0;
    WipeColorG = 0;
    WipeColorR = 0;
    WipeCaptureKeepF = 0;

    GMesInit();
}

void WipeExecAlways(Gfx** arg0) {
    if (WipeState == 3) {
        if (WipeType == 254) {
            WipeCaptureDraw(arg0);
        } else {
            WipeFillDraw(arg0, 255, &wipeFillGfx);
        }
        return;
    }

    GMesCall(arg0);

    if (WipeState == 0) {
        return;
    }

    switch (WipeState) {
        case 1:
            switch (WipeType) {
                case 0:
                    fadeStatus = WipeFadeIn(arg0);
                    break;
                case 254:
                    fadeStatus = WipeCrossFadeIn(arg0);
                    break;
                case 253:
                    fadeStatus = WipeQuadsIn(arg0);
                    break;
                case 252:
                    fadeStatus = 0;
                    break;
                case 1:
                    fadeStatus = WipeCircleIn(arg0);
                    break;
                case 2:
                    fadeStatus = WipeMask22In(arg0);
                    break;
                case 3:
                    fadeStatus = WipeMask23In(arg0);
                    break;
                case 4:
                    fadeStatus = WipeMask24In(arg0);
                    break;
                case 5:
                    fadeStatus = WipeMask25In(arg0);
                    break;
                case 6:
                    fadeStatus = WipeMask26In(arg0);
                    break;
                case 7:
                    fadeStatus = WipeMask27In(arg0);
                    break;
                case 8:
                    fadeStatus = WipeMask51In(arg0);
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
                    fadeStatus = WipeFadeOut(arg0);
                    break;
                case 254:
                    fadeStatus = WipeCrossFadeOut(arg0);
                    break;
                case 253:
                    fadeStatus = WipeQuadsOut(arg0);
                    break;
                case 252:
                    fadeStatus = WipeShrinkScreen(arg0);
                    break;
                case 1:
                    fadeStatus = WipeCircleOut(arg0);
                    break;
                case 2:
                    fadeStatus = WipeMask22Out(arg0);
                    break;
                case 3:
                    fadeStatus = WipeMask23Out(arg0);
                    break;
                case 4:
                    fadeStatus = WipeMask24Out(arg0);
                    break;
                case 5:
                    fadeStatus = WipeMask25Out(arg0);
                    break;
                case 6:
                    fadeStatus = WipeMask26Out(arg0);
                    break;
                case 7:
                    fadeStatus = WipeMask27Out(arg0);
                    break;
                case 8:
                    fadeStatus = WipeMask51Out(arg0);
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

s32 WipeStatGet(void) {
    return fadeStatus;
}

void WipeColorSet(u8 arg0, u8 arg1, u8 arg2) {
    WipeColorR = arg0;
    WipeColorG = arg1;
    WipeColorB = arg2;
}

s32 WipeFadeIn(Gfx** arg0) {
    if (WipeDuration == 0.0f) {
        return 0;
    }

    WipeFillDraw(arg0, 255.0f - WipeTime / WipeDuration * 255.0f, &wipeFillGfx);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

s32 WipeFadeOut(Gfx** arg0) {
    if (WipeDuration == 0.0f) {
        return 0;
    }

    WipeFillDraw(arg0, WipeTime / WipeDuration * 255.0f, &wipeFillGfx);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

void WipeFillDraw(Gfx** arg0, u8 arg1, s32* arg2) {
    gSPDisplayList((*arg0)++, HuWipeFillDL);
    gDPSetRenderMode((*arg0)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombineMode((*arg0)++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetPrimColor((*arg0)++, 0, 0, WipeColorR, WipeColorG, WipeColorB, arg1);
    gDPFillRectangle((*arg0)++, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
}

#if NON_MATCHING
s32 WipeCrossFadeIn(Gfx** arg0) {
    if (WipeCaptureBuf == NULL) {
        return 0;
    }

    if (WipeDuration != 0.0f) {
        u8 var_a1 = 255.0f - WipeTime / WipeDuration * 255.0f;

        gSPDisplayList((*arg0)++, HuWipeFillDL);
        gDPSetCombineMode((*arg0)++, G_CC_MODULATEI_PRIM, G_CC_MODULATEI_PRIM);
        gDPSetRenderMode((*arg0)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
        gDPSetPrimColor((*arg0)++, 0, 0, 255, 255, 255, var_a1);

        WipeImageDraw(arg0, WipeCaptureImg);

        if (!(WipeTime >= WipeDuration)) {
            return 1;
        }
    }

    if (WipeCaptureKeepF == 0) {
        HuMemDirectFree(WipeCaptureBuf);
    }

    WipeCaptureBuf = NULL;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/72D90", WipeCrossFadeIn);
#endif

s32 WipeCrossFadeOut(Gfx** arg0) {
    gSPDisplayList((*arg0)++, HuWipeFillDL);

    if (WipeTime == 0.0f) {
        WipeCaptureBuf = HuMemDirectMalloc(153664);
        WipeCaptureImg = (s32) (WipeCaptureBuf + 63) & ~63;
        WipeScreenCapture(arg0, WipeCaptureImg);
        return 1;
    }

    WipeImageDraw(arg0, WipeCaptureImg);

    if (WipeTime > 1.0f) {
        return 0;
    }

    return 1;
}

void WipeScreenCapture(Gfx** arg0, s32 arg1) {
    s16 i;
    s16 j;

    gDPSetColorImage((*arg0)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, arg1);

    for (i = 0; i < SCREEN_HEIGHT; i += 16) {
        for (j = 0; j < SCREEN_WIDTH; j += 64) {
            HuGfxLoadTile(arg0, ((j + (i * SCREEN_WIDTH)) * 2) + 0x02000000, 0, 2, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0, 64, 16, 0, 2, 2, 0, 0, 0, 0);
            gSPTextureRectangle((*arg0)++, j * 4, i * 4, (j + 64) * 4, (i + 16) * 4, G_TX_RENDERTILE, 0, 0, 0x0400, 0x0400);
        }
    }

    gDPSetColorImage((*arg0)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, 0x02000000);
}

void WipeCaptureDraw(Gfx** arg0) {
    gSPDisplayList((*arg0)++, HuWipeFillDL);
    WipeImageDraw(arg0, WipeCaptureImg);
}

void WipeImageDraw(Gfx** arg0, s32 arg1) {
    s16 i;
    s16 j;

    for (i = 0; i < SCREEN_HEIGHT; i += 16) {
        for (j = 0; j < SCREEN_WIDTH; j += 64) {
            HuGfxLoadTile(arg0, arg1 + (j + i * SCREEN_WIDTH) * 2, 0, 2, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0, 64, 16, 0, 2, 2, 0, 0, 0, 0);
            gSPTextureRectangle((*arg0)++, j * 4, i * 4, (j + 64) * 4, (i + 16) * 4, G_TX_RENDERTILE, 0, 0, 0x0400, 0x0400);
        }
    }
}

s32 WipeQuadsIn(Gfx** arg0) {
    unk72D90Struct0* temp_v0;

    if (WipeTime == 0.0f) {
        temp_v0 = wipeQuadWork = HuMemAllocTag(sizeof(unk72D90Struct0), 28000);
        temp_v0->unk_00 = HuMemAllocTag(400 * sizeof(Vtx), 28000);
        temp_v0->unk_04 = HuMemAllocTag(1000 * sizeof(Gfx), 28000);
        WipeQuadsDraw(temp_v0->unk_04, temp_v0->unk_00);
    }

    temp_v0 = wipeQuadWork;

    gSPDisplayList((*arg0)++, temp_v0->unk_04);

    if (WipeTime >= 60.0f) {
        return 0;
    }

    return 1;
}

s32 WipeQuadsOut(Gfx** arg0) {
    return WipeCrossFadeOut(arg0);
}

Gfx* WipeQuadsDraw(Gfx* arg0, Vtx* arg1) {
    Gfx* sp4C = arg0;
    Vtx* var_s2 = arg1;
    u16 sp48;
    s16 i;
    s16 j;

    gSPDisplayList(sp4C++, HuWipeFillDL);
    gDPSetCombineMode(sp4C++, G_CC_DECALRGB, G_CC_DECALRGB);
    gDPSetRenderMode(sp4C++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
    gDPSetTexturePersp(sp4C++, G_TP_PERSP);
    gSPTexture(sp4C++, -1, -1, 0, G_TX_RENDERTILE, G_ON);

    guPerspective(&wipeQuadProjMtx[Hu3DCamBufNo], &sp48, 20.0f, 1.3333334f, 80.0f, 8000.0f, 1.0f);
    guLookAt(&wipeQuadViewMtx[Hu3DCamBufNo], 0.0f, 0.0f, 3000.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);

    gSPPerspNormalize(sp4C++, &sp48);
    gSPViewport(sp4C++, &WipeQuadViewport);
    gSPMatrix(sp4C++, osVirtualToPhysical(&wipeQuadProjMtx[Hu3DCamBufNo]), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPMatrix(sp4C++, VIRTUAL_TO_PHYSICAL(&wipeQuadViewMtx[Hu3DCamBufNo]), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gDPSetScissor(sp4C++, G_SC_NON_INTERLACE, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);

    for (i = 96; i >= -120; i -= 24) {
        for (j = -160; j < 160; j += 32) {
            s32 sp54 = (96 - i) * SCREEN_WIDTH + 160;

            HuGfxLoadTile(&sp4C, WipeCaptureImg + (j + sp54) * 2, 0, 2, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0, 32, 24, 0, 2, 2, 5, 5, 0, 0);

            gSPVertex(sp4C++, osVirtualToPhysical(var_s2), 4, 0);
            gSP1Quadrangle(sp4C++, 0, 1, 2, 3, 0);

            var_s2->n.ob[0] = j * 10;
            var_s2->n.ob[1] = i * 10;
            var_s2->n.ob[2] = 0;
            var_s2->n.n[0] = var_s2->n.n[1] = var_s2->n.n[2] = -1;
            var_s2->n.tc[0] = 0;
            var_s2->n.tc[1] = 768;
            var_s2->n.a = 255;
            var_s2++;

            var_s2->n.ob[0] = j * 10;
            var_s2->n.ob[1] = i * 10 + SCREEN_HEIGHT;
            var_s2->n.ob[2] = 0;
            var_s2->n.n[0] = var_s2->n.n[1] = var_s2->n.n[2] = -1;
            var_s2->n.tc[0] = 0;
            var_s2->n.tc[1] = 0;
            var_s2->n.a = 255;
            var_s2++;

            var_s2->n.ob[0] = j * 10 + SCREEN_WIDTH;
            var_s2->n.ob[1] = i * 10 + SCREEN_HEIGHT;
            var_s2->n.ob[2] = 0;
            var_s2->n.n[0] = var_s2->n.n[1] = var_s2->n.n[2] = -1;
            var_s2->n.tc[0] = 1024;
            var_s2->n.tc[1] = 0;
            var_s2->n.a = 255;
            var_s2++;

            var_s2->n.ob[0] = j * 10 + SCREEN_WIDTH;
            var_s2->n.ob[1] = i * 10;
            var_s2->n.ob[2] = 0;
            var_s2->n.n[0] = var_s2->n.n[1] = var_s2->n.n[2] = -1;
            var_s2->n.tc[0] = 1024;
            var_s2->n.tc[1] = 768;
            var_s2->n.a = 255;
            var_s2++;
        }
    }

    gSPEndDisplayList(sp4C++);
    return sp4C;
}

// Matches without --vr4300mul-off
#ifdef NON_MATCHING
s32 WipeShrinkScreen(Gfx** arg0) {
    f32 temp_f22;
    f32 temp_f24;
    s32 var_s8;
    s16 i;
    s16 j;

    if (WipeDuration - 1.0f <= WipeTime) {
        WipeFillDraw(arg0, 255, &wipeFillGfx);
        return 0;
    }

    temp_f22 = 1.0f - WipeTime / WipeDuration;
    temp_f24 = 1.0f / temp_f22;

    gSPDisplayList((*arg0)++, HuWipeFillDL);
    gDPSetAlphaCompare((*arg0)++, G_AC_THRESHOLD);
    gDPSetBlendColor((*arg0)++, 0, 0, 0, 0);
    gDPSetTextureFilter((*arg0)++, G_TF_BILERP);
    gDPSetScissor((*arg0)++, G_SC_NON_INTERLACE, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);

    var_s8 = D_800ECB1C;

    gDPSetColorImage((*arg0)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, 0x003D0800);
    gSPDisplayList((*arg0)++, &WipeShrinkDL);
    gDPSetCombineMode((*arg0)++, G_CC_DECALRGB, G_CC_DECALRGB);
    gDPSetRenderMode((*arg0)++, G_RM_OPA_SURF, G_RM_OPA_SURF2);

    for (i = 0; i < SCREEN_HEIGHT; i += 16) {
        for (j = 0; j < SCREEN_WIDTH; j += 64) {
            HuGfxLoadTile(arg0, var_s8 + (j + i * SCREEN_WIDTH) * 2, 0, 2, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0, 64, 16, 0, 2, 2, 0, 0, 0, 0);
            gSPTextureRectangle((*arg0)++, j * temp_f22 * 4.0f, i * temp_f22 * 4.0f,
                (j * temp_f22 + temp_f22 * 64.0f) * 4.0f, (i * temp_f22 + temp_f22 * 16.0f) * 4.0f,
                G_TX_RENDERTILE, 0, 0, temp_f24 * 1024.0f, temp_f24 * 1024.0f);
        }
    }

    gDPSetColorImage((*arg0)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, 0x02000000);

    var_s8 = 0x803D0800;
    for (i = 0; i < temp_f22 * (f32)SCREEN_HEIGHT + 15.0f; i += 16) {
        for (j = 0; j < temp_f22 * (f32)SCREEN_WIDTH + 31.0f; j += 32) {
            HuGfxLoadTile(arg0, var_s8 + (j + i * SCREEN_WIDTH) * 2, 0, 2, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0, 32, 16, 0, 2, 2, 0, 0, 0, 0);
            gSPTextureRectangle((*arg0)++, j * temp_f24 * 4.0f, i * temp_f24 * 4.0f,
                (j + 32) * temp_f24 * 4.0f, (i + 16) * temp_f24 * 4.0f,
                G_TX_RENDERTILE, 0, 0, temp_f22 * 1024.0f, temp_f22 * 1024.0f);
        }
    }

    gDPPipeSync((*arg0)++);
    gDPSetCombineMode((*arg0)++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetRenderMode((*arg0)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetPrimColor((*arg0)++, 0, 0, 0, 0, 0, 8);
    gDPFillRectangle((*arg0)++, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);

    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/72D90", WipeShrinkScreen);
#endif

s32 WipeCircleIn(Gfx** arg0) {
    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(44);
    }

    WipeMaskDraw(arg0, WipeTime / WipeDuration, 1.0f);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

s32 WipeCircleOut(Gfx** arg0) {
    f32 var_a2;

    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(44);
    }

    var_a2 = (1.0f - WipeTime / WipeDuration) * 1.1f;
    WipeMaskDraw(arg0, var_a2, 1.0f);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

INCLUDE_ASM("asm/nonmatchings/72D90", WipeMaskRead);

void WipeMaskDraw(Gfx** arg0, f32 arg1, f32 arg2) {
    s16 var_t1;
    s16 var_t2;
    s16 var_t3;
    s16 var_t4;
    f32 temp_f4;

    if (arg1 == 0) {
        WipeFillDraw(arg0, 255, &wipeFillGfx);
        return;
    }

    gSPDisplayList((*arg0)++, HuWipeFillDL);
    gDPSetAlphaCompare((*arg0)++, G_AC_THRESHOLD);
    gDPSetBlendColor((*arg0)++, 0, 0, 0, 1);
    gDPSetScissor((*arg0)++, G_SC_NON_INTERLACE, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    gDPSetTextureFilter((*arg0)++, G_TF_BILERP);
    gDPSetRenderMode((*arg0)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCombineLERP((*arg0)++, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0);
    gDPLoadTextureBlock((*arg0)++, wipeMask.unk_04, G_IM_FMT_I, G_IM_SIZ_8b, wipeMask.unk_00, wipeMask.unk_02, 0,
        G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetPrimColor((*arg0)++, 0, 0, WipeColorR, WipeColorG, WipeColorB, arg2 * 255.0f);

    var_t3 = 160.0f - arg1 * 160.0f;
    var_t1 = 120.0f - arg1 * 160.0f;
    var_t4 = 160.0f + arg1 * 160.0f;
    var_t2 = 120.0f + arg1 * 160.0f;
    temp_f4 = ((f32) var_t4 - var_t3) / wipeMask.unk_00;

    gSPScisTextureRectangle((*arg0)++, var_t3 * 4, var_t1 * 4, var_t4 * 4, var_t2 * 4, 0, 0, 0,
        (1.0f / temp_f4) * 1024.0f, (1.0f / temp_f4) * 1024.0f);
    gDPSetRenderMode((*arg0)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCombineMode((*arg0)++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetPrimColor((*arg0)++, 0, 0, WipeColorR, WipeColorG, WipeColorB, arg2 * 255.0f);

    if (var_t1 > 0) {
        gDPScisFillRectangle((*arg0)++, 0, 0, SCREEN_WIDTH, var_t1);
    } else {
        var_t1 = 0;
    }

    if (var_t2 < SCREEN_HEIGHT) {
        gDPScisFillRectangle((*arg0)++, 0, var_t2, SCREEN_WIDTH, SCREEN_HEIGHT);
    } else {
        var_t2 = SCREEN_HEIGHT;
    }

    if (var_t3 > 0) {
        gDPScisFillRectangle((*arg0)++, 0, var_t1, var_t3, var_t2);
    }

    if (var_t4 < SCREEN_WIDTH) {
        gDPScisFillRectangle((*arg0)++, var_t4, var_t1, SCREEN_WIDTH, var_t2);
    }
}

s32 WipeMask22In(Gfx** arg0) {
    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(45);
    }

    WipeMaskDraw(arg0, WipeTime / WipeDuration * 2.0f, 1.0f);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

s32 WipeMask22Out(Gfx** arg0) {
    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(45);
    }

    WipeMaskDraw(arg0, (1.0f - WipeTime / WipeDuration) * 2.0f, 1.0f);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

s32 WipeMask23In(Gfx** arg0) {
    f32 var_a2;
    f32 temp_f2;
    f32 var_f2;

    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(46);
    }

    var_a2 = WipeTime / WipeDuration * 2.0f;
    temp_f2 = WipeDuration * 0.5f;
    if (temp_f2 < WipeTime) {
        var_f2 = 1.0f - (WipeTime - temp_f2) / temp_f2;
    } else {
        var_f2 = 1.0f;
    }

    WipeMaskDraw(arg0, var_a2, var_f2);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

s32 WipeMask23Out(Gfx** arg0) {
    f32 var_a2;
    f32 temp_f2;
    f32 var_f2;

    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(46);
    }

    var_a2 = (1.0f - WipeTime / WipeDuration) * 2.0f;
    temp_f2 = WipeDuration * 0.5f;
    if (temp_f2 > WipeTime) {
        var_f2 = WipeTime / temp_f2;
    } else {
        var_f2 = 1.0f;
    }

    WipeMaskDraw(arg0, var_a2, var_f2);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

s32 WipeMask24In(Gfx** arg0) {
    f32 var_a2;
    f32 temp_f2;
    f32 var_f2;

    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(47);
    }

    var_a2 = WipeTime / WipeDuration * 2.0f;
    temp_f2 = WipeDuration * 0.5f;
    if (temp_f2 < WipeTime) {
        var_f2 = 1.0f - (WipeTime - temp_f2) / temp_f2;
    } else {
        var_f2 = 1.0f;
    }

    WipeMaskDraw(arg0, var_a2, var_f2);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

s32 WipeMask24Out(Gfx** arg0) {
    f32 var_a2;
    f32 temp_f2;
    f32 var_f2;

    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(47);
    }

    var_a2 = (1.0f - WipeTime / WipeDuration) * 2.0f;
    temp_f2 = WipeDuration * 0.5f;
    if (temp_f2 > WipeTime) {
        var_f2 = WipeTime / temp_f2;
    } else {
        var_f2 = 1.0f;
    }

    WipeMaskDraw(arg0, var_a2, var_f2);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

s32 WipeMask25In(Gfx** arg0) {
    f32 var_a2;
    f32 temp_f2;
    f32 var_f2;

    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(48);
    }

    var_a2 = WipeTime / WipeDuration * 2.0f;
    temp_f2 = WipeDuration * 0.5f;
    if (temp_f2 < WipeTime) {
        var_f2 = 1.0f - (WipeTime - temp_f2) / temp_f2;
    } else {
        var_f2 = 1.0f;
    }

    WipeMaskDraw(arg0, var_a2, var_f2);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

s32 WipeMask25Out(Gfx** arg0) {
    f32 var_a2;
    f32 temp_f2;
    f32 var_f2;

    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(48);
    }

    var_a2 = (1.0f - WipeTime / WipeDuration) * 2.0f;
    temp_f2 = WipeDuration * 0.5f;
    if (temp_f2 > WipeTime) {
        var_f2 = WipeTime / temp_f2;
    } else {
        var_f2 = 1.0f;
    }

    WipeMaskDraw(arg0, var_a2, var_f2);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

s32 WipeMask26In(Gfx** arg0) {
    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(49);
    }

    WipeMaskDraw(arg0, WipeTime / WipeDuration * 2.0f, 1.0f);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

s32 WipeMask26Out(Gfx** arg0) {
    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(49);
    }

    WipeMaskDraw(arg0, (1.0f - WipeTime / WipeDuration) * 2.0f, 1.0f);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

s32 WipeMask27In(Gfx** arg0) {
    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(50);
    }

    WipeMaskDraw(arg0, WipeTime / WipeDuration * 2.0f, 1.0f);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

s32 WipeMask27Out(Gfx** arg0) {
    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(50);
    }

    WipeMaskDraw(arg0, (1.0f - WipeTime / WipeDuration) * 2.0f, 1.0f);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

s32 WipeMask51In(Gfx** arg0) {
    f32 var_a2;
    f32 temp_f2;
    f32 var_f2;

    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(51);
    }

    var_a2 = WipeTime / WipeDuration * 2.0f;
    temp_f2 = WipeDuration * 0.5f;
    if (temp_f2 < WipeTime) {
        var_f2 = 1.0f - (WipeTime - temp_f2) / temp_f2;
    } else {
        var_f2 = 1.0f;
    }

    WipeMaskDraw(arg0, var_a2, var_f2);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

s32 WipeMask51Out(Gfx** arg0) {
    f32 var_a2;
    f32 temp_f2;
    f32 var_f2;

    if (WipeDuration == 0.0f) {
        return 0;
    }

    if (WipeTime == 0.0f) {
        WipeMaskRead(51);
    }

    var_a2 = (1.0f - WipeTime / WipeDuration) * 2.0f;
    temp_f2 = WipeDuration * 0.5f;
    if (temp_f2 > WipeTime) {
        var_f2 = WipeTime / temp_f2;
    } else {
        var_f2 = 1.0f;
    }

    WipeMaskDraw(arg0, var_a2, var_f2);

    if (WipeTime >= WipeDuration) {
        return 0;
    }

    return 1;
}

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

void GMesCall(Gfx** arg0) {
    GAMEMES* var_s0;
    s16 var_s1 = 0;
    s16 i;
    s16 j;

    if (HmfPauseF != 0 && GMesCloseF == 0) {
        return;
    }

    for (i = 0; i < 8; i++) {
        if (GMesData[i].stat == 0) {
            continue;
        }

        var_s0 = &GMesData[i];

        switch (var_s0->mesNo) {
            case 0:
                var_s1 = GMesStartAExec(var_s0, arg0);
                break;
            case 2:
                var_s1 = GMesFinishAExec(var_s0, arg0);
                break;
            case 4:
                var_s1 = GMesWinnerExec(var_s0, arg0);
                break;
            case 5:
                var_s1 = GMesLoserExec(var_s0, arg0);
                break;
            case 6:
                var_s1 = GMesTextZoomExec(var_s0, arg0);
                break;
            case 7:
                var_s1 = GMesTextExec(var_s0, arg0);
                break;
            case 8:
                var_s1 = GMesTimerExec(var_s0, arg0);
                break;
            case 9:
                var_s1 = GMesMgGreatExec(var_s0, arg0);
                break;
            case 10:
                var_s1 = GMesMgBravoExec(var_s0, arg0);
                break;
            case 11:
                var_s1 = GMesMgStrikeExec(var_s0, arg0);
                break;
            case 12:
                var_s1 = GMesRecordExec(var_s0, arg0);
                break;
            case 16:
                var_s1 = GMesTimeUpExec(var_s0, arg0);
                break;
            case 18:
                var_s1 = GMesGoalExec(var_s0, arg0);
                break;
            case 14:
                var_s1 = GMesGameOverExec(var_s0, arg0);
                break;
            case 13:
                var_s1 = GMesReadyGoExec(var_s0, arg0);
                break;
            case 15:
                var_s1 = GMesWinners2Exec(var_s0, arg0);
                break;
            case 17:
                var_s1 = GMesDrawExec(var_s0, arg0);
                break;
            case 19:
                var_s1 = GMesWinners3Exec(var_s0, arg0);
                break;
        }

        var_s0->time++;
        if (var_s0->time >= 16384) {
            var_s0->time = 8192;
        }

        if (var_s1 == 0) {
            var_s0->stat = 0;

            if (gMesSprKeepF == 0) {
                for (j = 0; j < 8; j++) {
                    if (GMesData[j].stat != 0 && GMesData[j].mesNo != 8) {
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

// // Matches but needs rodata
// #ifdef NON_MATCHING
s32 GMesCreate(s16 arg0, ...) {
    GAMEMES* temp_a2;
    va_list args;
    s16 var_t0;
    s32 temp_s32; // required to match
    s16 i;

    va_start(args, arg0);

    for (var_t0 = 0; var_t0 < 8; var_t0++) {
        if (GMesData[var_t0].stat == 0) {
            break;
        }
    }

    if (var_t0 == 8) {
        return -1;
    }

    temp_a2 = &GMesData[var_t0];
    temp_a2->stat = 1;
    temp_a2->mesNo = arg0;
    temp_a2->time = 0;
    temp_a2->x = 160.0f;
    temp_a2->y = 120.0f;
    temp_a2->scaleY = 1.0f;
    temp_a2->scaleX = 1.0f;
    temp_a2->rot = 0.0f;
    temp_a2->alpha = 255;
    temp_a2->maxTime = 60;

    for (i = 0; i < 16; i++) {
        temp_a2->strGId[i] = -1;
        temp_a2->strSprId[i] = -1;
    }

    switch (arg0) {
        case 4:
        case 5:
            temp_a2->step = temp_s32 = va_arg(args, s32);
            break;
        case 6:
        case 7:
            temp_a2->str = va_arg(args, s32);
            temp_a2->x = va_arg(args, s32);
            temp_a2->y = va_arg(args, s32);
            temp_a2->scaleX = va_arg(args, f64);
            temp_a2->scaleY = va_arg(args, f64);
            temp_a2->color = va_arg(args, s32);
            break;
        case 8:
            gMesTimerId = var_t0;
            temp_a2->step = va_arg(args, s32);
            temp_a2->x = va_arg(args, s32);
            temp_a2->y = va_arg(args, s32);
            temp_a2->x = 160.0f;
            temp_a2->y = 28.0f;
            break;
        case 15:
            temp_a2->step = temp_s32 = va_arg(args, s32);
            temp_a2->angle = temp_s32 = va_arg(args, s32);
            break;
        case 19:
            temp_a2->step = temp_s32 = va_arg(args, s32);
            temp_a2->angle = temp_s32 = va_arg(args, s32);
            temp_a2->alphaAngle = temp_s32 = va_arg(args, s32);
            temp_a2->y = 160.0f;
            break;
        case 0:
        case 2:
        case 14:
        case 16:
        case 18:
            temp_a2->maxTime = 45;
            break;
    }

    gMesWaitTimer = 90;
    return var_t0;
}

s32 GMesStatAllGet(void) {
    s16 var_a1;
    s16 i;

    for (i = 0, var_a1 = 0; i < 8; i++) {
        if (GMesData[i].mesNo != 8) {
            var_a1 |= GMesData[i].stat;
        }
    }

    return var_a1;
}

s32 GMesStatGet(s16 arg0) {
    return GMesData[arg0].stat;
}

void GMesMaxTimeGet(s16 arg0, s16 arg1) {
    GMesData[arg0].maxTime = arg1;
}

void GMesPosSet(s16 arg0, f32 arg1, f32 arg2) {
    GMesData[arg0].x = arg1;
    GMesData[arg0].y = arg2;
}

void GMesKill(s16 arg0) {
    if (GMesData[arg0].stat != 0) {
        GMesData[arg0].stat = 4;
    }
}

void GMesClose(void) {
    gMesTimerId = -1;
    GMesCloseF = 1;
    GMesCall(&gMainGfxPos);
    GMesCloseF = 0;
    GMesSprClose();
    gMesSprKeepF = 0;
}

s32 GMesWait(void) {
    s32 temp_v0;
    s32 i;

    if (HmfPauseF == 0 && omSysExitReq == 0) {
        temp_v0 = GMesStatAllGet();

        if (temp_v0 == 0 || temp_v0 & 2) {
            if (_CheckFlag(0x2B)) {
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

void GMesMaxWaitSet(s16 arg0) {
    gMesWaitTimer = arg0;
}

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

void GMesSprKill(GAMEMES* arg0) {
    s16 i;

    for (i = 0; i < 16; i++) {
        if (arg0->strGId[i] != -1) {
            SprKill(arg0->strGId[i]);
        }
        if (arg0->strSprId[i] != -1) {
            SprAnimKill(arg0->strSprId[i]);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/72D90", GMesStartAExec);

s16 GMesFontMesCreate(GAMEMES* arg0, char* arg1, u8 arg2, s16 arg3, s16 arg4) {
    s16 i;

    for (i = 0; i < 16; i++) {
        arg0->strGId[i] = -1;
        arg0->strSprId[i] = -1;
    }

    return GMesFontCreate(arg0, arg1, arg2, arg3, arg4);
}

INCLUDE_ASM("asm/nonmatchings/72D90", GMesFontCreate);

s32 GMesCharSprGet(u8* arg0, s32 arg1) {
    u16 var_v0;
    u16 var_a2;
    s16 var_v1;
    u8 temp_s0;
    u16 i;

    var_v1 = arg1;
    temp_s0 = arg0[0];

    if (temp_s0 >= 'A' && temp_s0 <= 'Z') {
        if (var_v1 & 1) {
            if (gMesCharAnmTbl[0] == -1) {
                var_a2 = gMesCharAnmTbl[0] = GMesSprLoad(0x7D);
            } else {
                var_a2 = gMesCharAnmTbl[0];
            }
        } else {
            if (gMesCharSprTbl[0] == -1) {
                var_a2 = gMesCharSprTbl[0] = GMesSprLoad(0x7B);
            } else {
                var_a2 = gMesCharSprTbl[0];
            }
        }
        var_v0 = temp_s0 - 'A';
    } else if (temp_s0 >= 'a' && temp_s0 <= 'z') {
        if (!(var_v1 & 1)) {
            if (gMesCharSprTbl[1] == -1) {
                var_a2 = gMesCharSprTbl[1] = GMesSprLoad(0x88);
            } else {
                var_a2 = gMesCharSprTbl[1];
            }
        }
        var_v0 = temp_s0 - 'a';
    } else if (temp_s0 >= '0' && temp_s0 <= '9') {
        if (var_v1 & 1) {
            if (gMesCharAnmTbl[2] == -1) {
                var_a2 = gMesCharAnmTbl[2] = GMesSprLoad(0x7E);
            } else {
                var_a2 = gMesCharAnmTbl[2];
            }
        } else {
            if (gMesCharSprTbl[2] == -1) {
                var_a2 = gMesCharSprTbl[2] = GMesSprLoad(0x7C);
            } else {
                var_a2 = gMesCharSprTbl[2];
            }
        }
        var_v0 = ASCII_DIGIT_TO_INT(temp_s0);
    } else if (temp_s0 >= 134 && temp_s0 <= 189) {
        if (var_v1 & 1) {
            return 0;
        }

        if (arg0[1] == 128 || arg0[1] == 129) {
            if (gMesCharSprTbl[5] == -1) {
                var_a2 = gMesCharSprTbl[5] = GMesSprLoad(0x82);
            } else {
                var_a2 = gMesCharSprTbl[5];
            }
            for (i = 0; i < 20; i++) {
                if (temp_s0 == gMesVoicedCharTbl[i]) {
                    break;
                }
            }
            if (arg0[1] == 129) {
                i += 5;
            }
        } else {
            if (gMesCharSprTbl[4] == -1) {
                var_a2 = gMesCharSprTbl[4] = GMesSprLoad(0x81);
            } else {
                var_a2 = gMesCharSprTbl[4];
            }
            for (i = 0; i < 55; i++) {
                if (temp_s0 == gMesCharTbl[i]) {
                    break;
                }
            }
        }
        var_v0 = i;
    } else if (temp_s0 >= 198 && temp_s0 <= 253) {
        if (var_v1 & 1) {
            return 0;
        }

        if (arg0[1] == 128 || arg0[1] == 129) {
            if (gMesCharSprTbl[7] == -1) {
                var_a2 = gMesCharSprTbl[7] = GMesSprLoad(0x84);
            } else {
                var_a2 = gMesCharSprTbl[7];
            }
            temp_s0 -= 'A' - 1;
            for (i = 0; i < 20; i++) {
                if (temp_s0 == gMesVoicedCharTbl[i]) {
                    break;
                }
            }
            if (arg0[1] == 129) {
                i += 5;
            }
        } else {
            if (gMesCharSprTbl[6] == -1) {
                var_a2 = gMesCharSprTbl[6] = GMesSprLoad(0x83);
            } else {
                var_a2 = gMesCharSprTbl[6];
            }
            temp_s0 -= 'A' - 1;
            for (i = 0; i < 55; i++) {
                if (temp_s0 == gMesCharTbl[i]) {
                    break;
                }
            }
        }
        var_v0 = i;
    } else {
        if (var_v1 & 1) {
            if (gMesCharAnmTbl[3] == -1) {
                var_a2 = gMesCharAnmTbl[3] = GMesSprLoad(0x80);
            } else {
                var_a2 = gMesCharAnmTbl[3];
            }
        } else {
            if (gMesCharSprTbl[3] == -1) {
                var_a2 = gMesCharSprTbl[3] = GMesSprLoad(0x7F);
            } else {
                var_a2 = gMesCharSprTbl[3];
            }
        }

        switch (temp_s0) {
            case 132:
                var_v0 = 2;
                break;
            case 194:
            case 196:
                var_v0 = 1;
                break;
            case 195:
            case 197:
                var_v0 = 3;
                break;
            case 61:
                var_v0 = 4;
                break;
            case 92:
                var_v0 = 5;
                break;
            case 0:
            case 32:
            default:
                var_v0 = 0;
                break;
        }
    }

    return (var_a2 << 16) | var_v0;
}

s16 GMesSprLoad(s16 arg0) {
    void* temp_v0 = DataReadTemp(arg0);
    s16 temp_s0 = SprAnimRead(temp_v0);

    DataCloseTemp(temp_v0);
    return temp_s0;
}

void GMesKillAllSpr(GAMEMES* arg0) {
    GMesSprKill(arg0);
    GMesSprClose();
}

s32 GMesFinishAExec(GAMEMES* arg0, Gfx** arg1) {
    return GMesPictureExec(arg0, 720984, 1057);
}

s32 GMesStrExec(GAMEMES* arg0, char* arg1, s16 arg2) {
    f64 var_f2;
    f32 temp_f24;
    f32 temp_f30;
    f32 i;

    var_f2 = strlen(arg1);
    temp_f30 = var_f2;

    if (arg0->time == 0) {
        GMesFontCreate(arg0, arg1, 1, -1, -1);
        SprPosSet(arg0->strGId[0], 0, 160, arg0->y);
        arg0->step = -1000;
        arg0->angle = 300;
        PlaySound(arg2);
        omSysPauseEnableFlag = 1;
    }

    if (arg0->time > arg0->maxTime || GMesCloseF != 0 || arg0->stat == 4) {
        GMesSprKill(arg0);
        return 0;
    }

    if (arg0->time > arg0->maxTime - 10) {
        arg0->stat = 2;
        temp_f24 = arg0->time - (arg0->maxTime - 10);

        for (i = 0.0f; i < temp_f30; i++) {
            SprScaleSet(arg0->strGId[0], i + 1.0f, 1.8f - temp_f24 / 6.0f, 1.8f - temp_f24 / 6.0f);
            HuSprAlphaSet(arg0->strGId[0], i + 1.0f, 255.0f - temp_f24 * 25.5f);
        }

        arg0->step += arg0->angle;
        arg0->y += arg0->step / 100.0f;

        SprPosSet(arg0->strGId[0], 0, 160, arg0->y);
    } else {
        for (i = 0.0f; i < temp_f30; i++) {
            SprScaleSet(arg0->strGId[0], i + 1.0f, 1.8f, 1.8f);
        }
    }

    return 1;
}

s32 GMesPictureExec(GAMEMES* arg0, s32 arg1, s16 arg2) {
    f32 temp_f22;
    s16 i;

    if (arg0->time == 0) {
        GMesPictureCreate(arg0, arg1);
        arg0->step = -1000;
        arg0->angle = 300;
        PlaySound(arg2);
        omSysPauseEnableFlag = 1;
    }

    if (arg0->time > arg0->maxTime || GMesCloseF != 0 || arg0->stat == 4) {
        GMesSprKill(arg0);
        return 0;
    }

    if (arg0->time > arg0->maxTime - 10) {
        arg0->stat = 2;
        temp_f22 = arg0->time - (arg0->maxTime - 10);

        for (i = 0; i < 2; i++) {
            SprScaleSet(arg0->strGId[0], i, 1.0f - temp_f22 / 10.0f, 1.0f - temp_f22 / 10.0f);
            HuSprAlphaSet(arg0->strGId[0], i, 255.0f - temp_f22 * 25.5f);
        }

        arg0->step += arg0->angle;
        arg0->y += arg0->step / 100.0f;

        SprPosSet(arg0->strGId[0], 0, 0xA0, arg0->y);
    } else {
        for (i = 0; i < 2; i++) {
            SprScaleSet(arg0->strGId[0], i, 1.0f, 1.0f);
        }
    }

    return 1;
}

void GMesPictureCreate(GAMEMES* arg0, s32 arg1) {
    void* temp_v0;
    s16 temp_v0_2;
    s16 temp_v0_4;
    s16 temp_v0_5;

    temp_v0 = DataReadTemp(arg1);
    arg0->strSprId[0] = temp_v0_2 = SprAnimRead(temp_v0);
    DataCloseTemp(temp_v0);

    temp_v0 = DataReadTemp(arg1 + 1);
    arg0->strSprId[1] = temp_v0_4 = SprAnimRead(temp_v0);
    DataCloseTemp(temp_v0);

    arg0->strGId[0] = temp_v0_5 = SprCreate(2, 5);

    SprAnimSet(temp_v0_5, 0, temp_v0_2, 0);
    HuSprAlphaSet(temp_v0_5, 0, 0xFF);
    SprPrioSet(temp_v0_5, 0, 5);
    SprAttrReset(temp_v0_5, 0, 0xFFFF);
    SprAttrSet(temp_v0_5, 0, 0x1008);
    SprPosSet(temp_v0_5, 0, 0xA0, arg0->y);
    HuSprParentSet(temp_v0_5, 0, -1);
    SprAnimSet(temp_v0_5, 1, temp_v0_4, 0);
    HuSprAlphaSet(temp_v0_5, 1, 0xFF);
    SprPrioSet(temp_v0_5, 1, 6);
    SprAttrReset(temp_v0_5, 1, 0xFFFF);
    SprAttrSet(temp_v0_5, 1, 0x1008);
    HuSprColorSet(temp_v0_5, 1, 0x45, 2, 0x85);
    HuSprParentSet(temp_v0_5, 1, 0);
}

INCLUDE_RODATA("asm/nonmatchings/72D90", D_800CBA40);

INCLUDE_RODATA("asm/nonmatchings/72D90", D_800CBA44);

INCLUDE_RODATA("asm/nonmatchings/72D90", D_800CBA48);

INCLUDE_RODATA("asm/nonmatchings/72D90", D_800CBA50);

INCLUDE_RODATA("asm/nonmatchings/72D90", D_800CBA58);

INCLUDE_RODATA("asm/nonmatchings/72D90", D_800CBA60);

INCLUDE_RODATA("asm/nonmatchings/72D90", D_800CBA68);

INCLUDE_RODATA("asm/nonmatchings/72D90", D_800CBA70);

extern char D_800CBA70[]; //probably need to write the string directly in all funcs it occurs in

//matches, but the string gives issues. likely due to what the comment explains on the symbol
#ifdef NON_MATCHING
s32 GMesWinnerExec(GAMEMES* arg0, Gfx** arg1) {
    char sp18[] = "WINS\xC4"; // D_800CBA70
    f64 var_f2;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f22_3;
    f32 temp_f24;
    f32 temp_f30;
    f32 i;

    var_f2 = strlen(gMesCharNameTbl[arg0->unk_08]);
    temp_f24 = var_f2;

    var_f2 = strlen(sp18);
    temp_f30 = var_f2;

    if (arg0->unk_04 == 0) {
        GMesFontCreate(arg0, gMesCharNameTbl[arg0->unk_08], 1, -1, -1);
        GMesFontCreate(arg0, sp18, 1, -1, -1);

        temp_f22 = temp_f24 + temp_f30 + 1.0f;
        temp_f20 = (320.0f - temp_f22 * 24.0f) / 2.0f;

        var_f2 = strlen(gMesCharNameTbl[arg0->unk_08]) * 12;
        temp_f20 += (f32) var_f2;

        SprPosSet(arg0->unk_14[0], 0, temp_f20, arg0->unk_58 + 40.0f);

        temp_f20 = 320.0f - (320.0f - temp_f22 * 24.0f) / 2.0f;

        var_f2  = strlen(sp18) * 0xC;
        temp_f20 -= (f32) var_f2;

        SprPosSet(arg0->unk_14[1], 0, temp_f20, arg0->unk_58 + 40.0f);

        for (i = 0.0f; i < temp_f24; i++) {
            SprAttrSet(arg0->unk_14[0], i + 1.0f, 0x8000);
        }

        for (i = 0.0f; i < temp_f30; i++) {
            SprAttrSet(arg0->unk_14[1], i + 1.0f, 0x8000);
        }
    }

    if (GMesCloseF != 0 || arg0->unk_01 == 4) {
        GMesSprKill(arg0);
        return 0;
    }

    temp_f22_2 = arg0->unk_04 - 20;
    temp_f22_2 = sindf(temp_f22_2 * 10.0f) / 8.0f + 1.0f;

    for (i = 0.0f; i < temp_f24; i++) {
        SprScaleSet(arg0->unk_14[0], i + 1.0f, temp_f22_2, temp_f22_2);
    }

    for (i = 0.0f; i < temp_f30; i++) {
        SprScaleSet(arg0->unk_14[1], i + 1.0f, temp_f22_2, temp_f22_2);
    }

    if (arg0->unk_04 >= 51) {
        arg0->unk_01 = 2;
    }

    if (arg0->unk_04 >= 21) {
        return 1;
    }

    temp_f22_3 = arg0->unk_04;
    if (temp_f22_3 <= 15.0f) {
        for (i = 0.0f; i < temp_f24; i++) {
            SprAttrReset(arg0->unk_14[0], i + 1.0f, 0x8000);
            SprScaleSet(arg0->unk_14[0], i + 1.0f, 5.0f - temp_f22_3 / 15.0f * 4.0f, 5.0f - temp_f22_3 / 15.0f * 4.0f);
            HuSprAlphaSet(arg0->unk_14[0], i + 1.0f, temp_f22_3 * 17.0f);
        }
    }

    temp_f22_3 = arg0->unk_04 - 5;
    if (temp_f22_3 <= 15.0f && temp_f22_3 > 0.0f) {
        for (i = 0.0f; i < temp_f30; i++) {
            SprAttrReset(arg0->unk_14[1], i + 1.0f, 0x8000);
            SprScaleSet(arg0->unk_14[1], i + 1.0f, 5.0f - temp_f22_3 / 15.0f * 4.0f, 5.0f - temp_f22_3 / 15.0f * 4.0f);
            HuSprAlphaSet(arg0->unk_14[1], i + 1.0f, temp_f22_3 * 17.0f);
        }
    }

    return 1;
}

#else
INCLUDE_ASM("asm/nonmatchings/72D90", GMesWinnerExec);
#endif

s32 GMesLoserExec(GAMEMES* arg0, Gfx** arg1) {
    char sp18[] = "LOSES";
    f64 var_f2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f2;
    f32 temp_f30;
    s16 i;

    var_f2 = strlen(gMesCharNameTbl[arg0->step]);
    temp_f30 = var_f2;

    var_f2 = strlen(sp18);
    temp_f2 = var_f2;

    if (arg0->time == 0) {
        GMesFontCreate(arg0, gMesCharNameTbl[arg0->step], 1, -1, -1);
        GMesFontCreate(arg0, sp18, 1, -1, -1);

        temp_f20 = (320.0f - (temp_f30 + temp_f2 + 1.0f) * 24.0f) / 2.0f;

        SprPosSet(arg0->strGId[0], 0, temp_f20 + temp_f30 * 24.0f / 2.0f, arg0->y + 40.0f);
        SprPosSet(arg0->strGId[1], 0, (320.0f - temp_f20) - temp_f2 * 24.0f / 2.0f, arg0->y + 40.0f);

        for (i = 0; i < temp_f30; i++) {
            SprAttrSet(arg0->strGId[0], i + 1, 0x8000);
        }

        for (i = 0; i < temp_f2; i++) {
            SprAttrSet(arg0->strGId[1], i + 1, 0x8000);
        }

        arg0->angle = 0;
    }

    if (GMesCloseF != 0 || arg0->stat == 4) {
        GMesSprKill(arg0);
        return 0;
    }

    if (arg0->time >= 81) {
        arg0->stat = 2;
    }

    if (arg0->time >= 51) {
        arg0->angle++;
        if (arg0->angle & 0x40) {
            temp_f20_3 = (u16) arg0->angle % 32;
            temp_f20_2 = cosdf(temp_f20_3 * (360.0f / 31)) * 55.0f + 200.0f;

            for (i = 0; i < temp_f30; i++) {
                HuSprAlphaSet(arg0->strGId[0], i + 1, temp_f20_2);
            }

            for (i = 0; i < temp_f2; i++) {
                HuSprAlphaSet(arg0->strGId[1], i + 1, temp_f20_2);
            }
        }

        return 1;
    }

    temp_f20_3 = arg0->time;
    if (temp_f20_3 <= 30.0f) {
        for (i = 0; i < temp_f30; i++) {
            SprAttrReset(arg0->strGId[0], i + 1, 0x8000);
            HuSprAlphaSet(arg0->strGId[0], i + 1, temp_f20_3 * 8.5f);
        }
    }

    temp_f20_3 = arg0->time - 20;
    if (temp_f20_3 <= 30.0f && temp_f20_3 > 0.0f) {
        for (i = 0; i < temp_f2; i++) {
            SprAttrReset(arg0->strGId[1], i + 1, 0x8000);
            HuSprAlphaSet(arg0->strGId[1], i + 1, temp_f20_3 * 8.5f);
        }
    }

    return 1;
}

s32 GMesTextZoomExec(GAMEMES* arg0, Gfx** arg1) {
    f32 temp_f22;
    f32 i;

    if (arg0->time == 0) {
        char* temp_v0 = HuMemDirectMalloc(256);

        HuWinStrConvert((u8*) temp_v0, arg0->str);
        GMesFontCreate(arg0, temp_v0, arg0->color, -1, -1);
        arg0->step = strlen(temp_v0);
        SprPosSet(arg0->strGId[0], 0, arg0->x, arg0->y);

        HuMemDirectFree(temp_v0);
    }

    if (arg0->time > arg0->maxTime || GMesCloseF != 0 || arg0->stat == 4) {
        GMesSprKill(arg0);
        return 0;
    }

    if (arg0->time < 14) {
        temp_f22 = sindf(arg0->time * 10.0f) + (1.0f - sindf(130.0f));

        for (i = 0.0f; i < arg0->step; i++) {
            SprScaleSet(arg0->strGId[0], i + 1.0f, arg0->scaleX, temp_f22 * arg0->scaleY);
        }
    }

    if (arg0->time > arg0->maxTime - 10) {
        arg0->stat = 2;
        temp_f22 = cosdf((arg0->time - (arg0->maxTime - 10)) * 9.0f);

        for (i = 0.0f; i < arg0->step; i++) {
            SprScaleSet(arg0->strGId[0], i + 1.0f, arg0->scaleX, temp_f22 * arg0->scaleY);
        }
    }

    return 1;
}

s32 GMesTextExec(GAMEMES* arg0, Gfx** arg1) {
    f32 i;

    if (arg0->time == 0) {
        char* temp_v0 = HuMemDirectMalloc(256);

        HuWinStrConvert((u8*) temp_v0, arg0->str);
        GMesFontCreate(arg0, temp_v0, arg0->color, -1, -1);
        arg0->step = strlen(temp_v0);

        HuMemDirectFree(temp_v0);
    }

    if (arg0->time > arg0->maxTime || GMesCloseF != 0 || arg0->stat == 4) {
        GMesSprKill(arg0);
        return 0;
    }

    SprPosSet(arg0->strGId[0], 0, arg0->x, arg0->y);
    SprRotSet(arg0->strGId[0], 0, arg0->rot);

    for (i = 0.0f; i < arg0->step; i++) {
        SprScaleSet(arg0->strGId[0], i + 1.0f, arg0->scaleX, arg0->scaleY);
        HuSprAlphaSet(arg0->strGId[0], i + 1.0f, arg0->alpha);
    }

    return 1;
}

// Matches without --vr4300mul-off
#ifdef NON_MATCHING
s32 GMesTimerExec(GAMEMES* arg0, Gfx** arg1) {
    f32 temp_f22;
    u8 temp_s0;
    u8 temp_s2;

    if (arg0->unk_04 == 0) {
        GMesFontCreate(arg0, D_800CBAB0, 0, -1, -1);
        SprPosSet(arg0->unk_14[0], 0, arg0->unk_54, arg0->unk_58);
        HuSprAlphaSet(arg0->unk_14[0], 1, 230);
        HuSprAlphaSet(arg0->unk_14[0], 2, 230);
        arg0->unk_0A = 0;
    }

    temp_s2 = arg0->unk_08 % 100;

    temp_s0 = temp_s2 / 10;
    if (temp_s0 == 0) {
        SprAttrSet(arg0->unk_14[0], 1, 0x8000);
    } else {
        SprAttrReset(arg0->unk_14[0], 1, 0x8000);
    }
    HuSprAnmSet(arg0->unk_14[0], 1, temp_s0, 0);
    HuSprAnmModeSet(arg0->unk_14[0], 1, 1);

    temp_s0 = temp_s2 % 10;
    HuSprAnmSet(arg0->unk_14[0], 2, temp_s0, 0);
    HuSprAnmModeSet(arg0->unk_14[0], 2, 1);

    switch (arg0->unk_0A) {
        case 0:
            if (arg0->unk_04 < 14) {
                temp_f22 = sindf(arg0->unk_04 * 10.0f) * 5.0f + (1.0f - sindf(130.0f) * 5.0f);
                SprScaleSet(arg0->unk_14[0], 1, temp_f22, temp_f22);
                SprScaleSet(arg0->unk_14[0], 2, temp_f22, temp_f22);
            } else {
                arg0->unk_0A = 1;
            }
            break;
        case 1:
            if (arg0->unk_0E != arg0->unk_08 && arg0->unk_08 < 6) {
                arg0->unk_0C = 0;
                arg0->unk_0A = 3;
                if (arg0->unk_08 != 0) {
                    PlaySound(0xFB);
                }
            }
            break;
        case 2:
            if (arg0->unk_0C < 10) {
                HuSprAlphaSet(arg0->unk_14[0], 1, 230 - arg0->unk_0C * 23);
                HuSprAlphaSet(arg0->unk_14[0], 2, 230 - arg0->unk_0C * 23);
            } else {
                arg0->unk_0A = 1;
                arg0->unk_01 = 4;
            }
            arg0->unk_0C++;
            break;
        case 3:
            if (arg0->unk_0C < 11) {
                temp_f22 = sindf(arg0->unk_0C * 18.0f) + 1.0f;
                SprScaleSet(arg0->unk_14[0], 1, temp_f22, temp_f22);
                SprScaleSet(arg0->unk_14[0], 2, temp_f22, temp_f22);

                temp_f22 = 230.0f - sindf(arg0->unk_0C * 18.0f) * 60.0f;
                HuSprAlphaSet(arg0->unk_14[0], 1, temp_f22);
                HuSprAlphaSet(arg0->unk_14[0], 2, temp_f22);
            } else {
                arg0->unk_0A = 1;
            }
            arg0->unk_0C++;
            break;
    }

    arg0->unk_0E = arg0->unk_08;

    if (GMesCloseF != 0 || arg0->unk_01 == 4) {
        GMesSprKill(arg0);
        gMesTimerId = -1;
        return 0;
    }

    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/72D90", GMesTimerExec);
#endif

void GMesTimerValueSet(s16 arg0) {
    // Checks if both sign bits are zero. Seems some kind of compiler optimization.
    if ((((u32) gMesTimerId >> 31) | ((u32) (arg0 << 16) >> 31)) == 0) {
        GMesData[gMesTimerId].step = arg0;
    }
}

void GMesTimerEnd(void) {
    if (gMesTimerId >= 0) {
        GMesData[gMesTimerId].angle = 2;
        GMesData[gMesTimerId].alphaAngle = 0;
    }
}

s32 GMesMgGreatExec(GAMEMES* arg0, Gfx** arg1) {
    return sGMesWordExec(arg0, "GREAT\xC4", -1);
}

INCLUDE_ASM("asm/nonmatchings/72D90", sGMesWordExec);

s32 GMesMgBravoExec(GAMEMES* arg0, Gfx** arg1) {
    return sGMesWordExec(arg0, "BRAVO\xC4", -1);
}

s32 GMesMgStrikeExec(GAMEMES* arg0, Gfx** arg1) {
    return sGMesWordExec(arg0, "STRIKE\xC4", 0x41D);
}

s32 GMesRecordExec(GAMEMES* arg0, Gfx** arg1) {
    f32 temp_f20;
    s16 var_s4 = 10;
    s16 i;

    if (arg0->time == 0) {
        GMesFontCreate(arg0, "NEW RECORD", 1, -1, -1);
        for (i = 0; i < var_s4; i++) {
            SprAttrSet(arg0->strGId[0], i + 1, 0x8000);
            SprScaleSet(arg0->strGId[0], i + 1, 1.0f, 1.0f);
        }
        SprPosSet(arg0->strGId[0], 0, arg0->x, arg0->y);
        omSysPauseEnableFlag = 1;
    }

    if (GMesCloseF != 0 || arg0->stat == 4) {
        GMesSprKill(arg0);
        return 0;
    }

    if (arg0->time == 10) {
        PlaySound(0x41E);
    }

    if (arg0->time < 20) {
        temp_f20 = sindf(arg0->time * 7) * 1.5f;
        for (i = 0; i < var_s4; i++) {
            SprScaleSet(arg0->strGId[0], i + 1, 1.0f, temp_f20);
            SprAttrReset(arg0->strGId[0], i + 1, 0x8000);
        }
    } else if (arg0->time >= 31) {
        arg0->stat = 2;
    }

    return 1;
}

s32 GMesTimeUpExec(GAMEMES* arg0, Gfx** arg1) {
    return GMesPictureExec(arg0, 0xB005A, 0x425);
}

s32 GMesGoalExec(GAMEMES* arg0, Gfx** arg1) {
    return GMesPictureExec(arg0, 0xB005C, 0x420);
}

s32 GMesGameOverExec(GAMEMES* arg0, Gfx** arg1) {
    f32 temp_f20;
    s16 i;

    if (arg0->time == 0) {
        GMesPictureCreate(arg0, 0xB0060);
        for (i = 0; i < 2; i++) {
            SprScaleSet(arg0->strGId[0], i, 1.0f, 1.0f);
        }
        SprPosSet(arg0->strGId[0], 0, arg0->x, arg0->y);
        arg0->step = 0;
        omSysPauseEnableFlag = 1;
    }

    if (GMesCloseF != 0 || arg0->stat == 4) {
        GMesSprKill(arg0);
        return 0;
    }

    if (arg0->time == 30) {
        PlaySound(0x422);
    }

    if (arg0->time == 50) {
        arg0->stat = 2;
    }

    if (arg0->time < 50) {
        temp_f20 = arg0->time * 5.1f;
        for (i = 0; i < 2; i++) {
            HuSprAlphaSet(arg0->strGId[0], i, temp_f20);
        }
    } else if (arg0->time > 120) {
        arg0->step += 20;
        temp_f20 = cosdf(arg0->step) * 55.0f + 200.0f;
        for (i = 0; i < 2; i++) {
            HuSprAlphaSet(arg0->strGId[0], i, temp_f20);
        }
    }

    return 1;
}

s32 GMesReadyGoExec(GAMEMES* arg0, Gfx** arg1) {
    f32 temp_f20;
    f32 temp_f22;
    s16 var_s5;
    s16 var_s6;
    s16 i;

    var_s5 = 5;
    var_s6 = 3;

    if (arg0->time == 0) {
        GMesFontCreate(arg0, "READY", 1, -1, -1);
        GMesFontCreate(arg0, "GO\xC4", 1, -1, -1);

        for (i = 0; i < var_s5; i++) {
            SprScaleSet(arg0->strGId[0], i + 1, 5.0f, 5.0f);
        }
        for (i = 0; i < var_s6; i++) {
            SprAttrSet(arg0->strGId[1], i + 1, 0x8000);
        }

        SprPosSet(arg0->strGId[0], 0, arg0->x, arg0->y);
        SprPosSet(arg0->strGId[1], 0, arg0->x, arg0->y);

        arg0->step = arg0->angle = 0;
    }

    if (arg0->time >= 56 || GMesCloseF != 0 || arg0->stat == 4) {
        GMesSprKill(arg0);
        omSysPauseEnableFlag = 0;
        return 0;
    }

    if (arg0->time == 10) {
        PlaySound(0x41B);
    }

    if (arg0->time <= 10) {
        temp_f22 = (10 - arg0->time) * 0.4f + 1.5f;
        temp_f20 = arg0->time * 25;

        for (i = 0; i < var_s5; i++) {
            HuSprAlphaSet(arg0->strGId[0], i + 1, temp_f20);
            SprScaleSet(arg0->strGId[0], i + 1, temp_f22, temp_f22);
        }

        return 1;
    }

    if (arg0->time == 35) {
        PlaySound(0x41C);
    }

    if (arg0->time == 50) {
        PlaySound(gMesStartSeTbl[gMesMgStartSeTbl[GwSystem.mgNo]]);
    }

    if (arg0->time >= 31 && arg0->time <= 40) {
        arg0->scaleX = arg0->scaleY = sindf(arg0->step * 15) * 3.0f;
        temp_f20 = (10 - arg0->step) * 25;

        for (i = 0; i < var_s5; i++) {
            if (temp_f20 < 10.0f) {
                SprAttrSet(arg0->strGId[0], i + 1, 0x8000);
            } else {
                HuSprAlphaSet(arg0->strGId[0], i + 1, temp_f20);
            }
        }

        for (i = 0; i < var_s6; i++) {
            SprAttrReset(arg0->strGId[1], i + 1, 0x8000);
            SprScaleSet(arg0->strGId[1], i + 1, arg0->scaleX, arg0->scaleY);
        }

        arg0->step++;
    } else if (arg0->time >= 51) {
        arg0->stat = 2;
        arg0->scaleX += 0.2f;
        arg0->scaleY += 0.2f;
        temp_f20 = (5 - arg0->angle) * 51;

        for (i = 0; i < var_s6; i++) {
            HuSprAlphaSet(arg0->strGId[1], i + 1, temp_f20);
            SprScaleSet(arg0->strGId[1], i + 1, arg0->scaleX, arg0->scaleY);
        }

        arg0->angle++;
    }

    return 1;
}

INCLUDE_ASM("asm/nonmatchings/72D90", GMesWinners2Exec);

s32 GMesDrawExec(GAMEMES* arg0, Gfx** arg1) {
    f32 temp_f20;
    s16 i;

    if (arg0->time == 0) {
        GMesPictureCreate(arg0, 0xB005E);
        for (i = 0; i < 2; i++) {
            SprAttrSet(arg0->strGId[0], i, 0x8000);
            SprScaleSet(arg0->strGId[0], i, 1.0f, 1.0f);
        }
        SprPosSet(arg0->strGId[0], 0, arg0->x, arg0->y);
        omSysPauseEnableFlag = 1;
    }

    if (GMesCloseF != 0 || arg0->stat == 4) {
        GMesSprKill(arg0);
        return 0;
    }

    if (arg0->time == 10) {
        PlaySound(0x423);
    }

    if (arg0->time < 20) {
        temp_f20 = sindf(arg0->time * 7) * 1.5f;
        for (i = 0; i < 2; i++) {
            SprScaleSet(arg0->strGId[0], i, 1.0f, temp_f20);
            SprAttrReset(arg0->strGId[0], i, 0x8000);
        }
    } else if (arg0->time >= 51) {
        arg0->stat = 2;
    }

    return 1;
}

s32 GMesWinners3Exec(GAMEMES* arg0, Gfx** arg1) {
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f26;
    s16 temp_s5;
    s16 temp_s6;
    s16 temp_s7;
    s16 temp_s8;
    s16 i;

    temp_s6 = strlen(gMesCharNameTbl[arg0->step]);
    temp_s5 = strlen(gMesCharNameTbl[arg0->angle]);
    temp_s7 = strlen(gMesCharNameTbl[arg0->alphaAngle]);
    temp_s8 = 5;

    if (arg0->time == 0) {
        GMesFontCreate(arg0, gMesCharNameTbl[arg0->step], 1, -1, -1);
        GMesFontCreate(arg0, gMesCharNameTbl[arg0->angle], 1, -1, -1);
        GMesFontCreate(arg0, gMesCharNameTbl[arg0->alphaAngle], 1, -1, -1);
        GMesFontCreate(arg0, D_800CBA70, 1, -1, -1);

        for (i = 0; i < temp_s6; i++) {
            SprScaleSet(arg0->strGId[0], i + 1, 5.0f, 5.0f);
        }
        for (i = 0; i < temp_s5; i++) {
            SprScaleSet(arg0->strGId[1], i + 1, 5.0f, 5.0f);
        }
        for (i = 0; i < temp_s7; i++) {
            SprScaleSet(arg0->strGId[2], i + 1, 5.0f, 5.0f);
        }
        for (i = 0; i < temp_s8; i++) {
            SprAttrSet(arg0->strGId[3], i + 1, 0x8000);
        }

        SprPosSet(arg0->strGId[0], 0, 0x120, arg0->y - 48.0f);
        SprPosSet(arg0->strGId[1], 0, 0xA0, arg0->y - 24.0f);
        SprPosSet(arg0->strGId[2], 0, 0x20, arg0->y);
        SprPosSet(arg0->strGId[3], 0, 0xA0, arg0->y + 24.0f);
    }

    if (GMesCloseF != 0 || arg0->stat == 4) {
        GMesSprKill(arg0);
        return 0;
    }

    if (arg0->time < 21) {
        temp_f22 = (20 - arg0->time) * 0.4f + 1.0f;
        temp_f26 = temp_f20 = arg0->time * 12;

        SprPosSet(arg0->strGId[0], 0, 320.0f - temp_f20, arg0->y - 48.0f);

        for (i = 0; i < temp_s6; i++) {
            HuSprAlphaSet(arg0->strGId[0], i + 1, temp_f20);
            SprScaleSet(arg0->strGId[0], i + 1, temp_f22, temp_f22);
        }
        for (i = 0; i < temp_s5; i++) {
            HuSprAlphaSet(arg0->strGId[1], i + 1, temp_f20);
            SprScaleSet(arg0->strGId[1], i + 1, temp_f22, temp_f22);
        }

        SprPosSet(arg0->strGId[2], 0, temp_f26, arg0->y);

        for (i = 0; i < temp_s7; i++) {
            HuSprAlphaSet(arg0->strGId[2], i + 1, temp_f20);
            SprScaleSet(arg0->strGId[2], i + 1, temp_f22, temp_f22);
        }
    } else if (arg0->time >= 41 && arg0->time <= 60) {
        if (arg0->time < 51) {
            temp_f20 = (arg0->time - 40) * 25;

            SprRotSet(arg0->strGId[3], 0, (arg0->time - 40) * 36);

            for (i = 0; i < temp_s8; i++) {
                SprAttrReset(arg0->strGId[3], i + 1, 0x8000);
                HuSprAlphaSet(arg0->strGId[3], i + 1, temp_f20);
            }
        } else {
            temp_f22 = sindf((arg0->time - 50) * 18) + 1.0f;

            for (i = 0; i < temp_s8; i++) {
                SprScaleSet(arg0->strGId[3], i + 1, temp_f22, temp_f22);
            }
        }
    } else if (arg0->time >= 81) {
        arg0->stat = 2;
    }

    return 1;
}

// First arg is a u8*
void GMesPreload(u8* arg0, u8 arg1) {
    u8* temp_v0;
    u8* var_s1;

    var_s1 = temp_v0 = HuMemDirectMalloc(512);
    HuWinStrConvert(temp_v0, arg0);

    for (; *var_s1 != 0; var_s1++) {
        GMesCharSprGet(var_s1, arg1);
        if (var_s1[1] == 128 || var_s1[1] == 129) {
            var_s1++;
        }
    }

    gMesSprKeepF = 1;
    HuMemDirectFree(temp_v0);
}

void ScreenCaptureStart(void) {
    Gfx* sp10;

    ScreenCaptureBuf = HuMemAlloc(153664);
    sp10 = ScreenCaptureDl = HuMemAlloc(6400);

    ScreenCaptureImg = ((s32) ScreenCaptureBuf + 63) & ~63;
    ScreenCaptureHookNo = Hu3DHookFuncCreate(0, &ScreenCaptureDrawOnce, 6);

    gSPDisplayList(sp10++, HuWipeFillDL);
    WipeScreenCapture(&sp10, ScreenCaptureImg);
    gSPEndDisplayList(sp10);

    ScreenCaptureFrames = 0;
}

s32 ScreenCaptureCheck(void) {
    if (ScreenCaptureFrames >= 0 && ScreenCaptureFrames < 3) {
        return 0;
    }

    HuMemDelayedFree(ScreenCaptureDl);
    Hu3DModelKill(ScreenCaptureHookNo);

    return 1;
}

void ScreenCaptureShow(void) {
    Gfx* sp10;

    sp10 = ScreenCaptureDl = HuMemAlloc(6400);
    ScreenCaptureDrawHookNo = Hu3DHookFuncCreate(0, &ScreenCaptureDraw, 0);

    gSPDisplayList(sp10++, HuWipeFillDL);
    gDPSetCombineMode(sp10++, G_CC_MODULATEI_PRIM, G_CC_MODULATEI_PRIM);
    gDPSetRenderMode(sp10++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetPrimColor(sp10++, 0, 0, 255, 255, 255, 128);

    WipeImageDraw(&sp10, ScreenCaptureImg);
    gSPEndDisplayList(sp10);
}

void ScreenCaptureKill(void) {
    HuMemDelayedFree(ScreenCaptureDl);
    HuMemDelayedFree(ScreenCaptureBuf);
    Hu3DModelKill(ScreenCaptureDrawHookNo);
}

void ScreenCaptureDrawOnce(Gfx** arg0) {
    gSPDisplayList((*arg0)++, ScreenCaptureDl);
    ScreenCaptureFrames++;
}

void ScreenCaptureDraw(Gfx** arg0) {
    gSPDisplayList((*arg0)++, ScreenCaptureDl);
}

void ScreenCaptureFromWipe(void) {
    ScreenCaptureBuf = WipeCaptureBuf;
    ScreenCaptureImg = WipeCaptureImg;
    WipeCaptureKeepF = 1;
}

void ScreenCaptureFromWipeKill(void) {
    HuMemDelayedFree(ScreenCaptureDl);
    HuMemDirectFree(ScreenCaptureBuf);
    Hu3DModelKill(ScreenCaptureDrawHookNo);
    WipeCaptureKeepF = 0;
}

void GamePauseStart(void) {
    pauseInfoProc = omAddPrcObj(PauseInfoProc, 0x3FFF, 0x800, 0);
    omPrcSetStatBit(pauseInfoProc, 0xA0);
}

void PauseInfoProc(void) {
    void* temp_v0_12;
    s16 temp_fp;
    s16 temp_s0;
    s16 temp_v0;
    s16 var_s6;
    s16 var_a0;
    s8 var_s2;
    s8 var_s3;
    s16 i;

    HuPrcSleep(2);

    HuWinPauseF = 1;
    temp_fp = GwSystem.mgNo;
    temp_s0 = pauseInfoTbl[GwSystem.mgNo].unk_04 == 0 ? 110 : 70;
    temp_v0 = PauseInfoWindowCreate(60, temp_s0);
    pauseInfoWinSprRes = HuWinSprIdGet(temp_v0, HuWinData[temp_v0].imageSlot);

    if (pauseInfoTbl[temp_fp].unk_04 != 0) {
        var_s6 = PauseInfoWindowCreate(60, temp_s0 + 70);
        pauseInfoWinSprRes2 = HuWinSprIdGet(var_s6, HuWinData[var_s6].imageSlot);

        if (pauseInfoTbl[temp_fp].unk_00 == 2) {
            for (i = 0, var_a0 = 0; i < MAX_PLAYERS; i++) {
                if (var_a0 < GwPlayer[i].group) {
                    var_a0 = GwPlayer[i].group;
                }
            }

            if (var_a0 < 2) {
                var_s3 = 0;
                var_s2 = 2;
                for (i = 0; i < MAX_PLAYERS; i++) {
                    if (GwPlayer[i].group == 0) {
                        HuWinInsertMesSet(temp_v0, (void*) (s32) GwPlayer[i].character + 44, var_s3);
                        HuWinInsertMesSet(var_s6, (void*) (s32) GwPlayer[i].character + 44, var_s3++);
                    } else {
                        HuWinInsertMesSet(temp_v0, (void*) (s32) GwPlayer[i].character + 44, var_s2);
                        HuWinInsertMesSet(var_s6, (void*) (s32) GwPlayer[i].character + 44, var_s2++);
                    }
                }
            } else {
                for (i = 0; i < MAX_PLAYERS; i++) {
                    HuWinInsertMesSet(temp_v0, (void*) (s32) GwPlayer[i].character + 44, GwPlayer[i].group);
                    HuWinInsertMesSet(var_s6, (void*) (s32) GwPlayer[i].character + 44, GwPlayer[i].group);
                }
            }
        } else {
            if (pauseInfoTbl[temp_fp].unk_00 == 3) {
                var_s3 = 0;
                var_s2 = 1;
                for (i = 0; i < MAX_PLAYERS; i++) {
                    if (GwPlayer[i].group == 0) {
                        HuWinInsertMesSet(temp_v0, (void*) (s32) GwPlayer[i].character + 44, var_s3++);
                    } else {
                        HuWinInsertMesSet(var_s6, (void*) (s32) GwPlayer[i].character + 44, var_s2++);
                    }
                }
            } else {
                for (i = 0; i < MAX_PLAYERS; i++) {
                    HuWinInsertMesSet(temp_v0, (void*) (s32) GwPlayer[i].character + 44, i);
                }
            }
        }

        LoadStringIntoWindow(var_s6, (void*) (s32) pauseInfoTbl[temp_fp].unk_04, -1, -1);
    } else {
        pauseInfoWinSprRes2 = -1;
        var_s6 = -1;
    }

    LoadStringIntoWindow(temp_v0, (void*) (s32) pauseInfoTbl[temp_fp].unk_02, -1, -1);

    temp_v0_12 = DataRead(0xB001B);
    pauseInfoPicSprRes = SprAnimRead(temp_v0_12);
    pauseInfoPicSprGrp = SprCreate(1, 5);
    DataClose(temp_v0_12);

    SprAnimSet(pauseInfoPicSprGrp, 0, pauseInfoPicSprRes, 0);
    SprAttrSet(pauseInfoPicSprGrp, 0, 0x01001000);
    SprPosSet(pauseInfoPicSprGrp, 0, 0xA0, temp_s0 - 20);
    SprPrioSet(pauseInfoPicSprGrp, 0, 1);
    HuWinDispOff(temp_v0);
    SprAttrSet(HuWinData[temp_v0].sprGrp, HuWinData[temp_v0].imageSlot, 0x8000);
    SprAttrSet(pauseInfoPicSprGrp, 0, 0x8000);

    if (var_s6 != -1) {
        HuWinDispOff(var_s6);
        SprAttrSet(HuWinData[var_s6].sprGrp, HuWinData[var_s6].imageSlot, 0x8000);
    }

    HuPrcVSleep();
    PlaySound(0xFA);
    HuWinDispOn(temp_v0);
    SprAttrReset(HuWinData[temp_v0].sprGrp, HuWinData[temp_v0].imageSlot, 0x8000);
    SprAttrReset(pauseInfoPicSprGrp, 0, 0x8000);

    if (var_s6 != -1) {
        HuWinDispOn(var_s6);
        SprAttrReset(HuWinData[var_s6].sprGrp, HuWinData[var_s6].imageSlot, 0x8000);
    }

    pauseInfoDispF = 1;

    while (omPauseChk()) {
        HuPrcVSleep();
    }

    while (TRUE) {
        HuPrcVSleep();
    }
}

void GamePauseEnd(void) {
    if (pauseInfoWinSprRes2 != -1) {
        SprAnimKill(pauseInfoWinSprRes2);
    }
    SprAnimKill(pauseInfoWinSprRes);
    SprKill(pauseInfoPicSprGrp);
    SprAnimKill(pauseInfoPicSprRes);
    EndProcess(pauseInfoProc);
}

s32 PauseInfoWindowCreate(s32 arg0, s16 arg1) {
    TextWindow* temp_s0;
    s16 temp_v0;
    s16 temp_v0_2;

    temp_v0 = HuWinCreate(arg0, arg1, 200, 60, 0, 0);
    HuWinPriSet(temp_v0, 0);

    temp_s0 = &HuWinData[temp_v0];
    temp_s0->spaceX = 0;
    temp_s0->spaceY = 1;

    HuWinMesSpeedSet(temp_v0, 0);
    HuWinBGTPLvlSet(temp_v0, 0);

    temp_s0->imageSlot = temp_v0_2 = HuWinSprAdd(temp_v0, 0xB001A, 0, 0, 0);

    SprPrioSet(temp_s0->sprGrp, temp_v0_2, 1);
    SprScaleSet(temp_s0->sprGrp, temp_v0_2, 3.325f, 3.75f);
    SprAttrSet(temp_s0->sprGrp, temp_v0_2, 0x01001008);
    HuSprAlphaSet(temp_s0->sprGrp, temp_v0_2, 192);
    HuSprColorSet(temp_s0->sprGrp, temp_v0_2, 16, 16, 64);

    return temp_v0;
}

const char leoClearQueueCmd[] = "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00";