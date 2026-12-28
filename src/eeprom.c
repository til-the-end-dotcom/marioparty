// Reads and writes the memory chip with the saved game. The functions with an underscore run on the SI thread.
// Mario Party 2: the Eeprom functions.

#include "common.h"

#define SAVE_FILE_SIZE 0x1F8

typedef struct EepRequest {
/* 0x00 */ u16 dest;
/* 0x04 */ u8* src;
/* 0x08 */ u16 size;
} EepRequest;

s32 _DestroyEeprom(void);
s32 _WriteEeprom(EepRequest* arg0);
s32 _InitEeprom(s8** arg0);

extern u8 HuEepromBuf[];

u8 eepromIdStr[] = { 72, 85, 68, 83, 79, 78 };

// Read the whole chip. If it does not start with HUDSON it is cleared and isNew becomes 1.
s32 _InitEeprom(s8** isNewP) {
    s32 eepromProbeResult;
    s32 isNew;
    s16 i;

    isNew = 0;
    eepromProbeResult = osEepromProbe(&siEventMesgQ);

    if (!(eepromProbeResult)) {
        return EEPROM_TYPE_4K;
    }

    if (osEepromLongRead(&siEventMesgQ, 0, HuEepromBuf, (EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE)) != 0) {
        return EEPROM_TYPE_16K;
    }

    i = 0;
    if (eepromIdStr[i] != 0) {
        while (1) {
            if (HuEepromBuf[i] != eepromIdStr[i]) {
                isNew = 1;
                //Write "HUDSON\0\0" header
                for (i = 0; i < 8; i++) {
                    HuEepromBuf[i] = eepromIdStr[i];
                }

                for (i = 8; i < EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE; i++) {
                    HuEepromBuf[i] = 0;
                }

                //read all of save data except hudson header
                if (osEepromLongWrite(&siEventMesgQ, 1, &HuEepromBuf[8], SAVE_FILE_SIZE) != 0) {
                    return EEPROM_TYPE_16K;
                }
                //read husdon header
                if (osEepromLongWrite(&siEventMesgQ, 0, &HuEepromBuf[0], EEPROM_BLOCK_SIZE) == 0) {
                    **isNewP = isNew;
                    return 0;
                }
                return EEPROM_TYPE_16K;
            }
            i++;
            if (eepromIdStr[i] == 0) {
                break;
            }
        }
    }
    **isNewP = isNew;
    return 0;
}

s32 RequestSIFunction(HuSiMessage * siMessg, HuSiFunc func, void * arg, s32 type);

// Read the chip at the start. Returns 0 when it worked.
s32 InitEeprom(s8* isNew) {
    HuSiMessage mesg;
    s8* arg = isNew;

    return RequestSIFunction(&mesg, (void*)_InitEeprom, &arg, SI_WAIT_BLOCK);
}

// Write bytes in blocks of 8.
s32 _WriteEeprom(EepRequest* request) {
    u8 eepromBlockCount;
    s16 i;
    s32 startOffset;

    if (request->dest >= 8) {
        for (i = 0; i < request->size; i++) {
            if (request->dest + i >= (EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE)) {
                break;
            }
            HuEepromBuf[request->dest + i] = request->src[i];
        }
        
        eepromBlockCount = (request->dest / EEPROM_BLOCK_SIZE);
        startOffset = ((u8)request->size + ((u8)request->dest & 7) + 7) & 0xF8;
        return (osEepromLongWrite(&siEventMesgQ, eepromBlockCount, &HuEepromBuf[eepromBlockCount * EEPROM_BLOCK_SIZE], startOffset) != 0) * 2;
    }
    return 2;
}

// Mario Party 2: WriteEepromData
void WriteEeprom(s32 ofs, void* src, s16 size) {
    #define HUDSON_HEADER_SIZE 8
    HuSiMessage mesg;
    EepRequest request;

    request.dest = ofs + HUDSON_HEADER_SIZE;
    request.src = src;
    request.size = size;

    RequestSIFunction(&mesg, (void*)_WriteEeprom, &request, SI_WAIT_BLOCK);
    #undef HUDSON_HEADER_SIZE
}

// Read the chip and copy a part of it.
s32 _ReadEeprom(EepRequest* request) {
    if (osEepromLongRead(&siEventMesgQ, 0, HuEepromBuf, (EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE)) != 0) {
        return 2;
    }
    bcopy(&HuEepromBuf[request->dest], request->src, request->size);
    return 0;
}

// Mario Party 2: ReadEepromData
void ReadEeprom(s32 eepromAbsAddr, u8* src, s16 size) {
    #define HUDSON_HEADER_SIZE 8
    HuSiMessage mesg;
    EepRequest request;

    request.dest = eepromAbsAddr + HUDSON_HEADER_SIZE; //skips over HUDSON header
    request.src = src;
    request.size = size;

    RequestSIFunction(&mesg, (void*)_ReadEeprom, (void*)&request, SI_WAIT_BLOCK);
    #undef HUDSON_HEADER_SIZE
}

// Spoil the first word on the chip, so that it is cleared at the next start.
s32 _DestroyEeprom(void) {
    return (osEepromWrite(&siEventMesgQ, 0, &eepromIdStr[1]) != 0) * 2;
}

// Delete all saved games.
s32 DestroyEeprom(EepRequest* unused) {
    HuSiMessage mesg;

    return RequestSIFunction(&mesg, (void*)_DestroyEeprom, 0, SI_WAIT_BLOCK);
}

// Mario Party 2: GetSaveFileChecksum
s32 CalcChecksumEeprom(u16 checksumAddrOffset, u16 size) {
    u16 offset;
    u16 checksumTotal;

    checksumTotal = 0;
    checksumAddrOffset += EEPROM_BLOCK_SIZE;

    while (size--) {
        offset = checksumAddrOffset;
        checksumAddrOffset++;
        checksumTotal += HuEepromBuf[offset];
        if ((checksumAddrOffset) >= (EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE)) {
            break;
        }
    }
    return checksumTotal;
}
