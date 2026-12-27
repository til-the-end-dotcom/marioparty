#include "common.h"
#include "engine/process.h"

extern s16 omovlhisidx;
extern s16 HuAudFXGroupChannel[];
extern s16 omnumobjs;
extern s16 ommaxobjs;
extern omObjData* omobjall;
extern s16 omnextidx;
extern s16 omnumobjs;
extern s16 omPrcUsedNum;
extern s16 omPrcNum;
extern s16 omPrcNextIdx; //dtor index
extern u16 HuAudFXEnableF;
extern HuOmPrcEntry* omPrcStatTbl;
extern s16 HuAudSeqMusId;
extern u16 HuAudStat;

s16 HuSndSePlayPlayer(s16, s16);
s32 HuSndSeGroupGet(s16);
void omAddMember(u16, omObjData*);
void omInsertObj(omObjData*);

INCLUDE_ASM("asm/nonmatchings/objmain", omInitObjMan);

INCLUDE_ASM("asm/nonmatchings/objmain", omDestroyObjMan);

omObjData* omAddObj(s16 arg0, u16 arg1, u16 arg2, s16 arg3, void* arg4) {
    omObjData* temp_s0;

    if (omnumobjs == ommaxobjs) {
        return NULL;
    }

    temp_s0 = &omobjall[omnextidx];
    temp_s0->next_idx_alloc = omnextidx;
    temp_s0->prio = arg0;
    omInsertObj(temp_s0);

    if (arg1 != 0) {
        temp_s0->model = HuMemAllocTag(arg1 * sizeof(s16), 0x7918);
        temp_s0->mdlcnt = arg1;
    } else {
        temp_s0->model = NULL;
        temp_s0->mdlcnt = 0;
    }

    if (arg2 != 0) {
        temp_s0->motion = HuMemAllocTag(arg2 * sizeof(s16), 0x7918);
        temp_s0->mtncnt = arg2;
    } else {
        temp_s0->motion = NULL;
        temp_s0->mtncnt = 0;
    }

    if (arg3 >= 0) {
        omAddMember(arg3, temp_s0);
    } else {
        temp_s0->group = arg3;
        temp_s0->group_idx = 0;
    }

    temp_s0->stat = 4;
    temp_s0->signals = 0;
    temp_s0->func_ptr = arg4;
    temp_s0->work[0] = temp_s0->work[1] = temp_s0->work[2] = temp_s0->work[3] = 0;

    omnextidx = temp_s0->next_idx;
    omnumobjs++;

    return temp_s0;
}

INCLUDE_ASM("asm/nonmatchings/objmain", omSetObjPrio);

INCLUDE_ASM("asm/nonmatchings/objmain", omInsertObj);

INCLUDE_ASM("asm/nonmatchings/objmain", omDelObj);

INCLUDE_ASM("asm/nonmatchings/objmain", omSetStat);

INCLUDE_ASM("asm/nonmatchings/objmain", omSetStatBit);

INCLUDE_ASM("asm/nonmatchings/objmain", omResetStatBit);

INCLUDE_ASM("asm/nonmatchings/objmain", omPrcSetStat);

INCLUDE_ASM("asm/nonmatchings/objmain", omPrcSetStatBit);

INCLUDE_ASM("asm/nonmatchings/objmain", omPrcResetStatBit);

INCLUDE_ASM("asm/nonmatchings/objmain", omSetTra);

INCLUDE_ASM("asm/nonmatchings/objmain", omSetRot);

INCLUDE_ASM("asm/nonmatchings/objmain", omSetSca);

INCLUDE_ASM("asm/nonmatchings/objmain", omMakeGroup);

INCLUDE_ASM("asm/nonmatchings/objmain", omAddMember);

INCLUDE_ASM("asm/nonmatchings/objmain", omDelMember);

INCLUDE_ASM("asm/nonmatchings/objmain", omGetGroupMemberList);

INCLUDE_ASM("asm/nonmatchings/objmain", omGetGroupMember);

INCLUDE_ASM("asm/nonmatchings/objmain", omSetGroupFlagBit);

INCLUDE_ASM("asm/nonmatchings/objmain", omSetMemberFlagBit);

INCLUDE_ASM("asm/nonmatchings/objmain", omSetObjFlagBit);

