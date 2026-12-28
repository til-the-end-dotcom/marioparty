// Maths library: rotation matrices (HuMtxRotZL and HuMtxRotZSCF).

#include "common.h"
#include "hu_geo.h"

void sincosdf(f32 angle, f32* sine, f32* cosine);

// Turn around the z axis (fixed-point).
void HuMtxRotZL(HuMtxL *m, f32 angle) {
    f32 s;
    f32 c;

    sincosdf(angle, &s, &c);
    m->int22 = c * 65536.0f;
    m->int32 = s * 65536.0f;
    m->int10 = (-m->int32 & 0xFFFF0000) | ((m->int22 >> 16) & 0xFFFF);
    m->frac10 = ((-m->int32 << 16) & 0xFFFF0000) | (m->int22 & 0xFFFF);
    m->int00 = (m->int22 & 0xFFFF0000) | ((m->int32 >> 16) & 0xFFFF);
    m->frac00 = ((m->int22 << 16) & 0xFFFF0000) | (m->int32 & 0xFFFF);
    m->int22 = 0x10000;
    m->int32 = 1;
    m->int02 = m->int12 = m->int20 = m->int30 = m->frac02 = m->frac12 = m->frac20 = m->frac22 = m->frac30 = m->frac32 = 0;
}

// Turn around the z axis, from sine and cosine.
void HuMtxRotZSCF(Matrix4f m, HuSinCos *rot) {
    m[0][0] = m[1][1] = rot->c;
    m[1][0] = -(m[0][1] = rot->s);
    m[2][2] = m[3][3] = 1.0f;
    m[0][2] = m[0][3] = m[1][2] = m[1][3] = m[2][0] = m[2][1] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f;
}
