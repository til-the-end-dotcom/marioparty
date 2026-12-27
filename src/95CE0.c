// Nintendo 64 library (libultra): __osSpGetStatus, __osSpSetStatus, __osSpSetPc and __osViInit.

#include "common.h"
#include "lib/2.0I/os/osint.h"
#include "lib/2.0I/io/viint.h"

#define	PHYS_TO_K1(x)	((x)|0xA0000000)	/* physical to kseg1 */
#define SP_BASE_REG         0x04040000
#define SP_STATUS_REG       (SP_BASE_REG + 0x10)
#define SP_PC_REG       0x04080000
#define SP_STATUS_HALT          (1 <<  0)
#define	IO_READ(addr)       (*(vu32*)PHYS_TO_K1(addr))
#define	IO_WRITE(addr,data) (*(vu32*)PHYS_TO_K1(addr)=(u32)(data))
#define	K0BASE		0x80000000
#define VI_BASE_REG     0x04400000
#define VI_CONTROL_REG      (VI_BASE_REG + 0x00)
#define VI_CURRENT_REG          (VI_BASE_REG + 0x10)

extern OSViMode osViModeNtscLan1; // NTSC
extern OSViMode osViModePalLan1; // PAL
extern OSViMode osViModeMpalLan1; // MPAL

__OSViContext viContextTbl[2] = { { 0 }, { 0 } };
__OSViContext *__osViCurr = &viContextTbl[0];
__OSViContext *__osViNext = &viContextTbl[1];

u32 __osSpGetStatus(void) {
    return IO_READ(SP_STATUS_REG);
}

void __osSpSetStatus(u32 arg0) {
    IO_WRITE(SP_STATUS_REG, arg0);
}

s32 __osSpSetPc(u32 pc) {
    register u32 stat = IO_READ(SP_STATUS_REG);

    if (!(stat & SP_STATUS_HALT)) {
        return -1;
    }
    IO_WRITE(SP_PC_REG, pc);
    return 0;
}

void __osViInit(void) {
    bzero(viContextTbl, sizeof(viContextTbl));
    __osViCurr = &viContextTbl[0];
    __osViNext = &viContextTbl[1];
    __osViNext->retraceCount = 1;
    __osViCurr->retraceCount = 1;
    __osViNext->framep = (void *)K0BASE;
    __osViCurr->framep = (void *)K0BASE;
    if (osTvType == OS_TV_PAL) {
        __osViNext->modep = &osViModePalLan1;
    } else if (osTvType == OS_TV_MPAL) {
        __osViNext->modep = &osViModeMpalLan1;
    } else {
        __osViNext->modep = &osViModeNtscLan1;
    }
    __osViNext->state = VI_STATE_BLACK;
    __osViNext->control = __osViNext->modep->comRegs.ctrl;
    while (IO_READ(VI_CURRENT_REG) > 10) {
    }
    IO_WRITE(VI_CONTROL_REG, 0);
    __osViSwapContext();
}
