// C library of the compiler: absolute value.

#include "common.h"

// Absolute value.
s32 kmc_abs(s32 x) {
    return (x > 0) ? x : -x;
}
