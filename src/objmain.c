// The object manager (om): objects, groups and processes of an overlay, the change to another overlay, the pause, and the layer for music and sound effects (HuAud).
// Mario Party 2: objmain.c, 7AA60.c, 79F90.c. Mario Party 3: objmain.c, audio.c.

#include "common.h"
#include "engine/process.h"
#include "game/object.h"
#include "objmain.h"
#include "hu_aud.h"

extern s16 HuAudFXGroupChannel[];

s16 HuSndSePlayPlayer(s32 seNo, s32 playerNo);
s32 HuSndSeGroupGet(s16);
void omAddMember(u16, omObjData*);
void omInsertObj(omObjData*);

void omSetObjPrio(omObjData *obj, s16 prio);

typedef struct {
    u16 next_idx;
    u16 max_objs;
    u16 num_objs;
    u16 *next;
    omObjData **objs;
} omObjGroup;

extern omObjGroup omgroup[];

omObjData *omGetGroupMember(s16 group, u16 idx);

void omSetGroupFlagBit(s16 group, u32 stat);

void omSetMemberFlagBit(s16 group, u16 idx, s32 flags);

extern omObjData *omDBGSysKeyObj;

#define HUAUD_STAT_FADEOUT 0x8

void HuAudSeqMasterVolSet(s8 vol);
void HuSndMusMasterVolSet(s8 vol);

void HuAudFXVolSet(s16 channel, s8 vol);
extern s16 HuAudFXVolTbl[];
void HuSndSeVolSet(s16 voiceNo, s8 vol);

void HuAudFXPitchSet(s32 channel, s32 pitch);
void HuSndSePitchSet(s16 voiceNo, s16 pitch);

void omVideoModeRequest(s32);
extern u16 omOvlChangeDelay;
extern u8 omVideoModeReq;

void omBufferSizeRequest(s16 vtxBufNum, s16 gfxBufNum, s16 mtxBufNum);
extern u16 HuGfxVtxBufNum;
extern u16 HuGfxBufNum;
extern u16 HuGfxMtxBufNum;

void HuPadStateCopy(void);
extern s8 omPadStkX[];
extern s8 omPadStkY[];
extern s8 ContStkY[];
extern u16 omPadBtn[];
extern u16 ContBtn[];
extern u16 omPadBtnDown[];
extern s16 omPadBtnRep[];
extern u16 HuPadBtnRep[];

enum PlayerFlags {
    PLAYER_IS_CPU = 1,
    PLAYER_UNK_04 = 4 // an event changes the size of the player's model on the board
};

void omVibrate(s16 player, s16 duration, s16 off, s16 on);
void RepeatVibrator(s16 contId, s16 onTime, s16 offTime, s16 duration);

void omDelObj(omObjData *obj);
void omDelMember(omObjData *obj);

void omSystemKeyCheckSetup(void);
void omSystemKeyCheck(omObjData *obj);

#define OM_GROUP_MAX 10

void omDestroyObjMan(void);
extern omObjData *HuAudFadeObj;

void omPrcSetStat(Process *prc, s32 stat);

void omPrcResetStatBit(Process *prc, s32 stat);

void omMakeGroup(u16 group, u16 max_objs);

#define PRC_STAT_PAUSE 0x1 // does not run

void omResetStatBit(omObjData *obj, u16 stat);
void ResetVibrator(s16 contId);

void omPracticeQuitCreate(void);
extern omObjData *omPracticeQuitObj;
void omPracticeQuitUpdate(omObjData *obj);
extern s32 omExitDelayTime;

#define HUAUD_STAT_PLAY 0x2

#define HUAUD_STAT_STOP 0x1

void HuSndMusTempoSet(s16 tempo);

void HuSndSeStop(s16 voiceNo);

s16 HuAudFXStopId(s16 seId);
s32 HuSndSeVoiceSearch(s16 seNo);

void HuAudStateRefresh(void);

void GMesClose(void);
void Hu3DModelAllKill(void);
void Hu3DGridKillAll(void);
void espClose(void);
void HmfSprClose(void);

typedef struct OutViewWork {
    f32 rot;
    f32 x;
    f32 z;
    f32 fov;
    f32 len;
    f32 dist;
} OutViewWork;
extern OutViewWork omOutViewDataSingle;
extern OutViewWork omOutViewData[];
extern s32 omovl;
extern u8 omVideoModeCur;
typedef struct OvlReverb {
    u8 type;
    u8 amount;
} OvlReverb;
extern u8 omReverbWaitTimer;
extern Vec CRotM[];
extern Vec CenterM[];
extern f32 CZoomM[];
void func_800F65E0(void);

void omOutViewMulti(omObjData *object);

void omOutView(omObjData *object);

void omMain(void);
s16 pfWinCreate(s32 left, s32 top, s32 right, s32 bottom, s32 color);
void Hu3DReset(void);
extern void *HuGfxFrameBufTbl[3];
void Hu3DInit(void *allocFunc, void *freeFunc, u16 vtxBufNum, u16 gfxBufNum, u16 mtxBufNum, u8 frameNum);
void Hu3DFrameBufferSwap(void);
void Hu3DFrameBufferClear(u32 colorBuffer, u32 depthBuffer);
extern u8 omSysPauseEnableFlag;
void espInit(void);
void OvlLoad(s32 overlayIndex);
s32 HuGetPadInserted(s16 padNum);

#define DBGPAUSE_OPEN 0x1

#define DBGPAUSE_LIGHT 0x4 // the light settings are open

enum {
    DBGMENU_CANCEL,
    DBGMENU_RESET,
    DBGMENU_LIGHT,
    DBGMENU_INFO,
    DBGMENU_MUS_STOP,
    DBGMENU_SE_STOP,
    DBGMENU_MAX
};

typedef struct {
    /* 0x00 */ u8 disabled;
    /* 0x01 */ u8 x;
    /* 0x02 */ u8 y;
    /* 0x03 */ u8 color;
    /* 0x04 */ u8 selColor;
    /* 0x08 */ char *name;
} omDebugMenuItem;

typedef struct HuDebugBorder {
    u8 r; // red
    u8 g; // green
    u8 b; // blue
    s8 rSpeed; // red speed
    s8 gSpeed; // green speed
    s8 bSpeed; // blue speed
    u8 rMax; // red max
    u8 gMax; // green max
    u8 bMax; // blue max
    u8 rMin; // red min
    u8 gMin; // green min
    u8 bMin; // blue min
} HuDebugBorder;

void omDBGSystemKeyCheck(omObjData *obj);
void saftyFrameFlashSet(s8 rSpeed, s8 gSpeed, s8 bSpeed, s8 rMax, u8 gMax, u8 bMax, u8 rMin, u8 gMin, u8 bMin);
void saftyFrameFlashReset(void);
extern HuDebugBorder saftyFrameColor;
void saftyFrameReset(void);
void Hu3DLightDbgCreate(void);
void pfWinClose(s16 winNum);
extern s16 omDbgMenuWinNo;
extern s16 omDbgMenuWinNo2;
void Hu3DLightDbgKill(void);
void saftyFrameSet(u8 r, u8 g, u8 b);

#define REVERB_AMOUNT_DEFAULT 20

s16 HuSndMusPlay(s16);
void HuAudFadeProc(void);
s32 HuSndSeStateGet(s16);
Addr*HuSndSettingsGet();

// Reverb of each minigame.
OvlReverb omMgReverbTbl[] = {
    { 0, 20 },
    { 2, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 1, 20 },
    { 1, 20 },
    { 0, 20 },
    { 1, 20 },
    { 1, 20 },
    { 0, 20 },
    { 1, 20 },
    { 0, 20 },
    { 2, 20 },
    { 1, 20 },
    { 1, 20 },
    { 2, 20 },
    { 0, 20 },
    { 1, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 1, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 1, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 2, 20 },
    { 0, 20 },
    { 2, 20 },
    { 0, 20 },
    { 0, 20 },
    { 2, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 1, 20 },
    { 0, 20 },
    { 1, 20 },
    { 1, 20 },
    { 1, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 }
};

// Reverb of each board.
OvlReverb omBoardReverbTbl[] = {
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 },
    { 1, 20 },
    { 0, 20 },
    { 1, 20 },
    { 1, 20 },
    { 0, 20 },
    { 0, 20 },
    { 0, 20 }
};

