// C library of the compiler (KMC): _atanCordic, kmc_atan and kmc_atan2.

#include "common.h"

#define FIXED_ONE 1152921504606846976.0
#define M_PI_2 1.57079632679489661923
#define DOMAIN 1
#define CORDIC_STEPS 52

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

void _atanCordic(s64 startX, s64 y, f64 *angle);
f64 _mathErrorSet(s32 type, char *name, f64 arg1, f64 arg2, f64 retval);
f64 kmc_atan(f64 x);
f64 kmc_atan2(f64 y, f64 x);

s64 xldtobPows[] = {
    0xC90FDAA22168C00, 0x76B19C1586ED3C0, 0x3EB6EBF25901BA0, 0x1FD5BA9AAC2F6E0, 0xFFAADDB967EF50,
    0x7FF556EEA5D894, 0x3FFEAAB776E536, 0x1FFFD555BBBA97, 0xFFFFAAAADDDDB, 0x7FFFF55556EEF,
    0x3FFFFEAAAAB77, 0x1FFFFFD55555B, 0xFFFFFFAAAAAA, 0x7FFFFFF55555, 0x3FFFFFFEAAAA,
    0x1FFFFFFFD555, 0xFFFFFFFFAAA, 0x7FFFFFFFF55, 0x3FFFFFFFFEA, 0x1FFFFFFFFFD, 0xFFFFFFFFFF,
    0x7FFFFFFFFF, 0x3FFFFFFFFF, 0x1FFFFFFFFF, 0xFFFFFFFFF, 0x7FFFFFFFF, 0x3FFFFFFFF, 0x200000000,
    0x100000000, 0x80000000, 0x40000000, 0x20000000, 0x10000000, 0x8000000, 0x4000000, 0x2000000,
    0x1000000, 0x800000, 0x400000, 0x200000, 0x100000, 0x80000, 0x40000, 0x20000, 0x10000, 0x8000,
    0x4000, 0x2000, 0x1000, 0x800, 0x400, 0x200, 0x100, 0x80, 0x40, 0x20, 0x10, 8, 4, 2, 1, 0, 0
};

// Turns the vector (startX, y) onto the x axis and gives the angle that was needed
void _atanCordic(s64 startX, s64 y, f64 *angle) {
    s64 nextX;
    s64 x = startX;
    s64 sum = 0;
    s32 i;

    for (i = 0; i < CORDIC_STEPS; i++) {
        if (y >= 0) {
            nextX = x + (y >> i);
            y -= x >> i;
            sum += xldtobPows[i];
        } else {
            nextX = x - (y >> i);
            y += x >> i;
            sum -= xldtobPows[i];
        }
        x = nextX;
    }
    *angle = sum / FIXED_ONE;
}

// Arctangent, in radians.
f64 kmc_atan(f64 x) {
    s64 fixedX;
    s64 fixedY;
    f64 angle;
    s32 sign;

    if (x < 0.0) {
        x = -x;
        sign = -1;
    } else {
        sign = 1;
    }
    if (x > 1e-7) {
        if (x >= 1.0) {
            fixedY = 0x1000000000000000LL;
            fixedX = 1.0 / x * FIXED_ONE;
        } else {
            fixedX = 0x1000000000000000LL;
            fixedY = x * FIXED_ONE;
        }
        _atanCordic(fixedX, fixedY, &angle);
    } else {
        angle = x;
    }
    return sign < 0 ? -angle : angle;
}

// Angle of the point (x, y), in radians.
f64 kmc_atan2(f64 y, f64 x) {
    f64 angle;

    if (x == 0.0 && y == 0.0) {
        return _mathErrorSet(DOMAIN, "atan2", x, y, 0.0);
    }
    if (x == 0.0) {
        return y > 0.0 ? M_PI_2 : -M_PI_2;
    }
    angle = kmc_atan(y / x);
    if (x > 0.0) {
        return angle;
    }
    if (y == 0.0) {
        return M_PI;
    }
    if (y > 0.0) {
        return angle + M_PI;
    }
    return angle - M_PI;
}
