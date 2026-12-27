// Running of the Bulb: the four players carry a light bulb to its stand at the end of the way, while Big Boo follows
// them. Small Boos hold the players, and Thwomps fall on them. The light of the bulb makes the Boos disappear.

#include "RunningOfTheBulb.h"

// Created when the camera reaches appearZ, falls from fallZ on. x, y and z are floats, written as whole numbers.
typedef struct {
    f32 appearZ;
    f32 fallZ;
    s32 x;
    s32 y;
    s32 z;
    f32 height;
    u16 state;
    char pad_1A[2];
} DossunData;

Vec2f runningOfTheBulb_AuraScaleTbl[] = {
    { 1.06f, 1.0f },
    { 1.06f, 1.0f },
    { 1.12f, 1.0f },
    { 1.06f, 1.0f },
    { 1.1f, 1.0f },
    { 1.4f, 1.45f }
};

Vec2f runningOfTheBulb_AuraPosTbl[] = {
    { 120.0f, 70.0f },
    { 120.0f, 70.0f },
    { 120.0f, 60.0f },
    { 120.0f, 70.0f },
    { 120.0f, 50.0f },
    { 130.0f, 30.0f }
};

Vec runningOfTheBulb_StartPosTbl[] = {
    { 0.0f, 0.0f, 1900.0f },
    { -150.0f, 0.0f, 2100.0f },
    { 0.0f, 0.0f, 2100.0f },
    { 150.0f, 0.0f, 2100.0f }
};

DossunData runningOfTheBulb_DossunTbl[] = {
    { 1700.0f, 1200.0f, 0, 0x43C80000, 0x44898000, 400.0f, 0, { 0, 0 } },
    { 1300.0f, 800.0f, 0xC3480000, 0x43C80000, 0x43480000, 400.0f, 0, { 0, 0 } },
    { 200.0f, -550.0f, 0, 0x43C80000, 0xC4160000, 400.0f, 0, { 0, 0 } },
    { 200.0f, -550.0f, 0x43200000, 0x43C80000, 0xC4160000, 400.0f, 0, { 0, 0 } },
    { -10000.0f, 0.0f, 0, 0, 0, 0.0f, 0, { 0, 0 } }
};

s32 runningOfTheBulb_StartPosNo = 1;
s32 runningOfTheBulb_PlayerInitNum = 0;

f32 runningOfTheBulb_ThrowPosTbl[][2] = {
    { -240.0f, -1640.0f },
    { -80.0f, -1640.0f },
    { 80.0f, -1640.0f },
    { 240.0f, -1640.0f }
};

u16 runningOfTheBulb_ThrowState = 0;
f32 runningOfTheBulb_BigBooAngle = 0.0f;
f32 runningOfTheBulb_BigBooScale = 1.0f;
u16 runningOfTheBulb_BigBooTime = 0;
f32 runningOfTheBulb_BigBooEatAngle = 0.0f;
f32 runningOfTheBulb_BigBooEatScale = 1.0f;
u16 runningOfTheBulb_FlashFlip = 0;
s16 D_800FE39E_RunningOfTheBulb = 0;
u16 runningOfTheBulb_ExitF = 0;
s16 D_800FE3A2_RunningOfTheBulb = 0;
s32 D_800FE3A4_RunningOfTheBulb = 0;
s32 D_800FE3A8_RunningOfTheBulb = 0;
s32 D_800FE3AC_RunningOfTheBulb = 0;
char runningOfTheBulb_FloorTexName[] = "00mt001s_IA44";
char runningOfTheBulb_AuraTexName[] = "aura2_IA44";

// Starts the overlay: sets up the systems and creates the objects.
void runningOfTheBulb_OvlEntry(void) {
    void* data;

    omInitObjMan(36, 0);
    omSysObjInit();
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    HmfSprInit(33);
    Hu3DAnimInit(3);
    Hu3DGridHitListInit(&MgHitList, 64);
    MgPhysicsInit();
    runningOfTheBulb_CameraInit(20.0f, 3100.0f, 324.0f, 45.0f, 0, -280.0f, 0, 1675.0f);
    ScissorSet(0, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0, 0, 0);
    HmfLightColorSet(1, 0, 0, 0);
    HmfLightDirSet(1, 0.0f, 100.0f, 0.0f);
    HmfLightColorSet(2, 0xA0, 0x5A, 0xCA);
    HmfLightDirSet(2, -16.0f, 97.0f, -68.0f);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightDirSet(3, 100.0f, 80.0f, 100.0f);
    omMakeGroup(0, 4);
    omMakeGroup(1, 4);
    omMakeGroup(2, 6);
    runningOfTheBulb_BooObj = omGetGroupMemberList(1);
    runningOfTheBulb_PlayerObj = omGetGroupMemberList(0);
    runningOfTheBulb_DossunObj = omGetGroupMemberList(2);
    omSetStatBit(omAddObj(0x64, 0, 0, -1, &runningOfTheBulb_Dummy2), 0xA0);
    omAddObj(10, 13, 38, 0, &runningOfTheBulb_Player0Init);
    omAddObj(10, 13, 38, 0, &runningOfTheBulb_Player1Init);
    omAddObj(10, 13, 38, 0, &runningOfTheBulb_Player2Init);
    omAddObj(10, 13, 38, 0, &runningOfTheBulb_Player3Init);
    omAddObj(20, 3, 4, 1, &runningOfTheBulb_BooInit);
    omAddObj(20, 3, 4, 1, &runningOfTheBulb_BooInit);
    omAddObj(20, 3, 4, 1, &runningOfTheBulb_BooInit);
    omAddObj(20, 3, 4, 1, &runningOfTheBulb_BooInit);
    runningOfTheBulb_BigBooObj = omAddObj(20, 6, 4, -1, &runningOfTheBulb_BigBooInit);
    runningOfTheBulb_BulbObj = omAddObj(40, 2, 0, -1, &runningOfTheBulb_BulbInit);
    runningOfTheBulb_StandObj = omAddObj(42, 2, 0, -1, &runningOfTheBulb_StandInit);
    runningOfTheBulb_FrontWallObj = omAddObj(45, 1, 0, -1, &runningOfTheBulb_FrontWallInit);
    omAddObj(0, 0, 0, -1, &runningOfTheBulb_GameInit);
    runningOfTheBulb_StageObjs[1] = omAddObj(6, 4, 0, -1, &runningOfTheBulb_StageInit);
    runningOfTheBulb_DossunCtrlObj = omAddObj(30, 0, 0, -1, &runningOfTheBulb_DossunCtrlInit);
    omAddObj(0x2710, 0, 0, -1, &runningOfTheBulb_ExitWatch);
    runningOfTheBulb_GroundObj = omAddObj(6, 0, 0, -1, NULL);
    data = DataRead(38);
    runningOfTheBulb_FlashAnim = HuAnimDataRead(data);
    HuMemDirectFree(data);
    runningOfTheBulb_IslandF = _CheckFlag(FLAG_ISLAND);
    SetFadeInTypeAndTime(0, 16);
}

// Clears the values of the game.
void runningOfTheBulb_GameInit(omObjData* obj) {
    s32 i;

    runningOfTheBulb_GameState = 0;
    runningOfTheBulb_ResultObj = 0;
    runningOfTheBulb_OpeningObj = 0;
    runningOfTheBulb_ClearF = 0;
    
    for (i = 0; i < 4; i++) {
        runningOfTheBulb_UnusedWork[i] = 0;
    }
    
    runningOfTheBulb_OpeningState = 0;
    mgPlayStat = 0;
    obj->func_ptr = &runningOfTheBulb_GameMain;
}

// Runs the phases of the minigame.
void runningOfTheBulb_GameMain(void) {
    switch (runningOfTheBulb_GameState) {
    case 0:
        if (runningOfTheBulb_OpeningObj == NULL) {
            runningOfTheBulb_OpeningObj = omAddObj(4, 0, 0, -1, &runningOfTheBulb_OpeningMain);
            return;
        }
    case 1:
        return;
    case 2:
        if (runningOfTheBulb_ResultObj == NULL) {
            runningOfTheBulb_ResultObj = omAddObj(4, 0, 0, -1, &runningOfTheBulb_ResultMain);
        }
        break;
    }
}

// Loads the models of the stage.
void runningOfTheBulb_StageInit(omObjData* obj) {
    unkGlobalStruct_02* groundWork;
    unkGlobalStruct_02* stageWork;
    void* animData;
    
    obj->model[0] = LoadFormFile(0x410001, 0x289);
    animData = DataRead(0x27);
    HmfAnimCreate((&HmfModelData[obj->model[0]])->hmf, animData, 0, runningOfTheBulb_FloorTexName);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    HuMemDirectFree(animData);
    obj->model[3] = LoadFormFile(0x410002, 0x699);
    Hu3DModelPosSet(obj->model[3], 0.0f, 1.0f, 0.0f);
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = runningOfTheBulb_GroundObj;
    groundWork = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    runningOfTheBulb_GroundObj->data = groundWork;
    memset(groundWork, 0, sizeof(unkGlobalStruct_02));
    groundWork->unk_04 = 1;
    groundWork->unk_05 = 1;
    MgObjFlagSet(runningOfTheBulb_GroundObj, 2, -1000.0f);
    MgFloorObjs[MgFloorObjNum++] = obj;
    stageWork = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    obj->data = stageWork;
    memset(stageWork, 0, sizeof(unkGlobalStruct_02));
    stageWork->unk_04 = 1;
    stageWork->unk_05 = 0;
    MgObjBoxSet(obj, 0.0f, -400.0f, -2500.0f, 400.0f, 2500.0f);
    stageWork->unk_08 = 0.1f;
    obj->work[0] = 1;
    obj->func_ptr = &runningOfTheBulb_StageMain;
}

// The camera moves along the way at a fixed speed.
void runningOfTheBulb_StageMain(omObjData* obj) {
    f32 z;

    if ((runningOfTheBulb_GameState != 0) && (obj->work[0] == 1)) {
        z = Center.z;
        if ((z > -2150.0f)) {
            Center.z = z + -2.186f;
        } else {
            obj->work[0] = 0;
            omSetObjFlagBit(runningOfTheBulb_BigBooObj, 1);
        }
    }
}

// The same, but faster, after the bulb has reached the end.
void runningOfTheBulb_StageGoalMain(omObjData* obj) {
    f32 z;

    z = Center.z;
    if ((z > -2150.0f)) {
        Center.z = z + -13.116001f;
    } else {
        obj->work[0] = 0;
        omSetObjFlagBit(runningOfTheBulb_BigBooObj, 1);
        Center.z = -2150.0f;
    }
}

// An invisible wall that keeps the players in the picture.
void runningOfTheBulb_FrontWallInit(omObjData* obj) {
    unkGlobalStruct_02* work;

    obj->model[0] = ModelRead(0x41000A, 0x419);
    work = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    obj->data = work;
    memset(work, 0, sizeof(unkGlobalStruct_02));
    work->unk_04 = 1;
    work->unk_05 = 2;
    MgFloorObjs[MgFloorObjNum++] = obj;
    omSetTra(obj, 0.0f, 0.0f, Center.z + -935.0f);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    MgObjNoBounceSet(obj);
    obj->func_ptr = &runningOfTheBulb_FrontWallMain;
}

void runningOfTheBulb_FrontWallMain(omObjData* obj) {
    omSetTra(obj, 0.0f, 0.0f, Center.z + -935.0f);
}

typedef struct { s16 nextNo; omObjData *obj[6]; } DossunInitWork;
typedef struct { s32 unk_00; s8 state; s8 floorNo; f32 unk_08; char pad_0C[0x1C]; void *dossun; } DossunFloorWork;
void runningOfTheBulb_DossunCtrlMain(void);

// Creates the Thwomps along the way.
void runningOfTheBulb_DossunCtrlInit(omObjData *obj) {
    DossunInitWork *work;
    DossunFloorWork *floorWork;
    s32 i;

    work = obj->data = HuMemAllocTag(0x1C, 0x7918);
    for (i = 0; i < 6; i++) {
        work->obj[i] = omAddObj(0x23, 2, 0, 2, NULL);
        MgFloorObjs[MgFloorObjNum++] = work->obj[i];
        floorWork = work->obj[i]->data = HuMemAllocTag(0x2C, 0x7918);
        memset(work->obj[i]->data, 0, 0x2C);
        floorWork->state = 1;
        floorWork->floorNo = i + 4;
        MgObjBoxWallSet(work->obj[i], 160.0f, 160.0f, -80.0f, -80.0f, 80.0f, 80.0f);
        floorWork->unk_08 = 0.5f;
        floorWork->dossun = HuMemAllocTag(0x18, 0x7918);
        if (i == 0) {
            work->obj[0]->model[0] = LoadFormFile(0x410000, 0x20699);
            work->obj[0]->model[1] = LoadFormFile(0x10, 0x699);
        } else {
            work->obj[i]->model[0] = Hu3DModelLink(work->obj[0]->model[0]);
            work->obj[i]->model[1] = Hu3DModelLink(work->obj[0]->model[1]);
        }
        Hu3DModelAttrChange(work->obj[i]->model[0], 4, 4);
        Hu3DModelAttrChange(work->obj[i]->model[1], 4, 4);
        omSetTra(work->obj[i], 0.0f, 0.0f, 5000.0f);
    }
    work->nextNo = 0;
    obj->func_ptr = runningOfTheBulb_DossunCtrlMain;
}

typedef struct { u16 nextNo; omObjData *obj[6]; } DossunCtrlWork;
void runningOfTheBulb_DossunSet(u16 arg0, u16 arg1);

// Brings the next Thwomp into play when the camera is near.
void runningOfTheBulb_DossunCtrlMain(void) {
    DossunCtrlWork *work;
    s32 i;

    work = runningOfTheBulb_DossunCtrlObj->data;
    while (Center.z <= runningOfTheBulb_DossunTbl[work->nextNo].appearZ) {
        for (i = 0; i < 6; i++) {
            if (work->obj[i]->func_ptr == NULL) {
                break;
            }
        }
        if (i != 6) {
            runningOfTheBulb_DossunSet(work->nextNo, i);
        }
        work->nextNo++;
    }
}

typedef struct { s32 appearZ; f32 fallZ; f32 x; f32 y; f32 z; f32 height; s16 state; char pad_1A[2]; } DossunEntry;
typedef struct { s16 no; s16 state; s16 timer; s16 topTime; s16 bottomTime; s32 speedY; f32 height; f32 fallZ; } DossunSetWork;
typedef struct { char pad_00[0x28]; DossunSetWork *dossun; } DossunPtrWork;
typedef struct { s32 nextNo; omObjData *obj[1]; } DossunList;
void runningOfTheBulb_DossunMain(omObjData *arg0);

