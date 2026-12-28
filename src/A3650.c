// Maths library: matrices (HuMtxIdentF, HuMtxIdentL and HuMtxRotAxisVF).

#include "common.h"
#include "hu_geo.h"

// The matrix that changes nothing.
void HuMtxIdentF(Matrix4f m) {
    m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
    m[0][1] = m[0][2] = m[0][3] = m[1][0] = m[1][2] = m[1][3] = m[2][0] = m[2][1] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f;
}

// The matrix that changes nothing (fixed-point).
void HuMtxIdentL(HuMtxL *m) {
    m->int02 = m->int12 = m->int20 = m->int30 = m->frac00 = m->frac02 = m->frac10 = m->frac12 = m->frac20 = m->frac22 = m->frac30 = m->frac32 = 0;
    m->int00 = m->int22 = 0x10000;
    m->int10 = m->int32 = 1;
}

void sincosdf(f32 angle, f32 *sine, f32 *cosine);

// Turn around an axis, as a vector.
void HuMtxRotAxisVF(Matrix4f m, f32 angle, Vec3f *axis) {
    f32 s;
    f32 c;
    f32 xx;
    f32 yy;
    f32 zz;
    f32 xy;
    f32 yz;
    f32 zx;
    f32 t;
    Vec3f v;

    t = 1.0f / kmc_sqrtf(axis->x * axis->x + axis->y * axis->y + axis->z * axis->z);
    v.x = t * axis->x;
    v.y = t * axis->y;
    v.z = t * axis->z;
    xx = v.x * v.x;
    yy = v.y * v.y;
    zz = v.z * v.z;
    sincosdf(angle, &s, &c);
    t = 1.0f - c;
    xy = v.x * v.y * t;
    yz = v.y * v.z * t;
    zx = v.z * v.x * t;
    v.x *= s;
    v.y *= s;
    v.z *= s;
    m[0][0] = xx + (1.0f - xx) * c;
    m[2][1] = yz - v.x;
    m[1][2] = yz + v.x;
    m[1][1] = yy + (1.0f - yy) * c;
    m[2][0] = zx + v.y;
    m[0][2] = zx - v.y;
    m[2][2] = zz + (1.0f - zz) * c;
    m[1][0] = xy - v.z;
    m[0][1] = xy + v.z;
    m[0][3] = m[1][3] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}
