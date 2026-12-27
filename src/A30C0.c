// Maths library: projection matrices (HuGuOrthoVL).

#include "common.h"

void HuGuOrthoVF(f32 *m, void *p);

// HuGuOrthoL with the arguments in a structure.
void HuGuOrthoVL(void *m, void *p) {
    f32 mf[16];

    HuGuOrthoVF(mf, p);
    HuMtxF2L((f32 (*)[4]) mf, m);
}