// HmfPauseF from before the debug menu.
u8 omPauseHmfSave = 0;
s32 omOvlPrev = 999;
u16 omDbgMgOvl = 65535; // last overlay before the debug menu, its cursor starts there
s16 omDbgSeqPlayNo = 0; // next minigame of the debug overlay that plays them all in turn
u8 omDbgMgMode = 0; // MODE in the debug menu
u16 omdispinfo = 0;
u16 HuAudSeqEnableF = 1;
u16 HuAudFXEnableF = 1;
u8 omOvlKillWaitCnt = 0;
s16 omovlevtno = -1;
u16 omovlstat = 0;
s16 omovlhisidx = -1;
s16 D_800C5980 = 0; // Unused in the game.
u8 omOvlChangeF = 1;
omObjData *omobjall = NULL;
s16 omPrcNum = 0;
s16 omPrcUsedNum = 0;
s16 omPrcNextIdx = 0;
HuOmPrcEntry *omPrcStatTbl = NULL;
s16 omVideoModeChangeF = 0;
s16 HuAudSeqMusId = -1;
u16 HuAudStat = 1;
s16 omReverbTypeNext = 0;
u16 omReverbType = 0;
s16 HuAudBankNext = 1;
u16 HuAudBank = 1;
u8 omSndResetWaitF = 0;
s8 omReverbAmount = 0;
u8 omAudVolRestoreF = 1;
s16 omDbgWinNo = -1;

CharacterFile CharFileNoTbl[] = {
    { 0, 0, 1 << 16, 159, 158, 1.0f },
    { 1, 0, 2 << 16, 159, 158, 1.0f },
    { 2, 0, 6 << 16, 159, 158, 1.0f },
    { 3, 0, 3 << 16, 159, 158, 0.9f },
    { 4, 0, 4 << 16, 159, 158, 0.8f },
    { 5, 0, 5 << 16, 159, 158, 0.7f }
};

u8 omSndCloseDelay = 0;
u8 omSndCloseStat = 0;

// Set up the object, group and process tables for a new overlay.
void omInitObjMan(s32 maxObjects, s32 maxProcesses) {
    s16 count;
    s32 i;
    omObjData *obj;
    HuOmPrcEntry *process;

    ommaxobjs = maxObjects;
    omnumobjs = 0;
    omnextidx = 0;
    omobjlast = -1;
    omobjfirst = -1;
    omDBGSysKeyObj = NULL;
    omSysExitReq = 0;
    omAllPauseF = 0;
    if (omobjall != NULL) {
        HuMemFreeAllWithTag(OM_OBJ_TAG);
    }
    omobjall = HuMemAllocTag(ommaxobjs * sizeof(omObjData), OM_OBJ_TAG);
    for (i = 0; i < ommaxobjs; i++) {
        obj = &omobjall[i];
        obj->stat = 1;
        obj->next = -1;
        obj->prev = -1;
        obj->prio = -1;
        obj->signals = 0;
        obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
        obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->motion = NULL;
        obj->model = NULL;
        obj->data = NULL;
        obj->func_ptr = NULL;
        obj->next_idx = i + 1;
        obj->mtncnt = 0;
        obj->motion = NULL;
    }
    for (i = 0; i < 10; i++) {
        omgroup[i].max_objs = 0;
        omgroup[i].num_objs = 0;
        omgroup[i].next_idx = 0;
        omgroup[i].objs = NULL;
        omgroup[i].next = NULL;
    }
    count = maxProcesses + 2;
    omPrcNum = count;
    omPrcUsedNum = 0;
    omPrcNextIdx = 0;
    omPrcStatTbl = HuMemAllocTag(count * sizeof(HuOmPrcEntry), OM_OBJ_TAG);
    for (i = 0; i < omPrcNum; i++) {
        process = &omPrcStatTbl[i];
        process->stat = 1;
        process->next = i + 1;
        process->processInstance = NULL;
        process->destructor = NULL;
    }
    HuAudFadeObj = NULL;
}

// Free every object, group and process.
void omDestroyObjMan(void) {
    omObjData *obj;
    HuOmPrcEntry *prcInfo;
    s32 i;

    omobjlast = -1;

    for (i = 0; i < ommaxobjs; i++) {
        obj = &omobjall[i];
        if (obj->stat == OM_STAT_FREE) {
            continue;
        }
        if (obj->model != NULL) {
            HuMemFree(obj->model);
        }
        if (obj->motion != NULL) {
            HuMemFree(obj->motion);
        }
        if (obj->data != NULL) {
            HuMemFree(obj->data);
        }
    }

    HuMemFree(omobjall);
    omobjall = NULL;

    for (i = 0; i < OM_GROUP_MAX; i++) {
        if (omgroup[i].max_objs != 0) {
            if (omgroup[i].objs != NULL) {
                HuMemFree(omgroup[i].objs);
                omgroup[i].objs = NULL;
            }
            if (omgroup[i].next != NULL) {
                HuMemFree(omgroup[i].next);
                omgroup[i].next = NULL;
            }
            omgroup[i].max_objs = 0;
        }
    }
    for (i = 0; i < omPrcNum; i++) {
        prcInfo = &omPrcStatTbl[i];
        if (prcInfo->stat != OM_STAT_FREE) {
            HuPrcDestructorSet2(prcInfo->processInstance, prcInfo->destructor);
            HuPrcKill(prcInfo->processInstance);
        }
    }

    omPrcNum = 0;
    omPrcUsedNum = 0;
    HuMemFree(omPrcStatTbl);
    omPrcStatTbl = NULL;
    HuMemFreeAllWithTag(OM_OBJ_TAG);
    HuAudFadeObj = 0;
}

// Make an object with room for models and motions, in a group if group >= 0.
omObjData* omAddObj(s16 prio, u16 mdlcnt, u16 mtncnt, s16 group, void* func) {
    omObjData* object;

    if (omnumobjs == ommaxobjs) {
        return NULL;
    }

    object = &omobjall[omnextidx];
    object->next_idx_alloc = omnextidx;
    object->prio = prio;
    omInsertObj(object);

    if (mdlcnt != 0) {
        object->model = HuMemAllocTag(mdlcnt * sizeof(s16), OM_OBJ_TAG);
        object->mdlcnt = mdlcnt;
    } else {
        object->model = NULL;
        object->mdlcnt = 0;
    }

    if (mtncnt != 0) {
        object->motion = HuMemAllocTag(mtncnt * sizeof(s16), OM_OBJ_TAG);
        object->mtncnt = mtncnt;
    } else {
        object->motion = NULL;
        object->mtncnt = 0;
    }

    if (group >= 0) {
        omAddMember(group, object);
    } else {
        object->group = group;
        object->group_idx = 0;
    }

    object->stat = 4;
    object->signals = 0;
    object->func_ptr = func;
    object->work[0] = object->work[1] = object->work[2] = object->work[3] = 0;

    omnextidx = object->next_idx;
    omnumobjs++;

    return object;
}

// Change an object's priority and re-sort it.
void omSetObjPrio(omObjData *obj, s16 prio) {
    obj->prio = prio;

    if (omobjlast != omobjfirst) {
        if (obj->next >= 0) {
            omobjall[obj->next].prev = obj->prev;
        }
        if (obj->prev >= 0) {
            omobjall[obj->prev].next = obj->next;
        }

        if (obj->prev < 0) {
            omobjfirst = omobjall[obj->next].next_idx_alloc;
        }
        if (obj->next < 0) {
            omobjlast = omobjall[obj->prev].next_idx_alloc;
        }

        omInsertObj(obj);
    }
}

// Put an object into the run list, kept sorted by priority.
void omInsertObj(omObjData *obj) {
    s16 next_idx_alloc;
    s16 prio;
    s16 obj_idx;
    omObjData *obj_new;
    s16 prev_idx;

    next_idx_alloc = obj->next_idx_alloc;
    prio = obj->prio;

    if (omobjfirst == -1) {
        obj->prev = -1;
        obj->next = -1;
        omobjfirst = next_idx_alloc;
        omobjlast = next_idx_alloc;
        return;
    }
    for (obj_idx = omobjfirst; obj_idx != -1; obj_idx = obj_new->next) {
        obj_new = &omobjall[obj_idx];
        if (obj_new->prio <= prio) {
            break;
        }
        prev_idx = obj_idx;
    }
    if (obj_idx != -1) {
        obj->prev = obj_new->prev;
        obj->next = obj_idx;
        if (obj_new->prev != -1) {
            omobjall[obj_new->prev].next = next_idx_alloc;
        } else {
            omobjfirst = next_idx_alloc;
        }
        obj_new->prev = next_idx_alloc;
    } else {
        obj->next = -1;
        obj->prev = prev_idx;
        obj_new->next = next_idx_alloc;
        omobjlast = next_idx_alloc;
    }
}

