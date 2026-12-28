// Ending of Luigi's Engine Room: the star starts the engine, the winner flies on the ship, and the last player has to
// jump on the pistons.

#include "common.h"
#include "26BA10.h"

void yoshisTropicalIslandEndingScene_LuigiLoserJump(omObjData *obj);
void yoshisTropicalIslandEndingScene_LuigiStarFloat(omObjData *arg0);

extern Object *yoshisTropicalIslandEndingScene_ModelObj[];

// pad_04 is the position.
typedef struct LuigiGuest {
/* 0x00 */ s32 model;
/* 0x04 */ char pad_04[0xC];
/* 0x10 */ void *motions;
} LuigiGuest;

extern LuigiGuest yoshisTropicalIslandEndingScene_LuigiGuestTbl[];

Object *yoshisTropicalIslandEndingScene_LuigiGuestCreate(LuigiGuest *arg0);

void yoshisTropicalIslandEndingScene_LuigiCameraMain(omObjData *arg0);
f32 HuCurveInterp(f32 *, f32 *, f32);
void yoshisTropicalIslandEndingScene_LuigiTeresaMain(omObjData *arg0);
void MBPlayerModelCreate(s16, void *);
void Hu3DModelColorSet(s16 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);
void yoshisTropicalIslandEndingScene_SlotKillAll(void);
void yoshisTropicalIslandEndingScene_LuigiPathPosGet(s16, f32, f32, Vec3f *);
void MBSprSlotScaleSet(s32, f32, f32);

// The star flies in circles. With work[0] = 1 it stops the circle after the round.
void yoshisTropicalIslandEndingScene_LuigiStarMain(omObjData *obj) {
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
            yoshisTropicalIslandEndingScene_ModelObj[0]->coords.z = obj->trans.z - 30.0f + cosf(obj->rot.x * 0.017453292519943295) * 30.0f * 5.0f;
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

void yoshisTropicalIslandEndingScene_LuigiStarTurn(omObjData *obj) {
    f32 angle = obj->rot.y;

    angle += 10.0f;
    if (angle > 360.0f) {
        angle -= 360.0f;
    }
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.x = sindf(angle);
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.y = 0.0f;
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.z = cosdf(angle);
    obj->rot.y = angle;
}

// Moves the star to its goal.
void yoshisTropicalIslandEndingScene_LuigiStarMove(omObjData *obj) {
    Vec3f end;
    Vec3f start;
    Vec3f pos;
    f32 time = obj->rot.x;
    f32 rate;

    if (time > 1.0f) {
        time = 1.0f;
        obj->work[0] = 1;
    }
    rate = kmc_sqrtf(time);
    HuVecCopyXYZ(&start, 0.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&end, 0.0f, 300.0f, -650.0f);
    HuVecCopyXYZ(&pos, obj->trans.x, obj->trans.y, obj->trans.z);
    pos.x = (end.x - start.x) * rate + start.x;
    pos.y = (end.y - start.y) * rate + start.y;
    pos.z = (end.z - start.z) * rate + start.z;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.x = pos.x;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.y = pos.y;
    yoshisTropicalIslandEndingScene_ModelObj[0]->coords.z = pos.z;
    time += 0.02;
    obj->rot.x = time;
}

// The last player jumps from one side to the other, with dust.
void yoshisTropicalIslandEndingScene_LuigiLoserJump(omObjData *obj) {
    Vec3f to;
    Vec3f from;
    Vec3f pos;
    f32 time;
    f32 phase;
    f32 height;

    time = obj->rot.x;
    if (GwPlayer[GwCommon.boardWork[3]].player_obj->height <= 120.0f) {
        time = 0.0f;
        GwPlayer[GwCommon.boardWork[3]].player_obj->height = 120.0f;
        GwPlayer[GwCommon.boardWork[3]].player_obj->velY = 60.0f;
        GwPlayer[GwCommon.boardWork[3]].player_obj->gravity = -4.0f;
        obj->work[0] = obj->work[0] == 0;
        GwPlayer[GwCommon.boardWork[3]].player_obj->rot.x = -GwPlayer[GwCommon.boardWork[3]].player_obj->rot.x;
        GwPlayer[GwCommon.boardWork[3]].player_obj->rot.y = -GwPlayer[GwCommon.boardWork[3]].player_obj->rot.y;
        GwPlayer[GwCommon.boardWork[3]].player_obj->rot.z = -GwPlayer[GwCommon.boardWork[3]].player_obj->rot.z;
    }
    time += 0.033333335f;
    if (obj->work[0] != 0) {
        HuVecCopyXYZ(&from, -1010.0f, 0.0f, -286.5f);
        HuVecCopyXYZ(&to, -860.0f, 0.0f, -262.5f);
    } else {
        HuVecCopyXYZ(&from, -860.0f, 0.0f, -262.5f);
        HuVecCopyXYZ(&to, -1010.0f, 0.0f, -286.5f);
    }
    HuVecCopyXYZ(&pos, (to.x - from.x) * time + from.x, (to.y - from.y) * time + from.y, (to.z - from.z) * time + from.z);
    HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[3]].player_obj->coords, pos.x, pos.y, pos.z);
    phase = time + 0.25f;
    if (phase > 1.0f) {
        phase -= 1.0f;
    }
    if (phase < 0.25) {
        MBEffSlotScaleSet(yoshisTropicalIslandEndingScene_EffSlot, (phase + 0.1f) * 24.0f, (phase + 0.1f) * 24.0f, (phase + 0.1f) * 24.0f);
        height = phase * 3.0f * 24.0f * 5.0f;
        MBEffSlotStart(yoshisTropicalIslandEndingScene_EffSlot, -1010.0f, height, -286.5f, 3);
        MBEffSlotStart(yoshisTropicalIslandEndingScene_EffSlot, -860.0f, height, -286.5f, 3);
    }
    obj->rot.x = time;
}

