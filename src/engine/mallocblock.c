#include "common.h"
#include "engine/mallocblock.h"

void HuMemInit(void* (*arg0)(s32), void (*arg1)(void*)) {
    HuMallocHeader* temp_v0;

    gMallocFunc = arg0;
    gFreeFunc = arg1;

    if (gHuMemIsDirty != 0) {
        HuMemFreeAll();
    }

    temp_v0 = (HuMallocHeader*) gMallocFunc(sizeof(HuMallocHeader));
    gLastMallocBlock = temp_v0;
    gFirstMallocBlock = temp_v0;

    temp_v0->data = NULL;
    temp_v0->tag = -1;
    temp_v0->prev = temp_v0;
    temp_v0->next = temp_v0;

    HuMemDelayedFreeNum = 0;
}

void* HuMemAlloc(s32 size) {
    return HuMemAllocTagExec(size, 0);
}

void* HuMemAllocTag(s32 size, s16 arg1) {
    return HuMemAllocTagExec(size, arg1);
}

void* HuMemAllocTagExec(s32 size, s16 arg1) {
    void* temp_v0;
    HuMallocHeader* temp_v1;

    size = (size + 7) & ~7;

    temp_v0 = gMallocFunc(size + sizeof(HuMallocHeader));
    temp_v1 = (HuMallocHeader*) (temp_v0 + size);

    temp_v1->prev = gFirstMallocBlock;
    temp_v1->next = gFirstMallocBlock->next;

    gFirstMallocBlock->next->prev = temp_v1;
    gFirstMallocBlock->next = temp_v1;

    temp_v1->tag = arg1;
    temp_v1->size = size;
    temp_v1->data = temp_v0;
    temp_v1->creationFrame = Hu3DFrameCnt;

    return temp_v1->data;
}

void HuMemFree(void* arg0) {
    HuMallocHeader* var_a0 = gFirstMallocBlock->next;

    while (arg0 != var_a0->data) {
        var_a0 = var_a0->next;

        if (var_a0 == gLastMallocBlock) {
            return;
        }
    }

    HuMemBlockFree(var_a0);
}

void HuMemBlockFree(HuMallocHeader* arg0) {
    arg0->next->prev = arg0->prev;
    arg0->prev->next = arg0->next;

    gFreeFunc(arg0->data);
}

void HuMemFreeAllWithTag(s16 arg0) {
    HuMallocHeader* var_a0 = gFirstMallocBlock->next;
    HuMallocHeader* temp_s0;

    while (var_a0 != gLastMallocBlock) {
        if (var_a0->tag == arg0) {
            if (var_a0->tag != -1) {
                temp_s0 = var_a0->prev;
                HuMemBlockFree(var_a0);
                var_a0 = temp_s0;
            } else {
                var_a0->framesLeft--;

                if (!(var_a0->framesLeft & 0xFF)) {
                    temp_s0 = var_a0->prev;
                    HuMemBlockFree(var_a0);
                    var_a0 = temp_s0;

                    HuMemDelayedFreeNum--;
                    if (HuMemDelayedFreeNum <= 0) {
                        break;
                    }
                }
            }
        }

        var_a0 = var_a0->next;
    }
}

void HuMemDelayedFree(void* arg0) {
    HuMallocHeader* var_v1 = gFirstMallocBlock->next;

    while (arg0 != var_v1->data) {
        var_v1 = var_v1->next;

        if (var_v1 == gLastMallocBlock) {
            return;
        }
    }

    var_v1->tag = -1;
    var_v1->framesLeft = Hu3DBufNum + 1;
    HuMemDelayedFreeNum++;
}

void HuMemDelayedFreeAllWithTag(s16 arg0) {
    HuMallocHeader* var_v1 = gFirstMallocBlock->next;

    while (var_v1 != gLastMallocBlock) {
        if (var_v1->tag == arg0) {
            var_v1->tag = -1;
            var_v1->framesLeft = Hu3DBufNum + 1;
            HuMemDelayedFreeNum++;
        }

        var_v1 = var_v1->next;
    }
}

void HuMemSetDirty(void) {
    gHuMemIsDirty = 1;
}

void HuMemFreeAll(void) {
    HuMallocHeader* var_a0 = gFirstMallocBlock->next;

    while (var_a0 != gLastMallocBlock) {
        HuMallocHeader* temp_s0 = var_a0->prev;
        HuMemBlockFree(var_a0);
        var_a0 = temp_s0->next;
    }

    gFreeFunc(gLastMallocBlock);

    HuMemDelayedFreeNum = 0;
    gHuMemIsDirty = 0;
}

void HuMemCleanUp(void) {
    if (gHuMemIsDirty != 0) {
        HuMemFreeAll();
    } else if (HuMemDelayedFreeNum != 0) {
        HuMemFreeAllWithTag(-1);
    }
}

void HuMemCopy(void* arg0, void* arg1, s32 arg2) {
    for (; arg2 != 0; arg2--) {
        *((u8*) arg1) = *((u8*) arg0);
        arg0++;
        arg1++;
    }
}

s32 HuMemGetSizeTag(s16 arg0) {
    HuMallocHeader* var_v1 = gFirstMallocBlock->next;
    s32 var_a1 = 0;

    while (var_v1 != gLastMallocBlock) {
        if (var_v1->tag == arg0) {
            var_a1 += var_v1->size;
        }

        var_v1 = var_v1->next;
    }

    return var_a1;
}

s32 HuMemGetSize(void) {
    HuMallocHeader* var_v1 = gFirstMallocBlock->next;
    s32 var_a0 = 0;

    while (var_v1 != gLastMallocBlock) {
        var_a0 += var_v1->size;
        var_v1 = var_v1->next;
    }

    return var_a0;
}

void HuMemSetTag(void* arg0, s16 arg1) {
    HuMallocHeader* var_v1 = gFirstMallocBlock->next;

    while (arg0 != var_v1->data) {
        var_v1 = var_v1->next;

        if (var_v1 == gLastMallocBlock) {
            return;
        }
    }

    var_v1->tag = arg1;
}
