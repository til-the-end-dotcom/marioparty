// Maths library: vectors (HuVecNormalizeXYZ).

#include "common.h"

// Gives a vector the length 1.
void HuVecNormalizeXYZ(f32 *x, f32 *y, f32 *z) {
    f32 scale;

    scale = 1.0f / kmc_sqrtf((*x * *x) + (*y * *y) + (*z * *z));
    *x = *x * scale;
    *y = *y * scale;
    *z = *z * scale;
}
