// Maths library: matrices (HuMtxScaleL and HuMtxTransF).

#include "common.h"
#include "hu_geo.h"

// Size in the three directions (fixed-point).
void HuMtxScaleL(HuMtxL *m, f32 x, f32 y, f32 z) {
    s32 e1;
    s32 e2;
    s32 e3;

    e1 = (x * 65536.0f);
    e2 = (y * 65536.0f);
    e3 = (z * 65536.0f);
    m->int00 = (e1 & 0xFFFF0000);
    m->int02 = 0;
    m->int10 = ((e2 >> 0x10) & 0xFFFF);
    m->int12 = 0;
    m->int20 = 0;
    m->int22 = (e3 & 0xFFFF0000);
    m->int30 = 0;
    m->int32 = 1;
    m->frac00 = ((e1 << 0x10) & 0xFFFF0000);
    m->frac02 = 0;
    m->frac10 = (e2 & 0xFFFF);
    m->frac12 = 0;
    m->frac20 = 0;
    m->frac22 = ((e3 << 0x10) & 0xFFFF0000);
    m->frac30 = 0;
    m->frac32 = 0;
}

// Movement (like guTranslateF).
void HuMtxTransF(Matrix4f m, f32 x, f32 y, f32 z) {
    m[3][0] = x;
    m[3][1] = y;
    m[3][2] = z;
    m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
    m[0][1] = m[0][2] = m[0][3] = m[1][0] = m[1][2] = m[1][3] = m[2][0] = m[2][1] = m[2][3] = 0.0f;
}
