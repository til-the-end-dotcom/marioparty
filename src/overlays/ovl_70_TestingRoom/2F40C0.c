// Testing room, not reached in the normal game: four characters, several kinds of floor and a Spiny Shell, to try out
// the movement and hit checks that the minigames use. L and R together leave it.

#include "common.h"
#include "2F40C0.h"

// Time that loading the first player takes. Only measured, never shown.
u32 testingRoom_PlayerLoadTime = 0;
u32 testingRoom_StartTime = 0;
s32 testingRoom_PlayTime = 1860;
u32 testingRoom_FinishTime = 0;
s32 testingRoom_ExitTime = 0;
f32 testingRoom_LiftSpeedY = 60.0f;

void MgPlayerHitFlagSet(omObjData *obj, u8 index, s8 value);

// Sets up the room.
void testingRoom_OvlEntry(void) {
    u8 camera;

    Hu3DAnimInit(0x32);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x20);
    omInitObjMan(0x32, 0);
    omSysObjInit();
    MgPlayStatInitSet();
    omCameraInit(1);
    camera = omCameraViewAdd();
    ScissorSet(camera, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(camera, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 8000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgPhysicsInit();
    MgFallSpeedStart = 0;
    MgShadowTypeSet(1);
    MgKnockbackF = 0;
    MgStageObjSet(MgFloorObjNum);
    
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, &testingRoom_MainFloorInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 2, 0, -1, &testingRoom_LiftInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, &testingRoom_SeesawInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, &testingRoom_StepInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, &testingRoom_StageInit);
    
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 0xA, 0x3C, -1, &testingRoom_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 9, 0x3C, -1, &testingRoom_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 9, 0x3C, -1, &testingRoom_Player3Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 9, 0x3C, -1, &testingRoom_Player4Init);
    
    MgObjs[MgObjNum++] = omAddObj(3, 5, 0, -1, &testingRoom_Shell1Init);
    MgObjs[MgObjNum++] = omAddObj(3, 1, 0, -1, &testingRoom_Item1Init);
    
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    MgAccelDiv = 10.0f;
    SetFadeInTypeAndTime(0, 0x10);
}

// Runs the state of the game: start, play, finish and exit.
void testingRoom_MainFloorMain(void) {
    s32 i;
    f32* src;
    f32* dst;

    MgPlayStatUpdate();
    switch (mgPlayStat) {
    case 0:
        if (testingRoom_StartTime >= 0x1F) {
            MgPlayStatGameSet();
        }
        testingRoom_StartTime += 2;
        break;
    case 1:
        testingRoom_PlayTime -= 2;
        if ((ContBtn[0] & 0x30) == 0x30) { //ContBtn maybe not an array
            omOvlReturnEx(1);
        }
        break;
    case 2:
        if (testingRoom_FinishTime == 0) {
            HuSndMusFadeOut(0xB4);
        }
        
        if (testingRoom_FinishTime > 0xB4) {
            MgPlayStatExitSet();
        }
        
        testingRoom_FinishTime += 2;
        break;
    case 3:
        if (testingRoom_ExitTime == 0) {
            HuSndMusFadeOut(0xB4);
        }
        testingRoom_ExitTime += 2;
        break;
    }

    for (i = 0; i < MgPlayerNum; i++) {
        dst = &((unkGlobalStruct_00*) MgPlayerObjs[i]->data)->unk_60;
        src = &CRot.y;
        *dst = *src;
    }
}

// Floor 0: the large ground.
void testingRoom_MainFloorInit(omObjData* obj) {
    unkGlobalStruct_02* floor;

    obj->model[0] = ModelRead(0x380004, 0x99);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], 0.0f, obj->trans.y, obj->trans.z);
    floor = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    obj->data = floor;
    memset(floor, 0, sizeof(unkGlobalStruct_02));
    obj->func_ptr = &testingRoom_MainFloorMain;
    floor->unk_04 = 1;
    Center.x = 8.0f;
    Center.y = 110.0f;
    Center.z = -86.0f;
    CRot.x = 312.7f;
    CZoom = 2616.0f;
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.6f);
    MgFloorTiltScaleSet(obj, 25.0f);
    floor->unk_05 = 0;
}

