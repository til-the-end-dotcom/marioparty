// Maths library: projection matrices (HuGuPerspectiveF).

#include "common.h"

void sincosdf(f32 angle, f32 *sine, f32 *cosine);

// Projection with perspective, from the angle of the camera (like guPerspectiveF).
void HuGuPerspectiveF(Matrix4f m, u16 *perspNorm, f32 fovy, f32 aspect, f32 near, f32 far, f32 scale) {
    f32 a;
    f32 b;
    f32 c;
    f32 s;
    f32 co;

    sincosdf(fovy * 0.5f, &s, &co);
    a = co / s * scale;
    b = scale / (near - far);
    c = near + far;
    m[0][0] = a / aspect;
    m[1][1] = a;
    m[2][2] = c * b;
    m[2][3] = -scale;
    m[3][2] = 2.0f * near * far * b;
    m[0][1] = m[0][2] = m[0][3] = m[1][0] = m[1][2] = m[1][3] = m[2][0] = m[2][1] = m[3][0] = m[3][1] = m[3][3] = 0.0f;
    if (perspNorm != NULL) {
        if (c <= 2.0f) {
            *perspNorm = 0xFFFF;
        } else {
            *perspNorm = (u32) (131072.0f / c);
            if (*perspNorm == 0) {
                *perspNorm = 1;
            }
        }
    }
}
