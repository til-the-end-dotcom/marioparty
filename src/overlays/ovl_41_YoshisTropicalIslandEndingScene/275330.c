// Ending of Eternal Star: Bowser and Baby Bowser are thrown away, and all fly with the big star.

#include "common.h"
#include "275330.h"

const Vec3f yoshisTropicalIslandEndingScene_EternalPlayerPosTbl[] = {
    { 0.0f, 250.0f, 525.0f },
    { -75.0f, 250.0f, 525.0f },
    { 75.0f, 250.0f, 500.0f },
    { -175.0f, 250.0f, 475.0f },
};

const Vec3f yoshisTropicalIslandEndingScene_EternalGuestPosTbl[] = {
    { 0.0f, 0.0f, 4500.0f },
    { 150.0f, 250.0f, 575.0f },
    { -125.0f, 250.0f, 300.0f },
    { 187.5f, 250.0f, 200.0f },
    { 1000.0f, 750.0f, 550.0f },
};

typedef struct StarInfo {
/* 0x00 */ char pad_00[0x2C];
/* 0x2C */ f32 rotZ;
} StarInfo;
typedef struct StarSwingWork {
/* 0x00 */ char pad_00[0x24];
/* 0x24 */ f32 angle;
} StarSwingWork;
extern Object *yoshisTropicalIslandEndingScene_ModelObj[];

extern Vec yoshisTropicalIslandEndingScene_EternalCameraPos;
extern Vec yoshisTropicalIslandEndingScene_EternalCameraTarget;
extern Vec yoshisTropicalIslandEndingScene_EternalCameraUp;
void yoshisTropicalIslandEndingScene_EternalLeaveScene(void);
void yoshisTropicalIslandEndingScene_EternalFlyScene(void);
s32 MBSprSlotCreate(s32 dataNum, u16 prio, s16 x, s16 y);
void MBSprSlotScaleSet(s32 index, f32 x, f32 y);
void MBSprSlotColorSet(s32 index, u8 r, u8 g, u8 b);
void yoshisTropicalIslandEndingScene_EternalStarSwing(omObjData *arg0);
void MBSprSlotPosSet(s32 index, s32 x, s32 y);

void yoshisTropicalIslandEndingScene_EternalStarTurn(StarSwingWork *work) {
    StarInfo *info;

    info = yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1;
    info->rotZ = sinf((work->angle * 0.017453292519943295)) * 15.0f;
    work->angle = work->angle + 5.0f;
}

void MBPlayerModelCreate(s16 index, void *param_2);

void MBPlayerModelNormalSet(s16 index);

void MBBackTPLvlSet(s32 arg0);

void MBSprSlotKill(s32 index);

