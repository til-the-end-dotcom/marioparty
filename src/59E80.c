// The saved game with coins, stars, items and records, the camera and the status page of the Mushroom Village, and the strings.
// Mario Party 2: the GW, SL, MBSave and HuStr functions.

#include "common.h"
#include "PR/os.h"
#include "game/sysflag.h"
#include "59E80.h"

extern u8 mbMgCallHouse1PTbl[];
extern u8 mbMgCallHouse2vs2Tbl[];
extern u8 mbMgCallHouse1vs3Tbl[];
extern u8 mbMgCallHouse4PTbl[];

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
s32 HuGetPadInserted(s16 arg0);
s32 InitEeprom(s8*);
s32 ReadEeprom(s32 eepromAbsAddr, u8*, s16 size);
void MBSaveInitData(void);
void HuSndMonoSet(s32);

#define HEAP_CONSTANT 0xA5
#define MIN_ALLOC_SIZE 16
#define MIN_HEAP_NODE_SIZE sizeof(struct HeapNode) + MIN_ALLOC_SIZE

typedef struct StrData {
/* 0x00 */ s32 string;
/* 0x04 */ u16 size;
} StrData;


u16* GWBoardRecordGet(s16);
void sGWMgFlagPosGet(s16 param_1, s16 *param_2, s16 *param_3);
void GWBoardStarNumSet(s16 boardNo, s16 num);
void GWBoardRecordFlagSet(s16 index, u16 param_2);
s32 CalcChecksumEeprom(u16 checksumAddrOffset, u16 size);

s32 MBSavePadGet(void);
extern s16 ContBtnRep[];

s16 MBSaveWinPadSet(s16 win);

#define SAVE_OFS_COMMON 0

void SLLoadIsland(void);
void island_PlayerPosLoad(void);

#define SAVE_OFS_CHECKSUM (EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE - 0x10)

typedef struct StringDirInfo {
    /* 0x00 */ u8 *romAddr;
    /* 0x04 */ u16 size;
} StringDirInfo;

extern u8 *messDataRomAddr;
extern u32 *messDirTable;

extern u32 messDirNum;

extern s16 slInitMesSprGrp;
extern s16 slInitMesWin;
extern s16 slInitMesSprRes;
extern s8 omSysPauseEnableFlag;
extern f32 townMusVol;
extern f32 townMusVolStep;
extern u16 townMusVolTime;

TextWindow *HuWinPtrGet(s16);
s16 HuWinSprAdd(s16, s32, s16, s16, s16);

u8 houseMgPlayType = 0;
s8 houseMgReturnF = 0;
u8 houseMgResult = 0;
u8 houseMgTeamNo = 0;
u8 houseMgComLevel[4] = { 1, 1, 1, 1 };
u8 houseMgListTbl[7] = { 0, 0, 0, 0, 0, 0, 0 };
s8 slInitF = 0;

Unk_800C5730 gwMgBuyTbl[4] = {
    { mbMgCallHouse1PTbl, 10 },
    { mbMgCallHouse2vs2Tbl, 5 },
    { mbMgCallHouse1vs3Tbl, 10 },
    { mbMgCallHouse4PTbl, 25 }
};

Unk_800C5750 townStatusItemTbl[] = {
    { 25, 133, 7 },
    { 27, 135, 9 },
    { 30, 138, 12 },
    { 32, 140, 14 },
    { -1, 149, -3 },
    { 36, 144, -2 },
    { 34, 142, -4 },
    { 39, 147, -4 },
    { 26, 134, 8 },
    { 28, 136, 10 },
    { 29, 137, 11 },
    { 33, 141, 15 },
    { 31, 139, -4 },
    { 37, 145, -1 },
    { 35, 143, -4 },
    { 40, 148, -4 }
};

s32 slInitMesFadeInF = 1;
s32 slInitMesAlpha = 50;

// Start with an empty saved game: no coins, no stars, six boards open.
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
    SetBoardFeatureFlag(FLAG_STEREO);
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

// Set the current minigame number.
void GWMgNoSet(s16 mgNo) {
    GwSystem.mgNo = mgNo;
}

// Find the byte and the bit of a minigame (negative: the current one).
void sGWMgFlagPosGet(s16 mgNo, s16* byteIndex, s16* bitIndex) {
    if (mgNo < 0) {
        mgNo = GwSystem.mgNo;
    }

    *byteIndex = mgNo / 8;
    *bitIndex = mgNo % 8;
}

// Remember that this minigame was played.
void GWMgUnlockSet(s16 mgNo) {
    s16 byteNo;
    s16 bitNo;

    sGWMgFlagPosGet(mgNo, &byteNo, &bitNo);
    GwCommon.mgUnlock[byteNo] = GwCommon.mgUnlock[byteNo] | (1 << bitNo);
}

