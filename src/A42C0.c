// Maths library: rotation matrices (HuMtxRotAxisSCL).

#include "common.h"
#include "hu_geo.h"

// Turn around an axis, from sine and cosine (fixed-point).
void HuMtxRotAxisSCL(HuMtxL *m, HuSinCos *rot, Vec3f *axis) {
    f32 xx;
    f32 yy;
    f32 zz;
    f32 t;
    f32 xy;
    f32 yz;
    f32 zx;
    s32 e1;
    s32 e2;
    s32 e3;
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
    e1 = (xx + rot->c * (1.0f - xx)) * 65536.0f;
    e2 = (xy + v.z) * 65536.0f;
    e3 = (zx - v.y) * 65536.0f;
    m->int00 = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
    m->int02 = e3 & 0xFFFF0000;
    m->frac00 = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    m->frac02 = (e3 << 16) & 0xFFFF0000;
    e1 = (xy - v.z) * 65536.0f;
    e2 = (yy + rot->c * (1.0f - yy)) * 65536.0f;
    e3 = (yz + v.x) * 65536.0f;
    m->int10 = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
    m->int12 = e3 & 0xFFFF0000;
    m->frac10 = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    m->frac12 = (e3 << 16) & 0xFFFF0000;
    e1 = (zx + v.y) * 65536.0f;
    e2 = (yz - v.x) * 65536.0f;
    e3 = (zz + rot->c * (1.0f - zz)) * 65536.0f;
    m->int20 = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
    m->int22 = e3 & 0xFFFF0000;
    m->frac20 = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    m->frac22 = (e3 << 16) & 0xFFFF0000;
    m->int32 = 1;
    m->int30 = m->frac30 = m->frac32 = 0;
}
