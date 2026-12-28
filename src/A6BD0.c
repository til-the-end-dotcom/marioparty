// Maths library: matrices that turn and place a model (HuMtxPositionVL).

#include "common.h"
#include "hu_geo.h"

void sincosdf(f32 angle, f32 *sine, f32 *cosine);
// Turn, size and movement in one matrix (fixed-point).
void HuMtxPositionVL(HuMtxL *m, Vec3f *rot, Vec3f *scale, Vec3f *trans) {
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

    sincosdf(rot->x, &sx, &cx);
    sincosdf(rot->y, &sy, &cy);
    sincosdf(rot->z, &sz, &cz);
    e00 = scale->x * (cy * cz) * 65536.0f;
    e01 = scale->y * (cy * sz) * 65536.0f;
    e02 = scale->z * (-sy) * 65536.0f;
    e10 = scale->x * (sx * sy * cz - cx * sz) * 65536.0f;
    e11 = scale->y * (sx * sy * sz + cx * cz) * 65536.0f;
    e12 = scale->z * (sx * cy) * 65536.0f;
    e20 = scale->x * (cx * sy * cz + sx * sz) * 65536.0f;
    e21 = scale->y * (cx * sy * sz - sx * cz) * 65536.0f;
    e22 = scale->z * (cx * cy) * 65536.0f;
    e30 = trans->x * 65536.0f;
    e31 = trans->y * 65536.0f;
    e32 = trans->z * 65536.0f;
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
