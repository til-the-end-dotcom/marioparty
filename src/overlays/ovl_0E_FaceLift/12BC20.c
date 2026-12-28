// Face Lift, a minigame for four players: the face of Bowser in the middle is pulled into a shape, and each player pulls six points of an own face to
// make the same shape, A to pull and B to let a point go back.
// After 30 seconds the scores show how close each face is. The best one gets 10 coins if the score is 50 or more.
// Mario Party 2 has it as ovl_21_FaceLift.
#include "common.h"
#include "FaceLift.h"

extern const char faceLift_Name5[];
extern const char faceLift_Name4[];
extern const char faceLift_Name3[];
extern const char faceLift_Name2[];
extern const char faceLift_Name1[];
extern const char faceLift_Name0[];

u16 faceLift_IsExit = 0;
u16 faceLift_IsResult = 0;
s16 faceLift_LightKind = 0;

Vec faceLift_ViewScale[] = {
    { 320.0f, 240.0f, 511.0f },
    { 320.0f, 240.0f, 511.0f },
    { 320.0f, 240.0f, 511.0f },
    { 320.0f, 240.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
};

Vec faceLift_ViewCenter[] = {
    { 320.0f, 240.0f, 511.0f },
    { 960.0f, 240.0f, 511.0f },
    { 320.0f, 720.0f, 511.0f },
    { 960.0f, 720.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
};

RectF faceLift_ScissorRects[] = {
    { 0.0f, 0.0f, 160.0f, 120.0f },
    { 160.0f, 0.0f, 320.0f, 120.0f },
    { 0.0f, 120.0f, 160.0f, 240.0f },
    { 160.0f, 120.0f, 320.0f, 240.0f },
};

Vec4f faceLift_ScissorFull = { 0.0f, 0.0f, 320.0f, 240.0f };

s16 faceLift_ScreenPos[][2] = {
    { 0 },
    { 160, 0 },
    { 0, 120 },
    { 160, 120 },
};

FacePoint faceLift_Points[] = { // the six points that can be pulled, and two more that follow points 2 and 3
    { -39.0f, 19.0f, 0, 0, -65.0f, 48.0f, -33.0f, 7.0f, 0, 0, NULL, 40.0f },
    { 39.0f, 19.0f, 0, 0, 33.0f, 51.0f, 67.0f, 9.0f, 0, 0, NULL, 40.0f },
};

FacePointX faceLift_PointsFrom2 = { // entries 2 and 3 of Points
    -45.0f,
    {
        0xC1, 0x98, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0xC2, 0xA8, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0xC2,
        0x10, 0x00, 0x00, 0xC2, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x42, 0x20,
        0x00, 0x00,
    },
    45.0f,
    {
        0xC1, 0x98, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x42, 0x10, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x42,
        0xA8, 0x00, 0x00, 0xC2, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x42, 0x20,
        0x00, 0x00,
    },
    0.0f,
};

f32 faceLift_Point4Y = -24.0f; // y of entry 4 of Points
s16 faceLift_Point4Part = 1; // partNo of entry 4 of Points

f32 faceLift_Point4Rest[] = { // the rest of entry 4 and the next entries of Points
    -22.0f, 6.0f, 22.0f, -44.0f, 0.0f, 0.0f, 28.0f, 0.0f, -61.0f, 0.0f, -26.0f, -42.0f, 26.0f, -82.0f, 0.0f,
    0.0f, 80.0f, -45.0f, -19.0f,
};

f32 faceLift_Point6Rest[] = { // the rest of entry 6 and entry 7 of Points
    0.0f, -74.0f, 2.0f, -36.0f, -52.0f, 0.0f, 0.0f, 28.0f, 45.0f, -19.0f, 0.0f, 30.0f, 2.0f, 84.0f, -52.0f,
    0.0f, 0.0f, 28.0f,
};

ShapePoint faceLift_Shapes[][6] = { // places of the points for each shape
    {
        { -65.0f, 48.0f },
        { 67.0f, 51.0f },
        { -84.0f, 2.0f },
        { 84.0f, 2.0f },
        { 0.0f, -24.0f },
        { 0.0f, -82.0f },
    },
    {
        { -39.0f, 7.0f },
        { 39.0f, 9.0f },
        { -45.0f, -52.0f },
        { 45.0f, -52.0f },
        { 0.0f, -44.0f },
        { 0.0f, -55.0f },
    },
    {
        { -65.0f, 7.0f },
        { 67.0f, 9.0f },
        { -84.0f, -52.0f },
        { 84.0f, -52.0f },
        { 0.0f, -44.0f },
        { 0.0f, -61.0f },
    },
    {
        { -65.0f, 7.0f },
        { 67.0f, 9.0f },
        { -45.0f, -19.0f },
        { 45.0f, -19.0f },
        { 0.0f, -44.0f },
        { 0.0f, -61.0f },
    },
    {
        { -65.0f, 48.0f },
        { 67.0f, 51.0f },
        { -36.0f, -19.0f },
        { 36.0f, -19.0f },
        { 0.0f, 6.0f },
        { 0.0f, -82.0f },
    },
    {
        { -65.0f, 7.0f },
        { 67.0f, 9.0f },
        { -45.0f, -19.0f },
        { 45.0f, -19.0f },
        { -1.0f, -13.0f },
        { 0.0f, -61.0f },
    },
    {
        { -33.0f, 7.0f },
        { 33.0f, 9.0f },
        { -36.0f, -52.0f },
        { 36.0f, -52.0f },
        { 0.0f, -24.0f },
        { 0.0f, -82.0f },
    },
    {
        { -33.0f, 48.0f },
        { 33.0f, 51.0f },
        { -76.0f, -52.0f },
        { 72.0f, -52.0f },
        { 0.0f, -24.0f },
        { 0.0f, -82.0f },
    },
};

s32 faceLift_LightFiles[] = { 33, 34, 35 };

s32 faceLift_HandFiles[] = { // the hand of each character, then the names of the characters, which are not used
    0x200005, 0x200006, 0x200007, 0x200008, 0x200009, 0x20000A, (s32) faceLift_Name0,
    (s32) faceLift_Name1, (s32) faceLift_Name2, (s32) faceLift_Name3, (s32) faceLift_Name4,
    (s32) faceLift_Name5,
};

// Starts the minigame.
void faceLift_OvlEntry(void) {
    omObjData *obj;
    s32 i;

    InitCameras(5);
    Hu3DAnimInit(1);
    HmfSprInit(70);
    omInitObjMan(101, 0);
    omSysObjInit();
    obj = omAddObj(0x7FDA, 0, 0, -1, faceLift_CameraMain);
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omAddObj(10000, 0, 0, -1, faceLift_GameExit);
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 2200.0f;
    Center.x = Center.y = Center.z = CRot.x;
    for (i = 0; i < FACE_NUM; i++) {
        Hu3DCamSetPerspective(i, 5.0f, 100.0f, 3000.0f);
        CameraViewportSet(i, &faceLift_ViewScale[i], &faceLift_ViewCenter[i]);
        CameraScissorSet(i, &faceLift_ScissorRects[i]);
    }
    faceLift_CameraMain(obj);
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 120, 120, 120);
    HmfLightColorSet(1, 64, 64, 96);
    HmfLightDirSet(1, -100.0f, 100.0f, 100.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightColorSet(3, 0, 0, 0);
    faceLift_ShapeObj = omAddObj(1000, 0, 0, -1, faceLift_ShapeInit);
    obj = omAddObj(2000, 10, 1, -1, faceLift_ModelFaceInit);
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    obj = omAddObj(5000, 0, 0, -1, faceLift_BackgroundInit);
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    faceLift_DigitsLoad();
    for (i = 0; i < PLAYER_NUM; i++) {
        faceLift_ScoreGroups[i] = faceLift_ScoreCreate(faceLift_ScorePos[i * 2], faceLift_ScorePos[i * 2 + 1]);
        faceLift_ScoreHide(faceLift_ScoreGroups[i]);
    }
    faceLift_IsBowserGame = _CheckFlag(FLAG_BOWSER_GAME);
    faceLift_IsIsland = _CheckFlag(FLAG_ISLAND);
    GMesPreload(faceLift_Letters, 0);
    GMesPreload(faceLift_Letters, 1);
    faceLift_State = FACE_STATE_INIT;
    for (i = 0; i < PLAYER_NUM; i++) {
        faceLift_ComLevels[i] = GwPlayer[i].cpu_difficulty;
    }
    if (faceLift_IsBowserGame != 0) {
        for (i = 0; i < PLAYER_NUM; i++) {
            faceLift_ComLevels[i] = (rand8() & 1) ? 3 : 2;
        }
    }
}

// The face of a player.
void faceLift_FaceMain(omObjData *obj) {
    FaceWork *work = obj->data = HuMemAllocTag(sizeof(FaceWork), OM_OBJ_TAG);
    s16 no = obj->work[0];
    Vec2f pos;
    s16 sprite;
    s16 i;

    obj->work[2] = 0;
    obj->work[1] = 0;
    faceLift_FaceLoad(obj, no);
    sprite = InitSprite(faceLift_HandFiles[GwPlayer[no].character]);
    work->sprite = InitEspriteSlot(sprite, 0, 1);
    espDispOff(work->sprite);
    work->cursor.x = work->cursor.y = work->cursor.z = 0.0f;
    Convert3DTo2D(no, &work->cursor, &pos);
    pos.x = pos.x / 2.0f + faceLift_ScreenPos[no][0];
    pos.y = pos.y / 2.0f + faceLift_ScreenPos[no][1];
    SetBasicSpritePos(work->sprite, pos.x, pos.y);
    for (i = 0; i < 6; i++) {
        work->returning[i] = 0;
        work->point[i].x = faceLift_Points[i].x;
        work->point[i].y = faceLift_Points[i].y;
        work->point[i].z = 0.0f;
    }
    work->holding = 0;
    work->pointNo = 0;
    faceLift_ComPlan(work, faceLift_ComRanges[faceLift_ComLevels[no]]);
    work->tries = 0;
    obj->func_ptr = faceLift_FaceStep;
}

// Decides where a computer player pulls the points to, and in which order.
void faceLift_ComPlan(FaceWork *work, f32 range) {
    s16 i;
    s32 k;
    s16 swap;

    ((ComPlanWork *) work)->mode = ((ComPlanWork *) work)->orderNo = 0;
    for (i = 0; i < 6; i++) {
        ((ComPlanWork *) work)->order[i] = i;
        ((ComPlanWork *) work)->goal[i][0] = faceLift_Shapes[0][(faceLift_ShapeNo * 6) + i].x + (((rand8() * range) / 256.0f) - (range / 2.0f));
        ((ComPlanWork *) work)->goal[i][1] = faceLift_Shapes[0][(faceLift_ShapeNo * 6) + i].y + (((rand8() * range) / 256.0f) - (range / 2.0f));
        if ((((ComPlanWork *) work)->goal[i][0] <= faceLift_Points[i].minX) || (((ComPlanWork *) work)->goal[i][0] >= faceLift_Points[i].maxX) || (((ComPlanWork *) work)->goal[i][1] <= faceLift_Points[i].minY) || (((ComPlanWork *) work)->goal[i][1] >= faceLift_Points[i].maxY)) {
            i--;
        }
    }
    for (i = 0; i < 20; i++) {
        k = (rand8() * 5) >> 8;
        swap = ((ComPlanWork *) work)->order[k];
        ((ComPlanWork *) work)->order[k] = ((ComPlanWork *) work)->order[k + 1];
        ((ComPlanWork *) work)->order[k + 1] = swap;
    }
}

// Runs the face of a player every frame: the points, the hand and the result.
void faceLift_FaceStep(omObjData *obj) {
    Vec2f screenPos;
    FaceStepWork *work;
    s16 i;
    s16 no;
    f32 rate;
    f32 x;
    f32 y;

    no = obj->work[0];
    work = obj->data;
    for (i = 0; i < 6; i++) {
        faceLift_PointVtxMove(obj->model[faceLift_Points[i].partNo], i, (FacePointPos *) &work->point[i]);
    }
    faceLift_PointVtxAdd(obj->model[faceLift_Points[6].partNo], 6, (FacePointPos *) &work->point[2 + 0]);
    faceLift_PointVtxAdd(obj->model[faceLift_Points[7].partNo], 7, (FacePointPos *) &work->point[3 + 0]);
    faceLift_EyeSet((FacePointPos *) &work->point[4 + 0], (FacePointPos *) &work->point[2 + 0], obj->model[2], 0);
    faceLift_EyeSet((FacePointPos *) &work->point[4 + 0], (FacePointPos *) &work->point[3 + 0], obj->model[3], 1);
    if (HmfPauseF != 0) {
        return;
    }
    if (faceLift_State == 2) {
        ShowBasicSprite(work->sprite);
        faceLift_HandMove(no, (FacePointPos *)  work);
    }
    Convert3DTo2D(no, &work->cursor, &screenPos);
    screenPos.x = screenPos.x / 2.0f + faceLift_ScreenPos[no][0];
    screenPos.y = screenPos.y / 2.0f + faceLift_ScreenPos[no][1];
    SetBasicSpritePos(work->sprite, screenPos.x, screenPos.y);
    if (faceLift_State == 3) {
        if (obj->work[1] == 0) {
            if (work->sePlaying != 0) {
                HuAudFXStop(work->pullSound);
            }
            HuAudSeqFadeOut(0x28);
        }
        if (obj->work[1] == 20) {
            espDispOff(work->sprite);
        }
        if (obj->work[1] < 20) {
            rate = (20 - obj->work[1]) / 20.0f;
            SetBasicSpriteSize(work->sprite, rate, rate);
            obj->work[1]++;
        }
    }
    if (faceLift_IsResult != 0) {
        if (faceLift_IsWinner[no] == 0) {
            if (faceLift_WinnerNum == 1) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
                Hu3DModelAttrChange(obj->model[2], 4, 4);
                Hu3DModelAttrChange(obj->model[3], 4, 4);
            } else if (obj->work[2] > 10) {
                omSetSca(obj, 0.0f, 0.0f, 0.0f);
                Hu3DModelScaleSet(obj->model[1], 0.0f, 0.0f, 0.0f);
                Hu3DModelScaleSet(obj->model[2], 0.0f, 0.0f, 0.0f);
                Hu3DModelScaleSet(obj->model[3], 0.0f, 0.0f, 0.0f);
            } else {
                rate = (10.0f - obj->work[2]) / 10.0f;
                omSetSca(obj, rate, rate, rate);
                Hu3DModelScaleSet(obj->model[1], rate, rate, rate);
                Hu3DModelScaleSet(obj->model[2], rate, rate, rate);
                Hu3DModelScaleSet(obj->model[3], rate, rate, rate);
                obj->work[2]++;
            }
        } else if (faceLift_WinnerNum == 1) {
            CameraScissorSet(no, &faceLift_ScissorFull);
            if (obj->work[2] < 20 && (obj->signals & 1)) {
                rate = obj->work[2] / 20.0f;
                faceLift_ViewScaleNow.x = faceLift_ViewScale[no].x * (1.0f - rate) + rate * faceLift_ViewScale[4].x;
                faceLift_ViewScaleNow.y = faceLift_ViewScale[no].y * (1.0f - rate) + rate * faceLift_ViewScale[4].y;
                faceLift_ViewScaleNow.z = 511.0f;
                faceLift_ViewCenterNow.x = faceLift_ViewCenter[no].x * (1.0f - rate) + rate * faceLift_ViewCenter[4].x;
                faceLift_ViewCenterNow.y = faceLift_ViewCenter[no].y * (1.0f - rate) + rate * faceLift_ViewCenter[4].y;
                faceLift_ViewCenterNow.z = 511.0f;
                CameraViewportSet(no, &faceLift_ViewScaleNow, &faceLift_ViewCenterNow);
                x = faceLift_ScorePos[no * 2] + (230 - faceLift_ScorePos[no * 2]) * rate;
                y = faceLift_ScorePos[no * 2 + 1] + (170 - faceLift_ScorePos[no * 2 + 1]) * rate;
                faceLift_ScorePosSet(faceLift_ScoreGroups[no], x, y);
                obj->work[2]++;
                CZoom += 20.0f;
                if (obj->work[2] == 20 && faceLift_IsBowserGame == 0) {
                    faceLift_LightCreate(no);
                }
            }
        }
    }
}

// Moves the hand of a player and pulls the point that it holds.
void faceLift_HandMove(s16 no, FaceWork *work) {
    Vec pos;
    Vec2f move;
    u16 trigger;
    u16 button;
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
    s16 i;
    s16 pointNo;
    s16 sound;
    s16 port;

    port = GwPlayer[no].port;
    pointNo = work->pointNo;
    if (!(GwPlayer[no].flags & 1)) {
        x = ContStkX[port] / 10;
        y = ContStkY[port] / 10;
        trigger = ContBtnTrg[port];
        button = ContBtn[port];
    } else {
        faceLift_ComPadSet(no, work, &move, &trigger, &button);
        x = move.x;
        y = move.y;
    }
    if (work->holding != 0) {
        if (x + work->cursor.x < faceLift_Points[pointNo].minX) {
            x = 0.0f;
            work->cursor.x = faceLift_Points[pointNo].minX;
        }
        if (x + work->cursor.x > faceLift_Points[pointNo].maxX) {
            x = 0.0f;
            work->cursor.x = faceLift_Points[pointNo].maxX;
        }
        if (y + work->cursor.y > faceLift_Points[pointNo].maxY) {
            y = 0.0f;
            work->cursor.y = faceLift_Points[pointNo].maxY;
        }
        if (y + work->cursor.y < faceLift_Points[pointNo].minY) {
            y = 0.0f;
            work->cursor.y = faceLift_Points[pointNo].minY;
        }
    }
    pos.x = x + work->cursor.x;
    pos.y = y + work->cursor.y;
    pos.z = work->cursor.z;
    if (faceLift_ScreenPosCheck(no, &pos) != 0) {
        work->cursor.x += x;
        work->cursor.y += y;
    }
    if (trigger & 0x4000) {
        for (i = 0; i < 6; i++) {
            dx = work->cursor.x - work->point[i].x;
            dy = work->cursor.y - work->point[i].y;
            if (kmc_sqrtf(dx * dx + dy * dy) < 20.0f) {
                omVibrate(no, 2, 3, 10);
                work->returning[i] = 1;
                break;
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (work->returning[i] == 1) {
            x = faceLift_Points[i].x - work->point[i].x;
            y = faceLift_Points[i].y - work->point[i].y;
            work->point[i].x = x / 4.0f + work->point[i].x;
            work->point[i].y = y / 4.0f + work->point[i].y;
            dy = x * x + y * y;
            if (dy < 1.0f) {
                work->point[i].x = faceLift_Points[i].x;
                work->point[i].y = faceLift_Points[i].y;
                work->returning[i] = 0;
            }
        }
    }
    if (trigger & 0x8000) {
        if (!(GwPlayer[no].flags & 1)) {
            for (i = 0; i < 6; i++) {
                dx = work->cursor.x - work->point[i].x;
                dy = work->cursor.y - work->point[i].y;
                if (kmc_sqrtf(dx * dx + dy * dy) < 20.0f) {
                    break;
                }
            }
        } else {
            i = work->order[work->orderNo];
        }
        if (i != 6) {
            work->pointNo = i;
            work->returning[i] = 0;
            work->cursor = work->point[i];
            work->holding = 1;
            work->sePlaying = 0;
            faceLift_EffectAdd(no, work->cursor.x, work->cursor.y, work->cursor.z + 100.0f, 2);
            espAnimFrameSet(work->sprite, 1, 0);
            HuSprAnmModeSet(espData[(s16) work->sprite].group, 0, 1);
            sound = HuAudFXPlayPlayerChecked(0x23E, no);
            omVibrate(no, 5, 0, 5);
            HuAudFXPitchSet(sound, ((rand8() * 35) >> 7) * 10 - 400);
        }
    } else if (button & 0x8000) {
        if (work->holding != 0 && (work->cursor.x != faceLift_Points[pointNo].x || work->cursor.y != faceLift_Points[pointNo].y)) {
            work->point[pointNo] = work->cursor;
            if (x == 0.0f && y == 0.0f) {
                if (work->sePlaying != 0) {
                    HuAudFXStop(work->pullSound);
                }
                work->sePlaying = 0;
            }
            if (x != 0.0f || y != 0.0f) {
                if (work->sePlaying == 0) {
                    work->pullSound = HuAudFXPlayPlayerChecked(0x23F, no);
                    work->sePlaying = 1;
                }
            }
            dx = work->cursor.x - faceLift_Points[pointNo].x;
            dy = work->cursor.y - faceLift_Points[pointNo].y;
            if (dx != 0.0f || dy != 0.0f) {
                HuAudFXPitchSet(work->pullSound, kmc_sqrtf(dx * dx + dy * dy) * 26.666666f + -1200.0f);
            } else {
                HuAudFXPitchSet(work->pullSound, 0);
            }
        }
    } else if (work->holding != 0) {
        work->holding = 0;
        espAnimFrameSet(work->sprite, 0, 0);
        HuSprAnmModeSet(espData[(s16) work->sprite].group, 0, 1);
        HuAudFXStop(work->pullSound);
    }
}

// The stick and the buttons of a computer player.
void faceLift_ComPadSet(s16 no, FaceWork *work, Vec2f *move, u16 *trigger, u16 *button) {
    f32 dx;
    f32 dy;
    f32 dist;

    *button = 0;
    *trigger = 0;
    switch (work->mode) {
    case COM_GO_TO_POINT:
        if (work->tries != 0 && (rand8() & 0xF) == 0) {
            faceLift_ComPlan(work, faceLift_ComRanges[faceLift_ComLevels[no]] * 0.7f);
            work->wait = (rand8() >> 4) + 5;
            work->mode = COM_WAIT;
            break;
        }
        dx = work->point[work->order[work->orderNo]].x - work->cursor.x;
        dy = work->point[work->order[work->orderNo]].y - work->cursor.y;
        dist = kmc_sqrtf(dx * dx + dy * dy);
        if (dist < 4.0f) {
            move->x = dx;
            move->y = dy;
            work->mode = COM_PULL;
            *trigger = A_BUTTON;
        } else {
            move->x = 4.0f / dist * dx;
            move->y = 4.0f / dist * dy;
        }
        return;
    case COM_PULL:
        dx = work->goal[work->order[work->orderNo]].x - work->cursor.x;
        dy = work->goal[work->order[work->orderNo]].y - work->cursor.y;
        dist = kmc_sqrtf(dx * dx + dy * dy);
        if (dist <= 0.8f) {
            move->x = dx;
            move->y = dy;
            work->orderNo++;
            if (work->orderNo >= 6) {
                work->mode = COM_ALL_DONE;
                work->tries++;
            } else {
                work->mode = COM_WAIT;
            }
            work->wait = (rand8() >> 3) + 10;
            *button = A_BUTTON;
        } else {
            move->x = 0.8f / dist * dx;
            move->y = 0.8f / dist * dy;
            *button = A_BUTTON;
        }
        return;
    case COM_WAIT:
        work->wait--;
        if (work->wait == 0) {
            work->mode = COM_GO_TO_POINT;
        }
        break;
    case COM_ALL_DONE:
        faceLift_ComPlan(work, faceLift_ComRanges[faceLift_ComLevels[no]] * 0.7f);
        work->wait = (rand8() >> 3) + 30;
        work->mode = COM_WAIT;
        break;
    }
    move->x = move->y = 0.0f;
}

// Loads the models of a face.
void faceLift_FaceLoad(omObjData *obj, s32 cameraNo) {
    obj->model[0] = LoadFormFile(0x200001, 0x299);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    Hu3DModelCameraSet(obj->model[0], (0x10000 << cameraNo) >> 0x10);
    obj->model[1] = LoadFormFile(0x200002, 0x299);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    Hu3DModelCameraSet(obj->model[1], (0x10000 << cameraNo) >> 0x10);
    obj->model[2] = LoadFormFile(0x200000, 0x299);
    HuMtxTransF((f32 (*)[4]) HmfModelData[obj->model[2]].mtx[0], 17.25f, 5.6f, 27.5f);
    Hu3DModelCameraSet(obj->model[2], (0x10000 << cameraNo) >> 0x10);
    obj->model[3] = LoadFormFile(0x200000, 0x299);
    Hu3DModelCameraSet(obj->model[3], (0x10000 << cameraNo) >> 0x10);
    HuMtxTransF((f32 (*)[4]) HmfModelData[obj->model[3]].mtx[0], -17.25f, 5.6f, 27.5f);
}

// Picks the shape to make.
void faceLift_ShapeInit(omObjData *obj) {
    s32 r;

    r = rand8();
    faceLift_ShapeNo = r / 32;
    faceLift_EffectObj = omAddObj(0x1388, 0, 0, -1, faceLift_EffectInit);
    obj->func_ptr = faceLift_FaceCreate;
}

// Makes the faces of the players.
void faceLift_FaceCreate(omObjData *obj) {
    omObjData *newObj;
    s16 *isWinner;
    s16 i;

    i = 0;
    if (obj->signals & 1) {
        do {
            newObj = omAddObj(0x7D0, 5, 1, -1, faceLift_FaceMain);
            faceLift_FaceObjs[i] = newObj;
            omSetStatBit(newObj, 0xA0);
            newObj->signals = 0;
            newObj->work[0] = i;
            isWinner = &faceLift_IsWinner[i];
            i++;
            *isWinner = 0;
        } while (i < 4);
        faceLift_State = 1;
        faceLift_Timer = 0x1E;
        obj->func_ptr = faceLift_NameShow;
    }
}

const char faceLift_Name5[] = "DK";

const char faceLift_Name4[] = "WARIO";

const char faceLift_Name3[] = "YOSHI";

const char faceLift_Name2[] = "PEACH";

const char faceLift_Name1[] = "LUIGI";

const char faceLift_Name0[] = "MARIO";

char *faceLift_Names[] = {
    "\x82\x6C\x82\x60\x82\x71\x82\x68\x82\x6E", "\x82\x6B\x82\x74\x82\x68\x82\x66\x82\x68",
    "\x82\x6F\x82\x64\x82\x60\x82\x62\x82\x67", "\x82\x78\x82\x6E\x82\x72\x82\x67\x82\x68",
    "\x82\x76\x82\x60\x82\x71\x82\x68\x82\x6E", "\x82\x63\x82\x6A",
};

f32 faceLift_ComRanges[] = { 40.0f, 30.0f, 20.0f, 10.0f }; // how far a computer player misses the right place, by level
s16 faceLift_ScorePos[] = { 56, 90, 216, 90, 56, 210, 216, 210, 0, 0 };

Gfx faceLift_DepthClearDl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_FILL),
    gsDPSetRenderMode(G_RM_NOOP, G_RM_NOOP2),
    gsDPSetFillColor(0xFFFCFFFC),
    gsDPFillRectangle(0, 0, 319, 239),
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetColorImage(0, 2, 320, 0x02000000),
    gsSPEndDisplayList(),
};

Gfx faceLift_BackgroundDl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetCombineLERP(TEXEL0, PRIMITIVE, TEXEL0_ALPHA, PRIMITIVE, 0, TEXEL0, PRIMITIVE, TEXEL0, TEXEL0, PRIMITIVE, TEXEL0_ALPHA, PRIMITIVE, 0, TEXEL0, PRIMITIVE, TEXEL0),
    gsDPSetRenderMode(G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureFilter(G_TF_POINT),
    gsSPEndDisplayList(),
};

Gfx faceLift_CaptureDl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsDPSetRenderMode(G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2),
    gsDPSetPrimColor(0, 0, 0, 0, 0, 192),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureFilter(G_TF_POINT),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsSPEndDisplayList(),
};

