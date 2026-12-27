// Maths library: sine, cosine and arc tangent (sind).

#include "common.h"

extern f64 sindTbl[];
extern s32 cosdSign;
// Sine of an angle in degrees (f64). Also notes the sign of the cosine for sincosd.
f64 sind(f64 angle) {
    f64 result;
    f64 angleDegrees;
    f64 angleError;
    f64 angleErrorSq;
    s32 inputInQuadrants34 = FALSE;

    angle -= (s32) (angle * (1.0/360.0)) * 360;
    if (angle < 0.0) {
        angle += 360.0;
    }
    cosdSign = ((angle < 90.0) || (angle > 270.0)) ? 1 : -1;

    if (angle > 180.0) {
        inputInQuadrants34 = TRUE;
        angle -= 180.0;
    }
    if (angle > 90.0) {
        angle = 180.0 - angle;
    }

    angleDegrees = (s32) (angle + 0.5);
    angleError = (angle - angleDegrees) * (M_PI/180);
    angleErrorSq = angleError * angleError;
    result = sindTbl[(s32) angleDegrees] * (1.0 - (angleErrorSq * 0.125 * (angleErrorSq + 4.0))) + (angleError * sindTbl[90 - (s32) angleDegrees]);
    
    return inputInQuadrants34 ? -result : result;
}
