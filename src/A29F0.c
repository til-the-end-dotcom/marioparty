// Maths library: camera matrices (HuGuLookAtVL).

#include "common.h"

void HuGuLookAtBasisVF(Matrix4f m, Vec3f *eye, Vec3f *basis);

// HuGuLookAtL with vectors.
void HuGuLookAtVL(void *m, s32 eye) {
    f32 mf[4][4];
    s32 basis[10];

    HuGuLookAtBasisVF((f32 (*)[4]) mf, eye, basis);
    HuMtxF2L((f32 (*)[4]) mf, m);
}
