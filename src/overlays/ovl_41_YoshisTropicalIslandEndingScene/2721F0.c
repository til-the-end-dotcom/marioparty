// Ending of Bowser's Magma Mountain: the volcano throws Bowser out, and the players jump on him.

#include "2721F0.h"

void yoshisTropicalIslandEndingScene_KoopaTeresaMain(omObjData *arg0);
void yoshisTropicalIslandEndingScene_SlotKillAll(void);
void MBPlayerModelCreate(s16 index, void *param_2);
void yoshisTropicalIslandEndingScene_KoopaStarScene(void);
void Hu3DMotionSpeedSet(s16, f32);

const s32 D_8010F5B0_YoshisTropicalIslandEndingScene[] = { 0x40, 6, -1 };
const Vec3f D_8010F5BC_YoshisTropicalIslandEndingScene = { 200.0f, 500.0f, 1800.0f };
const Vec3f D_8010F5C8_YoshisTropicalIslandEndingScene = { 0.0f, 450.0f, 500.0f };

const Vec3f yoshisTropicalIslandEndingScene_KoopaPlayerPosTbl[] = {
    { -790.0f, 0.0f, -450.0f },
    { -805.0f, 0.0f, 1600.0f },
    { 790.0f, 0.0f, -450.0f },
    { 805.0f, 0.0f, 1600.0f },
    { -325.0f, 0.0f, 400.0f },
    { -265.0f, 0.0f, 800.0f },
    { 325.0f, 0.0f, 400.0f },
    { 265.0f, 0.0f, 800.0f },
    { -80.0f, 0.0f, 400.0f },
    { -80.0f, 0.0f, 800.0f },
    { 80.0f, 0.0f, 400.0f },
    { 80.0f, 0.0f, 800.0f },
};

const EndingModel_YoshisTropicalIslandEndingScene yoshisTropicalIslandEndingScene_KoopaGuestTbl[] = {
    { 0x40, NULL, { 0.0f, 650.0f, 800.0f } },
    { 0x6, yoshisTropicalIslandEndingScene_KoopaMotTbl, { 0.0f, 450.0f, 500.0f } },
    { 0x7, yoshisTropicalIslandEndingScene_KoopaKinopioMotTbl, { -600.0f, 0.0f, 400.0f } },
    { 0x8, yoshisTropicalIslandEndingScene_KoopaNokoMotTbl, { -700.0f, 0.0f, 350.0f } },
    { 0x6D, NULL, { 790.0f, 275.0f, 0.0f } },
    { -1, NULL, { 0.0f, 0.0f, 0.0f } },
};

const EndingModel_YoshisTropicalIslandEndingScene yoshisTropicalIslandEndingScene_KoopaGuestGoalTbl[] = {
    { 0x40, NULL, { 0.0f, 340.0f, 800.0f } },
    { 0x6, yoshisTropicalIslandEndingScene_KoopaMotTbl, { 0.0f, 450.0f, 500.0f } },
    { 0x7, yoshisTropicalIslandEndingScene_KoopaKinopioMotTbl, { -200.0f, 0.0f, 400.0f } },
    { 0x8, yoshisTropicalIslandEndingScene_KoopaNokoMotTbl, { -300.0f, 0.0f, 350.0f } },
    { 0x6D, NULL, { 200.0f, 275.0f, 0.0f } },
    { -1, NULL, { 0.0f, 0.0f, 0.0f } },
};

// A player jumps up and lands.
void yoshisTropicalIslandEndingScene_KoopaPlayerJump(omObjData* obj) {
    if ((GwPlayer[obj->work[0]].player_obj->velY <= 0.0f) && (GwPlayer[obj->work[0]].player_obj->height <= 0.0f)) {
        GwPlayer[obj->work[0]].player_obj->height = 0.0f;
        return;
    }
    
    GwPlayer[obj->work[0]].player_obj->gravity = -4.0f;
    GwPlayer[obj->work[0]].player_obj->velY += GwPlayer[obj->work[0]].player_obj->gravity;
    GwPlayer[obj->work[0]].player_obj->height += GwPlayer[obj->work[0]].player_obj->velY;

    if (GwPlayer[obj->work[0]].player_obj->height < 0.0f) {
        GwPlayer[obj->work[0]].player_obj->height = 0.0f;
    }
    HuVecCopyXYZ(&GwPlayer[obj->work[0]].player_obj->coords, GwPlayer[obj->work[0]].player_obj->coords.x, GwPlayer[obj->work[0]].player_obj->height, GwPlayer[obj->work[0]].player_obj->coords.z);
}

void yoshisTropicalIslandEndingScene_KoopaPlayerJumpInit(omObjData* obj) {
    GwPlayer[obj->work[0]].player_obj->height = 0;
    GwPlayer[obj->work[0]].player_obj->velY = 15.0f;
    GwPlayer[obj->work[0]].player_obj->gravity = -4.0f;
    obj->func_ptr = &yoshisTropicalIslandEndingScene_KoopaPlayerJump;
}

// A thing falls in an arc to the ground.
void yoshisTropicalIslandEndingScene_KoopaDropMain(omObjData* obj) {
    Vec3f speed;
    Vec3f start;
    Vec3f* drop;

    drop = &yoshisTropicalIslandEndingScene_DropWork[obj->work[1]];
    HuVecCopyXYZ(&speed, obj->scale.x, obj->scale.y, obj->scale.z);
    HuVecCopyXYZ(&start, obj->rot.x, obj->rot.y, obj->rot.z);
    obj->trans.x = speed.x * drop->z + start.x;
    obj->trans.z = speed.z * drop->z + start.z;
    obj->trans.y = (((drop->y * drop->z) + speed.y) * drop->z) + start.y;
    if (obj->trans.y < drop->x) {
        obj->work[0]++;
    }
}

