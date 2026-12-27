// Board scene on Bowser's Magma Mountain: a dice block decides which of two roads the player takes.
#include "common.h"
#include "295450.h"

void bowserVisitMagmaMountain_ModelKill(void);
void bowserVisitMagmaMountain_BackKill();

extern Vec3f bowserVisitMagmaMountain_LookPos;
extern Vec3f bowserVisitMagmaMountain_PlayerPos;
extern Vec3f bowserVisitMagmaMountain_DicePos;
extern s32 bowserVisitMagmaMountain_PlayerMotions[];
extern Object *bowserVisitMagmaMountain_PlayerModel;

void bowserVisitMagmaMountain_Main(void);
void bowserVisitMagmaMountain_ExitCheck(omObjData* obj);

void bowserVisitMagmaMountain_BackInit(void);

void bowserVisitMagmaMountain_ModelInit(void);
void sMBWinInputExec(s32 winId, s32 playerNo);

extern s32 bowserVisitMagmaMountain_MotionsMario[];
extern s32 bowserVisitMagmaMountain_MotionsLuigi[];
extern s32 bowserVisitMagmaMountain_MotionsPeach[];
extern s32 bowserVisitMagmaMountain_MotionsYoshi[];
extern s32 bowserVisitMagmaMountain_MotionsWario[];
extern s32 bowserVisitMagmaMountain_MotionsDK[];

Vec3f bowserVisitMagmaMountain_LookPos = { 0.0f, 0.0f, 840.0f }; // the player looks at this point
Vec3f bowserVisitMagmaMountain_PlayerPos = { 80.0f, 0.0f, 1520.0f };
Vec3f bowserVisitMagmaMountain_DicePos = { 0.0f, 0.0f, 1250.0f }; // below the dice block
// motion files: how many, then their numbers
s32 bowserVisitMagmaMountain_MotionsMario[] = { 7, 0x10003, 0x10000, 0xA008B, 0x10018, 0x10096, 0x10039, 0x1003F };
s32 bowserVisitMagmaMountain_MotionsLuigi[] = { 7, 0x20003, 0x20000, 0xA008C, 0x20018, 0x20096, 0x20039, 0x2003F };
s32 bowserVisitMagmaMountain_MotionsPeach[] = { 7, 0x60003, 0x60000, 0xA008D, 0x60018, 0x60096, 0x60039, 0x6003F };
s32 bowserVisitMagmaMountain_MotionsYoshi[] = { 7, 0x30003, 0x30000, 0xA008E, 0x30018, 0x30096, 0x30039, 0x3003F };
s32 bowserVisitMagmaMountain_MotionsWario[] = { 7, 0x40003, 0x40000, 0xA008F, 0x40018, 0x40096, 0x40039, 0x4003F };
s32 bowserVisitMagmaMountain_MotionsDK[] = { 7, 0x50003, 0x50000, 0xA0090, 0x50018, 0x50096, 0x50039, 0x5003F };

s32 bowserVisitMagmaMountain_PlayerMotions[] = { // the motion files of each character
    (s32) bowserVisitMagmaMountain_MotionsMario, (s32) bowserVisitMagmaMountain_MotionsLuigi,
    (s32) bowserVisitMagmaMountain_MotionsPeach, (s32) bowserVisitMagmaMountain_MotionsYoshi,
    (s32) bowserVisitMagmaMountain_MotionsWario, (s32) bowserVisitMagmaMountain_MotionsDK, 0,
};

// Overlay entry: sets up the scene.
void bowserVisitMagmaMountain_OvlEntry(void) {
    bowserVisitMagmaMountain_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    bowserVisitMagmaMountain_BackInit();
    bowserVisitMagmaMountain_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    MBDiceInit();
    omAddPrcObj(bowserVisitMagmaMountain_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, bowserVisitMagmaMountain_ExitCheck);
    SetFadeInTypeAndTime(1, 0x10);
}

