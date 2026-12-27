// Board scene on Bowser's Magma Mountain: Bowser steals a star or up to 20 coins. When the player has both, a dice block decides.
#include "engine/process.h"
#include "296B70.h"

Object* bowservisitMagmaMountain_StarModel = NULL;
s32 bowservisitMagmaMountain_EffModel = -1; // effect at the player (file 0x1D), -1: none
s32 bowservisitMagmaMountain_EffModel2 = -1; // effect at the player (file 0x1E), -1: none
void* bowservisitMagmaMountain_StarTrail = NULL; // the sparkles behind the star
Vec3f bowservisitMagmaMountain_StagePos = {0.0f, 0.0f, 840.0f}; // Bowser stands 200 units in front of this point
Vec3f bowservisitMagmaMountain_DicePos = {0.0f, 0.0f, 1250.0f}; // below the dice block
Vec3f bowservisitMagmaMountain_PlayerPos = {80.0f, 0.0f, 1520.0f};
s32 bowservisitMagmaMountain_BowserMotions[] = {0x00000004, 0x000A006A, 0x000A006C, 0x000A006B, 0x000A0068};
s32 bowservisitMagmaMountain_MotionsMario[] = {0x00000002, 0x0001000A, 0x0001003E}; // motion files: how many, then their numbers
s32 bowservisitMagmaMountain_MotionsLuigi[] = {0x00000002, 0x0002000A, 0x0002003E};
s32 bowservisitMagmaMountain_MotionsPeach[] = {0x00000002, 0x0006000A, 0x0006003E};
s32 bowservisitMagmaMountain_MotionsYoshi[] = {0x00000002, 0x0003000A, 0x0003003E};
s32 bowservisitMagmaMountain_MotionsWario[] = {0x00000002, 0x0004000A, 0x0004003E};
s32 bowservisitMagmaMountain_MotionsDK[] = {0x00000002, 0x0005000A, 0x0005003E};
// the motion files of each character
s32* bowservisitMagmaMountain_PlayerMotions[] = {bowservisitMagmaMountain_MotionsMario, bowservisitMagmaMountain_MotionsLuigi, bowservisitMagmaMountain_MotionsPeach, bowservisitMagmaMountain_MotionsYoshi, bowservisitMagmaMountain_MotionsWario, bowservisitMagmaMountain_MotionsDK};

// Overlay entry: sets up the scene.
void bowservisitMagmaMountain_OvlEntry(void) {
    bowservisitMagmaMountain_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(0x32, 0x32);
    bowservisitMagmaMountain_BackInit();
    bowservisitMagmaMountain_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    MBDiceInit();
    omAddPrcObj(bowservisitMagmaMountain_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &bowservisitMagmaMountain_ExitCheck);
    PlayMusic(0x12);
    SetFadeInTypeAndTime(3, 0x10);
}

