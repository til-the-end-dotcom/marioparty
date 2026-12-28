// Maths library: point multiplied by a matrix (HuMtxMulXYZF).

#include "common.h"

// Point * matrix.
void HuMtxMulXYZF(f32 *m, f32 x, f32 y, f32 z, f32 *xOut, f32 *yOut, f32 *zOut) {
    *xOut = (*m * x) + (*(m + 4) * y) + (*(m + 8) * z) + *(m + 12);
    *yOut = (*(m + 1) * x) + (*(m + 5) * y) + (*(m + 9) * z) + *(m + 13);
    *zOut = (*(m + 2) * x) + (*(m + 6) * y) + (*(m + 10) * z) + *(m + 14);
}
