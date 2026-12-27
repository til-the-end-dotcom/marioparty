// The scheduler: passes the events of the console on, and runs the sound and graphics tasks in turn.
// Mario Party 2: part of 7E850.c.

#include "common.h"
#include "PR/os.h"
#include "PR/sptask.h"

extern SchedClient *HuSchedClientList;

void EventBroadcast(s32 event);

typedef struct ScTask {
    /* 0x00 */ OSTask list;
    /* 0x40 */ OSMesgQueue *msgQ;
    /* 0x44 */ OSMesg msg;
} ScTask;

#define SCHED_EVENT_RETRACE 1

enum {
    GFX_TASK_NONE, // there was none
    GFX_TASK_YIELDED, // it goes on afterwards
    GFX_TASK_DONE // it was just finished
};

#define SCHED_MESG_SP 0x29B // the RSP has finished a task

void ScExecuteAudio(void);
extern OSMesgQueue nnAudioTaskMesgQ;
extern ScTask *nnGfxTaskCur;
extern s32 nnGfxDoneMesg;
extern OSMesgQueue HuSchedSpMesgQ;
extern ScTask *nnAudioTaskCur;
extern s32 nnGfxBusyF;
extern OSMesgQueue nnAudioDoneMesgQ;

void ScExecuteGraphics(void);
extern OSMesgQueue HuSchedTaskMesgQ;
s16 HuProfIntSampleStart(u8 red, u8 green, u8 blue);
void HuProfIntSampleEnd(s16 sampleIdx);
extern OSMesgQueue nnRdpMesgQ;
void HuProfDraw(void);

#define SCHED_MESG_RETRACE 0x29A

#define SCHED_MESG_PRENMI 0x29D // the reset button was pressed

#define SCHED_EVENT_RESET 2 // the reset button was pressed

void EventHandler(void);
extern OSMesgQueue nnEventMesgQ;
extern u32 nnRetraceCount;
void HuProfRecordAwaitRsp(void);
extern s32 nnResetF;
extern u32 nnResetRetraceCnt;
extern u32 nnRetraceRate;
void osAfterPreNMI(void);

extern OSMesg nnEventMesgBuf[8];
extern u8 nnEventStack[0x400];
extern u8 nnAudioStack[0x400];
extern u8 nnGfxStack[0x400];

#define SCHED_MESG_DP 0x29C // the RDP has finished drawing

#define SCHED_STACK_SIZE 0x400

void InitScheduler(u8 mode, u8 retrace);
extern OSMesg HuSchedSpMesgBuf[];
extern OSMesg nnRdpMesgBuf[];
extern OSMesg HuSchedTaskMesgBuf[];
extern OSMesg nnAudioDoneMesgBuf[];
extern OSMesg nnAudioTaskMesgBuf[];
extern OSThread nnEventThread;
extern OSThread nnAudioThread;
extern OSThread nnGfxThread;

