// Nintendo 64 library (libultra): __osContRamWrite.

#include "common.h"
#include "lib/2.0I/os/osint.h"
#include "lib/2.0I/io/siint.h"
#include "lib/2.0I/io/controller.h"
#include "99880.h"

s32 __osContRamWrite(OSMesgQueue *mq, int channel, u16 address, u8 *buffer, int force) {
    s32 ret = 0;
    int i;
    u8 *ptr = (u8 *) &__osPfsPifRam;
    int retry = 2;
    u8 crc;

    if ((force != TRUE) && (address < 7) && (address != 0)) {
        return 0;
    }
    __osSiGetAccess();
    do {
        if (__osContLastCmd != CONT_CMD_WRITE_PAK || __osPfsLastChannel != channel) {
            __osContLastCmd = CONT_CMD_WRITE_PAK;
            __osPfsLastChannel = channel;
            for (i = 0; i < channel; i++) {
                *ptr++ = 0;
            }
            __osPfsPifRam.pifstatus = CONT_CMD_EXE;
            ((__OSContRamReadFormat *) ptr)->dummy = CONT_CMD_NOP;
            ((__OSContRamReadFormat *) ptr)->txsize = CONT_CMD_WRITE_PAK_TX;
            ((__OSContRamReadFormat *) ptr)->rxsize = CONT_CMD_WRITE_PAK_RX;
            ((__OSContRamReadFormat *) ptr)->cmd = CONT_CMD_WRITE_PAK;
            ((__OSContRamReadFormat *) ptr)->datacrc = 0xFF;
            ptr[sizeof(__OSContRamReadFormat)] = CONT_CMD_END;
        } else {
            ptr += channel;
        }
        ((__OSContRamReadFormat *) ptr)->addrh = address >> 3;
        ((__OSContRamReadFormat *) ptr)->addrl = (u8) ((address << 5) | __osContAddressCrc(address));
        bcopy(buffer, ((__OSContRamReadFormat *) ptr)->data, BLOCKSIZE);
        __osSiRawStartDma(OS_WRITE, &__osPfsPifRam);
        crc = __osContDataCrc(buffer);
        osRecvMesg(mq, NULL, OS_MESG_BLOCK);
        __osSiRawStartDma(OS_READ, &__osPfsPifRam);
        osRecvMesg(mq, NULL, OS_MESG_BLOCK);
        ret = (((__OSContRamReadFormat *) ptr)->rxsize & 0xC0) >> 4;
        if (!ret) {
            if (crc != ((__OSContRamReadFormat *) ptr)->datacrc) {
                ret = __osPfsGetStatus(mq, channel);
                if (ret != 0) {
                    break;
                }
                ret = PFS_ERR_CONTRFAIL;
            }
        } else {
            ret = PFS_ERR_NOPACK;
        }
    } while ((ret == PFS_ERR_CONTRFAIL) && (retry-- >= 0));
    __osSiRelAccess();
    return ret;
}