// Puts a Thwomp at its place on the way.
void runningOfTheBulb_DossunSet(u16 no, u16 objNo) {
    DossunEntry *entry = (DossunEntry *) &runningOfTheBulb_DossunTbl[no];
    DossunList *list = runningOfTheBulb_DossunCtrlObj->data;
    omObjData *obj = list->obj[objNo];
    DossunSetWork *dossun = ((DossunPtrWork *) obj->data)->dossun;

    dossun->state = entry->state;
    dossun->topTime = 50;
    dossun->bottomTime = 7;
    dossun->timer = dossun->topTime;
    dossun->no = objNo;
    dossun->height = entry->height;
    dossun->speedY = 0;
    dossun->fallZ = entry->fallZ;
    omSetTra(obj, entry->x, entry->y, entry->z);
    Hu3DModelAttrChange(obj->model[0], 4, 0);
    Hu3DModelPosSet(obj->model[1], entry->x, 1.0f, entry->z);
    Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    obj->func_ptr = runningOfTheBulb_DossunMain;
}

// state: 0 = waits above, 1 = falls, 2 = lies on the ground, 3 = goes up.
typedef struct { char pad_00[2]; u16 state; u16 timer; u16 topTime; u16 bottomTime; char pad_0A[2]; f32 speedY; f32 height; f32 fallZ; } DossunWork;
typedef struct { char pad_00[0x28]; DossunWork *dossun; } DossunObjWork;
typedef struct { u16 flags; char pad_02[0x26]; omObjData *floorObj; } FloorPtrExtra;
typedef struct { char pad_00[0xE4]; FloorPtrExtra *extra; } FloorPtrWork;

// Falls and goes up again. Players who stand on it go up with it.
void runningOfTheBulb_DossunMain(omObjData *obj) {
    Vec pos;
    Vec2f screen;
    DossunWork *work = ((DossunObjWork *) obj->data)->dossun;
    FloorPtrExtra *extra;
    omObjData *playerObj;
    f32 y;
    f32 scale;
    s32 i;

    switch (work->state) {
    case 0:
        if (--work->timer == 0 && runningOfTheBulb_GameState != 2) {
            if (Center.z <= work->fallZ) {
                work->state = 1;
                work->speedY = -40.0f;
            } else {
                work->timer++;
            }
        }
        break;
    case 1:
        if (obj->trans.y + work->speedY <= 0.0f && Center.z != 0.0f) {
            omSetTra(obj, obj->trans.x, 0.0f, obj->trans.z);
            work->state = 2;
            work->timer = work->bottomTime;
            PlaySound(0x32C);
        } else {
            omSetTra(obj, obj->trans.x, obj->trans.y + work->speedY, obj->trans.z);
        }
        break;
    case 2:
        if (--work->timer == 0) {
            work->state = 3;
            work->speedY = 15.0f;
        }
        break;
    case 3:
        y = obj->trans.y;
        if (work->height <= y + work->speedY) {
            omSetTra(obj, obj->trans.x, work->height, obj->trans.z);
            work->state = 0;
            work->timer = work->topTime;
        } else {
            omSetTra(obj, obj->trans.x, obj->trans.y + work->speedY, obj->trans.z);
        }
        for (i = 0; i < 4; i++) {
            playerObj = runningOfTheBulb_PlayerObj[i];
            extra = ((FloorPtrWork *) playerObj->data)->extra;
            if (!(extra->flags & 0x30) && extra->floorObj == obj) {
                playerObj->trans.y = obj->trans.y - y + playerObj->trans.y;
            }
        }
        break;
    }
    scale = 1.0f - obj->trans.y / 1000.0f;
    Hu3DModelScaleSet(obj->model[1], scale, 1.0f, scale);
    pos.x = obj->trans.x;
    pos.y = obj->trans.y;
    pos.z = obj->trans.z;
    Convert3DTo2D(0, &pos, &screen);
    if (screen.x < -16.0f) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        omSetTra(obj, 0.0f, 0.0f, 5000.0f);
        obj->func_ptr = NULL;
    }
}

typedef struct { char pad_00[0xC]; f32 speedY; } DossunSpeedWork;
typedef struct { char pad_00[0x10]; f32 top; f32 height; f32 minX; f32 minZ; f32 maxX; f32 maxZ; DossunSpeedWork *dossun; } DossunBoxWork;
typedef struct { char pad_00[0x48]; f32 radius; char pad_4C[0x98]; u16 *flags; } PressWork;
void runningOfTheBulb_FaceNormalGet(Vec *arg0, Vec *arg1, Vec *arg2, Vec *arg3);

// Looks if the player's head touches a Thwomp from below, and pushes the player down. Returns the Thwomp.
omObjData *runningOfTheBulb_DossunHitCheck(omObjData *playerObj) {
    Vec corner1;
    Vec corner2;
    Vec corner3;
    Vec normal;
    PressWork *work = playerObj->data;
    u16 *flags = work->flags;
    f32 x = playerObj->trans.x;
    f32 y = playerObj->trans.y + work->radius;
    f32 z = playerObj->trans.z;
    DossunSpeedWork *dossun;
    DossunBoxWork *box;
    omObjData *obj;
    f32 minX;
    f32 maxX;
    f32 minZ;
    f32 maxZ;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 planeDist;
    f32 absDist;
    s32 i;

    for (i = 0; i < 6; i++) {
        obj = runningOfTheBulb_DossunObj[i];
        if (obj->func_ptr != 0) {
            box = obj->data;
            dossun = box->dossun;
            minX = obj->trans.x + box->minX;
            maxX = obj->trans.x + box->maxX;
            minZ = obj->trans.z + box->minZ;
            maxZ = obj->trans.z + box->maxZ;
            corner1.x = minX;
            corner3.y = corner2.y = corner1.y = obj->trans.y + box->top - box->height;
            corner1.z = minZ;
            corner2.x = maxX;
            corner2.z = maxZ;
            corner3.x = minX;
            corner3.z = maxZ;
            runningOfTheBulb_FaceNormalGet(&corner1, &corner2, &corner3, &normal);
            dx = corner1.x - x;
            dy = corner1.y - y;
            dz = corner1.z - z;
            planeDist = dx * normal.x + dy * normal.y + dz * normal.z;
            absDist = fabsf(planeDist);
            corner2.x = x + planeDist * normal.x;
            corner2.y = y + planeDist * normal.y;
            corner2.z = z + planeDist * normal.z;
            if (minX <= corner2.x && corner2.x <= maxX && minZ <= corner2.z && corner2.z <= maxZ && absDist <= work->radius) {
                if (!(*flags & 2)) {
                    playerObj->trans.y -= absDist;
                    if (dossun->speedY < 0.0f) {
                        playerObj->trans.y += dossun->speedY;
                    }
                }
                return obj;
            }
        }
    }
    return NULL;
}

// Normal of the triangle a, b, c.
void runningOfTheBulb_FaceNormalGet(Vec *a, Vec *b, Vec *c, Vec *normal) {
    f32 x1 = b->x - a->x;
    f32 y1 = b->y - a->y;
    f32 z1 = b->z - a->z;
    f32 x2 = c->x - a->x;
    f32 y2 = c->y - a->y;
    f32 z2 = c->z - a->z;

    normal->x = y1 * z2 - z1 * y2;
    normal->y = z1 * x2 - x1 * z2;
    normal->z = x1 * y2 - y1 * x2;
    x1 = kmc_sqrtf(normal->x * normal->x + normal->y * normal->y + normal->z * normal->z);
    normal->x /= x1;
    normal->y /= x1;
    normal->z /= x1;
}

void runningOfTheBulb_Player0Init(omObjData *obj) {
    runningOfTheBulb_PlayerCreate(obj, 0);
}

void runningOfTheBulb_Player1Init(omObjData *obj) {
    runningOfTheBulb_PlayerCreate(obj, 1);
}

void runningOfTheBulb_Player2Init(omObjData *obj) {
    runningOfTheBulb_PlayerCreate(obj, 2);
}

void runningOfTheBulb_Player3Init(omObjData *obj) {
    runningOfTheBulb_PlayerCreate(obj, 3);
}

typedef struct {
    s16 flags;
    s16 playerNo;
    char pad_04[0x10];
    s16 unk_14;
    s16 unk_16;
    char pad_18[0x10];
    s32 floorObj;
    s32 booObj;
    s32 targetBoo;
    char pad_34[2];
    s16 auraAnim;
    char pad_38[4];
    f32 auraScaleY;
    f32 auraScaleX;
    f32 auraDist;
    f32 auraY;
    char pad_4C[8];
    s16 shrinkTime;
    char pad_56[2];
    f32 shrinkScale;
    char pad_5C[0xC];
} PlayerExtraInit;
typedef struct {
    char pad_00[0x3C];
    f32 angle;
    char pad_40[0x10];
    u16 flags;
    char pad_52[0xE];
    f32 cameraAngle;
    char pad_64[0x74];
    s16 *motData;
    s32 (*hitFunc)(omObjData *, omObjData *);
    char pad_E0[4];
    PlayerExtraInit *extra;
} PlayerInitWork;
extern s16 runningOfTheBulb_AuraAnim;
extern void *runningOfTheBulb_AuraAnimData;
void MgPlayerHitReachSet(omObjData *arg0, f32 arg1);
void MgPlayerHitFlagSet(omObjData *obj, u8 index, s8 value);
void HmfAnimBankSet(s32 player, u8 bank);
s32 runningOfTheBulb_PlayerHitFunc(omObjData *arg0, omObjData *arg1);

void runningOfTheBulb_PlayerOpeningMain(omObjData* arg0);
// Player 1 alone carries the bulb at the start.
void runningOfTheBulb_PlayerCreate(omObjData *obj, u16 playerNo) {
    PlayerInitWork *work;
    PlayerExtraInit *extra;
    u32 dir;
    s32 modelFile;
    u8 charNo;
    s32 i;

    charNo = GwPlayer[playerNo].character;
    dir = CharFileNoTbl[charNo].motionDir;
    modelFile = CharFileNoTbl[charNo].model[0];
    MgPlayerCreate(obj, dir, modelFile, playerNo, 0x20699, 0xA99);
    MgPlayerHitReachSet(obj, 40.0f);
    work = obj->data;
    work->angle = 180.0f;
    work->cameraAngle = 45.0f;
    work->hitFunc = runningOfTheBulb_PlayerHitFunc;
    work->extra = HuMemAllocTag(sizeof(PlayerExtraInit), 31000);
    work->flags |= 0x200;
    extra = work->extra;
    extra->flags = 1;
    extra->playerNo = playerNo;
    extra->floorObj = 0;
    extra->targetBoo = 0;
    extra->booObj = 0;
    extra->shrinkTime = 0;
    extra->shrinkScale = 1.0f;
    if (runningOfTheBulb_PlayerInitNum == 0) {
        obj->model[3] = LoadFormFile(0x19, 0x68D);
        obj->model[4] = LoadFormFile(0x1A, 0xA8D);
    } else {
        obj->model[3] = Hu3DModelLink(runningOfTheBulb_PlayerObj[0]->model[3]);
        obj->model[4] = Hu3DModelLink(runningOfTheBulb_PlayerObj[0]->model[4]);
    }
    MgPlayerMotionRegisterData(obj, 0, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, dir | 3, 1, 0);
    MgPlayerMotionRegisterData(obj, 5, dir | 4, 0, 0);
    MgPlayerMotionRegisterData(obj, 7, dir | 6, 1, 34);
    MgPlayerMotionRegisterData(obj, 6, dir | 5, 1, 19);
    if (rand8() & 1) {
        MgPlayerMotionRegisterData(obj, 13, dir | 0xF, 2, 24);
    } else {
        MgPlayerMotionRegisterData(obj, 13, dir | 0x38, 2, 24);
    }
    if (rand8() & 1) {
        MgPlayerMotionRegisterData(obj, 14, dir | 0x10, 1, 120);
    } else {
        MgPlayerMotionRegisterData(obj, 14, dir | 0x3C, 1, 120);
    }
    MgPlayerMotionRegisterData(obj, 17, dir | 0x18, 0, 0);
    MgPlayerMotionRegisterData(obj, 22, dir | 0x24, 1, 0);
    MgPlayerMotionRegisterData(obj, 21, dir | 0x62, 0, 0);
    MgPlayerMotionRegisterData(obj, 32, dir | 0x67, 0, 0);
    MgPlayerMotionRegisterData(obj, 35, dir | 0x52, 1, 0);
    MgPlayerMotionRegisterData(obj, 36, dir | 0x5F, 2, 0);
    obj->motion[37] = obj->motion[1];
    work->motData[74] = work->motData[2];
    work->motData[75] = work->motData[3];
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerHitFlagSet(obj, 2, 2);
    MgPlayerHitFlagSet(obj, 3, 2);
    for (i = 0; i < 6; i++) {
        MgPlayerHitFlagSet(obj, i + 4, 2);
    }
    if (dir >> 16 == 5) {
        obj->scale.x = obj->scale.y = obj->scale.z = 0.95f;
    }
    if (dir >> 16 == 3) {
        obj->scale.x = obj->scale.y = obj->scale.z = 1.1f;
    }
    MgPlayerObjs[MgPlayerNum++] = obj;
    obj->model[9] = LoadFormFile(0x41000C, 0xA8D);
    if (runningOfTheBulb_PlayerInitNum == 0) {
        runningOfTheBulb_AuraAnimData = DataRead(0x41000B);
    }
    extra->auraAnim = runningOfTheBulb_AuraAnim = HmfAnimCreate(HmfModelData[obj->model[9]].hmf, runningOfTheBulb_AuraAnimData, 0, runningOfTheBulb_AuraTexName);
    HmfModelObjAttrSet(obj->model[9], 0x60000000, 0x20000000);
    Hu3DModelRemakeStatic(obj->model[9]);
    Hu3DModelDynamicFree(obj->model[9]);
    HmfAnimBankSet(runningOfTheBulb_AuraAnim, 1);
    if (runningOfTheBulb_PlayerInitNum == 3) {
        HuMemDirectFree(runningOfTheBulb_AuraAnimData);
    }
    runningOfTheBulb_PlayerInitNum++;
    extra->auraScaleY = runningOfTheBulb_AuraScaleTbl[charNo].x;
    extra->auraScaleX = runningOfTheBulb_AuraScaleTbl[charNo].y;
    extra->auraDist = runningOfTheBulb_AuraPosTbl[charNo].x;
    extra->auraY = runningOfTheBulb_AuraPosTbl[charNo].y;
    if (GwPlayer[playerNo].group == 0) {
        omSetTra(obj, runningOfTheBulb_StartPosTbl[0].x, runningOfTheBulb_StartPosTbl[0].y, runningOfTheBulb_StartPosTbl[0].z);
        Hu3DModelPosSet(obj->model[1], runningOfTheBulb_StartPosTbl[0].x, runningOfTheBulb_StartPosTbl[0].y, runningOfTheBulb_StartPosTbl[0].z);
        extra->unk_14 = 1;
        extra->unk_16 = 1;
        runningOfTheBulb_CarrierObj = obj;
    } else {
        omSetTra(obj, runningOfTheBulb_StartPosTbl[runningOfTheBulb_StartPosNo].x, runningOfTheBulb_StartPosTbl[runningOfTheBulb_StartPosNo].y, runningOfTheBulb_StartPosTbl[runningOfTheBulb_StartPosNo].z);
        Hu3DModelPosSet(obj->model[1], runningOfTheBulb_StartPosTbl[runningOfTheBulb_StartPosNo].x, runningOfTheBulb_StartPosTbl[runningOfTheBulb_StartPosNo].y, runningOfTheBulb_StartPosTbl[runningOfTheBulb_StartPosNo].z);
        extra->unk_14 = runningOfTheBulb_StartPosNo - 1;
        extra->unk_16 = 1;
        runningOfTheBulb_StartPosNo++;
    }
    obj->func_ptr = runningOfTheBulb_PlayerOpeningMain;
}