// Eternal Star: the star flies away and ends as a small flash. The players are loaded but hidden.
void yoshisTropicalIslandEndingScene_EternalLeaveScene(void) {
    s32 sprite;
    s32 i;
    f32 scale;

    for (i = 0; i < 4; i++) {
        MBPlayerModelCreate(GwCommon.boardWork[i], (void *) yoshisTropicalIslandEndingScene_EternalCharMotTbl[GwPlayer[GwCommon.boardWork[i]].character]);
        MBPlayerModelNormalSet(GwCommon.boardWork[i]);
        HuCharFaceMotionLoad(*GwPlayer[GwCommon.boardWork[i]].player_obj->omObj1->model, GwPlayer[GwCommon.boardWork[i]].character, 0x80);
        GwPlayer[GwCommon.boardWork[i]].flags |= 4;
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[i]].player_obj->coords, yoshisTropicalIslandEndingScene_EternalPlayerPosTbl[i].x + yoshisTropicalIslandEndingScene_EternalGuestPosTbl[0].x, yoshisTropicalIslandEndingScene_EternalPlayerPosTbl[i].y + yoshisTropicalIslandEndingScene_EternalGuestPosTbl[0].y, yoshisTropicalIslandEndingScene_EternalPlayerPosTbl[i].z + yoshisTropicalIslandEndingScene_EternalGuestPosTbl[0].z);
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[i]].player_obj->xScale, 0.75f, 0.75f, 0.75f);
        MBModelDispOff(GwPlayer[GwCommon.boardWork[i]].player_obj);
    }
    yoshisTropicalIslandEndingScene_ModelObj[0] = MBModelCreate(0x68, NULL);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, yoshisTropicalIslandEndingScene_EternalPathTbl[0].x, yoshisTropicalIslandEndingScene_EternalPathTbl[0].y, yoshisTropicalIslandEndingScene_EternalPathTbl[0].z);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->xScale, 14.0f, 14.0f, 14.0f);
    yoshisTropicalIslandEndingScene_TaskObj[0] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_EternalStarTurn);
    yoshisTropicalIslandEndingScene_TaskObj[0]->rot.x = 0.0f;
    SetFadeInTypeAndTime(0, 48);
    HuPrcSleep(48);
    HuPrcSleep(20);
    MBTweenArcCreate(yoshisTropicalIslandEndingScene_ModelObj[0], &yoshisTropicalIslandEndingScene_EternalPathTbl[1], 90, &yoshisTropicalIslandEndingScene_EternalPathTbl[3]);
    MBTweenTurnCreate(0, &yoshisTropicalIslandEndingScene_EternalPathTbl[1], 90, yoshisTropicalIslandEndingScene_ModelObj[0]);
    HuPrcSleep(120);
    MBBackTPLvlSet(0x40);
    Hu3DBackClearSet(0);
    MBTweenArcCreate(yoshisTropicalIslandEndingScene_ModelObj[0], &yoshisTropicalIslandEndingScene_EternalPathTbl[2], 10, &yoshisTropicalIslandEndingScene_EternalPathTbl[4]);
    for (i = 0; i < 10; i++) {
        yoshisTropicalIslandEndingScene_ModelObj[0]->xScale -= 1.0;
        yoshisTropicalIslandEndingScene_ModelObj[0]->yScale -= 1.0;
        yoshisTropicalIslandEndingScene_ModelObj[0]->zScale -= 1.0;
        HuPrcVSleep();
    }
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj[0]);
    MBModelKill(yoshisTropicalIslandEndingScene_ModelObj[0]);
    yoshisTropicalIslandEndingScene_TaskObj[0] = NULL;
    yoshisTropicalIslandEndingScene_ModelObj[0] = NULL;
    MBBackTPLvlSet(0xFF);
    Hu3DBackClearSet(1);
    sprite = MBSprSlotCreate(0xA0161, 10, 160, 50);
    MBSprSlotColorSet(sprite, 0xFF, 0xFF, 0xFF);
    for (scale = 0.0f; scale < 2.0f; scale += 0.5) {
        MBSprSlotScaleSet(sprite, scale, scale);
        HuPrcVSleep();
    }
    for (; scale >= 0.0f; scale -= 0.5) {
        MBSprSlotScaleSet(sprite, scale, scale);
        HuPrcVSleep();
    }
    MBSprSlotScaleSet(sprite, 0.0f, 0.0f);
    InitFadeOut(0, 20);
    HuPrcSleep(20);
    MBSprSlotKill(sprite);
    MBBackKill();
}

// Turns the sky and moves its picture.
void yoshisTropicalIslandEndingScene_EternalSkyMain(omObjData *obj) {
    s16 size[2];
    f32 angle;

    obj->scale.y += 6.0f;
    angle = obj->rot.x;
    if (angle >= 360.0f) {
        angle -= 360.0f;
    }
    size[0] = obj->trans.x;
    size[1] = obj->trans.y;
    Hu3DModelTexScrollSet(yoshisTropicalIslandEndingScene_ModelNo15Low, obj->scale.x, obj->scale.y, (u16) size[0], (u16) size[1]);
    Hu3DModelRotSet(yoshisTropicalIslandEndingScene_ModelNo15Low, 0.0f, 0.0f, angle);
    if (obj->scale.y > size[1]) {
        obj->scale.y -= size[1];
    }
    obj->rot.x = angle + 0.1f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
}

