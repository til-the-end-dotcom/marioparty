// Maths library: vectors (HuVecEqualEpsCheck).

#include "common.h"

// Are two vectors at most eps apart in every direction?
s32 HuVecEqualEpsCheck(Vec3f *a, Vec3f *b, f32 eps) {
    return a->x - b->x >= -eps && a->x - b->x <= eps && a->y - b->y >= -eps && a->y - b->y <= eps && a->z - b->z >= -eps && a->z - b->z <= eps;
}
