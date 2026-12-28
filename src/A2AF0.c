// Maths library: camera matrices (HuGuLookAtHiliteVF).

#include "common.h"
#include "hu_geo.h"

f32 Vec3SqDistance(Vec3f *v);
f32 HuVecDot3F(Vec3f *a, Vec3f *b);
void HuVecAddScaled(Vec3f *dst, Vec3f *a, f32 scale, Vec3f *b);

void HuGuLookAtReflectBasisVF(void *m, LookAt *l, void *eye, Vec3f *basis);

// HuGuLookAtHiliteF with the arguments in a structure.
void HuGuLookAtHiliteVF(s32 m, s32 l, Hilite *h, HuGuHiliteParam *p) {
    Vec3f basis[3];
    Vec3f v;
    f32 d;

    HuGuLookAtReflectBasisVF(m, l, p, basis);
    d = HuVecGetLength3F(&p->light1);
    HuVecAddScaled(&v, &basis[2], 1.0f / d, &p->light1);
    d = Vec3SqDistance(&v);
    if (d > 0.01f) {
        HuVecMulScalar(&v, 1.0f / kmc_sqrtf(d), &v);
        h->h.x1 = (HuVecDot3F(&v, &basis[0]) + 2.0f) * p->twidth * 2.0f;
        h->h.y1 = (HuVecDot3F(&v, &basis[1]) + 2.0f) * p->theight * 2.0f;
    } else {
        h->h.x1 = p->twidth * 2.0f;
        h->h.y1 = p->theight * 2.0f;
    }
    d = HuVecGetLength3F(&p->light2);
    HuVecAddScaled(&v, &basis[2], 1.0f / d, &p->light2);
    d = Vec3SqDistance(&v);
    if (d > 0.01f) {
        HuVecMulScalar(&v, 1.0f / kmc_sqrtf(d), &v);
        h->h.x2 = (HuVecDot3F(&v, &basis[0]) + 2.0f) * p->twidth * 2.0f;
        h->h.y2 = (HuVecDot3F(&v, &basis[1]) + 2.0f) * p->theight * 2.0f;
    } else {
        h->h.x2 = p->twidth * 2.0f;
        h->h.y2 = p->theight * 2.0f;
    }
}