// The scene itself.
void bowservisitMagmaMountain_Main(void) {
    char text;
    f32 angle;
    f32 spinAngle;
    f32 radius;
    f32 spin;
    s32 coins2;
    s32 time;
    Object* star;
    omObjData* starObj;
    s32 windowID;
    s32 state;
    s32 jumpTime;
    s32 waitTime;

    HuPrcSleep(0x10);
    PlaySound(0x46A);
    HuPrcSleep(0xA);

    if (GwPlayer[bowservisitMagmaMountain_PlayerNo].stars != 0 && GwPlayer[bowservisitMagmaMountain_PlayerNo].coins == 0) {
        windowID = CreateTextWindow(0x3C, 0x3C, 0x12, 3);
        LoadStringIntoWindow(windowID, (void* )0x1EE, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, bowservisitMagmaMountain_PlayerNo);
        HideTextWindow(windowID);
        stealStar:
        MBMotionShiftSetQuick(bowservisitMagmaMountain_BowserModel, 2, 0);
        HuPrcSleep(15);
        PlaySound(0x6C);
        HuPrcSleep(5);
        MBMotionSet(bowservisitMagmaMountain_PlayerModel, 0, 0);
        bowservisitMagmaMountain_EffModel2 = LoadFormFile(0x1E, 0x6B9);
        time = 0;
        Hu3DModelPosSet(bowservisitMagmaMountain_EffModel2, bowservisitMagmaMountain_PlayerModel->coords.x, bowservisitMagmaMountain_PlayerModel->coords.y, bowservisitMagmaMountain_PlayerModel->coords.z);
        Hu3DModelScaleSet(bowservisitMagmaMountain_EffModel2, 0.5f, 0.5f, 0.5f);
        MBStatusFaceReset(bowservisitMagmaMountain_PlayerNo, 2);
        GwPlayer[bowservisitMagmaMountain_PlayerNo].stars--;
        MBPlayerVibrateSet(bowservisitMagmaMountain_PlayerNo, 6);
        CharFXPlayPlayer(0x44A, bowservisitMagmaMountain_PlayerNo);
        PlaySound(0x79);
        bowservisitMagmaMountain_StarModel = MBModelCreate(0x25, 0);
        bowservisitMagmaMountain_StarModel->coords.x = bowservisitMagmaMountain_PlayerPos.x;
        bowservisitMagmaMountain_StarModel->coords.y = bowservisitMagmaMountain_PlayerPos.y + 200.0f;
        bowservisitMagmaMountain_StarModel->coords.z = bowservisitMagmaMountain_PlayerPos.z;
        starObj = bowservisitMagmaMountain_StarModel->omObj1;
        starObj->rot.x = 90.0f;
        bowservisitMagmaMountain_StarModel->xScale = bowservisitMagmaMountain_StarModel->yScale = bowservisitMagmaMountain_StarModel->zScale = 0.5f;
        bowservisitMagmaMountain_StarTrail = MBTrailCreate(bowservisitMagmaMountain_StarModel, 0);
            spin = 0.0f;
            radius = 7.0f;
            do {
                star = bowservisitMagmaMountain_StarModel;
                star->coords.y = bowservisitMagmaMountain_PlayerPos.y + 200.0f + (time / 2);
                angle = time * 5 * (M_PI/180);
                star->coords.x = (sinf(angle) * radius) + bowservisitMagmaMountain_PlayerPos.x;
                star = bowservisitMagmaMountain_StarModel;
                star->coords.z = (cosf(angle) * radius) + bowservisitMagmaMountain_PlayerPos.z;
                star = bowservisitMagmaMountain_StarModel;
                spinAngle = spin * (M_PI/180);
                star->rot.x = sinf(spinAngle);
                star = bowservisitMagmaMountain_StarModel;
                star->rot.z = cosf(spinAngle);
                HuPrcVSleep();
                // Bowser is glad while the star flies up
                if (time == 0x4B) {
                    MBMotionSet(bowservisitMagmaMountain_BowserModel, 0, 0);
                    MBMotionEndShiftSet(bowservisitMagmaMountain_BowserModel, 3, 2);
                    PlaySound(0x9E);
                    bowservisitMagmaMountain_EffModel = LoadFormFile(0x1D, 0x6B9);
                    Hu3DModelPosSet(bowservisitMagmaMountain_EffModel, bowservisitMagmaMountain_PlayerModel->coords.x, bowservisitMagmaMountain_PlayerModel->coords.y, bowservisitMagmaMountain_PlayerModel->coords.z);
                }
                time += 5;
                spin += 10.0f;
                radius += 0.0f;
            } while (time < 0x15F);
            MBModelKill(bowservisitMagmaMountain_StarModel);
            bowservisitMagmaMountain_StarModel = NULL;
            MBTrailStop(bowservisitMagmaMountain_StarTrail);
            bowservisitMagmaMountain_StarTrail = NULL;
    }

    else if (GwPlayer[bowservisitMagmaMountain_PlayerNo].coins != 0 && GwPlayer[bowservisitMagmaMountain_PlayerNo].stars == 0) {
        windowID = CreateTextWindow(0x3C, 0x3C, 0x12, 3);
        if (!(GwPlayer[bowservisitMagmaMountain_PlayerNo].coins < 0x14)) {
            coins2 = 0x14;
        } else {
            coins2 = GwPlayer[bowservisitMagmaMountain_PlayerNo].coins;
        }
        sprintf(&text, "%d", coins2);
        HuWinInsertMesSet(windowID, &text, 0);
        LoadStringIntoWindow(windowID, (void* )0x1E6, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, bowservisitMagmaMountain_PlayerNo);
        HideTextWindow(windowID);
        stealCoins:
        MBMotionSet(bowservisitMagmaMountain_BowserModel, 0, 0);
        MBMotionEndShiftSet(bowservisitMagmaMountain_BowserModel, 3, 2);
        MBMotionShiftSetQuick(bowservisitMagmaMountain_PlayerModel, 1, 0);
        MBCoinTakeCreate(bowservisitMagmaMountain_PlayerNo, -coins2);
        MBPlayerVibrateSet(bowservisitMagmaMountain_PlayerNo, 5);
        CharFXPlayPlayer(0x44A, bowservisitMagmaMountain_PlayerNo);
        HuPrcSleep(0x1E);
    }

    else if (GwPlayer[bowservisitMagmaMountain_PlayerNo].stars == 0 && GwPlayer[bowservisitMagmaMountain_PlayerNo].coins == 0) {
        windowID = CreateTextWindow(0x3C, 0x3C, 0x11, 3);
        LoadStringIntoWindow(windowID, (void*)0x1EA, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        goto closeWin;
    } else {
        windowID = CreateTextWindow(0x3C, 0x3C, 0x10, 3);
        LoadStringIntoWindow(windowID, (void*)0x1E7, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, bowservisitMagmaMountain_PlayerNo);
        HideTextWindow(windowID);
        MBDiceKoopaBlockCreate(bowservisitMagmaMountain_PlayerNo);
        waitTime = 0;
        jumpTime = 0;
        state = 0;
        while (state != 2) {
            switch (state) {
            case 0:
                if (((GwPlayer[bowservisitMagmaMountain_PlayerNo].flags & 1) && (waitTime >= 0xF)) || (!(GwPlayer[bowservisitMagmaMountain_PlayerNo].flags & 1) && (ContBtnTrg[GwPlayer[bowservisitMagmaMountain_PlayerNo].port] & A_BUTTON))) {
                    state = 1;
                    MBMotionShiftSetQuick(bowservisitMagmaMountain_BowserModel, 1, 0);
                    MBMotionEndShiftSet(bowservisitMagmaMountain_BowserModel, 3, 2); 
                }
                break;
            case 1:
                if (++jumpTime == 20) {
                    state = 2;
                    MBDiceBlockHit(bowservisitMagmaMountain_PlayerNo);
                }
                break;
            }
            waitTime++;
            HuPrcVSleep();
        }

        HuPrcSleep(0x1E);

        if (MBDiceKoopaResultGet(bowservisitMagmaMountain_PlayerNo) == 0) {
            windowID = CreateTextWindow(0x46, 0x41, 0xE, 2);
            if (!(GwPlayer[bowservisitMagmaMountain_PlayerNo].coins < 0x14)) {
                coins2 = 0x14;
            } else {
                coins2 = GwPlayer[bowservisitMagmaMountain_PlayerNo].coins;
            }

            sprintf(&text, "%d", coins2);
            HuWinInsertMesSet(windowID, &text, 0);
            LoadStringIntoWindow(windowID, (void* )0x1E9, -1, -1);
            HuWinMesSpeedSet(windowID, 0);
            ShowTextWindow(windowID);
            sMBWinInputExec(windowID, bowservisitMagmaMountain_PlayerNo);
            HideTextWindow(windowID);
            MBDiceNumberKill(bowservisitMagmaMountain_PlayerNo);
            goto stealCoins;
        }
        windowID = CreateTextWindow(0x50, 0x41, 0x0D, 2);
        LoadStringIntoWindow(windowID, (void*)0x1E8, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        sMBWinInputExec(windowID, bowservisitMagmaMountain_PlayerNo);
        HideTextWindow(windowID);
        MBDiceNumberKill(bowservisitMagmaMountain_PlayerNo);
        goto stealStar;
    }
    windowID = CreateTextWindow(0x50, 0x3C, 0xF, 3);
    LoadStringIntoWindow(windowID, (void* )0x1EF, -1, -1);
    HuWinMesSpeedSet(windowID, 0);
    ShowTextWindow(windowID);
    PlaySound(0x469);
    closeWin:
    sMBWinInputExec(windowID, bowservisitMagmaMountain_PlayerNo);
    HideTextWindow(windowID);
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Closes the scene after the fade out and returns to the board.
void bowservisitMagmaMountain_ExitWait(void) {
    if (WipeStatGet() == 0) {
        bowservisitMagmaMountain_BackKill();
        bowservisitMagmaMountain_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        MBDiceKillAll();
        MBDiceNumberKill(bowservisitMagmaMountain_PlayerNo);
        omOvlReturnEx(1);
    }
}

// Starts the fade out when the scene has ended.
void bowservisitMagmaMountain_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(3, 0x10);
        HuAudSeqFadeOut(0x20);
        obj->func_ptr = &bowservisitMagmaMountain_ExitWait;
    }
}

// Creates the models of the scene.
void bowservisitMagmaMountain_ModelInit(void) {
    Object* stage;
    Object* stage2;

    MBModelInit();
    MBMotionEndShiftInit();
    bowservisitMagmaMountain_StageModel = MBModelCreate(0x76U, NULL);
    Hu3DModelDynamicFree(*bowservisitMagmaMountain_StageModel->omObj1->model);
    VEC3F_COPY_TO_OBJ(bowservisitMagmaMountain_StageModel, bowservisitMagmaMountain_StagePos);
    bowservisitMagmaMountain_StageModel->xScale = bowservisitMagmaMountain_StageModel->yScale = bowservisitMagmaMountain_StageModel->zScale = 1.5f;
    Hu3DModelTaskModeSet(*bowservisitMagmaMountain_StageModel->omObj1->model, 0);
    stage = bowservisitMagmaMountain_StageModel;
    stage->rot.x = sinf(0.10471976f);
    stage2 = bowservisitMagmaMountain_StageModel;
    stage2->rot.z = cosf(0.10471976f);
    bowservisitMagmaMountain_BowserModel = MBModelCreate(6U, &bowservisitMagmaMountain_BowserMotions);
    Hu3DModelDynamicFree(*bowservisitMagmaMountain_BowserModel->omObj1->model);
    bowservisitMagmaMountain_BowserModel->coords.x = bowservisitMagmaMountain_StagePos.x;
    bowservisitMagmaMountain_BowserModel->coords.y = bowservisitMagmaMountain_StagePos.y;
    bowservisitMagmaMountain_BowserModel->coords.z = bowservisitMagmaMountain_StagePos.z + 200.0f;
    bowservisitMagmaMountain_BowserModel->xScale = bowservisitMagmaMountain_BowserModel->yScale = bowservisitMagmaMountain_BowserModel->zScale = 1.5f;
    Hu3DModelTaskModeSet(*bowservisitMagmaMountain_BowserModel->omObj1->model, 0);
    Hu3DModelAttrChange(*bowservisitMagmaMountain_BowserModel->omObj2->model, 0x180, 0x80);
    Hu3DModelRemakeStatic(*bowservisitMagmaMountain_BowserModel->omObj2->model);
    bowservisitMagmaMountain_PlayerModel = MBModelCreate(MBPlayerModelNoGet(bowservisitMagmaMountain_PlayerNo), bowservisitMagmaMountain_PlayerMotions[GwPlayer[bowservisitMagmaMountain_PlayerNo].character]);
    Hu3DModelDynamicFree(*bowservisitMagmaMountain_PlayerModel->omObj1->model);
    VEC3F_COPY_TO_OBJ(bowservisitMagmaMountain_PlayerModel, bowservisitMagmaMountain_PlayerPos);
    MBVecDirGet(&bowservisitMagmaMountain_PlayerModel->coords, &bowservisitMagmaMountain_BowserModel->coords, &bowservisitMagmaMountain_PlayerModel->rot);
    MBVecDirGet(&bowservisitMagmaMountain_BowserModel->coords, &bowservisitMagmaMountain_PlayerModel->coords, &bowservisitMagmaMountain_BowserModel->rot);
    MBPlayerModelDefaultCreate(bowservisitMagmaMountain_PlayerNo);
    MBModelDispOff(GwPlayer[bowservisitMagmaMountain_PlayerNo].player_obj);
    (GwPlayer[bowservisitMagmaMountain_PlayerNo].player_obj)->coords.x = bowservisitMagmaMountain_DicePos.x;
    (GwPlayer[bowservisitMagmaMountain_PlayerNo].player_obj)->coords.y = bowservisitMagmaMountain_DicePos.y;
    (GwPlayer[bowservisitMagmaMountain_PlayerNo].player_obj)->coords.z = bowservisitMagmaMountain_DicePos.z;
}

// Removes the models of the scene.
void bowservisitMagmaMountain_ModelKill(void) {
    MBModelKill(bowservisitMagmaMountain_StageModel);
    MBModelKill(bowservisitMagmaMountain_BowserModel);
    MBModelKill(bowservisitMagmaMountain_PlayerModel);
    
    if (bowservisitMagmaMountain_StarModel != NULL) {
        MBModelKill(bowservisitMagmaMountain_StarModel);
    }

    if (bowservisitMagmaMountain_StarTrail != NULL) {
        MBTrailStop(bowservisitMagmaMountain_StarTrail);
    }
    
    if (bowservisitMagmaMountain_EffModel != -1) {
        Hu3DModelKill(bowservisitMagmaMountain_EffModel);
    }
    
    if (bowservisitMagmaMountain_EffModel2 != -1) {
        Hu3DModelKill(bowservisitMagmaMountain_EffModel2);
    }
    
    MBPlayerModelKill(bowservisitMagmaMountain_PlayerNo);
    MBMotionEndShiftClose();
}

// Sets up the camera and loads the background picture.
void bowservisitMagmaMountain_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(0x3B);
}

// Removes the background picture.
void bowservisitMagmaMountain_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
