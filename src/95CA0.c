// Nintendo 64 library (libultra): __osAiDeviceBusy.

#include "common.h"

#include "PR/rcp.h"

s32 __osAiDeviceBusy(void) {
    s32 status = IO_READ(AI_STATUS_REG);

    if (status & AI_STATUS_FIFO_FULL) {
        return 1;
    }
    return 0;
}