void yoshisTropicalIslandEndingScene_LuigiLoserJumpInit(omObjData *obj) {
    obj->func_ptr = yoshisTropicalIslandEndingScene_LuigiLoserJump;
    obj->trans.x = obj->trans.y = obj->trans.z = obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    obj->work[0] = 0;
}

// Moves the star up and down.
void yoshisTropicalIslandEndingScene_LuigiStarFloat(omObjData *obj) {
    s32 index = obj->work[0];
    f32 angle = obj->rot.x;
    f32 y;

    angle += 5.0f;
    if (angle < 360.0f) {
        angle -= 360.0f;
    }
    y = sindf(angle) * -1.0f;
    yoshisTropicalIslandEndingScene_ModelObj[index]->coords.y += y;
    obj->rot.x = angle;
}

omObjData *yoshisTropicalIslandEndingScene_LuigiStarFloatCreate(u8 no) {
    omObjData *obj;

    obj = omAddObj(0x600, 0, 0, -1, yoshisTropicalIslandEndingScene_LuigiStarFloat);
    obj->work[0] = no;
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    return obj;
}

const Vec3f yoshisTropicalIslandEndingScene_LuigiPosTbl[] = {
    { 0.0f, 285.0f, 1662.5f },
    { -162.5f, 225.0f, 1050.0f },
    { 162.5f, 225.0f, 1037.5f },
    { 0.0f, 620.0f, 1135.0f },
};
const Vec3f yoshisTropicalIslandEndingScene_LuigiStarGoal = { 0.0f, 610.0f, 1662.5f };

