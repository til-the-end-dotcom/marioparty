// Cameras: position, view, viewport, and the way between the world and the screen. Mario Party 2: 20C70.c.

#include "common.h"

void HuMtxIdentL(void *m);

HuCamera *gCameraList = NULL;

Vec3f cameraViewportScaleDef[] = {
    { 640.0f, 480.0f, 511.0f },
    { 320.0f, 240.0f, 511.0f },
    { 320.0f, 240.0f, 511.0f },
    { 320.0f, 240.0f, 511.0f },
    { 320.0f, 240.0f, 511.0f }
};

Vec3f cameraViewportTransDef[] = {
    { 640.0f, 480.0f, 511.0f },
    { 320.0f, 240.0f, 511.0f },
    { 960.0f, 240.0f, 511.0f },
    { 320.0f, 720.0f, 511.0f },
    { 960.0f, 720.0f, 511.0f }
};

Vec4f cameraScissorDef[] = {
    { 0.0f, 0.0f, 320.0f, 240.0f },
    { 0.0f, 0.0f, 160.0f, 120.0f },
    { 160.0f, 0.0f, 320.0f, 120.0f },
    { 0.0f, 120.0f, 160.0f, 240.0f },
    { 160.0f, 120.0f, 320.0f, 240.0f }
};

// Mario Party 2: Hu3DCamInit
void InitCameras(s16 count) {
    s16 j;
    s16 i;

    Hu3DCamNum = count;
    Hu3DCamBufNo = 0;
    if (gCameraList != NULL) {
        HuMemFree(gCameraList);
    }
    gCameraList = HuMemAlloc(0x1DD0);
    for (i = 0; i < 6; i++) {
        gCameraList[i].fov = 45.0f;
        gCameraList[i].near = 80.0f;
        gCameraList[i].far = 8000.0f;
        gCameraList[i].unk4E = 0;
        CameraViewportSet(i, cameraViewportScaleDef, cameraViewportTransDef);
        CameraScissorSet(i, cameraScissorDef);
        gCameraList[i].modelHook = 0;
        gCameraList[i].preDrawHook = 0;
        gCameraList[i].postDrawHook = 0;
        for (j = 0; j < Hu3DBufNum; j++) {
            HuMtxIdentL(&gCameraList[i].mtxs[0].projMtx + j * 2);
            HuMtxIdentL(&gCameraList[i].mtxs[0].projMtx + j * 2 + 1);
        }
    }
    Hu3DCameraCur = gCameraList;
    Hu3DCamMtxP = &gCameraList->mtxs[0].projMtx;
}

// Use the matrix set of the current frame buffer.
void Hu3DCamBufSync() {
    Hu3DCamBufNo = Hu3DBufNo;
}

// Set a camera's position, target and up vector.
void Hu3DCamSetPositionOrientation(s16 index, Vec3f* pos, Vec3f* at, Vec3f* up) {
    HuCamera* camera;

    camera = &gCameraList[index];
    camera->pos = *pos;
    camera->at = *at;
    camera->up = *up;
}

// Set a camera's field of view and near and far planes.
void Hu3DCamSetPerspective(s16 index, f32 fov, f32 near, f32 far) {
    HuCamera* camera;

    camera = &gCameraList[index];
    camera->fov = fov;
    camera->near = near;
    camera->far = far;
    camera->perspNorm = 1;
}

// Set a camera's scissor box.
void CameraScissorSet(s16 index, Vec4f* rect) {
    HuCamera* camera;

    camera = &gCameraList[index];
    camera->scissor.x = rect->x;
    camera->scissor.y = rect->y;
    camera->scissor.z = rect->z;
    camera->scissor.w = rect->w;
}

// Set a camera's viewport scale and position.
void CameraViewportSet(s16 index, Vec3f* scale, Vec3f* pos) {
    HuCamera* camera;

    camera = &gCameraList[index];
    camera->screenScale = *scale;
    camera->screenPos = *pos;
}

// Rebuild a camera's projection and view matrices.
void Hu3DCamUpdateMtx(s16 index) {
    HuCamera* camera;
    Mtx* mtxs;

    camera = &gCameraList[index];
    mtxs = &camera->mtxs[0].projMtx + (Hu3DCamBufNo << 1);
    guPerspective(mtxs, &camera->perspNorm, camera->fov, (4.0f / 3.0f), camera->near, camera->far, 1.0f);
    guLookAt(mtxs + 0x1, camera->pos.x, camera->pos.y, camera->pos.z, camera->at.x, camera->at.y, camera->at.z, camera->up.x, camera->up.y, camera->up.z);
}

