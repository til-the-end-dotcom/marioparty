// Maths library: camera matrices (HuGuLookAtReflectF).

#include "common.h"

#define SCALE_VEC(x, y, z, s) \
    ({                        \
        (x) *= (s);           \
        (y) *= (s);           \
        (z) *= (s);           \
    })

// View matrix of a camera, and the two directions for reflections (like guLookAtReflectF).
void HuGuLookAtReflectF(Matrix4f m, LookAt *l, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp) {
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
}
