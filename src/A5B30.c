// Maths library: matrices (HuMtxTransVL).

#include "common.h"
#include "hu_geo.h"

// Movement, as a vector (fixed-point).
void HuMtxTransVL(HuMtxL *m, Vec3f *v) {
    s32 e1 = v->x * 65536.0f;
    s32 e2 = v->y * 65536.0f;
    s32 e3 = v->z * 65536.0f;

    m->int00 = 0x10000;
    m->int02 = 0;
    m->int10 = 1;
    m->int12 = 0;
    m->int20 = 0;
    m->int22 = 0x10000;
    m->int30 = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
    m->int32 = (e3 & 0xFFFF0000) | 1;
    m->frac00 = 0;
    m->frac02 = 0;
    m->frac10 = 0;
    m->frac12 = 0;
    m->frac20 = 0;
    m->frac22 = 0;
    m->frac30 = ((e1 << 16) & 0xFFFF0000) | (u16) e2;
    m->frac32 = (e3 << 16) & 0xFFFF0000;
}
