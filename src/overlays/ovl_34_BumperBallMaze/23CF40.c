// Bumper Ball Maze: a 1-player game. The player stands on a ball and rolls it over narrow ways above the water to the
// goal within 60 seconds. Three mazes, and the best time of each is kept.

#include "common.h"

typedef struct { u16 x; s16 y; } SprPos;
// In the tables for a moving camera, fov is the number of frames.
typedef struct { f32 fov; f32 zoom; f32 rotX; f32 rotY; f32 rotZ; f32 x; f32 y; f32 z; } CameraData;

s32 bumperBallMaze_MazeFile[] = { 0x480000, 0x480001, 0x480002 };

Vec bumperBallMaze_StartPosTbl[] = {
    { -1150.0f, 220.0f, 730.0f },
    { -1150.0f, 220.0f, 730.0f },
    { -1150.0f, 220.0f, 730.0f }
};

f32 bumperBallMaze_StartRotTbl[] = { 90.0f, 90.0f, 135.0f };
u16 bumperBallMaze_TimeLimitTbl[] = { 3600, 3600, 3600, 0 };
SprPos bumperBallMaze_RecordSprPos[] = { { 47, 24 }, { 47, 24 }, { 47, 24 } };
SprPos bumperBallMaze_TimeSprPos[] = { { 207, 24 }, { 207, 24 }, { 207, 24 } };

CameraData bumperBallMaze_CameraTbl[] = {
    { 45.0f, 1480.0f, 319.0f, 0.0f, 0.0f, -965.0f, 0.0f, 375.0f },
    { 45.0f, 1480.0f, 319.0f, 0.0f, 0.0f, -965.0f, 0.0f, 375.0f },
    { 45.0f, 1480.0f, 319.0f, 0.0f, 0.0f, -965.0f, 0.0f, 375.0f }
};

CameraData bumperBallMaze_CameraGameTbl[] = {
    { 20.0f, 3400.0f, 301.0f, 0.0f, 0.0f, 0.0f, 0.0f, -35.0f },
    { 20.0f, 3400.0f, 301.0f, 0.0f, 0.0f, 0.0f, 0.0f, -35.0f },
    { 20.0f, 3400.0f, 301.0f, 0.0f, 0.0f, 0.0f, 0.0f, -35.0f }
};

CameraData bumperBallMaze_CameraGoalTbl[] = {
    { 20.0f, 1600.0f, 308.0f, 0.0f, 0.0f, 1140.0f, 0.0f, -710.0f },
    { 20.0f, 1600.0f, 308.0f, 0.0f, 0.0f, 1140.0f, 0.0f, -710.0f },
    { 20.0f, 1600.0f, 308.0f, 0.0f, 0.0f, 1140.0f, 0.0f, -710.0f }
};

Vec bumperBallMaze_GoalPosTbl[] = {
    { 1070.0f, 130.0f, -900.0f },
    { 1320.0f, 130.0f, -900.0f },
    { 1070.0f, 130.0f, -900.0f }
};

void bumperBallMaze_CameraObjInit(void);

extern u16 bumperBallMaze_MazeNo;
extern s16 bumperBallMaze_SplashAnim;
extern s16 bumperBallMaze_RippleAnim;
extern s16 bumperBallMaze_TimeAnim;
extern s16 bumperBallMaze_RecordAnim;
extern omObjData *bumperBallMaze_StageObj;
extern omObjData *bumperBallMaze_PlayerObj[];
extern omObjData *bumperBallMaze_TimerObj;
extern u16 bumperBallMaze_OpeningState;
void bumperBallMaze_GameInit(omObjData *arg0);
void bumperBallMaze_StageInit(omObjData *arg0);
void bumperBallMaze_PlayerInit(s32 arg0);
void bumperBallMaze_GoalInit(omObjData *obj);
void bumperBallMaze_ExitWatch(void);
void bumperBallMaze_TimerInit(omObjData *arg0);
void bumperBallMaze_CameraInit(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);
void espFilePaletteScale(s16 id, f32 r, f32 g, f32 b);

// Texture of the ball for each character.
char *bumperBallMaze_BallTexTbl[] = { "38mt001_DEF", "38mt002_DEF", "38mt003_DEF", "38mt004_DEF", "38mt005_DEF", "38mt006_DEF" };
u16 bumperBallMaze_MusicWait = 4;
u16 bumperBallMaze_StartMesWait = 45;
u16 bumperBallMaze_CameraWait = 25;
// Never used.
s16 bumperBallMaze_UnusedValue = 0;
u16 bumperBallMaze_ExitF = 0;
f32 bumperBallMaze_WaterTexS0 = 0.0f;
f32 bumperBallMaze_WaterTexT0 = 0.0f;
f32 bumperBallMaze_WaterTexS1 = 1024.0f;
f32 bumperBallMaze_WaterTexT1 = 1024.0f;
f32 bumperBallMaze_WaterTexSpeedS = 12.8f;
f32 bumperBallMaze_WaterTexSpeedT = 12.8f;

