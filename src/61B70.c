// Measures how long the graphics work of a frame takes. The bars that showed it are not in the game any more.

#include "common.h"
#include "PR/ucode.h"
#include "PR/sptask.h"
#include "PR/os.h"

// Times that were measured in a frame
typedef struct HuProfSample {
    /* 0x000 */ OSTime startTime; // when the frame began
    /* 0x008 */ s16 num;
    /* 0x00A */ Vec2s pos; // never used
    /* 0x00E */ char pad_0E[2];
    /* 0x010 */ s32 color[10];
    /* 0x038 */ u64 start[10];
    /* 0x088 */ u64 end[10];
} HuProfSample; //sizeof 0xD8

extern OSMesg HuProfTaskType;
extern s32 HuProfTaskDramStack;
extern s32 HuProfTaskOutputBuf;
extern s32 HuProfTaskOutputBufSize;
extern s32 HuProfTaskYieldData;
extern Gfx HuProfDL;
extern s32 gThreadOutStackSize;
extern OSMesgQueue HuSchedTaskMesgQ;
extern s32 gThreadYieldStack;
extern s32 gThreadOutStack;
extern s32 gThread3Stack;
extern HuProfSample HuProfDispBuf;
extern HuProfSample HuProfSampleBuf;
extern HuProfSample HuProfIntSampleBuf;
extern HuProfSample HuProfRspTime;
extern OSMesgQueue HuProfTaskMesgQ;

extern u8 gspTextStart[];

typedef struct
{
    s16 x;
    s16 y;
} ProfTaskConfig;

void HuProfInit(s16 ucodeNo, s16 gfxX, s16 gfxY, s16 intX, u16 intY);
extern ProfTaskConfig HuProfGfxPos;
extern ProfTaskConfig HuProfIntPos;
extern OSMesgQueue *HuProfTaskMesgQPtr;
extern s32 HuProfTaskMesg;
extern s32 HuProfTaskFlags;
extern u8 *HuProfTaskUcodeBoot;
extern s32 HuProfTaskUcodeBootSize;
extern s32 HuProfTaskUcodeSize;
extern s32 HuProfTaskUcodeDataSize;
extern s32 HuProfTaskDramStackSize;
extern u8 *HuProfTaskDataPtr;
extern s32 HuProfTaskDataSize;
extern s32 HuProfTaskYieldDataSize;
extern s32 HuProfTaskUcode;
extern s32 *gUCodeAddresses;
extern s32 HuProfTaskUcodeData;
extern void *HuProfTaskMesgBuf;

// Set up the graphics task that draws the bars.
void HuProfInit(s16 ucodeNo, s16 gfxX, s16 gfxY, s16 intX, u16 intY) {
    HuProfGfxPos.x = gfxX;
    HuProfGfxPos.y = gfxY;
    HuProfIntPos.x = intX;
    HuProfIntPos.y = intY;
    HuProfTaskMesgQPtr = &HuProfTaskMesgQ;
    HuProfTaskMesg = 0;
    HuProfTaskType = M_GFXTASK;
    HuProfTaskFlags = OS_TASK_DP_WAIT;
    HuProfTaskUcodeBoot = (u8 *)rspbootTextStart;
    HuProfTaskUcodeBootSize = (u32)gspTextStart - (u32)rspbootTextStart;
    HuProfTaskUcodeSize = SP_UCODE_SIZE;
    HuProfTaskUcodeDataSize = SP_UCODE_DATA_SIZE;
    HuProfTaskDramStackSize = SP_DRAM_STACK_SIZE8;
    HuProfTaskDataPtr = (u8 *)&HuProfDL;
    HuProfTaskDataSize = 0;
    HuProfTaskYieldDataSize = OS_YIELD_DATA_SIZE;
    HuProfTaskUcode = gUCodeAddresses[ucodeNo * 2];
    HuProfTaskUcodeData = gUCodeAddresses[(ucodeNo * 2) | 1];
    osCreateMesgQueue(&HuProfTaskMesgQ, &HuProfTaskMesgBuf, 3);
}

