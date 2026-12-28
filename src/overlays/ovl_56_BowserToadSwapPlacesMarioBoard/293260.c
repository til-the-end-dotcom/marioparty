// Board scene on Mario's Rainbow Castle: the platform with Toad and Bowser turns round. boardWork[0] tells who is in front, 0: Toad, 1: Bowser.
#include "engine/process.h"
#include "293260.h"

Vec3f bowserToadSwapPlacesMarioBoard_PlatformPos = {0.0f, -190.0f, -500.0f};
Vec3f bowserToadSwapPlacesMarioBoard_CenterPos = {0.0f, -190.0f, -500.0f}; // the two stand 200 units away from this point

s32 bowserToadSwapPlacesMarioBoard_BowserMotions[] = {0x00000001, 0x000A006A}; // motion files: how many, then their numbers
s32 bowserToadSwapPlacesMarioBoard_ToadMotions[] = {0x00000001, 0x00070004};

// Overlay entry: sets up the scene.
void bowserToadSwapPlacesMarioBoard_OvlEntry(void) {
    bowserToadSwapPlacesMarioBoard_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(50, 10);
    bowserToadSwapPlacesMarioBoard_BackInit();
    bowserToadSwapPlacesMarioBoard_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    omAddPrcObj(bowserToadSwapPlacesMarioBoard_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &bowserToadSwapPlacesMarioBoard_ExitCheck);
    SetFadeInTypeAndTime(4, 16);
}

// Turns the platform to an angle in degrees and puts the two on opposite sides of it.
void bowserToadSwapPlacesMarioBoard_PlatformAngleSet(f32 angle) {
    Object* model;
    Object* model2;
    Vec3f* center;

    if (GwCommon.boardWork[0] != 0) {
        model = bowserToadSwapPlacesMarioBoard_BowserModel;
        center = &bowserToadSwapPlacesMarioBoard_CenterPos;
        model->coords.x = center->x + (sinf(angle * (M_PI/180)) * 200.0f);
        model = bowserToadSwapPlacesMarioBoard_BowserModel;
        model->coords.z = (cosf(angle * (M_PI/180)) * 200.0f) + bowserToadSwapPlacesMarioBoard_CenterPos.z;
        model = bowserToadSwapPlacesMarioBoard_BowserModel;
        model->rot.x = sinf(angle * (M_PI/180));
        model = bowserToadSwapPlacesMarioBoard_BowserModel;
        model->rot.z = cosf(angle * (M_PI/180));
        model = bowserToadSwapPlacesMarioBoard_PlatformModel;
        model->rot.x = sinf(angle * (M_PI/180));
        model = bowserToadSwapPlacesMarioBoard_PlatformModel;
        model->rot.z = cosf(angle * (M_PI/180));
        model = bowserToadSwapPlacesMarioBoard_ToadModel;
        model->coords.x = center->x - (sinf(angle * (M_PI/180)) * 200.0f);
        model = bowserToadSwapPlacesMarioBoard_ToadModel;
        model->coords.z = center->z - (cosf(angle * (M_PI/180)) * 200.0f);
        model = bowserToadSwapPlacesMarioBoard_ToadModel;
        model->rot.x = -sinf(angle * (M_PI/180));
        model2 = bowserToadSwapPlacesMarioBoard_ToadModel;
        model2->rot.z = -cosf(angle * (M_PI/180));
    } else {
        model = bowserToadSwapPlacesMarioBoard_ToadModel;
        center = &bowserToadSwapPlacesMarioBoard_CenterPos;
        model->coords.x = (sinf(angle * (M_PI/180)) * 200.0f) + center->x;
        model = bowserToadSwapPlacesMarioBoard_ToadModel;
        model->coords.z = (cosf(angle * (M_PI/180)) * 200.0f) + bowserToadSwapPlacesMarioBoard_CenterPos.z;
        model = bowserToadSwapPlacesMarioBoard_ToadModel;
        model->rot.x = sinf(angle * (M_PI/180));
        model = bowserToadSwapPlacesMarioBoard_ToadModel;
        model->rot.z = cosf(angle * (M_PI/180));
        model = bowserToadSwapPlacesMarioBoard_PlatformModel;
        model->rot.x = sinf(angle * (M_PI/180));
        model = bowserToadSwapPlacesMarioBoard_PlatformModel;
        model->rot.z = cosf(angle * (M_PI/180));
        model = bowserToadSwapPlacesMarioBoard_BowserModel;
        model->coords.x = center->x - (sinf(angle * (M_PI/180)) * 200.0f);
        model = bowserToadSwapPlacesMarioBoard_BowserModel;
        model->coords.z = bowserToadSwapPlacesMarioBoard_CenterPos.z - (cosf(angle * (M_PI/180)) * 200.0f);
        model = bowserToadSwapPlacesMarioBoard_BowserModel;
        model->rot.x = -sinf(angle * (M_PI/180));
        model2 = bowserToadSwapPlacesMarioBoard_BowserModel;
        model2->rot.z = -cosf(angle * (M_PI/180));
    }
}

