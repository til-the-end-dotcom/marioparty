// Maths library: matrices that turn and place a model (HuMtxPositionSCF).

#include "common.h"
#include "hu_geo.h"

// Turn (from sines and cosines), size and movement in one matrix.
void HuMtxPositionSCF(Matrix4f m, HuSinCos *rot, Vec3f *scalePtr, Vec3f *transPtr) {
    HuSinCos *x = &rot[0];
    HuSinCos *y = &rot[1];
    HuSinCos *z = &rot[2];
    Vec3f scale = *scalePtr;
    Vec3f trans = *transPtr;

    m[0][0] = scale.x * (y->c * z->c);
    m[0][1] = scale.y * (y->c * z->s);
    m[0][2] = scale.z * -y->s;
    m[0][3] = 0.0f;
    m[1][0] = scale.x * (x->s * y->s * z->c - x->c * z->s);
    m[1][1] = scale.y * (x->s * y->s * z->s + x->c * z->c);
    m[1][2] = scale.z * (x->s * y->c);
    m[1][3] = 0.0f;
    m[2][0] = scale.x * (x->c * y->s * z->c + x->s * z->s);
    m[2][1] = scale.y * (x->c * y->s * z->s - x->s * z->c);
    m[2][2] = scale.z * (x->c * y->c);
    m[2][3] = 0.0f;
    m[3][0] = trans.x;
    m[3][1] = trans.y;
    m[3][2] = trans.z;
    m[3][3] = 1.0f;
}