// Floor 1: a block that moves up and down.
void testingRoom_LiftInit(omObjData* obj) {
    unkGlobalStruct_02* floor;

    obj->model[0] = ModelRead(0x380008, 0x899);
    obj->trans.x = -1500.0f;
    obj->trans.y = 75.0f;
    obj->trans.z = 1200.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    floor = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    obj->data = floor;
    memset(floor, 0, sizeof(unkGlobalStruct_02));
    obj->func_ptr = &testingRoom_LiftMain;
    floor->unk_04 = 1;
    MgObjBoxWallSet(obj, 160.0f, 160.0f, -100.0f, -100.0f, 100.0f, 100.0f);
    MgFloorSlowdownSet(obj, 0.3f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    floor->unk_05 = 1;
}

// Floor 2: a plate that tilts under the players.
void testingRoom_SeesawInit(omObjData* obj) {
    unkGlobalStruct_02* floor;

    obj->model[0] = ModelRead(0x380000, 0x899);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    floor = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    obj->data = floor;
    memset(floor, 0, sizeof(unkGlobalStruct_02));
    obj->func_ptr = &testingRoom_SeesawMain;
    floor->unk_04 = 1;
    MgObjFlagSet(obj, 4, 0.0f);
    MgObjTiltStandSet(obj);
    MgFloorSlowdownSet(obj, 0.5f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    MgFloorTiltScaleSet(obj, 20.0f);
    floor->unk_05 = 2;
}

// Floor 3: a fixed block.
void testingRoom_StepInit(omObjData* obj) {
    unkGlobalStruct_02* floor;

    obj->model[0] = ModelRead(0x380006, 0x899);
    obj->trans.x = 0.0f;
    obj->trans.y = 125.0f;
    obj->trans.z = 1700.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, 1700.0f);
    floor = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    obj->data = floor;
    memset(floor, 0, sizeof(unkGlobalStruct_02));
    obj->func_ptr = &testingRoom_StepMain;
    floor->unk_04 = 1;
    MgObjFlagSet(obj, 4, 0.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    floor->unk_05 = 3;
}

// Floor 4: a fixed block of double size.
void testingRoom_StageInit(omObjData* obj) {
    unkGlobalStruct_02* floor;

    obj->model[0] = ModelRead(0x380006, 0x899);
    obj->trans.z = 1000.0f;
    floor = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    obj->data = floor;
    memset(floor, 0, sizeof(unkGlobalStruct_02));
    obj->func_ptr = NULL;
    floor->unk_04 = 1;
    MgObjNoBounceSet(obj);
    MgObjBoxWallSet(obj, 250.0f, 250.0f, -250.0f, -250.0f, 250.0f, 250.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorTiltScaleSet(obj, 15.0f);
    MgObjScaleSet(obj, 2.0f, 2.0f, 2.0f);
    floor->unk_05 = 4;
}

// Unused in the game: like StageInit, at another place.
void testingRoom_Stage2Init(omObjData* obj) {
    unkGlobalStruct_02* floor;

    obj->model[0] = ModelRead(0x380006, 0x899);
    obj->trans.x = 0.0f;
    floor = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    obj->data = floor;
    memset(floor, 0, sizeof(unkGlobalStruct_02));
    obj->func_ptr = NULL;
    floor->unk_04 = 1;
    MgObjNoBounceSet(obj);
    MgObjBoxWallSet(obj, 250.0f, 250.0f, -250.0f, -250.0f, 250.0f, 250.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorTiltScaleSet(obj, 15.0f);
    MgObjScaleSet(obj, 2.0f, 2.0f, 2.0f);
    floor->unk_05 = 4;
}

// Unused in the game: a floor with a tree.
void testingRoom_TreeInit(omObjData* obj) {
    unkGlobalStruct_02* floor;

    obj->model[0] = ModelRead(0x38000C, 0x899);
    obj->trans.x = -1600.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 2000.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, 2000.0f);
    floor = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    obj->data = floor;
    memset(floor, 0, sizeof(unkGlobalStruct_02));
    obj->func_ptr = NULL;
    floor->unk_04 = 1;
    MgObjFlagSet(obj, 4, 0.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    floor->unk_05 = 5;
}

// Creates a player with all motions. y is not used.
void testingRoom_PlayerInit(omObjData *obj, s32 modelFile, s32 motFile, s32 playerNo, f32 x, f32 y, f32 z) {
    MgPlayerCreate(obj, modelFile, motFile, playerNo & 0xFFFF, 0xA99, 0xA99);
    obj->model[3] = LoadFormFile(0x19, 0xA8D);
    obj->model[4] = LoadFormFile(0x1A, 0xA8D);
    obj->model[6] = LoadFormFile(0x1B, 0xA8D);
    obj->model[5] = LoadFormFile(0x1C, 0xA8D);
    obj->model[7] = LoadFormFile(0x1E, 0xA8D);
    obj->model[8] = LoadFormFile(0x1D, 0xA8D);
    MgPlayerMotionRegisterData(obj, 0, modelFile, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, modelFile | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, modelFile | 3, 1, 0);
    MgPlayerMotionRegisterData(obj, 5, modelFile | 4, 0, 0);
    MgPlayerMotionRegisterData(obj, 6, modelFile | 5, 1, 0x13);
    MgPlayerMotionRegisterData(obj, 7, modelFile | 6, 1, 0x22);
    MgPlayerMotionRegisterData(obj, 8, modelFile | 9, 1, 0x1B);
    MgPlayerMotionRegisterData(obj, 9, modelFile | 0xA, 1, 0x27);
    MgPlayerMotionRegisterData(obj, 0x10, modelFile | 0x17, 1, 0);
    MgPlayerMotionRegisterData(obj, 0x11, modelFile | 0x18, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x12, modelFile | 0x1C, 2, 0);
    MgPlayerMotionRegisterData(obj, 0x13, modelFile | 0x1D, 2, 0);
    MgPlayerMotionRegisterData(obj, 0xA, modelFile | 0x1E, 1, 0x27);
    MgPlayerMotionRegisterData(obj, 0x16, modelFile | 0x24, 1, 0);
    MgPlayerMotionRegister(obj, 0x15, modelFile | 0x62, 0, 0);
    MgPlayerMotionRegister(obj, 0x14, modelFile | 0x5F, 2, 0);
    MgPlayerMotionRegister(obj, 3, modelFile | 0x60, 1, 0);
    MgPlayerMotionRegister(obj, 4, modelFile | 0x61, 1, 0);
    MgPlayerMotionRegister(obj, 0x1E, modelFile | 0x63, 2, 0);
    MgPlayerMotionRegister(obj, 0x1F, modelFile | 0x64, 2, 0);
    MgPlayerMotionRegister(obj, 0x20, modelFile | 0x67, 0, 0);
    MgPlayerMotionRegister(obj, 0x21, modelFile | 0x68, 2, 0);
    MgPlayerMotionRegister(obj, 0x22, modelFile | 0x69, 2, 0);
    obj->trans.x = x;
    obj->trans.y = 10.0f;
    obj->trans.z = z;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, z);
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerHitFlagSet(obj, 2, 2);
    MgPlayerHitFlagSet(obj, 3, 2);
    MgPlayerHitFlagSet(obj, 4, 2);
    MgPlayerHitFlagSet(obj, 5, 2);
    MgPlayerHitFlagSet(obj, 6, 2);
}

typedef struct {
    /* 0x00 */ char pad_00[52];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 fallTime;
    /* 0x3C */ s32 angle;
    /* 0x40 */ char pad_40[4];
    /* 0x44 */ f32 slowdown;
    /* 0x48 */ f32 radius;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s8 type;
    /* 0x53 */ char pad_53;
    /* 0x54 */ s8 dispF;
    /* 0x55 */ char pad_55[3];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ s32 time;
    /* 0x60 */ s32 unk_60;
} ItemWork;
void testingRoom_ItemMain(omObjData *arg0);

// Loads an item of the house and puts it at its place.
void testingRoom_ItemInit(omObjData *obj, s32 file, f32 x, f32 y, f32 z, s32 type) {
    ItemWork *work;
    void *data;

    data = HuMemAllocTag(0x6C, 0x7918);
    obj->data = data;
    memset(data, 0, 0x6C);
    obj->func_ptr = testingRoom_ItemMain;
    work = obj->data;
    *obj->model = ModelRead(file, 0x99);
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    work->slowdown = 0.1f;
    work->radius = 30.0f;
    work->height = 50.0f;
    work->angle = 0;
    work->time = 0;
    work->fallTime = 1000.0f;
    work->type = (s8) type;
    work->unk_60 = 0;
    work->unk_4C = 0.5f;
    work->unk_50 = 0x40;
    work->dispF = 1;
    work->unk_58 = 0.5f;
}

typedef struct {
    /* 0x00 */ char pad_00[52];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 fallTime;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ f32 slowdown;
    /* 0x48 */ f32 radius;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ char pad_50[2];
    /* 0x52 */ s8 type;
    /* 0x53 */ char pad_53;
    /* 0x54 */ s8 dispF;
    /* 0x55 */ char pad_55[7];
    /* 0x5C */ s32 time;
    /* 0x60 */ s32 interval;
} ShellWork;
typedef struct {
    /* 0x00 */ s16 body;
    /* 0x02 */ u16 shadow;
} ShellModel;
void MgObjTransSet(omObjData *obj, f32 x, f32 y, f32 z);
f32 HuAngleWrap(f32 angle);
void testingRoom_ShellMain(omObjData *arg0);

// Loads a shell with its shadow.
void testingRoom_ShellInit(omObjData *obj, s32 file, f32 scale, f32 angle, s32 time, s32 interval) {
    ShellWork *work;
    void *data;

    data = HuMemAllocTag(0x6C, 0x7918);
    obj->data = data;
    memset(data, 0, 0x6C);
    obj->func_ptr = testingRoom_ShellMain;
    work = obj->data;
    ((ShellModel *) obj->model)->body = ModelRead(file, 0x99);
    ((ShellModel *) obj->model)->shadow = ModelRead2(6, 0xA99);
    MgObjSpriteModelAdd(obj, 2, 0x25, 0x289, 8);
    obj->trans.y = obj->trans.z = 0.0f;
    obj->trans.x = 0.0f;
    work->slowdown = 0.1f;
    work->radius = 40.0f;
    work->height = 500.0f;
    work->angle = angle;
    work->type = 7;
    work->time = time;
    work->unk_4C = 0.5f;
    work->interval = interval;
    MgObjScaleSet(obj, scale, scale, scale);
    MgObjTransSet(obj, 0.0f, 1000.0f, 0.0f);
    work->angle = HuAngleWrap(atan2df(obj->trans.x, obj->trans.z));
    work->speed = 10.0f;
    work->fallTime = 0.0f;
    work->dispF = 1;
    work->time = 0;
}

// Loads player 1 and measures how long that takes.
void testingRoom_Player1Init(s32 obj) {
    s32 modelFile;
    s32 motFile;
    u8 charNo;

    charNo = GwPlayer[0].character;
    motFile = CharFileNoTbl[charNo].model[0];
    modelFile = CharFileNoTbl[charNo].motionDir;
    testingRoom_PlayerLoadTime = (u32) osGetTime();
    MgPlayerModelTypeSet(1);
    testingRoom_PlayerInit((omObjData *) obj, modelFile, motFile, 0, -500.0f, 20.0f, 501.0f);
    testingRoom_PlayerLoadTime = (u32) osGetTime() - testingRoom_PlayerLoadTime;
}

typedef struct {
    /* 0x00 */ char pad_00[80];
    /* 0x50 */ s16 hitFlag;
} PlayerHitWork;

// Loads player 2.
void testingRoom_Player2Init(omObjData *obj) {
    s32 modelFile;
    s32 motFile;
    u8 charNo;

    charNo = GwPlayer[1].character;
    motFile = CharFileNoTbl[charNo].model[0];
    modelFile = CharFileNoTbl[charNo].motionDir;
    MgPlayerModelTypeSet(0);
    testingRoom_PlayerInit(obj, modelFile, motFile, 1, 500.0f, 20.0f, 501.0f);
    ((PlayerHitWork *) obj->data)->hitFlag = 0x200;
} //https://decomp.me/scratch/LIhcP

void testingRoom_Player3Init(omObjData *obj) {
    s32 motFile = CharFileNoTbl[GwPlayer[2].character].model[0];
    s32 modelFile = CharFileNoTbl[GwPlayer[2].character].motionDir;

    testingRoom_PlayerInit(obj, modelFile, motFile, 2, -500.0f, 20.0f, -501.0f);
}

void testingRoom_Player4Init(omObjData *obj) {
    s32 motFile = CharFileNoTbl[GwPlayer[3].character].model[0];
    s32 modelFile = CharFileNoTbl[GwPlayer[3].character].motionDir;

    testingRoom_PlayerInit(obj, modelFile, motFile, 3, 500.0f, 20.0f, -501.0f);
}

void testingRoom_Item1Init(omObjData *obj) {
    testingRoom_ItemInit(obj, 0x38000A, 1000.0f, 37.5f, 1300.0f, 3);
}

void testingRoom_Shell1Init(omObjData *obj) {
    testingRoom_ShellInit(obj, 0xA, 1.0f, 180.0f, 0, 0x96);
}

typedef struct { char pad_00[0x3C]; f32 angle; char pad_40[0x13]; s8 floorNo; } RideWork;
typedef struct { char pad_00[5]; u8 floorNo; } FloorNoWork;

// Moves and turns the players and objects that stand on a floor together with it.
void testingRoom_FloorRide(omObjData *floor, f32 moveX, f32 moveZ) {
    f32 rotY = 0.0f;
    FloorNoWork *work = floor->data;
    RideWork *objWork;
    RideWork *objWork2;
    u8 floorNo;
    omObjData *obj;
    omObjData *obj2;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 angle;
    s16 i;

    floor->rot.y = rotY;
    for (i = 0; i < MgPlayerNum; i++) {
        obj = MgPlayerObjs[i];
        objWork = obj->data;
        if (objWork->floorNo == work->floorNo) {
            dx = obj->trans.x - floor->trans.x;
            dz = obj->trans.z - floor->trans.z;
            dist = kmc_sqrtf(dx * dx + dz * dz);
            angle = atan2df(dx, dz) + rotY;
            obj->trans.x = sindf(angle) * dist + floor->trans.x + moveX;
            obj->trans.z = cosdf(angle) * dist + floor->trans.z + moveZ;
            objWork->angle = rotY + objWork->angle;
        }
    }
    for (i = 0; i < MgObjNum; i++) {
        obj2 = MgObjs[i];
        objWork2 = obj2->data;
        floorNo = objWork2->floorNo;
        if (floorNo == work->floorNo) {
            dx = obj2->trans.x - floor->trans.x;
            dz = obj2->trans.z - floor->trans.z;
            dist = kmc_sqrtf(dx * dx + dz * dz);
            angle = atan2df(dx, dz) + rotY;
            obj2->trans.x = sindf(angle) * dist + floor->trans.x + moveX;
            obj2->trans.z = cosdf(angle) * dist + floor->trans.z + moveZ;
            objWork2->angle = rotY + objWork2->angle;
        }
    }
}

// Unused in the game.
void testingRoom_FloorRideMain(s32 floor) {
    testingRoom_FloorRide((void *) floor, 0.0f, 0.0f);
}

void testingRoom_LiftMain(omObjData *obj) {
    obj->trans.y += testingRoom_LiftSpeedY;
    if (obj->trans.y <= 0.0f) {
        testingRoom_LiftSpeedY = 10.0f;
    } else if (obj->trans.y > 500.0f) {
        testingRoom_LiftSpeedY = -60.0f;
    }
}

// Does nothing.
void testingRoom_StepMain(void) {
}

typedef struct { char pad_00[0x38]; f32 fallTime; f32 angle; f32 speed; f32 slowdown; char pad_48[0xB]; u8 floorNo; u8 dispF; } ShellMoveWork;
void MgPlayerModelDispSet(omObjData *obj, u8 index, u8 show);
void Hu3DShadowConform(s16 modelId, Vec *normal);
f32 testingRoom_GroundHeightGet(omObjData *arg0, f32 x, f32 y, f32 z, Vec *normal);
extern f32 MgSpeedStop;

// The shell circles around the middle of the room, comes closer and disappears there.
void testingRoom_ShellMove(omObjData *obj) {
    Vec normal;
    ShellMoveWork *work = obj->data;
    f32 x;
    f32 y;
    f32 z;
    f32 groundY;
    f32 shadowY;
    f32 fallTime;
    f32 dist;
    f32 angle;

    if (work->dispF == 0) {
        return;
    }
    x = sindf(work->angle) * 600.0f;
    y = obj->trans.y;
    z = cosdf(work->angle) * 600.0f;
    shadowY = -10000.0f;
    fallTime = work->fallTime;
    angle = work->angle;
    dist = work->speed;
    angle = HuAngleWrap(angle + 2.0f);
    if (fallTime < 1000.0f) {
        if (fallTime > 1.0f) {
            fallTime = 1.0f;
        }
        y += fallTime * fallTime * ((fallTime >= 0.0f) ? -35.0f : 35.0f);
        fallTime += 0.04f;
        x += sindf(angle) * dist;
        z += cosdf(angle) * dist;
        groundY = testingRoom_GroundHeightGet(obj, x, y, z, &normal);
        if (groundY != -65536.0f) {
            shadowY = groundY;
            if (y < groundY) {
                y = shadowY;
                if (fabs(fallTime) < 0.6) {
                    fallTime = 1000.0f;
                } else {
                    fallTime = -fallTime * 0.2f;
                }
                dist -= work->slowdown;
            } else {
                work->floorNo = 0xFF;
            }
        } else {
            work->floorNo = 0xFF;
        }
    } else {
        groundY = testingRoom_GroundHeightGet(obj, x, y, z, &normal);
        if (groundY != -65536.0f) {
            if (y < groundY + 35.0f) {
                y = groundY;
            } else {
                fallTime = 0.2f;
                work->floorNo = 0xFF;
            }
        } else {
            fallTime = 0.2f;
        }
        shadowY = y;
    }
    if ((dist < MgSpeedStop) | (y < -1000.0f)) {
        work->dispF = 0;
        MgPlayerModelDispSet(obj, 0, 0);
        MgPlayerModelDispSet(obj, 1, 0);
    }
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    work->fallTime = fallTime;
    work->angle = angle;
    work->speed = dist;
    obj->rot.y = HuAngleWrap(obj->rot.y + 4.0f);
    if ((obj->model[1] != 0) & (shadowY != -10000.0f)) {
        Hu3DModelPosSet(obj->model[1], x, shadowY - 4.0f, z);
        Hu3DModelScaleSet(obj->model[1], 0.3f, 0.3f, 0.3f);
        Hu3DShadowConform(obj->model[1], &normal);
    }
}

typedef struct { char pad_00[0x38]; s32 fallTime; f32 angle; f32 speed; char pad_44[0x10]; u8 dispF; char pad_55[7]; s32 time; s32 interval; } ShellMainWork;

// Drops the shell on the side of the first player. Each time the pause before it gets shorter.
void testingRoom_ShellMain(omObjData *obj) {
    ShellMainWork *work = obj->data;
    omObjData *player = MgPlayerObjs[0];

    if (work->dispF == 0) {
        if (mgPlayStat == 1) {
            if (work->time > work->interval) {
                MgObjTransSet(obj, 0.0f, 1000.0f, 0.0f);
                work->angle = HuAngleWrap(atan2df(player->trans.x, player->trans.z));
                work->speed = 3.0f;
                work->fallTime = 0;
                work->dispF = 1;
                work->time = 0;
                MgPlayerModelDispSet(obj, 0, 1);
                MgPlayerModelDispSet(obj, 1, 1);
                testingRoom_ShellMove(obj);
                work->interval -= 50;
                if (work->interval <= 0) {
                    work->interval = 1;
                }
            }
            work->time++;
        }
    } else {
        testingRoom_ShellMove(obj);
    }
}

typedef struct { char pad_00[0x48]; f32 radius; char pad_4C[4]; s32 hitFlag; } HitWork;
s32 HuVecNormalizeCheck(Vec *v);
extern f32 MgFloorPushX;
extern f32 MgFloorPushZ;

// Pushes the shell away from players that it touches.
void testingRoom_ShellHitCheck(omObjData *obj, Vec *pos) {
    Vec dir;
    // Never used. Only the size of the stack frame in the ROM asks for it.
    Vec unused;
    HitWork *work = obj->data;
    HitWork *playerWork;
    omObjData *player;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    u16 i;

    if ((work->hitFlag & 0x204000) != 0x4000) {
        return;
    }
    for (i = 0; i < MgPlayerNum; i++) {
        player = MgPlayerObjs[i];
        playerWork = player->data;
        dx = player->trans.x - pos->x;
        dy = player->trans.y - pos->y;
        dz = player->trans.z - pos->z;
        dist = kmc_sqrtf(dx * dx + dy * dy + dz * dz) - (work->radius + playerWork->radius);
        if (dist < 0.0f) {
            dir.x = dx;
            dir.y = 0.0f;
            dir.z = dz;
            HuVecNormalizeCheck(&dir);
            MgFloorPushX += dist * dir.x;
            MgFloorPushZ += dist * dir.z;
        }
    }
}

typedef struct { Vec pos; f32 radius; } HitSphere;
s32 MgPlayerWallCheck(omObjData *, f32 *, f64);
f32 MgFloorHeightGet(omObjData *obj, f32 x, f32 y, f32 z, Vec *normal);
s32 MgFaceCallInsideCheck(s32 model, s16 *face, s16 (*verts)[3], Vec *pos);
s32 Hu3DGridHitCheck(s16, s32 *, s32 (*)(s32, s16 *, s16 (*)[3], Vec *), f32 *);
s16 *Hu3DGridHitListNext(s32 *);
void HuVecFaceNormal(s16 *a, s16 *b, s16 *c, Vec *out);
f32 HuFaceHeightGet(f32 x, f32 y, f32 z, s16 verts[][3], s16 *face);

extern f32 MgSpeedWalk;
extern u8 MgStageObjNo;
// Height of the ground under a point, and its normal. -65536 = no ground.
f32 testingRoom_GroundHeightGet(omObjData *obj, f32 x, f32 y, f32 z, Vec *normal) {
    HitSphere sphere;
    f32 groundY;
    f32 height;
    s16 (*verts)[3];
    s16 *face;
    s16 modelNo;
    HitWork *work = obj->data;

    groundY = -10000.0f;
    sphere.pos.x = x;
    sphere.pos.y = y;
    sphere.pos.z = z;
    sphere.radius = work->radius;
    testingRoom_ShellHitCheck(obj, &sphere.pos);
    sphere.pos.x = x + MgFloorPushX;
    sphere.pos.y = y;
    sphere.pos.z = z + MgFloorPushZ;
    MgPlayerWallCheck(obj, (f32 *) &sphere, MgSpeedWalk);
    modelNo = MgFloorObjs[MgStageObjNo]->model[0];
    verts = (s16 (*)[3]) HmfModelData[modelNo].hmf->srcVtx;
    Hu3DGridHitCheck(modelNo, &MgHitList, MgFaceCallInsideCheck, (f32 *) &sphere);
    for (face = Hu3DGridHitListNext(&MgHitList); face != NULL; face = Hu3DGridHitListNext(&MgHitList)) {
        height = HuFaceHeightGet(x, y, z, verts, face);
        if (height > groundY) {
            groundY = height;
            HuVecFaceNormal(verts[face[1]], verts[face[2]], verts[face[3]], normal);
        }
    }
    if (groundY == -10000.0f) {
        groundY = -65536.0f;
    }
    height = MgFloorHeightGet(obj, x, y, z, normal);
    if (height > groundY) {
        groundY = height;
    }
    return groundY;
}

typedef struct { char pad_00[0x38]; f32 fallTime; f32 angle; f32 speed; char pad_44[0xC]; u16 hitFlag; } ItemMoveWork;
extern f32 MgFriction;
extern f32 MgGravity;

// Falls and slides along the ground.
void testingRoom_ItemMain(omObjData *obj) {
    Vec normal;
    // Never used. Only the size of the stack frame in the ROM asks for it.
    Vec unused[2];
    f32 x = obj->trans.x;
    f32 y = obj->trans.y;
    f32 z = obj->trans.z;
    ItemMoveWork *work = obj->data;
    f32 time;
    f32 groundY;

    if (work->hitFlag & 0x20) {
        return;
    }
    MgFloorPushX = MgFloorPushZ = 0.0f;
    x += sindf(work->angle) * work->speed;
    z += cosdf(work->angle) * work->speed;
    if (work->fallTime < 1000.0f) {
        time = work->fallTime;
        if (time > 2.0f) {
            time = 2.0f;
        }
        y += time * time * (work->fallTime >= 0.0f ? -35.0f : 35.0f);
        groundY = testingRoom_GroundHeightGet(obj, x, y, z, &normal);
        if (groundY > y) {
            work->fallTime = 1000.0f;
            y = groundY;
        }
        work->fallTime += MgGravity * 1.5f;
    } else {
        if (work->speed < MgSpeedStop) {
            work->speed += MgFriction * 2.0f;
            if (work->speed > MgSpeedStop) {
                work->speed = MgSpeedStop;
            }
        } else if (work->speed > MgSpeedStop) {
            work->speed -= MgFriction * 2.0f;
            if (work->speed < MgSpeedStop) {
                work->speed = MgSpeedStop;
            }
        }
        y = testingRoom_GroundHeightGet(obj, x, y, z, &normal);
    }
    obj->trans.x = x + MgFloorPushX;
    obj->trans.y = y;
    obj->trans.z = z + MgFloorPushZ;
    obj->rot.y = work->angle;
}

// Turns and moves a point like the object.
void testingRoom_PointTransform(Matrix4f mtx, Vec3f *pos, omObjData *obj) {
    // Never used. Only the size of the stack frame in the ROM asks for it.
    Matrix4f unused;
    f32 rotX = obj->rot.x;
    f32 rotY = obj->rot.y;
    f32 rotZ = obj->rot.z;
    f32 transX = obj->trans.x;
    f32 transY = obj->trans.y;
    f32 transZ = obj->trans.z;
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;

    if (transX != 0.0f || transY != 0.0f || transZ != 0.0f) {
        HuMtxTransF(mtx, transX, transY, transZ);
    } else {
        HuMtxIdentF(mtx);
    }
    if (rotX != 0.0f || rotY != 0.0f || rotZ != 0.0f) {
        MtxRotate(mtx, rotX, rotY, rotZ);
    }
    pos->x = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0] + mtx[3][0];
    pos->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1] + mtx[3][1];
    pos->z = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2] + mtx[3][2];
}

