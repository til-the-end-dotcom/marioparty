// Maths library: camera matrices (HuGuLookAtHiliteL).

#include "common.h"

void HuGuLookAtHiliteF(Matrix4f m, LookAt *l, Hilite *h, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp, f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2, s32 twidth, s32 theight);

// HuGuLookAtHiliteF for a fixed-point matrix.
void HuGuLookAtHiliteL(void *m, void *l, void *h, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp, f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2, s32 twidth, s32 theight) {
    f32 mf[16];

    HuGuLookAtHiliteF(mf, l, h, xEye, yEye, zEye, xAt, yAt, zAt, xUp, yUp, zUp, x1, y1, z1, x2, y2, z2, twidth, theight);
    HuMtxF2L((f32 (*)[4]) mf, m);
}
