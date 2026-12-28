// Maths library: matrix multiplied by another one (HuMtxRotZCatSCF).

#include "common.h"

// dst = turn around z (from sine and cosine) * src. src and dst must not be the same matrix.
void HuMtxRotZCatSCF(Matrix4f src, Vec2f* rot, Matrix4f dst) {
    dst[0][0] = src[0][0] * rot->y + src[1][0] * rot->x;
    dst[0][1] = src[0][1] * rot->y + src[1][1] * rot->x;
    dst[0][2] = src[0][2] * rot->y + src[1][2] * rot->x;
    dst[0][3] = src[0][3] * rot->y + src[1][3] * rot->x;
    dst[1][0] = src[1][0] * rot->y - src[0][0] * rot->x;
    dst[1][1] = src[1][1] * rot->y - src[0][1] * rot->x;
    dst[1][2] = src[1][2] * rot->y - src[0][2] * rot->x;
    dst[1][3] = src[1][3] * rot->y - src[0][3] * rot->x;
    dst[2][0] = src[2][0];
    dst[2][1] = src[2][1];
    dst[2][2] = src[2][2];
    dst[2][3] = src[2][3];
    dst[3][0] = src[3][0];
    dst[3][1] = src[3][1];
    dst[3][2] = src[3][2];
    dst[3][3] = src[3][3];
}
