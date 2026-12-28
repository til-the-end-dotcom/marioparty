// The unused tongue minigame: camera, random numbers and screen positions.
#include "common.h"
#include "UnusedMinigame1.h"

s32 unusedMinigame1_RandSeed = 0;

// Sets the camera.
void unusedMinigame1_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 centerX, f32 centerY, f32 centerZ) {
    omCameraInit(1);
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = centerX;
    Center.y = centerY;
    Center.z = centerZ;
}

// One step of the random numbers.
s32 unusedMinigame1_RandStep(u32 seed) {
    u32 hi;
    u32 lo;

    if (seed == 0) {
        seed = rand8();
        seed ^= osGetCount();
        seed ^= 0xD826BC89;
    }
    hi = seed / 127773;
    lo = seed % 127773;
    seed = hi * 2836;
    return seed - lo * 16807;
}

// Unused in the game: next random number.
void unusedMinigame1_RandNext(void) {
    unusedMinigame1_RandSeed = unusedMinigame1_RandStep(unusedMinigame1_RandSeed);
}

// Moves a point by a matrix.
void unusedMinigame1_MtxVecMult(f32 (*mtx)[4], Vec *pos, Vec *out) {
    out->x = pos->x * mtx[0][0] + pos->y * mtx[1][0] + pos->z * mtx[2][0] + mtx[3][0];
    out->y = pos->x * mtx[0][1] + pos->y * mtx[1][1] + pos->z * mtx[2][1] + mtx[3][1];
    out->z = pos->x * mtx[0][2] + pos->y * mtx[1][2] + pos->z * mtx[2][2] + mtx[3][2];
}

// Position on the screen of a point in the world.
void unusedMinigame1_ScreenPosGet(s16 camNo, Vec *pos, f32 *screenPos) {
    s16 no;
    HuCamera *camera = &gCameraList[camNo];
    Vec view;
    f32 mtx[4][4];
    f32 rate;
    f32 depth;

    HuGuLookAtF(mtx, camera->pos.x, camera->pos.y, camera->pos.z, camera->at.x, camera->at.y, camera->at.z, camera->up.x,
                  camera->up.y, camera->up.z);
    unusedMinigame1_MtxVecMult(mtx, pos, &view);
    rate = sindf(camera->fov * 0.5);
    rate /= cosdf(camera->fov * 0.5);
    depth = rate * view.z;
    if (depth < 0.0f) {
        depth = -depth;
    }
    no = Hu3DCamBufNo;
    screenPos[0] = camera->viewports[no].vp.vscale[0] / 4.0 * view.x / depth * 0.75;
    screenPos[1] = camera->viewports[no].vp.vscale[1] / 4.0 * -view.y / depth;
}
