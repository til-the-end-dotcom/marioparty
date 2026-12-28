// Board scene on Peach's Birthday Cake: a Piranha Plant steals a star from the player and gives it to the player who planted it
// (see overlay 0x4A). A player without stars only gets a remark from the Goomba.
#include "engine/process.h"
#include "289BA0.h"

Object* piranhaPlantStarStealPeachBoard_PlantModel = 0;
Object* piranhaPlantStarStealPeachBoard_OwnerMarkModel = 0; // shows whose plant it is, one model for each character
Object* piranhaPlantStarStealPeachBoard_GoombaModel = 0;
Object* piranhaPlantStarStealPeachBoard_StarModel = 0;
s32 piranhaPlantStarStealPeachBoard_SprGroup = -1;
s32 piranhaPlantStarStealPeachBoard_SprAnim = -1;
s32 piranhaPlantStarStealPeachBoard_EffModel = -1; // effect at the player (file 0x1D), -1: none
s32 piranhaPlantStarStealPeachBoard_EffModel2 = -1; // effect at the player (file 0x1E), -1: none
void* piranhaPlantStarStealPeachBoard_StarTrail = 0; // the sparkles behind the star

//bss
extern Object* piranhaPlantStarStealPeachBoard_PlayerModel;

Vec3f piranhaPlantStarStealPeachBoard_PlantPos = { -80.0f, 0.0f, 1310.0f };
Vec3f piranhaPlantStarStealPeachBoard_PlantLeavePos = { -280.0f, -400.0f, 1310.0f }; // the plant moves here after the theft
Vec3f piranhaPlantStarStealPeachBoard_PlayerPos = { 115.0f, 0.0f, 1520.0f };
Vec3f piranhaPlantStarStealPeachBoard_OwnerMarkPos = { -145.0f, 0.0f, 1440.0f };
Vec3f piranhaPlantStarStealPeachBoard_GoombaPos = { 450.0f, 0.0f, 785.0f };
// the plant turns to this point when there is no star to steal
Vec3f piranhaPlantStarStealPeachBoard_PlantLookPos = { -80.0f, 0.0f, 785.0f };

static s16 piranhaPlantStarStealPeachBoard_MotionsMario[] = { // motion files, read as 32 bit numbers: how many, then their numbers
    0x0000, 0x0002, 0x0001, 0x000A, 0x0001, 0x000F
};

static s16 piranhaPlantStarStealPeachBoard_MotionsLuigi[] = {
    0x0000, 0x0002, 0x0002, 0x000A, 0x0002, 0x000F
};

static s16 piranhaPlantStarStealPeachBoard_MotionsPeach[] = {
    0x0000, 0x0002, 0x0006, 0x000A, 0x0006, 0x000F
};

static s16 piranhaPlantStarStealPeachBoard_MotionsYoshi[] = {
    0x0000, 0x0002, 0x0003, 0x000A, 0x0003, 0x000F
};

static s16 piranhaPlantStarStealPeachBoard_MotionsWario[] = {
    0x0000, 0x0002, 0x0004, 0x000A, 0x0004, 0x000F
};

static s16 piranhaPlantStarStealPeachBoard_MotionsDK[] = {
    0x0000, 0x0002, 0x0005, 0x000A, 0x0005, 0x000F
};

static s16* piranhaPlantStarStealPeachBoard_PlayerMotions[] = { // the motion files of each character
    piranhaPlantStarStealPeachBoard_MotionsMario, piranhaPlantStarStealPeachBoard_MotionsLuigi, piranhaPlantStarStealPeachBoard_MotionsPeach, piranhaPlantStarStealPeachBoard_MotionsYoshi, piranhaPlantStarStealPeachBoard_MotionsWario, piranhaPlantStarStealPeachBoard_MotionsDK
};

static s32 piranhaPlantStarStealPeachBoard_PlantMotions[] = { 00000003, 0x0000004A, 0x00000049, 0x0000004E, 0x00000000 };

