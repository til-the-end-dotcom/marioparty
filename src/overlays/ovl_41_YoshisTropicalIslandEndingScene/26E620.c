// Ending of Mario's Rainbow Castle: the star draws the rainbow, the players climb it, and the last player falls down.

#include "common.h"
#include "26E620.h"

extern Object *yoshisTropicalIslandEndingScene_ModelObj[];

f32 HuCurveInterp(f32 *, f32 *, f32);
void yoshisTropicalIslandEndingScene_SlotKillAll(void);
void Hu3DModelColorSet(s16 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);
void yoshisTropicalIslandEndingScene_MarioStarScene(void);
void yoshisTropicalIslandEndingScene_MarioPathPosGet(s16, f32, f32, Vec3f *);
void MBPlayerModelCreate(s16 index, void *param_2);

const Vec3f yoshisTropicalIslandEndingScene_MarioPlayerPosTbl[] = {
    { 0.0f, 0.0f, 1810.0f },
    { -155.0f, 0.0f, 1730.0f },
    { 160.0f, 0.0f, 1715.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 2065.0f },
};

// Start and goal of the figures.
const MarioGuest yoshisTropicalIslandEndingScene_MarioGuestTbl[2][7] = {
    {
        { 0x40, NULL, { 200.0f, 750.0f, 1800.0f } },
        { 7, yoshisTropicalIslandEndingScene_MarioKinopioMotTbl, { 325.0f, 0.0f, 1620.0f } },
        { 8, yoshisTropicalIslandEndingScene_MarioNokoMotTbl, { -275.0f, 0.0f, 1600.0f } },
        { 18, NULL, { -1090.0f, 300.0f, 400.0f } },
        { 0x6D, NULL, { 300.0f, 300.0f, 150.0f } },
        { 19, NULL, { -1090.0f, 280.0f, 0.0f } },
        { -1, NULL, { 0.0f, 0.0f, 0.0f } },
    },
    {
        { 0x40, NULL, { 0.0f, 250.0f, 2065.0f } },
        { 7, yoshisTropicalIslandEndingScene_MarioKinopioMotTbl, { 325.0f, 0.0f, 1620.0f } },
        { 8, yoshisTropicalIslandEndingScene_MarioNokoMotTbl, { -275.0f, 0.0f, 1600.0f } },
        { 18, NULL, { -200.0f, 250.0f, 1020.0f } },
        { 0x6D, NULL, { 300.0f, 250.0f, 1020.0f } },
        { 19, NULL, { 1030.0f, 715.0f, 110.0f } },
        { -1, NULL, { 0.0f, 0.0f, 0.0f } },
    },
};

const Vec3f D_8010F4F4_YoshisTropicalIslandEndingScene[] = {
    { -50.0f, 200.0f, 125.0f },
    { -150.0f, 150.0f, 175.0f },
    { 50.0f, 100.0f, 225.0f },
    { -50.0f, 50.0f, 275.0f },
    { -50.0f, 1200.0f, -875.0f },
    { -150.0f, 1150.0f, -825.0f },
    { 50.0f, 1100.0f, -775.0f },
    { -50.0f, 250.0f, 75.0f },
};

const Vec3f yoshisTropicalIslandEndingScene_MarioLoserGoal1 = { 0.0f, 0.0f, 325.0f };
const Vec3f yoshisTropicalIslandEndingScene_MarioLoserGoal2 = { 0.0f, 0.0f, 600.0f };
const Vec3f yoshisTropicalIslandEndingScene_MarioStarStart = { 0.0f, 250.0f, -250.0f };
const Vec3f yoshisTropicalIslandEndingScene_MarioStarGoal = { 0.0f, 290.0f, 1950.0f };
const Vec3f yoshisTropicalIslandEndingScene_MarioStarScale = { 0.02f, 0.02f, 0.02f };

// Lets the rainbow grow in an arc.
void yoshisTropicalIslandEndingScene_MarioRainbowGrow(omObjData *obj) {
    f32 rate = obj->rot.x;
    HmfData *model;
    HmfVtx *src;
    HmfVtx *dst;
    f32 angle;
    f32 sine;
    f32 cosine;
    s32 i;

    if (rate > 1.0f) {
        rate = 1.0f;
    }
    model = HmfModelData[obj->work[1]].hmf;
    src = model->vtx;
    dst = model->vtxBuf[Hu3DBufNo];
    for (i = 0; i < model->vtxNum; i++, src++, dst++) {
        angle = 180.0f - (180.0f - atan2df(src->y, src->x)) * (1.0f - rate);
        sine = sindf(angle);
        cosine = cosdf(angle);
        dst->x = -src->x * cosine - src->y * sine;
        dst->y = src->x * sine - src->y * cosine;
        dst->z = src->z;
    }
    rate += 0.02f;
    if (obj->rot.x > 1.0f) {
        obj->work[0] = 0;
    }
    obj->rot.x = rate;
}

// Unused in the game: makes a rainbow a bit lower.
void yoshisTropicalIslandEndingScene_MarioRainbowFlat(omObjData *obj) {
    f32 time = obj->rot.x;
    HmfData *model;
    HmfVtx *src;
    HmfVtx *dst;
    f32 scale;
    s32 i;

    if (time > 1.0f) {
        time = 1.0f;
    }
    model = HmfModelData[obj->work[1]].hmf;
    src = model->vtx;
    dst = model->vtxBuf[Hu3DBufNo];
    scale = 0.9f;
    for (i = 0; i < model->vtxNum; i++) {
        dst->x = src->x;
        dst->y = src->y * scale;
        dst->z = src->z;
        src++;
        dst++;
    }
    time += 0.02f;
    if (obj->rot.x > 1.0f) {
        obj->work[0] = 0;
    }
    obj->rot.x = time;
}

void yoshisTropicalIslandEndingScene_MarioFloatMain(omObjData *obj) {
    f32 time = obj->trans.x;
    f32 y = sindf(time * 360.0f);

    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[obj->work[0]]->coords, obj->scale.x, y * 4.0f * 5.0f + obj->scale.y, obj->scale.z);
    time += 0.01f;
    if (time > 1.0f) {
        time -= 1.0f;
    }
    obj->trans.x = time;
}