// Starts the overlay: sets up the systems and creates the objects.
void bumperBallMaze_OvlEntry(void) {
    CameraData *cameraData;
    void *data;

    omInitObjMan(20, 0);
    omSysObjInit();
    switch (GwSystem.mgNo) {
    // Minigame numbers of the second and the third maze.
    case 0x24:
        bumperBallMaze_MazeNo = 1;
        break;
    case 0x35:
        bumperBallMaze_MazeNo = 2;
        break;
    case 0x23:
    default:
        bumperBallMaze_MazeNo = 0;
        break;
    }
    Hu3DAnimInit(2);
    HmfSprInit(12);
    Hu3DGridHitListInit(&MgHitList, 64);
    Hu3DBGColorSet(0, 32, 128);
    Hu3DBackClearSet(1);
    cameraData = &bumperBallMaze_CameraTbl[bumperBallMaze_MazeNo];
    bumperBallMaze_CameraInit(cameraData->fov, cameraData->zoom, cameraData->rotX, cameraData->rotY, cameraData->rotZ, cameraData->x, cameraData->y, cameraData->z);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0x2C, 0x2C, 0x40);
    HmfLightColorSet(1, 0x60, 0x60, 0x10);
    HmfLightDirSet(1, 100.0f, 80.0f, 100.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightDirSet(2, 100.0f, 80.0f, 100.0f);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightDirSet(3, 100.0f, 80.0f, 100.0f);
    bumperBallMaze_PlayerObj[0] = omAddObj(20, 9, 6, -1, bumperBallMaze_PlayerInit);
    omAddObj(40, 1, 0, -1, bumperBallMaze_GoalInit);
    omAddObj(0, 0, 0, -1, bumperBallMaze_GameInit);
    bumperBallMaze_StageObj = omAddObj(6, 2, 0, -1, bumperBallMaze_StageInit);
    omAddObj(10000, 0, 0, -1, bumperBallMaze_ExitWatch);
    bumperBallMaze_TimerObj = omAddObj(40, 0, 0, -1, bumperBallMaze_TimerInit);
    bumperBallMaze_CameraObjInit();
    data = DataRead(0x25);
    bumperBallMaze_SplashAnim = HuAnimDataRead(data);
    HuMemDirectFree(data);
    data = DataRead(0x24);
    bumperBallMaze_RippleAnim = HuAnimDataRead(data);
    HuMemDirectFree(data);
    GMesPreload("\x82\x60\x82\x61\x82\x62", 1); // "ＡＢＣ"
    bumperBallMaze_TimeAnim = InitSprite(0x87);
    bumperBallMaze_RecordAnim = InitSprite(0x87);
    espFilePaletteScale(bumperBallMaze_RecordAnim, 0.0f, 1.0f, 0.0f);
    bumperBallMaze_OpeningState = 0;
    SetFadeInTypeAndTime(0, 16);
}

// Set, but never read.
extern s16 bumperBallMaze_UnusedValue3;
extern s16 bumperBallMaze_NewRecordF;
extern omObjData *bumperBallMaze_OpeningObj;
extern omObjData *bumperBallMaze_ResultObj;
void bumperBallMaze_GameMain(void);

// 0 = opening, 1 = game, 2 = result.
extern u16 bumperBallMaze_GameState;
// Players who have not fallen: 1 or 0.
extern u16 bumperBallMaze_PlayerNum;
extern u16 bumperBallMaze_GoalF;
extern f32 bumperBallMaze_SpeedKeepRate;
void bumperBallMaze_GameInit(omObjData *obj) {
    bumperBallMaze_GameState = 0;
    bumperBallMaze_ResultObj = 0;
    bumperBallMaze_OpeningObj = 0;
    bumperBallMaze_UnusedValue3 = 0;
    bumperBallMaze_PlayerNum = 1;
    bumperBallMaze_GoalF = 0;
    bumperBallMaze_NewRecordF = 0;
    bumperBallMaze_SpeedKeepRate = 0.96f;
    obj->func_ptr = bumperBallMaze_GameMain;
}

extern u16 bumperBallMaze_TimeNow;
extern s16 bumperBallMaze_ResultState;
void bumperBallMaze_OpeningMain(omObjData *arg0);
void bumperBallMaze_ResultMain(omObjData *arg0);
u16 bumperBallMaze_TimeGet(void);
s32 bumperBallMaze_PlayerAliveCheck(void);
void bumperBallMaze_RecordCheck(void);

// Runs the phases of the minigame.
void bumperBallMaze_GameMain(void) {
    u16 *state;

    switch (bumperBallMaze_GameState) {
        case 0:
            if (bumperBallMaze_OpeningObj == NULL) {
                bumperBallMaze_OpeningObj = omAddObj(4, 0, 0, -1, bumperBallMaze_OpeningMain);
            }
            break;
        case 1:
            bumperBallMaze_TimeNow = bumperBallMaze_TimeGet();
            if (bumperBallMaze_PlayerNum == 0 || bumperBallMaze_TimeNow >= bumperBallMaze_TimeLimitTbl[bumperBallMaze_MazeNo] || bumperBallMaze_GoalF == 1) {
                HuAudSeqFadeOut(0x28);
                if ((bumperBallMaze_PlayerAliveCheck() & 0xFFFF) == 1) {
                    bumperBallMaze_GameState = 2;
                    bumperBallMaze_ResultState = 4;
                    bumperBallMaze_TimerObj->work[0] = 0;
                }
                if (bumperBallMaze_GoalF == 1) {
                    bumperBallMaze_GameState = 2;
                    bumperBallMaze_ResultState = 10;
                    bumperBallMaze_RecordCheck();
                    bumperBallMaze_TimerObj->work[0] = 0;
                    state = bumperBallMaze_PlayerObj[0]->data;
                    if (*state != 3 && *state != 4 && *state != 5) {
                        *state = 6;
                    }
                }
            }
            break;
        case 2:
            if (bumperBallMaze_ResultObj == NULL) {
                bumperBallMaze_ResultObj = omAddObj(4, 0, 0, -1, bumperBallMaze_ResultMain);
            }
            break;
    }
}

typedef struct {
    /* 0x00 */ s16 maze;
    /* 0x02 */ u16 waterTex;
} StageModel;
void bumperBallMaze_WaterInit(void);

void bumperBallMaze_StageMain(void);
// Loads the models of the stage.
void bumperBallMaze_StageInit(omObjData *obj) {
    ((StageModel *) obj->model)->maze = LoadFormFile(bumperBallMaze_MazeFile[bumperBallMaze_MazeNo], 0x289);
    ((StageModel *) obj->model)->waterTex = LoadFormFile(0x380003, 0x48D);
    bumperBallMaze_WaterInit();
    obj->func_ptr = bumperBallMaze_StageMain;
}

void bumperBallMaze_WaterMain(void);

void bumperBallMaze_StageMain(void) {
    bumperBallMaze_WaterMain();
}

void bumperBallMaze_PlayerCreate(omObjData *arg0);

// Loads the character with the motions and sets the start values.
void bumperBallMaze_PlayerInit(s32 obj) {
    LoadFormFile(0x310002, 0x69D);
    bumperBallMaze_PlayerCreate(obj);
}

