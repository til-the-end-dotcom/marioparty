// Maths library: camera matrices (HuGuLookAtReflectL).

#include "common.h"

void HuGuLookAtReflectF(Matrix4f m, LookAt *l, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp);

// HuGuLookAtReflectF for a fixed-point matrix.
void HuGuLookAtReflectL(void *m, void *l, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp) {
    f32 mf[16];

    HuGuLookAtReflectF(mf, l, xEye, yEye, zEye, xAt, yAt, zAt, xUp, yUp, zUp);
    HuMtxF2L((f32 (*)[4]) mf, m);
}
