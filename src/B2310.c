// Maths library: HuMathExpHalfLimitFSet.

#include "common.h"

extern f32 HuMathExpHalfLimitF;

// Sets how small HuMathExpF makes x before it starts.
void HuMathExpHalfLimitFSet(f32 limit) {
    HuMathExpHalfLimitF = limit;
}