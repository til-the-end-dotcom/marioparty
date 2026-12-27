// Audio manager: a thread that makes the sound data of each frame, and the loading of samples from the ROM while they play.

#include "common.h"
#include "PR/ucode.h"
#include "PR/os.h"
#include "PR/sptask.h"
#include "PR/libaudio.h"

#include "hu_aud.h"

typedef struct HuAudTask {
    /* 0x00 */ OSTask task;
    /* 0x40 */ OSMesgQueue *completionQueue;
    /* 0x44 */ OSMesg completionMessage;
} HuAudTask;

typedef struct HuAudFrameMesg {
    /* 0x00 */ s16 type;
    /* 0x04 */ struct HuAudFrame *frame;
} HuAudFrameMesg;

typedef struct HuAudFrame {
    /* 0x00 */ void *data; // the samples that the task makes
    /* 0x04 */ s16 samples;
    /* 0x08 */ HuAudTask task;
    /* 0x50 */ HuAudFrameMesg msg;
} HuAudFrame;

typedef struct HuAudMgrWork {
    /* 0x000 */ Acmd *commandLists[2];
    /* 0x008 */ HuAudFrame *frames[3];
    /* 0x018 */ OSThread thread;
    /* 0x1C8 */ OSMesgQueue eventQueue;
    /* 0x1E0 */ OSMesg eventMessages[8];
    /* 0x200 */ OSMesgQueue replyQueue;
    /* 0x218 */ OSMesg replyMessages[8];
    /* 0x238 */ ALGlobals globals;
} HuAudMgrWork;

void HuAudMgrStart(HuAudSettings *config);
extern HuAudMgrWork HuAudMgr;
extern OSMesgQueue HuAudDmaMesgQ;
extern OSMesg HuAudDmaMesg[];
void HuAudSchedClientSet(s32 unused, s32 removeClient);
void HuAudThreadProc(void *arg);
extern void *HuAudSchedMesgQ;

void HuAudMgrStop(HuAudSettings *config);

#define SCHED_EVENT_RETRACE 1

#define SCHED_EVENT_RESET 2 // the reset button was pressed

s32 HuAudFrameBuild(HuAudFrame *frame, HuAudFrame *prev);
extern u32 HuAudDmaFrameCnt;
void HuSndMusMain(void);
void HuSndSeMain(void);
void HuSndMusKill(void);
void HuSndSeKill(void);

typedef struct HuAudDmaNode {
    /* 0x00 */ ALLink link;
    /* 0x08 */ u32 romAddress;
    /* 0x0C */ u32 lastUsedFrame;
    /* 0x10 */ u32 ramAddress;
} HuAudDmaNode;

typedef struct HuAudDmaWork {
    /* 0x00 */ HuAudDmaNode *active;
    /* 0x04 */ HuAudDmaNode *free;
} HuAudDmaWork;

void *HuAudDmaNew(void **state);
extern HuAudDmaWork HuAudDmaState;
s32 HuAudDmaCallback(s32 addr, s32 len, void *state);

extern SchedClient HuAudSchedClient;
extern OSMesgQueue nnAudioTaskMesgQ;

extern u8 gspTextStart[];

void HuAudDmaClean(void);
extern u32 HuAudFrameSampleNum;
extern u32 HuAudFrameSampleMin;
extern u32 HuAudCmdListNo;
void HuAudTaskBuild(HuAudTask *audioTask, OSMesg message, Acmd *commandEnd);

extern OSIoMesg HuAudDmaIoMesg[];
s32 HuStartDma(OSIoMesg * msg, u8 pri, s32 direction, u32 src, u8 *dest, u32 size, OSMesgQueue * retQueue);
void HuSndDmaBufUsedSet(s32 count);

extern u32 HuAudDmaBufSize;
extern u32 HuAudDmaMesgNum;

extern u32 HuAudDmaBufLifetime;

s32 HuAudMgrInit(HuAudSettings *config, ALHeap *heap);
extern u32 HuAudFrameSampleMax;
s32 HuSndAlloc(s32 size);
extern void *HuAudCmdMax;

