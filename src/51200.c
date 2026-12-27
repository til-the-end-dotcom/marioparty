#include "common.h"

typedef struct unk51200 {
/* 0x00 */ Object* obj;
/* 0x04 */ u16 unk4;
/* 0x06 */ s16 unk6;
/* 0x08 */ s16 unk8;
/* 0x0A */ s16 unkA;
} unk51200;

typedef struct unkMallocStruct {
/* 0x00 */ s32* unk0;
/* 0x04 */ s16 unk4;
} unkMallocStruct;

extern s16 mbPauseDebugF;
extern s32 mbPauseDebugBtnTbl;
extern unk51200* mbGuideData;
extern s32 mbPauseBoardFileTbl[];
extern s32 mbPauseTurnFileTbl[];
extern s16 mbPauseBoardYTbl[];
extern s16 mbPauseTurnYTbl[];

void sMBPauseNumSprSet(MBSprSet* arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    u8 asciiChar;
    void* temp_s6;
    s32 i;

    temp_s6 = DataRead(0x000A0122);
    sprintf(pfStrBuf, "%2d", arg2);
    for (i = 0; i < 2; i++, arg3 += 0x10) {
        asciiChar = pfStrBuf[i];
        if (asciiChar != ' ') {
            arg0->model[arg1] = SprAnimRead(temp_s6);
            SprAnimSet(arg0->spriteGroup, arg1, arg0->model[arg1], ASCII_DIGIT_TO_INT(asciiChar));
            SprPrioSet(arg0->spriteGroup, arg1, 7U);
            SprAttrSet(arg0->spriteGroup, arg1, 0x01001000);
            SprPosSet(arg0->spriteGroup, arg1, arg3, arg4);
            HuSprColorAlphaSet(arg0->spriteGroup, arg1, 0xFF, 0xFF, 0xFF, 0xFF);
            arg1++;
        }        
    }
    DataClose(temp_s6);
}

