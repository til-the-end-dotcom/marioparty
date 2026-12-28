// Maths library: projection matrices (HuGuFrustumVL).

#include "common.h"

void HuGuFrustumVF(f32 *m, void *p);

// HuGuFrustumL with the arguments in a structure.
void HuGuFrustumVL(void *m, void *p) {
    f32 mf[16];

    HuGuFrustumVF(mf, p);
    HuMtxF2L((f32 (*)[4]) mf, m);
}
