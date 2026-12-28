// Nintendo 64 library (libultra): __osSiRawReadIo.

#include "common.h"
#include "lib/2.0I/os/osint.h"
#include "lib/2.0I/io/siint.h"

#define	PHYS_TO_K1(x)	((x)|0xA0000000)	/* physical to kseg1 */
#define	IO_READ(addr)       (*(vu32*)PHYS_TO_K1(addr))


// Mario Party 2: __osSpRawReadIo
s32 __osSiRawReadIo(u32 devAddr, u32 *data) {
    if (__osSiDeviceBusy()) {
        return -1;
    }
    *data = IO_READ(devAddr);
    return 0;
}
