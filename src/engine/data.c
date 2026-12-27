// Buttons with the stick as directions, and reading of files from the data archive.
// Mario Party 2: data.c.

#include "engine/data.h"


extern u16 ContBtn[4];

extern u16 ContBtnRep[4];
extern s16 HuPadRepeatTimerTbl[];
extern u16 ContDStkPrev[4];
extern s8 ContStkY[];
extern u16 ContDStk[4];

// deprecated!!
typedef struct HuFileInfoD {
    s16 compType;
    u32 size;
    u8* block;
    s16 reloadF;
    s16 pos;
    void* bytes;
    void* bytesCopy;
} HuFileInfoD;

typedef enum
{
    ARCHIVE_CACHED = 0x2E,
    ARCHIVE_DIRECT,
} EArchiveType;

#define STICK_MIN 30 // the stick counts as pressed from here

#define REPEAT_DELAY 15 // frames until a held button repeats

#define REPEAT_INTERVAL 5

void ContDataUpdate(void);

s32 LeoDriveExistBool = 0;

// Clears the button state of every controller.
void ContDataInit(void) {
    s16 i;

    u16 *stk;
    u16 *timer;
    u16 *rep;
    u16 *trg;
    u16 *prev;

    for (i = 0; i < 4; i++) {
        stk = ContDStk + i;
        prev = ContDStkPrev + i;
        trg = ContDStkTrg + i;
        rep = ContBtnRep + i;
        timer = HuPadRepeatTimerTbl + i;

        *(timer) = 0;
        *(rep) = 0;
        *(trg) = 0;
        *(prev) = 0;
        *(stk) = 0;
    }
}

// Reads each controller, treats the stick as d-pad presses, and works out new presses and the auto-repeat presses.
void ContDataUpdate(void) {
    s16 i;
    s32 signX;
    s32 signY;
    u16 buttons;
    s8 stickX;
    s8 stickY;

    for (i = 0; i < MAXCONTROLLERS; ++i) {
        ContDStkPrev[i] = ContDStk[i];
        buttons = ContBtn[i];
        stickX = ContStkX[i];
        signX = (stickX >> 7) | 1;

        if (((stickX * signX) - STICK_MIN) > 0) {
            if (signX > 0) {
                buttons = (buttons & ~L_JPAD) | R_JPAD;
            } else {
                buttons = (buttons & ~R_JPAD) | L_JPAD;
            }
        }

        stickY = ContStkY[i];
        signY = (stickY >> 7) | 1;

        if (((stickY * signY) - STICK_MIN) > 0) {
            if (signY > 0) {
                buttons = (buttons & ~D_JPAD) | U_JPAD;
            } else {
                buttons = (buttons & ~U_JPAD) | D_JPAD;
            }
        }

        ContDStk[i] = buttons;
        ContDStkTrg[i] = buttons & (buttons ^ ContDStkPrev[i]);

        if ((buttons & 0xFFFF) != ContDStkPrev[i]) {
            HuPadRepeatTimerTbl[i] = REPEAT_DELAY;
            ContBtnRep[i] = ContDStkTrg[i];
        } else {
            if (HuPadRepeatTimerTbl[i] > 0) {
                HuPadRepeatTimerTbl[i] = HuPadRepeatTimerTbl[i] - 1;
                ContBtnRep[i] = ContDStkTrg[i];
            } else {
                HuPadRepeatTimerTbl[i] = REPEAT_INTERVAL;
                ContBtnRep[i] = buttons;
            }
        }
    }
}

extern void *DataRomAddr; // FS ROM location
extern u32 DataDirMax; // Directory count
extern s32 *DataDirTbl; // Directory offset table pointer.

extern void *DataFileRomAddr; // FS ROM location (copy)
extern u32 DataFileMax; // Directory count (copy)
extern s32 *DataFileTbl; // Directory offset table pointer (copy)

extern HuArchive gArchive;

extern void *DataDecode(s32, s32);
extern void *DataDecodeTemp(s32, s32);
extern void DataDirInit(u32, u32);
extern void DataInfoRead(s32 type, s32 index, HuFileInfo* info);

