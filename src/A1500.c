// Maths library: HuMathZeroCheck.

#include "common.h"

extern f32 HuMathEpsilonF;

// Is a number nearly 0?
s32 HuMathZeroCheck(f32 x) {

    return (-HuMathEpsilonF <= x) && (x <= HuMathEpsilonF);
}
