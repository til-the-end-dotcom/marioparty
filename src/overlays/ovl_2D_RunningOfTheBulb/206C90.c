#include "RunningOfTheBulb.h"

void func_800FE090_RunningOfTheBulb(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7) {
    omCameraInit(1);
    CZoom = arg1;
    CRot.x = arg2;
    CRot.y = arg3;
    CRot.z = arg4;
    Center.x = arg5;
    Center.y = arg6;
    Center.z = arg7;
    gCameraList->fov = arg0;
}

void func_800FE140_RunningOfTheBulb(void) {
    s32 i;
    for (i = 0; i < gNumOfControllers; i++) {}
}

void func_800FE178_RunningOfTheBulb(s32 arg0) {
    omOvlReturnEx(1);
}

void func_800FE194_RunningOfTheBulb(void) {
    omOutViewDataSingle.unk4 = 0;
    omOutViewDataSingle.unk8 = 900.0f;
    omOutViewDataSingle.unk0 = 0;
    gCameraList->fov = 20.0f;
    omOutViewDataSingle.unkC = 20.0f;
    omOutViewDataSingle.unk10 = 20000.0f;
    omOutViewDataSingle.unk14 = 10000.0f;
    Hu3DCamSetPositionOrientation(0, &D_800FE484_RunningOfTheBulb, &D_800FE468_RunningOfTheBulb, &D_800FE4B8_RunningOfTheBulb);
    Hu3DCamUpdateMtx(0);
}
