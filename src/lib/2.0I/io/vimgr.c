#include "common.h"
#include "lib/2.0I/os/osint.h"
#include "lib/2.0I/io/viint.h"

typedef struct {
    u32 active;
    OSThread *thread;
    OSMesgQueue *cmdQueue;
    OSMesgQueue *evtQueue;
    OSMesgQueue *acsQueue;
    s32 (*dma)(s32, u32, void *, u32);
    s32 (*edma)(OSPiHandle *, s32, u32, void *, u32);
} ViDevMgr_;

extern OSMesgQueue viEventQueue;
extern OSMesg viEventBuf[];
extern OSIoMesg viRetraceMsg;
extern OSIoMesg viCounterMsg;
extern OSThread viThread;
extern u64 viThreadStack[];
extern u16 viMgrRetraceCnt;

void viMgrMain(void *arg);

ViDevMgr_ __osViDevMgr = { 0, NULL, NULL, NULL, NULL, NULL, NULL };
u32 __additional_scanline = 0;

//TODO: import

void osCreateViManager(OSPri pri) {
    u32 savedMask;
    OSPri oldPri;
    OSPri myPri;

    if (__osViDevMgr.active) {
        return;
    }
    __osTimerServicesInit();
    __additional_scanline = 0;
    osCreateMesgQueue(&viEventQueue, viEventBuf, 5);
    viRetraceMsg.hdr.type = 13;
    viRetraceMsg.hdr.pri = 0;
    viRetraceMsg.hdr.retQueue = NULL;
    viCounterMsg.hdr.type = 14;
    viCounterMsg.hdr.pri = 0;
    viCounterMsg.hdr.retQueue = NULL;
    osSetEventMesg(7, &viEventQueue, &viRetraceMsg);
    osSetEventMesg(3, &viEventQueue, &viCounterMsg);
    oldPri = -1;
    myPri = osGetThreadPri(NULL);
    if (myPri < pri) {
        oldPri = myPri;
        osSetThreadPri(NULL, pri);
    }
    savedMask = __osDisableInt();
    __osViDevMgr.active = 1;
    __osViDevMgr.thread = &viThread;
    __osViDevMgr.cmdQueue = &viEventQueue;
    __osViDevMgr.evtQueue = &viEventQueue;
    __osViDevMgr.acsQueue = NULL;
    __osViDevMgr.dma = NULL;
    __osViDevMgr.edma = NULL;
    osCreateThread(&viThread, 0, viMgrMain, &__osViDevMgr, &viThreadStack[0x200], pri);
    __osViInit();
    osStartThread(&viThread);
    __osRestoreInt(savedMask);
    if (oldPri != -1) {
        osSetThreadPri(NULL, oldPri);
    }
}

void viMgrMain(void *arg) {
    __OSViContext *vc;
    ViDevMgr_ *dm;
    OSIoMesg *mb = NULL;
    s32 first = 0;
    u32 count;

    vc = __osViGetCurrentContext();
    viMgrRetraceCnt = vc->retraceCount;
    if (viMgrRetraceCnt == 0) {
        viMgrRetraceCnt = 1;
    }
    dm = (ViDevMgr_ *)arg;
    while (TRUE) {
        osRecvMesg(dm->evtQueue, (OSMesg *)&mb, OS_MESG_BLOCK);
        switch (mb->hdr.type) {
            case 13:
                __osViSwapContext();
                viMgrRetraceCnt--;
                if (!viMgrRetraceCnt) {
                    vc = __osViGetCurrentContext();
                    if (vc->msgq != NULL) {
                        osSendMesg(vc->msgq, vc->msg, OS_MESG_NOBLOCK);
                    }
                    viMgrRetraceCnt = vc->retraceCount;
                }
                __osViIntrCount++;
                if (first) {
                    count = osGetCount();
                    __osCurrentTime = count;
                    first = 0;
                }
                count = __osBaseCounter;
                __osBaseCounter = osGetCount();
                count = __osBaseCounter - count;
                __osCurrentTime = __osCurrentTime + count;
                break;
            case 14:
                __osTimerInterrupt();
                break;
        }
    }
}

