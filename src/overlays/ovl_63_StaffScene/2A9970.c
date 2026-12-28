// The staff list at the end of the game: the star takes off, flies over the maps, shows the staff and leaves.
// This file runs the four scenes.

#include "common.h"
#include "2A9970.h"

void staffScene_CameraInit(void);
extern s32 D_800FE2F0_StaffScene;
extern s8 omSysPauseEnableFlag;
s32 HuGetPadInserted(s16 arg0);
void staffScene_Main(void);
void staffScene_ExitWatch(omObjData *arg0);
extern u16 omovlstat;
// omovlstat from before the scene.
extern u16 staffScene_PadFlagSave;

void HmfAnimKillAll(void);
void MBTexAnimSlotInit(void);
void MBSprSlotInit(void);

// Starts the overlay: sets up the systems and creates the objects.
void staffScene_OvlEntry(void) {
    s32 i;

    omSysPauseEnableFlag = 1;
    staffScene_PadFlagSave = omovlstat;
    omovlstat &= 0xFFEF;
    InitCameras(1);
    Hu3DAnimInit(1);
    HmfSprInit(0x19);
    omInitObjMan(0x10, 0x18);
    omSysObjInit();
    HuWinInit();
    staffScene_CameraInit();
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 100.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightColorSet(3, 0, 0, 0);
    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) != 0) {
            break;
        }
    }
    D_800FE2F0_StaffScene = 0;
    staffScene_SkipF = 0;
    omAddPrcObj(staffScene_Main, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, staffScene_ExitWatch);
}

// Plays the scenes of SceneTbl one after another.
void staffScene_Main(void) {
    void (**func)(void);

    MBModelInit();
    MBTexAnimSlotInit();
    MBMotionEndShiftInit();
    MBSprSlotInit();
    func = staffScene_SceneTbl;
    while (*func != NULL) {
        (*func++)();
    }
    omSysExitReq = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Frees everything and goes on when the fade is over.
void staffScene_ExitMain(void) {
    if ((staffScene_SkipF == 0) || (WipeStatGet() == 0)) {
        HuWinAllKill();
        MBBackKill();
        MBBackClose();
        omovlstat = staffScene_PadFlagSave;
        HmfAnimKillAll();
        omOvlReturnEx(1);
    }
}

// Start on any controller skips the staff list.
void staffScene_ExitWatch(omObjData *obj) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) != 0 && (ContBtnTrg[i] & 0x1000)) {
            staffScene_SkipF = omSysExitReq = 1;
            break;
        }
    }
    if (omSysExitReq != 0) {
        if (staffScene_SkipF != 0) {
            WipeColorSet(0, 0, 0);
            InitFadeOut(0, 0x14);
            HuAudSeqFadeOut(0x14);
            HuAudSeqFadeOut(0x28);
        }
        obj->func_ptr = staffScene_ExitMain;
    }
}
