#include "common.h"

extern f32 HuMathExpHalfLimitF;
extern f32 HuMathRecipTblF[];
extern f64 HuMathEpsilon;

f64 HuMathPow(f64, f64);
f64 HuMathLog(f64);
f64 HuMathExp(f64);
f32 HuMathLogF(f32);
f32 HuMathExpF(f32);

f32 HuMathExpF(f32 arg0) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    s32 sp1C;
    s32 sp20;

    sp10 = 1e-7f;
    sp1C = 0;
    if (arg0 == 0.0f) {
        return 1.0f;
    }
    if (arg0 < 0.0f) {
        return 1.0f / HuMathExpF(-arg0);
    }

    while (arg0 > HuMathExpHalfLimitF) {
        arg0 *= 0.5f;
        sp1C++;
        sp10 *= 0.5f;
    }

    sp18 = 1.0f;
    for (sp20 = 1, sp14 = 1.0f; sp20 < 100; sp20++) {
        
        sp14 *= arg0 * HuMathRecipTblF[sp20];
        sp18 += sp14;
        if (sp14 <= sp10) {
            break;
        }
    }

    for (sp20 = 0; sp20 < sp1C; sp20++) {
        sp18 *= sp18;
    }
    return sp18;
}

// general power function?
f64 HuMathPow(f64 arg0, f64 arg1) {
    return HuMathExp(HuMathLog(arg0) * arg1);
}

// general power function?
f32 HuMathPowF(f32 arg0, f32 arg1) {
    return HuMathExpF(HuMathLogF(arg0) * arg1);
}

void HuMathEpsilonSet(s32 arg0) {
    HuMathEpsilon = HuMathPow(10.0, -(f64) arg0);
}