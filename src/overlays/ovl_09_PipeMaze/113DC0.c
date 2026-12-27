// Pipe Maze: one player drops a treasure chest into one of four pipes. It falls through the maze of pipes to one of
// the four players below, who gets the coins.

#include "common.h"
#include "113DC0.h"

// 1 = the chest has arrived.
s8 pipeMaze_GoalF = 0;
s16 pipeMaze_PlayerNum = 0;
s32 pipeMaze_PipeNum = 0;
s32 pipeMaze_BridgeModelNum = 0;
// 0 = the camera moves up, 1 = the player chooses a pipe, 2 = the chest falls, 3 = the chest is gone.
s32 pipeMaze_ChestState = 0;
s32 pipeMaze_BridgeNum = 0;
// Pipes that a computer player still moves to the right.
u8 pipeMaze_ComMoveNum = 0;
s8 pipeMaze_ComChoiceF = 0;
s32 pipeMaze_WinPlayer = -1;
// Place where the pipes bulge out, because the chest is inside.
f32 pipeMaze_BulgeX = 0.0f;
f32 pipeMaze_BulgeY = 0.0f;
f32 pipeMaze_BulgeZ = -970.0f;

// Ten patterns of eight rows. 1 = a pipe connects two columns.
u8 pipeMaze_BridgePattern[] = {
    1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0,
    1, 1, 0, 0, 1, 0, 1, 0, 0, 1, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 0, 1, 1, 1, 0, 0, 0, 1, 0,
    0, 0, 0, 1, 1, 1, 1, 0, 1, 0, 1, 0, 0, 1, 1, 0
};

s8 pipeMaze_MoveRightF = 0;
s8 pipeMaze_MoveLeftF = 0;
// The stick must go back to the middle before the next move.
s8 pipeMaze_StickCenterF = 0;
u8 pipeMaze_ComWait = 0;
// 1 = start message shown, 2 = timer shown, 4 = timer removed.
u8 pipeMaze_MesFlag = 0;
f32 pipeMaze_MoveSpeed = 90.0f;
// 1 = the computer player takes a wrong pipe, 2 = the right one, other = any.
s32 pipeMaze_ComType = 0;
s32 pipeMaze_PlayerOrder[] = { 0, 1, 2, 3 };

Vec pipeMaze_PlayerPosTbl[] = {
    { -900.0f, -200.0f, -800.0f },
    { -300.0f, -200.0f, -800.0f },
    { 300.0f, -200.0f, -800.0f },
    { 900.0f, -200.0f, -800.0f }
};

// x at which the chest comes out of the pipe.
f32 pipeMaze_GoalX = 0.0f;
f32 pipeMaze_ChestScale = 8.0f;
f32 pipeMaze_FallSpeed = 0.0f;
// -1 = left, 0 = down, 1 = right.
s8 pipeMaze_ChestDir = 0;
// Sounds that were played: 1 = drop, 2 = into the pipe, 4 = out of the pipe.
u8 pipeMaze_FallSeF = 0;
s8 pipeMaze_ChestDirOld = 0;
u32 pipeMaze_GoalTime = 0;
u32 pipeMaze_StartTime = 0;
u32 pipeMaze_ResultTime = 0;
// Counts down from a high number, but nothing depends on it.
s32 pipeMaze_PlayTime = 0x40000000;
s32 pipeMaze_ExitTime = 0;
u32 pipeMaze_WinTime = 0;
// 1 = music started, 2 = WinTime counts.
u8 pipeMaze_ResultFlag = 0;

// Starts the overlay: sets up the systems and creates the objects.
void pipeMaze_OvlEntry(void) {
    Hu3DAnimInit(32);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 160);
    pipeMaze_GameState = 0;
    pipeMaze_CameraInit();
    pipeMaze_PlayerNum = 0;
    pipeMaze_PlayerCreate();
    pipeMaze_TreasureCreate();
    pipeMaze_StageCreate();
    SetFadeInTypeAndTime(0, 16);
}

