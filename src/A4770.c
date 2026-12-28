// Maths library: rotation matrices (HuMtxRotXF, HuMtxRotXL and HuMtxRotXSCF).

#include "common.h"
#include "hu_geo.h"

void sincosdf(f32 angle, f32* sine, f32* cosine);

// Turn around the x axis.
void HuMtxRotXF(f32 *m, f32 angle) {
    sincosdf(angle, m + 6, m + 5);
    *(m + 9) = -*(m + 6);
    *(m + 10) = *(m + 5);
    *(m + 1) = *(m + 2) = *(m + 3) = *(m + 4) = *(m + 7) = *(m + 8) = *(m + 11) = *(m + 12) = *(m + 13) = *(m + 14) = 0.0f;
    *m = *(m + 15) = 1.0f;
}

// Turn around the x axis (fixed-point).
void HuMtxRotXL(HuMtxL *m, f32 angle) {
    f32 s;
    f32 c;

    sincosdf(angle, &s, &c);
    m->int22 = c * 65536.0f;
    m->frac20 = -(m->int12 = s * 65536.0f);
    m->int20 = (m->frac20 >> 16) & 0xFFFF;
    m->frac22 = (m->int22 << 16) & 0xFFFF0000;
    m->int10 = (m->int22 >> 16) & 0xFFFF;
    m->frac10 = m->int22 & 0xFFFF;
    m->frac12 = (m->int12 << 16) & 0xFFFF0000;
    m->int22 = m->int22 & 0xFFFF0000;
    m->frac20 = m->frac20 & 0xFFFF;
    m->int12 = m->int12 & 0xFFFF0000;
    m->int00 = 0x10000;
    m->int32 = 1;
    m->int02 = m->frac00 = m->frac02 = m->int30 = m->frac30 = m->frac32 = 0;
}

// Turn around the x axis, from sine and cosine.
void HuMtxRotXSCF(Matrix4f m, HuSinCos *rot) {
    m[0][0] = m[3][3] = 1.0f;
    m[2][1] = -(m[1][2] = rot->s);
    m[1][1] = m[2][2] = rot->c;
    m[0][1] = m[0][2] = m[0][3] = m[1][0] = m[1][3] = m[2][0] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f;
}
