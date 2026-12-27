// Maths library: projection matrices (HuGuFrustumF).

#include "common.h"

// Projection with perspective, from the edges of the picture (like guFrustumF).
void HuGuFrustumF(f32 *m, f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far, f32 scale) {
    f32 xScale;
    f32 yScale;
    f32 zScale;
    f32 near2;

    xScale = scale / (right - left);
    yScale = scale / (top - bottom);
    zScale = scale / (far - near);
    near2 = 2.0f * near;
    *m = near2 * xScale;
    *(m + 5) = near2 * yScale;
    *(m + 8) = (right + left) * xScale;
    *(m + 9) = (top + bottom) * yScale;
    *(m + 10) = -(far + near) * zScale;
    *(m + 11) = -scale;
    *(m + 14) = -far * near2 * zScale;
    *(m + 1) = *(m + 2) = *(m + 3) = *(m + 4) = *(m + 6) = *(m + 7) = *(m + 12) = *(m + 13) = *(m + 15) = 0.0f;
}