void yoshisTropicalIslandEndingScene_KoopaCameraMain(void) {
    EndingCamera *camera0 = &yoshisTropicalIslandEndingScene_KoopaCamera[0];
    EndingCamera *camera1 = &yoshisTropicalIslandEndingScene_KoopaCamera[1];

    Hu3DCamSetPerspective(0, 17.0f, 1000.0f, 20000.0f);
    Hu3DCamSetPerspective(1, 17.0f, 1000.0f, 20000.0f);
    Hu3DCamSetPositionOrientation(0, &camera0->pos, &camera0->at, &camera0->up);
    Hu3DCamSetPositionOrientation(1, &camera1->pos, &camera1->at, &camera1->up);
    Hu3DCamUpdateMtx(0);
    Hu3DCamUpdateMtx(1);
}

// Fades Boo in.
void yoshisTropicalIslandEndingScene_KoopaTeresaMain(omObjData *obj) {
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

omObjData *yoshisTropicalIslandEndingScene_KoopaTeresaCreate(s32 no, f32 y, f32 baseY) {
    omObjData *obj = omAddObj(0x600, 0, 0, -1, yoshisTropicalIslandEndingScene_KoopaTeresaMain);

    obj->work[0] = no;
    MBModelDispOn(yoshisTropicalIslandEndingScene_ModelObj[no]);
    yoshisTropicalIslandEndingScene_ModelObj[no]->flags |= 1;
    Hu3DModelColorChangeInit(*yoshisTropicalIslandEndingScene_ModelObj[no]->omObj1->model);
    omSetRot(obj, 0.0f, y, baseY);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    return obj;
}

// Moves the star up and down.
void yoshisTropicalIslandEndingScene_KoopaStarFloat(omObjData *obj) {
    s32 no = obj->work[0];
    f32 angle = obj->rot.x;
    f32 y;
    
    angle = angle + 5.0f;
    if (angle < 360.0f) {
        angle -= 360.0f;
    }
    
    y = (-sindf(angle)) + yoshisTropicalIslandEndingScene_ModelObj[no]->coords.y;
    yoshisTropicalIslandEndingScene_ModelObj[no]->coords.y = y;
    obj->rot.x = angle;
}

omObjData* yoshisTropicalIslandEndingScene_KoopaStarFloatCreate(u8 no) {
    omObjData* obj;

    obj = omAddObj(0x600, 0, 0, -1, &yoshisTropicalIslandEndingScene_KoopaStarFloat);
    obj->work[0] = no;
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    return obj;
}

void yoshisTropicalIslandEndingScene_ZClearHook(Gfx** gfx) {
    gDPSetDepthImage(gMainGfxPos++, 0x003D0800);
    gDPSetColorImage(gMainGfxPos++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, 0x003D0800);
    gSPDisplayList((*gfx)++, yoshisTropicalIslandEndingScene_ZClearDL);
    gDPSetColorImage(gMainGfxPos++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, 0x02000000);
}

static inline void ResetModelHeight(omObjData *obj) {
    obj->trans.y = 0.0f;
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[1]->coords, obj->trans.y, obj->trans.y, 500.0f);
}

void MBCameraPos3DGet(Vec2f* arg0);
void HuGfxFrameBufferNumSet(u16 size);
void MBBackTPLvlSet(s32 arg0);

