#ifndef __MALLOCBLOCK_H
#define __MALLOCBLOCK_H

#include "common.h"

typedef struct HuMallocHeader {
    /* 0x00 */ void* data;
    /* 0x04 */ s8 framesLeft;
    /* 0x05 */ char unk_05;
    /* 0x06 */ s16 tag;
    /* 0x08 */ s32 size;
    /* 0x0C */ s32 creationFrame;
    /* 0x10 */ struct HuMallocHeader* prev;
    /* 0x14 */ struct HuMallocHeader* next;
} HuMallocHeader; //sizeof 0x18

void HuMemInit(void* (*)(s32), void (*)(void*));
void* HuMemAllocTagExec(s32, s16);
void HuMemFree(void*);
void HuMemBlockFree(HuMallocHeader*);
void HuMemDelayedFree(void*);
void HuMemFreeAll();
void HuMemCopy(void*, void*, s32);
void HuMemSetTag(void*, s16);

extern s16 gHuMemIsDirty;
extern s16 HuMemDelayedFreeNum;
extern HuMallocHeader* gLastMallocBlock;
extern void (*gFreeFunc)(void*);
extern u8 Hu3DBufNum;
extern s32 Hu3DFrameCnt;
extern void* (*gMallocFunc)(s32);
extern HuMallocHeader* gFirstMallocBlock;

#endif
