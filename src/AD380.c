// Maths library: matrix multiplied by another one (HuMtxCatRotF).

#include "common.h"

// dst = a * the 3 x 3 part of b (turn and size).
void HuMtxCatRotF(Matrix4f a, Matrix4f b, Matrix4f dst) {
    s32 i;
    s32 j;
    Matrix4f temp;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            temp[i][j] = a[i][0] * b[0][j] + a[i][1] * b[1][j] + a[i][2] * b[2][j];
        }
    }
        
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            dst[i][j] = temp[i][j];
        }

        dst[i][3] = a[i][3];
    }
}
