// Running of the Bulb: the camera.

#include "RunningOfTheBulb.h"

// Sets up the camera.
void runningOfTheBulb_CameraInit(f32 fov, f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    omCameraInit(1);
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
    gCameraList->fov = fov;
}

// Does nothing.
void runningOfTheBulb_Dummy2(void) {
    s32 i;
    for (i = 0; i < gNumOfControllers; i++) {}
}

void runningOfTheBulb_OvlExit(s32 arg0) {
    omOvlReturnEx(1);
}

// Unused in the game.
void runningOfTheBulb_CameraView(void) {
    omOutViewDataSingle.unk4 = 0;
    omOutViewDataSingle.unk8 = 900.0f;
    omOutViewDataSingle.unk0 = 0;
    gCameraList->fov = 20.0f;
    omOutViewDataSingle.fov = 20.0f;
    omOutViewDataSingle.far = 20000.0f;
    omOutViewDataSingle.near = 10000.0f;
    Hu3DCamSetPositionOrientation(0, &runningOfTheBulb_CameraPos, &runningOfTheBulb_CameraRot, &runningOfTheBulb_CameraAt);
    Hu3DCamUpdateMtx(0);
}
