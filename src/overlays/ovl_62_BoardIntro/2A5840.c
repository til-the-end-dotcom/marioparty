// Board introduction: Yoshi's Tropical Island.

#include "common.h"
#include "2A5840.h"

Vec3f boardIntro_YoshiCameraPos[2] = { { -220.0f, 0.0f, -65.0f }, { -1303.0f, 0.0f, 579.0f } };
YoshiDemoPos boardIntro_YoshiDemoPos = { -500.0f, 0.0f, -87.0f, 89.0f, 0.0f, -87.0f };
Vec3f boardIntro_YoshiNokoPos1 = { -1750.0f, 0.0f, -5000.0f };
Vec3f boardIntro_YoshiNokoPos2 = { -650.0f, 0.0f, 350.0f };
YoshiRingPos boardIntro_YoshiRingPos = { 89.0f, 0.0f, -87.0f };
s32 boardIntro_YoshiNokoMotTbl[] = { 4, 0xA0072, 0xA0073, 0xA0074, 0xA00B6 };

s32 MBCameraPosMoveStart(Vec3f *, Vec3f *, f32);

// Shows the map of Yoshi's Tropical Island.
void boardIntro_MapYoshi(void) {
    Object *ring[7];
    f32 angle;
    s32 i;

    LoadBackgroundIndex(0x12);
    HuPrcSleep(2);
    MBCameraPos3DSet(&boardIntro_YoshiCameraPos[0]);
    boardIntro_DemoObj[0] = MBModelCreate(0x66, NULL);
    boardIntro_DemoObj[1] = MBModelCreate(0x65, NULL);
    boardIntro_DemoObj[0]->coords.x = boardIntro_YoshiDemoPos.x0;
    boardIntro_DemoObj[0]->coords.y = boardIntro_YoshiDemoPos.y0;
    boardIntro_DemoObj[0]->coords.z = boardIntro_YoshiDemoPos.z0;
    boardIntro_DemoObj[1]->coords.x = boardIntro_YoshiDemoPos.x1;
    boardIntro_DemoObj[1]->coords.y = boardIntro_YoshiDemoPos.y1;
    boardIntro_DemoObj[1]->coords.z = boardIntro_YoshiDemoPos.z1;
    MBVecDirGet(&boardIntro_DemoObj[0]->coords, &boardIntro_DemoObj[1]->coords, &boardIntro_DemoObj[0]->rot);
    MBVecDirGet(&boardIntro_DemoObj[1]->coords, &boardIntro_DemoObj[0]->coords, &boardIntro_DemoObj[1]->rot);
    for (i = 0; i < 7; i++) {
        ring[i] = MBModelCreate(0x75, NULL);
        angle = (i * 51 + 30) * 0.017453292519943295;
        HuVecCopyXYZ(&ring[i]->coords, sinf(angle) * 270.0f + boardIntro_YoshiRingPos.x, boardIntro_YoshiRingPos.y - 20.0f, cosf(angle) * 270.0f + boardIntro_YoshiRingPos.z);
    }
    PlayMusic(0x3A);
    SetFadeInTypeAndTime(2, 20);
    HuPrcSleep(20);
    MBBackThreadPriSet();
    HuPrcSleep(30);
    HuPrcSleep(MBCameraPosMoveStart(&boardIntro_YoshiCameraPos[0], &boardIntro_YoshiCameraPos[1], 10.0f) + 20);
    HuAudSeqFadeOut(40);
    InitFadeOut(2, 20);
    HuPrcSleep(20);
    MBBackKill();
    MBModelKill(boardIntro_DemoObj[0]);
    MBModelKill(boardIntro_DemoObj[1]);
    boardIntro_DemoObj[0] = NULL;
    boardIntro_DemoObj[1] = NULL;
    for (i = 0; i < 7; i++) {
        MBModelKill(ring[i]);
    }
}

void MBEffSlotKill(s32 index);

// Koopa Troopa slides in on a shell.
void boardIntro_GreetYoshi(void) {
    s32 effect;
    s32 i;

    MBEffSlotInit();
    effect = MBEffSlotCreate(0xA0146, 32);
    MBEffSlotScaleSet(effect, 4.0f, 4.0f, 4.0f);
    boardIntro_NokoObj = MBModelCreate(8, boardIntro_YoshiNokoMotTbl);
    HuVecCopyXYZ(&boardIntro_NokoObj->coords, boardIntro_NokoStartPosTbl[D_801102B0].x, boardIntro_NokoStartPosTbl[D_801102B0].y, boardIntro_NokoStartPosTbl[D_801102B0].z);
    MBVecDirGet(&boardIntro_NokoObj->coords, &Hu3DCameraCur->pos, &boardIntro_NokoObj->rot);
    MBFlagCreate(*boardIntro_NokoObj->omObj1->model);
    MBMotionSet(boardIntro_NokoObj, 3, 2);
    boardIntro_DemoObj[0] = MBModelCreate(0x6F, NULL);
    boardIntro_DemoObj[0]->flags |= 1;
    HuVecCopyXYZ(&boardIntro_DemoObj[0]->coords, boardIntro_NokoStartPosTbl[D_801102B0].x, boardIntro_NokoStartPosTbl[D_801102B0].y, boardIntro_NokoStartPosTbl[D_801102B0].z);
    MBTweenMoveCreate(0, &boardIntro_YoshiNokoPos1, 10, boardIntro_NokoObj);
    MBTweenMoveCreate(0, &boardIntro_YoshiNokoPos1, 10, boardIntro_DemoObj[0]);
    HuPrcSleep(10);
    MBTweenMoveCreate(0, &boardIntro_YoshiNokoPos2, 40, boardIntro_NokoObj);
    MBTweenMoveCreate(0, &boardIntro_YoshiNokoPos2, 40, boardIntro_DemoObj[0]);
    for (i = 0; i < 40; i++) {
        if (!(i & 1)) {
            MBEffSlotStart(effect, boardIntro_NokoObj->coords.x, boardIntro_NokoObj->coords.y, boardIntro_NokoObj->coords.z, 1);
        }
        HuPrcVSleep();
    }
    MBMotionShiftSetQuick(boardIntro_NokoObj, 0, 2);
    MBTweenMoveCreate(0, &boardIntro_NokoPos, 20, boardIntro_NokoObj);
    MBModelVelYZSet(boardIntro_NokoObj, 20.0f, -2.0f);
    HuPrcSleep(10);
    for (i = 0; i < 4; i++) {
        MBTweenTurnCreate(i, &boardIntro_NokoPos, 10, NULL);
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 3, 2);
    }
    HuPrcSleep(10);
    for (i = 0; i < 4; i++) {
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 2, 2);
    }
    MBTweenTurnCreate(0, &GwPlayer[0].player_obj->coords, 10, boardIntro_NokoObj);
    for (i = 0; i < 4; i++) {
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 3, 2);
    }
    MBEffSlotKill(effect);
}
