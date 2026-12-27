// Board introduction: Luigi's Engine Room.

#include "common.h"
#include "2A6500.h"

s16 boardIntro_PipeMasuTbl[] = { 98, 102, 101, 99, 100, 0 };
s16 boardIntro_GateMasuTbl[] = { 74, 76, 75, 77, 78, 79, 80, 82, 83, 0 };
f32 boardIntro_GateAngleTbl[] = { 90.0f, 0.0f, 90.0f, 0.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f };
s16 boardIntro_GateModelTbl[] = { 119, 51 };
s16 boardIntro_GateTypeTbl[] = { 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0 };
Vec3f boardIntro_LuigiCameraPos[2] = { { 0.0f, 0.0f, -1078.0f }, { 1193.0f, 0.0f, 1014.0f } };

extern s16 mbMasuDispF;
s32 LoadBoardSpaces(s16 dir, s16 file);
void LoadInitialSpaceTextures(void);
void boardIntro_PipeCreateAll(void);
void boardIntro_GateSet(void);

void boardIntro_GateCreateAll(void);

void FreeBoardSpaces();
void FreeSpaceTexturesWrapper();
void boardIntro_PipeKillAll(void);
void boardIntro_GateKillAll(void);
s32 BoardSpaceGet(s16 index);
extern Object *boardIntro_PipeBaseObj;
extern Object *boardIntro_PipeObj[5];
void boardIntro_PipeCreate(s16 arg0);
void boardIntro_GateCreate(s16 arg0);
extern Object *boardIntro_GateBaseObj[];
extern Object *boardIntro_GateObj[9];
extern Object *boardIntro_NokoObj;
extern Vec3f boardIntro_NokoPos;
extern s32 boardIntro_NokoMotTbl[];
extern f32 boardIntro_NokoStartPosTbl[];
extern f32 boardIntro_NokoStartPosY[];
extern f32 boardIntro_NokoStartPosZ[];
extern u8 D_801102B0;

void boardIntro_GateDataSet(GateWork *arg0, s16 arg1);
s32 MBCameraPosMoveStart(Vec3f *, Vec3f *, f32);

void boardIntro_LuigiBoardInit(void) {
    LoadInitialSpaceTextures();
    LoadBoardSpaces(0xA, 0x49);
    mbMasuDispF = 0;
    boardIntro_PipeCreateAll();
    GwCommon.boardWork[2] = 3;
    boardIntro_GateCreateAll();
    boardIntro_GateSet();
}

void boardIntro_LuigiBoardKill(void) {
    boardIntro_PipeKillAll();
    boardIntro_GateKillAll();
    FreeBoardSpaces();
    FreeSpaceTexturesWrapper();
}

// Puts a pipe at its space on the map.
void boardIntro_PipeCreate(s16 no) {
    Object *pipe;

    if (boardIntro_PipeObj[no] == 0) {
        if (boardIntro_PipeBaseObj == 0) {
            pipe = MBModelCreate(0x16, NULL);
            MBModelTempAllocFree(pipe);
            boardIntro_PipeBaseObj = pipe;
        } else {
            pipe = MBModelParamCreate(boardIntro_PipeBaseObj);
        }
        pipe->flags |= 2;
        boardIntro_PipeObj[no] = pipe;
        HuVecCopy3F(&pipe->coords, BoardSpaceGet(boardIntro_PipeMasuTbl[no]) + 4);
        pipe->coords.y = 0.0f;
    }
}

void boardIntro_PipeCreateAll(void) {
    s32 i;

    boardIntro_PipeBaseObj = 0;
    for (i = 0; i < 5; i++) {
        boardIntro_PipeCreate(i);
    }
}

void boardIntro_PipeKillAll(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (boardIntro_PipeObj[i] != NULL) {
            MBModelKill(boardIntro_PipeObj[i]);
            boardIntro_PipeObj[i] = NULL;
        }
    }
}

// Puts a gate at its space on the map.
void boardIntro_GateCreate(s16 no) {
    Object *obj;
    s16 type;
    s16 file;

    if (boardIntro_GateObj[no] == NULL) {
        type = boardIntro_GateTypeTbl[no];
        file = boardIntro_GateModelTbl[type];
        if (boardIntro_GateBaseObj[type] == NULL) {
            obj = MBModelCreate(file, NULL);
            MBModelTempAllocFree(obj);
            boardIntro_GateBaseObj[type] = obj;
        } else {
            obj = MBModelParamCreate(boardIntro_GateBaseObj[type]);
        }
        obj->flags |= 2;
        boardIntro_GateObj[no] = obj;
        HuVecCopyXYZ(&obj->xScale, 1.0f, 2.0f, 1.0f);
        MBVecRotateY(&obj->rot, boardIntro_GateAngleTbl[no]);
        HuVecCopy3F(&obj->coords, (Vec3f *) (BoardSpaceGet(boardIntro_GateMasuTbl[no]) + 4));
        obj->coords.y = 0.0f;
    }
}