// Puts the players in their places for Luigi's Engine Room.
void yoshisTropicalIslandEndingScene_LuigiCastCreate(void) {
    Vec3f target;
    Vec3f eye;
    Vec3f at;
    Vec3f up;
    s32 i;

    HuVecCopyXYZ(&eye, 0.0f, 0.0f, 4100.0f);
    HuVecCopyXYZ(&at, 0.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&up, 0.0f, 5.0f, 0.0f);
    Hu3DCamSetPositionOrientation(0, &eye, &at, &up);
    Hu3DCamUpdateMtx(0);
    HuVecCopy3F(&target, &eye);
    for (i = 0; i < 4; i++) {
        if (GwCommon.boardWork[3] != i) {
            MBPlayerModelCreate(i, (void *) yoshisTropicalIslandEndingScene_LuigiCharMotTbl[GwPlayer[i].character]);
            HuCharFaceMotionLoad(*GwPlayer[i].player_obj->omObj1->model, GwPlayer[i].character, 0);
            Hu3DModelAttrChange(*GwPlayer[i].player_obj->omObj2->model, 0x180, 0x80);
            Hu3DModelRemakeStatic(*GwPlayer[i].player_obj->omObj2->model);
            GwPlayer[i].flags |= 2;
        }
    }
    for (i = 0; i < 3; i++) {
        HuVecCopy3F(&GwPlayer[GwCommon.boardWork[i]].player_obj->coords, &yoshisTropicalIslandEndingScene_LuigiPosTbl[i]);
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[i]].player_obj->xScale, 1.0f, 1.0f, 1.0f);
        MBVecDirGet(&GwPlayer[GwCommon.boardWork[i]].player_obj->coords, &target, &GwPlayer[GwCommon.boardWork[i]].player_obj->rot);
    }
    for (i = 0; i < 5U; i++) {
        if (yoshisTropicalIslandEndingScene_LuigiGuestTbl[i].model == 0x42) {
            yoshisTropicalIslandEndingScene_ModelObj[i] = MBModelCreate(0x42, NULL);
            Hu3DModelTaskModeSet(*yoshisTropicalIslandEndingScene_ModelObj[i]->omObj1->model, 0);
            yoshisTropicalIslandEndingScene_ModelObj[i]->flags |= 1;
        } else {
            yoshisTropicalIslandEndingScene_ModelObj[i] = yoshisTropicalIslandEndingScene_LuigiGuestCreate(&yoshisTropicalIslandEndingScene_LuigiGuestTbl[i]);
        }
        MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, &target, &yoshisTropicalIslandEndingScene_ModelObj[i]->rot);
    }
    MBFlagCreate(*yoshisTropicalIslandEndingScene_ModelObj[2]->omObj1->model);
    MBModelDispOff(yoshisTropicalIslandEndingScene_ModelObj[4]);
    MBModelDispOff(yoshisTropicalIslandEndingScene_ModelObj[0]);
}

void yoshisTropicalIslandEndingScene_LuigiCameraMain(omObjData *obj) {
    Vec3f *camera = yoshisTropicalIslandEndingScene_LuigiCamera;

    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 8000.0f);
    // Both arms are the same; the compiler merges them after it has chosen the registers, and it chooses others without the if.
    if (obj != NULL) {
        Hu3DCamSetPositionOrientation(0, &camera[0], &camera[1], &camera[2]);
    } else {
        Hu3DCamSetPositionOrientation(0, &camera[0], &camera[1], &camera[2]);
    }
    Hu3DCamUpdateMtx(0);
}

void yoshisTropicalIslandEndingScene_LuigiCameraInit(omObjData *obj) {
    Vec3f *camera = yoshisTropicalIslandEndingScene_LuigiCamera;

    obj->func_ptr = yoshisTropicalIslandEndingScene_LuigiCameraMain;
    if (obj->work[0] == 0xFF) {
        HuVecCopyXYZ(&camera[0], 0.0f, 410.0f, 4100.0f);
        HuVecCopyXYZ(&camera[1], 0.0f, 0.0f, 0.0f);
        HuVecCopyXYZ(&camera[2], 0.0f, 1.0f, 0.0f);
        HuVecCopyXYZ(&camera[3], 0.0f, 0.0f, 0.0f);
    }
}

// Fades Boo in.
void yoshisTropicalIslandEndingScene_LuigiTeresaMain(omObjData *obj) {
    u8 no = obj->work[0];
    f32 angle = obj->trans.x;
    f32 alpha = obj->rot.x;
    f32 height;

    if (alpha > 1.0f) {
        alpha = 1.0f;
    }
    Hu3DModelTPLvlSet(*yoshisTropicalIslandEndingScene_ModelObj[obj->work[0]]->omObj1->model, (1.0f - alpha) * 255.0f);
    obj->rot.x = alpha + 0.015625f;
    angle += 5.0f;
    if (angle < 360.0f) {
        angle -= 360.0f;
    }
    height = sindf(angle) * 25.0f;
    yoshisTropicalIslandEndingScene_ModelObj[no]->coords.y = obj->rot.z;
    yoshisTropicalIslandEndingScene_ModelObj[no]->height = height + obj->rot.y - obj->rot.z;
    obj->trans.x = angle;
}

