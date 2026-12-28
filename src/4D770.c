// Where players stand on a space, moves from space to space, turning, and small helpers of the board.

#include "common.h"
#include "engine/process.h"
#include "spaces.h"

// Data of the processes that change a vector
typedef struct MBVecMoveWork {
    /* 0x00 */ Vec3f start; // in the process with a speed: where it is now
    /* 0x0C */ Vec3f end;
    /* 0x18 */ Vec3f* out;
    /* 0x1C */ union {
        f32 speed;
        s32 time; // frames that are left
    } param;
} MBVecMoveWork; //sizeof 0x20

extern s8 ContStkY[];

Vec2f mbMasuPlayerOfsTbl[] = { { -60.0f, -60.0f }, { 60.0f, -60.0f }, { -60.0f, 60.0f }, { 60.0f, 60.0f } };
Vec2f mbMasuCornerOfsTbl[] = { { -40.0f, -40.0f }, { 40.0f, -40.0f }, { -40.0f, 40.0f }, { 40.0f, 40.0f } };
s32 mbWinComWaitTbl[] = { 60, 25, 10 };

// Position of a player on a space. Everyone but the current player stands off its middle.
void MBMasuPlayerPosGet(s16 playerNo, s16 masuNo, Vec3f* pos) {
    BoardSpace* space;

    space = BoardSpaceGet(masuNo);
    pos->x = space->coords.x;
    pos->y = space->coords.y;
    pos->z = space->coords.z;
    if (playerNo != -1) {
        if (PlayerIsCurrent(playerNo) == 0) {
            pos->x = pos->x + mbMasuPlayerOfsTbl[playerNo].x;
            pos->z = pos->z + mbMasuPlayerOfsTbl[playerNo].y;
        }
    }
}

// Position of one of the corners of a space, where a player stands who shares it.
void MBMasuCornerPosGet(s16 corner, s16 spaceIdx, Vec3f* out) {
    BoardSpace* space;

    space = BoardSpaceGet(spaceIdx);
    out->x = (space->coords.x + mbMasuCornerOfsTbl[corner].x);
    out->y = space->coords.y;
    out->z = (space->coords.z + mbMasuCornerOfsTbl[corner].y);
}

// Put a player's model on a space. Used when a board starts and when players swap places.
void MBPlayerPosMasuSet(s16 playerNo, s16 spaceIdx) {
    MBMasuPlayerPosGet(playerNo, spaceIdx, &GwPlayer[playerNo].player_obj->coords);
}

// Unit vector pointing from the first point to the second.
void MBVecDirGet(Vec3f* from, Vec3f* to, Vec3f* dir) {
    HuVecSubtract(dir, to, from);
    MBVecNormalize(dir);
}

// Make a player face a point.
void MBPlayerDirPosSet(s16 playerIdx, Vec3f* pos) {
    Object* playerObject;

    playerObject = GetPlayerStruct(playerIdx)->player_obj;
    MBVecDirGet(&playerObject->coords, pos, &playerObject->rot);
}

// Make a model face a space.
void MBModelDirMasuSet(Object* model, s16 masuNo) {
    MBVecDirGet(&model->coords, &BoardSpaceGet(masuNo)->coords, &model->rot);
}

// Set a vector to (0, 0, 1), the forward direction. Callers turn models toward it.
void MBVecForwardSet(Vec3f* out) {
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 1.0f;
}

// Turn a player's model to face forward.
void MBPlayerForwardSet(s16 playerNo) {
    MBVecForwardSet(&GetPlayerStruct(playerNo)->player_obj->rot);
}

// Tilt and turn a model toward the camera.
void MBModelCameraFace(Object* unk) {
    Vec3f dir;
    Vec3f flatDir;
    Vec3f* obj;

    obj = &unk->coords;
    HuVecSubtract(&dir, &gCameraList->pos, obj);
    HuVecCopyXYZ(&flatDir, dir.x, 0.0f, dir.z);
    unk->omObj1->rot.x = -MBVecAngleBetweenGet(&dir, &flatDir);
    MBVecDirGet(obj, &gCameraList->pos, &dir);
    unk->omObj1->rot.y = MBVecAngleGet(&dir);
    unk->omObj1->rot.z = 0.0f;
}

// Swap the board positions of two players.
// Mario Party 2: MBPlayerMasuSwap
void SwapPlayerLocationData(s16 playerNo1, s16 playerNo2) {
    GW_PLAYER* player1;
    GW_PLAYER* player2;
    u16 temp;

    player1 = GetPlayerStruct(playerNo1);
    player2 = GetPlayerStruct(playerNo2);
    temp = player1->cur_chain;
    player1->cur_chain = player2->cur_chain;
    player2->cur_chain = temp;
    temp = player1->cur_space;
    player1->cur_space = player2->cur_space;
    player2->cur_space = temp;
    temp = player1->next_chain;
    player1->next_chain = player2->next_chain;
    player2->next_chain = temp;
    temp = player1->next_space;
    player1->next_space = player2->next_space;
    player2->next_space = temp;
}

