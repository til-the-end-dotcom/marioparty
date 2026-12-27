#include "common.h"

extern HeapNode* perm_heap_addr;
extern HeapNode* temp_heap_addr;

void MakePermHeap(void* arg0, u32 arg1) {
    perm_heap_addr = HuMemHeapInit(arg0, arg1);
}

void* HuMemDirectMalloc(s32 size) {
    return HuMemMemoryAlloc(perm_heap_addr, size);
}

void HuMemDirectFree(void* arg0) {
    HuMemMemoryFree(arg0);
}

void HuMemMemoryReallocPerm(void* arg0, u32 arg1) {
    Realloc(perm_heap_addr, arg0, arg1);
}

void HuMemHeapAllocPermSizeGet() {
    GetAllocatedHeapSize(perm_heap_addr);
}

void HuMemUsedMemoryBlockGetPerm() {
    GetUsedMemoryBlockCount(perm_heap_addr);
}

void MakeTempHeap(void* arg0, u32 arg1) {
    temp_heap_addr = HuMemHeapInit(arg0, arg1);
}

void* MallocTemp(u32 size) {
    return HuMemMemoryAlloc(temp_heap_addr, (s32) size);
}

void FreeTemp(void* arg0) {
    HuMemMemoryFree(arg0);
}

void HuMemMemoryReallocTemp(void* arg0, u32 arg1) {
    Realloc(temp_heap_addr, arg0, arg1);
}

void HuMemHeapAllocTempSizeGet() {
    GetAllocatedHeapSize(temp_heap_addr);
}

void HuMemUsedMemoryBlockGetTemp() {
    GetUsedMemoryBlockCount(temp_heap_addr);
}