omObjData *yoshisTropicalIslandEndingScene_LuigiTeresaCreate(s32 no, f32 y, f32 baseY) {
    omObjData *obj = omAddObj(0x600, 0, 0, -1, yoshisTropicalIslandEndingScene_LuigiTeresaMain);

    obj->work[0] = no;
    MBModelDispOn(yoshisTropicalIslandEndingScene_ModelObj[no]);
    yoshisTropicalIslandEndingScene_ModelObj[no]->flags |= 1;
    Hu3DModelColorChangeInit(*yoshisTropicalIslandEndingScene_ModelObj[no]->omObj1->model);
    omSetRot(obj, 0.0f, y, baseY);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    return obj;
}

void yoshisTropicalIslandEndingScene_LuigiStarScene(void);
s32 MBSprSlotCreate(s32 dataNum, u16 prio, s16 x, s16 y);
void MBSprSlotKill(s32 index);
void MBBackScaleProcKill(void);
void MBEffSlotKill(s32 index);

// Plays the ending of Luigi's Engine Room.
void yoshisTropicalIslandEndingScene_LuigiEnding(void) {
    Vec3f pos;
    Vec3f point;
    Vec3f pos2;
    Vec3f pos3;
    Vec3f a;
    Vec3f b;
    Vec3f c;
    Vec3f d;
    Vec3f *camera = yoshisTropicalIslandEndingScene_LuigiCamera;
    f32 speed;
    f32 angle;
    f32 rate;
    f32 time;
    s32 i;
    s32 j;
    s32 sprite;

    HuPrcSleep(3);
    yoshisTropicalIslandEndingScene_LuigiStarScene();
    HuPrcSleep(3);
    LoadBackgroundIndex(0x2B);
    yoshisTropicalIslandEndingScene_ModelObj[0] = MBModelCreate(0x40, NULL);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, 0.0f, 300.0f, 0.0f);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->rot, 0.0f, 0.0f, 1.0f);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->xScale, 0.75f, 0.75f, 0.75f);
    yoshisTropicalIslandEndingScene_TaskObj[0] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_LuigiStarMain);
    yoshisTropicalIslandEndingScene_TaskObj[0]->trans.x = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj[0]->trans.y = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj[0]->trans.z = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj[0]->rot.x = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj[0]->rot.y = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj[0]->rot.z = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj[0]->work[0] = 3;
    yoshisTropicalIslandEndingScene_TaskObj[1] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_LuigiStarTurn);
    yoshisTropicalIslandEndingScene_TaskObj[1]->rot.y = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj[2] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_LuigiStarMove);
    yoshisTropicalIslandEndingScene_TaskObj[2]->rot.x = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj[2]->work[0] = 0;
    yoshisTropicalIslandEndingScene_Trail[0] = MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj[0], 1);
    yoshisTropicalIslandEndingScene_ModelObj[1] = MBModelCreate(0x34, NULL);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[1]->coords, -360.0f, 205.0f, -1065.0f);
    yoshisTropicalIslandEndingScene_ModelObj[2] = MBModelCreate(0x34, NULL);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[2]->coords, 360.0f, 205.0f, -1065.0f);
    for (i = 0; i < yoshisTropicalIslandEndingScene_ModelObj[1]->omObj1->mdlcnt; i++) {
        Hu3DMotionAttrChange(yoshisTropicalIslandEndingScene_ModelObj[1]->omObj1->model[i], 2, 1);
        Hu3DMotionAttrChange(yoshisTropicalIslandEndingScene_ModelObj[2]->omObj1->model[i], 2, 1);
    }
    HuVecCopyXYZ(&pos, 0.0f, 300.0f, -650.0f);
    MBCameraPos3DSet(&pos);
    PlaySound(0x66);
    SetFadeInTypeAndTime(0, 16);
    HuPrcSleep(16);
    while (yoshisTropicalIslandEndingScene_TaskObj[2]->work[0] == 0) {
        HuPrcSleep(0);
    }
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj[1]);
    yoshisTropicalIslandEndingScene_TaskObj[1] = NULL;
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj[2]);
    yoshisTropicalIslandEndingScene_TaskObj[2] = NULL;
    speed = 10.0f;
    angle = 360.0f;
    do {
        yoshisTropicalIslandEndingScene_ModelObj[0]->rot.x = sindf(angle);
        yoshisTropicalIslandEndingScene_ModelObj[0]->rot.y = 0.0f;
        yoshisTropicalIslandEndingScene_ModelObj[0]->rot.z = cosdf(angle);
        angle += speed;
        speed -= 0.05f;
        HuPrcSleep(0);
    } while (angle <= 360.0f);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->rot, 0.0f, 0.0f, 1.0f);
    HuPrcSleep(20);
    PlaySound(0x68);
    WipeColorSet(255, 255, 255);
    InitFadeOut(0, 0);
    HuPrcSleep(16);
    PlaySound(0x69);
    for (i = 0; i < yoshisTropicalIslandEndingScene_ModelObj[1]->omObj1->mdlcnt; i++) {
        Hu3DMotionAttrChange(yoshisTropicalIslandEndingScene_ModelObj[1]->omObj1->model[i], 1, 2);
        Hu3DMotionAttrChange(yoshisTropicalIslandEndingScene_ModelObj[2]->omObj1->model[i], 1, 2);
    }
    sprite = MBSprSlotCreate(0xA015A, 10, 160, 176);
    MBSprSlotScaleSet(sprite, 1.0f, 1.0f);
    SetFadeInTypeAndTime(0, 16);
    HuPrcSleep(16);
    HuPrcSleep(46);
    PlayMusic(2);
    HuPrcSleep(14);
    InitFadeOut(0, 5);
    HuPrcSleep(5);
    MBSprSlotKill(sprite);
    MBBackKill();
    yoshisTropicalIslandEndingScene_SlotKillAll();
    HuPrcSleep(3);
    LoadBackgroundIndex(0x2A);
    yoshisTropicalIslandEndingScene_ModelObj[0] = MBModelCreate(0x42, NULL);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, 0.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->rot, 0.0f, 0.0f, 1.0f);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->xScale, 1.0f, 1.0f, 1.0f);
    Hu3DModelTaskModeSet(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, 0);
    MBPlayerModelCreate(GwCommon.boardWork[0], (void *) yoshisTropicalIslandEndingScene_LuigiCharMotTbl[GwPlayer[GwCommon.boardWork[0]].character]);
    HuCharFaceMotionLoad(*GwPlayer[GwCommon.boardWork[0]].player_obj->omObj1->model, GwPlayer[GwCommon.boardWork[0]].character, 0);
    Hu3DModelAttrChange(*GwPlayer[GwCommon.boardWork[0]].player_obj->omObj2->model, 0x180, 0x80);
    Hu3DModelRemakeStatic(*GwPlayer[GwCommon.boardWork[0]].player_obj->omObj2->model);
    HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[0]].player_obj->coords, 0.0f, 285.0f, 1662.5f);
    HuPrcSleep(3);
    MBBackScaleProcKill();
    yoshisTropicalIslandEndingScene_TaskObj[0] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_LuigiCameraInit);
    yoshisTropicalIslandEndingScene_TaskObj[0]->work[0] = 0;
    HuVecCopyXYZ(&camera[0], 0.0f, 410.0f, 4100.0f);
    HuVecCopyXYZ(&camera[1], 0.0f, 25.0f, -1000.0f);
    HuVecCopyXYZ(&camera[2], 0.0f, 1.0f, 0.0f);
    HuVecCopyXYZ(&camera[3], 0.0f, 0.0f, 0.0f);
    yoshisTropicalIslandEndingScene_LuigiPathModel.eye = LoadFormFile(0xA00D2, 0x2AD);
    yoshisTropicalIslandEndingScene_LuigiPathModel.at = LoadFormFile(0xA00D3, 0x2AD);
    SetFadeInTypeAndTime(0, 16);
    for (j = 10; j < 397; j++) {
        if (j == 11) {
            HuPrcSleep(40);
        }
        yoshisTropicalIslandEndingScene_LuigiPathPosGet(yoshisTropicalIslandEndingScene_LuigiPathModel.eye, 400.0f, j, &point);
        HuVecCopyXYZ(&camera[0], point.x, point.y, point.z);
        yoshisTropicalIslandEndingScene_LuigiPathPosGet(yoshisTropicalIslandEndingScene_LuigiPathModel.at, 400.0f, j, &point);
        HuVecCopyXYZ(&camera[1], point.x, point.y, point.z);
        if (j == 374) {
            InitFadeOut(0, 20);
        }
        HuPrcSleep(0);
    }
    HuPrcSleep(4);
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj[0]);
    yoshisTropicalIslandEndingScene_TaskObj[0] = NULL;
    MBBackKill();
    yoshisTropicalIslandEndingScene_SlotKillAll();
    HuPrcSleep(3);
    LoadBackgroundIndex(0x27);
    HuVecCopyXYZ(&pos2, -800.0f, 0.0f, -286.5f);
    MBCameraPos3DSet(&pos2);
    yoshisTropicalIslandEndingScene_ModelObj[1] = MBModelCreate(6, yoshisTropicalIslandEndingScene_LuigiKoopaMotTbl);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[1]->coords, -400.0f, 0.0f, -286.5f);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[1]->rot, -5.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[1]->xScale, 1.0f, 1.0f, 1.0f);
    MBMotionSet(yoshisTropicalIslandEndingScene_ModelObj[1], 0, 2);
    MBPlayerModelCreate(GwCommon.boardWork[3], yoshisTropicalIslandEndingScene_LuigiCharMotTbl[GwPlayer[GwCommon.boardWork[3]].character]);
    HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[3]].player_obj->coords, -1010.0f, 0.0f, -286.5f);
    HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[3]].player_obj->rot, -1.0f, 0.0f, 0.0f);
    GwPlayer[GwCommon.boardWork[3]].flags |= 2;
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[3]].player_obj, 1, 2);
    MBEffSlotKill(yoshisTropicalIslandEndingScene_EffSlot);
    yoshisTropicalIslandEndingScene_EffSlot = MBEffSlotCreate(38, 32);
    MBEffSlotScaleSet(yoshisTropicalIslandEndingScene_EffSlot, 5.0f, 5.0f, 5.0f);
    yoshisTropicalIslandEndingScene_TaskObj[0] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_LuigiLoserJumpInit);
    HuPrcSleep(20);
    SetFadeInTypeAndTime(1, 16);
    HuPrcSleep(16);
    HuPrcSleep(90);
    InitFadeOut(1, 20);
    HuPrcSleep(20);
    MBBackKill();
    yoshisTropicalIslandEndingScene_SlotKillAll();
    HuPrcSleep(3);
    LoadBackgroundIndex(0x2A);
    HuVecCopyXYZ(&pos3, 0.0f, 0.0f, 0.0f);
    MBCameraPos3DSet(&pos3);
    yoshisTropicalIslandEndingScene_LuigiCastCreate();
    HuPrcSleep(3);
    MBBackScaleProcKill();
    Hu3DCamSetPerspective(0, 30.0f, 200.0f, 36000.0f);
    yoshisTropicalIslandEndingScene_TaskObj[0] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_LuigiCameraInit);
    yoshisTropicalIslandEndingScene_TaskObj[0]->work[0] = 0;
    HuVecCopyXYZ(&camera[0], 0.0f, 560.0f, 4200.0f);
    HuVecCopyXYZ(&camera[1], 0.0f, 25.0f, -1000.0f);
    HuVecCopyXYZ(&camera[2], 0.0f, 1.0f, 0.0f);
    HuVecCopyXYZ(&camera[3], 0.0f, 0.0f, 0.0f);
    SetFadeInTypeAndTime(0, 16);
    time = 0.2f;
    while (TRUE) {
        rate = kmc_sqrtf(time);
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        HuVecCopyXYZ(&a, 0.0f, 610.0f, 3700.0f);
        HuVecCopyXYZ(&b, 0.0f, 0.0f, 4200.0f);
        HuVecCopyXYZ(&c, 0.0f, 0.0f, -5400.0f);
        HuVecCopyXYZ(&d, rate * c.x + b.x + a.x, rate * c.y + b.y + a.y, rate * c.z + b.z + a.z);
        HuVecCopyXYZ(&camera[0], d.x, d.y, d.z);
        time += 0.0125f;
        if (time > 1.0f) {
            break;
        }
        HuPrcSleep(0);
    }
    yoshisTropicalIslandEndingScene_TaskObj[14] = yoshisTropicalIslandEndingScene_LuigiTeresaCreate(4, yoshisTropicalIslandEndingScene_ModelObj[4]->coords.y, 0.0f);
    a = yoshisTropicalIslandEndingScene_LuigiStarGoal;
    MBTweenMoveCreate(0, &a, 60, yoshisTropicalIslandEndingScene_ModelObj[0]);
    yoshisTropicalIslandEndingScene_Trail[0] = MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj[0], 1);
    MBModelDispOn(yoshisTropicalIslandEndingScene_ModelObj[0]);
    yoshisTropicalIslandEndingScene_TaskObj[0] = yoshisTropicalIslandEndingScene_LuigiStarFloatCreate(0);
    HuPrcSleep(60);
    MBMotionShiftSetQuick(GwPlayer[GwCommon.boardWork[0]].player_obj, 0, 0);
}

