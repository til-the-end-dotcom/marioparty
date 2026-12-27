// Maths library: matrices (HuMtxScaleF).

#include "common.h"

// Size in the three directions.
void HuMtxScaleF(Matrix4f m, f32 x, f32 y, f32 z) {
    m[0][0] = x;
    m[1][1] = y;
    m[2][2] = z;
    m[3][3] = 1.0f;
    m[0][1] = m[0][2] = m[0][3] = m[1][0] = m[1][2] = m[1][3] = m[2][0] = m[2][1] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f;
}
