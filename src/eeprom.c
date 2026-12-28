#include "common.h"

#define SAVE_FILE_SIZE 0x1F8

typedef struct unkfunc_8001AFD8 {
    s16 unk0;
    struct unkfunc_8001AFD8* unk4; //is this correct?
    s16 unk8;
} unkfunc_8001AFD8;

// typedef struct unkfunc_8007EE0C {
//     void* GetEepTypeFunc; //func pointer
//     unkfunc_8001AFD8* unk4; //is this correct?
//     s32 unk8;
//     OSMesgQueue* mesgQueue;
// } unkfunc_8007EE0C;

typedef struct UnkEep {
/* 0x00 */ u16 dest;
/* 0x04 */ u8* src;
/* 0x08 */ u16 size;
} UnkEep;

s32 _DestroyEeprom(void);
s32 _WriteEeprom(UnkEep* arg0);
s32 _InitEeprom(s8** arg0);

extern u8 HuEepromBuf[];
extern OSMesgQueue siEventMesgQ;
extern u8 eepromIdStr[];

s32 _InitEeprom(s8** arg0) {
    s32 eepromProbeResult;
    s32 var_s1;
    s16 i;

    var_s1 = 0;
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
                var_s1 = 1;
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
                    **arg0 = var_s1;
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
    **arg0 = var_s1;
    return 0;
}

s32 InitEeprom(unkfunc_8001AFD8* arg0) {
    HuSiMessage sp10;
    unkfunc_8001AFD8* sp20 = arg0; //?

    return RequestSIFunction(&sp10, (void*)_InitEeprom, &sp20, 1);
}

s32 _WriteEeprom(UnkEep* arg0) {
    u8 eepromBlockCount;
    s16 i;
    s32 alignmentOffset;
    s32 startOffset;

    if (arg0->dest >= 8) {
        for (i = 0; i < arg0->size; i++) {
            if (arg0->dest + i >= (EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE)) {
                break;
            }
            HuEepromBuf[arg0->dest + i] = arg0->src[i];
        }
        
        eepromBlockCount = (arg0->dest / EEPROM_BLOCK_SIZE);
        startOffset = ((u8)arg0->size + ((u8)arg0->dest & 7) + 7) & 0xF8;
        return (osEepromLongWrite(&siEventMesgQ, eepromBlockCount, &HuEepromBuf[eepromBlockCount * EEPROM_BLOCK_SIZE], startOffset) != 0) * 2;
    }
    return 2;
}

void WriteEeprom(s32 arg0, void* arg1, s16 arg2) {
    #define HUDSON_HEADER_SIZE 8
    HuSiMessage sp10;
    UnkEep sp20;

    sp20.dest = arg0 + 8;
    sp20.src = arg1;
    sp20.size = arg2;

    RequestSIFunction(&sp10, (void*)_WriteEeprom, &sp20, 1);
    #undef HUDSON_HEADER_SIZE
}

s32 _ReadEeprom(UnkEep* arg0) {
    if (osEepromLongRead(&siEventMesgQ, 0, HuEepromBuf, (EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE)) != 0) {
        return 2;
    }
    bcopy(&HuEepromBuf[arg0->dest], arg0->src, arg0->size);
    return 0;
}

void ReadEeprom(s32 eepromAbsAddr, u8* src, s16 size) {
    #define HUDSON_HEADER_SIZE 8
    HuSiMessage sp10;
    UnkEep sp20;

    sp20.dest = eepromAbsAddr + HUDSON_HEADER_SIZE; //skips over HUDSON header
    sp20.src = src;
    sp20.size = size;

    RequestSIFunction(&sp10, (void*)_ReadEeprom, (void*)&sp20, 1);
    #undef HUDSON_HEADER_SIZE
}

s32 _DestroyEeprom(void) {
    return (osEepromWrite(&siEventMesgQ, 0, &eepromIdStr[1]) != 0) * 2;
}

s32 DestroyEeprom(UnkEep* arg0) {
    HuSiMessage sp10;

    return RequestSIFunction(&sp10, (void*)_DestroyEeprom, 0, 1);
}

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
