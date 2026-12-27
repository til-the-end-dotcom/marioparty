// Maths library: vectors (HuVecDotXYZ and HuGuLookAtF).

#include "common.h"

// Dot product of two vectors.
f32 HuVecDotXYZ(f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2) {
    return (x1 * x2) + (y1 * y2) + (z1 * z2);
}

#define SCALE_VEC(x, y, z, s) \
    ({                        \
        (x) *= (s);           \
        (y) *= (s);           \
        (z) *= (s);           \
    })

// View matrix of a camera (like guLookAtF).
void HuGuLookAtF(f32 (*matrix)[4], f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp) {
    f32 xLook;
    f32 yLook;
    f32 zLook;
    f32 xRight;
    f32 yRight;
    f32 zRight;
    f32 len;

    xLook = xEye - xAt;
    yLook = yEye - yAt;
    zLook = zEye - zAt;
    len = 1.0f / kmc_sqrtf(xLook * xLook + yLook * yLook + zLook * zLook);
    SCALE_VEC(xLook, yLook, zLook, len);
    matrix[0][2] = xLook;
    matrix[1][2] = yLook;
    matrix[2][2] = zLook;
    matrix[3][2] = -(xEye * xLook + yEye * yLook + zEye * zLook);
    xRight = yUp * zLook - zUp * yLook;
    yRight = zUp * xLook - xUp * zLook;
    zRight = xUp * yLook - yUp * xLook;
    len = 1.0f / kmc_sqrtf(xRight * xRight + yRight * yRight + zRight * zRight);
    SCALE_VEC(xRight, yRight, zRight, len);
    matrix[0][0] = xRight;
    matrix[1][0] = yRight;
    matrix[2][0] = zRight;
    matrix[3][0] = -(xEye * xRight + yEye * yRight + zEye * zRight);
    xUp = yLook * zRight - zLook * yRight;
    yUp = zLook * xRight - xLook * zRight;
    zUp = xLook * yRight - yLook * xRight;
    len = 1.0f / kmc_sqrtf(xUp * xUp + yUp * yUp + zUp * zUp);
    SCALE_VEC(xUp, yUp, zUp, len);
    matrix[0][1] = xUp;
    matrix[1][1] = yUp;
    matrix[2][1] = zUp;
    matrix[3][1] = -(xEye * xUp + yEye * yUp + zEye * zUp);
    matrix[0][3] = matrix[1][3] = matrix[2][3] = 0.0f;
    matrix[3][3] = 1.0f;
}
