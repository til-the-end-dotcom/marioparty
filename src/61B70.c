#include "common.h"
#include "PR/os.h"

typedef struct unk_Struct_func_800611A4 {
    OSTime unk_00;
    s16 unk_08;
    Vec2s unk_0A;
    char unk_0E[2]; // likely padding or Vec3s unk_0A;
    s32 unk_10[10];
    u64 unk_38[10];
    u64 unk_88[10];
} unk_Struct_func_800611A4;

extern OSMesg HuProfTaskType;
extern s32 HuProfTaskDramStack;
extern s32 HuProfTaskOutputBuf;
extern s32 HuProfTaskOutputBufSize;
extern s32 HuProfTaskYieldData;
extern Gfx HuProfDL;
extern s32 D_800ECB34;
extern OSMesgQueue HuSchedTaskMesgQ;
extern s32 D_800F09F0;
extern s32 D_800F2CBC;
extern s32 gThread3Stack;
extern s32 osJamMesg(OSMesgQueue *, OSMesg, s32);
extern s32 D_800D8B84;
extern s16 D_800D8B88;
extern s32 D_800D8C5C;
extern unk_Struct_func_800611A4 HuProfDispBuf;
extern unk_Struct_func_800611A4 HuProfSampleBuf;
extern unk_Struct_func_800611A4 HuProfIntSampleBuf;
extern unk_Struct_func_800611A4 HuProfRspTime;
extern OSMesgQueue HuProfTaskMesgQ;

INCLUDE_ASM("asm/nonmatchings/61B70", HuProfInit);

void HuProfRecordAwaitRsp(void) {
    HuProfRspTime.unk_00 = osGetTime();
    while (!osRecvMesg(&HuProfTaskMesgQ, NULL, 0)) {

    } 
}

s16 HuProfRecordSample(unk_Struct_func_800611A4* arg0, u8 arg1, u8 arg2, u8 arg3) {
    if (arg0->unk_08 >= 10) {
        return -1;
    }
    arg0->unk_38[arg0->unk_08] = osGetTime();
    arg0->unk_10[arg0->unk_08] = (GPACK_RGBA5551(arg1, arg2, arg3, 1) << 16) | GPACK_RGBA5551(arg1, arg2, arg3, 1);
    return arg0->unk_08++;
}

u64 HuProfSampleEnd(unk_Struct_func_800611A4* arg0, s16 arg1) {
    if (arg1 >= 0) {
        arg0->unk_88[arg1] = osGetTime();
    }
    return arg0->unk_88[arg1] - arg0->unk_38[arg1];
}

s16 HuProfGfxSampleStart(u8 arg0, u8 arg1, u8 arg2) {
    return HuProfRecordSample(&HuProfSampleBuf, arg0, arg1, arg2);
}

void HuProfGfxSampleEnd(s16 arg0) {
    HuProfSampleEnd(&HuProfSampleBuf, arg0);
}

s16 HuProfIntSampleStart(u8 arg0, u8 arg1, u8 arg2) {
    s16 temp_s0;
    OSIntMask temp_s3;

    temp_s3 = osSetIntMask(OS_IM_NONE);
    temp_s0 = HuProfRecordSample(&HuProfIntSampleBuf, arg0, arg1, arg2);
    osSetIntMask(temp_s3);
    return temp_s0;
}

void HuProfIntSampleEnd(s16 arg0) {
    OSIntMask temp_s1;

    temp_s1 = osSetIntMask(OS_IM_NONE);
    HuProfSampleEnd(&HuProfIntSampleBuf, arg0);
    osSetIntMask(temp_s1);
}

void HuProfGfxReset(void) {
    unk_Struct_func_800611A4* temp = &HuProfSampleBuf;
    unk_Struct_func_800611A4* temp2 = &HuProfRspTime;
    u32 temp_v0;
    
    temp->unk_08 = 0;
    temp_v0 = osSetIntMask(1U);
    temp->unk_00 = temp2->unk_00;
    osSetIntMask(temp_v0);
}

void HuProfGfxCopy(void) {
    OSIntMask temp_s0;

    temp_s0 = osSetIntMask(OS_IM_NONE);
    bcopy(&HuProfSampleBuf, &HuProfDispBuf, sizeof(unk_Struct_func_800611A4));
    osSetIntMask(temp_s0);
}

void HuProfIntReset(void) {
    unk_Struct_func_800611A4* temp = &HuProfIntSampleBuf;
    unk_Struct_func_800611A4* temp2 = &HuProfRspTime;
    
    temp->unk_08 = 0;
    temp->unk_00 = temp2->unk_00;
}

void HuProfStub(void) {
}

Gfx* HuProfBarsDraw(void * arg0, Gfx* arg1, s32 arg2) {
    return arg1;
}

void HuProfDraw(void) {
    Gfx* gfx = &HuProfDL;
    HuProfTaskDramStack = gThread3Stack;
    HuProfTaskYieldData = D_800F09F0;
    HuProfTaskOutputBuf = D_800F2CBC;
    HuProfTaskOutputBufSize = D_800ECB34;
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_FILL);
    gDPSetRenderMode(gfx++, G_RM_NOOP, G_RM_NOOP2);
    gfx = HuProfBarsDraw(&HuProfDispBuf, gfx, 0);
    gfx = HuProfBarsDraw(&HuProfIntSampleBuf, gfx, 2);
    gDPFullSync(gfx++);
    gSPEndDisplayList(gfx++);
    osJamMesg(&HuSchedTaskMesgQ, &HuProfTaskType, 0);
}