// Memory for the audio manager: buffers for samples, command lists and frames. Returns 0 if all is well.
s32 HuAudMgrInit(HuAudSettings *config, ALHeap *heap) {
    ALSynConfig synthConfig;
    u8 fxType;
    HuAudDmaNode *dmaNodes;
    f32 sampleCount;
    s32 i;

    synthConfig.outputRate = osAiSetFrequency(config->outputFrequency);

    sampleCount = config->frequencyFactor * (f32)synthConfig.outputRate /
                  config->frequencyDivisor;

    HuAudFrameSampleNum = (s32)sampleCount;
    if (HuAudFrameSampleNum < sampleCount) {
        HuAudFrameSampleNum++;
    }

    if (HuAudFrameSampleNum & 0xF) {
        HuAudFrameSampleNum = (HuAudFrameSampleNum & ~0xF) + 16;
    }
    HuAudFrameSampleMin = HuAudFrameSampleNum - 16;
    HuAudFrameSampleMax = HuAudFrameSampleNum +256;

    if (config->fxType >= 7) {
        fxType = 6;
    } else {
        fxType = config->fxType;
    }
    synthConfig.fxType = fxType;
    synthConfig.params = (s32 *) config->fxParams;

    synthConfig.maxVVoices = config->maxVoices;
    synthConfig.maxPVoices = config->maxVoices;
    synthConfig.maxUpdates = config->maxUpdates;
    synthConfig.dmaproc = HuAudDmaNew;
    synthConfig.heap = heap;
    synthConfig.maxFXbusses = 0;
    alInit(&HuAudMgr.globals, &synthConfig);

    HuAudCmdListNo = 0;
    HuAudDmaMesgNum = 0;
    HuAudDmaFrameCnt = 0;
    HuAudDmaBufSize = config->dmaBufferSize;
    HuAudDmaBufLifetime = config->bufferLifetime;

    dmaNodes = HuSndAlloc(
        config->numDmaBuffers * sizeof(HuAudDmaNode));
    if (dmaNodes == NULL) {
        return 1;
    }

    dmaNodes[config->numDmaBuffers - 1].link.next = NULL;
    dmaNodes[0].link.next = NULL;
    dmaNodes[0].link.prev = NULL;

    for (i = 0; i < config->numDmaBuffers - 1; i++) {
        alLink(&dmaNodes[i + 1].link, &dmaNodes[i].link);

        dmaNodes[i].ramAddress =
            HuSndAlloc(HuAudDmaBufSize);

        if (dmaNodes[i].ramAddress == 0) {
            return 1;
        }
    }

    dmaNodes[i].ramAddress =
        HuSndAlloc(HuAudDmaBufSize);

    if (dmaNodes[i].ramAddress == 0) {
        return 1;
    }

    HuAudDmaState.active = NULL;
    HuAudDmaState.free = dmaNodes;
    HuAudCmdMax = config->maxCommands;

    for (i = 0; i < 2; i++) {
        HuAudMgr.commandLists[i] = HuSndAlloc((s32)HuAudCmdMax * sizeof(Acmd));

        if (HuAudMgr.commandLists[i] == NULL) {
            return 1;
        }
    }

    for (i = 0; i < 3; i++) {
        HuAudMgr.frames[i] = HuSndAlloc(
            sizeof(HuAudFrame));

        if (HuAudMgr.frames[i] == NULL) {
            return 1;
        }

        HuAudMgr.frames[i]->msg.type = 0;
        HuAudMgr.frames[i]->msg.frame = HuAudMgr.frames[i];

        HuAudMgr.frames[i]->data =
            HuSndAlloc(HuAudFrameSampleMax * 4);

        if (HuAudMgr.frames[i]->data == NULL) {
            return 1;
        }
    }

    return 0;
}

// Starts the thread of the audio manager.
void HuAudMgrStart(HuAudSettings *config) {
    osCreateMesgQueue(&HuAudMgr.replyQueue, HuAudMgr.replyMessages, 8);
    osCreateMesgQueue(&HuAudDmaMesgQ, HuAudDmaMesg,32);
    HuAudSchedClientSet(config->schedClient, 0);
    osCreateThread(&HuAudMgr.thread, config->threadId, HuAudThreadProc, NULL, &HuAudSchedMesgQ, config->threadPriority);
    osStartThread(&HuAudMgr.thread);
}

// Ends the thread of the audio manager.
void HuAudMgrStop(HuAudSettings *config) {
    osDestroyThread(&HuAudMgr.thread);
    alClose(&HuAudMgr.globals);
    HuAudSchedClientSet(config->schedClient, 1);
}