// Sets up the camera.
void pipeMaze_CameraInit(void) {
    s16 cameraNo;
    
    omCameraInit(1);
    cameraNo = omCameraViewAdd();
    ScissorSet(cameraNo, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(cameraNo, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(cameraNo, 36.0f, 80.0f, 8000.0f);
}

// Does nothing.
void pipeMaze_Dummy(void) {
}

// 0 = empty, 1 = pipe that connects two columns, 2 = upright pipe, 4 = the chest was here.
extern u8 pipeMaze_Maze[][7];

// Chooses one random pattern for each of the three gaps between the pipes.
void pipeMaze_MazeCreate(void) {
    s32 pattern;
    s32 i;

    pattern = rand8() * 10 >> 8;
    for (i = 0; i < 8; i++) {
        pipeMaze_Maze[i * 2 + 1][1] = pipeMaze_BridgePattern[pattern * 8 + i];
    }
    pattern = rand8() * 10 >> 8;
    for (i = 0; i < 8; i++) {
        pipeMaze_Maze[i * 2 + 2][3] = pipeMaze_BridgePattern[pattern * 8 + i];
    }
    pattern = rand8() * 10 >> 8;
    for (i = 0; i < 8; i++) {
        pipeMaze_Maze[i * 2 + 1][5] = pipeMaze_BridgePattern[pattern * 8 + i];
    }
    for (i = 0; i < 16; i++) {
        pipeMaze_Maze[i][0] = pipeMaze_Maze[i][2] = pipeMaze_Maze[i][4] = pipeMaze_Maze[i][6] = 2;
    }
}

extern omObjData *MgFloorObjs[];
void pipeMaze_PipeInit(omObjData *arg0);

void pipeMaze_StageInit(omObjData* arg0);
void pipeMaze_BridgeInit(omObjData* arg0);
// Creates the objects of the stage and makes the maze.
void pipeMaze_StageCreate(void) {
    s32 num;
    s32 i;
    s32 j;

    MgFloorObjNum = 0;
    MgFloorObjs[MgFloorObjNum++] = (s32) omAddObj(3, 1, 0, -1, pipeMaze_StageInit);
    for (i = 0; i < 4; i++) {
        omAddObj(3, 1, 0, -1, pipeMaze_PipeInit);
    }
    pipeMaze_MazeCreate();
    for (i = 0, num = 0; i < 16; i++) {
        for (j = 0; j < 7; j++) {
            if (pipeMaze_Maze[i][j] == 1) {
                omAddObj(3, 1, 0, -1, pipeMaze_BridgeInit);
                pipeMaze_BridgeColumn[num] = j;
                pipeMaze_BridgeRow[num] = i;
                num++;
            }
        }
    }
}

// Loads the models of the stage.
void pipeMaze_StageInit(omObjData* obj) {
    obj->func_ptr = &pipeMaze_Main;
    obj->trans.x = obj->trans.y = obj->trans.z = 0;
    obj->model[0] = ModelRead(0x1B0000, 0x299);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Center.x = 0.0f;
    Center.y = 200.0f;
    Center.z = -200.0f;
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 2500.0f;
    pipeMaze_Dummy();
}

extern s16 pipeMaze_PipeModel[];

// Loads a pipe. Its vertices are copied, because the maze sets the length of each pipe.
void pipeMaze_PipeInit(omObjData *obj) {
    f32 posXTbl[4] = { -900.0f, -300.0f, 300.0f, 900.0f };

    pipeMaze_PipeModel[pipeMaze_PipeNum] = obj->model[0] = ModelRead(0x1B0003, 0x289);
    obj->func_ptr = NULL;
    obj->trans.x = posXTbl[pipeMaze_PipeNum];
    obj->trans.y = 3400.0f;
    obj->trans.z = -970.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelVtxBufferCopy(pipeMaze_PipeModel[pipeMaze_PipeNum]);
    Hu3DModelDynamicFree(pipeMaze_PipeModel[pipeMaze_PipeNum]);
    pipeMaze_PipeNum++;
}

// Loads a bridge between two pipes.
void pipeMaze_BridgeInit(omObjData* obj) {
    u16 modelNo;
    f32 centerX = 0;
    f32 baseY = 800.0f;

    switch (pipeMaze_BridgeColumn[pipeMaze_BridgeNum]) {
    case 1:
        obj->trans.x = centerX - 600.0f;
        break;
    case 3:
        obj->trans.x = centerX;
        break;
    case 5:
        obj->trans.x = centerX + 600.0f;
        break;
    default:
        return;
    }
    
    obj->trans.y = baseY + ((14 - pipeMaze_BridgeRow[pipeMaze_BridgeNum]) * 400.0f);
    pipeMaze_BridgeNum++;
    obj->trans.z = -960.0f;
    obj->func_ptr = NULL;
    modelNo = ModelRead(0x1B0001, 0x289);
    pipeMaze_BridgeModel[pipeMaze_BridgeModelNum] = obj->model[0] = modelNo;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelVtxBufferCopy(pipeMaze_BridgeModel[pipeMaze_BridgeModelNum]);
    Hu3DModelDynamicFree(pipeMaze_BridgeModel[pipeMaze_BridgeModelNum]);
    pipeMaze_BridgeModelNum++;
}

typedef struct { s16 x; s16 y; s16 z; char pad_06[0xA]; } PipeVtx;
typedef struct { char pad_00[0x4A]; s16 minX; s16 minY; s16 minZ; s16 maxX; s16 maxY; s16 maxZ; } PipeBox;
// The start of an HmfData.
typedef struct { char pad_00[4]; PipeVtx *src; PipeVtx *dst[2]; char pad_10[0x62]; s16 count; char pad_74[0xC]; PipeBox *box; } PipeMesh;

// Moves the vertices of a pipe near the chest outwards. type 0 = upright pipe, 1 = connecting pipe, -1 = normal shape.
void pipeMaze_PipeBulgeSet(s16 modelNo, s16 type) {
    PipeMesh *mesh = (PipeMesh *) HmfModelData[modelNo].hmf;
    f32 x = pipeMaze_BulgeX - HmfModelData[modelNo].posX;
    f32 y = pipeMaze_BulgeY - HmfModelData[modelNo].posY;
    f32 z = pipeMaze_BulgeZ - HmfModelData[modelNo].posZ;
    PipeBox *box = mesh->box;
    PipeVtx *src;
    PipeVtx *dst;
    s16 i;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 wave;

    if (x < box->minX || box->maxX < x || y < box->minY || box->maxY < y) {
        type = -1;
    }
    src = mesh->src;
    dst = mesh->dst[Hu3DBufNo];
    if (type == -1) {
        for (i = 0; i < mesh->count; i++) {
            dst->x = src->x;
            dst->y = src->y;
            src++;
            dst++;
        }
    } else {
        for (i = 0; i < mesh->count; i++) {
            dx = x - src->x;
            dy = y - src->y;
            dz = z - src->z;
            dist = kmc_sqrtf(dx * dx + dy * dy + dz * dz);
            if (dist < 256.0f) {
                if (type == 0) {
                    wave = cosdf(atan2df(256.0f, dx));
                    dist = (256.0f - dist) * -wave;
                    dst->x = src->x + dist;
                } else {
                    wave = cosdf(atan2df(256.0f, dy));
                    dist = (256.0f - dist) * -wave;
                    dst->y = src->y + dist;
                }
            } else {
                dst->x = src->x;
                dst->y = src->y;
            }
            src++;
            dst++;
        }
    }
}

void pipeMaze_TreasureCreate(void) {
    omObjData* obj;

    MgObjNum = 0;
    pipeMaze_TreasureObj = MgModelObjCreate(1, 0x289, 0x289, 0x289, 1);
    MgModelObjDataInit();
    obj = omAddObj(1, 8, 0, -1, &pipeMaze_TreasureInit);
    MgObjs[MgObjNum++] = obj;
    omSetStatBit(obj, 0xA0);
}

void MgModelObjPosSet(omObjData *, f32, f32, f32);
void MgModelObjScaleSet(omObjData *obj, f32 x, f32 y, f32 z);
extern omObjData *pipeMaze_GhostObj;

void pipeMaze_TreasureMain(omObjData *arg0);
void pipeMaze_GhostInit(omObjData *arg0);
// Loads the treasure and its see-through copies.
void pipeMaze_TreasureInit(omObjData *obj) {
    u16 flags = 0x289;
    s32 alpha;
    s32 i;

    pipeMaze_TreasureObj->trans.x = obj->trans.x = pipeMaze_BulgeX = -900.0f;
    pipeMaze_TreasureObj->trans.y = obj->trans.y = pipeMaze_BulgeY = 7200.0f;
    pipeMaze_TreasureObj->trans.z = obj->trans.z = -965.0f;
    MgModelObjPosSet(pipeMaze_TreasureObj, pipeMaze_TreasureObj->trans.x, pipeMaze_TreasureObj->trans.y, pipeMaze_TreasureObj->trans.z);
    MgModelObjScaleSet(pipeMaze_TreasureObj, 2.0f, 2.0f, 2.0f);
    obj->func_ptr = pipeMaze_TreasureMain;
    for (i = 0, alpha = 64; i < 8; i++, alpha += 40) {
        if (i == 0) {
            obj->model[0] = LoadFormFile(0x35, flags);
        } else {
            obj->model[i] = Hu3DModelLink(obj->model[0]);
        }
        Hu3DModelColorChangeInit(obj->model[i]);
        Hu3DModelTPLvlSet(obj->model[i], alpha);
        Hu3DModelAttrChange(obj->model[i], 4, 4);
        Hu3DMotionAttrChange(obj->model[i], 1, 1);
        Hu3DModelScaleSet(obj->model[i], 2.0f, 2.0f, 2.0f);
    }
    pipeMaze_GhostObj = omAddObj(5, 0, 0, -1, pipeMaze_GhostInit);
}

void pipeMaze_TreasureMove(omObjData *arg0, s32 arg1);
void pipeMaze_ComPipeChoose(void);
void pipeMaze_TreasureFall(omObjData *arg0);
s16 pipeMaze_GhostCreate(s16 arg0, f32 arg1, f32 arg2, f32 arg3, u16 arg4);
extern u8 omAllPauseF;
// Frames used to choose. 900 is the limit.
extern s32 pipeMaze_ChoiceTime;

// Player who drops the chest.
extern s32 pipeMaze_SinglePlayer;
extern f32 pipeMaze_MoveStartX;
extern u16 ContBtn[4];
// The player moves the chest over the pipes and drops it with A, or it drops when the time is over.
void pipeMaze_TreasureMain(omObjData *obj) {
    s16 stick = 0;
    s32 btnOld;
    s32 time;

    pipeMaze_TreasureObj->trans.x = obj->trans.x;
    // Original quirk: y is copied twice and z is not copied.
    pipeMaze_TreasureObj->trans.y = obj->trans.y;
    // Original quirk: y is copied twice and z is not copied.
    pipeMaze_TreasureObj->trans.y = obj->trans.y;
    btnOld = 0;
    if (!(GwPlayer[pipeMaze_SinglePlayer].flags & 1)) {
        stick = ContStkX[GwPlayer[pipeMaze_SinglePlayer].port];
    }
    switch (pipeMaze_ChestState) {
        case 1:
            if (!(pipeMaze_MesFlag & 1)) {
                GMesCreate(0);
                pipeMaze_MesFlag |= 1;
            }
            if ((pipeMaze_MesFlag & 1) && (GMesStatAllGet() == 0 || (GMesStatAllGet() & 2)) && !(pipeMaze_MesFlag & 2)) {
                GMesCreate(8, 30, 160, 32);
                pipeMaze_MesFlag |= 2;
            }
            if (pipeMaze_MesFlag & 2) {
                time = 900 - pipeMaze_ChoiceTime;
                GMesTimerValueSet(time / 30);
                if (omPauseChk() + omAllPauseF == 0) {
                    pipeMaze_ChoiceTime++;
                }
                if (omPauseChk() + omAllPauseF == 0) {
                    switch (GwPlayer[pipeMaze_SinglePlayer].flags & 1) {
                        case 0:
                            if (stick >= 0) {
                                if (stick <= 0) {
                                    pipeMaze_StickCenterF = 1;
                                }
                            }
                            if (stick >= 0 && (stick > 0 && pipeMaze_StickCenterF != 0 && pipeMaze_MoveLeftF == 0 && pipeMaze_MoveRightF == 0 && obj->trans.x >= -900.0f && obj->trans.x < 900.0f)) {
                                pipeMaze_MoveStartX = obj->trans.x;
                                pipeMaze_MoveRightF = 1;
                                pipeMaze_BulgeX += 600.0f;
                                pipeMaze_StickCenterF = 0;
                                PlaySound(0x21B);
                            }
                            else if (stick < 0 && pipeMaze_StickCenterF != 0 && pipeMaze_MoveRightF == 0 && pipeMaze_MoveLeftF == 0 && obj->trans.x > -900.0f && obj->trans.x <= 900.0f) {
                                pipeMaze_MoveStartX = obj->trans.x;
                                pipeMaze_MoveLeftF = 1;
                                pipeMaze_BulgeX -= 600.0f;
                                pipeMaze_StickCenterF = 0;
                                PlaySound(0x21B);
                            }
                            if (pipeMaze_MoveRightF == 1) {
                                pipeMaze_TreasureMove(obj, 0);
                            }
                            if (pipeMaze_MoveLeftF == 1) {
                                pipeMaze_TreasureMove(obj, 1);
                            }
                            if ((pipeMaze_MesFlag & 2) && pipeMaze_MoveLeftF == 0 && pipeMaze_MoveRightF == 0) {
                                stick = ContBtn[GwPlayer[pipeMaze_SinglePlayer].port] & ~btnOld;
                                if (omPauseChk() + omAllPauseF == 0) {
                                    if (time <= 0 || ((stick & 0x8000) && Center.y >= 6800.0f)) {
                                        pipeMaze_ChestState = 2;
                                    }
                                }
                            }
                            break;
                        case 1:
                            pipeMaze_ComWait++;
                            if (pipeMaze_ComWait >= 15) {
                                pipeMaze_ComWait = 0;
                                if (pipeMaze_ComChoiceF == 0) {
                                    pipeMaze_ComPipeChoose();
                                }
                                if (pipeMaze_ComMoveNum == 0) {
                                    pipeMaze_ChestState = 2;
                                } else if (pipeMaze_MoveRightF == 0) {
                                    pipeMaze_MoveStartX = obj->trans.x;
                                    pipeMaze_MoveRightF = 1;
                                    pipeMaze_BulgeX += 600.0f;
                                    pipeMaze_ComMoveNum--;
                                    pipeMaze_ComChoiceF = 1;
                                    PlaySound(0x21B);
                                }
                            }
                            if (pipeMaze_MoveRightF == 1) {
                                pipeMaze_TreasureMove(obj, 0);
                            }
                            break;
                    }
                }
            }
            break;
        case 2:
            if (!(pipeMaze_MesFlag & 4)) {
                GMesTimerEnd();
                pipeMaze_MesFlag |= 4;
            }
            pipeMaze_TreasureFall(obj);
            if (obj->trans.y > 2570.0f || (obj->trans.y > 200.0f && obj->trans.y < 340.0f)) {
                Hu3DModelScaleSet(pipeMaze_GhostCreate(0, obj->trans.x, obj->trans.y, obj->trans.z, 1), obj->scale.x, obj->scale.y, obj->scale.z);
            }
            if (Center.y > 200.0f && obj->trans.y <= Center.y) {
                Center.y = obj->trans.y;
            } else if (Center.y <= 200.0f) {
                if (obj->scale.x == 0.0f) {
                    pipeMaze_ChestState = 3;
                }
                Center.y = 200.0f;
            }
            break;
    }
    pipeMaze_TreasureObj->trans.x = obj->trans.x;
    pipeMaze_TreasureObj->trans.y = obj->trans.y;
    pipeMaze_TreasureObj->trans.y = obj->trans.y;
    MgModelObjPosSet(pipeMaze_TreasureObj, pipeMaze_TreasureObj->trans.x, pipeMaze_TreasureObj->trans.y, pipeMaze_TreasureObj->trans.z);
}

// Moves the chest to the next pipe. dir 0 = right, 1 = left.
void pipeMaze_TreasureMove(omObjData *obj, s32 dir) {
    pipeMaze_GhostCreate(0, obj->trans.x, obj->trans.y, obj->trans.z, 1);
    if (dir == 0) {
        obj->trans.x += pipeMaze_MoveSpeed;
    } else if (dir == 1) {
        obj->trans.x -= pipeMaze_MoveSpeed;
    }
    if (pipeMaze_MoveSpeed > 1.0f) {
        pipeMaze_MoveSpeed -= 1.0f;
    }
    if (dir == 0 && obj->trans.x - pipeMaze_MoveStartX >= 600.0f) {
        pipeMaze_MoveRightF = 0;
        obj->trans.x = pipeMaze_MoveStartX + 600.0f;
        pipeMaze_MoveSpeed = 90.0f;
    } else if (dir == 1 && obj->trans.x - pipeMaze_MoveStartX <= -600.0f) {
        pipeMaze_MoveLeftF = 0;
        obj->trans.x = pipeMaze_MoveStartX - 600.0f;
        pipeMaze_MoveSpeed = 90.0f;
    }
    if (dir == 0 && obj->trans.x < -900.0f) {
        obj->trans.x = -900.0f;
    } else if (dir == 1 && obj->trans.x > 900.0f) {
        obj->trans.x = 900.0f;
    }
}

// A computer player chooses the wrong pipe, the right one or any.
void pipeMaze_ComPipeChoose(void) {
    switch (pipeMaze_ComType) {
    case 1:
        pipeMaze_ComPipeWrong();
        return;
    case 2:
        pipeMaze_ComPipeRight();
        return;
    default:
        pipeMaze_ComPipeRandom();
        return;
    }
}

// Maze, one row earlier.
extern u8 pipeMaze_MazePrev[][7];

// x of the player who drops the chest.
extern f32 pipeMaze_SinglePlayerX;
// Follows the maze from the own place up to find the right pipe.
void pipeMaze_ComPipeRight(void) {
    s32 col;
    s32 row;

    col = 0;
    if (pipeMaze_SinglePlayerX == -900.0f) {
        col = 0;
    } else if (pipeMaze_SinglePlayerX == -300.0f) {
        col = 2;
    } else if (pipeMaze_SinglePlayerX == 300.0f) {
        col = 4;
    } else if (pipeMaze_SinglePlayerX == 900.0f) {
        col = 6;
    }
    for (row = 15; row > 0; row--) {
        if (col == 0) {
            if (pipeMaze_MazePrev[row][col + 1] == 1) {
                col = 2;
            }
        } else if (col == 6) {
            if (pipeMaze_MazePrev[row][col - 1] == 1) {
                col = 4;
            }
        } else if (pipeMaze_MazePrev[row][col + 1] == 1) {
            col += 2;
        } else if (pipeMaze_MazePrev[row][col - 1] == 1) {
            col -= 2;
        }
    }
    pipeMaze_ComMoveNum = col / 2;
}

// The pipe after the right one.
void pipeMaze_ComPipeWrong(void) {
    pipeMaze_ComPipeRight();
    pipeMaze_ComMoveNum++;
    if (pipeMaze_ComMoveNum >= 4) {
        pipeMaze_ComMoveNum = 0;
    }
}

void pipeMaze_ComPipeRandom(void) {
    pipeMaze_ComMoveNum = rand8() >> 6;
}

void pipeMaze_PlayerInit(omObjData *arg0);

// Creates the players and decides how good a computer player is.
void pipeMaze_PlayerCreate(void) {
    s32 i;

    MgPlayerNum = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            pipeMaze_SinglePlayer = i;
        }
        if (GwPlayer[pipeMaze_SinglePlayer].flags & 1) {
            if (GwPlayer[pipeMaze_SinglePlayer].cpu_difficulty == 0) {
                if (((rand8() & 0xFF) * 4 >> 8) == 0) {
                    pipeMaze_ComType = 2;
                } else {
                    pipeMaze_ComType = 1;
                }
            } else if (GwPlayer[pipeMaze_SinglePlayer].cpu_difficulty == 1) {
                if (((rand8() & 0xFF) * 2 >> 8) == 0) {
                    pipeMaze_ComType = 2;
                } else {
                    pipeMaze_ComType = 1;
                }
            } else if (GwPlayer[pipeMaze_SinglePlayer].cpu_difficulty == 2) {
                if (((rand8() & 0xFF) * 10 >> 8) < 8) {
                    pipeMaze_ComType = 2;
                } else {
                    pipeMaze_ComType = 1;
                }
            } else if (GwPlayer[pipeMaze_SinglePlayer].cpu_difficulty == 3) {
                if (((rand8() & 0xFF) * 255 >> 8) < 254) {
                    pipeMaze_ComType = 2;
                } else {
                    pipeMaze_ComType = 1;
                }
            }
        }
        MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 1, 5, -1, pipeMaze_PlayerInit);
    }
}

