// Maths library: point multiplied by a matrix (HuMtxMulVecPerspL).

#include "common.h"

#define USHRT_MAX 0x10000
#define USHRT_MINV (f32)(1.0 / 0x10000)
#define PACK_MTX(mtx, i, j) (((((u16*)mtx)[4 * i + j] << 0x10) | ((u16*)mtx)[16 + 4 * i + j]) * USHRT_MINV)

// Point * matrix, divided by w (fixed-point).
void HuMtxMulVecPerspL(Mtx* m, Vec3f* v, Vec3f* dst) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 wInv = 1.0f / ((PACK_MTX(m, 0, 3) * x) 
        + (PACK_MTX(m, 1, 3) * y) 
        + (PACK_MTX(m, 2, 3) * z) 
        + (PACK_MTX(m, 3, 3) ));

    dst->x = ((PACK_MTX(m, 0, 0) * x) 
        + (PACK_MTX(m, 1, 0) * y) 
        + (PACK_MTX(m, 2, 0) * z)
        + (PACK_MTX(m, 3, 0))) * wInv;
    dst->y = ((PACK_MTX(m, 0, 1) * x) 
        + (PACK_MTX(m, 1, 1) * y) 
        + (PACK_MTX(m, 2, 1) * z) 
        + (PACK_MTX(m, 3, 1))) * wInv;
    dst->z = ((PACK_MTX(m, 0, 2) * x) 
        + (PACK_MTX(m, 1, 2) * y) 
        + (PACK_MTX(m, 2, 2) * z) 
        + (PACK_MTX(m, 3, 2))) * wInv;
}