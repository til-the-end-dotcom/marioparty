// Maths library: matrix multiplied by another one (HuMtxCatAffineL).

#include "common.h"

void HuMtxL2F(Matrix4f, void *);
void HuMtxCatAffineF(Matrix4f a, Matrix4f b, Matrix4f dst);

// HuMtxCatAffineF for fixed-point matrices.
void HuMtxCatAffineL(void *ml1, void *ml2, void *dst) {
    s32 i;
    s32 j;
    Matrix4f a;
    Matrix4f b;

    HuMtxL2F(a, ml1);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            b[i][j] = (f32) ((((u16 (*)[4]) ml2)[i][j] << 16) | ((u16 (*)[4]) ml2)[i + 4][j]) * (1.0f / 65536.0f);
        }
    }
    HuMtxCatAffineF(a, b, a);
    HuMtxF2L(a, dst);
}
