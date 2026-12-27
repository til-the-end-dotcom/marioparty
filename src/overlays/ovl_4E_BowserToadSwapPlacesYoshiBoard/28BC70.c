// Board scene on Yoshi's Tropical Island: the fish Bubba swallows Toad and carries him to the other island, and Bowser takes his place.
#include "engine/process.h"
#include "28BC70.h"

Object* bowserToadSwapPlacesYoshiBoard_ToadModel = NULL;
Object* bowserToadSwapPlacesYoshiBoard_BowserModel = NULL;
Object* bowserToadSwapPlacesYoshiBoard_FishModel = NULL;
Object* bowserToadSwapPlacesYoshiBoard_BowserRideModel = NULL; // arrives together with Bowser
s32 bowserToadSwapPlacesYoshiBoard_FishShapeModel = -1; // the other shape of the fish, -1: none
omObjData* bowserToadSwapPlacesYoshiBoard_FishShapeObj = NULL;
Object* bowserToadSwapPlacesYoshiBoard_SpinModel = NULL; // flat model that turns round in the second picture
omObjData* bowserToadSwapPlacesYoshiBoard_SpinObj = NULL;

Vec3f bowserToadSwapPlacesYoshiBoard_ToadPos = {0.0f, 0.0f, 1120.0f};
Vec3f bowserToadSwapPlacesYoshiBoard_UnusedPos = {-250.0f, 0.0f, 80.0f}; // not used by the game
Vec3f bowserToadSwapPlacesYoshiBoard_FishPos = {0.0f, -100.0f, -6000.0f};
Vec3f bowserToadSwapPlacesYoshiBoard_FishJumpPos = {0.0f, 0.0f, 1120.0f}; // the fish jumps to this point to take Toad
Vec3f bowserToadSwapPlacesYoshiBoard_FishAwayPos = {-6000.0f, 0.0f, -6000.0f}; // the fish swims away to this point with Toad
// way of the fish in the second picture
Vec3f bowserToadSwapPlacesYoshiBoard_FishArrivePos[] = {{-1500.0f, 0.0f, -2500.0f}, {-500.0f, 0.0f, -1500.0f}};
Vec3f bowserToadSwapPlacesYoshiBoard_FishLeavePos = {-2500.0f, 0.0f, -3500.0f};
Vec3f bowserToadSwapPlacesYoshiBoard_BowserPos = {700.0f, 0.0f, -6000.0f};
Vec3f bowserToadSwapPlacesYoshiBoard_BowserJumpPos = {-300.0f, 0.0f, -300.0f}; // Bowser and what he rides on come to this point first
Vec3f bowserToadSwapPlacesYoshiBoard_BowserEndPos = {0.0f, 0.0f, 1120.0f};
Vec3f bowserToadSwapPlacesYoshiBoard_BowserRideEndPos = {-800.0f, 0.0f, -300.0f};

// motion files: how many, then their numbers
s32 bowserToadSwapPlacesYoshiBoard_BowserMotions[] = { 0x00000003, 0x000A0068, 0x000A006A, 0x000A006C };
s32 bowserToadSwapPlacesYoshiBoard_ToadMotions[] = { 0x00000002, 0x00070006, 0x00070008, 0x00000000 };

// Overlay entry: sets up the scene.
void bowserToadSwapPlacesYoshiBoard_OvlEntry(void) {
    bowserToadSwapPlacesYoshiBoard_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(0x32, 0xA);
    bowserToadSwapPlacesYoshiBoard_BackInit();
    bowserToadSwapPlacesYoshiBoard_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(bowserToadSwapPlacesYoshiBoard_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &bowserToadSwapPlacesYoshiBoard_ExitCheck);
    SetFadeInTypeAndTime(4, 0x10);
}

