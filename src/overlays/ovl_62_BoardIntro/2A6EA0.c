// Board introduction: Mario's Rainbow Castle.

#include "common.h"
#include "2A6EA0.h"

Vec3f boardIntro_MarioCameraPos[4] = {
    { -1182.0f, 0.0f, 726.0f },
    { -4.0f, 0.0f, -1249.0f },
    { 1244.0f, 0.0f, 727.0f },
    { 510.0f, 410.0f, 450.0f }
};

Vec3f boardIntro_CloudGoal1 = { -345.0f, 260.0f, 1800.0f };
Vec3f boardIntro_CloudGoal2 = { -895.0f, 260.0f, 1800.0f };
CloudPos boardIntro_CloudPos[2] = { { -413.0f, 210.0f, 1368.0f }, { 70.0f, 150.0f, 2834.0f } };
Vec3f boardIntro_KoopaCameraPos[2] = { { 4.0f, 0.0f, -1335.0f }, { 1326.0f, 0.0f, 982.0f } };

typedef struct CloudTurnWork {
/* 0x00 */ char pad_00[0x28];
/* 0x28 */ f32 angle;
/* 0x2C */ char pad_2C[0x20];
/* 0x4C */ u8 state;
/* 0x4D */ u8 timer;
/* 0x4E */ u8 count;
} CloudTurnWork;

s32 MBCameraPosMoveFast(Vec3f *, Vec3f *);

// Shows the map of Mario's Rainbow Castle.
void boardIntro_MapMario(void) {
    LoadBackgroundIndex(0x2F);
    HuPrcSleep(2);
    MBCameraPos3DSet(&boardIntro_MarioCameraPos[0]);
    PlayMusic(0x3A);
    SetFadeInTypeAndTime(2, 0x10);
    HuPrcSleep(0x10);
    MBBackThreadPriSet();
    HuPrcSleep(0x1E);
    HuPrcSleep(MBCameraPosMoveFast(&boardIntro_MarioCameraPos[0], &boardIntro_MarioCameraPos[1]) + 20);
    HuPrcSleep(MBCameraPosMoveFast(&boardIntro_MarioCameraPos[1], &boardIntro_MarioCameraPos[2]) + 30);
    HuAudSeqFadeOut(0x28);
    InitFadeOut(2, 0x14);
    HuPrcSleep(0x14);
    MBBackKill();
}

// Turns the second cloud over and back again.
void boardIntro_CloudTurnMain(CloudTurnWork *work) {
    f32 angle;
    f32 angle2;
    u8 state;

    state = work->state;
    switch (state) {                              /* irregular */
    case 0:
    case 2:
        work->timer = work->timer - 1;
        if (work->timer == 0) {
            work->count = work->count - 1;
            if (work->count == 0) {
                work->state = work->state + 1;
                return;
            }
        }
        return;
    case 1:
        angle = work->angle + 1.0f;
        work->angle = angle;
        boardIntro_DemoObj[1]->rot.x = -sinf((angle * 0.017453292519943295));
        boardIntro_DemoObj[1]->rot.z = -cosf((work->angle * 0.017453292519943295));
        if (work->angle >= 180.0f) {
            work->state = 2;
            work->count = 1;
            return;
        }
        break;
    case 3:
        angle2 = work->angle + 1.0f;
        work->angle = angle2;
        boardIntro_DemoObj[1]->rot.x = -sinf((angle2 * 0.017453292519943295));
        boardIntro_DemoObj[1]->rot.z = -cosf((work->angle * 0.017453292519943295));
        if (work->angle >= 360.0f) {
            work->state = 0;
            work->count = 5;
            work->angle = 0.0f;
        }
        break;
    }
}

// Koopa Troopa rides in on a cloud.
void boardIntro_GreetMario(void) {
    Object *obj;
    s32 i;

    obj = boardIntro_NokoObj = MBModelCreate(8, NULL);
    obj->coords.x = boardIntro_NokoStartPosTbl[D_801102B0].x;
    obj->coords.y = boardIntro_NokoStartPosTbl[D_801102B0].y;
    obj->coords.z = boardIntro_NokoStartPosTbl[D_801102B0].z;
    MBVecDirGet(&obj->coords, &Hu3DCameraCur->pos, &obj->rot);
    MBFlagCreate(*boardIntro_NokoObj->omObj1->model);
    boardIntro_DemoObj[0] = MBModelCreate(18, NULL);
    boardIntro_DemoObj[0]->coords.x = boardIntro_NokoStartPosTbl[D_801102B0].x;
    boardIntro_DemoObj[0]->coords.y = boardIntro_NokoStartPosTbl[D_801102B0].y;
    boardIntro_DemoObj[0]->coords.z = boardIntro_NokoStartPosTbl[D_801102B0].z;
    MBVecDirGet(&boardIntro_DemoObj[0]->coords, &Hu3DCameraCur->pos, &boardIntro_DemoObj[0]->rot);
    boardIntro_DemoObj[1] = MBModelCreate(18, NULL);
    boardIntro_DemoObj[1]->coords.x = boardIntro_CloudPos[0].x;
    boardIntro_DemoObj[1]->coords.y = boardIntro_CloudPos[0].y;
    boardIntro_DemoObj[1]->coords.z = boardIntro_CloudPos[0].z;
    boardIntro_DemoObj[1]->rot.z = -1.0f;
    boardIntro_DemoObj[1]->omObj1->rot.x = 15.0f;
    HuVecCopyXYZ(&boardIntro_DemoObj[1]->xScale, 0.8f, 0.8f, 0.8f);
    MBModelDispOff(boardIntro_DemoObj[1]);
    boardIntro_DemoTaskObj[1] = omAddObj(0x1000, 0, 0, -1, boardIntro_CloudTurnMain);
    boardIntro_DemoTaskObj[1]->work[0] = 0;
    boardIntro_DemoTaskObj[1]->work[1] = 0;
    boardIntro_DemoTaskObj[1]->work[2] = 5;
    boardIntro_DemoTaskObj[1]->rot.y = 0.0f;
    {
        Vec3f down = { 0.0f, -450.0f, 0.0f };
        Vec3f up = { 0.0f, 100.0f, 0.0f };

        MBTweenArcCreate(boardIntro_NokoObj, &boardIntro_CloudGoal1, 50, &down);
        MBTweenArcCreate(boardIntro_DemoObj[0], &boardIntro_CloudGoal1, 50, &down);
        HuPrcSleep(49);
        MBTweenArcCreate(boardIntro_DemoObj[0], &boardIntro_CloudGoal2, 20, &up);
    }
    MBModelDispOn(boardIntro_DemoObj[1]);
    MBModelVelYZSet(boardIntro_NokoObj, 15.0f, -2.0f);
    boardIntro_NokoObj->height = boardIntro_NokoObj->coords.y;
    boardIntro_NokoObj->coords.y = 0.0f;
    MBTweenMoveCreate(0, &boardIntro_NokoPos, 20, boardIntro_NokoObj);
    MBModelJumpWait(boardIntro_NokoObj);
    for (i = 0; i < 4; i++) {
        MBTweenTurnCreate(i, &boardIntro_NokoPos, 10, NULL);
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 3, 2);
    }
    MBTweenTurnCreate(0, &GwPlayer[0].player_obj->coords, 10, boardIntro_NokoObj);
    HuPrcSleep(10);
    MBModelKill(boardIntro_DemoObj[0]);
    boardIntro_DemoObj[0] = NULL;
}
