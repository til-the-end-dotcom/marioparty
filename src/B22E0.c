// Maths library: HuMathExpHalfLimitSet.

#include "common.h"

extern f64 HuMathExpHalfLimit;

// Sets how small HuMathExp makes x before it starts.
void HuMathExpHalfLimitSet(f64 limit) {
    HuMathExpHalfLimit = limit;
}