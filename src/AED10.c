// Maths library: point multiplied by a matrix (HuMtxMulVec4PerspF).

#include "common.h"

// Vector of four numbers * matrix, divided by w.
void HuMtxMulVec4PerspF(f32* m, Vec4f* v, Vec4f* dst) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 w = v->w;
    f32 wInv = 1.0f / ((m[3] * x) + (m[7] * y) + (m[11] * z) + (m[15] * w));

    dst->x = ((m[0] * x) + (m[4] * y) + (m[8] * z) + (m[12] * w)) * wInv;
    dst->y = ((m[1] * x) + (m[5] * y) + (m[9] * z) + (m[13] * w)) * wInv;
    dst->z = ((m[2] * x) + (m[6] * y) + (m[10] * z) + (m[14] * w)) * wInv;
    dst->w = 1.0f;
}