OSViMode nnViModeTbl[] = {
    { 0, { 0x320E, 320, 0x3E52239, 525, 0xC15, 0xC150C15, 0x6C02EC, 512, 0 }, { { 640, 0x400, 0x2501FF, 0xE0204, 2 }, { 640, 0x400, 0x2501FF, 0xE0204, 2 } } },
    { 1, { 0x324E, 320, 0x3E52239, 524, 0xC15, 0xC150C15, 0x6C02EC, 512, 0 }, { { 640, 0x1000400, 0x2301FD, 0xE0204, 2 }, { 640, 0x3000400, 0x2501FF, 0xE0204, 2 } } },
    { 2, { 0x311E, 320, 0x3E52239, 525, 0xC15, 0xC150C15, 0x6C02EC, 512, 0 }, { { 640, 0x400, 0x2501FF, 0xE0204, 2 }, { 640, 0x400, 0x2501FF, 0xE0204, 2 } } },
    { 3, { 0x305E, 320, 0x3E52239, 524, 0xC15, 0xC150C15, 0x6C02EC, 512, 0 }, { { 640, 0x1000400, 0x2301FD, 0xE0204, 2 }, { 640, 0x3000400, 0x2501FF, 0xE0204, 2 } } },
    { 4, { 0x330F, 320, 0x3E52239, 525, 0xC15, 0xC150C15, 0x6C02EC, 512, 0 }, { { 0x500, 0x400, 0x2501FF, 0xE0204, 2 }, { 0x500, 0x400, 0x2501FF, 0xE0204, 2 } } },
    { 5, { 0x324F, 320, 0x3E52239, 524, 0xC15, 0xC150C15, 0x6C02EC, 512, 0 }, { { 0x500, 0x1000400, 0x2301FD, 0xE0204, 2 }, { 0x500, 0x3000400, 0x2501FF, 0xE0204, 2 } } },
    { 6, { 0x301F, 320, 0x3E52239, 525, 0xC15, 0xC150C15, 0x6C02EC, 512, 0 }, { { 0x500, 0x400, 0x2501FF, 0xE0204, 2 }, { 0x500, 0x400, 0x2501FF, 0xE0204, 2 } } },
    { 7, { 0x305F, 320, 0x3E52239, 524, 0xC15, 0xC150C15, 0x6C02EC, 512, 0 }, { { 0x500, 0x1000400, 0x2301FD, 0xE0204, 2 }, { 0x500, 0x3000400, 0x2501FF, 0xE0204, 2 } } },
    { 8, { 0x324E, 0x500, 0x3E52239, 524, 0xC15, 0xC150C15, 0x6C02EC, 0x400, 0 }, { { 0x500, 0x400, 0x2301FD, 0xE0204, 2 }, { 0xA00, 0x400, 0x2501FF, 0xE0204, 2 } } },
    { 9, { 0x324E, 640, 0x3E52239, 524, 0xC15, 0xC150C15, 0x6C02EC, 0x400, 0 }, { { 0x500, 0x2000800, 0x2301FD, 0xE0204, 2 }, { 0xA00, 0x2000800, 0x2501FF, 0xE0204, 2 } } },
    { 10, { 0x305E, 0x500, 0x3E52239, 524, 0xC15, 0xC150C15, 0x6C02EC, 0x400, 0 }, { { 0x500, 0x400, 0x2301FD, 0xE0204, 2 }, { 0xA00, 0x400, 0x2501FF, 0xE0204, 2 } } },
    { 11, { 0x305E, 640, 0x3E52239, 524, 0xC15, 0xC150C15, 0x6C02EC, 0x400, 0 }, { { 0x500, 0x2000800, 0x2301FD, 0xE0204, 2 }, { 0xA00, 0x2000800, 0x2501FF, 0xE0204, 2 } } },
    { 12, { 0x334F, 0x500, 0x3E52239, 524, 0xC15, 0xC150C15, 0x6C02EC, 0x400, 0 }, { { 0xA00, 0x400, 0x2301FD, 0xE0204, 2 }, { 0x1400, 0x400, 0x2501FF, 0xE0204, 2 } } },
    { 13, { 0x324F, 640, 0x3E52239, 524, 0xC15, 0xC150C15, 0x6C02EC, 0x400, 0 }, { { 0xA00, 0x2000800, 0x2301FD, 0xE0204, 2 }, { 0x1400, 0x2000800, 0x2501FF, 0xE0204, 2 } } },
    { 14, { 0x320E, 320, 0x4541E3A, 625, 0x170C69, 0xC6F0C6D, 0x800300, 512, 0 }, { { 640, 0x400, 0x5F0239, 0x9026B, 2 }, { 640, 0x400, 0x5F0239, 0x9026B, 2 } } },
    { 15, { 0x324E, 320, 0x4541E3A, 624, 0x170C69, 0xC6F0C6D, 0x800300, 512, 0 }, { { 640, 0x1000400, 0x5D0237, 0x9026B, 2 }, { 640, 0x3000400, 0x5F0239, 0xD0269, 2 } } },
    { 16, { 0x311E, 320, 0x4541E3A, 625, 0x170C69, 0xC6F0C6D, 0x800300, 512, 0 }, { { 640, 0x400, 0x5F0239, 0x9026B, 2 }, { 640, 0x400, 0x5F0239, 0x9026B, 2 } } },
    { 17, { 0x305E, 320, 0x4541E3A, 624, 0x170C69, 0xC6F0C6D, 0x800300, 512, 0 }, { { 640, 0x1000400, 0x5D0237, 0x9026B, 2 }, { 640, 0x3000400, 0x5F0239, 0xD0269, 2 } } },
    { 18, { 0x330F, 320, 0x4541E3A, 625, 0x170C69, 0xC6F0C6D, 0x800300, 512, 0 }, { { 0x500, 0x400, 0x5F0239, 0x9026B, 2 }, { 0x500, 0x400, 0x5F0239, 0x9026B, 2 } } },
    { 19, { 0x324F, 320, 0x4541E3A, 624, 0x170C69, 0xC6F0C6D, 0x800300, 512, 0 }, { { 0x500, 0x1000400, 0x5D0237, 0x9026B, 2 }, { 0x500, 0x3000400, 0x5F0239, 0xD0269, 2 } } },
    { 20, { 0x301F, 320, 0x4541E3A, 625, 0x170C69, 0xC6F0C6D, 0x800300, 512, 0 }, { { 0x500, 0x400, 0x5F0239, 0x9026B, 2 }, { 0x500, 0x400, 0x5F0239, 0x9026B, 2 } } },
    { 21, { 0x305F, 320, 0x4541E3A, 624, 0x170C69, 0xC6F0C6D, 0x800300, 512, 0 }, { { 0x500, 0x1000400, 0x5D0237, 0x9026B, 2 }, { 0x500, 0x3000400, 0x5F0239, 0xD0269, 2 } } },
    { 22, { 0x324E, 0x500, 0x4541E3A, 624, 0x170C69, 0xC6F0C6D, 0x800300, 0x400, 0 }, { { 0x500, 0x400, 0x5D0237, 0x9026B, 2 }, { 0xA00, 0x400, 0x5F0239, 0xD0269, 2 } } },
    { 23, { 0x324E, 640, 0x4541E3A, 624, 0x170C69, 0xC6F0C6D, 0x800300, 0x400, 0 }, { { 0x500, 0x2000800, 0x5D0237, 0x9026B, 2 }, { 0xA00, 0x2000800, 0x5F0239, 0xD0269, 2 } } },
    { 24, { 0x305E, 0x500, 0x4541E3A, 624, 0x170C69, 0xC6F0C6D, 0x800300, 0x400, 0 }, { { 0x500, 0x400, 0x5D0237, 0x9026B, 2 }, { 0xA00, 0x400, 0x5F0239, 0xD0269, 2 } } },
    { 25, { 0x305E, 640, 0x4541E3A, 624, 0x170C69, 0xC6F0C6D, 0x800300, 0x400, 0 }, { { 0x500, 0x2000800, 0x5D0237, 0x9026B, 2 }, { 0xA00, 0x2000800, 0x5F0239, 0xD0269, 2 } } },
    { 26, { 0x334F, 0x500, 0x4541E3A, 624, 0x170C69, 0xC6F0C6D, 0x800300, 0x400, 0 }, { { 0xA00, 0x400, 0x5D0237, 0x9026B, 2 }, { 0x1400, 0x400, 0x5F0239, 0xD0269, 2 } } },
    { 27, { 0x324F, 640, 0x4541E3A, 624, 0x170C69, 0xC6F0C6D, 0x800300, 0x400, 0 }, { { 0xA00, 0x2000800, 0x5D0237, 0x9026B, 2 }, { 0x1400, 0x2000800, 0x5F0239, 0xD0269, 2 } } },
    { 28, { 0x320E, 320, 0x4651E39, 525, 0x40C11, 0xC190C1A, 0x6C02EC, 512, 0 }, { { 640, 0x400, 0x2501FF, 0xE0204, 2 }, { 640, 0x400, 0x2501FF, 0xE0204, 2 } } },
    { 29, { 0x324E, 320, 0x4651E39, 524, 0xC10, 0xC1C0C1C, 0x6C02EC, 512, 0 }, { { 640, 0x1000400, 0x2301FD, 0xB0202, 2 }, { 640, 0x3000400, 0x2501FF, 0xE0204, 2 } } },
    { 30, { 0x311E, 320, 0x4651E39, 525, 0x40C11, 0xC190C1A, 0x6C02EC, 512, 0 }, { { 640, 0x400, 0x2501FF, 0xE0204, 2 }, { 640, 0x400, 0x2501FF, 0xE0204, 2 } } },
    { 31, { 0x305E, 320, 0x4651E39, 524, 0xC10, 0xC1C0C1C, 0x6C02EC, 512, 0 }, { { 640, 0x1000400, 0x2301FD, 0xB0202, 2 }, { 640, 0x3000400, 0x2501FF, 0xE0204, 2 } } },
    { 32, { 0x330F, 320, 0x4651E39, 525, 0x40C11, 0xC190C1A, 0x6C02EC, 512, 0 }, { { 0x500, 0x400, 0x2501FF, 0xE0204, 2 }, { 0x500, 0x400, 0x2501FF, 0xE0204, 2 } } },
    { 33, { 0x324F, 320, 0x4651E39, 524, 0xC10, 0xC1C0C1C, 0x6C02EC, 512, 0 }, { { 0x500, 0x1000400, 0x2301FD, 0xB0202, 2 }, { 0x500, 0x3000400, 0x2501FF, 0xE0204, 2 } } },
    { 34, { 0x301F, 320, 0x4651E39, 525, 0x40C11, 0xC190C1A, 0x6C02EC, 512, 0 }, { { 0x500, 0x400, 0x2501FF, 0xE0204, 2 }, { 0x500, 0x400, 0x2501FF, 0xE0204, 2 } } },
    { 35, { 0x305F, 320, 0x4651E39, 524, 0xC10, 0xC1C0C1C, 0x6C02EC, 512, 0 }, { { 0x500, 0x1000400, 0x2301FD, 0xB0202, 2 }, { 0x500, 0x3000400, 0x2501FF, 0xE0204, 2 } } },
    { 36, { 0x324E, 0x500, 0x4651E39, 524, 0xC10, 0xC1C0C1C, 0x6C02EC, 0x400, 0 }, { { 0x500, 0x400, 0x2301FD, 0xB0202, 2 }, { 0xA00, 0x400, 0x2501FF, 0xE0204, 2 } } },
    { 37, { 0x324E, 640, 0x4651E39, 524, 0xC10, 0xC1C0C1C, 0x6C02EC, 0x400, 0 }, { { 0x500, 0x2000800, 0x2301FD, 0xB0202, 2 }, { 0xA00, 0x2000800, 0x2501FF, 0xE0204, 2 } } },
    { 38, { 0x305E, 0x500, 0x4651E39, 524, 0xC10, 0xC1C0C1C, 0x6C02EC, 0x400, 0 }, { { 0x500, 0x400, 0x2301FD, 0xB0202, 2 }, { 0xA00, 0x400, 0x2501FF, 0xE0204, 2 } } },
    { 39, { 0x305E, 640, 0x4651E39, 524, 0xC10, 0xC1C0C1C, 0x6C02EC, 0x400, 0 }, { { 0x500, 0x2000800, 0x2301FD, 0xB0202, 2 }, { 0xA00, 0x2000800, 0x2501FF, 0xE0204, 2 } } },
    { 40, { 0x334F, 0x500, 0x4651E39, 524, 0xC10, 0xC1C0C1C, 0x6C02EC, 0x400, 0 }, { { 0xA00, 0x400, 0x2301FD, 0xB0202, 2 }, { 0x1400, 0x400, 0x2501FF, 0xE0204, 2 } } },
    { 41, { 0x324F, 640, 0x4651E39, 524, 0xC10, 0xC1C0C1C, 0x6C02EC, 0x400, 0 }, { { 0xA00, 0x2000800, 0x2301FD, 0xB0202, 2 }, { 0x1400, 0x2000800, 0x2501FF, 0xE0204, 2 } } },
    { 42, { 0x320E, 320, 0x4541E3A, 625, 0x170C69, 0xC6F0C6D, 0x800300, 512, 0 }, { { 640, 0x400, 0x2F0269, 0x9026B, 2 }, { 640, 0x400, 0x2F0269, 0x9026B, 2 } } },
    { 43, { 0x324E, 320, 0x4541E3A, 624, 0x170C69, 0xC6F0C6D, 0x800300, 512, 0 }, { { 640, 0x1000400, 0x2D0267, 0x9026B, 2 }, { 640, 0x3000400, 0x2F0269, 0xD0269, 2 } } },
    { 44, { 0x311E, 320, 0x4541E3A, 625, 0x170C69, 0xC6F0C6D, 0x800300, 512, 0 }, { { 640, 0x400, 0x2F0269, 0x9026B, 2 }, { 640, 0x400, 0x2F0269, 0x9026B, 2 } } },
    { 45, { 0x305E, 320, 0x4541E3A, 624, 0x170C69, 0xC6F0C6D, 0x800300, 512, 0 }, { { 640, 0x1000400, 0x2D0267, 0x9026B, 2 }, { 640, 0x3000400, 0x2F0269, 0xD0269, 2 } } },
    { 46, { 0x330F, 320, 0x4541E3A, 625, 0x170C69, 0xC6F0C6D, 0x800300, 512, 0 }, { { 0x500, 0x400, 0x2F0269, 0x9026B, 2 }, { 0x500, 0x400, 0x2F0269, 0x9026B, 2 } } },
    { 47, { 0x324F, 320, 0x4541E3A, 624, 0x170C69, 0xC6F0C6D, 0x800300, 512, 0 }, { { 0x500, 0x1000400, 0x2D0267, 0x9026B, 2 }, { 0x500, 0x3000400, 0x2F0269, 0xD0269, 2 } } },
    { 48, { 0x301F, 320, 0x4541E3A, 625, 0x170C69, 0xC6F0C6D, 0x800300, 512, 0 }, { { 0x500, 0x400, 0x2F0269, 0x9026B, 2 }, { 0x500, 0x400, 0x2F0269, 0x9026B, 2 } } },
    { 49, { 0x305F, 320, 0x4541E3A, 624, 0x170C69, 0xC6F0C6D, 0x800300, 512, 0 }, { { 0x500, 0x1000400, 0x2D0267, 0x9026B, 2 }, { 0x500, 0x3000400, 0x2F0269, 0xD0269, 2 } } },
    { 50, { 0x324E, 0x500, 0x4541E3A, 624, 0x170C69, 0xC6F0C6D, 0x800300, 0x400, 0 }, { { 0x500, 0x400, 0x2D0267, 0x9026B, 2 }, { 0xA00, 0x400, 0x2F0269, 0xD0269, 2 } } },
    { 51, { 0x324E, 640, 0x4541E3A, 624, 0x170C69, 0xC6F0C6D, 0x800300, 0x400, 0 }, { { 0x500, 0x2000800, 0x2D0267, 0x9026B, 2 }, { 0xA00, 0x2000800, 0x2F0269, 0xD0269, 2 } } },
    { 52, { 0x305E, 0x500, 0x4541E3A, 624, 0x170C69, 0xC6F0C6D, 0x800300, 0x400, 0 }, { { 0x500, 0x400, 0x2D0267, 0x9026B, 2 }, { 0xA00, 0x400, 0x2F0269, 0xD0269, 2 } } },
    { 53, { 0x305E, 640, 0x4541E3A, 624, 0x170C69, 0xC6F0C6D, 0x800300, 0x400, 0 }, { { 0x500, 0x2000800, 0x2D0267, 0x9026B, 2 }, { 0xA00, 0x2000800, 0x2F0269, 0xD0269, 2 } } },
    { 54, { 0x334F, 0x500, 0x4541E3A, 624, 0x170C69, 0xC6F0C6D, 0x800300, 0x400, 0 }, { { 0xA00, 0x400, 0x2D0267, 0x9026B, 2 }, { 0x1400, 0x400, 0x2F0269, 0xD0269, 2 } } },
    { 55, { 0x324F, 640, 0x4541E3A, 624, 0x170C69, 0xC6F0C6D, 0x800300, 0x400, 0 }, { { 0xA00, 0x2000800, 0x2D0267, 0x9026B, 2 }, { 0x1400, 0x2000800, 0x2F0269, 0xD0269, 2 } } }
};