// Initialize file system from ROM.
void DataInit(void* fs_rom_loc) {
    s32 dir_table_size;
    HuArchive* archiveHeader;

    DataRomAddr = fs_rom_loc;
    archiveHeader = &gArchive;
    dmaRead(fs_rom_loc, archiveHeader, 16); // ExecRomCopy
    DataDirMax = archiveHeader->dir;
    dir_table_size = archiveHeader->dir * 4;
    DataDirTbl = HuMemDirectMalloc(dir_table_size);
    dmaRead(fs_rom_loc + 4, DataDirTbl, dir_table_size);
    DataFileRomAddr = DataRomAddr;
    DataFileMax = DataDirMax;
    DataFileTbl = DataDirTbl;
}

// Read a file's header: ROM address of the data, decoded size and compression type.
void DataInfoRead(s32 type, s32 index, HuFileInfo* info) {
    HuArchive* archiveHeader;

    archiveHeader = &gArchive;

    switch (type) {
        case 0x2F:
            info->bytes = (u8 *)DataRomAddr + DataDirTbl[index];
            break;
        case 0x2E:
            info->bytes = (u8 *)DataFileRomAddr + DataFileTbl[index];
            break;
    }

    dmaRead(info->bytes, archiveHeader, 16); // ExecRomCopy
    info->bytes += 8;
    info->size = archiveHeader->dir;
    info->compType = archiveHeader->offsets[0];
}

/*
 * Reads a file from the main filesystem and decodes it.
 * File is in the permanent heap.
*/
// Loads and unpacks a file into the permanent heap. Upper 16 bits: directory, lower 16 bits: file. NULL if there is no such file.
void* DataRead(s32 dirAndFile) {
    u32 dir;
    u32 file;

    dir = dirAndFile >> 16;
    file = dirAndFile & 0xFFFF;

    if (dir < DataDirMax) {
        DataDirInit(0x2F, dir);

        if (file < DataFileMax) {
            return DataDecode(0x2E, file);
        }
    }

    return NULL;
}

/*
 * Reads a file from the main filesystem and decodes it.
 * Files is in the temporary heap.
*/
// As DataRead, but in the temporary heap.
void* DataReadTemp(s32 dirAndFile) {
    u32 dir;
    u32 file;

    dir = dirAndFile >> 16;
    file = dirAndFile & 0xFFFF;

    if (dir < DataDirMax) {
        DataDirInit(0x2F, dir);

        if (file < DataFileMax) {
            return DataDecodeTemp(0x2E, file);
        }
    }

    return NULL;
}

/*
 * Read file, allocate space in perm heap, decode it.
*/
// Loads and unpacks a file of the open directory into the permanent heap.
void *DataDecode(s32 type, s32 index) {
    HuFileInfo info;
    void* ret;

    DataInfoRead(type, index, &info);
    ret = HuMemDirectMalloc((info.size + 1) & -2);
    if (ret != NULL) {
        DecodeFile(info.bytes, ret, info.size, info.compType);
    }
    return ret;
}

/*
 * Read file, allocate space in temp heap, decode it.
*/
// Loads and unpacks a file of the open directory into the temporary heap.
void* DataDecodeTemp(s32 type, s32 index) {
    HuFileInfo info;
    void* ret;

    DataInfoRead(type, index, &info);
    ret = MallocTemp((info.size + 1) & -2);
    if (ret != NULL) {
        DecodeFile(info.bytes, ret, info.size, info.compType);
    }
    return ret;
}

/*
 * HuMemMemoryFree file previously obtained through DataRead.
 * 80014730
*/
// Free a file read with DataRead.
void DataClose(void *file) {
    if (file != NULL) {
        HuMemDirectFree(file);
    }
}

/*
 * HuMemMemoryFree file previously obtained through DataReadTemp.
*/
// Free a file read with DataReadTemp.
void DataCloseTemp(void *file) {
    if (file != NULL) {
        HuMemDirectFree(file); //! Should be FreeTemp, but not functionally problematic.
    }
}