// loaded before the messages need them
const char faceLift_Letters[] = "\x82\x60\x82\x61\x82\x62"; // "ＡＢＣ"

// Shows the names of the players.
void faceLift_NameShow(omObjData *obj) {
    if (faceLift_Timer != 0 && --faceLift_Timer == 0) {
        GMesCreate(6, faceLift_Names[GwPlayer[0].character], 80, 80, 1.0f, 1.0f, 0);
        GMesCreate(6, faceLift_Names[GwPlayer[1].character], 240, 80, 1.0f, 1.0f, 0);
        GMesCreate(6, faceLift_Names[GwPlayer[2].character], 80, 200, 1.0f, 1.0f, 0);
        GMesCreate(6, faceLift_Names[GwPlayer[3].character], 240, 200, 1.0f, 1.0f, 0);
        obj->func_ptr = faceLift_StartShow;
        faceLift_Timer = 30;
    }
}

// Shows "start".
void faceLift_StartShow(omObjData *obj) {
    s16 mesStat;

    if (faceLift_Timer != 0) {
        if (--faceLift_Timer == 0) {
            GMesCreate(GMES_MES_START_A);
            obj->work[0] = 0;
        }
    } else {
        mesStat = GMesStatAllGet();
        if (mesStat == 0) {
            faceLift_State = FACE_STATE_PLAY;
            faceLift_Timer = 900;
            GMesCreate(8, 30, 160, 28);
            obj->func_ptr = faceLift_PlayMain;
        }
        if (mesStat == 2 && obj->work[0] == 0) {
            obj->work[0] = 1;
        }
    }
}

