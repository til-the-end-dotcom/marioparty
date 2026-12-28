#include "common.h"
#include "lib/2.0I/os/osint.h"

#define	K0BASE		0x80000000
#define	K1BASE		0xA0000000
#define	K2BASE		0xC0000000
#define	K0_TO_PHYS(x)	((x)&0x1FFFFFFF)	/* kseg0 to physical */
#define	K1_TO_PHYS(x)	((x)&0x1FFFFFFF)	/* kseg1 to physical */
#define	IS_KSEG0(x)	((u32)(x) >= K0BASE && (u32)(x) < K1BASE)
#define	IS_KSEG1(x)	((u32)(x) >= K1BASE && (u32)(x) < K2BASE)

u32 osVirtualToPhysical(void *addr) {
    if (IS_KSEG0((u32)addr)) {
        return K0_TO_PHYS((u32)addr);
    } else if (IS_KSEG1((u32)addr)) {
        return K1_TO_PHYS((u32)addr);
    } else {
        return __osProbeTLB(addr);
    }
}