// Plays the ending of Mario's Rainbow Castle.
void yoshisTropicalIslandEndingScene_MarioEnding(void) {
    Vec3f dir;
    Vec3f pos;
    Vec2f screen;
    Vec3f pos2;
    Vec3f dir2;
    Vec3f next;
    Vec3f dir3;
    Vec3f next2;
    Vec3f goal;
    Vec3f goal2;
    Vec3f from;
    Vec3f to;
    Vec3f delta;
    Vec3f base;
    Vec3f from2;
    Vec3f to2;
    Vec3f delta2;
    Vec3f offset;
    Vec3f from3;
    Vec3f to3;
    Vec3f delta3;
    Vec3f start;
    Vec3f end;
    Vec3f size;
    Vec3f from4;
    Vec3f to4;
    Vec3f delta4;
    f32 rate;
    f32 time;
    f32 begin;
    f32 progress;
    f32 finish;
    f32 value;
    s32 i;
    s32 j;

    HuPrcSleep(3);
    yoshisTropicalIslandEndingScene_MarioStarScene();
    HuPrcSleep(3);
    LoadBackgroundIndex(0x2F);
    yoshisTropicalIslandEndingScene_ModelNo[0] = LoadFormFile(0xA00D8, 0x2AD) & 0xFFFF;
    yoshisTropicalIslandEndingScene_ModelNo[1] = LoadFormFile(0xA00D9, 0x2AD) & 0xFFFF;
    yoshisTropicalIslandEndingScene_ModelNo[2] = LoadFormFile(0xA00DA, 0x2AD) & 0xFFFF;
    yoshisTropicalIslandEndingScene_ModelNo[3] = LoadFormFile(0xA00DB, 0x2AD) & 0xFFFF;
    for (i = 0; i < 4; i++) {
        MBPlayerModelCreate(i, (void *) yoshisTropicalIslandEndingScene_MarioCharMotTbl[GwPlayer[i].character]);
        GwPlayer[i].flags |= 2;
    }
    yoshisTropicalIslandEndingScene_ModelObj[0] = MBModelCreate(0x13, NULL);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, 650.0f, 660.0f, -300.0f);
    yoshisTropicalIslandEndingScene_ModelObj[0]->flags |= 1;
    for (i = 0; i < 4; i++) {
        yoshisTropicalIslandEndingScene_MarioPathPosGet(yoshisTropicalIslandEndingScene_ModelNo[i], 250.0f, 1.01f, &pos);
        pos.x -= 50.0f;
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[i]].player_obj->coords, pos.x, pos.y, pos.z);
        HuVecCopyXYZ(&dir, -Hu3DCameraCur->pos.x, -Hu3DCameraCur->pos.y, -Hu3DCameraCur->pos.z);
        MBVecDirGet(&GwPlayer[GwCommon.boardWork[i]].player_obj->coords, &dir, &GwPlayer[GwCommon.boardWork[i]].player_obj->rot);
    }
    yoshisTropicalIslandEndingScene_ModelNo[4] = LoadFormFile(0xA015B, 0x6B9) & 0xFFFF;
    Hu3DModelPosSet(yoshisTropicalIslandEndingScene_ModelNo[4], yoshisTropicalIslandEndingScene_MarioRainbowPos[0].x, yoshisTropicalIslandEndingScene_MarioRainbowPos[0].y, yoshisTropicalIslandEndingScene_MarioRainbowPos[0].z);
    Hu3DModelRotSet(yoshisTropicalIslandEndingScene_ModelNo[4], yoshisTropicalIslandEndingScene_MarioRainbowPos[1].x, yoshisTropicalIslandEndingScene_MarioRainbowPos[1].y, yoshisTropicalIslandEndingScene_MarioRainbowPos[1].z);
    Hu3DModelScaleSet(yoshisTropicalIslandEndingScene_ModelNo[4], 1.0f, 1.0f, 1.0f);
    screen.x = 0.0f;
    screen.y = 50.0f;
    MBCameraPos2DSet(&screen);
    SetFadeInTypeAndTime(0, 36);
    HuPrcSleep(11);
    for (i = 0; i < 3; i++) {
        MBModelDispOn(GwPlayer[GwCommon.boardWork[i]].player_obj);
        MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[i]].player_obj, 2, 2);
    }
    time = 130.0f / (HmfModelData[yoshisTropicalIslandEndingScene_ModelNo[0]].hmf->srcVtxNum - 2);
    finish = 130.0f - time * 2.0f;
    begin = (s32) (65.0f - time);
    for (i = time; i < finish; i++) {
        HuPrcSleep(0);
        time = i;
        yoshisTropicalIslandEndingScene_MarioPathPosGet(yoshisTropicalIslandEndingScene_ModelNo[0], 130.0f, time + 0.05f, &next);
        yoshisTropicalIslandEndingScene_MarioPathPosGet(yoshisTropicalIslandEndingScene_ModelNo[0], 130.0f, time, &pos2);
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[0]].player_obj->coords, pos2.x, pos2.y, pos2.z);
        HuVecSubtract(&dir2, &next, &pos2);
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[0]].player_obj->rot, dir2.x, dir2.y, dir2.z);
        yoshisTropicalIslandEndingScene_MarioPathPosGet(yoshisTropicalIslandEndingScene_ModelNo[1], 130.0f, time + 0.05f, &next);
        yoshisTropicalIslandEndingScene_MarioPathPosGet(yoshisTropicalIslandEndingScene_ModelNo[1], 130.0f, time, &pos2);
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[1]].player_obj->coords, pos2.x, pos2.y, pos2.z);
        HuVecSubtract(&dir2, &next, &pos2);
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[1]].player_obj->rot, dir2.x, dir2.y, dir2.z);
        yoshisTropicalIslandEndingScene_MarioPathPosGet(yoshisTropicalIslandEndingScene_ModelNo[2], 130.0f, time + 0.05f, &next);
        yoshisTropicalIslandEndingScene_MarioPathPosGet(yoshisTropicalIslandEndingScene_ModelNo[2], 130.0f, time, &pos2);
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[2]].player_obj->coords, pos2.x, pos2.y, pos2.z);
        HuVecSubtract(&dir2, &next, &pos2);
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[2]].player_obj->rot, dir2.x, dir2.y, dir2.z);
        if (i == (s32) begin) {
            MBModelDispOn(GwPlayer[GwCommon.boardWork[3]].player_obj);
            MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[3]].player_obj, 2, 2);
        } else if (i > (s32) begin) {
            time = i - begin;
            yoshisTropicalIslandEndingScene_MarioPathPosGet(yoshisTropicalIslandEndingScene_ModelNo[3], 130.0f, time + 0.05f, &next);
            yoshisTropicalIslandEndingScene_MarioPathPosGet(yoshisTropicalIslandEndingScene_ModelNo[3], 130.0f, time, &pos2);
            HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[3]].player_obj->coords, pos2.x, pos2.y, pos2.z);
            HuVecSubtract(&dir2, &next, &pos2);
            HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[3]].player_obj->rot, dir2.x, dir2.y, dir2.z);
        }
    }
    for (; i < finish + begin; i++) {
        HuPrcSleep(0);
        time = i - begin;
        yoshisTropicalIslandEndingScene_MarioPathPosGet(yoshisTropicalIslandEndingScene_ModelNo[3], 130.0f, time + 0.05f, &next2);
        yoshisTropicalIslandEndingScene_MarioPathPosGet(yoshisTropicalIslandEndingScene_ModelNo[3], 130.0f, time, &pos2);
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[3]].player_obj->coords, pos2.x, pos2.y, pos2.z);
        HuVecSubtract(&dir3, &next2, &pos2);
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[3]].player_obj->rot, dir3.x, dir3.y, dir3.z);
    }
    HuPrcSleep(4);
    MBModelDispOff(GwPlayer[GwCommon.boardWork[0]].player_obj);
    MBModelDispOff(GwPlayer[GwCommon.boardWork[1]].player_obj);
    MBModelDispOff(GwPlayer[GwCommon.boardWork[2]].player_obj);
    HuVecCopy3F(&goal, &GwPlayer[GwCommon.boardWork[3]].player_obj->coords);
    goal.y += 25.0f;
    goal.z -= 25.0f;
    MBTweenMoveCreate(GwCommon.boardWork[3], &goal, 8, NULL);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[3]].player_obj, 5, 0);
    HuPrcSleep(10);
    HuVecCopy3F(&goal, &yoshisTropicalIslandEndingScene_MarioLoserGoal1);
    MBTweenMoveCreate(GwCommon.boardWork[3], &goal, 18, NULL);
    HuPrcSleep(18);
    HuVecCopy3F(&goal, &yoshisTropicalIslandEndingScene_MarioLoserGoal2);
    MBTweenMoveCreate(GwCommon.boardWork[3], &goal, 35, NULL);
    HuPrcSleep(35);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[3]].player_obj, 2, 2);
    HuPrcSleep(30);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[3]].player_obj, 5, 0);
    GwPlayer[GwCommon.boardWork[3]].player_obj->flags |= 1;
    HuVecCopyXYZ(&goal2, goal.x, goal.y, goal.z + 600.0f);
    MBTweenMoveCreate(GwCommon.boardWork[3], &goal2, 20, NULL);
    yoshisTropicalIslandEndingScene_ModelObj[0]->flags |= 1;
    HuVecCopyXYZ(&from, 650.0f, 660.0f, -300.0f);
    HuVecCopyXYZ(&to, 0.0f, 0.0f, 900.0f);
    HuVecCopyXYZ(&delta, to.x - from.x, to.y - from.y, to.z - from.z);
    for (j = 0; j < 61; j++) {
        f32 rate;
        f32 height;

        HuPrcSleep(0);
        rate = j * 0.016666668f;
        rate = rate * rate;
        height = sindf(rate * 180.0f) * -120.0f;
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, rate * delta.x + from.x + height * 5.0f, rate * delta.y + from.y, rate * delta.z + from.z);
        MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &Hu3DCameraCur->pos, &yoshisTropicalIslandEndingScene_ModelObj[0]->rot);
    }
    HuPrcSleep(8);
    InitFadeOut(0, 50);
    HuPrcSleep(50);
    Hu3DModelKill(yoshisTropicalIslandEndingScene_ModelNo[4]);
    yoshisTropicalIslandEndingScene_ModelNo[4] = -1;
    MBBackKill();
    yoshisTropicalIslandEndingScene_SlotKillAll();
    HuPrcSleep(3);
    LoadBackgroundIndex(0x34);
    for (i = 0; i < 4; i++) {
        MBPlayerModelCreate(i, (void *) yoshisTropicalIslandEndingScene_MarioCharMotTbl[GwPlayer[i].character]);
        GwPlayer[i].flags |= 2;
    }
    HuVecCopyXYZ(&base, yoshisTropicalIslandEndingScene_MarioGuestTbl[0][5].pos.x + 50.0f, yoshisTropicalIslandEndingScene_MarioGuestTbl[0][5].pos.y - 150.0f, yoshisTropicalIslandEndingScene_MarioGuestTbl[0][5].pos.z + 75.0f);
    HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[3]].player_obj->coords, base.x, base.y, base.z);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[3]].player_obj, 4, 2);
    MBVecDirGet(&GwPlayer[GwCommon.boardWork[3]].player_obj->coords, &Hu3DCameraCur->pos, &GwPlayer[GwCommon.boardWork[3]].player_obj->rot);
    GwPlayer[GwCommon.boardWork[3]].player_obj->flags |= 1;
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[3]].player_obj, 4, 2);
    for (i = 0; i < 3; i++) {
        HuCharFaceMotionLoad(*GwPlayer[GwCommon.boardWork[i]].player_obj->omObj1->model, GwPlayer[GwCommon.boardWork[i]].character, 0);
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[i]].player_obj->coords, yoshisTropicalIslandEndingScene_MarioPlayerPosTbl[i].x, yoshisTropicalIslandEndingScene_MarioPlayerPosTbl[i].y, yoshisTropicalIslandEndingScene_MarioPlayerPosTbl[i].z);
        MBVecDirGet(&GwPlayer[GwCommon.boardWork[i]].player_obj->coords, &GwPlayer[GwCommon.boardWork[3]].player_obj->coords, &GwPlayer[GwCommon.boardWork[i]].player_obj->rot);
    }
    for (i = 0; yoshisTropicalIslandEndingScene_MarioGuestTbl[0][i].model != -1; i++) {
        yoshisTropicalIslandEndingScene_ModelObj[i] = MBModelCreate(yoshisTropicalIslandEndingScene_MarioGuestTbl[0][i].model, yoshisTropicalIslandEndingScene_MarioGuestTbl[0][i].motions);
        HuVecCopy3F(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, &yoshisTropicalIslandEndingScene_MarioGuestTbl[0][i].pos);
    }
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[2]->coords, &GwPlayer[GwCommon.boardWork[3]].player_obj->coords, &yoshisTropicalIslandEndingScene_ModelObj[2]->rot);
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[1]->coords, &GwPlayer[GwCommon.boardWork[3]].player_obj->coords, &yoshisTropicalIslandEndingScene_ModelObj[1]->rot);
    MBFlagCreate(*yoshisTropicalIslandEndingScene_ModelObj[2]->omObj1->model);
    MBModelDispOff(yoshisTropicalIslandEndingScene_ModelObj[0]);
    MBModelDispOff(yoshisTropicalIslandEndingScene_ModelObj[4]);
    MBModelDispOff(yoshisTropicalIslandEndingScene_ModelObj[3]);
    SetFadeInTypeAndTime(0, 16);
    HuPrcSleep(16);
    HuVecCopyXYZ(&offset, 50.0f, -150.0f, 75.0f);
    HuVecCopy3F(&from2, &yoshisTropicalIslandEndingScene_MarioGuestTbl[0][5].pos);
    HuVecCopy3F(&to2, &yoshisTropicalIslandEndingScene_MarioGuestTbl[1][5].pos);
    HuVecCopyXYZ(&delta2, to2.x - from2.x, to2.y - from2.y, to2.z - from2.z);
    for (i = 0; i < 80; i++) {
        f32 rate;
        f32 height;

        rate = i * 0.0125f;
        height = sindf(rate * 360.0f) * 200.0f;
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[5]->coords, rate * delta2.x + from2.x, rate * delta2.y + from2.y + height, rate * delta2.z + from2.z);
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[3]].player_obj->coords, rate * delta2.x + from2.x + offset.x, rate * delta2.y + from2.y + offset.y + height, rate * delta2.z + from2.z + offset.z);
        for (j = 0; j < 3; j++) {
            MBVecDirGet(&GwPlayer[GwCommon.boardWork[j]].player_obj->coords, &GwPlayer[GwCommon.boardWork[3]].player_obj->coords, &GwPlayer[GwCommon.boardWork[j]].player_obj->rot);
        }
        MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[1]->coords, &GwPlayer[GwCommon.boardWork[3]].player_obj->coords, &yoshisTropicalIslandEndingScene_ModelObj[1]->rot);
        MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[2]->coords, &GwPlayer[GwCommon.boardWork[3]].player_obj->coords, &yoshisTropicalIslandEndingScene_ModelObj[2]->rot);
        HuPrcSleep(0);
    }
    start = yoshisTropicalIslandEndingScene_MarioStarStart;
    end = yoshisTropicalIslandEndingScene_MarioStarGoal;
    size = yoshisTropicalIslandEndingScene_MarioStarScale;
    MBModelDispOn(yoshisTropicalIslandEndingScene_ModelObj[0]);
    HuVecCopy3F(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &start);
    HuVecCopy3F(&yoshisTropicalIslandEndingScene_ModelObj[0]->xScale, &size);
    MBVecDirGet(&start, &Hu3DCameraCur->pos, &yoshisTropicalIslandEndingScene_ModelObj[0]->rot);
    for (i = 0; i < 3; i++) {
        MBTweenTurnCreate(GwCommon.boardWork[i], &start, 8, NULL);
    }
    MBTweenTurnCreate(0, &start, 8, yoshisTropicalIslandEndingScene_ModelObj[1]);
    MBTweenTurnCreate(0, &start, 8, yoshisTropicalIslandEndingScene_ModelObj[2]);
    yoshisTropicalIslandEndingScene_Trail[0] = MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj[0], 1);
    HuVecCopy3F(&from3, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords);
    HuVecCopy3F(&to3, &end);
    HuVecCopyXYZ(&delta3, to3.x - from3.x, to3.y - from3.y, to3.z - from3.z);
    time = 0.0f;
    while (1) {
        HuPrcSleep(0);
        rate = time;
        if (time > 1.0f) {
            rate = 1.0f;
        }
        value = kmc_sqrtf(rate);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, value * delta3.x + from3.x, value * delta3.y + from3.y, value * delta3.z + from3.z);
        value = rate * 0.98f + 0.02f;
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->xScale, value, value, value);
        for (i = 1; i < 3; i++) {
            MBVecDirGet(&GwPlayer[GwCommon.boardWork[i]].player_obj->coords, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &GwPlayer[GwCommon.boardWork[i]].player_obj->rot);
        }
        MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[1]->coords, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &yoshisTropicalIslandEndingScene_ModelObj[1]->rot);
        MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[2]->coords, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &yoshisTropicalIslandEndingScene_ModelObj[2]->rot);
        if (time > 1.0f) {
            break;
        }
        time = rate + 0.033333335f;
    }
    MBTweenTurnCreate(GwCommon.boardWork[0], &yoshisTropicalIslandEndingScene_ModelObj[0]->coords, 14, NULL);
    yoshisTropicalIslandEndingScene_TaskObj[11] = omAddObj(0x800, 0, 0, -1, yoshisTropicalIslandEndingScene_MarioFloatMain);
    yoshisTropicalIslandEndingScene_TaskObj[11]->work[0] = 0;
    yoshisTropicalIslandEndingScene_TaskObj[11]->trans.x = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj[11]->scale.x = yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x;
    yoshisTropicalIslandEndingScene_TaskObj[11]->scale.y = yoshisTropicalIslandEndingScene_ModelObj[0]->coords.y;
    yoshisTropicalIslandEndingScene_TaskObj[11]->scale.z = yoshisTropicalIslandEndingScene_ModelObj[0]->coords.z;
    HuPrcSleep(10);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, -1, 2);
    HuPrcSleep(30);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 1, 2);
    MBTweenMoveCreate(GwCommon.boardWork[0], &yoshisTropicalIslandEndingScene_MarioPlayerPosTbl[4], 40, NULL);
    MBModelDispOn(yoshisTropicalIslandEndingScene_ModelObj[3]);
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[3]->coords, &GwPlayer[GwCommon.boardWork[0]].player_obj->coords, &yoshisTropicalIslandEndingScene_ModelObj[3]->rot);
    MBModelDispOn(yoshisTropicalIslandEndingScene_ModelObj[4]);
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[4]->coords, &GwPlayer[GwCommon.boardWork[0]].player_obj->coords, &yoshisTropicalIslandEndingScene_ModelObj[4]->rot);
    yoshisTropicalIslandEndingScene_ModelObj[4]->flags |= 1;
    Hu3DModelColorChangeInit(*yoshisTropicalIslandEndingScene_ModelObj[4]->omObj1->model);
    MBTweenTurnCreate(0, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords, 10, yoshisTropicalIslandEndingScene_ModelObj[1]);
    MBTweenTurnCreate(0, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords, 10, yoshisTropicalIslandEndingScene_ModelObj[2]);
    MBTweenTurnCreate(0, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords, 10, yoshisTropicalIslandEndingScene_ModelObj[4]);
    MBTweenTurnCreate(0, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords, 10, yoshisTropicalIslandEndingScene_ModelObj[3]);
    progress = 0.0f;
    for (j = 0; j < 41; j++) {
        f32 height;

        HuPrcSleep(0);
        begin = progress;
        if (progress > 1.0f) {
            begin = 1.0f;
        }
        time = kmc_sqrtf(begin);
        height = sindf(begin * 180.0f) * 25.0f;
        HuVecCopy3F(&from4, &yoshisTropicalIslandEndingScene_MarioGuestTbl[0][3].pos);
        HuVecCopy3F(&to4, &yoshisTropicalIslandEndingScene_MarioGuestTbl[1][3].pos);
        HuVecCopyXYZ(&delta4, to4.x - from4.x, to4.y - from4.y, to4.z - from4.z);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[3]->coords, time * delta4.x + from4.x, height + time * delta4.y + from4.y, time * delta4.z + from4.z);
        time = (1.0f - begin) * 255.0f;
        Hu3DModelTPLvlSet(*yoshisTropicalIslandEndingScene_ModelObj[4]->omObj1->model, time);
        MBVecDirGet(&GwPlayer[GwCommon.boardWork[1]].player_obj->coords, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &GwPlayer[GwCommon.boardWork[1]].player_obj->rot);
        MBVecDirGet(&GwPlayer[GwCommon.boardWork[2]].player_obj->coords, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &GwPlayer[GwCommon.boardWork[2]].player_obj->rot);
        MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[1]->coords, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &yoshisTropicalIslandEndingScene_ModelObj[1]->rot);
        MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[2]->coords, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &yoshisTropicalIslandEndingScene_ModelObj[2]->rot);
        progress = j * 0.025f;
    }
    yoshisTropicalIslandEndingScene_TaskObj[10] = omAddObj(0x800, 0, 0, -1, yoshisTropicalIslandEndingScene_MarioFloatMain);
    yoshisTropicalIslandEndingScene_TaskObj[10]->work[0] = 4;
    yoshisTropicalIslandEndingScene_TaskObj[10]->trans.x = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj[10]->scale.x = yoshisTropicalIslandEndingScene_ModelObj[4]->coords.x;
    yoshisTropicalIslandEndingScene_TaskObj[10]->scale.y = yoshisTropicalIslandEndingScene_ModelObj[4]->coords.y;
    yoshisTropicalIslandEndingScene_TaskObj[10]->scale.z = yoshisTropicalIslandEndingScene_ModelObj[4]->coords.z;
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 10, yoshisTropicalIslandEndingScene_ModelObj[1]);
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 10, yoshisTropicalIslandEndingScene_ModelObj[2]);
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 10, yoshisTropicalIslandEndingScene_ModelObj[4]);
    MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 10, yoshisTropicalIslandEndingScene_ModelObj[3]);
    MBTweenTurnCreate(GwCommon.boardWork[1], &Hu3DCameraCur->pos, 10, NULL);
    MBTweenTurnCreate(GwCommon.boardWork[2], &Hu3DCameraCur->pos, 10, NULL);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, -1, 0);
    HuPrcSleep(30);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 3, 0);
}

