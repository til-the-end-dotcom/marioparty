// Nintendo 64 library (libultra): __osSpDeviceBusy.

#include "common.h"
#include "lib/2.0I/os/osint.h"

#define	PHYS_TO_K1(x)	((x)|0xA0000000)	/* physical to kseg1 */
#define SP_BASE_REG         0x04040000
#define SP_STATUS_REG       (SP_BASE_REG + 0x10)
#define SP_STATUS_DMA_BUSY      (1 <<  2)
#define SP_STATUS_DMA_FULL      (1 <<  3)
#define SP_STATUS_IO_FULL       (1 <<  4)
#define	IO_READ(addr)       (*(vu32*)PHYS_TO_K1(addr))

int __osSpDeviceBusy(void) {
    register u32 stat = IO_READ(SP_STATUS_REG);

    if (stat & (SP_STATUS_DMA_BUSY | SP_STATUS_DMA_FULL | SP_STATUS_IO_FULL)) {
        return 1;
    } else {
        return 0;
    }
}