// Runs a player in the opening. The pad values are put back after the call.
void runningOfTheBulb_PlayerOpeningMain(omObjData* obj) {
    u16 padNo;
    s16 oldBtn;
    s16 oldTrg;
    s16* btn;
    s16* trg;
    s8 stickX;
    s8 stickY;
    s16* trgTbl;

    if (runningOfTheBulb_GameState == 1) {
        obj->func_ptr = &runningOfTheBulb_PlayerMain;
        return;
    }
    
    padNo = ((unkGlobalStruct_00*) obj->data)->unk_56;
    stickX = ContStkX[padNo];
    stickY = ContStkY[padNo];
    trgTbl = ContBtnTrg;
    trg = &trgTbl[padNo];
    oldTrg = *trg;
    btn = &ContBtn[padNo];
    oldBtn = *btn;
    MgPlayerMain(obj);
    ContStkX[padNo] = stickX;
    ContStkY[padNo] = stickY;
    *trg = oldTrg;
    *btn = oldBtn;
}

// flags: 2 = pressed flat by a Thwomp, 4 = held by a Boo, 8 = the Boo goes into the player, 0x10 = caught by Big Boo,
// 0x20 = is gone, 0x40 = slow walk, 0x80 = is back on the way, 0x100 = has turned to the camera.
typedef struct {
    u16 flags;
    s16 playerNo;
    char pad_04[0x24];
    omObjData *floorObj;
    omObjData *booObj;
    char pad_30[8];
    f32 auraRate;
    f32 auraScaleY;
    f32 auraScaleX;
    f32 auraDist;
    f32 auraY;
    char pad_4C[0x10];
    f32 shrinkX;
    f32 shrinkY;
    f32 shrinkZ;
} PlayerExtra;
// fallSpeed is 1000 while the player stands on the ground. hitBy = player who has hit this one, or -1.
typedef struct {
    char pad_00[0x38];
    f32 fallSpeed;
    f32 angle;
    f32 speed;
    char pad_44[0xC];
    u16 flags;
    char pad_52;
    s8 floorNo;
    s8 hitPlayer;
    char pad_55;
    s8 padNo;
    char pad_57;
    s8 playerNo;
    char pad_59[0xF];
    u16 *booFlags;
    char pad_6C[0x30];
    s16 motTime;
    char pad_9E[0x13];
    s8 hitBy;
    char pad_B2[0x32];
    PlayerExtra *extra;
} PlayerWork;
s32 MgPlayerThrow(omObjData *, s32);
s32 MgPlayerGrab(omObjData *, omObjData *);
void MgPlayerGrabEnd(omObjData *);
void MgPlayerMotionTexSet(omObjData *);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
s32 runningOfTheBulb_GoalCheck(omObjData *);
void runningOfTheBulb_ComMain(omObjData *);
void runningOfTheBulb_BigBooEatMain(omObjData *);
void runningOfTheBulb_BooRelease(omObjData *arg0, f32 arg1);
void runningOfTheBulb_PlayerEatenMain(omObjData *);
void runningOfTheBulb_ComHeldMain(omObjData *);
// The same place as StageObjs[1].
extern omObjData *runningOfTheBulb_StageObj;
u16 MgPlayerMotionGet(omObjData *obj);
s32 MgPlayerMotionForce(omObjData *obj, u16 motion);

// Runs one player in every frame.
void runningOfTheBulb_PlayerMain(omObjData *playerObj) {
    PlayerWork *work = playerObj->data;
    PlayerExtra *extra = work->extra;
    s16 padNo = (s8) work->padNo;
    f32 auraDist = extra->auraDist;
    f32 auraY = extra->auraY;
    s8 stickX = ContStkX[(u16) padNo];
    s8 stickY = ContStkY[(u16) padNo];
    u16 trigger = ContBtnTrg[(u16) padNo];
    u16 button = ContBtn[(u16) padNo];
    f32 angle;
    f32 dist;
    f32 scale;
    f32 x;
    s16 i;
    omObjData *obj;
    PlayerWork *other;
    u16 *booFlags;

    if (runningOfTheBulb_GameState == 2) {
        ContStkX[(u16) padNo] = ContStkY[(u16) padNo] = 0; ContBtnTrg[(u16) padNo] = ContBtn[(u16) padNo] = 0;
        if (work->fallSpeed != 1000.0f) {
            angle = atan2df(-playerObj->trans.x, -playerObj->trans.z);
            ContStkX[(u16) padNo] = sindf(angle) * 80.0f;
            ContStkY[(u16) padNo] = -cosdf(angle) * 80.0f;
        } else if (!(extra->flags & 0x80)) {
            extra->flags |= 0x80;
            ContStkX[(u16) padNo] = ContStkY[(u16) padNo] = 0; ContBtnTrg[(u16) padNo] = ContBtn[(u16) padNo] = 0;
        }
        MgPlayerMain(playerObj);
    } else {
        if (work->hitBy != -1) {
            if (extra->flags & 4) {
                if (extra->flags & 0x40) {
                    MgPlayerMotionSwap(playerObj, 1, 35);
                    if (MgPlayerMotionGet(playerObj) == 1) {
                        MgPlayerMotionForce(playerObj, 1);
                    }
                    extra->flags &= ~0x40;
                }
                extra->flags &= ~4;
                booFlags = ((PlayerWork *) extra->booObj->data)->booFlags;
                if (*booFlags & 8) {
                    *booFlags &= ~8;
                    other = runningOfTheBulb_PlayerObj[work->hitBy]->data;
                    runningOfTheBulb_BooRelease(extra->booObj, other->angle);
                } else {
                    runningOfTheBulb_BooRelease(extra->booObj, 1000.0f);
                }
                extra->booObj = NULL;
            }
            work->hitBy = -1;
        }
        if (extra->flags & 0x10) {
            PlaySound(807);
            CharFXPlayPlayer(1119, extra->playerNo);
            omVibrate(work->playerNo, 2, 2, 20);
            extra->flags &= ~0x10;
            if (extra->booObj != NULL) {
                runningOfTheBulb_BooRelease(extra->booObj, 1000.0f);
            }
            work->speed = 0.0f;
            work->fallSpeed = 1000.0f;
            MgStickSmoothReset(playerObj);
            extra->flags |= 0x20;
            Hu3DModelAttrChange(playerObj->model[9], 4, 4);
            if (playerObj == runningOfTheBulb_CarrierObj || (runningOfTheBulb_IslandF != 0 && work->playerNo == 0)) {
                HuAudSeqFadeOut(40);
                runningOfTheBulb_GameState = 2;
                runningOfTheBulb_ResultState = 9;
                runningOfTheBulb_StageObj->work[0] = 0;
                runningOfTheBulb_BigBooObj->func_ptr = runningOfTheBulb_BigBooEatMain;
                MgSeStopAll();
                for (i = 0; i < 4; i++) {
                    if (GwPlayer[i].coins < 5) {
                        GwPlayer[i].coins_mg -= GwPlayer[i].coins;
                    } else {
                        GwPlayer[i].coins_mg -= 5;
                    }
                }
            }
            dist = kmc_sqrtf((runningOfTheBulb_BigBooObj->trans.x - playerObj->trans.x) * (runningOfTheBulb_BigBooObj->trans.x - playerObj->trans.x) + (runningOfTheBulb_BigBooObj->trans.y + 300.0f - playerObj->trans.y) * (runningOfTheBulb_BigBooObj->trans.y + 300.0f - playerObj->trans.y) + (runningOfTheBulb_BigBooObj->trans.z + 100.0f - playerObj->trans.z) * (runningOfTheBulb_BigBooObj->trans.z + 100.0f - playerObj->trans.z));
            dist /= 10.0f;
            extra->shrinkX = (runningOfTheBulb_BigBooObj->trans.x - playerObj->trans.x) / dist;
            extra->shrinkY = (runningOfTheBulb_BigBooObj->trans.y + 300.0f - playerObj->trans.y) / dist;
            extra->shrinkZ = (runningOfTheBulb_BigBooObj->trans.z + 100.0f - playerObj->trans.z) / dist;
            playerObj->func_ptr = runningOfTheBulb_PlayerEatenMain;
            return;
        }
        if (extra->flags & 4) {
            runningOfTheBulb_ComHeldMain(playerObj);
        } else if (GwPlayer[work->playerNo].flags & 1) {
            ContStkX[(u16) padNo] = ContStkY[(u16) padNo] = 0; ContBtnTrg[(u16) padNo] = ContBtn[(u16) padNo] = 0;
            runningOfTheBulb_ComMain(playerObj);
        }
        if (work->floorNo >= 0) {
            extra->floorObj = MgFloorObjs[work->floorNo];
        }
        if (extra->flags & 2) {
            scale = playerObj->scale.y;
            if (scale < 0.7f) {
                scale = 0.7f;
            }
            Hu3DModelScaleSet(playerObj->model[9], playerObj->scale.x * extra->auraScaleX, scale * extra->auraScaleY, playerObj->scale.z);
            if (!(work->flags & 7)) {
                extra->flags &= ~2;
                Hu3DModelScaleSet(playerObj->model[9], extra->auraScaleX, extra->auraScaleY, 1.0f);
                for (i = 0; i < 6; i++) {
                    MgPlayerHitFlagSet(playerObj, i + 4, 2);
                }
            }
            auraDist = 150.0f;
        }
        if (runningOfTheBulb_DossunHitCheck(playerObj) != NULL) {
            if (work->fallSpeed != 1000.0f) {
                if (work->fallSpeed < 0.0f) {
                    work->fallSpeed = -work->fallSpeed;
                }
            } else if (playerObj->trans.y <= 0.0f && !(extra->flags & 2)) {
                work->flags |= 1;
                work->motTime = 0;
                playerObj->trans.y = 0.0f;
                extra->flags |= 2;
                for (i = 0; i < 6; i++) {
                    MgPlayerHitFlagSet(playerObj, i + 4, 1);
                }
                omVibrate(work->playerNo, 2, 2, 20);
            }
        }
        if (extra->flags & 8) {
            ContStkX[(u16) padNo] = ContStkY[(u16) padNo] = 0; ContBtn[(u16) padNo] = ContBtnTrg[(u16) padNo] = 0;
        }
        MgPlayerMain(playerObj);
        if (playerObj->trans.y < 0.0f) {
            omSetTra(playerObj, playerObj->trans.x, 0.0f, playerObj->trans.z);
        }
        if ((u16) runningOfTheBulb_GoalCheck(playerObj) == 1) {
            return;
        }
        if (runningOfTheBulb_BigBooObj->trans.z - 200.0f <= playerObj->trans.z && playerObj->trans.y <= 550.0f) {
            extra->flags |= 0x10;
        }
        if ((extra->flags & 4) && extra->booObj != NULL) {
            if (!(extra->flags & 8)) {
                if (extra->auraRate < 1.0f) {
                    extra->auraRate += 0.15f;
                    if (extra->auraRate > 1.0f) {
                        extra->auraRate = 1.0f;
                    }
                    Hu3DModelScaleSet(playerObj->model[9], extra->auraRate * extra->auraScaleX, extra->auraRate * extra->auraScaleY, extra->auraRate);
                }
                omSetTra(extra->booObj, playerObj->trans.x, playerObj->trans.y + 100.0f, playerObj->trans.z);
            }
            if (work->hitPlayer != -1 && !(extra->flags & 8)) {
                obj = MgPlayerObjs[work->hitPlayer];
                if (obj == runningOfTheBulb_CarrierObj) {
                    other = obj->data;
                    if (!(other->extra->flags & 4)) {
                        MgPlayerThrow(obj, 0);
                        MgPlayerGrabEnd(runningOfTheBulb_CarrierObj);
                        other->flags &= ~0x20;
                        if (MgPlayerGrab(playerObj, runningOfTheBulb_BulbObj) == 1) {
                            MgPlayerMotionTexSet(playerObj);
                        }
                        runningOfTheBulb_CarrierObj = playerObj;
                        Hu3DModelAttrChange(runningOfTheBulb_BulbObj->model[0], 4, 0);
                    }
                }
            }
        }
        x = sindf(45.0f) * auraDist + playerObj->trans.x;
        Hu3DModelPosSet(playerObj->model[9], x, auraY + playerObj->trans.y, cosdf(45.0f) * auraDist + playerObj->trans.z);
    }
    ContStkX[(u16) padNo] = stickX;
    ContStkY[(u16) padNo] = stickY;
    ContBtnTrg[(u16) padNo] = trigger;
    ContBtn[(u16) padNo] = button;
}

// The player gets smaller and flies into Big Boo's mouth.
void runningOfTheBulb_PlayerEatenMain(omObjData* obj) {
    unk_Struct01* extra;

    extra = ((unkGlobalStruct_00*) obj->data)->unk_E4;
    extra->unk_58 -= 0.05f;
    omSetSca(obj, extra->unk_58, extra->unk_58, extra->unk_58);
    omSetTra(obj, obj->trans.x + extra->unk_5C, obj->trans.y + extra->unk_60, obj->trans.z + extra->unk_64);
    
    if (++extra->unk_54 >= 20) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        Hu3DModelAttrChange(obj->model[9], 4, 4);
        if (obj == runningOfTheBulb_CarrierObj) {
            Hu3DModelAttrChange(runningOfTheBulb_BulbObj->model[0], 4, 4);
        }
        obj->func_ptr = NULL;
    }
}

// The players walk to their places in front of the stand by themselves.
void runningOfTheBulb_PlayerGoalMain(omObjData* obj) {
    f32 angle;
    s16* btn;
    s16* trg;
    u16 padNo;
    u8 stickX;
    u8 stickY;
    u16 oldBtn;
    u16 oldTrg;
    unkGlobalStruct_00* work;
    s16* btnTbl;

    work = obj->data;
    if ((runningOfTheBulb_StageObjs[1])->work[0] == 0) {
        obj->func_ptr = &runningOfTheBulb_PlayerThrowMain;
        return;
    }
    padNo = work->unk_56;
    stickX = ContStkX[padNo];
    stickY = ContStkY[padNo];
    btnTbl = ContBtn;
    btn = &btnTbl[padNo];
    oldBtn = *btn;
    trg = &ContBtnTrg[padNo];
    oldTrg = *trg;
    *trg = 0;
    *btn = 0;
    ContStkY[padNo] = 0;
    ContStkX[padNo] = 0;
    
    if (obj->trans.z > runningOfTheBulb_ThrowPosTbl[work->unk_58][1]) {
        angle = runningOfTheBulb_ComWayGet(obj, NULL, runningOfTheBulb_ThrowPosTbl[work->unk_58][0], runningOfTheBulb_ThrowPosTbl[work->unk_58][1], 40.0f, 190.0f);
        ContStkX[padNo] = (sindf(angle) * 80.0f);
        ContStkY[padNo] = (-cosdf(angle) * 80.0f);
    }
    
    MgPlayerMain(obj);
    ContStkX[padNo] = stickX;
    ContStkY[padNo] = stickY;
    ContBtn[padNo] = oldBtn;
    ContBtnTrg[padNo] = oldTrg;
}

typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; char pad_40[0x16]; s8 padNo; char pad_57; s8 playerNo; } ThrowWork;

// The player with the bulb throws it onto the stand, the others look at it.
void runningOfTheBulb_PlayerThrowMain(omObjData *obj) {
    ThrowWork *work = obj->data;
    ThrowWork *other;
    u16 padNo = work->padNo;
    s8 stickX = ContStkX[padNo];
    s8 stickY = ContStkY[padNo];
    u16 button = ContBtn[padNo];
    u16 trigger = ContBtnTrg[padNo];
    s32 i;
    omObjData *carrier;
    f32 angle;

    ContStkX[padNo] = ContStkY[padNo] = 0;
    ContBtn[padNo] = ContBtnTrg[padNo] = 0;
    switch (runningOfTheBulb_ThrowState) {
        case 0:
            carrier = runningOfTheBulb_CarrierObj;
            if (obj == carrier) {
                angle = atan2df(0.0f - obj->trans.x, -2235.0f - obj->trans.z);
                if (angle < 0.0f) {
                    angle += 360.0f;
                }
                if (work->fallSpeed == 1000.0f) {
                    if (work->angle == angle) {
                        runningOfTheBulb_ThrowState = 1;
                        MgPlayerMotionSwap(obj, 0x14, 0x24);
                        MgPlayerMotionForce(obj, 0x14);
                        MgPlayerMotionUpdate(obj);
                        for (i = 0; i < 4; i++) {
                            if (runningOfTheBulb_PlayerObj[i] != runningOfTheBulb_CarrierObj) {
                                work = runningOfTheBulb_PlayerObj[i]->data;
                                angle = atan2df(0.0f - runningOfTheBulb_PlayerObj[i]->trans.x, -2235.0f - runningOfTheBulb_PlayerObj[i]->trans.z);
                                if (angle < 0.0f) {
                                    angle += 360.0f;
                                }
                                work->angle = angle;
                            }
                        }
                    } else {
                        work->angle = angle;
                    }
                } else {
                    ContStkY[padNo] = 80;
                }
                break;
            } else {
                other = carrier->data;
                if (obj->trans.z <= -1770.0f && other->fallSpeed != 1000.0f) {
                    angle = runningOfTheBulb_ComWayGet(obj, NULL, runningOfTheBulb_ThrowPosTbl[work->playerNo][0], runningOfTheBulb_ThrowPosTbl[work->playerNo][1], 40.0f, 250.0f);
                    ContStkX[padNo] = sindf(angle) * 80.0f;
                    ContStkY[padNo] = -cosdf(angle) * 80.0f;
                    break;
                }
            }
        case 1:
            angle = atan2df(0.0f - obj->trans.x, -2235.0f - obj->trans.z);
            if (angle < 0.0f) {
                angle += 360.0f;
            }
            work->angle = angle;
            break;
    }
    MgPlayerMain(obj);
    ContStkX[padNo] = stickX;
    ContStkY[padNo] = stickY;
    ContBtn[padNo] = button;
    ContBtnTrg[padNo] = trigger;
} //https://decomp.me/scratch/eJF8g

typedef struct {
    /* 0x00 */ char pad_00[60];
    /* 0x3C */ f32 angle;
    /* 0x40 */ char pad_40[164];
    /* 0xE4 */ void *extra;
} TurnWork;
typedef struct {
    /* 0x00 */ char pad_00[76];
    /* 0x4C */ s16 turnTime;
    /* 0x4E */ char pad_4E[2];
    /* 0x50 */ f32 turnSpeed;
} TurnStartExtra;
void runningOfTheBulb_PlayerTurnMain(omObjData *arg0);

// Starts a turn on the spot.
void runningOfTheBulb_PlayerTurnSet(omObjData *obj, f32 angle) {
    f32 diff;
    TurnWork *work;
    TurnStartExtra *extra;

    work = obj->data;
    extra = work->extra;
    extra->turnTime = 0xA;
    MgPlayerMotionForce(obj, 1);
    diff = angle - work->angle;
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (!(diff < 180.0f)) {
        diff = -(360.0f - diff);
    }
    diff /= 10.0f;
    extra->turnSpeed = diff;
    obj->func_ptr = runningOfTheBulb_PlayerTurnMain;
}

typedef struct {
    /* 0x00 */ u16 flags;
    /* 0x02 */ char pad_02[74];
    /* 0x4C */ u16 turnTime;
    /* 0x4E */ char pad_4E[2];
    /* 0x50 */ f32 turnSpeed;
} TurnExtra;

// Turns the player until the direction is reached.
void runningOfTheBulb_PlayerTurnMain(omObjData *obj) {
    f32 angle;
    u16 time;
    TurnWork *work;
    TurnExtra *extra;

    work = obj->data;
    extra = work->extra;
    MgPlayerMotionUpdate(obj);
    angle = work->angle + extra->turnSpeed;
    work->angle = angle;
    HuMtxRotXYZF(HmfModelData[*obj->model].mtx[0], 0.0f, angle, 0.0f);
    time = extra->turnTime - 1;
    extra->turnTime = time;
    if (!(time & 0xFFFF)) {
        extra->flags = (u16) (extra->flags | 0x100);
        MgPlayerMotionSet(obj, 0);
        MgPlayerMotionUpdate(obj);
        obj->func_ptr = NULL;
    }
}

void runningOfTheBulb_PlayerEndMain(omObjData *obj) {
    Hu3DModelAttrChange(obj->model[9], 0x4, 0x4);
    MgPlayerMotionUpdate(obj);
}

// Does nothing.
void runningOfTheBulb_Dummy(omObjData *obj) {
}

typedef struct { char pad_00[0x38]; f32 fallSpeed; char pad_3C[0xA8]; u16 *flags; } PlayerFlagsWork;
s32 MgPlayerStateGet(omObjData *obj);

// 1 when all players stand still or are gone.
s32 runningOfTheBulb_PlayerStopCheck(void) {
    s32 i;
    u16 count;
    PlayerFlagsWork *work;
    u16 *flags;

    count = 0;
    for (i = 0; i < 4; i++) {
        work = runningOfTheBulb_PlayerObj[i]->data;
        flags = work->flags;
        if (*flags & 0x30) {
            count++;
        } else if (work->fallSpeed == 1000.0f) {
            if (*flags & 0x80) {
                if (MgPlayerStateGet(runningOfTheBulb_PlayerObj[i]) == 2) {
                    count++;
                }
            }
        }
    }
    return count == 4;
}

typedef struct {
    /* 0x00 */ char pad_00[52];
    /* 0x34 */ s32 height;
    /* 0x38 */ f32 fallSpeed;
    /* 0x3C */ s32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 radius;
    /* 0x4C */ char pad_4C[4];
    /* 0x50 */ s16 flags;
    /* 0x52 */ s8 kind;
    /* 0x53 */ char pad_53;
    /* 0x54 */ s8 unk_54;
    /* 0x55 */ char pad_55[7];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ char pad_64[4];
    /* 0x68 */ void *boo;
} BooObjInitWork;
typedef struct {
    /* 0x00 */ char pad_00[64];
    /* 0x40 */ u16 flashSpr;
    /* 0x42 */ u16 flashModel;
} BooSprWork;
typedef struct {
    /* 0x00 */ s16 body;
    /* 0x02 */ char pad_02[2];
    /* 0x04 */ u16 shadow;
} BooModel;
extern omObjData *MgObjs[];
void HmfSprAttrChange(s16 index, u8 arg1, u8 arg2);
void runningOfTheBulb_BooPosSet(omObjData *arg0);
void runningOfTheBulb_BooMain(omObjData *arg0);

// Loads one of the small Boos.
void runningOfTheBulb_BooInit(omObjData *obj) {
    u16 flashModel;
    u16 flashSpr;
    u16 objNo;
    BooSprWork *boo;
    BooObjInitWork *work;

    ((BooModel *) obj->model)->body = LoadFormFile(0x410006, 0xA89);
    ((BooModel *) obj->model)->shadow = LoadFormFile(6, 0x689);
    Hu3DModelColorChangeInit(((BooModel *) obj->model)->body);
    Hu3DModelColorChangeInit((s16) ((BooModel *) obj->model)->shadow);
    work = HuMemAllocTag(0x6C, 0x7918);
    obj->data = work;
    work->boo = HuMemAllocTag(0x44, 0x7918);
    work->unk_44 = 0.1f;
    work->radius = 70.0f;
    work->height = 0;
    work->angle = 0;
    work->unk_5C = 0;
    work->kind = 7;
    work->unk_60 = 0;
    work->flags = 0x40;
    work->unk_54 = 1;
    work->fallSpeed = 1000.0f;
    work->speed = 6.0f;
    runningOfTheBulb_BooPosSet(obj);
    boo = work->boo;
    flashSpr = HmfSprModelCreate((void *)-1, 0x69D, 8);
    boo->flashSpr = flashSpr;
    HmfSprData[(s16) flashSpr].texture = (s16) (u16) runningOfTheBulb_FlashAnim;
    flashModel = (u16) HmfSprData[(s16) boo->flashSpr].model;
    boo->flashModel = flashModel;
    HmfModelObjAttrSet((s16) flashModel, 0x70000000, 0x70000000);
    Hu3DModelScaleSet((s16) boo->flashModel, 2.0f, 2.0f, 2.0f);
    HmfSprAttrChange((s16) boo->flashSpr, 1, 1);
    objNo = (u16) MgObjNum;
    MgObjNum = objNo + 1;
    MgObjs[objNo] = (s32) obj;
    obj->func_ptr = runningOfTheBulb_BooMain;
}

typedef struct { s16 flags; s16 timer; s16 alpha; s32 targetObj; s32 unk_0C; s32 unk_10; s32 playerObj; s32 unk_18; s32 waveAngle; f32 rotY; f32 moveX; f32 moveZ; f32 unk_2C; f32 unk_30; f32 unk_34; } BooInitWork;
typedef struct { char pad_00[0x68]; BooInitWork *boo; } BooPtrWork;
double fmod(double x, double y);
void runningOfTheBulb_BooShadowSet(omObjData *arg0);

// Puts the Boo at a new random place beside the way.
void runningOfTheBulb_BooPosSet(omObjData *obj) {
    BooInitWork *boo = ((BooPtrWork *) obj->data)->boo;
    f32 x;
    f32 y;
    f32 z;
    f32 dist;
    f32 angle;
    f32 baseZ;
    u8 random;

    boo->flags = 1;
    boo->targetObj = 0;
    boo->unk_0C = 0;
    boo->unk_10 = 0;
    boo->playerObj = 0;
    boo->timer = 0;
    boo->waveAngle = 0;
    boo->rotY = 0.0f;
    boo->moveX = boo->moveZ = boo->rotY;
    baseZ = runningOfTheBulb_CarrierObj->trans.z;
    random = rand8();
    dist = random + rand8();
    dist = fmod(dist, 1000.0);
    // dist is below 1000 here, so it is always 1100.
    if (dist < 1100.0f) {
        dist = 1100.0f;
    }
    random = rand8();
    angle = random + rand8();
    angle = fmod(angle, 180.0) + 90.0;
    x = cosdf(angle) * (rand8() % 100);
    if (x < 0.0f) {
        x += -450.0f;
    } else {
        x += 650.0f;
    }
    z = sindf(angle) * dist + baseZ;
    if (runningOfTheBulb_BigBooObj->trans.z - 200.0f < z) {
        z = runningOfTheBulb_BigBooObj->trans.z - 1000.0f;
    }
    rand8();
    y = rand8() % 10;
    y += 120.0f;
    Hu3DModelTPLvlSet(obj->model[0], 0x10);
    Hu3DModelTPLvlSet(obj->model[2], 0xEF);
    boo->alpha = 0x10;
    boo->unk_2C = boo->unk_30 = boo->unk_34 = 0.0f;
    omSetTra(obj, x, y, z);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    runningOfTheBulb_BooShadowSet(obj);
    Hu3DModelAttrChange(obj->model[0], 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    HuMtxRotXYZF(&HmfModelData[obj->model[0]].mtx, 0.0f, boo->rotY, 0.0f);
}

// flags of BooWork: 2 = holds a player, 4 = a computer player goes after it, 8 = goes into the player, 0x10 = was hit
// away, 0x20 = its sound has played.
typedef struct { char pad_00[0x40]; f32 speed; char pad_44[0x24]; struct BooWork *boo; } BooObjWork;
typedef struct { u16 flags; char pad_02[0x36]; f32 auraRate; f32 auraScaleY; f32 auraScaleX; } BooPlayerExtra;
typedef struct { char pad_00[0xE4]; BooPlayerExtra *extra; } BooPlayerWork;
typedef struct BooWork { u16 flags; u16 timer; union { u16 half; u8 byte[2]; } alpha; char pad_06[0xE]; omObjData *playerObj; char pad_18[4]; f32 waveAngle; f32 rotY; } BooWork;
s32 runningOfTheBulb_BooDispCheck(omObjData *arg0);
void runningOfTheBulb_BooTargetClear(BooLink *arg0);
omObjData *runningOfTheBulb_BooTargetGet(omObjData *arg0, f32 *arg1);

// Flies to the nearest player. After it has touched one, it goes into that player.
void runningOfTheBulb_BooMain(omObjData *obj) {
    f32 dist;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 angle;
    f32 diff;
    BooObjWork *work = obj->data;
    BooWork *boo = work->boo;
    BooPlayerExtra *extra;
    omObjData *target;

    if (runningOfTheBulb_GameState == 2 && (u16) runningOfTheBulb_ClearF == 1) {
        return;
    }
    if (!(boo->flags & 2)) {
        target = runningOfTheBulb_BooTargetGet(obj, &dist);
        if (target != NULL) {
            x = target->trans.x;
            y = target->trans.y + 100.0f;
            z = target->trans.z;
        } else {
            x = 0.0f;
            y = 100.0f;
            z = Center.z;
            dist = kmc_sqrtf((x - obj->trans.x) * (x - obj->trans.x) + (y - obj->trans.y) * (y - obj->trans.y) + (z - obj->trans.z) * (z - obj->trans.z));
        }
        angle = atan2df(x - obj->trans.x, z - obj->trans.z);
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        if (angle != boo->rotY) {
            diff = angle - boo->rotY;
            if (diff < 0.0f) {
                diff += 360.0f;
            }
            if (diff < 180.0f) {
                if (diff > 2.0f) {
                    boo->rotY = boo->rotY + 2.0f;
                } else {
                    boo->rotY = boo->rotY + diff;
                }
            } else {
                if (360.0f - diff > 2.0f) {
                    boo->rotY = boo->rotY - 2.0f;
                } else {
                    boo->rotY = boo->rotY - (360.0f - diff);
                }
            }
        }
        if (boo->rotY < 0.0f) {
            boo->rotY += 360.0f;
        }
        if (boo->rotY >= 360.0f) {
            boo->rotY -= 360.0f;
        }
        HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx[0], 0.0f, boo->rotY, 0.0f);
        dx = sindf(boo->rotY) * work->speed;
        dz = cosdf(boo->rotY) * work->speed;
        if (y < obj->trans.y) {
            dy = -work->speed / 3.0f;
        } else {
            dy = work->speed / 3.0f;
        }
        boo->waveAngle += 8.0f;
        if (boo->waveAngle >= 360.0f) {
            boo->waveAngle -= 360.0f;
        }
        omSetTra(obj, obj->trans.x + dx, obj->trans.y + dy, obj->trans.z + dz);
        runningOfTheBulb_BooShadowSet(obj);
        if ((runningOfTheBulb_BooDispCheck(obj) & 0xFFFF) == 0) {
            runningOfTheBulb_BooTargetClear((BooLink *) boo);
        } else if (!(boo->flags & 0x20)) {
            PlaySound(0x329);
            boo->flags |= 0x20;
        }
    } else if (boo->flags & 8) {
        if (boo->timer == 0) {
            boo->flags &= ~8;
            extra = ((BooPlayerWork *) boo->playerObj->data)->extra;
            extra->flags &= ~8;
            omSetTra(obj, 0.0f, 0.0f, 5000.0f);
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            Hu3DModelAttrChange(obj->model[2], 4, 4);
            Hu3DModelAttrChange(boo->playerObj->model[9], 4, 0);
            Hu3DModelScaleSet(boo->playerObj->model[9], extra->auraScaleX, extra->auraScaleY, 1.0f);
            extra->auraRate = 0.1f;
            return;
        }
        x = boo->playerObj->trans.x;
        y = boo->playerObj->trans.y + 100.0f;
        z = boo->playerObj->trans.z;
        if (kmc_sqrtf((x - obj->trans.x) * (x - obj->trans.x) + (y - obj->trans.y) * (y - obj->trans.y) + (z - obj->trans.z) * (z - obj->trans.z)) >= 10.0f) {
            dx = dy = dz = 0.0f;
            if (x != obj->trans.x || z != obj->trans.z) {
                angle = atan2df(x - obj->trans.x, z - obj->trans.z);
                dx = sindf(angle) * work->speed;
                dz = cosdf(angle) * work->speed;
            }
            if (y < obj->trans.y) {
                if (fabs(y - obj->trans.y) < work->speed) {
                    dy -= fabs(y - obj->trans.y);
                } else {
                    dy -= work->speed;
                }
            } else if (y > obj->trans.y) {
                if (fabs(y - obj->trans.y) < work->speed) {
                    dy += fabs(y - obj->trans.y);
                } else {
                    dy += work->speed;
                }
            }
            omSetTra(obj, obj->trans.x + dx, obj->trans.y + dy, obj->trans.z + dz);
        }
        boo->alpha.half = (10 - boo->timer) * 23 + 16;
        Hu3DModelTPLvlSet(obj->model[0], boo->alpha.byte[1]);
        Hu3DModelTPLvlSet(obj->model[2], boo->alpha.byte[1]);
        boo->timer--;
    }
}