void yoshisTropicalIslandEndingScene_EternalCameraMain(omObjData *obj) {
    while (1) {
    Hu3DCamSetPerspective(0, 20.0f, 80.0f, 12000.0f);
    Hu3DCamSetPositionOrientation(0, &yoshisTropicalIslandEndingScene_EternalCameraPos, &yoshisTropicalIslandEndingScene_EternalCameraTarget, &yoshisTropicalIslandEndingScene_EternalCameraUp);
    Hu3DCamUpdateMtx(0);
    HuPrcVSleep();
    }
}

void yoshisTropicalIslandEndingScene_EternalFloatMain(omObjData *obj) {
    yoshisTropicalIslandEndingScene_ModelObj[obj->work[0]]->height = sinf(obj->rot.y * 0.017453292519943295) * 10.0f + obj->trans.y;
    obj->rot.y -= 5.0f;
    if (obj->rot.y <= -360.0f) {
        obj->rot.y += 360.0f;
    }
}

void yoshisTropicalIslandEndingScene_EternalStarSwing2(omObjData *obj) {
    obj->rot.x += 5.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
    yoshisTropicalIslandEndingScene_ModelObj4[0]->omObj1->rot.x = 0.0f;
    yoshisTropicalIslandEndingScene_ModelObj4[0]->omObj1->rot.y = 0.0f;
    yoshisTropicalIslandEndingScene_ModelObj4[0]->omObj1->rot.z = sinf(obj->rot.x * 0.017453292519943295) * 10.0f;
}