void HuAudFrameDone(HuAudFrame *frame);

// Thread: at each picture it makes the next frame of sound, then runs the music and the sound effects.
void HuAudThreadProc(void *arg) {
    OSMesg msg;
    HuAudFrameMesg *frameMsg;
    s32 done = 0;
    HuAudFrame *frame = NULL;

    while (!done) {
        osRecvMesg(&HuAudMgr.eventQueue, &msg, OS_MESG_BLOCK);
        switch ((u32)msg) {
            case SCHED_EVENT_RETRACE:
                if (HuAudFrameBuild(HuAudMgr.frames[HuAudDmaFrameCnt % 3], frame)) {
                    osRecvMesg(&HuAudMgr.replyQueue, (OSMesg *)&frameMsg, OS_MESG_BLOCK);
                    HuAudFrameDone(frameMsg->frame);
                    frame = frameMsg->frame;
                    HuSndMusMain();
                    HuSndSeMain();
                }
                break;
            case SCHED_EVENT_RESET:
                HuSndMusKill();
                done = 1;
                HuSndSeKill();
                break;
            case 10:
                done = 1;
                break;
        }
    }
    alClose(&HuAudMgr.globals);
}

void HuAudFrameDone(HuAudFrame *frame);

// Plays the last frame and gives the next one to the RSP. Returns 0 if there was nothing to do.
s32 HuAudFrameBuild(HuAudFrame *frame, HuAudFrame *prev) {
    s32 cmdLen;
    s16 *outBuf;
    Acmd *cmdEnd;

    HuAudDmaClean();
    outBuf = (s16 *)osVirtualToPhysical(frame->data);
    if (prev != NULL) {
        osAiSetNextBuffer(prev->data, prev->samples << 2);
    }
    frame->samples = ((HuAudFrameSampleNum - (osAiGetLength() >> 2) + 240) & ~0xF) + 16;
    if (frame->samples < HuAudFrameSampleMin) {
        frame->samples = HuAudFrameSampleMin;
    }
    cmdEnd = alAudioFrame(HuAudMgr.commandLists[HuAudCmdListNo], &cmdLen, outBuf, frame->samples);
    if (cmdLen == 0) {
        return 0;
    }
    HuAudTaskBuild(&frame->task, &frame->msg, cmdEnd);
    osSendMesg(HuAudSchedMesgQ, &frame->task, OS_MESG_BLOCK);
    HuAudCmdListNo ^= 1;
    return 1;
}

// Called when the RSP has finished a frame. Does nothing.
void HuAudFrameDone(HuAudFrame *frame) {
}

// Address of samples in memory. Loads them from the ROM if no buffer has them.
s32 HuAudDmaCallback(s32 addr, s32 len, void *state) {
    void *foundBuffer;
    s32 delta, addrEnd, buffEnd;
    HuAudDmaNode *dmaPtr, *lastDmaPtr;

    lastDmaPtr = NULL;
    dmaPtr = HuAudDmaState.active;
    addrEnd = addr + len;

    while (dmaPtr != NULL) {
        buffEnd = dmaPtr->romAddress + HuAudDmaBufSize;
        if (dmaPtr->romAddress > addr) {
            break;
        } else if (addrEnd <= buffEnd) {
            dmaPtr->lastUsedFrame = HuAudDmaFrameCnt;
            foundBuffer = (u8 *)dmaPtr->ramAddress + addr - dmaPtr->romAddress;
            return osVirtualToPhysical(foundBuffer);
        }
        lastDmaPtr = dmaPtr;
        dmaPtr = (HuAudDmaNode *)dmaPtr->link.next;
    }

    dmaPtr = HuAudDmaState.free;
    if (dmaPtr == NULL) {
        return osVirtualToPhysical(HuAudDmaState.active);
    }

    HuAudDmaState.free = (HuAudDmaNode *)dmaPtr->link.next;
    alUnlink(&dmaPtr->link);

    if (lastDmaPtr != NULL) {
        alLink(&dmaPtr->link, &lastDmaPtr->link);
    } else if (HuAudDmaState.active != NULL) {
        lastDmaPtr = HuAudDmaState.active;
        HuAudDmaState.active = dmaPtr;
        dmaPtr->link.next = &lastDmaPtr->link;
        dmaPtr->link.prev = NULL;
        lastDmaPtr->link.prev = &dmaPtr->link;
    } else {
        HuAudDmaState.active = dmaPtr;
        dmaPtr->link.next = NULL;
        dmaPtr->link.prev = NULL;
    }

    foundBuffer = (void *)dmaPtr->ramAddress;
    delta = addr & 1;
    addr -= delta;
    dmaPtr->romAddress = addr;
    dmaPtr->lastUsedFrame = HuAudDmaFrameCnt;

    HuStartDma(&HuAudDmaIoMesg[HuAudDmaMesgNum++], OS_MESG_PRI_NORMAL, OS_READ, addr, foundBuffer, HuAudDmaBufSize, &HuAudDmaMesgQ);

    return osVirtualToPhysical(foundBuffer) + delta;
}