// Not 0 if this minigame was played before.
s32 GWMgUnlockCheck(s16 mgNo) {
    s16 byteNo;
    s16 bitNo;

    sGWMgFlagPosGet(mgNo, &byteNo, &bitNo);
    return (GwCommon.mgUnlock[byteNo] & (1 << bitNo));
}

// Remember that this minigame was bought.
void sGWMgBuySet(s16 mgNo) {
    s16 byteNo;
    s16 bitNo;

    sGWMgFlagPosGet(mgNo, &byteNo, &bitNo);
    GwCommon.mgBuy[byteNo] = GwCommon.mgBuy[byteNo] | (1 << bitNo);
}

// Not 0 if a minigame was bought.
s16 GWMgBuyCheck(s16 mgNo) {
    s16 byteNo;
    s16 bitNo;

    sGWMgFlagPosGet(mgNo, &byteNo, &bitNo);
    return GwCommon.mgBuy[byteNo] & (1 << bitNo);
}

// Store a minigame record, unless the minigame is only practiced.
void GWMgRecordSet(s16 index, u16 value) {
    GwCommon.mgRecord[index] = value;
}

// A minigame record.
u16 GWMgRecordGet(s16 index) {
    return GwCommon.mgRecord[index];
}

// Unused in the game: set the current board.
void GWBoardNoSet(u16 boardNo) {
    GwSystem.curBoardIndex = boardNo;
}

// The record of a board (negative: the current one).
u16* GWBoardRecordGet(s16 index) {
    if (index < 0) {
        index = GwSystem.curBoardIndex;
    }
    return &GwCommon.boardRecord[index][0];
}

void TownMusVolFade(s8 vol, u16 time);
void sTownStatusMain(omObjData *obj);

// How often a board was played.
u16 GWPlayNumGet(s16 boardNo) {
    u16 *record;

    record = GWBoardRecordGet(boardNo);
    return *record & 0x3FF;
}

