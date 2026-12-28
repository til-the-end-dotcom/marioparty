// Maths library: rotation matrices (HuMtxRotXSCL).

#include "common.h"
#include "hu_geo.h"

// Turn around the x axis, from sine and cosine (fixed-point).
void HuMtxRotXSCL(HuMtxL *m, HuSinCos *rot) {
    m->int22 = rot->c * 65536.0f;
    m->frac20 = -(m->int12 = rot->s * 65536.0f);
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