// #include <macros.h>
// #include <PR/os_internal.h>
// #include <PR/rcp.h>
// #include "viint.h"
// #include "../os/osint.h"
 
// OSDevMgr __osViDevMgr = {0};
// static OSThread viThread;
// static unsigned char viThreadStack[OS_VIM_STACKSIZE] ALIGNED(16);
// static OSMesgQueue viEventQueue ALIGNED(8);
// static OSMesg viEventBuf[5] ALIGNED(8);
// static OSIoMesg viRetraceMsg ALIGNED(8);
// static OSIoMesg viCounterMsg ALIGNED(8);

// static void viMgrMain(void *arg);
// void osCreateViManager(OSPri pri)
// {
//     u32 savedMask;
//     OSPri myPri;
//     OSPri oldPri;

//     if (!__osViDevMgr.active) {
//         __osTimerServicesInit();
//         __additional_scanline = 0;
//         osCreateMesgQueue(&viEventQueue, viEventBuf, ARRLEN(viEventBuf));
//         viRetraceMsg.hdr.type = OS_MESG_TYPE_VRETRACE;
//         viRetraceMsg.hdr.pri = OS_MESG_PRI_NORMAL;
//         viRetraceMsg.hdr.retQueue = NULL;
//         viCounterMsg.hdr.type = OS_MESG_TYPE_COUNTER;
//         viCounterMsg.hdr.pri = OS_MESG_PRI_NORMAL;
//         viCounterMsg.hdr.retQueue = NULL;
//         osSetEventMesg(OS_EVENT_VI, &viEventQueue, &viRetraceMsg);
//         osSetEventMesg(OS_EVENT_COUNTER, &viEventQueue, &viCounterMsg);
//         oldPri = -1;
//         myPri = osGetThreadPri(NULL);

//         if (myPri < pri) {
//             oldPri = myPri;
//             osSetThreadPri(NULL, pri);
//         }

//         savedMask = __osDisableInt();
//         __osViDevMgr.active = TRUE;
//         __osViDevMgr.thread = &viThread;
//         __osViDevMgr.cmdQueue = &viEventQueue;
//         __osViDevMgr.evtQueue = &viEventQueue;
//         __osViDevMgr.acsQueue = NULL;
//         __osViDevMgr.dma = NULL;
//         __osViDevMgr.edma = NULL;
//         osCreateThread(&viThread, 0, viMgrMain, &__osViDevMgr, &viThreadStack[OS_VIM_STACKSIZE], pri);
//         __osViInit();
//         osStartThread(&viThread);
//         __osRestoreInt(savedMask);

//         if (oldPri != -1) {
//             osSetThreadPri(0, oldPri);
//         }
//     }
// }

// static void viMgrMain(void *arg) {
//     __OSViContext *vc;
//     OSDevMgr *dm;
//     OSIoMesg *mb;
//     static u16 retrace;
//     s32 first;
//     u32 count;

//     mb = NULL;
//     first = 0;
//     vc = __osViGetCurrentContext();
//     retrace = vc->retraceCount;
//     if (retrace == 0)
//         retrace = 1;
//     dm = (OSDevMgr *)arg;

//     while (TRUE) {
//         osRecvMesg(dm->evtQueue, (OSMesg)&mb, OS_MESG_BLOCK);
//         switch (mb->hdr.type) {
//             case OS_MESG_TYPE_VRETRACE:
//                 __osViSwapContext();
//                 retrace--;

//                 if (retrace == 0) {
//                     vc = __osViGetCurrentContext();
//                     if (vc->msgq != NULL)
//                         osSendMesg(vc->msgq, vc->msg, OS_MESG_NOBLOCK);
//                     retrace = vc->retraceCount;
//                 }

//                 __osViIntrCount++;
                
//                 if (first) {
//                     count = osGetCount();
//                     __osCurrentTime = count;
//                     first = 0;
//                 }

//                 count = __osBaseCounter;
//                 __osBaseCounter = osGetCount();
//                 count = __osBaseCounter - count;
//                 __osCurrentTime = __osCurrentTime + count;
//                 break;
//             case OS_MESG_TYPE_COUNTER:
//                 __osTimerInterrupt();
//                 break;
//         }
//     }
// }