typedef struct {
    s16 state;
    s16 charNo;
    s16 playerNo;
    char pad_06[2];
    f32 height;
    f32 rotY;
    f32 prevRotY;
    f32 targetRotY;
    char pad_18[4];
    f32 unk_1C;
    f32 unk_20;
    f32 velX;
    char pad_28[4];
    f32 velZ;
    f32 ballRotX;
    f32 ballRotY;
    f32 ballRotZ;
    s16 dustTimer;
    s16 splashF;
    s8 dustF[2];
    f32 floatAngle;
} PlayerInitWork;
void HmfSprAttrChange(s16 index, u8 arg1, u8 arg2);
void Hu3DMotionCopy(s16 modelId, s16 srcId);
void Hu3DModelTexReplace(s16 modelId, const char *oldName, const char *newName);
void bumperBallMaze_PlayerMain(omObjData *obj);

// Loads the character with the motions and sets the start values.
void bumperBallMaze_PlayerCreate(omObjData *obj) {
    PlayerInitWork *work;
    s32 dir;
    u16 playerNo;
    s8 charNo;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    playerNo = i;
    if (playerNo >= 4) {
        playerNo = 0;
    }
    work = obj->data = HuMemAllocTag(sizeof(PlayerInitWork), 31000);
    work->state = 0;
    work->playerNo = playerNo;
    work->unk_20 = 50.0f;
    work->unk_1C = 0.0f;
    work->ballRotX = work->ballRotY = work->ballRotZ = work->velX = work->velZ = work->unk_1C;
    work->dustTimer = 0;
    work->floatAngle = 0.0f;
    work->splashF = 0;
    for (i = 0; i < 2; i++) {
        work->dustF[i] = 0;
    }
    charNo = GwPlayer[playerNo].character;
    work->charNo = charNo;
    dir = CharFileNoTbl[charNo].motionDir;
    obj->model[0] = LoadFormFile(dir | CharFileNoTbl[charNo].model[0], 0x20699);
    omSetTra(obj, bumperBallMaze_StartPosTbl[bumperBallMaze_MazeNo].x, bumperBallMaze_StartPosTbl[bumperBallMaze_MazeNo].y, bumperBallMaze_StartPosTbl[bumperBallMaze_MazeNo].z);
    if (CharFileNoTbl[charNo].charNo == 5) {
        work->height = 10.0f;
        omSetSca(obj, 0.95f, 0.95f, 0.95f);
        omSetTra(obj, bumperBallMaze_StartPosTbl[bumperBallMaze_MazeNo].x, bumperBallMaze_StartPosTbl[bumperBallMaze_MazeNo].y - 10.0f, bumperBallMaze_StartPosTbl[bumperBallMaze_MazeNo].z);
    } else {
        work->height = 0.0f;
        omSetSca(obj, 1.0f, 1.0f, 1.0f);
    }
    obj->model[1] = ModelRead2(0x20, 0x689);
    Hu3DModelScaleSet(obj->model[1], 1.25f, 1.25f, 1.25f);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 125.0f, obj->trans.z);
    i = 0;
    obj->model[5] = LoadFormFile(0x1A, 0x68D);
    for (; i < 2; i++) {
        if (playerNo == 0 && i == 0) {
            obj->model[6 + i] = LoadFormFile(0x19, 0x68D);
        } else {
            obj->model[6 + i] = Hu3DModelLink(bumperBallMaze_PlayerObj[0]->model[6]);
        }
    }
    MotionRead(obj, 0, dir);
    MotionRead(obj, 1, dir | 1);
    MotionRead(obj, 2, dir | 3);
    if (rand8() & 1) {
        MotionRead(obj, 3, dir | 0xF);
    } else {
        MotionRead(obj, 3, dir | 0x38);
    }
    MotionRead(obj, 4, dir | 0x17);
    MotionRead(obj, 5, dir | 0x10);
    obj->model[4] = HmfSprModelCreate((void *) -1, 0x68D, 8);
    HmfSprData[obj->model[4]].texture = bumperBallMaze_RippleAnim;
    HmfModelObjAttrSet(HmfSprData[obj->model[4]].model, 0x40000000, 0x40000000);
    HmfSprAttrChange(obj->model[4], 4, 4);
    obj->model[3] = HmfSprModelCreate((void *) -1, 0x68D, 8);
    HmfSprData[obj->model[3]].texture = bumperBallMaze_SplashAnim;
    HmfModelObjAttrSet(HmfSprData[obj->model[3]].model, 0x40000000, 0x40000000);
    HmfSprAttrChange(obj->model[3], 4, 4);
    obj->model[2] = LoadFormFile(0x310001, 0x20689);
    Hu3DModelTexReplace(obj->model[2], "38mt001_DEF", bumperBallMaze_BallTexTbl[charNo]);
    Hu3DModelRemakeStatic(obj->model[2]);
    work->rotY = bumperBallMaze_StartRotTbl[bumperBallMaze_MazeNo];
    if (work->rotY < 0.0f) {
        work->rotY += 360.0f;
    }
    work->ballRotY = work->targetRotY = work->prevRotY = work->rotY;
    omSetRot(obj, 0.0f, work->rotY, 0.0f);
    Hu3DModelRotSet(obj->model[2], work->ballRotX, work->ballRotY, work->ballRotZ);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y + -50.0f + work->height, obj->trans.z);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    obj->func_ptr = bumperBallMaze_PlayerMain;
}

// state: 0 = stands, 1 = walks, 2 = runs, 3 = falls, 4 = in the water, 6 = at the goal.
typedef struct PlayerWork {
    u16 state;
    char unk_02[2];
    u16 playerNo;
    char unk_06[2];
    f32 height;
    f32 rotY;
    f32 prevRotY;
    f32 targetRotY;
    char unk_18[0xC];
    Vec vel;
    Vec ballRot;
    u16 dustTimer;
    u16 splashF;
    char unk_40[4];
    f32 floatAngle;
} PlayerWork;

// Eight points around the ball and its middle: height and kind of the floor. The height is -10000 where there is no
// floor.
typedef struct FloorHit {
    f32 dist[9];
    u16 type[9];
    Vec pos;
} FloorHit;

void omVibrate(s16 player, s16 duration, s16 off, s16 on);
extern s8 ContStkY[];
s32 bumperBallMaze_FloorHitCheck(FloorHit *hit);
void bumperBallMaze_LedgeClear(omObjData *obj);
void bumperBallMaze_DustCreate(omObjData *obj);
void bumperBallMaze_PlayerFallMain(omObjData *obj);

