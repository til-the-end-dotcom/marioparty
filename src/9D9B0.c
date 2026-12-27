// Maths library: camera matrices (HuGuLookAtHiliteF).

#include "common.h"

#define SCALE_VEC(x, y, z, s) \
    ({                        \
        (x) *= (s);           \
        (y) *= (s);           \
        (z) *= (s);           \
    })

// View matrix of a camera, and the positions of the highlights of two lights (like guLookAtHiliteF).
void HuGuLookAtHiliteF(Matrix4f m, LookAt *l, Hilite *h, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp, f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2, s32 twidth, s32 theight) {
    f32 xLook;
    f32 yLook;
    f32 zLook;
    f32 xRight;
    f32 yRight;
    f32 zRight;
    f32 xHilite;
    f32 yHilite;
    f32 zHilite;
    f32 d;
    f32 len;

    xLook = xEye - xAt;
    yLook = yEye - yAt;
    zLook = zEye - zAt;
    len = 1.0f / kmc_sqrtf(xLook * xLook + yLook * yLook + zLook * zLook);
    SCALE_VEC(xLook, yLook, zLook, len);
    m[0][2] = xLook;
    m[1][2] = yLook;
    m[2][2] = zLook;
    m[3][2] = -(xEye * xLook + yEye * yLook + zEye * zLook);
    xRight = yUp * zLook - zUp * yLook;
    yRight = zUp * xLook - xUp * zLook;
    zRight = xUp * yLook - yUp * xLook;
    len = 1.0f / kmc_sqrtf(xRight * xRight + yRight * yRight + zRight * zRight);
    SCALE_VEC(xRight, yRight, zRight, len);
    m[0][0] = xRight;
    m[1][0] = yRight;
    m[2][0] = zRight;
    m[3][0] = -(xEye * xRight + yEye * yRight + zEye * zRight);
    xUp = yLook * zRight - zLook * yRight;
    yUp = zLook * xRight - xLook * zRight;
    zUp = xLook * yRight - yLook * xRight;
    len = 1.0f / kmc_sqrtf(xUp * xUp + yUp * yUp + zUp * zUp);
    SCALE_VEC(xUp, yUp, zUp, len);
    m[0][1] = xUp;
    m[1][1] = yUp;
    m[2][1] = zUp;
    m[3][1] = -(xEye * xUp + yEye * yUp + zEye * zUp);
    m[0][3] = m[1][3] = m[2][3] = 0.0f;
    m[3][3] = 1.0f;
    l->l[0].l.dir[0] = xRight * 127.0f;
    l->l[0].l.dir[1] = yRight * 127.0f;
    l->l[0].l.dir[2] = zRight * 127.0f;
    l->l[1].l.dir[0] = xUp * 127.0f;
    l->l[1].l.dir[1] = yUp * 127.0f;
    l->l[1].l.dir[2] = zUp * 127.0f;
    l->l[0].l.col[0] = 0;
    l->l[0].l.col[1] = 0;
    l->l[0].l.col[2] = 0;
    l->l[0].l.pad1 = 0;
    l->l[0].l.colc[0] = 0;
    l->l[0].l.colc[1] = 0;
    l->l[0].l.colc[2] = 0;
    l->l[0].l.pad2 = 0;
    l->l[1].l.col[0] = 0;
    l->l[1].l.col[1] = 0x80;
    l->l[1].l.col[2] = 0;
    l->l[1].l.pad1 = 0;
    l->l[1].l.colc[0] = 0;
    l->l[1].l.colc[1] = 0x80;
    l->l[1].l.colc[2] = 0;
    l->l[1].l.pad2 = 0;
    len = 1.0f / kmc_sqrtf(x1 * x1 + y1 * y1 + z1 * z1);
    SCALE_VEC(x1, y1, z1, len);
    xHilite = x1 + xLook;
    yHilite = y1 + yLook;
    zHilite = z1 + zLook;
    d = xHilite * xHilite + yHilite * yHilite + zHilite * zHilite;
    if (d > 0.01f) {
        d = 1.0f / kmc_sqrtf(d);
        xHilite *= d;
        yHilite *= d;
        zHilite *= d;
        h->h.x1 = (xHilite * xRight + yHilite * yRight + zHilite * zRight + 2.0f) * twidth * 2.0f;
        h->h.y1 = (xHilite * xUp + yHilite * yUp + zHilite * zUp + 2.0f) * theight * 2.0f;
    } else {
        h->h.x1 = twidth * 2.0f;
        h->h.y1 = theight * 2.0f;
    }
    len = 1.0f / kmc_sqrtf(x2 * x2 + y2 * y2 + z2 * z2);
    SCALE_VEC(x2, y2, z2, len);
    xHilite = x2 + xLook;
    yHilite = y2 + yLook;
    zHilite = z2 + zLook;
    d = xHilite * xHilite + yHilite * yHilite + zHilite * zHilite;
    if (d > 0.01f) {
        d = 1.0f / kmc_sqrtf(d);
        xHilite *= d;
        yHilite *= d;
        zHilite *= d;
        h->h.x2 = (xHilite * xRight + yHilite * yRight + zHilite * zRight + 2.0f) * twidth * 2.0f;
        h->h.y2 = (xHilite * xUp + yHilite * yUp + zHilite * zUp + 2.0f) * theight * 2.0f;
    } else {
        h->h.x2 = twidth * 2.0f;
        h->h.y2 = theight * 2.0f;
    }
}
