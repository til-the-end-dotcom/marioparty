// Maths library: HuMathEqualEpsCheck.

#include "common.h"

s32 HuMathZeroEpsCheck(f32 x, f32 eps);

// Are two numbers at most eps apart?
s32 HuMathEqualEpsCheck(f32 a, f32 b, f32 eps) {
    return HuMathZeroEpsCheck(a - b, eps);
}
