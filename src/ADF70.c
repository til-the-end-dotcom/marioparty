// Maths library: point multiplied by a matrix (HuMtxMulVecPerspF).

#include "common.h"

// Point * matrix, divided by w (for a projection).
void HuMtxMulVecPerspF(f32 mf[4][4], Vec3f* v, Vec3f* dst) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 wInv =  1.0f / ((mf[0][3] * x) + (mf[1][3] * y) + (mf[2][3] * z) + (mf[3][3]));

    dst->x = ((mf[0][0] * x) + (mf[1][0] * y) + (mf[2][0] * z) + (mf[3][0])) * wInv;
    dst->y = ((mf[0][1] * x) + (mf[1][1] * y) + (mf[2][1] * z) + (mf[3][1])) * wInv;
    dst->z = ((mf[0][2] * x) + (mf[1][2] * y) + (mf[2][2] * z) + (mf[3][2])) * wInv;
}
