// Maths library: projection matrices (HuGuPerspectiveL).

#include "common.h"

void HuGuPerspectiveF(Matrix4f m, u16 *perspNorm, f32 fovy, f32 aspect, f32 near, f32 far, f32 scale);

// HuGuPerspectiveF for a fixed-point matrix.
void HuGuPerspectiveL(void *m, u16 *perspNorm, f32 fovy, f32 aspect, f32 near, f32 far, f32 scale) {
    f32 mf[16];

    HuGuPerspectiveF(mf, perspNorm, fovy, aspect, near, far, scale);
    HuMtxF2L((f32 (*)[4]) mf, m);
}
