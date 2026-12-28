// C library of the compiler (KMC): sqrt, kmc_fsqrtf and strcmp.

#include "common.h"

int strcmp(const u8 *a, const u8 *b);

// Square root (f64), as a call.
f64 sqrt(f64 x) {
    return __builtin_fsqrt(x);
}

// Square root (f32), as a call. Unused in the game.
f32 kmc_fsqrtf(f32 x) {
    return __builtin_sqrtf(x);
}

// Compare two strings, a word at a time when both have the same alignment.
int strcmp(const u8 *a, const u8 *b) {
    int diff;
    int c;
    u32 wordA;
    u32 wordB;

    // The strings have different alignments: compare byte by byte.
    if (((u32)a - (u32)b) & 3) {
        for (;;) {
            c = *a++;
            diff = c - *b++;
            if ((diff != 0) | (c == 0)) {
                return diff;
            }
        }
    }

    while ((u32)a & 3) {
        c = *a++;
        diff = c - *b++;
        if ((diff != 0) | (c == 0)) {
            return diff;
        }
    }

    for (;;) {
        wordA = *(u32 *)a;
        a += 4;
        wordB = *(u32 *)b;
        b += 4;
        diff = wordA - wordB;
        if (diff != 0) {
            // Ignore the bytes after the terminator.
            if (!(wordA & 0xFF000000)) {
                diff = 0xFF000000;
            } else if (!(wordA & 0xFF0000)) {
                diff = 0xFFFF0000;
            } else if (!(wordA & 0xFF00)) {
                diff = 0xFFFFFF00;
            } else {
                return diff;
            }
            return (wordA & diff) - (wordB & diff);
        }
        if (!(s8)wordA || !(wordA & 0xFF00) || !(wordA & 0xFF0000) || !(wordA & 0xFF000000)) {
            return diff;
        }
    }
}
