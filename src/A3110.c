// Maths library: projection matrices (HuGuFrustumVF).

#include "common.h"
#include "hu_geo.h"

// HuGuFrustumF with the arguments in a structure.
void HuGuFrustumVF(f32 *m, HuGuEdgeParam *p) {
    f32 xScale;
    f32 yScale;
    f32 zScale;
    f32 near2;

    xScale = p->scale / (p->right - p->left);
    yScale = p->scale / (p->top - p->bottom);
    zScale = p->scale / (p->far - p->near);
    near2 = p->near + p->near;
    *m = near2 * xScale;
    *(m + 5) = near2 * yScale;
    *(m + 8) = (p->right + p->left) * xScale;
    *(m + 9) = (p->top + p->bottom) * yScale;
    *(m + 10) = -(p->far + p->near) * zScale;
    *(m + 11) = -p->scale;
    *(m + 14) = -p->far * near2 * zScale;
    *(m + 1) = *(m + 2) = *(m + 3) = *(m + 4) = *(m + 6) = *(m + 7) = *(m + 12) = *(m + 13) = *(m + 15) = 0.0f;
}
