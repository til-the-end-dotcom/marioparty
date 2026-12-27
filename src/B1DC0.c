// Maths library: HuMathExp.

#include "common.h"

extern f64 HuMathEpsilon;
extern f64 HuMathRecipTbl[];

f64 HuMathExpHalfLimit = 0.0625;

// e to the power of x (f64), added up as a series.
f64 HuMathExp(f64 x) {
    f64 limit;
    f64 term;
    f64 sum;
    s32 halfNum;
    s32 i;

    limit = HuMathEpsilon;
    halfNum = 0;
    if (x == 0.0) {
        return 1.0;
    }
    if (x < 0.0) {
        return 1.0 / HuMathExp(-x);
    }

    while (x > HuMathExpHalfLimit) {
        x *= 0.5;
        halfNum++;
        limit *= 0.5;
    }
    sum = 1.0;
    i = 1;
    term = 1.0;

    for (; i < 100; i++) {
        term = term * (x * HuMathRecipTbl[i]);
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