#include "common.h"
// INCLUDE_ASM("asm/nonmatchings/AD940", HuMtxCatMoveL);

// Not clear what the various args are
void HuMtxL2F(Matrix4f, s32);                           /* extern */
void HuMtxCatMoveF(Matrix4f, Matrix4f, Matrix4f);
#define USHRT_MAX 0x10000
#define USHRT_MINV (f32)(1.0 / 0x10000)
#define PACK_MTX(mtx, i, j) (((((u16*)mtx)[4 * i + j] << 0x10) | ((u16*)mtx)[16 + 4 * i + j]) * USHRT_MINV)

void HuMtxCatMoveL(s32 arg0, u16* arg1, s32 arg2) {
    s32 pad;
    Matrix4f sp18;
    Matrix4f sp58;

    HuMtxL2F(sp18, arg0);
    sp58[3][0] = PACK_MTX(arg1, 3, 0);
    sp58[3][1] = PACK_MTX(arg1, 3, 1);
    sp58[3][2] = PACK_MTX(arg1, 3, 2);
    HuMtxCatMoveF(sp18, sp58, sp18);
    HuMtxF2L(sp18, arg2);
}