// Cache the file table of a directory, unless it is cached already.
void DataDirInit(u32 type, u32 arg1) {
    HuArchive* test;
    HuFileInfo info; //rom addr point to directory
    s32 tableSize;
    s32 dir;
    
    info.bytes = DataRomAddr + DataDirTbl[arg1];
    if (DataFileRomAddr != info.bytes) {
        if (DataFileRomAddr != DataRomAddr) {
            HuMemDirectFree(DataFileTbl);
        }
        
        DataFileRomAddr = info.bytes;
        test = &gArchive;
        
        dmaRead(info.bytes, test, 0x10);
        dir = test->dir;
        
        DataFileMax = dir;
        tableSize = dir * 4;
        DataFileTbl = HuMemDirectMalloc(tableSize);
        dmaRead(info.bytes + 4, DataFileTbl, tableSize);
    }
}

// -----------------------------------------------------------------

// STARTING HERE ARE DEPRECATED FUNCTIONS THAT ARE NOT UTILIZED

// -----------------------------------------------------------------

// Opens a file for reading byte by byte.
HuFileInfoD *FileCreate(EArchiveType type, s32 index) {
    HuFileInfo info;
    HuFileInfoD *dataInfo; // ! - deprecated

    dataInfo = HuMemDirectMalloc(sizeof(HuFileInfoD));
    if (dataInfo == NULL)
        return NULL;

    DataInfoRead(type, index, &info);

    dataInfo->size = info.size;
    dataInfo->compType = info.compType;
    dataInfo->block = HuMemDirectMalloc(0x400);
    dataInfo->reloadF = 1;
    dataInfo->pos = 0;
    dataInfo->bytes =
        dataInfo->bytesCopy = info.bytes;

    return dataInfo;
}

// Closes a file opened with FileCreate.
void FileClose(HuFileInfoD *info) {
    HuMemDirectFree(info->block);
    HuMemDirectFree(info);
}

// The next byte of an open file, or -1 at its end.
s32 FileRead(HuFileInfoD *info) {
    if (((info->bytesCopy - info->bytes) + info->pos) >= info->size) {
        return -1;
    }

    if (info->pos >= 0x400) {
        info->reloadF = 1;
        info->bytesCopy = (void *)(info->pos + info->bytesCopy);
        info->pos = 0;
    }

    if (info->reloadF != 0) {
        info->reloadF = 0;
        dmaRead(info->bytesCopy, info->block, 0x400);
    }

    return info->block[info->pos++];
}

// Reads count items of size bytes from an open file.
s32 FileReadBuf(s8 *dst, s32 size, s32 count, HuFileInfoD *info) {
    s32 byte;
    s8 *p;

    s32 i = 0;
    s32 b = size * count;
    p = dst;

    while (TRUE) {
        byte = FileRead(info);

        if (byte == -1) {
            break;
        }

        *p = byte;
        ++i;

        if (i >= b) {
            break;
        }

        p++;
    }
    return i;
}

// Moves the read position. whence: 0 from the start, 1 from here, 2 from the end.
void FileSeek(HuFileInfoD *info, s32 offset, s32 whence) {
    switch (whence) {
        case 0:
            whence = (u32)(info->bytes + offset);
            break;
        case 1:
            whence = (u32)(info->bytesCopy + info->pos + offset);
            break;
        case 2:
            whence = (u32)(info->bytes + info->size + offset);
            break;
        default:
            return;
    }
    whence = (whence < (u32)info->bytes) ? (u32)info->bytes : whence;
    whence = ((u32)whence >= (u32)(info->bytes + info->size)) ? (u32)(info->bytes + info->size - 1) : (u32)whence;

    if (((u32)whence < (u32)info->bytesCopy) || ((u32)whence >= (u32)(info->bytesCopy + 0x400))) {
        info->reloadF = 1;
        info->pos = whence & 1;
        info->bytesCopy = (u8 *)(whence - info->pos);
    } else {
        info->pos = whence - (u32)info->bytesCopy;
    }
}
