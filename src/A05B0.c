// Maths library: matrices that turn and place a model (HuMtxAlignF).

#include "common.h"

void sincosdf(f32 angle, f32 *sine, f32 *cosine);

// Turn that points an object at the viewer (like guAlignF). x, y, z is the direction of view.
void HuMtxAlignF(Matrix4f m, f32 angle, f32 x, f32 y, f32 z) {
    f32 s;
    f32 c;
    f32 h;
    f32 hinv;
    f32 d;

    d = kmc_sqrtf(x * x + y * y + z * z);
    if (d == 0.0f) {
        return;
    }
    d = 1.0f / d;
    x *= d;
    y *= d;
    z *= d;
    h = kmc_sqrtf(x * x + z * z);
    sincosdf(angle, &s, &c);
    if (h != 0.0f) {
        hinv = 1.0f / h;
        m[0][0] = (-z * c - s * y * x) * hinv;
        m[1][0] = (z * s - c * y * x) * hinv;
        m[2][0] = -x;
        m[0][1] = s * h;
        m[1][1] = c * h;
        m[2][1] = -y;
        m[0][2] = (c * x - s * y * z) * hinv;
        m[1][2] = (-s * x - c * y * z) * hinv;
        m[2][2] = -z;
    } else {
        m[0][0] = c;
        m[1][0] = -s;
        m[2][0] = 0.0f;
        m[0][1] = 0.0f;
        m[1][1] = 0.0f;
        m[2][1] = -y;
        m[0][2] = s * y;
        m[1][2] = c * y;
        m[2][2] = 0.0f;
    }
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    m[3][3] = 1.0f;
}