void yoshisTropicalIslandEndingScene_MarioStarSwing(omObjData *obj) {
    obj->rot.x += 5.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.x = sinf(obj->rot.x * 0.017453292519943295) * 0.2f;
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.z = 1.0f;
}

// Moves the small stars around the star.
void yoshisTropicalIslandEndingScene_MarioStarRing(omObjData *obj) {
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

// The star jumps in an arc.
void yoshisTropicalIslandEndingScene_MarioStarJump(omObjData *obj) {
    Vec3f start;
    Vec3f end;
    Vec3f pos;
    Vec3f delta;
    f32 rate = obj->rot.x;
    f32 scale;
    f32 height;

    if (rate > 1.0f) {
        rate = 1.0f;
    }
    HuVecCopyXYZ(&start, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z);
    HuVecCopyXYZ(&end, yoshisTropicalIslandEndingScene_MarioStarPosTbl[0].x, yoshisTropicalIslandEndingScene_MarioStarPosTbl[0].y, yoshisTropicalIslandEndingScene_MarioStarPosTbl[0].z);
    HuVecCopyXYZ(&delta, end.x - start.x, end.y - start.y, end.z - start.z);
    height = sindf((rate - 1.0f) * 180.0f) * 750.0f * (rate - 1.0f);
    HuVecCopyXYZ(&pos, rate * delta.x + start.x, height + rate * delta.y + start.y, rate * delta.z + start.z);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, pos.x, pos.y, pos.z);
    scale = ((1.0f - rate) * 0.7f + 0.3f) * 6.0f;
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->xScale, scale, scale, scale);
    if (obj->rot.x > 1.0f) {
        obj->work[0] = 0;
    }
    rate += 0.03f;
    obj->rot.x = rate;
}