// Eternal Star: the players and the guests fly through the sky.
void yoshisTropicalIslandEndingScene_EternalFlyScene(void) {
    Vec3f pos;
    s32 i;
    s32 j;

    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    yoshisTropicalIslandEndingScene_EternalCameraPos.x = 0.0f;
    yoshisTropicalIslandEndingScene_EternalCameraPos.y = 1000.0f;
    yoshisTropicalIslandEndingScene_EternalCameraPos.z = 5000.0f;
    yoshisTropicalIslandEndingScene_EternalCameraTarget.x = 0.0f;
    yoshisTropicalIslandEndingScene_EternalCameraTarget.y = 0.0f;
    yoshisTropicalIslandEndingScene_EternalCameraTarget.z = 3000.0f;
    yoshisTropicalIslandEndingScene_EternalCameraUp.x = 0.0f;
    yoshisTropicalIslandEndingScene_EternalCameraUp.y = 1.0f;
    yoshisTropicalIslandEndingScene_EternalCameraUp.z = 0.0f;
    yoshisTropicalIslandEndingScene_EternalCameraProc = omAddPrcObj(yoshisTropicalIslandEndingScene_EternalCameraMain, 0x1001, 0, 0);
    omPrcSetStatBit(yoshisTropicalIslandEndingScene_EternalCameraProc, 0x80);
    Hu3DCamSetPerspective(0, 20.0f, 80.0f, 4000.0f);
    Hu3DCamSetPositionOrientation(0, &yoshisTropicalIslandEndingScene_EternalCameraPos, &yoshisTropicalIslandEndingScene_EternalCameraTarget, &yoshisTropicalIslandEndingScene_EternalCameraUp);
    Hu3DCamUpdateMtx(0);
    yoshisTropicalIslandEndingScene_ModelNo15 = LoadFormFile(0xA0160, 0x2A9);
    Hu3DModelPosSet(yoshisTropicalIslandEndingScene_ModelNo15Low, 0.0f, 0.0f, -2000.0f);
    Hu3DModelScaleSet(yoshisTropicalIslandEndingScene_ModelNo15Low, 1.0f, 1.0f, 3.0f);
    Hu3DModelCameraSet(yoshisTropicalIslandEndingScene_ModelNo15Low, 1);
    D_80110284_YoshisTropicalIslandEndingScene = 0;
    D_80110288_YoshisTropicalIslandEndingScene = 0;
    HuTexSizeGet("nagare_IA44", yoshisTropicalIslandEndingScene_EternalTexSize);
    Hu3DModelVtxBufferCopy(yoshisTropicalIslandEndingScene_ModelNo15Low);
    yoshisTropicalIslandEndingScene_TaskObj6[9] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_EternalSkyMain);
    omSetRot(yoshisTropicalIslandEndingScene_TaskObj6[9], 0.0f, 0.0f, 0.0f);
    omSetSca(yoshisTropicalIslandEndingScene_TaskObj6[9], 0.0f, 0.0f, 0.0f);
    omSetTra(yoshisTropicalIslandEndingScene_TaskObj6[9], yoshisTropicalIslandEndingScene_EternalTexSize[0], yoshisTropicalIslandEndingScene_EternalTexSize[1], 0.0f);
    for (i = 0; i < 5; i++) {
        yoshisTropicalIslandEndingScene_ModelObj[i] = MBModelCreate(yoshisTropicalIslandEndingScene_EternalModelTbl[i], NULL);
        if (i == 0) {
            HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, yoshisTropicalIslandEndingScene_EternalGuestPosTbl[i].x, yoshisTropicalIslandEndingScene_EternalGuestPosTbl[i].y, yoshisTropicalIslandEndingScene_EternalGuestPosTbl[i].z);
            Hu3DModelTaskModeSet(*yoshisTropicalIslandEndingScene_ModelObj[i]->omObj1->model, 0);
        } else {
            HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, yoshisTropicalIslandEndingScene_EternalGuestPosTbl[i].x + yoshisTropicalIslandEndingScene_EternalGuestPosTbl[0].x, yoshisTropicalIslandEndingScene_EternalGuestPosTbl[i].y + yoshisTropicalIslandEndingScene_EternalGuestPosTbl[0].y, yoshisTropicalIslandEndingScene_EternalGuestPosTbl[i].z + yoshisTropicalIslandEndingScene_EternalGuestPosTbl[0].z);
        }
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->xScale, yoshisTropicalIslandEndingScene_EternalScaleTbl[i], yoshisTropicalIslandEndingScene_EternalScaleTbl[i], yoshisTropicalIslandEndingScene_EternalScaleTbl[i]);
    }
    MBFlagCreate(*yoshisTropicalIslandEndingScene_ModelObj[2]->omObj1->model);
    yoshisTropicalIslandEndingScene_TaskObj[0] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_EternalFloatMain);
    yoshisTropicalIslandEndingScene_TaskObj[0]->work[0] = 3;
    yoshisTropicalIslandEndingScene_TaskObj[0]->trans.y = 50.0f;
    yoshisTropicalIslandEndingScene_TaskObj[0]->rot.y = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj[1] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_EternalStarSwing2);
    yoshisTropicalIslandEndingScene_TaskObj[1]->rot.x = 0.0f;
    for (i = 0; i < 4; i++) {
        MBModelDispOn(GwPlayer[i].player_obj);
    }
    SetFadeInTypeAndTime(0, 16);
    HuPrcSleep(16);
    for (j = 0; j < 100; j++) {
        for (i = 0; i < 4; i++) {
            GwPlayer[GwCommon.boardWork[i]].player_obj->coords.z -= 15.0f;
        }
        for (i = 0; i < 5; i++) {
            yoshisTropicalIslandEndingScene_ModelObj[i]->coords.z -= 15.0f;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[1]].player_obj, 2, 0);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[2]].player_obj, 2, 0);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[3]].player_obj, 2, 0);
    MBMotionEndShiftSet(GwPlayer[GwCommon.boardWork[1]].player_obj, -1, 2);
    MBMotionEndShiftSet(GwPlayer[GwCommon.boardWork[2]].player_obj, -1, 2);
    MBMotionEndShiftSet(GwPlayer[GwCommon.boardWork[3]].player_obj, -1, 2);
    HuPrcSleep(30);
    pos.x = yoshisTropicalIslandEndingScene_EternalGoalTbl[0].x + yoshisTropicalIslandEndingScene_EternalGuestPosTbl[0].x;
    pos.y = yoshisTropicalIslandEndingScene_EternalGoalTbl[0].y + yoshisTropicalIslandEndingScene_EternalGuestPosTbl[0].y;
    pos.z = yoshisTropicalIslandEndingScene_EternalGoalTbl[0].z + yoshisTropicalIslandEndingScene_EternalGuestPosTbl[0].z - 1500.0f;
    MBTweenMoveCreate(GwCommon.boardWork[0], &pos, 30, NULL);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 0, 2);
    HuPrcSleep(20);
    yoshisTropicalIslandEndingScene_Trail4[0] = (s32) MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj4[0], 1);
    pos.x = yoshisTropicalIslandEndingScene_EternalGoalTbl[1].x + yoshisTropicalIslandEndingScene_EternalGuestPosTbl[0].x;
    pos.y = yoshisTropicalIslandEndingScene_EternalGoalTbl[1].y + yoshisTropicalIslandEndingScene_EternalGuestPosTbl[0].y;
    pos.z = yoshisTropicalIslandEndingScene_EternalGoalTbl[1].z + yoshisTropicalIslandEndingScene_EternalGuestPosTbl[0].z - 1500.0f;
    MBTweenMoveCreate(0, &pos, 50, yoshisTropicalIslandEndingScene_ModelObj4[0]);
    HuPrcSleep(10);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, -1, 2);
    HuPrcSleep(50);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 1, 0);
    EndProcess(yoshisTropicalIslandEndingScene_EternalCameraProc);
    yoshisTropicalIslandEndingScene_EternalCameraProc = NULL;
}