// Overlay entry: sets up the scene.
void piranhaPlantStarStealPeachBoard_OvlEntry(void) {
    piranhaPlantStarStealPeachBoard_PlayerNo = GwSystem.curPlayerIndex;
    omInitObjMan(0x32, 0x32);
    piranhaPlantStarStealPeachBoard_BackInit();
    piranhaPlantStarStealPeachBoard_ModelInit();
    MBStatusInit();
    MBStatusColorSet(0, GwPlayer[0].turn_status);
    MBStatusColorSet(1, GwPlayer[1].turn_status);
    MBStatusColorSet(2, GwPlayer[2].turn_status);
    MBStatusColorSet(3, GwPlayer[3].turn_status);
    HuWinInit();
    omAddPrcObj(piranhaPlantStarStealPeachBoard_Main, 0x300, 0, 0);
    omAddObj(0x1000, 0, 0, -1, &piranhaPlantStarStealPeachBoard_ExitCheck);
    SetFadeInTypeAndTime(1, 0x10);
}

// The scene itself: the plant bites, the star flies up, the picture changes to the owner of the plant and the star comes down there.
void piranhaPlantStarStealPeachBoard_Main(void) {
    Vec3f lookPos;
    f32 posOrAngle;
    f32 radius;
    s32 windowID;
    Object* star;
    s32 i;
    u8 playerNo;
    f32 *posX;

    MBMusicFadeDown();
    HuPrcSleep(0x1A);
    
    if (GwPlayer[piranhaPlantStarStealPeachBoard_PlayerNo].stars == 0) {
        MBTweenTurnCreate(0, &piranhaPlantStarStealPeachBoard_PlantLookPos, 5, piranhaPlantStarStealPeachBoard_PlantModel);
        HuPrcSleep(0x14);
        PlaySound(0x96);
        lookPos.x = piranhaPlantStarStealPeachBoard_GoombaModel->coords.x - 100.0f;
        lookPos.y = piranhaPlantStarStealPeachBoard_GoombaModel->coords.y;
        lookPos.z = piranhaPlantStarStealPeachBoard_GoombaModel->coords.z;
        MBVecDirGet(&piranhaPlantStarStealPeachBoard_GoombaModel->coords, &lookPos, &piranhaPlantStarStealPeachBoard_GoombaModel->rot);
        posOrAngle = piranhaPlantStarStealPeachBoard_GoombaPos.x;

        for (; posOrAngle >= 295.0f; posOrAngle -= 50.0f) {
            piranhaPlantStarStealPeachBoard_GoombaModel->coords.x = posOrAngle;
            HuPrcVSleep();
        }

        MBTweenTurnCreate(0, &piranhaPlantStarStealPeachBoard_GoombaPos, 0xA, piranhaPlantStarStealPeachBoard_PlayerModel);
        piranhaPlantStarStealPeachBoard_GoombaModel->coords.x = 295.0f;
        HuPrcVSleep();
        MBTweenTurnCreate(0, &piranhaPlantStarStealPeachBoard_PlayerModel->coords, 0xA, piranhaPlantStarStealPeachBoard_GoombaModel);
        HuPrcSleep(0xA);
        windowID = CreateTextWindow(0x6E, 0x28, 0xF, 4);
        LoadStringIntoWindow(windowID, (void*)0x1A2, -1, -1);
        HuWinMesSpeedSet(windowID, 0);
        ShowTextWindow(windowID);
        PlaySound(0x435);
        sMBWinInputExec(windowID, piranhaPlantStarStealPeachBoard_PlayerNo);
        HideTextWindow(windowID);
        PlaySound(0x97);
        posOrAngle = piranhaPlantStarStealPeachBoard_GoombaModel->coords.x;

        for (; posOrAngle <= piranhaPlantStarStealPeachBoard_GoombaPos.x; posOrAngle += 50.0f) {
            piranhaPlantStarStealPeachBoard_GoombaModel->coords.x = posOrAngle;
            HuPrcVSleep();
        }   
        
    } else {
        MBMotionShiftSetQuick(piranhaPlantStarStealPeachBoard_PlantModel, 0, 0);
        MBMotionEndShiftSet(piranhaPlantStarStealPeachBoard_PlantModel, 1, 2);
        for (i = 0; i < 45; i++) {
            if (i == 0xF) {
                PlaySound(0x9D);
            } else if (i == 0x1E) {
                PlaySound(0x9D);
            }
            HuPrcVSleep();
        }

        MBMotionSet(piranhaPlantStarStealPeachBoard_PlayerModel, 0, 0);
        piranhaPlantStarStealPeachBoard_EffModel2 = LoadFormFile(0x1E, 0x6B9);
        Hu3DModelPosSet(piranhaPlantStarStealPeachBoard_EffModel2, piranhaPlantStarStealPeachBoard_PlayerModel->coords.x, piranhaPlantStarStealPeachBoard_PlayerModel->coords.y, piranhaPlantStarStealPeachBoard_PlayerModel->coords.z);
        Hu3DModelScaleSet(piranhaPlantStarStealPeachBoard_EffModel2, 0.5f, 0.5f, 0.5f);
        MBStatusFaceReset(piranhaPlantStarStealPeachBoard_PlayerNo, 2);
        GwPlayer[piranhaPlantStarStealPeachBoard_PlayerNo].stars -= 1;
        CharFXPlayPlayer(0x44A, playerNo = piranhaPlantStarStealPeachBoard_PlayerNo); //CharFXPlayPlayer(0x44A, piranhaPlantStarStealPeachBoard_PlayerNo);
        MBPlayerVibrateSet(piranhaPlantStarStealPeachBoard_PlayerNo, 6);
        PlaySound(0x6D);
        PlaySound(0x44);
        piranhaPlantStarStealPeachBoard_StarModel = MBModelCreate(0x40, NULL);
        piranhaPlantStarStealPeachBoard_StarModel->coords.x = piranhaPlantStarStealPeachBoard_PlayerPos.x;
        piranhaPlantStarStealPeachBoard_StarModel->coords.y = piranhaPlantStarStealPeachBoard_PlayerPos.y + 200.0f;
        piranhaPlantStarStealPeachBoard_StarModel->coords.z = piranhaPlantStarStealPeachBoard_PlayerPos.z;
        piranhaPlantStarStealPeachBoard_StarModel->xScale = 0.5f;
        piranhaPlantStarStealPeachBoard_StarModel->yScale = 0.5f;
        piranhaPlantStarStealPeachBoard_StarModel->zScale = 0.5f;
        piranhaPlantStarStealPeachBoard_StarTrail = MBTrailCreate(piranhaPlantStarStealPeachBoard_StarModel, 0);
        posOrAngle = 0.0f;
        radius = 7.0f;
        for(i = 0; i < 0x15F; i += 5) {
            
            star = piranhaPlantStarStealPeachBoard_StarModel;
                //star->coords.x = piranhaPlantStarStealPeachBoard_PlayerPos.x + (sinf((i * 5) * (M_PI/180)) * radius) ;
            posX = &piranhaPlantStarStealPeachBoard_PlayerPos.x;
            star->coords.x = (*posX) + (sinf((i * 5) * (M_PI/180)) * radius);
            
            star = piranhaPlantStarStealPeachBoard_StarModel;
            star->coords.y = piranhaPlantStarStealPeachBoard_PlayerPos.y + 200.0f + (i / 2);
            
            star->coords.z = piranhaPlantStarStealPeachBoard_PlayerPos.z + (cosf((i * 5) * (M_PI/180)) * radius);
            star = piranhaPlantStarStealPeachBoard_StarModel;
            
            star->rot.x = sinf(posOrAngle * (M_PI/180));
            star = piranhaPlantStarStealPeachBoard_StarModel;
            
            star->rot.z = cosf(posOrAngle * (M_PI/180));
            
            if (i == 0x78) {
                MBTweenMoveCreate(0, &piranhaPlantStarStealPeachBoard_PlantLeavePos, 0x32, piranhaPlantStarStealPeachBoard_PlantModel);
            }
            if (i == 0x4B) {
                PlaySound(0x9E);
                piranhaPlantStarStealPeachBoard_EffModel = LoadFormFile(0x1D, 0x6B9);
                Hu3DModelPosSet(piranhaPlantStarStealPeachBoard_EffModel, piranhaPlantStarStealPeachBoard_PlayerModel->coords.x, piranhaPlantStarStealPeachBoard_PlayerModel->coords.y, piranhaPlantStarStealPeachBoard_PlayerModel->coords.z);
            }
            HuPrcVSleep();
            posOrAngle += 10.0f;
            radius += 0.0f;
        }
        
        InitFadeOut(0, 0x10);
        HuPrcSleep(0x1A);
        // From here on the player model is the owner of the plant: boardWork[14] is the space, and its entry the player
        MBModelKill(piranhaPlantStarStealPeachBoard_PlayerModel);
        MBModelKill(piranhaPlantStarStealPeachBoard_PlantModel);
        MBModelKill(piranhaPlantStarStealPeachBoard_OwnerMarkModel);
        piranhaPlantStarStealPeachBoard_PlantModel = NULL;
        piranhaPlantStarStealPeachBoard_OwnerMarkModel = NULL;
        piranhaPlantStarStealPeachBoard_SprClose();
        piranhaPlantStarStealPeachBoard_PlayerModel = MBModelCreate(MBPlayerModelNoGet(GwCommon.boardWork[GwCommon.boardWork[14]]), piranhaPlantStarStealPeachBoard_PlayerMotions[GwPlayer[GwCommon.boardWork[GwCommon.boardWork[14]]].character]);
        piranhaPlantStarStealPeachBoard_PlayerModel->coords.x = 0.0f;
        piranhaPlantStarStealPeachBoard_PlayerModel->coords.y = piranhaPlantStarStealPeachBoard_PlayerPos.y;
        piranhaPlantStarStealPeachBoard_PlayerModel->coords.z = piranhaPlantStarStealPeachBoard_PlayerPos.z;
        HuCharFaceMotionLoad(*piranhaPlantStarStealPeachBoard_PlayerModel->omObj1->model, GwPlayer[GwCommon.boardWork[GwCommon.boardWork[14]]].character, 0x80);
        MBVecDirGet(&piranhaPlantStarStealPeachBoard_PlayerModel->coords, &Hu3DCameraCur->pos, &piranhaPlantStarStealPeachBoard_PlayerModel->rot);
        SetFadeInTypeAndTime(0, 0x10);
        HuPrcSleep(0x1A);
        MBMusicPauseFadeDown();
        PlaySound(0x44);
        posOrAngle = 0.0f;

        for (i = 0x15E; i >= 0; i -= 0x0A) {
            star = piranhaPlantStarStealPeachBoard_StarModel;
            star->coords.x = 0.0f;
            star->coords.y = piranhaPlantStarStealPeachBoard_PlayerPos.y + 200.0f + (i / 2);
            star->coords.z = piranhaPlantStarStealPeachBoard_PlayerPos.z;
            posOrAngle += 10.0f;
            star->rot.x = sinf(posOrAngle * (M_PI/180));
            star = piranhaPlantStarStealPeachBoard_StarModel;
            star->rot.z = cosf(posOrAngle * (M_PI/180));
            HuPrcVSleep();
        }
        
        PlaySound(0x474);
        MBPlayerVibrateSet(GwCommon.boardWork[GwCommon.boardWork[14]], 4);
        MBModelKill(piranhaPlantStarStealPeachBoard_StarModel);
        piranhaPlantStarStealPeachBoard_StarModel = NULL;
        MBTrailStop(piranhaPlantStarStealPeachBoard_StarTrail);
        piranhaPlantStarStealPeachBoard_StarTrail = NULL;
        MBMotionSet(piranhaPlantStarStealPeachBoard_PlayerModel, 1, 0U);
        HuCharFaceMotionLink(*piranhaPlantStarStealPeachBoard_PlayerModel->omObj1->model, GwPlayer[GwCommon.boardWork[GwCommon.boardWork[14]]].character, 0x81);
        MBStatusFaceReset(GwCommon.boardWork[GwCommon.boardWork[14]], 1);

        if (GwPlayer[GwCommon.boardWork[GwCommon.boardWork[14]]].stars < 99) {
            GwPlayer[GwCommon.boardWork[GwCommon.boardWork[14]]].stars++;
        }
        
        HuPrcSleep(0x24);
        CharFXPlay(0x443, GwPlayer[GwCommon.boardWork[GwCommon.boardWork[14]]].character);
        HuPrcSleep(0x30);
        MBMusicPauseFadeUp();
        // The plant is used up
        GwCommon.boardWork[GwCommon.boardWork[14]] = -1;
    }
    
    omSysExitReq = 1;
    
    while (1) {
        HuPrcVSleep();
    }
    
}