// Set the color the player's box shows for the kind of space landed on.
// Mario Party 2: MBPlayerMasuColorSet
void SetPlayerLandedSpaceType(s16 playerIndex, s16 spaceType) {
    GW_PLAYER* player = GetPlayerStruct(playerIndex);
    s32 spaceTemp;
    
    switch(--spaceType) {
        case 0:
        case 2:
        case 5:
        case 6:
        case 7:
            spaceTemp = 1;
            break;
        case 1:
        case 8:
            spaceTemp = 2;
            break;

        case 3:
            spaceTemp = 4;
            break;
        default:
            spaceTemp = 0;
            break;
    }
    
    player->turn_status = spaceTemp;
}

// Return the stars of all players added together.
// Mario Party 2: MBTotalStarGet
s16 GetSumOfPlayerStars(void) {
    s32 starTotal = 0;
    s32 i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        starTotal += GetPlayerStruct(i)->stars;
    }
    
    return starTotal;
}

// True with roughly the given percent chance.
// Mario Party 2: MBRandCheck100
s16 RNGPercentChance(s8 percent) {
    return percent > ((rand8() * 99) >> 8);
}

// Number of turns that are left, with the current one. The name is wrong, but was there before.
s16 GetTurnsElapsed(void) {
    GW_SYSTEM* gameStatus = &GwSystem;
    return gameStatus->maxTurns - gameStatus->currentTurn + 1;
}

// 1 if the stick is pushed at least this far.
s32 MBPadStickTiltCheck(s16 padNo, f32 min) {
    Vec3f stick;

    stick.x = ContStkX[padNo];
    stick.y = 0.0f;
    stick.z = ContStkY[padNo];
    
    if ((min <= HuVecGetLength3F(&stick))) {
        return 1;
    } else {
        return 0;
    }
}

// Set the computer player's message wait from a small table.
void MBWinComWaitSpeedSet(s16 index) {
    MBWinComWaitSet(mbWinComWaitTbl[index]);
}

// Rotate a direction from one heading to another over a number of frames, the shorter way round.
void sMBVecTurnProc(void) {
    MBVecMoveWork *work = HuPrcCurrentGet()->user_data;
    s32 time = work->param.time;
    f32 angle = MBVecAngleGet(&work->start);
    f32 diff = MBVecAngleGet(&work->end) - angle;
    f32 step;
    
    
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    
    step = MBVecAngleBetweenGet(&work->start, &work->end) / time;
    
    if (!(diff < 180.0f)) {
        step = -step;
    }
    
    diff = step;
    angle = 0.0f;
    
    while (work->param.time != 0) {
        HuVecCopy3F(work->out, &work->start);
        angle += diff;
        MBVecRotateY(work->out, angle);
        work->param.time = work->param.time - 1;
        HuPrcVSleep();
    }
    
    EndProcess(0);
}

// Start turning a direction from one heading to another over some frames.
Process* MBVecTurnCreate(Vec3f* from, Vec3f* to, Vec3f* out, s32 frames) {
    Process* proc;
    MBVecMoveWork* work;

    proc = omAddPrcObj(sMBVecTurnProc, 0x4001, 0, 0x50);
    work = HuMemMemoryAlloc(proc->heap, sizeof(MBVecMoveWork));
    proc->user_data = work;
    HuVecCopyXYZ(work, from->x, 0.0f, from->z);
    HuVecCopyXYZ(&work->end, to->x, 0.0f, to->z);
    work->out = out;
    work->param.time = frames;
    return proc;
}

// Turn a player toward a space over a number of frames.
void MBPlayerTurnMasu(s16 playerNo, s32 frames, s16 masuAbsIndex) {
    Vec3f dir;
    Vec3f* rot;
    GW_PLAYER* player;

    player = GetPlayerStruct(playerNo);
    HuVecSubtract(&dir, &BoardSpaceGet(masuAbsIndex)->coords, &player->player_obj->coords);
    MBVecNormalize(&dir);
    rot = &player->player_obj->rot;
    MBVecTurnCreate(rot, &dir, rot, frames);
}

// Move a position in a straight line over a fixed number of frames.
void MBPosMoveProc(void) {
    MBVecMoveWork* work = HuPrcCurrentGet()->user_data;
    s32 interpolationTime = work->param.time;

    while (work->param.time != 0) {
        HuVecSubtract(work->out, &work->end, &work->start);
        HuVecMulScalar(work->out, 1.0f - (1.0f / interpolationTime) * (work->param.time - 1), work->out);
        HuVecAdd(work->out, work->out, &work->start);
        work->param.time = work->param.time - 1;
        HuPrcVSleep();        
    }
    EndProcess(NULL);
}

// Start a straight move from one point to another over a number of frames.
Process* MBPlayerPosMoveCreate(Vec3f* from, Vec3f* to, Vec3f* outVec, s32 interpolationTime) {
    Process* interpolationProcess;
    MBVecMoveWork* work;

    interpolationProcess = omAddPrcObj(MBPosMoveProc, 0x4001, 0, 0x50);
    work = HuMemMemoryAlloc(interpolationProcess->heap, 0x20);
    interpolationProcess->user_data = work;
    work->start = *from;
    work->end = *to;
    work->out = outVec;
    work->param.time = interpolationTime;
    return interpolationProcess;
}


