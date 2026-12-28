// Coin Block Blitz: nine blocks fall from above. The players hit them from below, and each hit gives a coin until the
// block is used up. This file has the start, the computer players, the coins and the blocks.

#include "common.h"
#include "14E940.h"

typedef struct { f32 x; f32 z; } Corner;

Corner coinBlockBlitz_CornerTbl[] = {
    { 470.0f, 470.0f },
    { -470.0f, 470.0f },
    { 470.0f, -470.0f },
    { -470.0f, -470.0f }
};

// Never read.
s32 coinBlockBlitz_UnusedData = 0;
s32 coinBlockBlitz_StartState = 0;
s32 coinBlockBlitz_StartWait = 90;
u32 coinBlockBlitz_TimeLeft = 1829;
u32 coinBlockBlitz_EndTimer = 0;
s32 coinBlockBlitz_FinishMesF = 0;
s32 coinBlockBlitz_EndStartF = 0;
s32 coinBlockBlitz_ExitState = 0;
// Set, but never read elsewhere.
u16 coinBlockBlitz_TimeCheckF = 0;
// 128 = not loaded yet.
s32 coinBlockBlitz_BlockModel = 128;
s32 coinBlockBlitz_BlockShadow = 128;
// How often each timer type is chosen. -1 = end.
s32 coinBlockBlitz_TimerTypeWeight[] = { 1, 5, 3, -1 };
u16 coinBlockBlitz_CoinFlashNo = 0;
s16 coinBlockBlitz_CoinAnim = -1;
s16 coinBlockBlitz_BlockFlashNo = 0;

Vec coinBlockBlitz_StartPosTbl[] = {
    { 405.0f, 0.0f, 386.0f },
    { -450.0f, 0.0f, 363.0f },
    { -450.0f, 0.0f, -430.0f },
    { 405.0f, 0.0f, -430.0f }
};

