#include "common.h"
#include "engine/process.h"

typedef struct file_1ACF0_struct {
/* 0x00 */ Addr* unk_00;
/* 0x04 */ Addr* unk_04;
/* 0x08 */ char unk_08[0x14];
/* 0x1C */ s32 unk_1C;
/* 0x20 */ s32 unk_20;
/* 0x24 */ Addr* unk_24;
/* 0x28 */ Addr* unk_28;
/* 0x2C */ char unk_2C[0x14];
/* 0x40 */ s32 unk_40;
/* 0x44 */ s32 unk_44;
/* 0x48 */ s32 unk_48;
/* 0x4C */ s32 unk_4C;
/* 0x50 */ s32 unk_50;
/* 0x54 */ s32 unk_54;
} file_1ACF0_struct;


void HmfSprBufferSet(void);
void Hu3DFrameBufferClear(s32, s32);
void Hu3DFrameBufferSwap(void);
void pfClsScr(void);
void omMain(void);
void espMain(void);
void HmfSprExec(s32);
void Hu3DExec(void*, s32);
void MBPlayerComLevelSet(s32, s32);
void GWMgRecordSet(s32, s32);
extern s8 GwPadMissingF[];
extern s16 gNumOfControllers;
extern s32 gameMainMesgQ;
s32 _CheckFlag(s32);
void HuSndInit(s32, s32, void*, s32);
void* HuSndSettingsGet(void);
void HuSndMonoSet(s32);
void HuSndMusRomSet(Addr*, Addr*, s32, s32, s32);
void HuSndSeRomSet(Addr*, s32, s32, s32);
void GameFrameDrawProc(void);
void GameObjProc(void);
void GameAnimProc(void);
void Hu3DInit(void* (*)(s32), void (*)(void*), u16, u16, s32, s32);
void HuMemHeapAllocPermSizeGet(void);
s32 MBSaveInitCheck(void);
void HuStrInit(Addr*);
void pfInit(void);
void WipeInit(void);
extern Addr D_1778BC0;
extern Addr D_1832AE0;
extern Addr D_1BB8460;
extern Addr D_1CECC60;
extern Addr D_1CED490;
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
extern Addr D_FCB860;

void GameBootProc(void) {
    file_1ACF0_struct* temp_s1;
    s32 temp_s0;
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
    HuStrInit(&D_FCB860);
    HuMemHeapAllocPermSizeGet();
    GameFrameDrawPrc = HuPrcCreate(GameFrameDrawProc, 0xF000, 0x3000, 0);
    HuPrcCreate(GameObjProc, 0x4000, 0x3000, 0);
    GameAnimPrc = HuPrcCreate(GameAnimProc, 0x1000, 0x3000, 0);
    GameWorkInit();
    temp_s0 = MBSaveInitCheck();
    temp_s1 = HuSndSettingsGet();
    
    if (temp_s0 == 1) {
        omOvlCallEx(0x68, 0, 0x81);
    } else {
        omOvlCallEx(0x67, 0, 0x81);
    }
    
    HuSndSeRomSet(&D_1BB8460, 0, 0, 0);
    HuSndMusRomSet(&D_1778BC0, &D_1832AE0, 0, 0, 0);
    HuAudBank = 1;
    HuAudBankNext = 1;
    temp_s1->unk_24 = &D_1CECC60;
    temp_s1->unk_28 = &D_1CED490;
    temp_s1->unk_40 = 0x14;
    HuSndInit(0x6E, 0, (void*)0x802E0000, 0x80000);
    
    if (_CheckFlag(0x10) != 0) {
        HuSndMonoSet(0);
    } else {
        HuSndMonoSet(1);
    }

    HuPrcKill(HuPrcCurrentGet());
    
    while (1) {
        HuPrcVSleep();
    }
    
}

void GameFrameDrawProc(void) {
    while (1) {
        HuPrcVSleep();
        Hu3DFrameBufferSwap();
        HmfSprBufferSet();
        Hu3DFrameBufferClear(0x02000000, 0x3D0800);
        pfClsScr();        
    }
}

void GameObjProc(void) {
    while (1) {
        HuPrcVSleep();
        omMain();       
    }
}

void GameAnimProc(void) {
    while (1) {
        HuPrcVSleep();
        espMain();
        HmfSprExec(2);
        Hu3DExec(&gameMainMesgQ, 2);        
    }
}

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
