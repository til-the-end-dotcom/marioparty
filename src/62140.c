#include "common.h"
#include "PR/os.h"

typedef struct box {
    u16 activeBool;
    s16 unk_02;
    s32 xPosStart;
    s32 yPosStart;
    s32 width;
    s32 height;
    u32 rgba;
} box;

typedef struct unk62140_2 {
/* 0x00 */ s16 unk_00;
/* 0x04 */ s32 unk_04;
/* 0x08 */ s32 unk_08;
/* 0x0C */ s32 unk_0C;
} unk62140_2;

typedef struct unk62140_3 {
/* 0x00 */ s8 unk_00;
/* 0x01 */ s8 unk_01;
/* 0x02 */ s8 unk_02;
/* 0x03 */ s8 unk_03; //D_800F09E7
/* 0x04 */ s8 unk_04;
/* 0x05 */ s8 unk_05;
/* 0x06 */ s8 unk_06;
/* 0x06 */ s8 unk_07;
/* 0x06 */ s8 unk_08;
/* 0x06 */ s8 unk_09;
/* 0x06 */ s8 unk_0A;
/* 0x06 */ s8 unk_0B;
/* 0x06 */ s8 unk_0C;
} unk62140_3;

typedef struct unkStruct_zz {
    s32 unk_00;
    char unk_04[0x44];
} unkStruct_zz;

extern unkStruct_zz D_800D9378[];

s32 RequestSIFunction(HuSiMessage * siMessg, HuSiFunc func, void * arg, s32 type);
void sHuPfsFreeGet(OSPfs* arg0);
s32 sHuPfsInitAll(void);
s32 sHuPfsInit(s16* arg0);

extern box pfWinData[];
extern s16 saftyFrameF;
extern OSMesgQueue siEventMesgQ;
extern unk62140_3 saftyFrameColor;
extern u16 emppfwin;
extern OSPfs HuPfsData[];
s32 sHuPfsInit(s16* arg0);

INCLUDE_ASM("asm/nonmatchings/62140", sHuPfsStrConvert);

INCLUDE_ASM("asm/nonmatchings/62140", sHuPfsNameConvert);

s32 sHuPfsInitAll(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        sHuPfsInit(&i);
    }
    return 0;
}

void HuPfsInitAll() {
    HuSiMessage sp10;

    RequestSIFunction(&sp10, (void*)&sHuPfsInitAll, 0, 1);
}

s32 sHuPfsInit(s16* arg0) {
    u8 sp10;
    s16 temp_a2;
    s32 ret;

    if (osPfsIsPlug(&siEventMesgQ, &sp10) != 0) {
        sp10 = 0;
    }
    
    temp_a2 = *arg0;
    
    if ((sp10 >> temp_a2) & 1) {
        ret = osPfsInitPak(&siEventMesgQ, &HuPfsData[temp_a2], temp_a2);
    } else {
        ret = 1;
    }
    return ret;
}

void HuPfsInit(s16 arg0) {
    HuSiMessage sp10;

    RequestSIFunction(&sp10, (void*)&sHuPfsInit, &arg0, 2);
}

void sHuPfsRepair(s16* arg0) {
    osPfsRepairId(&HuPfsData[*arg0]);
}


void HuPfsRepair(s16 arg0) {
    HuSiMessage sp10;

    RequestSIFunction(&sp10, (void*)sHuPfsRepair, &arg0, 2);
}

void sHuPfsFreeGet(OSPfs* arg0) { // TODO: fix argument
    arg0->channel = 0;
    arg0->queue = NULL;
    if (osPfsNumFiles(&HuPfsData[((s16*)arg0)[0]], (s32*) &arg0->queue, (s32*) &arg0->channel) == 0) {
        osPfsFreeBlocks(&HuPfsData[((s16*)arg0)[0]], (void*) arg0->id);
    }
}

s32 HuPfsFreeGet(s16 arg0, s32* arg1, s32* arg2, s32* arg3) {
    HuSiMessage sp10;
    unk62140_2 sp20;
    sp20.unk_00 = arg0;

    RequestSIFunction(&sp10, (void*)&sHuPfsFreeGet, &sp20, 2);
    *arg1 = sp20.unk_04;
    *arg2 = sp20.unk_08;
    *arg3 = sp20.unk_0C;
    return sp10.ret;
}

void sHuPfsFileStateGet(OSPfs* arg0) { // TODO: fix argument
    u32 i = arg0->status;
    osPfsFileState(&HuPfsData[((s16*)arg0)[0]], (s32) arg0->queue, (OSPfsState *) &arg0->channel);
}

