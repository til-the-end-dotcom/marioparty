// Nintendo 64 library (libultra): __osContRamRead.

#include "common.h"
#include "lib/2.0I/os/osint.h"
#include "lib/2.0I/io/siint.h"
#include "lib/2.0I/io/controller.h"

u8 __osContDataCrc(u8 *);

s32 __osPfsLastChannel = -1;

s32 __osContRamRead(OSMesgQueue *mq, int channel, u16 address, u8 *buffer) {
    s32 ret;
    int i;
    u8 *ptr;
    int retry = 2;

    __osSiGetAccess();
    do {
        ptr = (u8 *)&__osPfsPifRam;
        if (__osContLastCmd != 2 || __osPfsLastChannel != channel) {
            __osContLastCmd = 2;
            __osPfsLastChannel = channel;
            for (i = 0; i < channel; i++) {
                *ptr++ = 0;
            }
            __osPfsPifRam.pifstatus = 1;
            ((__OSContRamReadFormat *)ptr)->dummy = 0xFF;
            ((__OSContRamReadFormat *)ptr)->txsize = 3;
            ((__OSContRamReadFormat *)ptr)->rxsize = 0x21;
            ((__OSContRamReadFormat *)ptr)->cmd = 2;
            ((__OSContRamReadFormat *)ptr)->datacrc = 0xFF;
            ptr[sizeof(__OSContRamReadFormat)] = 0xFE;
        } else {
            ptr += channel;
        }
        ((__OSContRamReadFormat *)ptr)->addrh = address >> 3;
        ((__OSContRamReadFormat *)ptr)->addrl = (u8)((address << 5) | __osContAddressCrc(address));
        __osSiRawStartDma(OS_WRITE, &__osPfsPifRam);
        osRecvMesg(mq, NULL, OS_MESG_BLOCK);
        __osSiRawStartDma(OS_READ, &__osPfsPifRam);
        osRecvMesg(mq, NULL, OS_MESG_BLOCK);
        ret = (((__OSContRamReadFormat *)ptr)->rxsize & 0xC0) >> 4;
        if (!ret) {
            if (__osContDataCrc(((__OSContRamReadFormat *)ptr)->data) != ((__OSContRamReadFormat *)ptr)->datacrc) {
                ret = __osPfsGetStatus(mq, channel);
                if (ret) {
                    break;
                }
                ret = 4;
            } else {
                bcopy(((__OSContRamReadFormat *)ptr)->data, buffer, 32);
                if (((__OSContRamReadFormat *)ptr)->datacrc == 0xFF) {
                    ret = __osPfsGetStatus(mq, channel);
                }
            }
        } else {
            ret = 1;
        }
    } while ((ret == 4) && (retry-- >= 0));
    __osSiRelAccess();
    return ret;
}