// 30 seconds of play, then the scores are worked out.
void faceLift_PlayMain(omObjData *obj) {
    if (faceLift_Timer > 0 && --faceLift_Timer == 0) {
        faceLift_State = 3;
        GMesTimerValueSet(0);
        faceLift_WinnerNum = faceLift_ScoreGet();
        faceLift_Timer = 15;
        obj->func_ptr = faceLift_FinishShow;
    }
}

// Shows "finish".
void faceLift_FinishShow(omObjData *obj) {
    faceLift_Timer--;
    if (faceLift_Timer <= 0) {
        GMesCreate(2);
        GMesTimerEnd();
        obj->func_ptr = faceLift_FinishWait;
    }
}

// Waits for the text "finish".
void faceLift_FinishWait(omObjData *obj) {
    if (GMesStatAllGet() == 2) {
        faceLift_Timer = 60;
        PlaySound(0x1C0);
        obj->func_ptr = faceLift_ScoreShow;
    }
}

// Shows the scores, first with random numbers, and gives the prize.
void faceLift_ScoreShow(omObjData *obj) {
    s16 i;
    s16 r;

    if (--faceLift_Timer == 30) {
        HuAudFXStopId(0x1C0);
        if (faceLift_IsIsland == 0) {
            if (faceLift_WinnerNum == 4) {
                PlayMusic(0x37);
            } else if (faceLift_WinnerNum == 1) {
                PlayMusic(0x32);
            } else if (faceLift_WinnerNum == 0) {
                PlayMusic(0x34);
            } else {
                PlayMusic(0x36);
            }
        } else {
            PlaySound(0x1C1);
        }
    }
    if (faceLift_Timer > 30) {
        r = (rand8() * 101) >> 8;
        for (i = 0; i < 4; i++) {
            faceLift_ScoreSet(faceLift_ScoreGroups[i], r);
        }
    } else if (faceLift_Timer < 10) {
        for (i = 0; i < 4; i++) {
            if (faceLift_IsWinner[i] == 0) {
                faceLift_ScoreShrink(faceLift_ScoreGroups[i], faceLift_Timer);
            }
        }
    } else if (faceLift_Timer > 0) {
        for (i = 0; i < 4; i++) {
            faceLift_ScoreSet(faceLift_ScoreGroups[i], faceLift_Scores[i]);
        }
    }
    if (faceLift_Timer <= 0) {
        if (faceLift_IsIsland != 0) {
            obj->func_ptr = faceLift_IslandEnd;
            faceLift_Timer = 60;
            if (faceLift_IsWinner[0] != 0) {
                GwPlayer[0].coins_mg += 10;
            }
        } else {
            faceLift_State = 4;
            faceLift_Timer = 30;
            if (faceLift_WinnerNum == 1) {
                for (i = 0; i < 4; i++) {
                    if (faceLift_IsWinner[i] != 0) {
                        GwPlayer[i].coins_mg += 10;
                        break;
                    }
                }
                omSetStatBit(omAddObj(0x1388, 0, 0, -1, faceLift_CaptureInit), 0xA0);
            } else {
                for (i = 0; i < 4; i++) {
                    if (faceLift_IsWinner[i] != 0) {
                        if (faceLift_IsBowserGame == 0) {
                            faceLift_LightCreate(i);
                        }
                        GwPlayer[i].coins_mg += 10;
                    }
                }
            }
            obj->func_ptr = faceLift_ResultShow;
        }
    }
}

