// Ending of DK's Jungle Adventure: the winner gets the golden banana, and a boulder chases the last player.

#include "common.h"
#include "2603D0.h"

void yoshisTropicalIslandEndingScene_DonkeyChestScene(void);
void yoshisTropicalIslandEndingScene_DonkeyBananaScene(void);

extern Object *yoshisTropicalIslandEndingScene_ModelObj[];

s32 MBTexAnimSlotCreate(s32 dataNum, s32 model, char *name);
void Hu3DModelColorSet(s16 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);
void MBBackTPLvlSet(s32 arg0);
void yoshisTropicalIslandEndingScene_SlotKillAll(void);
void MBEffSlotKill(s32 index);
f32 Hu3DModelMotionMaxTimeGet(s16);

// The star falls into the treasure chest and opens it.
void yoshisTropicalIslandEndingScene_DonkeyChestScene(void) {
    f32 height;
    s32 faded;

    LoadBackgroundIndex(3);
    yoshisTropicalIslandEndingScene_ModelObj[0] = MBModelCreate(0x2A, NULL);
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x = yoshisTropicalIslandEndingScene_DonkeyChestPos1.x;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.y = yoshisTropicalIslandEndingScene_DonkeyChestPos1.y;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.z = yoshisTropicalIslandEndingScene_DonkeyChestPos1.z;
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &Hu3DCameraCur->pos, &yoshisTropicalIslandEndingScene_ModelObj[0]->rot);
    Hu3DMotionAttrChange(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, 2, 1);
    yoshisTropicalIslandEndingScene_ModelObj[1] = MBModelCreate(0x25, NULL);
    yoshisTropicalIslandEndingScene_ModelObj[1]->coords.x = yoshisTropicalIslandEndingScene_DonkeyChestPos1.x;
    yoshisTropicalIslandEndingScene_ModelObj[1]->coords.y = yoshisTropicalIslandEndingScene_DonkeyChestPos1.y + 600.0f;
    yoshisTropicalIslandEndingScene_ModelObj[1]->coords.z = yoshisTropicalIslandEndingScene_DonkeyChestPos1.z;
    yoshisTropicalIslandEndingScene_ModelObj[1]->xScale = yoshisTropicalIslandEndingScene_ModelObj[1]->yScale = yoshisTropicalIslandEndingScene_ModelObj[1]->zScale = 0.75f;
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[1]->coords, &Hu3DCameraCur->pos, &yoshisTropicalIslandEndingScene_ModelObj[1]->rot);
    yoshisTropicalIslandEndingScene_ModelObj[2] = MBModelCreate(0x4D, NULL);
    yoshisTropicalIslandEndingScene_ModelObj[2]->coords.x = yoshisTropicalIslandEndingScene_DonkeyChestPos1.x;
    yoshisTropicalIslandEndingScene_ModelObj[2]->coords.y = yoshisTropicalIslandEndingScene_DonkeyChestPos1.y;
    yoshisTropicalIslandEndingScene_ModelObj[2]->coords.z = yoshisTropicalIslandEndingScene_DonkeyChestPos1.z;
    yoshisTropicalIslandEndingScene_DonkeyTexAnim = MBTexAnimSlotCreate(0xA013A, *yoshisTropicalIslandEndingScene_ModelObj[2]->omObj1->model, "m1e_020_IA44");
    PlaySound(0x4D);
    SetFadeInTypeAndTime(0, 16);
    HuPrcSleep(16);
    height = 600.0f;
    do {
        HuPrcVSleep();
        yoshisTropicalIslandEndingScene_ModelObj[1]->coords.y = height + yoshisTropicalIslandEndingScene_DonkeyChestPos1.y;
        height -= 10.0f;
    } while (height >= 170.0f);
    WipeColorSet(0xFF, 0xFF, 0xFF);
    InitFadeOut(0, 0);
    PlaySound(0x4E);
    HuPrcSleep(10);
    MBModelKill(yoshisTropicalIslandEndingScene_ModelObj[0]);
    yoshisTropicalIslandEndingScene_ModelObj[0] = MBModelCreate(0x3F, NULL);
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x = yoshisTropicalIslandEndingScene_DonkeyChestPos1.x;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.y = yoshisTropicalIslandEndingScene_DonkeyChestPos1.y;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.z = yoshisTropicalIslandEndingScene_DonkeyChestPos1.z;
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &Hu3DCameraCur->pos, &yoshisTropicalIslandEndingScene_ModelObj[0]->rot);
    Hu3DMotionAttrChange(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, 2, 1);
    MBModelKill(yoshisTropicalIslandEndingScene_ModelObj[1]);
    yoshisTropicalIslandEndingScene_ModelObj[1] = NULL;
    SetFadeInTypeAndTime(0, 48);
    HuPrcSleep(58);
    Hu3DMotionAttrChange(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, 1, 0);
    HmfModelData[*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model].motionSpeed = 0.3f;
    PlaySound(0x50);
    HuPrcSleep(90);
    faded = 0;
    for (height = 0.0f; height <= 250.0f; height += 3.75f) {
        if (height == 112.5f) {
            PlayMusic(2);
        }
        yoshisTropicalIslandEndingScene_ModelObj[2]->coords.y = height + yoshisTropicalIslandEndingScene_DonkeyChestPos1.y;
        if ((faded == 0) & (height >= 190.0f)) {
            InitFadeOut(0, 16);
            faded = 1;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    MBBackKill();
}

// Starts dust at two models in turn.
void yoshisTropicalIslandEndingScene_DonkeyDustMain(omObjData *obj) {

    if (!(obj->work[0] & 3)) {
        MBEffSlotScaleSet(yoshisTropicalIslandEndingScene_EffSlot, 8.0f, 8.0f, 8.0f);

        MBEffSlotStart(yoshisTropicalIslandEndingScene_EffSlot, yoshisTropicalIslandEndingScene_ModelObj1[0]->coords.x + 80.0f, yoshisTropicalIslandEndingScene_ModelObj1[0]->coords.y - 200.0f, yoshisTropicalIslandEndingScene_ModelObj1[0]->coords.z + (rand8() & 0x7F) - 63.0f, 1);
    } else if (!(obj->work[0] & 1)) {
        MBEffSlotScaleSet(yoshisTropicalIslandEndingScene_EffSlot, 5.0f, 5.0f, 5.0f);

        MBEffSlotStart(yoshisTropicalIslandEndingScene_EffSlot, yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x + 30.0f, yoshisTropicalIslandEndingScene_ModelObj[0]->coords.y - 200.0f, yoshisTropicalIslandEndingScene_ModelObj[0]->coords.z + (rand8() & 0x7F) - 63.0f - 40.0f, 1);
    }
    obj->work[0]++;
}

void yoshisTropicalIslandEndingScene_DonkeyBananaTurn(omObjData *obj) {
    yoshisTropicalIslandEndingScene_ModelObj1[0]->rot.x = sinf(obj->rot.y * 0.017453292519943295);
    yoshisTropicalIslandEndingScene_ModelObj1[0]->rot.z = cosf(obj->rot.y * 0.017453292519943295);
    obj->rot.y -= 5.0f;
    if (obj->rot.y <= -360.0f) {
        obj->rot.y += 360.0f;
    }
}

// Keeps the banana in the hands of Toad.
void yoshisTropicalIslandEndingScene_DonkeyBananaHold(omObjData *obj) {
    f32 angle = MBVecAngleGet(&yoshisTropicalIslandEndingScene_ModelObj3[0]->rot);

    yoshisTropicalIslandEndingScene_ModelObj11[0]->coords.x = yoshisTropicalIslandEndingScene_ModelObj3[0]->coords.x + sinf(angle * 0.017453292519943295) * 30.0f;
    yoshisTropicalIslandEndingScene_ModelObj11[0]->coords.y = yoshisTropicalIslandEndingScene_ModelObj3[0]->coords.y;
    yoshisTropicalIslandEndingScene_ModelObj11[0]->coords.z = yoshisTropicalIslandEndingScene_ModelObj3[0]->coords.z + cosf(angle * 0.017453292519943295) * 30.0f;
    yoshisTropicalIslandEndingScene_ModelObj11[0]->rot.x = yoshisTropicalIslandEndingScene_ModelObj3[0]->rot.x;
    yoshisTropicalIslandEndingScene_ModelObj11[0]->rot.z = yoshisTropicalIslandEndingScene_ModelObj3[0]->rot.z;
    yoshisTropicalIslandEndingScene_ModelObj11[0]->height = sinf(obj->rot.y * 0.017453292519943295) * 2.0f + 2.0f;
    obj->rot.y += 10.0f;
}

void yoshisTropicalIslandEndingScene_DonkeyFloatMain(omObjData *obj) {
    yoshisTropicalIslandEndingScene_ModelObj[obj->work[0]]->height = sinf(obj->rot.y * 0.017453292519943295) * 10.0f + obj->trans.y;
    obj->rot.y -= 5.0f;
    if (obj->rot.y <= -360.0f) {
        obj->rot.y += 360.0f;
    }
}

void MBTexAnimSlotKill(s32 index);

// DK's Jungle Adventure: the scene with the bananas.
void yoshisTropicalIslandEndingScene_DonkeyBananaScene(void) {
    CastModels models = { { 7, 10, 8, 0x6D, 0x25 } };
    s32 i;
    s32 j;

    LoadBackgroundIndex(1);
    for (i = 0; i < 4; i++) {
        if (i != 3) {
            yoshisTropicalIslandEndingScene_ModelObj[i + 8] = MBModelCreate(MBPlayerModelNoGet(GwCommon.boardWork[i]), (void *) yoshisTropicalIslandEndingScene_DonkeyCharMotTbl[GwPlayer[GwCommon.boardWork[i]].character]);
            HuCharFaceMotionLoad(*yoshisTropicalIslandEndingScene_ModelObj[i + 8]->omObj1->model, GwPlayer[GwCommon.boardWork[i]].character, 0x80);
        } else {
            yoshisTropicalIslandEndingScene_ModelObj[i + 8] = MBModelCreate(models.model[i - 3], NULL);
        }
        yoshisTropicalIslandEndingScene_ModelObj[i + 8]->coords.x = yoshisTropicalIslandEndingScene_DonkeyCastPosTbl[i * 2].x;
        yoshisTropicalIslandEndingScene_ModelObj[i + 8]->coords.y = yoshisTropicalIslandEndingScene_DonkeyCastPosTbl[i * 2].y;
        yoshisTropicalIslandEndingScene_ModelObj[i + 8]->coords.z = yoshisTropicalIslandEndingScene_DonkeyCastPosTbl[i * 2].z;
        MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[i + 8]->coords, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &yoshisTropicalIslandEndingScene_ModelObj[i + 8]->rot);
    }
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x = yoshisTropicalIslandEndingScene_DonkeyChestPos2.x;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.y = yoshisTropicalIslandEndingScene_DonkeyChestPos2.y;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.z = yoshisTropicalIslandEndingScene_DonkeyChestPos2.z;
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &Hu3DCameraCur->pos, &yoshisTropicalIslandEndingScene_ModelObj[0]->rot);
    yoshisTropicalIslandEndingScene_ModelObj[1] = MBModelCreate(0x27, NULL);
    yoshisTropicalIslandEndingScene_ModelObj[1]->coords.x = yoshisTropicalIslandEndingScene_DonkeyBananaPosTbl[1].x;
    yoshisTropicalIslandEndingScene_ModelObj[1]->coords.y = yoshisTropicalIslandEndingScene_DonkeyBananaPosTbl[1].y;
    yoshisTropicalIslandEndingScene_ModelObj[1]->coords.z = yoshisTropicalIslandEndingScene_DonkeyBananaPosTbl[1].z;
    MBModelDispOff(yoshisTropicalIslandEndingScene_ModelObj[1]);
    yoshisTropicalIslandEndingScene_TaskObj[1] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_DonkeyBananaTurn);
    yoshisTropicalIslandEndingScene_TaskObj[1]->rot.y = 0.0f;
    yoshisTropicalIslandEndingScene_ModelObj[2]->coords.x = yoshisTropicalIslandEndingScene_DonkeyBananaPosTbl[0].x;
    yoshisTropicalIslandEndingScene_ModelObj[2]->coords.y = yoshisTropicalIslandEndingScene_DonkeyBananaPosTbl[0].y;
    yoshisTropicalIslandEndingScene_ModelObj[2]->coords.z = yoshisTropicalIslandEndingScene_DonkeyBananaPosTbl[0].z;
    SetFadeInTypeAndTime(0, 16);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_DonkeyBananaPosTbl[1], 60, yoshisTropicalIslandEndingScene_ModelObj[2]);
    HuPrcSleep(60);
    WipeColorSet(255, 255, 255);
    InitFadeOut(0, 0);
    HuPrcSleep(5);
    MBTexAnimSlotKill(yoshisTropicalIslandEndingScene_DonkeyTexAnim);
    MBModelKill(yoshisTropicalIslandEndingScene_ModelObj[2]);
    yoshisTropicalIslandEndingScene_ModelObj[2] = NULL;
    MBModelDispOn(yoshisTropicalIslandEndingScene_ModelObj[1]);
    PlaySound(0x52);
    SetFadeInTypeAndTime(0, 16);
    yoshisTropicalIslandEndingScene_ModelObj[15] = MBModelCreate(0x4E, NULL);
    yoshisTropicalIslandEndingScene_ModelObj[15]->coords.x = yoshisTropicalIslandEndingScene_ModelObj[1]->coords.x;
    yoshisTropicalIslandEndingScene_ModelObj[15]->coords.y = yoshisTropicalIslandEndingScene_ModelObj[1]->coords.y;
    yoshisTropicalIslandEndingScene_ModelObj[15]->coords.z = yoshisTropicalIslandEndingScene_ModelObj[1]->coords.z;
    ((omObjData *) yoshisTropicalIslandEndingScene_ModelObj[15]->omObj1)->rot.x = -185.0f;
    HmfModelData[*yoshisTropicalIslandEndingScene_ModelObj[15]->omObj1->model].motionSpeed = 2.0f;
    for (j = 0; j < 1; j++) {
        for (i = 0; i < 70; i += 2) {
            yoshisTropicalIslandEndingScene_ModelObj[15]->xScale = yoshisTropicalIslandEndingScene_ModelObj[15]->yScale = yoshisTropicalIslandEndingScene_ModelObj[15]->zScale = i;
            HuPrcVSleep();
        }
    }
    MBModelKill(yoshisTropicalIslandEndingScene_ModelObj[15]);
    yoshisTropicalIslandEndingScene_ModelObj[15] = NULL;
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_DonkeyBananaPosTbl[2], 20, yoshisTropicalIslandEndingScene_ModelObj[1]);
    HuPrcSleep(20);
    yoshisTropicalIslandEndingScene_ModelObj[1]->coords.x = yoshisTropicalIslandEndingScene_DonkeyBananaPosTbl[3].x;
    yoshisTropicalIslandEndingScene_ModelObj[1]->coords.y = yoshisTropicalIslandEndingScene_DonkeyBananaPosTbl[3].y;
    yoshisTropicalIslandEndingScene_ModelObj[1]->coords.z = yoshisTropicalIslandEndingScene_DonkeyBananaPosTbl[3].z;
    yoshisTropicalIslandEndingScene_ModelObj[1]->xScale = yoshisTropicalIslandEndingScene_ModelObj[1]->yScale = yoshisTropicalIslandEndingScene_ModelObj[1]->zScale = 1.0f;
    yoshisTropicalIslandEndingScene_ModelObj[1]->rot.x = 0.0f;
    yoshisTropicalIslandEndingScene_ModelObj[1]->rot.y = 0.0f;
    yoshisTropicalIslandEndingScene_ModelObj[1]->rot.z = 1.0f;
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj[1]);
    yoshisTropicalIslandEndingScene_TaskObj[1] = NULL;
    MBMotionSet(yoshisTropicalIslandEndingScene_ModelObj[8], 4, 0);
    MBMotionEndShiftSet(yoshisTropicalIslandEndingScene_ModelObj[8], 1, 2);
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 20, yoshisTropicalIslandEndingScene_ModelObj[8]);
    MBModelVelYZSet(yoshisTropicalIslandEndingScene_ModelObj[8], 50.0f, -5.0f);
    MBModelJumpWait(yoshisTropicalIslandEndingScene_ModelObj[8]);
    yoshisTropicalIslandEndingScene_TaskObj[1] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_DonkeyBananaTurn);
    yoshisTropicalIslandEndingScene_TaskObj[1]->rot.y = 0.0f;
    HuPrcSleep(30);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[8], 5, 0);
    MBTweenTurnCreate(0, &yoshisTropicalIslandEndingScene_ModelObj[8]->coords, 50, yoshisTropicalIslandEndingScene_ModelObj[11]);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_DonkeyBananaPosTbl[4], 90, yoshisTropicalIslandEndingScene_ModelObj[1]);
    HuPrcSleep(90);
    HuPrcSleep(10);
    MBMotionSet(yoshisTropicalIslandEndingScene_ModelObj[8], 0, 0);
    MBMotionEndShiftSet(yoshisTropicalIslandEndingScene_ModelObj[8], 1, 2);
    MBMotionSet(yoshisTropicalIslandEndingScene_ModelObj[9], 3, 2);
    MBMotionSet(yoshisTropicalIslandEndingScene_ModelObj[10], 2, 2);
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[9]->coords, &yoshisTropicalIslandEndingScene_ModelObj[8]->coords, &yoshisTropicalIslandEndingScene_ModelObj[9]->rot);
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[10]->coords, &yoshisTropicalIslandEndingScene_ModelObj[8]->coords, &yoshisTropicalIslandEndingScene_ModelObj[10]->rot);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_DonkeyCastPosTbl[3], 30, yoshisTropicalIslandEndingScene_ModelObj[9]);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_DonkeyCastPosTbl[5], 30, yoshisTropicalIslandEndingScene_ModelObj[10]);
    HuPrcSleep(30);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[9], 1, 2);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[10], 1, 2);
    HuPrcSleep(30);
    InitFadeOut(1, 16);
    HuPrcSleep(21);
    yoshisTropicalIslandEndingScene_SlotKillAll();
    MBBackKill();
    MBEffSlotKill(yoshisTropicalIslandEndingScene_EffSlot);
    yoshisTropicalIslandEndingScene_EffSlot = MBEffSlotCreate(0x26, 0x20);
    MBEffSlotScaleSet(yoshisTropicalIslandEndingScene_EffSlot, 5.0f, 5.0f, 5.0f);
    HuPrcSleep(5);
    LoadBackgroundIndex(0);
    HuPrcSleep(2);
    MBCameraPos3DSet(&yoshisTropicalIslandEndingScene_DonkeyCamera[0]);
    yoshisTropicalIslandEndingScene_ModelObj[0] = MBModelCreate(MBPlayerModelNoGet(GwCommon.boardWork[3]), (void *) yoshisTropicalIslandEndingScene_DonkeyCharMotTbl[GwPlayer[GwCommon.boardWork[3]].character]);
    MBMotionSet(yoshisTropicalIslandEndingScene_ModelObj[0], 3, 2);
    yoshisTropicalIslandEndingScene_ModelObj[1] = MBModelCreate(0x26, NULL);
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x = yoshisTropicalIslandEndingScene_DonkeyRollPosTbl[0].x;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.y = yoshisTropicalIslandEndingScene_DonkeyRollPosTbl[0].y;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.z = yoshisTropicalIslandEndingScene_DonkeyRollPosTbl[0].z;
    yoshisTropicalIslandEndingScene_ModelObj[1]->coords.x = yoshisTropicalIslandEndingScene_DonkeyRollPosTbl[0].x + 400.0f;
    yoshisTropicalIslandEndingScene_ModelObj[1]->coords.y = yoshisTropicalIslandEndingScene_DonkeyRollPosTbl[0].y;
    yoshisTropicalIslandEndingScene_ModelObj[1]->coords.z = yoshisTropicalIslandEndingScene_DonkeyRollPosTbl[0].z;
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.x = yoshisTropicalIslandEndingScene_ModelObj[1]->rot.x = -1.0f;
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.y = yoshisTropicalIslandEndingScene_ModelObj[1]->rot.y = 0.0f;
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.z = yoshisTropicalIslandEndingScene_ModelObj[1]->rot.z = 0.0f;
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_DonkeyRollPosTbl[2], 85, yoshisTropicalIslandEndingScene_ModelObj[0]);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_DonkeyRollPosTbl[1], 85, yoshisTropicalIslandEndingScene_ModelObj[1]);
    yoshisTropicalIslandEndingScene_TaskObj[1] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_DonkeyDustMain);
    yoshisTropicalIslandEndingScene_TaskObj[1]->work[0] = 0;
    HuPrcVSleep();
    SetFadeInTypeAndTime(1, 16);
    for (i = 0; i < 78; i++) {
        yoshisTropicalIslandEndingScene_DonkeyCamera[0].x = yoshisTropicalIslandEndingScene_DonkeyCamera[1].x / 2.0f + yoshisTropicalIslandEndingScene_DonkeyCamera[0].x;
        yoshisTropicalIslandEndingScene_DonkeyCamera[0].y = yoshisTropicalIslandEndingScene_DonkeyCamera[1].y / 2.0f + yoshisTropicalIslandEndingScene_DonkeyCamera[0].y;
        yoshisTropicalIslandEndingScene_DonkeyCamera[0].z = yoshisTropicalIslandEndingScene_DonkeyCamera[1].z / 2.0f + yoshisTropicalIslandEndingScene_DonkeyCamera[0].z;
        MBCameraPos3DSet(&yoshisTropicalIslandEndingScene_DonkeyCamera[0]);
        if (i == 62) {
            InitFadeOut(1, 16);
        }
        HuPrcVSleep();
    }
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj[1]);
    yoshisTropicalIslandEndingScene_TaskObj[1] = NULL;
    HuPrcSleep(10);
    yoshisTropicalIslandEndingScene_SlotKillAll();
    MBBackKill();
    HuPrcSleep(5);
    LoadBackgroundIndex(1);
    for (i = 0; i < 8; i++) {
        if (i < 3) {
            yoshisTropicalIslandEndingScene_ModelObj[i] = MBModelCreate(MBPlayerModelNoGet(GwCommon.boardWork[i]), (void *) yoshisTropicalIslandEndingScene_DonkeyCharMotTbl2[GwPlayer[GwCommon.boardWork[i]].character]);
            HuCharFaceMotionLoad(*yoshisTropicalIslandEndingScene_ModelObj[i]->omObj1->model, GwPlayer[GwCommon.boardWork[i]].character, 0x80);
        } else {
            yoshisTropicalIslandEndingScene_ModelObj[i] = MBModelCreate(models.model[i - 3], NULL);
        }
        if (models.model[i - 3] != 8) {
            Hu3DModelDynamicFree(*yoshisTropicalIslandEndingScene_ModelObj[i]->omObj1->model);
        }
        if ((i == 0) | (i == 7)) {
            yoshisTropicalIslandEndingScene_ModelObj[i]->coords.x = yoshisTropicalIslandEndingScene_DonkeyCastPosTbl[i * 2].x;
            yoshisTropicalIslandEndingScene_ModelObj[i]->coords.y = yoshisTropicalIslandEndingScene_DonkeyCastPosTbl[i * 2].y;
            yoshisTropicalIslandEndingScene_ModelObj[i]->coords.z = yoshisTropicalIslandEndingScene_DonkeyCastPosTbl[i * 2].z;
            if (i == 7) {
                ((omObjData *) yoshisTropicalIslandEndingScene_ModelObj[i]->omObj1)->rot.x = 90.0f;
                yoshisTropicalIslandEndingScene_ModelObj[i]->coords.x = yoshisTropicalIslandEndingScene_DonkeyStarPos.x;
                yoshisTropicalIslandEndingScene_ModelObj[i]->coords.y = yoshisTropicalIslandEndingScene_DonkeyStarPos.y;
                yoshisTropicalIslandEndingScene_ModelObj[i]->coords.z = yoshisTropicalIslandEndingScene_DonkeyStarPos.z;
            }
        } else {
            yoshisTropicalIslandEndingScene_ModelObj[i]->coords.x = yoshisTropicalIslandEndingScene_DonkeyCastPosTbl[i * 2 + 1].x;
            yoshisTropicalIslandEndingScene_ModelObj[i]->coords.y = yoshisTropicalIslandEndingScene_DonkeyCastPosTbl[i * 2 + 1].y;
            yoshisTropicalIslandEndingScene_ModelObj[i]->coords.z = yoshisTropicalIslandEndingScene_DonkeyCastPosTbl[i * 2 + 1].z;
            if (i == 6) {
                yoshisTropicalIslandEndingScene_ModelObj[i]->height = 30.0f;
                yoshisTropicalIslandEndingScene_TaskObj[i] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_DonkeyFloatMain);
                yoshisTropicalIslandEndingScene_TaskObj[i]->work[0] = i;
                yoshisTropicalIslandEndingScene_TaskObj[i]->trans.y = yoshisTropicalIslandEndingScene_ModelObj[i]->height;
                yoshisTropicalIslandEndingScene_TaskObj[i]->rot.y = 0.0f;
            }
        }
        MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, &Hu3DCameraCur->pos, &yoshisTropicalIslandEndingScene_ModelObj[i]->rot);
    }
    MBFlagCreate(*yoshisTropicalIslandEndingScene_ModelObj[5]->omObj1->model);
    yoshisTropicalIslandEndingScene_ModelObj[11] = MBModelCreate(0x27, NULL);
    yoshisTropicalIslandEndingScene_TaskObj[11] = omAddObj(0x2000, 0, 0, -1, yoshisTropicalIslandEndingScene_DonkeyBananaHold);
    yoshisTropicalIslandEndingScene_TaskObj[11]->rot.y = 0.0f;
    yoshisTropicalIslandEndingScene_ModelObj[10] = MBModelCreate(0x3F, NULL);
    yoshisTropicalIslandEndingScene_ModelObj[10]->coords.x = yoshisTropicalIslandEndingScene_DonkeyChestPos2.x;
    yoshisTropicalIslandEndingScene_ModelObj[10]->coords.y = yoshisTropicalIslandEndingScene_DonkeyChestPos2.y;
    yoshisTropicalIslandEndingScene_ModelObj[10]->coords.z = yoshisTropicalIslandEndingScene_DonkeyChestPos2.z;
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[10]->coords, &Hu3DCameraCur->pos, &yoshisTropicalIslandEndingScene_ModelObj[10]->rot);
    Hu3DMotionAttrChange(*yoshisTropicalIslandEndingScene_ModelObj[10]->omObj1->model, 2, 0);
    Hu3DMotionTimeSet(*yoshisTropicalIslandEndingScene_ModelObj[10]->omObj1->model, Hu3DModelMotionMaxTimeGet(*yoshisTropicalIslandEndingScene_ModelObj[10]->omObj1->model));
    SetFadeInTypeAndTime(1, 16);
    HuPrcSleep(30);
    for (i = 0; i < 8; i++) {
        if ((i == 7) | (i == 0)) {
            continue;
        }
        MBTweenTurnCreate(0, &yoshisTropicalIslandEndingScene_ModelObj[7]->coords, 20, yoshisTropicalIslandEndingScene_ModelObj[i]);
    }
    HuPrcSleep(20);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_DonkeyCastPosTbl[14], 60, yoshisTropicalIslandEndingScene_ModelObj[7]);
    for (j = 0; j < 60; j++) {
        for (i = 0; i < 8; i++) {
            if ((i == 7) | (i == 0)) {
                continue;
            }
            MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, &yoshisTropicalIslandEndingScene_ModelObj[7]->coords, &yoshisTropicalIslandEndingScene_ModelObj[i]->rot);
        }
        HuPrcVSleep();
    }
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[0], 1, 2);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_DonkeyCastPosTbl[1], 20, yoshisTropicalIslandEndingScene_ModelObj[0]);
    HuPrcSleep(20);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[0], 0, 2);
    for (i = 0; i < 8; i++) {
        if ((i == 7) | (i == 0)) {
            continue;
        }
        MBTweenTurnCreate(0, &yoshisTropicalIslandEndingScene_DonkeyCastPosTbl[1], 20, yoshisTropicalIslandEndingScene_ModelObj[i]);
    }
    MBTweenTurnCreate(0, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords, 1, yoshisTropicalIslandEndingScene_ModelObj[7]);
    HuPrcSleep(1);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_DonkeyCastPosTbl[15], 20, yoshisTropicalIslandEndingScene_ModelObj[7]);
    MBModelDispOff(yoshisTropicalIslandEndingScene_ModelObj[7]);
    HuPrcSleep(3);
    MBModelDispOn(yoshisTropicalIslandEndingScene_ModelObj[7]);
    HuPrcSleep(17);
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 20, yoshisTropicalIslandEndingScene_ModelObj[7]);
    HuPrcSleep(20);
    yoshisTropicalIslandEndingScene_TaskObj[7] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_DonkeyFloatMain);
    yoshisTropicalIslandEndingScene_TaskObj[7]->work[0] = 7;
    yoshisTropicalIslandEndingScene_TaskObj[7]->trans.y = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj[7]->rot.y = 0.0f;
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[0], 2, 0);
}

