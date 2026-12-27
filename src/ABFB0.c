// Maths library: matrix multiplied by another one (HuMtxRotZCatSCL and HuMtxCatScaleF).

#include "common.h"
#include "hu_geo.h"

// dst = turn around z (from sine and cosine) * src (fixed-point).
void HuMtxRotZCatSCL(HuMtxL *src, HuSinCos *rot, HuMtxL *dst) {
    u32 *si;
    u32 *sf;
    u32 u1;
    u32 u2;
    s32 *di;
    s32 *df;
    s32 e1;
    s32 e2;
    Matrix4f a;
    Matrix4f b;

    dst->int30 = src->int30;
    dst->int32 = src->int32;
    dst->frac30 = src->frac30;
    dst->frac32 = src->frac32;
    si = (u32 *) &src->int00;
    sf = (u32 *) &src->frac00;
    u1 = (*si & 0xFFFF0000) | ((*sf >> 16) & 0xFFFF);
    u2 = ((*si++ << 16) & 0xFFFF0000) | (*sf++ & 0xFFFF);
    e1 = *(s32 *) &u1;
    e2 = *(s32 *) &u2;
    a[0][0] = e1 * (1.0f / 65536.0f);
    a[0][1] = e2 * (1.0f / 65536.0f);
    u1 = (*si & 0xFFFF0000) | ((*sf >> 16) & 0xFFFF);
    u2 = ((*si++ << 16) & 0xFFFF0000) | (*sf++ & 0xFFFF);
    e1 = *(s32 *) &u1;
    e2 = *(s32 *) &u2;
    a[0][2] = e1 * (1.0f / 65536.0f);
    a[0][3] = e2 * (1.0f / 65536.0f);
    u1 = (*si & 0xFFFF0000) | ((*sf >> 16) & 0xFFFF);
    u2 = ((*si++ << 16) & 0xFFFF0000) | (*sf++ & 0xFFFF);
    e1 = *(s32 *) &u1;
    e2 = *(s32 *) &u2;
    a[1][0] = e1 * (1.0f / 65536.0f);
    a[1][1] = e2 * (1.0f / 65536.0f);
    u1 = (*si & 0xFFFF0000) | ((*sf >> 16) & 0xFFFF);
    u2 = ((*si++ << 16) & 0xFFFF0000) | (*sf++ & 0xFFFF);
    e1 = *(s32 *) &u1;
    e2 = *(s32 *) &u2;
    a[1][2] = e1 * (1.0f / 65536.0f);
    a[1][3] = e2 * (1.0f / 65536.0f);
    u1 = (*si & 0xFFFF0000) | ((*sf >> 16) & 0xFFFF);
    u2 = ((*si++ << 16) & 0xFFFF0000) | (*sf++ & 0xFFFF);
    e1 = *(s32 *) &u1;
    e2 = *(s32 *) &u2;
    a[2][0] = e1 * (1.0f / 65536.0f);
    a[2][1] = e2 * (1.0f / 65536.0f);
    u1 = (*si & 0xFFFF0000) | ((*sf >> 16) & 0xFFFF);
    u2 = ((*si << 16) & 0xFFFF0000) | (*sf & 0xFFFF);
    e1 = *(s32 *) &u1;
    e2 = *(s32 *) &u2;
    a[2][2] = e1 * (1.0f / 65536.0f);
    a[2][3] = e2 * (1.0f / 65536.0f);
    b[0][0] = a[0][0] * rot->c + a[1][0] * rot->s;
    b[0][1] = a[0][1] * rot->c + a[1][1] * rot->s;
    b[0][2] = a[0][2] * rot->c + a[1][2] * rot->s;
    b[0][3] = a[0][3] * rot->c + a[1][3] * rot->s;
    b[1][0] = a[1][0] * rot->c - a[0][0] * rot->s;
    b[1][1] = a[1][1] * rot->c - a[0][1] * rot->s;
    b[1][2] = a[1][2] * rot->c - a[0][2] * rot->s;
    b[1][3] = a[1][3] * rot->c - a[0][3] * rot->s;
    b[2][0] = a[2][0];
    b[2][1] = a[2][1];
    b[2][2] = a[2][2];
    b[2][3] = a[2][3];
    di = &dst->int00;
    df = &dst->frac00;
    e1 = b[0][0] * 65536.0f;
    e2 = b[0][1] * 65536.0f;
    *di++ = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
    *df++ = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    e1 = b[0][2] * 65536.0f;
    e2 = b[0][3] * 65536.0f;
    *di++ = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
    *df++ = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    e1 = b[1][0] * 65536.0f;
    e2 = b[1][1] * 65536.0f;
    *di++ = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
    *df++ = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    e1 = b[1][2] * 65536.0f;
    e2 = b[1][3] * 65536.0f;
    *di++ = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
    *df++ = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    e1 = b[2][0] * 65536.0f;
    e2 = b[2][1] * 65536.0f;
    *di++ = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
    *df++ = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    e1 = b[2][2] * 65536.0f;
    e2 = b[2][3] * 65536.0f;
    *di = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
    *df = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
}

// dst = src * size.
void HuMtxCatScaleF(Matrix4f src, Vec3f *scale, Matrix4f dst) {
    s32 i;

    for (i = 0; i < 4; i++) {
        dst[i][0] = src[i][0] * scale->x;
        dst[i][1] = src[i][1] * scale->y;
        dst[i][2] = src[i][2] * scale->z;
        dst[i][3] = src[i][3];
    }
}