void runningOfTheBulb_BooGoalMain(omObjData* obj) {
    unkGlobalStruct_00* boo = ((unkGlobalStruct_00*) obj->data)->unk_68;

    if (obj->trans.z > -1600.0f) {
        boo->unk_20.floatingPoint = 180.0f;
        HuMtxRotXYZF(&HmfModelData[obj->model[0]].mtx, 0.0f, 180.0f, 0.0f);
        obj->trans.z += -13.116001f;
        return;
    }
    obj->func_ptr = NULL;
}

void runningOfTheBulb_BooShadowSet(omObjData* obj) {
    f32 scale = 2.0f - ((obj->trans.y - 100.0f) / 240.0f);
    
    if (scale < 1.0f) {
        scale = 1.0f;
    }
    
    Hu3DModelPosSet(obj->model[2], obj->trans.x, 2.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[2], scale, 2.0f, scale);
}

void runningOfTheBulb_BooHoldSet(omObjData* obj) {
    unkGlobalStruct_00* boo;

    boo = ((unkGlobalStruct_00*) obj->data)->unk_68;
    boo->unk_00 |= 0x0A;
    boo->unk_02 = 0xA;
    boo->unk_18 = 1.0f;
}

typedef struct {
    /* 0x00 */ char pad_00[20];
    /* 0x14 */ omObjData *playerObj;
    /* 0x18 */ char pad_18[8];
    /* 0x20 */ f32 rotY;
    /* 0x24 */ f32 moveX;
    /* 0x28 */ f32 moveZ;
} BooHoldWork;
typedef struct {
    /* 0x00 */ char pad_00[104];
    /* 0x68 */ BooLink *boo;
} BooLinkWork;
typedef struct {
    /* 0x00 */ char pad_00[228];
    /* 0xE4 */ u16 *flags;
} HeldPlayerWork;
typedef struct {
    /* 0x00 */ char pad_00[18];
    /* 0x12 */ s16 aura;
} PlayerModel;
void runningOfTheBulb_BooFlyMain(omObjData *arg0);

// The Boo lets the player go and flies away in the given direction. With 1000 it starts at a new place at once.
void runningOfTheBulb_BooRelease(omObjData *obj, f32 angle) {
    f32 rot;
    BooLink *boo;
    omObjData *playerObj;
    u16 *flags;

    boo = ((BooLinkWork *) obj->data)->boo;
    if (boo->flags & 2) {
        playerObj = ((BooHoldWork *) boo)->playerObj;
        flags = ((HeldPlayerWork *) playerObj->data)->flags;
        if (*flags & 0x40) {
            MgPlayerMotionSwap(playerObj, 1, 0x23);
            if ((MgPlayerMotionGet(((BooHoldWork *) boo)->playerObj) & 0xFFFF) == 1) {
                MgPlayerMotionForce(((BooHoldWork *) boo)->playerObj, 1);
            }
            *flags &= 0xFFBF;
        }
        *flags &= 0xFFF3;
        Hu3DModelAttrChange(((PlayerModel *) ((BooHoldWork *) boo)->playerObj->model)->aura, 4, 4);
    }
    runningOfTheBulb_BooTargetClear(boo);
    if (angle == 1000.0f) {
        runningOfTheBulb_BooPosSet(obj);
        return;
    }
    ((BooHoldWork *) boo)->moveX = sindf(angle);
    ((BooHoldWork *) boo)->moveZ = cosdf(angle);
    boo->timer = 0x1E;
    boo->flags |= 0x10;
    rot = ((BooHoldWork *) boo)->rotY;
    if (rot < 0.0f) {
        ((BooHoldWork *) boo)->rotY = (f32) (rot + 360.0f);
    }
    obj->func_ptr = runningOfTheBulb_BooFlyMain;
}

void runningOfTheBulb_BooTargetClear(BooLink* boo) {
    if (boo->targetObj != NULL) {
        boo->flags = (u16) (boo->flags & 0xFFFB);
        ((unkGlobalStruct_00*) boo->targetObj->data)->unk_E4->unk_30 = 0;
        boo->targetObj = NULL;
    }
}

typedef struct { u16 flags; u16 timer; union { u16 half; u8 byte[2]; } alpha; char pad_06[0x1A]; f32 rotY; f32 moveX; f32 moveZ; } BooFlyWork;
typedef struct { char pad_00[0x68]; BooFlyWork *boo; } BooFlyObjWork;

// Moves a Boo that has no player.
void runningOfTheBulb_BooFlyMain(omObjData *obj) {
    BooFlyWork *boo = ((BooFlyObjWork *) obj->data)->boo;

    if (boo->timer == 0) {
        boo->flags &= ~0x10;
        runningOfTheBulb_BooPosSet(obj);
        if (runningOfTheBulb_GameState == 2 && (u16) runningOfTheBulb_ClearF == 1) {
            obj->func_ptr = NULL;
        } else {
            obj->func_ptr = runningOfTheBulb_BooMain;
        }
        return;
    }
    boo->timer--;
    omSetTra(obj, obj->trans.x + boo->moveX * 30.0f, obj->trans.y, obj->trans.z + boo->moveZ * 30.0f);
    runningOfTheBulb_BooShadowSet(obj);
    boo->alpha.half += 10;
    if (boo->alpha.half >= 0x100) {
        boo->alpha.half = 0xFF;
        boo->timer = 0;
    }
    Hu3DModelTPLvlSet(obj->model[0], boo->alpha.byte[1]);
    Hu3DModelTPLvlSet(obj->model[2], boo->alpha.byte[1]);
    boo->rotY += 16.0f;
    if (boo->rotY >= 360.0f) {
        boo->rotY -= 360.0f;
    }
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx[0], -boo->rotY, boo->rotY, -boo->rotY);
}

typedef struct { char pad_00[2]; u16 timer; u16 alpha; char pad_06[0x32]; f32 scale; f32 angle; s16 flashSpr; s16 flashModel; } BooEndWork;
typedef struct { char pad_00[0x68]; BooEndWork *boo; } BooEndObjWork;
void HmfSprFrameSet(s16 index, u16 arg1);

// The light makes the Boo shake and disappear.
void runningOfTheBulb_BooEndMain(omObjData *obj) {
    BooEndWork *boo = ((BooEndObjWork *) obj->data)->boo;

    if (boo->timer == 45) {
        omSetSca(obj, 1.0f, 1.0f, 1.0f);
    }
    if (boo->timer >= 45) {
        omSetSca(obj, boo->scale, boo->scale, boo->scale);
        if (boo->timer & 1) {
            boo->scale -= 0.1f;
        } else {
            boo->scale += 0.040000003f;
        }
    } else {
        omSetSca(obj, (1.0f - cosdf(boo->angle) / 2.0f) * boo->scale, (1.0f - sindf(boo->angle) / 2.0f) * boo->scale, (1.0f - cosdf(boo->angle) / 2.0f) * boo->scale);
    }
    if (++boo->timer >= 75) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        Hu3DModelAttrChange(obj->model[2], 4, 4);
        Hu3DModelPosSet(boo->flashModel, obj->trans.x, obj->trans.y - 120.0f, obj->trans.z);
        Hu3DModelAttrChange(boo->flashModel, 4, 0);
        HmfSprAttrChange(boo->flashSpr, 5, 4);
        HmfSprFrameSet(boo->flashSpr, 0);
        obj->func_ptr = NULL;
    }
    boo->alpha = (u32) (sindf(boo->angle) * 16.0f + 16.0f);
    Hu3DModelTPLvlSet(obj->model[0], boo->alpha);
    Hu3DModelTPLvlSet(obj->model[2], boo->alpha);
    boo->angle += 24.0f;
    if (boo->angle >= 360.0f) {
        boo->angle -= 360.0f;
    }
}

// 1 when the Boo is above the way and in the picture.
s32 runningOfTheBulb_BooDispCheck(omObjData *obj) {
    Vec pos;
    Vec2f screen;

    if (obj->trans.x >= 382.5f || obj->trans.x <= -382.5f) {
        return 0;
    }
    if (runningOfTheBulb_BigBooObj->trans.z - 200.0f <= obj->trans.z || obj->trans.z <= -2482.5f) {
        return 0;
    }
    pos.x = obj->trans.x;
    pos.y = obj->trans.y;
    pos.z = obj->trans.z;
    Convert3DTo2D(0, &pos, &screen);
    if (screen.x < 16.0f || screen.x > 304.0f || screen.y < 16.0f || screen.y > 224.0f) {
        return 0;
    }
    return 1;
}

typedef struct {
    /* 0x00 */ char pad_00[52];
    /* 0x34 */ s32 height;
    /* 0x38 */ f32 fallSpeed;
    /* 0x3C */ s32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 radius;
    /* 0x4C */ char pad_4C[4];
    /* 0x50 */ s16 flags;
    /* 0x52 */ s8 kind;
    /* 0x53 */ char pad_53;
    /* 0x54 */ u8 unk_54;
    /* 0x55 */ char pad_55[7];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ char pad_64[4];
    /* 0x68 */ void *flash;
} BigBooInitWork;
typedef struct {
    /* 0x00 */ u16 spr;
    /* 0x02 */ u16 model;
} BigBooFlashInit;
void runningOfTheBulb_BigBooMain(omObjData *arg0);

// Loads the big Boo that follows the players.
void runningOfTheBulb_BigBooInit(omObjData *obj) {
    u16 flashModel;
    u16 flashSpr;
    u16 objNo;
    BigBooInitWork *work;
    BigBooFlashInit *flash;

    *obj->model = LoadFormFile(0x410008, 0x1899);
    work = HuMemAllocTag(0x6C, 0x7918);
    obj->data = work;
    work->unk_44 = 0.1f;
    work->radius = 150.0f;
    work->height = 0;
    work->angle = 0;
    work->unk_5C = 0;
    work->kind = 7;
    work->unk_60 = 0;
    work->flags = 0x40;
    work->unk_54 = 1;
    work->fallSpeed = 1000.0f;
    work->speed = -2.186f;
    flash = HuMemAllocTag(4, 0x7918);
    work->flash = flash;
    flashSpr = HmfSprModelCreate((void *)-1, 0x69D, 8);
    flash->spr = flashSpr;
    HmfSprData[(s16) flashSpr].texture = (s16) (u16) runningOfTheBulb_FlashAnim;
    flashModel = (u16) HmfSprData[(s16) flash->spr].model;
    flash->model = flashModel;
    HmfModelObjAttrSet((s16) flashModel, 0x70000000, 0x70000000);
    Hu3DModelScaleSet((s16) flash->model, 4.0f, 4.0f, 4.0f);
    HmfSprAttrChange((s16) flash->spr, 1, 1);
    omSetTra(obj, 0.0f, 0.0f, 2500.0f);
    Hu3DMotionAttrChange(*obj->model, 2, 2);
    objNo = (u16) MgObjNum;
    MgObjNum = objNo + 1;
    MgObjs[objNo] = (s32) obj;
    obj->work[0] = 1;
    obj->func_ptr = runningOfTheBulb_BigBooMain;
}

typedef struct {
    /* 0x00 */ char pad_00[64];
    /* 0x40 */ f32 speed;
} BigBooWork;

