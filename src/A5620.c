// Maths library: rotation matrices (HuMtxRotZSCL).

#include "common.h"
#include "hu_geo.h"

// Turn around the z axis, from sine and cosine (fixed-point).
void HuMtxRotZSCL(HuMtxL *m, HuSinCos *rot) {
    m->int22 = rot->c * 65536.0f;
    m->int32 = rot->s * 65536.0f;
    m->int10 = (-m->int32 & 0xFFFF0000) | ((m->int22 >> 16) & 0xFFFF);
    m->frac10 = ((-m->int32 << 16) & 0xFFFF0000) | (m->int22 & 0xFFFF);
    m->int00 = (m->int22 & 0xFFFF0000) | ((m->int32 >> 16) & 0xFFFF);
    m->frac00 = ((m->int22 << 16) & 0xFFFF0000) | (m->int32 & 0xFFFF);
    m->int22 = 0x10000;
    m->int32 = 1;
    m->int02 = m->int12 = m->int20 = m->int30 = m->frac02 = m->frac12 = m->frac20 = m->frac22 = m->frac30 = m->frac32 = 0;
}
