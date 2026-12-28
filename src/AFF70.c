// Maths library: sine, cosine and arc tangent (sindSeries and sindfSeries).

#include "common.h"

extern f32 HuMathRecipTblF[];
extern f32 sindfTbl[];
extern s32 cosdfSign;
extern f64 HuMathEpsilon;
extern f64 sindTbl[];
extern f64 HuMathRecipTbl[];

f64 kmc_sqrt(f64);

// Signs of the terms of the series.
f64 sindSignTbl[] = { 1.0, 1.0, -1.0, -1.0, 1.0, 0.0 };
f32 sindfSignTbl[] = { 1.0f, 1.0f, -1.0f, -1.0f, 1.0f };

// Sine of an angle in degrees (f64), added up as a series from the nearest whole degree until the terms are too small.
f64 sindSeries(f64 angle) {
    f64 result;
    f64 term;
    f64 s;
    f64 c;
    s32 pad; // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it.
    f64 angleError;
    f64 angleDegrees;
    s32 useCosine;
    s32 i;
    s32 signNo;
    s32 inputInQuadrants34;

    term = 1.0;
    useCosine = 1;
    inputInQuadrants34 = 0;
    angle -= (s32) (angle * (1 / 360.0)) * 360;

    if (angle < 0) {
        angle += 360.0;
    }
    cosdfSign = ((angle < 90.0) || (angle > 270.0)) ? 1 : -1;

        if (angle > 180.0) {
        inputInQuadrants34 = 1;
        angle -= 180.0;
    }
    if (angle > 90.0) {
        angle = 180.0 - angle;
    }
    angleDegrees = (s32) (angle + 0.5);
    angleError = (angle - angleDegrees) * (M_PI / 180.0);
    result = s =  sindTbl[(s32) angleDegrees];
    c = kmc_sqrt(1 - (s * s));

    
    for (signNo = 1, i = 1; i < 100; signNo++, i++) {
        term = term * angleError * HuMathRecipTbl[i];
        if ((term >= -HuMathEpsilon) && (term <= HuMathEpsilon)) {
            break;
        }
        if (signNo == 4) {
            signNo = 0;
        }
        if (useCosine == 1) {
            result += (sindSignTbl[signNo] > 0) ? (term * c) : (-term * c);
            useCosine = 0;
        } else {
            result += (sindSignTbl[signNo] > 0) ? (term * s) : (-term * s);
            useCosine = 1;
        }
    }

    return (inputInQuadrants34 ? -result : result);
}

// Sine of an angle in degrees, added up as a series.
f32 sindfSeries(f32 angle) {
    f32 result;
    f32 term;
    f32 s;
    f32 c;
    s32 pad; // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it.
    f32 angleError;
    f32 angleDegrees;
    s32 useCosine;
    s32 i;
    s32 signNo;
    s32 inputInQuadrants34;

    term = 1.0f;
    useCosine = 1;
    inputInQuadrants34 = 0;
    angle -= (s32) (angle * (1 / 360.0f)) * 360.0f;

    if (angle < 0.0f) {
        angle += 360.0f;
    }
    cosdfSign = ((angle < 90.0f) || (angle > 270.0f)) ? 1 : -1;

        if (angle > 180.0f) {
        inputInQuadrants34 = !inputInQuadrants34;
        angle -= 180.0f;
    }
    if (angle > 90.0f) {
        angle = 180.0f - angle;
    }
    angleDegrees = (s32) (angle + 0.5f);
    angleError = (angle - angleDegrees) * (f32)(M_PI / 180.0f);
    result = s =  sindfTbl[(s32) angleDegrees];
    c = kmc_sqrtf(1.0f - (s * s));

    
    for (signNo = 1, i = 1; i < 100; signNo++, i++) {
        term = term * angleError * HuMathRecipTblF[i];
        if ((term >= -1e-7f) && (term <= 1e-7f)) {
            break;
        }
        if (signNo == 4) {
            signNo = 0;
        }
        if (useCosine == 1) {
            result += (sindfSignTbl[signNo] > 0.0f) ? (term * c) : (-term * c);
            useCosine = 0;
        } else {
            result += (sindfSignTbl[signNo] > 0.0f) ? (term * s) : (-term * s);
            useCosine = 1;
        }
    }

    return (inputInQuadrants34 ? -result : result);
}