// Counts a play of a board, up to 999.
void GWPlayNumInc(s16 index) {
    u16 *ptr;

    ptr = GWBoardRecordGet(index);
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

// Tests flag bits in the record of a board.
s32 GWBoardRecordFlagCheck(s16 index, u16 param_2) {
    u16 *ptr;
    u16 ret;
    u32 andr;

    ptr = GWBoardRecordGet(index);
    ret = *ptr & 0xFC00;
    return ret & (andr = param_2); // ?
}

// Sets flag bits in the record of a board.
void GWBoardRecordFlagSet(s16 index, u16 param_2) {
    u16 *ptr;

    ptr = GWBoardRecordGet(index);
    *ptr |= param_2 & 0xFC00;
}

// Clears flag bits in the record of a board.
void GWBoardRecordFlagClear(s16 index, u16 param_2) {
    u16 *ptr;

    ptr = GWBoardRecordGet(index);
    *ptr &= ~(param_2 & 0xFC00);
}

// How many stars were won on a board.
u16 GWBoardStarNumGet(s16 boardNo) {
    u16 *record;

    record = GWBoardRecordGet(boardNo);
    return record[1];
}

// Add to the stars that were won on a board, up to 9999.
void GWBoardStarNumAdd(s16 boardNo, s16 num) {
    u16 *record;

    record = GWBoardRecordGet(boardNo);
    if (boardNo < 0) {
        boardNo = GwSystem.curBoardIndex;
    }
    if (boardNo < 8) {
        record[1] = num + record[1];
        if (record[1] > 9999) {
            record[1] = 9999;
        }
    }
}

// Set the stars that were won on a board.
void GWBoardStarNumSet(s16 boardNo, s16 num) {
    u16 *record;

    record = GWBoardRecordGet(boardNo);
    record[1] = num;
}

// Test a flag kept in the common work.
s32 _CheckFlag(s32 flag) {
    return GwCommon.flag[flag / 8] & (1 << flag % 8);
}

// Set a common flag.
// Mario Party 2: _SetFlag
void SetBoardFeatureFlag(s32 flag) {
    GwCommon.flag[flag / 8] |= (1 << flag % 8);
}

// Clear a common flag.
// Mario Party 2: _ClearFlag
void ClearBoardFeatureFlag(s32 flag) {
    GwCommon.flag[flag / 8] &= ~(1 << flag % 8);
}

// Make a heap of one free block.
void* HuMemHeapInit(void* ptr, u32 size) {
    HeapNode* heap = (HeapNode*)ptr;
    heap->size = size;
    heap->heap_constant = HEAP_CONSTANT;
    heap->used = 0;
    heap->prev = ptr;
    heap->next = ptr;
    return heap;
}

// Take memory from a heap: the first free block that is large enough.
void* HuMemMemoryAlloc(HeapNode* heap, s32 size) {
    HeapNode* cur_heap;
    HeapNode* new_heap_temp;

    size = size + 0x1F;
    size = size & -16;

    cur_heap = heap;
    do {
        if (!cur_heap->used) {
            if (cur_heap->size >= size) {
                if ((cur_heap->size - size) > MIN_HEAP_NODE_SIZE) {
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

// Give memory back and join it with free blocks beside it.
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

    if ((heap_other < given_heap) && !heap_other->used) {
        given_heap->next->prev = heap_other;
        given_heap->prev->next = given_heap->next;
        given_heap->prev->size += given_heap->size;
        given_heap = given_heap->prev;
    }

    heap_other = given_heap->next;

    if ((given_heap < heap_other) && !heap_other->used) {
        heap_other->next->prev = given_heap;
        given_heap->size += given_heap->next->size;
        given_heap->next = given_heap->next->next;
    }

    given_heap->used = FALSE;
}

// Mario Party 2: HuMemMemoryRealloc
void* Realloc(HeapNode* heap, void* mem, u32 new_size)
{
    void *ret;
    HeapNode *given_heap;
    HeapNode *new_heap;
    s32 alignedSize;

    given_heap = (HeapNode*)(mem - sizeof(HeapNode));
    alignedSize = new_size + 0x1F;
    alignedSize = alignedSize & -16;

    if (given_heap->size >= alignedSize) {
        if ((given_heap->size - alignedSize) > MIN_HEAP_NODE_SIZE) {
            new_heap = (void *)given_heap + alignedSize;
            new_heap->size = given_heap->size - alignedSize;
            new_heap->heap_constant = HEAP_CONSTANT;
            new_heap->used = FALSE;
            given_heap->next->prev = new_heap;
            new_heap->next = given_heap->next;
            given_heap->next = new_heap;
            new_heap->prev = given_heap;
            given_heap->size = alignedSize;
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

// Mario Party 2: HuMemUsedMemorySizeGet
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

// Mario Party 2: HuMemUsedMemoryBlockGet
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

// Memory that is really used for a block of this size.
s32 HuMemMemoryAllocSizeGet(s32 value) {
    return (value + 0x1F) & ~0xF;
}

// Returns 1 if an item from the shop is switched on. Negative numbers are the choices for the hidden blocks.
s32 GWItemUseCheck(s32 itemNo) {
    if (itemNo < 0) {
        if (itemNo + 3 == GwCommon.boardItem) {
            return 1;
        } else {
            return 0;
        }
    } else {
        return _CheckFlag(itemNo);
    }
}

// Not 0 if the players own an item from the shop.
s32 GWItemHaveCheck(s32 itemNo) {
    if (itemNo < 0) {
        return 1;
    } else {
        return _CheckFlag(itemNo);
    }
}

// Buy a minigame, and set a flag once all of them were bought.
void GWMgBuySet(s16 mgNo) {
    s32 i;
    s32 j;

    sGWMgBuySet(mgNo);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < gwMgBuyTbl[i].unk_04; j++) {
            if (GWMgBuyCheck(gwMgBuyTbl[i].unk_00[j] - 1) == 0) {
                return;
            }
        }
    }
    SetBoardFeatureFlag(0x26);
}

// Make the message window of the houses in the Mushroom Village.
s16 TownWinCreate(void) {
    s16 win;

    win = HuWinCreate(0x40, 0xAA, 0xC0, 0x30, 0, 0);
    HuWinAttrChange(win, 0x40, 0x40);
    HuWinMesSpeedSet(win, 0);
    HuWinColorTblSet(win);
    HuWinBGTPLvlSet(win, 0xC8);
    HuWinPadMaskSet(win, (0x10000 << GwPlayer->port) >> 0x10);
    return win;
}

// Buttons of the first player, with the stick as d-pad.
s32 MBSavePadGet(void) {
    s32 stick = ContBtnRep[GwPlayer[0].port] & (U_JPAD | D_JPAD | L_JPAD | R_JPAD);

    return ContDStkTrg[GwPlayer[0].port] | stick;
}

// Show a question. Returns 1 for the first answer.
s32 TownWinChoiceExec(void *mesNo, s16 winNo) {
    HuWinMesClear(winNo);
    HuWinMesColSet(winNo, 7);
    LoadStringIntoWindow(winNo, mesNo, -1, -1);
    while ((HuWinStatGet(winNo) << 0x10) != 0) {
        HuPrcVSleep();
    }
    HuWinPadMaskSet(winNo, (0x10000 << GwPlayer->port) >> 0x10);
    return HuWinChoiceWait(winNo, 0, 0) == 0;
}

// An angle in the range 0 to 360
f32 sTownAngleWrap(f32 angle) {
    while (angle >= 360.0f) {
        angle -= 360.0f;
    }
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// The difference of two angles in the range -180 to 180
f32 TownAngleDiffGet(f32 a, f32 b) {
    f32 diff = a - b;

    while (diff >= 180.0f) {
        diff -= 360.0f;
    }
    while (diff < -180.0f) {
        diff += 360.0f;
    }
    return diff;
}

int abs(int value);

// Moves the camera of a house smoothly to its target.
void TownCameraMain(void) {
    Matrix4f unused; // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it.
    Vec3f eye;
    Vec3f up;
    Unk_800ED610 *center = townCameraPos;
    Unk_800ED72C *rot = townCameraRot;
    f32 angle;
    s32 flag;
    s32 sign;
    f32 rotX;

    if (omAllPauseF == 0) {
        CRot.x = sTownAngleWrap(TownAngleDiffGet(rot->unk_00, CRot.x) / 6.0f + CRot.x);
        angle = TownAngleDiffGet(rot->unk_04, CRot.y);
        if (omPauseChk() + omAllPauseF == 0) {
            flag = (townCameraPad >> 8) & 1;
            sign = angle > 0.0f;
            if (flag & sign) {
                angle = -180.0f;
            }
            flag = (townCameraPad >> 9) & 1;
            sign = angle < 0.0f;
            if (flag & sign) {
                angle = 180.0f;
            }
            if (abs(angle) > 90.0f) {
                angle = (angle < 0.0f) ? -90.0f : (angle != 0.0f) ? 90.0f : 0.0f;
            }
        }
        CRot.y = sTownAngleWrap(CRot.y + angle / 6.0f);
        CRot.z = sTownAngleWrap(TownAngleDiffGet(rot->unk_08, CRot.z) / 6.0f + CRot.z);
        Center.x += (center->unk_00 - Center.x) / 6.0f;
        Center.y += (center->unk_04 - Center.y) / 6.0f;
        Center.z += (center->unk_08 - Center.z) / 6.0f;
    }
    rotX = CRot.x;
    angle = CRot.y;
    eye.x = Center.x + sindf(angle) * cosdf(rotX) * 1000.0f;
    eye.y = Center.y + -sindf(rotX) * 1000.0f;
    eye.z = Center.z + cosdf(angle) * cosdf(rotX) * 1000.0f;
    up.x = sindf(angle) * sindf(rotX);
    up.y = cosdf(rotX);
    up.z = cosdf(angle) * sindf(rotX);
    Hu3DCamSetPositionOrientation(0, &Center, &eye, &up);
    Hu3DCamUpdateMtx(0);
}

s32 Hu3DMotionCreate(void *data, s32 flags);

// Read a motion from a file.
s32 TownMotionRead(s32 dataNum) {
    return Hu3DMotionCreate(DataRead(dataNum), 0x1D) & 0xFFFF;
}

f32 Hu3DMotionTimeGet(s16 modelId);
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);

// Wait until the motion of a model ends.
void TownMotionWait(s16 modelId) {
    while (!(Hu3DMotionTimeGet(modelId) >= Hu3DModelMotionMaxTimeGet(modelId))) {
        HuPrcVSleep();
    }
}

// Write eight items into a window of the status page.
void sTownStatusItemSet(s16 winNo, s32 firstItem) {
    TextWindow *window = HuWinPtrGet(winNo);
    void *text;
    s32 i;

    window->charTime = 0;
    window->speed = 0;
    window->spaceX = 1;
    window->spaceY = 4;
    HuSprAlphaSet(window->sprGrp, 0, 0xC8);
    for (i = firstItem; i < firstItem + 8; i++) {
        if (GWItemHaveCheck(townStatusItemTbl[i].unk_00) != 0) {
            text = HuStrRead(townStatusItemTbl[i].unk_04);
            sprintf(townStatusItemStr[i], " %s", text);
            HuStrFree(text);
            if (GWItemUseCheck(townStatusItemTbl[i].unk_08) != 0 || townStatusItemTbl[i].unk_08 == -4) {
                townStatusItemStr[i][0] = 8;
            } else {
                townStatusItemStr[i][0] = 2;
            }
            if (GWItemUseCheck(townStatusItemTbl[i].unk_08) != 0) {
                HuWinSprAdd(winNo, 0x85, 0x27 - firstItem * 3, (i - firstItem) * 16 + 0x40, 0);
            }
        } else {
            townStatusItemStr[i][0] = 0;
        }
        HuWinInsertMesSet(winNo, townStatusItemStr[i], i - firstItem);
    }
}

// Opens the status page with START: items, coins, stars and the record of each board.
void sTownStatusOpenMain(omObjData *obj) {
    TextWindow *window;
    s16 image;
    s32 i;

    if ((MBSavePadGet() & 0x1000) && HuWinPauseF != 0 && WipeStatGet() == 0) {
        TownMusVolFade(90, 18);
        omAllPause();
        obj->func_ptr = sTownStatusMain;
        townStatusScrollTime = 0;
        townStatusScroll = 0;
        townStatusWin[0] = HuWinCreate(0, 0, 160, 240, 0, 1);
        HuWinPriSet(townStatusWin[0], 1);
        townStatusWin[1] = HuWinCreate(160, 0, 160, 240, 0, 1);
        HuWinPriSet(townStatusWin[1], 1);
        townStatusWin[2] = HuWinCreate(320, 0, 320, 80, 0, 1);
        HuWinPriSet(townStatusWin[2], 1);
        townStatusWin[3] = HuWinCreate(320, 80, 320, 160, 0, 1);
        HuWinPriSet(townStatusWin[3], 1);
        window = HuWinPtrGet(townStatusWin[0]);
        window->textW = window->w - 4;
        sTownStatusItemSet(townStatusWin[0], 0);
        sprintf(townStatusCoinStr, "%5d", GwCommon.coinNum);
        HuWinInsertMesSet(townStatusWin[0], townStatusCoinStr, 8);
        LoadStringIntoWindow(townStatusWin[0], "Item\n\n          \021\n          \022\n          \023\n          \024\n          \025\n          \026\n          \027\n          \030\n\n         \010>\031", 132, 24);
        image = HuWinSprAdd(townStatusWin[0], 0xA0013, 80, 408, 0);
        SprPrioSet(window->sprGrp, image, 0);
        SprScaleSet(window->sprGrp, image, 0.5f, 0.5f);
        window = HuWinPtrGet(townStatusWin[1]);
        sTownStatusItemSet(townStatusWin[1], 8);
        if (_CheckFlag(FLAG_STARS_STOLEN) && _CheckFlag(FLAG_MAGMA_CLEAR) && !_CheckFlag(FLAG_ETERNAL_CLEAR)) {
            sprintf(townStatusStarStr, "  0");
        } else {
            sprintf(townStatusStarStr, "%3d", GwCommon.starNum);
        }
        HuWinInsertMesSet(townStatusWin[1], townStatusStarStr, 8);
        LoadStringIntoWindow(townStatusWin[1], "List\n\n     \021\n     \022\n     \023\n     \024\n     \025\n     \026\n     \027\n     \030\n\n               \010>\031", 4, 24);
        image = HuWinSprAdd(townStatusWin[1], 0xA0014, 142, 408, 0);
        SprPrioSet(window->sprGrp, image, 0);
        SprScaleSet(window->sprGrp, image, 0.5f, 0.5f);
        window = HuWinPtrGet(townStatusWin[2]);
        window->speed = window->charTime = 0;
        window->spaceX = 1;
        window->spaceY = 16;
        HuSprAlphaSet(window->sprGrp, 0, 200);
        image = HuWinSprAdd(townStatusWin[2], 0x9006B, 192, 65, 0);
        SprPrioSet(window->sprGrp, image, 0);
        image = HuWinSprAdd(townStatusWin[2], 0x9006C, 264, 65, 0);
        SprPrioSet(window->sprGrp, image, 0);
        LoadStringIntoWindow(townStatusWin[2], "Current Standings", 110, 32);
        window = HuWinPtrGet(townStatusWin[3]);
        window->speed = window->charTime = 0;
        window->spaceX = 1;
        window->spaceY = 4;
        HuSprAlphaSet(window->sprGrp, 0, 200);
        for (i = 0; i < 8; i++) {
            if (GWBoardRecordFlagCheck(i, 0x8000) != 0 || i < 6) {
                image = HuWinSprAdd(townStatusWin[3], (i + 0x63) | 0x90000, 94, i * 16 + 8, 0);
                SprPrioSet(window->sprGrp, image, 0);
                sprintf(townStatusBoardStr[i], "%6dTimes    %4d", GWPlayNumGet(i), GWBoardStarNumGet(i));
            } else {
                townStatusBoardStr[i][0] = 0;
            }
            HuWinInsertMesSet(townStatusWin[3], townStatusBoardStr[i], i);
        }
        LoadStringIntoWindow(townStatusWin[3], "\021\n\016\016\016\016\016\016\016\016\016\016\016\016\016\016\022\n\016\016\016\016\016\016\016\016\016\016\016\016\016\016\023\n\016\016\016\016\016\016\016\016\016\016\016\016\016\016\024\n\016\016\016\016\016\016\016\016\016\016\016\016\016\016\025\n\016\016\016\016\016\016\016\016\016\016\016\016\016\016\026\n\016\016\016\016\016\016\016\016\016\016\016\016\016\016\027\n\016\016\016\016\016\016\016\016\016\016\016\016\016\016\030", 172, 3);
    }
}

// Free the pictures that were added to a window.
void sTownStatusSprResKill(s16 winNo) {
    TextWindow *window = &HuWinData[winNo];
    s32 i;

    for (i = 12; i < 20; i++) {
        if (window->sprSlots[i] != -1) {
            SprAnimKill(window->sprSlots[i]);
        }
    }
}


// Waits a few frames before the status page can open again.
void sTownStatusCloseMain(omObjData *obj) {
    obj->work[0] -= 1;
    if (obj->work[0] == 0) {
        obj->func_ptr = sTownStatusOpenMain;
    }
}

// The status page: the pad scrolls between its halves, START closes it.
void sTownStatusMain(omObjData *obj) {
    s32 button = MBSavePadGet();
    TextWindow *window;
    s16 group;
    s32 i;

    if ((button & 0x100) && townStatusScroll == 0) {
        townStatusScrollTime = 16;
        townStatusScroll = 20;
    }
    if ((button & 0x200) && townStatusScroll == 0) {
        townStatusScrollTime = 16;
        townStatusScroll = -20;
    }
    for (i = 0; i < 4; i++) {
        window = HuWinPtrGet(townStatusWin[i]);
        group = window->sprGrp;
        window->x += townStatusScroll;
        if (window->x > 320) {
            window->x -= 640;
        }
        if (window->x < -319) {
            window->x += 640;
        }
        SprPosSet(group, 0, window->x, window->y);
    }
    if (townStatusScroll != 0) {
        if (--townStatusScrollTime == 0) {
            townStatusScroll = 0;
        }
    }
    if (button & 0x1000) {
        TownMusVolFade(0x7F, 18);
        omAllResume();
        for (i = 0; i < 4; i++) {
            sTownStatusSprResKill(townStatusWin[i]);
            HuWinKill(townStatusWin[i]);
        }
        obj->work[0] = 5;
        obj->func_ptr = sTownStatusCloseMain;
    }
}

// Lets the picture of the save message fade in and out.
void sSLInitMesMain(void) {
    s32 alpha;
    s32 newAlpha;

    if (slInitMesFadeInF != 0) {
        alpha = slInitMesAlpha + 0xF;
        slInitMesAlpha = alpha;
        if (alpha >= 0x164) {
            slInitMesAlpha = 0x163;
            slInitMesFadeInF = 0;
        }
    } else {
        newAlpha = slInitMesAlpha - 0xF;
        slInitMesAlpha = newAlpha;
        if (newAlpha < 0x64) {
            slInitMesAlpha = 0x64;
            slInitMesFadeInF = 1;
        }
    }
    if (slInitMesAlpha >= 0x100) {
        HuSprAlphaSet(slInitMesSprGrp, 0, 0xFF);
    } else {
        HuSprAlphaSet(slInitMesSprGrp, 0, slInitMesAlpha);
    }
}

// Make the save message, if the saved game had to be started new.
void SLInitMesCreate(void) {
    s16 win;
    s16 sprGrp;
    void *data;

    if ((u8) slInitF == 1) {
        win = HuWinCreate(0x45, 0x94, 0xB6, 0x18, 0, 0);
        slInitMesWin = win;
        HuWinPriSet(win, 1);
        data = DataRead(0x90070);
        slInitMesSprRes = SprAnimRead(data);
        DataClose(data);
        sprGrp = SprCreate(1, 5);
        slInitMesSprGrp = sprGrp;
        SprAnimSet(sprGrp, 0, slInitMesSprRes, 0);
        SprAttrReset(slInitMesSprGrp, 0, 0xFFFF);
        SprAttrSet(slInitMesSprGrp, 0, 0x1000);
        SprPosSet(slInitMesSprGrp, 0, 0xA0, 0xA0);
        SprPrioSet(slInitMesSprGrp, 0, 0);
        omAddObj(0, 0, 0, -1, sSLInitMesMain);
    }
}

void HuWinDispOff(s16 arg0);

// Hide the save message.
void SLInitMesDispOff(void) {
    if ((u8) slInitF == 1) {
        SprAttrSet(slInitMesSprGrp, 0, 0x8000);
        HuWinDispOff(slInitMesWin);
    }
}

// Give the first players the controllers that are plugged in. Returns how many there are.
s32 GWPlayerPadInit(void) {
    s32 i, humanNum, comNum;

    for (comNum = humanNum = i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) == 1) {
            GwPlayer[humanNum].port = i;
            humanNum++;
        } else {
            GwPlayer[3 - comNum].port = i;
            comNum++;
        }
    }
    if (comNum == 4) {
        GwPlayer[0].port = 0;
        GwPlayer[3].port = 3;
    }
    GwPlayer[0].flags = 0;
    return humanNum;
}

void TownMusVolInit(void);

// Set up the status page and the music volume of a house. Returns the number of controllers.
s32 TownInit(void) {
    omObjData *obj;

    omSysPauseEnableFlag = 1;
    obj = omAddObj(0, 0, 0, -1, sTownStatusOpenMain);
    omSetStatBit(obj, 0xA0);
    obj->work[0] = 0;
    TownMusVolInit();
    return GWPlayerPadInit();
}

// Checksum of the saved data.
u16 MBSaveChecksumCalc(void) {
    return CalcChecksumEeprom(0, (EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE) - 0x10);
}

// Reads the checksum from the EEPROM.
u16 MBSaveChecksumRead(void) {
    u16 checksum = 0;

    if (mbSaveEepromF) {
        ReadEeprom(SAVE_OFS_CHECKSUM, &checksum, 2);
    }
    return checksum;
}

// Writes the checksum to the EEPROM.
void MBSaveChecksumWrite(void) {
    u16 checksum;

    checksum = MBSaveChecksumCalc();
    if (mbSaveEepromF != 0) {
        WriteEeprom(EEP_ABS_EEP_SIZE, &checksum, 2);
    }
}

// Sets the game data to its defaults and saves it.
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

// Looks for the EEPROM and checks its data.
s32 MBSaveInitCheck(void) {
    char isNew[4]; //unk type and size
    s32 i;
    u16 savedSum;
    s32 error;

    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) == 1) {
            break;
        }
    }
    if (i == 4) {
        slInitF = 1;
    }
    
    error = InitEeprom(isNew);
    
    if (error != 0) {
        mbSaveEepromF = 0;
    } else {
        mbSaveEepromF = 1;
    }
    if (mbSaveEepromF != 0) {
        error = ReadEeprom(offsetof(SaveFile, common), (void*)&GwCommon.unk0, sizeof(GwCommon));
        error = error | ReadEeprom(EEP_ABS_OFFSET_GWPLAYER, (void*)GwPlayer, sizeof(GwPlayer));
        error = error | ReadEeprom(EEP_ABS_OFFSET_GWSYSTEM, (void*)&GwSystem, sizeof(GwSystem));
        error = error | ReadEeprom(EEP_ABS_OFFSET_GWQUEST, (void*)&GwQuest, sizeof(GwQuest));
    }
    
    GwSystem.mgNo = 0;
    
    if (error == 0) {
        savedSum = MBSaveChecksumRead();
        if ((savedSum) != (MBSaveChecksumCalc())) {
            error = 1;
        }
    }
    if (((GwCommon.unk0 != 0x12) | (error != 0)) != 0) {
        MBSaveInitData();
    }
    
    if (_CheckFlag(FLAG_STEREO) != 0) {
        HuSndMonoSet(0);
    } else {
        HuSndMonoSet(1);
    }
    return (GwCommon.unk0 == 0x12) & (error != 0);
}

// Save coins, stars, items and records, without the flags of a board.
void MBSaveGwCommonWrite(void) {
    if (mbSaveEepromF != 0) {
        WriteEeprom(0, &GwCommon, 0x50); //TODO: only 0x50?
    }
    MBSaveChecksumWrite();
}
// Saves the settings and records. All flags are saved only together with a board game, otherwise just the first 8 bytes of them.
void MBSaveCommonWrite(void) {
    if (_CheckFlag(FLAG_BOARD_SAVED) != 0) {
        ClearBoardFeatureFlag(FLAG_BOARD_SAVE_EXISTS);
        if (mbSaveEepromF) {
            WriteEeprom(SAVE_OFS_COMMON, &GwCommon, sizeof(GwCommon));
        }
    } else {
        if (mbSaveEepromF) {
            WriteEeprom(SAVE_OFS_COMMON, &GwCommon, 0x50);
        }
    }
    ClearBoardFeatureFlag(FLAG_BOARD_SAVED);
    MBSaveChecksumWrite();
}

void island_PlayerPosSave(void);

// Save the common data and the game on Mini-Game Island.
void SLSaveIsland(void) {
    island_PlayerPosSave();
    if (mbSaveEepromF) {
        WriteEeprom(SAVE_OFS_COMMON, &GwCommon, 0x50);
        WriteEeprom(0x17A, &GwQuest, sizeof(GwQuest));
    }
    MBSaveChecksumWrite();
}

// Reads the saved game of the Minigame Island.
void SLReadIsland(u8 *data) {
    if (mbSaveEepromF != 0) {
        ReadEeprom(0x17A, data, 0xF);
    }
}

// Loads the game of the Minigame Island and puts the players on their space.
void SLLoadIsland(void) {
    SLReadIsland(&GwQuest);
    island_PlayerPosLoad();
}

// Saves the settings, the four players and the state of the game.
void MBSaveBoardWrite(void) {
    if (mbSaveEepromF != 0) {
        WriteEeprom(0, &GwCommon, sizeof(GwCommon));
        WriteEeprom(0x94, &GwPlayer, sizeof(GwPlayer));
        WriteEeprom(0x154, &GwSystem, sizeof(GwSystem));
    }
    MBSaveChecksumWrite();
}

// Read the board flags, the four players and the state of the game.
void MBSaveBoardRead(void) {
    if (mbSaveEepromF != 0) {
        ReadEeprom(0x50, &GwCommon.flag[8], 0x44);
        ReadEeprom(0x94, &GwPlayer->group, 0xC0);
        ReadEeprom(0x154, (u8 *) &GwSystem, 0x26);
    }
}

// Lets the first connected controller answer a window. Returns its number.
s16 MBSaveWinPadSet(s16 win) {
    s16 mask = 1;
    s16 i;

    for (i = 0; i < 4; i++, mask <<= 1) {
        if (HuGetPadInserted(i) != 0) {
            break;
        }
    }
    if (i == 4) {
        i = 0;
    }
    HuWinPadMaskSet(win, mask);
    return i;
}

// Moves the volume of the music to its target.
void sTownMusVolMain(void) {
    f32 vol;

    if (townMusVolTime != 0) {
        vol = townMusVol + townMusVolStep;
        townMusVol = vol;
        if (vol >= 128.0f) {
            townMusVol = 127.0f;
        }
        if (townMusVol < 0.0f) {
            townMusVol = 0.0f;
        }
        townMusVolTime--;
        HuAudSeqVolSet((s8) townMusVol);
    }
}

s8 HuSndMusVolGet(void);

// Start the object that changes the volume of the music.
void TownMusVolInit(void) {
    omSetStatBit(omAddObj(1, 0, 0, -1, sTownMusVolMain), 0xA0);
    townMusVolTime = 0;
    townMusVol = HuSndMusVolGet();
    townMusVolStep = 0.0f;
}

// Fade the music to this volume.
void TownMusVolFade(s8 vol, u16 time) {
    f32 curVol;

    townMusVolTime = time;
    curVol = HuSndMusVolGet();
    townMusVol = curVol;
    townMusVolStep = (vol - curVol) / (time & 0xFFFF);
}

// Read the directory table of the string data at this ROM address.
void HuStrInit(u8 *romAddr) {
    s32 *header;
    s32 *offsets;
    u32 size;

    messDataRomAddr = romAddr;
    header = HuMemDirectMalloc(0x10);
    dmaRead(romAddr, header, 0x10);
    messDirNum = *header;
    HuMemDirectFree(header);
    size = messDirNum * 4;
    offsets = HuMemDirectMalloc(size);
    messDirTable = offsets;
    dmaRead(romAddr + 4, offsets, size);
}

// Get the ROM address, size and compression type of one string directory.
void HuStrDirInfoGet(s32 dir, StringDirInfo *info) {
    u8 *romAddr;
    u16 *header;

    header = HuMemDirectMalloc(16);
    romAddr = messDataRomAddr + messDirTable[dir];
    info->romAddr = romAddr;
    dmaRead(romAddr, header, 16);
    info->romAddr = info->romAddr + 2;
    info->size = header[0];
    HuMemDirectFree(header);
}

// Return a newly allocated copy of the string with this id, or NULL. Free it with HuStrFree.
void* HuStrRead(s32 stringIndex) {
    StrData info;
    void* data;

    HuStrDirInfoGet(stringIndex, &info); //string index to pointer
    data = HuMemDirectMalloc(info.size);
    
    if (data != NULL) {
        dmaRead((void*)info.string, data, info.size);
    }
    
    return data;
}

// Free a string returned by HuStrRead.
void HuStrFree(void* ptr) {
    if (ptr != NULL) {
        HuMemDirectFree(ptr);
    }
}

