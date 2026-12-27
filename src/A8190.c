// Maths library: matrix multiplied by another one (HuMtxRotXCatF).

#include "common.h"

void sincosdf(f32 angle, f32* sine, f32* cosine);

// dst = turn around x * src. src and dst must not be the same matrix.
void HuMtxRotXCatF(f32 *src, f32 angle, f32 *dst) {
    f32 s;
    f32 c;

    sincosdf(angle, &s, &c);
    *(dst + 4) = (*(src + 4) * c) + (*(src + 8) * s);
    *(dst + 5) = (*(src + 5) * c) + (*(src + 9) * s);
    *(dst + 6) = (*(src + 6) * c) + (*(src + 10) * s);
    *(dst + 7) = (*(src + 7) * c) + (*(src + 11) * s);
    *(dst + 8) = (*(src + 8) * c) - (*(src + 4) * s);
    *(dst + 9) = (*(src + 9) * c) - (*(src + 5) * s);
    *(dst + 10) = (*(src + 10) * c) - (*(src + 6) * s);
    *(dst + 11) = (*(src + 11) * c) - (*(src + 7) * s);
    *dst = *src;
    *(dst + 1) = *(src + 1);
    *(dst + 2) = *(src + 2);
    *(dst + 3) = *(src + 3);
    *(dst + 12) = *(src + 12);
    *(dst + 13) = *(src + 13);
    *(dst + 14) = *(src + 14);
    *(dst + 15) = *(src + 15);
}