s16 HuSndSePlay(s16 seId);

// Tilts the plate, with a sound for more than a quarter of a degree.
void testingRoom_SeesawTilt(omObjData *obj, f32 tiltX, f32 tiltZ) {
    s32 xF;
    s32 zF;

    xF = 1;
    if (!(tiltX > 0.25f)) {
        xF = 0;
    }
    zF = 1;
    if (!(tiltZ > 0.25f)) {
        zF = 0;
    }
    if ((xF | zF) != 0) {
        HuSndSePlay(0xF4);
    }
    obj->rot.x += tiltX;
    obj->rot.z += tiltZ;
}

typedef struct { char pad_00[5]; u8 floorNo; char pad_06[0x32]; f32 fallTime; f32 angle; f32 speed; char pad_44[0xC]; u16 hitFlag; char pad_52; s8 rideFloorNo; } TiltWork;
extern f32 MgJumpSpeed;
extern f32 MgSpeedRun;

// How far the plate tilts to the front or back. Players too far from the middle fall off.
f32 testingRoom_SeesawTiltXGet(omObjData *obj) {
    Matrix4f mtx;
    Vec3f pos;
    omObjData *player;
    TiltWork *work;
    f32 result = 0.0f;
    u8 floorNo = ((TiltWork *) obj->data)->floorNo;
    f32 tilt = obj->rot.x;
    f32 dx;
    f32 dz;
    f32 angle;
    f32 distance;
    s16 i;

    for (i = 0; i < MgPlayerNum; i++) {
        player = MgPlayerObjs[i];
        work = player->data;
        if (work->rideFloorNo == floorNo) {
            pos.x = obj->trans.x;
            pos.y = 310.0f;
            pos.z = obj->trans.z;
            testingRoom_PointTransform(mtx, &pos, obj);
            dx = pos.x - player->trans.x;
            dz = pos.z - player->trans.z;
            distance = kmc_sqrtf(dx * dx + dz * dz);
            if (distance != 0.0f) {
                angle = atan2df(player->trans.x, -player->trans.z);
                if (distance > 300.0f) {
                    work->fallTime = -MgJumpSpeed * 0.5f;
                    work->angle = atan2df(player->trans.x, player->trans.z);
                    MgPlayerMotionSet(player, 6);
                    work->speed = MgSpeedRun;
                    work->hitFlag |= 0x10;
                }
                if ((angle > 120.0f) | (angle < -120.0f)) {
                    result += distance / 300.0f;
                    break;
                } else if ((angle < 60.0f) & (angle > -60.0f)) {
                    result += -distance / 300.0f;
                    break;
                }
            }
        }
    }
    if ((fabs(tilt) > 20.0) & (result != 0.0f)) {
        result = 0.0f;
    } else if ((tilt != 0.0f) & (result == 0.0f)) {
        result = -tilt / 20.0f;
    }
    return result;
}

