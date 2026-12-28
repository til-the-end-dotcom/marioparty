// Maths library: matrices (HuMtxScaleVL).

#include "common.h"
#include "hu_geo.h"

// Size in the three directions, as a vector (fixed-point).
void HuMtxScaleVL(HuMtxL *m, Vec3f *scale) {
    s32 e1;
    s32 e2;
    s32 e3;

    e1 = (scale->x * 65536.0f);
    e2 = (scale->y * 65536.0f);
    e3 = (scale->z * 65536.0f);
    m->int00 = (e1 & 0xFFFF0000);
    m->int02 = 0;
    m->int10 = ((e2 >> 0x10) & 0xFFFF);
    m->int12 = 0;
    m->int20 = 0;
    m->int22 = (e3 & 0xFFFF0000);
    m->int30 = 0;
    m->int32 = 1;
    m->frac00 = ((e1 << 0x10) & 0xFFFF0000);
    m->frac02 = 0;
    m->frac10 = (e2 & 0xFFFF);
    m->frac12 = 0;
    m->frac20 = 0;
    m->frac22 = ((e3 << 0x10) & 0xFFFF0000);
    m->frac30 = 0;
    m->frac32 = 0;
}
