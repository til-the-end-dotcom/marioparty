// Maths library: rotation matrices (HuMtxRotXYZVF).

#include "common.h"

void sincosdf(f32 angle, f32* sine, f32* cosine);

// Turn around x, then y, then z, as a vector.
void HuMtxRotXYZVF(f32 *m, Vec3f *rot) {
    f32 sx;
    f32 cx;
    f32 sy;
    f32 cy;
    f32 sz;
    f32 cz;

    sincosdf(rot->x, &sx, &cx);
    sincosdf(rot->y, &sy, &cy);
    sincosdf(rot->z, &sz, &cz);
    *m = cy * cz;
    *(m + 1) = cy * sz;
    *(m + 2) = -sy;
    *(m + 4) = (sx * sy * cz) - (cx * sz);
    *(m + 5) = (sx * sy * sz) + (cx * cz);
    *(m + 6) = sx * cy;
    *(m + 8) = (cx * sy * cz) + (sx * sz);
    *(m + 9) = (cx * sy * sz) - (sx * cz);
    *(m + 10) = cx * cy;
    *(m + 3) = *(m + 7) = *(m + 11) = *(m + 12) = *(m + 13) = *(m + 14) = 0.0f;
    *(m + 15) = 1.0f;
}
