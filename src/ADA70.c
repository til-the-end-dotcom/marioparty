// Maths library: point multiplied by a matrix (HuMtxMulVecF).

#include "common.h"

// Point * matrix. v and dst may be the same.
void HuMtxMulVecF(Matrix4f mf, Vec3f* v, Vec3f* dst) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    dst->x = (mf[0][0] * x) + (mf[1][0] * y) + (mf[2][0] * z) + mf[3][0];
    dst->y = (mf[0][1] * x) + (mf[1][1] * y) + (mf[2][1] * z) + mf[3][1];
    dst->z = (mf[0][2] * x) + (mf[1][2] * y) + (mf[2][2] * z) + mf[3][2];
}
