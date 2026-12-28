// Maths library: vectors (Vec3SqDistance).

#include "common.h"

// Square of the length of a vector.
f32 Vec3SqDistance(Vec* v) {
    return (v->x * v->x) + (v->y * v->y) + (v->z * v->z);
}
