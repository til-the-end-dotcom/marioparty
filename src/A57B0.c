// Maths library: matrices (HuMtxScaleVF).

#include "common.h"

// Size in the three directions, as a vector.
void HuMtxScaleVF(f32 *m, Vec3f *scale) {
    *m = scale->x;
    *(m + 5) = scale->y;
    *(m + 10) = scale->z;
    *(m + 15) = 1.0f;
    *(m + 1) = *(m + 2) = *(m + 3) = *(m + 4) = *(m + 6) = *(m + 7) = *(m + 8) = *(m + 9) = *(m + 11) = *(m + 12) = *(m + 13) = *(m + 14) = 0.0f;
}
