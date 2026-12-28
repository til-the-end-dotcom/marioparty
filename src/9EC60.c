// Maths library: rotation matrices (HuMtxRotAxisF).

#include "common.h"

void sincosdf(f32 angle, f32 *sine, f32 *cosine);

// Turn around an axis (like guRotateF).
void HuMtxRotAxisF(Matrix4f m, f32 angle, f32 x, f32 y, f32 z) {
    f32 s;
    f32 c;
    f32 xx;
    f32 yy;
    f32 zz;
    f32 xy;
    f32 yz;
    f32 zx;
    f32 t;

    t = 1.0f / kmc_sqrtf(x * x + y * y + z * z);
    x *= t;
    y *= t;
    z *= t;
    xx = x * x;
    yy = y * y;
    zz = z * z;
    sincosdf(angle, &s, &c);
    t = 1.0f - c;
    xy = x * y * t;
    yz = y * z * t;
    zx = z * x * t;
    x *= s;
    y *= s;
    z *= s;
    m[0][0] = xx + (1.0f - xx) * c;
    m[2][1] = yz - x;
    m[1][2] = yz + x;
    m[1][1] = yy + (1.0f - yy) * c;
    m[2][0] = zx + y;
    m[0][2] = zx - y;
    m[2][2] = zz + (1.0f - zz) * c;
    m[1][0] = xy - z;
    m[0][1] = xy + z;
    m[0][3] = m[1][3] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}