// Plays the ending of Bowser's Magma Mountain.
void yoshisTropicalIslandEndingScene_KoopaEnding(void) {
    Vec3f from;
    Vec3f to;
    Vec3f diff;
    Vec2f a2;
    Vec2f b2;
    Vec3f from1;
    Vec3f to1;
    Vec3f diff1;
    Vec3f pos1;
    Vec3f from2;
    Vec3f to2;
    Vec3f diff2;
    Vec3f pos2;
    f32 speed;
    f32 gravity;
    f32 speed2;
    f32 gravity2;
    f32 rate;
    f32 height;
    f32 time;
    s32 i;
    s32 j;
    s32 k;
    s32 steps;
    s32 steps2;

    HuPrcSleep(3);
    yoshisTropicalIslandEndingScene_KoopaStarScene();
    HuPrcSleep(3);
    LoadBackgroundIndex(0x3F);
    for (i = 0; i < 4; i++) {
        MBPlayerModelCreate(i, (void *) yoshisTropicalIslandEndingScene_KoopaCharMotTbl[GwPlayer[i].character]);
        GwPlayer[i].flags |= 2;
    }
    for (i = 0; i < 4; i++) {
        HuCharFaceMotionLoad(*GwPlayer[GwCommon.boardWork[i]].player_obj->omObj1->model, GwPlayer[GwCommon.boardWork[i]].character, 0);
        HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[i]].player_obj->coords, yoshisTropicalIslandEndingScene_KoopaPlayerPosTbl[i].x, yoshisTropicalIslandEndingScene_KoopaPlayerPosTbl[i].y, yoshisTropicalIslandEndingScene_KoopaPlayerPosTbl[i].z);
        MBVecDirGet(&GwPlayer[GwCommon.boardWork[i]].player_obj->coords, &yoshisTropicalIslandEndingScene_KoopaPlayerPosTbl[i + 4], &GwPlayer[GwCommon.boardWork[i]].player_obj->rot);
    }
    for (i = 0; i < 5; i++) {
        yoshisTropicalIslandEndingScene_ModelObj[i] = MBModelCreate(yoshisTropicalIslandEndingScene_KoopaGuestTbl[i].model, yoshisTropicalIslandEndingScene_KoopaGuestTbl[i].motions);
        HuVecCopy3F(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, &yoshisTropicalIslandEndingScene_KoopaGuestTbl[i].pos);
        MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, &Hu3DCameraCur->pos, &yoshisTropicalIslandEndingScene_ModelObj[i]->rot);
    }
    yoshisTropicalIslandEndingScene_ModelObj[1]->rot.x = 0.0f;
    yoshisTropicalIslandEndingScene_ModelObj[1]->rot.y = 0.0f;
    yoshisTropicalIslandEndingScene_ModelObj[1]->rot.z = 1.0f;
    yoshisTropicalIslandEndingScene_ModelObj[1]->xScale = yoshisTropicalIslandEndingScene_ModelObj[1]->yScale = yoshisTropicalIslandEndingScene_ModelObj[1]->zScale = 1.5f;
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[1], 3, 2);
    MBFlagCreate(*yoshisTropicalIslandEndingScene_ModelObj[3]->omObj1->model);
    Hu3DMotionSpeedSet(*yoshisTropicalIslandEndingScene_ModelObj[4]->omObj1->model, 2.0f);
    HuPrcSleep(3);
    SetFadeInTypeAndTime(0, 16);
    for (i = 0; i < 4; i++) {
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 1, 2);
    }
    for (j = 20; j < 101; j++) {
        rate = j * 0.01f;
        for (i = 0; i < 4; i++) {
            HuVecCopyXYZ(&from, yoshisTropicalIslandEndingScene_KoopaPlayerPosTbl[i].x, yoshisTropicalIslandEndingScene_KoopaPlayerPosTbl[i].y, yoshisTropicalIslandEndingScene_KoopaPlayerPosTbl[i].z);
            HuVecCopyXYZ(&to, yoshisTropicalIslandEndingScene_KoopaPlayerPosTbl[i + 8].x, yoshisTropicalIslandEndingScene_KoopaPlayerPosTbl[i + 8].y, yoshisTropicalIslandEndingScene_KoopaPlayerPosTbl[i + 8].z);
            HuVecCopyXYZ(&diff, to.x - from.x, to.y - from.y, to.z - from.z);
            HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[i]].player_obj->coords, rate * diff.x + from.x, rate * diff.y + from.y, rate * diff.z + from.z);
        }
        HuPrcSleep(0);
    }
    for (i = 0; i < 4; i++) {
        MBMotionShiftSet(GwPlayer[i].player_obj, 7, 0, 20, 2);
    }
    HuPrcSleep(50);
    for (i = 0; i < 4; i++) {
        MBMotionShiftSet(GwPlayer[i].player_obj, 2, 0, 8, 2);
        MBTweenTurnCreate(GwCommon.boardWork[i], &yoshisTropicalIslandEndingScene_KoopaPlayerPosTbl[i + 4], 8, NULL);
    }
    HuPrcSleep(8);
    yoshisTropicalIslandEndingScene_TaskObj[1] = omAddObj(0x600, 0, 0, -1, yoshisTropicalIslandEndingScene_KoopaDropMain);
    yoshisTropicalIslandEndingScene_DropWork[1].x = 0.0f;
    yoshisTropicalIslandEndingScene_DropWork[1].y = -4.5f;
    yoshisTropicalIslandEndingScene_DropWork[1].z = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj[1]->work[0] = 0;
    yoshisTropicalIslandEndingScene_TaskObj[1]->work[1] = 1;
    omSetTra(yoshisTropicalIslandEndingScene_TaskObj[1], 0.0f, 450.0f, 500.0f);
    omSetRot(yoshisTropicalIslandEndingScene_TaskObj[1], 0.0f, 450.0f, 500.0f);
    omSetSca(yoshisTropicalIslandEndingScene_TaskObj[1], 0.0f, -25.0f, 0.0f);
    for (j = 0; j < 26; j++) {
        height = j * 0.04f;
        rate = height * height;
        for (i = 0; i < 4; i++) {
            HuVecCopyXYZ(&from, yoshisTropicalIslandEndingScene_KoopaPlayerPosTbl[i + 8].x, yoshisTropicalIslandEndingScene_KoopaPlayerPosTbl[i + 8].y, yoshisTropicalIslandEndingScene_KoopaPlayerPosTbl[i + 8].z);
            HuVecCopyXYZ(&to, yoshisTropicalIslandEndingScene_KoopaPlayerPosTbl[i + 4].x, yoshisTropicalIslandEndingScene_KoopaPlayerPosTbl[i + 4].y, yoshisTropicalIslandEndingScene_KoopaPlayerPosTbl[i + 4].z);
            HuVecCopyXYZ(&diff, to.x - from.x, to.y - from.y, to.z - from.z);
            HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[i]].player_obj->coords, rate * diff.x + from.x, rate * diff.y + from.y, rate * diff.z + from.z);
        }
        HuPrcSleep(0);
    }
    while (yoshisTropicalIslandEndingScene_TaskObj[1]->work[0] == 0) {
        yoshisTropicalIslandEndingScene_DropWork[1].z += 1.0f;
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[1]->coords, yoshisTropicalIslandEndingScene_TaskObj[1]->trans.x, yoshisTropicalIslandEndingScene_TaskObj[1]->trans.y, yoshisTropicalIslandEndingScene_TaskObj[1]->trans.z);
        HuPrcSleep(0);
    }
    yoshisTropicalIslandEndingScene_ModelObj[1]->coords.y = 0.0f;
    for (i = 0; i < 4; i++) {
        yoshisTropicalIslandEndingScene_TaskObj2[i] = omAddObj(0x600, 0, 0, -1, yoshisTropicalIslandEndingScene_KoopaPlayerJumpInit);
        yoshisTropicalIslandEndingScene_TaskObj2[i]->work[0] = GwCommon.boardWork[i];
    }
    yoshisTropicalIslandEndingScene_DropWork[1].z = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj[1]->work[0] = 0;
    omSetTra(yoshisTropicalIslandEndingScene_TaskObj[1], 0.0f, 0.0f, 500.0f);
    omSetRot(yoshisTropicalIslandEndingScene_TaskObj[1], 0.0f, 0.0f, 500.0f);
    omSetSca(yoshisTropicalIslandEndingScene_TaskObj[1], 0.0f, 40.0f, 0.0f);
    ResetModelHeight(yoshisTropicalIslandEndingScene_TaskObj[1]);
    MBCameraPos3DGet(&a2);
    a2.y -= 1.0f;
    b2.x = a2.x;
    b2.y = a2.y;
    HuGfxFrameBufferNumSet(2);
    MBBackTPLvlSet(0xC0);
    Hu3DBackClearSet(0);
    for (i = 0; i < 4; i++) {
        MBMotionShiftSet(GwPlayer[i].player_obj, 8, 0, 20, 0);
    }
    while (yoshisTropicalIslandEndingScene_TaskObj[1]->work[0] == 0) {
        HuPrcSleep(0);
        yoshisTropicalIslandEndingScene_DropWork[1].z += 1.0f;
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[1]->coords, yoshisTropicalIslandEndingScene_TaskObj[1]->trans.x, yoshisTropicalIslandEndingScene_TaskObj[1]->trans.y, yoshisTropicalIslandEndingScene_TaskObj[1]->trans.z);
        MBCameraPos2DSet(&a2);
        a2.y -= 1.0f;
    }
    MBCameraPos2DSet(&b2);
    yoshisTropicalIslandEndingScene_ModelObj[1]->coords.y = 0.0f;
    yoshisTropicalIslandEndingScene_TaskObj[1]->scale.y = 20.0f;
    for (i = 0; i < 4; i++) {
        GwPlayer[i].player_obj->height = 0.0f;
        GwPlayer[i].player_obj->velY = 7.5f;
    }
    b2.x = a2.x;
    b2.y = a2.y;
    while (yoshisTropicalIslandEndingScene_TaskObj[1]->work[0] == 0) {
        HuPrcSleep(0);
        yoshisTropicalIslandEndingScene_DropWork[1].z += 1.0f;
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[1]->coords, yoshisTropicalIslandEndingScene_TaskObj[1]->trans.x, yoshisTropicalIslandEndingScene_TaskObj[1]->trans.y, yoshisTropicalIslandEndingScene_TaskObj[1]->trans.z);
        MBCameraPos2DSet(&a2);
        a2.y -= 1.0f;
    }
    MBCameraPos2DSet(&b2);
    yoshisTropicalIslandEndingScene_ModelObj[1]->coords.y = 0.0f;
    MBBackTPLvlSet(0xFF);
    Hu3DBackClearSet(1);
    for (i = 0; i < 4; i++) {
        MBMotionShiftSet(GwPlayer[i].player_obj, -1, 0, 20, 2);
        MBTweenTurnCreate(GwCommon.boardWork[i], &yoshisTropicalIslandEndingScene_ModelObj[1]->coords, 20, NULL);
    }
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj[1]);
    yoshisTropicalIslandEndingScene_TaskObj[1] = NULL;
    for (i = 0; i < 4; i++) {
        omDelObj(yoshisTropicalIslandEndingScene_TaskObj2[i]);
        yoshisTropicalIslandEndingScene_TaskObj2[i] = NULL;
    }
    HuPrcSleep(3);
    HuGfxFrameBufferNumSet(3);
    HuPrcSleep(27);
    speed = 50.0f;
    gravity = -3.5f;
    HuVecCopy3F(&from1, &GwPlayer[GwCommon.boardWork[0]].player_obj->coords);
    HuVecCopyXYZ(&to1, 0.0f, 225.0f, 500.0f);
    HuVecCopyXYZ(&diff1, to1.x - from1.x, to1.y - from1.y, to1.z - from1.z);
    height = kmc_sqrtf(speed * speed - gravity * 2.0f * (from1.y - to1.y));
    steps = (-speed - height) / gravity;
    MBMotionShiftSet(GwPlayer[GwCommon.boardWork[0]].player_obj, 4, 0, 20, 0);
    for (k = 0; k <= steps; k++) {
        f32 ratio;

        time = k;
        ratio = time / steps;
        pos1.x = ratio * diff1.x + from1.x;
        pos1.y = from1.y;
        pos1.z = ratio * diff1.z + from1.z;
        HuVecCopy3F(&GwPlayer[GwCommon.boardWork[0]].player_obj->coords, &pos1);
        GwPlayer[GwCommon.boardWork[0]].player_obj->height = (gravity * 0.5f * time + speed) * time + from1.y;
        HuPrcSleep(0);
    }
    HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[0]].player_obj->coords, 0.0f, 225.0f, 500.0f);
    GwPlayer[GwCommon.boardWork[0]].player_obj->height = 0.0f;
    MBTweenTurnCreate(GwCommon.boardWork[0], &Hu3DCameraCur->pos, 8, NULL);
    MBModelMotionWait(GwPlayer[GwCommon.boardWork[0]].player_obj);
    MBMotionShiftSet(GwPlayer[GwCommon.boardWork[0]].player_obj, -1, 0, 20, 2);
    HuPrcSleep(20);
    MBMotionShiftSet(GwPlayer[GwCommon.boardWork[0]].player_obj, 5, 0, 20, 0);
    MBModelMotionWait(GwPlayer[GwCommon.boardWork[0]].player_obj);
    MBMotionShiftSet(GwPlayer[GwCommon.boardWork[0]].player_obj, -1, 0, 20, 2);
    for (k = 0; k < 5; k++) {
        MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 8, yoshisTropicalIslandEndingScene_ModelObj[k]);
    }
    MBTweenTurnCreate(0, &yoshisTropicalIslandEndingScene_KoopaGuestGoalTbl[3].pos, 8, yoshisTropicalIslandEndingScene_ModelObj[3]);
    MBMotionSet(yoshisTropicalIslandEndingScene_ModelObj[3], 0, 2);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_KoopaGuestGoalTbl[3].pos, 30, yoshisTropicalIslandEndingScene_ModelObj[3]);
    MBTweenTurnCreate(0, &yoshisTropicalIslandEndingScene_KoopaGuestGoalTbl[2].pos, 8, yoshisTropicalIslandEndingScene_ModelObj[2]);
    MBMotionSet(yoshisTropicalIslandEndingScene_ModelObj[2], 0, 2);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_KoopaGuestGoalTbl[2].pos, 30, yoshisTropicalIslandEndingScene_ModelObj[2]);
    HuVecCopy3F(&yoshisTropicalIslandEndingScene_ModelObj[4]->coords, &yoshisTropicalIslandEndingScene_KoopaGuestGoalTbl[4].pos);
    yoshisTropicalIslandEndingScene_TaskObj[14] = yoshisTropicalIslandEndingScene_KoopaTeresaCreate(4, yoshisTropicalIslandEndingScene_KoopaGuestGoalTbl[4].pos.y, 0.0f);
    yoshisTropicalIslandEndingScene_TaskObj[14]->work[0] = 4;
    HuPrcSleep(30);
    for (i = 0; i < 5; i++) {
        MBTweenTurnCreate(0, &Hu3DCameraCur->pos, 16, yoshisTropicalIslandEndingScene_ModelObj[i]);
    }
    MBMotionShiftSet(yoshisTropicalIslandEndingScene_ModelObj[3], -1, 0, 20, 2);
    MBMotionShiftSet(yoshisTropicalIslandEndingScene_ModelObj[2], -1, 0, 20, 2);
    speed2 = 10.0f;
    gravity2 = -1.75f;
    HuVecCopy3F(&from2, &GwPlayer[GwCommon.boardWork[0]].player_obj->coords);
    HuVecCopyXYZ(&to2, 0.0f, 0.0f, 750.0f);
    steps2 = (-speed2 - kmc_sqrtf(speed2 * speed2 - gravity2 * 2.0f * (from2.y - to2.y))) / gravity2;
    HuVecCopyXYZ(&diff2, to2.x - from2.x, to2.y - from2.y, to2.z - from2.z);
    MBVecDirGet(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &yoshisTropicalIslandEndingScene_KoopaGuestTbl[0].pos, &yoshisTropicalIslandEndingScene_ModelObj[0]->rot);
    yoshisTropicalIslandEndingScene_Trail[0] = MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj[0], 1);
    for (k = 0; k < 4; k++) {
        MBTweenTurnCreate(k, &yoshisTropicalIslandEndingScene_KoopaGuestTbl[0].pos, 20, NULL);
    }
    HuPrcSleep(20);
    MBTweenMoveCreate(0, &yoshisTropicalIslandEndingScene_KoopaGuestGoalTbl[0].pos, 90, yoshisTropicalIslandEndingScene_ModelObj[0]);
    for (k = 0; k < 90; k++) {
        MBVecDirGet(&GwPlayer[0].player_obj->coords, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &GwPlayer[0].player_obj->rot);
        MBVecDirGet(&GwPlayer[1].player_obj->coords, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &GwPlayer[1].player_obj->rot);
        MBVecDirGet(&GwPlayer[2].player_obj->coords, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &GwPlayer[2].player_obj->rot);
        MBVecDirGet(&GwPlayer[3].player_obj->coords, &yoshisTropicalIslandEndingScene_ModelObj[0]->coords, &GwPlayer[3].player_obj->rot);
        HuPrcSleep(0);
    }
    yoshisTropicalIslandEndingScene_TaskObj[13] = yoshisTropicalIslandEndingScene_KoopaStarFloatCreate(0);
    for (k = 1; k < 4; k++) {
        MBTweenTurnCreate(GwCommon.boardWork[k], &Hu3DCameraCur->pos, 20, NULL);
    }
    HuPrcSleep(20);
    MBMotionShiftSet(GwPlayer[GwCommon.boardWork[0]].player_obj, 4, 0, 20, 0);
    for (k = 0; k <= steps2; k++) {
        f32 ratio;

        time = k;
        ratio = time / steps2;
        pos2.x = ratio * diff2.x + from2.x;
        pos2.y = 0.0f;
        pos2.z = ratio * diff2.z + from2.z;
        HuVecCopy3F(&GwPlayer[GwCommon.boardWork[0]].player_obj->coords, &pos2);
        GwPlayer[GwCommon.boardWork[0]].player_obj->height = (gravity2 * 0.5f * time + speed2) * time + from2.y;
        HuPrcSleep(0);
    }
    HuVecCopyXYZ(&GwPlayer[GwCommon.boardWork[0]].player_obj->coords, 0.0f, 0.0f, 750.0f);
    GwPlayer[GwCommon.boardWork[0]].player_obj->height = 0.0f;
    MBModelMotionWait(GwPlayer[GwCommon.boardWork[0]].player_obj);
    MBMotionShiftSet(GwPlayer[GwCommon.boardWork[0]].player_obj, -1, 0, 20, 2);
    HuPrcSleep(20);
    MBMotionShiftSet(GwPlayer[GwCommon.boardWork[0]].player_obj, 6, 0, 20, 0);
}

