// Nintendo 64 library (libultra): __osSiCreateAccessQueue, __osSiGetAccess and __osSiRelAccess.

#include "common.h"
#include "lib/2.0I/os/osint.h"
#include "lib/2.0I/io/siint.h"
#include "lib/2.0I/io/piint.h"

extern OSMesgQueue __osSiAccessQueue;
extern OSMesg siAccessBuf[];

u32 __osSiAccessQueueEnabled = 0;

void __osSiCreateAccessQueue(void) {
    __osSiAccessQueueEnabled = 1;
    osCreateMesgQueue(&__osSiAccessQueue, siAccessBuf, 1);
    osSendMesg(&__osSiAccessQueue, NULL, OS_MESG_NOBLOCK);
}

// Mario Party 2: osSiGetAccess
void __osSiGetAccess(void) {
    OSMesg dummyMesg;

    if (!__osSiAccessQueueEnabled) {
        __osSiCreateAccessQueue();
    }
    osRecvMesg(&__osSiAccessQueue, &dummyMesg, OS_MESG_BLOCK);
}

void __osSiRelAccess(void) {
    osSendMesg(&__osSiAccessQueue, NULL, OS_MESG_NOBLOCK);
}
