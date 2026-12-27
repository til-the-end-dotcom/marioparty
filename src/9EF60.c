// Maths library: rotation matrices (HuMtxRotAxisL).

#include "common.h"
#include "hu_geo.h"

void sincosdf(f32 angle, f32 *sine, f32 *cosine);
// Turn around an axis (fixed-point).
void HuMtxRotAxisL(HuMtxL *m, f32 angle, f32 x, f32 y, f32 z) {
    f32 s;
    f32 c;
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
    e1 = (xx + (1.0f - xx) * c) * 65536.0f;
    e2 = (xy + z) * 65536.0f;
    e3 = (zx - y) * 65536.0f;
    m->int00 = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
    m->int02 = e3 & 0xFFFF0000;
    m->frac00 = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    m->frac02 = (e3 << 16) & 0xFFFF0000;
    e1 = (xy - z) * 65536.0f;
    e2 = (yy + (1.0f - yy) * c) * 65536.0f;
    e3 = (yz + x) * 65536.0f;
    m->int10 = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
    m->int12 = e3 & 0xFFFF0000;
    m->frac10 = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    m->frac12 = (e3 << 16) & 0xFFFF0000;
    e1 = (zx + y) * 65536.0f;
    e2 = (yz - x) * 65536.0f;
    e3 = (zz + (1.0f - zz) * c) * 65536.0f;
    m->int20 = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
    m->int22 = e3 & 0xFFFF0000;
    m->frac20 = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    m->frac22 = (e3 << 16) & 0xFFFF0000;
    m->int32 = 1;
    m->int30 = m->frac30 = m->frac32 = 0;
}
