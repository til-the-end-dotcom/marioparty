// C library of the compiler (KMC): _mathErrorSet.

#include "common.h"

#define OVERFLOW 3
#define UNDERFLOW 4
#define EDOM 33
#define ERANGE 34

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

typedef struct MathException {
    /* 0x00 */ s32 type;
    /* 0x04 */ char *name;
    /* 0x08 */ f64 arg1;
    /* 0x10 */ f64 arg2;
    /* 0x18 */ f64 retval;
} MathException;

extern s32 Hu3DHookFuncCreate(s32 arg0, void (*arg1)(Gfx **, s32, s32), u8 arg2);
extern void HuScrollBgCreate(s32 arg0, s16 arg1, void (*arg2)(HuScrollBg *), f32 arg3, Vec *arg4, Vec *arg5);
extern s32 mathErrno;

s32 matherr(MathException *exception);
f64 _mathErrorSet(s32 type, char *name, f64 arg1, f64 arg2, f64 retval);

// Reports a wrong argument of a math function and returns the value to use.
f64 _mathErrorSet(s32 type, char *name, f64 arg1, f64 arg2, f64 retval) {
    MathException exception;

    exception.type = type;
    exception.name = name;
    exception.arg1 = arg1;
    exception.arg2 = arg2;
    exception.retval = retval;
    if (matherr(&exception) == 0) {
        mathErrno = (type == OVERFLOW || type == UNDERFLOW) ? ERANGE : EDOM;
    }
    return exception.retval;
}
