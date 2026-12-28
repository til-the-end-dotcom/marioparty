// Maths library: matrices that turn and place a model (HuMtxPositionVF).

#include "common.h"

void sincosdf(f32 angle, f32* sine, f32* cosine);

// Turn, size and movement in one matrix.
void HuMtxPositionVF(f32 *m, Vec3f *rot, Vec3f *scale, Vec3f *trans) {
    f32 sx;
    f32 cx;
    f32 sy;
    f32 cy;
    f32 sz;
    f32 cz;

    sincosdf(rot->x, &sx, &cx);
    sincosdf(rot->y, &sy, &cy);
    sincosdf(rot->z, &sz, &cz);
    *m = scale->x * (cy * cz);
    *(m + 1) = scale->y * (cy * sz);
    *(m + 2) = scale->z * -sy;
    *(m + 3) = 0;
    *(m + 4) = scale->x * ((sx * sy * cz) - (cx * sz));
    *(m + 5) = scale->y * ((sx * sy * sz) + (cx * cz));
    *(m + 6) = scale->z * (sx * cy);
    *(m + 7) = 0;
    *(m + 8) = scale->x * ((cx * sy * cz) + (sx * sz));
    *(m + 9) = scale->y * ((cx * sy * sz) - (sx * cz));
    *(m + 10) = scale->z * (cx * cy);
    *(m + 11) = 0;
    *(m + 12) = trans->x;
    *(m + 13) = trans->y;
    *(m + 14) = trans->z;
    *(m + 15) = 1.0f;
}
