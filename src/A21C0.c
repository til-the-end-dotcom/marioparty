// Maths library: vectors (HuVecSameCheck).

#include "common.h"

// Are two vectors exactly the same?
s32 HuVecSameCheck(Vec3f *a, Vec3f *b) {

    return (a->x == b->x) && (a->y == b->y) && (a->z == b->z);
}