typedef struct { char pad_00[0x56]; u8 padNo; char pad_57[1]; u8 playerNo; char pad_59[0x67]; u16 unk_C0; char pad_C2[0x16]; void *motData; char pad_DC[0xC]; } PlayerWork;
// Set, but never read.
extern u8 pipeMaze_PadNo;
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);

// Loads the character with the motions and sets the start values.
void pipeMaze_PlayerInit(omObjData *obj) {
    PlayerWork *work;
    s32 dir;
    s8 charNo;
    s16 motion;
    u32 frames;

    obj->data = HuMemAllocTag(sizeof(PlayerWork), 0x7918);
    memset(obj->data, 0, sizeof(PlayerWork));
    work = obj->data;
    work->motData = HuMemAllocTag(obj->mtncnt * sizeof(PlayerWork), 0x7918);
    memset(work->motData, 0, obj->mtncnt * sizeof(PlayerWork));
    work->playerNo = pipeMaze_PlayerNum;
    pipeMaze_PadNo = work->padNo = GwPlayer[pipeMaze_PlayerOrder[pipeMaze_PlayerNum]].port;
    charNo = GwPlayer[pipeMaze_PlayerOrder[pipeMaze_PlayerNum]].character;
    dir = CharFileNoTbl[charNo].motionDir;
    obj->model[0] = LoadFormFile(dir | CharFileNoTbl[charNo].model[0], 0x2D9);
    obj->scale.x = obj->scale.y = obj->scale.z = 1.8f;
    obj->rot.y = 0.0f;
    obj->rot.x = obj->rot.z = obj->rot.y;
    obj->func_ptr = NULL;
    obj->trans.x = pipeMaze_PlayerPosTbl[pipeMaze_PlayerNum].x;
    obj->trans.y = pipeMaze_PlayerPosTbl[pipeMaze_PlayerNum].y;
    obj->trans.z = pipeMaze_PlayerPosTbl[pipeMaze_PlayerNum].z;
    if (GwPlayer[pipeMaze_PlayerNum].group == 0) {
        pipeMaze_SinglePlayerX = obj->trans.x;
    }
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    work->unk_C0 = 0xFFFF;
    MgPlayerMotionRegister(obj, 0, dir, 1, 0);
    MgPlayerMotionRegister(obj, 0xD, dir | 0x38, 1, 0x78);
    MgPlayerMotionRegister(obj, 0xE, dir | 0x3C, 1, 0x78);
    motion = Hu3DModelMotionGet(obj->motion[0] & 0x3FFF);
    frames = Hu3DModelMotionMaxTimeGet(obj->motion[0] & 0x3FFF) / 5.0f;
    Hu3DMotionShiftSet(obj->model[0], motion, 0, frames, 2);
    MgPlayerMotionSet(obj, 0);
    MgPlayerMotionUpdate(obj);
    pipeMaze_PlayerNum++;
}