// Rolls the ball with the stick. The player falls when most of the points under the ball have no floor.
void bumperBallMaze_PlayerMain(omObjData *obj) {
    FloorHit hit;
    PlayerWork *work = obj->data;
    s8 stickX;
    s8 stickY;
    u16 missNum;
    f32 angle;
    f32 accel;
    f32 rollAngle;
    f32 dustX;
    f32 dustZ;

    if (bumperBallMaze_GameState != 1) {
        return;
    }
    stickX = ContStkX[GwPlayer[work->playerNo].port];
    stickY = ContStkY[GwPlayer[work->playerNo].port];
    if (stickX != 0 || stickY != 0) {
        angle = atan2df(stickX, -stickY);
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        work->targetRotY = angle;
    }
    if (work->rotY != work->targetRotY) {
        angle = work->targetRotY - work->rotY;
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        if (angle < 180.0f) {
            if (angle > 30.0f) {
                work->rotY += 30.0f;
            } else {
                work->rotY = angle + work->rotY;
            }
        } else {
            if (360.0f - angle > 30.0f) {
                work->rotY -= 30.0f;
            } else {
                work->rotY -= 360.0f - angle;
            }
        }
        if (work->rotY < 0.0f) {
            work->rotY += 360.0f;
        }
        if (work->rotY >= 360.0f) {
            work->rotY -= 360.0f;
        }
        omSetRot(obj, obj->rot.x, work->rotY, obj->rot.z);
        work->ballRot.y = work->rotY;
        Hu3DModelRotSet(obj->model[2], work->ballRot.x, work->ballRot.y, work->ballRot.z);
    }
    accel = kmc_sqrtf(stickX * stickX + stickY * stickY) / 100.0f;
    work->vel.x += sindf(work->rotY) * accel;
    work->vel.z += cosdf(work->rotY) * accel;
    work->vel.x *= bumperBallMaze_SpeedKeepRate;
    if (fabs(work->vel.x) < 0.01f) {
        work->vel.x = 0.0f;
    }
    work->vel.z *= bumperBallMaze_SpeedKeepRate;
    if (fabs(work->vel.z) < 0.01f) {
        work->vel.z = 0.0f;
    }
    hit.pos.x = obj->trans.x;
    hit.pos.y = obj->trans.y + -100.0f;
    hit.pos.z = obj->trans.z;
    missNum = bumperBallMaze_FloorHitCheck(&hit);
    if (missNum > 5 && hit.dist[8] == -10000.0f) {
        work->state = 3;
        if (kmc_sqrtf(work->vel.x * work->vel.x + work->vel.z * work->vel.z) < 15.0f) {
            angle = atan2df(obj->trans.x, obj->trans.z);
            work->vel.x += sindf(angle) * 9.0f;
            work->vel.z += cosdf(angle) * 9.0f;
        }
        work->vel.y = -10.0f;
        bumperBallMaze_PlayerNum--;
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[4]), 0, 30, 2);
        bumperBallMaze_LedgeClear(obj);
        CharFXPlayPlayer(1119, work->playerNo);
        obj->func_ptr = bumperBallMaze_PlayerFallMain;
        return;
    }
    if (missNum > 5 && hit.dist[8] < obj->trans.y + -100.0f) {
        obj->trans.y -= 10.0f;
    } else if (hit.type[8] == 0x1200) {
        bumperBallMaze_GoalF = 1;
    }
    if (obj->trans.y + -100.0f < hit.dist[8]) {
        obj->trans.y = hit.dist[8] - -100.0f;
    }
    if (work->vel.z != 0.0f || work->vel.x != 0.0f) {
        rollAngle = kmc_sqrtf(work->vel.x * work->vel.x + work->vel.z * work->vel.z) / -50.0f / 3.141592653589793 * 180.0;
        work->ballRot.x -= rollAngle;
        if (work->ballRot.x >= 360.0f) {
            work->ballRot.x -= 360.0f;
        }
        if (work->ballRot.x < 0.0f) {
            work->ballRot.x += 360.0f;
        }
    }
    if (fabs(work->vel.z) + fabs(work->vel.x) > 8.0) {
        if (work->state != 2) {
            work->state = 2;
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[2]), 0, 10, 2);
            Hu3DMotionAttrChange(obj->model[0], 6, 6);
        }
    } else if (fabs(work->vel.z) + fabs(work->vel.x) > 1.0 || ((stickX != 0) | (stickY != 0))) {
        if (work->state != 1) {
            work->state = 1;
            Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[1]), 0, 10, 2);
            Hu3DMotionAttrChange(obj->model[0], 6, 6);
        }
    } else if (work->state == 1 || work->state == 2) {
        work->state = 0;
        Hu3DMotionShiftSet(obj->model[0], Hu3DModelMotionGet(obj->motion[0]), 0, 30, 2);
    }
    if (work->dustTimer == 0) {
        if (fabs(work->vel.z) + fabs(work->vel.x) > 8.0) {
            bumperBallMaze_DustCreate(obj);
            work->dustTimer = 3;
        }
    } else {
        work->dustTimer--;
    }
    if (fabs(work->targetRotY - work->prevRotY) > 90.0) {
        dustX = sindf(work->prevRotY) * 18.0f;
        dustZ = cosdf(work->prevRotY) * 18.0f;
        Hu3DModelAttrChange(obj->model[5], 4, 0);
        Hu3DModelPosSet(obj->model[5], dustX + obj->trans.x, 125.0f, dustZ + obj->trans.z);
        Hu3DModelRotSet(obj->model[5], obj->rot.x, obj->rot.y, 0.0f);
        if (HmfModelData[obj->model[5]].hmf->colorMotion != NULL) {
            HmfModelData[obj->model[5]].hmf->colorMotion->time = 0;
        }
        Hu3DMotionTimeSet(obj->model[5], 0.0f);
    }
    omSetTra(obj, obj->trans.x + work->vel.x, obj->trans.y, obj->trans.z + work->vel.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y + -50.0f + work->height, obj->trans.z);
    Hu3DModelRotSet(obj->model[2], work->ballRot.x, work->ballRot.y, work->ballRot.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 125.0f, obj->trans.z);
    work->prevRotY = work->rotY;
}

