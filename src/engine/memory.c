// The two heaps: the permanent one and the temporary one, which each overlay starts anew.
// Mario Party 2: memory.c.

#include "common.h"

extern HeapNode* perm_heap_addr;
extern HeapNode* temp_heap_addr;

// Creates the permanent heap.
// Mario Party 2: HuMemHeapInitPerm
void MakePermHeap(void* ptr, u32 size) {
    perm_heap_addr = HuMemHeapInit(ptr, size);
}

// Allocates from the permanent heap.
// Mario Party 2: HuMemMemoryAllocPerm
void* HuMemDirectMalloc(s32 size) {
    return HuMemMemoryAlloc(perm_heap_addr, size);
}

// Frees memory of the permanent heap.
// Mario Party 2: HuMemMemoryFreePerm
void HuMemDirectFree(void* ptr) {
    HuMemMemoryFree(ptr);
}

// Changes the size of a block. Original mistake: the new address is not returned.
void HuMemMemoryReallocPerm(void* ptr, u32 size) {
    Realloc(perm_heap_addr, ptr, size);
}

// Returns the number of allocated bytes in the permanent heap.
s32 HuMemHeapAllocPermSizeGet(void) {
    return GetAllocatedHeapSize(perm_heap_addr);
}

// Returns the number of blocks in use in the permanent heap.
s32 HuMemUsedMemoryBlockGetPerm(void) {
    return GetUsedMemoryBlockCount(perm_heap_addr);
}

// Creates the temporary heap.
void MakeTempHeap(void* ptr, u32 size) {
    temp_heap_addr = HuMemHeapInit(ptr, size);
}

// Allocates from the temporary heap.
// Mario Party 2: HuMemMemoryAllocTemp
void* MallocTemp(u32 size) {
    return HuMemMemoryAlloc(temp_heap_addr, size);
}

// Frees memory of the temporary heap.
// Mario Party 2: HuMemMemoryFreeTemp
void FreeTemp(void* ptr) {
    HuMemMemoryFree(ptr);
}

// Changes the size of a block. Original mistake: the new address is not returned.
void HuMemMemoryReallocTemp(void* ptr, u32 size) {
    Realloc(temp_heap_addr, ptr, size);
}

// Original mistake: the number of allocated bytes is not returned.
void HuMemHeapAllocTempSizeGet() {
    GetAllocatedHeapSize(temp_heap_addr);
}

// Original mistake: the number of blocks is not returned.
void HuMemUsedMemoryBlockGetTemp() {
    GetUsedMemoryBlockCount(temp_heap_addr);
}
