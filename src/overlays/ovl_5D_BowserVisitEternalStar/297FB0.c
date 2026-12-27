// Board scene on Eternal Star: Bowser steals a star, or up to 20 coins from a player without stars, and sends the player back to the start.
#include "common.h"
#include "engine/process.h"

void bowserVisitEternalStar_ModelKill(void);
void bowserVisitEternalStar_BackKill(void);
void bowserVisitEternalStar_Main(void);
void bowserVisitEternalStar_ModelInit(void);
void bowserVisitEternalStar_BackInit(void);
void bowserVisitEternalStar_ExitCheck(omObjData*);
void sMBWinInputExec(s32 winId, s32 playerNo);
void MBStatusFaceReset(s32 arg0, s32 arg1);

Object* bowserVisitEternalStar_StarModel = NULL;
s32 bowserVisitEternalStar_EffModel = -1; // effect at the player (file 0x1D), -1: none
s32 bowserVisitEternalStar_EffModel2 = -1; // effect at the player (file 0x1E), -1: none
void* bowserVisitEternalStar_StarTrail = NULL; // the sparkles behind the star

Vec3f bowserVisitEternalStar_BowserPos = {-115.0f, 0.0f, 1120.0f};
Vec3f bowserVisitEternalStar_PlayerPos = {115.0f, 0.0f, 1520.0f};

s32 bowserVisitEternalStar_BowserMotions[] = {0x00000004, 0x000A0068, 0x000A006A, 0x000A006C, 0x000A006B};
s32 bowserVisitEternalStar_MotionsMario[] = {0x00000002, 0x0001000A, 0x0001003E}; // motion files: how many, then their numbers
s32 bowserVisitEternalStar_MotionsLuigi[] = {0x00000002, 0x0002000A, 0x0002003E};
s32 bowserVisitEternalStar_MotionsPeach[] = {0x00000002, 0x0006000A, 0x0006003E};
s32 bowserVisitEternalStar_MotionsYoshi[] = {0x00000002, 0x0003000A, 0x0003003E};
s32 bowserVisitEternalStar_MotionsWario[] = {0x00000002, 0x0004000A, 0x0004003E};
s32 bowserVisitEternalStar_MotionsDK[] = {0x00000002, 0x0005000A, 0x0005003E};
// the motion files of each character
s32* bowserVisitEternalStar_PlayerMotions[] = {bowserVisitEternalStar_MotionsMario, bowserVisitEternalStar_MotionsLuigi, bowserVisitEternalStar_MotionsPeach, bowserVisitEternalStar_MotionsYoshi, bowserVisitEternalStar_MotionsWario, bowserVisitEternalStar_MotionsDK};

//bss
extern u8 bowserVisitEternalStar_PlayerNo; // the player of this scene
extern Object* bowserVisitEternalStar_BowserModel;
extern Object* bowserVisitEternalStar_PlayerModel;

// Overlay entry: sets up the scene.
void bowserVisitEternalStar_OvlEntry(void) {
    bowserVisitEternalStar_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(0x32, 0x32);
    bowserVisitEternalStar_BackInit();
    bowserVisitEternalStar_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(bowserVisitEternalStar_Main, 0x300, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, &bowserVisitEternalStar_ExitCheck);
    PlayMusic(0x12);
    SetFadeInTypeAndTime(3, 0x10);
}

