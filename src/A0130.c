// Maths library: matrices that turn and place a model (HuMtxPositionL).

#include "common.h"
#include "hu_geo.h"

void sincosdf(f32 angle, f32 *sine, f32 *cosine);
// HuMtxPositionF for a fixed-point matrix.
void HuMtxPositionL(HuMtxL *m, f32 rx, f32 ry, f32 rz, f32 scale, f32 x, f32 y, f32 z) {
    f32 sx;
    f32 cx;
    f32 sy;
    f32 cy;
    f32 sz;
    f32 cz;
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

    sincosdf(rx, &sx, &cx);
    sincosdf(ry, &sy, &cy);
    sincosdf(rz, &sz, &cz);
    e00 = cy * cz * scale * 65536.0f;
    e01 = cy * sz * scale * 65536.0f;
    e02 = -sy * scale * 65536.0f;
    e10 = (sx * sy * cz - cx * sz) * scale * 65536.0f;
    e11 = (sx * sy * sz + cx * cz) * scale * 65536.0f;
    e12 = sx * cy * scale * 65536.0f;
    e20 = (cx * sy * cz + sx * sz) * scale * 65536.0f;
    e21 = (cx * sy * sz - sx * cz) * scale * 65536.0f;
    e22 = cx * cy * scale * 65536.0f;
    e30 = x * 65536.0f;
    e31 = y * 65536.0f;
    e32 = z * 65536.0f;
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