// Delete an object and return its slot to the free list.
void omDelObj(omObjData *obj) {
    u16 idx = obj->next_idx_alloc;

    if (omnumobjs != 0) {
        omnumobjs--;

        if (obj->group >= 0) {
            omDelMember(obj);
        }
        if (obj->motion != NULL) {
            HuMemFree(obj->motion);
            obj->motion = NULL;
        }
        if (obj->model != NULL) {
            HuMemFree(obj->model);
            obj->model = NULL;
        }
        if (obj->data != NULL) {
            HuMemFree(obj->data);
            obj->data = NULL;
        }

        obj->stat = OM_STAT_FREE;

        if (obj->next >= 0) {
            omobjall[obj->next].prev = obj->prev;
        }

        if (obj->prev < 0 || (omobjall[obj->prev].next = obj->next, obj->prev < 0)) {
            omobjfirst = omobjall[obj->next].next_idx_alloc;
        }
        if (obj->next < 0) {
            omobjlast = omobjall[obj->prev].next_idx_alloc;
        }

        obj->next_idx = omnextidx;
        omnextidx = idx;
    }
}

// Replace an object's stat.
void omSetStat(s16 *obj, s16 stat) {
    *obj = stat;
}

// Set stat bits of an object.
void omSetStatBit(omObjData *obj, s32 stat) {
    obj->stat |= stat;
}

// Clear stat bits of an object.
void omResetStatBit(omObjData *obj, u16 stat) {
    obj->stat &= ~stat;
}

// Replace the stat of a managed process.
void omPrcSetStat(Process *prc, s32 stat) {
    omPrcStatTbl[prc->dtor_idx].stat = stat;
}

// Set stat bits of a managed process.
void omPrcSetStatBit(Process *prc, s32 stat) {
    omPrcStatTbl[prc->dtor_idx].stat |= stat;
}

// Clear stat bits of a managed process.
void omPrcResetStatBit(Process *prc, s32 stat) {
    omPrcStatTbl[prc->dtor_idx].stat &= ~stat;
}

// Set object position.
void omSetTra(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
}

// Set object rotation.
void omSetRot(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->rot.x = x;
    obj->rot.y = y;
    obj->rot.z = z;
}

// Set object scale.
void omSetSca(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->scale.x = x;
    obj->scale.y = y;
    obj->scale.z = z;
}

// Create (or recreate) an object group with room for max_objs members.
void omMakeGroup(u16 group, u16 max_objs) {
    omObjGroup *grp = &omgroup[group];
    s32 i;

    if (grp->objs != NULL) {
        HuMemFree(grp->objs);
    }
    if (grp->next != NULL) {
        HuMemFree(grp->next);
    }

    grp->next_idx = 0;
    grp->max_objs = max_objs;
    grp->num_objs = 0;
    grp->objs = HuMemAllocTag(max_objs * sizeof(omObjData *), 31000);
    grp->next = HuMemAllocTag(max_objs * sizeof(u16), 31000);

    for (i = 0; i < max_objs; i++) {
        grp->objs[i] = NULL;
        grp->next[i] = i + 1;
    }
}

// Add an object to a group, if there is room.
void omAddMember(u16 group, omObjData *obj) {
    omObjGroup *group_ptr = &omgroup[group];

    if (group_ptr->num_objs != group_ptr->max_objs) {
        obj->group = group;
        obj->group_idx = group_ptr->next_idx;
        group_ptr->objs[group_ptr->next_idx] = obj;
        group_ptr->next_idx = group_ptr->next[group_ptr->next_idx];
        ++group_ptr->num_objs;
    }
}

// Remove an object from its group.
void omDelMember(omObjData *obj) {
    omObjGroup *grp;

    if (obj->group != -1) {
        grp = &omgroup[obj->group];
        grp->objs[(u16)obj->group_idx] = NULL;
        grp->next[(u16)obj->group_idx] = grp->next_idx;
        grp->next_idx = obj->group_idx;
        obj->group = -1;
        grp->num_objs--;
    }
}

// Member array of a group.
omObjData **omGetGroupMemberList(s16 group) {
    return omgroup[group].objs;
}

// One member of a group.
omObjData *omGetGroupMember(s16 group, u16 idx) {
    return omgroup[group].objs[idx];
}

// Set signal bits in every member of a group.
void omSetGroupFlagBit(s16 group, u32 stat) {
    omObjGroup *grp = &omgroup[group];
    s32 i;

    for (i = 0; i < grp->max_objs; i++) {
        if (grp->objs[i] != NULL) {
            grp->objs[i]->signals |= stat;
        }
    }
}

// Set signal bits in one group member.
void omSetMemberFlagBit(s16 group, u16 idx, s32 flags) {
    omgroup[group].objs[idx]->signals |= flags;
}

// Set an object's signal bits.
void omSetObjFlagBit(omObjData *obj, s32 bits) {
    obj->signals |= bits;
}

// Start a process that the object manager tracks, so it ends with the overlay.
Process* omAddPrcObj(void (*func)(), u16 priority, s32 stack_size, s32 extra_data_size) {
    HuOmPrcEntry* info;
    Process* process;
    s16 prevIdx;
    
    if (omPrcUsedNum != omPrcNum) {
        prevIdx = omPrcNextIdx;
        info = &omPrcStatTbl[omPrcNextIdx];
        info->stat = 4;
        omPrcNextIdx = info->next;
        process = HuPrcCreate(*func, priority, stack_size, extra_data_size);
        info->processInstance = process;
        process->dtor_idx = prevIdx;
        HuPrcDestructorSet2(info->processInstance, &omDestroyPrcObj);
        info->destructor = 0;
        omPrcUsedNum++;
        return info->processInstance;
    } else {
        return NULL;
    }
}

// As omAddPrcObj, but the new process is a child of parent.
Process* omAddChildPrcObj(process_func func, u16 priority, s32 stack_size, s32 extra_data_size, Process* parent) {
    HuOmPrcEntry* prcInfo;
    Process* process;
    s16 prevIdx;
    
    if (omPrcUsedNum != omPrcNum) {
        prevIdx = omPrcNextIdx;
        prcInfo = &omPrcStatTbl[omPrcNextIdx];
        prcInfo->stat = 4;
        omPrcNextIdx = prcInfo->next;
        process = HuPrcChildCreate(func, priority, stack_size, extra_data_size, parent);
        prcInfo->processInstance = process;
        process->dtor_idx = prevIdx;
        HuPrcDestructorSet2(prcInfo->processInstance, omDestroyPrcObj);
        prcInfo->destructor = 0;
        omPrcUsedNum++;
        return prcInfo->processInstance;
    }
    
    return NULL;
}

// Kill a process, or the current one if prc is NULL.
// Mario Party 2: omDelPrcObj
s32 EndProcess(Process* prc) {
    if (prc != NULL) {
        return HuPrcKill(prc);
    }
    
    if (HuPrcKill(HuPrcCurrentGet()) == 0) {
        HuPrcVSleep();
    }
    
    return -1;
}

// Destructor of managed processes: run the user's destructor and free the entry.
void omDestroyPrcObj(void) {
    Process* prc = HuPrcCurrentGet();
    HuOmPrcEntry* info = &omPrcStatTbl[prc->dtor_idx];
    
    if (info->destructor != 0) {
        (info->destructor)();
    }
    
    info->stat = 1;
    info->next = omPrcNextIdx;
    omPrcNextIdx = prc->dtor_idx;
    omPrcUsedNum--;
}

// Set the destructor of the current process.
void omPrcSetDestructor(s32 unused, void (*destructorFunc)()) {
    HuOmPrcEntry* info = &omPrcStatTbl[HuPrcCurrentGet()->dtor_idx];
    info->destructor = destructorFunc;
}

// Free the entries of processes that have ended.
void omPrcDeadFree(void) {
    HuOmPrcEntry* entry = omPrcStatTbl;
    s32 i;
    
    for (i = 0; i < omPrcNum; i++) {
        if ((entry->stat & 4) && (entry->processInstance->exec_mode == EXEC_PROCESS_DEAD)) {
            entry->stat = 1;
            entry->next = omPrcNextIdx;
            omPrcNextIdx = i;
            omPrcUsedNum--;
        }
        entry++;
    }
}

