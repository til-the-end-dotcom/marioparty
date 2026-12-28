// Maths library: vectors (HuVecGetLength3F).

#include "common.h"

f32 Vec3SqDistance(Vec3f*);

// Length of a vector.
f32 HuVecGetLength3F(Vec3f* v) {
    return kmc_sqrtf(Vec3SqDistance(v));
}