// Creates the stage, the blocks, the players and the coins.
void coinBlockBlitz_OvlEntry(void) {
    u8 cameraNo;

    Hu3DAnimInit(0x32);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x20);
    omInitObjMan(0x32, 0);
    omSysObjInit();
    MgPlayStatInitSet();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    omCameraInit(1);
    cameraNo = omCameraViewAdd();
    ScissorSet(cameraNo, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(cameraNo, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 20.0f, 2500.0f, 6000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    coinBlockBlitz_WorkInit();
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, &coinBlockBlitz_StageCreate);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(4, 2, 0, -1, &coinBlockBlitz_Block1Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(4, 2, 0, -1, &coinBlockBlitz_Block2Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(4, 2, 0, -1, &coinBlockBlitz_Block3Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(4, 2, 0, -1, &coinBlockBlitz_Block4Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(4, 2, 0, -1, &coinBlockBlitz_Block5Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(4, 2, 0, -1, &coinBlockBlitz_Block6Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(4, 2, 0, -1, &coinBlockBlitz_Block7Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(4, 2, 0, -1, &coinBlockBlitz_Block8Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(4, 2, 0, -1, &coinBlockBlitz_Block9Init);

    coinBlockBlitz_StartPlaceInit();
    MgPhysicsInit();
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 0xA, 0x32, -1, &coinBlockBlitz_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 0xA, 0x32, -1, &coinBlockBlitz_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 0xA, 0x32, -1, &coinBlockBlitz_Player3Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 0xA, 0x32, -1, &coinBlockBlitz_Player4Init);
    MgObjs[MgObjNum++] = omAddObj(3, 4, 0, -1, &coinBlockBlitz_Coin1Init);
    MgObjs[MgObjNum++] = omAddObj(3, 4, 0, -1, &coinBlockBlitz_Coin2Init);
    MgObjs[MgObjNum++] = omAddObj(3, 4, 0, -1, &coinBlockBlitz_Coin3Init);
    MgObjs[MgObjNum++] = omAddObj(3, 4, 0, -1, &coinBlockBlitz_Coin4Init);
    MgObjs[MgObjNum++] = omAddObj(3, 4, 0, -1, &coinBlockBlitz_Coin5Init);
    MgObjs[MgObjNum++] = omAddObj(3, 4, 0, -1, &coinBlockBlitz_Coin6Init);

    omAddObj(1, 0, 0, -1, &coinBlockBlitz_ExitWatch);
    SetFadeInTypeAndTime(0, 0x10);
}

// Leaves the overlay at the end, or when the system asks for it.
void coinBlockBlitz_ExitWatch(void) {
    if (omSysExitReq == 1 || omSysExitReq == 1) { // The same test twice; the ROM has both.
        HuAudSeqFadeOut(0x28);
        MgSeStopAll();
        Hu3DBGColorSet(0, 0, 0);
        omOvlReturnEx(1);
    }
}

// Clears the values of the computer players.
void coinBlockBlitz_WorkInit(void) {
    ComData* com;
    UnusedWork* unused;
    s16 random;
    s32 i;

    com = &coinBlockBlitz_ComWork;
    unused = &coinBlockBlitz_UnusedPlayer;
    random = rand8() % 3;
    
    for (i = 0; i < 4; i++, com++, unused++) {
        com->flags = 0;
        com->state = 0;
        com->waitTimer = 0;
        com->blockNo = 0;
        com->stickX = 0;
        com->stickY = 0;
        com->trigger = 0;
        com->button = 0;
        unused->unk0 = 0;
        unused->unkA = random;
    }
    
    coinBlockBlitz_UnusedValue = 0;
    CZoom = 3510.0f;
    CRot.x = -40.5f;
    CRot.y = 25.25f;
    CRot.z = 0.0f;
    Center.x = -100.0f;
    Center.y = -100.0f;
    Center.z = -185.0f;
}

// Entry player + 1 is the random start place of a player. The next four names are entries 1 to 4.
extern u16 coinBlockBlitz_StartPlace[8];

// Gives each player a random start place.
void coinBlockBlitz_StartPlaceInit(void) {
    s32 i;
    s32 candidate;
    s32 j;
    s32 randomIndex;

    for (i = 0; i < 4; i++) {
        randomIndex = (rand8() & 0xFF) % (4 - i);

        for (candidate = 0; candidate < 4; candidate++) {
            // Check if candidate was already used
            j = i;
            while (j != 0 && coinBlockBlitz_StartPlace[j] != candidate) {
                j--;
            }

            // If found, skip to next candidate
            if (j != 0) {
                continue;
            }

            // Found an unused candidate - is it the one we randomly picked?
            if (randomIndex == 0) {
                break;
            }
            randomIndex--;
        }

        // Fallback if loop exhausted
        if (candidate >= 4) {
            candidate = i;
        }

        coinBlockBlitz_StartPlace[i + 1] = candidate;
    }
}

// Does nothing.
void coinBlockBlitz_Dummy(void) {
}

// Puts the shadow under the object.
void coinBlockBlitz_ShadowSet(omObjData *obj, f32 scale, f32 height, s32 modelNo) {
    Hu3DModelPosSet(obj->model[modelNo], obj->trans.x, height + obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[modelNo], scale, scale, scale);
}

void coinBlockBlitz_ComInit(omObjData *obj) {
    u8 playerNo;
    ComData *com;

    playerNo = obj->work[0];
    com = &(&coinBlockBlitz_ComWork)[playerNo];
    if (GwPlayer[playerNo].flags & 1) {
        com->flags = (u16) com->flags | 1;
        com->level = (s16) GwPlayer[playerNo].cpu_difficulty;
    }
}

typedef struct {
    u16 state;
    char pad_02[30];
} BlockState;
// The state field of BlockTbl.
extern BlockState coinBlockBlitz_BlockStateTbl[];

// 1 = the block can still be hit.
s32 coinBlockBlitz_BlockUseCheck(s32 blockNo) {
    return ((u32) (coinBlockBlitz_BlockStateTbl[blockNo].state - 3) < 2) ^ 1;
}

// state: 0 = not hit yet, 1 = was hit, 2 = bounces, 4 = gone. timerType is explained at BlockCreate. The timer starts
// with the first hit.
typedef struct {
    omObjData *obj;
    u16 timerType;
    u16 timer;
    u16 fallWait;
    u16 state;
    f32 bounceY;
    f32 bounceSpeed;
    f32 fallSpeed;
    f32 fallAccel;
    char pad_1C[4];
} BlockWork;
extern BlockWork coinBlockBlitz_BlockTbl[];

// 1 = no other player is under the block.
s32 coinBlockBlitz_BlockFreeCheck(s32 blockNo, s32 playerNo, f32 radius) {
    omObjData *block = coinBlockBlitz_BlockTbl[blockNo].obj;
    Vec pos;
    Vec *posPtr = &pos;
    omObjData *player;
    s32 i;

    for (i = 0; i < MgPlayerNum; i++) {
        if (i != playerNo) {
            player = MgPlayerObjs[i];
            HuVecCopyXYZ(posPtr, player->trans.x, 0.0f, player->trans.z);
            posPtr->x -= block->trans.x;
            posPtr->y -= 0.0f;
            posPtr->z -= block->trans.z;
            if (HuVecGetLength3F(posPtr) < radius) {
                return 0;
            }
        }
    }
    return 1;
}

// Block that a computer player goes to: the nearest free one that was not hit yet. Without one, the two weak levels
// take any block at random.
s16 coinBlockBlitz_ComBlockFind(omObjData *obj, s32 skipNo, s32 level) {
    s32 list[10];
    Vec pos;
    Vec *posPtr = &pos;
    omObjData *blockObj;
    BlockWork *block;
    s32 best;
    f32 bestDist;
    f32 dist;
    s32 i;
    s32 count;

    for (i = 0, best = -1, bestDist = 10000.0f; i < 9; i++) {
        if (i != skipNo) {
            block = &coinBlockBlitz_BlockTbl[i];
            blockObj = block->obj;
            if (block->state == 0 && (u16) coinBlockBlitz_BlockFreeCheck(i, obj->work[0], 80.0f) != 0) {
                HuVecCopyXYZ(posPtr, blockObj->trans.x, 0.0f, blockObj->trans.z);
                posPtr->x -= obj->trans.x;
                posPtr->y -= 0.0f;
                posPtr->z -= obj->trans.z;
                switch (level) {
                    case 0:
                    case 1:
                        break;
                    case 2:
                    case 3:
                        dist = HuVecGetLength3F(posPtr);
                        if (dist < bestDist) {
                            bestDist = dist;
                            best = i;
                        }
                        break;
                }
            }
        }
    }
    if (best == -1) {
        for (count = 0, i = 0, bestDist = 10000.0f; i < 9; i++) {
            block = &coinBlockBlitz_BlockTbl[i];
            blockObj = block->obj;
            if ((u16) coinBlockBlitz_BlockUseCheck(i) != 0) {
                HuVecCopyXYZ(posPtr, blockObj->trans.x, 0.0f, blockObj->trans.z);
                posPtr->x -= obj->trans.x;
                posPtr->y -= 0.0f;
                posPtr->z -= obj->trans.z;
                switch (level) {
                    case 0:
                    case 1:
                        list[count++] = i;
                        break;
                    case 2:
                    case 3:
                        dist = HuVecGetLength3F(posPtr);
                        if (dist < bestDist) {
                            bestDist = dist;
                            best = i;
                        }
                        break;
                }
            }
        }
        switch (level) {
            case 0:
            case 1:
                best = list[(rand8() & 0xFF) % count];
                break;
        }
    }
    return best;
}

// fallSpeed is 1000 while a player is on the ground.
typedef struct {
    /* 0x00 */ char pad_00[56];
    /* 0x38 */ f32 fallSpeed;
} StandWork;
s32 MgPlayerStateGet(omObjData *obj);

// 1 when the player is on the ground and MgPlayerStateGet has bit 2 or 4.
s32 coinBlockBlitz_PlayerStandCheck(s32 playerNo) {
    omObjData *obj;
    s32 state;
    s32 result;
    StandWork *work;

    obj = MgPlayerObjs[playerNo & 0xFFFF];
    work = obj->data;
    state = MgPlayerStateGet(obj);
    result = 0;
    if (work->fallSpeed == 1000.0f) {
        result = (state & 6) != 0;
    }
    return result;
}

#define ABS_F(x) (((x) < 0.0f) ? -(x) : (x))
f32 HuAngleWrap(f32 angle);
typedef struct { char pad_00[0x54]; s8 hitPlayer; } HitPlayerWork;

// Angle to add to the direction to the goal, so that the player goes around another player.
f32 coinBlockBlitz_ComSideAngleGet(omObjData *obj, omObjData *goal) {
    Vec pos;
    Vec *posPtr = &pos;
    HitPlayerWork *work = obj->data;
    f32 result = 0.0f;
    omObjData *player;
    f32 turn;
    f32 goalAngle;
    f32 playerAngle;

    if (work->hitPlayer != -1) {
        player = MgPlayerObjs[work->hitPlayer];
        HuVecCopyXYZ(posPtr, goal->trans.x, result, goal->trans.z);
        posPtr->x -= obj->trans.x;
        posPtr->y -= result;
        posPtr->z -= obj->trans.z;
        goalAngle = HuAngleWrap(atan2df(posPtr->x, posPtr->z));
        HuVecCopyXYZ(posPtr, player->trans.x, result, player->trans.z);
        posPtr->x -= obj->trans.x;
        posPtr->y -= result;
        posPtr->z -= obj->trans.z;
        playerAngle = HuAngleWrap(atan2df(posPtr->x, posPtr->z));
        turn = ABS_F(goalAngle - playerAngle) > 180.0f ? -90.0f : 90.0f;
        if (goalAngle - playerAngle < 0.0f) {
            turn = -turn;
        }
        result += turn;
    }
    return result;
}

extern u16 ContBtn[4];
extern s8 ContStkY[4];
// Computer player: goes under a block, jumps, and chooses again when the block is used up.
void coinBlockBlitz_ComMain(omObjData *obj) {
    u16 playerNo = obj->work[0];
    ComData *com = &(&coinBlockBlitz_ComWork)[playerNo];
    Vec pos;
    Vec *posPtr = &pos;
    omObjData *block;
    f32 dist;
    f32 angle;

    if ((com->flags & 1) && mgPlayStat != 3) {
        com->stickX = com->stickY = 0;
        ContBtn[GwPlayer[playerNo].port] = 0;
        ContBtnTrg[GwPlayer[playerNo].port] = 0;
        ContStkX[GwPlayer[playerNo].port] = 0;
        ContStkY[GwPlayer[playerNo].port] = 0;
        switch (com->state) {
            case 0:
                com->blockNo = coinBlockBlitz_ComBlockFind(obj, -1, com->level);
                if (com->blockNo == -1) {
                    break;
                }
                com->state = 1;
            case 1:
                if (((u16) coinBlockBlitz_BlockFreeCheck(com->blockNo, playerNo, 30.0f) == 0 || (u16) coinBlockBlitz_BlockUseCheck(com->blockNo) == 0) && !(com->flags & 2)) {
                    com->flags |= 2;
                    com->state = 0;
                    break;
                }
                block = coinBlockBlitz_BlockTbl[com->blockNo].obj;
                HuVecCopyXYZ(posPtr, block->trans.x, 0.0f, block->trans.z);
                posPtr->x -= obj->trans.x;
                posPtr->y -= 0.0f;
                posPtr->z -= obj->trans.z;
                dist = HuVecGetLength3F(posPtr);
                if (dist > 30.0f && ((u16) coinBlockBlitz_BlockFreeCheck(com->blockNo, playerNo, 90.0f) != 0 || !(dist < 90.0f))) {
                    angle = atan2df(posPtr->x, posPtr->z);
                    angle += coinBlockBlitz_ComSideAngleGet(obj, block);
                    com->stickX = sindf(angle) * 60.0f;
                    com->stickY = cosdf(angle) * 60.0f;
                    break;
                }
                com->state = 2;
            case 2:
                com->trigger |= 0x8000;
                com->button |= 0x8000;
                com->jumpTimer = 10;
                switch (com->level) {
                    case 0:
                        com->waitTimer = (rand8() & 0xFF) % 15u + 5;
                        break;
                    case 1:
                        com->waitTimer = (rand8() & 0xFF) % 10u + 1;
                        break;
                    case 2:
                        com->waitTimer = (rand8() & 0xFF) % 5u;
                        break;
                    default:
                        com->waitTimer = 0;
                        break;
                }
                com->state = 3;
                break;
            case 3:
                com->trigger = 0;
                if (com->jumpTimer == 0) {
                    com->button = 0;
                    if ((u8) coinBlockBlitz_PlayerStandCheck(playerNo) != 0) {
                        if (com->waitTimer != 0) {
                            com->waitTimer--;
                        } else if ((u16) coinBlockBlitz_BlockUseCheck(com->blockNo) != 0) {
                            com->state = 1;
                        } else {
                            com->state = 0;
                        }
                    }
                } else {
                    com->jumpTimer--;
                }
                break;
        }
        ContBtn[GwPlayer[playerNo].port] = com->button;
        ContBtnTrg[GwPlayer[playerNo].port] = com->trigger;
        ContStkX[GwPlayer[playerNo].port] = com->stickX;
        ContStkY[GwPlayer[playerNo].port] = -com->stickY;
    }
}

// Turns the stick by the angle of the camera. Computer players don't need it.
void coinBlockBlitz_StickRotate(s32 playerNo) {
    Vec pos;
    Vec *posPtr;
    f32 angle;
    f32 length;

    if (!((&coinBlockBlitz_ComWork)[playerNo].flags & 1)) {
        posPtr = &pos;
        posPtr->x = ContStkX[GwPlayer[playerNo].port];
        posPtr->y = 0.0f;
        posPtr->z = ContStkY[GwPlayer[playerNo].port];
        angle = atan2df(posPtr->x, posPtr->z);
        length = HuVecGetLength3F(posPtr);
        angle -= CRot.y;
        ContStkX[GwPlayer[playerNo].port] = sindf(angle) * length;
        ContStkY[GwPlayer[playerNo].port] = cosdf(angle) * length;
    }
}

typedef struct { char pad_00[0x38]; f32 fallSpeed; s32 angle; f32 speed; char pad_44[0x10]; u8 useF; } CoinWorkInit;
extern f32 MgSpeedStop;

// Shows a coin at the block. 0 = all coins are used.
s32 coinBlockBlitz_CoinCreate(omObjData *block, omObjData *player, s32 unused) {
    omObjData *coin;
    CoinWorkInit *work;
    Vec dir;
    s32 i;

    for (i = 0; i < MgObjNum; i++) {
        coin = MgObjs[i];
        work = coin->data;
        if (work->useF == 0) {
            break;
        }
    }
    if (i >= MgObjNum) {
        return 0;
    }
    coin->trans.x = block->trans.x;
    coin->trans.y = block->trans.y;
    coin->trans.z = block->trans.z;
    Hu3DModelPosSet(coin->model[0], player->trans.x, player->trans.y, player->trans.z);
    Hu3DModelPosSet(coin->model[1], player->trans.x, 0.0f, player->trans.z);
    dir.x = player->trans.x;
    dir.z = player->trans.z;
    dir.x -= block->trans.x;
    dir.z -= block->trans.z;
    work->angle = 0;
    work->speed = MgSpeedStop;
    work->fallSpeed = -1.2f;
    work->useF = 1;
    Hu3DModelAttrChange(coin->model[0], 4, 0);
    Hu3DModelAttrChange(coin->model[1], 4, 0);
    return 1;
}

typedef struct {
    /* 0x00 */ char pad_00[36];
    /* 0x24 */ u8 flashSprite;
    /* 0x25 */ char pad_25[47];
    /* 0x54 */ u8 useF;
} CoinFlashWork;
typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} CoinPos;
typedef struct {
    /* 0x00 */ char pad_00[6];
    /* 0x06 */ s16 flash;
} CoinModels;
void MgPlayerModelDispSet(omObjData *obj, u8 index, u8 show);
void HmfSprAttrChange(s16 index, u8 arg1, u8 arg2);
void HmfSprFrameSet(s16 index, u16 arg1);

// Hides the coin and shows a flash.
void coinBlockBlitz_CoinVanish(omObjData *coin, void *pos) {
    CoinPos *posPtr = pos;
    CoinFlashWork *work;

    work = coin->data;
    if (work->useF != 0) {
        Hu3DModelAttrChange(((CoinModels *) coin->model)->flash, 4, 0);
        HmfSprFrameSet((s16) work->flashSprite, 0);
        HmfSprAttrChange((s16) work->flashSprite, 4, 4);
        Hu3DModelPosSet(((CoinModels *) coin->model)->flash, posPtr->x, posPtr->y, posPtr->z);
        Hu3DModelScaleSet(((CoinModels *) coin->model)->flash, 10.0f, 10.0f, 10.0f);
        work->useF = 0;
        MgPlayerModelDispSet(coin, 0, 0);
        MgPlayerModelDispSet(coin, 1, 0);
    }
}

// Removes all coins that are left.
void coinBlockBlitz_CoinVanishAll(void) {
    Vec pos;
    Vec *posPtr = &pos;
    omObjData *coin;
    s32 i;

    for (i = 0; i < MgObjNum; i++) {
        coin = (omObjData *) MgObjs[i];
        posPtr->x = coin->trans.x;
        posPtr->y = coin->trans.y;
        posPtr->z = coin->trans.z;
        coinBlockBlitz_CoinVanish(coin, posPtr);
    }
}

typedef struct { char pad_00[0x40]; s32 speed; } SpeedWork;

// After the game, moves a player who is not standing yet to a corner without another player.
void coinBlockBlitz_PlayerEndMove(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;
    u32 playerNo = obj->work[0];
    SpeedWork *work = obj->data;
    omObjData *other;
    f32 angle;
    s32 corner;
    s32 i;
    s32 found;

    ContStkX[GwPlayer[playerNo].port] = ContStkY[GwPlayer[playerNo].port] = 0;
    ContBtn[GwPlayer[playerNo].port] = 0;
    ContBtnTrg[GwPlayer[playerNo].port] = 0;
    HuVecCopyXYZ(posPtr, -obj->trans.x, 0.0f, -obj->trans.z);
    if ((u8) coinBlockBlitz_PlayerStandCheck((u16) playerNo) == 0) {
        for (corner = 0; corner < 4; corner++) {
            for (i = 0; i < 4; i++) {
                if (playerNo != i) {
                    other = MgPlayerObjs[i];
                    found = 0;
                    switch (corner) {
                        case 0:
                            if (other->trans.x >= 0.0f && other->trans.z >= 0.0f) {
                                found = 1;
                            }
                            break;
                        case 1:
                            if (other->trans.x < 0.0f && other->trans.z >= 0.0f) {
                                found = 1;
                            }
                            break;
                        case 2:
                            if (other->trans.x >= 0.0f && other->trans.z < 0.0f) {
                                found = 1;
                            }
                            break;
                        case 3:
                            if (other->trans.x < 0.0f && other->trans.z < 0.0f) {
                                found = 1;
                            }
                            break;
                    }
                    if (found != 0) {
                        break;
                    }
                }
            }
            if (i >= 4) {
                break;
            }
        }
        if (corner >= 4) {
            corner = 0;
        }
        HuVecCopyXYZ(posPtr, coinBlockBlitz_CornerTbl[corner].x, 0.0f, coinBlockBlitz_CornerTbl[corner].z);
        posPtr->x -= obj->trans.x;
        posPtr->y -= 0.0f;
        posPtr->z -= obj->trans.z;
        angle = HuAngleWrap(atan2df(posPtr->x, posPtr->z));
        ContStkX[GwPlayer[playerNo].port] = sindf(angle) * 60.0f;
        ContStkY[GwPlayer[playerNo].port] = -(cosdf(angle) * 60.0f);
    } else {
        work->speed = 0;
    }
}

// 0 = the game is running, 1 = all blocks are gone, 2 = the time is over.
extern u16 coinBlockBlitz_EndType;

// Runs one player in every frame.
void coinBlockBlitz_PlayerMain(omObjData *obj) {
    s32 playerNo = obj->work[0];
    ComData *com = &(&coinBlockBlitz_ComWork)[playerNo];

    com->padButton = ContBtn[GwPlayer[playerNo].port];
    com->padTrigger = ContBtnTrg[GwPlayer[playerNo].port];
    com->padStickX = ContStkX[GwPlayer[playerNo].port];
    com->padStickY = ContStkY[GwPlayer[playerNo].port];
    switch (mgPlayStat) {
        case 0:
        case 1:
            if (coinBlockBlitz_EndType == 0) {
                coinBlockBlitz_ComMain(obj);
                coinBlockBlitz_StickRotate(obj->work[0]);
            } else {
                coinBlockBlitz_PlayerEndMove(obj);
            }
            break;
        case 2:
            break;
    }
    MgPlayerMain(obj);
    ContBtn[GwPlayer[playerNo].port] = com->padButton;
    ContBtnTrg[GwPlayer[playerNo].port] = com->padTrigger;
    ContStkX[GwPlayer[playerNo].port] = com->padStickX;
    ContStkY[GwPlayer[playerNo].port] = com->padStickY;
}

typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; char pad_40[0x14]; u8 useF; } CoinWork;

extern f32 MgFloorPushX;
extern f32 MgFloorPushZ;
extern f32 MgGravity;
// The coin flies up and vanishes at height 450.
void coinBlockBlitz_CoinMain(omObjData *obj) {
    Vec pos;
    Vec *posPtr;
    CoinWork *work;
    f32 x;
    f32 y;
    f32 z;
    f32 speed;
    f32 scale;
    f32 gravity;

    if (mgPlayStat == 1) {
        work = obj->data;
        if (work->useF != 0) {
            x = obj->trans.x;
            y = obj->trans.y;
            z = obj->trans.z;
            MgFloorPushX = MgFloorPushZ = 0.0f;
            speed = work->fallSpeed;
            if (speed > 2.0f) {
                speed = 2.0f;
            }
            gravity = speed * speed;
            if (work->fallSpeed >= 0.0f) {
                y += gravity * -35.0f;
            } else {
                y += gravity * 35.0f;
            }
            work->fallSpeed += MgGravity * 0.7f;
            obj->trans.x = x + MgFloorPushX;
            obj->trans.y = y;
            obj->trans.z = z + MgFloorPushZ;
            obj->rot.y = work->angle;
            if (obj->trans.y >= 450.0f) {
                posPtr = &pos;
                HuVecCopyXYZ(posPtr, obj->trans.x, obj->trans.y, obj->trans.z);
                PlaySound(0xFC);
                coinBlockBlitz_CoinVanish(obj, posPtr);
            }
            Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
            scale = obj->trans.y - 0.0f;
            if (!(scale > 200.0f)) {
                scale = 0.4f - scale / 2000.0001f;
            }
            Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
        }
    }
}

typedef struct { char pad_00[5]; u8 floorNo; } FloorNoWork;
void MgPlayerHitFlagSet(omObjData *obj, u8 index, s8 value);

void coinBlockBlitz_BlockHitOff(omObjData *block) {
    FloorNoWork *work = block->data;
    s32 i;

    for (i = 0; i < MgPlayerNum; i++) {
        MgPlayerHitFlagSet(MgPlayerObjs[i], work->floorNo, 1);
    }
}

// The same place in memory as an omObjData.
typedef struct {
    /* 0x00 */ char pad_00[64];
    /* 0x40 */ void *model;
    /* 0x44 */ char pad_44[12];
    /* 0x50 */ void *data;
} PlayerObjPtr;
typedef struct {
    /* 0x00 */ char pad_00[43];
    /* 0x2B */ u8 flashSprite;
} PlayerFlashWork;
typedef struct {
    /* 0x00 */ char pad_00[10];
    /* 0x0A */ s16 state;
} BlockStateSet;
typedef struct {
    /* 0x00 */ char pad_00[20];
    /* 0x14 */ s16 flash;
} PlayerModels;
typedef struct {
    /* 0x00 */ s16 block;
    /* 0x02 */ s16 shadow;
} BlockModels;

// The block vanishes with a flash.
void coinBlockBlitz_BlockVanish(omObjData *block, void *player, void *blockWork) {
    BlockStateSet *state = blockWork;
    PlayerObjPtr *playerObj = player;
    PlayerFlashWork *playerWork;

    playerWork = playerObj->data;
    Hu3DModelAttrChange(((PlayerModels *) playerObj->model)->flash, 4, 0);
    HmfSprFrameSet((s16) playerWork->flashSprite, 0);
    HmfSprAttrChange((s16) playerWork->flashSprite, 4, 4);
    Hu3DModelPosSet(((PlayerModels *) playerObj->model)->flash, block->trans.x, block->trans.y, block->trans.z);
    Hu3DModelScaleSet(((PlayerModels *) playerObj->model)->flash, 4.0f, 4.0f, 4.0f);
    state->state = 4;
    coinBlockBlitz_BlockHitOff(block);
    Hu3DModelAttrChange(((BlockModels *) block->model)->block, 4, 4);
    Hu3DModelAttrChange(((BlockModels *) block->model)->shadow, 4, 4);
    block->func_ptr = NULL;
}

typedef struct { char pad_00[0x38]; f32 fallSpeed; char pad_3C[0x1C]; s8 playerNo; } HitWork;
#define ABS_800F86F4(x) ((x) < 0.0f ? -(x) : (x))
void MgPlayerEffectPlay(omObjData *obj, u8 index, f32 x, f32 y, f32 z, f32 rotX, f32 rotY);

// Checks if a player hits the block from below.
void coinBlockBlitz_BlockMain(omObjData *obj) {
    BlockWork *block = &coinBlockBlitz_BlockTbl[obj->work[0]];
    omObjData *player;
    HitWork *work;
    s32 i;
    f32 scale;
    // Never used. Only the size of the stack frame in the ROM asks for it.
    Vec pos;

    for (i = 0; i < MgPlayerNum; i++) {
        player = MgPlayerObjs[i];
        work = player->data;
        if (ABS_800F86F4(obj->trans.x - player->trans.x) < 80.0f && ABS_800F86F4(obj->trans.z - player->trans.z) < 80.0f
            && player->trans.y + 180.0f > 250.0f && player->trans.y < 290.0f) {
            if (block->timerType == 2) {
                HuAudFXPlayPlayerChecked(0x194, work->playerNo);
                coinBlockBlitz_BlockVanish(obj, player, block);
                coinBlockBlitz_CoinCreate(obj, player, 0);
                player->work[1]++;
            } else {
                if (block->state < 2 && (u16) coinBlockBlitz_CoinCreate(obj, player, 0) != 0) {
                    player->work[1]++;
                    HuAudFXPlayPlayerChecked(0x194, work->playerNo);
                    block->state = 2;
                    block->bounceY = 0.0f;
                    block->bounceSpeed = 10.0f;
                    block->fallSpeed = 0.0f;
                    block->fallAccel = 2.5f;
                }
                work->fallSpeed = 0.5f;
                MgPlayerEffectPlay(player, 6, obj->trans.x, obj->trans.y, obj->trans.z, 0.0f, 0.0f);
            }
        }
    }
    if (block->state != 0 && block->timer != 0) {
        block->timer--;
    }
    switch (block->state) {
    case 1:
        if (block->timer == 0) {
            block->timerType = 2;
        }
        break;
    case 2:
        block->bounceY = block->bounceY + block->bounceSpeed - block->fallSpeed;
        block->fallSpeed += block->fallAccel;
        if (block->bounceY < 0.0f) {
            block->bounceY = 0.0f;
            block->state = 1;
        }
        obj->trans.y = block->bounceY + 250.0f;
        scale = 0.6f - block->bounceY * 0.005f;
        if (scale < 0.5f) {
            scale = 0.5f;
        }
        Hu3DModelScaleSet(obj->model[1], scale, 1.0f, scale);
        break;
    }
}
