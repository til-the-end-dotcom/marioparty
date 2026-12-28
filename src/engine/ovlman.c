#include "common.h"
#include "engine/ovlman.h"

/* TODO: set .data here. */
// u8 PadNumAllocCnt;
// OverlayInfo overlay_table[];
// Vec4f HuScissorTbl[];
// Vec3f HuViewportScaleTbl[];
// Vec3f HuViewportTransTbl[];
// HuCamera *gCameraList;

/* TODO: set .bss here. */
// s32 omOutViewData;
// s16 gNumOfControllers;


// Likey different return types for the first 3 functions?
u16 ModelRead(s32 arg0, s32 arg1) {
    return LoadFormBinary(DataRead(arg0), arg1);
}

u16 ModelRead2(s32 arg0, s32 arg1) {
    return LoadFormBinary(DataRead(arg0), arg1);
}

u16 LoadFormFile(s32 arg0, s32 arg1) {
    return LoadFormBinary(DataRead(arg0), arg1);
}

s16 MotionModelRead(s32 arg0) {
    return LoadFormBinary(DataRead(arg0), 0x1D);
}

u8 rand8(void) {
    rnd_seed = rnd_seed * 0x41C64E6D + 0x3039;
    return (rnd_seed + 1) >> 16;
}

// copies in an overlay and clears bss region.
void OvlLoad(s32 overlayIndex) {
    u8 *rom_start;
    u8 *rom_end;
    u8 *bss_start;
    u8 *bss_end;
    u8* curBssAddr;

    rom_start = overlay_table[overlayIndex].rom_start;
    rom_end = overlay_table[overlayIndex].rom_end;
    bss_start = overlay_table[overlayIndex].bss_start;
    bss_end = overlay_table[overlayIndex].bss_end;

    HuRomDmaCodeRead(rom_start, overlay_table[overlayIndex].ram_start, rom_end - rom_start);

    curBssAddr = bss_start;
    while (bss_start < bss_end) {
        *curBssAddr++ = 0;
        bss_start++;
    }

    PadNumAllocCnt = 0;
}

void ScissorSet(u8 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    s8 i;

    i = arg0;
    HuScissorTbl[arg0].x = arg1;
    HuScissorTbl[arg0].y = arg2;
    HuScissorTbl[arg0].z = arg3;
    HuScissorTbl[arg0].w = arg4;
    CameraScissorSet(i & 0xff, &HuScissorTbl[arg0]);
}

void ViewportSet(u8 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    s8 i;

    i = arg0;
    HuViewportScaleTbl[arg0].x = arg1;
    HuViewportScaleTbl[arg0].y = arg2;
    HuViewportScaleTbl[arg0].z = arg3;
    HuViewportTransTbl[arg0].x = arg4;
    HuViewportTransTbl[arg0].y = arg5;
    HuViewportTransTbl[arg0].z = arg6;
    CameraViewportSet(i & 0xff, &HuViewportScaleTbl[arg0], &HuViewportTransTbl[arg0]);
}

void MotionRead(omObjData* arg0, u16 arg1, s32 arg2) {
    s16 temp_v0;

    temp_v0 = MotionModelRead(arg2);
    if (temp_v0 >= 0) {
        arg0->motion[arg1] = temp_v0;
    }
}

s8 func_8000B4B4(void) {
    s8 ret;
    if (gNumOfControllers > PadNumAllocCnt) {
        ret = PadNumAllocCnt++;
    } else {
        ret = -1;
    }
    return ret;
}

u16 ReadImgPackand(s32 arg0, s32 arg1, s32 arg2) {
    u16 temp_s0;
    void* temp_v0;

    temp_v0 = DataRead(arg0);
    temp_s0 = HmfSprModelCreate(temp_v0, arg1, arg2 );
    HuMemDirectFree(temp_v0);
    return temp_s0;
}

s16 HmfAnimRead(HmfData* arg0, s32 arg1, char* arg2) {
    return HmfAnimCreate(arg0, DataRead(arg1), 0, arg2);
}

void omCameraInit(s32 arg0) {
    omCameraNum = (u8) arg0;
    InitCameras((s32) omCameraNum);
    gCameraList->fov = 45.0f;
    omCameraViewNum = 0;
}

s16 omCameraViewAdd(void) {
    s16 temp_s0;

    temp_s0 = omCameraViewNum;
    Hu3DCamModelHookSet(omCameraViewNum, &Hu3DGridDrawView, &omOutViewDataSingle);
    omCameraViewNum += 1;
    return temp_s0;
}

void omCameraInitMulti(u8 arg0) {
    s32 i;

    omCameraNum = arg0;
    InitCameras(omCameraNum);
    for (i = 0; i < omCameraNum; i++) {
        gCameraList[i].fov = 45.0f;
    }
    omCameraViewNum = 0;
}

u8 omCameraViewAddMulti(s32 arg0) {
    s32 var_a0;
    s32 i;

    for (i = 0; i < arg0; i++) {
        var_a0 = i << 0x10;
        Hu3DCamModelHookSet(var_a0 >> 0x10, &Hu3DGridDrawView, (i * 0x6) + &omOutViewData);
        omCameraViewNum += 1;
    }

    return omCameraViewNum;
}
