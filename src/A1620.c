// Maths library: matrices (HuMtxF2L, HuMtxL2F, HuVecCopyXYZ and HuVecCopy3F).

#include "common.h"

// Floating-point matrix to the fixed-point matrix of the RSP.
void HuMtxF2L(Matrix4f mf, void *m) {
    s32 i;
    s32 j;
    s32 e1;
    s32 e2;
    s16 *ai = m;
    u16 *af = (u16 *) ((u8 *) m + 0x20);

    for (i = 0; i < 4; i++)
        for (j = 0; j < 2; j++) {
            e1 = mf[i][j * 2] * 65536.0f;
            e2 = mf[i][j * 2 + 1] * 65536.0f;
            ai[0] = e1 >> 16;
            ai[1] = e2 >> 16;
            ai += 2;
            af[0] = e1;
            af[1] = e2;
            af += 2;
        }
}

// Fixed-point matrix of the RSP to a floating-point matrix.
void HuMtxL2F(Matrix4f mf, void *m) {
    s32 i;
    s32 j;
    u16 *ai = m;
    u16 *af = (u16 *) ((u8 *) m + 0x20);

    for (i = 0; i < 4; i++)
        for (j = 0; j < 2; j++) {
            mf[i][j * 2] = ((ai[0] << 16) | af[0]) * (1.0f / 65536.0f);
            mf[i][j * 2 + 1] = ((ai[1] << 16) | af[1]) * (1.0f / 65536.0f);
            ai += 2;
            af += 2;
        }
}

// Puts three numbers into a vector.
void HuVecCopyXYZ(void *dst, f32 x, f32 y, f32 z) {
    ((Vec3f *) dst)->x = x;
    ((Vec3f *) dst)->y = y;
    ((Vec3f *) dst)->z = z;
}

// dst = src.
void HuVecCopy3F(Vec3f *dst, Vec3f *src) {
    *dst = *src;
}
