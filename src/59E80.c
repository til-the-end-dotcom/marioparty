#include "common.h"
#include "PR/os.h"

#define EEP_ABS_OFFSET_GWCOMMON     0
#define EEP_ABS_OFFSET_GWPLAYER     sizeof(GwCommon)
#define EEP_ABS_OFFSET_GWSYSTEM     EEP_ABS_OFFSET_GWPLAYER + sizeof(GwPlayer)
#define EEP_ABS_OFFSET_GWQUEST      EEP_ABS_OFFSET_GWSYSTEM + sizeof(GwSystem)
#define EEP_ABS_OFFSET_UNK          EEP_ABS_OFFSET_GWQUEST + sizeof(GwQuest)
#define EEP_ABS_EEP_SIZE            0x1F0 //size of total eeprom data

//the hudson header is at the beginning and takes up 8 bytes
typedef struct SaveFile {
/* 0x000 */ GWCOMMON common;
/* 0x094 */ GW_PLAYER player[4];
/* 0x154 */ GW_SYSTEM system;
/* 0x17A */ GWQUEST quest;
/* 0x189 */ char pad[0x67];
} SaveFile; //

//used to allow offsets from structs for the eep file offsets
#define offsetof(st, m) \
    ((u32)&(((st *)0)->m))

extern u8 mbSaveEepromF;
extern s8 slInitF;
s32 HuGetPadInserted(s16 arg0);
s32 InitEeprom(char*);
s32 MBSaveChecksumRead(void);
s32 ReadEeprom(s32, u8*, s32);
void MBSaveInitData(void);
void HuSndMonoSet(s32);

#define HEAP_CONSTANT 0xA5
#define MIN_ALLOC_SIZE 16
#define MIN_HEAP_NODE_SIZE sizeof(struct HeapNode) + MIN_ALLOC_SIZE

typedef struct StrData {
/* 0x00 */ s32 string;
/* 0x04 */ u16 size;
} StrData;

extern u32 D_800ED120[];
extern s16 D_800ED102[];
extern u8 D_800ED119[];

void HuStrDirInfoGet(s32, StrData*);
u16* GWBoardRecordGet(s16);
void sGWMgFlagPosGet(s16 param_1, s16 *param_2, s16 *param_3);
void GWBoardStarNumSet(s16 index, s16 param_2);
void GWBoardRecordFlagSet(s16 index, u16 param_2);
s32 CalcChecksumEeprom(u16 checksumAddrOffset, u16 size);

void GWCommonInit(void) {
    s32 i;
    GWCOMMON* common;

    common = &GwCommon;
    bzero(common, sizeof(GWCOMMON));
    common->unk0 = 0x12;
    common->coinNum = 0;
    common->starNum = 0;
    common->unk_46 = -1;
    common->boardItem = 0;
    SetBoardFeatureFlag(0x10);
    for (i = 0; i < 8; i++) {
        GWBoardStarNumSet(i, 0);
        if (i < 6) {
            GWBoardRecordFlagSet(i, 0x8000);
        }        
    }

    GwSystem.curBoardIndex = 0;
    GwSystem.mgNo = 0; //?
    bzero(&GwQuest, sizeof(GwQuest));
}

void GWMgNoSet(s16 arg0) {
    GwSystem.mgNo = arg0;
}

void sGWMgFlagPosGet(s16 flag, s16* byteIndex, s16* bitIndex) {
    if (flag < 0) {
        flag = GwSystem.mgNo;
    }

    *byteIndex = flag / 8;
    *bitIndex = flag % 8;
}

void GWMgUnlockSet(s16 arg0) {
    s16 sp10;
    s16 sp12;

    sGWMgFlagPosGet(arg0, &sp10, &sp12);
    GwCommon.mgUnlock[sp10] = GwCommon.mgUnlock[sp10] | (1 << sp12);
}

s32 GWMgUnlockCheck(s16 arg0) {
    s16 var0;
    s16 var1;

    sGWMgFlagPosGet(arg0, &var0, &var1);
    return (GwCommon.mgUnlock[var0] & (1 << var1));
}

void sGWMgBuySet(s16 arg0) {
    s16 var0;
    s16 var1;

    sGWMgFlagPosGet(arg0, &var0, &var1);
    GwCommon.mgBuy[var0] = (GwCommon.mgBuy[var0] | (1 << var1));
}

s16 GWMgBuyCheck(s16 arg0) {
    s16 var0;
    s16 var1;

    sGWMgFlagPosGet(arg0, &var0, &var1);
    return GwCommon.mgBuy[var0] & (1 << var1);
}

void GWMgRecordSet(s16 index, u16 value) {
    GwCommon.mgRecord[index] = value;
}

u16 GWMgRecordGet(s16 index) {
    return GwCommon.mgRecord[index];
}