Process* omAddPrcObj(void (*func)(), u16 priority, s32 stack_size, s32 extra_data_size) {
    HuOmPrcEntry* temp_s0;
    Process* process;
    s16 temp_s1;
    
    if (omPrcUsedNum != omPrcNum) {
        temp_s1 = omPrcNextIdx;
        temp_s0 = &omPrcStatTbl[omPrcNextIdx];
        temp_s0->stat = 4;
        omPrcNextIdx = temp_s0->next;
        process = HuPrcCreate(*func, priority, stack_size, extra_data_size);
        temp_s0->processInstance = process;
        process->dtor_idx = temp_s1;
        HuPrcDestructorSet2(temp_s0->processInstance, &omDestroyPrcObj);
        temp_s0->destructor = 0;
        omPrcUsedNum++;
        return temp_s0->processInstance;
    } else {
        return NULL;
    }
}

Process* omAddChildPrcObj(process_func arg0, u16 arg1, s32 arg2, s32 arg3, Process* arg4) {
    HuOmPrcEntry* temp_s0;
    Process* process;
    s16 temp_s1;
    
    if (omPrcUsedNum != omPrcNum) {
        temp_s1 = omPrcNextIdx;
        temp_s0 = &omPrcStatTbl[omPrcNextIdx];
        temp_s0->stat = 4;
        omPrcNextIdx = temp_s0->next;
        process = HuPrcChildCreate(arg0, arg1, arg2, arg3, arg4);
        temp_s0->processInstance = process;
        process->dtor_idx = temp_s1;
        HuPrcDestructorSet2(temp_s0->processInstance, omDestroyPrcObj);
        temp_s0->destructor = 0;
        omPrcUsedNum++;
        return temp_s0->processInstance;
    }
    
    return NULL;
}

s32 EndProcess(Process* arg0) {
    if (arg0 != NULL) {
        return HuPrcKill(arg0);
    }
    
    if (HuPrcKill(HuPrcCurrentGet()) == 0) {
        HuPrcVSleep();
    }
    
    return -1;
}

void omDestroyPrcObj(void) {
    Process* temp_s1 = HuPrcCurrentGet();
    HuOmPrcEntry* temp_s0 = &omPrcStatTbl[temp_s1->dtor_idx];
    
    if (temp_s0->destructor != 0) {
        (temp_s0->destructor)();
    }
    
    temp_s0->stat = 1;
    temp_s0->next = omPrcNextIdx;
    omPrcNextIdx = temp_s1->dtor_idx;
    omPrcUsedNum--;
}

void omPrcSetDestructor(s32 arg0, void (*arg1)()) {
    HuOmPrcEntry* temp = &omPrcStatTbl[HuPrcCurrentGet()->dtor_idx];
    temp->destructor = arg1;
}

void omPrcDeadFree(void) {
    HuOmPrcEntry* var_v1 = omPrcStatTbl;
    s32 i;
    
    for (i = 0; i < omPrcNum; i++) {
        if ((var_v1->stat & 4) && (var_v1->processInstance->exec_mode == EXEC_PROCESS_DEAD)) {
            var_v1->stat = 1;
            var_v1->next = omPrcNextIdx;
            omPrcNextIdx = i;
            omPrcUsedNum--;
        }
        var_v1++;
    }
}