// The big Boo moves forward at a fixed speed, six times faster when the game is over.
void runningOfTheBulb_BigBooMain(omObjData *obj) {
    f32 z;
    s32 signal;
    s16 moveF;
    BigBooWork *work;

    if (runningOfTheBulb_GameState != 0) {
        signal = obj->signals;
        if (0 != obj->signals) {
            obj->signals = 0;
            if (signal == 1) {
                obj->work[0] = 0;
            }
        }
        work = obj->data;
        moveF = obj->work[0];
        if (moveF == 1) {
            if (runningOfTheBulb_GameState == moveF) {
                z = obj->trans.z + work->speed;
                omSetTra(obj, obj->trans.x, obj->trans.y, z);
            } else {
                z = obj->trans.z + (work->speed * 6.0f);
                omSetTra(obj, obj->trans.x, obj->trans.y, z);
            }
        }
    }
}

typedef struct {
    /* 0x00 */ s16 spr;
    /* 0x02 */ s16 model;
} BigBooFlash;
typedef struct {
    /* 0x00 */ char pad_00[64];
    /* 0x40 */ f32 speed;
    /* 0x44 */ char pad_44[36];
    /* 0x68 */ void *flash;
} BigBooEndWork;

// The big Boo vanishes in the light at the end.
void runningOfTheBulb_BigBooEndMain(omObjData *obj) {
    f32 angle;
    f32 scaleY;
    f32 scaleX;
    s32 signal;
    u16 time;
    BigBooEndWork *work;
    BigBooFlash *flash;

    signal = obj->signals;
    if (signal != 0) {
        obj->signals = 0;
        if (signal == 1) {
            obj->work[0] = 0;
        }
    }
    work = obj->data;
    flash = work->flash;
    if (obj->work[0] == 1) {
        omSetTra(obj, obj->trans.x, obj->trans.y, obj->trans.z + work->speed);
    }
    if (runningOfTheBulb_BigBooTime == 0x2D) {
        omSetSca(obj, 1.0f, 1.0f, 1.0f);
    }
    if ((u16) runningOfTheBulb_BigBooTime >= 0x2D) {
        omSetSca(obj, runningOfTheBulb_BigBooScale, runningOfTheBulb_BigBooScale, runningOfTheBulb_BigBooScale);
        if (runningOfTheBulb_BigBooTime & 1) {
            runningOfTheBulb_BigBooScale -= 0.1f;
        } else {
            runningOfTheBulb_BigBooScale += 0.040000003f;
        }
    } else {
        scaleX = (1.0f - (cosdf(runningOfTheBulb_BigBooAngle) / 2.0f)) * runningOfTheBulb_BigBooScale;
        scaleY = (1.0f - (sindf(runningOfTheBulb_BigBooAngle) / 2.0f)) * runningOfTheBulb_BigBooScale;
        omSetSca(obj, scaleX, scaleY, (1.0f - (cosdf(runningOfTheBulb_BigBooAngle) / 2.0f)) * runningOfTheBulb_BigBooScale);
    }
    time = runningOfTheBulb_BigBooTime + 1;
    runningOfTheBulb_BigBooTime = time;
    if ((u32) (time & 0xFFFF) >= 0x4B) {
        Hu3DModelAttrChange(*obj->model, 4, 4);
        obj->func_ptr = NULL;
        runningOfTheBulb_ResultState = 2;
        Hu3DModelPosSet(flash->model, obj->trans.x, obj->trans.y - 120.0f, obj->trans.z);
        Hu3DModelAttrChange(flash->model, 4, 0);
        HmfSprAttrChange(flash->spr, 5, 4);
        HmfSprFrameSet(flash->spr, 0);
        PlaySound(0x333);
    }
    angle = runningOfTheBulb_BigBooAngle + 24.0f;
    runningOfTheBulb_BigBooAngle = angle;
    if (angle >= 360.0f) {
        runningOfTheBulb_BigBooAngle = angle - 360.0f;
    }
}

void runningOfTheBulb_BigBooEatMain(omObjData *obj) {
    f32 scale;
    f32 angle;

    scale = (sindf(runningOfTheBulb_BigBooEatAngle) * 0.3f) + 1.0f;
    runningOfTheBulb_BigBooEatScale = scale;
    omSetSca(obj, obj->scale.x, scale, obj->scale.z);
    angle = runningOfTheBulb_BigBooEatAngle + 10.0f;
    runningOfTheBulb_BigBooEatAngle = angle;
    runningOfTheBulb_BigBooEatAngle = (f32) fmod((f64) angle, 360.0);
}

typedef struct {
    /* 0x00 */ char pad_00[4];
    /* 0x04 */ s8 state;
    /* 0x05 */ s8 floorNo;
} StandWork;
typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u16 stand;
} StandModel;

// Loads the stand for the bulb at the end of the way.
void runningOfTheBulb_StandInit(omObjData *obj) {
    u16 floorNo;
    StandWork *work;

    ((StandModel *) obj->model)->unk_00 = -1;
    ((StandModel *) obj->model)->stand = LoadFormFile(0x410004, 0x699);
    floorNo = MgFloorObjNum;
    MgFloorObjNum = floorNo + 1;
    MgFloorObjs[floorNo] = obj;
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    work->state = 1;
    work->floorNo = 3;
    MgObjBoxWallSet(obj, 1000.0f, 1000.0f, -400.0f, -450.0f, 400.0f, 500.0f);
    omSetTra(obj, 0.0f, 0.0f, -2500.0f);
    MgObjNoBounceSet(obj);
    obj->func_ptr = NULL;
}

typedef struct { f32 unk_00; f32 speedX; f32 startY; f32 speedZ; char pad_10[0x14]; } BulbInitWork;
typedef struct { char pad_00[0x34]; f32 height; f32 fallSpeed; s32 angle; s32 speed; f32 unk_44; f32 radius; f32 unk_4C; s16 flags; s8 kind; s8 unk_53; s8 unk_54; char pad_55[3]; f32 unk_58; s32 unk_5C; s32 unk_60; char pad_64[4]; BulbInitWork *bulb; } BulbObjInitWork;

void runningOfTheBulb_BulbThrowMain(omObjData *arg0);
// Loads the bulb.
void runningOfTheBulb_BulbInit(omObjData *obj) {
    BulbObjInitWork *work;
    BulbInitWork *bulb;

    obj->model[0] = LoadFormFile(0x410003, 0x689);
    obj->model[1] = LoadFormFile(0x41000D, 0x1A8D);
    obj->data = work = HuMemAllocTag(0x6C, 0x7918);
    work->bulb = bulb = HuMemAllocTag(0x24, 0x7918);
    work->unk_44 = 0.1f;
    work->radius = 30.0f;
    work->height = 50.0f;
    work->angle = 0;
    work->unk_5C = 0;
    work->fallSpeed = 1000.0f;
    work->kind = 3;
    work->unk_60 = 0;
    work->unk_4C = 0.5f;
    work->flags = 0x40;
    work->unk_54 = 1;
    work->unk_58 = 0.8f;
    work->speed = 0;
    bulb->unk_00 = 0.0f;
    bulb->speedX = bulb->startY = bulb->speedZ = bulb->unk_00;
    MgObjs[(u16) MgObjNum++] = obj;
    omSetTra(obj, runningOfTheBulb_CarrierObj->trans.x, runningOfTheBulb_CarrierObj->trans.y, runningOfTheBulb_CarrierObj->trans.z);
    obj->func_ptr = runningOfTheBulb_BulbThrowMain;
}

typedef struct {
    /* 0x00 */ char pad_00[4];
    /* 0x04 */ f32 speedX;
    /* 0x08 */ f32 startY;
    /* 0x0C */ f32 speedZ;
    /* 0x10 */ char pad_10[4];
    /* 0x14 */ f32 time;
    /* 0x18 */ char pad_18[4];
    /* 0x1C */ f32 power;
    /* 0x20 */ f32 flashScale;
} BulbThrowWork;
typedef struct {
    /* 0x00 */ char pad_00[80];
    /* 0x50 */ u16 flags;
    /* 0x52 */ char pad_52[22];
    /* 0x68 */ void *bulb;
} BulbObjWork;
void runningOfTheBulb_BulbFlyMain(omObjData *arg0);

// Waits until nobody holds the bulb, then works out its flight to the stand.
void runningOfTheBulb_BulbThrowMain(omObjData *obj) {
    f32 dx;
    f32 dist;
    f32 angle;
    BulbThrowWork *bulb;
    BulbObjWork *work;

    work = obj->data;
    bulb = work->bulb;
    if (!(!(work->flags & 0x20))) {
        return;
    }
    angle = atan2df(-2235.0f - obj->trans.z, 0.0f - obj->trans.x);
    bulb->time = 0.0f;
    bulb->power = (f32) (((f64) (250.0f - obj->trans.y) + 1350.0) / (f64) (sindf(60.0f) * 30.0f));
    dx = 0.0f - obj->trans.x;
    dist = kmc_sqrtf((dx * dx) + ((-2235.0f - obj->trans.z) * (-2235.0f - obj->trans.z)));
    bulb->speedX = (f32) (cosdf(angle) * (dist / 30.0f));
    bulb->speedZ = (f32) (sindf(angle) * (dist / 30.0f));
    bulb->startY = (f32) obj->trans.y;
    bulb->flashScale = 0.5f;
    obj->func_ptr = runningOfTheBulb_BulbFlyMain;
}

typedef struct { f32 unk_00; f32 speedX; f32 startY; f32 speedZ; f32 unk_10; f32 time; f32 unk_18; f32 power; f32 flashScale; } BulbFlyWork;
typedef struct { char pad_00[0x68]; BulbFlyWork *bulb; } BulbFlyObjWork;
void runningOfTheBulb_BulbFlashMain(omObjData *arg0);

// The bulb flies onto the stand.
void runningOfTheBulb_BulbFlyMain(omObjData *obj) {
    BulbFlyWork *bulb = ((BulbFlyObjWork *) obj->data)->bulb;
    f32 height;

    bulb->time += 1.0f;
    height = sindf(60.0f) * bulb->power * bulb->time - bulb->time * 1.5 * bulb->time;
    omSetTra(obj, obj->trans.x + bulb->speedX, height + bulb->startY, obj->trans.z + bulb->speedZ);
    omSetRot(obj, obj->rot.x - 6.0f, obj->rot.y, obj->rot.z);
    if (bulb->time >= 30.0f) {
        Hu3DModelAttrChange(obj->model[1], 4, 0);
        Hu3DModelPosSet(obj->model[1], bulb->flashScale * -270.0f + obj->trans.x, bulb->flashScale * -90.0f + obj->trans.y, bulb->flashScale * 200.0f + obj->trans.z);
        Hu3DModelRotSet(obj->model[1], 0.0f, 45.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[1], bulb->flashScale, bulb->flashScale, bulb->flashScale);
        omSetRot(obj, 180.0f, obj->rot.y, obj->rot.z);
        bulb->time = 60.0f;
        obj->func_ptr = runningOfTheBulb_BulbFlashMain;
        HuAudSeqFadeOut(0x28);
        PlaySound(0x32E);
    }
}

// The bulb shines, then all Boos disappear.
void runningOfTheBulb_BulbFlashMain(omObjData* obj) {
    u16 flip;
    unkGlobalStruct_00* bulb;
    unkGlobalStruct_00* boo;
    s32 i;

    bulb = ((unkGlobalStruct_00*) obj->data)->unk_68;
    bulb->unk_14 = bulb->unk_14 - 1.0f;
    
    if (bulb->unk_14 != 0.0f) {
        flip = runningOfTheBulb_FlashFlip ^ 1;
        runningOfTheBulb_FlashFlip = runningOfTheBulb_FlashFlip ^ 1;
        if (flip != 0) {
            bulb->unk_20.floatingPoint = bulb->unk_20.floatingPoint + 0.15f;
        } else {
            bulb->unk_20.floatingPoint = bulb->unk_20.floatingPoint - 0.09f;
        }
        Hu3DModelPosSet(obj->model[1], (bulb->unk_20.floatingPoint * -270.0f) + obj->trans.x, (bulb->unk_20.floatingPoint * -90.0f) + obj->trans.y, (bulb->unk_20.floatingPoint * 200.0f) + obj->trans.z);
        Hu3DModelScaleSet(obj->model[1], bulb->unk_20.floatingPoint, bulb->unk_20.floatingPoint, bulb->unk_20.floatingPoint);
        return;
    }
    
    PlaySound(0x330);
    PlaySound(0x331);
    obj->func_ptr = NULL;
    runningOfTheBulb_BigBooObj->func_ptr = &runningOfTheBulb_BigBooEndMain;
    
    for (i = 0; i < 4; i++) {
        boo = ((unkGlobalStruct_00*) runningOfTheBulb_BooObj[i]->data)->unk_68;
        boo->unk_02 = 0;
        boo->unk_38 = 1.0f;
        boo->unk_3C = 0;
        runningOfTheBulb_BooObj[i]->func_ptr = &runningOfTheBulb_BooEndMain;
    }
}

typedef struct { u16 flags; char pad_02[0x12]; omObjData *playerObj; } BooHitWork;
// kind: 3 = the bulb, 7 = a Boo or Big Boo.
typedef struct { char pad_00[0x52]; u8 kind; char pad_53[0x15]; BooHitWork *boo; } HitObjWork;
typedef struct { u16 flags; char pad_02[0x2A]; omObjData *booObj; omObjData *targetBoo; } HitExtra;
typedef struct { char pad_00[0x3C]; f32 angle; char pad_40[0x18]; s8 playerNo; char pad_59[0x87]; s16 punchF; char pad_E2[2]; HitExtra *extra; } HitPlayerWork;

// Called when a player touches the bulb, a Boo or Big Boo.
s32 runningOfTheBulb_PlayerHitFunc(omObjData *playerObj, omObjData *hitObj) {
    HitPlayerWork *player = playerObj->data;
    HitExtra *extra = player->extra;
    HitObjWork *work = hitObj->data;
    BooHitWork *boo;

    if (work->kind == 3) {
        if (MgPlayerGrab(playerObj, hitObj) == 1) {
            MgPlayerMotionTexSet(playerObj);
        }
    } else if (work->kind == 7) {
        if (runningOfTheBulb_GameState != 2) {
            if (player->punchF == 0) {
                if (hitObj != runningOfTheBulb_BigBooObj) {
                    boo = work->boo;
                    if (!(extra->flags & 0x3E) && !(boo->flags & 0x1A)) {
                        boo->playerObj = playerObj;
                        extra->flags |= 0xC;
                        omVibrate(player->playerNo, 10, 0, 10);
                        if (!(extra->flags & 0x40)) {
                            MgPlayerMotionSwap(playerObj, 1, 0x23);
                            if ((MgPlayerMotionGet(playerObj) & 0xFFFF) == 1) {
                                MgPlayerMotionForce(playerObj, 1);
                            }
                            extra->flags |= 0x40;
                        }
                        if (extra->targetBoo != NULL) {
                            work = extra->targetBoo->data;
                            runningOfTheBulb_BooTargetClear(work->boo);
                        }
                        extra->booObj = hitObj;
                        runningOfTheBulb_BooHoldSet(hitObj);
                    }
                } else {
                    extra->flags |= 0x10;
                }
            } else if (hitObj != runningOfTheBulb_BigBooObj) {
                boo = work->boo;
                if (!(boo->flags & 0x10)) {
                    runningOfTheBulb_BooRelease(hitObj, player->angle);
                    PlaySound(0x32B);
                }
            }
        }
    }
    return 1;
}

