// Maths library: matrix multiplied by another one (HuMtxRotYCatSCF).

#include "common.h"
#include "hu_geo.h"

// dst = turn around y (from sine and cosine) * src. src and dst must not be the same matrix.
void HuMtxRotYCatSCF(f32 *src, HuSinCos *rot, f32 *dst) {
    *dst = (*src * rot->c) - (*(src + 8) * rot->s);
    *(dst + 1) = (*(src + 1) * rot->c) - (*(src + 9) * rot->s);
    *(dst + 2) = (*(src + 2) * rot->c) - (*(src + 10) * rot->s);
    *(dst + 3) = (*(src + 3) * rot->c) - (*(src + 11) * rot->s);
    *(dst + 8) = (*src * rot->s) + (*(src + 8) * rot->c);
    *(dst + 9) = (*(src + 1) * rot->s) + (*(src + 9) * rot->c);
    *(dst + 10) = (*(src + 2) * rot->s) + (*(src + 10) * rot->c);
    *(dst + 11) = (*(src + 3) * rot->s) + (*(src + 11) * rot->c);
    *(dst + 4) = *(src + 4);
    *(dst + 5) = *(src + 5);
    *(dst + 6) = *(src + 6);
    *(dst + 7) = *(src + 7);
    *(dst + 12) = *(src + 12);
    *(dst + 13) = *(src + 13);
    *(dst + 14) = *(src + 14);
    *(dst + 15) = *(src + 15);
}
