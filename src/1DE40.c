#include "common.h"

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
        CameraViewportSet(i, &cameraViewportScaleDef, &cameraViewportTransDef);
        CameraScissorSet(i, &cameraScissorDef);
        gCameraList[i].modelHook = 0;
        gCameraList[i].preDrawHook = 0;
        gCameraList[i].postDrawHook = 0;
        for (j = 0; j < Hu3DBufNum; j++) {
            HuMtxIdentL(&gCameraList[i].mtxs[0].projMtx + j * 2);
            HuMtxIdentL(&gCameraList[i].mtxs[0].projMtx + j * 2 + 1);
        }
    }
    Hu3DCameraCur = (HuCamera *) gCameraList;
    Hu3DCamMtxP = &gCameraList->mtxs[0].projMtx;
}

void Hu3DCamBufSync() {
    Hu3DCamBufNo = Hu3DBufNo;
}

void Hu3DCamSetPositionOrientation(s16 index, Vec3f* arg1, Vec3f* arg2, Vec3f* arg3) {
    HuCamera* temp_v0;

    temp_v0 = &gCameraList[index];
    temp_v0->pos = *arg1;
    temp_v0->at = *arg2;
    temp_v0->up = *arg3;
}

void Hu3DCamSetPerspective(s16 index, f32 arg1, f32 arg2, f32 arg3) {
    HuCamera* temp_v0;

    temp_v0 = &gCameraList[index];
    temp_v0->fov = arg1;
    temp_v0->near = arg2;
    temp_v0->far = arg3;
    temp_v0->perspNorm = 1;
}

void CameraScissorSet(s16 index, Vec4f* arg1) {
    HuCamera* temp_v0;

    temp_v0 = &gCameraList[index];
    temp_v0->scissor.x = arg1->x;
    temp_v0->scissor.y = arg1->y;
    temp_v0->scissor.z = arg1->z;
    temp_v0->scissor.w = arg1->w;
}

void CameraViewportSet(s16 index, Vec3f* arg1, Vec3f* arg2) {
    HuCamera* temp_v0;

    temp_v0 = &gCameraList[index];
    temp_v0->screenScale = *arg1;
    temp_v0->screenPos = *arg2;
}

void Hu3DCamUpdateMtx(s16 index) {
    HuCamera* temp_s0;
    Mtx* temp_s1;

    temp_s0 = &gCameraList[index];
    temp_s1 = &temp_s0->mtxs[0].projMtx + (Hu3DCamBufNo << 1);
    guPerspective(temp_s1, &temp_s0->perspNorm, temp_s0->fov, (4.0f / 3.0f), temp_s0->near, temp_s0->far, 1.0f);
    guLookAt(temp_s1 + 0x1, temp_s0->pos.x, temp_s0->pos.y, temp_s0->pos.z, temp_s0->at.x, temp_s0->at.y, temp_s0->at.z, temp_s0->up.x, temp_s0->up.y, temp_s0->up.z);
}