// Blends the mouth of the fish between two shapes. trans.x is 1 for the first shape and 0 for the second.
void bowserToadSwapPlacesYoshiBoard_FishShapeMain(omObjData* obj) {
    Hu3DModelObjVtxBlendEx(*bowserToadSwapPlacesYoshiBoard_FishModel->omObj1->model, bowserToadSwapPlacesYoshiBoard_FishShapeModel, obj->trans.x, "pukuSa-bmerge1", "pukuSa-bmerge2", 0);
}

// Turns the model in the second picture by 5 degrees a frame.
void bowserToadSwapPlacesYoshiBoard_SpinMain(omObjData* obj) {
    Object* model;

    model = bowserToadSwapPlacesYoshiBoard_SpinModel;
    model->rot.x = sinf(obj->trans.x * ((M_PI/180)));
    model = bowserToadSwapPlacesYoshiBoard_SpinModel;
    model->rot.z = cosf(obj->trans.x * ((M_PI/180)));
    obj->trans.x += 5.0f;
    if (obj->trans.x >= 360.0f) {
        obj->trans.x -= 360.0f;
    }
}

// The scene itself: the fish jumps out and takes Toad, Bowser arrives, then the picture changes and Toad is dropped on the other island.
void bowserToadSwapPlacesYoshiBoard_Main(void) {
    Vec3f arcOfs = {0.0f, 0.0f, 0.0f};
    Vec3f arcOfs2 = {200.0f, 0.0f, 0.0f};
    omObjData* temp_s0;
    omObjData* temp_s0_2;
    s32 win, eff1, eff2;
    s32 i;
    s32 angle;

    MBEffSlotInit();
    eff1 = MBEffSlotCreate(0xA0146, 0xA);
    MBEffSlotScaleSet(eff1, 5.0f, 5.0f, 5.0f);
    eff2 = MBEffSlotCreate(0xA0148, 0x16);
    MBEffSlotScaleSet(eff2, 5.0f, 5.0f, 5.0f);
    MBMusicFadeDown();
    HuPrcSleep(0x1A);
    MBEffSlotStart(eff1, bowserToadSwapPlacesYoshiBoard_FishModel->coords.x - 100.0f, bowserToadSwapPlacesYoshiBoard_FishModel->coords.y + 100.0f, bowserToadSwapPlacesYoshiBoard_FishModel->coords.z + 1000.0f, 1);
    MBEffSlotStart(eff1, bowserToadSwapPlacesYoshiBoard_FishModel->coords.x + 100.0f, bowserToadSwapPlacesYoshiBoard_FishModel->coords.y + 100.0f, bowserToadSwapPlacesYoshiBoard_FishModel->coords.z + 1000.0f, 1);
    PlaySound(0xB2);
    MBTweenArcCreate(bowserToadSwapPlacesYoshiBoard_FishModel, &bowserToadSwapPlacesYoshiBoard_FishJumpPos, 0x2D, &arcOfs);
    MBModelVelYZSet(bowserToadSwapPlacesYoshiBoard_FishModel, 30.0f, -1.3f);
    
    for (i = 0; i < 0x37; i++) {
        temp_s0 = bowserToadSwapPlacesYoshiBoard_FishModel->omObj1;
        temp_s0->rot.x = -sinf( ((i * 6) + 0x1E) * ((M_PI/180))) * 30.0f;
        if (i == 10) {
            MBTweenTurnCreate(0, &bowserToadSwapPlacesYoshiBoard_FishPos, 0x14, bowserToadSwapPlacesYoshiBoard_ToadModel);
        }

        if (i == 0x2D) {
            PlaySound(0xAE);
        }

        if ((i < 0x2D) == 0) {
            bowserToadSwapPlacesYoshiBoard_FishShapeObj->trans.x = 1.0f - ((i - 0x2D) / 10.0f);
            bowserToadSwapPlacesYoshiBoard_ToadModel->coords.y += 5.0f;
            bowserToadSwapPlacesYoshiBoard_ToadModel->flags |= 1;
            
        }
        HuPrcVSleep();
    }

    bowserToadSwapPlacesYoshiBoard_FishModel->omObj1->rot.x = 0.0f;
    bowserToadSwapPlacesYoshiBoard_FishShapeObj->trans.x = 0.0f;
    HuPrcSleep(0xA);
    HuVecCopyXYZ(&bowserToadSwapPlacesYoshiBoard_ToadModel->xScale, 0.5f, 0.5f, 0.5f);
    MBTweenTurnCreate(0, &bowserToadSwapPlacesYoshiBoard_FishAwayPos, 0x28, bowserToadSwapPlacesYoshiBoard_FishModel);
    MBTweenTurnCreate(0, &bowserToadSwapPlacesYoshiBoard_FishAwayPos, 0x28, bowserToadSwapPlacesYoshiBoard_ToadModel);
    
    for (i = 0, angle = 0; i < 3;) {
        temp_s0_2 = bowserToadSwapPlacesYoshiBoard_FishModel->omObj1;
        temp_s0_2->rot.x = -sinf((angle * ((M_PI/180)))) * 20.0f;
        temp_s0 = bowserToadSwapPlacesYoshiBoard_ToadModel->omObj1;
        temp_s0->rot.x = -sinf((angle * ((M_PI/180)))) * 20.0f;
        
        if (MBModelJumpCheck(bowserToadSwapPlacesYoshiBoard_FishModel) == 0) {
            if (i != 2) {
                MBModelVelYZSet(bowserToadSwapPlacesYoshiBoard_FishModel, 60.0f, -5.0f);
                MBModelVelYZSet(bowserToadSwapPlacesYoshiBoard_ToadModel, 60.0f, -5.0f);
            }
            
            if (i == 0) {
                PlaySound(0xB0);
            }
            i++;
        }
        
        angle += 0x28;
        HuPrcVSleep();
    }

    MBTweenArcCreate(bowserToadSwapPlacesYoshiBoard_FishModel, &bowserToadSwapPlacesYoshiBoard_FishAwayPos, 0x2D, &arcOfs);
    MBModelVelYZSet(bowserToadSwapPlacesYoshiBoard_FishModel, 60.0f, -1.3f);
    MBTweenArcCreate(bowserToadSwapPlacesYoshiBoard_ToadModel, &bowserToadSwapPlacesYoshiBoard_FishAwayPos, 0x2D, &arcOfs);
    MBModelVelYZSet(bowserToadSwapPlacesYoshiBoard_ToadModel, 60.0f, -1.3f);
    HuPrcSleep(0x14);
    MBTweenArcCreate(bowserToadSwapPlacesYoshiBoard_BowserModel, &bowserToadSwapPlacesYoshiBoard_BowserJumpPos, 0x2D, &arcOfs2);
    MBTweenArcCreate(bowserToadSwapPlacesYoshiBoard_BowserRideModel, &bowserToadSwapPlacesYoshiBoard_BowserJumpPos, 0x2D, &arcOfs2);
    
    for (i = 0; i < 0x2D; i++) {
        if (!(i & 1)) {
            MBEffSlotStart(eff1, bowserToadSwapPlacesYoshiBoard_BowserRideModel->coords.x, bowserToadSwapPlacesYoshiBoard_BowserRideModel->coords.y, bowserToadSwapPlacesYoshiBoard_BowserRideModel->coords.z, 1);
            MBEffSlotStart(eff2, bowserToadSwapPlacesYoshiBoard_BowserRideModel->coords.x, bowserToadSwapPlacesYoshiBoard_BowserRideModel->coords.y, bowserToadSwapPlacesYoshiBoard_BowserRideModel->coords.z, 4);
        }
        HuPrcVSleep();
    }

    bowserToadSwapPlacesYoshiBoard_BowserModel->flags &= ~0x1;
    MBTweenMoveCreate(0, &bowserToadSwapPlacesYoshiBoard_BowserEndPos, 0x14, bowserToadSwapPlacesYoshiBoard_BowserModel);
    MBTweenMoveCreate(0, &bowserToadSwapPlacesYoshiBoard_BowserRideEndPos, 5, bowserToadSwapPlacesYoshiBoard_BowserRideModel);
    PlaySound(0xB5);
    MBModelVelYZSet(bowserToadSwapPlacesYoshiBoard_BowserModel, 30.0f, -3.5f);

    for (i = 0; i < 5; i++) {
        MBEffSlotStart(eff1, bowserToadSwapPlacesYoshiBoard_BowserRideModel->coords.x, bowserToadSwapPlacesYoshiBoard_BowserRideModel->coords.y, bowserToadSwapPlacesYoshiBoard_BowserRideModel->coords.z, 1);
        MBEffSlotStart(eff2, bowserToadSwapPlacesYoshiBoard_BowserRideModel->coords.x, bowserToadSwapPlacesYoshiBoard_BowserRideModel->coords.y, bowserToadSwapPlacesYoshiBoard_BowserRideModel->coords.z, 4);
        HuPrcVSleep();        
    }

    MBModelDispOff(bowserToadSwapPlacesYoshiBoard_BowserRideModel);
    HuPrcSleep(0xD);
    PlaySound(0xB7);
    HuPrcSleep(0xA);
    InitFadeOut(0, 4);
    HuPrcSleep(6);
    MBBackKill();
    MBModelKill(bowserToadSwapPlacesYoshiBoard_BowserModel);
    MBModelKill(bowserToadSwapPlacesYoshiBoard_BowserRideModel);
    bowserToadSwapPlacesYoshiBoard_BowserModel = NULL;
    bowserToadSwapPlacesYoshiBoard_BowserRideModel = NULL;
    HuPrcSleep(5);
    MBModelDispOn(bowserToadSwapPlacesYoshiBoard_SpinModel);
    // Toad and the star change to the other island
    GwCommon.boardWork[5] = (GwCommon.boardWork[5] + 1) & 1;

    if (!(GwCommon.boardWork[5] & 1)) {
        LoadBackgroundIndex(0x16);
    } else {
        LoadBackgroundIndex(0x17);
    }
    
    SetFadeInTypeAndTime(0, 4);
    HuPrcSleep(4);
    HuVecCopyXYZ(&bowserToadSwapPlacesYoshiBoard_ToadModel->xScale, 0.5f, 0.5f, 0.5f);
    bowserToadSwapPlacesYoshiBoard_ToadModel->height = 80.0f;
    MBModelDispOn(bowserToadSwapPlacesYoshiBoard_ToadModel);
    bowserToadSwapPlacesYoshiBoard_FishModel->flags |= 1;
    bowserToadSwapPlacesYoshiBoard_FishModel->omObj1->rot.x = 0.0f;
    bowserToadSwapPlacesYoshiBoard_ToadModel->omObj1->rot.x = 0.0f;
    HuVecCopyXYZ(&bowserToadSwapPlacesYoshiBoard_FishModel->coords, bowserToadSwapPlacesYoshiBoard_FishArrivePos[0].x, bowserToadSwapPlacesYoshiBoard_FishArrivePos[0].y, bowserToadSwapPlacesYoshiBoard_FishArrivePos[0].z);
    MBVecDirGet(&bowserToadSwapPlacesYoshiBoard_FishModel->coords, &bowserToadSwapPlacesYoshiBoard_FishArrivePos[1], &bowserToadSwapPlacesYoshiBoard_FishModel->rot);
    HuVecCopyXYZ(&bowserToadSwapPlacesYoshiBoard_ToadModel->coords, bowserToadSwapPlacesYoshiBoard_FishArrivePos[0].x, bowserToadSwapPlacesYoshiBoard_FishArrivePos[0].y, bowserToadSwapPlacesYoshiBoard_FishArrivePos[0].z);
    MBVecDirGet(&bowserToadSwapPlacesYoshiBoard_ToadModel->coords, &bowserToadSwapPlacesYoshiBoard_FishArrivePos[1], &bowserToadSwapPlacesYoshiBoard_ToadModel->rot);
    MBTweenMoveCreate(0, &bowserToadSwapPlacesYoshiBoard_FishArrivePos[1], 0xF, bowserToadSwapPlacesYoshiBoard_FishModel);
    MBTweenMoveCreate(0, &bowserToadSwapPlacesYoshiBoard_FishArrivePos[1], 0xF, bowserToadSwapPlacesYoshiBoard_ToadModel);

    for (i = 0; i < 15; i++) {
        MBEffSlotStart(eff1, bowserToadSwapPlacesYoshiBoard_FishModel->coords.x, bowserToadSwapPlacesYoshiBoard_FishModel->coords.y + 100.0f, bowserToadSwapPlacesYoshiBoard_FishModel->coords.z, 1);
        HuPrcVSleep();
    }

    bowserToadSwapPlacesYoshiBoard_ToadModel->coords.y -= 30.0f;

    for (i = 0; i < 5; i++) {
        HuPrcVSleep();
    }
    
    Hu3DMotionAttrChange(*bowserToadSwapPlacesYoshiBoard_FishModel->omObj1->model, 2, 1);

    for (i = 0; i >= -0x1E; i -= 2) {
        bowserToadSwapPlacesYoshiBoard_FishModel->omObj1->rot.x = i;
        HuPrcVSleep();
    }
    
    HuPrcSleep(5);

    for (; i <= 0; i += 10) {
        bowserToadSwapPlacesYoshiBoard_FishModel->omObj1->rot.x = i;
        bowserToadSwapPlacesYoshiBoard_FishShapeObj->trans.x = (i / 30.0f) + 1.0f;
        HuPrcVSleep();
    }
    
    PlaySound(0xAC);
    MBMotionShiftSetQuick(bowserToadSwapPlacesYoshiBoard_ToadModel, 0, 0);
    MBMotionEndShiftSet(bowserToadSwapPlacesYoshiBoard_ToadModel, -1, 2);
    bowserToadSwapPlacesYoshiBoard_ToadModel->flags &= ~0x1;
    MBVecDirGet(&bowserToadSwapPlacesYoshiBoard_ToadModel->coords, &bowserToadSwapPlacesYoshiBoard_ToadPos, &bowserToadSwapPlacesYoshiBoard_ToadModel->rot);
    HuVecCopyXYZ(&bowserToadSwapPlacesYoshiBoard_ToadModel->xScale, 0.5f, 0.5f, 0.5f);
    MBTweenMoveCreate(0, &bowserToadSwapPlacesYoshiBoard_ToadPos, 0xA, bowserToadSwapPlacesYoshiBoard_ToadModel);
    
    MBModelVelYZSet(bowserToadSwapPlacesYoshiBoard_ToadModel, 10.0f, -3.0f);

    for (i = 0; i < 10; i++) {
        HuVecCopyXYZ(&bowserToadSwapPlacesYoshiBoard_ToadModel->xScale, (i / 20.0f) + 0.5f, (i / 20.0f) + 0.5f, (i / 20.0f) + 0.5f);
        HuPrcVSleep();
    }
    
    HuVecCopyXYZ(&bowserToadSwapPlacesYoshiBoard_ToadModel->xScale, 1.0f, 1.0f, 1.0f);
    MBTweenTurnCreate(0, Hu3DCameraCur, 0x1E, bowserToadSwapPlacesYoshiBoard_ToadModel);
    Hu3DMotionAttrChange(*bowserToadSwapPlacesYoshiBoard_FishModel->omObj1->model, 1, 2);
    MBTweenTurnCreate(0, &bowserToadSwapPlacesYoshiBoard_FishLeavePos, 0x14, bowserToadSwapPlacesYoshiBoard_FishModel);

    for (i = 0; i < 20; i++) {
        HuPrcVSleep();
    }
    
    MBTweenMoveCreate(0, &bowserToadSwapPlacesYoshiBoard_FishLeavePos, 0xA, bowserToadSwapPlacesYoshiBoard_FishModel);

    for (i = 0; i < 10; i++) {
        MBEffSlotStart(eff1, bowserToadSwapPlacesYoshiBoard_FishModel->coords.x, bowserToadSwapPlacesYoshiBoard_FishModel->coords.y + 100.0f, bowserToadSwapPlacesYoshiBoard_FishModel->coords.z, 1);
        HuPrcVSleep();
    }

    win = CreateTextWindow(0x60, 0x3C, 0xB, 3);
    LoadStringIntoWindow(win, (void* )0x1C3, -1, -1);
    HuWinMesSpeedSet(win, 0);
    ShowTextWindow(win);
    sMBWinInputExec(win, bowserToadSwapPlacesYoshiBoard_PlayerNo);
    HideTextWindow(win);
    omSysExitReq = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Closes the scene after the fade out and returns to the board.
void bowserToadSwapPlacesYoshiBoard_ExitWait(void) {
    if (WipeStatGet() == 0) {
        bowserToadSwapPlacesYoshiBoard_BackKill();
        bowserToadSwapPlacesYoshiBoard_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Starts the fade out when the scene has ended.
void bowserToadSwapPlacesYoshiBoard_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(4, 16);
        obj->func_ptr = &bowserToadSwapPlacesYoshiBoard_ExitWait;
    }
}

// Creates the models of the scene.
void bowserToadSwapPlacesYoshiBoard_ModelInit(void) {
    MBModelInit();
    MBMotionEndShiftInit();
    bowserToadSwapPlacesYoshiBoard_BowserModel = MBModelCreate(6, &bowserToadSwapPlacesYoshiBoard_BowserMotions);
    HuVecCopyXYZ(&bowserToadSwapPlacesYoshiBoard_BowserModel->xScale, 1.5f, 1.5f, 1.5f);
    HuVecCopyXYZ(&bowserToadSwapPlacesYoshiBoard_BowserModel->coords, bowserToadSwapPlacesYoshiBoard_BowserPos.x, bowserToadSwapPlacesYoshiBoard_BowserPos.y, bowserToadSwapPlacesYoshiBoard_BowserPos.z);
    bowserToadSwapPlacesYoshiBoard_BowserModel->height = 130.0f;
    bowserToadSwapPlacesYoshiBoard_BowserModel->flags |= 1;
    bowserToadSwapPlacesYoshiBoard_BowserRideModel = MBModelCreate(0x70, NULL);
    HuVecCopyXYZ(&bowserToadSwapPlacesYoshiBoard_BowserRideModel->coords, bowserToadSwapPlacesYoshiBoard_BowserPos.x, bowserToadSwapPlacesYoshiBoard_BowserPos.y, bowserToadSwapPlacesYoshiBoard_BowserPos.z);
    bowserToadSwapPlacesYoshiBoard_BowserRideModel->height = 130.0f;
    bowserToadSwapPlacesYoshiBoard_ToadModel = MBModelCreate(7, &bowserToadSwapPlacesYoshiBoard_ToadMotions);
    HuVecCopyXYZ(&bowserToadSwapPlacesYoshiBoard_ToadModel->coords, bowserToadSwapPlacesYoshiBoard_ToadPos.x, bowserToadSwapPlacesYoshiBoard_ToadPos.y, bowserToadSwapPlacesYoshiBoard_ToadPos.z);
    bowserToadSwapPlacesYoshiBoard_FishModel = MBModelCreate(0x5C, NULL);
    HuVecCopyXYZ(&bowserToadSwapPlacesYoshiBoard_FishModel->coords, bowserToadSwapPlacesYoshiBoard_FishPos.x, bowserToadSwapPlacesYoshiBoard_FishPos.y, bowserToadSwapPlacesYoshiBoard_FishPos.z);
    HmfModelObjAttrSet(*bowserToadSwapPlacesYoshiBoard_FishModel->omObj1->model, 0x20000, 0x20000);
    Hu3DModelRemakeStatic(*bowserToadSwapPlacesYoshiBoard_FishModel->omObj1->model);
    bowserToadSwapPlacesYoshiBoard_FishShapeModel = LoadFormFile(0xA00B1, 0x2AD) & 0xFFFF;
    HmfModelObjAttrSet(bowserToadSwapPlacesYoshiBoard_FishShapeModel, 0x20000, 0x20000);
    Hu3DModelRemakeStatic(bowserToadSwapPlacesYoshiBoard_FishShapeModel);
    Hu3DModelVtxBufferCopy(*bowserToadSwapPlacesYoshiBoard_FishModel->omObj1->model);
    bowserToadSwapPlacesYoshiBoard_FishShapeObj = omAddObj(0x1000, 0, 0, -1, &bowserToadSwapPlacesYoshiBoard_FishShapeMain);
    bowserToadSwapPlacesYoshiBoard_FishShapeObj->trans.x = 1.0f;
    bowserToadSwapPlacesYoshiBoard_SpinModel = MBModelCreate(0x71, NULL);
    HuVecCopyXYZ(&bowserToadSwapPlacesYoshiBoard_SpinModel->coords, -1500.0f, 0.0f, -1500.0f);
    HuVecCopyXYZ(&bowserToadSwapPlacesYoshiBoard_SpinModel->xScale, 5.0f, 1.0f, 5.0f);
    Hu3DModelAttrChange(*bowserToadSwapPlacesYoshiBoard_SpinModel->omObj1->model, 0x80000, 0x80000);
    Hu3DModelRemakeStatic(*bowserToadSwapPlacesYoshiBoard_SpinModel->omObj1->model);
    MBModelDispOff(bowserToadSwapPlacesYoshiBoard_SpinModel);
    bowserToadSwapPlacesYoshiBoard_SpinObj = omAddObj(0x1000, 0, 0, -1, &bowserToadSwapPlacesYoshiBoard_SpinMain);
    bowserToadSwapPlacesYoshiBoard_SpinObj->trans.x = 0.0f;
}

// Removes the models of the scene.
void bowserToadSwapPlacesYoshiBoard_ModelKill(void) {
    if (bowserToadSwapPlacesYoshiBoard_BowserModel != NULL) {
        MBModelKill(bowserToadSwapPlacesYoshiBoard_BowserModel);
    }
    
    if (bowserToadSwapPlacesYoshiBoard_FishModel != NULL) {
        MBModelKill(bowserToadSwapPlacesYoshiBoard_FishModel);
    }
    
    if (bowserToadSwapPlacesYoshiBoard_ToadModel != NULL) {
        MBModelKill(bowserToadSwapPlacesYoshiBoard_ToadModel);
    }
    
    if (bowserToadSwapPlacesYoshiBoard_BowserRideModel != NULL) {
        MBModelKill(bowserToadSwapPlacesYoshiBoard_BowserRideModel);
    }

    if (bowserToadSwapPlacesYoshiBoard_SpinModel != NULL) {
        MBModelKill(bowserToadSwapPlacesYoshiBoard_SpinModel);
    }
    
    if (bowserToadSwapPlacesYoshiBoard_FishShapeModel != -1) {
        Hu3DModelKill(bowserToadSwapPlacesYoshiBoard_FishShapeModel);
    }
    
    if (bowserToadSwapPlacesYoshiBoard_FishShapeObj != NULL) {
        omDelObj(bowserToadSwapPlacesYoshiBoard_FishShapeObj);
    }

    if (bowserToadSwapPlacesYoshiBoard_SpinObj != NULL) {
        omDelObj(bowserToadSwapPlacesYoshiBoard_SpinObj);
    }
    
    MBMotionEndShiftClose();
}

// Sets up the camera and loads the background picture.
void bowserToadSwapPlacesYoshiBoard_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    if (GwCommon.boardWork[5] == 0) {
        LoadBackgroundIndex(0x16);
    } else {
        LoadBackgroundIndex(0x17);
    }
}

// Removes the background picture.
void bowserToadSwapPlacesYoshiBoard_BackKill(void) {
    MBBackKill();
    MBBackClose();
}