// Set up the video mode, message queues and the three scheduler threads.
void InitScheduler(u8 mode, u8 retrace) {
    nnRetraceRate = retrace;
    nnResetF = 0;
    nnResetRetraceCnt = 0;
    nnRetraceCount = 0;
    HuSchedClientList = NULL;
    nnAudioTaskCur = NULL;
    nnGfxTaskCur = NULL;
    nnGfxDoneMesg = 0;
    nnGfxBusyF = 0;
    osCreateViManager(OS_PRIORITY_VIMGR);
    osViSetMode(&nnViModeTbl[mode]);
    osViBlack(1);
    osCreateMesgQueue(&nnEventMesgQ, nnEventMesgBuf, 8);
    osCreateMesgQueue(&HuSchedSpMesgQ, HuSchedSpMesgBuf, 8);
    osCreateMesgQueue(&nnRdpMesgQ, nnRdpMesgBuf, 8);
    osCreateMesgQueue(&HuSchedTaskMesgQ, HuSchedTaskMesgBuf, 8);
    osCreateMesgQueue(&nnAudioDoneMesgQ, nnAudioDoneMesgBuf, 1);
    osCreateMesgQueue(&nnAudioTaskMesgQ, nnAudioTaskMesgBuf, 8);
    osViSetEvent(&nnEventMesgQ, (OSMesg)SCHED_MESG_RETRACE, retrace);
    osSetEventMesg(OS_EVENT_SP, &HuSchedSpMesgQ, (OSMesg)SCHED_MESG_SP);
    osSetEventMesg(OS_EVENT_DP, &nnRdpMesgQ, (OSMesg)SCHED_MESG_DP);
    osSetEventMesg(OS_EVENT_PRENMI, &nnEventMesgQ, (OSMesg)SCHED_MESG_PRENMI);
    osCreateThread(&nnEventThread, 0x13, (void (*)(void *))EventHandler, NULL, nnEventStack + SCHED_STACK_SIZE, 0x78);
    osStartThread(&nnEventThread);
    osCreateThread(&nnAudioThread, 0x12, (void (*)(void *))ScExecuteAudio, NULL, nnAudioStack + SCHED_STACK_SIZE, 0x6F);
    osStartThread(&nnAudioThread);
    osCreateThread(&nnGfxThread, 0x11, (void (*)(void *))ScExecuteGraphics, NULL, nnGfxStack + SCHED_STACK_SIZE, 0x65);
    osStartThread(&nnGfxThread);
}