void yoshisTropicalIslandEndingScene_EternalEnding(void) {
    yoshisTropicalIslandEndingScene_EternalLeaveScene();
    yoshisTropicalIslandEndingScene_EternalFlyScene();
}

void yoshisTropicalIslandEndingScene_EternalThrowTurn(omObjData *obj) {
    yoshisTropicalIslandEndingScene_ModelObj[obj->work[0]]->omObj1->rot.x = -90.0f;
    yoshisTropicalIslandEndingScene_ModelObj[obj->work[0]]->rot.x = sinf(obj->rot.x * 0.017453292519943295);
    yoshisTropicalIslandEndingScene_ModelObj[obj->work[0]]->rot.z = cosf(obj->rot.x * 0.017453292519943295);
    obj->rot.x += 7.0f;
}

void yoshisTropicalIslandEndingScene_EternalStarSwing(omObjData *obj) {
    obj->rot.x += 5.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.x = sinf(obj->rot.x * 0.017453292519943295) * 0.2f;
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.z = 1.0f;
}

// Moves the small stars around the star.
void yoshisTropicalIslandEndingScene_EternalStarRing(omObjData *obj) {
    s32 count = yoshisTropicalIslandEndingScene_StarNumTbl[GwSystem.unk_00];
    f32 angle;
    s32 i;

    for (i = 0; i < obj->trans.y; i++) {
        angle = (360 / count) * i;
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, sinf((angle + obj->rot.y) * 0.017453292519943295) * obj->trans.x + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y, cosf((angle + obj->rot.y) * 0.017453292519943295) * obj->trans.x + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->xScale, obj->scale.x, obj->scale.x, obj->scale.x);
    }
    obj->rot.y -= 2.0f;
    if (obj->rot.y <= 0.0f) {
        obj->rot.y += 360.0f;
    }
    obj->work[0]++;
}

