// Maths library: length of a vector. The library has most routines twice: F works on f32 matrices, L on the
// fixed-point matrices of the RSP. XYZ takes single numbers, V takes pointers to vectors, SC takes sine and cosine.

#include "common.h"

// Square of the length of a vector.
f32 HuVecSqLenXYZ(f32 x, f32 y, f32 z) {
    return (x * x) + (y * y) + (z * z);
}
