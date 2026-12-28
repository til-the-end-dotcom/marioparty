// C library of the compiler (KMC): kmc_sqrt.

#include "common.h"

// Square root (f64).
f64 kmc_sqrt(f64 x) {
    return __builtin_fsqrt(x);
}