void yoshisTropicalIslandEndingScene_KoopaStarSwing(omObjData* obj) {

    obj->rot.x = obj->rot.x + 5.0f;
    
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
    
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.x = sinf((obj->rot.x * 0.017453292519943295)) * 0.2f;
    yoshisTropicalIslandEndingScene_ModelObj[0]->rot.z = 1.0f;
}

// Moves the small stars around the star.
void yoshisTropicalIslandEndingScene_KoopaStarRing(omObjData *obj) {
    s32 count = yoshisTropicalIslandEndingScene_StarNumTbl[GwSystem.unk_00];
    f32 angle;
    s32 i;

    for (i = 0; i < obj->trans.y; i++) {
        angle = (360 / count) * i;
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, sinf((angle + obj->rot.y) * 0.017453292519943295) * obj->trans.x + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y, cosf((angle + obj->rot.y) * 0.017453292519943295) * obj->trans.x + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->xScale, obj->scale.x, obj->scale.x, obj->scale.x);
        Hu3DModelCameraSet(*yoshisTropicalIslandEndingScene_ModelObj[i]->omObj1->model, 2);
    }
    obj->rot.y -= 2.0f;
    if (obj->rot.y <= 0.0f) {
        obj->rot.y += 360.0f;
    }
    obj->work[0]++;
}

