// Maths library: matrix multiplied by another one (HuMtxCatRotL).

#include "common.h"

// INCLUDE_ASM("asm/nonmatchings/AD5D0", HuMtxCatRotL);

// Works but need to know what the other functions are for consistency

#define USHRT_MAX 0x10000
#define USHRT_MINV (f32)(1.0 / 0x10000)
#define PACK_MTX(mtx, i, j) (((((u16*)mtx)[4 * i + j] << 0x10) | ((u16*)mtx)[16 + 4 * i + j]) * USHRT_MINV)
#define PACK_MTX4(mtx, i, j) (((((u16(*)[4])mtx)[i][j] << 0x10) | (((u16(*)[4])mtx)[4 + i][j])) * USHRT_MINV)


void HuMtxL2F(Matrix4f mf, void *m);
void HuMtxCatRotF(Matrix4f a, Matrix4f b, Matrix4f dst);

// HuMtxCatRotF for fixed-point matrices.
void HuMtxCatRotL(s32 ml1, s32 ml2, s32 dst) {
    s32 i;
    s32 j;
    Matrix4f a;
    Matrix4f b;

    HuMtxL2F(&a, ml1);

    for(i = 0; i < 3; i++) {
        for(j = 0; j < 3; j++) {
            b[i][j] = PACK_MTX4(ml2, i, j);
        }
    }

    HuMtxCatRotF(&a, &b, &a);
    HuMtxF2L(&a, dst);
}