void bumperBallMaze_PlayerFloatMain(omObjData *obj);
void bumperBallMaze_BallSinkMain(omObjData *arg0);
// Moves a player who falls.
void bumperBallMaze_PlayerFallMain(omObjData *obj) {
    PlayerWork *work = obj->data;
    omObjData *ball;
    s16 model;

    if (bumperBallMaze_GameState == 1) {
        obj->trans.y += work->vel.y;
        work->vel.y -= fabs(work->vel.y / 100.0f) + 5.0;
        omSetTra(obj, obj->trans.x + work->vel.x, obj->trans.y, obj->trans.z + work->vel.z);
        Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y + -50.0f + work->height, obj->trans.z);
        Hu3DModelPosSet(obj->model[1], obj->trans.x, 125.0f, obj->trans.z);
        Hu3DModelRotSet(obj->model[2], work->ballRot.x, work->ballRot.y, work->ballRot.z);
        bumperBallMaze_LedgeClear(obj);
        if (obj->trans.y < -120.0f && work->splashF == 0) {
            work->splashF = 1;
            model = HmfSprData[obj->model[4]].model;
            Hu3DModelPosSet(model, obj->trans.x, 0.0f, obj->trans.z + 90.0f);
            Hu3DModelScaleSet(model, 5.0f, 5.0f, 5.0f);
            Hu3DModelAttrChange(model, 4, 0);
            omVibrate(work->playerNo, 20, 0, 20);
        }
        if (obj->trans.y < -180.0f) {
            omSetTra(obj, obj->trans.x, -180.0f, obj->trans.z);
            model = HmfSprData[obj->model[3]].model;
            Hu3DModelPosSet(model, obj->trans.x, -60.0f, obj->trans.z + 180.0f);
            Hu3DModelScaleSet(model, 10.0f, 10.0f, 10.0f);
            Hu3DModelAttrChange(model, 4, 0);
            ball = omAddObj(20, 1, 0, -1, bumperBallMaze_BallSinkMain);
            ball->model[0] = obj->model[2];
            omSetTra(ball, obj->trans.x, obj->trans.y + -50.0f + work->height, obj->trans.z);
            omSetRot(ball, work->ballRot.x, work->ballRot.y, work->ballRot.x); // the game gives x twice and leaves z out
            work->state = 4;
            work->floatAngle = 0.0f;
            PlaySound(680);
            obj->func_ptr = bumperBallMaze_PlayerFloatMain;
        }
    }
}

typedef struct FloatWork {
    char unk_00[0x44];
    f32 floatAngle;
} FloatWork;

void bumperBallMaze_PlayerFloatMain(omObjData *obj) {
    FloatWork *work = obj->data;

    omSetTra(obj, obj->trans.x, sindf(work->floatAngle) * 2.0f + obj->trans.y, obj->trans.z);
    work->floatAngle += 8.0f;
    if (work->floatAngle >= 360.0f) {
        work->floatAngle -= 360.0f;
    }
}

void bumperBallMaze_BallSinkMain(omObjData *obj) {
    omSetTra(obj, obj->trans.x, obj->trans.y - 20.0f, obj->trans.z);
    if (obj->trans.y < -3000.0f) {
        Hu3DModelAttrChange(*obj->model, 4, 4);
        omDelObj(obj);
    }
}

typedef struct DustWork {
    char unk_00[5];
    u8 playerNo;
    char unk_06[0x3A];
    u8 dustF[2];
} DustWork;
void bumperBallMaze_DustMain(omObjData *obj);

// Starts one of the two dust models of a player.
void bumperBallMaze_DustCreate(omObjData *obj) {
    DustWork *work = obj->data;
    omObjData *dustObj;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (work->dustF[i] == 0) {
            break;
        }
    }
    if (i != 2) {
        work->dustF[i] = 1;
        dustObj = omAddObj(40, 0, 0, -1, bumperBallMaze_DustMain);
        dustObj->work[0] = obj->model[i + 6];
        dustObj->work[1] = work->playerNo;
        dustObj->work[2] = i;
        Hu3DModelPosSet(dustObj->work[0], obj->trans.x, 125.0f, obj->trans.z);
        Hu3DModelRotSet(dustObj->work[0], obj->rot.x, obj->rot.y, 0.0f);
        Hu3DModelAttrChange(dustObj->work[0], 4, 0);
        if (HmfModelData[dustObj->work[0]].hmf->colorMotion != NULL) {
            HmfModelData[dustObj->work[0]].hmf->colorMotion->time = 0;
        }
        Hu3DMotionTimeSet(dustObj->work[0], 0.0f);
    }
}

f32 Hu3DMotionTimeGet(s16 model);
f32 Hu3DModelMotionMaxTimeGet(s16 model);

void bumperBallMaze_DustMain(omObjData *obj) {
    if (Hu3DMotionTimeGet(obj->work[0]) >= Hu3DModelMotionMaxTimeGet(obj->work[0])) {
        ((DustWork *)bumperBallMaze_PlayerObj[0]->data)->dustF[obj->work[2]] = 0;
        Hu3DModelAttrChange(obj->work[0], 4, 4);
        omDelObj(obj);
    }
}

void bumperBallMaze_GoalMain(omObjData *obj);

void bumperBallMaze_GoalInit(omObjData *obj) {
    obj->model[0] = LoadFormFile(0xA00FF, 0x20699);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    omSetTra(obj, bumperBallMaze_GoalPosTbl[bumperBallMaze_MazeNo].x, bumperBallMaze_GoalPosTbl[bumperBallMaze_MazeNo].y, bumperBallMaze_GoalPosTbl[bumperBallMaze_MazeNo].z);
    obj->func_ptr = bumperBallMaze_GoalMain;
}

// Always looks at the player.
void bumperBallMaze_GoalMain(omObjData *obj) {
    omSetRot(obj, 0.0f, atan2df((*bumperBallMaze_PlayerObj)->trans.x - obj->trans.x, (*bumperBallMaze_PlayerObj)->trans.z - obj->trans.z), 0.0f);
}

void bumperBallMaze_CameraMoveSet(u16 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);