extern f32 pipeMaze_ChestX;
s32 MgModelObjTargetSet(omObjData *, f32, f32, f32);
s32 MgModelObjStateSet(omObjData *, s32);
s32 MgModelObjStateGet(omObjData *);
void HuAudFXVolSet(s16 channel, s8 vol);
extern s32 pipeMaze_ChestRow;
extern s32 pipeMaze_ChestColumn;

// Moves the chest through the maze, one step per frame.
void pipeMaze_TreasureFall(omObjData *obj) {
    s32 i;
    s32 j;
    s32 count;
    f32 step;
    HmfModel *model;

    if (obj->trans.y >= 6100.0f) {
        pipeMaze_ChestRow = 0;
    } else if (obj->trans.y >= 5700.0f) {
        pipeMaze_ChestRow = 1;
    } else if (obj->trans.y >= 5300.0f) {
        pipeMaze_ChestRow = 2;
    } else if (obj->trans.y >= 4900.0f) {
        pipeMaze_ChestRow = 3;
    } else if (obj->trans.y >= 4500.0f) {
        pipeMaze_ChestRow = 4;
    } else if (obj->trans.y >= 4100.0f) {
        pipeMaze_ChestRow = 5;
    } else if (obj->trans.y >= 3700.0f) {
        pipeMaze_ChestRow = 6;
    } else if (obj->trans.y >= 3300.0f) {
        pipeMaze_ChestRow = 7;
    } else if (obj->trans.y >= 2900.0f) {
        pipeMaze_ChestRow = 8;
    } else if (obj->trans.y >= 2500.0f) {
        pipeMaze_ChestRow = 9;
    } else if (obj->trans.y >= 2100.0f) {
        pipeMaze_ChestRow = 10;
    } else if (obj->trans.y >= 1700.0f) {
        pipeMaze_ChestRow = 11;
    } else if (obj->trans.y >= 1300.0f) {
        pipeMaze_ChestRow = 12;
    } else if (obj->trans.y >= 900.0f) {
        pipeMaze_ChestRow = 13;
    } else if (obj->trans.y >= 500.0f) {
        pipeMaze_ChestRow = 14;
    } else {
        pipeMaze_ChestRow = -1;
    }
    pipeMaze_ChestColumn = (obj->trans.x + 1050.0f) / 300.0f;
    pipeMaze_Maze[pipeMaze_ChestRow][pipeMaze_ChestColumn] = 4;
    pipeMaze_ChestScale = 2.0f;
    if (pipeMaze_ChestRow == 0) {
        // The do { } while (0) does nothing; the compiler gives other registers without it.
        do {
            pipeMaze_ChestScale = 1.925f;
        } while (0);
        obj->scale.x = obj->scale.y = obj->scale.z = pipeMaze_ChestScale;
        Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    } else if (pipeMaze_ChestRow == -1 && pipeMaze_ChestScale < 2.0f && obj->trans.y > -50.0f) {
        pipeMaze_ChestScale += 0.1f;
        obj->scale.x = obj->scale.y = obj->scale.z = pipeMaze_ChestScale;
        Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    }
    if (pipeMaze_Maze[pipeMaze_ChestRow][pipeMaze_ChestColumn - 1] == 1 && pipeMaze_ChestColumn != 0 && (s32) (obj->trans.y - 400.0) % 400 == 0) {
        pipeMaze_ChestDir = -1;
    } else if (pipeMaze_Maze[pipeMaze_ChestRow][pipeMaze_ChestColumn + 1] == 1 && pipeMaze_ChestColumn != 6 && (s32) (obj->trans.y - 400.0) % 400 == 0) {
        pipeMaze_ChestDir = 1;
    } else if (pipeMaze_Maze[pipeMaze_ChestRow + 1][pipeMaze_ChestColumn] == 2 && (s32) obj->trans.x % 300 == 0) {
        pipeMaze_ChestDir = 0;
    }
    if (pipeMaze_ChestRow == -1) {
        pipeMaze_ChestDir = 0;
    }
    if (pipeMaze_ChestDir != pipeMaze_ChestDirOld) {
        PlaySound(536);
    }
    pipeMaze_ChestDirOld = pipeMaze_ChestDir;
    count = 0;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 7; j++) {
            if (j & 1) {
                count += pipeMaze_Maze[i][j] != 0;
            }
        }
    }
    for (i = 0; i < count; i++) {
        pipeMaze_PipeBulgeSet(pipeMaze_BridgeModel[i], 1);
    }
    for (i = 0; i < 4; i++) {
        pipeMaze_PipeBulgeSet(pipeMaze_PipeModel[i], 0);
    }
    if (omPauseChk() + omAllPauseF == 0) {
        if (pipeMaze_ChestDir == -1) {
            obj->trans.x -= 30.0f;
            pipeMaze_BulgeX -= 30.0f;
        } else if (pipeMaze_ChestDir == 1) {
            obj->trans.x += 30.0f;
            pipeMaze_BulgeX += 30.0f;
        } else if (pipeMaze_ChestDir == 0 && obj->trans.y > -50.0f) {
            if (obj->trans.y > 6200.0f) {
                step = pipeMaze_FallSpeed + 20.0f;
                obj->trans.y -= step;
                pipeMaze_BulgeY -= step;
                pipeMaze_FallSpeed += 8.0f;
                if (obj->trans.y < 6200.0f) {
                    obj->trans.y = 6200.0f;
                }
                if (!(pipeMaze_FallSeF & 1)) {
                    HuAudFXVolSet(PlaySound(534), 127);
                    pipeMaze_FallSeF |= 1;
                }
            } else {
                obj->trans.y -= 20.0f;
                pipeMaze_BulgeY -= 20.0f;
                if (!(pipeMaze_FallSeF & 2)) {
                    HuAudFXVolSet(PlaySound(536), 127);
                    pipeMaze_FallSeF |= 2;
                }
            }
        }
        if (obj->trans.y < 6500.0f && obj->trans.y >= 500.0f) {
            obj->trans.z = -1170.0f;
        }
        if (pipeMaze_ChestRow == 14) {
            pipeMaze_GoalX = obj->trans.x;
        }
        if (obj->trans.y < 500.0f && !(pipeMaze_FallSeF & 4)) {
            HuAudFXVolSet(PlaySound(537), 127);
            pipeMaze_FallSeF |= 4;
        }
        if (obj->trans.y <= 250.0f) {
            obj->trans.y -= 20.0f;
            if (obj->trans.y <= 200.0f) {
                obj->trans.y = 200.0f;
            }
        }
        if (obj->trans.y == 200.0f) {
            model = &HmfModelData[obj->model[0]];
            model->motionSpeed = 1.0f;
            if (pipeMaze_GoalTime == 35) {
                pipeMaze_TreasureObj->trans.x = obj->trans.x;
                pipeMaze_TreasureObj->trans.y = obj->trans.y;
                pipeMaze_TreasureObj->trans.z = obj->trans.z;
                MgModelObjStateSet(pipeMaze_TreasureObj, 1);
                MgModelObjTargetSet(pipeMaze_TreasureObj, pipeMaze_GoalX, -150.0f, -800.0f);
            }
            if (pipeMaze_GoalTime >= 36 && MgModelObjStateGet(pipeMaze_TreasureObj) == 0) {
                pipeMaze_GoalF = 1;
            }
            for (i = 0; i < 8; i++) {
                Hu3DModelAttrChange(obj->model[i], 4, 4);
            }
            if (pipeMaze_GoalF == 1 && pipeMaze_GameState == 1) {
                pipeMaze_GameState = 2;
            }
            pipeMaze_GoalTime++;
        }
    }
    pipeMaze_TreasureObj->trans.x = obj->trans.x;
    pipeMaze_TreasureObj->trans.y = obj->trans.y;
    pipeMaze_TreasureObj->trans.z = obj->trans.z;
    MgModelObjPosSet(pipeMaze_TreasureObj, pipeMaze_TreasureObj->trans.x, pipeMaze_TreasureObj->trans.y, pipeMaze_TreasureObj->trans.z);
    pipeMaze_ChestX = obj->trans.x;
}