void yoshisTropicalIslandEndingScene_MarioCameraMain(void) {
    Vec3f *camera = yoshisTropicalIslandEndingScene_MarioCamera;

    Hu3DCamSetPerspective(1, yoshisTropicalIslandEndingScene_MarioCameraAngle, yoshisTropicalIslandEndingScene_MarioCameraNear, yoshisTropicalIslandEndingScene_MarioCameraFar);
    Hu3DCamSetPositionOrientation(1, &camera[0], &camera[1], &camera[2]);
    Hu3DCamUpdateMtx(1);
}

// Sets the start values of the camera.
void yoshisTropicalIslandEndingScene_MarioCameraInit(omObjData *obj) {
    Vec3f *camera = yoshisTropicalIslandEndingScene_MarioCamera;
    f32 dist;

    obj->func_ptr = yoshisTropicalIslandEndingScene_MarioCameraMain;
    HuVecCopyXYZ(&camera[0], 0.0f, 8350.0f, 6410.0f);
    HuVecCopyXYZ(&camera[1], 0.0f, 0.0f, -90.0f);
    HuVecCopyXYZ(&camera[2], 0.0f, 1.0f, 0.0f);
    yoshisTropicalIslandEndingScene_MarioCameraNear = 80.0f;
    yoshisTropicalIslandEndingScene_MarioCameraFar = 8000.0f;
    yoshisTropicalIslandEndingScene_MarioCameraAngle = 16.0f;
    dist = HuVecDistance(&camera[0], &camera[1]);
    if (dist < 5000.0f) {
        yoshisTropicalIslandEndingScene_MarioCameraNear = 80.0f;
        yoshisTropicalIslandEndingScene_MarioCameraFar = 8000.0f;
    } else if (dist < 15000.0f) {
        camera[3].x = 1000.0f;
        camera[3].y = 20000.0f;
    } else {
        camera[3].x = 3000.0f;
        camera[3].y = 28000.0f;
    }
}

