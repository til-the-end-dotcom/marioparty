// Ending of Peach's Birthday Cake: the winner celebrates at the cake, and the Piranha Plant hits the last player.

#include "common.h"
#include "262590.h"

void MBPlayerModelCreate(s16 index, void *param_2);
void MBPlayerModelNormalSet(s16 index);
void Hu3DModelColorSet(s16 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);
void yoshisTropicalIslandEndingScene_SlotKillAll(void);

void yoshisTropicalIslandEndingScene_PeachFrontCreate(void) {
    void *data;

    yoshisTropicalIslandEndingScene_PeachFrontGroup = SprCreate(1, 5);
    data = DataRead(0xA0101);
    yoshisTropicalIslandEndingScene_PeachFrontAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(yoshisTropicalIslandEndingScene_PeachFrontGroup, 0, yoshisTropicalIslandEndingScene_PeachFrontAnim, 0);
    SprPrioSet(yoshisTropicalIslandEndingScene_PeachFrontGroup, 0, 0x47F4);
    SprAttrSet(yoshisTropicalIslandEndingScene_PeachFrontGroup, 0, 0x1000);
    SprPosSet(yoshisTropicalIslandEndingScene_PeachFrontGroup, 0, 0xA0, 0x78);
}


void yoshisTropicalIslandEndingScene_PeachFrontKill(void) {
    SprKill(yoshisTropicalIslandEndingScene_PeachFrontGroupNo);
    SprAnimKill(yoshisTropicalIslandEndingScene_PeachFrontAnimNo);
}

// work[0]: 0 circles, 1 circles to the end of the round, 2 swings.
void yoshisTropicalIslandEndingScene_PeachStarMain(omObjData *obj) {
    switch (obj->work[0]) {
        case 0:
        case 1:
            obj->rot.x += 5.0f;
            if (obj->rot.x >= 360.0f) {
                if (obj->work[0] == 1) {
                    obj->work[0] = 2;
                }
                obj->rot.x -= 360.0f;
            }
            yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x = sinf(obj->rot.x * 0.017453292519943295) * 70.0f * 5.0f + obj->trans.x;
            yoshisTropicalIslandEndingScene_ModelObj[0]->coords.y = obj->trans.y;
            yoshisTropicalIslandEndingScene_ModelObj[0]->coords.z = obj->trans.z - 150.0f + cosf(obj->rot.x * 0.017453292519943295) * 30.0f * 5.0f;
            obj->work[3]++;
            break;
        case 2:
            obj->rot.x += 5.0f;
            if (obj->rot.x >= 360.0f) {
                obj->rot.x -= 360.0f;
            }
            yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->rot.x = 90.0f;
            yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->rot.y = 0.0f;
            yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->rot.z = sinf(obj->rot.x * 0.017453292519943295) * 10.0f;
            break;
    }
}