// Moves the camera up to the start of the pipes.
void pipeMaze_CameraMain(omObjData *obj, s32 time) {
    if (pipeMaze_GameState == 1) {
        if ((Center.y < 6800.0f) && (pipeMaze_ChestState == 0)) {
            Center.y += 150.0f;
            omSysPauseEnableFlag = 1;
        } else if ((Center.y >= 6800.0f) && (pipeMaze_ChestState == 0)) {
            pipeMaze_ChestState = 1;
            omSysPauseEnableFlag = 0;
        }
        if (pipeMaze_ChestState == 3) {
            pipeMaze_GameState = 2;
        }
    }
}

// Finds the winner from the place of the chest and starts the motions.
void pipeMaze_WinnerSet(void) {
    s32 i;

    if (pipeMaze_ChestX == -900.0f) {
        pipeMaze_WinPlayer = 0;
    } else if (pipeMaze_ChestX == -300.0f) {
        pipeMaze_WinPlayer = 1;
    } else if (pipeMaze_ChestX == 300.0f) {
        pipeMaze_WinPlayer = 2;
    } else if (pipeMaze_ChestX == 900.0f) {
        pipeMaze_WinPlayer = 3;
    }
    for (i = 0; i < 4; i++) {
        MgPlayerObjs[i]->rot.y = 0.0f;
        if (i == pipeMaze_WinPlayer) {
            MgPlayerMotionSet(MgPlayerObjs[i], 0xD);
        } else {
            MgPlayerMotionSet(MgPlayerObjs[i], 0xE);
        }
        MgPlayerMotionUpdate(MgPlayerObjs[i]);
    }
}