void yoshisTropicalIslandEndingScene_DonkeyEnding(void) {
    yoshisTropicalIslandEndingScene_DonkeyChestScene();
    yoshisTropicalIslandEndingScene_DonkeyBananaScene();
}

void yoshisTropicalIslandEndingScene_DonkeyStarSwing(omObjData *obj) {
    obj->rot.x += 5.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.x = sinf(obj->rot.x * 0.017453292519943295) * 0.2f;
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.z = 1.0f;
}

// Lets the stars circle.
void yoshisTropicalIslandEndingScene_DonkeyStarRing(omObjData *obj) {
    s32 count = yoshisTropicalIslandEndingScene_DonkeyStarNum;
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

// All stars become one big star, which flies away.
void yoshisTropicalIslandEndingScene_DonkeyStarScene(void) {
    omObjData *obj;
    f32 radius;
    f32 angle;
    s32 i;
    s32 count = yoshisTropicalIslandEndingScene_DonkeyStarNum;

    radius = yoshisTropicalIslandEndingScene_StarRadiusTbl[yoshisTropicalIslandEndingScene_BoardNo];
    for (i = 0; i < count; i++) {
        yoshisTropicalIslandEndingScene_ModelObj[i] = MBModelCreate(37, NULL);
        angle = 360 / count * i * 0.017453292519943295;
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, sinf(angle) * radius + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y, cosf(angle) * radius + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z);
        // // Sets the position, although this is the scale. The ring sets both again in the next frame.
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo], yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo], yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo]);
        yoshisTropicalIslandEndingScene_Trail[i] = MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj[i], 1);
    }
    obj = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_DonkeyStarRing);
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
    yoshisTropicalIslandEndingScene_Trail[0] = MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj[0], 1);
    Hu3DModelAttrChange(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, 0x10000, 0x10000);
    Hu3DModelRemakeStatic(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model);
    Hu3DModelColorSet(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, 255, 255, 255, 255);
    yoshisTropicalIslandEndingScene_ModelObj[0]->xScale = 2.0f * yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo];
    yoshisTropicalIslandEndingScene_ModelObj[0]->yScale = 2.0f * yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo];
    yoshisTropicalIslandEndingScene_ModelObj[0]->zScale = 2.0f * yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo];
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x = yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.y = yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.z = yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z;
    omDelObj(obj);
    obj = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_DonkeyStarSwing);
    obj->rot.x = 0.0f;
    HuPrcSleep(5);
    SetFadeInTypeAndTime(0, 16);
    HuPrcSleep(16);
    for (i = 248; i >= 0; i -= 4) {
        Hu3DModelColorSet(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, i, i, i, 255);
        HuPrcVSleep();
    }
    MBBackTPLvlSet(64);
    Hu3DBackClearSet(0);
    PlaySound(0x54);
    i = 0;
    radius = 0.0f;
    while (1) {
        yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x += radius;
        yoshisTropicalIslandEndingScene_ModelObj[0]->coords.y += yoshisTropicalIslandEndingScene_DonkeyStarSpeed.y;
        yoshisTropicalIslandEndingScene_ModelObj[0]->coords.z += yoshisTropicalIslandEndingScene_DonkeyStarSpeed.z;
        yoshisTropicalIslandEndingScene_ModelObj[0]->xScale -= 0.1f;
        yoshisTropicalIslandEndingScene_ModelObj[0]->yScale -= 0.1f;
        yoshisTropicalIslandEndingScene_ModelObj[0]->zScale -= 0.1f;
        radius += yoshisTropicalIslandEndingScene_DonkeyStarSpeed.x;
        if (i == 0) {
            if (yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x <= yoshisTropicalIslandEndingScene_DonkeyStarEnd.x || yoshisTropicalIslandEndingScene_ModelObj[0]->coords.z <= yoshisTropicalIslandEndingScene_DonkeyStarEnd.z) {
                InitFadeOut(0, 8);
                i = 1;
            }
        }
        if (i != 0) {
            i++;
            if (i >= 18) {
                break;
            }
        }
        HuPrcVSleep();
    }
    MBBackTPLvlSet(255);
    Hu3DBackClearSet(1);
    omDelObj(obj);
    MBModelKill(yoshisTropicalIslandEndingScene_ModelObj[0]);
    yoshisTropicalIslandEndingScene_ModelObj[0] = NULL;
    MBTrailStop(yoshisTropicalIslandEndingScene_Trail[0]);
    yoshisTropicalIslandEndingScene_Trail[0] = NULL;
    MBBackKill();
    HuPrcSleep(10);
}
