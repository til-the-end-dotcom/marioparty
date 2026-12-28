// Maths library: matrices (HuMtxTransVF).

#include "common.h"

// Movement, as a vector.
void HuMtxTransVF(f32 *m, Vec3f *trans) {
    *(m + 12) = trans->x;
    *(m + 13) = trans->y;
    *(m + 14) = trans->z;
    *m = *(m + 5) = *(m + 10) = *(m + 15) = 1.0f;
    *(m + 1) = *(m + 2) = *(m + 3) = *(m + 4) = *(m + 6) = *(m + 7) = *(m + 8) = *(m + 9) = *(m + 11) = 0.0f;
}
