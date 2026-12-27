// Maths library: HuMathExpF, HuMathPow, HuMathPowF and HuMathEpsilonSet.

#include "common.h"

extern f32 HuMathRecipTblF[];
extern f64 HuMathEpsilon;

f64 HuMathPow(f64, f64);
f64 HuMathLog(f64);
f64 HuMathExp(f64);
f32 HuMathLogF(f32);
f32 HuMathExpF(f32);

f32 HuMathExpHalfLimitF = 0.0625f;

// e to the power of x, added up as a series. x is halved until it is small, and the result is squared as often.
f32 HuMathExpF(f32 x) {
    f32 limit;
    f32 term;
    f32 sum;
    s32 halfNum;
    s32 i;

    limit = 1e-7f;
    halfNum = 0;
    if (x == 0.0f) {
        return 1.0f;
    }
    if (x < 0.0f) {
        return 1.0f / HuMathExpF(-x);
    }

    while (x > HuMathExpHalfLimitF) {
        x *= 0.5f;
        halfNum++;
        limit *= 0.5f;
    }

    sum = 1.0f;
    for (i = 1, term = 1.0f; i < 100; i++) {
        
        term *= x * HuMathRecipTblF[i];
        sum += term;
        if (term <= limit) {
            break;
        }
    }

    for (i = 0; i < halfNum; i++) {
        sum *= sum;
    }
    return sum;
}

// x to the power of y (f64).
f64 HuMathPow(f64 x, f64 y) {
    return HuMathExp(HuMathLog(x) * y);
}

// x to the power of y.
f32 HuMathPowF(f32 x, f32 y) {
    return HuMathExpF(HuMathLogF(x) * y);
}

// Sets how exact the f64 series are, in digits after the point.
void HuMathEpsilonSet(s32 digitNum) {
    HuMathEpsilon = HuMathPow(10.0, -(f64) digitNum);
}