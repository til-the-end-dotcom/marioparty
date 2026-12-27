// Maths library: vectors (HuVecNeg and HuVecAdd).

#include "common.h"

// dst = -src.
void HuVecNeg(Vec3f *dst, Vec3f *src) {
    dst->x = (f32) -src->x;
    dst->y = (f32) -src->y;
    dst->z = (f32) -src->z;
}

// dst = a + b.
void HuVecAdd(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}