// Load a camera's viewport and matrices into the display list.
void Hu3DCamDisplayListSet(s16 index, Gfx** gfx) {
    HuCamera* camera;
    HuCamera* bufCamera;
    Mtx* mtxs;

    camera = &gCameraList[index];
    mtxs = &camera->mtxs[0].projMtx + (Hu3DCamBufNo * 2);
    bufCamera = (void*) camera + (Hu3DCamBufNo * 16);
    bufCamera->viewports[0].vp.vscale[0] = camera->screenScale.x;
    bufCamera->viewports[0].vp.vscale[1] = camera->screenScale.y;
    bufCamera->viewports[0].vp.vscale[2] = camera->screenScale.z;
    bufCamera->viewports[0].vp.vtrans[0] = camera->screenPos.x;
    bufCamera->viewports[0].vp.vtrans[1] = camera->screenPos.y;
    bufCamera->viewports[0].vp.vtrans[2] = camera->screenPos.z;

    gSPViewport((*gfx)++, &camera->viewports[0].vp.vscale[0] + (Hu3DCamBufNo * 8));
    gSPPerspNormalize((*gfx)++, camera->perspNorm);
    gSPMatrix((*gfx)++, osVirtualToPhysical(mtxs), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPMatrix((*gfx)++, (void*) mtxs + 0x80000040, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
}


// Load a camera's scissor box into the display list.
void Hu3DCamScissorApply(s16 index, Gfx** gfx) {
    HuCamera* camera;

    camera = &gCameraList[index];
    gDPSetScissor((*gfx)++, G_SC_NON_INTERLACE, camera->scissor.x, camera->scissor.y, camera->scissor.z, camera->scissor.w);
}

// Store a callback, taking a model, and its argument in the camera.
void Hu3DCamModelHookSet(s16 index, s32 func, s32 data) {
    HuCamera* camera;

    camera = &gCameraList[index];
    camera->modelHook = func;
    camera->modelHookData = data;
}

// Set a function to call before the camera's view is drawn.
void Hu3DCamPreDrawHookSet(s16 index, s32 func) {
    gCameraList[index].preDrawHook = func;
}

// Set a function to call after the camera's view is drawn.
void Hu3DCamPostDrawHookSet(s16 index, s32 func) {
    gCameraList[index].postDrawHook = func;
}

// Mario Party 2: Hu3DCam3DToScreen
void Convert3DTo2D(s16 index, Vec3f* worldPos, Vec2f* outPos) {
    Matrix4f viewMtx;
    f32 projectedZ;
    f32 viewY;
    f32 projectedX;
    f32 y;
    f32 z;
    f32 x;
    HuCamera* camera;

    camera = &gCameraList[index];
    HuGuLookAtF(viewMtx, camera->pos.x, camera->pos.y, camera->pos.z, camera->at.x, camera->at.y, camera->at.z, camera->up.x, camera->up.y, camera->up.z);
    x = worldPos->x;
    y = worldPos->y;
    z = worldPos->z;
    x -= camera->pos.x;
    y -= camera->pos.y;
    z -= camera->pos.z;
    projectedX = ((x * viewMtx[0][0]) + (y * viewMtx[1][0])) + (z * viewMtx[2][0]);
    viewY = ((x * viewMtx[0][1]) + (y * viewMtx[1][1])) + (z * viewMtx[2][1]);
    projectedZ = ((x * viewMtx[0][2]) + (y * viewMtx[1][2])) + (z * viewMtx[2][2]);
    x = sindf(camera->fov / 2.0f) / cosdf(camera->fov / 2.0f) * projectedZ * (4.0f / 3.0f);
    y = (sindf(camera->fov / 2.0f) / cosdf(camera->fov / 2.0f)) * projectedZ;
    outPos->x = (projectedX * (160.0f / (-x))) + 160.0f;
    outPos->y = ((viewY * (120.0f / y)) + 120.0f);
}

// Like Hu3DCam3DToScreen, but for the camera's own viewport size and position.
void Hu3DCam3DToViewport(s16 index, Vec3f* worldPos, Vec2f* outPos) {
    Matrix4f viewMtx;
    f32 centerY;
    f32 projectedZ;
    f32 viewY;
    f32 viewX;
    f32 y;
    f32 x;
    f32 z;
    f32 centerX;
    HuCamera* camera;

    camera = &gCameraList[index];
    HuGuLookAtF(viewMtx, camera->pos.x, camera->pos.y, camera->pos.z, camera->at.x, camera->at.y, camera->at.z, camera->up.x, camera->up.y, camera->up.z);
    x = worldPos->x;
    y = worldPos->y;
    z = worldPos->z;
    x -= camera->pos.x;
    y -= camera->pos.y;
    z -= camera->pos.z;
    viewX = (x * viewMtx[0][0]) + (y * viewMtx[1][0]) + (z * viewMtx[2][0]);
    viewY = (x * viewMtx[0][1]) + (y * viewMtx[1][1]) + (z * viewMtx[2][1]);
    projectedZ = (x * viewMtx[0][2]) + (y * viewMtx[1][2]) + (z * viewMtx[2][2]);
    x = sindf(camera->fov / 2.0f) / cosdf(camera->fov / 2.0f) * projectedZ * (camera->screenScale.x / camera->screenScale.y);
    y = sindf(camera->fov / 2.0f) / cosdf(camera->fov / 2.0f) * projectedZ;
    centerX = camera->screenPos.x / 4.0f;
    outPos->x = viewX * (centerX / -x) + centerX;
    centerY = camera->screenPos.y / 4.0f;
    outPos->y = viewY * (centerY / y) + centerY;
}

// Screen point to x and y in camera space at distance dist in front of the camera.
void Hu3DCamScreenTo3D(s16 index, f32 dist, Vec3f* screen, Vec3f* out) {
    Matrix4f viewMtx;
    f32 y;
    f32 x;
    f32 sx;
    f32 sy;
    HuCamera* camera;

    camera = &gCameraList[index];
    HuGuLookAtF(viewMtx, camera->pos.x, camera->pos.y, camera->pos.z, camera->at.x, camera->at.y, camera->at.z, camera->up.x, camera->up.y, camera->up.z);
    y = sindf(camera->fov / 2.0f) / cosdf(camera->fov / 2.0f) * dist;
    x = y * (4.0f / 3.0f);
    sx = screen->x / 320.0f;
    sy = (240.0f - screen->y) / 240.0f;
    out->x = 2.0f * x * sx - x;
    out->y = 2.0f * y * sy - y;
}
