// Maths library: sine, cosine and arc tangent (atan2rad, atan2d, atan2radf and atan2df).

#include "common.h"

extern f64 HuMathEpsilon;
extern f64 HuMathRecipTbl[];

// Angle of a direction in radians (f64), added up as a series.
f64 atan2rad(f64 y, f64 x) {
    f64 ratio;
    f64 ratioSq;
    f64 scale;
    f64 next;
    f64 term;
    f64 result;
    f64 step;
    s32 i;

    if (y == 0.0) {
        return (x > 0.0) ? 0.0 : M_PI;
    }

    if (x == 0.0) {
        return (y > 0.0) ? (M_PI/2) : -(M_PI/2);
    }
    ratio = y / x;
    if (ratio == 1.0) {
        return (y > 0.0) ? (M_PI/4) : -((M_PI*3)/4);
    }

    if (ratio == -1.0) {
        return (x > 0.0) ? -(M_PI/4) : ((M_PI*3)/4);
    }

    if ((ratio > 1.0) || (ratio < -1.0)) {
        result = atan2rad(x, y);
        if (x > 0.0) {
            return (M_PI/2) - result;
        } else {
            return (y > 0.0) ? ((M_PI/2) - result) : (-((M_PI*3)/2) - result);
        }
    }

    ratioSq = ratio * ratio;
    scale = 1.0 / (ratioSq + 1.0);
    step = ratioSq * scale;

    result = 1.0;
    i = 4;
    next = (2.0 * step) / 3.0;

    for (; i < 99; i += 2) {
        term = next;
        result += term;

        if ((term >= -HuMathEpsilon) && (term <= HuMathEpsilon)) {
            break;
        }

        next *= i * step * HuMathRecipTbl[i + 1];
    }

        result *= ratio * scale;
        return (x > 0.0) ? result : ((y > 0.0) ? (result + M_PI) : (result + -M_PI));    
}

// Angle of a direction in degrees (f64).
f64 atan2d(f64 y, f64 x) {
    return atan2rad(y, x) * (180/M_PI);
}

extern f32 HuMathRecipTblF[];

// Angle of a direction in radians, added up as a series.
f32 atan2radf(f32 y, f32 x) {
    f32 ratio;
    f32 ratioSq;
    f32 scale;
    f32 next;
    f32 term;
    f32 result;
    f32 step;
    s32 i;

    // vertical
    if (y == 0.0f) {
        return (x > 0.0f) ? 0.0f : PI_L;
    }

    // horizontal
    if (x == 0.0f) {
        return (y > 0.0f) ? PI_L/2 : -(PI_L/2);
    }

    ratio = y / x;

    // y == x
    if (ratio == 1.0f) {
        return (y > 0.0f) ? PI_L/4 : -(PI_L*3/4);
    }

    // y == -x
    if (ratio == -1.0f) {
        return (x > 0.0f) ? -(PI_L/4) : (PI_L*3/4);
    }

    // outside first/fourth double octants
    if ((ratio > 1.0f) || (ratio < -1.0f)) {
            result = atan2radf(x, y);
        if (x > 0.0f) {
            return (PI_L/2) - result;
        } else {        
            return (y > 0.0f) ? (PI_L/2 - result): (-(PI_L*3/2) - result);
        }
    }

    ratioSq = ratio * ratio;
    scale = 1.0f / (ratioSq + 1.0f);
    step = ratioSq * scale;

    result = 1.0f;
    i = 4;
    next = (2.0f * step) / 3.0f;

    for (; i < 99; i += 2) {
        term = next;
        result += term;

        if ((term >= -1e-7f) && (term <= 1e-7f)) {
            break;
        }

        next *= i * step * HuMathRecipTblF[i + 1];
    }

    result *= ratio * scale;

    return (x > 0.0f) ? result : ((y > 0.0f) ? (result + PI_L) : (result + -PI_L));
}

// Angle of a direction in degrees.
f32 atan2df(f32 y, f32 x) {
    return atan2radf(y, x) * (f32)(1.0f / M_DTOR);
}