void GMesPosSet(s16 arg0, f32 arg1, f32 arg2);
s16 HuAudFXStopId(s16 seId);

// Runs the phases of the minigame.
void pipeMaze_Main(omObjData *obj) {
    switch (pipeMaze_GameState) {
        case 0:
            if (pipeMaze_StartTime == 0) {
                PlayMusic(31);
            }
            if (pipeMaze_StartTime > 75.0) {
                pipeMaze_GameState = 1;
            }
            pipeMaze_CameraMain(obj, pipeMaze_StartTime);
            pipeMaze_StartTime++;
            break;
        case 1:
            pipeMaze_CameraMain(obj, pipeMaze_PlayTime);
            pipeMaze_PlayTime -= 2;
            break;
        case 2:
            if (pipeMaze_ResultTime == 0) {
                GMesCreate(2);
                HuAudSeqFadeOut(40);
            } else if (!(pipeMaze_ResultFlag & 1) && (GMesStatAllGet() == 0 || (GMesStatAllGet() & 2))) {
                if (_CheckFlag(FLAG_ISLAND) == 0) {
                    PlayMusic(51);
                }
                pipeMaze_ResultFlag |= 3;
            }
            if (pipeMaze_ResultFlag & 2) {
                pipeMaze_WinTime++;
            }
            if (pipeMaze_WinTime >= 3 && _CheckFlag(FLAG_ISLAND) == 0) {
                pipeMaze_WinnerSet();
            }
            if (pipeMaze_WinTime == 36) {
                if (_CheckFlag(FLAG_ISLAND) == 0) {
                    CharFXPlayPlayer(0x451, pipeMaze_PlayerOrder[pipeMaze_WinPlayer]);
                    GMesPosSet(GMesCreate(4, GwPlayer[pipeMaze_PlayerOrder[pipeMaze_WinPlayer]].character), 160.0f, 160.0f);
                } else if (pipeMaze_ChestX == -900.0f) {
                    pipeMaze_WinPlayer = 0;
                } else if (pipeMaze_ChestX == -300.0f) {
                    pipeMaze_WinPlayer = 1;
                } else if (pipeMaze_ChestX == 300.0f) {
                    pipeMaze_WinPlayer = 2;
                } else if (pipeMaze_ChestX == 900.0f) {
                    pipeMaze_WinPlayer = 3;
                }
            } else if (pipeMaze_WinTime == 93) {
                GwPlayer[pipeMaze_WinPlayer].coins_mg += 10;
                if (_CheckFlag(FLAG_ISLAND) == 0) {
                    InitFadeOut(0, 20);
                }
                pipeMaze_GameState = 3;
            }
            if (_CheckFlag(FLAG_ISLAND) != 0 && pipeMaze_WinTime >= 93) {
                InitFadeOut(0, 20);
            }
            pipeMaze_CameraMain(obj, pipeMaze_ResultTime);
            pipeMaze_ResultTime++;
            break;
        case 3:
            if (pipeMaze_ExitTime == 0) {
                HuAudFXStopId(534);
                HuAudFXStopId(536);
                HuAudFXStopId(537);
                HuAudFXStopId(252);
            }
            if (WipeStatGet() == 0) {
                omOvlReturnEx(1);
            }
            pipeMaze_ExitTime += 2;
            break;
    }
}