// Loads the guests and puts the players in their places. place is the number of the picture.
void yoshisTropicalIslandEndingScene_PeachCastCreate(s32 place) {
    SecondCastModels characters = { { 0x25, 12, 12, 7, 11, 8 } };
    SecondCastMotions motions = { { 0, (s32) yoshisTropicalIslandEndingScene_PeachPakkunMotTbl, (s32) yoshisTropicalIslandEndingScene_PeachPakkunMotTbl, (s32) yoshisTropicalIslandEndingScene_KinopioMotTbl, 0, (s32) yoshisTropicalIslandEndingScene_NokoMotTbl } };
    s32 i;

    for (i = 0; i < 4; i++) {
        if (GwCommon.boardWork[3] != i) {
            MBPlayerModelCreate(i, (void *) yoshisTropicalIslandEndingScene_PeachCharMotTbl[GwPlayer[i].character]);
            MBPlayerModelNormalSet(i);
            HuCharFaceMotionLoad(*GwPlayer[i].player_obj->omObj1->model, GwPlayer[i].character, 0x80);
            GwPlayer[i].flags |= 2;
        }
    }
    HuPrcSleep(5);
    for (i = 0; i < 3; i++) {
        GwPlayer[GwCommon.boardWork[i]].player_obj->coords.x = yoshisTropicalIslandEndingScene_PeachPosTbl[i * 3 + place].x;
        GwPlayer[GwCommon.boardWork[i]].player_obj->coords.y = yoshisTropicalIslandEndingScene_PeachPosTbl[i * 3 + place].y;
        GwPlayer[GwCommon.boardWork[i]].player_obj->coords.z = yoshisTropicalIslandEndingScene_PeachPosTbl[i * 3 + place].z;
        if (i != 0) {
            if (place == 0) {
                MBVecDirGet(&GwPlayer[GwCommon.boardWork[i]].player_obj->coords, &GwPlayer[GwCommon.boardWork[0]].player_obj->coords, &GwPlayer[GwCommon.boardWork[i]].player_obj->rot);
            } else {
                MBVecDirGet(&GwPlayer[GwCommon.boardWork[i]].player_obj->coords, &Hu3DCameraCur->pos, &GwPlayer[GwCommon.boardWork[i]].player_obj->rot);
            }
        }
    }
    for (i = 0; i < 6; i++) {
        yoshisTropicalIslandEndingScene_ModelObj[i] = MBModelCreate(characters.model[i], (s32 *) motions.motions[i]);
        yoshisTropicalIslandEndingScene_ModelObj[i]->coords.x = yoshisTropicalIslandEndingScene_PeachPosTbl[(i + 3) * 3 + place].x;
        yoshisTropicalIslandEndingScene_ModelObj[i]->coords.y = yoshisTropicalIslandEndingScene_PeachPosTbl[(i + 3) * 3 + place].y;
        yoshisTropicalIslandEndingScene_ModelObj[i]->coords.z = yoshisTropicalIslandEndingScene_PeachPosTbl[(i + 3) * 3 + place].z;
        if (place == 0) {
            MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, &GwPlayer[GwCommon.boardWork[0]].player_obj->coords, &yoshisTropicalIslandEndingScene_ModelObj[i]->rot);
        } else {
            MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, &Hu3DCameraCur->pos, &yoshisTropicalIslandEndingScene_ModelObj[i]->rot);
        }
        if (characters.model[i] != 8) {
            Hu3DModelDynamicFree(*yoshisTropicalIslandEndingScene_ModelObj[i]->omObj1->model);
        }
    }
    MBFlagCreate(*yoshisTropicalIslandEndingScene_ModelObj[5]->omObj1->model);
    yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->rot.x = 90.0f;
    yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->rot.y = 0.0f;
    yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->rot.z = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj[0] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_PeachStarMain);
    yoshisTropicalIslandEndingScene_TaskObj[0]->trans.x = yoshisTropicalIslandEndingScene_PeachPosTbl[place + 9].x;
    yoshisTropicalIslandEndingScene_TaskObj[0]->trans.y = yoshisTropicalIslandEndingScene_PeachPosTbl[place + 9].y;
    yoshisTropicalIslandEndingScene_TaskObj[0]->trans.z = yoshisTropicalIslandEndingScene_PeachPosTbl[place + 9].z;
    yoshisTropicalIslandEndingScene_TaskObj[0]->rot.x = 360.0f;
    (yoshisTropicalIslandEndingScene_TaskObj[0]->work)[0] = place * 2;
    (yoshisTropicalIslandEndingScene_TaskObj[0]->work)[3] = 0;
    yoshisTropicalIslandEndingScene_Trail[0] = MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj[0], 1);
}

void MBEffSlotKill(s32 index);

