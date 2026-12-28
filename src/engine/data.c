#include "engine/data.h"


extern u16 ContDStkTrg[4];
extern u16 ContBtn[4];

extern u16 ContBtnRep[4];
extern u16 HuPadRepeatTimerTbl[4];
extern u16 ContDStkPrev[4];
extern u8 *ContStkY;
extern u16 ContDStk[4];

typedef struct mainfsTableHeader {
    s32 dir;
    s32 offsets[3];
} mainfsTableHeader;
typedef struct mainfsEntryInfo {
    u8 *file_bytes;
    s32 size;
    s32 compression_type;
} mainfsEntryInfo;

// typedef struct unkMallocPermStruct {
//     u16 unk0;
//     u16 unk2;
//     s32 unk4;
//     void* unk8;
//     s16 unkC;
//     s16 unkE;
//     u8* unk10;
//     u8* unk14;
// } unkMallocPermStruct;

// deprecated!!
typedef struct HuFileInfoD {
    s16 compType;
    u32 size;
    u8* block;
    s16 unkC;
    s16 unkE;
    void* bytes;
    void* bytesCopy;
} HuFileInfoD;

typedef enum
{
    ARCHIVE_CACHED = 0x2E,
    ARCHIVE_DIRECT,
} EArchiveType;

void ContDataInit(void) {
    s16 i;

    u16 *ContDStk_ptr;
    u16 *D_800F32A4_ptr;
    u16 *D_800F2CF0_ptr;
    u16 *ContDStkTrg_ptr;
    u16 *D_800F3396_ptr;

    for (i = 0; i < 4; i++) {
        ContDStk_ptr = (ContDStk + i);
        D_800F3396_ptr = (ContDStkPrev + i);
        ContDStkTrg_ptr = (ContDStkTrg + i);
        D_800F2CF0_ptr = (ContBtnRep + i);
        D_800F32A4_ptr = (HuPadRepeatTimerTbl + i);

        *(D_800F32A4_ptr) = 0;
        *(D_800F2CF0_ptr) = 0;
        *(ContDStkTrg_ptr) = 0;
        *(D_800F3396_ptr) = 0;
        *(ContDStk_ptr) = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/engine/data", ContDataUpdate);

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
    DataDirTbl = (s32 *)HuMemDirectMalloc(dir_table_size);
    dmaRead(fs_rom_loc + 4, DataDirTbl, dir_table_size);
    DataFileRomAddr = DataRomAddr;
    DataFileMax = DataDirMax;
    DataFileTbl = DataDirTbl;
}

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
void DataClose(void *file) {
    if (file != NULL) {
        HuMemDirectFree(file);
    }
}

/*
 * HuMemMemoryFree file previously obtained through DataReadTemp.
*/
void DataCloseTemp(void *file) {
    if (file != NULL) {
        HuMemDirectFree(file); //! Should be FreeTemp, but not functionally problematic.
    }
}

void DataDirInit(u32 arg0, u32 arg1) {
    HuArchive* test;
    HuFileInfo sp10; //rom addr point to directory
    s32 tableSize;
    s32 dir;
    
    sp10.bytes = DataRomAddr + DataDirTbl[arg1];
    if (DataFileRomAddr != sp10.bytes) {
        if (DataFileRomAddr != DataRomAddr) {
            HuMemDirectFree(DataFileTbl);
        }
        
        DataFileRomAddr = sp10.bytes;
        test = &gArchive;
        
        dmaRead(sp10.bytes, test, 0x10);
        dir = test->dir;
        
        DataFileMax = dir;
        tableSize = dir * 4;
        DataFileTbl = HuMemDirectMalloc(tableSize);
        dmaRead(sp10.bytes + 4, DataFileTbl, tableSize);
    }
}

// -----------------------------------------------------------------

// STARTING HERE ARE DEPRECATED FUNCTIONS THAT ARE NOT UTILIZED

// -----------------------------------------------------------------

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
    dataInfo->unkC = 1;
    dataInfo->unkE = 0;
    dataInfo->bytes =
        dataInfo->bytesCopy = info.bytes;

    return dataInfo;
}

void FileClose(HuFileInfoD *info) {
    HuMemDirectFree(info->block);
    HuMemDirectFree(info);
}

s32 FileRead(HuFileInfoD *info) {
    if (((info->bytesCopy - info->bytes) + info->unkE) >= info->size) {
        return -1;
    }

    if (info->unkE >= 0x400) {
        info->unkC = 1;
        info->bytesCopy = (void *)(info->unkE + info->bytesCopy);
        info->unkE = 0;
    }

    if (info->unkC != 0) {
        info->unkC = 0;
        dmaRead(info->bytesCopy, info->block, 0x400);
    }

    return info->block[info->unkE++];
}

s32 FileReadBuf(s8 *arg0, s32 arg1, s32 arg2, HuFileInfoD *arg3) {
    s32 temp_v0;
    s8 *var_s1;

    s32 i = 0;
    s32 b = arg1 * arg2;
    var_s1 = arg0;

    while (TRUE) {
        temp_v0 = FileRead(arg3);

        if (temp_v0 == -1) {
            break;
        }

        *var_s1 = temp_v0;
        ++i;

        if (i >= b) {
            break;
        }

        var_s1++;
    }
    return i;
}

void FileSeek(HuFileInfoD *info, s32 arg1, s32 arg2) {
    switch (arg2) {
        case 0:
            arg2 = (u32)(info->bytes + arg1);
            break;
        case 1:
            arg2 = (u32)(info->bytesCopy + info->unkE + arg1);
            break;
        case 2:
            arg2 = (u32)(info->bytes + info->size + arg1);
            break;
        default:
            return;
    }
    arg2 = ((u32)arg2 < (u32)info->bytes) ? (u32)info->bytes : (u32)arg2;
    arg2 = ((u32)arg2 >= (u32)(info->bytes + info->size)) ? (u32)(info->bytes + info->size - 1) : (u32)arg2;

    if (((u32)arg2 < (u32)info->bytesCopy) || ((u32)arg2 >= (u32)(info->bytesCopy + 0x400))) {
        info->unkC = 1;
        info->unkE = arg2 & 1;
        info->bytesCopy = (u8 *)(arg2 - info->unkE);
    } else {
        info->unkE = arg2 - (u32)info->bytesCopy;
    }
}
