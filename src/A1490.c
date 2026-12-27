// Maths library: HuMathZeroEpsCheck.

#include "common.h"

// Is a number at most eps from 0?
s32 HuMathZeroEpsCheck(f32 x, f32 eps) {

    return (-eps <= x) && (x <= eps);
}
