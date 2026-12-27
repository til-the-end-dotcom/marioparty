#include "PR/os.h"
#include "engine/mallocblock.h"
#include "engine/data.h"
#include "engine/process.h"

typedef struct {
/* 0x00 */ u16        unk0;
/* 0x02 */ s16        unk2;
/* 0x04 */ void*      data;
/* 0x08 */ HuArchive* archive;
/* 0x0C */ s32        dirTblSize;
/* 0x10 */ u8*        bytes;
} unk20;

typedef struct unkStruct19 {
/* 0x00 */ s32 unk0;
/* 0x04 */ s32 unk4;
/* 0x08 */ s32 unk8;
/* 0x0C */ s32 unkC;
/* 0x10 */ f32 unk_10;
/* 0x14 */ f32 unk_14;
/* 0x18 */ f32 unk_18;
/* 0x1C */ f32 unk_1C;
/* 0x20 */ f32 unk_20;
/* 0x24 */ f32 unk_24;
/* 0x28 */ f32 unk_28;
/* 0x2C */ f32 unk_2C;
/* 0x30 */ char unk_30[0x0C];
} unkStruct19; //sizeof 0x3C

typedef struct unkStruct17 {
/* 0x00 */ s32 unk_00;
/* 0x04 */ char unk_04[0x0C];
} unkStruct17;

typedef struct Unk800D673C {
    char unk_00[0x2C0];
} Unk800D673C;

extern Unk800D673C* mbBackHvqWork;

extern s32 mbBackFileNum;

extern s32 *mbBackTileOfsTbl; // offsets
extern u8* mbBackFileAddr; // bytestream

extern unkStruct19* mbBackModelWork;
extern s8 mbBackFadeAlpha;
extern s32* mbBackFileOfsTbl;
extern s32* mbBackTileOfsTbl;
extern Addr* mbBackRomAddr;
extern s16 mbBackDirtyF;
extern s16 mbBackTileX;
extern s16 mbBackTileY;
extern s16 mbBackImageHalfW;
extern s16 mbBackImageHalfH;
extern s32 mbBackNo;
extern f32 mbCameraSpeed;
extern unk20 mbBackTiles[40];
extern unk20 *mbBackTileGrid[6][6]; // Have no clue what this is

extern OSMesgQueue mbBackDmaQueue;
extern OSMesg mbBackDmaMesg;
extern OSThread mbBackDmaThread;
extern OSThread mbBackDecodeThread;
extern s32 mbBackThreadPri;
extern OSMesgQueue mbBackDecodeQueue;
extern OSMesg mbBackDecodeMesg;
extern OSMesgQueue mbBackDoneQueue;
extern OSMesg mbBackDoneMesg;
extern OSMesgQueue mbBackSyncQueue;
extern OSMesg mbBackSyncMesg;

extern Process *mbBackCameraProc;
extern f32 mbCameraScrollDiv;
extern f32 mbCameraScale;
extern Vec2f mbBackScreenCenter;
extern Vec2f mbBackScrollPos; // offset coordinates?
extern Vec3f mbBackCameraPos;
extern Vec3f mbBackCameraAt;
extern Vec3f mbBackCameraUp;
extern Vec3f mbBackViewportScale;

void Hu3DLayerHookSet(s32, void*);
void MBBackDecodeStart(void);
void sMBBackScaleInit(void);
void MBBackTPLvlSet(s32);
void sMBBackDraw(void);
void sMBBackTilePosSet(s16, s16);
extern void hvqMpsDecode1(void*, void*, s32, Unk800D673C*);
extern void hvqMpsInit1(void);

INCLUDE_ASM("asm/nonmatchings/48D90", sMBGuideCameraSet);

INCLUDE_ASM("asm/nonmatchings/48D90", sMBGuideCameraProc);

