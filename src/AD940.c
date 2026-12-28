// Maths library: matrix multiplied by another one (HuMtxCatMoveL).

#include "common.h"
// INCLUDE_ASM("asm/nonmatchings/AD940", HuMtxCatMoveL);

// Not clear what the various args are
void HuMtxL2F(Matrix4f mf, void *m);                           /* extern */
void HuMtxCatMoveF(Matrix4f, Matrix4f, Matrix4f);
#define USHRT_MAX 0x10000
#define USHRT_MINV (f32)(1.0 / 0x10000)
#define PACK_MTX(mtx, i, j) (((((u16*)mtx)[4 * i + j] << 0x10) | ((u16*)mtx)[16 + 4 * i + j]) * USHRT_MINV)

// HuMtxCatMoveF for fixed-point matrices.
void HuMtxCatMoveL(s32 ml1, u16* ml2, s32 dst) {
    s32 pad; // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it.
    Matrix4f a;
    Matrix4f b;

    HuMtxL2F(a, ml1);
    b[3][0] = PACK_MTX(ml2, 3, 0);
    b[3][1] = PACK_MTX(ml2, 3, 1);
    b[3][2] = PACK_MTX(ml2, 3, 2);
    HuMtxCatMoveF(a, b, a);
    HuMtxF2L(a, dst);
}