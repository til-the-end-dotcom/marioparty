// Main thread: sets up the machine and the engine, then runs the processes once for each frame.

#include "common.h"

#define FRAME_BUFFER_SIZE (320 * 240 * sizeof(u16))

void HuFrameBufferClear(s16 count);

extern u8 gspTextStart[];
extern u8 gspData0Start[];
extern u8 gspData1Start[];
extern u8 gspData2Start[];
extern u8 gspData3Start[];
extern u8 gspData4Start[];
extern s32 Hu3DDrawCnt;
extern u8 mainfs_ROM_START[];
extern OSMesgQueue gameMainMesgQ;
extern u8 omVideoModeCur;
void GameBootProc(void);

void InitScheduler(u8 mode, u8 retrace);
void HuProfInit(s16 ucodeNo, s16 gfxX, s16 gfxY, s16 intX, u16 intY);
void InitVibrator(void);
void DataInit(void* fs_rom_loc);
void HuPrcInit(void);
s16 FlushController(void);
Process*HuPrcCreate(process_func func, u16 priority, s32 stack_size, s32 extra_data_size);
extern u32 nnRetraceCount;
void ContDataUpdate(void);
void HuPrcCall(s32 time);
extern s32 Hu3DModelFrameCnt;

void MakePermHeap(void* ptr, u32 size);
void MakeTempHeap(void* ptr, u32 size);
void HuGfxInit(void **arg1, s32 arg2, s32 arg3, u64 **arg4, s32 *arg5);
void InitSI(void);
s16 InitController(s16 arg0, s32 arg1);
void ContDataInit(void);
void dmaInit(void);
void HuGfxFrameRetraceSet(u32 arg0);
void HuProfGfxReset(void);
void HuProfGfxCopy(void);

// start of the frame buffers
// Start of the frame buffers.
void *HuGfxFrameBufTbl[3] = { (void *) 0x80360000, (void *) 0x80385800, (void *) 0x803AB000 };

// Stacks and output buffers of the graphics tasks.
u64 *HuGfxTaskBufTbl[] = { (u64 *) 0x803F6000, (u64 *) 0x803F6400, (u64 *) 0x803FC400, (u64 *) 0x803FC400 };

// code and data of the RSP programs
// Code and data of the RSP programs.
u8 *HuGfxUcodeTbl[][2] = {
    { gspTextStart, gspData0Start },
    { gspTextStart + 0x1390, gspData1Start },
    { gspTextStart + 0x2720, gspData2Start },
    { gspTextStart + 0x38B0, gspData3Start },
    { gspTextStart + 0x5170, gspData4Start },
    { gspTextStart, gspData0Start },
    { gspTextStart + 0x1390, gspData1Start },
    { gspTextStart + 0x2720, gspData2Start }
};

s32 D_800C42AC = 1000; // Unused in the game.
s32 HuGfxPendingFrameCnt = 0;
f32 HuMathEpsilonF = 0.0f;

// Sets up memory, graphics, controllers and files, and starts the boot process. Then runs all processes every second retrace, as long as a frame buffer is free.
void HuMainThread(void) {
    s32 lastTick = 0;
    s32 done = FALSE;
    SchedClient client;
    OSMesg mesgBuf[0x140];
    OSMesg msg;
    s32 count;
    s16 profile;

    HuFrameBufferClear(3);
    MakePermHeap((void *)0x80140000, 0x1A0000);
    MakeTempHeap((void *)0x80120000, 0x20000);
    if (osTvType == OS_TV_NTSC) {
        InitScheduler(2, 1);
    } else {
        InitScheduler(0x1E, 1);
    }
    omVideoModeCur = 3;
    HuGfxInit(HuGfxFrameBufTbl, 3, 2, HuGfxTaskBufTbl, (s32 *) HuGfxUcodeTbl);
    HuProfInit(0, 0x20, 0xD2, 0x20, 0xD4);
    InitSI();
    InitController(4, 1);
    InitVibrator();
    ContDataInit();
    dmaInit();
    DataInit(mainfs_ROM_START);
    HuPrcInit();
    osCreateMesgQueue(&gameMainMesgQ, mesgBuf, 0x140);
    AddSchedulerClient(&client, &gameMainMesgQ, 3);
    FlushController();
    osViSetSpecialFeatures(OS_VI_GAMMA_OFF);
    HuGfxFrameRetraceSet(2);
    HuPrcCreate(GameBootProc, 1, 0, 0);

    while (!done) {
        osRecvMesg(&gameMainMesgQ, &msg, OS_MESG_BLOCK);
        switch ((s32)msg) {
            case 1:
                HuProfGfxReset();
                profile = HuProfGfxSampleStart(0xC8, 0, 0);
                if (nnRetraceCount - lastTick >= 2U) {
                    lastTick = nnRetraceCount;
                    if (HuGfxPendingFrameCnt < omVideoModeCur) {
                        FlushController();
                        ContDataUpdate();
                        count = Hu3DDrawCnt;
                        HuPrcCall(1);
                        if (count != Hu3DDrawCnt) {
                            HuGfxPendingFrameCnt++;
                        }
                        HuProfGfxSampleEnd(profile);
                        HuProfGfxCopy();
                    }
                }
                break;
            case 0x309:
                HuGfxPendingFrameCnt--;
                Hu3DModelFrameCnt++;
                break;
            case 2:
                done = TRUE;
                break;
        }
    }
    while (TRUE) {
    }
}

// Fills the first `count` frame buffers with black.
void HuFrameBufferClear(s16 count) {
    s16 i;

    for (i = 0; i < count; i++) {
        memset(HuGfxFrameBufTbl[i], 0, FRAME_BUFFER_SIZE);
    }
}