// Shows the name of the winner, or WIN and LOSE for each player.
void faceLift_ResultShow(omObjData *obj) {
    s16 i;
    s16 wait;
    s16 no;
    s16 k;

    if (faceLift_Timer > 0) {
        if (--faceLift_Timer == 0) {
            if (faceLift_WinnerNum == 1) {
                for (k = 0; k < 4; k++) {
                    if (faceLift_IsWinner[k] != 0) {
                        break;
                    }
                }
                GMesPosSet(GMesCreate(4, GwPlayer[k].character), 160.0f, 160.0f);
            } else {
                for (i = 0; i < 4; i++) {
                    if (faceLift_IsWinner[i] != 0) {
                        no = GMesCreate(6, "\x82\x76\x82\x68\x82\x6D", ((i & 1) * 0xA0) + 0x50, (((i >> 1) & 1) * 0x78) + 0x46, 1.0, 1.0, 0);
                    } else {
                        no = GMesCreate(6, "\x82\x6B\x82\x6E\x82\x72\x82\x64", ((i & 1) * 0xA0) + 0x50, (((i >> 1) & 1) * 0x78) + 0x46, 1.0, 1.0, 0);
                    }
                    GMesMaxTimeGet(no, 0x7D00);
                }
            }
            wait = (faceLift_IsBowserGame == 0) ? 0x3C : 0;
            if (faceLift_WinnerNum == 4) {
                faceLift_ResultTimer = wait + 0x3C;
            } else if (faceLift_WinnerNum == 1) {
                faceLift_ResultTimer = wait + 0x3C;
            } else if (faceLift_WinnerNum == 0) {
                faceLift_ResultTimer = (wait >> 1) + 0x1E;
            } else {
                faceLift_ResultTimer = wait + 0x32;
            }
            faceLift_State = 5;
            obj->func_ptr = faceLift_ResultWait;
        }
        faceLift_IsResult = 1;
    }
}

