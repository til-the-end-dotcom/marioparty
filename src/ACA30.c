// Maths library: matrix multiplied by another one (HuMtxCatScaleL).

#include "common.h"

void HuMtxL2F(Matrix4f mf, void *m);
void HuMtxCatScaleF(Matrix4f src, Vec3f *scale, Matrix4f dst);

// dst = src * size (fixed-point).
void HuMtxCatScaleL(u16 *src, void *scale, void *dst) {
    f32 mf[4][4];
    HuMtxL2F(mf, src);
    HuMtxCatScaleF(mf, scale, mf);
    HuMtxF2L((f32 (*)[4]) mf, dst);
}
