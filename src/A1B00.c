// Maths library: vectors (HuVecMulScalar and HuVecAddScaled).

#include "common.h"

// dst = scale * src.
void HuVecMulScalar(Vec3f *dst, f32 scale, Vec3f *src) {
    dst->x = scale * src->x;
    dst->y = scale * src->y;
    dst->z = scale * src->z;
}

// dst = a + scale * b.
void HuVecAddScaled(Vec3f *dst, Vec3f *a, f32 scale, Vec3f *b) {
    dst->x = (f32) (a->x + (scale * b->x));
    dst->y = (f32) (a->y + (scale * b->y));
    dst->z = (f32) (a->z + (scale * b->z));
}
