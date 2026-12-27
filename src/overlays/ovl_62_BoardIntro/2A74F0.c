// Board introduction: Bowser's Magma Mountain.

#include "common.h"
#include "2A74F0.h"

extern Object *boardIntro_NokoObj;
extern Vec3f boardIntro_NokoPos;
extern s32 boardIntro_NokoMotTbl[];
extern f32 boardIntro_NokoStartPosTbl[];
extern f32 boardIntro_NokoStartPosY[];
extern f32 boardIntro_NokoStartPosZ[];
extern u8 D_801102B0;

s32 MBCameraPosMoveStart(Vec3f *, Vec3f *, f32);

// Shows the map of Bowser's Magma Mountain.
void boardIntro_MapKoopa(void) {
    LoadBackgroundIndex(0x38);
    HuPrcSleep(2);
    MBCameraPos3DSet(&boardIntro_KoopaCameraPos[0]);
    PlayMusic(0x3A);
    SetFadeInTypeAndTime(2, 0x10);
    HuPrcSleep(0x10);
    MBBackThreadPriSet();
    HuPrcSleep(0x1E);
    HuPrcSleep(MBCameraPosMoveStart(&boardIntro_KoopaCameraPos[0], &boardIntro_KoopaCameraPos[1], 15.0f) + 20);
    HuAudSeqFadeOut(0x28);
    InitFadeOut(2, 0x14);
    HuPrcSleep(0x14);
    MBBackKill();
}

// A Koopa Troopa greets the players on Bowser's Magma Mountain.
void boardIntro_GreetKoopa(void) {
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
