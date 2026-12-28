// Whack-a-Plant: the camera and small helper functions.

#include "WhackAPlant.h"

// Unused in the game.
void whackAPlant_CameraInit(f32 fov, f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    omCameraInit(1);
    omCameraViewAdd();
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
    gCameraList->fov = fov;
}

// The first model gets its position from the object.
void whackAPlant_ModelPosSet(omObjData* obj, s16 no, f32 x, f32 y, f32 z) {
    if (no == 0) {
        omSetTra(obj, x, y, z);
        return;
    }
    Hu3DModelPosSet(obj->model[no], x, y, z);
}

void whackAPlant_ModelRotSet(omObjData* obj, s16 no, f32 x, f32 y, f32 z) {
    if (no == 0) {
        omSetRot(obj, x, y, z);
        return;
    }
    Hu3DModelRotSet(obj->model[no], x, y, z);
}

// dist and radius are squares here.
u16 whackAPlant_CircleHitCheck(f32 x1, f32 z1, f32 r1, f32 x2, f32 z2, f32 r2) {
    f32 radius;
    f32 dist;
    f32 dz;

    dist = x1 - x2;
    dist = dist * dist;
    
    dz = z1 - z2;
    dist = (dz * dz) + dist;
    
    radius = r1 + r2;
    radius = radius * radius;
    
    if (dist <= radius) {
        return 1;
    } else {
        return 0;
    }
}

// Angle from the first point to the second, 1000 when they are closer than 15.
f32 whackAPlant_AngleGet(f32 x1, f32 z1, f32 x2, f32 z2) {
    f32 dx = x2 - x1;
    
    if (kmc_sqrtf(SQ(dx) + ((z2 - z1) * (z2 - z1))) < 15.0f) {
        return 1000.0f;
    } else {
        return atan2df(dx, z2 - z1);
    }
}

void whackAPlant_OvlReturn(s32 unused) {
    omOvlReturnEx(1);
}

// Gives the camera values to the 3D system.
void whackAPlant_CameraMain(void) {
    omOutViewDataSingle[1] = 0;
    omOutViewDataSingle[2] = 900.0f;
    omOutViewDataSingle[0] = 0;
    gCameraList->fov = 45.0f;
    omOutViewDataSingle[3] = 45.0f;
    omOutViewDataSingle[4] = 20000.0f;
    omOutViewDataSingle[5] = 10000.0f;
    Hu3DCamSetPositionOrientation(0, &whackAPlant_CameraPos, (Vec3f*) &whackAPlant_StartState[2], &whackAPlant_CameraUp);
    Hu3DCamUpdateMtx(0);
}