// The star flies into the volcano.
void yoshisTropicalIslandEndingScene_KoopaStarDive(omObjData *obj) {
    Vec3f to;
    Vec3f diff;
    f32 time = obj->rot.x;
    f32 rate;


    if (time > 1.0f) {
        time = 1.0f;
    }
    rate = 1.0f - time;
    rate = rate * (rate * rate * rate);
    HuVecCopy3F(&to, &yoshisTropicalIslandEndingScene_ModelObj[14]->coords);
    HuVecCopyXYZ(&diff, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x - to.x, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y - to.y, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z + 1000.0f - to.z);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, rate * diff.x + to.x, rate * diff.y + to.y, (1.0f - time) * diff.z + to.z);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->xScale, (rate * 0.9f + 0.1f) * 6.0f, (rate * 0.9f + 0.1f) * 6.0f, (rate * 0.9f + 0.1f) * 6.0f);
    obj->rot.x = time + 0.03f;
    if (obj->rot.x > 1.0f) {
        obj->work[0] = 0;
        obj->rot.x = 1.0f;
    }
}

void yoshisTropicalIslandEndingScene_KoopaStarDiveInit(omObjData* obj) {
    obj->func_ptr = &yoshisTropicalIslandEndingScene_KoopaStarDive;
    obj->trans.x = obj->trans.y = obj->trans.z = obj->rot.x =
        obj->rot.y = obj->rot.z = 0.0f;
    
    obj->work[0] = 1;
}

