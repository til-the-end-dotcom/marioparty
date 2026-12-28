// Maths library: matrices that turn and place a model (HuMtxAlignVL).

#include "common.h"
#include "hu_geo.h"

void sincosdf(f32 angle, f32 *sine, f32 *cosine);
// HuMtxAlignL with a vector.
void HuMtxAlignVL(HuMtxL *m, f32 angle, Vec3f *axis) {
    f32 s;
    f32 c;
    f32 h;
    f32 hinv;
    f32 d;
    f32 x;
    f32 y;
    f32 z;
    s32 e00;
    s32 e01;
    s32 e02;
    s32 e10;
    s32 e11;
    s32 e12;
    s32 e20;
    s32 e21;
    s32 e22;

    d = kmc_sqrtf(axis->x * axis->x + axis->y * axis->y + axis->z * axis->z);
    if (d == 0.0f) {
        return;
    }
    d = 1.0f / d;
    x = axis->x * d;
    y = axis->y * d;
    z = axis->z * d;
    h = kmc_sqrtf(x * x + z * z);
    sincosdf(angle, &s, &c);
    if (h != 0.0f) {
        hinv = 1.0f / h;
        e00 = (-z * c - s * y * x) * hinv * 65536.0f;
        e01 = s * h * 65536.0f;
        e02 = (c * x - s * y * z) * hinv * 65536.0f;
        e10 = (z * s - c * y * x) * hinv * 65536.0f;
        e11 = c * h * 65536.0f;
        e12 = (-s * x - c * y * z) * hinv * 65536.0f;
        e20 = -x * 65536.0f;
        e21 = -y * 65536.0f;
        e22 = -z * 65536.0f;
    } else {
        e00 = c * 65536.0f;
        e01 = 0;
        e02 = s * y * 65536.0f;
        e10 = -s * 65536.0f;
        e11 = 0;
        e12 = c * y * 65536.0f;
        e20 = 0;
        e21 = -y * 65536.0f;
        e22 = 0;
    }
    m->int00 = (e00 & 0xFFFF0000) | ((e01 >> 16) & 0xFFFF);
    m->int02 = e02 & 0xFFFF0000;
    m->int10 = (e10 & 0xFFFF0000) | ((e11 >> 16) & 0xFFFF);
    m->int12 = e12 & 0xFFFF0000;
    m->int20 = (e20 & 0xFFFF0000) | ((e21 >> 16) & 0xFFFF);
    m->int22 = e22 & 0xFFFF0000;
    m->int30 = 0;
    m->int32 = 1;
    m->frac00 = ((e00 << 16) & 0xFFFF0000) | (e01 & 0xFFFF);
    m->frac02 = (e02 << 16) & 0xFFFF0000;
    m->frac10 = ((e10 << 16) & 0xFFFF0000) | (e11 & 0xFFFF);
    m->frac12 = (e12 << 16) & 0xFFFF0000;
    m->frac20 = ((e20 << 16) & 0xFFFF0000) | (e21 & 0xFFFF);
    m->frac22 = (e22 << 16) & 0xFFFF0000;
    m->frac30 = 0;
    m->frac32 = 0;
}
