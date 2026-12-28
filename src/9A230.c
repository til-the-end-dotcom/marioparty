// Nintendo 64 library (libultra): osPfsChecker, corrupted_init, corrupted, __osPfsGetStatus, __osPfsRequestOneChannel and __osPfsGetOneChannelData.

#include "common.h"
#include "lib/2.0I/os/osint.h"
#include "lib/2.0I/io/siint.h"
#include "lib/2.0I/io/controller.h"
#include "9A230.h"

void __osPfsRequestOneChannel(int channel, u8 cmd);
void __osPfsGetOneChannelData(int channel, OSContStatus *data);

extern u8 __osPfsInodeCacheBank;

s32 corrupted_init(OSPfs *pfs, __OSInodeCache *cache);
s32 corrupted(OSPfs *pfs, __OSInodeUnit fpage, __OSInodeCache *cache);

// Libultra osPfsChecker
s32 osPfsChecker(OSPfs *pfs) {
    int j;
    s32 ret;
    __OSInodeUnit next_page;
    __OSInode next_inode;
    __OSInode checked_inode;
    __OSDir tmp_dir;
    __OSInodeUnit file_next_node[16];
    __OSInodeCache cache;
    int fixed = 0;
    int cc;
    int cl;
    int offset;
    u8 bank;
    u8 prev_bank = 254;

    ret = __osCheckId(pfs);
    if (ret == PFS_ERR_NEW_PACK) {
        ret = __osGetId(pfs);
    }
    if (ret != 0) {
        return ret;
    }
    ERRCK(corrupted_init(pfs, &cache));
    // Removes the files whose chain of pages is broken.
    for (j = 0; j < pfs->dir_size; j++) {
        ERRCK(__osContRamRead(pfs->queue, pfs->channel, pfs->dir_table + j, (u8 *) &tmp_dir));
        if (tmp_dir.company_code != 0 || tmp_dir.game_code != 0) {
            if (tmp_dir.company_code == 0 || tmp_dir.game_code == 0) {
                cc = -1;
            } else {
                next_page = tmp_dir.start_page;
                cl = cc = 0;
                bank = 255;
                while (CHECK_IPAGE(next_page)) {
                    if (bank != next_page.inode_t.bank) {
                        bank = next_page.inode_t.bank;
                        if (prev_bank != bank) {
                            ret = __osPfsRWInode(pfs, &checked_inode, PFS_READ, bank);
                            prev_bank = bank;
                        }
                        if (ret != 0 && ret != PFS_ERR_INCONSISTENT) {
                            return ret;
                        }
                    }
                    if ((cc = corrupted(pfs, next_page, &cache) - cl) != 0) {
                        break;
                    }
                    cl = 1;
                    next_page = checked_inode.inode_page[next_page.inode_t.page];
                }
            }
            if (cc != 0 || next_page.ipage != 1) {
                bzero(&tmp_dir, sizeof(__OSDir));
                SET_ACTIVEBANK_TO_ZERO;
                ERRCK(__osContRamWrite(pfs->queue, pfs->channel, pfs->dir_table + j, (u8 *) &tmp_dir, FALSE));
                fixed++;
            }
        }
    }
    // Frees the pages that no file uses.
    for (j = 0; j < pfs->dir_size; j++) {
        ERRCK(__osContRamRead(pfs->queue, pfs->channel, pfs->dir_table + j, (u8 *) &tmp_dir));
        if (tmp_dir.company_code != 0 && tmp_dir.game_code != 0 && tmp_dir.start_page.ipage >= (u16) pfs->inode_start_page) {
            file_next_node[j].ipage = tmp_dir.start_page.ipage;
        } else {
            file_next_node[j].ipage = 0;
        }
    }
    for (bank = 0; bank < pfs->banks; bank++) {
        ret = __osPfsRWInode(pfs, &checked_inode, PFS_READ, bank);
        if (ret != 0 && ret != PFS_ERR_INCONSISTENT) {
            return ret;
        }
        offset = (bank > 0) ? 1 : pfs->inode_start_page;
        for (j = 0; j < offset; j++) {
            next_inode.inode_page[j].ipage = checked_inode.inode_page[j].ipage;
        }
        for (; j < 128; j++) {
            next_inode.inode_page[j].ipage = 3;
        }
        for (j = 0; j < pfs->dir_size; j++) {
            while (file_next_node[j].inode_t.bank == bank && file_next_node[j].ipage >= (u16) pfs->inode_start_page) {
                u8 val = file_next_node[j].inode_t.page;

                file_next_node[j] = next_inode.inode_page[val] = checked_inode.inode_page[val];
            }
        }
        ERRCK(__osPfsRWInode(pfs, &next_inode, PFS_WRITE, bank));
    }
    if (fixed) {
        pfs->status |= PFS_CORRUPTED;
    } else {
        pfs->status &= ~PFS_CORRUPTED;
    }
    return 0;
}

