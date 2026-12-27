// Maths library: vectors (HuVecNormalize, HuVecSqDistance and HuVecDistance).

#include "common.h"

// Gives a vector the length 1. HuVecNormalizeCheck is the version for vectors that may be 0.
void HuVecNormalize(Vec3f *v) {
    f32 scale;

    scale = 1.0f / kmc_sqrtf((v->x * v->x) + (v->y * v->y) + (v->z * v->z));
    v->x = (f32) (scale * v->x);
    v->y = (f32) (scale * v->y);
    v->z = (f32) (scale * v->z);
}

// Square of the distance between two points.
f32 HuVecSqDistance(Vec3f *a, Vec3f *b) {
    f32 dx;
    f32 dy;
    f32 dz;

    dx = a->x - b->x;
    dy = a->y - b->y;
    dz = a->z - b->z;
    return (dx * dx) + (dy * dy) + (dz * dz);
}

// Distance between two points.
f32 HuVecDistance(Vec3f *a, Vec3f *b) {
    f32 dx;
    f32 dy;
    f32 dz;

    dx = a->x - b->x;
    dy = a->y - b->y;
    dz = a->z - b->z;
    return kmc_sqrtf((dx * dx) + (dy * dy) + (dz * dz));
}
