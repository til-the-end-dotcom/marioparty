// Maths library: camera matrices (HuGuLookAtHiliteVL).

#include "common.h"

void HuGuLookAtHiliteVF(s32 m, s32 l, void *arg2, void *arg3);

// HuGuLookAtHiliteL with the arguments in a structure.
void HuGuLookAtHiliteVL(void *m, s32 l, void *h, void *p) {
    f32 mf[4][4];
    HuGuLookAtHiliteVF(mf, l, h, p);
    HuMtxF2L((f32 (*)[4]) mf, m);
}
