// Musical Mushroom: the players run in a circle around a big mushroom while the music plays. When it stops, they
// jump on the mushrooms to get to the treasure in the middle. This file has the start, the camera, the players, the
// computer players and the treasure.

#include "MusicalMushroom.h"

// The game goes on after this time even if a player is still moving.
s32 musicalMushroom_EndWaitMax = 150;
// Never read.
s32 musicalMushroom_UnusedTbl[] = { 0, 0, 0 };
// 0 = opening, 1 = start to run, 2 = run in a circle, 3 = the music has stopped, 4 = all players have stopped.
u32 musicalMushroom_StartState = 0;
// Not 0 = the see-through models on the ground appear.
s32 musicalMushroom_FadeModelF = 0;
u32 musicalMushroom_OpeningState = 0;
u32 musicalMushroom_OpeningTime = 121;
u32 musicalMushroom_ResultTimer = 0;
s32 musicalMushroom_ResultMesF = 0;
u32 musicalMushroom_TimeLeft = 929;
s32 musicalMushroom_DispAttrF = 0;
s32 musicalMushroom_ExitState = 0;
u32 musicalMushroom_ExitTimer = 0;
s32 musicalMushroom_StopWaitMax = 150;
// 128 = not loaded yet. This is also true for the next three models.
s32 musicalMushroom_MushroomModel = 128;
s32 musicalMushroom_FadeModel = 128;
s32 musicalMushroom_TreeModel = 128;
s32 musicalMushroom_TreeModel2 = 128;
f32 musicalMushroom_StartAngleTbl[] = { 0.0f, 90.0f, 180.0f, 270.0f };

void omVibrate(s16 player, s16 duration, s16 off, s16 on);

extern omObjData *MgFloorObjs[];
extern omObjData *musicalMushroom_TreeObj[];
void MgModelObjPosSet(omObjData *, s32, f32, f32);
void MgModelObjFloorSet(omObjData *, f32);
void musicalMushroom_WorkInit(void);
void musicalMushroom_StartPlaceInit(void);