void sMBGuideCameraSet(Vec3f*);
void sMBGuideCameraProc(omObjData*);
extern Vec3f mbGuideCameraPos;
extern Vec3f mbGuideCameraAt;
extern Vec3f mbGuideCameraUp;
extern Vec3f mbGuideViewportScale;
extern Vec3f mbGuideViewportTrans;
extern s16 mbGuideOfsX;
extern s16 mbGuideOfsY;

MBGuide* MBGuideCreate(s16* ptr) {
    Process* process;
    MBGuide* temp_v0;

    temp_v0 = MallocTemp(sizeof(MBGuide));
    if (temp_v0 != NULL) {
        if (_CheckFlag(0x2C) == 0) {
            temp_v0->obj = MBModelCreate(0x5D, ptr);
            HuVecCopyXYZ(&temp_v0->obj->xScale, 0.5f, 0.5f, 0.5f);
            mbGuideOfsX = 0;
            mbGuideOfsY = 0;
        } else {
            temp_v0->obj = MBModelCreate(0x88, NULL);
            HuVecCopyXYZ(&temp_v0->obj->xScale, 0.3f, 0.3f, 0.3f);
            mbGuideOfsX = 0xA;
            mbGuideOfsY = -0xA;
        }
        
        Hu3DModelCameraSet(*temp_v0->obj->omObj1->model, 2);
        process = omAddPrcObj(sMBGuideCameraProc, 0x4000U, 0, 0);
        temp_v0->process = process;
        process->user_data = temp_v0;
        temp_v0->y = 0x69;
        
        mbGuideCameraPos.x = 0;
        mbGuideCameraPos.y = 0;
        mbGuideCameraPos.z = 600.0f;
        
        mbGuideCameraAt.x = 0;
        mbGuideCameraAt.y = 0;
        mbGuideCameraAt.z = 0;
        
        mbGuideCameraUp.x = 0;
        mbGuideCameraUp.y = 1.0f;
        mbGuideCameraUp.z = 0;
        
        mbGuideViewportScale.x = 1280.0f;
        mbGuideViewportScale.y = 960.0f;
        mbGuideViewportScale.z = 511.0f;
        
        mbGuideViewportTrans.x = (-100.0f - mbGuideOfsX) * 4.0f + 640.0f;
        mbGuideViewportTrans.y = (temp_v0->y + mbGuideOfsY) * 4.0f + 480.0f;
        mbGuideViewportTrans.z = 511.5f;
        
        sMBGuideCameraSet(&mbGuideViewportTrans);
        temp_v0->winId = HuWinStyledCreate(0x4B, temp_v0->y + 0x5A, 3);
        HuWinMesSpeedSet(temp_v0->winId, 0);
    }
    return temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/48D90", MBGuideKill);

INCLUDE_ASM("asm/nonmatchings/48D90", MBGuidePosSet);

INCLUDE_ASM("asm/nonmatchings/48D90", MBRouletteTickSoundPlay);

INCLUDE_ASM("asm/nonmatchings/48D90", MBRouletteMain);

INCLUDE_ASM("asm/nonmatchings/48D90", MBRouletteResultGet);

INCLUDE_ASM("asm/nonmatchings/48D90", MBRouletteEventGet);

INCLUDE_ASM("asm/nonmatchings/48D90", MBRouletteModeGet);

INCLUDE_ASM("asm/nonmatchings/48D90", MBRouletteInit);

INCLUDE_ASM("asm/nonmatchings/48D90", MBRoulettePointerKill);

INCLUDE_ASM("asm/nonmatchings/48D90", MBRouletteKill);

INCLUDE_ASM("asm/nonmatchings/48D90", MBRouletteSpritesCreate);

INCLUDE_ASM("asm/nonmatchings/48D90", sMBRoulettePointerCreate);

INCLUDE_ASM("asm/nonmatchings/48D90", MBRouletteCreate);

INCLUDE_ASM("asm/nonmatchings/48D90", MBRouletteStart);

void LoadBackgroundData(Addr arg0) {
    s32 temp_s0;
    s32* temp_v0;
    s32* temp_v0_2;

    mbBackRomAddr = arg0;
    temp_v0 = MallocTemp(0x10);
    dmaRead((u8*) arg0, temp_v0, 0x10);
    mbBackFileNum = *temp_v0;
    FreeTemp(temp_v0);
    temp_s0 = mbBackFileNum * 4;
    temp_v0_2 = MallocTemp(temp_s0);
    mbBackFileOfsTbl = temp_v0_2;
    dmaRead((u8*)arg0 + 4, temp_v0_2, temp_s0);
    mbBackHvqWork = MallocTemp(sizeof(Unk800D673C));
}

INCLUDE_ASM("asm/nonmatchings/48D90", MBBackClose);

void LoadBackgroundIndex(s32 arg0) {
    unkStruct17* temp_v0;
    s32 temp_s0;

    mbBackNo = arg0;
    mbBackFileAddr = (u8*)((u8*)mbBackRomAddr + mbBackFileOfsTbl[arg0]);
    temp_v0 = MallocTemp(sizeof(unkStruct17));
    dmaRead(&mbBackFileAddr[0], temp_v0, 0x10);
    arg0 = temp_v0->unk_00;
    FreeTemp(temp_v0);
    temp_s0 = arg0 * 4;
    mbBackTileOfsTbl = MallocTemp(temp_s0);
    dmaRead(&mbBackFileAddr[4], mbBackTileOfsTbl, temp_s0);
    mbBackModelWork = MallocTemp(sizeof(unkStruct19));
    dmaRead(&mbBackFileAddr[*mbBackTileOfsTbl], mbBackModelWork, 0x3C);
    mbBackModelWork->unk_18 = (f32) (mbBackModelWork->unk_18 * 5.0f);
    mbBackModelWork->unk_1C = (f32) (mbBackModelWork->unk_1C * 5.0f);
    mbBackModelWork->unk_20 = (f32) (mbBackModelWork->unk_20 * 5.0f);
    mbBackModelWork->unk_24 = (f32) (mbBackModelWork->unk_24 * 5.0f);
    mbBackModelWork->unk_28 = (f32) (mbBackModelWork->unk_28 * 5.0f);
    mbBackModelWork->unk_2C = (f32) (mbBackModelWork->unk_2C * 5.0f);
    mbBackTileY = 0;
    mbBackTileX = 0;
    mbBackImageHalfW = (mbBackModelWork->unk0 * mbBackModelWork->unk8) / 2;
    mbBackImageHalfH = (mbBackModelWork->unk4 * mbBackModelWork->unkC) / 2;
    mbBackDirtyF = 1;
    Hu3DLayerHookSet(0, &sMBBackDraw);
    MBBackDecodeStart();
    MBBackDecodeFast();
    sMBBackScaleInit();
    MBCameraScrollDivSet(1.0f);
    MBBackTPLvlSet(0xFF);
    MBCameraSpeedSet(-1.0f);
}

INCLUDE_ASM("asm/nonmatchings/48D90", MBBackKill);

INCLUDE_ASM("asm/nonmatchings/48D90", sMBBackTilePosSet);

u16 MBBackPosClamp(Vec2f* arg0, f32 arg1) {
    u16 ret = 0;

    if (arg0->x <= ((-mbBackImageHalfW + 160.0f) / arg1) + 160.0f) {
        arg0->x =  ((-mbBackImageHalfW + 160.0f) / arg1) + 160.0f;
        ret |= 1;
    }

    if (arg0->x >= ((mbBackImageHalfW - 160.0f) / arg1) + 160.0f) {
        arg0->x =  ((mbBackImageHalfW - 160.0f) / arg1) + 160.0f;
        ret |= 2;
    }

    if (arg0->y <= ((-mbBackImageHalfH + 120.0f) / arg1) + 120.0f) {
        arg0->y =  ((-mbBackImageHalfH + 120.0f) / arg1) + 120.0f;
        ret |= 4;
    }

    if (arg0->y >= ((mbBackImageHalfH - 120.0f) / arg1) + 120.0f) {
        arg0->y =  ((mbBackImageHalfH - 120.0f) / arg1) + 120.0f;
        ret |= 8;
    }

    return ret;
}

void MBBackDispSet(u16 arg0) {
    s16 var_v0;

    if (arg0) {
        var_v0 = (u16) mbBackDirtyF | 1;
    } else {
        var_v0 = (u16) mbBackDirtyF & 0xFFFE;
    }
    mbBackDirtyF = var_v0;
}

void sMBBackDmaThread(void) {
    unk20* sp10;

    while (TRUE) {
        osRecvMesg(&mbBackDmaQueue, (OSMesg) &sp10, 1);
        if (sp10 == NULL) break;
        dmaRead(sp10->bytes, sp10->archive, sp10->dirTblSize);
        osSendMesg(&mbBackDecodeQueue, sp10, 0);
    }
    osSendMesg(&mbBackSyncQueue, (OSMesg) 1, 0);
    osDestroyThread(NULL);
}

void sMBBackDecodeThread(void) {
    unk20* sp10;

    hvqMpsInit1();
    while (TRUE) {
        osRecvMesg(&mbBackDecodeQueue, (OSMesg) &sp10, 1);
        if (sp10 == NULL) break;
        hvqMpsDecode1(sp10->archive, sp10->data, 0x40, mbBackHvqWork);
        osSendMesg(&mbBackDoneQueue, sp10, 0);
    }
    osSendMesg(&mbBackSyncQueue, (OSMesg )2, 0);
    osDestroyThread(0);
}

void sMBBackThreadCreate(void) {
    osCreateMesgQueue(&mbBackDmaQueue, &mbBackDmaMesg, 0x28);
    osCreateMesgQueue(&mbBackDecodeQueue, &mbBackDecodeMesg, 0x28);
    osCreateMesgQueue(&mbBackDoneQueue, &mbBackDoneMesg, 0x28);
    osCreateMesgQueue(&mbBackSyncQueue, &mbBackSyncMesg, 2);
    mbBackThreadPri = 1;
    osCreateThread(&mbBackDecodeThread, 0x64, (void*)&sMBBackDecodeThread, 0, &mbBackDecodeQueue, 1);
    osStartThread(&mbBackDecodeThread);
    osCreateThread(&mbBackDmaThread, 0x65, (void*)&sMBBackDmaThread, 0, &mbBackDecodeThread, 4);
    osStartThread(&mbBackDmaThread);
}

void MBBackDecodeFast(void) {
    mbBackThreadPri = 3;
}

void MBBackThreadPriSet(void) {
    mbBackThreadPri = 1;
}

void sMBBackDecodePriUpdate(void) {
    if (osGetThreadPri(&mbBackDecodeThread) != mbBackThreadPri) {
        osSetThreadPri(&mbBackDecodeThread, mbBackThreadPri);
    }
}

void sMBBackTileDataFree(void) {
    unk20* mesg;
    while (osRecvMesg(&mbBackDoneQueue, (OSMesg) &mesg, 0) == 0) {
        if (mesg) {
            FreeTemp(mesg->archive);
            mesg->archive = NULL;
        }
    }
}

void sMBBackThreadKill(void) {
    HuArchive* pArchive;
    s32 i;
    unk20* unkFile;

    osJamMesg(&mbBackDmaQueue, 0, 0);
    osJamMesg(&mbBackDecodeQueue, 0, 0);
    MBBackDecodeFast();
    sMBBackDecodePriUpdate();
    osRecvMesg(&mbBackSyncQueue, 0, 1);
    osRecvMesg(&mbBackSyncQueue, 0, 1);
    for (i = 0; i < 40; i++) {
        unkFile = &mbBackTiles[i];
        pArchive = unkFile->archive;
        if (pArchive != NULL) {
            FreeTemp(pArchive);
            unkFile->archive = NULL;
        }
    }
}

void sMBBackTileInit(void) {
    unk20* var_s0;
    s32 i;

    var_s0 = mbBackTiles;
    for(i = 0; i < 40; i++) {
        var_s0->unk0 = 0;
        var_s0->unk2 = -1;
        var_s0->data = HuMemAlloc(0x1800);
        var_s0->archive = NULL;
        var_s0++;
    }
    bzero(&mbBackTileGrid, sizeof(Object));
}

void sMBBackTileUseReset(void) {
    unk20* var_v1;
    s32 i;

    var_v1 = mbBackTiles;
    for(i = 0; i < 40; i++) {
        if ((var_v1->archive == NULL) &&
             ((u16) var_v1->unk0 == 0)) {
            var_v1->unk2 = -1;
        }
        var_v1->unk0 = 0;
        var_v1++;
    }
}

void HuMemFree(void*);

void sMBBackTileClose(void) {
    unk20* unkFile;
    void* pData;
    s32 i;

    unkFile = mbBackTiles;
    for (i = 0; i < 40; i++) {
        unkFile->unk0 = 0;
        unkFile->unk2 = -1;
        pData = unkFile->data;
        if (pData != NULL) {
            HuMemFree(pData);
            unkFile->data = NULL;
        }
        unkFile++;
    }
}

void MBBackDecodeStart(void) {
    sMBBackTileInit();
    sMBBackThreadCreate();
    mbBackDirtyF |= 4;
}

void MBBackDecodeStop(void) {
    sMBBackThreadKill();
    sMBBackTileClose();
    mbBackDirtyF &= 0xFFFB;
}

u16 sMBBackTileNoGet(s32 arg0, s32 arg1) {
    return (mbBackModelWork->unkC - arg1 - 1) * mbBackModelWork->unk8 + arg0 + 1;
}

/* Get size of table */
u32 sMBBackTileSizeGet(u16 arg0) {
    return mbBackTileOfsTbl[arg0 + 1] - mbBackTileOfsTbl[arg0];
}

/* Get file bytes */
u8* sMBBackTileRomGet(u16 arg0) {
    return mbBackFileAddr + mbBackTileOfsTbl[arg0];
}

/* Find or create file object */
unk20* sMBBackTileGet(u16 arg0) {
    unk20* var_s1;
    unk20* var_v1;
    s32 i;

    var_s1 = NULL;
    for (var_v1 = mbBackTiles, i = 0; i < 40; var_v1++, i++) {
        if (var_v1->unk2 == -1) {
            var_s1 = var_v1;
        } else if (var_v1->unk2 == arg0) {
            var_v1->unk0 = 1;
            return var_v1;
        }
    }

    if (var_s1) {
        u32 tblSize;
        var_s1->unk0 = 1;
        var_s1->unk2 = arg0;
        var_s1->bytes = sMBBackTileRomGet(arg0);

        tblSize = sMBBackTileSizeGet(arg0);
        var_s1->dirTblSize = tblSize;
        var_s1->archive = MallocTemp(tblSize);
        osSendMesg(&mbBackDmaQueue, var_s1, 0);
    }
    return var_s1;
}

void sMBBackTileUpdate(void) {
    s32 var_s1;
    u32 var_s2;
    s32 i, j;

    var_s2 = ((mbBackImageHalfH + mbBackTileY) - 0x78) / 48;
    for (i = 0; i < 6; var_s2++, i++) {
        s32 temp = mbBackImageHalfW + mbBackTileX - 0xA0;
        if (temp < 0) {
            temp = mbBackImageHalfW + mbBackTileX - 0x61;
        }
        var_s1 = temp >> 6;
        for (j = 0; j < 6; var_s1++, j++) {
            if (((((u32) var_s1 >> 0x1F) | (var_s2 >> 0x1F)) != 0) ||
                ((var_s1 < mbBackModelWork->unk8) == 0) ||
                ((s32) var_s2 >= mbBackModelWork->unkC)) {
                mbBackTileGrid[j][i] = NULL;
            } else {
                mbBackTileGrid[j][i] = sMBBackTileGet(sMBBackTileNoGet(var_s1, var_s2));
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/48D90", sMBBackTileDraw);

INCLUDE_ASM("asm/nonmatchings/48D90", sMBBackDraw);

void Hu3DCamUpdateMtx(s16);
void omPrcSetStatBit(Process*, s32);
void sMBBackCameraProc(void);

void sMBBackScaleInit(void) {
    f32 temp_f2;
    Process *temp_v0;
    f32 *pFloat = (f32*) mbBackModelWork;

    temp_f2 = (mbBackModelWork->unk4 * mbBackModelWork->unkC) / 240.0f;
    mbCameraScale = temp_f2;
    mbBackCameraPos.x = pFloat[6];
    mbBackCameraPos.y = pFloat[7];
    mbBackCameraPos.z = pFloat[8];
    mbBackCameraAt.x = pFloat[9];
    mbBackCameraAt.y = pFloat[10];
    mbBackCameraAt.z = pFloat[11];
    mbBackCameraUp.x = pFloat[12];
    mbBackCameraUp.y = pFloat[13];
    mbBackCameraUp.z = pFloat[14];
    mbBackViewportScale.x = (temp_f2 * 640.0f);
    mbBackViewportScale.y = (temp_f2 * 480.0f);
    mbBackViewportScale.z = 511.0f;
    mbBackScrollPos.x = 640.0f;
    mbBackScrollPos.y = 480.0f;
    mbBackScreenCenter.x = 159.5f;
    mbBackScreenCenter.y = 119.5f;
    mbCameraScrollDiv = 1.0f;
    temp_v0 = omAddPrcObj(&sMBBackCameraProc, 0x1001, 0, 0);
    mbBackCameraProc = temp_v0;
    omPrcSetStatBit(temp_v0, 0x80);
    Hu3DCamSetPerspective(0, ((f32*)mbBackModelWork)[4], 80.0f, 8000.0f);
    Hu3DCamSetPositionOrientation(0, &mbBackCameraPos, &mbBackCameraAt, &mbBackCameraUp);
    Hu3DCamUpdateMtx(0);
}

void MBBackScaleProcKill(void) {
    if (mbBackCameraProc) {
        EndProcess(mbBackCameraProc);
        mbBackCameraProc = NULL;
    }
}

void MBCameraClose(void) {
    MBBackScaleProcKill();
}

void sMBBackCameraProc(void) {
    Vec3f vec2;
    Vec2hu halfs;
    Vec3f vec;
    f32 temp_f4;
    f32 var_f2, var_f0;

    while (TRUE) {
        f32 temp_f0 = HuVecDistance(&mbBackCameraPos, &mbBackCameraAt);
        if (temp_f0 < 5000.0f) {
            var_f2 = 80.0f;
            var_f0 = 8000.0f;
        } else if (temp_f0 < 15000.0f) {
            var_f2 = 1000.0f;
            var_f0 = 20000.0f;
        } else {
            var_f2 = 3000.0f;
            var_f0 = 28000.0f;
        }
        Hu3DCamSetPerspective(0, ((f32*)mbBackModelWork)[4], var_f2, var_f0);
        Hu3DCamSetPositionOrientation(0, &mbBackCameraPos, &mbBackCameraAt, &mbBackCameraUp);
        Hu3DCamUpdateMtx(0);
        vec.x = ((((mbBackScreenCenter.x - 160.0f) * mbCameraScale * -4.0f) + 640.0f) - mbBackScrollPos.x) / mbCameraScrollDiv;
        vec.y = ((((mbBackScreenCenter.y - 120.0f) * mbCameraScale * -4.0f) + 480.0f) - mbBackScrollPos.y) / mbCameraScrollDiv;
        vec.z = 0;
        temp_f4 = HuVecGetLength3F(&vec) / 4.0f;
        if (temp_f4 <= 1.0f) {
            mbBackDirtyF = (u16) mbBackDirtyF & 0xFFFD;
            mbBackScrollPos.x = ((mbBackScreenCenter.x - 160.0f) * mbCameraScale * -4.0f) + 640.0f;
            mbBackScrollPos.y = ((mbBackScreenCenter.y - 120.0f) * mbCameraScale * -4.0f) + 480.0f;
        } else {
            mbBackDirtyF = (u16) mbBackDirtyF | 2;
            if ((mbCameraSpeed >= 0.0f) && (mbCameraSpeed < temp_f4)) {
                MBVecNormalize((Vec3f* ) &vec);
                HuVecMulScalar((Vec3f* ) &vec, mbCameraSpeed * 4.0f, (Vec3f* ) &vec);
            }
            mbBackScrollPos.x += vec.x;
            mbBackScrollPos.y = mbBackScrollPos.y + vec.y;
        }
        halfs.x = (u16) (s32) (mbBackScrollPos.x / 4.0f);
        halfs.y = (u16) (s32) (mbBackScrollPos.y / 4.0f);
        vec2.x = (f32) (((s32) (mbBackScrollPos.x / 4.0f) << 0x10) >> 0xE);
        vec2.y = (f32) (((s32) (mbBackScrollPos.y / 4.0f) << 0x10) >> 0xE);
        vec2.z = 511.5f;
        CameraViewportSet(0, &mbBackViewportScale, &vec2);
        sMBBackTilePosSet( -halfs.x + 0xA0, -halfs.y + 0x78);
        HuPrcVSleep();
    }
}

void MBCameraScrollDivSet(f32 arg0) {
    mbCameraScrollDiv = arg0;
}

f32 MBCameraScrollDivGet(void) {
    return mbCameraScrollDiv;
}

u16 MBCameraPos3DSet(Vec3f* coords3D) {
    Convert3DTo2D(0, coords3D, &mbBackScreenCenter);
    return MBBackPosClamp(&mbBackScreenCenter, mbCameraScale);
}

u16 MBCameraPos2DSet(Vec2f* arg0) {
    mbBackScreenCenter.x = (arg0->x / mbCameraScale) + 160.0f;
    mbBackScreenCenter.y = (arg0->y / mbCameraScale) + 120.0f;
    return MBBackPosClamp(&mbBackScreenCenter, mbCameraScale);
}

void MBCameraPos3DGet(Vec2f* arg0) {
    arg0->x = (f32) ((mbBackScreenCenter.x - 160.0f) * mbCameraScale);
    arg0->y = (f32) ((mbBackScreenCenter.y - 120.0f) * mbCameraScale);
}

void MBCameraPos2DGet(Vec2f* arg0) {
    arg0->x = -((mbBackScrollPos.x / 4.0f) - 160.0f);
    arg0->y = -((mbBackScrollPos.y / 4.0f) - 120.0f);
}

void MBCamera3Dto2D(Vec3f* coords3D, Vec2f* offsetCoords2D) {
    Vec2f coords2D;
    Vec2f offset;

    Convert3DTo2D(0, coords3D, &coords2D);
    coords2D.x = ((coords2D.x - 160.0f) * mbCameraScale) + 160.0f;
    coords2D.y = ((coords2D.y - 120.0f) * mbCameraScale) + 120.0f;
    offset.x = (mbBackScrollPos.x / 4.0f) - 160.0f;
    offset.y = (mbBackScrollPos.y / 4.0f) - 120.0f;
    offsetCoords2D->x = coords2D.x + offset.x;
    offsetCoords2D->y = coords2D.y + offset.y;
}

void MBBackTPLvlSet(s32 arg0) {
    mbBackFadeAlpha = arg0;
}

void MBBackInvertSet(s16 flag) {
    if (flag) {
        mbBackDirtyF |= 8;
    } else {
        mbBackDirtyF &= 0xFFF7;
    }
}

void MBCameraSpeedSet(f32 arg0) {
    mbCameraSpeed = arg0;
}

f32 MBCameraSpeedGet(void) {
    return mbCameraSpeed;
}

s32 MBCameraStopCheck(void) {
    return mbBackDirtyF & 2;
}
