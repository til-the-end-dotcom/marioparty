#include "WhackAPlant.h"

void func_800FB250_WhackAPlant(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7) {
    omCameraInit(1);
    omCameraViewAdd();
    CZoom = arg1;
    CRot.x = arg2;
    CRot.y = arg3;
    CRot.z = arg4;
    Center.x = arg5;
    Center.y = arg6;
    Center.z = arg7;
    gCameraList->fov = arg0;
}

void func_800FB308_WhackAPlant(omObjData* arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4) {
    if (arg1 == 0) {
        omSetTra(arg0, arg2, arg3, arg4);
        return;
    }
    Hu3DModelPosSet(arg0->model[arg1], arg2, arg3, arg4);
}

void func_800FB378_WhackAPlant(omObjData* arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4) {
    if (arg1 == 0) {
        omSetRot(arg0, arg2, arg3, arg4);
        return;
    }
    Hu3DModelRotSet(arg0->model[arg1], arg2, arg3, arg4);
}

s32 func_800FB3E8_WhackAPlant(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f14;

    temp_f12 = arg0 - arg3;
    temp_f12 = temp_f12 * temp_f12;
    
    temp_f14 = arg1 - arg4;
    temp_f12 = (temp_f14 * temp_f14) + temp_f12;
    
    temp_f0 = arg2 + arg5;
    temp_f0 = temp_f0 * temp_f0;
    
    if (temp_f12 <= temp_f0) {
        return 1;
    } else {
        return 0;
    }
}

f32 func_800FB43C_WhackAPlant(f32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 temp_f22 = arg2 - arg0;
    
    if (kmc_sqrtf(SQ(temp_f22) + ((arg3 - arg1) * (arg3 - arg1))) < 15.0f) {
        return 1000.0f;
    } else {
        return atan2df(temp_f22, arg3 - arg1);
    }
}

void func_800FB4C0_WhackAPlant(s32 arg0) {
    omOvlReturnEx(1);
}

void func_800FB4DC_WhackAPlant(void) {
    omOutViewDataSingle[1] = 0;
    omOutViewDataSingle[2] = 900.0f;
    omOutViewDataSingle[0] = 0;
    gCameraList->fov = 45.0f;
    omOutViewDataSingle[3] = 45.0f;
    omOutViewDataSingle[4] = 20000.0f;
    omOutViewDataSingle[5] = 10000.0f;
    Hu3DCamSetPositionOrientation(0, &D_800FB724_WhackAPlant, (Vec3f*) &D_800FB710_WhackAPlant[2], &D_800FB734_WhackAPlant);
    Hu3DCamUpdateMtx(0);
}
