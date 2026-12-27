// Maths library: HuMathEqualCheck.

#include "common.h"

s32 HuMathZeroCheck(f32 x);

// Are two numbers nearly the same?
s32 HuMathEqualCheck(f32 a, f32 b) {
    return HuMathZeroCheck(a - b);
}