// Runs the opening until the game starts.
void bumperBallMaze_OpeningMain(omObjData *obj) {
    CameraData *camera;

    switch (bumperBallMaze_OpeningState) {
        case 0:
            bumperBallMaze_StartMesWait--;
            bumperBallMaze_OpeningState = 1;
            break;
        case 1:
            if (bumperBallMaze_MusicWait != 0 && --bumperBallMaze_MusicWait == 0) {
                PlayMusic(0x26);
            }
            if (bumperBallMaze_CameraWait != 0 && --bumperBallMaze_CameraWait == 0) {
                camera = &bumperBallMaze_CameraGameTbl[bumperBallMaze_MazeNo];
                bumperBallMaze_CameraMoveSet(camera->fov, camera->zoom, camera->rotX, camera->rotY, camera->rotZ, camera->x, camera->y, camera->z);
            }
            if (--bumperBallMaze_StartMesWait == 0) {
                GMesCreate(0xD);
                bumperBallMaze_OpeningState = 2;
            }
            break;
        case 2:
            if (GMesStatAllGet() == 0) {
                bumperBallMaze_GameState = 1;
                omDelObj(obj);
                bumperBallMaze_OpeningObj = 0;
                bumperBallMaze_TimerObj->work[0] = 1;
            }
            break;
    }
}

typedef struct {
    u16 state;
    char pad_02[2];
    u16 playerNo;
    char pad_06[6];
    f32 rotY;
} ResultWork;
// Set, but never read.
extern u16 bumperBallMaze_UnusedValue2;
extern u16 bumperBallMaze_WinnerNo;
extern f32 bumperBallMaze_TurnSpeed;
extern omObjData *bumperBallMaze_WinnerObj;
extern u16 bumperBallMaze_ResultWait;
extern u16 bumperBallMaze_FadeWait;
void bumperBallMaze_CoinAdd(u16 arg0);

// Goal, fall or end of the time: message, motion and music, then the exit.
void bumperBallMaze_ResultMain(omObjData *obj) {
    ResultWork *work;
    CameraData *camera;
    omObjData *playerObj;
    s32 i;

    switch ((u16) bumperBallMaze_ResultState) {
        case 10:
            work = bumperBallMaze_PlayerObj[0]->data;
            bumperBallMaze_WinnerNo = work->playerNo;
            bumperBallMaze_CoinAdd(bumperBallMaze_WinnerNo);
            camera = &bumperBallMaze_CameraGoalTbl[bumperBallMaze_MazeNo];
            bumperBallMaze_CameraMoveSet(camera->fov, camera->zoom, camera->rotX, camera->rotY, camera->rotZ, camera->x, camera->y, camera->z);
            switch (bumperBallMaze_MazeNo) {
                case 0:
                    SetBoardFeatureFlag(FLAG_MAZE_1_CLEAR);
                    break;
                case 1:
                    SetBoardFeatureFlag(FLAG_MAZE_2_CLEAR);
                    break;
            }
            if ((u16) bumperBallMaze_NewRecordF == 1) {
                GMesCreate(12);
            } else {
                GMesCreate(18);
            }
            bumperBallMaze_ResultState = 0;
            break;
        case 0:
            for (i = 0; i < 4; i++) {
                playerObj = bumperBallMaze_PlayerObj[0];
                work = playerObj->data;
                if (work->state == 6) {
                    bumperBallMaze_WinnerObj = playerObj;
                }
            }
            work = bumperBallMaze_WinnerObj->data;
            if (work->rotY > 180.0f) {
                work->rotY -= 360.0f;
            }
            if (fabs(work->rotY) > 7.0) {
                if (work->rotY < 0.0f) {
                    bumperBallMaze_TurnSpeed = 7.0f;
                } else {
                    bumperBallMaze_TurnSpeed = -7.0f;
                }
            } else {
                bumperBallMaze_TurnSpeed = work->rotY;
            }
            bumperBallMaze_ResultState = 1;
            Hu3DMotionShiftSet(bumperBallMaze_WinnerObj->model[0], Hu3DModelMotionGet(bumperBallMaze_WinnerObj->motion[1]), 0, 10, 2);
            Hu3DMotionAttrChange(bumperBallMaze_WinnerObj->model[0], 6, 6);
            break;
        case 1:
            work = bumperBallMaze_WinnerObj->data;
            work->rotY += bumperBallMaze_TurnSpeed;
            if (bumperBallMaze_TurnSpeed < 0.0f) {
                if (work->rotY <= 0.0f) {
                    work->rotY = 0.0f;
                    Hu3DMotionShiftSet(bumperBallMaze_WinnerObj->model[0], Hu3DModelMotionGet(bumperBallMaze_WinnerObj->motion[0]), 0, 20, 2);
                    bumperBallMaze_ResultState = 11;
                }
            } else if (work->rotY >= 0.0f) {
                work->rotY = 0.0f;
                Hu3DMotionShiftSet(bumperBallMaze_WinnerObj->model[0], Hu3DModelMotionGet(bumperBallMaze_WinnerObj->motion[0]), 0, 20, 2);
                bumperBallMaze_ResultState = 11;
            }
            omSetRot(bumperBallMaze_WinnerObj, 0.0f, work->rotY, 0.0f);
            break;
        case 11:
            if (GMesStatAllGet() & 2) {
                bumperBallMaze_ResultState = 2;
            }
            break;
        case 2:
            work = bumperBallMaze_PlayerObj[0]->data;
            if (bumperBallMaze_GoalF == 1) {
                Hu3DMotionShiftSet(bumperBallMaze_PlayerObj[0]->model[0], Hu3DModelMotionGet(bumperBallMaze_PlayerObj[0]->motion[3]), 0, 30, 0);
                bumperBallMaze_WinnerNo = work->playerNo;
                if ((u16) bumperBallMaze_NewRecordF == 1) {
                    PlayMusic(55);
                    bumperBallMaze_ResultWait = 48;
                    bumperBallMaze_FadeWait = 70;
                } else {
                    PlayMusic(51);
                    bumperBallMaze_ResultWait = 36;
                    bumperBallMaze_FadeWait = 57;
                }
            } else {
                if (work->state != 3 && work->state != 4 && work->state != 5) {
                    Hu3DMotionShiftSet(bumperBallMaze_PlayerObj[0]->model[0], Hu3DModelMotionGet(bumperBallMaze_PlayerObj[0]->motion[5]), 0, 30, 0);
                }
                PlayMusic(52);
                bumperBallMaze_ResultWait = 18;
                bumperBallMaze_FadeWait = 72;
            }
            bumperBallMaze_ResultState = 5;
            bumperBallMaze_UnusedValue2 = 0;
            break;
        case 4:
            work = bumperBallMaze_PlayerObj[0]->data;
            if (work->state != 3 && work->state != 4 && work->state != 5) {
                Hu3DMotionShiftSet(bumperBallMaze_PlayerObj[0]->model[0], Hu3DModelMotionGet(bumperBallMaze_PlayerObj[0]->motion[0]), 0, 20, 2);
                GMesCreate(16);
            } else {
                GMesCreate(14);
            }
            bumperBallMaze_ResultState = 11;
            break;
        case 5:
            if (--bumperBallMaze_ResultWait == 0) {
                work = bumperBallMaze_PlayerObj[0]->data;
                if (bumperBallMaze_GoalF == 1) {
                    CharFXPlayPlayer(0x451, bumperBallMaze_WinnerNo);
                } else {
                    CharFXPlayPlayer(0x44A, work->playerNo);
                }
                bumperBallMaze_ResultWait = bumperBallMaze_FadeWait;
                bumperBallMaze_ResultState = 8;
            }
            break;
        case 6:
            if (GMesStatAllGet() & 2) {
                bumperBallMaze_ResultState = 7;
            }
            break;
        case 8:
            if (--bumperBallMaze_ResultWait == 0) {
                InitFadeOut(0, 20);
                bumperBallMaze_ResultState = 9;
            }
            break;
        case 9:
            if (WipeStatGet() == 0) {
                bumperBallMaze_ExitF = 1;
            }
            break;
        case 12:
            if (GMesWait() == 1) {
                break;
            }
            bumperBallMaze_ResultWait = 1;
        case 7:
            bumperBallMaze_ResultState = 8;
            break;
    }
}

