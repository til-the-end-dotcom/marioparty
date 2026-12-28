// Maths library: vectors (HuVecDot3F and HuVecCross).

#include "common.h"

// Dot product.
f32 HuVecDot3F(Vec3f* a, Vec3f* b) {
    return (a->x * b->x) + (a->y * b->y) + (a->z * b->z);
}

// Cross product: dst = a x b.
void HuVecCross(Vec3f* dst, Vec3f* a, Vec3f* b) {
    dst->x = (a->y * b->z) - (a->z * b->y);
    dst->y = (a->z * b->x) - (a->x * b->z);
    dst->z = (a->x * b->y) - (a->y * b->x);
}