// The scene itself: the player hits the dice block. boardWork[1] gets the result, 0: the road to Bowser.
void bowserVisitMagmaMountain_Main(void) {
    s32 window;
    s32 state;
    s32 count;
    s32 time;

    time = 0;
    MBMusicFadeDown();
    HuPrcSleep(16);
    PlaySound(0xE6);
    HuPrcSleep(10);
    window = CreateTextWindow(100, 40, 13, 4);
    LoadStringIntoWindow(window, (void *) 0x1F0, -1, -1);
    HuWinMesSpeedSet(window, 0);
    ShowTextWindow(window);
    MBMotionShiftSetQuick(bowserVisitMagmaMountain_PlayerModel, 4, 0);
    sMBWinInputExec(window, bowserVisitMagmaMountain_PlayerNo);
    HideTextWindow(window);
    sMBDiceBlockEventCreate(bowserVisitMagmaMountain_PlayerNo, 0);
    HuPrcSleep(20);
    MBMotionShiftSetQuick(bowserVisitMagmaMountain_PlayerModel, 0, 2);
    MBTweenMoveCreate(0, (Vec3f *) &bowserVisitMagmaMountain_DicePos, 20, bowserVisitMagmaMountain_PlayerModel);
    HuPrcSleep(20);
    MBMotionShiftSetQuick(bowserVisitMagmaMountain_PlayerModel, 3, 0);
    MBMotionEndShiftSet(bowserVisitMagmaMountain_PlayerModel, 1, 2);
    MBTweenTurnCreate(0, Hu3DCameraCur, 10, bowserVisitMagmaMountain_PlayerModel);
    count = 0;
    MBEffSlotStart(bowserVisitMagmaMountain_StepEffNo, bowserVisitMagmaMountain_PlayerModel->coords.x, bowserVisitMagmaMountain_PlayerModel->coords.y - 22.0f, bowserVisitMagmaMountain_PlayerModel->coords.z + 50.0f, 1);
    HuPrcSleep(3);
    MBEffSlotStart(bowserVisitMagmaMountain_StepEffNo, bowserVisitMagmaMountain_PlayerModel->coords.x + 20.0f, bowserVisitMagmaMountain_PlayerModel->coords.y - 22.0f, bowserVisitMagmaMountain_PlayerModel->coords.z + 50.0f, 1);
    HuPrcSleep(3);
    MBEffSlotStart(bowserVisitMagmaMountain_StepEffNo, bowserVisitMagmaMountain_PlayerModel->coords.x - 20.0f, bowserVisitMagmaMountain_PlayerModel->coords.y - 22.0f, bowserVisitMagmaMountain_PlayerModel->coords.z + 50.0f, 1);
    HuPrcSleep(4);
    // 0: wait for A (a computer player waits 15 frames), 1: the player jumps, 2: the block was hit
    state = 0;
    while (state != 2) {
        switch (state) {
            case 0:
                if ((GwPlayer[bowserVisitMagmaMountain_PlayerNo].flags & 1) ? time >= 15 : ContBtnTrg[GwPlayer[bowserVisitMagmaMountain_PlayerNo].port] & A_BUTTON) {
                    state = 1;
                    MBMotionSet(bowserVisitMagmaMountain_PlayerModel, 2, 0);
                    MBMotionEndShiftSet(bowserVisitMagmaMountain_PlayerModel, 1, 2);
                }
                break;
            case 1:
                count++;
                if (count == 5) {
                    state = 2;
                    MBDiceBlockHit(bowserVisitMagmaMountain_PlayerNo);
                }
                break;
        }
        time++;
        HuPrcVSleep();
    }
    HuPrcSleep(40);
    GwCommon.boardWork[1] = MBDiceEventResultGet(bowserVisitMagmaMountain_PlayerNo);
    if (GwCommon.boardWork[1] == 0) {
        window = CreateTextWindow(100, 40, 13, 4);
        LoadStringIntoWindow(window, (void *) 0x1F1, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0xE6);
        MBMotionShiftSetQuick(bowserVisitMagmaMountain_PlayerModel, 6, 0);
        CharFXPlay(0x44A, GwPlayer[bowserVisitMagmaMountain_PlayerNo].character);
    } else {
        window = CreateTextWindow(80, 60, 14, 2);
        LoadStringIntoWindow(window, (void *) 0x1F2, -1, -1);
        HuWinMesSpeedSet(window, 0);
        ShowTextWindow(window);
        PlaySound(0xE6);
        MBMotionShiftSetQuick(bowserVisitMagmaMountain_PlayerModel, 5, 0);
        CharFXPlay(0x451, GwPlayer[bowserVisitMagmaMountain_PlayerNo].character);
    }
    sMBWinInputExec(window, bowserVisitMagmaMountain_PlayerNo);
    HideTextWindow(window);
    HuPrcSleep(20);
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Closes the scene after the fade out and returns to the board.
void bowserVisitMagmaMountain_ExitWait(void) {
    if (WipeStatGet() == 0) {
        bowserVisitMagmaMountain_BackKill();
        bowserVisitMagmaMountain_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        MBDiceKillAll();
        MBDiceNumberKill(bowserVisitMagmaMountain_PlayerNo);
        omOvlReturnEx(1);
    }
}

// Starts the fade out when the scene has ended.
void bowserVisitMagmaMountain_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(1, 16);
        obj->func_ptr = &bowserVisitMagmaMountain_ExitWait;
    }
}

