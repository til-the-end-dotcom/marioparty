#include "common.h"

f32 HuVecDot3F(Vec3f*, Vec3f*);

INCLUDE_ASM("asm/nonmatchings/1A2A0", HuMtxInverseAffineF);

s32 ColTriangleNearest(Vec3f* arg0, Vec3f* arg1, f32 arg2, Vec3f* arg3) {
    Vec3f sp18;
    Vec3f sp28;
    Vec3f sp38;
    Vec3f sp48;
    Vec3f sp58;
    Vec3f sp68;
    s32 var_v0;

    HuVecCopy3F(&sp18, arg0);
    HuVecSubtract(&sp28, &arg0[1], arg0);
    HuVecSubtract(&sp38, &arg0[2], arg0);
    HuVecCross(&sp48, &sp28, &sp38);
    HuVecSubtract(&sp58, arg1, arg0);
    ColTriangleNearestLocal(&sp18, &sp28, &sp38, &sp48, &sp58, &sp68);
    HuVecAdd(arg3, &sp68, &sp18);

    if (!(arg2 < HuVecDistance(arg3, arg1))) {
        var_v0 = 1;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}

INCLUDE_ASM("asm/nonmatchings/1A2A0", ColTriangleNearestLocal);

INCLUDE_ASM("asm/nonmatchings/1A2A0", ColQuadNearest);

void HuVecProject(Vec3f* arg0, Vec3f* arg1, Vec3f* arg2) {
    f32 temp_f20;

    temp_f20 = HuVecDot3F(arg0, arg1);
    HuVecMulScalar(arg2, temp_f20 / HuVecDot3F(arg0, arg0), arg0);
}
