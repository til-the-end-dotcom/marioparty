// Board introduction: Wario's Battle Canyon.

#include "common.h"
#include "2A5E50.h"

s16 boardIntro_CannonMasuTbl[] = { 71, 73, 69, 70 };
s16 boardIntro_CannonAimTbl1[] = { 98, 95, 96, 97 };
s16 boardIntro_CannonAimTbl2[] = { 96, 97, 98, 95 };
Vec3f boardIntro_WarioCameraPos[2] = { { 1035.0f, 0.0f, -1209.0f }, { -1318.0f, 0.0f, 456.0f } };

extern s16 mbMasuDispF;
s32 LoadBoardSpaces(s16 dir, s16 file);
void LoadInitialSpaceTextures(void);
void boardIntro_CannonCreateAll(void);

void FreeBoardSpaces();
void FreeSpaceTexturesWrapper();
void boardIntro_CannonKillAll(void);
s32 BoardSpaceGet(s16 index);
void MBModelDirMasuSet(Object* arg0, s16 arg1);
// The other cannons are copies of this one.
extern Object *boardIntro_CannonBaseObj;
extern Object *boardIntro_CannonObj[4];
void boardIntro_CannonCreate(s16 arg0);
s32 MBCameraPosMoveStart(Vec3f *, Vec3f *, f32);

void boardIntro_WarioBoardInit(void) {
    LoadInitialSpaceTextures();
    LoadBoardSpaces(0xA, 0x48);
    mbMasuDispF = 0;
    GwCommon.boardWork[0xF] = 0;
    boardIntro_CannonCreateAll();
}

void boardIntro_WarioBoardKill(void) {
    boardIntro_CannonKillAll();
    FreeBoardSpaces();
    FreeSpaceTexturesWrapper();
}

// Puts a cannon at its space on the map.
void boardIntro_CannonCreate(s16 no) {
    Object *cannon;

    if (boardIntro_CannonObj[no] == 0) {
        if (boardIntro_CannonBaseObj == 0) {
            cannon = MBModelCreate(0x43, NULL);
            MBModelTempAllocFree(cannon);
            boardIntro_CannonBaseObj = cannon;
        } else {
            cannon = MBModelParamCreate(boardIntro_CannonBaseObj);
        }
        cannon->flags |= 2;
        boardIntro_CannonObj[no] = cannon;
        HuVecCopyXYZ(&cannon->xScale, 0.8f, 0.8f, 0.8f);
        HuVecCopy3F(&cannon->coords, BoardSpaceGet(boardIntro_CannonMasuTbl[no]) + 4);
        if (GwCommon.boardWork[0xF] == 0) {
            MBModelDirMasuSet(cannon, boardIntro_CannonAimTbl1[no]);
        } else {
            MBModelDirMasuSet(cannon, boardIntro_CannonAimTbl2[no]);
        }
    }
}

void boardIntro_CannonCreateAll(void) {
    s32 i;

    boardIntro_CannonBaseObj = 0;
    for (i = 0; i < 4; i++) {
        boardIntro_CannonCreate(i);
    }
}

void boardIntro_CannonKillAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (boardIntro_CannonObj[i] != NULL) {
            MBModelKill(boardIntro_CannonObj[i]);
            boardIntro_CannonObj[i] = NULL;
        }
    }
}

// Shows the map of Wario's Battle Canyon.
void boardIntro_MapWario(void) {
    LoadBackgroundIndex(0x1B);
    boardIntro_WarioBoardInit();
    HuPrcSleep(2);
    MBCameraPos3DSet(&boardIntro_WarioCameraPos[0]);
    PlayMusic(0x3A);
    SetFadeInTypeAndTime(2, 0x10);
    HuPrcSleep(0x10);
    MBBackThreadPriSet();
    HuPrcSleep(0x1E);
    HuPrcSleep(MBCameraPosMoveStart(&boardIntro_WarioCameraPos[0], &boardIntro_WarioCameraPos[1], 18.0f) + 20);
    HuAudSeqFadeOut(0x28);
    InitFadeOut(2, 0x14);
    HuPrcSleep(0x14);
    MBBackKill();
    boardIntro_WarioBoardKill();
}

void MBSprSlotInit(void);
s32 MBSprSlotCreate(s32 dataNum, u16 prio, s16 x, s16 y);
void MBSprSlotAttrSet(s32 index, s32 attr);
void MBSprSlotAttrReset(s32 index, s32 attr);
void MBEffSlotKill(s32 index);

// Koopa Troopa arrives as a cannonball.
void boardIntro_GreetWario(void) {
    s32 effect;
    s32 particles;
    Object *obj;
    s32 i;
    s32 j;
    Vec3f pos; // Set but never read; the ROM has the instructions.
    f32 x;

    MBSprSlotInit();
    MBEffSlotInit();
    effect = MBEffSlotCreate(38, 32);
    MBEffSlotScaleSet(effect, 4.0f, 4.0f, 4.0f);
    particles = MBSprSlotCreate(0xA0149, 0x47EA, 60, 180);
    MBSprSlotAttrSet(particles, 0x8000);
    obj = boardIntro_BallObj = MBModelCreate(56, NULL);
    pos.x = obj->coords.x = boardIntro_NokoStartPosTbl[D_801102B0].x;
    pos.y = obj->coords.y = boardIntro_NokoStartPosTbl[D_801102B0].y;
    pos.z = obj->coords.z = boardIntro_NokoStartPosTbl[D_801102B0].z;
    obj->coords.x += 1000.0f;
    obj->coords.y += 1000.0f;
    obj = boardIntro_NokoObj = MBModelCreate(8, NULL);
    obj->coords.x = boardIntro_NokoStartPosTbl[D_801102B0].x;
    obj->coords.y = boardIntro_NokoStartPosTbl[D_801102B0].y;
    obj->coords.z = boardIntro_NokoStartPosTbl[D_801102B0].z;
    MBTweenTurnCreate(0, &GwPlayer[0].player_obj->coords, 10, obj);
    MBFlagCreate(*boardIntro_NokoObj->omObj1->model);
    MBModelDispOff(boardIntro_NokoObj);
    MBTweenMoveCreate(0, &boardIntro_NokoPos, 20, boardIntro_BallObj);
    HuPrcSleep(18);
    MBModelKill(boardIntro_BallObj);
    MBSprSlotAttrReset(particles, 0x8000);
    for (i = 0; i < 30; i++) {
        for (j = 0; j < 2; j++) {
            x = (rand8() & 127) + boardIntro_NokoPos.x - 63.0f + 70.0f;
            MBEffSlotStart(effect, x, (rand8() & 127) + boardIntro_NokoPos.y - 63.0f - 20.0f, boardIntro_NokoPos.z + 100.0f, 1);
        }
        HuPrcVSleep();
    }
    MBSprSlotKillAll();
    MBModelDispOn(boardIntro_NokoObj);
    for (i = 0; i < 4; i++) {
        MBTweenTurnCreate(i, &boardIntro_NokoObj->coords, 10, NULL);
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 3, 0);
    }
    HuPrcSleep(10);
    for (i = 0; i < 4; i++) {
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 2, 2);
    }
    HuPrcSleep(20);
    for (i = 0; i < 4; i++) {
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 3, 2);
    }
    MBEffSlotKill(effect);
}
