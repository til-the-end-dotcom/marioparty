// Maths library: matrix multiplied by another one (HuMtxRotXCatSCF, HuMtxRotXCatSCL and HuMtxRotYCatF).

#include "common.h"
#include "hu_geo.h"

void sincosdf(f32 angle, f32* sine, f32* cosine);

// dst = turn around x (from sine and cosine) * src. src and dst must not be the same matrix.
void HuMtxRotXCatSCF(f32 *src, HuSinCos *rot, f32 *dst) {
    *(dst + 4) = (*(src + 4) * rot->c) + (*(src + 8) * rot->s);
    *(dst + 5) = (*(src + 5) * rot->c) + (*(src + 9) * rot->s);
    *(dst + 6) = (*(src + 6) * rot->c) + (*(src + 10) * rot->s);
    *(dst + 7) = (*(src + 7) * rot->c) + (*(src + 11) * rot->s);
    *(dst + 8) = (*(src + 8) * rot->c) - (*(src + 4) * rot->s);
    *(dst + 9) = (*(src + 9) * rot->c) - (*(src + 5) * rot->s);
    *(dst + 10) = (*(src + 10) * rot->c) - (*(src + 6) * rot->s);
    *(dst + 11) = (*(src + 11) * rot->c) - (*(src + 7) * rot->s);
    *dst = *src;
    *(dst + 1) = *(src + 1);
    *(dst + 2) = *(src + 2);
    *(dst + 3) = *(src + 3);
    *(dst + 12) = *(src + 12);
    *(dst + 13) = *(src + 13);
    *(dst + 14) = *(src + 14);
    *(dst + 15) = *(src + 15);
}

// dst = turn around x (from sine and cosine) * src (fixed-point).
void HuMtxRotXCatSCL(HuMtxL *src, HuSinCos *rot, HuMtxL *dst) {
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
    b[1][0] = a[1][0] * rot->c + a[2][0] * rot->s;
    b[1][1] = a[1][1] * rot->c + a[2][1] * rot->s;
    b[1][2] = a[1][2] * rot->c + a[2][2] * rot->s;
    b[1][3] = a[1][3] * rot->c + a[2][3] * rot->s;
    b[2][0] = a[2][0] * rot->c - a[1][0] * rot->s;
    b[2][1] = a[2][1] * rot->c - a[1][1] * rot->s;
    b[2][2] = a[2][2] * rot->c - a[1][2] * rot->s;
    b[2][3] = a[2][3] * rot->c - a[1][3] * rot->s;
    b[0][0] = a[0][0];
    b[0][1] = a[0][1];
    b[0][2] = a[0][2];
    b[0][3] = a[0][3];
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

// dst = turn around y * src. src and dst must not be the same matrix.
void HuMtxRotYCatF(f32 *src, f32 angle, f32 *dst) {
    f32 s;
    f32 c;

    sincosdf(angle, &s, &c);
    *dst = (*src * c) - (*(src + 8) * s);
    *(dst + 1) = (*(src + 1) * c) - (*(src + 9) * s);
    *(dst + 2) = (*(src + 2) * c) - (*(src + 10) * s);
    *(dst + 3) = (*(src + 3) * c) - (*(src + 11) * s);
    *(dst + 8) = (*src * s) + (*(src + 8) * c);
    *(dst + 9) = (*(src + 1) * s) + (*(src + 9) * c);
    *(dst + 10) = (*(src + 2) * s) + (*(src + 10) * c);
    *(dst + 11) = (*(src + 3) * s) + (*(src + 11) * c);
    *(dst + 4) = *(src + 4);
    *(dst + 5) = *(src + 5);
    *(dst + 6) = *(src + 6);
    *(dst + 7) = *(src + 7);
    *(dst + 12) = *(src + 12);
    *(dst + 13) = *(src + 13);
    *(dst + 14) = *(src + 14);
    *(dst + 15) = *(src + 15);
}
