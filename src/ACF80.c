// Maths library: matrix multiplied by another one (HuMtxCatAffineF).

#include "common.h"

// dst = a * b. The last column of b counts as 0, 0, 0, 1.
void HuMtxCatAffineF(Matrix4f a, Matrix4f b, Matrix4f dst) {
    s32 i;
    s32 j;
    Matrix4f temp;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            temp[i][j] = a[i][0] * b[0][j] + a[i][1] * b[1][j] + a[i][2] * b[2][j] + a[i][3] * b[3][j];
        }
    }
        
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            dst[i][j] = temp[i][j];
        }

        dst[i][3] = a[i][3];
    }
}