void GWBoardNoSet(u16 value) {
    GwSystem.curBoardIndex = value;
}

u16* GWBoardRecordGet(s16 index) {
    if (index < 0) {
        index = GwSystem.curBoardIndex;
    }
    return &GwCommon.boardRecord[index][0];
}

u16 GWPlayNumGet(s16 index) {
    u16 *ptr;

    ptr = (u16 *)GWBoardRecordGet(index);
    return *ptr & 0x3FF;
}

void GWPlayNumInc(s16 index) {
    u16 *ptr;

    ptr = (u16 *)GWBoardRecordGet(index);
    if (index < 0) {
        index = GwSystem.curBoardIndex;
    }
    if (index < 8) {
        {
            u16 uVar;
            u16 uVarAnd;

            uVarAnd = *ptr & 0xFC00;
            uVar = *ptr & 0x3FF;

            if (++uVar > 999) {
                uVar = 999;
            }
            *ptr = uVar | uVarAnd;
        }
    }
}

u16 GWBoardRecordFlagCheck(s16 index, u16 param_2) {
    u16 *ptr;
    u16 ret;
    u32 andr;

    ptr = (u16 *)GWBoardRecordGet(index);
    ret = *ptr & 0xFC00;
    return ret & (andr = param_2); // ?
}

void GWBoardRecordFlagSet(s16 index, u16 param_2) {
    u16 *ptr;

    ptr = (u16 *)GWBoardRecordGet(index);
    *ptr |= param_2 & 0xFC00;
}

void GWBoardRecordFlagClear(s16 index, u16 param_2) {
    u16 *ptr;

    ptr = (u16 *)GWBoardRecordGet(index);
    *ptr &= ~(param_2 & 0xFC00);
}

u16 GWBoardStarNumGet(s16 index) {
    u16 *ptr;

    ptr = (u16 *)GWBoardRecordGet(index);
    return ptr[1];
}

void GWBoardStarNumAdd(s16 index, s16 param_2) {
    u16 *ptr;

    ptr = (u16 *)GWBoardRecordGet(index);
    if (index < 0) {
        index = GwSystem.curBoardIndex;
    }
    if (index < 8) {
        ptr[1] = param_2 + ptr[1];
        if (ptr[1] > 9999) {
            ptr[1] = 9999;
        }
    }
}

void GWBoardStarNumSet(s16 index, s16 param_2) {
    u16 *ptr;

    ptr = (u16 *)GWBoardRecordGet(index);
    ptr[1] = param_2;
}

s32 _CheckFlag(s32 flag) {
    return GwCommon.flag[flag / 8] & (1 << flag % 8);
}

void SetBoardFeatureFlag(s32 flag) {
    GwCommon.flag[flag / 8] |= (1 << flag % 8);
}

void ClearBoardFeatureFlag(s32 flag) {
    GwCommon.flag[flag / 8] &= ~(1 << flag % 8);
}

void* HuMemHeapInit(void* ptr, u32 size) {
    HeapNode* heap = (HeapNode*)ptr;
    heap->size = size;
    heap->heap_constant = HEAP_CONSTANT;
    heap->used = 0;
    heap->prev = ptr;
    heap->next = ptr;
    return heap;
}

void* HuMemMemoryAlloc(HeapNode* heap, s32 size) {
    HeapNode* cur_heap;
    HeapNode* new_heap_temp;

    size = size + 0x1F;
    size = size & -16;

    cur_heap = heap;
    do {
        if (!cur_heap->used) {
            if (cur_heap->size >= size) {
                if ((u32)(cur_heap->size - size) > MIN_HEAP_NODE_SIZE) {
                    new_heap_temp = ((void *)cur_heap) + size;
                    new_heap_temp->size = cur_heap->size - size;
                    new_heap_temp->heap_constant = HEAP_CONSTANT;
                    new_heap_temp->used = FALSE;

                    cur_heap->next->prev = new_heap_temp;
                    new_heap_temp->next = cur_heap->next;
                    cur_heap->next = new_heap_temp;
                    new_heap_temp->prev = cur_heap;
                    cur_heap->size = size;
                }

                cur_heap->used = TRUE;
                return (void *)cur_heap + sizeof(HeapNode);
            }
        }

        cur_heap = cur_heap->next;
    }
    while (cur_heap != heap);

    return NULL;
}

void HuMemMemoryFree(void *ptr)
{
    HeapNode* given_heap;
    HeapNode* heap_other;

    if (ptr == NULL) {
        return;
    }

    given_heap = (HeapNode*)(ptr - sizeof(HeapNode));

    if (given_heap->heap_constant != HEAP_CONSTANT) {
        return;
    }

    heap_other = given_heap->prev;

    if (((u32)heap_other < (u32)given_heap) && !heap_other->used) {
        given_heap->next->prev = heap_other;
        given_heap->prev->next = given_heap->next;
        given_heap->prev->size += given_heap->size;
        given_heap = given_heap->prev;
    }

    heap_other = given_heap->next;

    if (((u32)given_heap < (u32)heap_other) && !heap_other->used) {
        heap_other->next->prev = given_heap;
        given_heap->size += given_heap->next->size;
        given_heap->next = given_heap->next->next;
    }

    given_heap->used = FALSE;
}

