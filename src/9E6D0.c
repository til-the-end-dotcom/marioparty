// Maths library: projection matrices (HuGuOrthoL).

#include "common.h"

void HuGuOrthoF(f32 *m, f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far, f32 scale);

// HuGuOrthoF for a fixed-point matrix.
void HuGuOrthoL(void *m, f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far, f32 scale) {
    f32 mf[16];

    HuGuOrthoF(mf, left, right, bottom, top, near, far, scale);
    HuMtxF2L((f32 (*)[4]) mf, m);
}