// Walk a player to the next space in the given number of frames and wait.
void MBPlayerPosMoveSet(s16 playerNo, s32 interpolationFrameTotal) {
    Vec3f from;
    Vec3f to;
    GW_PLAYER* player;
    Process* process;

    player = GetPlayerStruct(playerNo);
    MBMasuPlayerPosGet(playerNo, GetAbsSpaceIndexFromChainSpaceIndex(player->cur_chain, player->cur_space), &from);
    MBMasuPlayerPosGet(playerNo, GetAbsSpaceIndexFromChainSpaceIndex(player->next_chain, player->next_space), &to);
    MBVecDirGet(&from, &to, &player->player_obj->rot);
    process = MBPlayerPosMoveCreate(&from, &to, &player->player_obj->coords, interpolationFrameTotal);
    HuPrcChildLink(HuPrcCurrentGet(), process);
    HuPrcChildWatch();
}

// Move a position toward a target at a fixed speed, ending exactly on it.
void sMBPosStepProc(void) {
    MBVecMoveWork* work = HuPrcCurrentGet()->user_data;
    Vec3f* target;
    f32 speed;
    
    speed = work->param.speed;
    target = &work->end;
    
    while (!(HuVecDistance(&work->start, target) < speed)) {
        HuVecSubtract(work->out, target, &work->start);
        MBVecNormalize(work->out);
        HuVecMulScalar(work->out, speed, work->out);
        HuVecAdd(work->out, work->out, &work->start);
        HuVecCopy3F(&work->start, work->out);
        HuPrcVSleep();
    }
    HuVecCopy3F(work->out, &work->end);
    EndProcess(NULL);
}

// Start a move toward a target at a fixed speed.
Process* MBPosStepCreate(Vec3f* from, Vec3f* to, Vec3f* out, f32 speed) {
    Process* proc;
    MBVecMoveWork* work;

    proc = omAddPrcObj(sMBPosStepProc, 0x4001, 0, 0x50);
    work = HuMemMemoryAlloc(proc->heap, 0x20);
    proc->user_data = work;
    work->start = *from;
    work->end = *to;
    work->out = out;
    work->param.speed = speed;
    return proc;
}

// Walk a player to the next space at a fixed speed and wait.
void MBPlayerPosStepSet(s16 playerNo, f32 speed) {
    Vec3f from;
    Vec3f to;
    GW_PLAYER* player;
    Process* process;

    player = GetPlayerStruct(playerNo);
    MBMasuPlayerPosGet(playerNo, GetAbsSpaceIndexFromChainSpaceIndex(player->cur_chain, player->cur_space), &from);
    MBMasuPlayerPosGet(playerNo, GetAbsSpaceIndexFromChainSpaceIndex(player->next_chain, player->next_space), &to);
    MBVecDirGet(&from, &to, &player->player_obj->rot);
    process = MBPosStepCreate(&from, &to, &player->player_obj->coords, speed);
    HuPrcChildLink(HuPrcCurrentGet(), process);
    HuPrcChildWatch();
}

// Put a player on a space of a path; the space after it becomes the next one. -1 keeps the old value.
// Mario Party 2: MBMoveMasuSet
void SetPlayerOntoChain(s16 player, s16 chain_index, s16 space_index) {
    GW_PLAYER* playerP = GetPlayerStruct(player);

    if (chain_index >= 0) {
        playerP->cur_chain = chain_index;
        playerP->next_chain = chain_index;
    }
    if (space_index >= 0) {
        playerP->cur_space = space_index;
        playerP->next_space = space_index + 1;
    }
}

// Set the link and space a player moves to next; -1 keeps the old value. Board events use it.
// Mario Party 2: MBMoveNextMasuSet
void SetNextChainAndSpace(s16 playerNo, s16 link, s16 idx) {
    GW_PLAYER* player = GetPlayerStruct(playerNo);

    if (link >= 0) {
        player->next_chain = link;
    }
    if (idx >= 0) {
        player->next_space = idx;
    }
}

// After a star was bought: remember its space, and on some boards go back to the board to show what happens to the star. Returns 1 in that case.
s32 MBStarMoveOvlCall(void) {
    GW_SYSTEM* gameStatus = &GwSystem;
    s32 ret = 0;
    
    SetBoardFeatureFlag(GwSystem.starFlagNo);
    SetBoardFeatureFlag(FLAG_STAR_BOUGHT);
    if (_CheckFlag(FLAG_STAR_MOVES) != 0) {
        if ((gameStatus->curBoardIndex != 7) || GwSystem.chosenStarSpaceIndex == 6) {
            MBOvlCall(-2, 4, 0x92);
            ret = 1;
        }
    }
    return ret;
}

const char pad_4d770[] = "\0\0\0\0\0\0\0"; //TODO: this is required likely because of a bad split