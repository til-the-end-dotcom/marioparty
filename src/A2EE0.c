// Maths library: projection matrices (HuGuOrthoVF).

#include "common.h"
#include "hu_geo.h"

// HuGuOrthoF with the arguments in a structure.
void HuGuOrthoVF(f32 *m, HuGuEdgeParam *p) {
    f32 xScale;
    f32 yScale;
    f32 zScale;

    xScale = p->scale / (p->right - p->left);
    yScale = p->scale / (p->top - p->bottom);
    zScale = p->scale / (p->far - p->near);
    *m = 2.0f * xScale;
    *(m + 5) = 2.0f * yScale;
    *(m + 10) = zScale * -2.0f;
    *(m + 12) = (p->left - p->right) * xScale;
    *(m + 13) = (p->bottom - p->top) * yScale;
    *(m + 14) = (p->near - p->far) * zScale;
    *(m + 15) = p->scale;
    *(m + 1) = *(m + 2) = *(m + 3) = *(m + 4) = *(m + 6) = *(m + 7) = *(m + 8) = *(m + 9) = *(m + 11) = 0.0f;
}
