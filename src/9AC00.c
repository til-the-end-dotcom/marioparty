// Nintendo 64 library (libultra): __osResetGlobalIntMask.

#include "common.h"
#include "lib/2.0I/os/osint.h"

void __osResetGlobalIntMask(u32 mask);

void __osResetGlobalIntMask(u32 mask) {
    register u32 saveMask = __osDisableInt();

    __OSGlobalIntMask &= ~(mask & ~0x401);
    __osRestoreInt(saveMask);
}