// Waits for the music of the result or a button.
void faceLift_ResultWait(omObjData *obj) {
    s16 i;

    if (--faceLift_ResultTimer <= 0) {
        faceLift_IsExit = 1;
    }
    for (i = 0; i < 4; i++) {
        if (ContBtnTrg[i] & A_BUTTON) {
            faceLift_IsExit = 1;
        }
    }
}

// The end of a game in the Minigame Island.
void faceLift_IslandEnd(omObjData *obj) {
    if (--faceLift_Timer == 30) {
        HuAudFXStopId(0x1C0);
    }
    if (faceLift_Timer == 0 || GMesWait() == 0) {
        faceLift_IsExit = 1;
    }
}

// Loads the face in the middle, which shows what to make.
void faceLift_ModelFaceInit(omObjData* obj) {
    s16 i;

    faceLift_FaceLoad(obj, 4);
    faceLift_PointVtxFind(obj->model[0], obj->model[1]);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    obj->model[4] = LoadFormFile(0x200003, 0x219);
    Hu3DModelCameraSet(obj->model[4], 16);
    Hu3DModelScaleSet(obj->model[4], 3.8f, 3.8f, 3.8f);

    for (i = 0; i < ARRAY_COUNT(faceLift_ModelPoints); i++) {
        faceLift_ModelPoints[i].x = faceLift_Points[i].x;
        faceLift_ModelPoints[i].y = faceLift_Points[i].y;
        faceLift_ModelPoints[i].z = 0;
    }

    HmfLightDirSet(1, 0.0f, 119.0f, 0.0f);
    HmfLightDirSet(2, 0.0f, -117.0f, 22.0f);
    HmfLightColorSet(2, 0xFF, 0, 0);
    Hu3DModelCameraSet(Hu3DHookFuncCreate(0, &faceLift_DepthClearGfxMake, 0), 16);
    faceLift_EyeRates.x = (-17.25f - faceLift_PointsFrom2.x4) / (faceLift_PointsFrom2.x4 - faceLift_PointsFrom2.x2);
    faceLift_EyeRates.y = (-17.25f - faceLift_PointsFrom2.x4) / (faceLift_PointsFrom2.x4 - faceLift_PointsFrom2.x3);
    obj->work[0] = 0;
    SetFadeInTypeAndTime(0, 16);
    obj->func_ptr = &faceLift_ModelFaceWait;
}

// Waits for the fade, then shows the face.
void faceLift_ModelFaceWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        Hu3DModelAttrChange(obj->model[1], 4, 0);
        Hu3DModelAttrChange(obj->model[2], 4, 0);
        Hu3DModelAttrChange(obj->model[3], 4, 0);
        PlaySound(0x239);
        obj->func_ptr = faceLift_ModelFaceBounce;
    }
}

// The face in the middle swells a few times.
void faceLift_ModelFaceBounce(omObjData *obj) {
    f32 scale;
    f32 scale2;

    scale = sindf(obj->work[0] * 45.0f) * ((30.0f - obj->work[0]) / 30.0f);
    if (scale < 0.0f) {
        scale2 = -scale + 1.0f;
    } else {
        scale2 = scale + 1.0f;
    }
    scale = scale2;
    omSetSca(obj, scale, scale, scale);
    Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
    Hu3DModelScaleSet(obj->model[2], scale, scale, scale);
    Hu3DModelScaleSet(obj->model[3], scale, scale, scale);
    if (HmfPauseF == 0) {
        obj->work[0]++;
    }
    if (obj->work[0] >= 0x1F) {
        obj->work[0] = 0;
        PlaySound(0x23C);
        obj->func_ptr = faceLift_ModelFacePull;
    }
}

// The face is pulled into its shape and then becomes small.
void faceLift_ModelFacePull(omObjData *obj) {
    s16 i;
    f32 rate;
    f32 rest;

    if (obj->work[0] < 50) {
        for (i = 0; i < 6; i++) {
            rate = obj->work[0] / 50.0f;
            faceLift_ModelPoints[i].x = rate * faceLift_Shapes[0][faceLift_ShapeNo * 6 + i].x + faceLift_Points[i].x * (1.0f - rate);
            faceLift_ModelPoints[i].y = rate * faceLift_Shapes[0][faceLift_ShapeNo * 6 + i].y + faceLift_Points[i].y * (1.0f - rate);
        }
        faceLift_EyeSet((FacePointPos *) &faceLift_ModelPoints[4], (FacePointPos *) &faceLift_ModelPoints[2], obj->model[2], 1);
        faceLift_EyeSet((FacePointPos *) &faceLift_ModelPoints[4], (FacePointPos *) &faceLift_ModelPoints[3], obj->model[3], 0);
    } else {
        rate = (30.0f - (obj->work[0] - 50.0f)) / 30.0f * 0.7f + 0.3f;
        omSetSca(obj, rate, rate, rate);
        Hu3DModelScaleSet(obj->model[1], rate, rate, rate);
        Hu3DModelScaleSet(obj->model[2], rate, rate, rate);
        Hu3DModelScaleSet(obj->model[3], rate, rate, rate);
        rate = (30.0f - (obj->work[0] - 50.0f)) / 30.0f * 3.0f + 0.8f;
        Hu3DModelScaleSet(obj->model[4], rate, rate, rate);
        faceLift_ShapeObj->signals |= 1;
        rest = (30.0f - (obj->work[0] - 50.0f)) / 30.0f;
        HmfLightDirSet(1, 64.0f - rest * 64.0f, 119.0f - rest * 55.0f, 96.0f - rest * 96.0f);
        HmfLightColorSet(2, rate, 0, 0);
        rate = (30.0f - (obj->work[0] - 50.0f)) / 30.0f * 255.0f;
        HmfLightColorSet(2, rate, 0, 0);
    }
    if (obj->work[0] == 50) {
        PlayMusic(0x25);
    }
    if (HmfPauseF == 0) {
        obj->work[0]++;
    }
    if (obj->work[0] > 80.0f) {
        omSetSca(obj, 0.3f, 0.3f, 0.3f);
        Hu3DModelScaleSet(obj->model[1], 0.3f, 0.3f, 0.3f);
        Hu3DModelScaleSet(obj->model[2], 0.3f, 0.3f, 0.3f);
        Hu3DModelScaleSet(obj->model[3], 0.3f, 0.3f, 0.3f);
        Hu3DModelScaleSet(obj->model[4], 0.8f, 0.8f, 0.8f);
        obj->func_ptr = faceLift_ModelFaceMain;
    }
    for (i = 0; i < 6; i++) {
        faceLift_PointVtxMove(obj->model[faceLift_Points[i].partNo], i, (FacePointPos *) &faceLift_ModelPoints[i]);
    }
    faceLift_PointVtxAdd(obj->model[faceLift_Points[6].partNo], 6, (FacePointPos *) &faceLift_ModelPoints[2]);
    faceLift_PointVtxAdd(obj->model[faceLift_Points[7].partNo], 7, (FacePointPos *) &faceLift_ModelPoints[3]);
    if (faceLift_IsResult != 0 && faceLift_WinnerNum == 1) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        Hu3DModelAttrChange(obj->model[2], 4, 4);
        Hu3DModelAttrChange(obj->model[3], 4, 4);
    }
}

// The small face in the middle, during the game.
void faceLift_ModelFaceMain(omObjData *obj) {
    s16 i;

    for (i = 0; i < 6; i++) {
        faceLift_PointVtxMove(obj->model[faceLift_Points[i].partNo], i, (FacePointPos *) &faceLift_ModelPoints[i]);
    }
    faceLift_PointVtxAdd(obj->model[faceLift_Points[6].partNo], 6, (FacePointPos *) &faceLift_ModelPoints[2]);
    faceLift_PointVtxAdd(obj->model[faceLift_Points[7].partNo], 7, (FacePointPos *) &faceLift_ModelPoints[3]);
    if (faceLift_IsResult != 0) {
        if (faceLift_WinnerNum == 1) {
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            Hu3DModelAttrChange(obj->model[1], 4, 4);
            Hu3DModelAttrChange(obj->model[2], 4, 4);
            Hu3DModelAttrChange(obj->model[3], 4, 4);
        }
        if ((faceLift_IsResult != 0) && (faceLift_WinnerNum == 1)) {
            Hu3DModelAttrChange(obj->model[4], 4, 4);
        }
    }
}

