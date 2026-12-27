#include "common.h"
#include "lib/2.0I/os/osint.h"

#define	PHYS_TO_K1(x)	((x)|0xA0000000)	/* physical to kseg1 */
#define PI_BASE_REG         0x04600000
#define PI_BSD_DOM1_LAT_REG (PI_BASE_REG + 0x14)
#define PI_BSD_DOM1_PWD_REG (PI_BASE_REG + 0x18)
#define PI_BSD_DOM1_PGS_REG (PI_BASE_REG + 0x1C)    /*   page size */
#define PI_BSD_DOM1_RLS_REG (PI_BASE_REG + 0x20)
#define PI_BSD_DOM2_LAT_REG (PI_BASE_REG + 0x24)    /* Domain 2 latency */
#define PI_BSD_DOM2_PWD_REG (PI_BASE_REG + 0x28)    /*   pulse width */
#define PI_BSD_DOM2_PGS_REG (PI_BASE_REG + 0x2C)    /*   page size */
#define PI_BSD_DOM2_RLS_REG (PI_BASE_REG + 0x30)    /*   release duration */
#define	IO_READ(addr)       (*(vu32*)PHYS_TO_K1(addr))
#define AI_BASE_REG     0x04500000
#define AI_CONTROL_REG      (AI_BASE_REG + 0x08)    /* R2: DMA Control */
#define AI_DACRATE_REG      (AI_BASE_REG + 0x10)    /* R4: DAC rate 14-lsb*/
#define AI_BITRATE_REG      (AI_BASE_REG + 0x14)    /* R5: Bit rate 4-lsb */
#define	IO_WRITE(addr,data) (*(vu32*)PHYS_TO_K1(addr)=(u32)(data))

typedef struct {
    u32 inst1;
    u32 inst2;
    u32 inst3;
    u32 inst4;
} __osExceptionVector;

extern OSPiHandle __Dom1SpeedParam;
extern OSPiHandle __Dom2SpeedParam;
extern u32 __osFinalrom;
extern __osExceptionVector __osExceptionPreamble[];

void createSpeedParam(void);

u64 osClockRate = 62500000; // clock rate
s32 osViClock = 48681812; // NTSC
u32 __osShutdown = 0;
u32 __OSGlobalIntMask = 0x3FFF01;

void __osInitialize_common(void) {
    u32 pifdata;

    __osFinalrom = 1;
    __osSetSR(__osGetSR() | 0x20000000);
    __osSetFpcCsr(0x01000800);
    while (__osSiRawReadIo(0x1FC007FC, &pifdata)) {
    }
    while (__osSiRawWriteIo(0x1FC007FC, pifdata | 8)) {
    }
    *(__osExceptionVector *)0x80000000 = *__osExceptionPreamble;
    *(__osExceptionVector *)0x80000080 = *__osExceptionPreamble;
    *(__osExceptionVector *)0x80000100 = *__osExceptionPreamble;
    *(__osExceptionVector *)0x80000180 = *__osExceptionPreamble;
    osWritebackDCache((void *)0x80000000, 0x190);
    osInvalICache((void *)0x80000000, 0x190);
    createSpeedParam();
    osUnmapTLBAll();
    osMapTLBRdb();
    osClockRate = osClockRate * 3 / 4;
    if (osResetType == 0) {
        bzero(osAppNMIBuffer, 0x40);
    }
    if (osTvType == 0) {
        osViClock = 49656530;
    } else if (osTvType == 2) {
        osViClock = 48628316;
    } else {
        osViClock = 48681812;
    }
    if (__osGetCause() & 0x1000) {
        while (TRUE) {
        }
    }
    IO_WRITE(AI_CONTROL_REG, 1);
    IO_WRITE(AI_DACRATE_REG, 0x3FFF);
    IO_WRITE(AI_BITRATE_REG, 0xF);
}

void createSpeedParam(void) {
    __Dom1SpeedParam.type = 7;
    __Dom1SpeedParam.latency = IO_READ(PI_BSD_DOM1_LAT_REG);
    __Dom1SpeedParam.pulse = IO_READ(PI_BSD_DOM1_PWD_REG);
    __Dom1SpeedParam.pageSize = IO_READ(PI_BSD_DOM1_PGS_REG);
    __Dom1SpeedParam.relDuration = IO_READ(PI_BSD_DOM1_RLS_REG);
    __Dom2SpeedParam.type = 7;
    __Dom2SpeedParam.latency = IO_READ(PI_BSD_DOM2_LAT_REG);
    __Dom2SpeedParam.pulse = IO_READ(PI_BSD_DOM2_PWD_REG);
    __Dom2SpeedParam.pageSize = IO_READ(PI_BSD_DOM2_PGS_REG);
    __Dom2SpeedParam.relDuration = IO_READ(PI_BSD_DOM2_RLS_REG);
}
