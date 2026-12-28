// Maths library: sine, cosine and arc tangent (sincosd and sincosdf).

#include "common.h"

f64 sind(f64);
f64 kmc_sqrt(f64);

extern s32 cosdfSign; // cosdfSign (sign of root to use for cosf)
extern s32 cosdSign;

// Sine and cosine of an angle in degrees (f64).
void sincosd(f64 angle, f64* sine, f64* cosine) {
    f64 s = *sine = sind(angle);

    *cosine = kmc_sqrt(1.0 - (s * s)) * cosdSign;
}

/* Returns both sin (arg1) and cosf (arg2) based on angle (arg0) in degrees. */
// Sine and cosine of an angle in degrees.
void sincosdf(f32 angle, f32* sine, f32* cosine) {
    f32 s;

    s = *sine = sindf(angle);
    *cosine = kmc_sqrtf(1.0f - (s * s)) * cosdfSign; //
}