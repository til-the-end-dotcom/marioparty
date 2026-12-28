// The graphics thread: runs the queued display lists and swaps the frame buffers.
// Mario Party 2: part of 1D0B0.c.

#include "engine/siman.h"
#include "PR/gu.h"
#include "engine/graphics.h"

typedef struct {
    /* 0x00 */ s32 dl;
    /* 0x04 */ u16 ucodeNo;
    /* 0x08 */ s32 flags; // 1: last task of the frame
    /* 0x0C */ OSMesgQueue *doneMesgQ;
    /* 0x10 */ s32 doneMesg; // sent to doneMesgQ after the task
} graphicsMessage; // sizeof 0x14

typedef struct combinedStruct {
    OSTask task;
    OSMesgQueue mesgQueue;
} swapChainTaskQueue;

extern swapChainTaskQueue swapChainTask;
extern OSThread swapChainThread;
extern u8 swapChainStack[];

extern graphicsMessage gMesgRingBuffer[0x20];
extern s16 ringBufferIndex;

extern void **frameBufferPool;
extern u16 frameBufferCount;
extern u16 frameBufferSegmentID;

extern u64 *gThreadOutStackSize;
extern u64 *gThreadYieldStack;
extern u64 *gThreadOutStack;
extern u64 *gThread3Stack;

extern u8 rspBootAddressStart;
extern u8 rspBootAddressEnd;
extern Gfx gTaskDataPointers[];

extern s32 HuGfxThreadCnt;
extern void *nextFrameBuffer;
extern void *currFrameBuffer;

extern s32 *gUCodeAddresses;
extern u32 HuGfxMinRetraces; // Least number of retraces for each frame.


extern OSMesgQueue gSwapChainMesgQueue;
extern void* gSwapChainInitMesg;
extern s16 gSwapChainMesgTotal;

extern OSMesgQueue gMesgQueue;
extern void* gMesgQueueInitMesg;

extern u32 nnRetraceCount; // Unk
extern OSMesgQueue HuSchedTaskMesgQ; // Another system's message queue

/* Initialize Graphics SwapChain */
// Set up the graphics task and queues and start the graphics thread.
void HuGfxInit(void **frameBuffers, s32 bufferCount, s32 segment, u64 **stacks, s32 *ucodeTable) {
    HuGfxFrameBufferSet(frameBuffers, bufferCount, segment);
    HuGfxStackSet(stacks);
    HuGfxUcodeTableSet(ucodeTable);
    HuGfxFrameRetraceSet(0);

    swapChainTask.mesgQueue.mtqueue = (OSThread*) &gMesgQueue;
    swapChainTask.task.t.type = 1;
    swapChainTask.task.t.flags = 2;
    swapChainTask.task.t.ucode_boot = (u64*) &rspBootAddressStart;
    swapChainTask.task.t.ucode_boot_size = &rspBootAddressEnd - &rspBootAddressStart;
    swapChainTask.task.t.ucode_size = 0x1000;
    swapChainTask.task.t.ucode_data_size = 0x800;
    swapChainTask.task.t.dram_stack_size = 0x400;
    swapChainTask.task.t.data_ptr = (u64*) &gTaskDataPointers;
    swapChainTask.task.t.data_size = 2;
    swapChainTask.task.t.yield_data_size = 0xC00;

    gSwapChainMesgTotal = 0;
    ringBufferIndex = 0;
    HuGfxThreadCnt = 0;
    nextFrameBuffer = 0;
    currFrameBuffer = 0;
    osCreateMesgQueue(&gSwapChainMesgQueue, &gSwapChainInitMesg, 0x20);
    osCreateMesgQueue(&gMesgQueue, &gMesgQueueInitMesg, 8);
    osCreateThread(&swapChainThread, 0x10, &HuGfxThreadProc, NULL, &swapChainStack, 0x64);
    osStartThread(&swapChainThread);
}

/* Retrieve available frame buffer (triple buffering?) */
// A frame buffer that is neither on screen nor about to be, or NULL.
void *HuGfxFreeFrameBufferGet(void) {
    void *current;
    void *next;
    void *fBuffer;
    s16 i;

    current = osViGetCurrentFramebuffer();
    next = osViGetNextFramebuffer();
    
    for (i = 0; i < frameBufferCount; i++) {
        fBuffer = frameBufferPool[i];
        if (fBuffer != current) {
            if (fBuffer != next) {
                return fBuffer;
            }
        }
    }
    return NULL;
}

