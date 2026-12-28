// Maths library: HuMathLog.

#include "common.h"

extern f64 HuMathEpsilon;
extern f64 HuMathRecipTbl[];

// Natural logarithm (f64), added up as a series.
f64 HuMathLog(f64 x) {
    f64 whole;
    f64 power;
    f64 unused;
    f64 term;
    f64 sum;
    f64 ratio;
    f64 ratioSq;
    s32 i;

    if (x == 1.0) {
        return 0.0;
    }
    if (x < 0.5) {
        return -HuMathLog(1.0 / x);
    }
    sum = 1.0;
    i = 3;
    whole = 0;
    power = unused = term = 1.0;

    while (x > M_E) {
        x *= 1/M_E;
        whole += 1.0;
    }
    ratio = (x - 1.0) / (x + 1.0);
    ratioSq = ratio * ratio;

    for (;i < 100; i += 2) {
        power *= ratioSq;
        term = HuMathRecipTbl[i] * power;
        sum += term;

        if ((-HuMathEpsilon <= term) && (term <= HuMathEpsilon)) {
            break;
        }
    }

    return (2.0 * ratio * sum) + whole;
}