// Maths library: matrices that turn and place a model (HuMtxPositionF).

#include "common.h"

void sincosdf(f32 angle, f32* sine, f32* cosine);

// Turn, size and movement in one matrix (like guPositionF).
void HuMtxPositionF(f32 *m, f32 rx, f32 ry, f32 rz, f32 scale, f32 x, f32 y, f32 z) {
    f32 sx;
    f32 cx;
    f32 sy;
    f32 cy;
    f32 sz;
    f32 cz;

    sincosdf(rx, &sx, &cx);
    sincosdf(ry, &sy, &cy);
    sincosdf(rz, &sz, &cz);
    *m = scale * (cy * cz);
    *(m + 1) = scale * (cy * sz);
    *(m + 2) = scale * -sy;
    *(m + 3) = 0;
    *(m + 4) = scale * ((sx * sy * cz) - (cx * sz));
    *(m + 5) = scale * ((sx * sy * sz) + (cx * cz));
    *(m + 6) = scale * (sx * cy);
    *(m + 7) = 0;
    *(m + 8) = scale * ((cx * sy * cz) + (sx * sz));
    *(m + 9) = scale * ((cx * sy * sz) - (sx * cz));
    *(m + 10) = scale * (cx * cy);
    *(m + 11) = 0;
    *(m + 12) = x;
    *(m + 13) = y;
    *(m + 14) = z;
    *(m + 15) = 1.0f;
}