s32 omOvlCallEx(s32 arg0, s16 arg1, u16 arg2) {
    omOvlHisData* history;
    s32 ret;

    if (omovlhisidx < ARRAY_COUNT(omovlhis)) {
        history = &omovlhis[++omovlhisidx];
        history->overlayID = arg0;
        history->event = arg1;
        history->stat = arg2;
        omOvlGotoEx(arg0, arg1, arg2);
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}

s32 omOvlReturnEx(s16 level) {
    omovlhisidx -= level;
    
    if (omovlhisidx < 0) {
        omovlhisidx = 0;
        omOvlGotoEx(omovlhis[0].overlayID, omovlhis[0].event, omovlhis[0].stat);
        return 0;
    }
    omOvlGotoEx(omovlhis[omovlhisidx].overlayID, omovlhis[omovlhisidx].event, omovlhis[omovlhisidx].stat);
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/objmain", omOvlGotoEx);

void omOvlHisChg(s16 arg0, s32 overlay, s16 event, s16 stat) {
    s32 ovlhisIndex = omovlhisidx - arg0;
    omOvlHisData* history;
    
    if (ovlhisIndex >= 0) {
        history = &omovlhis[ovlhisIndex];
        history->overlayID = overlay;
        history->event = event;
        history->stat = stat;
    }
}

INCLUDE_ASM("asm/nonmatchings/objmain", omOvlKill);

INCLUDE_RODATA("asm/nonmatchings/objmain", D_800CB530);

INCLUDE_ASM("asm/nonmatchings/objmain", omMain);

INCLUDE_ASM("asm/nonmatchings/objmain", omOutView);

INCLUDE_ASM("asm/nonmatchings/objmain", omOutViewMulti);

INCLUDE_ASM("asm/nonmatchings/objmain", omSystemKeyCheckSetup);

INCLUDE_RODATA("asm/nonmatchings/objmain", D_800CB574);

INCLUDE_RODATA("asm/nonmatchings/objmain", D_800CB57C);

INCLUDE_RODATA("asm/nonmatchings/objmain", D_800CB584);

INCLUDE_RODATA("asm/nonmatchings/objmain", D_800CB58C);

INCLUDE_RODATA("asm/nonmatchings/objmain", D_800CB594);

INCLUDE_RODATA("asm/nonmatchings/objmain", D_800CB59C);

INCLUDE_ASM("asm/nonmatchings/objmain", omDBGSystemKeyCheck);

INCLUDE_ASM("asm/nonmatchings/objmain", omSystemKeyCheck);

INCLUDE_ASM("asm/nonmatchings/objmain", omPauseChk);

INCLUDE_ASM("asm/nonmatchings/objmain", omAllPause);

INCLUDE_ASM("asm/nonmatchings/objmain", omAllResume);

INCLUDE_ASM("asm/nonmatchings/objmain", omPracticeQuitCreate);

INCLUDE_ASM("asm/nonmatchings/objmain", omPracticeQuitUpdate);

INCLUDE_ASM("asm/nonmatchings/objmain", omSysObjInit);

INCLUDE_ASM("asm/nonmatchings/objmain", PlayMusic);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudSeqStop);

void HuAudSeqFadeOut(s32 arg0) {
    HuAudSeqMusId = -1;
    HuSndMusFadeOut(arg0);
    HuAudStat |= 8;
}

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudSeqVolSet);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudSeqMasterVolSet);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudSeqTempoSet);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudSeqTempoGet);

INCLUDE_ASM("asm/nonmatchings/objmain", PlaySound);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudFXVolSet);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudFXAllFadeOut);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudFXVolSetAll);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudFXPitchSet);

INCLUDE_ASM("asm/nonmatchings/objmain", CharFXPlay);

s16 HuAudFXPlayPlayerChecked(s16 arg0, s16 arg1) {
    s16 temp_v0;

    if (HuAudFXEnableF == 0) {
        return 0;
    }

    temp_v0 = HuSndSeGroupGet(arg0);

    if (temp_v0 > 0) {
        if (HuAudFXGroupChannel[temp_v0] == -1) {
            HuAudFXGroupChannel[temp_v0] = HuSndSePlayPlayer(arg0, arg1);
        }
        return HuAudFXGroupChannel[temp_v0];
    } else {
        return HuSndSePlayPlayer(arg0, arg1);
    }
}

INCLUDE_ASM("asm/nonmatchings/objmain", CharFXPlayPlayer);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudFXStop);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudFXStopAll);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudFXStopId);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudFXPanSetAll);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudFXPanSet);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudFadeCreate);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudStateRefresh);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudFadeProc);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudBankChangeCheck);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudInit);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudFXFadeOut);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudFXPauseAll);

INCLUDE_ASM("asm/nonmatchings/objmain", HuAudFXResumeAll);

INCLUDE_ASM("asm/nonmatchings/objmain", omVideoModeRequest);

INCLUDE_ASM("asm/nonmatchings/objmain", omBufferSizeRequest);

INCLUDE_ASM("asm/nonmatchings/objmain", HuPadStateCopy);

INCLUDE_ASM("asm/nonmatchings/objmain", omVibrate);