extern s16 MgObjNum;
void musicalMushroom_StageCreate(omObjData* arg0);
void musicalMushroom_BigMushroomInit(s32 arg0);
void musicalMushroom_Mushroom1Init(omObjData *obj);
void musicalMushroom_Mushroom2Init(omObjData *arg0);
void musicalMushroom_Mushroom3Init(omObjData *arg0);
void musicalMushroom_Mushroom4Init(omObjData *arg0);
void musicalMushroom_Mushroom5Init(omObjData *arg0);
void musicalMushroom_Mushroom6Init(omObjData *arg0);
void musicalMushroom_Player1Init(s32 arg0);
void musicalMushroom_Player2Init(s32 arg0);
void musicalMushroom_Player3Init(s32 arg0);
void musicalMushroom_Player4Init(s32 arg0);
extern omObjData *musicalMushroom_TreasureObj;
void musicalMushroom_TreasureInit(omObjData *arg0);
void musicalMushroom_Tree1Init(s32 arg0);
void musicalMushroom_Tree2Init(s32 arg0);
void musicalMushroom_Tree3Init(s32 arg0);
void musicalMushroom_Tree4Init(s32 arg0);
void musicalMushroom_Tree5Init(s32 arg0);
void musicalMushroom_Tree6Init(s32 arg0);
void musicalMushroom_Tree7Init(s32 arg0);
void musicalMushroom_Tree8Init(s32 arg0);
void musicalMushroom_Tree9Init(s32 arg0);
void musicalMushroom_FadeModel1Init(s32 arg0);
void musicalMushroom_FadeModel2Init(s32 arg0);
void musicalMushroom_FadeModel3Init(s32 arg0);
void musicalMushroom_FadeModel4Init(s32 arg0);
void musicalMushroom_FadeModel5Init(s32 arg0);
void musicalMushroom_CameraStartInit(omObjData *arg0);
void musicalMushroom_ExitWatch(void);
// Creates the stage, the players and the treasure.
void musicalMushroom_OvlEntry(void) {
    u8 cam;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();
    MgPlayStatInitSet();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    omCameraInit(1);
    cam = omCameraViewAdd();
    ScissorSet(cam, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cam, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 8000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    musicalMushroom_WorkInit();
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = (s32) omAddObj(10, 1, 0, -1, musicalMushroom_StageCreate);
    MgFloorObjs[MgFloorObjNum++] = (s32) omAddObj(10, 1, 0, -1, musicalMushroom_BigMushroomInit);
    MgFloorObjs[MgFloorObjNum++] = (s32) omAddObj(10, 1, 0, -1, musicalMushroom_Mushroom1Init);
    MgFloorObjs[MgFloorObjNum++] = (s32) omAddObj(10, 1, 0, -1, musicalMushroom_Mushroom2Init);
    MgFloorObjs[MgFloorObjNum++] = (s32) omAddObj(10, 1, 0, -1, musicalMushroom_Mushroom3Init);
    MgFloorObjs[MgFloorObjNum++] = (s32) omAddObj(10, 1, 0, -1, musicalMushroom_Mushroom4Init);
    MgFloorObjs[MgFloorObjNum++] = (s32) omAddObj(10, 1, 0, -1, musicalMushroom_Mushroom5Init);
    MgFloorObjs[MgFloorObjNum++] = (s32) omAddObj(10, 1, 0, -1, musicalMushroom_Mushroom6Init);
    musicalMushroom_StartPlaceInit();
    MgPhysicsInit();
    MgPlayerObjs[MgPlayerNum++] = omAddObj(20, 9, 50, -1, musicalMushroom_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(20, 9, 50, -1, musicalMushroom_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(20, 9, 50, -1, musicalMushroom_Player3Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(20, 9, 50, -1, musicalMushroom_Player4Init);
    MgModelObjDataInit();
    musicalMushroom_TreasureObj = MgModelObjCreate(0x23, 0x699, 0xA89, 0x1A89, 1);
    MgModelObjPosSet(musicalMushroom_TreasureObj, 0, 497.0f, 475.0f);
    MgModelObjFloorSet(musicalMushroom_TreasureObj, musicalMushroom_TreasureObj->trans.y - 240.0f);
    omAddObj(30, 0, 0, -1, musicalMushroom_TreasureInit);
    musicalMushroom_TreeObj[0] = omAddObj(40, 2, 0, -1, musicalMushroom_Tree1Init);
    musicalMushroom_TreeObj[1] = omAddObj(41, 2, 0, -1, musicalMushroom_Tree2Init);
    musicalMushroom_TreeObj[2] = omAddObj(42, 2, 0, -1, musicalMushroom_Tree3Init);
    musicalMushroom_TreeObj[3] = omAddObj(43, 2, 0, -1, musicalMushroom_Tree4Init);
    musicalMushroom_TreeObj[4] = omAddObj(44, 2, 0, -1, musicalMushroom_Tree5Init);
    musicalMushroom_TreeObj[5] = omAddObj(45, 2, 0, -1, musicalMushroom_Tree6Init);
    musicalMushroom_TreeObj[6] = omAddObj(46, 2, 0, -1, musicalMushroom_Tree7Init);
    musicalMushroom_TreeObj[7] = omAddObj(47, 2, 0, -1, musicalMushroom_Tree8Init);
    musicalMushroom_TreeObj[8] = omAddObj(48, 2, 0, -1, musicalMushroom_Tree9Init);
    omAddObj(1, 1, 0, -1, musicalMushroom_FadeModel1Init);
    omAddObj(1, 1, 0, -1, musicalMushroom_FadeModel2Init);
    omAddObj(1, 1, 0, -1, musicalMushroom_FadeModel3Init);
    omAddObj(1, 1, 0, -1, musicalMushroom_FadeModel4Init);
    omAddObj(1, 1, 0, -1, musicalMushroom_FadeModel5Init);
    omAddObj(50, 0, 0, -1, musicalMushroom_CameraStartInit);
    GMesPreload("\x82\x65\x82\x68\x82\x6D\x82\x68\x82\x72\x82\x67", 1); // "ＦＩＮＩＳＨ"
    omAddObj(100, 0, 0, -1, musicalMushroom_ExitWatch);
    Hu3DBGColorSet(0, 0, 0);
    SetFadeInTypeAndTime(0, 16);
}

// Leaves the overlay at the end, or when the system asks for it.
void musicalMushroom_ExitWatch(void) {
    s32 isDone = omSysExitReq == 1;

    if (isDone) {
        HuAudSeqFadeOut(40);
        Hu3DBGColorSet(0, 0, 0);
        omOvlReturnEx(1);
    }
}

// Player who starts at angle 0. The music stops when this player has reached StopAngle.
extern s32 musicalMushroom_FirstPlayer;
// Random place in the circle for each player. The next three names are its other entries.
extern u16 musicalMushroom_StartPlace[];

// Gives each player one of the four places in the circle.
void musicalMushroom_StartPlaceInit(void) {
    s32 random;
    s32 place;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        random = (rand8() & 0xFF) % (4 - i);
        for (place = 0; place < 4; place++) {
            for (j = i; j != 0; j--) {
                if (musicalMushroom_StartPlace[j - 1] == place) {
                    break;
                }
            }
            if (j == 0) {
                if (random == 0) {
                    break;
                }
                random--;
            }
        }
        if (place >= 4) {
            place = i;
        }
        if (place == 0) {
            musicalMushroom_FirstPlayer = i;
        }
        musicalMushroom_StartPlace[i] = place;
    }
}

typedef struct { s16 flags; s16 state; char pad_04[2]; s16 directF; char pad_08[6]; s16 mushroomNo; char pad_10[4]; s16 stickX; s16 stickY; s16 trigger; s16 button; char pad_1C[8]; f32 unk_24; f32 unk_28; s16 timeout; char pad_2E[2]; } ComDataStart;
// Work of a player. flags 1 = computer player. directF = goes to the big mushroom without a small one. The pad fields
// keep the real input while a computer player overwrites it.
typedef struct {
    u16 flags;
    u16 state;
    u16 level;
    u16 directF;
    u16 jumpTimer;
    u16 reactTime;
    u16 waitTimer;
    u16 mushroomNo;
    char pad_10[4];
    s16 stickX;
    s16 stickY;
    u16 trigger;
    u16 button;
    s16 padStickX;
    s16 padStickY;
    u16 padTrigger;
    u16 padButton;
    f32 unk_24;
    f32 unk_28;
    u16 timeout;
    char pad_2E[2];
} ComData;
extern ComData musicalMushroom_ComWork[];
// 1 = the result can be shown.
extern s32 musicalMushroom_ResultF;
// Player who touched the treasure, -1 = nobody yet.
extern s32 musicalMushroom_TreasurePlayer;
// 4 = not known yet, 5 = nobody.
extern s32 musicalMushroom_WinPlayer;

// Clears the values of the computer players and the game.
void musicalMushroom_WorkInit(void) {
    ComDataStart *com = musicalMushroom_ComWork;
    s32 i;

    for (i = 0; i < 4; i++, com++) {
        com->flags = 0;
        com->state = 0;
        com->directF = 0;
        com->stickX = 0;
        com->stickY = 0;
        com->trigger = 0;
        com->button = 0;
        com->mushroomNo = 0;
        com->unk_24 = 10000.0f;
        com->unk_28 = 10000.0f;
        com->timeout = 0;
    }
    musicalMushroom_TreasurePlayer = -1;
    musicalMushroom_ResultF = 0;
    musicalMushroom_WinPlayer = 4;
    CZoom = 1160.0f;
    CRot.x = 310.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 0.0f;
    Center.z = 145.0f;
}

// Camera of the opening: starts close to the treasure, turns once and moves back.
void musicalMushroom_CameraStartMain(omObjData *obj) {
    omObjData *treasure = musicalMushroom_TreasureObj;

    switch (obj->work[0]) {
        case 0:
            if (obj->work[1]++ >= 16) {
                obj->work[0] = 1;
                obj->work[1] = 0;
                obj->work[2] = 0;
            }
            CZoom = 1160.0f;
            CRot.x = 310.0f;
            CRot.y = 360.0f;
            CRot.z = 0.0f;
            Center.x = treasure->trans.x;
            Center.y = treasure->trans.y;
            Center.z = treasure->trans.z;
            break;
        case 1:
            if (obj->work[1]++ < 90) {
                CZoom = (1.0f - cosdf(obj->work[1])) * 1340.0f + 1160.0f;
                CRot.x = 310.0f - sindf(obj->work[2]) * 30.0f;
                CRot.y -= 4.0f;
                Center.y -= treasure->trans.y / 90.0f;
                Center.z += (550.0f - treasure->trans.z) / 90.0f;
                obj->work[2] += 2;
                break;
            }
            obj->work[0] = 2;
        case 2:
            CZoom = 2500.0f;
            CRot.x = 310.0f;
            CRot.y = 0.0f;
            CRot.z = 0.0f;
            Center.x = 0.0f;
            Center.y = 0.0f;
            Center.z = 550.0f;
            obj->func_ptr = NULL;
            break;
    }
}

void musicalMushroom_CameraStartInit(omObjData *obj) {
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = 0;
    obj->func_ptr = musicalMushroom_CameraStartMain;
}

// Does nothing.
void musicalMushroom_Dummy(void) {
}

typedef struct { omObjData *unk_00; omObjData *unk_04; } S_800FB658;
extern f32 musicalMushroom_WinCameraAngleStep;
extern f32 musicalMushroom_WinCameraStepX;
extern u16 musicalMushroom_WinCameraTime;
extern f32 musicalMushroom_WinCameraStepZ;
extern f32 musicalMushroom_WinCameraZoomStep;
extern f32 musicalMushroom_WinCameraStepY;
extern f32 musicalMushroom_WinCameraAngle;

typedef struct {
    s32 work;
    char pad_04[4];
} PlayerWorkPtr;
typedef struct { omObjData *obj; s32 work; } PlayerEntry;
extern PlayerEntry musicalMushroom_PlayerTbl[];
// Second field of PlayerTbl.
extern PlayerWorkPtr musicalMushroom_PlayerWorkTbl[];
// Moves the camera to the winner.
void musicalMushroom_WinCameraMain(omObjData *obj) {
    omObjData *player = musicalMushroom_PlayerTbl[obj->work[0]].obj;
    f32 *work = (f32 *) musicalMushroom_PlayerWorkTbl[obj->work[0]].work;

    work[15] = 0.0f;
    HuMtxRotXYZF(HmfModelData[player->model[0]].mtx[0], work[15], work[15], work[15]);
    if (musicalMushroom_WinCameraTime != 0) {
        Center.x += musicalMushroom_WinCameraStepX;
        Center.y += musicalMushroom_WinCameraStepY;
        Center.z += musicalMushroom_WinCameraStepZ;
        CRot.x = sindf(musicalMushroom_WinCameraAngle) * 15.0f + 310.0f;
        musicalMushroom_WinCameraAngle += musicalMushroom_WinCameraAngleStep;
        CZoom += musicalMushroom_WinCameraZoomStep;
        musicalMushroom_WinCameraTime--;
    } else {
        obj->func_ptr = NULL;
    }
}

typedef struct {
    /* 0x00 */ char pad_00[24];
    /* 0x18 */ f32 posX;
    /* 0x1C */ f32 posY;
    /* 0x20 */ f32 posZ;
    /* 0x24 */ char pad_24[28];
    /* 0x40 */ s16 *model;
} WinPlayerObj;
typedef struct {
    /* 0x00 */ char pad_00[60];
    /* 0x3C */ f32 angle;
    /* 0x40 */ s32 speed;
} WinPlayerWork;
// Lowest byte of WinPlayer.
extern u8 musicalMushroom_WinPlayerLow;

// Turns the winner to the front and moves the camera there in 27 frames.
void musicalMushroom_WinCameraInit(omObjData *obj) {
    WinPlayerWork *work;
    WinPlayerObj *player;

    player = musicalMushroom_PlayerTbl[musicalMushroom_WinPlayer].obj;
    work = musicalMushroom_PlayerWorkTbl[musicalMushroom_WinPlayer].work;
    work->angle = 0.0f;
    HuMtxRotXYZF(HmfModelData[*player->model].mtx[0], work->angle, work->angle, work->angle);
    work->speed = 0;
    obj->work[0] = musicalMushroom_WinPlayerLow;
    obj->func_ptr = musicalMushroom_WinCameraMain;
    musicalMushroom_WinCameraTime = 0x1B;
    musicalMushroom_WinCameraStepX = (player->posX - Center.x) / 27.0f;
    musicalMushroom_WinCameraStepY = (player->posY - Center.y) / 27.0f;
    musicalMushroom_WinCameraStepZ = (player->posZ - Center.z) / 27.0f;
    musicalMushroom_WinCameraAngle = 0;
    musicalMushroom_WinCameraAngleStep = 3.3333333f;
    musicalMushroom_WinCameraZoomStep = (1000.0f - CZoom) / 27.0f;
}

// Puts the shadow under the object.
void musicalMushroom_ShadowSet(omObjData *obj, f32 scale, f32 height, s32 modelNo) {
    Hu3DModelPosSet(obj->model[modelNo], obj->trans.x, height + obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[modelNo], scale, scale, scale);
}

// The player runs in a circle around the big mushroom.
void musicalMushroom_PlayerCircleMove(omObjData* obj, f32* angle) {
    obj->trans.x = sindf(*angle) * 600.0f;
    obj->trans.z = cosdf(*angle) * 600.0f;
    obj->trans.x += 0.0f;
    obj->trans.z += 475.0f;
    obj->rot.y = *angle + 90.0f;
    MgPlayerMotionSet(obj, 2);
    *angle += 0.975f;
}

// The player before the game starts. See StartState.
void musicalMushroom_PlayerStartMain(omObjData* obj) {
    unkGlobalStruct_00* work = obj->data;
    f32* angle = &musicalMushroom_CircleAngle[obj->work[0]];

    switch (musicalMushroom_StartState) {
    case 1:
        MgPlayerSePlay2(work, 0);
        musicalMushroom_StartState = 2;
        break;
    case 2:
        musicalMushroom_PlayerCircleMove(obj, angle);
        break;
    case 3:
        HuAudFXStop(work->unk_B3);
        
        if (obj->work[0] == (MgPlayerNum - 1)) {
            musicalMushroom_StartState = 4;
        }
        obj->rot.y += 90.0f;
        work->unk_3C = obj->rot.y;
        /* fall through */
    case 0:
        MgPlayerMotionSet(obj, 0);
        break;
    case 4:
        obj->rot.y = 0.0f;
        MgPlayStatGameSet();
        break;
    }
    MgPlayerMotionUpdate(obj);
    musicalMushroom_ShadowSet(obj, 1.0f, 0, 1);
}

// Sets how a computer player goes to the treasure and how late it starts.
void musicalMushroom_ComInit(omObjData *obj) {
    s32 player = obj->work[0];
    ComData *com = &musicalMushroom_ComWork[player];
    s32 rates[2];
    s32 smallChance;
    s32 random;

    if (GwPlayer[player].flags & 1) {
        com->flags |= 1;
        com->level = GwPlayer[player].cpu_difficulty;
        switch (com->level) {
            case 0:
            default:
                rates[0] = 70;
                rates[1] = 30;
                smallChance = 100;
                break;
            case 1:
                rates[0] = 20;
                rates[1] = 50;
                smallChance = 70;
                break;
            case 2:
                rates[0] = 10;
                rates[1] = 30;
                smallChance = 30;
                break;
            case 3:
                rates[0] = 0;
                rates[1] = 20;
                smallChance = 0;
                break;
        }
        random = (u8) ((rand8() & 0xFF) % 100);
        // Percent for the way over a small mushroom.
        if (random < smallChance) {
            com->directF = 0;
        } else {
            com->directF = 1;
        }
        random = (u8) ((rand8() & 0xFF) % 100);
        // Percent for a start that is 30 or 15 frames late.
        if (random < rates[0]) {
            com->reactTime = 30;
        } else if (random < rates[0] + rates[1]) {
            com->reactTime = 15;
        } else {
            com->reactTime = 0;
        }
    }
}

typedef struct { char pad_00[0xE]; s16 mushroomNo; f32 mushroomDist; } ComMushroom;
// Positions of the six small mushrooms.
extern Vec musicalMushroom_MushroomPos[];

// Nearest small mushroom that is more than 250 away. mushroomNo 100 = none.
void musicalMushroom_ComMushroomFind(omObjData *obj, ComMushroom *com) {
    Vec pos;
    Vec *posPtr;
    Vec *target;
    f32 dist;
    s32 i;

    com->mushroomNo = 100;
    com->mushroomDist = 10000.0f;
    posPtr = &pos;
    for (i = 0; i < MgFloorObjNum - 2; i++) {
        target = &musicalMushroom_MushroomPos[i];
        HuVecCopyXYZ(posPtr, target->x, target->y, target->z);
        posPtr->x -= obj->trans.x;
        posPtr->y -= obj->trans.y;
        posPtr->z -= obj->trans.z;
        dist = HuVecGetLength3F(posPtr);
        if ((dist < com->mushroomDist) & (dist > 250.0f)) {
            com->mushroomNo = i;
            com->mushroomDist = dist;
        }
    }
}

typedef struct { char pad_00[0x48]; f32 radius; } PlayerRadius;

// Mushroom next to the player: 1 = the big one, 2 to 7 = a small one, 0 = none.
s32 musicalMushroom_MushroomNearGet(omObjData *obj, PlayerRadius *work) {
    Vec pos;
    Vec *posPtr = &pos;
    Vec *target;
    s32 i;

    for (i = 0; i < MgFloorObjNum - 2; i++) {
        target = &musicalMushroom_MushroomPos[i];
        HuVecCopyXYZ(posPtr, target->x, target->y, target->z);
        posPtr->x -= obj->trans.x;
        posPtr->y -= obj->trans.y;
        posPtr->z -= obj->trans.z;
        if (HuVecGetLength3F(posPtr) < work->radius + 95.0f) {
            return i + 2;
        }
    }
    HuVecCopyXYZ(posPtr, 0.0f, 0.0f, 475.0f);
    posPtr->x -= obj->trans.x;
    posPtr->y -= 0.0f;
    posPtr->z -= obj->trans.z;
    if (HuVecGetLength3F(posPtr) < work->radius + 300.0f) {
        return 1;
    }
    return 0;
}

#define ABS_F(x) (((x) < 0.0f) ? -(x) : (x))
f32 HuAngleWrap(f32 angle);

// Angle to add to the direction to the goal, so that the player goes around something in the way.
f32 musicalMushroom_SideAngleGet(omObjData *obj, f32 goalX, f32 goalZ, f32 blockX, f32 blockZ, f32 turn) {
    Vec pos;
    Vec *posPtr = &pos;
    f32 result = 0.0f;
    f32 goalAngle;
    f32 blockAngle;

    HuVecCopyXYZ(posPtr, goalX, result, goalZ);
    posPtr->x -= obj->trans.x;
    posPtr->y -= result;
    posPtr->z -= obj->trans.z;
    goalAngle = HuAngleWrap(atan2df(posPtr->x, posPtr->z));
    HuVecCopyXYZ(posPtr, blockX, result, blockZ);
    posPtr->x -= obj->trans.x;
    posPtr->y -= result;
    posPtr->z -= obj->trans.z;
    blockAngle = HuAngleWrap(atan2df(posPtr->x, posPtr->z));
    if (ABS_F(goalAngle - blockAngle) > 180.0f) {
        turn = -turn;
    }
    if (goalAngle - blockAngle < 0.0f) {
        turn = -turn;
    }
    result += turn;
    return result;
}

typedef struct {
    char pad_00[0x40];
    f32 speed;
    char pad_44[0xF];
    s8 floorNo;
    s8 hitPlayer;
} ComSmallWork;
typedef struct {
    u16 flags;
    u16 state;
    char pad_04[4];
    u16 jumpTimer;
    u16 reactTime;
    u16 waitTimer;
    u16 mushroomNo;
    char pad_10[4];
    s16 stickX;
    s16 stickY;
    u16 trigger;
    u16 button;
    char pad_1C[0x10];
    u16 timeout;
    char pad_2E[2];
} ComSmallData;

extern u16 ContBtn[4];
extern s8 ContStkY[4];
// Computer player that jumps on a small mushroom first and from there to the big one.
void musicalMushroom_ComSmallMain(omObjData *obj) {
    Vec pos;
    f32 speed = 1.0f;
    ComSmallWork *work = obj->data;
    u16 player = obj->work[0];
    ComSmallData *com = &((ComSmallData *) musicalMushroom_ComWork)[player];
    Vec *posPtr;
    Vec *target;
    f32 dist;
    f32 angle;

    if ((com->flags & 1) && mgPlayStat != 3) {
        ContBtn[GwPlayer[player].port] = 0;
        ContBtnTrg[GwPlayer[player].port] = 0;
        ContStkX[GwPlayer[player].port] = 0;
        ContStkY[GwPlayer[player].port] = 0;
        switch (com->state) {
            case 0:
                musicalMushroom_ComMushroomFind(obj, (ComMushroom *) com);
                if (com->mushroomNo == 100) {
                    com->trigger = 0;
                    com->stickX = 0;
                    com->stickY = 0;
                }
                com->waitTimer = com->reactTime;
                com->timeout = 0;
                com->state = 1;
            case 1:
                if (com->waitTimer != 0) {
                    com->waitTimer--;
                    return;
                }
                posPtr = &pos;
                target = &musicalMushroom_MushroomPos[com->mushroomNo];
                HuVecCopyXYZ(posPtr, target->x, 0.0f, target->z);
                pos.x -= obj->trans.x;
                pos.y -= 0.0f;
                pos.z -= obj->trans.z;
                dist = HuVecGetLength3F(posPtr);
                angle = atan2df(pos.x, pos.z);
                if (work->hitPlayer != -1 || musicalMushroom_MushroomNearGet(obj, (PlayerRadius *) work) != 0) {
                    angle += 90.0f;
                }
                if (work->speed >= 9.0f && dist < 300.0f) {
                    speed = 0.6f;
                }
                if (dist < 200.0f) {
                    com->trigger |= 0x8000;
                    com->button |= 0x8000;
                    com->jumpTimer = 10;
                    com->state = 2;
                    speed = 0.4f;
                }
                if (com->timeout++ > 150) {
                    com->state = 0;
                }
                com->stickX = sindf(angle) * 60.0f * speed;
                com->stickY = cosdf(angle) * 60.0f * speed;
                break;
            case 2:
                com->trigger = 0;
                if (com->jumpTimer == 0) {
                    com->button = 0;
                    if (work->floorNo != -1) {
                        if (work->floorNo >= 2 && MgFloorObjNum >= work->floorNo && musicalMushroom_MushroomNearGet(obj, (PlayerRadius *) work) != 0) {
                            com->state = 3;
                        } else {
                            com->stickX = 0;
                            com->stickY = 0;
                            com->state = 0;
                        }
                    }
                } else {
                    com->jumpTimer--;
                }
                break;
            case 3:
                posPtr = &pos;
                HuVecCopyXYZ(posPtr, 0.0f, 0.0f, 475.0f);
                pos.x -= obj->trans.x;
                pos.y -= 0.0f;
                pos.z -= obj->trans.z;
                angle = atan2df(pos.x, pos.z);
                com->stickX = sindf(angle) * 60.0f;
                com->stickY = cosdf(angle) * 60.0f;
                com->state = 4;
                break;
            case 4:
                posPtr = &pos;
                HuVecCopyXYZ(posPtr, 0.0f, 0.0f, 475.0f);
                pos.x -= obj->trans.x;
                pos.y -= 0.0f;
                pos.z -= obj->trans.z;
                if (HuVecGetLength3F(posPtr) < 350.0f) {
                    com->trigger |= 0x8000;
                    com->button |= 0x8000;
                    com->jumpTimer = 20;
                    com->state = 5;
                }
                break;
            case 5:
                com->trigger = 0;
                if (com->jumpTimer == 0) {
                    com->button = 0;
                    if (work->floorNo != -1) {
                        if (work->floorNo == 1) {
                            com->state = 6;
                        } else {
                            com->stickX = 0;
                            com->stickY = 0;
                            com->state = 0;
                        }
                    }
                } else {
                    com->jumpTimer--;
                }
                break;
            case 6:
                posPtr = &pos;
                HuVecCopyXYZ(posPtr, 0.0f, 0.0f, 475.0f);
                pos.x -= obj->trans.x;
                pos.y -= 0.0f;
                pos.z -= obj->trans.z;
                angle = atan2df(pos.x, pos.z);
                com->stickX = sindf(angle) * 60.0f * 0.5f;
                com->stickY = cosdf(angle) * 60.0f * 0.5f;
                pos.y = 0.0f;
                HuVecGetLength3F(posPtr);
                com->trigger |= 0x8000;
                com->button |= 0x8000;
                com->jumpTimer = 20;
                com->state = 5;
                break;
        }
        ContBtn[GwPlayer[player].port] = com->button;
        ContBtnTrg[GwPlayer[player].port] = com->trigger;
        ContStkX[GwPlayer[player].port] = com->stickX;
        ContStkY[GwPlayer[player].port] = -com->stickY;
    }
}

typedef struct { char pad_00[0x48]; f32 radius; char pad_4C[7]; s8 floorNo; } ComBigWork;
// Also used as the start of a table of positions: the small mushrooms are entries 2 to 7.
extern Vec musicalMushroom_SpriteAnim[];

// Computer player that goes straight to the big mushroom.
void musicalMushroom_ComBigMain(omObjData *obj) {
    Vec dir;
    Vec *dirPtr = &dir;
    ComBigWork *work = obj->data;
    u16 player = obj->work[0];
    ComData *com = &musicalMushroom_ComWork[player];
    f32 angle;
    s32 mushroomNo;

    if ((com->flags & 1) && mgPlayStat != 3) {
        ContBtn[GwPlayer[player].port] = 0;
        ContBtnTrg[GwPlayer[player].port] = 0;
        ContStkX[GwPlayer[player].port] = 0;
        ContStkY[GwPlayer[player].port] = 0;
        switch (com->state) {
            case 0:
                HuVecCopyXYZ(dirPtr, 0.0f, 0.0f, 475.0f);
                dirPtr->x -= obj->trans.x;
                dirPtr->y -= 0.0f;
                dirPtr->z -= obj->trans.z;
                angle = atan2df(dirPtr->x, dirPtr->z);
                mushroomNo = (u16) musicalMushroom_MushroomNearGet(obj, (PlayerRadius *) work);
                if (mushroomNo != 0) {
                    if (mushroomNo != 1) {
                        Vec *posTbl = musicalMushroom_SpriteAnim;
                        f32 x = posTbl[mushroomNo].x;
                        f32 z = posTbl[mushroomNo].z;

                        angle += musicalMushroom_SideAngleGet(obj, 0.0f, 475.0f, x, z, 45.0f);
                    }
                }
                com->stickX = sindf(angle) * 60.0f;
                com->stickY = cosdf(angle) * 60.0f;
                HuVecCopyXYZ(dirPtr, 0.0f, 0.0f, 475.0f);
                dirPtr->x -= obj->trans.x;
                dirPtr->y -= 0.0f;
                dirPtr->z -= obj->trans.z;
                if (HuVecGetLength3F(dirPtr) < 400.0f) {
                    com->trigger |= 0x8000;
                    com->button |= 0x8000;
                    com->jumpTimer = 20;
                    com->state = 1;
                }
                break;
            case 1:
                com->trigger = 0;
                if (com->jumpTimer == 0) {
                    com->button = 0;
                    switch (work->floorNo) {
                        case -1:
                            break;
                        case 1:
                            com->jumpTimer = 5;
                            com->state = 2;
                            break;
                        default:
                            com->stickX = 0;
                            com->stickY = 0;
                            com->state = 0;
                            break;
                    }
                } else {
                    com->jumpTimer--;
                }
                break;
            case 2:
                HuVecCopyXYZ(dirPtr, 0.0f, 0.0f, 475.0f);
                dirPtr->x -= obj->trans.x;
                dirPtr->y -= 0.0f;
                dirPtr->z -= obj->trans.z;
                angle = atan2df(dirPtr->x, dirPtr->z);
                com->stickX = sindf(angle) * 60.0f;
                com->stickY = cosdf(angle) * 60.0f;
                if (com->jumpTimer != 0) {
                    com->jumpTimer--;
                }
                com->trigger |= 0x8000;
                com->button |= 0x8000;
                com->jumpTimer = 20;
                com->state = 1;
                break;
        }
        ContBtn[GwPlayer[player].port] = com->button;
        ContBtnTrg[GwPlayer[player].port] = com->trigger;
        ContStkX[GwPlayer[player].port] = com->stickX;
        ContStkY[GwPlayer[player].port] = -com->stickY;
    }
}

// fallSpeed is 1000 while a player is on the ground.
typedef struct {
    /* 0x00 */ char pad_00[56];
    /* 0x38 */ f32 fallSpeed;
} StandWork;
s32 MgPlayerStateGet(omObjData *obj);

// 1 when the player is on the ground and MgPlayerStateGet has bit 2 or 4.
s32 musicalMushroom_PlayerStandCheck(u16 playerNo) {
    omObjData *obj;
    s32 state;
    s32 result;
    StandWork *work;

    obj = MgPlayerObjs[playerNo];
    work = obj->data;
    state = MgPlayerStateGet(obj);
    result = 0;
    if (work->fallSpeed == 1000.0f) {
        result = (state & 6) != 0;
    }
    return result;
}

typedef struct { char pad_00[0x38]; f32 fallSpeed; char pad_3C[0x14]; u16 flags; } ReadyWork;

// Like PlayerStandCheck, but some flags must also be off.
s32 musicalMushroom_PlayerReadyCheck(u16 playerNo) {
    omObjData *obj = MgPlayerObjs[playerNo];
    ReadyWork *work = obj->data;
    s32 state = MgPlayerStateGet(obj);

    if (work->fallSpeed == 1000.0f && (state & 6) && (work->flags & 7) == 0) {
        return 1;
    }
    return 0;
}

typedef struct { char pad_00[0x40]; s32 speed; } StopWork;

// When the game is over, moves a player who is not standing yet around the big mushroom.
void musicalMushroom_PlayerStopMove(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;
    s32 player = obj->work[0];
    StopWork *work = obj->data;
    f32 angle;

    HuVecCopyXYZ(posPtr, obj->trans.x, 0.0f, obj->trans.z);
    pos.x -= 0.0f;
    pos.y -= 0.0f;
    pos.z -= 475.0f;
    if ((u8) musicalMushroom_PlayerStandCheck((u16) player) == 0) {
        angle = atan2df(pos.x, pos.z) + 20.0f;
        if (HuVecGetLength3F(posPtr) > 650.0f) {
            angle = HuAngleWrap(angle + 180.0f);
        }
        ContStkX[GwPlayer[player].port] = sindf(angle) * 60.0f;
        ContStkY[GwPlayer[player].port] = -(cosdf(angle) * 60.0f);
    } else {
        work->speed = 0;
        ContStkX[GwPlayer[player].port] = ContStkY[GwPlayer[player].port] = 0;
    }
}

// Not 0 = the treasure is taken or the time is over.
extern u16 musicalMushroom_EndF;

// Runs one player in every frame.
void musicalMushroom_PlayerMain(omObjData *obj) {
    void (*modes[2])(omObjData *) = { musicalMushroom_ComSmallMain, musicalMushroom_ComBigMain };
    s32 player = obj->work[0];
    StopWork *work = obj->data;
    ComData *com = &musicalMushroom_ComWork[player];

    com->padButton = ContBtn[GwPlayer[player].port];
    com->padTrigger = ContBtnTrg[GwPlayer[player].port];
    com->padStickX = ContStkX[GwPlayer[player].port];
    com->padStickY = ContStkY[GwPlayer[player].port];
    switch (mgPlayStat) {
        case 0:
            musicalMushroom_PlayerStartMain(obj);
            break;
        case 1:
            if (musicalMushroom_EndF == 0) {
                modes[com->directF](obj);
                MgPlayerMain(obj);
            } else {
                ContBtnTrg[GwPlayer[player].port] = 0;
                ContStkX[GwPlayer[player].port] = 0;
                ContStkY[GwPlayer[player].port] = 0;
                if (obj->work[1] == 0) {
                    if (obj->work[2] == 1) {
                        work->speed = 0;
                    } else {
                        musicalMushroom_PlayerStopMove(obj);
                    }
                }
                MgPlayerMain(obj);
            }
            ContBtn[GwPlayer[player].port] = com->padButton;
            ContBtnTrg[GwPlayer[player].port] = com->padTrigger;
            ContStkX[GwPlayer[player].port] = com->padStickX;
            ContStkY[GwPlayer[player].port] = com->padStickY;
            break;
        case 2:
            break;
    }
}

typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; f32 speed; char pad_44[0xF]; s8 floorNo; char pad_54[0x5F]; s8 runSe; } EndWork;
extern f32 MgSpeedMax;

// 1 = the player stands still. Players on the big mushroom are thrown off, except the winner.
s32 musicalMushroom_PlayerEndCheck(s32 playerNo) {
    Vec dir;
    omObjData *obj = musicalMushroom_PlayerTbl[playerNo].obj;
    EndWork *work = obj->data;
    Vec *dirPtr = &dir;
    s32 winner = musicalMushroom_TreasurePlayer;
    s32 i;

    if (winner == playerNo) {
        if (obj->work[2] == 0) {
            obj->work[2] = 1;
        }
        for (i = 0; i < MgPlayerNum; i++) {
            if (i != winner && musicalMushroom_PlayerTbl[i].obj->work[1] == 0) {
                break;
            }
        }
        if (i < MgPlayerNum) {
            work->speed = 0.0f;
            return 0;
        }
        return (u8) musicalMushroom_PlayerReadyCheck(playerNo) != 0;
    }
    if (work->floorNo == 1 && work->fallSpeed == 1000.0f) {
        HuVecCopyXYZ(dirPtr, obj->trans.x, 0.0f, obj->trans.z);
        work->angle = atan2df(dirPtr->x, dirPtr->z);
        MgPlayerMotionSet(obj, 6);
        work->fallSpeed = -1.5f;
        work->speed = MgSpeedMax * 1.5f;
        return 0;
    }
    if (work->floorNo == -1) {
        return 0;
    }
    if ((u8) musicalMushroom_PlayerReadyCheck(playerNo) == 0) {
        return 0;
    }
    if (MgPlayerStateGet(obj) & 4) {
        HuAudFXStop(work->runSe);
        MgPlayerMotionSet(obj, 0);
        MgPlayerMotionUpdate(obj);
    }
    return 1;
}

typedef struct { char pad_00[0x24]; u8 sprite; char pad_25[0x13]; f32 fallSpeed; f32 angle; f32 speed; char pad_44[0x10]; s8 unk_54; } FlyWork;
extern f32 MgGravity;
void MgPlayerModelDispSet(omObjData *obj, u8 index, u8 show);
void HmfSprAttrChange(s16 index, u8 arg1, u8 arg2);
void HmfSprFrameSet(s16 index, u16 arg1);
extern f32 MgFloorPushX;
extern f32 MgFloorPushZ;

// Unused in the game: an object flies to the winner and vanishes with a flash.
void musicalMushroom_PlayerFlyMain(omObjData *obj) {
    FlyWork *work = obj->data;
    omObjData *winner = MgPlayerObjs[musicalMushroom_TreasurePlayer];
    Vec dir;
    Vec *dirPtr = &dir;
    f32 x;
    f32 y;
    f32 z;
    f32 speed;

    switch (obj->work[1]) {
        case 0:
            break;
        case 1:
            if (obj->work[2]-- == 0) {
                dirPtr->x = winner->trans.x - obj->trans.x;
                dirPtr->y = winner->trans.y - obj->trans.y;
                dirPtr->z = winner->trans.z - obj->trans.z;
                work->angle = HuAngleWrap(atan2df(dirPtr->x, dirPtr->z));
                work->speed = 4.0f;
                work->fallSpeed = -0.8f;
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                obj->work[1] = 2;
            }
            break;
        case 2:
            x = obj->trans.x;
            y = obj->trans.y;
            z = obj->trans.z;
            MgFloorPushX = MgFloorPushZ = 0.0f;
            x += sindf(work->angle) * work->speed;
            z += cosdf(work->angle) * work->speed;
            if (work->fallSpeed < 1000.0f) {
                speed = work->fallSpeed;
                if (speed > 2.0f) {
                    speed = 2.0f;
                }
                y += speed * speed * (work->fallSpeed >= 0.0f ? -35.0f : 35.0f);
                work->fallSpeed += MgGravity;
            }
            obj->trans.x = x + MgFloorPushX;
            obj->trans.y = y;
            obj->trans.z = z + MgFloorPushZ;
            obj->rot.y = work->angle;
            obj->work[3]--;
            break;
    }
    if (obj->work[3] == 0) {
        PlaySound(0xFC);
        Hu3DModelAttrChange(obj->model[3], 4, 0);
        HmfSprFrameSet(work->sprite, 0);
        HmfSprAttrChange(work->sprite, 4, 4);
        Hu3DModelPosSet(obj->model[3], winner->trans.x, winner->trans.y, winner->trans.z);
        Hu3DModelScaleSet(obj->model[3], 5.0f, 5.0f, 5.0f);
        work->unk_54 = 0;
        MgPlayerModelDispSet(obj, 0, 0);
        MgPlayerModelDispSet(obj, 1, 0);
        obj->func_ptr = NULL;
    }
}

void MgModelObjTargetSet(omObjData *, f32, f32, f32);
void MgModelObjStateSet(omObjData *, s32);
s32 MgModelObjStateGet(omObjData *);
f32 Hu3DMotionTimeGet(s16 modelId);
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);

// The treasure goes to the winner, then the finish message is shown.
void musicalMushroom_TreasureEndMain(omObjData *obj) {
    // Never used. Only the size of the stack frame in the ROM asks for it.
    s32 unused[4];
    s32 winner = obj->work[0];
    s16 model;

    switch (obj->work[1]) {
        case 2:
            MgModelObjTargetSet(musicalMushroom_TreasureObj, MgPlayerObjs[winner]->trans.x, MgPlayerObjs[winner]->trans.y, MgPlayerObjs[winner]->trans.z);
            MgModelObjStateSet(musicalMushroom_TreasureObj, 1);
            obj->work[1] = 3;
            break;
        case 3:
            model = musicalMushroom_TreasureObj->model[0];
            if (Hu3DMotionTimeGet(model) >= Hu3DModelMotionMaxTimeGet(model)) {
                obj->work[2] = 10;
                obj->work[1] = 4;
            }
            break;
        case 4:
            if (obj->work[2] == 0) {
                GMesTimerEnd();
                GMesCreate(2);
                obj->work[1] = 5;
            }
            obj->work[2]--;
            break;
        case 5:
            if (GMesStatAllGet() == 0 || (GMesStatAllGet() & 2)) {
                obj->work[1] = 6;
            }
            break;
        case 6:
            if (MgModelObjStateGet(musicalMushroom_TreasureObj) == 0) {
                obj->work[1] = 7;
            }
            break;
        case 7:
            musicalMushroom_ResultF = 1;
            break;
    }
}

typedef struct { char pad_00[0x38]; f32 fallSpeed; char pad_3C[0xC]; f32 radius; char pad_4C[0xC]; s8 playerNo; } TreasureHitWork;
extern f32 musicalMushroom_TreasureBaseY;
extern f32 musicalMushroom_TreasureJumpSpeed;

// Checks who touches the treasure first. After that it jumps once and waits until all players stand.
void musicalMushroom_TreasureMain(omObjData *obj) {
    Vec diff;
    Vec *diffPtr = &diff;
    TreasureHitWork *work;
    omObjData *player;
    s32 nearest;
    f32 bestDist;
    f32 dist;
    s32 i;
    s32 moving;
    omObjData *player2;

    if (musicalMushroom_TreasurePlayer == -1) {
        nearest = -1;
        bestDist = 10000.0f;
        for (i = 0; i < MgPlayerNum; i++) {
            player = MgPlayerObjs[i];
            work = player->data;
            diffPtr->x = musicalMushroom_TreasureObj->trans.x - player->trans.x;
            diffPtr->y = musicalMushroom_TreasureObj->trans.y - player->trans.y;
            diffPtr->z = musicalMushroom_TreasureObj->trans.z - player->trans.z;
            dist = HuVecGetLength3F(diffPtr);
            if (dist <= work->radius + 30.0f) {
                work->fallSpeed = 0.5f;
                if (dist < bestDist) {
                    bestDist = dist;
                    nearest = i;
                }
            }
        }
        if (nearest != -1) {
            musicalMushroom_TreasurePlayer = nearest;
            player = MgPlayerObjs[nearest];
            work = player->data;
            omVibrate(work->playerNo, 0x14, 0, 0x14);
            obj->work[1] = 0;
        }
    } else {
        musicalMushroom_EndF = 1;
        switch (obj->work[1]) {
        case 0:
            musicalMushroom_TreasureJumpSpeed = 20.0f;
            musicalMushroom_TreasureBaseY = musicalMushroom_TreasureObj->trans.y;
            MgPlayerObjs[musicalMushroom_TreasurePlayer]->work[2] = 1;
            obj->work[1] = 1;
            break;
        case 1:
            musicalMushroom_TreasureObj->trans.y += musicalMushroom_TreasureJumpSpeed;
            if (musicalMushroom_TreasureObj->trans.y < musicalMushroom_TreasureBaseY) {
                musicalMushroom_TreasureObj->trans.y = musicalMushroom_TreasureBaseY;
                obj->work[1] = 2;
            }
            musicalMushroom_TreasureJumpSpeed -= 5.0f;
            break;
        case 2:
            moving = 0;
            for (i = 0; i < MgPlayerNum; i++) {
                player2 = musicalMushroom_PlayerTbl[i].obj;
                if (musicalMushroom_PlayerEndCheck(i) != 0) {
                    player2->work[1] = 1;
                } else {
                    moving = 1;
                }
            }
            if (moving == 0 || --musicalMushroom_EndWaitMax == 0) {
                obj->work[0] = musicalMushroom_TreasurePlayer;
                obj->work[1] = 2;
                obj->work[2] = 0;
                obj->func_ptr = musicalMushroom_TreasureEndMain;
                MgPlayStatFinishSet();
            }
            break;
        }
    }
}
