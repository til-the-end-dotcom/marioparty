#include "common.h"

f64 sind(f64);
f64 kmc_sqrt(f64);
f32 sindf(f32); // sin
f32 kmc_sqrtf(f32); // sqrt

extern s32 cosdfSign; // cosdfSign (sign of root to use for cosf)
extern s32 cosdSign;

void sincosd(f64 arg0, f64* arg1, f64* arg2) {
    f64 sp10 = *arg1 = sind(arg0);

    *arg2 = kmc_sqrt(1.0 - (sp10 * sp10)) * cosdSign;
}

/* Returns both sin (arg1) and cosf (arg2) based on angle (arg0) in degrees. */
void sincosdf(f32 arg0, f32* arg1, f32* arg2) {
    f32 sp10;

    sp10 = *arg1 = sindf(arg0);
    *arg2 = kmc_sqrtf(1.0f - (sp10 * sp10)) * cosdfSign; //
}