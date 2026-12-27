// Maths library: rotation matrices (HuMtxRotXYZVL).

#include "common.h"

void sincosdf(f32 angle, f32 *sine, f32 *cosine);

// Turn around x, then y, then z, as a vector (fixed-point).
void HuMtxRotXYZVL(s16 *m, Vec3f *rot) {
    f32 sx;
    f32 cx;
    f32 sy;
    f32 cy;
    f32 sz;
    f32 cz;
    s32 e1;
    s32 e2;

    sincosdf(rot->x, &sx, &cx);
    sincosdf(rot->y, &sy, &cy);
    sincosdf(rot->z, &sz, &cz);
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
