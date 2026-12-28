// Maths library: projection matrices (HuGuOrthoF).

#include "common.h"

// Projection without perspective (like guOrthoF).
void HuGuOrthoF(f32 *m, f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far, f32 scale) {
    f32 xScale;
    f32 yScale;
    f32 zScale;

    xScale = scale / (left - right);
    yScale = scale / (bottom - top);
    zScale = scale / (near - far);
    *m = xScale * -2.0f;
    *(m + 5) = yScale * -2.0f;
    *(m + 10) = 2.0f * zScale;
    *(m + 12) = (right + left) * xScale;
    *(m + 13) = (top + bottom) * yScale;
    *(m + 14) = (far + near) * zScale;
    *(m + 15) = scale;
    *(m + 1) = *(m + 2) = *(m + 3) = *(m + 4) = *(m + 6) = *(m + 7) = *(m + 8) = *(m + 9) = *(m + 11) = 0.0f;
}