void bumperBallMaze_OvlExit(s16 arg0);

// Leaves the overlay at the end, or when the system asks for it.
void bumperBallMaze_ExitWatch(void) {
    if ((bumperBallMaze_ExitF != 0) || (omSysExitReq != 0)) {
        bumperBallMaze_OvlExit(131);
        HuAudSeqFadeOut(40);
    }
}

f32 HuFaceHeightGet(f32 x, f32 y, f32 z, s16 verts[][3], s16 *face);
typedef struct VtxPos {
    s16 x;
    s16 y;
    s16 z;
} VtxPos;
void Hu3DGridHitCheck(s16, s32 *, void (*)(s32, s16 *, VtxPos *, Vec *), Vec *);
s16 *Hu3DGridHitListNext(s32 *);
void bumperBallMaze_FaceCheck(s32 arg0, s16 *arg1, VtxPos *arg2, Vec *arg3);

// Returns how many of the nine points have no floor.
s32 bumperBallMaze_FloorHitCheck(FloorHit *hit) {
    Vec pos;
    HmfSrcVtx *mesh = HmfModelData[bumperBallMaze_StageObj->model[0]].hmf->srcVtx;
    u16 misses = 0;
    u16 i;
    s16 *face;
    f32 angle;
    f32 best;
    f32 height;
    f32 x;
    f32 y;
    f32 z;

    for (i = 0; i < 8; i++) {
        angle = i * 45.0f;
        x = sindf(angle) * 55.0f + hit->pos.x;
        y = hit->pos.y;
        z = cosdf(angle) * 55.0f + hit->pos.z;
        best = hit->dist[i] = -10000.0f;
        hit->type[i] = 0xFFFF;
        pos.x = x;
        pos.y = y;
        pos.z = z;
        Hu3DGridHitCheck(bumperBallMaze_StageObj->model[0], &MgHitList, bumperBallMaze_FaceCheck, &pos);
        face = Hu3DGridHitListNext(&MgHitList);
        while (face != NULL) {
            height = HuFaceHeightGet(x, y, z, (s16 (*)[3]) mesh, face);
            if (best < height) {
                best = height;
                hit->dist[i] = height;
                hit->type[i] = *face & 0x3FFF;
            }
            face = Hu3DGridHitListNext(&MgHitList);
        }
        if (best == -10000.0f) {
            misses++;
        }
    }
    x = hit->pos.x;
    y = hit->pos.y;
    z = hit->pos.z;
    best = hit->dist[8] = -10000.0f;
    hit->type[8] = 0xFFFF;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    Hu3DGridHitCheck(bumperBallMaze_StageObj->model[0], &MgHitList, bumperBallMaze_FaceCheck, &pos);
    face = Hu3DGridHitListNext(&MgHitList);
    while (face != NULL) {
        height = HuFaceHeightGet(x, y, z, (s16 (*)[3]) mesh, face);
        if (best < height) {
            best = height;
            hit->dist[8] = height;
            hit->type[8] = *face & 0x3FFF;
        }
        face = Hu3DGridHitListNext(&MgHitList);
    }
    if (best == -10000.0f) {
        misses++;
    }
    return misses;
}

s32 bumperBallMaze_FaceInCheck(Vec *pos, s16 *indices, VtxPos *verts);

void bumperBallMaze_FaceCheck(s32 modelNo, s16 *face, VtxPos *verts, Vec *pos) {
    bumperBallMaze_FaceInCheck(pos, face - 1, verts);
}

f32 HuTriSideXZ(f32 x, f32 z, s16 *a, s16 *b);

// 1 when the point lies inside the face, seen from above.
s32 bumperBallMaze_FaceInCheck(Vec *pos, s16 *indices, VtxPos *verts) {
    f32 x = pos->x;
    f32 z = pos->z;
    s32 count = ((u16)*indices >> 14) + 2;
    VtxPos *vtx1;
    VtxPos *vtx2;
    s32 next;
    s32 i;

    indices++;

    if (HuTriSideXZ(x, z, &verts[indices[0]], &verts[indices[1]]) > 0.0f) {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            vtx1 = &verts[indices[i]];
            vtx2 = &verts[indices[next]];
            if (HuTriSideXZ(x, z, vtx1, vtx2) < 0.0f) {
                return 0;
            }
        }
    } else {
        for (i = 1; i < count; i++) {
            next = (i + 1) % count;
            vtx1 = &verts[indices[i]];
            vtx2 = &verts[indices[next]];
            if (HuTriSideXZ(x, z, vtx1, vtx2) > 0.0f) {
                return 0;
            }
        }
    }
    return 1;
}