void* Realloc(HeapNode* heap, void* mem, u32 new_size)
{
    void *ret;
    HeapNode *given_heap;
    HeapNode *new_heap;
    s32 temp;

    given_heap = (HeapNode*)(mem - sizeof(HeapNode));
    temp = new_size + 0x1F;
    temp = temp & -16;

    if (given_heap->size >= temp) {
        if ((u32)(given_heap->size - temp) > MIN_HEAP_NODE_SIZE) {
            new_heap = (void *)given_heap + temp;
            new_heap->size = given_heap->size - temp;
            new_heap->heap_constant = HEAP_CONSTANT;
            new_heap->used = FALSE;
            given_heap->next->prev = new_heap;
            new_heap->next = given_heap->next;
            given_heap->next = new_heap;
            new_heap->prev = given_heap;
            given_heap->size = temp;
        }

        return (void *)given_heap + sizeof(HeapNode);
    } else {
        ret = HuMemMemoryAlloc(heap, new_size);
        if (ret != NULL) {
            bcopy(mem, ret, given_heap->size - sizeof(HeapNode));
            HuMemMemoryFree(mem);
        }

        return ret;
    }

    return NULL;
}

u32 GetAllocatedHeapSize(HeapNode* heap) {
    HeapNode* cur_heap;
    u32 total_size;

    cur_heap = heap;
    total_size = 0;
    do
    {
        if (cur_heap->used == TRUE)
        {
            total_size += cur_heap->size;
        }
        cur_heap = cur_heap->next;
    }
    while (cur_heap != heap);

    return total_size;
}

u32 GetUsedMemoryBlockCount(HeapNode* heap) {
    HeapNode* cur_heap;
    u32 count_free;

    cur_heap = heap;
    count_free = 0;
    do
    {
        count_free += (cur_heap->used ^ TRUE) == FALSE ? 1 : 0;
        cur_heap = cur_heap->next;
    }
    while (cur_heap != heap);

    return count_free;
}

s32 HuMemMemoryAllocSizeGet(s32 arg0) {
    return (arg0 + 0x1F) & ~0xF;
}

s32 GWItemUseCheck(s32 arg0) {
    if (arg0 < 0) {
        if (arg0 + 3 == GwCommon.boardItem) {
            return 1;
        } else {
            return 0;
        }
    } else {
        return _CheckFlag(arg0);
    }
}

s32 GWItemHaveCheck(s32 arg0) {
    if (arg0 < 0) {
        return 1;
    } else {
        return _CheckFlag(arg0);
    }
}

INCLUDE_ASM("asm/nonmatchings/59E80", GWMgBuySet);

INCLUDE_ASM("asm/nonmatchings/59E80", TownWinCreate);

INCLUDE_ASM("asm/nonmatchings/59E80", MBSavePadGet);

INCLUDE_ASM("asm/nonmatchings/59E80", TownWinChoiceExec);

INCLUDE_ASM("asm/nonmatchings/59E80", sTownAngleWrap);

INCLUDE_ASM("asm/nonmatchings/59E80", TownAngleDiffGet);

INCLUDE_ASM("asm/nonmatchings/59E80", TownCameraMain);

INCLUDE_ASM("asm/nonmatchings/59E80", TownMotionRead);

INCLUDE_ASM("asm/nonmatchings/59E80", TownMotionWait);

INCLUDE_ASM("asm/nonmatchings/59E80", sTownStatusItemSet);

INCLUDE_ASM("asm/nonmatchings/59E80", sTownStatusOpenMain);

INCLUDE_ASM("asm/nonmatchings/59E80", sTownStatusSprResKill);

INCLUDE_ASM("asm/nonmatchings/59E80", sTownStatusCloseMain);

INCLUDE_ASM("asm/nonmatchings/59E80", sTownStatusMain);

INCLUDE_ASM("asm/nonmatchings/59E80", sSLInitMesMain);

INCLUDE_ASM("asm/nonmatchings/59E80", SLInitMesCreate);

INCLUDE_ASM("asm/nonmatchings/59E80", SLInitMesDispOff);

INCLUDE_ASM("asm/nonmatchings/59E80", GWPlayerPadInit);

INCLUDE_ASM("asm/nonmatchings/59E80", TownInit);

u16 MBSaveChecksumCalc(void) {
    return CalcChecksumEeprom(0, (EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE) - 0x10);
}