void boardIntro_GateCreateAll(void) {
    s32 i;

    boardIntro_GateBaseObj[0] = NULL;
    boardIntro_GateBaseObj[1] = NULL;
    for (i = 0; i < 9; i++) {
        boardIntro_GateObj[i] = NULL;
        boardIntro_GateCreate(i);
    }
}

void boardIntro_GateKillAll(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (boardIntro_GateObj[i] != NULL) {
            MBModelKill(boardIntro_GateObj[i]);
            boardIntro_GateObj[i] = NULL;
        }
    }
}

// Decides which gates are up for the current pattern.
void boardIntro_GateDataSet(GateWork *gate, s16 pattern) {
    s32 i;

    switch (pattern % 4) {
        case 0:
            gate[0].height = 1.0f;
            gate[1].height = 1.0f;
            gate[2].height = 0.1f;
            break;
        case 1:
        case 3:
            gate[0].height = 1.0f;
            gate[1].height = 0.1f;
            gate[2].height = 1.0f;
            break;
        case 2:
            gate[0].height = 0.1f;
            gate[1].height = 1.0f;
            gate[2].height = 1.0f;
            break;
    }
    switch (pattern % 2) {
        case 0:
            gate[3].height = 0.1f;
            gate[4].height = 1.0f;
            break;
        case 1:
            gate[3].height = 1.0f;
            gate[4].height = 0.1f;
            break;
    }
    switch (pattern % 2) {
        case 0:
            gate[5].height = 0.1f;
            gate[6].height = 1.0f;
            break;
        case 1:
            gate[5].height = 1.0f;
            gate[6].height = 0.1f;
            break;
    }
    switch (pattern % 2) {
        case 0:
            gate[7].height = 0.1f;
            gate[8].height = 1.0f;
            break;
        case 1:
            gate[7].height = 1.0f;
            gate[8].height = 0.1f;
            break;
    }
    for (i = 0; i < 9; i++) {
        if (gate[i].height >= 1.0f) {
            gate[i].openF = 1;
        } else {
            gate[i].openF = 0;
        }
    }
}

void boardIntro_GateHeightSet(s16 no, f32 height) {
    HuVecCopyXYZ((u8 *) boardIntro_GateObj[no] + 0x24, 1.0f, height, 1.0f);
}

void boardIntro_GateSet(void) {
    s32 i;

    boardIntro_GateDataSet(boardIntro_GateData, GwCommon.boardWork[2]);
    for (i = 0; i < 9; i++) {
        boardIntro_GateHeightSet(i, boardIntro_GateData[i].height);
    }
}

// Shows the map of Luigi's Engine Room.
void boardIntro_MapLuigi(void) {
    LoadBackgroundIndex(0x27);
    boardIntro_LuigiBoardInit();
    HuPrcSleep(2);
    MBCameraPos3DSet(&boardIntro_LuigiCameraPos[0]);
    PlayMusic(0x3A);
    SetFadeInTypeAndTime(2, 0x10);
    HuPrcSleep(0x10);
    MBBackThreadPriSet();
    HuPrcSleep(0x1E);
    HuPrcSleep(MBCameraPosMoveStart(&boardIntro_LuigiCameraPos[0], &boardIntro_LuigiCameraPos[1], 20.0f) + 20);
    HuAudSeqFadeOut(0x28);
    InitFadeOut(2, 0x14);
    HuPrcSleep(0x14);
    MBBackKill();
    boardIntro_LuigiBoardKill();
}

// A Koopa Troopa greets the players on Luigi's Engine Room.
void boardIntro_GreetLuigi(void) {
    s32 offset;
    s32 i;

    boardIntro_NokoObj = MBModelCreate(8, boardIntro_NokoMotTbl);
    offset = D_801102B0 * 0xC;
    boardIntro_NokoObj->coords.x = *(f32 *) ((u8 *) boardIntro_NokoStartPosTbl + offset);
    boardIntro_NokoObj->coords.y = *(f32 *) ((u8 *) boardIntro_NokoStartPosY + offset);
    boardIntro_NokoObj->coords.z = *(f32 *) ((u8 *) boardIntro_NokoStartPosZ + offset);
    MBVecDirGet(&boardIntro_NokoObj->coords, &boardIntro_NokoPos, &boardIntro_NokoObj->rot);
    MBFlagCreate(*boardIntro_NokoObj->omObj1->model);
    MBMotionSet(boardIntro_NokoObj, 2, 2);
    MBTweenMoveCreate(0, &boardIntro_NokoPos, 0x14, boardIntro_NokoObj);
    HuPrcSleep(5);
    HuPrcSleep(0xA);
    MBMotionShiftSetQuick(boardIntro_NokoObj, 0, 2);
    for (i = 0; i < 4; i++) {
        MBTweenTurnCreate(i, &boardIntro_NokoPos, 0xA, NULL);
        MBMotionShiftSetQuick(GwPlayer[i].player_obj, 3, 2);
    }
    HuPrcSleep(5);
    MBTweenTurnCreate(0, &GwPlayer->player_obj->coords, 0xA, boardIntro_NokoObj);
    HuPrcSleep(0xA);
}
