// Maths library: camera matrices (HuGuLookAtL).

#include "common.h"

// View matrix of a camera (fixed-point).
void HuGuLookAtL(void *m, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp) {
    f32 mf[4][4];
    HuGuLookAtF((f32 (*)[4]) mf, xEye, yEye, zEye, xAt, yAt, zAt, xUp, yUp, zUp);
    HuMtxF2L((f32 (*)[4]) mf, m);
}