INCLUDE_ASM("asm/nonmatchings/62140", HuPfsFileStateGet);

INCLUDE_ASM("asm/nonmatchings/62140", sHuPfsFileFind);

INCLUDE_ASM("asm/nonmatchings/62140", HuPfsFileFind);

INCLUDE_ASM("asm/nonmatchings/62140", sHuPfsFileCreate);

INCLUDE_ASM("asm/nonmatchings/62140", HuPfsFileCreate);

INCLUDE_ASM("asm/nonmatchings/62140", sHuPfsFileDelete);

INCLUDE_ASM("asm/nonmatchings/62140", HuPfsFileDelete);

INCLUDE_ASM("asm/nonmatchings/62140", sHuPfsFileWrite);

INCLUDE_ASM("asm/nonmatchings/62140", HuPfsFileWrite);

INCLUDE_ASM("asm/nonmatchings/62140", sHuPfsFileRead);

INCLUDE_ASM("asm/nonmatchings/62140", HuPfsFileRead);

INCLUDE_ASM("asm/nonmatchings/62140", dmaInit);

INCLUDE_ASM("asm/nonmatchings/62140", HuStartDma);

INCLUDE_ASM("asm/nonmatchings/62140", dmaRead);

INCLUDE_ASM("asm/nonmatchings/62140", HuRomDmaCodeRead);

INCLUDE_ASM("asm/nonmatchings/62140", pfInit);

INCLUDE_ASM("asm/nonmatchings/62140", pfClsScr);

INCLUDE_ASM("asm/nonmatchings/62140", pfClrStrLine);

INCLUDE_ASM("asm/nonmatchings/62140", print8);

s16 pfWinCreate(s32 xPosStart, s32 yPosStart, s32 width, s32 height, s32 rgba) {
    box* boxPtr;
    s32 i;

    if (emppfwin >= 4) {
        return -1;
    }

    for (i = 0; i < 4; i++) {
       if (pfWinData[i].activeBool == 0) {
            break;
        }
    }

    boxPtr = &pfWinData[i];
    boxPtr->activeBool = 1;
    boxPtr->xPosStart = xPosStart;
    boxPtr->yPosStart = yPosStart;
    boxPtr->width = width;
    boxPtr->height = height;
    boxPtr->rgba = rgba;
    emppfwin++;
    return i;
}

void pfWinClose(s16 arg0) {
    if (emppfwin != 0) {
        pfWinData[arg0].activeBool = 0;
        emppfwin = emppfwin - 1;
    }
}

void pfWinCloseAll(void) {
    s32 i;
    emppfwin = 0;

    for (i = 0; i < 4; i++) {
        pfWinData[i].activeBool = 0;
    }
}

void saftyFrameSet(s8 arg0, s8 arg1, s8 arg2) {
    saftyFrameColor.unk_00 = arg0;
    saftyFrameColor.unk_01 = arg1;
    saftyFrameColor.unk_02 = arg2;
    saftyFrameColor.unk_03 = saftyFrameColor.unk_04 = saftyFrameColor.unk_05 = 0;
    saftyFrameF = 1;
}

void saftyFrameFlashSet(s8 arg0, s8 arg1, s8 arg2, s8 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8) {
    saftyFrameColor.unk_03 = arg0;
    saftyFrameColor.unk_04 = arg1;
    saftyFrameColor.unk_05 = arg2;
    saftyFrameColor.unk_06 = arg3;
    saftyFrameColor.unk_07 = arg4;
    saftyFrameColor.unk_08 = arg5;
    saftyFrameColor.unk_09 = arg6;
    saftyFrameColor.unk_0A = arg7;
    saftyFrameColor.unk_0B = arg8;
}

void saftyFrameFlashReset(void) { 
    saftyFrameColor.unk_03 = saftyFrameColor.unk_04 = saftyFrameColor.unk_05 = 0;
}

void saftyFrameReset(void) {
    saftyFrameF = 0;
}

void pfStrReplace(s16 arg0, u8* arg1) {
    u8* temp_v0;
    
    if (&D_800D9378[arg0] != NULL) {
        temp_v0 = (u8*)&D_800D9378[arg0];
        for (; *arg1 != 0; temp_v0++, arg1++) {
            *temp_v0 = *arg1;
        }
        *temp_v0 = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/62140", pfDrawFonts);
