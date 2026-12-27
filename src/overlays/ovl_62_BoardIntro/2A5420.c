// Board introduction: Peach's Birthday Cake.

#include "common.h"
#include "2A5420.h"

Vec3f boardIntro_PeachCameraPos[2] = { { -482.0f, 0.0f, 0.0f }, { -1276.0f, 0.0f, 758.0f } };

s32 MBCameraPosMoveStart(Vec3f *, Vec3f *, f32);

// Shows the map of Peach's Birthday Cake.
void boardIntro_MapPeach(void) {
    LoadBackgroundIndex(7);
    HuPrcSleep(2);
    MBCameraPos3DSet(&boardIntro_PeachCameraPos[0]);
    PlayMusic(0x3A);
    SetFadeInTypeAndTime(2, 0x10);
    HuPrcSleep(0x10);
    MBBackThreadPriSet();
    HuPrcSleep(0x1E);
    HuPrcSleep(MBCameraPosMoveStart(&boardIntro_PeachCameraPos[0], &boardIntro_PeachCameraPos[1], 8.0f) + 20);
    HuAudSeqFadeOut(0x28);
    InitFadeOut(2, 0x14);
    HuPrcSleep(0x14);
    MBBackKill();
}

// Koopa Troopa comes down on a spoon and jumps off.
void boardIntro_GreetPeach(void) {
    Vec3f pos;
    Object *noko;
    s32 i;
    s32 j;

    pos.x = boardIntro_NokoStartPosTbl[D_801102B0].x;
    pos.y = boardIntro_NokoStartPosTbl[D_801102B0].y;
    pos.z = boardIntro_NokoStartPosTbl[D_801102B0].z;
    noko = boardIntro_NokoObj = MBModelCreate(8, NULL);
    noko->coords.x = pos.x;
    noko->coords.y = 0.0f;
    noko->coords.z = pos.z;
    noko->height = pos.y;
    MBVecDirGet(&noko->coords, &GwPlayer[0].player_obj->coords, &noko->rot);
    boardIntro_SpoonModel = LoadFormFile(0xA00A5, 0x2A9);
    Hu3DModelPosSet(boardIntro_SpoonModel, pos.x, pos.y, pos.z);
    Hu3DModelRotSet(boardIntro_SpoonModel, 0.0f, 70.0f, 0.0f);
    MBFlagCreate(*boardIntro_NokoObj->omObj1->model);
    for (i = boardIntro_NokoObj->height / 5.0f; i >= 40; i -= 2) {
        if (i == 80) {
            for (j = 0; j < 4; j++) {
                MBTweenTurnCreate(j, &pos, 20, NULL);
                MBMotionShiftSetQuick(GwPlayer[j].player_obj, 3, 0);
                MBMotionEndShiftSet(GwPlayer[j].player_obj, 2, 2);
            }
        }
        pos.y = i * 5.0f;
        boardIntro_NokoObj->height = pos.y;
        Hu3DModelPosSet(boardIntro_SpoonModel, pos.x, pos.y, pos.z);
        HuPrcVSleep();
    }
    i += 2;
    HuPrcSleep(10);
    pos.x = 0.0f;
    pos.y = 15.0f;
    pos.z = 0.0f;
    while (1) {
        boardIntro_NokoObj->height = i * 5.0f + pos.x;
        Hu3DModelPosSet(boardIntro_SpoonModel, boardIntro_NokoStartPosTbl[D_801102B0].x + pos.z, i * 5.0f, boardIntro_NokoStartPosTbl[D_801102B0].z);
        if (i * 5.0f + pos.x <= 0.0f) {
            break;
        }
        pos.x += pos.y;
        pos.y -= 2.0f;
        pos.z -= 10.0f;
        HuPrcVSleep();
    }
    boardIntro_NokoObj->height = 0.0f;
    for (j = 0; j < 4; j++) {
        MBMotionShiftSetQuick(GwPlayer[j].player_obj, 3, 2);
    }
}