/* Swap Chain Loop */
// Graphics thread: wait for enough retraces, run the queued tasks, swap buffers. A message on the second queue is the reset button: the thread then stops for good.
// GOTO-REVIEW: waits for enough frames. Tried: a do loop, which gives other code.
void HuGfxThreadProc(void* unused) {
    SchedClient client;
    OSMesgQueue mesgQueue;
    OSMesg mesgBuf[8];
    graphicsMessage* recvdMesg;
    void* pAvailableFrameBuffer; // available frameBuffer
    s32 lastRetrace;
    u32 i;

    swapChainTaskQueue *pSwapChain;
    OSTask *pTask;

    recvdMesg = NULL;
    pTask = &swapChainTask.task;
    pSwapChain = &swapChainTask;
    lastRetrace = 0;

    osCreateMesgQueue(&mesgQueue, mesgBuf, 8);
    AddSchedulerClient(&client, &mesgQueue, 1);

    while (TRUE) {
        do {
            recvmesg:
            osRecvMesg(&mesgQueue, NULL, 1);
            if ((nnRetraceCount - lastRetrace) < HuGfxMinRetraces) {
                goto recvmesg;
            }
    
            lastRetrace = nnRetraceCount;
            HuProfIntReset();
            pAvailableFrameBuffer = HuGfxFreeFrameBufferGet();
        } while (pAvailableFrameBuffer == NULL);
    
        currFrameBuffer = nextFrameBuffer;
        nextFrameBuffer = pAvailableFrameBuffer;

        // NO-EFFECT-REVIEW: the outer do { } while (FALSE) does nothing; the compiler gives other code without it.
        do { do {
            u32 intMask;
            Gfx *dl = gTaskDataPointers;
            osRecvMesg(&gSwapChainMesgQueue, (OSMesg) &recvdMesg, 1);
            gSPSegment(dl++, frameBufferSegmentID, pAvailableFrameBuffer);
            gSPBranchList(dl++, recvdMesg->dl);
            pSwapChain->mesgQueue.fullqueue = (void *) recvdMesg->flags;
            pTask->t.dram_stack = gThread3Stack;
            pTask->t.output_buff = gThreadOutStack;
            pTask->t.output_buff_size = gThreadOutStackSize;
            pTask->t.yield_data_ptr = gThreadYieldStack;
            pTask->t.ucode =      (u64 *) *(   (recvdMesg->ucodeNo * 2)      + gUCodeAddresses); // offset     (data pairs?)
            pTask->t.ucode_data = (u64 *) *( ( (recvdMesg->ucodeNo * 2) | 1) + gUCodeAddresses); // offset + 1

            osSendMesg(&HuSchedTaskMesgQ, (OSMesg) pSwapChain, 1);
            osRecvMesg(&gMesgQueue, NULL, 1);

            intMask = osSetIntMask(1);
            gSwapChainMesgTotal -= 1;
            osSetIntMask(intMask);

            if (recvdMesg->doneMesgQ != NULL) {
                osSendMesg(recvdMesg->doneMesgQ, (OSMesg) recvdMesg->doneMesg, 1);
            }
        } while (!(recvdMesg->flags & 1)); } while (FALSE);
    
        for (i = 1; i < HuGfxMinRetraces; i++) {
            osRecvMesg(&mesgQueue, NULL, 1);
        }
    
        osViSwapBuffer(pAvailableFrameBuffer);
        if (HuGfxThreadCnt == 0) {
            osViBlack(0);
        }
        HuGfxThreadCnt++;
        HuProfStub(); // empty function
    }
}

/* Retrieve graphics OSMesg from ring buffer */
// Next slot of the message ring.
graphicsMessage* HuGfxMesgNext(void) {
    if (ringBufferIndex >= 0x20) {
        ringBufferIndex = NULL;
    }
    return &gMesgRingBuffer[ringBufferIndex++];
}

/* Send graphics OSMesg */
// Queue a display list. Returns FALSE if 64 are already waiting.
u8 HuGfxTaskQueue(s32 dispList, u16 ucode, s32 flags, OSMesgQueue *doneQueue, s32 doneMsg) {
    graphicsMessage* mesg;
    u32 intMask;

    if (gSwapChainMesgTotal >= 0x20) {
        return FALSE;
    }

    intMask = osSetIntMask(1);
    gSwapChainMesgTotal++;
    osSetIntMask(intMask);
    mesg = HuGfxMesgNext();

    /* Initialize message. */
    mesg->dl = dispList;
    mesg->ucodeNo = ucode;
    mesg->flags = flags;
    mesg->doneMesgQ = doneQueue;
    mesg->doneMesg = doneMsg;

    osSendMesg(&gSwapChainMesgQueue, mesg, 1);
    return TRUE;
}

/* Init graphics frame buffer pool */
// Set the frame buffer list.
void HuGfxFrameBufferSet(void **pool, u16 size, u16 segment) {
    frameBufferPool = pool;
    frameBufferCount = size;
    frameBufferSegmentID = segment;
}

/* Reset frame buffer pool size. (Switch between double and triple buffering) */
// Set the number of frame buffers.
void HuGfxFrameBufferNumSet(u16 num) {
    frameBufferCount = num;
}

/* Initialize gThreadStacks */
// Set the stack and output buffers used by graphics tasks.
void HuGfxStackSet(u64 **threadStacks) {
    gThread3Stack = *threadStacks++;
    gThreadOutStack = *threadStacks++;
    gThreadOutStackSize = *threadStacks++;
    gThreadYieldStack = *threadStacks;
}

/* Set pointer to swapchain task's ucode addresses */
// Set the table of microcode code and data address pairs.
void HuGfxUcodeTableSet(s32 *uCodeAdresses) {
    gUCodeAddresses = uCodeAdresses;
}

/* Swap chain state set? */
// Set how many retraces each frame lasts at least.
void HuGfxFrameRetraceSet(u32 minRetraces) {
    HuGfxMinRetraces = minRetraces;
}