// Creates the models of the scene.
void bowserVisitMagmaMountain_ModelInit(void) {
    Object *object;

    MBModelInit();
    MBPlayerModelInit();
    MBMotionEndShiftInit();
    MBEffSlotInit();
    bowserVisitMagmaMountain_StepEffNo = MBEffSlotCreate(0x26, 0x20);
    object = MBModelCreate(MBPlayerModelNoGet(bowserVisitMagmaMountain_PlayerNo) & 0xFF, (void *) bowserVisitMagmaMountain_PlayerMotions[GwPlayer[bowserVisitMagmaMountain_PlayerNo].character]);
    bowserVisitMagmaMountain_PlayerModel = object;
    object->coords.x = bowserVisitMagmaMountain_PlayerPos.x;
    object->coords.y = bowserVisitMagmaMountain_PlayerPos.y;
    object->coords.z = bowserVisitMagmaMountain_PlayerPos.z;
    HuCharFaceMotionLoad(*object->omObj1->model, GwPlayer[bowserVisitMagmaMountain_PlayerNo].character, 0x80);
    MBVecDirGet(&bowserVisitMagmaMountain_PlayerModel->coords, &bowserVisitMagmaMountain_LookPos, &bowserVisitMagmaMountain_PlayerModel->rot);
    MBPlayerModelDefaultCreate(bowserVisitMagmaMountain_PlayerNo);
    MBModelDispOff(GwPlayer[bowserVisitMagmaMountain_PlayerNo].player_obj);
    GwPlayer[bowserVisitMagmaMountain_PlayerNo].player_obj->coords.x = bowserVisitMagmaMountain_DicePos.x;
    GwPlayer[bowserVisitMagmaMountain_PlayerNo].player_obj->coords.y = bowserVisitMagmaMountain_DicePos.y;
    GwPlayer[bowserVisitMagmaMountain_PlayerNo].player_obj->coords.z = bowserVisitMagmaMountain_DicePos.z;
}

// Removes the models of the scene.
void bowserVisitMagmaMountain_ModelKill(void) {
    MBModelKill(bowserVisitMagmaMountain_PlayerModel);
    MBPlayerModelKill(bowserVisitMagmaMountain_PlayerNo);
    MBMotionEndShiftClose();
}

// Sets up the camera and loads the background picture.
void bowserVisitMagmaMountain_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(D_FE2310);
    LoadBackgroundIndex(0x3C);
}

// Removes the background picture.
void bowserVisitMagmaMountain_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