// Note the time and empty the queue. osRecvMesg returns -1 when the queue is empty, so this does not wait for the RSP.
void HuProfRecordAwaitRsp(void) {
    HuProfRspTime.startTime = osGetTime();
    while (!osRecvMesg(&HuProfTaskMesgQ, NULL, 0)) {

    } 
}

// Start a measurement with a color. Returns its number, -1 when all ten are used.
s16 HuProfRecordSample(HuProfSample* sample, u8 r, u8 g, u8 b) {
    if (sample->num >= 10) {
        return -1;
    }
    sample->start[sample->num] = osGetTime();
    sample->color[sample->num] = (GPACK_RGBA5551(r, g, b, 1) << 16) | GPACK_RGBA5551(r, g, b, 1);
    return sample->num++;
}

// End a measurement and return how long it took.
u64 HuProfSampleEnd(HuProfSample* sample, s16 no) {
    if (no >= 0) {
        sample->end[no] = osGetTime();
    }
    return sample->end[no] - sample->start[no];
}

// Start a measurement of the graphics.
s16 HuProfGfxSampleStart(u8 r, u8 g, u8 b) {
    return HuProfRecordSample(&HuProfSampleBuf, r, g, b);
}

// End a measurement of the graphics.
void HuProfGfxSampleEnd(s16 no) {
    HuProfSampleEnd(&HuProfSampleBuf, no);
}

// Start a measurement inside an interrupt.
s16 HuProfIntSampleStart(u8 r, u8 g, u8 b) {
    s16 no;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    no = HuProfRecordSample(&HuProfIntSampleBuf, r, g, b);
    osSetIntMask(mask);
    return no;
}

// End a measurement inside an interrupt.
void HuProfIntSampleEnd(s16 no) {
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    HuProfSampleEnd(&HuProfIntSampleBuf, no);
    osSetIntMask(mask);
}

// Start again with the measurements of the graphics.
void HuProfGfxReset(void) {
    HuProfSample* sample = &HuProfSampleBuf;
    HuProfSample* rspTime = &HuProfRspTime;
    u32 mask;
    
    sample->num = 0;
    mask = osSetIntMask(1U);
    sample->startTime = rspTime->startTime;
    osSetIntMask(mask);
}

// Keep the measurements of this frame for the bars.
void HuProfGfxCopy(void) {
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    bcopy(&HuProfSampleBuf, &HuProfDispBuf, sizeof(HuProfSample));
    osSetIntMask(mask);
}

// Start again with the measurements of the interrupts.
void HuProfIntReset(void) {
    HuProfSample* sample = &HuProfIntSampleBuf;
    HuProfSample* rspTime = &HuProfRspTime;
    
    sample->num = 0;
    sample->startTime = rspTime->startTime;
}

// Does nothing.
void HuProfStub(void) {
}

// Would draw the bars; empty in the finished game.
Gfx* HuProfBarsDraw(void * sample, Gfx* gfx, s32 type) {
    return gfx;
}

// Send the graphics task with the bars.
void HuProfDraw(void) {
    Gfx* gfx = &HuProfDL;
    HuProfTaskDramStack = gThread3Stack;
    HuProfTaskYieldData = gThreadYieldStack;
    HuProfTaskOutputBuf = gThreadOutStack;
    HuProfTaskOutputBufSize = gThreadOutStackSize;
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_FILL);
    gDPSetRenderMode(gfx++, G_RM_NOOP, G_RM_NOOP2);
    gfx = HuProfBarsDraw(&HuProfDispBuf, gfx, 0);
    gfx = HuProfBarsDraw(&HuProfIntSampleBuf, gfx, 2);
    gDPFullSync(gfx++);
    gSPEndDisplayList(gfx++);
    osJamMesg(&HuSchedTaskMesgQ, &HuProfTaskType, 0);
}