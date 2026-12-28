#include "common.h"

extern f32 sindfSignTbl[];
extern f32 HuMathRecipTblF[];
extern f32 sindfTbl[];
extern s32 cosdfSign;
extern f64 sindSignTbl[];
extern f64 HuMathEpsilon;
extern f64 sindTbl[];
extern f64 HuMathRecipTbl[];

f64 kmc_sqrt(f64);

f64 sindSeries(f64 arg0) {
    f64 sp10;
    f64 sp14;
    f64 sp18;
    f64 sp1C;
    s32 pad;
    f64 sp24;
    f64 sp28;
    s32 sp2C;
    s32 sp30;
    s32 sp34;
    s32 sp38;

    sp14 = 1.0;
    sp2C = 1;
    sp38 = 0;
    arg0 -= (s32) (arg0 * (1 / 360.0)) * 360;

    if (arg0 < 0) {
        arg0 += 360.0;
    }
    cosdfSign = ((arg0 < 90.0) || (arg0 > 270.0)) ? 1 : -1;

        if (arg0 > 180.0) {
        sp38 = 1;
        arg0 -= 180.0;
    }
    if (arg0 > 90.0) {
        arg0 = 180.0 - arg0;
    }
    sp28 = (s32) (arg0 + 0.5);
    sp24 = (arg0 - sp28) * (M_PI / 180.0);
    sp10 = sp18 =  sindTbl[(s32) sp28];
    sp1C = kmc_sqrt(1 - (sp18 * sp18));

    
    for (sp34 = 1, sp30 = 1; sp30 < 100; sp34++, sp30++) {
        sp14 = sp14 * sp24 * HuMathRecipTbl[sp30];
        if ((sp14 >= -HuMathEpsilon) && (sp14 <= HuMathEpsilon)) {
            break;
        }
        if (sp34 == 4) {
            sp34 = 0;
        }
        if (sp2C == 1) {
            sp10 += (sindSignTbl[sp34] > 0) ? (sp14 * sp1C) : (-sp14 * sp1C);
            sp2C = 0;
        } else {
            sp10 += (sindSignTbl[sp34] > 0) ? (sp14 * sp18) : (-sp14 * sp18);
            sp2C = 1;
        }
    }

    return (sp38 ? -sp10 : sp10);
}

f32 sindfSeries(f32 arg0) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp1C;
    s32 pad;
    f32 sp24;
    f32 sp28;
    s32 sp2C;
    s32 sp30;
    s32 sp34;
    s32 sp38;

    sp14 = 1.0f;
    sp2C = 1;
    sp38 = 0;
    arg0 -= (s32) (arg0 * (1 / 360.0f)) * 360.0f;

    if (arg0 < 0.0f) {
        arg0 += 360.0f;
    }
    cosdfSign = ((arg0 < 90.0f) || (arg0 > 270.0f)) ? 1 : -1;

        if (arg0 > 180.0f) {
        sp38 = !sp38;
        arg0 -= 180.0f;
    }
    if (arg0 > 90.0f) {
        arg0 = 180.0f - arg0;
    }
    sp28 = (s32) (arg0 + 0.5f);
    sp24 = (arg0 - sp28) * (f32)(M_PI / 180.0f);
    sp10 = sp18 =  sindfTbl[(s32) sp28];
    sp1C = kmc_sqrtf(1.0f - (sp18 * sp18));

    
    for (sp34 = 1, sp30 = 1; sp30 < 100; sp34++, sp30++) {
        sp14 = sp14 * sp24 * HuMathRecipTblF[sp30];
        if ((sp14 >= -1e-7f) && (sp14 <= 1e-7f)) {
            break;
        }
        if (sp34 == 4) {
            sp34 = 0;
        }
        if (sp2C == 1) {
            sp10 += (sindfSignTbl[sp34] > 0.0f) ? (sp14 * sp1C) : (-sp14 * sp1C);
            sp2C = 0;
        } else {
            sp10 += (sindfSignTbl[sp34] > 0.0f) ? (sp14 * sp18) : (-sp14 * sp18);
            sp2C = 1;
        }
    }

    return (sp38 ? -sp10 : sp10);
}