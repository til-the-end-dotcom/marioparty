// Maths library: rotation matrices (HuMtxRotYSCL).

#include "common.h"
#include "hu_geo.h"

// Turn around the y axis, from sine and cosine (fixed-point).
void HuMtxRotYSCL(HuMtxL *m, HuSinCos *rot) {
    m->int22 = rot->c * 65536.0f;
    m->int02 = -(m->int20 = rot->s * 65536.0f);
    m->int00 = m->int22 & 0xFFFF0000;
    m->frac00 = (m->int22 << 16) & 0xFFFF0000;
    m->frac02 = (m->int02 << 16) & 0xFFFF0000;
    m->frac20 = (m->int20 << 16) & 0xFFFF0000;
    m->frac22 = (m->int22 << 16) & 0xFFFF0000;
    m->int02 = m->int02 & 0xFFFF0000;
    m->int20 = m->int20 & 0xFFFF0000;
    m->int22 = m->int22 & 0xFFFF0000;
    m->int10 = m->int32 = 1;
    m->int12 = m->frac10 = m->frac12 = m->int30 = m->frac30 = m->frac32 = 0;
}
