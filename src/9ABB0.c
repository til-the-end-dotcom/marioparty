// Nintendo 64 library (libultra): __osSiRawWriteIo.

#include "common.h"
#include "lib/2.0I/os/osint.h"
#include "lib/2.0I/io/siint.h"

#define	PHYS_TO_K1(x)	((x)|0xA0000000)	/* physical to kseg1 */
#define	IO_WRITE(addr,data) (*(vu32*)PHYS_TO_K1(addr)=(u32)(data))


// Mario Party 2: __osSpRawWriteIo
s32 __osSiRawWriteIo(u32 devAddr, u32 data) {
    if (__osSiDeviceBusy()) {
        return -1;
    }
    IO_WRITE(devAddr, data);
    return 0;
}
