// Memory with tags: all blocks with the same tag can be freed at once.

#include "common.h"
#include "engine/mallocblock.h"

s16 gHuMemIsDirty = 0;

// Set the low level malloc and free functions and create the sentinel of the block list, freeing the old blocks first if the heap is marked dirty.
void HuMemInit(void* (*malloc)(s32), void (*free)(void*)) {
    HuMallocHeader* newBlock;

    gMallocFunc = malloc;
    gFreeFunc = free;

    if (gHuMemIsDirty != 0) {
        HuMemFreeAll();
    }

    newBlock = (HuMallocHeader*) gMallocFunc(sizeof(HuMallocHeader));
    gLastMallocBlock = newBlock;
    gFirstMallocBlock = newBlock;

    newBlock->data = NULL;
    newBlock->tag = -1;
    newBlock->prev = newBlock;
    newBlock->next = newBlock;

    HuMemDelayedFreeNum = 0;
}

// Allocate a block with tag 0.
void* HuMemAlloc(s32 size) {
    return HuMemAllocTagExec(size, 0);
}

// Allocates a block with a tag.
void* HuMemAllocTag(s32 size, s16 tag) {
    return HuMemAllocTagExec(size, tag);
}

// Allocate a block with a tag and link it into the block list. The block header sits after the data.
// Mario Party 2: HuMemAllocTag
void* HuMemAllocTagExec(s32 size, s16 tag) {
    void* data;
    HuMallocHeader* header;

    size = (size + 7) & ~7;

    data = gMallocFunc(size + sizeof(HuMallocHeader));
    header = (HuMallocHeader*) (data + size);

    header->prev = gFirstMallocBlock;
    header->next = gFirstMallocBlock->next;

    gFirstMallocBlock->next->prev = header;
    gFirstMallocBlock->next = header;

    header->tag = tag;
    header->size = size;
    header->data = data;
    header->creationFrame = Hu3DFrameCnt;

    return header->data;
}

// Free the block that holds this data pointer.
void HuMemFree(void* data) {
    HuMallocHeader* block = gFirstMallocBlock->next;

    while (data != block->data) {
        block = block->next;

        if (block == gLastMallocBlock) {
            return;
        }
    }

    HuMemBlockFree(block);
}

// Unlink a block header from the list and free its memory.
void HuMemBlockFree(HuMallocHeader* block) {
    block->next->prev = block->prev;
    block->prev->next = block->next;

    gFreeFunc(block->data);
}

// Free every block with this tag. Delayed-free blocks are counted down instead and freed when their frame count reaches zero.
void HuMemFreeAllWithTag(s16 tag) {
    HuMallocHeader* block = gFirstMallocBlock->next;
    HuMallocHeader* prevBlk;

    while (block != gLastMallocBlock) {
        if (block->tag == tag) {
            if (block->tag != -1) {
                prevBlk = block->prev;
                HuMemBlockFree(block);
                block = prevBlk;
            } else {
                block->framesLeft--;

                if (!(block->framesLeft & 0xFF)) {
                    prevBlk = block->prev;
                    HuMemBlockFree(block);
                    block = prevBlk;

                    HuMemDelayedFreeNum--;
                    if (HuMemDelayedFreeNum <= 0) {
                        break;
                    }
                }
            }
        }

        block = block->next;
    }
}

// Free a block once the frames being drawn no longer use it.
void HuMemDelayedFree(void* data) {
    HuMallocHeader* block = gFirstMallocBlock->next;

    while (data != block->data) {
        block = block->next;

        if (block == gLastMallocBlock) {
            return;
        }
    }

    block->tag = -1;
    block->framesLeft = Hu3DBufNum + 1;
    HuMemDelayedFreeNum++;
}

// Delayed free of every block with this tag.
void HuMemDelayedFreeAllWithTag(s16 tag) {
    HuMallocHeader* block = gFirstMallocBlock->next;

    while (block != gLastMallocBlock) {
        if (block->tag == tag) {
            block->tag = -1;
            block->framesLeft = Hu3DBufNum + 1;
            HuMemDelayedFreeNum++;
        }

        block = block->next;
    }
}

// Mark the heap so that the next HuMemInit or HuMemCleanUp frees everything.
void HuMemSetDirty(void) {
    gHuMemIsDirty = 1;
}

// Free every block and the sentinel.
void HuMemFreeAll(void) {
    HuMallocHeader* block = gFirstMallocBlock->next;

    while (block != gLastMallocBlock) {
        HuMallocHeader* prevBlk = block->prev;
        HuMemBlockFree(block);
        block = prevBlk->next;
    }

    gFreeFunc(gLastMallocBlock);

    HuMemDelayedFreeNum = 0;
    gHuMemIsDirty = 0;
}

// Free everything if the heap is marked dirty, otherwise process the delayed-free blocks.
void HuMemCleanUp(void) {
    if (gHuMemIsDirty != 0) {
        HuMemFreeAll();
    } else if (HuMemDelayedFreeNum != 0) {
        HuMemFreeAllWithTag(-1);
    }
}

// Copies bytes. The source comes first.
void HuMemCopy(void* src, void* dst, s32 size) {
    for (; size != 0; size--) {
        *((u8*) dst) = *((u8*) src);
        src++;
        dst++;
    }
}

// Return the total size of the blocks with this tag.
s32 HuMemGetSizeTag(s16 tag) {
    HuMallocHeader* block = gFirstMallocBlock->next;
    s32 size = 0;

    while (block != gLastMallocBlock) {
        if (block->tag == tag) {
            size += block->size;
        }

        block = block->next;
    }

    return size;
}

// Return the total size of all blocks.
s32 HuMemGetSize(void) {
    HuMallocHeader* block = gFirstMallocBlock->next;
    s32 size = 0;

    while (block != gLastMallocBlock) {
        size += block->size;
        block = block->next;
    }

    return size;
}

// Change the tag of the block that holds this data pointer.
void HuMemSetTag(void* data, s16 tag) {
    HuMallocHeader* block = gFirstMallocBlock->next;

    while (data != block->data) {
        block = block->next;

        if (block == gLastMallocBlock) {
            return;
        }
    }

    block->tag = tag;
}
