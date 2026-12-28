// Maths library: camera matrices (HuGuLookAtReflectVF).

#include "common.h"

void HuGuLookAtReflectBasisVF(void *m, LookAt *l, void *eye, Vec3f *basis);

// HuGuLookAtReflectF with vectors.
void HuGuLookAtReflectVF(s32 m, s32 l, s32 eye) {
    s32 basis[10];

    HuGuLookAtReflectBasisVF(m, l, eye, basis);
}
