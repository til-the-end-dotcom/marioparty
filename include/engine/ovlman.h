#include "common.h"

// NUPiOverlaySegment
typedef struct OverlayInfo {
    u8 *rom_start;
    u8 *rom_end;
    u8 *ram_start;
    u8 *code_start;
    u8 *code_end;
    u8 *data_start;
    u8 *data_end;
    u8 *bss_start;
    u8 *bss_end;
} OverlayInfo; // sizeof 0x24

extern u8 PadNumAllocCnt;
extern OverlayInfo overlay_table[];
extern Vec4f HuScissorTbl[];
extern Vec3f HuViewportScaleTbl[];
extern Vec3f HuViewportTransTbl[];
extern HuCamera *gCameraList;
extern s32 omOutViewData;
extern s16 gNumOfControllers;
extern u32 rnd_seed;
extern u8 omCameraNum;
extern u8 omCameraViewNum;
extern s32 omOutViewDataSingle;
s32 LoadFormBinary(void*, u32);
void Hu3DCamModelHookSet(s32, void*, s32*);
void Hu3DGridDrawView(void);
s32 HuRomDmaCodeRead(void * src, void * dest, s32 size);