// Board scene on Eternal Star: Bowser sends everybody back to the start, because a player landed on a Happening Space.
#include "common.h"
#include "engine/process.h"

void sMBWinInputExec(s32 winId, s32 playerNo); //defined differently between some files?
void happeningSpaceEternalStar_Main(void);
void happeningSpaceEternalStar_ModelInit(void);
void happeningSpaceEternalStar_BackInit(void);
void happeningSpaceEternalStar_ExitCheck(omObjData* obj);
void happeningSpaceEternalStar_ModelKill(void);
void happeningSpaceEternalStar_BackKill(void);
void happeningSpaceEternalStar_ExitWait(void);

Vec3f happeningSpaceEternalStar_BowserPos = {0.0f, 0.0f, 1320.0f};
// motion files: how many, then their numbers
s32 happeningSpaceEternalStar_BowserMotions[] = { 0x00000004, 0x000A0068, 0x000A006A, 0x000A006C, 0x000A006B };

//bss
extern u8 happeningSpaceEternalStar_PlayerNo; // the player of this scene
extern Object* happeningSpaceEternalStar_BowserModel;

// Overlay entry: sets up the scene.
void happeningSpaceEternalStar_OvlEntry(void) {
    happeningSpaceEternalStar_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(0x32, 0x32);
    happeningSpaceEternalStar_BackInit();
    happeningSpaceEternalStar_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(happeningSpaceEternalStar_Main, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, &happeningSpaceEternalStar_ExitCheck);
    SetFadeInTypeAndTime(4, 0x10);
}

// The scene itself: Bowser says it and jumps.
void happeningSpaceEternalStar_Main(void) {
    s32 winId;

    MBMusicFadeDown();
    HuPrcSleep(0x10);
    PlaySound(0x46A);
    HuPrcSleep(0xA);
    winId = CreateTextWindow(0x50, 0x3C, 0xF, 3);
    LoadStringIntoWindow(winId, (void*)0x208, -1, -1);
    HuWinMesSpeedSet(winId, 0);
    ShowTextWindow(winId);
    sMBWinInputExec(winId, happeningSpaceEternalStar_PlayerNo);
    HideTextWindow(winId);
    PlaySound(0x71);
    MBMotionShiftSetQuick(happeningSpaceEternalStar_BowserModel, 2, 0);
    HuPrcSleep(0x1E);
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();  
    }
}

// Closes the scene after the fade out and returns to the board.
void happeningSpaceEternalStar_ExitWait(void) {
    if (WipeStatGet() == 0) {
        happeningSpaceEternalStar_BackKill();
        happeningSpaceEternalStar_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Starts the fade out when the scene has ended.
void happeningSpaceEternalStar_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(4, 0x10);
        obj->func_ptr = &happeningSpaceEternalStar_ExitWait;
    }
}

// Creates the models of the scene.
void happeningSpaceEternalStar_ModelInit(void) {
    MBModelInit();
    MBMotionEndShiftInit();
    happeningSpaceEternalStar_BowserModel = MBModelCreate(6, &happeningSpaceEternalStar_BowserMotions);
    happeningSpaceEternalStar_BowserModel->coords.x = happeningSpaceEternalStar_BowserPos.x;
    happeningSpaceEternalStar_BowserModel->coords.y = happeningSpaceEternalStar_BowserPos.y;
    happeningSpaceEternalStar_BowserModel->coords.z = happeningSpaceEternalStar_BowserPos.z;
    happeningSpaceEternalStar_BowserModel->xScale = happeningSpaceEternalStar_BowserModel->yScale = happeningSpaceEternalStar_BowserModel->zScale = 1.5f;
}

// Removes the models of the scene.
void happeningSpaceEternalStar_ModelKill(void) {
    MBModelKill(happeningSpaceEternalStar_BowserModel);
    MBMotionEndShiftClose();
}

// Sets up the camera and loads the background picture.
void happeningSpaceEternalStar_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(0x46);
}

// Removes the background picture.
void happeningSpaceEternalStar_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