// Clears the depth buffer, so that the face in the middle is in front.
void faceLift_DepthClearGfxMake(Gfx **gfx, s32 camera, s32 layer) {
    gDPSetDepthImage((*gfx)++, 0x3D0800);
    gDPSetColorImage((*gfx)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, 0x3D0800);
    gSPDisplayList((*gfx)++, faceLift_DepthClearDl);
}

// Places an eye by the points around it.
void faceLift_EyeSet(FacePointPos *center, FacePointPos *side, s16 modelId, s16 no) {
    f32 rate;
    f32 x;
    f32 y;
    f32 eyeX;

    rate = ((f32 *) &faceLift_EyeRates)[no];
    x = *(f32 *) center;
    if (x - *(f32 *) side < 0.0f) {
        eyeX = -(x - *(f32 *) side);
    } else {
        eyeX = *(f32 *) center - *(f32 *) side;
    }
    eyeX = (eyeX * rate) + x;
    if (faceLift_Point4Y == ((f32 *) center)[1]) {
        y = 0.0f;
    } else {
        y = (((f32 *) center)[1] - faceLift_Point4Y) / 2.0f;
    }
    y += 5.6f;
    HuMtxTransF((f32 (*)[4]) HmfModelData[modelId].mtx[0], eyeX, y, 27.5f);
}

// Loads the picture behind the faces.
void faceLift_BackgroundInit(omObjData* obj) {
    s16 temp = InitSprite(0x20000B);

    faceLift_BackgroundSpr = InitEspriteSlot(temp, 0, 1);
    espDispOff(faceLift_BackgroundSpr);
    obj->work[1] = 0;
    obj->func_ptr = &faceLift_TimeMain;
}

// Shows the time that is left and draws the background.
void faceLift_TimeMain(omObjData *obj) {
    if (faceLift_State == 2) {
        GMesTimerValueSet((faceLift_Timer + 0x1D) / 30);
    }
    ((void (*)()) faceLift_BackgroundDraw)();
    if ((faceLift_IsResult != 0) && (obj->work[1] == 0)) {
        obj->work[1] = 1;
    }
}

// Draws the background in strips of 10 lines.
void faceLift_BackgroundDraw(omObjData *obj) {
    HuSprite *sprite = HuSprGet(espData[faceLift_BackgroundSpr].group, 0);
    HuSprBitmap *bitmap = &sprite->res->images[sprite->imageNo];
    s16 no;
    s16 x;
    s16 y;

    gSPDisplayList(gMainGfxPos++, faceLift_BackgroundDl);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gMainGfxPos++, sprite->res->palette);
    for (no = 0; no < 6; no++) {
        HuGfxLoadTile(&gMainGfxPos, bitmap->pixels + no * 800, G_IM_FMT_CI, G_IM_SIZ_8b, 80, 60, 0, 0, 80, 10, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        for (y = no * 10; y < 240; y += 60) {
            for (x = 0; x < 320; x += 80) {
                gSPTextureRectangle(gMainGfxPos++, x << 2, y << 2, (x + 80) << 2, (y + 10) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
            }
        }
    }
}

// Moves the cameras.
void faceLift_CameraMain(omObjData *obj) {
    Vec pos, vec, up;
    f32 rotX = CRot.x;
    f32 rotY = CRot.y;
    s16 i;

    pos.x = Center.x + sindf(rotY) * cosdf(rotX) * CZoom;
    pos.y = Center.y + -sindf(rotX) * CZoom;
    pos.z = Center.z + cosdf(rotY) * cosdf(rotX) * CZoom;
    vec.x = Center.x;
    vec.y = Center.y;
    vec.z = Center.z;
    up.x = sindf(rotY) * sindf(rotX);
    up.y = cosdf(rotX);
    up.z = cosdf(rotY) * sindf(rotX);
    for (i = 0; i < FACE_NUM; i++) {
        Hu3DCamSetPositionOrientation(i, &pos, &vec, &up);
        Hu3DCamUpdateMtx(i);
    }
}

// Returns whether a place is on the screen of a player.
s32 faceLift_ScreenPosCheck(s16 no, Vec *pos) {
    HuCamera *camera = &gCameraList[no];
    f32 mtx[4][4];
    Vec2f screen;
    f32 width;
    f32 height;
    f32 depth;
    f32 x;
    f32 y;

    HuGuLookAtF(mtx, camera->pos.x, camera->pos.y, camera->pos.z, camera->at.x, camera->at.y, camera->at.z, camera->up.x, camera->up.y, camera->up.z);
    MtxTranslate(mtx, pos->x, pos->y, pos->z);
    x = mtx[3][0];
    y = mtx[3][1];
    depth = -mtx[3][2];
    if (depth < camera->near || depth > camera->far) {
        return FALSE;
    }
    height = sindf(camera->fov / 2.0f) / cosdf(camera->fov / 2.0f) * depth;
    width = height * 1.3333334f;
    Convert3DTo2D(no, pos, &screen);
    screen.x = screen.x / 2.0f + faceLift_ScreenPos[no][0];
    screen.y = screen.y / 2.0f + faceLift_ScreenPos[no][1];
    if (screen.x < 20.0f || screen.x > 300.0f || screen.y < 16.0f || screen.y > 236.0f) {
        return FALSE;
    }
    if (ABS(x) < ABS(width) && ABS(y) < ABS(height)) {
        return TRUE;
    }
    return FALSE;
}

// Finds the vertices that each point moves.
void faceLift_PointVtxFind(s16 modelId, s16 modelId2) {
    HmfData *obj[2];
    HmfVtx *vtx;
    HmfData **hmf;
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
    f32 radius;
    s16 num;
    s16 count;
    s16 i;
    s16 j;

    obj[0] = HmfModelData[modelId].hmf;
    obj[1] = HmfModelData[modelId2].hmf;
    for (i = 0; i < 8; i++) {
        hmf = (HmfData **) (faceLift_Points[i].partNo * 4 + (s32) obj);
        num = (*hmf)->vtxNum;
        faceLift_Points[i].vtxList = HuMemAllocTag(num * 2, 0x7918);
        x = faceLift_Points[i].x;
        y = faceLift_Points[i].y;
        vtx = (*hmf)->vtx;
        radius = faceLift_Points[i].radius;
        radius *= radius;
        for (j = 0, count = 0; j < num; j++, vtx++) {
            dx = x - vtx->x;
            dy = y - vtx->y;
            dx = kmc_sqrtf((dx * dx) + (dy * dy));
            if (((radius - (dx * dx)) / radius) > 0.05f) {
                faceLift_Points[i].vtxList[count++] = j;
            }
        }
        faceLift_Points[i].vtxNum = count;
    }
}

// Moves the vertices around a point after it.
void faceLift_PointVtxMove(s16 modelId, s16 pointNo, FacePointPos *pos) {
    f32 dx;
    f32 dist;
    f32 dy;
    f32 radius;
    f32 moveY;
    f32 moveX;
    f32 baseY;
    f32 baseX;
    f32 startY;
    f32 startX;
    f32 rate;
    s16 *list;
    s16 num;
    s16 vtxNo;
    s16 i;
    HmfData *hmf;
    HmfVtx *src;
    HmfVtx *dst;

    hmf = (&HmfModelData[modelId])->hmf;
    startX = faceLift_Points[pointNo].x;
    baseX = startX - (&HmfModelData[modelId])->posX;
    startY = faceLift_Points[pointNo].y;
    baseY = startY - (&HmfModelData[modelId])->posY;
    moveX = *(f32 *) pos - startX;
    moveY = ((f32 *) pos)[1] - startY;
    list = faceLift_Points[pointNo].vtxList;
    radius = faceLift_Points[pointNo].radius;
    radius *= radius;
    num = faceLift_Points[pointNo].vtxNum;
    for (i = 0; i < num; i++) {
        vtxNo = *list;
        src = &hmf->vtx[vtxNo];
        dst = &hmf->vtxBuf[Hu3DBufNo][vtxNo];
        dx = baseX - src->x;
        dy = baseY - src->y;
        dist = kmc_sqrtf((dx * dx) + (dy * dy));
        rate = (radius - (dist * dist)) / radius;
        if (rate > 0.05f) {
            dst->x = src->x + (moveX * rate);
            dst->y = src->y + (moveY * rate);
        }
        list++;
    }
}

// Does the same for a second point that moves the same vertices.
void faceLift_PointVtxAdd(s16 modelId, s16 pointNo, FacePointPos *pos) {
    f32 dx;
    f32 dist;
    f32 dy;
    f32 radius;
    f32 moveY;
    f32 moveX;
    f32 baseY;
    f32 baseX;
    f32 startY;
    f32 startX;
    f32 rate;
    s16 *list;
    s16 num;
    s16 i;
    HmfData *hmf;
    HmfVtx *vtx;

    hmf = (&HmfModelData[modelId])->hmf;
    startX = faceLift_Points[pointNo].x;
    baseX = startX - (&HmfModelData[modelId])->posX;
    startY = faceLift_Points[pointNo].y;
    baseY = startY - (&HmfModelData[modelId])->posY;
    moveX = *(f32 *) pos - startX;
    moveY = ((f32 *) pos)[1] - startY;
    list = faceLift_Points[pointNo].vtxList;
    radius = faceLift_Points[pointNo].radius;
    radius *= radius;
    num = faceLift_Points[pointNo].vtxNum;
    for (i = 0; i < num; i++) {
        vtx = (HmfVtx *) ((*list * 0x10) + (s32) hmf->vtxBuf[Hu3DBufNo]);
        dx = baseX - vtx->x;
        dy = baseY - vtx->y;
        dist = kmc_sqrtf((dx * dx) + (dy * dy));
        rate = (radius - (dist * dist)) / radius;
        if (rate > 0.05f) {
            vtx->x += moveX * rate;
            vtx->y += moveY * rate;
        }
        list++;
    }
}

// Leaves when the game is over.
void faceLift_GameExit(omObjData* obj) {
    if (faceLift_IsExit != 0 || omSysExitReq != 0) {
        InitFadeOut(0, 0x14);
        obj->func_ptr = &faceLift_ExitWait;
        HuAudSeqFadeOut(40);
    }
}

// Leaves the minigame after the picture is dark.
void faceLift_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}

