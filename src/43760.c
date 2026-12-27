#include "common.h"
#include "engine/process.h"
#include "engine/pad.h"
typedef struct unk43760 {
    s16 unk_00;
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    s16 unk_0A;
} unk43760;

typedef struct unkUserData_00 {
/* 0x00 */ s32 unk_00;
/* 0x04 */ s32 unk_04;
/* 0x08 */ s32 unk_08;
/* 0x0C */ s32 unk_0C;
} unkUserData_00; //0x10 in size

extern u32 nnRetraceCount;
extern u32 mbMgCallCursorSeTime;
extern unk43760 mbMgCallWinTbl[5];
extern omObjData* mbMgCallListObj;
extern s16 mbMgCallListBgSprGrp;
extern s16 mbMgCallListBgSprRes;
extern s16 mbMgCallCursorSprGrp;
extern s16 mbMgCallCursorSprRes;
extern u16 mbMgCallListBgOfsY;
extern s8 mbMgCallType;
extern u8 mbMgCallListBgPosYTbl[];
extern u8 mbMgCallCursorPosYTbl[];

void sMBMgCallCursorSePlay(void) {
    if (nnRetraceCount >= (mbMgCallCursorSeTime + 4)) {
        PlaySound(0x3D);
        mbMgCallCursorSeTime = nnRetraceCount;
    }
}

INCLUDE_ASM("asm/nonmatchings/43760", MBMgCallListExec);

INCLUDE_ASM("asm/nonmatchings/43760", MBMgCallHisInit);

void MBMgCallInit(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbMgCallWinTbl); i++) {
        mbMgCallWinTbl[i].unk_00 = -1;
    }

    mbMgCallListObj = 0;
    mbMgCallListBgSprRes = -1;
    mbMgCallListBgSprGrp = -1;
    mbMgCallCursorSprRes = -1;
    mbMgCallCursorSprGrp = -1;
}

INCLUDE_ASM("asm/nonmatchings/43760", MBMgCallClose);

void MBMgCallListBgSprCreate(void) {
    void* temp_s0;

    if (mbMgCallListBgSprGrp == -1) {
        mbMgCallListBgSprGrp = SprCreate(1, 5);
        temp_s0 = DataRead(0xA0023);
        mbMgCallListBgSprRes = SprAnimRead(temp_s0);
        DataClose(temp_s0);
        SprAnimSet(mbMgCallListBgSprGrp, 0, mbMgCallListBgSprRes, 0);
        SprPrioSet(mbMgCallListBgSprGrp, 0, 0x4770);
        SprAttrSet(mbMgCallListBgSprGrp, 0, 0x1000U);
        SprPosSet(mbMgCallListBgSprGrp, 0, 0xA0, mbMgCallListBgPosYTbl[mbMgCallType] + mbMgCallListBgOfsY);
        
        if (rand8() & 1) {
            HuSprColorSet(mbMgCallListBgSprGrp, 0, 0x35,  0x9D, 0xE6);
        } else {
            HuSprColorSet(mbMgCallListBgSprGrp, 0, 0xAD, 0x71, 0xFE);
        }
    }
}

void MBMgCallCursorSprCreate(void) {
    void* temp_s0;

    if (mbMgCallCursorSprGrp == -1) {
        mbMgCallCursorSprGrp = SprCreate(1, 5);
        temp_s0 = DataRead(0xA0025);
        mbMgCallCursorSprRes = SprAnimRead(temp_s0);
        DataClose(temp_s0);
        SprAnimSet(mbMgCallCursorSprGrp, 0, mbMgCallCursorSprRes, 0);
        SprPrioSet(mbMgCallCursorSprGrp, 0, 0x100);
        SprAttrSet(mbMgCallCursorSprGrp, 0, 0x1000U);
        SprPosSet(mbMgCallCursorSprGrp, 0, 0x32, mbMgCallCursorPosYTbl[mbMgCallType]);
    }
}

INCLUDE_RODATA("asm/nonmatchings/43760", D_800CAD28);

INCLUDE_RODATA("asm/nonmatchings/43760", D_800CAD38);

INCLUDE_ASM("asm/nonmatchings/43760", MBMgCallListCreate);

void MBMgCallListStart(void) {
    mbMgCallListObj->work[0] = 0;
}

INCLUDE_ASM("asm/nonmatchings/43760", MBArrayShuffle);

INCLUDE_ASM("asm/nonmatchings/43760", MBMgCallColorGet);

INCLUDE_ASM("asm/nonmatchings/43760", MBMgCallExec);

Process* MBMgCallCreate(void) {
    Process* process;
    s32* data;

    process = omAddPrcObj(&MBMgCallExec, 0, 0x2000, 0x40);
    data = HuMemMemoryAlloc(process->heap, 16);
    process->user_data = data;
    *data = 0;
    return process;
}

void sMBMgCall1PExec(void) { //TODO: fix goto
    unkUserData_00* temp_s0 = HuPrcCurrentGet()->user_data;
    u16* temp = ContBtnTrg;

loop_1:
    switch (temp_s0->unk_00) {
    case 0:
        MBStatusDispMoveSet(temp_s0->unk_04 + 6);
        MBTelopMgTypeCreate(1);
        temp_s0->unk_00++;
        break;
    case 1:
        if (MBStatusMoveCheck() == 0) {
            if (temp[GwPlayer[temp_s0->unk_04].port] & 0x8000) {
                if (!(GwPlayer[temp_s0->unk_04].flags & 1)) {    
                    MBMgCallListStart();
                    MBStatusDispMoveSet(5);
                    temp_s0->unk_00++;
                    break;
                }
            }
            
            if (GwPlayer[temp_s0->unk_04].flags & 1) {
                MBMgCallListStart();
                MBStatusDispMoveSet(5);
                temp_s0->unk_00++;
            }  
        }
        break;
    case 2:
        if (mbMgCallListBgSprGrp == -1) {
            EndProcess(NULL);
        }
        break;
    }
    HuPrcVSleep();
    goto loop_1;
}

Process* MBMgCall1PCreate(s32 arg0) {
    Process* process;
    unkUserData_00* userData;

    process = omAddPrcObj(sMBMgCall1PExec, 0, 0x2000, 0x40);
    userData = HuMemMemoryAlloc(process->heap, sizeof(unkUserData_00));
    process->user_data = userData;
    userData->unk_00 = 0;
    userData->unk_04 = arg0;
    return process;
}

INCLUDE_ASM("asm/nonmatchings/43760", MBMgCallTutorialExec);

Process* MBMgCallTutorialCreate(s32 arg0) {
    Process* process;
    unkUserData_00* userData;

    process = omAddPrcObj(MBMgCallTutorialExec, 0, 0x2000, 0x40);
    userData = HuMemMemoryAlloc(process->heap, sizeof(unkUserData_00));
    process->user_data = userData;
    userData->unk_00 = 10;
    return process;
}

INCLUDE_ASM("asm/nonmatchings/43760", sMBMgCallHouseListExec);

void MBMgCallHouse4PCreate(void) {
    MBMgCallHouseCreate(0);
}

INCLUDE_ASM("asm/nonmatchings/43760", MBMgCallHouseCreate);

INCLUDE_RODATA("asm/nonmatchings/43760", D_800CAE40);

INCLUDE_RODATA("asm/nonmatchings/43760", D_800CAE50);

INCLUDE_RODATA("asm/nonmatchings/43760", D_800CAE60);

INCLUDE_RODATA("asm/nonmatchings/43760", D_800CAE78);
