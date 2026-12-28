// Maths library: rotation matrices (HuMtxRotAxisSCF).

#include "common.h"
#include "hu_geo.h"

// Turn around an axis, from sine and cosine. Does not set m[3][3].
void HuMtxRotAxisSCF(Matrix4f m, HuSinCos *rot, Vec3f *axis) {
    f32 xx;
    f32 yy;
    f32 zz;
    f32 xy;
    f32 yz;
    f32 zx;
    f32 t;
    Vec3f v;

    t = 1.0f / kmc_sqrtf(axis->x * axis->x + axis->y * axis->y + axis->z * axis->z);
    v.x = t * axis->x;
    v.y = t * axis->y;
    v.z = t * axis->z;
    xx = v.x * v.x;
    yy = v.y * v.y;
    zz = v.z * v.z;
    t = 1.0f - rot->c;
    xy = v.x * v.y * t;
    yz = v.y * v.z * t;
    zx = v.z * v.x * t;
    v.x *= rot->s;
    v.y *= rot->s;
    v.z *= rot->s;
    m[0][0] = xx + rot->c * (1.0f - xx);
    m[2][1] = yz - v.x;
    m[1][2] = yz + v.x;
    m[1][1] = yy + rot->c * (1.0f - yy);
    m[2][0] = zx + v.y;
    m[0][2] = zx - v.y;
    m[2][2] = zz + rot->c * (1.0f - zz);
    m[1][0] = xy - v.z;
    m[0][1] = xy + v.z;
    m[0][3] = m[1][3] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f;
}
