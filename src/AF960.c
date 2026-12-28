// Maths library: sine, cosine and arc tangent (cosd).

#include "common.h"

extern f64 HuMathEpsilon;
extern f64 sindTbl[];

// Cosine of an angle in degrees (f64).
f64 cosd(f64 angle) {
    f64 result;
    f64 angleDegrees;
    f64 angleError;
    f64 angleErrorSq;
    s32 inputInQuadrants23;

    inputInQuadrants23 = 0;
    angle = (angle > 0.0) ? angle : -angle;
    angle -= ((s32) (angle * (1.0/360.0)) * 360);
    if (angle > 270.0) {
        angle -= 270.0;
    } else if (angle > 90.0) {
        inputInQuadrants23 = 1;
        if (angle > 180.0) {
            angle = 270.0 - angle;
        } else {
            angle -= 90.0;
        }
    } else {
        angle = 90.0 - angle;
    }

    angleDegrees =  (s32) (angle + 0.5);
    angleError = (angle - angleDegrees) * (M_PI/180);
    angleErrorSq =  angleError * angleError;
    result = (sindTbl[(s32) angleDegrees] * (1.0 - (angleErrorSq * 0.125 * (angleErrorSq + 4.0)))) + (angleError * sindTbl[90 - (s32) angleDegrees]);

    
    return inputInQuadrants23 ? -result : result;
}