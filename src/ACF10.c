// Maths library: matrix multiplied by another one (HuMtxCatL).

#include "common.h"

void HuMtxL2F(Matrix4f, void *);
void HuMtxCatF(Matrix4f a, Matrix4f b, Matrix4f dst);

// dst = ml1 * ml2 (fixed-point).
void HuMtxCatL(void *ml1, void *ml2, void *dst) {
    Matrix4f a;
    Matrix4f b;

    HuMtxL2F(a, ml1);
    HuMtxL2F(b, ml2);
    HuMtxCatF(a, b, a);
    HuMtxF2L(a, dst);
}