// Go to another overlay, remembering it so that omOvlReturnEx can come back.
s32 omOvlCallEx(s32 overlayID, s16 event, u16 stat) {
    omOvlHisData* history;
    s32 ret;

    if (omovlhisidx < ARRAY_COUNT(omovlhis)) {
        history = &omovlhis[++omovlhisidx];
        history->overlayID = overlayID;
        history->event = event;
        history->stat = stat;
        omOvlGotoEx(overlayID, event, stat);
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}

// Go back level entries in the overlay history.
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

// Request a switch to another overlay. omMain carries it out. stat bits pick the video mode, the buffer sizes and the reverb of the sound effects.
void omOvlGotoEx(s32 overlayID, s16 event, u16 stat) {
    u8 reverbType;
    u8 reverbAmount;
    u8 *reverb;
    s32 defaultReverbF;

    if ((omovl != 0x83) && (omovl != 0x7A)) {
        omOvlPrev = omovl;
    }

    omOvlChangeF = 1;
    omovl = overlayID;
    omovlevtno = event;
    omovlstat = stat;
    omOvlChangeDelay = 0;

    if (stat & OM_OVLSTAT_FRAMEBUF_2 && omVideoModeCur != 2) {
        omVideoModeRequest(2);
    } else if (stat & OM_OVLSTAT_FRAMEBUF_3 && (omVideoModeCur != 3)) {
        omVideoModeRequest(3);
    }

    if ((stat & OM_OVLSTAT_LARGE_BUF) && (HuGfxVtxBufNum != 0x1000 || (HuGfxBufNum != 0x2004) || (HuGfxMtxBufNum != 0x180))) {
        omBufferSizeRequest(0x1000, 0x2004, 0x180);
    } else if ((stat & OM_OVLSTAT_BOARD) && (HuGfxVtxBufNum != 0x800 || (HuGfxBufNum != 0x1000) || (HuGfxMtxBufNum != 0x180))) {
        omBufferSizeRequest(0x800, 0x1000, 0x180);
    } else if (stat & OM_OVLSTAT_MINIGAME && (HuGfxVtxBufNum != 0x1000 || (HuGfxBufNum != 0x2004) || (HuGfxMtxBufNum != 0x180))) {
        omBufferSizeRequest(0x1000, 0x2004, 0x180);
    }

    if (!(stat & 0x1000)) {
        if (stat & OM_OVLSTAT_BOARD) {
            if (overlayID == 1) {
                reverb = &omMgReverbTbl[1].type;
                reverbType = *reverb++;
                reverbAmount = *reverb;
                defaultReverbF = stat & OM_OVLSTAT_REVERB_1;
            } else {
                reverbType = omBoardReverbTbl[GwSystem.curBoardIndex].type;
                reverbAmount = omBoardReverbTbl[GwSystem.curBoardIndex].amount;
                defaultReverbF = stat & OM_OVLSTAT_REVERB_1;
            }
        } else if (stat & OM_OVLSTAT_MINIGAME) {
            reverbType = 0;
            if ((overlayID == 0x6F) || (overlayID == 0x7B)) {
                reverbAmount = REVERB_AMOUNT_DEFAULT;
                defaultReverbF = stat & OM_OVLSTAT_REVERB_1;
            } else {
                reverbType = omMgReverbTbl[GwSystem.mgNo].type;
                reverbAmount = omMgReverbTbl[GwSystem.mgNo].amount;
                defaultReverbF = stat & OM_OVLSTAT_REVERB_1;
            }
        } else {
            reverbType = 0;
            reverbAmount = REVERB_AMOUNT_DEFAULT;
            defaultReverbF = stat & OM_OVLSTAT_REVERB_1;
        }

        if (defaultReverbF) {
            reverbType = 0;
            reverbAmount = REVERB_AMOUNT_DEFAULT;
        } else if (stat & OM_OVLSTAT_REVERB_2) {
            reverbType = 1;
            reverbAmount = REVERB_AMOUNT_DEFAULT;
        } else if (stat & OM_OVLSTAT_REVERB_3) {
            reverbType = 2;
            reverbAmount = REVERB_AMOUNT_DEFAULT;
        } else if (stat & OM_OVLSTAT_REVERB_4) {
            reverbType = 3;
            reverbAmount = REVERB_AMOUNT_DEFAULT;
        }

        omReverbAmount = reverbAmount;
        omReverbTypeNext = reverbType & 0xFF;
    }

    if (
        (overlayID == 0x67) ||
        (overlayID == 0x68) ||
        (overlayID == 0x66) ||
        (overlayID == 0x81) ||
        (overlayID == 0x61) ||
        (overlayID == 0x41) ||
        (overlayID == 0x64) ||
        (overlayID == 0x63)) {
        HuAudBankNext = 1;
        return;
    }
    HuAudBankNext = 0;
}

// Edit an entry of the overlay history.
void omOvlHisChg(s16 level, s32 overlay, s16 event, s16 stat) {
    s32 ovlhisIndex = omovlhisidx - level;
    omOvlHisData* history;
    
    if (ovlhisIndex >= 0) {
        history = &omovlhis[ovlhisIndex];
        history->overlayID = overlay;
        history->event = event;
        history->stat = stat;
    }
}

// Tear down the current overlay: models, sprites, objects and processes.
void omOvlKill(void) {
    omOvlKillWaitCnt = 4;
    GMesClose();
    Hu3DModelAllKill();
    Hu3DGridKillAll();
    omDestroyObjMan();
    espClose();
    HmfSprClose();
    Hu3DBackClearSet(1);
}

void HuGfxFrameBufferSet(void **pool, u16 size, u16 segment);

s32 HuAudBankChangeCheck(void);

void HuAudFXStopAll(void);

s32 HuSndClose();

void HuAudInit(void);

void MakeTempHeap(void* ptr, u32 size);

void HuAudFXPanSetAll(s32 pan);

void HuSndSeFxMixSetAll(s8 fxMix);

s32 HuMemHeapAllocPermSizeGet(void);

s32 HuMemUsedMemoryBlockGetPerm(void);

// Main loop step. Finish a pending overlay change in stages (video mode, sound, heaps, lights, then the overlay's entry function), otherwise run every object.
void omMain(void) {
    omObjData *obj;
    s16 profile;
    s16 objIdx;
    s32 i;
    s32 size;

    // Free memory, overlay, objects and processes for the debug menu.
    if (omdispinfo != 0) {
        fontcolor = 0xE;
        size = HuMemHeapAllocPermSizeGet();
        sprintf(pfStrBuf, "%8lX(%ld)", size, HuMemUsedMemoryBlockGetPerm());
        print8(0x10, 0x18, pfStrBuf);
        sprintf(pfStrBuf, "OVL:%d(%ld<%ld)", omovlhisidx, omovl, omOvlPrev);
        print8(0x18, 0x20, pfStrBuf);
        sprintf(pfStrBuf, "OBJ:%d/%d", omnumobjs, ommaxobjs);
        print8(0x18, 0x28, pfStrBuf);
        sprintf(pfStrBuf, "PRC:%d/%d", omPrcUsedNum, omPrcNum);
        print8(0x18, 0x30, pfStrBuf);
        sprintf(pfStrBuf, "%02X", HuAudStat);
        print8(0x70, 0x30, pfStrBuf);
        if (omDbgWinNo == -1) {
            omDbgWinNo = pfWinCreate(0xE, 0x16, 0x82, 0x3A, 0xFF70);
        }
    }
    HuPadStateCopy();
    HuAudStateRefresh();
    // Change to the next overlay. Every step that needs time returns, and the next frame goes on from there.
    if (omOvlChangeF != 0) {
        if (HuAudStat & HUAUD_STAT_FADEOUT) {
            omAudVolRestoreF = 1;
            if (!(HuAudStat & HUAUD_STAT_STOP)) {
                if (omOvlKillWaitCnt != 0) {
                    omOvlKillWaitCnt--;
                }
                return;
            }
        }
        if (omOvlKillWaitCnt == 0) {
            if (omVideoModeChangeF == 1) {
                if (omOvlChangeDelay == 4) {
                    Hu3DReset();
                }
                if (omOvlChangeDelay != 0) {
                    omOvlChangeDelay--;
                    return;
                }
                omVideoModeCur = omVideoModeReq;
                HuGfxFrameBufferSet(HuGfxFrameBufTbl, omVideoModeReq, 2);
                Hu3DInit(HuMemDirectMalloc, HuMemDirectFree, HuGfxVtxBufNum, HuGfxBufNum, HuGfxMtxBufNum, omVideoModeReq);
                Hu3DFrameBufferSwap();
                Hu3DFrameBufferClear(0x02000000, 0x3D0800);
                InitCameras(1);
            }
            omVideoModeChangeF = 0;
            if (omSndResetWaitF == 0) {
                if (omSndCloseDelay != 0) {
                    if (--omSndCloseDelay == 0) {
                        omSndCloseStat = 1;
                    }
                    return;
                }
                omReverbWaitTimer = 0;
                if ((u16)HuAudBankChangeCheck() == 1) {
                    HuAudSeqStop();
                    HuAudFXStopAll();
                    if (omSndCloseStat == 0) {
                        omSndCloseDelay = 5;
                        return;
                    }
                    if (omSndCloseStat != 1 || HuSndClose() != 0) {
                        return;
                    }
                    omReverbWaitTimer = 1;
                    omSndResetWaitF = 1;
                    return;
                }
            } else {
                if (--omReverbWaitTimer != 0) {
                    return;
                }
                HuAudInit();
                omReverbType = omReverbTypeNext;
                HuAudBank = HuAudBankNext;
                omSndResetWaitF = 0;
                omSndCloseStat = 0;
            }
            // The old overlay is gone: set everything back and start the new one.
            MakeTempHeap((void *)0x80120000, 0x20000);
            for (i = 0; i < 4; i++) {
                ResetVibrator(i);
            }
            if (omovl != 0x83) {
                omDbgMgOvl = omovl;
            }
            omSysPauseEnableFlag = 0;
            espInit();
            omOvlChangeF = 0;
            OvlLoad(omovl);
            HmfLightInit();
            Hu3DMatColScale = 1.0f;
            Hu3DAmbColScale = 1.0f;
            HmfLightMaxSet(3);
            HmfLightColorSet(0, 0xFF, 0xFF, 0xFF);
            HmfLightColorSet(1, 0x40, 0x40, 0x60);
            HmfLightDirSet(1, -100.0f, 100.0f, 100.0f);
            HmfLightColorSet(2, 0x20, 0x20, 0x20);
            HmfLightDirSet(2, 100.0f, 100.0f, 100.0f);
            HmfLightColorSet(3, 0, 0, 0);
            HmfLightDirSet(3, 100.0f, 100.0f, 100.0f);
            Hu3DBGColorSet(0, 0, 0);
            Hu3DBackClearSet(1);
            Hu3DClipRatioSet(1);
            HuAudFXStopAll();
            if (omAudVolRestoreF == 1) {
                HuAudSeqMasterVolSet(0x7F);
                HuAudFXVolSetAll(0x7F);
            }
            HuAudFXPanSetAll(0x40);
            HuSndSeFxMixSetAll(omReverbAmount);
            omAudVolRestoreF = 0;
            func_800F65E0();
            for (i = 0; i < 4; i++) {
                if (HuGetPadInserted(i) != 0) {
                    ContBtnTrg[i] = 0;
                }
            }
            if (omOvlChangeF != 0) {
                omOvlKill();
                omOvlKillWaitCnt = 0;
                return;
            }
        } else {
            omOvlKillWaitCnt--;
            return;
        }
    }
    profile = HuProfGfxSampleStart(0, 0, 0xFF);
    // Run the objects.
    for (objIdx = omobjlast; objIdx != -1; objIdx = obj->prev) {
        obj = &omobjall[objIdx];
        if (!(obj->stat & 3)) {
            if (obj->func_ptr != NULL && !(obj->stat & 0x58)) {
                ((omObjFunc)obj->func_ptr)(obj);
            }
            if (obj->model != NULL && *obj->model != -1) {
                Hu3DModelPosSet(*obj->model, obj->trans.x, obj->trans.y, obj->trans.z);
                Hu3DModelRotSet(*obj->model, obj->rot.x, obj->rot.y, obj->rot.z);
                Hu3DModelScaleSet(*obj->model, obj->scale.x, obj->scale.y, obj->scale.z);
            }
        }
    }
    HuProfGfxSampleEnd(profile);
    if (omOvlChangeF != 0) {
        omOvlKill();
    }
}

// Moved to the camera code in Mario Party 2
void omOutView(omObjData *object) {
    Vec pos, at, up;
    f32 rot_x = CRot.x;
    f32 rot_y = CRot.y;

    pos.x = Center.x + sindf(rot_y) * cosdf(rot_x) * CZoom;
    pos.y = Center.y + -sindf(rot_x) * CZoom;
    pos.z = Center.z + cosdf(rot_y) * cosdf(rot_x) * CZoom;
    at.x = Center.x;
    at.y = Center.y;
    at.z = Center.z;
    up.x = sindf(rot_y) * sindf(rot_x);
    up.y = cosdf(rot_x);
    up.z = cosdf(rot_y) * sindf(rot_x);
    omOutViewDataSingle.x = pos.x;
    omOutViewDataSingle.z = pos.z;
    omOutViewDataSingle.rot = CRot.y;
    omOutViewDataSingle.fov = gCameraList->fov;
    omOutViewDataSingle.len = 20000.0f;
    omOutViewDataSingle.dist = 10000.0f;
    Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
    Hu3DCamUpdateMtx(0);
}

// Object function: the same for each camera in split screen, work[0] cameras.
void omOutViewMulti(omObjData *object) {
    Vec pos, at, up;
    f32 rot_x;
    f32 rot_y;
    u8 i;

    for (i = 0; i < object->work[0]; i++) {
        rot_x = CRotM[i].x;
        rot_y = CRotM[i].y;
        pos.x = CenterM[i].x + sindf(rot_y) * cosdf(rot_x) * CZoomM[i];
        pos.y = CenterM[i].y + -sindf(rot_x) * CZoomM[i];
        pos.z = CenterM[i].z + cosdf(rot_y) * cosdf(rot_x) * CZoomM[i];
        at.x = CenterM[i].x;
        at.y = CenterM[i].y;
        at.z = CenterM[i].z;
        up.x = sindf(rot_y) * sindf(rot_x);
        up.y = cosdf(rot_x);
        up.z = cosdf(rot_y) * sindf(rot_x);
        omOutViewData[i].x = pos.x;
        omOutViewData[i].z = pos.z;
        omOutViewData[i].rot = CRotM[i].y;
        omOutViewData[i].fov = gCameraList[i].fov;
        omOutViewData[i].len = 20000.0f;
        omOutViewData[i].dist = 10000.0f;
        Hu3DCamSetPositionOrientation(i, &pos, &at, &up);
        Hu3DCamUpdateMtx(i);
    }
}

// Create the object that runs the minigame pause.
// Mario Party 2: omSysPauseCreate
void omSystemKeyCheckSetup(void) {
    omObjData *obj;

    obj = omAddObj(0x7FD9, 0, 0, -1, omSystemKeyCheck);
    omDBGSysKeyObj = obj;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = 0;
}

omDebugMenuItem omDbgMenuTbl[] = {
    { 0, 132, 112, 6, 14, " CANCEL" },
    { 0, 132, 120, 6, 14, " RESET " },
    { 0, 132, 128, 6, 14, " LIGHT " },
    { 0, 132, 136, 6, 14, " INFO  " },
    { 0, 132, 144, 6, 14, " MUSSTP" },
    { 0, 132, 152, 6, 14, " SE STP" }
};

void HuSndMusResume(s16 time);

void HuAudFXResumeAll(void);

void HuSndMusPause(void);

void HuAudFXPauseAll(s16 frames);

// Unused in the game: a debug menu ("- PAUSE -") that stops everything and offers settings for tests. L opens and closes it.
// Mario Party 2: omDebugPauseProc
void omDBGSystemKeyCheck(omObjData *obj) {
    u8 pad;
    s32 i;
    s32 j;
    u8 close = FALSE;

    if (obj->work[0] & DBGPAUSE_OPEN) {
        pad = obj->work[1];
        if (!(obj->work[0] & DBGPAUSE_LIGHT)) {
            sprintf(pfStrBuf, "- PAUSE -");
            fontcolor = 4;
            print8(0x7D, 0x61, pfStrBuf);
            fontcolor = 0xC;
            print8(0x7C, 0x60, pfStrBuf);
            for (i = 0; i < DBGMENU_MAX; i++) {
                sprintf(pfStrBuf, omDbgMenuTbl[i].name);
                if (i == obj->work[2]) {
                    fontcolor = omDbgMenuTbl[i].color;
                    print8(omDbgMenuTbl[i].x + 1, omDbgMenuTbl[i].y + 1, pfStrBuf);
                    fontcolor = omDbgMenuTbl[i].selColor;
                    print8(omDbgMenuTbl[i].x, omDbgMenuTbl[i].y, pfStrBuf);
                } else {
                    fontcolor = 0;
                    print8(omDbgMenuTbl[i].x + 1, omDbgMenuTbl[i].y + 1, pfStrBuf);
                    fontcolor = omDbgMenuTbl[i].color;
                    print8(omDbgMenuTbl[i].x, omDbgMenuTbl[i].y, pfStrBuf);
                }
            }
            sprintf(pfStrBuf, ">");
            fontcolor = 8;
            print8(omDbgMenuTbl[obj->work[2]].x + 1, omDbgMenuTbl[obj->work[2]].y + 1, pfStrBuf);
            fontcolor = 0xF;
            print8(omDbgMenuTbl[obj->work[2]].x, omDbgMenuTbl[obj->work[2]].y, pfStrBuf);
            if (omPadBtnDown[pad] & D_JPAD) {
                PlaySound(245);
                do {
                    if (++obj->work[2] >= DBGMENU_MAX) {
                        obj->work[2] = 0;
                    }
                } while (omDbgMenuTbl[obj->work[2]].disabled == 1);
            } else if (omPadBtnDown[pad] & U_JPAD) {
                PlaySound(245);
                do {
                    if ((s8)--obj->work[2] < 0) {
                        obj->work[2] = DBGMENU_MAX - 1;
                    }
                } while (omDbgMenuTbl[obj->work[2]].disabled == 1);
            } else if (omPadBtnDown[pad] & U_CBUTTONS) {
                obj->work[0] ^= 8;
                if (obj->work[0] & 8) {
                    saftyFrameFlashSet(1, 1, -1, 0x60, 0x80, 0xFF, 0, 0, 0x64);
                } else {
                    saftyFrameFlashReset();
                    saftyFrameColor.r = saftyFrameColor.g = 0;
                    saftyFrameColor.b = 0x90;
                }
            } else if (omPadBtnDown[pad] & D_CBUTTONS) {
                obj->work[0] ^= 0x20;
                if (obj->work[0] & 0x20) {
                    saftyFrameColor.g = 0xFF;
                } else {
                    saftyFrameColor.g = 0;
                }
            } else if (omPadBtnDown[pad] & L_CBUTTONS) {
                obj->work[0] ^= 0x10;
                if (obj->work[0] & 0x10) {
                    saftyFrameColor.r = 0xFF;
                } else {
                    saftyFrameColor.r = 0;
                }
            } else if (omPadBtnDown[pad] & R_CBUTTONS) {
                obj->work[0] ^= 0x40;
                if (obj->work[0] & 0x40) {
                    saftyFrameColor.b = 0xFF;
                } else {
                    saftyFrameColor.b = 0;
                }
            } else if (omPadBtnDown[pad] & A_BUTTON) {
                omPadBtnDown[pad] = 0;
                PlaySound(246);
                switch (obj->work[2]) {
                    case DBGMENU_CANCEL:
                        omPadBtnDown[pad] |= L_TRIG;
                        break;
                    case DBGMENU_RESET:
                        omSysExitReq = 1;
                        omPadBtnDown[pad] |= L_TRIG;
                        if (omDBGSysKeyObj->work[0] & 1) {
                            omDBGSysKeyObj->work[0] &= ~1;
                            HuWinAllKill();
                        }
                        break;
                    case DBGMENU_LIGHT:
                        pfWinCloseAll();
                        omdispinfo = 0;
                        omDbgWinNo = -1;
                        saftyFrameReset();
                        obj->work[0] |= DBGPAUSE_LIGHT;
                        Hu3DLightDbgCreate();
                        break;
                    case DBGMENU_INFO:
                        if ((omdispinfo ^= 1) == 0) {
                            pfWinClose(omDbgWinNo);
                            omDbgWinNo = -1;
                        }
                        break;
                    case DBGMENU_MUS_STOP:
                        if ((HuAudSeqEnableF ^= 1) == 0) {
                            HuAudSeqStop();
                        }
                        break;
                    case DBGMENU_SE_STOP:
                        if ((HuAudFXEnableF ^= 1) == 0) {
                            HuAudFXStopAll();
                        }
                        break;
                }
            }
        }
        if (omPadBtnDown[pad] & L_TRIG) {
            close = TRUE;
            obj->work[0] &= ~DBGPAUSE_LIGHT;
        }
        if (omOvlChangeF == 1) {
            close = TRUE;
        }
        if (close == TRUE) {
            obj->work[0] &= ~DBGPAUSE_OPEN;
            if (!(omDBGSysKeyObj->work[0] & 1)) {
                HmfPauseF = omPauseHmfSave;
                for (j = 0; j < ommaxobjs; j++) {
                    if (!(omobjall[j].stat & (OM_STAT_FREE | OM_STAT_NO_PAUSE))) {
                        omResetStatBit(&omobjall[j], OM_STAT_PAUSE);
                    }
                }
                for (j = 0; j < omPrcNum; j++) {
                    if (!(omPrcStatTbl[j].stat & (OM_STAT_FREE | OM_STAT_NO_PAUSE))) {
                        omPrcResetStatBit(omPrcStatTbl[j].processInstance, OM_STAT_PAUSE);
                        if (!(omPrcStatTbl[j].stat & OM_STAT_ALL_PAUSE)) {
                            omPrcStatTbl[j].processInstance->stat &= ~PRC_STAT_PAUSE;
                        }
                    }
                }
                HuSndMusResume(0);
                HuAudFXResumeAll();
                if (HuAudStat & HUAUD_STAT_FADEOUT) {
                    HuAudStat &= ~HUAUD_STAT_FADEOUT;
                }
                for (i = 0; i < 4; i++) {
                    ResetVibrator(i);
                }
            }
            pfWinClose(omDbgMenuWinNo);
            pfWinClose(omDbgMenuWinNo2);
            saftyFrameReset();
            Hu3DLightDbgKill();
        }
    } else if (WipeStatGet() != 1 && omOvlChangeF != 1) {
        for (i = 0; i < 4; i++) {
            if (HuGetPadInserted(i) && (omPadBtnDown[i] & L_TRIG) && !((omPadBtn[i] | omPadBtnDown[i]) & R_TRIG)) {
                omPauseHmfSave = HmfPauseF;
                HmfPauseF = 1;
                obj->work[0] = DBGPAUSE_OPEN;
                obj->work[1] = i;
                for (j = 0; j < ommaxobjs; j++) {
                    if (!(omobjall[j].stat & (OM_STAT_FREE | OM_STAT_NO_PAUSE))) {
                        omSetStatBit(&omobjall[j], OM_STAT_PAUSE);
                    }
                }
                for (j = 0; j < omPrcNum; j++) {
                    if (!(omPrcStatTbl[j].stat & (OM_STAT_FREE | OM_STAT_NO_PAUSE))) {
                        omPrcSetStatBit(omPrcStatTbl[j].processInstance, OM_STAT_PAUSE);
                        omPrcStatTbl[j].processInstance->stat |= PRC_STAT_PAUSE;
                    }
                }
                omDbgMenuWinNo = pfWinCreate(0x78, 0x60, 0xD0, 0xA8, 0x40FF);
                omDbgMenuWinNo2 = pfWinCreate(0x74, 0x5C, 0xCC, 0xA4, 0x90FF);
                saftyFrameSet(0, 0, 0x90);
                HuSndMusPause();
                HuAudFXPauseAll(4);
                return;
            }
        }
    }
}

void GamePauseEnd(void);

void GamePauseStart(void);

// Minigame pause: Start freezes objects and processes and shows the pause windows.
// Mario Party 2: omSysPauseProc
void omSystemKeyCheck(omObjData *obj) {
    s32 i;

    if (omSysPauseEnableFlag == 0) {
        if (obj->work[0] & 1) {
            if (pauseInfoDispF != 0 && ((omPadBtnDown[obj->work[1]] & 0x1000) || omOvlChangeF == 1)) {
                HmfPauseF = 0;
                obj->work[0] &= ~1;
                for (i = 0; i < ommaxobjs; i++) {
                    if (!(omobjall[i].stat & 0x21)) {
                        omResetStatBit(&omobjall[i], 0x10);
                    }
                }
                for (i = 0; i < omPrcNum; i++) {
                    if (!(omPrcStatTbl[i].stat & 0x21)) {
                        omPrcResetStatBit(omPrcStatTbl[i].processInstance, 0x10);
                        if (!(omPrcStatTbl[i].stat & 0x40)) {
                            omPrcStatTbl[i].processInstance->stat &= ~1;
                        }
                    }
                }
                for (i = 0; i < 4; i++) {
                    ResetVibrator(i);
                }
                HuWinAllKill();
                GamePauseEnd();
                HuSndMusResume(0);
                HuAudFXResumeAll();
                if (HuAudStat & HUAUD_STAT_FADEOUT) {
                    HuAudStat &= ~8;
                }
            }
        } else if (WipeStatGet() != 1 && omOvlChangeF != 1 && (omovlstat & OM_OVLSTAT_MINIGAME)) {
            for (i = 0; i < 4; i++) {
                if (HuGetPadInserted(i) != 0 && (omPadBtnDown[i] & 0x1000)) {
                    pauseInfoDispF = 0;
                    HmfPauseF = 1;
                    obj->work[0] = 1;
                    obj->work[1] = i;
                    for (i = 0; i < ommaxobjs; i++) {
                        if (!(omobjall[i].stat & 0x21)) {
                            omSetStatBit(&omobjall[i], 0x10);
                        }
                    }
                    for (i = 0; i < omPrcNum; i++) {
                        if (!(omPrcStatTbl[i].stat & 0x21)) {
                            omPrcSetStatBit(omPrcStatTbl[i].processInstance, 0x10);
                            omPrcStatTbl[i].processInstance->stat |= 1;
                        }
                    }
                    HuWinInit();
                    GamePauseStart();
                    HuSndMusPause();
                    HuAudFXPauseAll(4);
                    for (i = 0; i < 4; i++) {
                        ResetVibrator(i);
                    }
                    break;
                }
            }
        }
    }
}

// True while the game is paused.
u16 omPauseChk(void) {
    if (omDBGSysKeyObj == NULL) {
        return 0;
    }
    return omDBGSysKeyObj->work[0] & 1;
}

// Freeze all objects and processes, except those with OM_STAT_NO_ALL_PAUSE.
s32 omAllPause(void) {
    s32 i;

    if (WipeStatGet() == 1 || omOvlChangeF == 1) {
        return 0;
    }
    omAllPauseF = 1;
    for (i = 0; i < ommaxobjs; i++) {
        if (!(omobjall[i].stat & (OM_STAT_FREE | OM_STAT_NO_ALL_PAUSE))) {
            omSetStatBit(&omobjall[i], OM_STAT_ALL_PAUSE);
        }
    }
    for (i = 0; i < omPrcNum; i++) {
        if (!(omPrcStatTbl[i].stat & (OM_STAT_FREE | OM_STAT_NO_ALL_PAUSE))) {
            omPrcSetStatBit(omPrcStatTbl[i].processInstance, OM_STAT_ALL_PAUSE);
            omPrcStatTbl[i].processInstance->stat |= PRC_STAT_PAUSE;
        }
    }
    for (i = 0; i < 4; i++) {
        ResetVibrator(i);
    }
    return 1;
}

// Undo omAllPause.
void omAllResume(void) {
    s32 i;

    omAllPauseF = 0;
    for (i = 0; i < ommaxobjs; i++) {
        if (!(omobjall[i].stat & (OM_STAT_FREE | OM_STAT_NO_ALL_PAUSE))) {
            omResetStatBit(&omobjall[i], OM_STAT_ALL_PAUSE);
        }
    }
    for (i = 0; i < omPrcNum; i++) {
        if (!(omPrcStatTbl[i].stat & (OM_STAT_FREE | OM_STAT_NO_ALL_PAUSE))) {
            omPrcResetStatBit(omPrcStatTbl[i].processInstance, OM_STAT_ALL_PAUSE);
            if (!(omPrcStatTbl[i].stat & OM_STAT_PAUSE)) {
                omPrcStatTbl[i].processInstance->stat &= ~PRC_STAT_PAUSE;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        ResetVibrator(i);
    }
}

// Creates the object that ends the practice after some time
void omPracticeQuitCreate(void) {
    omPracticeQuitObj = omAddObj(0x7FD8, 0, 0, -1, omPracticeQuitUpdate);
    omSetStatBit(omPracticeQuitObj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    *OM_GET_WORK_PTR(omPracticeQuitObj, u32) = omExitDelayTime;
}

// Counts the time of the practice down
void omPracticeQuitUpdate(omObjData *obj) {
    u32 *timer = OM_GET_WORK_PTR(obj, u32);

    if (*timer == 0) {
        omSysExitReq = 1;
        return;
    }
    *timer -= 1;
}

void HuAudFadeCreate(void);

// Sets up the standard objects that an overlay asks for in its stat bits. Also clears the minigame coins.
void omSysObjInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        GW_PLAYER *player = &GwPlayer[i];

        player->coins_mg = 0;
    }
    if (omovlstat & OM_OVLSTAT_PAUSE) {
        omSystemKeyCheckSetup();
        if (omovlstat & OM_OVLSTAT_MINIGAME) {
            omSysPauseEnableFlag = 1;
        }
    }
    if (omovlstat & OM_OVLSTAT_PRACTICE_QUIT) {
        omPracticeQuitCreate();
    }
    HuAudFadeCreate();
}

// Starts music, unless it is already playing or music is switched off.
s16 PlayMusic(s32 musNo) {
    if (HuAudSeqEnableF == 0) {
        return 0;
    }
    if (HuAudSeqMusId == (s16) musNo) {
        return 0;
    }
    HuAudSeqMusId = musNo;
    HuAudStat = (HuAudStat | 2) & 0xFFF6;
    return HuSndMusPlay(musNo);
}

void HuSndMusStop(void);

// Stops the main music.
void HuAudSeqStop(void) {
    HuAudSeqMusId = -1;
    HuSndMusStop();
    HuAudStat &= ~(HUAUD_STAT_PLAY | HUAUD_STAT_FADEOUT);
    HuAudStat |= HUAUD_STAT_STOP;
}

// Fades the music out and stops it.
void HuAudSeqFadeOut(s32 speed) {
    HuAudSeqMusId = -1;
    HuSndMusFadeOut(speed);
    HuAudStat |= HUAUD_STAT_FADEOUT;
}

void HuSndMusVolSet(s8 vol);

// Sets the music volume.
void HuAudSeqVolSet(s32 vol) {
    HuSndMusVolSet(vol);
}

// Sets the volume applied to all sequences and cancels their fade outs.
void HuAudSeqMasterVolSet(s8 vol) {
    HuSndMusMasterVolSet(vol);
    HuAudStat &= ~HUAUD_STAT_FADEOUT;
}

// Sets the tempo of the music.
void HuAudSeqTempoSet(s16 bpm) {
    HuSndMusTempoSet(bpm);
}

// Tempo of the music.
s16 HuAudSeqTempoGet(void) {
    return HuSndMusTempoGet();
}

s16 HuSndSePlay(s16 seNo);

// Plays a sound effect. Returns the channel it got. Only one sound of a group starts in each frame.
s32 PlaySound(s32 seNo) {
    s32 group;

    if (HuAudFXEnableF == 0) {
        return 0;
    }
    group = HuSndSeGroupGet(seNo);
    if (group > 0) {
        if (*(&HuAudFXGroupChannel[group]) == -1) {
            *(&HuAudFXGroupChannel[group]) = HuSndSePlay(seNo);
        }
        return HuAudFXGroupChannel[group];
    }
    return HuSndSePlay(seNo);
}

// Sets one channel's volume and remembers it.
void HuAudFXVolSet(s16 channel, s8 vol) {
    HuAudFXVolTbl[channel] = vol;
    HuSndSeVolSet(channel, vol);
}

void HuAudFXFadeOut(s16 channel, s16 frames);

// Fades out and stops every sound effect.
void HuAudFXAllFadeOut(s32 frames) {
    s32 i;

    i = 0;
    if (HuAudFadeObj != NULL) {
        do {
            HuAudFXFadeOut(i, frames);
            i++;
        } while (i < 0xD);
    }
}

void HuSndSeMasterVolSet(s8 vol);

// Sets the volume of all sound effects.
void HuAudFXVolSetAll(s8 vol) {
    s32 i;

    for (i = 0; i < 0xD; i++) {
        HuAudFXVolTbl[i] = vol;
    }
    HuSndSeMasterVolSet(vol);
}

// Changes the pitch of a channel.
void HuAudFXPitchSet(s32 channel, s32 pitch) {
    HuSndSePitchSet(channel, pitch);
}

// Plays the version of a sound for a character. The sounds follow seNo in character order.
s16 CharFXPlay(s16 seNo, u8 charNo) {
    s16 seId;
    s16 group;

    if (HuAudFXEnableF == 0) {
        return 0;
    }
    group = HuSndSeGroupGet(seId = seNo + charNo);
    if (group > 0) {
        if (HuAudFXGroupChannel[group] == -1) {
            HuAudFXGroupChannel[group] = HuSndSePlay(seId);
        }
        return HuAudFXGroupChannel[group];
    }
    return HuSndSePlay(seNo + charNo);
}

// Plays a sound effect on the channel of a player.
s16 HuAudFXPlayPlayerChecked(s16 seNo, s16 playerNo) {
    s16 group;

    if (HuAudFXEnableF == 0) {
        return 0;
    }

    group = HuSndSeGroupGet(seNo);

    if (group > 0) {
        if (HuAudFXGroupChannel[group] == -1) {
            HuAudFXGroupChannel[group] = HuSndSePlayPlayer(seNo, playerNo);
        }
        return HuAudFXGroupChannel[group];
    } else {
        return HuSndSePlayPlayer(seNo, playerNo);
    }
}

// Plays the version of a sound for a player's character, on the channel of the player.
s16 CharFXPlayPlayer(s16 seNo, s16 playerNo) {
    s16 group;

    if (HuAudFXEnableF == 0) {
        return 0;
    }
    seNo += GwPlayer[playerNo].character;
    group = HuSndSeGroupGet(seNo);
    if (group > 0) {
        if (HuAudFXGroupChannel[group] == -1) {
            HuAudFXGroupChannel[group] = HuSndSePlayPlayer(seNo, playerNo);
        }
        return HuAudFXGroupChannel[group];
    }
    return HuSndSePlayPlayer(seNo, playerNo);
}

// Stops one channel.
void HuAudFXStop(s16 channel) {
    HuSndSeStop(channel);
}

void HuSndSeStopAll(void);

// Stops every channel.
void HuAudFXStopAll(void) {
    HuSndSeStopAll();
}

// Stops the channel playing a sound. Returns the channel, or -1.
s16 HuAudFXStopId(s16 seId) {
    s32 ret = HuSndSeVoiceSearch(seId);

    if ((s16)ret != -1) {
        HuSndSeStop(ret);
    }
    return ret;
}

void HuSndSePanSetAll(u8 pan);

// Sets the pan of all sound effects. 64 is the middle.
void HuAudFXPanSetAll(s32 pan) {
    HuSndSePanSetAll(pan & 0xFF);
}

void HuSndSePanSet(s16 voiceNo, u8 pan);

// Sets the pan of one channel.
void HuAudFXPanSet(s16 channel, s32 pan) {
    HuSndSePanSet(channel, pan & 0xFF);
}

// Creates the object that runs the fades of the sound effects.
void HuAudFadeCreate(void) {
    HuSndFadeWork *work;
    s32 i;

    HuAudFadeObj = omAddObj(0x7FD8, 0, 0, -1, HuAudFadeProc);
    HuAudFadeObj->data = HuMemAllocTag(sizeof(HuSndFadeWork), OM_OBJ_TAG);
    omSetStatBit(HuAudFadeObj, 0xA0);
    work = HuAudFadeObj->data;
    for (i = 0; i < 13; i++) {
        work->flags[i] = 0;
    }
}

s32 HuSndMusStateGet(void);

// Updates the music status bits from the state of the main music.
void HuAudStateRefresh(void) {
    s32 i;

    for (i = 0; i < 6; i++) {
        HuAudFXGroupChannel[i] = -1;
    }
    switch (HuSndMusStateGet()) {
        case 0:
            HuAudStat |= HUAUD_STAT_STOP;
            HuAudStat &= ~(HUAUD_STAT_PLAY | HUAUD_STAT_FADEOUT);
            break;
        case 2:
            break;
        case 3:
            break;
    }
}

// Object function: steps the fades of the sound effect channels: fades of a pause (flags 2 and 4) and fades out (flag 1).
void HuAudFadeProc(void) {
    HuSndFadeWork *work = HuAudFadeObj->data;
    s16 i;
    u8 flags;
    s32 busy;

    for (i = 0; i < 13; i++) {
        flags = work->flags[i];
        busy = HuSndSeStateGet(i);
        if (flags & 2) {
            if (busy == 0) {
                work->flags[i] &= ~5;
            } else if (flags & 4) {
                work->holdVol[i] -= work->holdStep[i];
                if (work->holdVol[i] <= 0.0f) {
                    work->holdVol[i] = 0.0f;
                    HuSndSeVolSet(i, 0);
                    work->flags[i] &= ~4;
                } else {
                    HuSndSeVolSet(i, work->holdVol[i]);
                }
            }
        } else if (work->flags[i] & 1) {
            if (busy == 0) {
                work->flags[i] &= ~1;
            } else {
                work->fadeVol[i] -= work->fadeStep[i];
                if (work->fadeVol[i] <= 0.0f) {
                    work->fadeVol[i] = 0.0f;
                    HuSndSeVolSet(i, 0);
                    HuSndSeStop(i);
                    work->flags[i] &= ~1;
                } else {
                    HuSndSeVolSet(i, work->fadeVol[i]);
                }
            }
        }
    }
}

// 1 if the overlay needs another reverb or another set of sounds than the one that is loaded.
s32 HuAudBankChangeCheck(void) {
    u16 changeF;

    changeF = omReverbTypeNext != (s16) omReverbType;
    if (HuAudBankNext != (s16) HuAudBank) {
        changeF = 1;
    }
    return changeF & 0xFFFF;
}

void HuSndSeRomSet(u8 (*arg0)[], s32 arg1, s32 arg2, s32 arg3);

void HuSndMusRomSet(s32 musStart, s32 musEnd, s32 bankStart, s32 bankEnd, s32 waveStart);

s32 HuSndStart();

void HuSndMonoSet(s32 monoF);

// Starts the sound driver with the music and sound files for the overlay, in stereo or mono.
void HuAudInit(void) {
    HuAudSettings *work = HuSndSettingsGet();

    work->fxType = omReverbTypeNext + 20;
    if (HuAudBankNext == 0) {
        work->numDmaBuffers = 0x20;
        HuSndSeRomSet(audio_sbf0_ROM_START, 0, 0, 0);
        HuSndMusRomSet(audio_mbf0_ROM_START, audio_mbf1_ROM_START, 0, 0, 0);
    } else {
        work->numDmaBuffers = 0x2D;
        HuSndSeRomSet(audio_sbf1_ROM_START, 0, 0, 0);
        HuSndMusRomSet(audio_mbf1_ROM_START, audio_sbf0_ROM_START, 0, 0, 0);
    }
    HuSndStart();
    if (_CheckFlag(FLAG_STEREO) != 0) {
        HuSndMonoSet(0);
    } else {
        HuSndMonoSet(1);
    }
}

// Starts fading one channel out over the given frames; it is stopped at the end. The fade itself runs in HuAudFadeProc.
void HuAudFXFadeOut(s16 channel, s16 frames) {
    HuSndFadeWork *work;

    if (HuAudFadeObj != NULL && HuSndSeStateGet(channel) != 0) {
        work = HuAudFadeObj->data;
        work->flags[channel] |= 1;
        work->fadeVol[channel] = HuAudFXVolTbl[channel];
        work->fadeStep[channel] = (f32) HuAudFXVolTbl[channel] / frames;
    }
}

// Fades every channel to silence over the given frames without stopping it.
void HuAudFXPauseAll(s16 frames) {
    HuSndFadeWork *work;
    s32 i;

    if (HuAudFadeObj != NULL) {
        work = HuAudFadeObj->data;
        for (i = 0; i < 13; i++) {
            work->flags[i] |= 6;
            if (work->flags[i] & 1) {
                work->holdVol[i] = work->fadeVol[i];
                work->holdStep[i] = work->fadeVol[i] / frames;
            } else {
                work->holdVol[i] = HuAudFXVolTbl[i];
                work->holdStep[i] = (f32) HuAudFXVolTbl[i] / frames;
            }
        }
    }
}

// Cancels HuAudFXPauseAll and restores the channel volumes.
void HuAudFXResumeAll(void) {
    HuSndFadeWork *work;
    s32 i;
    s16 vol;

    if (HuAudFadeObj != NULL) {
        work = HuAudFadeObj->data;
        for (i = 0; i < 13; i++) {
            u8 flags = work->flags[i];

            work->flags[i] = flags & 0xF9;
            if (flags & 1) {
                vol = work->fadeVol[i];
            } else {
                vol = HuAudFXVolTbl[i];
            }
            HuSndSeVolSet(i, vol);
        }
    }
}

// Request a change of video mode before the next overlay starts.
void omVideoModeRequest(s32 videoMode) {
    omVideoModeChangeF = 1;
    omOvlChangeDelay = 4;
    omVideoModeReq = videoMode;
}

// Request new graphics buffer sizes before the next overlay starts.
void omBufferSizeRequest(s16 vtxBufNum, s16 gfxBufNum, s16 mtxBufNum) {
    HuGfxVtxBufNum = vtxBufNum;
    HuGfxBufNum = gfxBufNum;
    HuGfxMtxBufNum = mtxBufNum;
    omVideoModeChangeF = 1;
    omOvlChangeDelay = 4;
}

// Copies each controller's stick position and button state, so the whole frame sees the same input.
void HuPadStateCopy(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        omPadStkX[i] = ContStkX[i];
        omPadStkY[i] = ContStkY[i];
        omPadBtn[i] = ContBtn[i];
        omPadBtnDown[i] = ContBtnTrg[i];
        omPadBtnRep[i] = HuPadBtnRep[i];
    }
}

// Rumbles a human player's controller. CPU players are skipped.
void omVibrate(s16 player, s16 duration, s16 off, s16 on) {
    if (!(GwPlayer[player].flags & PLAYER_IS_CPU)) {
        RepeatVibrator(GwPlayer[player].port, duration, off, on);
    }
}