INCLUDE_ASM("asm/nonmatchings/59E80", MBSaveChecksumRead);

void MBSaveChecksumWrite(void) {
    u16 sp10;

    sp10 = MBSaveChecksumCalc();
    if (mbSaveEepromF != 0) {
        WriteEeprom(EEP_ABS_EEP_SIZE, &sp10, 2);
    }
}

void MBSaveInitData(void) {
    GWCommonInit();
    GameWorkInit();
    GwCommon.coinNum = 0x12C;
    MBSaveCommonWrite();
    MBSaveBoardWrite();
    if (mbSaveEepromF != 0) {
        WriteEeprom(EEP_ABS_OFFSET_GWQUEST, &GwQuest, sizeof(GwQuest));
    }
    MBSaveChecksumWrite();
}

s32 MBSaveInitCheck(void) {
    char sp10[4]; //unk type and size
    s32 i;
    u16 temp_s1;
    s32 var_s1;

    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) == 1) {
            break;
        }
    }
    if (i == 4) {
        slInitF = 1;
    }
    
    var_s1 = InitEeprom(sp10);
    
    if (var_s1 != 0) {
        mbSaveEepromF = 0;
    } else {
        mbSaveEepromF = 1;
    }
    if (mbSaveEepromF != 0) {
        var_s1 = ReadEeprom(offsetof(SaveFile, common), (void*)&GwCommon.unk0, sizeof(GwCommon));
        var_s1 = var_s1 | ReadEeprom(EEP_ABS_OFFSET_GWPLAYER, (void*)GwPlayer, sizeof(GwPlayer));
        var_s1 = var_s1 | ReadEeprom(EEP_ABS_OFFSET_GWSYSTEM, (void*)&GwSystem, sizeof(GwSystem));
        var_s1 = var_s1 | ReadEeprom(EEP_ABS_OFFSET_GWQUEST, (void*)&GwQuest, sizeof(GwQuest));
    }
    
    GwSystem.mgNo = 0;
    
    if (var_s1 == 0) {
        temp_s1 = MBSaveChecksumRead();
        if ((temp_s1) != (MBSaveChecksumCalc())) {
            var_s1 = 1;
        }
    }
    if (((GwCommon.unk0 != 0x12) | (var_s1 != 0)) != 0) {
        MBSaveInitData();
    }
    
    if (_CheckFlag(16) != 0) {
        HuSndMonoSet(0);
    } else {
        HuSndMonoSet(1);
    }
    return (GwCommon.unk0 == 0x12) & (var_s1 != 0);
}

void MBSaveGwCommonWrite(void) {
    if (mbSaveEepromF != 0) {
        WriteEeprom(0, &GwCommon, 0x50); //TODO: only 0x50?
    }
    MBSaveChecksumWrite();
}
INCLUDE_ASM("asm/nonmatchings/59E80", MBSaveCommonWrite);

INCLUDE_ASM("asm/nonmatchings/59E80", SLSaveIsland);

INCLUDE_ASM("asm/nonmatchings/59E80", SLReadIsland);

INCLUDE_ASM("asm/nonmatchings/59E80", SLLoadIsland);

void MBSaveBoardWrite(void) {
    if (mbSaveEepromF != 0) {
        WriteEeprom(0, &GwCommon, sizeof(GwCommon));
        WriteEeprom(0x94, &GwPlayer, sizeof(GwPlayer));
        WriteEeprom(0x154, &GwSystem, sizeof(GwSystem));
    }
    MBSaveChecksumWrite();
}

INCLUDE_ASM("asm/nonmatchings/59E80", MBSaveBoardRead);

INCLUDE_ASM("asm/nonmatchings/59E80", MBSaveWinPadSet);

INCLUDE_ASM("asm/nonmatchings/59E80", sTownMusVolMain);

INCLUDE_ASM("asm/nonmatchings/59E80", TownMusVolInit);

INCLUDE_ASM("asm/nonmatchings/59E80", TownMusVolFade);

INCLUDE_ASM("asm/nonmatchings/59E80", HuStrInit);

INCLUDE_ASM("asm/nonmatchings/59E80", HuStrDirInfoGet);

void* HuStrRead(s32 stringIndex) {
    StrData sp10;
    void* temp_v0;

    HuStrDirInfoGet(stringIndex, &sp10); //string index to pointer
    temp_v0 = HuMemDirectMalloc(sp10.size);
    
    if (temp_v0 != NULL) {
        dmaRead((void*)sp10.string, temp_v0, sp10.size);
    }
    
    return temp_v0;
}

void HuStrFree(void* arg0) {
    if (arg0 != NULL) {
        HuMemDirectFree(arg0);
    }
}

INCLUDE_RODATA("asm/nonmatchings/59E80", D_800CB4C4);