// Gives the sound library the function that loads samples.
void *HuAudDmaNew(void **state) {
    *state = &HuAudDmaState;
    return HuAudDmaCallback;
}

// Gives back buffers that were not used for some frames, and takes the messages of finished loads.
void HuAudDmaClean(void) {
    s32 i;
    OSMesg message;
    HuAudDmaNode *node;
    HuAudDmaNode *next;

    node = HuAudDmaState.active;
    i = 0;
    while (node != NULL) {
        node = (HuAudDmaNode *)node->link.next;
        i++;
    }
    HuSndDmaBufUsedSet(i);
    for (i = 0; i < HuAudDmaMesgNum; i++) {
        osRecvMesg(&HuAudDmaMesgQ, &message, OS_MESG_NOBLOCK);
    }
    node = HuAudDmaState.active;
    while (node != NULL) {
        next = (HuAudDmaNode *)node->link.next;
        if (node->lastUsedFrame + HuAudDmaBufLifetime < HuAudDmaFrameCnt) {
            if (HuAudDmaState.active == node) {
                HuAudDmaState.active = next;
            }
            alUnlink(&node->link);
            if (HuAudDmaState.free != NULL) {
                alLink(&node->link, &HuAudDmaState.free->link);
            } else {
                HuAudDmaState.free = node;
                node->link.next = NULL;
                node->link.prev = NULL;
            }
        }
        node = next;
    }
    HuAudDmaMesgNum = 0;
    HuAudDmaFrameCnt++;
}

// Tells the scheduler to send messages to the audio manager, or to stop that.
void HuAudSchedClientSet(s32 unused, s32 removeClient) {
    if (removeClient != 0) {
        RemoveSchedulerClient(&HuAudSchedClient);
    } else {
        osCreateMesgQueue(&HuAudMgr.eventQueue, HuAudMgr.eventMessages, 8);
        HuAudSchedMesgQ = &nnAudioTaskMesgQ;
        AddSchedulerClient(&HuAudSchedClient, &HuAudMgr.eventQueue, SCHED_EVENT_RETRACE | SCHED_EVENT_RESET);
    }
}

// Fills the task that the RSP gets.
void HuAudTaskBuild(HuAudTask *audioTask, OSMesg message, Acmd *commandEnd) {
    audioTask->completionQueue = &HuAudMgr.replyQueue;
    audioTask->completionMessage = message;
    audioTask->task.t.data_ptr = (u64 *)HuAudMgr.commandLists[HuAudCmdListNo];
    audioTask->task.t.data_size = (commandEnd - HuAudMgr.commandLists[HuAudCmdListNo]) * sizeof(Acmd);
    audioTask->task.t.type = M_AUDTASK;
    audioTask->task.t.ucode_boot = (u64 *)rspbootTextStart;
    audioTask->task.t.ucode_boot_size = (u32)gspTextStart - (u32)rspbootTextStart;
    audioTask->task.t.flags = 0;
    audioTask->task.t.ucode = (u64 *)aspMainTextStart;
    audioTask->task.t.ucode_data = (u64 *)aspMainDataStart;
    audioTask->task.t.ucode_data_size = SP_UCODE_DATA_SIZE;
    audioTask->task.t.dram_stack = NULL;
    audioTask->task.t.dram_stack_size = 0;
    audioTask->task.t.output_buff = NULL;
    audioTask->task.t.output_buff_size = NULL;
    audioTask->task.t.yield_data_ptr = NULL;
    audioTask->task.t.yield_data_size = 0;
}
