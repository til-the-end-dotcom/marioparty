// Maths library: rotation matrices (HuMtxRotXYZSCF and HuMtxRotXYZSCL).

#include "common.h"
#include "hu_geo.h"

// Turn around x, then y, then z, from sines and cosines.
void HuMtxRotXYZSCF(f32 *m, HuSinCosXYZ *rot) {
    *m = rot->cy * rot->cz;
    *(m + 1) = rot->cy * rot->sz;
    *(m + 2) = -rot->sy;
    *(m + 4) = (rot->sx * rot->sy * rot->cz) - (rot->cx * rot->sz);
    *(m + 5) = (rot->sx * rot->sy * rot->sz) + (rot->cx * rot->cz);
    *(m + 6) = rot->sx * rot->cy;
    *(m + 8) = (rot->cx * rot->sy * rot->cz) + (rot->sx * rot->sz);
    *(m + 9) = (rot->cx * rot->sy * rot->sz) - (rot->sx * rot->cz);
    *(m + 10) = rot->cx * rot->cy;
    *(m + 3) = *(m + 7) = *(m + 11) = *(m + 12) = *(m + 13) = *(m + 14) = 0.0f;
    *(m + 15) = 1.0f;
}

// Turn around x, then y, then z, from sines and cosines (fixed-point).
void HuMtxRotXYZSCL(s16 *m, HuSinCosXYZ *rot) {
    s32 e1;
    s32 e2;

    e1 = rot->cy * rot->cz * 65536.0f;
    e2 = rot->cy * rot->sz * 65536.0f;
    m[0] = e1 >> 16;
    m[1] = e2 >> 16;
    m[16] = e1;
    m[17] = e2;
    e1 = -rot->sy * 65536.0f;
    m[2] = e1 >> 16;
    m[3] = 0;
    m[18] = e1;
    m[19] = 0;
    e1 = (rot->sx * rot->sy * rot->cz - rot->cx * rot->sz) * 65536.0f;
    e2 = (rot->sx * rot->sy * rot->sz + rot->cx * rot->cz) * 65536.0f;
    m[4] = e1 >> 16;
    m[5] = e2 >> 16;
    m[20] = e1;
    m[21] = e2;
    e1 = rot->sx * rot->cy * 65536.0f;
    m[6] = e1 >> 16;
    m[7] = 0;
    m[22] = e1;
    m[23] = 0;
    e1 = (rot->cx * rot->sy * rot->cz + rot->sx * rot->sz) * 65536.0f;
    e2 = (rot->cx * rot->sy * rot->sz - rot->sx * rot->cz) * 65536.0f;
    m[8] = e1 >> 16;
    m[9] = e2 >> 16;
    m[24] = e1;
    m[25] = e2;
    e1 = rot->cx * rot->cy * 65536.0f;
    m[10] = e1 >> 16;
    m[11] = 0;
    m[26] = e1;
    m[27] = 0;
    m[12] = 0;
    m[13] = 0;
    m[28] = 0;
    m[29] = 0;
    m[14] = 0;
    m[15] = 1;
    m[30] = 0;
    m[31] = 0;
}