s32 bumperBallMaze_PlayerAliveCheck(void) {
    return *(u16 *) bumperBallMaze_PlayerObj[0]->data != 3;
}

typedef struct { u16 timeSpr[7]; u16 recordSpr[7]; u16 time; u16 record; } TimerInitWork;
void espSpeedSet(u16 spriteId, f32 rot);
void bumperBallMaze_TimeSprSet(u16 time, u16 *spr);

void bumperBallMaze_TimerMain(omObjData *arg0);
// Creates the sprites of the time and the record.
void bumperBallMaze_TimerInit(omObjData *obj) {
    TimerInitWork *work;
    s32 i;
    s16 recordX;
    s16 timeX;

    obj->data = HuMemAllocTag(sizeof(TimerInitWork), 0x7918);
    work = obj->data;
    work->record = GWMgRecordGet(bumperBallMaze_MazeNo + 5);
    work->time = 0;
    obj->work[0] = obj->work[1] = 0;
    timeX = bumperBallMaze_TimeSprPos[bumperBallMaze_MazeNo].x;
    recordX = bumperBallMaze_RecordSprPos[bumperBallMaze_MazeNo].x;
    for (i = 0; i < 7; i++) {
        work->timeSpr[i] = InitEspriteSlot(bumperBallMaze_TimeAnim, 0, 1);
        SetBasicSpritePos(work->timeSpr[i], timeX, bumperBallMaze_TimeSprPos[bumperBallMaze_MazeNo].y);
        espSpeedSet(work->timeSpr[i], 0.0f);
        work->recordSpr[i] = InitEspriteSlot(bumperBallMaze_RecordAnim, 0, 1);
        SetBasicSpritePos(work->recordSpr[i], recordX, bumperBallMaze_RecordSprPos[bumperBallMaze_MazeNo].y);
        espSpeedSet(work->recordSpr[i], 0.0f);
        if (i == 0) {
            timeX += 8;
            recordX += 8;
        } else {
            timeX += 12;
            recordX += 12;
        }
    }
    espAnimFrameSet(work->timeSpr[1], 10, 0);
    espAnimFrameSet(work->timeSpr[4], 11, 0);
    espAnimFrameSet(work->recordSpr[1], 10, 0);
    espAnimFrameSet(work->recordSpr[4], 11, 0);
    bumperBallMaze_TimeSprSet(work->record, work->recordSpr);
    bumperBallMaze_TimeSprSet(work->time, work->timeSpr);
    obj->func_ptr = bumperBallMaze_TimerMain;
}

typedef struct {
    /* 0x00 */ char pad_00[28];
    /* 0x1C */ u16 time;
} TimerWork;

void bumperBallMaze_TimerMain(omObjData *obj) {
    TimerWork *work;

    work = obj->data;
    if (obj->work[0] == 1) {
        work->time = (u16) (work->time + 2);
        bumperBallMaze_TimeSprSet(work->time, (u16 *) work);
    }
}

typedef struct {
    /* 0x00 */ char pad_00[80];
    /* 0x50 */ void *data;
} TimerObj;

u16 bumperBallMaze_TimeGet(void) {
    return ((TimerWork *) ((TimerObj *) bumperBallMaze_TimerObj)->data)->time;
}

// Shows a time as minutes, seconds and hundredths.
void bumperBallMaze_TimeSprSet(u16 time, u16 *spr) {
    u16 value;
    u16 digit;

    digit = time / 3600;
    espAnimFrameSet(*spr, digit, 0);
    spr += 2;
    time %= 3600;
    value = time / 60;
    digit = value / 10;
    espAnimFrameSet(*spr, digit, 0);
    spr++;
    digit = value % 10;
    espAnimFrameSet(*spr, digit, 0);
    spr += 2;
    time %= 60;
    value = time * 1.6666666f;
    digit = value / 10;
    espAnimFrameSet(*spr, digit, 0);
    digit = value % 10;
    espAnimFrameSet(spr[1], digit, 0);
}

typedef struct { char pad_00[0x1C]; u16 time; u16 record; } RecordWork;
void GWMgRecordSet(s16 index, u16 value);

void bumperBallMaze_RecordCheck(void) {
    RecordWork *work = bumperBallMaze_TimerObj->data;

    if (work->record > work->time) {
        work->record = work->time;
        GWMgRecordSet(bumperBallMaze_MazeNo + 5, work->record);
        bumperBallMaze_NewRecordF = 1;
    }
}

// Moves a falling ball away from the floor, so that it does not fall through the edge.
void bumperBallMaze_LedgeClear(omObjData *obj) {
    FloorHit hit;
    u16 tries;
    u16 misses;
    u16 i;
    u16 dir;
    f32 angle;
    f32 dx;
    f32 dz;

    tries = 0;
    do {
        hit.pos.x = obj->trans.x;
        hit.pos.y = obj->trans.y + -100.0f;
        hit.pos.z = obj->trans.z;
        bumperBallMaze_FloorHitCheck(&hit);
        misses = 0;
        for (i = 0; i < 8; i++) {
            if (hit.dist[i] == -10000.0f) {
                misses++;
            } else {
                dir = (i + 4) & 7;
                angle = dir * 45.0f;
                dx = sindf(angle) * 5.0f;
                dz = cosdf(angle) * 5.0f;
                obj->trans.x += dx;
                obj->trans.z += dz;
            }
        }
    } while (misses != 8 && ++tries < 4);
}

// 10 coins and one more for each second that is left.
void bumperBallMaze_CoinAdd(u16 playerNo) {
    u16 frames = 3600 - bumperBallMaze_TimeGet();
    u16 seconds = frames / 60;

    if (frames % 60 != 0) {
        seconds++;
    }
    GwPlayer[playerNo].coins_mg += seconds + 10;
}
