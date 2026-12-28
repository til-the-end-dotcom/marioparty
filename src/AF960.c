#include "common.h"

extern f64 HuMathEpsilon;
extern f64 sindTbl[];

f64 cosd(f64 arg0) {
    f64 sp0;
    f64 sp8;
    f64 sp10;
    f64 sp18;
    s32 sp20;

    sp20 = 0;
    arg0 = (arg0 > 0.0) ? arg0 : -arg0;
    arg0 -= ((s32) (arg0 * (1.0/360.0)) * 360);
    if (arg0 > 270.0) {
        arg0 -= 270.0;
    } else if (arg0 > 90.0) {
        sp20 = 1;
        if (arg0 > 180.0) {
            arg0 = 270.0 - arg0;
        } else {
            arg0 -= 90.0;
        }
    } else {
        arg0 = 90.0 - arg0;
    }

    sp8 =  (s32) (arg0 + 0.5);
    sp10 = (arg0 - sp8) * (M_PI/180);
    sp18 =  sp10 * sp10;
    sp0 = (sindTbl[(s32) sp8] * (1.0 - (sp18 * 0.125 * (sp18 + 4.0)))) + (sp10 * sindTbl[90 - (s32) sp8]);

    
    return sp20 ? -sp0 : sp0;
}