s32 corrupted_init(OSPfs *pfs, __OSInodeCache *cache) {
    int i;
    int n;
    int offset;
    u8 bank;
    __OSInode tpage;
    __OSInodeUnit tpage_unit;
    s32 ret;

    for (i = 0; i < 256; i++) {
        cache->map[i] = 0;
    }
    cache->bank = 255;
    for (bank = 0; bank < pfs->banks; bank++) {
        offset = (bank > 0) ? 1 : pfs->inode_start_page;
        ret = __osPfsRWInode(pfs, &tpage, 0, bank);
        if (ret != 0 && ret != 3) {
            return ret;
        }
        for (i = offset; i < 128; i++) {
            tpage_unit = tpage.inode_page[i];
            if (tpage_unit.ipage >= pfs->inode_start_page && tpage_unit.inode_t.bank != bank) {
                n = (tpage_unit.inode_t.page >> 2) + ((tpage_unit.inode_t.bank % 8) << 5);
                cache->map[n] |= 1 << (bank % 8);
            }
        }
    }
    return 0;
}

s32 corrupted(OSPfs *pfs, __OSInodeUnit fpage, __OSInodeCache *cache) {
    int j;
    int n = 0;
    int hash;
    int offset;
    u8 bank;
    s32 ret;

    hash = (fpage.inode_t.page >> 2) + ((fpage.inode_t.bank % 8) << 5);
    for (bank = 0; bank < pfs->banks; bank++) {
        offset = (bank > 0) ? 1 : pfs->inode_start_page;
        if (bank == fpage.inode_t.bank || (cache->map[hash] & (1 << (bank % 8)))) {
            if (bank != cache->bank) {
                ret = __osPfsRWInode(pfs, &cache->inode, 0, bank);
                if (ret != 0 && ret != 3) {
                    return ret;
                }
                cache->bank = bank;
            }
            for (j = offset; n < 2 && j < 128; j++) {
                if (cache->inode.inode_page[j].ipage == fpage.ipage) {
                    n++;
                }
            }
            if (n >= 2) {
                return 2;
            }
        }
    }
    return n;
}

s32 __osPfsGetStatus(OSMesgQueue *queue, int channel) {
    s32 ret = 0;
    OSContStatus data;
    OSMesg dummy;

    __osPfsInodeCacheBank = 250;
    __osPfsRequestOneChannel(channel, 0);
    ret = __osSiRawStartDma(OS_WRITE, &__osPfsPifRam);
    osRecvMesg(queue, &dummy, OS_MESG_BLOCK);
    ret = __osSiRawStartDma(OS_READ, &__osPfsPifRam);
    osRecvMesg(queue, &dummy, OS_MESG_BLOCK);
    __osPfsGetOneChannelData(channel, &data);
    if (((data.status & 1) != 0) && ((data.status & 2) != 0)) {
        return 2;
    } else if ((data.errno != 0) || ((data.status & 1) == 0)) {
        return 1;
    } else if ((data.status & 4) != 0) {
        return 4;
    }
    return ret;
}

// Libultra __osPfsRequestOneChannel.
void __osPfsRequestOneChannel(int channel, u8 cmd) {
    u8 *ptr;
    __OSContRequesFormatShort requestformat;
    int i;

    __osContLastCmd = 0xFE;
    __osPfsPifRam.pifstatus = 1;
    ptr = (u8 *)&__osPfsPifRam;
    requestformat.txsize = 1;
    requestformat.rxsize = 3;
    requestformat.cmd = cmd;
    requestformat.typeh = 0xFF;
    requestformat.typel = 0xFF;
    requestformat.status = 0xFF;
    for (i = 0; i < channel; i++) {
        *ptr++ = 0;
    }
    *(__OSContRequesFormatShort *)ptr = requestformat;
    ptr += sizeof(__OSContRequesFormatShort);
    *ptr = 0xFE;
}

// Libultra __osPfsGetOneChannelData.
void __osPfsGetOneChannelData(int channel, OSContStatus *data) {
    u8 *ptr = (u8 *)&__osPfsPifRam;
    __OSContRequesFormatShort requestformat;
    int i;

    for (i = 0; i < channel; i++) {
        ptr++;
    }
    requestformat = *(__OSContRequesFormatShort *)ptr;
    data->errno = (requestformat.rxsize & 0xC0) >> 4;
    if (data->errno == 0) {
        data->type = (requestformat.typel << 8) | requestformat.typeh;
        data->status = requestformat.status;
    }
}