// Add a client that wants messages of the types in mask.
void AddSchedulerClient(SchedClient *c, OSMesgQueue *mq, s32 mask) {
    u32 prevMask;

    prevMask = osSetIntMask(1);
    c->next = HuSchedClientList;
    c->mq = mq;
    c->mask = mask;
    HuSchedClientList = c;
    osSetIntMask(prevMask);
}

// Take a client off the list.
void RemoveSchedulerClient(SchedClient *c) {
    SchedClient *client;
    SchedClient *prev;
    s32 mask = osSetIntMask(OS_IM_NONE);

    client = HuSchedClientList;
    prev = NULL;
    while (client != NULL) {
        if (client == c) {
            if (prev != NULL) {
                prev->next = c->next;
            } else {
                HuSchedClientList = c->next;
            }
            break;
        }
        prev = client;
        client = client->next;
    }
    osSetIntMask(mask);
}

// Send an event to the message queue of every scheduler client that asked for it.
void EventBroadcast(s32 event) {
    SchedClient *client;

    for (client = HuSchedClientList; client != NULL; client = client->next) {
        if (event & client->mask) {
            osSendMesg(client->mq, (OSMesg)event, OS_MESG_NOBLOCK);
        }
    }
}

// Scheduler thread loop for system events: on each retrace tell the clients, and before a reset blank the screen and stop rumble.
void EventHandler(void) {
    OSMesg msg;

    while (1) {
        osRecvMesg(&nnEventMesgQ, &msg, OS_MESG_BLOCK);
        switch ((s32)msg) {
            case SCHED_MESG_RETRACE:
                nnRetraceCount++;
                HuProfRecordAwaitRsp();
                EventBroadcast(SCHED_EVENT_RETRACE);
                if (nnResetF != 0) {
                    nnResetRetraceCnt++;
                    if (nnResetRetraceCnt >= 36 / nnRetraceRate) {
                        osAfterPreNMI();
                    }
                }
                break;
            case SCHED_MESG_PRENMI:
                EventBroadcast(SCHED_EVENT_RESET);
                nnResetF = 1;
                break;
        }
    }
}