void yoshisTropicalIslandEndingScene_LuigiStarSwing(omObjData *obj) {
    obj->rot.x += 5.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.x = sinf(obj->rot.x * 0.017453292519943295) * 0.2f;
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.z = 1.0f;
}

// Moves the small stars around the star.
void yoshisTropicalIslandEndingScene_LuigiStarRing(omObjData *obj) {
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

// The star flies away and gets smaller.
void yoshisTropicalIslandEndingScene_LuigiStarLeave(omObjData *obj) {
    Vec3f pos;
    Vec3f scaled;
    f32 time = obj->trans.x;
    f32 scale;

    if (!(time > 100.0f)) {
        HuVecCopyXYZ(&pos, 0.0f, 0.0f, 0.0f);
        HuVecCopyXYZ(&scaled, pos.x * 5.0f, pos.y * 5.0f, (pos.z - time * 0.75f) * 5.0f);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, scaled.x, scaled.y, scaled.z);
        scale = (100.0f - time) * 0.8f * 0.01f;
        scale = (scale * scale + (1.0f - 0.8f * 0.8f)) * 6.0f;
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->xScale, scale, scale, scale);
        time += 5.0f;
        obj->trans.x = time;
    }
}

// First scene of Luigi's Engine Room: the star.
void yoshisTropicalIslandEndingScene_LuigiStarScene(void) {
    omObjData *obj;
    f32 radius;
    f32 angle;
    f32 x;
    s32 count = yoshisTropicalIslandEndingScene_StarNumTbl[GwSystem.unk_00];
    s32 i;

    radius = yoshisTropicalIslandEndingScene_StarRadiusTbl[yoshisTropicalIslandEndingScene_BoardNo];
    for (i = 0; i < count; i++) {
        yoshisTropicalIslandEndingScene_ModelObj[i] = MBModelCreate(0x25, NULL);
        angle = 360 / count * i * 0.017453292519943295;
        x = sinf(angle) * radius + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x;
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, x, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y, cosf(angle) * radius + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo], yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo], yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo]);
        yoshisTropicalIslandEndingScene_Trail[i] = MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj[i], 1);
    }
    obj = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_LuigiStarRing);
    obj->rot.y = 0.0f;
    obj->trans.x = radius;
    obj->trans.y = count;
    obj->scale.x = yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo];
    obj->work[0] = 0;
    LoadBackgroundIndex(0x2D);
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
    omDelObj(obj);
    obj = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_LuigiStarSwing);
    obj->rot.x = 0.0f;
    HuPrcSleep(5);
    SetFadeInTypeAndTime(0, 16);
    HuPrcSleep(16);
    for (i = 248; i >= 0; i -= 4) {
        Hu3DModelColorSet(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, i, i, i, 255);
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    yoshisTropicalIslandEndingScene_TaskObj2[0] = omAddObj(0x1000, 0, 0, -1, yoshisTropicalIslandEndingScene_LuigiStarLeave);
    yoshisTropicalIslandEndingScene_TaskObj2[0]->trans.x = 0.0f;
    InitFadeOut(0, 16);
    HuPrcSleep(16);
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj2[0]);
    yoshisTropicalIslandEndingScene_TaskObj2[0] = NULL;
    omDelObj(obj);
    MBModelKill(yoshisTropicalIslandEndingScene_ModelObj[0]);
    yoshisTropicalIslandEndingScene_ModelObj[0] = NULL;
    MBTrailStop(yoshisTropicalIslandEndingScene_Trail[0]);
    yoshisTropicalIslandEndingScene_Trail[0] = NULL;
    MBBackKill();
    HuPrcSleep(10);
}

