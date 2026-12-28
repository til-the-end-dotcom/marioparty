#include "common.h"
#include "engine/process.h"

void sMBWinInputExec(s32, u8); //defined differently between some files?
void func_800F66B4_HappeningSpaceEternalStar(void);
void func_800F6824_HappeningSpaceEternalStar(void);
void func_800F68C0_HappeningSpaceEternalStar(void);
void func_800F67E0_HappeningSpaceEternalStar(omObjData* arg0);
void func_800F6898_HappeningSpaceEternalStar(void);
void func_800F6960_HappeningSpaceEternalStar(void);
void func_800F6794_HappeningSpaceEternalStar(void);

Vec3f D_800F6990_HappeningSpaceEternalStar = {0.0f, 0.0f, 1320.0f};
s32 D_800F699C_HappeningSpaceEternalStar[] = { 0x00000004, 0x000A0068, 0x000A006A, 0x000A006C, 0x000A006B };

//bss
extern u8 D_800F69B0_HappeningSpaceEternalStar;
extern Object* D_800F69B4_HappeningSpaceEternalStar;


void func_800F65E0_HappeningSpaceEternalStar(void) {
    D_800F69B0_HappeningSpaceEternalStar = GwSystem.curPlayerIndex;
    omInitObjMan(0x32, 0x32);
    func_800F68C0_HappeningSpaceEternalStar();
    func_800F6824_HappeningSpaceEternalStar();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(func_800F66B4_HappeningSpaceEternalStar, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, &func_800F67E0_HappeningSpaceEternalStar);
    SetFadeInTypeAndTime(4, 0x10);
}

void func_800F66B4_HappeningSpaceEternalStar(void) {
    s32 textWindowID;

    MBMusicFadeDown();
    HuPrcSleep(0x10);
    PlaySound(0x46A);
    HuPrcSleep(0xA);
    textWindowID = CreateTextWindow(0x50, 0x3C, 0xF, 3);
    LoadStringIntoWindow(textWindowID, (void*)0x208, -1, -1);
    HuWinMesSpeedSet(textWindowID, 0);
    ShowTextWindow(textWindowID);
    sMBWinInputExec(textWindowID, D_800F69B0_HappeningSpaceEternalStar);
    HideTextWindow(textWindowID);
    PlaySound(0x71);
    MBMotionShiftSetQuick(D_800F69B4_HappeningSpaceEternalStar, 2, 0);
    HuPrcSleep(0x1E);
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();  
    }
}

void func_800F6794_HappeningSpaceEternalStar(void) {
    if (WipeStatGet() == 0) {
        func_800F6960_HappeningSpaceEternalStar();
        func_800F6898_HappeningSpaceEternalStar();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

void func_800F67E0_HappeningSpaceEternalStar(omObjData* arg0) {
    if (omSysExitReq != 0) {
        InitFadeOut(4, 0x10);
        arg0->func_ptr = &func_800F6794_HappeningSpaceEternalStar;
    }
}

void func_800F6824_HappeningSpaceEternalStar(void) {
    MBModelInit();
    MBMotionEndShiftInit();
    D_800F69B4_HappeningSpaceEternalStar = MBModelCreate(6, &D_800F699C_HappeningSpaceEternalStar);
    D_800F69B4_HappeningSpaceEternalStar->coords.x = D_800F6990_HappeningSpaceEternalStar.x;
    D_800F69B4_HappeningSpaceEternalStar->coords.y = D_800F6990_HappeningSpaceEternalStar.y;
    D_800F69B4_HappeningSpaceEternalStar->coords.z = D_800F6990_HappeningSpaceEternalStar.z;
    D_800F69B4_HappeningSpaceEternalStar->xScale = D_800F69B4_HappeningSpaceEternalStar->yScale = D_800F69B4_HappeningSpaceEternalStar->zScale = 1.5f;
}

void func_800F6898_HappeningSpaceEternalStar(void) {
    MBModelKill(D_800F69B4_HappeningSpaceEternalStar);
    MBMotionEndShiftClose();
}

void func_800F68C0_HappeningSpaceEternalStar(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(0x46);
}

void func_800F6960_HappeningSpaceEternalStar(void) {
    MBBackKill();
    MBBackClose();
}