// Plays the ending of Peach's Birthday Cake.
void yoshisTropicalIslandEndingScene_PeachEnding(void) {
    s32 i;
    s32 j;

    LoadBackgroundIndex(0xD);
    yoshisTropicalIslandEndingScene_PeachCastCreate(0);
    SetFadeInTypeAndTime(0, 16);
    HuPrcSleep(46);
    yoshisTropicalIslandEndingScene_TaskObj[0]->work[0] = 1;
    HuPrcSleep(30);
    for (i = 0; i < 3; i++) {
        MBTweenMoveCreate(GwCommon.boardWork[i], (Vec3f *) &yoshisTropicalIslandEndingScene_PeachPosTbl[i * 3 + 1], 20, NULL);
        MBTweenTurnCreate(GwCommon.boardWork[i], &Hu3DCameraCur->pos, 20, NULL);
        if (i != 0) {
            MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[i]].player_obj, 2, 2);
        }
    }
    for (i = 1; i < 6; i++) {
        MBTweenMoveCreate(0, (Vec3f *) &yoshisTropicalIslandEndingScene_PeachPosTbl[(i + 3) * 3 + 1], 20, yoshisTropicalIslandEndingScene_ModelObj[i]);
        MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 20, yoshisTropicalIslandEndingScene_ModelObj[i]);
        if (i == 5) {
            MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[i], 1, 2);
        }
        if (i == 3) {
            MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[i], 1, 2);
        }
    }
    HuPrcSleep(20);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[1]].player_obj, 1, 2);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[2]].player_obj, 1, 2);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[5], 0, 2);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[3], 0, 2);
    HuPrcSleep(70);
    InitFadeOut(1, 16);
    HuPrcSleep(16);
    MBBackKill();
    yoshisTropicalIslandEndingScene_SlotKillAll();
    HuPrcSleep(5);
    LoadBackgroundIndex(9);
    yoshisTropicalIslandEndingScene_PeachFrontCreate();
    yoshisTropicalIslandEndingScene_ModelObj[0] = MBModelCreate(0xC, yoshisTropicalIslandEndingScene_PeachPakkunMotTbl);
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x = yoshisTropicalIslandEndingScene_PeachPakkunPos.x;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.y = yoshisTropicalIslandEndingScene_PeachPakkunPos.y;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.z = yoshisTropicalIslandEndingScene_PeachPakkunPos.z;
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.x = 1.0f;
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.y = 0.0f;
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.z = 0.0f;
    MBMotionSet(yoshisTropicalIslandEndingScene_ModelObj[0], 0, 2);
    for (i = 0; i < 4; i++) {
        if (GwCommon.boardWork[3] == i) {
            MBPlayerModelCreate(i, (void *) yoshisTropicalIslandEndingScene_PeachCharMotTbl[GwPlayer[i].character]);
            MBPlayerModelNormalSet(i);
            GwPlayer[i].flags |= 2;
            GwPlayer[i].player_obj->coords.x = yoshisTropicalIslandEndingScene_PeachLoserPos.x;
            GwPlayer[i].player_obj->coords.y = yoshisTropicalIslandEndingScene_PeachLoserPos.y;
            GwPlayer[i].player_obj->coords.z = yoshisTropicalIslandEndingScene_PeachLoserPos.z;
            MBVecDirGet(&GwPlayer[i].player_obj->coords, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &GwPlayer[i].player_obj->rot);
        }
    }
    SetFadeInTypeAndTime(1, 16);
    HuPrcSleep(16);
    for (i = 0; i < 2; i++) {
        HuPrcSleep(14);
        HuPrcSleep(15);
        MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[3]].player_obj, 0, 0);
        if (yoshisTropicalIslandEndingScene_PeachHitModel2 != -1) {
            Hu3DModelKill(yoshisTropicalIslandEndingScene_PeachHitModel2);
        }
        yoshisTropicalIslandEndingScene_PeachHitModel2 = LoadFormFile(30, 0x6B9);
        Hu3DModelPosSet(yoshisTropicalIslandEndingScene_PeachHitModel2, GwPlayer[GwCommon.boardWork[3]].player_obj->coords.x, GwPlayer[GwCommon.boardWork[3]].player_obj->coords.y, GwPlayer[GwCommon.boardWork[3]].player_obj->coords.z);
        Hu3DModelScaleSet(yoshisTropicalIslandEndingScene_PeachHitModel2, 0.5f, 0.5f, 0.5f);
        HuPrcSleep(15);
        if (yoshisTropicalIslandEndingScene_PeachHitModel1 != -1) {
            Hu3DModelKill(yoshisTropicalIslandEndingScene_PeachHitModel1);
        }
        yoshisTropicalIslandEndingScene_PeachHitModel1 = LoadFormFile(29, 0x6B9);
        Hu3DModelPosSet(yoshisTropicalIslandEndingScene_PeachHitModel1, GwPlayer[GwCommon.boardWork[3]].player_obj->coords.x, GwPlayer[GwCommon.boardWork[3]].player_obj->coords.y, GwPlayer[GwCommon.boardWork[3]].player_obj->coords.z);
        HuPrcSleep(11);
    }
    InitFadeOut(1, 16);
    HuPrcSleep(14);
    HuPrcSleep(2);
    MBBackKill();
    yoshisTropicalIslandEndingScene_PeachFrontKill();
    yoshisTropicalIslandEndingScene_SlotKillAll();
    MBEffSlotKill(yoshisTropicalIslandEndingScene_EffSlot);
    Hu3DModelKill(yoshisTropicalIslandEndingScene_PeachHitModel1);
    Hu3DModelKill(yoshisTropicalIslandEndingScene_PeachHitModel2);
    yoshisTropicalIslandEndingScene_PeachHitModel1 = -1;
    yoshisTropicalIslandEndingScene_PeachHitModel2 = -1;
    HuPrcSleep(5);
    LoadBackgroundIndex(0xD);
    yoshisTropicalIslandEndingScene_PeachCastCreate(1);
    SetFadeInTypeAndTime(1, 16);
    HuPrcSleep(30);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_PeachPosTbl[20], 20, yoshisTropicalIslandEndingScene_ModelObj[3]);
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 20, yoshisTropicalIslandEndingScene_ModelObj[3]);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[3], 1, 2);
    HuPrcSleep(10);
    MBTweenMoveCreate(0, (Vec3f *) &yoshisTropicalIslandEndingScene_PeachPosTbl[23], 10, yoshisTropicalIslandEndingScene_ModelObj[4]);
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 10, yoshisTropicalIslandEndingScene_ModelObj[4]);
    HuPrcSleep(5);
    for (i = 1; i < 3; i++) {
        MBTweenMoveCreate(GwCommon.boardWork[i], (Vec3f *) &yoshisTropicalIslandEndingScene_PeachPosTbl[i * 3 + 2], 20, NULL);
        MBTweenTurnCreate(GwCommon.boardWork[i], &Hu3DCameraCur->pos, 20, NULL);
    }
    for (i = 0; i < 6; i++) {
        if (i + 3 != 6 && i + 3 != 7) {
            MBTweenMoveCreate(0, (Vec3f *) &yoshisTropicalIslandEndingScene_PeachPosTbl[(i + 3) * 3 + 2], 20, yoshisTropicalIslandEndingScene_ModelObj[i]);
            MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 20, yoshisTropicalIslandEndingScene_ModelObj[i]);
        }
    }
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[1]].player_obj, 2, 2);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[2]].player_obj, 2, 2);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[5], 1, 2);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[1], 1, 2);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[2], 1, 2);
    HuPrcSleep(5);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[3], 0, 2);
    HuPrcSleep(15);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[1]].player_obj, 1, 2);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[2]].player_obj, 1, 2);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[5], 0, 2);
    HuPrcSleep(10);
    for (i = 1; i < 3; i++) {
        MBTweenTurnCreate(GwCommon.boardWork[i], &GwPlayer[GwCommon.boardWork[0]].player_obj->coords, 10, NULL);
    }
    for (i = 0; i < 6; i++) {
        MBTweenTurnCreate(0, &GwPlayer[GwCommon.boardWork[0]].player_obj->coords, 10, yoshisTropicalIslandEndingScene_ModelObj[i]);
    }
    HuPrcSleep(20);
    for (i = 0; i < 2; i++) {
        MBModelVelYZSet(yoshisTropicalIslandEndingScene_ModelObj[4], 40.0f, -5.0f);
        MBModelJumpWait(yoshisTropicalIslandEndingScene_ModelObj[4]);
    }
    HuPrcSleep(20);
    MBTweenMoveCreate(GwCommon.boardWork[0], (Vec3f *) &yoshisTropicalIslandEndingScene_PeachPosTbl[2], 40, NULL);
    MBTweenTurnCreate(GwCommon.boardWork[0], &Hu3DCameraCur->pos, 40, NULL);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 2, 2);
    for (j = 0; j < 40; j++) {
        for (i = 1; i < 3; i++) {
            MBTweenTurnCreate(GwCommon.boardWork[i], &GwPlayer[GwCommon.boardWork[0]].player_obj->coords, 1, NULL);
        }
        for (i = 0; i < 6; i++) {
            if (i + 3 != 3) {
                MBTweenTurnCreate(0, &GwPlayer[GwCommon.boardWork[0]].player_obj->coords, 1, yoshisTropicalIslandEndingScene_ModelObj[i]);
            }
        }
        HuPrcVSleep();
    }
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 1, 2);
    HuPrcSleep(10);
    for (i = 1; i < 3; i++) {
        MBTweenTurnCreate(GwCommon.boardWork[i], &Hu3DCameraCur->pos, 20, NULL);
    }
    for (i = 0; i < 6; i++) {
        MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 20, yoshisTropicalIslandEndingScene_ModelObj[i]);
    }
    HuPrcSleep(20);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 4, 0);
}

