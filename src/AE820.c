// Maths library: point multiplied by a matrix (HuMtxMulVec4L).

#include "common.h"

#define USHRT_MAX 0x10000
#define USHRT_MINV (f32)(1.0 / 0x10000)

// Vector of four numbers * matrix (fixed-point).
void HuMtxMulVec4L(u16* m, Vec4f* v, Vec4f* dst) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 w = v->w;

    dst->x = ((((m[0] << 0x10) | m[16]) * USHRT_MINV * x) 
        + (((m[4] << 0x10) | m[20]) * USHRT_MINV * y) 
        + (((m[8] << 0x10) | m[24]) * USHRT_MINV * z) 
        + (((m[12] << 0x10) | m[28]) * USHRT_MINV * w));
    dst->y = ((((m[1] << 0x10) | m[17]) * USHRT_MINV * x) 
        + (((m[5] << 0x10) | m[21]) * USHRT_MINV * y) 
        + (((m[9] << 0x10) | m[25]) * USHRT_MINV * z) 
        + (((m[13] << 0x10) | m[29]) * USHRT_MINV * w));
    dst->z = ((((m[2] << 0x10) | m[18]) * USHRT_MINV * x) 
        + (((m[6] << 0x10) | m[22]) * USHRT_MINV * y) 
        + (((m[10] << 0x10) | m[26]) * USHRT_MINV * z) 
        + (((m[14] << 0x10) | m[30]) * USHRT_MINV * w));
    dst->w = ((((m[3] << 0x10) | m[19]) * USHRT_MINV * x) 
        + (((m[7] << 0x10) | m[23]) * USHRT_MINV * y) 
        + (((m[11] << 0x10) | m[27]) * USHRT_MINV * z) 
        + (((m[15] << 0x10) | m[31]) * USHRT_MINV * w));
}
