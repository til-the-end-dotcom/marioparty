// Maths library: matrix multiplied by another one (HuMtxCatMoveF).

#include "common.h"

// dst = a * the last row of b (movement).
void HuMtxCatMoveF(Matrix4f a, Matrix4f b, Matrix4f dst) {
    s32 i;
    s32 j;
    Matrix4f temp;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            temp[i][j] = a[i][j] + a[i][3] * b[3][j];
        }
    }
        
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            dst[i][j] = temp[i][j];
        }

        dst[i][3] = a[i][3];
    }
}
