// Board introduction: DK's Jungle Adventure.

#include "common.h"
#include "2A51E0.h"

Vec3f boardIntro_DonkeyCameraPos[] = { { -1440.0f, 0.0f, -978.0f }, { 849.0f, 0.0f, 704.0f } };
Unk_800FD678_BoardIntro boardIntro_DonkeyModelPos = { 0xC2DB178D, 0xC32772B0, 0xC48D3CA4 };

extern Object *boardIntro_NokoObj;
extern Vec3f boardIntro_NokoPos;
extern s32 boardIntro_NokoMotTbl[];
extern f32 boardIntro_NokoStartPosTbl[];
extern f32 boardIntro_NokoStartPosY[];
extern f32 boardIntro_NokoStartPosZ[];
extern u8 D_801102B0;

s32 MBCameraPosMoveStart(Vec3f *, Vec3f *, f32);

// Shows the map of DK's Jungle Adventure.
void boardIntro_MapDonkey(void) {
    LoadBackgroundIndex(0);
    HuPrcSleep(2);
    MBCameraPos3DSet(&boardIntro_DonkeyCameraPos[0]);
    PlayMusic(0x3A);
    SetFadeInTypeAndTime(2, 0x10);
    HuPrcSleep(0x10);
    MBBackThreadPriSet();
    HuPrcSleep(30);
    HuPrcSleep(MBCameraPosMoveStart(&boardIntro_DonkeyCameraPos[0], &boardIntro_DonkeyCameraPos[1], 19.0f) + 20);
    HuAudSeqFadeOut(0x28);
    InitFadeOut(2, 0x14);
    HuPrcSleep(20);
    MBBackKill();
    boardIntro_DemoModel[0] = LoadFormFile(0xA009C, 0x2B9);
    Hu3DModelPosSet((s16) boardIntro_DemoModel[0], boardIntro_DonkeyCameraPos[2].x, boardIntro_DonkeyCameraPos[2].y, boardIntro_DonkeyCameraPos[2].z);
    Hu3DMotionAttrChange((s16) boardIntro_DemoModel[0], 2, 1);
}

// A Koopa Troopa greets the players on DK's Jungle Adventure.
void boardIntro_GreetDonkey(void) {
    s32 offset;
    s32 i;

    boardIntro_NokoObj = MBModelCreate(8, boardIntro_NokoMotTbl);
    offset = D_801102B0 * 0xC;
    boardIntro_NokoObj->coords.x = *(f32 *) ((u8 *) boardIntro_NokoStartPosTbl + offset);
    boardIntro_NokoObj->coords.y = *(f32 *) ((u8 *) boardIntro_NokoStartPosY + offset);
    boardIntro_NokoObj->coords.z = *(f32 *) ((u8 *) boardIntro_NokoStartPosZ + offset);
    MBVecDirGet(&boardIntro_NokoObj->coords, &GwPlayer->player_obj->coords, &boardIntro_NokoObj->rot);
    MBFlagCreate(*boardIntro_NokoObj->omObj1->model);
    MBMotionSet(boardIntro_NokoObj, 2, 2);
    MBTweenMoveCreate(0, &boardIntro_NokoPos, 0xA, boardIntro_NokoObj);
    HuPrcSleep(0xA);
    MBMotionShiftSetQuick(boardIntro_NokoObj, 0, 2);
    for (i = 0; i < 4; i++) {
        MBTweenTurnCreate(i, &boardIntro_NokoPos, 0xA, NULL);
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 3, 2);
    }
    HuPrcSleep(0xA);
}
