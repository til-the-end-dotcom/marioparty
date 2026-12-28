// Maths library: matrix multiplied by another one (HuMtxCatTransF).

#include "common.h"

// dst = src * movement.
void HuMtxCatTransF(Matrix4f src, Vec3f* trans, Matrix4f dst) {
    s32 i;

    for (i = 0; i < 4; i++) {
        dst[i][0] = src[i][0] + src[i][3] * trans->x;
        dst[i][1] = src[i][1] + src[i][3] * trans->y;
        dst[i][2] = src[i][2] + src[i][3] * trans->z;
        dst[i][3] = src[i][3];
    }
}