// Unused in the game: prints the position and the points of a model.
void yoshisTropicalIslandEndingScene_ModelVtxPrint(s16 modelNo) {
    Vec3f pos;
    HmfData *form = HmfModelData[modelNo].hmf;
    HmfSrcVtx *vertices = form->srcVtx;
    s32 count = form->srcVtxNum;
    s32 i;

    osSyncPrintf("\n-- HmfID(%d) Start --", modelNo);
    osSyncPrintf("\nid(%d):tx(%4.2f,%4.2f,%4.2f)", modelNo, HmfModelData[modelNo].posX, HmfModelData[modelNo].posY, HmfModelData[modelNo].posZ);
    for (i = 0; i < count; i++) {
        HuVecCopyXYZ(&pos, vertices[i].x, vertices[i].y, vertices[i].z);
        osSyncPrintf("\n%d:(%4.2f,%4.2f,%4.2f)", i, pos.x, pos.y, pos.z);
    }
    osSyncPrintf("\n-- HmfID(%d) End --", modelNo);
}

// Loads one of the guests.
Object *yoshisTropicalIslandEndingScene_LuigiGuestCreate(LuigiGuest *guest) {
    Object *object;
    Vec3f *pos;
    omObjData *omObj2;

    object = MBModelCreate(guest->model, guest->motions);
    omObj2 = object->omObj2;
    if (omObj2 != NULL) {
        Hu3DModelTaskModeSet(*omObj2->model, 0);
        Hu3DModelAttrChange(*object->omObj2->model, 0x180, 0x80);
        Hu3DModelRemakeStatic(*object->omObj2->model);
        pos = &object->coords;
    } else {
        pos = &object->coords;
    }
    HuVecCopy3F(pos, (u8 *) guest + 4);
    HuVecCopyXYZ(&object->xScale, 1.0f, 1.0f, 1.0f);
    HuVecCopyXYZ(&object->rot, 0.0f, 0.0f, 1.0f);
    return object;
}

