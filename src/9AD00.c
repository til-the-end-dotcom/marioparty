// Nintendo 64 library (libultra): __osSiDeviceBusy.

#include "common.h"
#include "lib/2.0I/os/osint.h"
#include "lib/2.0I/io/siint.h"

#define	PHYS_TO_K1(x)	((x)|0xA0000000)	/* physical to kseg1 */
#define SI_BASE_REG             0x04800000
#define SI_STATUS_REG           (SI_BASE_REG + 0x18)
#define SI_STATUS_DMA_BUSY  (1 <<  0) /* DMA in progress */
#define SI_STATUS_RD_BUSY   (1 <<  1) /* IO access in progress */
#define	IO_READ(addr)       (*(vu32*)PHYS_TO_K1(addr))

int __osSiDeviceBusy(void);

// libultra: is the serial interface (controllers) busy?
int __osSiDeviceBusy(void) {
    register u32 stat = IO_READ(SI_STATUS_REG);

    if (stat & (SI_STATUS_DMA_BUSY | SI_STATUS_RD_BUSY)) {
        return 1;
    } else {
        return 0;
    }
}
