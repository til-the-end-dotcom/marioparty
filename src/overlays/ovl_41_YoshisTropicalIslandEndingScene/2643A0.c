// Ending of Yoshi's Tropical Island: the stars build a way between the two Yoshis, and a fish swallows the last player.

#include "common.h"
#include "2643A0.h"

typedef struct FishInfo {
/* 0x00 */ char pad_00[0x40];
/* 0x40 */ s16 *model;
} FishInfo;
typedef struct FishObj {
/* 0x00 */ char pad_00[0x3C];
/* 0x3C */ struct FishInfo *omObj1;
} FishObj;
typedef struct FishMorphWork {
/* 0x00 */ char pad_00[0x18];
/* 0x18 */ f32 rate;
} FishMorphWork;
// Lower half of ModelNo10.
extern s16 yoshisTropicalIslandEndingScene_ModelNo10Low;
extern FishObj *yoshisTropicalIslandEndingScene_ModelObj10;

void yoshisTropicalIslandEndingScene_SlotKillAll(void);
void MBEffSlotKill(s32 index);
s32 MBCameraPosMoveStart(Vec3f *, Vec3f *, f32);
void MBPlayerModelCreate(s16 index, void *param_2);
void MBPlayerModelNormalSet(s16);

const s32 yoshisTropicalIslandEndingScene_YoshiGuestModelTbl[] = { 0x65, 0x66, 0x40, 7, 8, 0x6D, 13, -1 };

const Vec3f yoshisTropicalIslandEndingScene_YoshiGuestPosTbl[] = {
    { -115.0f, 0.0f, 2150.0f },
    { 115.0f, 0.0f, 2150.0f },
    { 0.0f, 850.0f, 2210.0f },
    { 385.0f, 0.0f, 2075.0f },
    { -360.0f, 0.0f, 2090.0f },
    { -215.0f, 186.5f, 2006.5f },
    { 200.0f, 0.0f, 1785.0f },
};

const Vec3f yoshisTropicalIslandEndingScene_YoshiPlayerPosTbl[] = {
    { 0.0f, 0.0f, 2165.0f },
    { -235.0f, 0.0f, 2140.0f },
    { 260.0f, 0.0f, 2120.0f },
    { -1200.0f, 200.0f, 200.0f },
    { 1350.0f, 200.0f, 200.0f },
};

const Vec3f yoshisTropicalIslandEndingScene_YoshiPlayerStartTbl[] = {
    { 0.0f, 0.0f, 1750.0f },
    { -235.0f, 0.0f, 1750.0f },
    { 260.0f, 0.0f, 1750.0f },
    { 0.0f, 0.0f, 2500.0f },
    { 0.0f, 350.0f, 2210.0f },
};

void yoshisTropicalIslandEndingScene_YoshiFishMorph(FishMorphWork *work) {
    Hu3DModelObjVtxBlendEx(*yoshisTropicalIslandEndingScene_ModelObj10->omObj1->model, yoshisTropicalIslandEndingScene_ModelNo10Low, work->rate, "pukuSa-bmerge1", "pukuSa-bmerge2", 0);
}

// Moves the small stars around the star.
void yoshisTropicalIslandEndingScene_YoshiStarRing(StarRingWork *work) {
    s32 count = yoshisTropicalIslandEndingScene_StarNumTbl[GwSystem.unk_00];
    s32 i;

    switch (work->mode) {
        case 0:
            for (i = 0; i < work->count; i++) {
                f32 angle = (360 / count) * i;

                HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj8[i]->coords, sinf((angle + work->angle) * 0.017453292519943295) * work->radius + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y, cosf((angle + work->angle) * 0.017453292519943295) * work->radius + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z);
                HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj8[i]->xScale, work->scale, work->scale, work->scale);
            }
            work->angle -= 2.0f;
            if (work->angle <= 0.0f) {
                work->angle += 360.0f;
            }
            work->time++;
            break;
        case 1:
            for (i = 0; i < work->count; i++) {
                f32 angle = (360 / count) * i;

                HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj8[i]->coords, sinf((angle + work->angle) * 0.017453292519943295) * work->radius + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y, cosf((angle + work->angle) * 0.017453292519943295) * work->radius + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z + work->offsetZ);
                HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj8[i]->xScale, work->scale, work->scale, work->scale);
                yoshisTropicalIslandEndingScene_ModelObj8[i]->rot.x = sinf(sinf(work->swing * 0.017453292519943295) * 10.0f * 0.017453292519943295);
                yoshisTropicalIslandEndingScene_ModelObj8[i]->rot.z = cosf(sinf(work->swing * 0.017453292519943295) * 10.0f * 0.017453292519943295);
            }
            work->swing += 5.0f;
            if (work->swing >= 360.0f) {
                work->swing -= 360.0f;
            }
            break;
    }
}