void Hu3DCamDisplayListSet(s16 index, Gfx** gfx) {
    HuCamera* temp_v1;
    HuCamera* temp_a0;
    Mtx* temp_s1;

    temp_v1 = &gCameraList[index];
    temp_s1 = &temp_v1->mtxs[0].projMtx + (Hu3DCamBufNo * 2);
    temp_a0 = (void*) temp_v1 + (Hu3DCamBufNo * 16);
    temp_a0->viewports[0].vp.vscale[0] = temp_v1->screenScale.x;
    temp_a0->viewports[0].vp.vscale[1] = temp_v1->screenScale.y;
    temp_a0->viewports[0].vp.vscale[2] = temp_v1->screenScale.z;
    temp_a0->viewports[0].vp.vtrans[0] = temp_v1->screenPos.x;
    temp_a0->viewports[0].vp.vtrans[1] = temp_v1->screenPos.y;
    temp_a0->viewports[0].vp.vtrans[2] = temp_v1->screenPos.z;

    gSPViewport((*gfx)++, &temp_v1->viewports[0] + Hu3DCamBufNo);
    gSPPerspNormalize((*gfx)++, temp_v1->perspNorm);
    gSPMatrix((*gfx)++, osVirtualToPhysical(temp_s1), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPMatrix((*gfx)++, (void*) temp_s1 + 0x80000040, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
}


void Hu3DCamScissorApply(s16 index, Gfx** gfx) {
    HuCamera* temp_a2;

    temp_a2 = &gCameraList[index];
    gDPSetScissor((*gfx)++, G_SC_NON_INTERLACE, temp_a2->scissor.x, temp_a2->scissor.y, temp_a2->scissor.z, temp_a2->scissor.w);
}

void Hu3DCamModelHookSet(s16 index, s32 arg1, s32 arg2) {
    HuCamera* temp_v0;

    temp_v0 = &gCameraList[index];
    temp_v0->modelHook = arg1;
    temp_v0->modelHookData = arg2;
}

void Hu3DCamPreDrawHookSet(s16 index, s32 arg1) {
    gCameraList[index].preDrawHook = arg1;
}

void Hu3DCamPostDrawHookSet(s16 index, s32 arg1) {
    gCameraList[index].postDrawHook = arg1;
}

void Convert3DTo2D(s16 index, Vec3f* arg1, Vec2f* arg2) {
    Matrix4f sp28;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f28;
    f32 temp_f2;
    f32 temp_f30;
    HuCamera* temp_s0;

    temp_s0 = &gCameraList[index];
    HuGuLookAtF(sp28, temp_s0->pos.x, temp_s0->pos.y, temp_s0->pos.z, temp_s0->at.x, temp_s0->at.y, temp_s0->at.z, temp_s0->up.x, temp_s0->up.y, temp_s0->up.z);
    temp_f30 = arg1->x;
    temp_f28 = arg1->y;
    temp_f2 = arg1->z;
    temp_f30 -= temp_s0->pos.x;
    temp_f28 -= temp_s0->pos.y;
    temp_f2 -= temp_s0->pos.z;
    temp_f24 = ((temp_f30 * sp28[0][0]) + (temp_f28 * sp28[1][0])) + (temp_f2 * sp28[2][0]);
    temp_f22 = ((temp_f30 * sp28[0][1]) + (temp_f28 * sp28[1][1])) + (temp_f2 * sp28[2][1]);
    temp_f20 = ((temp_f30 * sp28[0][2]) + (temp_f28 * sp28[1][2])) + (temp_f2 * sp28[2][2]);
    temp_f30 = sindf(temp_s0->fov / 2.0f) / cosdf(temp_s0->fov / 2.0f) * temp_f20 * (4.0f / 3.0f);
    temp_f28 = (sindf(temp_s0->fov / 2.0f) / cosdf(temp_s0->fov / 2.0f)) * temp_f20;
    arg2->x = (temp_f24 * (160.0f / (-temp_f30))) + 160.0f;
    arg2->y = ((temp_f22 * (120.0f / temp_f28)) + 120.0f);
}

void Hu3DCam3DToViewport(s16 index, Vec3f* arg1, Vec2f* arg2) {
    Matrix4f sp28;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f28;
    f32 temp_f30;
    f32 temp_f2;
    f32 temp_f2_2;
    HuCamera* temp_s0;

    temp_s0 = &gCameraList[index];
    HuGuLookAtF(sp28, temp_s0->pos.x, temp_s0->pos.y, temp_s0->pos.z, temp_s0->at.x, temp_s0->at.y, temp_s0->at.z, temp_s0->up.x, temp_s0->up.y, temp_s0->up.z);
    temp_f30 = arg1->x;
    temp_f28 = arg1->y;
    temp_f2 = arg1->z;
    temp_f30 -= temp_s0->pos.x;
    temp_f28 -= temp_s0->pos.y;
    temp_f2 -= temp_s0->pos.z;
    temp_f24 = (temp_f30 * sp28[0][0]) + (temp_f28 * sp28[1][0]) + (temp_f2 * sp28[2][0]);
    temp_f22 = (temp_f30 * sp28[0][1]) + (temp_f28 * sp28[1][1]) + (temp_f2 * sp28[2][1]);
    temp_f20 = (temp_f30 * sp28[0][2]) + (temp_f28 * sp28[1][2]) + (temp_f2 * sp28[2][2]);
    temp_f30 = sindf(temp_s0->fov / 2.0f) / cosdf(temp_s0->fov / 2.0f) * temp_f20 * (temp_s0->screenScale.x / temp_s0->screenScale.y);
    temp_f28 = sindf(temp_s0->fov / 2.0f) / cosdf(temp_s0->fov / 2.0f) * temp_f20;
    temp_f2_2 = temp_s0->screenPos.x / 4.0f;
    arg2->x = temp_f24 * (temp_f2_2 / -temp_f30) + temp_f2_2;
    temp_f0 = temp_s0->screenPos.y / 4.0f;
    arg2->y = temp_f22 * (temp_f0 / temp_f28) + temp_f0;
}

void Hu3DCamScreenTo3D(s16 index, f32 arg1, Vec3f* arg2, Vec3f* arg3) {
    Matrix4f sp28;
    f32 temp_f20;
    f32 temp_f4;
    f32 unk_var1;
    f32 unk_var2;
    HuCamera* temp_s0;

    temp_s0 = &gCameraList[index];
    HuGuLookAtF(sp28, temp_s0->pos.x, temp_s0->pos.y, temp_s0->pos.z, temp_s0->at.x, temp_s0->at.y, temp_s0->at.z, temp_s0->up.x, temp_s0->up.y, temp_s0->up.z);
    temp_f20 = sindf(temp_s0->fov / 2.0f) / cosdf(temp_s0->fov / 2.0f) * arg1;
    temp_f4 = temp_f20 * (4.0f / 3.0f);
    unk_var1 = arg2->x / 320.0f;
    unk_var2 = (240.0f - arg2->y) / 240.0f;
    arg3->x = 2.0f * temp_f4 * unk_var1 - temp_f4;
    arg3->y = 2.0f * temp_f20 * unk_var2 - temp_f20;
}
