// Maths library: vectors (HuVecSubtract).

#include "common.h"

// dst = a - b.
void HuVecSubtract(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}
