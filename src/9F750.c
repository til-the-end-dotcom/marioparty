// Maths library: matrices (HuMtxTransL, HuMtxRotXYZF and HuMtxRotXYZL).

#include "common.h"
#include "hu_geo.h"

// Movement (fixed-point).
void HuMtxTransL(HuMtxL *m, f32 x, f32 y, f32 z) {
    s32 e1 = x * 65536.0f;
    s32 e2 = y * 65536.0f;
    s32 e3 = z * 65536.0f;

    m->int00 = 0x10000;
    m->int02 = 0;
    m->int10 = 1;
    m->int12 = 0;
    m->int20 = 0;
    m->int22 = 0x10000;
    m->int30 = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
    m->int32 = (e3 & 0xFFFF0000) | 1;
    m->frac00 = 0;
    m->frac02 = 0;
    m->frac10 = 0;
    m->frac12 = 0;
    m->frac20 = 0;
    m->frac22 = 0;
    m->frac30 = ((e1 << 16) & 0xFFFF0000) | (u16) e2;
    m->frac32 = (e3 << 16) & 0xFFFF0000;
}

void sincosdf(f32 angle, f32 *sine, f32 *cosine);

// Turn around x, then y, then z (like guRotateRPYF).
void HuMtxRotXYZF(Matrix4f m, f32 rx, f32 ry, f32 rz) {
    f32 sx;
    f32 cx;
    f32 sy;
    f32 cy;
    f32 sz;
    f32 cz;

    sincosdf(rx, &sx, &cx);
    sincosdf(ry, &sy, &cy);
    sincosdf(rz, &sz, &cz);
    m[0][0] = cy * cz;
    m[0][1] = cy * sz;
    m[0][2] = -sy;
    m[1][0] = sx * sy * cz - cx * sz;
    m[1][1] = sx * sy * sz + cx * cz;
    m[1][2] = sx * cy;
    m[2][0] = cx * sy * cz + sx * sz;
    m[2][1] = cx * sy * sz - sx * cz;
    m[2][2] = cx * cy;
    m[0][3] = m[1][3] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}

// Turn around x, then y, then z (fixed-point).
void HuMtxRotXYZL(s16 *m, f32 rx, f32 ry, f32 rz) {
    f32 sx;
    f32 cx;
    f32 sy;
    f32 cy;
    f32 sz;
    f32 cz;
    s32 e1;
    s32 e2;

    sincosdf(rx, &sx, &cx);
    sincosdf(ry, &sy, &cy);
    sincosdf(rz, &sz, &cz);
    e1 = cy * cz * 65536.0f;
    e2 = cy * sz * 65536.0f;
    m[0] = e1 >> 16;
    m[1] = e2 >> 16;
    m[16] = e1;
    m[17] = e2;
    e1 = -sy * 65536.0f;
    m[2] = e1 >> 16;
    m[3] = 0;
    m[18] = e1;
    m[19] = 0;
    e1 = (sx * sy * cz - cx * sz) * 65536.0f;
    e2 = (sx * sy * sz + cx * cz) * 65536.0f;
    m[4] = e1 >> 16;
    m[5] = e2 >> 16;
    m[20] = e1;
    m[21] = e2;
    e1 = sx * cy * 65536.0f;
    m[6] = e1 >> 16;
    m[7] = 0;
    m[22] = e1;
    m[23] = 0;
    e1 = (cx * sy * cz + sx * sz) * 65536.0f;
    e2 = (cx * sy * sz - sx * cz) * 65536.0f;
    m[8] = e1 >> 16;
    m[9] = e2 >> 16;
    m[24] = e1;
    m[25] = e2;
    e1 = cx * cy * 65536.0f;
    m[10] = e1 >> 16;
    m[11] = 0;
    m[26] = e1;
    m[27] = 0;
    m[12] = 0;
    m[13] = 0;
    m[28] = 0;
    m[29] = 0;
    m[14] = 0;
    m[15] = 1;
    m[30] = 0;
    m[31] = 0;
}
