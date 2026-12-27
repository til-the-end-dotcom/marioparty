// Maths library: projection matrices (HuGuFrustumL).

#include "common.h"

void HuGuFrustumF(f32 *m, f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far, f32 scale);

// HuGuFrustumF for a fixed-point matrix.
void HuGuFrustumL(void *m, f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far, f32 scale) {
    f32 mf[16];

    HuGuFrustumF(mf, left, right, bottom, top, near, far, scale);
    HuMtxF2L((f32 (*)[4]) mf, m);
}
