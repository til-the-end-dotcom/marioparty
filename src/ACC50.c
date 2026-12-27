// Maths library: matrix multiplied by another one (HuMtxCatTransL).

#include "common.h"

void HuMtxL2F(Matrix4f mf, void *m);
void HuMtxCatTransF(Matrix4f src, Vec3f* trans, Matrix4f dst);

// dst = src * movement (fixed-point).
void HuMtxCatTransL(u16 *src, Vec3f *trans, void *dst) {
    f32 mf[4][4];
    HuMtxL2F(mf, src);
    HuMtxCatTransF((f32 (*)[4]) mf, trans, (f32 (*)[4]) mf);
    HuMtxF2L((f32 (*)[4]) mf, dst);
}