void Hu3DModelColorSet(s16 modelId, u8 r, u8 g, u8 b, u8 a);

// First scene of Eternal Star: the star.
void yoshisTropicalIslandEndingScene_EternalStarScene(void) {
    Vec3f pos;
    s32 sprites[6];
    SprPos speed[6];
    SprPos place[6];
    s32 count = yoshisTropicalIslandEndingScene_StarNumTbl[GwSystem.unk_00];
    f32 radius = yoshisTropicalIslandEndingScene_StarRadiusTbl[yoshisTropicalIslandEndingScene_BoardNo];
    omObjData *obj;
    f32 angle;
    s32 i;

    for (i = 0; i < count; i++) {
        yoshisTropicalIslandEndingScene_ModelObj[i] = MBModelCreate(0x25, NULL);
        angle = 360 / count * i * 0.017453292519943295;
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, sinf(angle) * radius + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y, cosf(angle) * radius + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo], yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo], yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo]);
        yoshisTropicalIslandEndingScene_Trail[i] = MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj[i], 1);
    }
    obj = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_EternalStarRing);
    obj->rot.y = 0.0f;
    obj->trans.x = radius;
    obj->trans.y = count;
    obj->scale.x = yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo];
    obj->work[0] = 0;
    yoshisTropicalIslandEndingScene_ModelObj[10] = MBModelCreate(6, yoshisTropicalIslandEndingScene_EternalKoopaMotTbl);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[10]->coords, yoshisTropicalIslandEndingScene_EternalKoopaPos.x, yoshisTropicalIslandEndingScene_EternalKoopaPos.y, yoshisTropicalIslandEndingScene_EternalKoopaPos.z);
    yoshisTropicalIslandEndingScene_ModelObj[10]->flags |= 1;
    yoshisTropicalIslandEndingScene_ModelObj[11] = MBModelCreate(0x78, yoshisTropicalIslandEndingScene_EternalMiniKoopaMotTbl);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[11]->coords, yoshisTropicalIslandEndingScene_EternalKoopaPos.x - 100.0f, yoshisTropicalIslandEndingScene_EternalKoopaPos.y, yoshisTropicalIslandEndingScene_EternalKoopaPos.z);
    yoshisTropicalIslandEndingScene_ModelObj[11]->flags |= 1;
    LoadBackgroundIndex(yoshisTropicalIslandEndingScene_StarBackTbl[yoshisTropicalIslandEndingScene_BoardNo]);
    WipeColorSet(255, 255, 255);
    SetFadeInTypeAndTime(2, 24);
    PlaySound(72);
    HuPrcSleep(54);
    for (; radius >= 350.0f; radius -= 10.0f) {
        obj->trans.x = radius;
        if (radius - 10.0f < 350.0f) {
            WipeColorSet(255, 255, 255);
            InitFadeOut(0, 0);
            PlaySound(75);
        }
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    for (i = 0; i < count; i++) {
        MBModelKill(yoshisTropicalIslandEndingScene_ModelObj[i]);
        yoshisTropicalIslandEndingScene_ModelObj[i] = NULL;
        MBTrailStop(yoshisTropicalIslandEndingScene_Trail[i]);
        yoshisTropicalIslandEndingScene_Trail[i] = NULL;
    }
    yoshisTropicalIslandEndingScene_ModelObj[0] = MBModelCreate(0x25, NULL);
    yoshisTropicalIslandEndingScene_Trail[0] = MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj[0], 1);
    Hu3DModelAttrChange(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, 0x10000, 0x10000);
    Hu3DModelRemakeStatic(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model);
    Hu3DModelColorSet(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, 255, 255, 255, 255);
    yoshisTropicalIslandEndingScene_ModelObj[0]->xScale = yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo] * 2;
    yoshisTropicalIslandEndingScene_ModelObj[0]->yScale = yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo] * 2;
    yoshisTropicalIslandEndingScene_ModelObj[0]->zScale = yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo] * 2;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x = yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.y = yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.z = yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z;
    omDelObj(obj);
    obj = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_EternalStarSwing);
    obj->rot.x = 0.0f;
    HuPrcSleep(5);
    SetFadeInTypeAndTime(0, 16);
    HuPrcSleep(16);
    for (i = 248; i >= 0; i -= 4) {
        Hu3DModelColorSet(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, i, i, i, 255);
        HuPrcVSleep();
        if (i == 28) {
            PlayMusic(2);
        }
    }
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_EternalKoopaPos, 20, yoshisTropicalIslandEndingScene_ModelObj[0]);
    for (i = 0; i < 20; i++) {
        yoshisTropicalIslandEndingScene_ModelObj[0]->xScale -= 0.15f;
        yoshisTropicalIslandEndingScene_ModelObj[0]->yScale -= 0.15f;
        yoshisTropicalIslandEndingScene_ModelObj[0]->zScale -= 0.15f;
        HuPrcVSleep();
    }
    omDelObj(obj);
    MBModelKill(yoshisTropicalIslandEndingScene_ModelObj[0]);
    yoshisTropicalIslandEndingScene_ModelObj[0] = NULL;
    MBTrailStop(yoshisTropicalIslandEndingScene_Trail[0]);
    yoshisTropicalIslandEndingScene_Trail[0] = NULL;
    pos.x = Hu3DCameraCur->pos.x + 300.0f;
    pos.y = Hu3DCameraCur->pos.y + 1000.0f;
    pos.z = Hu3DCameraCur->pos.z + 1000.0f;
    MBTweenMoveCreate(0, &pos, 70, yoshisTropicalIslandEndingScene_ModelObj[10]);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[10], 0, 2);
    HmfModelData[*yoshisTropicalIslandEndingScene_ModelObj[10]->omObj1->model].motionSpeed = 0.5f;
    yoshisTropicalIslandEndingScene_TaskObj[10] = omAddObj(0x800, 0, 0, -1, yoshisTropicalIslandEndingScene_EternalThrowTurn);
    yoshisTropicalIslandEndingScene_TaskObj[10]->rot.x = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj[10]->work[0] = 10;
    pos.x = Hu3DCameraCur->pos.x - 0.0f;
    pos.y = Hu3DCameraCur->pos.y + 1000.0f;
    pos.z = Hu3DCameraCur->pos.z + 1000.0f;
    MBTweenMoveCreate(0, &pos, 70, yoshisTropicalIslandEndingScene_ModelObj[11]);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[11], 0, 2);
    HmfModelData[*yoshisTropicalIslandEndingScene_ModelObj[11]->omObj1->model].motionSpeed = 0.5f;
    yoshisTropicalIslandEndingScene_TaskObj[11] = omAddObj(0x800, 0, 0, -1, yoshisTropicalIslandEndingScene_EternalThrowTurn);
    yoshisTropicalIslandEndingScene_TaskObj[11]->rot.x = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj[11]->work[0] = 11;
    PlaySound(0x82);
    yoshisTropicalIslandEndingScene_ModelObj[14] = MBModelCreate(0x4E, NULL);
    yoshisTropicalIslandEndingScene_ModelObj[15] = MBModelParamCreate(yoshisTropicalIslandEndingScene_ModelObj[14]);
    yoshisTropicalIslandEndingScene_ModelObj[14]->coords.x = yoshisTropicalIslandEndingScene_ModelObj[15]->coords.x = yoshisTropicalIslandEndingScene_ModelObj[10]->coords.x;
    yoshisTropicalIslandEndingScene_ModelObj[14]->coords.y = yoshisTropicalIslandEndingScene_ModelObj[15]->coords.y = yoshisTropicalIslandEndingScene_ModelObj[10]->coords.y;
    yoshisTropicalIslandEndingScene_ModelObj[14]->coords.z = yoshisTropicalIslandEndingScene_ModelObj[15]->coords.z = yoshisTropicalIslandEndingScene_ModelObj[10]->coords.z;
    yoshisTropicalIslandEndingScene_ModelObj[15]->coords.x = yoshisTropicalIslandEndingScene_ModelObj[10]->coords.x;
    yoshisTropicalIslandEndingScene_ModelObj[15]->coords.y = yoshisTropicalIslandEndingScene_ModelObj[10]->coords.y;
    yoshisTropicalIslandEndingScene_ModelObj[15]->coords.z = yoshisTropicalIslandEndingScene_ModelObj[10]->coords.z;
    HmfModelData[*yoshisTropicalIslandEndingScene_ModelObj[14]->omObj1->model].motionSpeed = 0.5f;
    for (i = 0; i < 70; i += 2) {
        yoshisTropicalIslandEndingScene_ModelObj[14]->xScale = yoshisTropicalIslandEndingScene_ModelObj[15]->yScale = yoshisTropicalIslandEndingScene_ModelObj[15]->zScale = i * 2;
        yoshisTropicalIslandEndingScene_ModelObj[15]->xScale = yoshisTropicalIslandEndingScene_ModelObj[15]->yScale = yoshisTropicalIslandEndingScene_ModelObj[15]->zScale = i;
        HuPrcVSleep();
    }
    PlaySound(0x7C);
    PlaySound(0x80);
    HuPrcSleep(20);
    WipeColorSet(255, 255, 255);
    InitFadeOut(0, 20);
    HuPrcSleep(20);
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj[10]);
    yoshisTropicalIslandEndingScene_TaskObj[10] = NULL;
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj[11]);
    yoshisTropicalIslandEndingScene_TaskObj[11] = NULL;
    MBModelKill(yoshisTropicalIslandEndingScene_ModelObj[14]);
    MBModelKill(yoshisTropicalIslandEndingScene_ModelObj[15]);
    MBModelKill(yoshisTropicalIslandEndingScene_ModelObj[10]);
    MBModelKill(yoshisTropicalIslandEndingScene_ModelObj[11]);
    yoshisTropicalIslandEndingScene_ModelObj[14] = NULL;
    yoshisTropicalIslandEndingScene_ModelObj[15] = NULL;
    yoshisTropicalIslandEndingScene_ModelObj[10] = NULL;
    yoshisTropicalIslandEndingScene_ModelObj[11] = NULL;
    MBBackKill();
    for (i = 0; i < 6; i++) {
        sprites[i] = MBSprSlotCreate(yoshisTropicalIslandEndingScene_EternalCharSprTbl[i], 10, yoshisTropicalIslandEndingScene_EternalCharSprPosTbl[i].x, yoshisTropicalIslandEndingScene_EternalCharSprPosTbl[i].y);
        place[i].x = yoshisTropicalIslandEndingScene_EternalCharSprPosTbl[i].x;
        place[i].y = yoshisTropicalIslandEndingScene_EternalCharSprPosTbl[i].y;
        speed[i].x = (160.0f - place[i].x) / 200.0f;
        speed[i].y = (120.0f - place[i].y) / 200.0f;
    }
    LoadBackgroundIndex(0x49);
    SetFadeInTypeAndTime(0, 16);
    HuPrcSleep(56);
    for (count = 0; count < 60; count++) {
        for (i = 0; i < 6; i++) {
            place[i].x += speed[i].x;
            place[i].y += speed[i].y;
            MBSprSlotPosSet(sprites[i], place[i].x, place[i].y);
        }
        HuPrcVSleep();
        if (count == 40) {
            WipeColorSet(255, 255, 0);
            InitFadeOut(0, 16);
        }
    }
    for (i = 0; i < 6; i++) {
        MBSprSlotKill(sprites[i]);
    }
}