// Position on a curve through the points at this time.
void yoshisTropicalIslandEndingScene_CurvePosGet(Vec3f *points, f32 *times, f32 time, Vec3f *out) {
    f32 curve[4][4];
    s32 i;

    for (i = 0; i < 4; i++) {
        curve[0][i] = points[i].x;
        curve[1][i] = points[i].y;
        curve[2][i] = points[i].z;
        curve[3][i] = times[i];
    }
    out->x = HuCurveInterp(curve[0], curve[3], time);
    out->y = HuCurveInterp(curve[1], curve[3], time);
    out->z = HuCurveInterp(curve[2], curve[3], time);
}

// The points of a model are the points of the camera path.
void yoshisTropicalIslandEndingScene_LuigiPathPosGet(s16 modelNo, f32 length, f32 frame, Vec3f *out) {
    Vec3f pos[4];
    f32 times[4];
    HmfData *data = HmfModelData[modelNo].hmf;
    HmfSrcVtx *points = &data->srcVtx[1];
    f32 step = length / (data->srcVtxNum - 3);
    s32 i = frame / step;

    if (i + 1 >= data->srcVtxNum - 3) {
        i = data->srcVtxNum - 4;
    } else if (i < 0) {
        i = -1;
    }
    HuVecCopyXYZ(&pos[0], points[i - 1].x, points[i - 1].y, points[i - 1].z);
    times[0] = step * (i - 1);
    HuVecCopyXYZ(&pos[1], points[i].x, points[i].y, points[i].z);
    times[1] = step * i;
    HuVecCopyXYZ(&pos[2], points[i + 1].x, points[i + 1].y, points[i + 1].z);
    times[2] = step * (i + 1);
    HuVecCopyXYZ(&pos[3], points[i + 2].x, points[i + 2].y, points[i + 2].z);
    times[3] = step * (i + 2);
    yoshisTropicalIslandEndingScene_CurvePosGet(pos, times, frame, out);
}