// First scene of Mario's Rainbow Castle: the star.
void yoshisTropicalIslandEndingScene_MarioStarScene(void) {
    Vec3f from;
    Vec3f to;
    Vec3f pos;
    Vec3f delta;
    Vec3f offset;
    f32 rate;
    f32 time;
    f32 angle;
    f32 scale;
    f32 c;
    omObjData *obj;
    s32 musicF = 0;
    s32 count;
    s32 i;

    LoadBackgroundIndex(0x36);
    InitCameras(2);
    count = yoshisTropicalIslandEndingScene_StarNumTbl[GwSystem.unk_00];
    rate = yoshisTropicalIslandEndingScene_StarRadiusTbl[yoshisTropicalIslandEndingScene_BoardNo];
    for (i = 0; i < count; i++) {
        f32 angle;

        yoshisTropicalIslandEndingScene_ModelObj[i] = MBModelCreate(0x25, NULL);
        angle = 360 / count * i * 0.017453292519943295;
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, sinf(angle) * rate + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y, cosf(angle) * rate + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo], yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo], yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo]);
        yoshisTropicalIslandEndingScene_Trail[i] = MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj[i], 1);
    }
    obj = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_MarioStarRing);
    obj->rot.y = 0.0f;
    obj->trans.x = rate;
    obj->trans.y = count;
    obj->scale.x = yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo];
    yoshisTropicalIslandEndingScene_TaskObj[15] = omAddObj(0x600, 0, 0, -1, yoshisTropicalIslandEndingScene_MarioCameraInit);
    WipeColorSet(255, 255, 255);
    SetFadeInTypeAndTime(2, 24);
    PlaySound(0x48);
    HuPrcSleep(54);
    for (; rate >= 350.0f; rate -= 10.0f) {
        obj->trans.x = rate;
        if (rate - 10.0f < 350.0f) {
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
    yoshisTropicalIslandEndingScene_ModelObj[0] = MBModelCreate(0x25, NULL);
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
    for (i = 0; i < 2; i++) {
        yoshisTropicalIslandEndingScene_ModelNo2[i] = LoadFormFile(0xA015C, 0xD9) & 0xFFFF;
        Hu3DModelScaleSet(yoshisTropicalIslandEndingScene_ModelNo2[i], 0.0001f, 0.0001f, 0.0001f);
        Hu3DModelRotSet(yoshisTropicalIslandEndingScene_ModelNo2[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelPosSet(yoshisTropicalIslandEndingScene_ModelNo2[i], 0.0f, 0.0f, (i * 40.0f + -120.0f) * 5.0f);
        Hu3DModelAttrChange(yoshisTropicalIslandEndingScene_ModelNo2[i], 4, 4);
        Hu3DModelVtxBufferCopy(yoshisTropicalIslandEndingScene_ModelNo2[i]);
        Hu3DModelCameraSet(yoshisTropicalIslandEndingScene_ModelNo2[i], 1);
    }
    yoshisTropicalIslandEndingScene_ModelNo2[2] = LoadFormFile(0xA015B, 0x2BD) & 0xFFFF;
    Hu3DModelScaleSet(yoshisTropicalIslandEndingScene_ModelNo2[2], 0.0001f, 0.0001f, 0.0001f);
    Hu3DModelPosSet(yoshisTropicalIslandEndingScene_ModelNo2[2], yoshisTropicalIslandEndingScene_MarioStarPosTbl[3].x, yoshisTropicalIslandEndingScene_MarioStarPosTbl[3].y, yoshisTropicalIslandEndingScene_MarioStarPosTbl[3].z);
    Hu3DModelRotSet(yoshisTropicalIslandEndingScene_ModelNo2[2], -45.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(yoshisTropicalIslandEndingScene_ModelNo2[2], 1);
    omDelObj(obj);
    obj = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_MarioStarSwing);
    obj->rot.x = 0.0f;
    HuPrcSleep(5);
    SetFadeInTypeAndTime(0, 16);
    HuPrcSleep(16);
    for (i = 248; i >= 0; i -= 4) {
        Hu3DModelColorSet(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, i, i, i, 255);
        HuPrcVSleep();
    }
    PlaySound(0x6C);
    yoshisTropicalIslandEndingScene_TaskObj[1] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_MarioStarJump);
    yoshisTropicalIslandEndingScene_TaskObj[1]->work[0] = 1;
    yoshisTropicalIslandEndingScene_TaskObj[1]->rot.x = 0.0f;
    while (yoshisTropicalIslandEndingScene_TaskObj[1]->work[0] != 0) {
        HuPrcSleep(0);
    }
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj[1]);
    yoshisTropicalIslandEndingScene_TaskObj[1] = NULL;
    yoshisTropicalIslandEndingScene_TaskObj[2] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_MarioRainbowGrow);
    yoshisTropicalIslandEndingScene_TaskObj[2]->rot.x = 0.02f;
    yoshisTropicalIslandEndingScene_TaskObj[2]->work[0] = 1;
    yoshisTropicalIslandEndingScene_TaskObj[2]->work[1] = yoshisTropicalIslandEndingScene_ModelNo2[0];
    HuVecCopyXYZ(&from, (yoshisTropicalIslandEndingScene_MarioStarPosTbl[0].x + yoshisTropicalIslandEndingScene_MarioStarPosTbl[1].x) * 0.5f, (yoshisTropicalIslandEndingScene_MarioStarPosTbl[0].y + yoshisTropicalIslandEndingScene_MarioStarPosTbl[1].y) * 0.5f, (yoshisTropicalIslandEndingScene_MarioStarPosTbl[0].z + yoshisTropicalIslandEndingScene_MarioStarPosTbl[1].z) * 0.5f);
    Hu3DModelPosSet(yoshisTropicalIslandEndingScene_ModelNo2[0], from.x, from.y, from.z);
    HuVecCopyXYZ(&delta, yoshisTropicalIslandEndingScene_MarioStarPosTbl[1].x - from.x, yoshisTropicalIslandEndingScene_MarioStarPosTbl[1].y - from.y, yoshisTropicalIslandEndingScene_MarioStarPosTbl[1].z - from.z);
    scale = HuVecGetLength3F(&delta) * 0.00045454546f;
    Hu3DModelScaleSet(yoshisTropicalIslandEndingScene_ModelNo2[0], scale, scale, scale);
    Hu3DModelRotSet(yoshisTropicalIslandEndingScene_ModelNo2[0], 0.0f, 0.0f, 0.0f);
    HuPrcSleep(0);
    PlaySound(0x6F);
    Hu3DModelAttrChange(yoshisTropicalIslandEndingScene_ModelNo2[0], 4, 0);
    time = 0.04f;
    while (1) {
        rate = time;
        if (time > 1.0f) {
            rate = 1.0f;
        }
        HuVecCopyXYZ(&from, yoshisTropicalIslandEndingScene_MarioStarPosTbl[0].x, yoshisTropicalIslandEndingScene_MarioStarPosTbl[0].y, yoshisTropicalIslandEndingScene_MarioStarPosTbl[0].z);
        HuVecCopyXYZ(&to, yoshisTropicalIslandEndingScene_MarioStarPosTbl[1].x, yoshisTropicalIslandEndingScene_MarioStarPosTbl[1].y, yoshisTropicalIslandEndingScene_MarioStarPosTbl[1].z);
        HuVecCopyXYZ(&delta, (to.x - from.x) * 0.5f, (to.y - from.y) * 0.5f, (to.z - from.z) * 0.5f);
        angle = rate * 180.0f;
        scale = sindf(angle);
        c = cosdf(angle);
        HuVecCopyXYZ(&offset, -delta.x * c - scale * delta.y, scale * delta.x - c * delta.y, delta.z);
        HuVecCopyXYZ(&pos, from.x + delta.x + offset.x, from.y + delta.y + offset.y, from.z + delta.z + offset.z);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, pos.x, pos.y, pos.z);
        if (time >= 1.0f) {
            break;
        }
        time = rate + 0.02;
        HuPrcSleep(0);
    }
    yoshisTropicalIslandEndingScene_TaskObj[3] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_MarioRainbowGrow);
    yoshisTropicalIslandEndingScene_TaskObj[3]->rot.x = 0.02f;
    yoshisTropicalIslandEndingScene_TaskObj[3]->work[0] = 1;
    yoshisTropicalIslandEndingScene_TaskObj[3]->work[1] = yoshisTropicalIslandEndingScene_ModelNo2[1];
    HuVecCopyXYZ(&from, (yoshisTropicalIslandEndingScene_MarioStarPosTbl[1].x + yoshisTropicalIslandEndingScene_MarioStarPosTbl[2].x) * 0.5f, (yoshisTropicalIslandEndingScene_MarioStarPosTbl[1].y + yoshisTropicalIslandEndingScene_MarioStarPosTbl[2].y) * 0.5f, (yoshisTropicalIslandEndingScene_MarioStarPosTbl[1].z + yoshisTropicalIslandEndingScene_MarioStarPosTbl[2].z) * 0.5f);
    Hu3DModelPosSet(yoshisTropicalIslandEndingScene_ModelNo2[1], from.x, from.y, from.z);
    HuVecCopyXYZ(&delta, yoshisTropicalIslandEndingScene_MarioStarPosTbl[2].x - from.x, yoshisTropicalIslandEndingScene_MarioStarPosTbl[2].y - from.y, yoshisTropicalIslandEndingScene_MarioStarPosTbl[2].z - from.z);
    scale = HuVecGetLength3F(&delta) * 0.00045454546f;
    Hu3DModelScaleSet(yoshisTropicalIslandEndingScene_ModelNo2[1], scale, scale, scale);
    Hu3DModelRotSet(yoshisTropicalIslandEndingScene_ModelNo2[1], 0.0f, 0.0f, 0.0f);
    HuPrcSleep(0);
    Hu3DModelAttrChange(yoshisTropicalIslandEndingScene_ModelNo2[1], 4, 0);
    time = 0.04f;
    while (1) {
        rate = time;
        if (time > 1.0f) {
            rate = 1.0f;
        }
        HuVecCopyXYZ(&from, yoshisTropicalIslandEndingScene_MarioStarPosTbl[1].x, yoshisTropicalIslandEndingScene_MarioStarPosTbl[1].y, yoshisTropicalIslandEndingScene_MarioStarPosTbl[1].z);
        HuVecCopyXYZ(&to, yoshisTropicalIslandEndingScene_MarioStarPosTbl[2].x, yoshisTropicalIslandEndingScene_MarioStarPosTbl[2].y, yoshisTropicalIslandEndingScene_MarioStarPosTbl[2].z);
        HuVecCopyXYZ(&delta, (to.x - from.x) * 0.5f, (to.y - from.y) * 0.5f, (to.z - from.z) * 0.5f);
        angle = rate * 180.0f;
        scale = sindf(angle);
        c = cosdf(angle);
        HuVecCopyXYZ(&offset, -delta.x * c - scale * delta.y, scale * delta.x - c * delta.y, delta.z);
        HuVecCopyXYZ(&pos, from.x + delta.x + offset.x, from.y + delta.y + offset.y, from.z + delta.z + offset.z);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, pos.x, pos.y, pos.z);
        if (time >= 1.0f) {
            break;
        }
        time = rate + 0.02f;
        HuPrcSleep(0);
    }
    HuPrcSleep(20);
    PlaySound(0x73);
    rate = 0.0f;
    for (i = 0; i < 61; i++) {
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        scale = kmc_sqrtf(rate);
        HuVecCopyXYZ(&from, yoshisTropicalIslandEndingScene_MarioStarPosTbl[2].x, yoshisTropicalIslandEndingScene_MarioStarPosTbl[2].y, yoshisTropicalIslandEndingScene_MarioStarPosTbl[2].z);
        HuVecCopyXYZ(&to, yoshisTropicalIslandEndingScene_MarioStarPosTbl[4].x, yoshisTropicalIslandEndingScene_MarioStarPosTbl[4].y, yoshisTropicalIslandEndingScene_MarioStarPosTbl[4].z);
        HuVecCopyXYZ(&delta, to.x - from.x, to.y - from.y, to.z - from.z);
        angle = sindf((scale - 1.0f) * 180.0f) * 750.0f * (scale - 1.0f);
        HuVecCopyXYZ(&pos, scale * delta.x + from.x, angle + scale * delta.y + from.y, scale * delta.z + from.z);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, pos.x, pos.y, pos.z);
        scale = ((1.0f - rate) * 0.375f + 0.625f) * 6.0f;
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->xScale, scale, scale, scale);
        HuPrcSleep(0);
        rate = i * 0.016666668f;
    }
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, yoshisTropicalIslandEndingScene_MarioStarPosTbl[4].x, yoshisTropicalIslandEndingScene_MarioStarPosTbl[4].y, yoshisTropicalIslandEndingScene_MarioStarPosTbl[4].z);
    HuPrcSleep(60);
    HuVecCopyXYZ(&from, yoshisTropicalIslandEndingScene_MarioStarPosTbl[4].x, yoshisTropicalIslandEndingScene_MarioStarPosTbl[4].y, yoshisTropicalIslandEndingScene_MarioStarPosTbl[4].z);
    HuVecCopy3F(&from, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords);
    Hu3DModelPosSet(yoshisTropicalIslandEndingScene_ModelNo2[2], from.x, from.y - 175.0f, from.z + 175.0f);
    Hu3DModelScaleSet(yoshisTropicalIslandEndingScene_ModelNo2[2], 1.0f, 1.0f, 1.0f);
    Hu3DModelRotSet(yoshisTropicalIslandEndingScene_ModelNo2[2], -45.0f, 0.0f, 0.0f);
    PlaySound(0x75);
    Hu3DModelAttrChange(yoshisTropicalIslandEndingScene_ModelNo2[2], 4, 0);
    time = 0.0f;
    for (i = 0; i < 50; i++) {
        if ((musicF == 0) & (i >= 19)) {
            musicF = 1;
            PlayMusic(2);
        }
        rate = time;
        if (time > 1.0f) {
            rate = 1.0f;
        }
        scale = rate * 2300.0f * rate;
        Hu3DModelScaleSet(yoshisTropicalIslandEndingScene_ModelNo2[2], 1.0f, scale * 0.00047058825f, 1.0f);
        angle = scale * 0.70701f;
        scale = scale * 0.70701f;
        HuVecCopyXYZ(&pos, yoshisTropicalIslandEndingScene_MarioStarPosTbl[4].x, angle + yoshisTropicalIslandEndingScene_MarioStarPosTbl[4].y, yoshisTropicalIslandEndingScene_MarioStarPosTbl[4].z - scale);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, pos.x, pos.y, pos.z);
        if (time >= 1.0f) {
            break;
        }
        time = i * 0.02f;
        HuPrcSleep(0);
    }
    InitFadeOut(0, 16);
    HuPrcSleep(16);
    omDelObj(obj);
    MBModelKill(yoshisTropicalIslandEndingScene_ModelObj[0]);
    yoshisTropicalIslandEndingScene_ModelObj[0] = NULL;
    MBTrailStop(yoshisTropicalIslandEndingScene_Trail[0]);
    yoshisTropicalIslandEndingScene_Trail[0] = NULL;
    HuPrcSleep(4);
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj[2]);
    yoshisTropicalIslandEndingScene_TaskObj[2] = NULL;
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj[3]);
    yoshisTropicalIslandEndingScene_TaskObj[3] = NULL;
    Hu3DModelKill(yoshisTropicalIslandEndingScene_ModelNo2[0]);
    yoshisTropicalIslandEndingScene_ModelNo2[0] = -1;
    Hu3DModelKill(yoshisTropicalIslandEndingScene_ModelNo2[1]);
    yoshisTropicalIslandEndingScene_ModelNo2[1] = -1;
    Hu3DModelKill(yoshisTropicalIslandEndingScene_ModelNo2[2]);
    yoshisTropicalIslandEndingScene_ModelNo2[2] = -1;
    InitCameras(1);
    MBBackKill();
    yoshisTropicalIslandEndingScene_SlotKillAll();
}

