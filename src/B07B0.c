// Maths library: sine, cosine and arc tangent (cosdSeries).

#include "common.h"

f64 kmc_sqrt(f64);

extern f64 HuMathEpsilon;
extern f64 sindTbl[];
extern f64 HuMathRecipTbl[];

// Signs of the terms of the series.
f64 cosdSignTbl[] = { 1.0, 1.0, -1.0, -1.0, 1.0 };

// Cosine of an angle in degrees (f64), added up as a series.
f64 cosdSeries(f64 angle) {
    f64 sp10;
    f64 sp18;
    f64 sp20;
    f64 sp28;
    f64 pad; // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it.
    f64 sp38;
    f64 sp40;
    s32 sp48;
    s32 sp4C;
    s32 sp50;
    s32 sp54;

    sp18 = 1.0;
    sp48 = 1;
    sp54 = 0;
    angle -= ((s32) (angle * (1.0/360.0)) * 360);
    if (angle < 0.0) {
        angle += 360.0;
    }

    if ((angle > 90.0) && (angle < 270.0)) {
        sp54 = 1;
    }
    if (angle > 180.0) {
        angle -= 180.0;
    }
    if (angle > 90.0) {
        angle = 180.0 - angle;
    }
    sp40 = (s32) (angle + 0.5);
    sp38 = (angle - sp40) * (M_PI/180);
    sp20 = sindTbl[(s32) sp40];
    sp10 = sp28 = kmc_sqrt(1.0 - (sp20 * sp20));

    for (sp4C = 1, sp50 = 2; sp4C < 100; sp50++, sp4C++) {
        sp18 = sp18 * sp38 * HuMathRecipTbl[sp4C];
        
        if ((-HuMathEpsilon <= sp18) && (sp18 <= HuMathEpsilon)) {
            break;
        } 

        if (sp50 == 5) {
            sp50 = 1;
        }

        if (sp48 == 1) {
            sp10 += (cosdSignTbl[sp50] > 0.0) ? (sp18 * sp20) : (-sp18 * sp28);
            sp48 = 0;
        } else {
            sp10 += (cosdSignTbl[sp50] > 0.0) ? (sp18 * sp28) : (-sp18 * sp20);
            sp48 = 1;
        }
    }

    return sp54 ? -sp10 : sp10;
}