MBSprSet* MBPauseTurnNumCreate(s16 arg0) {
    MBSprSet* temp_s3;
    void* temp_v0;
    void* temp_v0_2;
    void* temp_v0_3;

    temp_s3 = MBSprSetCreate(7, 0);
    temp_v0 = DataRead(mbPauseTurnFileTbl[GwSystem.playType]);
    temp_s3->model[0] = SprAnimRead(temp_v0);
    SprAnimSet(temp_s3->spriteGroup, 0, temp_s3->model[0], 0);
    SprPrioSet(temp_s3->spriteGroup, 0, 7);
    SprAttrSet(temp_s3->spriteGroup, 0, 0x1000);
    SprPosSet(temp_s3->spriteGroup, 0, 0xA0, mbPauseBoardYTbl[arg0]);
    HuSprColorAlphaSet(temp_s3->spriteGroup, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    DataClose(temp_v0);
    temp_v0 = DataRead(0xA0120);
    temp_s3->model[1] = SprAnimRead(temp_v0);
    SprAnimSet(temp_s3->spriteGroup, 1, temp_s3->model[1], 0);
    SprPrioSet(temp_s3->spriteGroup, 1, 7);
    SprAttrSet(temp_s3->spriteGroup, 1, 0x1000);
    SprPosSet(temp_s3->spriteGroup, 1, 0x8C, mbPauseTurnYTbl[arg0]);
    HuSprColorAlphaSet(temp_s3->spriteGroup, 1, 0xFF, 0xFF, 0xFF, 0xFF);
    DataClose(temp_v0);
    switch (GwSystem.playType) {
    case 1:
        sMBPauseNumSprSet(temp_s3, 2, GwSystem.maxTurns, 0xCA, mbPauseBoardYTbl[arg0]);
        break;
    case 0:
    case 2:
        sMBPauseNumSprSet(temp_s3, 2, GwSystem.maxTurns, 0xAD, mbPauseBoardYTbl[arg0]);
    }
    sMBPauseNumSprSet(temp_s3, 4, GwSystem.currentTurn, 0xB6, mbPauseTurnYTbl[arg0]);
    temp_v0 = DataRead(mbPauseBoardFileTbl[GwSystem.curBoardIndex]);
    temp_s3->model[6] = SprAnimRead(temp_v0);
    SprAnimSet(temp_s3->spriteGroup, 6, temp_s3->model[6], 0);
    SprPrioSet(temp_s3->spriteGroup, 6, 7U);
    SprAttrSet(temp_s3->spriteGroup, 6, 0x1000);
    SprPosSet(temp_s3->spriteGroup, 6, 0xA0, 0x3C);
    DataClose(temp_v0);
    return temp_s3;
}


void sMBPauseTurnNumKill(MBSprSet* arg0) {
    MBSprSetKill(arg0);
}

s32 MBPauseMainScrExec(s32 arg0) {
    s32 var_s0;
    s32 temp_s1;
    MBSprSet* temp_s3;
    s32 temp_s4;
    s32 temp_s5;
    u16* temp_s0;

    temp_s1 = MBDebugComboCreate(&mbPauseDebugBtnTbl);
    temp_s5 = MBHelpWinCreate(9, 0xAE, 0);
    temp_s4 = MBHelpWinCreate(5, 0xBC, 0);
    temp_s3 = MBPauseTurnNumCreate(0);
    HuPrcVSleep();
    temp_s0 = &ContBtnTrg[arg0];

    while (1) {
        HuPrcVSleep();
        if (mbPauseDebugF != 0) {
            if ((*temp_s0 & 2) != 0) {
            var_s0 = 3;
            break;
            }
        } else  {
             if (MBDebugComboCheck(temp_s1) != 0) {
                PlaySound(0x466);
                mbPauseDebugF = 1;
                continue;
            }  
        }

        if (*temp_s0 & 0x8000) {
            var_s0 = 4;
            break;
        } else if (*temp_s0 & 0x1000) {
            var_s0 = 0;
            break;
        }
    }

    sMBPauseTurnNumKill(temp_s3);
    MBHelpWinKill(temp_s5);
    MBHelpWinKill(temp_s4);
    MBDebugComboKill(temp_s1);
    return var_s0;
}

void sMBPauseGuideMove(Object* arg0, s16 arg1) {
    Object* temp_v0;
    s16 temp_s1;
    s32 i;
    s16 new_var;

    temp_s1 = arg0->flags;
    temp_v0 = arg0->prev;
    temp_v0->velY = 20.0f;
    temp_v0->gravity = -2.5f;
    
    
    if (_CheckFlag(0x2C) == 0) {
        MBMotionSet(arg0->prev, 0, 0);
    }

    new_var = (arg1 - temp_s1) / 14;

    for (i = 0; i < 14; i++, HuPrcVSleep()) {
        temp_s1 = arg0->flags;
        MBGuidePosSet(arg0, temp_s1 + new_var);
    }

    MBGuidePosSet(arg0, arg1);
    if (_CheckFlag(0x2C) == 0) {
        while (!(MBMotionCheck(arg0->prev))) {
            HuPrcVSleep();
        }
        MBMotionSet(arg0->prev, -1, 2);
    }
}

void MBPauseDlgMesSet(s16 arg0, s32 arg1) {
    HuWinMesClear(arg0);
    LoadStringIntoWindow(arg0, (void*)arg1, -1, -1);
}

void sMBPauseMesProc(void) {
    s16 temp_v0_2;
    s16 var_s0;
    s32* temp_s2;
    s16 temp;
    Process* process = HuPrcCurrentGet();

    //TODO: sort out types here
    temp_s2 = ((unk51200*)process->user_data)->obj;
    temp = ((unk51200*)process->user_data)->unk4;
    var_s0 = -1;
    while (1) {
        temp_v0_2 = HuWinChoiceNoGet(temp);
        if ((temp_v0_2 != var_s0) & (~temp_v0_2 != 0)) {
            var_s0 = temp_v0_2;
            MBPauseDlgMesSet(mbGuideData->unk8, temp_s2[temp_v0_2]);
        }
        HuPrcVSleep();        
    }
}

Process* MBPauseMesCreate(s16 arg0, s32* arg1) {
    Process* process;
    unkMallocStruct* processUserData;

    process = omAddPrcObj(&sMBPauseMesProc, 0x1005, 0, 0x40);
    processUserData = HuMemMemoryAlloc(process->heap, sizeof(unkMallocStruct));
    process->user_data = processUserData;
    processUserData->unk0 = arg1;
    processUserData->unk4 = arg0;
    return process;
}

Process* MBPauseMesCreate(s16, s32*);
void HuWinChoiceDisable(s16, s32);
void HuWinStyledPriSet(s16, s32);
extern s16 mbPauseGuideMotTbl;
extern s32 mbPauseOptionMesTbl[6];
extern s32 mbPauseOptionMesTbl2[6];
extern s16 mbPauseOptionNo;
extern s16 mbPauseQuitF;

s32 MBPauseOptionExec(s32 arg0) {
    Process* var_s2;
    s16 var_s1;
    s32 temp_a0;
    s16 temp_v0_2;
    s16 var_s0;
    s32 var_v0;
    Object* temp_v1;
    s32 temp_v1_2;
    unk51200* temp_v0;
    void* var_a1;
    s32 temp;

    var_s0 = 0;
    var_s1 = -1;
    var_s2 = NULL;
    if (mbPauseQuitF == 0) {
        var_s1 = HuWinCreate(0x6E, 0x32, 0x81, 0x5A, 0, 0);
        HuWinPriSet(var_s1, 5);
        HuWinBGTPLvlSet(var_s1, 0);
        if (_CheckFlag(0x2C) == 0) {
            LoadStringIntoWindow(var_s1, (void* )0x156, -1, -1);
        } else {
            LoadStringIntoWindow(var_s1, (void* )0x16A, -1, -1);
        }
        HuWinMesSpeedSet(var_s1, 0);
        while (HuWinStatGet(var_s1) != 0) {
            HuPrcVSleep();
        }
        if (mbGuideData == NULL) {
            HuPrcVSleep();
            temp_v0 = MBGuideCreate(&mbPauseGuideMotTbl);
            mbGuideData = temp_v0;
            MBModelTempAllocFree(temp_v0->obj);
            Hu3DModelAttrChange(mbGuideData->obj->omObj1->model[0], 0x8000, 0x8000);
            temp_v1 = mbGuideData->obj;
            temp_v1->flags |= 0x10;
            MBGuidePosSet(mbGuideData, 0x104);
            sMBPauseGuideMove(mbGuideData, 0x69);
            HuWinStyledPriSet(mbGuideData->unk8, 5);
            HuWinStyledOpen(mbGuideData->unk8, 1);
        }
        if (_CheckFlag(0x2C) == 0) {
            var_s2 = MBPauseMesCreate(var_s1, mbPauseOptionMesTbl);
        } else {
            var_s2 = MBPauseMesCreate(var_s1, mbPauseOptionMesTbl2);
        }
        HuWinPadMaskSet(var_s1, (0x10000 << arg0) >> 0x10);
        if (_CheckFlag(0x2C) != 0) {
            HuWinChoiceDisable(var_s1, 2);
        }
        temp_v0_2 = HuWinChoiceWait(var_s1, mbPauseOptionNo, 0);
        if (temp_v0_2 >= 0) {
            mbPauseOptionNo = temp_v0_2;
        }
        switch (temp_v0_2) {
        case 0:
            var_s0 = 2;
            break;
        case 1:
            var_s0 = 5;
            break;
        case 2:
            var_s0 = 6;
            break;
        case 3:
            var_s0 = 7;
            break;
        case 4:
            var_s0 = 8;
            break;
        default:
            var_s0 = 1;
            break;
        }
    }
    if (var_s0 < 2) {
        if (var_s0 >= 0) {
            if (mbGuideData != NULL) {
                HuWinStyledClose(mbGuideData->unk8, 1);
                sMBPauseGuideMove(mbGuideData, 0x104);
                MBGuideKill((MBGuide* ) mbGuideData);
                mbGuideData = NULL;
            }
        }
    }
    if (var_s2 != NULL) {
        EndProcess(var_s2);
    }
    if (var_s1 != -1) {
        HuWinKill(var_s1);
    }
    return var_s0;
}

Process* MBPauseMesCreate(s16, s32*);
extern s32 mbPauseExplainMesTbl[2];
extern s32 mbPauseExplainMesTbl2[2];



#ifdef NON_MATCHING
s32 sMBPauseExplainExec(s16 arg0) {
    Process* temp_s2;
    s16 temp_v0;
    s16 temp_v0_2;
    GW_SYSTEM* system = &GwSystem;

    temp_v0 = HuWinCreate(0x5A, 0x50, 0xA2, 0x22, 0, 0);
    HuWinPriSet(temp_v0, 5);
    HuWinBGTPLvlSet(temp_v0, 0);
    LoadStringIntoWindow(temp_v0, (void* )0x160, -1, -1);
    HuWinMesSpeedSet(temp_v0, 0);
    while ((HuWinStatGet(temp_v0)) != 0) {
        HuPrcVSleep();
    }
    if (_CheckFlag(0x2C) == 0) {
        temp_s2 = MBPauseMesCreate(temp_v0, mbPauseExplainMesTbl);
    } else {
        temp_s2 = MBPauseMesCreate(temp_v0, mbPauseExplainMesTbl2);
    }
    HuWinPadMaskSet(temp_v0, (0x10000 << arg0) >> 0x10); //?
    temp_v0_2 = HuWinChoiceWait(temp_v0, system->minigameExplanation, 0);
    if (temp_v0_2 >= 0) {
        system->minigameExplanation = temp_v0_2;
    }
    EndProcess(temp_s2);
    HuWinKill(temp_v0);
    return 4;
}
#else
INCLUDE_ASM("asm/nonmatchings/51200", sMBPauseExplainExec);
#endif

INCLUDE_ASM("asm/nonmatchings/51200", sMBPauseSaveTypeExec);

INCLUDE_ASM("asm/nonmatchings/51200", sMBPauseMesSpeedExec);

INCLUDE_ASM("asm/nonmatchings/51200", MBPauseQuitWinExec);

INCLUDE_ASM("asm/nonmatchings/51200", sMBPausePadHumanCheck);

INCLUDE_ASM("asm/nonmatchings/51200", sMBPausePadSwap);

INCLUDE_ASM("asm/nonmatchings/51200", sMBPausePadNextGet);

INCLUDE_ASM("asm/nonmatchings/51200", sMBPausePadFlashSet);

INCLUDE_ASM("asm/nonmatchings/51200", sMBPausePadCursorPosSet);

INCLUDE_ASM("asm/nonmatchings/51200", sMBPausePadFlashMain);

INCLUDE_ASM("asm/nonmatchings/51200", MBPausePadCfgExec);

INCLUDE_ASM("asm/nonmatchings/51200", MBPauseDebugExec);

INCLUDE_ASM("asm/nonmatchings/51200", MBPauseModeExec);

INCLUDE_ASM("asm/nonmatchings/51200", sMBPauseMain);

INCLUDE_ASM("asm/nonmatchings/51200", islandPause_Create);
