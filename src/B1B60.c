// Maths library: HuMathLogF.

#include "common.h"

extern f32 HuMathRecipTblF[];

// Natural logarithm, added up as a series.
f32 HuMathLogF(f32 x) {
    f32 whole;
    f32 power;
    f32 unused;
    f32 term;
    f32 sum;
    f32 ratio;
    f32 ratioSq;
    s32 i;

    if (x == 1.0f) {
        return 0.0f;
    }
    if (x < 0.5f) {
        return -HuMathLogF(1.0f / x);
    }
    sum = 1.0f;
    i = 3;
    whole = 0.0f;
    power = unused = term = 1.0f;

    while (x > M_Ef) {
        x *= 1/M_Ef;
        whole += 1.0f;
    }

    ratio = (x - 1.0f) / (x + 1.0f);
    ratioSq = ratio * ratio;

    for (; i < 100; i += 2) {
        power *= ratioSq;
        term = HuMathRecipTblF[i] * power;
        sum += term;
        if ((-1e-7f <= term) && (term <= 1e-7f)) {
            break;
        }
    }

    return (2.0f * ratio * sum) + whole;
}