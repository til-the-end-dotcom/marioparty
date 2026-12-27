#include "common.h"

s32 __osSpSetPc(u32 pc);
void osAfterPreNMI(void);

// Resets the program counter of the RSP.
void osAfterPreNMI(void) {
    __osSpSetPc(0);
}