// The star flies away in one big turn.
void yoshisTropicalIslandEndingScene_KoopaStarLeave(omObjData *obj) {
    Vec3f from;
    Vec3f to;
    Vec3f pos;
    Vec3f offset;
    f32 time = obj->rot.x;
    f32 rate;
    f32 angle;
    f32 dx;
    f32 dz;

    if (time > 1.0f) {
        time = 1.0f;
    }
    rate = time * time;
    angle = rate * 360.0f;
    dx = sindf(angle);
    dz = cosdf(angle);
    HuVecCopy3F(&from, &yoshisTropicalIslandEndingScene_ModelObj[14]->coords);
    HuVecCopyXYZ(&offset, 2500.0f, 1000.0f, -2500.0f);
    HuVecCopyXYZ(&to, from.x + offset.x, from.y + offset.y, from.z + offset.z);
    HuVecCopyXYZ(&pos, rate * (dx * 1000.0f + offset.x) + from.x, rate * offset.y + from.y, rate * (dz * -1000.0f + offset.z) + from.z);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, pos.x, pos.y, pos.z);
    obj->rot.x = time + 0.03f;
}

void yoshisTropicalIslandEndingScene_KoopaStarLeaveInit(omObjData* obj) {
    obj->func_ptr = &yoshisTropicalIslandEndingScene_KoopaStarLeave;
    obj->trans.x = obj->trans.y = obj->trans.z = obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    obj->work[0] = 1;
}

// Breaks the volcano into pieces.
void yoshisTropicalIslandEndingScene_VolcanoExplode(omObjData* obj) {
    Hu3DExplodeSpinAngle = obj->rot.x;
    
    if (obj->rot.y > 1.0f) {
        Hu3DModelAttrChange(*yoshisTropicalIslandEndingScene_VolcanoObj->omObj1->model, 4, 4);
        return;
    }
    
    Hu3DModelExplodeSet(*yoshisTropicalIslandEndingScene_VolcanoObj->omObj1->model, obj->rot.y, obj->rot.z, 2);
    obj->rot.x += 39.0f;
    
    if (obj->rot.x > 360.0f) {
        obj->rot.x -= 360.0f;
    }
    obj->rot.y += 0.05f;
    obj->rot.z = (10.0f - obj->rot.z) / 30.0f + obj->rot.z;
}

void yoshisTropicalIslandEndingScene_VolcanoExplodeInit(omObjData* obj) {
    obj->func_ptr = &yoshisTropicalIslandEndingScene_VolcanoExplode;
    HmfModelObjAttrSet(*yoshisTropicalIslandEndingScene_VolcanoObj->omObj1->model, 0x22000, 0x20000);
    Hu3DModelRemakeStatic(*yoshisTropicalIslandEndingScene_VolcanoObj->omObj1->model);
    Hu3DModelVtxBufferCopy(*yoshisTropicalIslandEndingScene_VolcanoObj->omObj1->model);
    obj->rot.x = obj->rot.y = 0.0f;
    obj->rot.z = 1.0f;
}

