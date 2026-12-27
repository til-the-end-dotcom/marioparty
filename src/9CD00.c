// Maths library: vectors (HuVecLenXYZ).

#include "common.h"

f32 HuVecSqLenXYZ(f32 x, f32 y, f32 z);

// Length of a vector.
f32 HuVecLenXYZ(f32 x, f32 y, f32 z) {
    return kmc_sqrtf(HuVecSqLenXYZ(x, y, z));
}