// The scene itself.
void bowserVisitEternalStar_Main(void) {
    char text;
    f32 angle;
    f32 spinAngle;
    f32 radius;
    f32 spin;
    s32 coins3;
    s32 time;
    Object* star;
    omObjData* starObj;
    s32 windowID;
    s32 coins2;

    HuPrcSleep(0x10);
    PlaySound(0x46A);
    HuPrcSleep(0xA);

    if (GwPlayer[bowserVisitEternalStar_PlayerNo].stars != 0) {
        windowID = CreateTextWindow(0x28, 0x28, 0x15, 3);
        LoadStringIntoWindow(windowID, (void* )0x1F8, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, bowserVisitEternalStar_PlayerNo);
        HideTextWindow(windowID);
        MBMotionShiftSetQuick(bowserVisitEternalStar_BowserModel, 3, 0);
        HuPrcSleep(15);
        PlaySound(0x6C);
        HuPrcSleep(5);
        MBMotionSet(bowserVisitEternalStar_PlayerModel, 0, 0);
        bowserVisitEternalStar_EffModel2 = LoadFormFile(0x1E, 0x6B9);
        time = 0;
        Hu3DModelPosSet(bowserVisitEternalStar_EffModel2, bowserVisitEternalStar_PlayerModel->coords.x, bowserVisitEternalStar_PlayerModel->coords.y, bowserVisitEternalStar_PlayerModel->coords.z);
        Hu3DModelScaleSet(bowserVisitEternalStar_EffModel2, 0.5f, 0.5f, 0.5f);
        MBStatusFaceReset(bowserVisitEternalStar_PlayerNo, 2);
        GwPlayer[bowserVisitEternalStar_PlayerNo].stars--;
        MBPlayerVibrateSet(bowserVisitEternalStar_PlayerNo, 6);
        CharFXPlayPlayer(0x44A, bowserVisitEternalStar_PlayerNo);
        PlaySound(0x79);
        bowserVisitEternalStar_StarModel = MBModelCreate(0x25, 0);
        bowserVisitEternalStar_StarModel->coords.x = bowserVisitEternalStar_PlayerPos.x;
        bowserVisitEternalStar_StarModel->coords.y = bowserVisitEternalStar_PlayerPos.y + 200.0f;
        bowserVisitEternalStar_StarModel->coords.z = bowserVisitEternalStar_PlayerPos.z;
        starObj = bowserVisitEternalStar_StarModel->omObj1;
        starObj->rot.x = 90.0f;
        bowserVisitEternalStar_StarModel->xScale = bowserVisitEternalStar_StarModel->yScale = bowserVisitEternalStar_StarModel->zScale = 0.5f;
        bowserVisitEternalStar_StarTrail = MBTrailCreate(bowserVisitEternalStar_StarModel, 0);
        spin = 0.0f;
        radius = 7.0f;
        do {
            star = bowserVisitEternalStar_StarModel;
            star->coords.y = bowserVisitEternalStar_PlayerPos.y + 200.0f + (time / 2);
            angle = time * 5 * (M_PI/180);
            star->coords.x = (sinf(angle) * radius) + bowserVisitEternalStar_PlayerPos.x;
            star = bowserVisitEternalStar_StarModel;
            star->coords.z = (cosf(angle) * radius) + bowserVisitEternalStar_PlayerPos.z;
            star = bowserVisitEternalStar_StarModel;
            spinAngle = spin * (M_PI/180);
            star->rot.x = sinf(spinAngle);
            star = bowserVisitEternalStar_StarModel;
            star->rot.z = cosf(spinAngle);
            HuPrcVSleep();
            if (time == 0x4B) {
                MBMotionSet(bowserVisitEternalStar_BowserModel, 1, 0);
                MBMotionEndShiftSet(bowserVisitEternalStar_BowserModel, 0, 2);
                PlaySound(0x9E);
                bowserVisitEternalStar_EffModel = LoadFormFile(0x1D, 0x6B9);
                Hu3DModelPosSet(bowserVisitEternalStar_EffModel, bowserVisitEternalStar_PlayerModel->coords.x, bowserVisitEternalStar_PlayerModel->coords.y, bowserVisitEternalStar_PlayerModel->coords.z);
            }
            time += 5;
            spin += 10.0f;
            radius += 0.0f;
        } while (time < 0x15F);
        MBModelKill(bowserVisitEternalStar_StarModel);
        bowserVisitEternalStar_StarModel = NULL;
        MBTrailStop(bowserVisitEternalStar_StarTrail);
        bowserVisitEternalStar_StarTrail = NULL;
        windowID = CreateTextWindow(0x3C, 0x28, 0x0F, 2);
        LoadStringIntoWindow(windowID, (void*)0x1F9, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        PlaySound(0x469);
        sMBWinInputExec(windowID, bowserVisitEternalStar_PlayerNo);
        HideTextWindow(windowID);
        MBMotionShiftSetQuick(bowserVisitEternalStar_BowserModel, 2, 0);
        HuPrcSleep(30);     
    }

    else if (GwPlayer[bowserVisitEternalStar_PlayerNo].coins == 0) {
        windowID = CreateTextWindow(0x3C, 0x28, 0x14, 3);
        LoadStringIntoWindow(windowID, (void* )0x1FB, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, bowserVisitEternalStar_PlayerNo);
        HideTextWindow(windowID);
        MBMotionShiftSetQuick(bowserVisitEternalStar_BowserModel, 2, 0);
        HuPrcSleep(30);
    } else {
        windowID = CreateTextWindow(0x28, 0x28, 0x15, 3);
        coins2 = GwPlayer[bowserVisitEternalStar_PlayerNo].coins;
        
        if (coins2 < 20) {
            coins3 = coins2;
        } else {
            coins3 = 20;
        }
        
        sprintf(&text, "%d", coins3);
        HuWinInsertMesSet(windowID, &text, 0);
        LoadStringIntoWindow(windowID, (void*)0x1FA, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, bowserVisitEternalStar_PlayerNo);
        HideTextWindow(windowID);
        MBMotionShiftSetQuick(bowserVisitEternalStar_BowserModel, 3, 0);
        HuPrcSleep(15);
        PlaySound(0x6C);
        HuPrcSleep(5);
        MBMotionShiftSetQuick(bowserVisitEternalStar_PlayerModel, 1, 0);
    
        MBCoinTakeCreate(bowserVisitEternalStar_PlayerNo, -coins3);
        MBPlayerVibrateSet(bowserVisitEternalStar_PlayerNo, 5);
    
        CharFXPlayPlayer(0x44A, bowserVisitEternalStar_PlayerNo);
        HuPrcSleep(30);
        MBMotionSet(bowserVisitEternalStar_BowserModel, 1, 0);
        MBMotionEndShiftSet(bowserVisitEternalStar_BowserModel, 0, 2);
        HuPrcSleep(30);
        windowID = CreateTextWindow(0x3C, 0x28, 0x0F, 2);
        LoadStringIntoWindow(windowID, (void*)0x1F9, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        PlaySound(0x469);
        sMBWinInputExec(windowID, bowserVisitEternalStar_PlayerNo);
        HideTextWindow(windowID);
        MBMotionShiftSetQuick(bowserVisitEternalStar_BowserModel, 2, 0);
        HuPrcSleep(30);        
    }

    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Closes the scene after the fade out and returns to the board.
void bowserVisitEternalStar_ExitWait(void) {
    if (WipeStatGet() == 0) {
        bowserVisitEternalStar_BackKill();
        bowserVisitEternalStar_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Starts the fade out when the scene has ended.
void bowserVisitEternalStar_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(3, 0x10);
        HuAudSeqFadeOut(0x20);
        obj->func_ptr = &bowserVisitEternalStar_ExitWait;
    }
}

// Creates the models of the scene.
void bowserVisitEternalStar_ModelInit(void) {
    MBModelInit();
    MBMotionEndShiftInit();
    bowserVisitEternalStar_BowserModel = MBModelCreate(6, &bowserVisitEternalStar_BowserMotions);
    bowserVisitEternalStar_BowserModel->coords.x = bowserVisitEternalStar_BowserPos.x;
    bowserVisitEternalStar_BowserModel->coords.y = bowserVisitEternalStar_BowserPos.y;
    bowserVisitEternalStar_BowserModel->coords.z = bowserVisitEternalStar_BowserPos.z;
    bowserVisitEternalStar_BowserModel->zScale = 1.5f;
    bowserVisitEternalStar_BowserModel->yScale = 1.5f;
    bowserVisitEternalStar_BowserModel->xScale = 1.5f;
    bowserVisitEternalStar_PlayerModel = MBModelCreate(MBPlayerModelNoGet(bowserVisitEternalStar_PlayerNo), bowserVisitEternalStar_PlayerMotions[GwPlayer[bowserVisitEternalStar_PlayerNo].character]);
    bowserVisitEternalStar_PlayerModel->coords.x = bowserVisitEternalStar_PlayerPos.x;
    bowserVisitEternalStar_PlayerModel->coords.y = bowserVisitEternalStar_PlayerPos.y;
    bowserVisitEternalStar_PlayerModel->coords.z = bowserVisitEternalStar_PlayerPos.z;
    MBVecDirGet(&bowserVisitEternalStar_PlayerModel->coords, &bowserVisitEternalStar_BowserModel->coords, &bowserVisitEternalStar_PlayerModel->rot);
    MBVecDirGet(&bowserVisitEternalStar_BowserModel->coords, &bowserVisitEternalStar_PlayerModel->coords, &bowserVisitEternalStar_BowserModel->rot);
}

// Removes the models of the scene.
void bowserVisitEternalStar_ModelKill(void) {
    MBModelKill(bowserVisitEternalStar_PlayerModel);
    MBModelKill(bowserVisitEternalStar_BowserModel);

    if (bowserVisitEternalStar_StarModel != NULL) {
        MBModelKill(bowserVisitEternalStar_StarModel);
    }

    if (bowserVisitEternalStar_StarTrail != NULL) {
        MBTrailStop(bowserVisitEternalStar_StarTrail);
    }
    
    if (bowserVisitEternalStar_EffModel != -1) {
        Hu3DModelKill(bowserVisitEternalStar_EffModel);
    }
    
    if (bowserVisitEternalStar_EffModel2 != -1) {
        Hu3DModelKill(bowserVisitEternalStar_EffModel2);
    }
    
    MBMotionEndShiftClose();
}

// Sets up the camera and loads the background picture.
void bowserVisitEternalStar_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(0x46);
}

// Removes the background picture.
void bowserVisitEternalStar_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
