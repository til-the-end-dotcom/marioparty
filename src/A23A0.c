// Maths library: vectors (HuVecEqualCheck).

#include "common.h"
#include "A23A0.h"

// Are two vectors nearly the same?
s32 HuVecEqualCheck(Vec3f *a, Vec3f *b) {
    return a->x - b->x >= -HuMathEpsilonF && a->x - b->x <= HuMathEpsilonF && a->y - b->y >= -HuMathEpsilonF && a->y - b->y <= HuMathEpsilonF && a->z - b->z >= -HuMathEpsilonF && a->z - b->z <= HuMathEpsilonF;
}
