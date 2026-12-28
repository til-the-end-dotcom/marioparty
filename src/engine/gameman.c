// The processes that run the game: start, drawing setup, object manager, animation.
// Mario Party 2: gameman.c.

#include "common.h"
#include "engine/process.h"
#include "hu_aud.h"

void Hu3DFrameBufferClear(u32 colorBuffer, u32 depthBuffer);
void Hu3DFrameBufferSwap(void);
void pfClsScr(void);
void omMain(void);
void espMain(void);
void HmfSprExec(s32);
void Hu3DExec(OSMesgQueue *doneQueue, u16 frames);
void MBPlayerComLevelSet(s32 index, u8 b);
void GWMgRecordSet(s16 index, u16 value);
extern s8 GwPadMissingF[];
extern s16 gNumOfControllers;
extern s32 gameMainMesgQ;
s32 HuSndInit(s32 threadPriority, s32 threadId, Addr* heapStart, Addr* heapSize);
Addr*HuSndSettingsGet();
void HuSndMonoSet(s32);
void HuSndMusRomSet(s32 musStart, s32 musEnd, s32 bankStart, s32 bankEnd, s32 waveStart);
void HuSndSeRomSet(u8 (*arg0)[], s32 arg1, s32 arg2, s32 arg3);
void GameFrameDrawProc(void);
void GameObjProc(void);
void GameAnimProc(void);
void Hu3DInit(void *allocFunc, void *freeFunc, u16 vtxBufNum, u16 gfxBufNum, u16 mtxBufNum, u8 frameNum);
s32 HuMemHeapAllocPermSizeGet(void);
s32 MBSaveInitCheck(void);
void HuStrInit(u8 *romAddr);
void pfInit(void);
void WipeInit(void);
extern Addr audio_mbf1_ROM_START;
extern Addr audio_sbf0_ROM_START;
extern Addr audio_sbf1_ROM_START;
extern Addr audio_fxd_ROM_START;
extern Addr audio_fxd_ROM_END;
extern s16 HuAudBankNext;
extern s16 HuAudBank;
extern f32 CZoomM[4];
extern u16 HuGfxBufNum;
extern Process* GameFrameDrawPrc;
extern Process* GameAnimPrc;
extern u8 omVideoModeReq;
extern u16 HuGfxVtxBufNum;
extern Vec3f CenterM[4];
extern u16 HuGfxMtxBufNum;
extern Vec3f CRotM[6];
extern Addr strings_ROM_START;

// Boot process: sets the default cameras, starts the engine systems and the main processes, enters the first overlay and configures sound.
void GameBootProc(void) {
    HuAudSettings* sndConfig;
    s32 saveStat;
    s32 i;
    
    HuPrcVSleep();
    CRot.x = 325.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 2250.0f;
    Center.x = Center.y = Center.z = 0.0f;
    
    for (i = 0; i < 4; i++) {
        CRotM[i].x = 325.0f;
        CRotM[i].y = CRotM[i].z = 0.0f;
        CZoomM[i] = 2250.0f;
        CenterM[i].x = CenterM[i].y = CenterM[i].z = 0.0f;
    }
    
    omVideoModeReq = 3;
    HuGfxVtxBufNum = 0x1000;
    HuGfxBufNum = 0x2004;
    HuGfxMtxBufNum = 0x180;
    WipeInit();
    Hu3DInit(HuMemDirectMalloc, HuMemDirectFree, HuGfxVtxBufNum, HuGfxBufNum, HuGfxMtxBufNum, omVideoModeReq);
    InitCameras(1);
    pfInit();
    HuStrInit(&strings_ROM_START);
    HuMemHeapAllocPermSizeGet();
    GameFrameDrawPrc = HuPrcCreate(GameFrameDrawProc, 0xF000, 0x3000, 0);
    HuPrcCreate(GameObjProc, 0x4000, 0x3000, 0);
    GameAnimPrc = HuPrcCreate(GameAnimProc, 0x1000, 0x3000, 0);
    GameWorkInit();
    saveStat = MBSaveInitCheck();
    sndConfig = HuSndSettingsGet();
    
    if (saveStat == 1) {
        omOvlCallEx(0x68, 0, 0x81);
    } else {
        omOvlCallEx(0x67, 0, 0x81);
    }
    
    HuSndSeRomSet(&audio_sbf1_ROM_START, 0, 0, 0);
    HuSndMusRomSet(&audio_mbf1_ROM_START, &audio_sbf0_ROM_START, 0, 0, 0);
    HuAudBank = 1;
    HuAudBankNext = 1;
    sndConfig->fxdStart = &audio_fxd_ROM_START;
    sndConfig->unk_28 = &audio_fxd_ROM_END;
    sndConfig->fxType = 0x14;
    HuSndInit(0x6E, 0, (void*)0x802E0000, 0x80000);
    
    if (_CheckFlag(FLAG_STEREO) != 0) {
        HuSndMonoSet(0);
    } else {
        HuSndMonoSet(1);
    }

    HuPrcKill(HuPrcCurrentGet());
    
    while (1) {
        HuPrcVSleep();
    }
    
}

// Process run every frame for drawing setup and the debug font.
void GameFrameDrawProc(void) {
    while (1) {
        HuPrcVSleep();
        Hu3DFrameBufferSwap();
        HmfSprBufferSet();
        Hu3DFrameBufferClear(0x02000000, 0x3D0800);
        pfClsScr();        
    }
}

// Process that runs the object manager every frame.
void GameObjProc(void) {
    while (1) {
        HuPrcVSleep();
        omMain();       
    }
}

// Process that updates the sprites and draws the models every frame.
void GameAnimProc(void) {
    while (1) {
        HuPrcVSleep();
        espMain();
        HmfSprExec(2);
        Hu3DExec(&gameMainMesgQ, 2);        
    }
}

// Sets the default players and the records of the minigames. Players without a controller are played by the game.
void GameWorkInit(void) {
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (i < gNumOfControllers) {
            GwPadMissingF[i] = 0;
            GwPlayer[i].flags = GwPlayer[i].flags & ~1;
        } else {
            GwPadMissingF[i] = 1;
            GwPlayer[i].flags = GwPlayer[i].flags | 1;
        }
        
        GwPlayer[i].port = i;
        GwPlayer[i].coins = 10;
        GwPlayer[i].coins_mg = 0;
        GwPlayer[i].group = i;
        MBPlayerComLevelSet(i, 1);
        GwPlayer[i].stars = 0;
    }
    
    GWMgRecordSet(0, 0x4650);
    GWMgRecordSet(1, 0xE10);
    GWMgRecordSet(2, 0xE10);
    GWMgRecordSet(3, 0x4650);
    GWMgRecordSet(5, 0xE10);
    GWMgRecordSet(6, 0xE10);
    GWMgRecordSet(7, 0xE10);
}