// Thread loop that runs each audio RSP task, yielding a running graphics task and restarting it afterwards.
void ScExecuteAudio(void) {
    SchedClient client;
    OSMesgQueue mq;
    OSMesg msgbuf[1];
    ScTask *task = NULL;
    ScTask *gfxTask;
    s32 gfxStat;

    osCreateMesgQueue(&mq, msgbuf, 1);
    AddSchedulerClient(&client, &mq, SCHED_EVENT_RETRACE);
    while (TRUE) {
        osRecvMesg(&mq, NULL, OS_MESG_BLOCK);
        if (osRecvMesg(&nnAudioTaskMesgQ, (OSMesg *)&task, OS_MESG_NOBLOCK) != 0) {
            continue;
        }
        osWritebackDCacheAll();
        gfxStat = GFX_TASK_NONE;
        gfxTask = nnGfxTaskCur;
        if (gfxTask != NULL && nnGfxDoneMesg == 0) {
            osSpTaskYield();
            gfxStat = GFX_TASK_DONE;
            osRecvMesg(&HuSchedSpMesgQ, NULL, OS_MESG_BLOCK);
            if (osSpTaskYielded(&gfxTask->list)) {
                gfxStat = GFX_TASK_YIELDED;
            }
        }
        nnAudioTaskCur = task;
        osSpTaskLoad(&task->list);
        osSpTaskStartGo(&task->list);
        osRecvMesg(&HuSchedSpMesgQ, NULL, OS_MESG_BLOCK);
        nnAudioTaskCur = NULL;
        if (nnGfxBusyF) {
            osSendMesg(&nnAudioDoneMesgQ, NULL, OS_MESG_BLOCK);
        }
        switch (gfxStat) {
            case GFX_TASK_YIELDED:
                osSpTaskLoad(&gfxTask->list);
                osSpTaskStartGo(&gfxTask->list);
                break;
            case GFX_TASK_DONE:
                osSendMesg(&HuSchedSpMesgQ, (OSMesg)SCHED_MESG_SP, OS_MESG_BLOCK);
                break;
        }
        osSendMesg(task->msgQ, task->msg, OS_MESG_BLOCK);
    }
}

