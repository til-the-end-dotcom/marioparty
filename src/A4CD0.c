// Maths library: rotation matrices (HuMtxRotYF, HuMtxRotYL and HuMtxRotYSCF).

#include "common.h"
#include "hu_geo.h"

void sincosdf(f32 angle, f32* sine, f32* cosine);

// Turn around the y axis.
void HuMtxRotYF(Matrix4f m, f32 angle) {
    sincosdf(angle, &m[2][0], &m[2][2]);
    m[0][2] = -m[2][0];
    m[0][0] = m[2][2];
    m[0][1] = m[0][3] = m[1][0] = m[1][2] = m[1][3] = m[2][1] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[1][1] = m[3][3] = 1.0f;
}

// Turn around the y axis (fixed-point).
void HuMtxRotYL(HuMtxL *m, f32 angle) {
    f32 s;
    f32 c;

    sincosdf(angle, &s, &c);
    m->int00 = c * 65536.0f;
    m->int02 = -(m->int20 = s * 65536.0f);
    m->frac00 = (m->int00 << 16) & 0xFFFF0000;
    m->frac02 = (m->int02 << 16) & 0xFFFF0000;
    m->int22 = m->int00 & 0xFFFF0000;
    m->frac20 = (m->int20 << 16) & 0xFFFF0000;
    m->frac22 = (m->int00 << 16) & 0xFFFF0000;
    m->int20 = m->int20 & 0xFFFF0000;
    m->int00 = m->int00 & 0xFFFF0000;
    m->int02 = m->int02 & 0xFFFF0000;
    m->int10 = m->int32 = 1;
    m->int12 = m->frac10 = m->frac12 = m->int30 = m->frac30 = m->frac32 = 0;
}

// Turn around the y axis, from sine and cosine.
void HuMtxRotYSCF(Matrix4f m, HuSinCos *rot) {
    m[0][0] = m[2][2] = rot->c;
    m[0][2] = -(m[2][0] = rot->s);
    m[1][1] = m[3][3] = 1.0f;
    m[0][1] = m[0][3] = m[1][0] = m[1][2] = m[1][3] = m[2][1] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f;
}