typedef struct {
    /* 0x00 */ char pad_00[28];
    /* 0x1C */ u16 model;
} GhostInitWork;
typedef struct {
    /* 0x00 */ char pad_00[640];
    /* 0x280 */ s8 mode;
} GhostInitMode;
void pipeMaze_GhostMain(omObjData *arg0);

// Creates 20 see-through chests that are left behind while the chest moves.
void pipeMaze_GhostInit(omObjData *obj) {
    s16 next;
    s16 i;
    u16 modelNo;
    GhostInitWork *ghost;
    GhostInitMode *modeWork;
    void *work;

    work = obj->data = HuMemAllocTag(0x294, 0x7918);
    i = 0;
    do {
        modelNo = LoadFormFile(0x35, 0x8D);
        ghost = work + (i << 5);
        ghost->model = modelNo;
        Hu3DModelColorChangeInit((s16) modelNo);
        Hu3DMotionAttrChange((s16) ghost->model, 1, 1);
        modeWork = work + i;
        Hu3DModelScaleSet((s16) ghost->model, 2.0f, 2.0f, 2.0f);
        next = i + 1;
        i = next;
        modeWork->mode = 0;
    } while (next < 0x14);
    obj->func_ptr = pipeMaze_GhostMain;
}

typedef struct { s16 unk_00; s16 cameraNo; s16 alpha; s16 unk_06; Vec pos; char pad_14[4]; f32 speed; u16 model; char pad_1E[2]; } Ghost;
// mode: 0 = free, 1 = stays in place, 2 = flies up and falls.
typedef struct { Ghost ghost[20]; u8 mode[20]; } GhostWork;