// Thread loop that runs each graphics task on the RSP and RDP and sends its message when done.
void ScExecuteGraphics(void) {
    ScTask *task = NULL;
    s32 mask;
    s16 id1;
    s16 id2;

    while (TRUE) {
        osRecvMesg(&HuSchedTaskMesgQ, (OSMesg *)&task, OS_MESG_BLOCK);
        osWritebackDCacheAll();
        mask = osSetIntMask(OS_IM_NONE);
        if (nnAudioTaskCur != NULL) {
            nnGfxBusyF = 1;
            osSetIntMask(mask);
            osRecvMesg(&nnAudioDoneMesgQ, NULL, OS_MESG_BLOCK);
            mask = osSetIntMask(OS_IM_NONE);
            nnGfxBusyF = 0;
        }
        nnGfxTaskCur = task;
        osSpTaskLoad(&task->list);
        osSpTaskStartGo(&task->list);
        osSetIntMask(mask);
        id1 = HuProfIntSampleStart(0, 0, 0xFF);
        id2 = HuProfIntSampleStart(0, 0xFF, 0);
        osRecvMesg(&HuSchedSpMesgQ, (OSMesg *)&nnGfxDoneMesg, OS_MESG_BLOCK);
        HuProfIntSampleEnd(id1);
        mask = osSetIntMask(OS_IM_NONE);
        nnGfxTaskCur = NULL;
        nnGfxDoneMesg = 0;
        osSetIntMask(mask);
        osRecvMesg(&nnRdpMesgQ, NULL, OS_MESG_BLOCK);
        HuProfIntSampleEnd(id2);
        osSendMesg(task->msgQ, task->msg, OS_MESG_BLOCK);
        // The last display list of a frame.
        if ((s32)task->msg & 1) {
            HuProfDraw();
        }
    }
}
