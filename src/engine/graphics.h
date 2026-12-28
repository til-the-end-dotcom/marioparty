
#ifndef __GRAPHICS_H
#define __GRAPHICS_H

#include "PR/os.h"

void HuGfxFrameBufferSet(void**, u16, u16); // Init graphics frame buffer pool                        
void HuGfxStackSet(u64**); // Set gThreadStacks
void HuGfxUcodeTableSet(s32*); // Set graphics state
void HuGfxFrameRetraceSet(u32); // Set unk swap chain state
void HuGfxThreadProc(void*); // Swap Chain Loop

void HuProfStub();
void HuProfIntReset();


#endif