// Runs the opening until the game starts.
void runningOfTheBulb_OpeningMain(omObjData* obj) {
    switch (runningOfTheBulb_OpeningState) {
    case 0:
        if (WipeStatGet() == 0) {
            runningOfTheBulb_OpeningState = 1;
            GMesCreate(0xD);
            return;
        }
        return;
    case 1:
        if ((GMesStatAllGet() == 0) || (GMesStatAllGet() & 2)) {
            runningOfTheBulb_GameState = 1;
            omDelObj(obj);
            runningOfTheBulb_OpeningObj = NULL;
            mgPlayStat = 1;
            PlayMusic(0x1C);
        }
        break;
    }
}

typedef struct { char pad_00[0x40]; f32 speed; char pad_44[0xA0]; u16 *flags; } ResultPlayerWork;
extern u16 runningOfTheBulb_ResultWait;

// Shows the result and fades out.
void runningOfTheBulb_ResultMain(void) {
    ResultPlayerWork *work;
    u16 *flags;
    s32 i;
    u16 count;

    switch ((u16) runningOfTheBulb_ResultState) {
    case 0:
        break;
    case 5:
        for (i = 0; i < 4; i++) {
            runningOfTheBulb_Dummy(runningOfTheBulb_PlayerObj[i]);
        }
        GMesCreate(2);
        if (runningOfTheBulb_IslandF == 0) {
            runningOfTheBulb_ResultState = 6;
        } else {
            runningOfTheBulb_ResultState = 11;
        }
        break;
    case 6:
        if (GMesStatAllGet() & 2) {
            runningOfTheBulb_ResultState = 1;
        }
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            work = runningOfTheBulb_PlayerObj[i]->data;
            flags = work->flags;
            work->speed = 0.0f;
            MgStickSmoothReset(runningOfTheBulb_PlayerObj[i]);
            count = 0;
            if (!(*flags & 0x20)) {
                MgPlayerMotionForce(runningOfTheBulb_PlayerObj[i], 13);
                count++;
            }
            runningOfTheBulb_PlayerObj[i]->func_ptr = runningOfTheBulb_PlayerEndMain;
        }
        if (count == 4) {
            runningOfTheBulb_ResultWait = 180;
        } else {
            runningOfTheBulb_ResultWait = 165;
        }
        PlayMusic(0x37);
        runningOfTheBulb_ResultState = 7;
        break;
    case 2:
        for (i = 0; i < 4; i++) {
            work = runningOfTheBulb_PlayerObj[i]->data;
            flags = work->flags;
            if (!(*flags & 0x30)) {
                runningOfTheBulb_PlayerTurnSet(runningOfTheBulb_PlayerObj[i], 45.0f);
            }
        }
        runningOfTheBulb_ResultState = 3;
        break;
    case 3:
        count = 0;
        for (i = 0; i < 4; i++) {
            flags = ((ResultPlayerWork *) runningOfTheBulb_PlayerObj[i]->data)->flags;
            if (*flags & 0x130) {
                count++;
            }
        }
        if (count == 4) {
            runningOfTheBulb_ResultState = 5;
        }
        break;
    case 7:
        if (--runningOfTheBulb_ResultWait == 0) {
            runningOfTheBulb_ResultState = 8;
            InitFadeOut(0, 0x14);
        }
        break;
    case 8:
        if (WipeStatGet() == 0) {
            runningOfTheBulb_ExitF = 1;
        }
        break;
    case 9:
        if (runningOfTheBulb_IslandF == 0) {
            GMesCreate(0xE);
            runningOfTheBulb_ResultState = 10;
        } else {
            GMesCreate(2);
            runningOfTheBulb_ResultState = 11;
        }
        break;
    case 10:
        if ((GMesStatAllGet() & 2) && (runningOfTheBulb_PlayerStopCheck() & 0xFFFF) == 1) {
            PlayMusic(0x34);
            for (i = 0; i < 4; i++) {
                work = runningOfTheBulb_PlayerObj[i]->data;
                flags = work->flags;
                work->speed = 0.0f;
                MgStickSmoothReset(runningOfTheBulb_PlayerObj[i]);
                if (!(*flags & 0x30)) {
                    MgPlayerMotionForce(runningOfTheBulb_PlayerObj[i], 14);
                }
                Hu3DModelAttrChange(runningOfTheBulb_PlayerObj[i]->model[9], 4, 4);
                runningOfTheBulb_PlayerObj[i]->func_ptr = runningOfTheBulb_PlayerEndMain;
            }
            runningOfTheBulb_ResultWait = 150;
            runningOfTheBulb_ResultState = 7;
        }
        break;
    case 11:
        if (GMesWait() != 1) {
            runningOfTheBulb_ResultState = 8;
            InitFadeOut(0, 0x14);
        }
        break;
    }
}

// Leaves the overlay at the end, or when the system asks for it.
void runningOfTheBulb_ExitWatch(void) {
    if ((runningOfTheBulb_ExitF != 0) || (omSysExitReq != 0)) {
        runningOfTheBulb_OvlExit(0x83);
        HuAudSeqFadeOut(0x28);
    }
}

// A computer player held by a Boo walks slowly to the player with the bulb or to Big Boo.
void runningOfTheBulb_ComHeldMain(omObjData* obj) {
    f32 power;
    f32 angle;
    f32 targetZ;
    f32 targetX;
    u16 padNo;

    padNo = ((unkGlobalStruct_00*) obj->data)->unk_56;
    
    if (obj == runningOfTheBulb_CarrierObj) {
        targetX = runningOfTheBulb_BigBooObj->trans.x;
        targetZ = runningOfTheBulb_BigBooObj->trans.z;
        angle = runningOfTheBulb_ComWayGet(obj, NULL, targetX, targetZ, 40.0f, 250.0f);
    } else {
        if (!(((unkGlobalStruct_00*) runningOfTheBulb_CarrierObj->data)->unk_E4->unk0 & 4)) {
            targetX = runningOfTheBulb_CarrierObj->trans.x;
            targetZ = runningOfTheBulb_CarrierObj->trans.z;
        } else {
            targetX = runningOfTheBulb_BigBooObj->trans.x;
            targetZ = runningOfTheBulb_BigBooObj->trans.z;
        }
        angle = runningOfTheBulb_ComWayGet(obj, runningOfTheBulb_CarrierObj, targetX, targetZ, 40.0f, 250.0f);
    }
    
    
    power = (rand8() & 1) + 15.0f;
    ContStkX[padNo] = (sindf(angle) * power);
    ContStkY[padNo] = (-cosdf(angle) * power);
    ContBtn[padNo] = 0;
    ContBtnTrg[padNo] = 0;
}

typedef struct {
    u16 flags;
    char pad_02[6];
    omObjData *targetObj;
    char pad_0C[8];
    omObjData *playerObj;
} ComBooWork;
typedef struct {
    u16 flags;
    char pad_02[0x2E];
    omObjData *targetBoo;
} ComExtra;
typedef struct {
    char pad_00[0x38];
    f32 fallSpeed;
    f32 angle;
    f32 speed;
    char pad_44[0x12];
    u8 padNo;
    char pad_57;
    s8 playerNo;
    char pad_59[0xF];
    ComBooWork *boo;
    char pad_6C[0x78];
    ComExtra *extra;
} ComWork;
f32 runningOfTheBulb_ComRunWayGet(omObjData *arg0, omObjData *arg1, f32 arg2, f32 arg3, f32 arg4);
f32 runningOfTheBulb_ComAwayAngleGet(u16 arg0, f32* arg1);
u16 runningOfTheBulb_BooDistGet(omObjData* arg0, omObjData** arg1, f32* arg2);

// A computer player with the bulb runs along the way, the others go after the Boos.
void runningOfTheBulb_ComMain(omObjData *obj) {
    omObjData *boos[4];
    f32 dists[4];
    f32 angles[4];
    ComExtra *extra;
    u16 padNo;
    u16 odds;
    f32 radius;
    f32 scale;
    f32 range;
    f32 noiseX;
    u16 attack = 0;
    u16 level;
    ComWork *work = obj->data;
    omObjData *target;
    omObjData *player;
    ComBooWork *boo;
    u16 following;
    u16 count;
    u16 found;
    u16 flags;
    s32 i;
    f32 noiseZ;
    f32 reach;
    f32 targetX;
    f32 targetZ;
    f32 power;
    f32 dist;
    f32 limit;

    extra = work->extra;
    level = GwPlayer[work->playerNo].cpu_difficulty;
    padNo = (s8) work->padNo;
    target = NULL;
    switch (level) {
        case 0:
            // The do { } while (0) does nothing; the compiler gives other registers without it.
            do {
                power = rand8() % 5 + 35;
            } while (0);
            radius = 30.0f;
            reach = 300.0f;
            scale = 0.4f;
            odds = 3;
            range = 200.0f;
            noiseX = noiseZ = 32.0f;
            break;
        case 1:
            power = rand8() % 5 + 45;
            radius = 35.0f;
            reach = 350.0f;
            scale = 0.6f;
            odds = 5;
            range = 220.0f;
            noiseX = noiseZ = 16.0f;
            break;
        case 2:
            power = rand8() % 5 + 50;
            radius = 40.0f;
            reach = 400.0f;
            scale = 0.8f;
            odds = 7;
            range = 240.0f;
            noiseX = noiseZ = 8.0f;
            break;
        case 3:
            power = 60.0f;
            radius = 45.0f;
            reach = 400.0f;
            scale = 1.0f;
            odds = 10;
            range = 260.0f;
            noiseX = noiseZ = 0.0f;
            break;
    }
    following = 0;
    if (obj == runningOfTheBulb_CarrierObj) {
        targetX = 0.0f;
        targetZ = -2350.0f;
        kmc_sqrtf((targetX - obj->trans.x) * (targetX - obj->trans.x) + (targetZ - obj->trans.z) * (targetZ - obj->trans.z));
        atan2df(targetX - obj->trans.x, targetZ - obj->trans.z);
        count = runningOfTheBulb_BooDistGet(obj, boos, dists);
        found = 0;
        for (i = 0; i < count; i++) {
            if (dists[i] < 400.0f && boos[i]->trans.y < 300.0f) {
                angles[found] = atan2df(boos[i]->trans.x - obj->trans.x, boos[i]->trans.z - obj->trans.z);
                found++;
            }
        }
        if (found == 0) {
            dist = runningOfTheBulb_ComRunWayGet(obj, NULL, 180.0f - CRot.y, radius, reach);
        } else {
            dist = runningOfTheBulb_ComAwayAngleGet(found, angles);
        }
    } else {
        count = runningOfTheBulb_BooDistGet(obj, boos, dists);
        if (extra->targetBoo == NULL) {
            if (target == NULL) {
                // The do { } while (0) does nothing; the compiler gives other registers without it.
                do {
                    dist = 100000.0f;
                    for (i = 0; i < count; i++) {
                        if ((u16) runningOfTheBulb_BooDispCheck(boos[i]) == 0) {
                            continue;
                        }
                        if (boos[i]->trans.y >= 300.0f) {
                            continue;
                        }
                        boo = ((ComWork *) boos[i]->data)->boo;
                        if (boo->flags & 0x14) {
                            continue;
                        }
                        if (dists[i] < dist) {
                            dist = dists[i];
                            target = boos[i];
                        }
                    }
                    if (target == NULL) {
                        target = runningOfTheBulb_CarrierObj;
                        following = 1;
                    }
                } while (0);
            }
            if (following == 0) {
                boo = ((ComWork *) target->data)->boo;
                boo->flags |= 4;
                boo->targetObj = obj;
                extra->targetBoo = target;
            }
        }
        if (following == 0) {
            target = extra->targetBoo;
        }
        if ((((ComWork *) runningOfTheBulb_CarrierObj->data)->extra->flags & 4) && runningOfTheBulb_CarrierObj->trans.y < 30.0f) {
            target = runningOfTheBulb_CarrierObj;
            dist = kmc_sqrtf((target->trans.x - obj->trans.x) * (target->trans.x - obj->trans.x) + (target->trans.z - obj->trans.z) * (target->trans.z - obj->trans.z));
            attack = 1;
        } else {
            for (i = 0; i < 4; i++) {
                if (rand8() % 10 < odds) {
                    player = runningOfTheBulb_PlayerObj[i];
                    if (player != runningOfTheBulb_CarrierObj && !(GwPlayer[i].flags & 1)) {
                        flags = ((ComWork *) player->data)->extra->flags;
                        if (!(flags & 0x30)) {
                            if ((flags & 4) && player->trans.y < 30.0f) {
                                target = player;
                            }
                            dist = kmc_sqrtf((target->trans.x - obj->trans.x) * (target->trans.x - obj->trans.x) + (target->trans.z - obj->trans.z) * (target->trans.z - obj->trans.z));
                            attack = 1;
                        }
                    }
                }
            }
        }
        targetX = target->trans.x;
        targetZ = target->trans.z;
        if (attack == 0) {
            dist = 100000.0f;
            for (i = 0; i < count; i++) {
                if (dists[i] < dist) {
                    dist = dists[i];
                    target = boos[i];
                }
            }
            if ((u16) runningOfTheBulb_BooDispCheck(target) == 0) {
                dist = 100000.0f;
            }
            if ((dist != 100000.0f) | (following != 1)) {
                boo = ((ComWork *) target->data)->boo;
                if (boo->playerObj != NULL && boo->playerObj->trans.y < 30.0f) {
                    attack = 1;
                }
            }
            boo = ((ComWork *) target->data)->boo;
            if (boo->playerObj != NULL && boo->playerObj->trans.y >= 30.0f) {
                targetZ -= 200.0f;
                dist = kmc_sqrtf((target->trans.x - obj->trans.x) * (target->trans.x - obj->trans.x) + (target->trans.z - 200.0f - obj->trans.z) * (target->trans.z - 200.0f - obj->trans.z));
            }
        } else if (target->trans.y >= 30.0f) {
            targetZ -= 200.0f;
            dist = kmc_sqrtf((target->trans.x - obj->trans.x) * (target->trans.x - obj->trans.x) + (target->trans.z - 200.0f - obj->trans.z) * (target->trans.z - 200.0f - obj->trans.z));
        }
        if (((following != 1) & (dist < range)) && target->trans.y < 300.0f && rand8() % 10 < odds) {
            targetX = target->trans.x;
            targetZ = target->trans.z;
            power = atan2df(targetX - obj->trans.x, targetZ - obj->trans.z);
            if (work->fallSpeed == 1000.0f && ((target->trans.y > 180.0f) & (dist > 150.0f)) && runningOfTheBulb_AngleDiffGet(power, work->angle) < 17.0f && level >= 2) {
                ContBtnTrg[padNo] |= 0x8000;
            }
            if (dist < work->speed + 180.0f && runningOfTheBulb_AngleDiffGet(power, work->angle) < 17.0f && fabs(target->trans.y - obj->trans.y) < 140.0) {
                ContBtnTrg[padNo] |= 0x4000;
            }
            if (dist < 120.0f && ((fabs(target->trans.y - obj->trans.y) < 120.0) & (level >= 2))) {
                ContBtnTrg[padNo] |= 0x4000;
            }
        }
        limit = kmc_sqrtf((targetX - obj->trans.x) * (targetX - obj->trans.x) + (targetZ - obj->trans.z) * (targetZ - obj->trans.z));
        power = scale * (limit < 160.0f ? 30.0f : limit < 500.0f ? 40.0f : 80.0f);
        if (noiseX != 0.0f) {
            targetX += fmod((f32) rand8(), noiseX) - noiseX / 2.0f;
        }
        if (noiseZ != 0.0f) {
            targetZ += fmod((f32) rand8(), noiseZ) - noiseZ / 2.0f;
        }
        dist = runningOfTheBulb_ComWayGet(obj, NULL, targetX, targetZ, radius, 250.0f);
    }
    limit = runningOfTheBulb_BigBooObj->trans.z - 150.0f;
    if (limit - 240.0f < obj->trans.z) {
        if (attack == 0 || obj->trans.z < limit - 60.0f) {
            ContStkX[padNo] = 0;
            ContStkY[padNo] = 80;
            ContBtnTrg[padNo] &= 0x3FFF;
        }
    } else {
        ContStkX[padNo] = sindf(dist) * power;
        ContStkY[padNo] = -cosdf(dist) * power;
    }
}