// Closes the scene after the fade out and returns to the board.
void piranhaPlantStarStealPeachBoard_ExitWait(void) {
    if (WipeStatGet() == 0) {
        piranhaPlantStarStealPeachBoard_BackKill();
        piranhaPlantStarStealPeachBoard_ModelKill();
        MBStatusClose();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Starts the fade out when the scene has ended.
void piranhaPlantStarStealPeachBoard_ExitCheck(omObjData* obj) {
    if (omSysExitReq != 0) {
        InitFadeOut(1, 0x10);
        obj->func_ptr = &piranhaPlantStarStealPeachBoard_ExitWait;
    }
}

// Creates the sprite in the middle of the screen (picture file 0xA0101).
void piranhaPlantStarStealPeachBoard_SprInit(void) {
    void* data;

    piranhaPlantStarStealPeachBoard_SprGroup = SprCreate(1, 5);
    data = DataRead(0xA0101);
    piranhaPlantStarStealPeachBoard_SprAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(piranhaPlantStarStealPeachBoard_SprGroup, 0, piranhaPlantStarStealPeachBoard_SprAnim, 0);
    SprPrioSet(piranhaPlantStarStealPeachBoard_SprGroup, 0, 0x47F4);
    SprAttrSet(piranhaPlantStarStealPeachBoard_SprGroup, 0, 0x1000U);
    SprPosSet(piranhaPlantStarStealPeachBoard_SprGroup, 0, 0xA0, 0x78);
}

// Removes the sprite if it is there.
void piranhaPlantStarStealPeachBoard_SprClose(void) {
    if (piranhaPlantStarStealPeachBoard_SprGroup != -1) {
        SprKill(piranhaPlantStarStealPeachBoard_SprGroup);
        piranhaPlantStarStealPeachBoard_SprGroup = -1;
    }
    if (piranhaPlantStarStealPeachBoard_SprAnim != -1) {
        SprAnimKill(piranhaPlantStarStealPeachBoard_SprAnim);
        piranhaPlantStarStealPeachBoard_SprAnim = -1;
    }
}

// Creates the models of the scene.
void piranhaPlantStarStealPeachBoard_ModelInit(void) {
    MBModelInit();
    MBMotionEndShiftInit();
    piranhaPlantStarStealPeachBoard_PlantModel = MBModelCreate(0xC, &piranhaPlantStarStealPeachBoard_PlantMotions);
    HuVecCopyXYZ(&piranhaPlantStarStealPeachBoard_PlantModel->coords, piranhaPlantStarStealPeachBoard_PlantPos.x, piranhaPlantStarStealPeachBoard_PlantPos.y, piranhaPlantStarStealPeachBoard_PlantPos.z);
    HuVecCopyXYZ(&piranhaPlantStarStealPeachBoard_PlantModel->rot, 1.0f, 0.0f, 0.0f);
    piranhaPlantStarStealPeachBoard_GoombaModel = MBModelCreate(0xB, NULL);
    piranhaPlantStarStealPeachBoard_GoombaModel->coords.x = piranhaPlantStarStealPeachBoard_GoombaPos.x;
    piranhaPlantStarStealPeachBoard_GoombaModel->coords.y = piranhaPlantStarStealPeachBoard_GoombaPos.y;
    piranhaPlantStarStealPeachBoard_GoombaModel->coords.z = piranhaPlantStarStealPeachBoard_GoombaPos.z;
    MBVecDirGet(&piranhaPlantStarStealPeachBoard_GoombaModel->coords, &Hu3DCameraCur->pos, &piranhaPlantStarStealPeachBoard_GoombaModel->rot);
    piranhaPlantStarStealPeachBoard_PlayerModel = MBModelCreate(MBPlayerModelNoGet(piranhaPlantStarStealPeachBoard_PlayerNo), piranhaPlantStarStealPeachBoard_PlayerMotions[GwPlayer[piranhaPlantStarStealPeachBoard_PlayerNo].character]);
    piranhaPlantStarStealPeachBoard_PlayerModel->coords.x = piranhaPlantStarStealPeachBoard_PlayerPos.x;
    piranhaPlantStarStealPeachBoard_PlayerModel->coords.y = piranhaPlantStarStealPeachBoard_PlayerPos.y;
    piranhaPlantStarStealPeachBoard_PlayerModel->coords.z = piranhaPlantStarStealPeachBoard_PlayerPos.z;
    MBVecDirGet(&piranhaPlantStarStealPeachBoard_PlayerModel->coords, &piranhaPlantStarStealPeachBoard_PlantModel->coords, &piranhaPlantStarStealPeachBoard_PlayerModel->rot);
    piranhaPlantStarStealPeachBoard_OwnerMarkModel = MBModelCreate((GwPlayer[GwCommon.boardWork[GwCommon.boardWork[14]]].character + 0x1D), NULL);
    piranhaPlantStarStealPeachBoard_OwnerMarkModel->coords.x = piranhaPlantStarStealPeachBoard_OwnerMarkPos.x;
    piranhaPlantStarStealPeachBoard_OwnerMarkModel->coords.y = piranhaPlantStarStealPeachBoard_OwnerMarkPos.y;
    piranhaPlantStarStealPeachBoard_OwnerMarkModel->coords.z = piranhaPlantStarStealPeachBoard_OwnerMarkPos.z;
    piranhaPlantStarStealPeachBoard_OwnerMarkModel->omObj1->rot.z = 10.0f;
}

// Removes the models of the scene.
void piranhaPlantStarStealPeachBoard_ModelKill(void) {
    MBModelKill(piranhaPlantStarStealPeachBoard_PlayerModel);
    MBModelKill(piranhaPlantStarStealPeachBoard_GoombaModel);
    
    if (piranhaPlantStarStealPeachBoard_PlantModel != NULL) {
        MBModelKill(piranhaPlantStarStealPeachBoard_PlantModel);
    }
    
    if (piranhaPlantStarStealPeachBoard_OwnerMarkModel != NULL) {
        MBModelKill(piranhaPlantStarStealPeachBoard_OwnerMarkModel);
    }
    
    if (piranhaPlantStarStealPeachBoard_StarModel != NULL) {
        MBModelKill(piranhaPlantStarStealPeachBoard_StarModel);
    }
    
    if (piranhaPlantStarStealPeachBoard_StarTrail != NULL) {
        MBTrailStop(piranhaPlantStarStealPeachBoard_StarTrail);
    }
    
    if (piranhaPlantStarStealPeachBoard_EffModel != -1) {
        Hu3DModelKill(piranhaPlantStarStealPeachBoard_EffModel);
    }
    
    if (piranhaPlantStarStealPeachBoard_EffModel2 != -1) {
        Hu3DModelKill(piranhaPlantStarStealPeachBoard_EffModel2);
    }
    MBMotionEndShiftClose();
}

// Sets up the camera and loads the background picture.
void piranhaPlantStarStealPeachBoard_BackInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    LoadBackgroundData(FE2310_ROM_START);
    LoadBackgroundIndex(9);
    piranhaPlantStarStealPeachBoard_SprInit();
}

// Removes the background picture.
void piranhaPlantStarStealPeachBoard_BackKill(void) {
    MBBackKill();
    MBBackClose();
    piranhaPlantStarStealPeachBoard_SprClose();
}
