// Nintendo 64 library (libultra): __osSetGlobalIntMask and osYieldThread.

#include "common.h"
#include "lib/2.0I/os/osint.h"

void __osSetGlobalIntMask(u32 mask) {
    register u32 saveMask = __osDisableInt();

    __OSGlobalIntMask |= mask;
    __osRestoreInt(saveMask);
}

void osYieldThread(void) {
    register u32 saveMask = __osDisableInt();

    __osRunningThread->state = OS_STATE_RUNNABLE;
    __osEnqueueAndYield(&__osRunQueue);
    __osRestoreInt(saveMask);
}