// Moves the see-through copies of the treasure and lets them fade.
void pipeMaze_GhostMain(omObjData *obj) {
    GhostWork *work = obj->data;
    Ghost *ghost;
    s16 model;
    s16 i;

    for (i = 0; i < 20; i++) {
        if (work->mode[i] != 0) {
            ghost = &work->ghost[i];
            model = ghost->model;
            switch (work->mode[i]) {
                case 1:
                    break;
                case 2:
                    ghost->pos.y += ghost->speed * 8.0f;
                    ghost->speed -= 0.5f;
                    Hu3DModelPosSet(model, ghost->pos.x, ghost->pos.y, ghost->pos.z);
                    break;
            }
            Hu3DModelTPLvlSet(model, ghost->alpha);
            ghost->alpha += 0x20;
            if (ghost->alpha > 0x100) {
                Hu3DModelAttrChange(model, 4, 4);
                work->mode[i] = 0;
            }
        }
    }
}

// Shows a see-through copy of the treasure.
s16 pipeMaze_GhostCreate(s16 cameraNo, f32 x, f32 y, f32 z, u16 mode) {
    GhostWork *work = pipeMaze_GhostObj->data;
    Ghost *ghost;
    s16 model;
    s16 i;

    for (i = 0; i < 20; i++) {
        if (work->mode[i] == 0) {
            break;
        }
    }
    if (i == 20) {
        return 0;
    }
    ghost = &work->ghost[i];
    model = ghost->model;
    ghost->pos.x = x;
    ghost->pos.y = y;
    ghost->pos.z = z;
    ghost->speed = 0.0f;
    ghost->alpha = 0;
    work->mode[i] = mode;
    ghost->cameraNo = cameraNo;
    Hu3DModelTPLvlSet(model, 0);
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelPosSet(model, x, y, z);
    Hu3DModelCameraSet(model, (s16) (1 << cameraNo));
    Hu3DModelScaleSet(model, 2.0f, 2.0f, 2.0f);
    return model;
}