// The star flies in circles. With work[0] = 1 it stops the circle after the round.
void yoshisTropicalIslandEndingScene_YoshiStarMain(omObjData *obj) {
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
            yoshisTropicalIslandEndingScene_ModelObj2[0]->coords.x = sinf(obj->rot.x * 0.017453292519943295) * 70.0f * 5.0f + obj->trans.x;
            yoshisTropicalIslandEndingScene_ModelObj2[0]->coords.y = obj->trans.y;
            yoshisTropicalIslandEndingScene_ModelObj2[0]->coords.z = obj->trans.z - 150.0f + cosf(obj->rot.x * 0.017453292519943295) * 30.0f * 5.0f;
            if (!(obj->work[3] & 1)) {
                MBEffSlotScaleSet(yoshisTropicalIslandEndingScene_EffSlot, 3.0f, 3.0f, 3.0f);
                MBEffSlotStart(yoshisTropicalIslandEndingScene_EffSlot, yoshisTropicalIslandEndingScene_ModelObj2[0]->coords.x, yoshisTropicalIslandEndingScene_ModelObj2[0]->coords.y - 40.0f, yoshisTropicalIslandEndingScene_ModelObj2[0]->coords.z, 3);
            }
            obj->work[3]++;
            break;
        case 2:
            obj->rot.x += 5.0f;
            if (obj->rot.x >= 360.0f) {
                obj->rot.x -= 360.0f;
            }
            yoshisTropicalIslandEndingScene_ModelObj2[0]->omObj1->rot.x = 0.0f;
            yoshisTropicalIslandEndingScene_ModelObj2[0]->omObj1->rot.y = 0.0f;
            yoshisTropicalIslandEndingScene_ModelObj2[0]->omObj1->rot.z = sinf(obj->rot.x * 0.017453292519943295) * 10.0f;
            break;
    }
}

void yoshisTropicalIslandEndingScene_YoshiTeresaFloat(omObjData *obj) {
    yoshisTropicalIslandEndingScene_ModelObj5[0]->coords.y = 0.0f;
    yoshisTropicalIslandEndingScene_ModelObj5[0]->height = sinf(obj->rot.y * 0.017453292519943295) * 20.0f + yoshisTropicalIslandEndingScene_YoshiGuestPosTbl[5].y;
    obj->rot.y += 2.0f;
    if (obj->rot.y >= 360.0f) {
        obj->rot.y -= 360.0f;
    }
}

// Moves guest 6 up and down with a break at both ends.
void yoshisTropicalIslandEndingScene_YoshiHoverMain(omObjData *obj) {
    switch (obj->work[0]) {
        case 0:
            yoshisTropicalIslandEndingScene_ModelObj6[0]->height += 10.0f;
            if (yoshisTropicalIslandEndingScene_ModelObj6[0]->height >= 200.0f) {
                obj->work[0] = 1;
                obj->work[1] = 20;
            }
            break;
        case 1:
            obj->work[1]--;
            if (obj->work[1] == 0) {
                obj->work[0] = 2;
            }
            break;
        case 2:
            yoshisTropicalIslandEndingScene_ModelObj6[0]->height -= 40.0f;
            if (yoshisTropicalIslandEndingScene_ModelObj6[0]->height <= 0.0f) {
                obj->work[0] = 3;
                obj->work[1] = 40;
            }
            break;
        case 3:
            obj->work[1]--;
            if (obj->work[1] == 0) {
                obj->work[0] = 0;
            }
            break;
    }
}

