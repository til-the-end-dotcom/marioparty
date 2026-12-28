// Nintendo 64 library (libultra): __osViGetCurrentContext.

#include "common.h"

extern s32 __osViCurr;

s32 __osViGetCurrentContext(void) {
    return __osViCurr;
}
