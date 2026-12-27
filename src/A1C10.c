// Maths library: vectors (HuVecBlend and HuVecBlendV).

#include "common.h"
#include "hu_geo.h"

// dst = scaleA * a + scaleB * b.
void HuVecBlend(Vec3f *dst, f32 scaleA, Vec3f *a, f32 scaleB, Vec3f *b) {
    dst->x = (f32) ((scaleA * a->x) + (scaleB * b->x));
    dst->y = (f32) ((scaleA * a->y) + (scaleB * b->y));
    dst->z = (f32) ((scaleA * a->z) + (scaleB * b->z));
}

// HuVecBlend with the two factors in a structure.
void HuVecBlendV(Vec3f *dst, HuSinCos *scale, Vec3f *a, Vec3f *b) {
    dst->x = (f32) ((scale->s * a->x) + (scale->c * b->x));
    dst->y = (f32) ((scale->s * a->y) + (scale->c * b->y));
    dst->z = (f32) ((scale->s * a->z) + (scale->c * b->z));
}