// Plays the ending of Yoshi's Tropical Island.
void yoshisTropicalIslandEndingScene_YoshiEnding(void) {
    Object *models[7];
    Vec3f step;
    omObjData *obj;
    f32 scale;
    s32 count;
    s32 i;
    s32 j;

    count = yoshisTropicalIslandEndingScene_StarNumTbl[GwSystem.unk_00];
    scale = yoshisTropicalIslandEndingScene_StarRadiusTbl[yoshisTropicalIslandEndingScene_BoardNo];
    MBEffSlotScaleSet(yoshisTropicalIslandEndingScene_EffSlot, 4.0f, 4.0f, 4.0f);
    for (i = 0; i < count; i++) {
        f32 angle;

        yoshisTropicalIslandEndingScene_ModelObj8[i] = MBModelCreate(0x25, NULL);
        angle = 360 / count * i * 0.017453292519943295;
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj8[i]->coords, sinf(angle) * scale + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y, cosf(angle) * scale + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj8[i]->xScale, yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo], yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo], yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo]);
        yoshisTropicalIslandEndingScene_Trail8[i] = MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj8[i], 2);
    }
    obj = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_YoshiStarRing);
    yoshisTropicalIslandEndingScene_TaskObj[0] = obj;
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    obj->trans.x = scale;
    obj->trans.y = count;
    obj->scale.x = yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo];
    obj->work[0] = 0;
    obj->work[3] = 0;
    for (i = 0; i < 7; i++) {
        f32 angle;

        models[i] = MBModelCreate(0x75, NULL);
        angle = (i * 51 + 30) * 0.017453292519943295;
        HuVecCopyXYZ(&models[i]->coords, sinf(angle) * 270.0f + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y - 20.0f, cosf(angle) * 270.0f + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z);
        Hu3DModelColorChangeInit(*models[i]->omObj1->model);
        Hu3DModelTPLvlSet(*models[i]->omObj1->model, 255);
    }
    LoadBackgroundIndex(0x12);
    MBCameraPos3DSet(&yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[0]);
    yoshisTropicalIslandEndingScene_ModelObj[0] = MBModelCreate(0x65, (void *) yoshisTropicalIslandEndingScene_YoshiPairMotTbl);
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x = yoshisTropicalIslandEndingScene_YoshiPairPosTbl[0].x;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.y = yoshisTropicalIslandEndingScene_YoshiPairPosTbl[0].y;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.z = yoshisTropicalIslandEndingScene_YoshiPairPosTbl[0].z;
    yoshisTropicalIslandEndingScene_ModelObj[1] = MBModelCreate(0x66, (void *) yoshisTropicalIslandEndingScene_YoshiPairMotTbl);
    yoshisTropicalIslandEndingScene_ModelObj[1]->coords.x = yoshisTropicalIslandEndingScene_YoshiPairPosTbl[1].x;
    yoshisTropicalIslandEndingScene_ModelObj[1]->coords.y = yoshisTropicalIslandEndingScene_YoshiPairPosTbl[1].y;
    yoshisTropicalIslandEndingScene_ModelObj[1]->coords.z = yoshisTropicalIslandEndingScene_YoshiPairPosTbl[1].z;
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &yoshisTropicalIslandEndingScene_ModelObj[1]->coords, &yoshisTropicalIslandEndingScene_ModelObj[0]->rot);
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[1]->coords, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &yoshisTropicalIslandEndingScene_ModelObj[1]->rot);
    WipeColorSet(255, 255, 255);
    SetFadeInTypeAndTime(2, 16);
    PlaySound(0x48);
    HuPrcSleep(16);
    scale = -7.5f;
    while (obj->trans.x >= 270.0f) {
        obj->trans.x += scale;
        if (obj->trans.x <= 300.0f) {
            scale += 0.5;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(23);
    for (i = 0; i < count; i++) {
        MBTrailStop(yoshisTropicalIslandEndingScene_Trail8[i]);
        yoshisTropicalIslandEndingScene_Trail8[i] = NULL;
    }
    obj->work[3] = 1;
    obj->scale.z = 0.0f;
    WipeColorSet(255, 255, 255);
    InitFadeOut(0, 0);
    PlaySound(0x59);
    HuPrcSleep(15);
    SetFadeInTypeAndTime(0, 10);
    HuPrcSleep(30);
    for (scale = obj->scale.x; scale >= 0.0f; scale -= 0.05f) {
        obj->scale.x = scale;
        HuPrcVSleep();
    }
    obj->scale.x = 0.0f;
    for (j = 0; j < 20; j++) {
        for (i = 0; i < 7; i++) {
            Hu3DModelTPLvlSet(*models[i]->omObj1->model, 255 - j * 255 / 20);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 7; i++) {
        MBModelKill(models[i]);
    }
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 20, yoshisTropicalIslandEndingScene_ModelObj[0]);
    HuPrcSleep(10);
    HuPrcSleep(MBCameraPosMoveStart(&yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[0], &yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[1], 10.0f) / 2);
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj[0]);
    yoshisTropicalIslandEndingScene_TaskObj[0] = NULL;
    step.x = (yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[3].x - yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[2].x) / 5.0f;
    step.y = (yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[3].y - yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[2].y) / 5.0f;
    step.z = (yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[3].z - yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[2].z) / 5.0f;
    for (i = 0; i < 4; i++) {
        f32 turn;

        if (i == 0) {
            PlaySound(0x5B);
        } else if (i == 1) {
            PlaySound(0x5D);
        }
        scale = 0.0f;
        turn = 45.0f;
        while (scale <= yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo]) {
            HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj8[i]->coords, yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[3].x - (i + 1) * step.x, yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[3].y - (i + 1) * step.y, yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[3].z - (i + 1) * step.z);
            HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj8[i]->xScale, scale, scale, scale);
            yoshisTropicalIslandEndingScene_ModelObj8[i]->rot.x = sinf(turn * 0.017453292519943295);
            yoshisTropicalIslandEndingScene_ModelObj8[i]->rot.z = cosf(turn * 0.017453292519943295);
            HuPrcVSleep();
            scale += 0.05;
            turn += 36.0f;
        }
        if (i == 1) {
            MBTweenTurnCreate(0, &yoshisTropicalIslandEndingScene_ModelObj[1]->coords, 20, yoshisTropicalIslandEndingScene_ModelObj[0]);
            PlayMusic(2);
        }
    }
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[0], 4, 0);
    MBMotionEndShiftSet(yoshisTropicalIslandEndingScene_ModelObj[0], 0, 2);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[1], 1, 2);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_YoshiPairPosTbl[0], 30, yoshisTropicalIslandEndingScene_ModelObj[1]);
    HuPrcSleep(5);
    InitFadeOut(0, 15);
    HuPrcSleep(20);
    MBBackKill();
    for (i = 0; i < count; i++) {
        MBModelKill(yoshisTropicalIslandEndingScene_ModelObj8[i]);
        yoshisTropicalIslandEndingScene_ModelObj8[i] = NULL;
    }
    MBEffSlotKill(yoshisTropicalIslandEndingScene_EffSlot);
    yoshisTropicalIslandEndingScene_EffSlot = MBEffSlotCreate(0x26, 0x20);
    MBEffSlotScaleSet(yoshisTropicalIslandEndingScene_EffSlot, 2.0f, 2.0f, 2.0f);
    HuPrcSleep(7);
    LoadBackgroundIndex(0x18);
    for (i = 0; i < 4; i++) {
        if (GwCommon.boardWork[3] != i) {
            MBPlayerModelCreate(i, (void *) yoshisTropicalIslandEndingScene_YoshiCharMotTbl[GwPlayer[i].character]);
            MBPlayerModelNormalSet(i);
            HuCharFaceMotionLoad(*GwPlayer[i].player_obj->omObj1->model, GwPlayer[i].character, 0x80);
            GwPlayer[i].flags |= 2;
        }
    }
    for (i = 0; i < 3; i++) {
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[i]].player_obj->coords, 600.0f, yoshisTropicalIslandEndingScene_YoshiPlayerStartTbl[i].y, yoshisTropicalIslandEndingScene_YoshiPlayerStartTbl[i].z);
        MBVecDirGet(&GwPlayer[GwCommon.boardWork[i]].player_obj->coords, &Hu3DCameraCur->pos, &GwPlayer[GwCommon.boardWork[i]].player_obj->rot);
    }
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, yoshisTropicalIslandEndingScene_YoshiGuestPosTbl[0].x, yoshisTropicalIslandEndingScene_YoshiGuestPosTbl[0].y, yoshisTropicalIslandEndingScene_YoshiGuestPosTbl[0].z);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->rot, 1.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[1]->coords, 600.0f, yoshisTropicalIslandEndingScene_YoshiGuestPosTbl[1].y, yoshisTropicalIslandEndingScene_YoshiGuestPosTbl[1].z);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[1]->rot, -1.0f, 0.0f, 0.0f);
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &yoshisTropicalIslandEndingScene_ModelObj[1]->coords, &yoshisTropicalIslandEndingScene_ModelObj[0]->rot);
    SetFadeInTypeAndTime(0, 16);
    HuPrcSleep(16);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_YoshiGuestPosTbl[1], 50, yoshisTropicalIslandEndingScene_ModelObj[1]);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[1], 2, 0);
    HuPrcSleep(100);
    MBMotionSet(yoshisTropicalIslandEndingScene_ModelObj[1], 4, 2);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[0], 4, 2);
    MBMotionSet(GwPlayer[GwCommon.boardWork[0]].player_obj, 3, 2);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_YoshiPlayerStartTbl[0], 40, GwPlayer[GwCommon.boardWork[0]].player_obj);
    MBVecDirGet(&GwPlayer[GwCommon.boardWork[0]].player_obj->coords, &yoshisTropicalIslandEndingScene_YoshiPlayerStartTbl[0], &GwPlayer[GwCommon.boardWork[0]].player_obj->rot);
    HuPrcSleep(30);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 4, 0);
    MBMotionEndShiftSet(GwPlayer[GwCommon.boardWork[0]].player_obj, 0, 2);
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 15, GwPlayer[GwCommon.boardWork[0]].player_obj);
    for (i = 0; i < 5; i++) {
        MBEffSlotStart(yoshisTropicalIslandEndingScene_EffSlot, GwPlayer[GwCommon.boardWork[0]].player_obj->coords.x - 20.0f, GwPlayer[GwCommon.boardWork[0]].player_obj->coords.y - 50.0f, GwPlayer[GwCommon.boardWork[0]].player_obj->coords.z + 100.0f, 1);
        HuPrcSleep(1);
    }
    HuPrcSleep(5);
    MBTweenTurnCreate(0, &GwPlayer[GwCommon.boardWork[0]].player_obj->coords, 10, yoshisTropicalIslandEndingScene_ModelObj[0]);
    MBTweenTurnCreate(0, &GwPlayer[GwCommon.boardWork[0]].player_obj->coords, 10, yoshisTropicalIslandEndingScene_ModelObj[1]);
    HuPrcSleep(20);
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 40, yoshisTropicalIslandEndingScene_ModelObj[0]);
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 40, yoshisTropicalIslandEndingScene_ModelObj[1]);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 1, 2);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_YoshiPlayerPosTbl[0], 20, GwPlayer[GwCommon.boardWork[0]].player_obj);
    HuPrcSleep(20);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 0, 2);
    MBMotionSet(GwPlayer[GwCommon.boardWork[1]].player_obj, 3, 2);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_YoshiPlayerStartTbl[1], 40, GwPlayer[GwCommon.boardWork[1]].player_obj);
    MBVecDirGet(&GwPlayer[GwCommon.boardWork[1]].player_obj->coords, &yoshisTropicalIslandEndingScene_YoshiPlayerStartTbl[1], &GwPlayer[GwCommon.boardWork[1]].player_obj->rot);
    HuPrcSleep(20);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[1]].player_obj, 4, 0);
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 20, GwPlayer[GwCommon.boardWork[1]].player_obj);
    for (i = 0; i < 10; i++) {
        MBEffSlotStart(yoshisTropicalIslandEndingScene_EffSlot, GwPlayer[GwCommon.boardWork[1]].player_obj->coords.x - 20.0f, GwPlayer[GwCommon.boardWork[1]].player_obj->coords.y - 50.0f, GwPlayer[GwCommon.boardWork[1]].player_obj->coords.z + 100.0f, 1);
        HuPrcSleep(1);
    }
    MBMotionSet(GwPlayer[GwCommon.boardWork[2]].player_obj, 1, 2);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_YoshiPlayerPosTbl[2], 20, GwPlayer[GwCommon.boardWork[2]].player_obj);
    MBVecDirGet(&GwPlayer[GwCommon.boardWork[2]].player_obj->coords, &yoshisTropicalIslandEndingScene_YoshiPlayerPosTbl[2], &GwPlayer[GwCommon.boardWork[2]].player_obj->rot);
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 20, yoshisTropicalIslandEndingScene_ModelObj[1]);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[1]].player_obj, 1, 2);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_YoshiPlayerPosTbl[1], 20, GwPlayer[GwCommon.boardWork[1]].player_obj);
    HuPrcSleep(20);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[2]].player_obj, 0, 2);
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 20, GwPlayer[GwCommon.boardWork[2]].player_obj);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[1]].player_obj, 0, 2);
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 20, yoshisTropicalIslandEndingScene_ModelObj[0]);
    HuPrcSleep(20);
    InitFadeOut(1, 16);
    HuPrcSleep(16);
    MBBackKill();
    for (i = 0; i < 4; i++) {
        MBPlayerModelKill(i);
    }
    MBMotionSet(yoshisTropicalIslandEndingScene_ModelObj[0], 0, 2);
    MBMotionSet(yoshisTropicalIslandEndingScene_ModelObj[1], 0, 2);
    MBEffSlotKill(yoshisTropicalIslandEndingScene_EffSlot);
    HuPrcSleep(5);
    LoadBackgroundIndex(0x12);
    MBPlayerModelCreate(GwCommon.boardWork[3], (void *) yoshisTropicalIslandEndingScene_YoshiCharMotTbl[GwPlayer[GwCommon.boardWork[3]].character]);
    MBPlayerModelNormalSet(GwCommon.boardWork[3]);
    GwPlayer[GwCommon.boardWork[3]].flags |= 2;
    HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[3]].player_obj->coords, yoshisTropicalIslandEndingScene_YoshiPairPosTbl[1].x, yoshisTropicalIslandEndingScene_YoshiPairPosTbl[1].y, yoshisTropicalIslandEndingScene_YoshiPairPosTbl[1].z);
    MBVecDirGet(&GwPlayer[GwCommon.boardWork[3]].player_obj->coords, &yoshisTropicalIslandEndingScene_YoshiPairPosTbl[0], &GwPlayer[GwCommon.boardWork[3]].player_obj->rot);
    step.x = (yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[3].x - yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[2].x) / 5.0f;
    step.y = (yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[3].y - yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[2].y) / 5.0f;
    step.z = (yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[3].z - yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[2].z) / 5.0f;
    for (i = 0; i < 4; i++) {
        f32 turn;

        yoshisTropicalIslandEndingScene_ModelObj8[i] = MBModelCreate(0x25, NULL);
        scale = 0.0f;
        turn = 45.0f;
        while (scale <= yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo]) {
            HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj8[i]->coords, yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[3].x - (i + 1) * step.x, yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[3].y - (i + 1) * step.y, yoshisTropicalIslandEndingScene_YoshiCameraPosTbl[3].z - (i + 1) * step.z);
            HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj8[i]->xScale, scale, scale, scale);
            yoshisTropicalIslandEndingScene_ModelObj8[i]->rot.x = sinf(turn * 0.017453292519943295);
            yoshisTropicalIslandEndingScene_ModelObj8[i]->rot.z = cosf(turn * 0.017453292519943295);
            scale += 0.05;
            turn += 36.0f;
        }
    }
    yoshisTropicalIslandEndingScene_ModelObj[4] = MBModelCreate(0x5C, NULL);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[4]->coords, yoshisTropicalIslandEndingScene_YoshiFishPosTbl[0].x, yoshisTropicalIslandEndingScene_YoshiFishPosTbl[0].y, yoshisTropicalIslandEndingScene_YoshiFishPosTbl[0].z);
    SetFadeInTypeAndTime(1, 16);
    MBMotionSet(GwPlayer[GwCommon.boardWork[3]].player_obj, 1, 2);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_YoshiPairPosTbl[2], 40, GwPlayer[GwCommon.boardWork[3]].player_obj);
    HuPrcSleep(12);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_YoshiFishPosTbl[1], 60, yoshisTropicalIslandEndingScene_ModelObj[4]);
    HuPrcSleep(31);
    MBModelDispOff(GwPlayer[GwCommon.boardWork[3]].player_obj);
    HuPrcSleep(16);
    InitFadeOut(1, 16);
    HuPrcSleep(16);
    MBBackKill();
    yoshisTropicalIslandEndingScene_SlotKillAll();
    HuPrcSleep(5);
    LoadBackgroundIndex(0x18);
    for (i = 0; i < 4; i++) {
        MBPlayerModelCreate(i, (void *) yoshisTropicalIslandEndingScene_YoshiCharMotTbl2[GwPlayer[i].character]);
        MBPlayerModelNormalSet(i);
        HuCharFaceMotionLoad(*GwPlayer[i].player_obj->omObj1->model, GwPlayer[i].character, 0x80);
        GwPlayer[i].flags |= 2;
    }
    for (i = 0; i < 4; i++) {
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[i]].player_obj->coords, yoshisTropicalIslandEndingScene_YoshiPlayerPosTbl[i].x, yoshisTropicalIslandEndingScene_YoshiPlayerPosTbl[i].y, yoshisTropicalIslandEndingScene_YoshiPlayerPosTbl[i].z);
        if (i == 3) {
            GwPlayer[GwCommon.boardWork[i]].player_obj->rot.x = 1.0f;
            GwPlayer[GwCommon.boardWork[i]].player_obj->rot.z = 0.0f;
            GwPlayer[GwCommon.boardWork[i]].player_obj->omObj1->rot.x = 90.0f;
            GwPlayer[GwCommon.boardWork[i]].player_obj->flags |= 1;
            GwPlayer[GwCommon.boardWork[i]].player_obj->height = 50.0f;
        } else {
            MBVecDirGet(&GwPlayer[GwCommon.boardWork[i]].player_obj->coords, &yoshisTropicalIslandEndingScene_YoshiPlayerPosTbl[3], &GwPlayer[GwCommon.boardWork[i]].player_obj->rot);
        }
    }
    for (i = 0; yoshisTropicalIslandEndingScene_YoshiGuestModelTbl[i] != -1; i++) {
        yoshisTropicalIslandEndingScene_ModelObj[i] = MBModelCreate(yoshisTropicalIslandEndingScene_YoshiGuestModelTbl[i], NULL);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, yoshisTropicalIslandEndingScene_YoshiGuestPosTbl[i].x, yoshisTropicalIslandEndingScene_YoshiGuestPosTbl[i].y, yoshisTropicalIslandEndingScene_YoshiGuestPosTbl[i].z);
        MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, &yoshisTropicalIslandEndingScene_YoshiPlayerPosTbl[3], &yoshisTropicalIslandEndingScene_ModelObj[i]->rot);
        Hu3DModelDynamicFree(*yoshisTropicalIslandEndingScene_ModelObj[i]->omObj1->model);
        if (yoshisTropicalIslandEndingScene_YoshiGuestModelTbl[i] == 13) {
            HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->xScale, 2.0f, 2.0f, 2.0f);
            MBModelDispOff(yoshisTropicalIslandEndingScene_ModelObj[i]);
        }
    }
    MBFlagCreate(*yoshisTropicalIslandEndingScene_ModelObj[4]->omObj1->model);
    yoshisTropicalIslandEndingScene_TaskObj[5] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_YoshiTeresaFloat);
    yoshisTropicalIslandEndingScene_TaskObj[5]->rot.y = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj[2] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_YoshiStarMain);
    yoshisTropicalIslandEndingScene_TaskObj[2]->trans.x = yoshisTropicalIslandEndingScene_YoshiGuestPosTbl[2].x;
    yoshisTropicalIslandEndingScene_TaskObj[2]->trans.y = yoshisTropicalIslandEndingScene_YoshiGuestPosTbl[2].y;
    yoshisTropicalIslandEndingScene_TaskObj[2]->trans.z = yoshisTropicalIslandEndingScene_YoshiGuestPosTbl[2].z;
    yoshisTropicalIslandEndingScene_TaskObj[2]->rot.x = 360.0f;
    yoshisTropicalIslandEndingScene_TaskObj[2]->work[0] = 2;
    yoshisTropicalIslandEndingScene_ModelObj[10] = MBModelCreate(0x5C, NULL);
    yoshisTropicalIslandEndingScene_ModelObj[10]->flags |= 1;
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[10]->coords, yoshisTropicalIslandEndingScene_YoshiPlayerPosTbl[3].x, yoshisTropicalIslandEndingScene_YoshiPlayerPosTbl[3].y, yoshisTropicalIslandEndingScene_YoshiPlayerPosTbl[3].z);
    yoshisTropicalIslandEndingScene_ModelObj[10]->rot.x = 1.0f;
    yoshisTropicalIslandEndingScene_ModelObj[10]->rot.z = 0.0f;
    HmfModelObjAttrSet(*yoshisTropicalIslandEndingScene_ModelObj[10]->omObj1->model, 0x20000, 0x20000);
    Hu3DModelRemakeStatic(*yoshisTropicalIslandEndingScene_ModelObj[10]->omObj1->model);
    yoshisTropicalIslandEndingScene_ModelNo10[0] = LoadFormFile(0xA00B1, 0x2AD) & 0xFFFF;
    HmfModelObjAttrSet(yoshisTropicalIslandEndingScene_ModelNo10[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(yoshisTropicalIslandEndingScene_ModelNo10[0]);
    Hu3DModelVtxBufferCopy(*yoshisTropicalIslandEndingScene_ModelObj[10]->omObj1->model);
    yoshisTropicalIslandEndingScene_TaskObj[10] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_YoshiFishMorph);
    yoshisTropicalIslandEndingScene_TaskObj[10]->trans.x = 0.0f;
    SetFadeInTypeAndTime(1, 16);
    HuPrcSleep(26);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_YoshiPlayerPosTbl[4], 60, yoshisTropicalIslandEndingScene_ModelObj[10]);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_YoshiPlayerPosTbl[4], 60, GwPlayer[GwCommon.boardWork[3]].player_obj);
    for (i = 0; i < 60; i++) {
        for (j = 0; j < 3; j++) {
            MBVecDirGet(&GwPlayer[GwCommon.boardWork[j]].player_obj->coords, &yoshisTropicalIslandEndingScene_ModelObj[10]->coords, &GwPlayer[GwCommon.boardWork[j]].player_obj->rot);
        }
        for (j = 0; yoshisTropicalIslandEndingScene_YoshiGuestModelTbl[j] != -1; j++) {
            if (yoshisTropicalIslandEndingScene_YoshiGuestModelTbl[j] != 0x40) {
                MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[j]->coords, &yoshisTropicalIslandEndingScene_ModelObj[10]->coords, &yoshisTropicalIslandEndingScene_ModelObj[j]->rot);
            }
        }
        HuPrcVSleep();
        if (i == 40) {
            MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[2]->coords, &Hu3DCameraCur->pos, &yoshisTropicalIslandEndingScene_ModelObj[2]->rot);
            MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_YoshiPlayerStartTbl[4], 60, yoshisTropicalIslandEndingScene_ModelObj[2]);
        }
    }
    MBModelKill(yoshisTropicalIslandEndingScene_ModelObj[10]);
    yoshisTropicalIslandEndingScene_ModelObj[10] = NULL;
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj[10]);
    yoshisTropicalIslandEndingScene_TaskObj[10] = NULL;
    Hu3DModelKill(yoshisTropicalIslandEndingScene_ModelNo10[0]);
    yoshisTropicalIslandEndingScene_ModelNo10[0] = -1;
    MBPlayerModelKill(GwCommon.boardWork[3]);
    for (i = 0; i < 3; i++) {
        MBTweenTurnCreate(GwCommon.boardWork[i], &yoshisTropicalIslandEndingScene_YoshiPlayerStartTbl[3], 30, NULL);
    }
    for (i = 0; yoshisTropicalIslandEndingScene_YoshiGuestModelTbl[i] != -1; i++) {
        if ((i != 2) & (i != 6)) {
            MBTweenTurnCreate(0, &yoshisTropicalIslandEndingScene_YoshiPlayerStartTbl[3], 30, yoshisTropicalIslandEndingScene_ModelObj[i]);
        }
    }
    HuPrcSleep(5);
    yoshisTropicalIslandEndingScene_Trail2 = MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj[2], 1);
    HuPrcSleep(35);
    HuPrcSleep(20);
    yoshisTropicalIslandEndingScene_ModelObj[6]->height = 800.0f;
    MBModelVelYZSet(yoshisTropicalIslandEndingScene_ModelObj[6], 10.0f, -2.0f);
    MBModelDispOn(yoshisTropicalIslandEndingScene_ModelObj[6]);
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[6]->coords, &Hu3DCameraCur->pos, &yoshisTropicalIslandEndingScene_ModelObj[6]->rot);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 1, 2);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_YoshiPlayerStartTbl[3], 40, GwPlayer[GwCommon.boardWork[0]].player_obj);
    for (j = 0; j < 40; j++) {
        HuPrcVSleep();
    }
    yoshisTropicalIslandEndingScene_TaskObj[6] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_YoshiHoverMain);
    yoshisTropicalIslandEndingScene_TaskObj[6]->work[0] = 3;
    yoshisTropicalIslandEndingScene_TaskObj[6]->work[1] = 20;
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 0, 2);
    HuPrcSleep(10);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 2, 0);
}