void HuMtxMulVecF(Matrix4f mf, Vec3f* src, Vec3f* dest);

// Turns the model by 33 degrees in every frame.
void yoshisTropicalIslandEndingScene_KoopaFlyTurn(omObjData *obj) {
    f32 matrix[4][4];
    Vec3f dir;
    Vec3f newDir;
    f32 angle;
    f32 nextAngle;

    angle = obj->rot.x;
    HuMtxRotYF(matrix, angle);
    HuVecCopy3F(&dir, yoshisTropicalIslandEndingScene_ModelObj13.obj15 + 0x18);
    HuMtxMulVecF((f32 (*)[4]) matrix, &dir, &newDir);
    HuVecCopy3F(yoshisTropicalIslandEndingScene_ModelObj13.obj15 + 0x18, &newDir);
    nextAngle = angle + 33.0f;
    if (nextAngle > 360.0f) {
        nextAngle -= 360.0f;
    }
    obj->rot.x = nextAngle;
}

void yoshisTropicalIslandEndingScene_KoopaFlyTurnInit(omObjData* obj) {
    obj->func_ptr = &yoshisTropicalIslandEndingScene_KoopaFlyTurn;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
}

void MBBackScaleProcKill(void);
s32 Hu3DHookFuncCreate(s32 attr, void (*hook)(Gfx **, s32, s32), u8 mode);
void Hu3DModelColorSet(s16 modelId, u8 r, u8 g, u8 b, u8 a);

