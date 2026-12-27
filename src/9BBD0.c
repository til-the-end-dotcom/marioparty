// C library of the compiler (KMC): kmc_asin and kmc_acos.

#include "common.h"

#define M_PI_2 1.57079632679489661923
#define DOMAIN 1

 //sizeof 0x10

/* a strip of sprites in the background that follows the camera */
typedef struct HuScrollBg {
    /* 0x00 */ s16 sprite;
    /* 0x04 */ f32 scaleX;
    /* 0x08 */ f32 scaleY;
    /* 0x0C */ f32 baseScaleX;
    /* 0x10 */ f32 baseScaleY;
    /* 0x14 */ f32 zoom;
    /* 0x18 */ f32 x;
    /* 0x1C */ f32 y;
    /* 0x20 */ Vec pos;
    /* 0x2C */ void (*draw)(struct HuScrollBg *);
    /* 0x30 */ HuCamera *cam;
} HuScrollBg;

extern s32 Hu3DHookFuncCreate(s32 arg0, void (*arg1)(Gfx **, s32, s32), u8 arg2);
extern void HuScrollBgCreate(s32 arg0, s16 arg1, void (*arg2)(HuScrollBg *), f32 arg3, Vec *arg4, Vec *arg5);

f64 _mathErrorSet(s32 type, char *name, f64 arg1, f64 arg2, f64 retval);
f64 kmc_asin(f64 x);
f64 kmc_atan2(f64 y, f64 x);
f64 kmc_acos(f64 x);
f64 sqrt(f64 value);

// Arcsine, in radians.
f64 kmc_asin(f64 x) {
    if (x > 1.0 || x < -1.0) {
        return _mathErrorSet(DOMAIN, "asin", x, 0.0, 0.0);
    }
    return kmc_atan2(x, sqrt(1.0 - x * x));
}

// Arccosine, in radians.
f64 kmc_acos(f64 x) {
    if (x > 1.0 || x < -1.0) {
        return _mathErrorSet(DOMAIN, "acos", x, 0.0, 0.0);
    }
    return M_PI_2 - kmc_asin(x);
}
