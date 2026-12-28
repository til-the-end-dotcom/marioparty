// Maths library: rotation matrices (HuMtxRotZF).

#include "common.h"

void sincosdf(f32 angle, f32* sine, f32* cosine);

// Turn around the z axis.
void HuMtxRotZF(f32 *m, f32 angle) {
    sincosdf(angle, m + 1, m);
    *(m + 4) = -*(m + 1);
    *(m + 5) = *m;
    *(m + 2) = *(m + 3) = *(m + 7) = *(m + 6) = *(m + 8) = *(m + 9) = *(m + 11) = *(m + 12) = *(m + 13) = *(m + 14) = 0.0f;
    *(m + 10) = *(m + 15) = 1.0f;
}
