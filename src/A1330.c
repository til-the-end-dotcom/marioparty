// Maths library: HuMathSignGet, HuMathSignEpsGet and HuMathSignNearGet.

#include "common.h"
#include "A1330.h"

// Sign of a number: -1, 0 or 1.
s32 HuMathSignGet(f32 x) {
    return x < 0.0f ? -1 : x > 0.0f;
}

// Sign of a number. Numbers up to eps from 0 count as 0.
s32 HuMathSignEpsGet(f32 x, f32 eps) {
    return x < -eps ? -1 : x > eps;
}

// Sign of a number. Very small numbers count as 0.
s32 HuMathSignNearGet(f32 x) {
    return x < -HuMathEpsilonF ? -1 : x > HuMathEpsilonF;
}