typedef struct { char pad_00[2]; u16 state; } DossunStateWork;
typedef struct { char pad_00[0x28]; DossunStateWork *dossun; char pad_2C[0x1C]; f32 radius; char pad_4C[0x98]; u16 *flags; } WayWork;
// Set, but never read.
extern s16 runningOfTheBulb_ComNoWayF;
// Counted, but never read.
extern s16 runningOfTheBulb_ComTurnNum;

// Direction to the target. Turns by 10 degrees while a player or a Thwomp is in the way.
f32 runningOfTheBulb_ComWayGet(omObjData *obj, omObjData *skipObj, f32 targetX, f32 targetZ, f32 angleRange, f32 distRange) {
    f32 distance[10];
    f32 angle[10];
    omObjData *wayObj;
    WayWork *work;
    f32 x;
    f32 z;
    s32 i;
    u16 count;
    u16 tries;
    f32 direction;

    direction = atan2df(targetX - obj->trans.x, targetZ - obj->trans.z) - CRot.y;
    count = 0;
    if (direction < -180.0f) {
        direction += 360.0f;
    }
    for (i = 0; i < 4; i++) {
        wayObj = runningOfTheBulb_PlayerObj[i];
        if ((wayObj == obj) | (wayObj == skipObj)) {
            continue;
        }
        work = wayObj->data;
        if (!(*work->flags & 0x34)) {
            x = wayObj->trans.x;
            z = wayObj->trans.z;
            distance[count] = kmc_sqrtf((x - obj->trans.x) * (x - obj->trans.x) + (z - obj->trans.z) * (z - obj->trans.z));
            angle[count] = atan2df(x - obj->trans.x, z - obj->trans.z);
            angle[count] -= CRot.y;
            if (angle[count] < -180.0f) {
                angle[count] += 360.0f;
            }
            count++;
        }
    }
    for (i = 0; i < 6; i++) {
        wayObj = runningOfTheBulb_DossunObj[i];
        if (wayObj->func_ptr != NULL && (((WayWork *) wayObj->data)->dossun->state == 1 || wayObj->trans.y < 180.0f)) {
            x = wayObj->trans.x;
            z = wayObj->trans.z;
            distance[count] = kmc_sqrtf((x - obj->trans.x) * (x - obj->trans.x) + (z - obj->trans.z) * (z - obj->trans.z));
            angle[count] = atan2df(x - obj->trans.x, z - obj->trans.z);
            angle[count] -= CRot.y;
            if (angle[count] < -180.0f) {
                angle[count] += 360.0f;
            }
            count++;
        }
    }
    tries = 0;
    work = obj->data;
    while (1) {
        for (i = 0; i < count; i++) {
            if (runningOfTheBulb_AngleDiffGet(angle[i], direction) <= angleRange && distance[i] <= distRange) {
                break;
            }
        }
        if (i == count) {
            x = sindf(direction) * distRange + obj->trans.x;
            z = cosdf(direction) * distRange + obj->trans.z;
            if (work->radius + -400.0f <= x && x <= 400.0f - work->radius && work->radius + -2500.0f <= z && z <= 2500.0f - work->radius) {
                break;
            }
            if (z < runningOfTheBulb_BigBooObj->trans.z - 200.0f) {
                break;
            }
        }
        runningOfTheBulb_ComTurnNum++;
        if (++tries == 36) {
            runningOfTheBulb_ComNoWayF = 1;
            break;
        }
        direction += 10.0f;
        if (direction > 180.0f) {
            direction -= 360.0f;
        }
    }
    if (direction < 0.0f) {
        direction += 360.0f;
    }
    if (direction >= 360.0f) {
        direction -= 360.0f;
    }
    return direction;
}

// The same from a given direction, and Boos are also in the way.
f32 runningOfTheBulb_ComRunWayGet(omObjData *obj, omObjData *skipObj, f32 direction, f32 angleRange, f32 distRange) {
    f32 distance[14];
    f32 angle[14];
    omObjData *wayObj;
    WayWork *work;
    f32 x;
    f32 z;
    s32 i;
    u16 count = 0;
    u16 tries;

    for (i = 0; i < 4; i++) {
        wayObj = runningOfTheBulb_PlayerObj[i];
        if ((wayObj == obj) | (wayObj == skipObj)) {
            continue;
        }
        work = wayObj->data;
        if (!(*work->flags & 0x34)) {
            x = wayObj->trans.x;
            z = wayObj->trans.z;
            distance[count] = kmc_sqrtf((x - obj->trans.x) * (x - obj->trans.x) + (z - obj->trans.z) * (z - obj->trans.z));
            angle[count] = atan2df(x - obj->trans.x, z - obj->trans.z);
            angle[count] -= CRot.y;
            if (angle[count] < -180.0f) {
                angle[count] += 360.0f;
            }
            count++;
        }
    }
    for (i = 0; i < 4; i++) {
        wayObj = runningOfTheBulb_BooObj[i];
        if (wayObj->trans.x + 70.0f < -400.0f || wayObj->trans.x - 70.0f > 400.0f) {
            continue;
        }
        if (wayObj->trans.z + 70.0f < -2500.0f || wayObj->trans.z - 70.0f > runningOfTheBulb_BigBooObj->trans.z + 200.0f || wayObj->trans.y > 200.0f) {
            continue;
        }
        x = wayObj->trans.x;
        z = wayObj->trans.z;
        distance[count] = kmc_sqrtf((x - obj->trans.x) * (x - obj->trans.x) + (z - obj->trans.z) * (z - obj->trans.z));
        angle[count] = atan2df(x - obj->trans.x, z - obj->trans.z);
        angle[count] -= CRot.y;
        if (angle[count] < -180.0f) {
            angle[count] += 360.0f;
        }
        count++;
    }
    for (i = 0; i < 6; i++) {
        wayObj = runningOfTheBulb_DossunObj[i];
        if (wayObj->func_ptr != NULL && (((WayWork *) wayObj->data)->dossun->state == 1 || wayObj->trans.y < 180.0f)) {
            x = wayObj->trans.x;
            z = wayObj->trans.z;
            distance[count] = kmc_sqrtf((x - obj->trans.x) * (x - obj->trans.x) + (z - obj->trans.z) * (z - obj->trans.z));
            angle[count] = atan2df(x - obj->trans.x, z - obj->trans.z);
            angle[count] -= CRot.y;
            if (angle[count] < -180.0f) {
                angle[count] += 360.0f;
            }
            count++;
        }
    }
    tries = 0;
    work = obj->data;
    while (1) {
        for (i = 0; i < count; i++) {
            if (runningOfTheBulb_AngleDiffGet(angle[i], direction) <= angleRange && distance[i] <= distRange) {
                break;
            }
        }
        if (i == count) {
            x = sindf(direction) * distRange + obj->trans.x;
            z = cosdf(direction) * distRange + obj->trans.z;
            if (work->radius + -400.0f <= x && x <= 400.0f - work->radius && work->radius + -2500.0f <= z && z <= 2500.0f - work->radius) {
                break;
            }
            if (z < runningOfTheBulb_BigBooObj->trans.z - 200.0f) {
                break;
            }
        }
        runningOfTheBulb_ComTurnNum++;
        if (++tries == 36) {
            runningOfTheBulb_ComNoWayF = 1;
            break;
        }
        direction += 10.0f;
        if (direction > 180.0f) {
            direction -= 360.0f;
        }
    }
    if (direction < 0.0f) {
        direction += 360.0f;
    }
    if (direction >= 360.0f) {
        direction -= 360.0f;
    }
    return direction;
}

// Direction away from the Boos.
f32 runningOfTheBulb_ComAwayAngleGet(u16 num, f32* angles) {
    f32 angle;
    f32 minDiff;
    s32 i;

    if (num == 1) {
        angle = *angles + 180.0f;
        if (angle >= 360.0f) {
            return angle - 360.0f;
        }
        return angle;
    }
    
    minDiff = 10000.0f;

    for (i = 0; i < num; i++) {
        if (i == num - 1) {
            angle = runningOfTheBulb_AngleDiffGet(angles[i], angles[0]);
        } else {
            angle = runningOfTheBulb_AngleDiffGet(angles[i + 0], angles[i + 1]);
        }
        
        if (angle < minDiff) {
            minDiff = angle;
        }      
    }

    return minDiff / 2.0f;
}

// Distances of a player to the four Boos.
u16 runningOfTheBulb_BooDistGet(omObjData* obj, omObjData** boos, f32* dists) {
    omObjData* booObj;
    f32 dz2;
    f32 dx2;
    u16 i;
    s32 j;

    for (i = 0, j = 0; j < 4; i++, j++) {
        booObj = runningOfTheBulb_BooObj[j];
        boos[i] = booObj;
        dx2 = (boos[i]->trans.x - obj->trans.x) * (boos[i]->trans.x - obj->trans.x);
        dz2 = (boos[i]->trans.z - obj->trans.z) * (boos[i]->trans.z - obj->trans.z);
        dists[i] = kmc_sqrtf(dx2 + dz2);
    }
    return i;
}

// Difference of two directions, 0 to 180.
f32 runningOfTheBulb_AngleDiffGet(f32 a, f32 b) {
    f32 diff;
    f32 rawDiff;
 
    while (a < 0.0f) {
        a += 360.0f;
    }
    
    while (a >= 360.0f) {
        a -= 360.0f;
    }

    while (b < 0.0f) {
        b += 360.0f;
    }

    while (b >= 360.0f) {
        b -= 360.0f;
    }

    rawDiff = a - b;
    diff = fabsf(rawDiff);
    
    if (diff > 180.0f) {
        diff = 360.0f - diff;
    }
    
    return diff;
}

// Nearest player whom no Boo holds.
omObjData* runningOfTheBulb_BooTargetGet(omObjData* obj, f32* minDist) {
    omObjData* playerObj;
    omObjData* target;
    f32 dy2;
    f32 dist;
    f32 dz;
    f32 z;
    f32 y;
    f32 x;
    f32 dist2;
    s32 i;

    target = NULL;
    *minDist = 100000.0f;
    x = obj->trans.x;
    y = obj->trans.y + 100.0f;
    z = obj->trans.z;
    for (i = 0; i < 4; i++) {
        playerObj = runningOfTheBulb_PlayerObj[i];
        if (((unkGlobalStruct_00*) playerObj->data)->unk_E4->unk0 & 0x36) {
            continue;
        } else {
            dist2 = (playerObj->trans.x - x) * (playerObj->trans.x - x);
            dy2 = (playerObj->trans.y - y) * (playerObj->trans.y - y);
            dist2 = dist2 + dy2;
            dz = playerObj->trans.z - z;
            dist = kmc_sqrtf((dist2) + (dz * dz));
            
            if (dist < *minDist) {
                *minDist = dist;
                target = playerObj;
            }            
        }
        
    }
    return target;
}

// The bulb has reached the end: each player who is left gets 10 coins.
s32 runningOfTheBulb_GoalCheck(omObjData* obj) {
    unkGlobalStruct_00* work;
    unkGlobalStruct_00* boo;
    unk_Struct01* extra;
    omObjData* playerObj2;
    omObjData* playerObj;
    s32 i;

    if (obj == runningOfTheBulb_CarrierObj) {
        if (!(obj->trans.z > -1850.0f)) {
            runningOfTheBulb_GameState = 2;
            runningOfTheBulb_ResultState = 0;
            runningOfTheBulb_ClearF = 1;
            for (i = 0; i < 4; i++) {
                playerObj = runningOfTheBulb_PlayerObj[i];
                work = playerObj->data;
                extra = work->unk_E4;
                if (!(extra->unk0 & 0x30)) {
                    playerObj->func_ptr = &runningOfTheBulb_PlayerGoalMain;
                    work->unk_40 = 0.0f;
                    playerObj2 = runningOfTheBulb_PlayerObj[i];
                    work->unk_3C = atan2df(0.0f - playerObj2->trans.x, -2235.0f - playerObj2->trans.z);
                    MgStickSmoothReset(runningOfTheBulb_PlayerObj[i]);
                    GwPlayer[i].coins_mg += 10;
                }
                if (extra->unk0 & 0x40) {
                    MgPlayerMotionSwap(runningOfTheBulb_PlayerObj[i], 1, 0x23);
                }                
            }
            
            for (i = 0; i < 4; i++) {
                Hu3DModelAttrChange(runningOfTheBulb_PlayerObj[i]->model[9], 4, 4);
            }

            for (i = 0; i < 4; i++) {
                boo = ((unkGlobalStruct_00*) runningOfTheBulb_BooObj[i]->data)->unk_68;
                if (boo->unk_00 & 8) {
                    boo->unk_00 &= ~0x8;
                    if (boo->unk_02 < 5) {
                        omSetTra(runningOfTheBulb_BooObj[i], 0.0f, 0.0f, 5000.0f);
                    } else {
                        boo->unk_04 = 0x10;
                        Hu3DModelTPLvlSet(runningOfTheBulb_BooObj[i]->model[0], boo->unk_04);
                        Hu3DModelTPLvlSet(runningOfTheBulb_BooObj[i]->model[2], boo->unk_04);
                    }
                }
                if (!(boo->unk_00 & 0x10)) {
                    runningOfTheBulb_BooObj[i]->func_ptr = &runningOfTheBulb_BooGoalMain;
                }                
            }

            runningOfTheBulb_StageObjs[1]->func_ptr = &runningOfTheBulb_StageGoalMain;
            return 1;
        }
    }
    return 0;
}
