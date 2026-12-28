#include "common.h"

f32 Vec3SqDistance(Vec3f*);

f32 HuVecGetLength3F(Vec3f* arg0) {
    return kmc_sqrtf(Vec3SqDistance(arg0));
}