// Position on the way for this distance.
void yoshisTropicalIslandEndingScene_MarioPathPosGet(s16 modelNo, f32 length, f32 frame, Vec3f *out) {
    f32 pos[3][4];
    f32 times[4];
    HmfData *data = HmfModelData[modelNo].hmf;
    HmfSrcVtx *points = data->srcVtx;
    f32 step;
    f32 time;
    s32 count = data->srcVtxNum;
    s32 i;

    step = length / (count - 2);
    times[0] = 0.0f;
    times[1] = step + times[0];
    times[2] = step + times[1];
    times[3] = step + times[2];
    i = frame * (count - 2) / length;
    if (count < i + 4) {
        HuVecCopyXYZ(out, points[data->srcVtxNum - 1].x, points[data->srcVtxNum - 1].y, points[data->srcVtxNum - 1].z);
        return;
    }
    time = frame - i * (length / (count - 2));
    pos[0][0] = points[i].x;
    pos[0][1] = points[i + 1].x;
    pos[0][2] = points[i + 2].x;
    pos[0][3] = points[i + 3].x;
    pos[1][0] = points[i].y;
    pos[1][1] = points[i + 1].y;
    pos[1][2] = points[i + 2].y;
    pos[1][3] = points[i + 3].y;
    pos[2][0] = points[i].z;
    pos[2][1] = points[i + 1].z;
    pos[2][2] = points[i + 2].z;
    pos[2][3] = points[i + 3].z;
    out->x = HuCurveInterp(pos[0], times, time);
    out->y = HuCurveInterp(pos[1], times, time);
    out->z = HuCurveInterp(pos[2], times, time);
}
