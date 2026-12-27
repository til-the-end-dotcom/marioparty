// Maths library: sine, cosine and arc tangent (cosdfSeries).

#include "common.h"

extern f32 HuMathRecipTblF[];
extern f32 sindfTbl[];
extern f32 sindfSignTbl[];
extern s32 cosdfSign;

// Signs of the terms of the series.
f32 cosdfSignTbl[] = { 1.0f, 1.0f, -1.0f, -1.0f, 1.0f };

// Cosine of an angle in degrees, added up as a series.
f32 cosdfSeries(f32 angle) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp1C;
    s32 pad; // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it.
    f32 sp24;
    f32 sp28;
    s32 sp2C;
    s32 sp30;
    s32 sp34;
    s32 sp38;

    sp14 = 1.0f;
    sp2C = 1;
    sp38 = 0;
    angle -= (s32) (angle * (1/360.0f)) * 360.0f;
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    if ((angle > 90.0f) && (angle < 270.0f)) {
        sp38 = 1;
    }
    if (angle > 180.0f) {
        angle -= 180.0f;
    }
    if (angle > 90.0f) {
        angle = 180.0f - angle;
    }

    sp28 = (s32) (angle + 0.5f);
    sp24 = (angle - sp28) * (PI_L/180);
    sp18 = sindfTbl[(s32) sp28];
    sp10 = sp1C = kmc_sqrtf(1.0f - (sp18 * sp18));

    for (sp30 = 1, sp34 = 2; sp30 < 100; sp34++, sp30++) {
        sp14 = sp14 * sp24 * HuMathRecipTblF[sp30];
        if ((sp14 >= -1e-7f) && (sp14 <= 1e-7f)) {
            break;
        }

        if (sp34 == 5) {
            sp34 = 1;
        }

        if (sp2C == 1) {
            sp10 += (cosdfSignTbl[sp34] > 0.0f) ? (sp14 * sp18) : (-sp14 * sp18);
            sp2C = 0;
        } else {
            sp10 += (cosdfSignTbl[sp34] > 0.0f) ? (sp14 * sp1C) : (-sp14 * sp1C) ;
            sp2C = 1;
        }
    }
    
    return (sp38 ? -sp10 : sp10);
}