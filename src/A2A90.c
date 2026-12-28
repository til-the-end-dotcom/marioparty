// Maths library: camera matrices (HuGuLookAtReflectVL).

#include "common.h"

void HuGuLookAtReflectBasisVF(void *m, LookAt *l, void *eye, Vec3f *basis);

// HuGuLookAtReflectL with vectors.
void HuGuLookAtReflectVL(void *m, s32 l, s32 eye) {
    f32 mf[4][4];
    s32 basis[10];

    HuGuLookAtReflectBasisVF((f32 (*)[4]) mf, l, eye, basis);
    HuMtxF2L((f32 (*)[4]) mf, m);
}