// Keeps the picture of the screen and finds the winner.
void faceLift_CaptureInit(omObjData *obj) {
    s16 i;

    obj->data = HuMemAllocTag(0x25840, 0x7918);
    faceLift_CaptureModel = Hu3DHookFuncCreate(0, faceLift_CaptureDraw, 6);
    faceLift_CaptureBuf = (s32) &((s32 *) obj->data)[0x10] & ~0x3F;
    obj->func_ptr = faceLift_CaptureMain;
    obj->work[0] = 0;
    for (i = 0; i < 4; i++) {
        if (faceLift_IsWinner[i] != 0) {
            faceLift_WinnerNo = i;
            break;
        }
    }
}

// The old picture gets smaller, and the face of the winner behind it gets large.
void faceLift_CaptureMain(omObjData *obj) {
    Hu3DModelKill(faceLift_CaptureModel);
    gDPSetScissor(gMainGfxPos++, G_SC_NON_INTERLACE, obj->work[0], obj->work[0], 0x140 - obj->work[0], 0xF0 - obj->work[0]);
    faceLift_CaptureShow(faceLift_CaptureBuf);
    gDPSetScissor(gMainGfxPos++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
    if (HmfPauseF == 0) {
        if (obj->work[0] < 0x78) {
            obj->work[0] += 5;
            if (obj->work[0] >= 0x33) {
                faceLift_FaceObjs[faceLift_WinnerNo]->signals |= 1;
            }
        } else {
            HuMemDelayedFree((s32) obj->data);
            omDelObj(obj);
        }
    }
}

// Draws the picture of the screen into the buffer.
void faceLift_CaptureDraw(Gfx **gfx) {
    faceLift_ScreenCapture(gfx, faceLift_CaptureBuf);
}

// Draws the current frame into the image at img, in tiles of 64 x 16.
void faceLift_ScreenCapture(Gfx **dl, s32 img) {
    s16 y;
    s16 x;

    gSPDisplayList((*dl)++, faceLift_CaptureDl);
    gDPSetColorImage((*dl)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, img);
    for (y = 0; y < 240; y += 16) {
        for (x = 0; x < 320; x += 64) {
            HuGfxLoadTile(dl, (void *)((x + y * 320) * 2 + (u32)FRAME_SEGMENT), G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, 240, 0, 0, 64, 16, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
            gSPTextureRectangle((*dl)++, x << 2, y << 2, (x + 64) << 2, (y + 16) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
        }
    }
    gDPSetColorImage((*dl)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, FRAME_SEGMENT);
}

// Draws the picture that was kept.
void faceLift_CaptureShow(s32 img) {
    s16 x;
    s16 y;

    gSPDisplayList(gMainGfxPos++, faceLift_CaptureDl);
    for (y = 0; y < 0xF0; y += 0x10) {
        for (x = 0; x < 0x140; x += 0x40) {
            HuGfxLoadTile(&gMainGfxPos, img + ((x + (y * 0x140)) * 2), 0, 2, 0x140, 0xF0, 0, 0, 0x40, 0x10, 0, 2, 2, 0, 0, 0, 0);
            gSPTextureRectangle(gMainGfxPos++, x * 4, y * 4, (x + 0x40) * 4, (y + 0x10) * 4, 0, 0, 0, 0x400, 0x400);
        }
    }
}

// Makes ten lights that fly around the face of a winner.
void faceLift_LightCreate(s16 playerNo) {
    omObjData *obj;
    s16 sprModel;
    s16 i;
    void *data;

    data = DataRead(faceLift_LightFiles[faceLift_LightKind]);
    sprModel = HmfSprModelCreate(data, 0x280, 8);
    Hu3DModelCameraSet(HmfSprData[sprModel].model, (0x10000 << playerNo) >> 0x10);
    HuMemDirectFree(data);
    for (i = 0; i < 0xA; i++) {
        obj = omAddObj(0x7D0, 0, 0, -1, faceLift_LightInit);
        obj->work[0] = playerNo;
        obj->work[1] = i;
        obj->work[2] = sprModel;
    }
}

// Sets up a light.
void faceLift_LightInit(omObjData *obj) {
    LightWork *work;

    work = HuMemAllocTag(0x1C, 0x7918);
    obj->data = work;
    work->speed = 15.0f;
    work->y = 100.0f;
    work->x = work->z = 0.0f;
    work->angle = obj->work[0];
    work->smokeTimer = 0;
    work->sprModel = HmfSprModelLink(obj->work[2], 8);
    Hu3DModelCameraSet(HmfSprData[work->sprModel].model, (0x10000 << obj->work[0]) >> 0x10);
    work->wait = obj->work[1] * 5;
    obj->func_ptr = faceLift_LightMain;
}

// Turns a light around the face; it leaves smoke behind. The first and the last one also light the face.
void faceLift_LightMain(omObjData *obj) {
    LightWork *work2;
    f32 cos;
    f32 cos2;
    f32 sin;
    s16 wait;
    s32 isNotFirst;
    s32 isNotLast;
    s16 no;
    u8 r;
    u8 g;
    u8 b;
    u16 modelId;
    u16 timer;

    work2 = obj->data;
    wait = work2->wait;
    if (wait != 0) {
        work2->wait = wait - 1;
        return;
    }
    modelId = HmfSprData[work2->sprModel].model;
    timer = work2->smokeTimer;
    work2->smokeTimer = timer + 1;
    if ((s16) timer >= 3) {
        work2->smokeTimer = 0;
        cos = cosdf(2.0f * work2->angle) * 5.0f;
        faceLift_EffectAdd(obj->work[0], work2->x, cos + work2->y, work2->z, 2);
    }
    sin = sindf(work2->angle) * 100.0f;
    work2->x = sin;
    cos2 = cosdf(work2->angle) * 100.0f;
    work2->z = cos2;
    work2->angle += 3.0f;
    cos = cosdf(2.0f * work2->angle) * 5.0f;
    if (work2->speed > 0.0f) {
        r = 224.0f - (work2->speed * 10.0f);
        g = 224.0f - (work2->speed * 10.0f);
        b = 192.0f - (work2->speed * 10.0f);
        work2->y -= work2->speed;
        work2->speed -= 1.0f;
    } else {
        r = 0xE0;
        g = 0xE0;
        b = 0xC0;
    }
    Hu3DModelPosSet(modelId, sin, cos + work2->y, cos2);
    isNotFirst = obj->work[1] != 0;
    isNotLast = obj->work[1] != 9;
    if (!(isNotFirst & isNotLast)) {
        no = (-isNotFirst & 3) | 2;
        HmfLightColorSet(no, r, g, b);
        HmfLightDirSet(no, sin, cos + work2->y, cos2);
    }
}

// Loads the smoke.
void faceLift_EffectInit(omObjData *obj) {
    CarEffectWork *work = obj->data = HuMemAllocTag(sizeof(CarEffectWork), OM_OBJ_TAG);
    void *data = DataRead(0x2A);
    s16 texture = HuAnimDataRead(data);
    s16 sprite;
    s16 i;

    HuMemDirectFree(data);
    for (i = 0; i < SMOKE_MAX; i++) {
        work->effect[i].sprite = sprite = HmfSprModelCreate((void *)-1, 0x284, 8);
        HmfSprColorSet(sprite, 255, 255, 190);
        HmfSprData[sprite].texture = texture;
        HmfSprAttrChange(sprite, HMFSPR_ATTR_HIDE_END, HMFSPR_ATTR_HIDE_END);
        work->mode[i] = 0;
    }
    obj->func_ptr = faceLift_EffectMain;
}

// Moves the smoke and hides it at the end.
void faceLift_EffectMain(omObjData *obj) {
    CarEffectWork *work = obj->data;
    CarEffect *effect;
    u16 model;
    s16 i;

    for (i = 0; i < SMOKE_MAX; i++) {
        if (work->mode[i] != 0) {
            effect = &work->effect[i];
            model = HmfSprData[effect->sprite].model;
            switch (work->mode[i]) {
                case 1:
                    break;
                case 2:
                    effect->pos.y += effect->velY;
                    effect->velY -= 0.3f;
                    Hu3DModelPosSet(model, effect->pos.x, effect->pos.y, effect->pos.z);
                    break;
            }
            HmfSprAlphaSet(effect->sprite, effect->alpha);
            if (HmfModelData[(s16)model].attr & 4) {
                work->mode[i] = 0;
            }
        }
    }
}

// Starts a cloud of smoke.
void faceLift_EffectAdd(s16 no, f32 x, f32 y, f32 z, u16 mode) {
    CarEffectWork *work = faceLift_EffectObj->data;
    CarEffect *effect;
    s16 model;
    s16 i;

    for (i = 0; i < 20; i++) {
        if (work->mode[i] == 0) {
            break;
        }
    }
    if (i != 20) {
        effect = &work->effect[i];
        model = HmfSprData[effect->sprite].model;
        effect->pos.x = x;
        effect->pos.y = y;
        effect->pos.z = z;
        effect->velY = 2.0f;
        effect->alpha = 255;
        work->mode[i] = mode;
        effect->playerNo = no;
        HmfSprAlphaSet(effect->sprite, 0);
        Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
        HmfSprData[effect->sprite].frameNo = 0;
        Hu3DModelPosSet(model, x, y, z);
        Hu3DModelScaleSet(model, 2.0f, 2.0f, 2.0f);
        Hu3DModelCameraSet(model, (s16)(1 << no));
    }
}

// Works out the scores and the winners. Returns the number of winners.
s16 faceLift_ScoreGet(void) {
    f32 dist[4];
    FaceStepWork *work;
    s16 j;
    s16 i;
    s16 no;
    s16 n;
    s16 max;
    s32 minScore;
    f32 dx;
    f32 dy;

    for (j = 0; j < 4; j++) {
        dist[j] = 0.0f;
        for (i = 0, n = 0; i < 6; i++) {
            work = faceLift_FaceObjs[j]->data;
            if (work->point[i].x == faceLift_Points[i].x && work->point[i].y == faceLift_Points[i].y) {
                n++;
            }
            dx = work->point[i].x - faceLift_Shapes[0][faceLift_ShapeNo * 6 + i].x;
            dy = work->point[i].y - faceLift_Shapes[0][faceLift_ShapeNo * 6 + i].y;
            dist[j] += kmc_sqrtf(dx * dx + dy * dy);
        }
        if (n == 6) {
            dist[j] = 10000.0f;
            faceLift_Scores[j] = 0;
        } else {
            faceLift_Scores[j] = (300.0f - dist[j]) / 3.0f;
        }
        if (faceLift_Scores[j] < 0) {
            faceLift_Scores[j] = 0;
        }
    }
    for (no = 0, max = 0; no < 4; no++) {
        if (max < faceLift_Scores[no]) {
            max = faceLift_Scores[no];
        }
    }
    if ((faceLift_IsBowserGame | faceLift_IsIsland) != 0) {
        minScore = 90;
    } else {
        minScore = 50;
    }
    if (max < minScore) {
        for (no = 0; no < 4; no++) {
            faceLift_IsWinner[no] = 0;
        }
        return 0;
    }
    if ((faceLift_IsBowserGame | faceLift_IsIsland) == 0) {
        for (no = 0, n = 0; no < 4; no++) {
            if (faceLift_Scores[no] == max) {
                faceLift_IsWinner[no] = 1;
                n++;
            } else {
                faceLift_IsWinner[no] = 0;
            }
        }
    } else {
        for (no = 0, n = 0; no < 4; no++) {
            if (faceLift_Scores[no] >= 90) {
                faceLift_IsWinner[no] = 1;
                n++;
            } else {
                faceLift_IsWinner[no] = 0;
            }
        }
    }
    return n;
}

// Loads the digits.
void faceLift_DigitsLoad(void) {
    void* data;

    data = DataRead(0x0000007E);
    faceLift_DigitAnim = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0x0020000C);
    faceLift_UnitAnim = SprAnimRead(data);
    DataClose(data);
    faceLift_ScoreNum = 0;
}

// Makes the display of a score.
s16 faceLift_ScoreCreate(s16 x, s16 y) {
    s16 group;
    s16 i;
    s16 spriteX;

    faceLift_ScoreSprs[faceLift_ScoreNum] = SprCreate(4, 5);
    group = faceLift_ScoreSprs[faceLift_ScoreNum];
    SprAnimSet(group, 0, faceLift_DigitAnim, 0);
    SprAttrReset(group, 0, 0xFFFF);
    SprAttrSet(group, 0, HUSPR_ATTR_DISPOFF);
    SprPosSet(group, 0, x - 16, y);
    spriteX = 24;
    for (i = 1; i < 3; i++) {
        SprAnimSet(group, i, faceLift_DigitAnim, 0);
        SprPosSet(group, i, spriteX, 0.0f);
        SprAttrReset(group, i, 0xFFFF);
        SprAttrSet(group, i, HUSPR_ATTR_DISPOFF);
        spriteX += 24;
    }
    SprAnimSet(group, i, faceLift_UnitAnim, 0);
    SprPosSet(group, i, spriteX - 4, 6.0f);
    SprAttrReset(group, i, 0xFFFF);
    SprAttrSet(group, i, HUSPR_ATTR_DISPOFF);
    HuSprParentSet(group, 1, 0);
    HuSprParentSet(group, 2, 0);
    HuSprParentSet(group, 3, 0);
    SprAttrReset(group, 2, HUSPR_ATTR_DISPOFF);
    SprAttrReset(group, 3, HUSPR_ATTR_DISPOFF);
    faceLift_ScoreNum++;
    return group;
}

// Hides a score.
void faceLift_ScoreHide(s16 group) {
    s16 i;

    for (i = 0; i < 4; i++) {
        SprAttrSet(group, i, HUSPR_ATTR_DISPOFF);
    }
}

// Unused in the game: shows a score.
void faceLift_ScoreDispOn(s16 group) {
    s16 i;
    for (i = 0; i < 4; i++) {
        SprAttrReset(group, i, 0x8000);
    }
}

// Sets the number of a score.
void faceLift_ScoreSet(s16 group, s16 value) {
    s16 shown = 0;
    s16 digit;

    if (value >= 100) {
        SprAttrReset(group, 0, HUSPR_ATTR_DISPOFF);
        HuSprAnmSet(group, 0, 1, 0);
        HuSprAnmModeSet(group, 0, HUSPR_ANM_FRAMES);
        value -= 100;
        shown = 1;
    } else {
        SprAttrSet(group, 0, HUSPR_ATTR_DISPOFF);
    }
    if (shown != 0 || (value / 10) != 0) {
        SprAttrReset(group, 1, HUSPR_ATTR_DISPOFF);
        digit = value / 10;
        HuSprAnmSet(group, 1, digit, 0);
        HuSprAnmModeSet(group, 1, HUSPR_ANM_FRAMES);
        value -= digit * 10;
    } else {
        SprAttrSet(group, 1, HUSPR_ATTR_DISPOFF);
    }
    SprAttrReset(group, 2, HUSPR_ATTR_DISPOFF);
    HuSprAnmSet(group, 2, value, 0);
    HuSprAnmModeSet(group, 2, HUSPR_ANM_FRAMES);
    SprAttrReset(group, 3, HUSPR_ATTR_DISPOFF);
}

// Makes a score smaller; time runs from 10 to 0.
void faceLift_ScoreShrink(s16 group, s16 time) {
    s16 i;

    for (i = 0; i < 4; i++) {
        SprScaleSet(group, i, time / 10.0f, time / 10.0f);
    }
}

// Moves a score.
void faceLift_ScorePosSet(s16 group, s16 x, s16 y) {
    SprPosSet(group, 0, x, y);
}