void yoshisTropicalIslandEndingScene_PeachStarSwing(omObjData *obj) {
    obj->rot.x += 5.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.x = sinf(sinf(obj->rot.x * 0.017453292519943295) * 10.0f * 0.017453292519943295);
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.z = cosf(sinf(obj->rot.x * 0.017453292519943295) * 10.0f * 0.017453292519943295);
}

// Moves the small stars around the star.
void yoshisTropicalIslandEndingScene_PeachStarRing(omObjData *obj) {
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

// The big star bursts into eight small ones.
void yoshisTropicalIslandEndingScene_PeachStarScene(void) {
    Vec3f pos;
    omObjData *obj;
    f32 radius;
    f32 angle;
    s32 i;
    s32 count = yoshisTropicalIslandEndingScene_StarNumTbl[GwSystem.unk_00];

    radius = yoshisTropicalIslandEndingScene_StarRadiusTbl[yoshisTropicalIslandEndingScene_BoardNo];
    for (i = 0; i < count; i++) {
        yoshisTropicalIslandEndingScene_ModelObj[i] = MBModelCreate(37, NULL);
        angle = 360 / count * i * 0.017453292519943295;
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, sinf(angle) * radius + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y, cosf(angle) * radius + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->xScale, yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo], yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo], yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo]);
        yoshisTropicalIslandEndingScene_Trail[i] = MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj[i], 1);
    }
    obj = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_PeachStarRing);
    obj->rot.y = 0.0f;
    obj->trans.x = radius;
    obj->trans.y = count;
    obj->scale.x = yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo];
    obj->work[0] = 0;
    LoadBackgroundIndex(yoshisTropicalIslandEndingScene_StarBackTbl[yoshisTropicalIslandEndingScene_BoardNo]);
    WipeColorSet(255, 255, 255);
    SetFadeInTypeAndTime(2, 24);
    PlaySound(0x48);
    HuPrcSleep(54);
    for (; radius >= 350.0f; radius -= 10.0f) {
        obj->trans.x = radius;
        if (radius - 10.0f < 350.0f) {
            WipeColorSet(255, 255, 255);
            InitFadeOut(0, 0);
            PlaySound(0x4B);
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
    yoshisTropicalIslandEndingScene_ModelObj[0] = MBModelCreate(37, NULL);
    Hu3DModelAttrChange(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, 0x10000, 0x10000);
    Hu3DModelRemakeStatic(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model);
    Hu3DModelColorSet(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, 255, 255, 255, 255);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->xScale, 2.0f * yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo], 2.0f * yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo], 2.0f * yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo]);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z);
    omDelObj(obj);
    obj = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_PeachStarSwing);
    obj->rot.x = 0.0f;
    HuPrcSleep(5);
    SetFadeInTypeAndTime(0, 16);
    HuPrcSleep(16);
    for (i = 248; i >= 0; i -= 4) {
        Hu3DModelColorSet(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, i, i, i, 255);
        HuPrcVSleep();
    }
    for (i = 0; i < 8; i++) {
        yoshisTropicalIslandEndingScene_ModelObj4[i] = MBModelCreate(37, NULL);
        yoshisTropicalIslandEndingScene_Trail4[i] = (s32) MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj4[i], 2);
        MBModelDispOff(yoshisTropicalIslandEndingScene_ModelObj4[i]);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj4[i]->xScale, yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo], yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo], yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo]);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj4[i]->coords, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z);
        HuVecCopyXYZ(&pos, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x + sinf(i * 45 * 0.017453292519943295) * 1000.0f, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z + cosf(i * 45 * 0.017453292519943295) * 1000.0f);
        MBTweenMoveCreate(0, &pos, 50, yoshisTropicalIslandEndingScene_ModelObj4[i]);
    }
    HuPrcSleep(50);
    PlaySound(0x56);
    WipeColorSet(255, 255, 255);
    InitFadeOut(0, 0);
    HuPrcSleep(20);
    for (i = 0; i < 8; i++) {
        MBModelKill(yoshisTropicalIslandEndingScene_ModelObj4[i]);
        yoshisTropicalIslandEndingScene_ModelObj4[i] = NULL;
        MBTrailStop((void *) yoshisTropicalIslandEndingScene_Trail4[i]);
        yoshisTropicalIslandEndingScene_Trail4[i] = 0;
    }
    MBBackKill();
    LoadBackgroundIndex(16);
    PlayMusic(2);
    SetFadeInTypeAndTime(0, 60);
    HuPrcSleep(60);
    HuPrcSleep(30);
    InitFadeOut(0, 20);
    HuPrcSleep(20);
    omDelObj(obj);
    MBModelKill(yoshisTropicalIslandEndingScene_ModelObj[0]);
    yoshisTropicalIslandEndingScene_ModelObj[0] = NULL;
    MBBackKill();
    HuPrcSleep(5);
}
