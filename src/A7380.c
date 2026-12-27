// Maths library: matrices that turn and place a model (HuMtxPositionSCL and HuMtxAlignVF).

#include "common.h"
#include "hu_geo.h"

// Turn (from sines and cosines), size and movement in one matrix (fixed-point).
void HuMtxPositionSCL(HuMtxL *m, HuSinCos *rot, Vec3f *scalePtr, Vec3f *transPtr) {
    s32 e00;
    s32 e01;
    s32 e02;
    s32 e10;
    s32 e11;
    s32 e12;
    s32 e20;
    s32 e21;
    s32 e22;
    s32 e30;
    s32 e31;
    s32 e32;
    HuSinCos *x;
    HuSinCos *y;
    HuSinCos *z;
    Vec3f scale;
    Vec3f trans;

    x = &rot[0];
    y = &rot[1];
    z = &rot[2];
    scale = *scalePtr;
    trans = *transPtr;
    e00 = y->c * z->c * scale.x * 65536.0f;
    e01 = y->c * z->s * scale.y * 65536.0f;
    e02 = -y->s * scale.z * 65536.0f;
    e10 = (x->s * y->s * z->c - x->c * z->s) * scale.x * 65536.0f;
    e11 = (x->s * y->s * z->s + x->c * z->c) * scale.y * 65536.0f;
    e12 = x->s * y->c * scale.z * 65536.0f;
    e20 = (x->c * y->s * z->c + x->s * z->s) * scale.x * 65536.0f;
    e21 = (x->c * y->s * z->s - x->s * z->c) * scale.y * 65536.0f;
    e22 = x->c * y->c * scale.z * 65536.0f;
    e30 = trans.x * 65536.0f;
    e31 = trans.y * 65536.0f;
    e32 = trans.z * 65536.0f;
    m->int00 = (e00 & 0xFFFF0000) | ((e01 >> 16) & 0xFFFF);
    m->int02 = e02 & 0xFFFF0000;
    m->int10 = (e10 & 0xFFFF0000) | ((e11 >> 16) & 0xFFFF);
    m->int12 = e12 & 0xFFFF0000;
    m->int20 = (e20 & 0xFFFF0000) | ((e21 >> 16) & 0xFFFF);
    m->int22 = e22 & 0xFFFF0000;
    m->int30 = (e30 & 0xFFFF0000) | ((e31 >> 16) & 0xFFFF);
    m->int32 = (e32 & 0xFFFF0000) | 1;
    m->frac00 = ((e00 << 16) & 0xFFFF0000) | (u16) e01;
    m->frac02 = (e02 << 16) & 0xFFFF0000;
    m->frac10 = ((e10 << 16) & 0xFFFF0000) | (u16) e11;
    m->frac12 = (e12 << 16) & 0xFFFF0000;
    m->frac20 = ((e20 << 16) & 0xFFFF0000) | (u16) e21;
    m->frac22 = (e22 << 16) & 0xFFFF0000;
    m->frac30 = ((e30 << 16) & 0xFFFF0000) | (u16) e31;
    m->frac32 = (e32 << 16) & 0xFFFF0000;
}

void sincosdf(f32 angle, f32 *sine, f32 *cosine);

// HuMtxAlignF with a vector.
void HuMtxAlignVF(Matrix4f m, f32 angle, Vec3f *axis) {
    f32 s;
    f32 c;
    f32 h;
    f32 hinv;
    f32 d;
    f32 x;
    f32 y;
    f32 z;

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
