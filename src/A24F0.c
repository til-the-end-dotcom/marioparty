// Maths library: camera matrices (HuGuLookAtBasisVF).

#include "common.h"

void HuVecNormalize();

// View matrix of a camera. eye points to position, target and up. Also returns the three axes of the camera in basis.
void HuGuLookAtBasisVF(Matrix4f m, Vec3f *eye, Vec3f *basis) {
    HuVecSubtract(&basis[2], &eye[0], &eye[1]);
    HuVecNormalize(&basis[2]);
    HuVecCross(&basis[0], &eye[2], &basis[2]);
    HuVecNormalize(&basis[0]);
    HuVecCross(&basis[1], &basis[2], &basis[0]);
    HuVecNormalize(&basis[1]);
    m[0][0] = basis[0].x;
    m[1][0] = basis[0].y;
    m[2][0] = basis[0].z;
    m[3][0] = -(eye[0].x * basis[0].x + eye[0].y * basis[0].y + eye[0].z * basis[0].z);
    m[0][1] = basis[1].x;
    m[1][1] = basis[1].y;
    m[2][1] = basis[1].z;
    m[3][1] = -(eye[0].x * basis[1].x + eye[0].y * basis[1].y + eye[0].z * basis[1].z);
    m[0][2] = basis[2].x;
    m[1][2] = basis[2].y;
    m[2][2] = basis[2].z;
    m[3][2] = -(eye[0].x * basis[2].x + eye[0].y * basis[2].y + eye[0].z * basis[2].z);
    m[0][3] = m[1][3] = m[2][3] = 0.0f;
    m[3][3] = 1.0f;
}