// First scene of Bowser's Magma Mountain: the star.
void yoshisTropicalIslandEndingScene_KoopaStarScene(void) {
    Vec3f a;
    Vec3f b;
    Vec3f c;
    EndingCamera *cam0 = &yoshisTropicalIslandEndingScene_KoopaCamera[0];
    EndingCamera *cam1 = &yoshisTropicalIslandEndingScene_KoopaCamera[1];
    s32 count = yoshisTropicalIslandEndingScene_StarNumTbl[GwSystem.unk_00];
    f32 radius = yoshisTropicalIslandEndingScene_StarRadiusTbl[yoshisTropicalIslandEndingScene_BoardNo];
    omObjData *obj;
    f32 angle;
    f32 rate;
    f32 value;
    f32 scale;
    s32 layer;
    s32 i;

    for (i = 0; i < count; i++) {
        yoshisTropicalIslandEndingScene_ModelObj[i] = MBModelCreate(0x25, NULL);
        angle = 360 / count * i * 0.017453292519943295;
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, sinf(angle) * radius + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y, cosf(angle) * radius + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z);
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[i]->coords, yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo], yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo], yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo]);
        Hu3DModelCameraSet(*yoshisTropicalIslandEndingScene_ModelObj[i]->omObj1->model, 2);
        yoshisTropicalIslandEndingScene_Trail[i] = MBTrailCreate(yoshisTropicalIslandEndingScene_ModelObj[i], 1);
        Hu3DModelCameraSet(*yoshisTropicalIslandEndingScene_Trail[i]->obj->omObj1->model, 2);
    }
    obj = omAddObj(0x7FDA, 0, 0, -1, yoshisTropicalIslandEndingScene_KoopaStarRing);
    obj->rot.y = 0.0f;
    obj->trans.x = radius;
    obj->trans.y = count;
    obj->scale.x = yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo];
    obj->work[0] = 0;
    LoadBackgroundIndex(0x41);
    yoshisTropicalIslandEndingScene_ModelObj[14] = MBModelCreate(0x35, NULL);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[14]->coords, 0.0f, 4.0f, -1300.0f);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[14]->rot, 0.0f, 0.0f, 1.0f);
    Hu3DModelCameraSet(*yoshisTropicalIslandEndingScene_ModelObj[14]->omObj1->model, 1);
    yoshisTropicalIslandEndingScene_ModelObj[15] = MBModelCreate(6, yoshisTropicalIslandEndingScene_KoopaMotTbl);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[15]->coords, 0.0f, 0.0f, -1200.0f);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[15]->rot, 0.0f, 0.0f, 1.0f);
    Hu3DModelCameraSet(*yoshisTropicalIslandEndingScene_ModelObj[15]->omObj1->model, 1);
    Hu3DModelCameraSet(*yoshisTropicalIslandEndingScene_ModelObj[15]->omObj2->model, 1);
    MBBackScaleProcKill();
    InitCameras(2);
    CameraViewportSet(0, &yoshisTropicalIslandEndingScene_KoopaViewScale, &yoshisTropicalIslandEndingScene_KoopaViewTrans);
    CameraViewportSet(1, &yoshisTropicalIslandEndingScene_KoopaViewScale, &yoshisTropicalIslandEndingScene_KoopaViewTrans);
    layer = Hu3DHookFuncCreate(0, yoshisTropicalIslandEndingScene_ZClearHook, 0);
    Hu3DModelCameraSet(layer, 2);
    yoshisTropicalIslandEndingScene_TaskObj[0] = omAddObj(0x600, 0, 0, -1, yoshisTropicalIslandEndingScene_KoopaCameraMain);
    HuVecCopyXYZ(&cam0->pos, 0.0f, 9000.0f, 7000.0f);
    HuVecCopyXYZ(&cam0->at, 0.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&cam0->up, 0.0f, 1.0f, 0.0f);
    HuVecCopyXYZ(&cam0->pad_24, 0.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&cam1->pos, 0.0f, 9000.0f, 7000.0f);
    HuVecCopyXYZ(&cam1->at, 0.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&cam1->up, 0.0f, 1.0f, 0.0f);
    HuVecCopyXYZ(&cam1->pad_24, 0.0f, 0.0f, 0.0f);
    WipeColorSet(255, 255, 255);
    SetFadeInTypeAndTime(2, 24);
    PlaySound(72);
    HuPrcSleep(54);
    for (; radius >= 350.0f; radius -= 10.0f) {
        obj->trans.x = radius;
        if (radius - 10.0f < 350.0f) {
            PlaySound(0x78);
            WipeColorSet(255, 255, 255);
            InitFadeOut(0, 0);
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
    Hu3DModelCameraSet(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, 2);
    Hu3DModelColorSet(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, 255, 255, 255, 255);
    scale = yoshisTropicalIslandEndingScene_StarScaleTbl[yoshisTropicalIslandEndingScene_BoardNo] * 2;
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->xScale, scale, scale, scale);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z);
    Hu3DModelCameraSet(*yoshisTropicalIslandEndingScene_Trail[0]->obj->omObj1->model, 2);
    omDelObj(obj);
    obj = omAddObj(0x600, 0, 0, -1, yoshisTropicalIslandEndingScene_KoopaStarSwing);
    obj->rot.x = 0.0f;
    HuPrcSleep(5);
    SetFadeInTypeAndTime(0, 16);
    HuPrcSleep(16);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[15], 1, 0);
    MBModelMotionWait(yoshisTropicalIslandEndingScene_ModelObj[15]);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[15], -1, 2);
    for (i = 248; i >= 0; i -= 4) {
        Hu3DModelColorSet(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, i, i, i, 255);
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    PlayMusic(2);
    HuVecCopyXYZ(&a, 0.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&b, 0.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&c, 0.0f, 0.0f, 500.0f);
    for (i = 0; i < 61; i++) {
        rate = i * 0.033f;
        if (rate > 2.0f) {
            rate = 2.0f;
        }
        HuPrcSleep(0);
        if (rate <= 1.0f) {
            value = rate * rate;
        } else {
            value = -(rate - 2.0f) * (rate - 2.0f) + 2.0f;
        }
        HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[0]->coords, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].x, yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].y, value * 100.0f * 5.0f + yoshisTropicalIslandEndingScene_StarCenterTbl[yoshisTropicalIslandEndingScene_BoardNo].z);
    }
    HuPrcSleep(30);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[15], 2, 0);
    MBBackTPLvlSet(0x40);
    Hu3DBackClearSet(0);
    for (i = 0; i < 253; i += 4) {
        Hu3DModelColorSet(*yoshisTropicalIslandEndingScene_ModelObj[0]->omObj1->model, i, 0, 0, 255);
        HuPrcVSleep();
    }
    MBModelMotionWait(yoshisTropicalIslandEndingScene_ModelObj[15]);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[15], -1, 0);
    HuPrcSleep(5);
    MBMotionShiftSetQuick(yoshisTropicalIslandEndingScene_ModelObj[15], 2, 0);
    yoshisTropicalIslandEndingScene_TaskObj[1] = omAddObj(0x600, 0, 0, -1, yoshisTropicalIslandEndingScene_KoopaStarDiveInit);
    yoshisTropicalIslandEndingScene_TaskObj[1]->work[0] = 1;
    HuPrcSleep(5);
    yoshisTropicalIslandEndingScene_ModelObj[13] = MBModelCreate(0x56, NULL);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[13]->coords, yoshisTropicalIslandEndingScene_ModelObj[14]->coords.x, yoshisTropicalIslandEndingScene_ModelObj[14]->coords.y + 400.0f, yoshisTropicalIslandEndingScene_ModelObj[14]->coords.z);
    HuVecCopyXYZ(&yoshisTropicalIslandEndingScene_ModelObj[13]->rot, 0.0f, 0.0f, 1.0f);
    Hu3DModelCameraSet(*yoshisTropicalIslandEndingScene_ModelObj[13]->omObj1->model, 1);
    while (yoshisTropicalIslandEndingScene_TaskObj[1]->work[0] != 0) {
        HuPrcSleep(0);
    }
    omDelObj(yoshisTropicalIslandEndingScene_TaskObj[1]);
    yoshisTropicalIslandEndingScene_TaskObj[1] = NULL;
    yoshisTropicalIslandEndingScene_TaskObj[1] = omAddObj(0x600, 0, 0, -1, yoshisTropicalIslandEndingScene_KoopaStarLeaveInit);
    MBModelDispOff(yoshisTropicalIslandEndingScene_ModelObj[13]);
    yoshisTropicalIslandEndingScene_TaskObj[3] = omAddObj(0x600, 0, 0, -1, yoshisTropicalIslandEndingScene_VolcanoExplodeInit);
    yoshisTropicalIslandEndingScene_TaskObj[4] = omAddObj(0x600, 0, 0, -1, yoshisTropicalIslandEndingScene_KoopaFlyTurnInit);
    MBModelVelYZSet(yoshisTropicalIslandEndingScene_ModelObj[15], 80.0f, -3.5f);
    HuPrcSleep(10);
    InitFadeOut(0, 16);
    HuPrcSleep(16);
    InitCameras(1);
    MBBackTPLvlSet(0xFF);
    Hu3DBackClearSet(1);
    Hu3DModelKill(layer);
    omDelObj(obj);
    MBTrailStop(yoshisTropicalIslandEndingScene_Trail[0]);
    yoshisTropicalIslandEndingScene_Trail[0] = NULL;
    HuPrcSleep(4);
    MBBackKill();
    yoshisTropicalIslandEndingScene_SlotKillAll();
}