// The same for left and right.
f32 testingRoom_SeesawTiltZGet(omObjData *obj) {
    Matrix4f mtx;
    Vec3f pos;
    omObjData *player;
    TiltWork *work;
    f32 result = 0.0f;
    u8 floorNo = ((TiltWork *) obj->data)->floorNo;
    f32 tilt = obj->rot.z;
    f32 dx;
    f32 dz;
    f32 angle;
    f32 distance;
    s16 i;

    for (i = 0; i < MgPlayerNum; i++) {
        player = MgPlayerObjs[i];
        work = player->data;
        if (work->rideFloorNo == floorNo) {
            pos.x = obj->trans.x;
            pos.y = 310.0f;
            pos.z = obj->trans.z;
            testingRoom_PointTransform(mtx, &pos, obj);
            dx = pos.x - player->trans.x;
            dz = pos.z - player->trans.z;
            distance = kmc_sqrtf(dx * dx + dz * dz);
            if (distance != 0.0f) {
                angle = atan2df(player->trans.x, -player->trans.z);
                if (distance > 300.0f) {
                    work->fallTime = -MgJumpSpeed * 0.5f;
                    work->angle = atan2df(player->trans.x, player->trans.z);
                    MgPlayerMotionSet(player, 6);
                    work->speed = MgSpeedRun;
                    work->hitFlag |= 0x10;
                }
                if ((angle < 150.0f) & (angle > 30.0f)) {
                    result += -distance / 300.0f;
                    break;
                } else if ((angle > -150.0f) & (angle < -30.0f)) {
                    result += distance / 300.0f;
                    break;
                }
            }
        }
    }
    if ((fabs(tilt) > 20.0) & (result != 0.0f)) {
        result = 0.0f;
    } else if ((tilt != 0.0f) & (result == 0.0f)) {
        result = -tilt / 20.0f;
    }
    return result;
}

extern f32 testingRoom_TiltX;
extern f32 testingRoom_TiltZ;

// Tilts the seesaw to the side with more weight.
void testingRoom_SeesawMain(s32 obj) {
    f32 tiltZ;

    if (mgPlayStat == 1) {
        MgFloorTiltScaleSet((omObjData *) obj, 0.0f);
        testingRoom_TiltX = testingRoom_SeesawTiltXGet((omObjData *) obj);
        tiltZ = testingRoom_SeesawTiltZGet((omObjData *) obj);
        testingRoom_TiltZ = tiltZ;
        testingRoom_SeesawTilt((omObjData *) obj, testingRoom_TiltX, tiltZ);
        return;
    }
    MgFloorTiltScaleSet((omObjData *) obj, 0.0f);
}