// The scene itself: half a turn in 37 frames. Then the one in front shows that he is glad.
void bowserToadSwapPlacesMarioBoard_Main(void) {
    s32 i;
    f32 angle;
    
    HuPrcSleep(26);
    PlaySound(226);

    if (GwCommon.boardWork[0] != 0) {
        PlaySound(1131);
    } else {
        PlaySound(1127);
    }
    
    for (angle = 0.0f; angle >= -180.0f; angle -= 5.0f) {
        bowserToadSwapPlacesMarioBoard_PlatformAngleSet(angle);
        HuPrcVSleep();
    }

    PlaySound(228);
    
    GwCommon.boardWork[0] = (GwCommon.boardWork[0] + 1) & 1;
    
    if (GwCommon.boardWork[0] == 0) {
        PlaySound(1126);
        MBMotionSet(bowserToadSwapPlacesMarioBoard_ToadModel, 0, 2);
        
        for (i = 0; i < 2; i++) {
            MBModelVelYZSet(bowserToadSwapPlacesMarioBoard_ToadModel, 40.0f, -5.0f);
            MBModelJumpWait(bowserToadSwapPlacesMarioBoard_ToadModel);            
        }

    } else {
        PlaySound(1130);
        MBMotionSet(bowserToadSwapPlacesMarioBoard_BowserModel, 0, 2);
        HuPrcSleep(40);
    }
    
    omSysExitReq = 1;
    
    while(1) {
        HuPrcVSleep();
    }
    
}

// Closes the scene after the fade out and returns to the board.
void bowserToadSwapPlacesMarioBoard_ExitWait(void) {
    if (WipeStatGet() == 0) {
        bowserToadSwapPlacesMarioBoard_BackKill();
        bowserToadSwapPlacesMarioBoard_ModelKill();
        MBStatusClose();
        omOvlReturnEx(1);
    }
}

// Starts the fade out when the scene has ended.
void bowserToadSwapPlacesMarioBoard_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        if (GwCommon.boardWork[0] != 0) {
            InitFadeOut(3, 16);
        } else {
            InitFadeOut(2, 16);
        }
        obj->func_ptr = &bowserToadSwapPlacesMarioBoard_ExitWait;
    }
}

// Creates the models of the scene.
void bowserToadSwapPlacesMarioBoard_ModelInit(void) {
    MBModelInit();
    bowserToadSwapPlacesMarioBoard_PlatformModel = MBModelCreate(20, NULL);
    VEC3F_COPY_TO_OBJ(bowserToadSwapPlacesMarioBoard_PlatformModel, bowserToadSwapPlacesMarioBoard_PlatformPos);
    bowserToadSwapPlacesMarioBoard_PlatformModel->xScale = bowserToadSwapPlacesMarioBoard_PlatformModel->yScale = bowserToadSwapPlacesMarioBoard_PlatformModel->zScale = 1.5f;
    Hu3DModelTaskModeSet(*bowserToadSwapPlacesMarioBoard_PlatformModel->omObj1->model, 0);
    bowserToadSwapPlacesMarioBoard_BowserModel = MBModelCreate(108, bowserToadSwapPlacesMarioBoard_BowserMotions);
    bowserToadSwapPlacesMarioBoard_BowserModel->coords.x = bowserToadSwapPlacesMarioBoard_CenterPos.x;
    bowserToadSwapPlacesMarioBoard_BowserModel->coords.y = bowserToadSwapPlacesMarioBoard_CenterPos.y;
    bowserToadSwapPlacesMarioBoard_BowserModel->coords.z = bowserToadSwapPlacesMarioBoard_CenterPos.z + 200.0f;
    bowserToadSwapPlacesMarioBoard_BowserModel->xScale = bowserToadSwapPlacesMarioBoard_BowserModel->yScale = bowserToadSwapPlacesMarioBoard_BowserModel->zScale = 1.5f;
    bowserToadSwapPlacesMarioBoard_ToadModel = MBModelCreate(7, bowserToadSwapPlacesMarioBoard_ToadMotions);
    bowserToadSwapPlacesMarioBoard_ToadModel->coords.x = bowserToadSwapPlacesMarioBoard_CenterPos.x;
    bowserToadSwapPlacesMarioBoard_ToadModel->coords.y = bowserToadSwapPlacesMarioBoard_CenterPos.y;
    bowserToadSwapPlacesMarioBoard_ToadModel->coords.z = bowserToadSwapPlacesMarioBoard_CenterPos.z + 200.0f;
    Hu3DModelAttrChange(*bowserToadSwapPlacesMarioBoard_BowserModel->omObj2->model, 0x180, 0x80);
    Hu3DModelAttrChange(*bowserToadSwapPlacesMarioBoard_ToadModel->omObj2->model, 0x180, 0x80);
    Hu3DModelRemakeStatic(*bowserToadSwapPlacesMarioBoard_BowserModel->omObj2->model);
    Hu3DModelRemakeStatic(*bowserToadSwapPlacesMarioBoard_ToadModel->omObj2->model);
    bowserToadSwapPlacesMarioBoard_PlatformAngleSet(0);
}

// Removes the models of the scene.
void bowserToadSwapPlacesMarioBoard_ModelKill(void) {
    MBModelKill(bowserToadSwapPlacesMarioBoard_BowserModel);
    MBModelKill(bowserToadSwapPlacesMarioBoard_ToadModel);
    MBModelKill(bowserToadSwapPlacesMarioBoard_PlatformModel);
}

// Sets up the camera and loads the background picture.
void bowserToadSwapPlacesMarioBoard_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(51);
}

// Removes the background picture.
void bowserToadSwapPlacesMarioBoard_BackKill(void) {
    MBBackKill();
    MBBackClose();
}

