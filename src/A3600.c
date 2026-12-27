// Maths library: projection matrices (HuGuPerspectiveVL).

#include "common.h"

void HuGuPerspectiveVF(f32 (*)[4], s32, s32);

// HuGuPerspectiveL with the arguments in a structure.
void HuGuPerspectiveVL(void *m, s32 perspNorm, s32 p) {
    f32 mf[4][4];
    HuGuPerspectiveVF((f32 (*)[4]) mf, perspNorm, p);
    HuMtxF2L((f32 (*)[4]) mf, m);
}
