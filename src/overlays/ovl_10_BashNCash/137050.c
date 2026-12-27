// Bash 'n' Cash: one player wears a Bowser suit. The other three have hammers and hit the suit, so that coins fall
// out of it and everybody can pick them up.

#include "common.h"

typedef struct ScorePos {
    s16 x;
    s16 y;
} ScorePos;

s32 bashNCash_HammerThrowNo = 0;

// At the end the suit walks to the corner where no other player is.
Vec2f bashNCash_AwayPosTbl[] = {
    { 320.0f, 320.0f },
    { -320.0f, 320.0f },
    { 320.0f, -320.0f },
    { -320.0f, -320.0f },
    { 0.0f, 0.0f },
    { 0.0f, 0.0f }
};

s32 bashNCash_StartMesF = 0;
s32 bashNCash_StartTime = 120;
u32 bashNCash_TimeLeft = 929;
s32 bashNCash_FinishF = 0;
s32 bashNCash_FinishWait = 0;
u32 bashNCash_ExitState = 0;
// The player in the suit has not lost coins.
s32 bashNCash_KoopaWinF = 0;
u32 bashNCash_ExitTime = 0;
s32 bashNCash_FadeMusicF = 0;
s32 bashNCash_HammerNum = 0;
ScorePos bashNCash_ScorePosTbl[] = { { 56, 38 }, { 264, 38 }, { 56, 216 }, { 264, 216 } };
s32 bashNCash_ScoreTbl[] = { 0, 0, 0, 0 };
s32 bashNCash_StartPlaceNo = 0;

Vec bashNCash_StartPosTbl[] = {
    { 256.0f, 0.0f, -189.0f },
    { -328.0f, 0.0f, -196.0f },
    { -275.0f, 0.0f, 380.0f },
    { 300.0f, 0.0f, 380.0f }
};

void MgPlayerSquashStart(omObjData *obj, u8 bits);

extern u16 MgObjNum;
extern omObjData *MgFloorObjs[];
extern omObjData *MgObjs[];
// Player in the suit.
extern s32 bashNCash_KoopaPlayerNo;
// KoopaWork.coin: coins from the board that are in the suit.
extern u16 bashNCash_KoopaCoin;
void bashNCash_StageInit(omObjData *obj);
void bashNCash_Player0Init(omObjData *obj);
void bashNCash_Player1Init(omObjData *obj);
void bashNCash_Player2Init(omObjData *obj);
void bashNCash_Player3Init(omObjData *obj);
void bashNCash_Coin0Init(omObjData *obj);
void bashNCash_Coin1Init(omObjData *obj);
void bashNCash_Coin2Init(omObjData *obj);
void bashNCash_Coin3Init(omObjData *obj);
void bashNCash_Coin4Init(omObjData *obj);
void bashNCash_Coin5Init(omObjData *obj);
void bashNCash_Coin6Init(omObjData *obj);
void bashNCash_Coin7Init(omObjData *obj);
void bashNCash_StageObjInit(omObjData *obj);
void bashNCash_ScoreInit(omObjData *obj);
void bashNCash_OpeningInit(omObjData *obj);
void bashNCash_ExitWatch(omObjData *obj);
void bashNCash_CameraView(void);
void bashNCash_WorkInit(void);
void bashNCash_PlayerOrderInit(void);

// Starts the overlay: sets up the systems and creates the objects.
void bashNCash_OvlEntry(void) {
    u8 cameraNo;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();
    MgPlayStatInitSet();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, bashNCash_CameraView), 0xA0);
    omCameraInit(1);
    cameraNo = omCameraViewAdd();
    ScissorSet(cameraNo, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cameraNo, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 8000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    bashNCash_WorkInit();
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 2, 0, -1, bashNCash_StageInit);
    bashNCash_PlayerOrderInit();
    bashNCash_KoopaCoin = GwPlayer[bashNCash_KoopaPlayerNo].coins;
    if (_CheckFlag(FLAG_ISLAND) != 0) {
        bashNCash_KoopaCoin = 20;
    }
    MgPhysicsInit();
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 12, 50, -1, bashNCash_Player0Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 12, 50, -1, bashNCash_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 12, 50, -1, bashNCash_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 12, 50, -1, bashNCash_Player3Init);
    MgObjs[MgObjNum++] = omAddObj(3, 4, 0, -1, bashNCash_Coin0Init);
    MgObjs[MgObjNum++] = omAddObj(3, 4, 0, -1, bashNCash_Coin1Init);
    MgObjs[MgObjNum++] = omAddObj(3, 4, 0, -1, bashNCash_Coin2Init);
    MgObjs[MgObjNum++] = omAddObj(3, 4, 0, -1, bashNCash_Coin3Init);
    MgObjs[MgObjNum++] = omAddObj(3, 4, 0, -1, bashNCash_Coin4Init);
    MgObjs[MgObjNum++] = omAddObj(3, 4, 0, -1, bashNCash_Coin5Init);
    MgObjs[MgObjNum++] = omAddObj(3, 4, 0, -1, bashNCash_Coin6Init);
    MgObjs[MgObjNum++] = omAddObj(3, 4, 0, -1, bashNCash_Coin7Init);
    omAddObj(4, 3, 0, -1, bashNCash_StageObjInit);
    omAddObj(5, 0, 0, -1, bashNCash_ScoreInit);
    omAddObj(10, 0, 0, -1, bashNCash_OpeningInit);
    omAddObj(1, 0, 0, -1, bashNCash_ExitWatch);
    Hu3DBGColorSet(0, 0, 0);
    SetFadeInTypeAndTime(0, 16);
}

// Leaves the overlay at the end, or when the system asks for it.
void bashNCash_ExitWatch(omObjData *obj) {
    s32 isDone = omSysExitReq == 1;

    if (isDone) {
        HuAudSeqFadeOut(40);
        Hu3DBGColorSet(0, 0, 0);
        omOvlReturnEx(1);
    }
}

// The player in the suit, then the others in random order.
extern u16 bashNCash_PlayerOrder[];

// Puts the single player first and the three others in random order.
void bashNCash_PlayerOrderInit(void) {
    s32 random;
    s32 value;
    s32 i;
    s32 j;

    for (value = 0; value < 4; value++) {
        if (GwPlayer[value].group == 0) {
            break;
        }
    }
    if (value >= 4) {
        value = 0;
    }
    bashNCash_KoopaPlayerNo = bashNCash_PlayerOrder[0] = value;
    for (i = 1; i < 4; i++) {
        random = (rand8() & 0xFF) % (4 - i);
        for (value = 0; value < 4; value++) {
            for (j = i; j != 0; j--) {
                if (bashNCash_PlayerOrder[j - 1] == value) {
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
        if (value >= 4) {
            value = i;
        }
        bashNCash_PlayerOrder[i] = value;
    }
}

extern Vec bashNCash_CameraPos;
extern Vec bashNCash_CameraAt;
extern Vec bashNCash_CameraUp;
// The view uses CameraPos, CameraAt and CameraUp.
extern s32 bashNCash_CameraF;

// Gives the camera values to the 3D system.
void bashNCash_CameraView(void) {
    if (bashNCash_CameraF != 0) {
        Hu3DCamSetPositionOrientation(0, &bashNCash_CameraPos, &bashNCash_CameraAt, &bashNCash_CameraUp);
        Hu3DCamUpdateMtx(0);
    }
}

// flag 1 = computer player. The pad fields keep the real values of the controller while a player function runs.
typedef struct { u16 flag; u16 state; char pad_04[2]; s16 unk_06; u16 jumpTime; s16 stickX; s16 stickY; u16 trigger; u16 button; s16 padStickX; s16 padStickY; u16 padTrigger; u16 padButton; } ComWork;
// comType: 0 = strong, 1 = normal, 2 = weak (never used).
typedef struct { omObjData *obj; s16 attackTime; u16 waitTime; u16 seTime; s16 unk_0A; s16 unk_0C; u16 comType; s32 unk_10; } HammerPlayer;
extern ComWork bashNCash_ComTbl[];
// The next three are fields in it.
extern HammerPlayer bashNCash_HammerTbl[];
extern s32 bashNCash_HammerModel[];
extern u16 bashNCash_NoCoinF;
extern u16 bashNCash_FinishReqF;
// Players that still have to throw their hammer away.
extern s32 bashNCash_HammerThrowNum;

// Clears the values of the computer players and the hammers.
void bashNCash_WorkInit(void) {
    ComWork *com = bashNCash_ComTbl;
    HammerPlayer *hammer = bashNCash_HammerTbl;
    s16 random = (u8) ((rand8() & 0xFF) % 3);
    s32 i;

    for (i = 0; i < 4; i++, com++, hammer++) {
        com->flag = 0;
        com->state = 0;
        com->unk_06 = 0;
        com->stickX = 0;
        com->stickY = 0;
        com->trigger = 0;
        com->button = 0;
        hammer->obj = 0;
        hammer->unk_0C = random;
        bashNCash_HammerModel[i] = -1;
    }
    bashNCash_NoCoinF = 0;
    bashNCash_FinishReqF = 0;
    bashNCash_HammerThrowNum = 0;
    bashNCash_CameraF = 0;
    CZoom = 1880.0f;
    CRot.x = 327.25f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 15.0f;
    Center.y = 0.0f;
    Center.z = -105.0f;
}

// Unused in the game.
void bashNCash_TimerSet(omObjData *obj, u8 kind, u32 frames) {
    if (kind == 1) {
        GMesTimerValueSet(frames / 30);
    }
}

// Does nothing.
void bashNCash_Dummy(void) {
}

// Puts the shadow under the object.
void bashNCash_ShadowSet(omObjData *obj, f32 scale, f32 ofsY, s32 no) {
    Hu3DModelPosSet(obj->model[no], obj->trans.x, ofsY + obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[no], scale, scale, scale);
}

typedef struct {
    u16 flag;
    u16 state;
    s16 level;
    s16 unk_06;
    u16 jumpTime;
    s16 stickX;
    s16 stickY;
    u16 trigger;
    u16 button;
    s16 padStickX;
    s16 padStickY;
    u16 padTrigger;
    u16 padButton;
} ComInitWork;

void bashNCash_ComInit(omObjData *obj) {
    ComInitWork *com;
    u8 playerNo;

    playerNo = obj->work[0];
    com = &bashNCash_ComTbl[playerNo];
    if (GwPlayer[playerNo].flags & 1) {
        com->flag |= 1;
        com->level = (s16) GwPlayer[playerNo].cpu_difficulty;
    }
}

typedef struct { char pad_00[0x3C]; f32 angle; char pad_40[8]; f32 radius; } HammerHitWork;

// 1 = the hammer, which is 200 in front of the player, reaches the target.
s32 bashNCash_HammerHitCheck(omObjData *player, omObjData *target, Vec *ofs) {
    HammerHitWork *playerWork = player->data;
    HammerHitWork *work = target->data;
    Vec pos;
    Vec *posPtr = &pos;
    f32 angle = playerWork->angle;

    pos.x = sindf(angle) * 200.0f;
    pos.y = 40.0f;
    pos.z = cosdf(angle) * 200.0f;
    pos.x += player->trans.x;
    pos.z += player->trans.z;
    pos.x -= target->trans.x + ofs->x;
    pos.y -= target->trans.y + work->radius + ofs->y;
    pos.z -= target->trans.z + ofs->z;
    return HuVecGetLength3F(posPtr) < work->radius + 40.0f;
}

void bashNCash_ValueSwap(f32 *a, f32 *b) {
    f32 temp;

    temp = *a;
    *a = *b;
    *b = temp;
}

// hitWait: frames in which the suit can't be hit again.
typedef struct { omObjData *obj; u16 jumpWait; u16 hitWait; u16 coin; } KoopaPlayer;
extern KoopaPlayer bashNCash_KoopaWork;
f32 HuAngleWrap(f32 angle);

// Distance and direction from the suit to each of the other players.
void bashNCash_HammerPlayerDistGet(f32 *dist, f32 *angle) {
    omObjData *target = bashNCash_KoopaWork.obj;
    omObjData *obj;
    Vec pos;
    Vec *posPtr = &pos;
    u16 count = 0;
    u16 i;

    for (i = 0; i < MgPlayerNum; i++) {
        obj = bashNCash_HammerTbl[i].obj;
        if (obj == NULL) {
            continue;
        }
        posPtr->x = obj->trans.x;
        posPtr->y = 0.0f;
        posPtr->z = obj->trans.z;
        posPtr->x -= target->trans.x;
        posPtr->z -= target->trans.z;
        dist[count] = HuVecGetLength3F(posPtr);
        angle[count++] = HuAngleWrap(atan2df(posPtr->x, posPtr->z));
    }
}

// Middle of the largest gap between three sorted angles.
f32 bashNCash_GapAngleGet(f32 *angles) {
    f32 gap;
    f32 start;
    f32 next;

    gap = angles[1] - angles[0];
    start = angles[0];
    next = angles[2] - angles[1];
    if (gap < next) {
        gap = next;
        start = angles[1];
    }
    next = (angles[0] + 360.0f) - angles[2];
    if (gap < next) {
        gap = next;
        start = angles[2];
    }
    return start + gap / 2.0f;
}

typedef struct { char pad_00[0x54]; u8 activeF; } CoinActiveWork;

// Nearest coin that is less than 400 away, or NULL.
omObjData *bashNCash_NearCoinGet(omObjData *player) {
    Vec pos;
    Vec *posPtr = &pos;
    s32 nearest = -1;
    f32 best = 400.0f;
    omObjData *obj;
    f32 dist;
    s32 i;

    for (i = 0; i < MgObjNum; i++) {
        obj = (omObjData *) MgObjs[i];
        if (((CoinActiveWork *) obj->data)->activeF != 0) {
            HuVecCopyXYZ(posPtr, obj->trans.x, 0.0f, obj->trans.z);
            posPtr->x -= player->trans.x;
            posPtr->y -= 0.0f;
            posPtr->z -= player->trans.z;
            dist = HuVecGetLength3F(posPtr);
            if (dist < best) {
                best = dist;
                nearest = i;
            }
        }
    }
    if (nearest == -1) {
        return NULL;
    }
    return (omObjData *) MgObjs[nearest];
}

typedef struct {
    /* 0x00 */ char pad_00[56];
    /* 0x38 */ f32 fallSpeed;
} StandWork;
s32 MgPlayerStateGet(omObjData *obj);

// 1 when the player is on the ground and MgPlayerStateGet has bit 2 or 4.
s32 bashNCash_PlayerStandCheck(s32 playerNo) {
    omObjData *obj;
    s32 state;
    s32 standF;
    StandWork *work;

    obj = MgPlayerObjs[playerNo & 0xFFFF];
    work = obj->data;
    state = MgPlayerStateGet(obj);
    standF = 0;
    if (work->fallSpeed == 1000.0f) {
        standF = (state & 6) != 0;
    }
    return standF;
}

typedef struct {
    char pad_00[0x48];
    f32 radius;
    char pad_4C[8];
    s8 hitPlayer;
} ComKoopaWork2;

extern u16 ContBtn[4];
extern s8 ContStkY[4];
// Another way to play for a computer player in the suit. It is in the table of KoopaMain, but only entry 0 is ever
// called.
void bashNCash_ComKoopaMain2(omObjData *koopaObj) {
    f32 angles[3];
    f32 dists[3];
    f32 gaps[3];
    Vec pos;
    ComKoopaWork2 *work;
    ComWork *com;
    Vec *posPtr;
    f32 *gapPtr;
    omObjData *obj;
    u16 player;
    u16 count;
    u16 i;
    f32 angle;
    f32 dir;
    f32 dist;
    f32 turn;
    f32 x;

    if (mgPlayStat == 1) {
        work = koopaObj->data;
        player = koopaObj->work[0];
        com = &bashNCash_ComTbl[player];
        posPtr = &pos;
        if (com->flag & 1) {
            com->stickY = 0;
            com->stickX = 0;
            ContBtn[GwPlayer[player].port] = 0;
            ContBtnTrg[GwPlayer[player].port] = 0;
            ContStkX[GwPlayer[player].port] = 0;
            ContStkY[GwPlayer[player].port] = 0;
            switch (com->state) {
                case 0:
                    count = 0;
                    for (i = 0; i < MgPlayerNum; i++) {
                        obj = (omObjData *) bashNCash_HammerTbl[i].obj;
                        if (obj != NULL) {
                            posPtr->x = obj->trans.x;
                            posPtr->y = 0.0f;
                            posPtr->z = obj->trans.z;
                            dir = HuAngleWrap(atan2df(posPtr->x, posPtr->z));
                            angles[count++] = dir;
                        }
                    }
                    if (angles[0] > angles[1]) {
                        bashNCash_ValueSwap(&angles[0], &angles[1]);
                    }
                    if (angles[1] > angles[2]) {
                        bashNCash_ValueSwap(&angles[1], &angles[2]);
                    }
                    if (angles[0] > angles[1]) {
                        bashNCash_ValueSwap(&angles[0], &angles[1]);
                    }
                    angle = bashNCash_GapAngleGet(angles);
                    posPtr->x = koopaObj->trans.x;
                    posPtr->z = koopaObj->trans.z;
                    dir = HuAngleWrap(atan2df(posPtr->x, posPtr->z));
                    if ((((angle - dir) < 0.0f) ? -(angle - dir) : (angle - dir)) > 150.0f) {
                        if (((angles[2] - angles[0] < 0.0f) ? -(angles[2] - angles[0]) : (angles[2] - angles[0])) < 150.0f) {
                            print8(8, 0x60, (s32) "TEST");
                            angle += 120.0f;
                        }
                    }
                    x = sindf(angle) * 500.0f;
                    posPtr->x = x;
                    posPtr->y = 0.0f;
                    posPtr->z = cosdf(angle) * 500.0f;
                    posPtr->x -= koopaObj->trans.x;
                    posPtr->z -= koopaObj->trans.z;
                    angle = atan2df(posPtr->x, posPtr->z);
                    dist = HuVecGetLength3F(posPtr);
                    if (work->hitPlayer != -1 && work->hitPlayer != player) {
                        obj = (omObjData *) bashNCash_HammerTbl[work->hitPlayer].obj;
                        posPtr->x = x;
                        posPtr->y = 0.0f;
                        posPtr->z = x;
                        posPtr->x -= obj->trans.x;
                        posPtr->z -= obj->trans.z;
                        dir = HuAngleWrap(atan2df(posPtr->x, posPtr->z));
                        if ((((angle - dir) < 0.0f) ? -(angle - dir) : (angle - dir)) > 180.0f) {
                            turn = 90.0f;
                        } else {
                            turn = -90.0f;
                        }
                        if (angle - dir < 0.0f) {
                            turn = -turn;
                        }
                        angle += turn;
                    }
                    gapPtr = gaps;
                    bashNCash_HammerPlayerDistGet(dists, gapPtr);
                    if (dists[0] < work->radius + 240.0f && dists[1] < work->radius + 240.0f && dists[2] < work->radius + 240.0f) {
                        angle = bashNCash_GapAngleGet(gapPtr);
                        dist = 100.0f;
                    }
                    if (dist > 50.0f) {
                        com->stickX = sindf(angle) * 60.0f;
                        com->stickY = cosdf(angle) * 60.0f;
                    }
                    break;
                case 1:
                    break;
            }
            ContStkX[GwPlayer[player].port] = com->stickX;
            ContStkY[GwPlayer[player].port] = -com->stickY;
        }
    }
}

typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; } ComKoopaWork;
extern f32 bashNCash_ComJumpAngle;

// A computer player in the suit runs away from the players who are near and jumps when all three are near.
void bashNCash_ComKoopaMain(omObjData *obj) {
    u16 near[4];
    f32 dist[4];
    Vec delta;
    Vec *d;
    ComKoopaWork *work;
    ComWork *com;
    KoopaPlayer *koopa;
    omObjData *target;
    u16 index;
    u16 i;
    u16 n;
    u16 count;
    f32 distance;
    f32 angle;
    f32 angle1;
    f32 angle2;
    f32 offset;

    if (mgPlayStat != 1) {
        return;
    }
    work = obj->data;
    index = obj->work[0];
    com = &bashNCash_ComTbl[index];
    koopa = &bashNCash_KoopaWork;
    d = &delta;
    if (!(com->flag & 1)) {
        return;
    }
    com->stickX = com->stickY = 0;
    ContBtn[GwPlayer[index].port] = 0;
    ContBtnTrg[GwPlayer[index].port] = 0;
    ContStkX[GwPlayer[index].port] = 0;
    ContStkY[GwPlayer[index].port] = 0;
    switch (com->state) {
        case 0:
            for (n = 0, i = 0, count = 0; i < MgPlayerNum; i++, n++) {
                target = (omObjData *) bashNCash_HammerTbl[i].obj;
                if (target == NULL) {
                    continue;
                }
                HuVecCopyXYZ(d, target->trans.x, 0.0f, target->trans.z);
                d->x -= obj->trans.x;
                d->y -= 0.0f;
                d->z -= obj->trans.z;
                dist[n] = HuVecGetLength3F(d);
                if (dist[n] < 400.0f) {
                    near[count++] = i;
                }
            }
            HuVecCopyXYZ(d, -obj->trans.x, 0.0f, -obj->trans.z);
            distance = HuVecGetLength3F(d);
            switch (count) {
                case 1:
                    target = (omObjData *) bashNCash_HammerTbl[near[0]].obj;
                    HuVecCopyXYZ(d, target->trans.x, 0.0f, target->trans.z);
                    d->x -= obj->trans.x;
                    d->y -= 0.0f;
                    d->z -= obj->trans.z;
                    angle = HuAngleWrap(atan2df(d->x, d->z) + 180.0f);
                    break;
                case 2:
                    target = (omObjData *) bashNCash_HammerTbl[near[0]].obj;
                    HuVecCopyXYZ(d, target->trans.x, 0.0f, target->trans.z);
                    d->x -= obj->trans.x;
                    d->y -= 0.0f;
                    d->z -= obj->trans.z;
                    angle1 = HuAngleWrap(atan2df(d->x, d->z));
                    target = (omObjData *) bashNCash_HammerTbl[near[1]].obj;
                    HuVecCopyXYZ(d, target->trans.x, 0.0f, target->trans.z);
                    d->x -= obj->trans.x;
                    d->y -= 0.0f;
                    d->z -= obj->trans.z;
                    angle2 = HuAngleWrap(atan2df(d->x, d->z));
                    if (angle2 < angle1) {
                        angle = HuAngleWrap(angle2 + (angle1 - angle2) / 2.0f);
                    } else {
                        angle = HuAngleWrap(angle1 + (angle2 - angle1) / 2.0f);
                    }
                    if ((angle1 - angle2 < 0.0f ? -(angle1 - angle2) : angle1 - angle2) < 180.0f) {
                        angle = HuAngleWrap(angle + 180.0f);
                    }
                    break;
                case 3:
                    if (koopa->jumpWait == 0) {
                        HuVecCopyXYZ(d, -obj->trans.x, 0.0f, -obj->trans.z);
                        angle = HuAngleWrap(atan2df(d->x, d->z));
                        bashNCash_ComJumpAngle = angle;
                        com->trigger |= 0x8000;
                        com->button |= 0x8000;
                        com->jumpTime = 10;
                        com->state = 2;
                        break;
                    }
                case 0:
                default:
                    angle = work->angle;
                    break;
            }
            if (distance > 400.0f && !(com->trigger & 0x8000)) {
                angle1 = HuAngleWrap(angle - 180.0f);
                HuVecCopyXYZ(d, -obj->trans.x, 0.0f, -obj->trans.z);
                angle2 = HuAngleWrap(atan2df(d->x, d->z));
                if ((angle1 - angle2 < 0.0f ? -(angle1 - angle2) : angle1 - angle2) > 180.0f) {
                    offset = -45.0f;
                } else {
                    offset = 45.0f;
                }
                if (angle1 - angle2 < 0.0f) {
                    offset = -offset;
                }
                angle += offset;
            }
            com->stickX = sindf(angle) * 60.0f;
            com->stickY = cosdf(angle) * 60.0f;
            break;
        case 2:
            if (work->fallSpeed == 1000.0f) {
                com->state = 0;
            }
            com->stickX = sindf(bashNCash_ComJumpAngle) * 60.0f;
            com->stickY = cosdf(bashNCash_ComJumpAngle) * 60.0f;
            com->trigger = 0;
            if (com->jumpTime == 0) {
                com->button = 0;
            } else {
                com->jumpTime--;
            }
            break;
    }
    ContBtn[GwPlayer[index].port] = com->button;
    ContBtnTrg[GwPlayer[index].port] = com->trigger;
    ContStkX[GwPlayer[index].port] = com->stickX;
    ContStkY[GwPlayer[index].port] = -com->stickY;
}

typedef struct { char pad_00[0x54]; s8 hitPlayer; } ComHammerWork;

// Never used, because comType is never 2.
void bashNCash_ComHammerWeak(omObjData *obj) {
    Vec delta;
    Vec *d;
    ComHammerWork *work;
    ComWork *com;
    omObjData *target;
    omObjData *other;
    u16 index;
    u16 targetIndex;
    f32 angle;
    f32 otherAngle;
    f32 distance;
    f32 offset;

    if (mgPlayStat != 1) {
        return;
    }
    work = obj->data;
    index = obj->work[0];
    target = bashNCash_KoopaWork.obj;
    targetIndex = target->work[0];
    d = &delta;
    com = &bashNCash_ComTbl[index];
    if (!((u16) com->flag & 1)) {
        return;
    }
    com->trigger = com->button = 0;
    ContBtn[GwPlayer[index].port] = 0;
    ContBtnTrg[GwPlayer[index].port] = 0;
    ContStkX[GwPlayer[index].port] = 0;
    ContStkY[GwPlayer[index].port] = 0;
    switch ((u16) com->state) {
        case 0:
            d->x = target->trans.x;
            d->y = 0.0f;
            d->z = target->trans.z;
            d->x -= obj->trans.x;
            d->z -= obj->trans.z;
            distance = HuVecGetLength3F(d);
            if (distance < 240.0f && distance > 160.0f) {
                angle = atan2df(d->x, d->z);
                com->stickX = sindf(angle) * 60.0f * 0.3f;
                com->stickY = cosdf(angle) * 60.0f * 0.3f;
                com->state = 1;
            } else {
                com->state = 2;
            }
            break;
        case 1:
            d->x = 0.0f;
            d->y = 0.0f;
            d->z = 0.0f;
            if ((u16) bashNCash_HammerHitCheck(obj, target, d) != 0) {
                com->stickX = com->stickY = 0;
                com->trigger |= 0x8000;
            }
            com->state = 0;
            break;
        case 2:
            d->x = target->trans.x;
            d->y = 0.0f;
            d->z = target->trans.z;
            d->x -= obj->trans.x;
            d->z -= obj->trans.z;
            angle = HuAngleWrap(atan2df(d->x, d->z));
            distance = HuVecGetLength3F(d);
            if (work->hitPlayer != -1 && work->hitPlayer != targetIndex) {
                other = (omObjData *) bashNCash_HammerTbl[work->hitPlayer].obj;
                d->x = target->trans.x;
                d->y = 0.0f;
                d->z = target->trans.z;
                d->x -= other->trans.x;
                d->z -= other->trans.z;
                otherAngle = HuAngleWrap(atan2df(d->x, d->z));
                if ((angle - otherAngle < 0.0f ? -(angle - otherAngle) : angle - otherAngle) > 180.0f) {
                    offset = 90.0f;
                } else {
                    offset = -90.0f;
                }
                if (angle - otherAngle < 0.0f) {
                    offset = -offset;
                }
                angle += offset;
            }
            if (distance < 240.0f) {
                angle += 180.0f;
            }
            com->stickX = sindf(angle) * 60.0f;
            com->stickY = cosdf(angle) * 60.0f;
            com->state = 0;
            break;
    }
    ContBtn[GwPlayer[index].port] = com->button;
    ContBtnTrg[GwPlayer[index].port] = com->trigger;
    ContStkX[GwPlayer[index].port] = com->stickX;
    ContStkY[GwPlayer[index].port] = -com->stickY;
}

// Takes a coin that is near, or goes to the suit from the side where the other two are not.
void bashNCash_ComHammerNormal(omObjData *playerObj) {
    f32 angles[2];
    Vec delta;
    Vec *d;
    ComWork *com;
    omObjData *target;
    omObjData *other;
    omObjData *obj;
    omObjData *coinObj;
    u16 index;
    u16 targetIndex;
    ComHammerWork *work;
    u16 i;
    u16 count;
    f32 angle;
    f32 otherAngle;
    f32 distance;
    f32 offset;

    if (mgPlayStat != 1) {
        return;
    }
    work = playerObj->data;
    index = playerObj->work[0];
    target = bashNCash_KoopaWork.obj;
    targetIndex = target->work[0];
    d = &delta;
    com = &bashNCash_ComTbl[index];
    if (!(com->flag & 1)) {
        return;
    }
    com->trigger = com->button = 0;
    ContBtn[GwPlayer[index].port] = 0;
    ContBtnTrg[GwPlayer[index].port] = 0;
    ContStkX[GwPlayer[index].port] = 0;
    ContStkY[GwPlayer[index].port] = 0;
    switch (com->state) {
        case 0:
            if (bashNCash_NearCoinGet(playerObj) != NULL) {
                com->state = 3;
            } else {
                d->x = target->trans.x;
                d->y = 0.0f;
                d->z = target->trans.z;
                d->x -= playerObj->trans.x;
                d->z -= playerObj->trans.z;
                distance = HuVecGetLength3F(d);
                if (distance < 240.0f && distance > 160.0f) {
                    angle = atan2df(d->x, d->z);
                    com->stickX = sindf(angle) * 60.0f * 0.3f;
                    com->stickY = cosdf(angle) * 60.0f * 0.3f;
                    com->state = 1;
                } else {
                    com->state = 2;
                }
            }
            break;
        case 1:
            d->x = 0.0f;
            d->y = 0.0f;
            d->z = 0.0f;
            if ((u16) bashNCash_HammerHitCheck(playerObj, target, d) != 0) {
                com->stickX = com->stickY = 0;
                com->trigger |= 0x8000;
            }
            com->state = 0;
            break;
        case 2:
            for (i = 0, count = 0; i < MgPlayerNum; i++) {
                obj = (omObjData *) bashNCash_HammerTbl[i].obj;
                if (obj == NULL || obj->work[0] == index) {
                    continue;
                }
                d->x = obj->trans.x;
                d->y = 0.0f;
                d->z = obj->trans.z;
                d->x -= target->trans.x;
                d->z -= target->trans.z;
                angles[count++] = HuAngleWrap(atan2df(d->x, d->z));
            }
            angle = HuAngleWrap(angles[1] - angles[0]);
            otherAngle = angles[0] + angle / 2.0f;
            if (angle < 180.0f) {
                otherAngle += 180.0f;
            }
            d->x = sindf(otherAngle) * 200.0f + target->trans.x;
            d->y = 0.0f;
            d->z = cosdf(otherAngle) * 200.0f + target->trans.z;
            d->x -= playerObj->trans.x;
            d->z -= playerObj->trans.z;
            angle = HuAngleWrap(atan2df(d->x, d->z));
            if (work->hitPlayer != -1 && work->hitPlayer != targetIndex) {
                other = (omObjData *) bashNCash_HammerTbl[work->hitPlayer].obj;
                d->x = target->trans.x;
                d->y = 0.0f;
                d->z = target->trans.z;
                d->x -= other->trans.x;
                d->z -= other->trans.z;
                otherAngle = HuAngleWrap(atan2df(d->x, d->z));
                if ((angle - otherAngle < 0.0f ? -(angle - otherAngle) : angle - otherAngle) > 180.0f) {
                    offset = 90.0f;
                } else {
                    offset = -90.0f;
                }
                if (angle - otherAngle < 0.0f) {
                    offset = -offset;
                }
                angle += offset;
            }
            d->x = target->trans.x;
            d->y = 0.0f;
            d->z = target->trans.z;
            d->x -= playerObj->trans.x;
            d->z -= playerObj->trans.z;
            if (HuVecGetLength3F(d) < 240.0f) {
                angle += 180.0f;
            }
            com->stickX = sindf(angle) * 60.0f;
            com->stickY = cosdf(angle) * 60.0f;
            com->state = 0;
            break;
        case 3:
            coinObj = bashNCash_NearCoinGet(playerObj);
            if (coinObj == NULL) {
                com->state = 0;
            } else {
                d->x = coinObj->trans.x;
                d->y = 0.0f;
                d->z = coinObj->trans.z;
                d->x -= playerObj->trans.x;
                d->z -= playerObj->trans.z;
                angle = HuAngleWrap(atan2df(d->x, d->z));
                if (work->hitPlayer != -1) {
                    other = MgPlayerObjs[work->hitPlayer];
                    d->x = coinObj->trans.x;
                    d->y = 0.0f;
                    d->z = coinObj->trans.z;
                    d->x -= other->trans.x;
                    d->z -= other->trans.z;
                    otherAngle = HuAngleWrap(atan2df(d->x, d->z));
                    if ((angle - otherAngle < 0.0f ? -(angle - otherAngle) : angle - otherAngle) > 180.0f) {
                        offset = 90.0f;
                    } else {
                        offset = -90.0f;
                    }
                    if (angle - otherAngle < 0.0f) {
                        offset = -offset;
                    }
                    angle += offset;
                }
                com->stickX = sindf(angle) * 60.0f;
                com->stickY = cosdf(angle) * 60.0f;
            }
            break;
    }
    ContBtn[GwPlayer[index].port] = com->button;
    ContBtnTrg[GwPlayer[index].port] = com->trigger;
    ContStkX[GwPlayer[index].port] = com->stickX;
    ContStkY[GwPlayer[index].port] = -com->stickY;
}

typedef struct { char pad_00[0x3C]; f32 angle; f32 speed; char pad_44[4]; f32 radius; char pad_4C[8]; s8 hitPlayer; } ComHammerHardWork;

// Like ComHammerNormal, but strikes at the place where the suit will be.
void bashNCash_ComHammerHard(omObjData *playerObj) {
    f32 angles[2];
    Vec delta;
    Vec *d;
    ComWork *com;
    omObjData *target;
    omObjData *other;
    omObjData *obj;
    omObjData *coinObj;
    u16 index;
    u16 targetIndex;
    ComHammerHardWork *work;
    ComHammerHardWork *targetWork;
    KoopaPlayer *koopa;
    u16 i;
    u16 count;
    f32 angle;
    f32 otherAngle;
    f32 distance;
    f32 speed;
    f32 offset;

    if (mgPlayStat != 1) {
        return;
    }
    work = playerObj->data;
    index = playerObj->work[0];
    target = bashNCash_KoopaWork.obj;
    targetWork = target->data;
    koopa = &bashNCash_KoopaWork;
    targetIndex = target->work[0];
    d = &delta;
    com = &bashNCash_ComTbl[index];
    if (!(com->flag & 1)) {
        return;
    }
    com->trigger = com->button = 0;
    ContBtn[GwPlayer[index].port] = 0;
    ContBtnTrg[GwPlayer[index].port] = 0;
    ContStkX[GwPlayer[index].port] = 0;
    ContStkY[GwPlayer[index].port] = 0;
    switch (com->state) {
        case 0:
            if (bashNCash_NearCoinGet(playerObj) != NULL) {
                com->state = 3;
            } else {
                d->x = target->trans.x;
                d->y = 0.0f;
                d->z = target->trans.z;
                d->x -= playerObj->trans.x;
                d->z -= playerObj->trans.z;
                distance = HuVecGetLength3F(d);
                if (distance < 240.0f && distance > 160.0f) {
                    com->state = 1;
                } else {
                    com->state = 2;
                }
            }
            break;
        case 1:
            speed = targetWork->speed * 12.0f;
            d->x = sindf(targetWork->angle) * speed + target->trans.x;
            d->y = 0.0f;
            d->z = cosdf(targetWork->angle) * speed + target->trans.z;
            d->x -= playerObj->trans.x;
            d->z -= playerObj->trans.z;
            distance = HuVecGetLength3F(d);
            angle = atan2df(d->x, d->z);
            if (distance < 160.0f) {
                angle += 180.0f;
            }
            HuVecCopyXYZ(d, target->trans.x, 0.0f, target->trans.x);
            d->x -= playerObj->trans.x;
            d->y -= 0.0f;
            d->z -= playerObj->trans.z;
            if (HuVecGetLength3F(d) < targetWork->radius + work->radius) {
                angle = HuAngleWrap(atan2df(d->x, d->z) + 180.0f);
            }
            com->stickX = sindf(angle) * 60.0f;
            com->stickY = cosdf(angle) * 60.0f;
            if (koopa->hitWait != 0) {
                com->stickX = com->stickY = 0;
                com->state = 0;
            } else {
                d->x = sindf(targetWork->angle) * speed;
                d->y = 0.0f;
                d->z = cosdf(targetWork->angle) * speed;
                if ((u16) bashNCash_HammerHitCheck(playerObj, target, d) != 0) {
                    com->stickX = com->stickY = 0;
                    com->trigger |= 0x8000;
                    com->state = 0;
                }
            }
            break;
        case 2:
            for (i = 0, count = 0; i < MgPlayerNum; i++) {
                obj = (omObjData *) bashNCash_HammerTbl[i].obj;
                if (obj == NULL || obj->work[0] == index) {
                    continue;
                }
                d->x = obj->trans.x;
                d->y = 0.0f;
                d->z = obj->trans.z;
                d->x -= target->trans.x;
                d->z -= target->trans.z;
                angles[count++] = HuAngleWrap(atan2df(d->x, d->z));
            }
            angle = HuAngleWrap(angles[1] - angles[0]);
            otherAngle = angles[0] + angle / 2.0f;
            if (angle < 180.0f) {
                otherAngle += 180.0f;
            }
            d->x = sindf(otherAngle) * 200.0f + target->trans.x;
            d->y = 0.0f;
            d->z = cosdf(otherAngle) * 200.0f + target->trans.z;
            d->x -= playerObj->trans.x;
            d->z -= playerObj->trans.z;
            angle = HuAngleWrap(atan2df(d->x, d->z));
            if (work->hitPlayer != -1 && work->hitPlayer != targetIndex) {
                other = (omObjData *) bashNCash_HammerTbl[work->hitPlayer].obj;
                d->x = target->trans.x;
                d->y = 0.0f;
                d->z = target->trans.z;
                d->x -= other->trans.x;
                d->z -= other->trans.z;
                otherAngle = HuAngleWrap(atan2df(d->x, d->z));
                if ((angle - otherAngle < 0.0f ? -(angle - otherAngle) : angle - otherAngle) > 180.0f) {
                    offset = 90.0f;
                } else {
                    offset = -90.0f;
                }
                if (angle - otherAngle < 0.0f) {
                    offset = -offset;
                }
                angle += offset;
            }
            d->x = target->trans.x;
            d->y = 0.0f;
            d->z = target->trans.z;
            d->x -= playerObj->trans.x;
            d->z -= playerObj->trans.z;
            if (HuVecGetLength3F(d) < 240.0f) {
                angle += 180.0f;
            }
            com->stickX = sindf(angle) * 60.0f;
            com->stickY = cosdf(angle) * 60.0f;
            com->state = 0;
            break;
        case 3:
            coinObj = bashNCash_NearCoinGet(playerObj);
            if (coinObj == NULL) {
                com->state = 0;
            } else {
                d->x = coinObj->trans.x;
                d->y = 0.0f;
                d->z = coinObj->trans.z;
                d->x -= playerObj->trans.x;
                d->z -= playerObj->trans.z;
                angle = HuAngleWrap(atan2df(d->x, d->z));
                if (work->hitPlayer != -1) {
                    other = MgPlayerObjs[work->hitPlayer];
                    d->x = coinObj->trans.x;
                    d->y = 0.0f;
                    d->z = coinObj->trans.z;
                    d->x -= other->trans.x;
                    d->z -= other->trans.z;
                    otherAngle = HuAngleWrap(atan2df(d->x, d->z));
                    if ((angle - otherAngle < 0.0f ? -(angle - otherAngle) : angle - otherAngle) > 180.0f) {
                        offset = 90.0f;
                    } else {
                        offset = -90.0f;
                    }
                    if (angle - otherAngle < 0.0f) {
                        offset = -offset;
                    }
                    angle += offset;
                }
                com->stickX = sindf(angle) * 60.0f;
                com->stickY = cosdf(angle) * 60.0f;
            }
            break;
    }
    ContBtn[GwPlayer[index].port] = com->button;
    ContBtnTrg[GwPlayer[index].port] = com->trigger;
    ContStkX[GwPlayer[index].port] = com->stickX;
    ContStkY[GwPlayer[index].port] = -com->stickY;
}

typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; f32 speed; char pad_44[0xE]; u8 kind; char pad_53; u8 activeF; } CoinDropWork;
typedef struct { char pad_00[0x58]; s8 playerNo; } PlayerNoWork;
typedef struct {
    s32 obj;
    u16 time;
    char pad_06[2];
    s32 unk_08;
} CoinData;
extern CoinData bashNCash_CoinTbl[];

// Lets a coin (kind 3) or a bag of coins (kind 6) fall out of the suit, in the direction of the player. Returns 0 if
// none is free.
u16 bashNCash_CoinDrop(omObjData *koopaObj, omObjData *player, s32 kind) {
    Vec dir;
    omObjData *obj;
    CoinDropWork *work;
    CoinData *coin;
    s32 i;

    if (mgPlayStat != 1) {
        return 0;
    }
    for (i = 0; i < MgObjNum; i++) {
        obj = MgObjs[i];
        work = obj->data;
        if (work->activeF == 0 && kind == work->kind) {
            break;
        }
    }
    if (i >= MgObjNum) {
        return 0;
    }
    coin = &bashNCash_CoinTbl[obj->work[0]];
    obj->trans.x = koopaObj->trans.x;
    obj->trans.y = koopaObj->trans.y + 200.0f;
    obj->trans.z = koopaObj->trans.z;
    Hu3DModelPosSet(obj->model[0], player->trans.x, player->trans.y, player->trans.z);
    Hu3DModelPosSet(obj->model[1], player->trans.x, 0.0f, player->trans.z);
    dir.x = player->trans.x;
    dir.z = player->trans.z;
    dir.x -= koopaObj->trans.x;
    dir.z -= koopaObj->trans.z;
    work->angle = atan2df(dir.x, dir.z);
    if (_CheckFlag(FLAG_BOWSER_GAME) != 0) {
        CharFXPlayPlayer(0x45F, ((PlayerNoWork *) koopaObj->data)->playerNo);
        work->speed = 0.0f;
        work->fallSpeed = -1.1f;
    } else {
        work->speed = 17.5f;
        work->fallSpeed = -1.7f;
    }
    work->activeF = 1;
    coin->time = 150;
    Hu3DModelAttrChange(obj->model[0], 4, 0);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    return 1;
}

s32 bashNCash_KoopaCoinGet(void) {
    s32 playerNo = bashNCash_KoopaPlayerNo;

    return bashNCash_KoopaCoin + GwPlayer[playerNo].coins_mg;
}

// Five coins at once, or single coins when there are less than five.
void bashNCash_KoopaCoinLose(omObjData *koopaObj, omObjData *player) {
    s32 playerNo = koopaObj->work[0];
    KoopaPlayer *koopa = &bashNCash_KoopaWork;
    PlayerNoWork *work = MgPlayerObjs[playerNo]->data;
    s32 coins = bashNCash_KoopaCoinGet();
    s32 amount;

    if (coins != 0) {
        if (coins >= 5) {
            if (bashNCash_CoinDrop(koopaObj, player, 6)) {
                if (bashNCash_KoopaCoin >= 5) {
                    bashNCash_KoopaCoin -= 5;
                } else {
                    amount = 5 - koopa->coin;
                    koopa->coin = 0;
                    GwPlayer[work->playerNo].coins_mg -= amount;
                }
                if (coins == 5) {
                    bashNCash_NoCoinF = 1;
                }
            }
        } else if (bashNCash_CoinDrop(koopaObj, player, 3)) {
            if (koopa->coin != 0) {
                koopa->coin--;
            } else {
                GwPlayer[work->playerNo].coins_mg--;
            }
            if (--coins == 0) {
                bashNCash_NoCoinF = 1;
            }
        }
    }
}

typedef struct {
    /* 0x00 */ char pad_00[88];
    /* 0x58 */ s8 playerNo;
} HitPlayerWork;
void MgPlayerEffectPlay(omObjData *obj, u8 index, f32 x, f32 y, f32 z, f32 rotX, f32 rotY);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);

void bashNCash_KoopaHitEffect(omObjData *obj) {
    HitPlayerWork *work;

    work = obj->data;
    omVibrate((s16) work->playerNo, 0x14, 0, 0x14);
    MgPlayerEffectPlay(obj, 7, obj->trans.x, obj->trans.y, obj->trans.z, 0.0f, 0.0f);
    HuAudFXPlayPlayerChecked(0x24E, (s16) work->playerNo);
}

typedef struct { u16 time; char pad_02[0x12]; } AttackTimeWork;
typedef struct { char pad_00[0x3C]; f32 angle; f32 speed; } HammerSwingWork;
// KoopaWork.hitWait.
extern u16 bashNCash_KoopaHitWait;
extern AttackTimeWork bashNCash_HammerAttackTime[];
f32 MgFloorStandCheck(omObjData *obj, f32 rotY, f32 x, f32 y, f32 z);
extern f32 MgFloorPushX;
extern f32 MgFloorPushZ;

// The hammer can hit in frames 12 to 22 of the swing.
void bashNCash_HammerSwingMain(omObjData *obj) {
    Vec pos;
    omObjData *target;
    HammerSwingWork *work;
    s32 count;
    if (MgPlayerStateGet(obj) == 0 && obj->work[1] != 0) {
        Vec *posPtr = &pos;
        target = bashNCash_KoopaWork.obj;
        work = obj->data;
        MgFloorPushX = MgFloorPushZ = 0.0f;
        MgFloorStandCheck(obj, work->angle, obj->trans.x, obj->trans.y, obj->trans.z);
        obj->trans.x += sindf(work->angle) * work->speed + MgFloorPushX;
        obj->trans.z += cosdf(work->angle) * work->speed + MgFloorPushZ;
        count = bashNCash_HammerAttackTime[obj->work[0]].time;
        bashNCash_HammerAttackTime[obj->work[0]].time++;
        if (count >= 12 && count < 23 && bashNCash_KoopaHitWait == 0) {
            posPtr->x = 0.0f;
            posPtr->y = 0.0f;
            posPtr->z = 0.0f;
            if ((u16) bashNCash_HammerHitCheck(obj, target, posPtr) != 0) {
                target->work[1] = 1;
                MgPlayerSquashStart(target, 2);
                bashNCash_KoopaCoinLose(target, obj);
                bashNCash_KoopaHitWait = 60;
                bashNCash_KoopaHitEffect(target);
            }
        }
    }
}

// 1 = the suit is empty and no coin lies around.
s32 bashNCash_CoinGoneCheck(void) {
    omObjData *obj;
    s32 i;

    for (i = 0; i < MgObjNum; i++) {
        obj = (omObjData *) MgObjs[i];
        if (((CoinActiveWork *) obj->data)->activeF != 0) {
            return 0;
        }
    }
    return bashNCash_KoopaCoinGet() == 0;
}

typedef struct {
    /* 0x00 */ char pad_00[36];
    /* 0x24 */ u8 flashSpr;
    /* 0x25 */ char pad_25[47];
    /* 0x54 */ u8 activeF;
} CoinKillWork;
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

// A coin vanishes with a flash.
void bashNCash_CoinKill(omObjData *obj, void *pos) {
    CoinPos *place = pos;
    CoinKillWork *work;

    work = obj->data;
    if (work->activeF != 0) {
        Hu3DModelAttrChange(((CoinModels *) obj->model)->flash, 4, 0);
        HmfSprFrameSet((s16) work->flashSpr, 0);
        HmfSprAttrChange((s16) work->flashSpr, 4, 4);
        Hu3DModelPosSet(((CoinModels *) obj->model)->flash, place->x, place->y, place->z);
        Hu3DModelScaleSet(((CoinModels *) obj->model)->flash, 10.0f, 10.0f, 10.0f);
        work->activeF = 0;
        MgPlayerModelDispSet(obj, 0, 0);
        MgPlayerModelDispSet(obj, 1, 0);
    }
}

// Removes all coins that are left.
void bashNCash_CoinKillAll(void) {
    Vec pos;
    Vec *posPtr = &pos;
    omObjData *obj;
    s32 i;

    for (i = 0; i < MgObjNum; i++) {
        obj = (omObjData *) MgObjs[i];
        posPtr->x = obj->trans.x;
        posPtr->y = obj->trans.y;
        posPtr->z = obj->trans.z;
        bashNCash_CoinKill(obj, posPtr);
    }
}

typedef struct {
    /* 0x00 */ char pad_00[60];
    /* 0x3C */ f32 angle;
} SpinWork;
typedef struct {
    /* 0x00 */ char pad_00[11];
    /* 0x0B */ u8 stickX;
    /* 0x0C */ char pad_0C;
    /* 0x0D */ u8 stickY;
} ComStickWork;
typedef struct {
    u16 time;
    char pad_02[18];
} SpinTimeWork;
extern SpinTimeWork bashNCash_HammerSpinTime[];
typedef struct {
    s32 flag;
    char pad_04[16];
} SpinFlagWork;
extern SpinFlagWork bashNCash_HammerFlag[];

// Unused in the game: turns a player around for 46 frames.
void bashNCash_HammerSpin(omObjData *obj) {
    ComInitWork *com;
    u8 no;
    u8 no2;
    u8 no3;
    SpinWork *work;

    work = obj->data;
    no = obj->work[0];
    if ((u16) bashNCash_HammerSpinTime[no].time >= 0x2E) {
        bashNCash_HammerFlag[no].flag = bashNCash_HammerFlag[no].flag & ~1;
        return;
    }
    work->angle = (f32) (work->angle + 16.0f);
    no2 = obj->work[0];
    bashNCash_HammerSpinTime[no2].time = bashNCash_HammerSpinTime[no2].time + 1;
    no3 = obj->work[0];
    com = &bashNCash_ComTbl[no3];
    com->stickX = 0;
    com->stickY = 0;
    com->button = 0;
    com->trigger = 0;
    ContBtn[GwPlayer[no3].port] = com->button;
    ContBtnTrg[GwPlayer[no3].port] = com->trigger;
    ContStkX[GwPlayer[no3].port] = (s8) ((ComStickWork *) com)->stickX;
    ContStkY[GwPlayer[no3].port] = -(s8) ((ComStickWork *) com)->stickY;
}

typedef struct { char pad_00[0x2C]; u8 flashSpr; } HammerFlashWork;
extern f32 bashNCash_HammerSpeedY[];
extern f32 bashNCash_HammerAngle[];
// Players who have a hammer.
extern omObjData *bashNCash_HammerObj[];

// The hammer flies away and vanishes when it reaches the ground.
void bashNCash_HammerFly(omObjData *obj) {
    s32 no = obj->work[0];
    HammerFlashWork *work;

    obj->trans.y += bashNCash_HammerSpeedY[no];
    bashNCash_HammerSpeedY[no] -= 5.0f;
    if (obj->trans.y < 0.0f) {
        obj->trans.y = 0.0f;
        work = bashNCash_HammerObj[no]->data;
        Hu3DModelAttrChange(bashNCash_HammerObj[no]->model[11], 4, 0);
        HmfSprFrameSet(work->flashSpr, 0);
        HmfSprAttrChange(work->flashSpr, 4, 4);
        Hu3DModelPosSet(bashNCash_HammerObj[no]->model[11], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelScaleSet(bashNCash_HammerObj[no]->model[11], 5.0f, 5.0f, 5.0f);
        Hu3DModelAttrChange(bashNCash_HammerObj[no]->model[10], 4, 4);
        obj->func_ptr = NULL;
    }
    obj->trans.x += sindf(bashNCash_HammerAngle[no]) * 10.0f;
    obj->trans.z += cosdf(bashNCash_HammerAngle[no]) * 10.0f;
    Hu3DModelPosSet(bashNCash_HammerModel[no], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(bashNCash_HammerModel[no], obj->rot.x, obj->rot.y, obj->rot.z);
    obj->rot.x += 60.0f;
}

// Starts a hammer that was thrown.
void bashNCash_HammerFlyInit(omObjData *obj) {
    Vec pos;

    obj->trans.x = HmfModelData[bashNCash_HammerModel[bashNCash_HammerThrowNo]].posX;
    obj->trans.y = HmfModelData[bashNCash_HammerModel[bashNCash_HammerThrowNo]].posY;
    obj->trans.z = HmfModelData[bashNCash_HammerModel[bashNCash_HammerThrowNo]].posZ;
    obj->rot.x = HmfModelData[bashNCash_HammerModel[bashNCash_HammerThrowNo]].rotX;
    obj->rot.y = HmfModelData[bashNCash_HammerModel[bashNCash_HammerThrowNo]].rotY;
    obj->rot.z = HmfModelData[bashNCash_HammerModel[bashNCash_HammerThrowNo]].rotZ;
    HuVecCopyXYZ(&pos, -obj->trans.x, 0.0f, -obj->trans.z);
    bashNCash_HammerAngle[bashNCash_HammerThrowNo] = atan2df(pos.x, pos.z) + 20.0f;
    bashNCash_HammerSpeedY[bashNCash_HammerThrowNo] = 30.0f;
    obj->work[0] = bashNCash_HammerThrowNo++;
    obj->func_ptr = bashNCash_HammerFly;
}

typedef struct { void (*funcs[3])(omObjData *); } ComHammerFuncs;
typedef struct { char pad_00[0x3C]; f32 angle; s32 speed; char pad_44[0x14]; s8 playerNo; } HammerMainWork;
void Hu3DMotionOverlayClear(s16 modelId);
void bashNCash_ScoreSet(s32 arg0, s32 arg1);
void Hu3DMotionOverlaySet(s16 modelId, s16 motion, s16 attr);

// Runs one of the three players with a hammer.
void bashNCash_HammerPlayerMain(omObjData *obj) {
    ComHammerFuncs comFunc = { { bashNCash_ComHammerHard, bashNCash_ComHammerNormal, bashNCash_ComHammerWeak } };
    HammerMainWork *work = obj->data;
    s32 playerNo = obj->work[0];
    HammerPlayer *hammer = &bashNCash_HammerTbl[playerNo];
    ComWork *com = &bashNCash_ComTbl[playerNo];

    com->padButton = ContBtn[GwPlayer[playerNo].port];
    com->padTrigger = ContBtnTrg[GwPlayer[playerNo].port];
    com->padStickX = ContStkX[GwPlayer[playerNo].port];
    com->padStickY = ContStkY[GwPlayer[playerNo].port];
    bashNCash_ScoreSet(playerNo, GwPlayer[playerNo].coins + GwPlayer[playerNo].coins_mg);
    comFunc.funcs[hammer->comType](obj);
    if (MgPlayerStateGet(obj) != 0 && obj->work[1] != 0) {
        obj->work[1] = 0;
        Hu3DMotionOverlaySet(obj->model[0], HmfModelData[obj->motion[35]].motionNo, 1);
        MgPlayerMotionSet(obj, 0);
    }
    bashNCash_HammerSwingMain(obj);
    if (bashNCash_FinishReqF == 0) {
        if (mgPlayStat == 1) {
            if (hammer->waitTime != 0) {
                hammer->waitTime--;
            }
            if (hammer->seTime != 0) {
                hammer->seTime--;
                if (hammer->seTime == 0) {
                    HuAudFXPlayPlayerChecked(0x24D, work->playerNo);
                }
            }
            if ((ContBtnTrg[GwPlayer[playerNo].port] & 0x8000) && hammer->waitTime == 0) {
                if (((s32 (*)(omObjData *, u16)) MgPlayerMotionSet)(obj, 36) == 1) {
                    obj->work[1] = 1;
                    hammer->attackTime = 0;
                    hammer->waitTime = 0;
                    hammer->seTime = 15;
                    work->speed = 0;
                    Hu3DMotionOverlayClear(obj->model[0]);
                }
            }
        }
    } else {
        ContBtn[GwPlayer[playerNo].port] = 0;
        ContBtnTrg[GwPlayer[playerNo].port] = 0;
        ContStkX[GwPlayer[playerNo].port] = 0;
        ContStkY[GwPlayer[playerNo].port] = 0;
        if (bashNCash_HammerThrowNum != 0) {
            bashNCash_HammerThrowNum--;
            Hu3DMotionOverlayClear(obj->model[0]);
            Hu3DModelAttrChange(obj->model[10], 0x4000, 0);
            omAddObj(7, 0, 0, -1, bashNCash_HammerFlyInit);
            Hu3DModelPosSet(obj->model[10], obj->trans.x, obj->trans.y + 100.0f, obj->trans.z);
            Hu3DModelRotSet(obj->model[10], obj->rot.x, work->angle, obj->rot.z);
            if (_CheckFlag(FLAG_ISLAND) == 0) {
                work->angle = 0.0f;
                HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, work->angle, work->angle, work->angle);
                if (_CheckFlag(FLAG_BOWSER_GAME) != 0) {
                    if (GwPlayer[((HammerMainWork *) MgPlayerObjs[bashNCash_KoopaPlayerNo]->data)->playerNo].coins_mg < 0) {
                        MgPlayerMotionSet(obj, 13);
                    } else {
                        MgPlayerMotionSet(obj, 14);
                    }
                } else if (GwPlayer[playerNo].coins_mg != 0) {
                    MgPlayerMotionSet(obj, 13);
                } else {
                    MgPlayerMotionSet(obj, 14);
                }
            }
        }
    }
    MgPlayerMain(obj);
    ContBtn[GwPlayer[playerNo].port] = com->padButton;
    ContBtnTrg[GwPlayer[playerNo].port] = com->padTrigger;
    ContStkX[GwPlayer[playerNo].port] = com->padStickX;
    ContStkY[GwPlayer[playerNo].port] = com->padStickY;
}

typedef struct {
    char pad_00[0x50];
    u16 flags;
    char pad_52[6];
    s8 playerNo;
    char pad_59[0x43];
    u16 unk_9C;
} KoopaMainWork;
typedef struct { void (*funcs[2])(omObjData *); } ComKoopaFuncs;

// Runs the single player in the Bowser suit.
void bashNCash_KoopaMain(omObjData *koopaObj) {
    Vec pos;
    ComKoopaFuncs comFunc;
    s32 playerNo;
    KoopaMainWork *work;
    KoopaPlayer *koopa;
    ComWork *com;
    Vec *posPtr;
    omObjData *obj;
    s32 quarter;
    s32 i;
    s32 isInside;
    f32 angle;
    f32 scale;

    comFunc.funcs[0] = bashNCash_ComKoopaMain;
    comFunc.funcs[1] = bashNCash_ComKoopaMain2;
    playerNo = koopaObj->work[0];
    work = koopaObj->data;
    koopa = &bashNCash_KoopaWork;
    com = &bashNCash_ComTbl[playerNo];
    posPtr = &pos;
    com->padButton = ContBtn[GwPlayer[playerNo].port];
    com->padTrigger = ContBtnTrg[GwPlayer[playerNo].port];
    com->padStickX = ContStkX[GwPlayer[playerNo].port];
    com->padStickY = ContStkY[GwPlayer[playerNo].port];
    bashNCash_ScoreSet(playerNo, bashNCash_KoopaCoin + GwPlayer[playerNo].coins_mg);
    if (work->unk_9C > 60 && koopaObj->work[3] == 0) {
        koopaObj->work[3] = 1;
        HuAudFXPlayPlayerChecked(0x24F, work->playerNo);
    }
    if ((work->flags & 3) == 0) {
        koopaObj->work[3] = 0;
    }
    if (koopa->hitWait != 0) {
        koopa->hitWait--;
    }
    comFunc.funcs[0](koopaObj);
    if (koopa->jumpWait != 0) {
        if ((u8) bashNCash_PlayerStandCheck((u16) playerNo)) {
            koopa->jumpWait--;
        }
        ContBtnTrg[GwPlayer[koopaObj->work[0]].port] &= 0x7FFF;
    }
    if ((ContBtnTrg[GwPlayer[koopaObj->work[0]].port] & 0x8000) && koopa->jumpWait == 0 && (work->flags & 6) == 0) {
        koopa->jumpWait = 30;
    }
    Hu3DModelScaleSet(koopaObj->model[1], 1.0f, 1.0f, 1.0f);
    if (bashNCash_FinishReqF != 0) {
        ContBtn[GwPlayer[playerNo].port] = 0;
        ContBtnTrg[GwPlayer[playerNo].port] = 0;
        ContStkX[GwPlayer[playerNo].port] = 0;
        ContStkY[GwPlayer[playerNo].port] = 0;
        if ((u8) bashNCash_PlayerStandCheck((u16) playerNo) == 0) {
            for (quarter = 0; quarter < 4; quarter++) {
                for (i = 0; i < 4; i++) {
                    if (bashNCash_KoopaPlayerNo != i) {
                        obj = MgPlayerObjs[i];
                        isInside = 0;
                        switch (quarter) {
                            case 0:
                                if (obj->trans.x >= 0.0f && obj->trans.z >= 0.0f) {
                                    isInside = 1;
                                }
                                break;
                            case 1:
                                if (obj->trans.x < 0.0f && obj->trans.z >= 0.0f) {
                                    isInside = 1;
                                }
                                break;
                            case 2:
                                if (obj->trans.x >= 0.0f && obj->trans.z < 0.0f) {
                                    isInside = 1;
                                }
                                break;
                            case 3:
                                if (obj->trans.x < 0.0f && obj->trans.z < 0.0f) {
                                    isInside = 1;
                                }
                                break;
                        }
                        if (isInside) {
                            break;
                        }
                    }
                }
                if (i >= 4) {
                    break;
                }
            }
            if (quarter >= 4) {
                quarter = 0;
            }
            HuVecCopyXYZ(posPtr, bashNCash_AwayPosTbl[quarter].x, 0.0f, bashNCash_AwayPosTbl[quarter].y);
            posPtr->x -= koopaObj->trans.x;
            posPtr->y -= 0.0f;
            posPtr->z -= koopaObj->trans.z;
            angle = HuAngleWrap(atan2df(posPtr->x, posPtr->z));
            ContStkX[GwPlayer[playerNo].port] = sindf(angle) * 60.0f;
            ContStkY[GwPlayer[playerNo].port] = -(cosdf(angle) * 60.0f);
        }
    }
    MgPlayerMain(koopaObj);
    ContBtn[GwPlayer[playerNo].port] = com->padButton;
    ContBtnTrg[GwPlayer[playerNo].port] = com->padTrigger;
    ContStkX[GwPlayer[playerNo].port] = com->padStickX;
    ContStkY[GwPlayer[playerNo].port] = com->padStickY;
    scale = HmfModelData[koopaObj->model[1]].scaleX * 2.0f;
    Hu3DModelScaleSet(koopaObj->model[1], scale, 1.0f, scale);
}

extern Vec bashNCash_ShakePos;
extern Vec bashNCash_ShakeAt;

// Shakes the camera until the time is over.
void bashNCash_CameraShake(omObjData *obj) {
    f32 offset = sindf(obj->work[0]) * obj->work[1];

    bashNCash_CameraPos.x = offset + bashNCash_ShakePos.x;
    bashNCash_CameraAt.x = offset + bashNCash_ShakeAt.x;
    obj->work[0] += 30;
    if (obj->work[0] > 180) {
        obj->work[0] += 76;
        obj->work[1] >>= 1;
        obj->work[2]--;
        if (obj->work[2] == 0) {
            omDelObj(obj);
            bashNCash_CameraPos.x = bashNCash_ShakePos.x;
            bashNCash_CameraAt.x = bashNCash_ShakeAt.x;
        }
    }
}

void bashNCash_CameraShakeStart(void) {
    omObjData *obj;

    bashNCash_ShakePos.x = bashNCash_CameraPos.x;
    bashNCash_ShakeAt.x = bashNCash_CameraAt.x;
    obj = omAddObj(0x64, 0, 0, -1, bashNCash_CameraShake);
    obj->work[0] = 0x5A;
    obj->work[1] = 0x19;
    obj->work[2] = 3;
}

typedef struct { char pad_00[0x4C]; u8 state; u8 time; } OpeningWork;
typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; } OpeningPlayer;
extern Vec bashNCash_CameraPosStart;
extern Vec bashNCash_CameraAtStart;
extern Vec bashNCash_CameraUpStart;
extern f32 bashNCash_CameraAngle;
extern f32 bashNCash_CameraDist;
// This and the next three are the pad fields of ComTbl[0].
extern s16 bashNCash_KeepStickX;
extern s16 bashNCash_KeepStickY;
extern u16 bashNCash_KeepTrigger;
extern u16 bashNCash_KeepButton;

// The camera flies around the player in the suit, who then jumps once.
void bashNCash_OpeningMain(OpeningWork *obj) {
    omObjData *player = bashNCash_KoopaWork.obj;
    OpeningPlayer *work = player->data;

    switch (obj->state) {
        case 0:
            if (obj->time++ >= 0x10) {
                obj->state = 1;
                obj->time = 0;
            }
            bashNCash_CameraAngle = HuAngleWrap(work->angle + 180.0f);
            bashNCash_CameraDist = 150.0f;
            bashNCash_CameraPos.x = sindf(bashNCash_CameraAngle) * bashNCash_CameraDist + player->trans.x;
            bashNCash_CameraPos.y = 400.0f;
            bashNCash_CameraPos.z = cosdf(bashNCash_CameraAngle) * bashNCash_CameraDist + player->trans.z;
            bashNCash_CameraAt.x = player->trans.x;
            bashNCash_CameraAt.y = player->trans.y;
            bashNCash_CameraAt.z = player->trans.z;
            bashNCash_CameraUp.x = 0.0f;
            bashNCash_CameraUp.y = 1.0f;
            bashNCash_CameraUp.z = 0.0f;
            break;
        case 1:
            if (obj->time++ >= 0x1F) {
                obj->state = 2;
                obj->time = 0;
            } else {
                bashNCash_CameraPos.x = sindf(bashNCash_CameraAngle) * bashNCash_CameraDist + player->trans.x;
                bashNCash_CameraPos.y -= 6.6666665f;
                bashNCash_CameraPos.z = cosdf(bashNCash_CameraAngle) * bashNCash_CameraDist + player->trans.z;
                bashNCash_CameraDist += 10.0f;
                bashNCash_CameraAngle -= 6.0f;
            }
            break;
        case 2:
            if (obj->time++ >= 0x1E) {
                obj->state = 3;
                obj->time = 0;
                bashNCash_CameraPosStart.x = bashNCash_CameraPos.x;
                bashNCash_CameraPosStart.y = bashNCash_CameraPos.y;
                bashNCash_CameraPosStart.z = bashNCash_CameraPos.z;
                bashNCash_CameraAtStart.x = bashNCash_CameraAt.x;
                bashNCash_CameraAtStart.y = bashNCash_CameraAt.y;
                bashNCash_CameraAtStart.z = bashNCash_CameraAt.z;
                bashNCash_CameraUpStart.x = bashNCash_CameraUp.x;
                bashNCash_CameraUpStart.y = bashNCash_CameraUp.y;
                bashNCash_CameraUpStart.z = bashNCash_CameraUp.z;
                PlayMusic(0x1B);
            }
            bashNCash_CameraAt.y += 6.6666665f;
            break;
        case 3:
            if (obj->time++ >= 0x1D) {
                obj->state = 4;
                obj->time = 0;
            }
            bashNCash_CameraPos.x += (15.0f - bashNCash_CameraPosStart.x) / 30.0f;
            bashNCash_CameraPos.y += (1017.032f - bashNCash_CameraPosStart.y) / 30.0f;
            bashNCash_CameraPos.z += (1476.153f - bashNCash_CameraPosStart.z) / 30.0f;
            bashNCash_CameraAt.x += (15.0f - bashNCash_CameraAtStart.x) / 30.0f;
            bashNCash_CameraAt.y += (0.0f - bashNCash_CameraAtStart.y) / 30.0f;
            bashNCash_CameraAt.z += (-105.0f - bashNCash_CameraAtStart.z) / 30.0f;
            bashNCash_CameraUp.x += (0.0f - bashNCash_CameraUpStart.x) / 30.0f;
            bashNCash_CameraUp.y += (0.841039f - bashNCash_CameraUpStart.y) / 30.0f;
            bashNCash_CameraUp.z += (-0.5409745f - bashNCash_CameraUpStart.z) / 30.0f;
            break;
        case 4:
            bashNCash_KeepButton = ContBtn[GwPlayer[bashNCash_KoopaPlayerNo].port];
            bashNCash_KeepTrigger = ContBtnTrg[GwPlayer[bashNCash_KoopaPlayerNo].port];
            bashNCash_KeepStickX = ContStkX[GwPlayer[bashNCash_KoopaPlayerNo].port];
            bashNCash_KeepStickY = ContStkY[GwPlayer[bashNCash_KoopaPlayerNo].port];
            ContBtn[GwPlayer[bashNCash_KoopaPlayerNo].port] = 0;
            ContBtnTrg[GwPlayer[bashNCash_KoopaPlayerNo].port] = 0;
            ContStkX[GwPlayer[bashNCash_KoopaPlayerNo].port] = 0;
            ContStkY[GwPlayer[bashNCash_KoopaPlayerNo].port] = 0;
            ContBtnTrg[GwPlayer[bashNCash_KoopaPlayerNo].port] |= 0x8000;
            MgPlayStatGameSet();
            MgPlayStatUpdate();
            MgPlayerMain(player);
            MgPlayStatInitSet();
            MgPlayStatUpdate();
            ContBtn[GwPlayer[bashNCash_KoopaPlayerNo].port] = bashNCash_KeepButton;
            ContBtnTrg[GwPlayer[bashNCash_KoopaPlayerNo].port] = bashNCash_KeepTrigger;
            ContStkX[GwPlayer[bashNCash_KoopaPlayerNo].port] = bashNCash_KeepStickX;
            ContStkY[GwPlayer[bashNCash_KoopaPlayerNo].port] = bashNCash_KeepStickY;
            obj->state = 5;
            break;
        case 5:
            if (work->fallSpeed == 1000.0f) {
                PlaySound(0x253);
                bashNCash_CameraShakeStart();
                obj->state = 6;
            }
            break;
    }
    bashNCash_CameraF = 1;
}

void bashNCash_OpeningInit(omObjData *obj) {
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->func_ptr = bashNCash_OpeningMain;
}

typedef struct { char pad_00[0x48]; f32 radius; char pad_4C[4]; s32 unk_50; } CoinPushWork;
s32 HuVecNormalizeCheck(Vec *v);

// Pushes a coin away from the players.
void bashNCash_CoinPlayerPush(omObjData *coinObj, Vec *pos) {
    CoinPushWork *work = coinObj->data;
    CoinPushWork *playerWork;
    omObjData *obj;
    Vec dir;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    u16 i;

    if ((work->unk_50 & 0x204000) == 0x4000) {
        for (i = 0; i < MgPlayerNum; i++) {
            obj = MgPlayerObjs[i];
            playerWork = obj->data;
            dx = obj->trans.x - pos->x;
            dy = obj->trans.y - pos->y;
            dz = obj->trans.z - pos->z;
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
}

typedef struct { s16 unk_00; s16 vtx0; s16 vtx1; s16 vtx2; } MeshFace;
typedef struct { char pad_00[0x48]; f32 radius; } CoinRadiusWork;
typedef s16 MeshVtx[3];
s32 MgFaceCallInsideCheck(s32 model, s16 *face, s16 (*verts)[3], Vec *pos);
f32 HuFaceHeightGet(f32 x, f32 y, f32 z, s16 verts[][3], s16 *face);
f32 MgFloorHeightGet(omObjData *obj, f32 x, f32 y, f32 z, Vec *normal);
MeshFace *Hu3DGridHitListNext();
s8 MgPlayerWallCheck(omObjData *obj, void *, f32 speed);
void HuVecFaceNormal(s16 *a, s16 *b, s16 *c, Vec *out);
extern u8 MgStageObjNo;
extern f32 MgSpeedWalk;

// Height of the floor under a coin.
f32 bashNCash_CoinFloorGet(omObjData *obj, f32 x, f32 y, f32 z, Vec *normal) {
    f32 area[4];
    CoinRadiusWork *work = obj->data;
    f32 best = -10000.0f;
    f32 height;
    MeshVtx *vtx;
    MeshFace *face;

    area[0] = x;
    area[1] = y;
    area[2] = z;
    area[3] = work->radius;
    bashNCash_CoinPlayerPush(obj, area);
    area[0] = x + MgFloorPushX;
    area[1] = y;
    area[2] = z + MgFloorPushZ;
    MgPlayerWallCheck(obj, area, MgSpeedWalk);
    vtx = (MeshVtx *) HmfModelData[MgFloorObjs[MgStageObjNo]->model[0]].hmf->srcVtx;
    Hu3DGridHitCheck(MgFloorObjs[MgStageObjNo]->model[0], &MgHitList, MgFaceCallInsideCheck, area);
    face = Hu3DGridHitListNext(&MgHitList);
    while (face != NULL) {
        height = HuFaceHeightGet(x, y, z, vtx, face);
        if (best < height) {
            best = height;
            HuVecFaceNormal(vtx[face->vtx0], vtx[face->vtx1], vtx[face->vtx2], normal);
        }
        face = Hu3DGridHitListNext(&MgHitList);
    }
    if (best == -10000.0f) {
        best = -65536.0f;
    }
    height = MgFloorHeightGet(obj, x, y, z, normal);
    if (best < height) {
        best = height;
    }
    return best;
}

typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; f32 speed; char pad_44[4]; f32 radius; char pad_4C[6]; u8 kind; char pad_53; u8 activeF; } CoinWork;
extern s16 MgWallHitNum;
extern f32 MgGravity;
s32 MgMeshWallCollide(s32 model, s16 *face, s16 (*verts)[3], void *sphere);

// Moves a coin. It bounces off walls, blinks in the last 30 frames and vanishes after 150.
void bashNCash_CoinMain(omObjData *obj) {
    Vec normal;
    Vec hit;
    // Never used. Only the size of the stack frame in the ROM asks for it.
    Vec unused[2];
    f32 area[4];
    Vec pos;
    Vec *posPtr = &pos;
    CoinWork *work;
    CoinData *coin;
    MeshVtx *vtx;
    MeshFace *face;
    f32 x;
    f32 y;
    f32 z;
    f32 angle;
    f32 ground;
    f32 speed;
    f32 scale;
    f32 speed2;

    if (mgPlayStat == 1) {
        work = obj->data;
        if (work->activeF != 0) {
            x = obj->trans.x;
            y = obj->trans.y;
            z = obj->trans.z;
            MgFloorPushX = MgFloorPushZ = 0.0f;
            x += sindf(work->angle) * work->speed;
            z += cosdf(work->angle) * work->speed;
            area[0] = x;
            area[1] = obj->trans.y + 100.0f;
            area[2] = z;
            area[3] = work->radius;
            MgWallHitNum = 0;
            vtx = (MeshVtx *) HmfModelData[MgFloorObjs[0]->model[0]].hmf->srcVtx;
            Hu3DGridHitCheck(MgFloorObjs[0]->model[0], &MgHitList, MgMeshWallCollide, area);
            if (MgWallHitNum == 1) {
                face = Hu3DGridHitListNext(&MgHitList);
                while (face != NULL) {
                    HuVecFaceNormal(vtx[face->vtx0], vtx[face->vtx1], vtx[face->vtx2], &normal);
                    posPtr->x = normal.x;
                    posPtr->y = 0.0f;
                    posPtr->z = normal.z;
                    angle = HuAngleWrap(atan2df(posPtr->x, posPtr->z));
                    work->angle = angle + HuAngleWrap(angle - HuAngleWrap(work->angle + 180.0f));
                    face = Hu3DGridHitListNext(&MgHitList);
                }
            }
            if (MgWallHitNum >= 2) {
                work->angle += 180.0f;
            }
            if (work->fallSpeed < 1000.0f) {
                obj->work[2] = 0;
                speed = work->fallSpeed;
                if (speed > 2.0f) {
                    speed = 2.0f;
                }
                speed2 = speed * speed;
                y += speed2 * (work->fallSpeed >= 0.0f ? -35.0f : 35.0f);
                ground = bashNCash_CoinFloorGet(obj, x, y, z, &hit);
                if (y < ground) {
                    work->fallSpeed = 1000.0f;
                    y = ground;
                }
                work->fallSpeed += MgGravity;
            } else {
                if (work->kind == 6) {
                    PlaySound(0x10A);
                    work->fallSpeed = -1.0f;
                } else if (obj->work[2] == 0) {
                    PlaySound(0x108);
                    obj->work[2] = 1;
                }
                y = bashNCash_CoinFloorGet(obj, x, y, z, &hit);
            }
            obj->trans.x = x + MgFloorPushX;
            obj->trans.y = y;
            obj->trans.z = z + MgFloorPushZ;
            obj->rot.y = work->angle;
            if (_CheckFlag(FLAG_BOWSER_GAME) != 0 && work->fallSpeed > 0.0f) {
                posPtr->x = obj->trans.x;
                posPtr->y = obj->trans.y;
                posPtr->z = obj->trans.z;
                bashNCash_CoinKill(obj, posPtr);
            }
            if (_CheckFlag(FLAG_BOWSER_GAME) == 0) {
                work->speed = 17.5f;
            }
            coin = &bashNCash_CoinTbl[obj->work[0]];
            if ((u16) coin->time < 31) {
                HmfModel *model = &HmfModelData[obj->model[0]];

                if (model->attr & 4) {
                    Hu3DModelAttrChange(obj->model[0], 4, 0);
                } else {
                    Hu3DModelAttrChange(obj->model[0], 4, 4);
                }
            }
            if ((u16) coin->time == 0) {
                work->activeF = 0;
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
            }
            coin->time--;
            Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
            scale = obj->trans.y - 0.0f;
            if (!(scale > 200.0f)) {
                scale = 0.4f - scale / 2000.0001f;
            }
            Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
        }
    }
}

typedef struct { char pad_00[0x3C]; f32 angle; char pad_40[0x18]; s8 playerNo; } ResultWork;
extern omObjData *bashNCash_ScoreObj;
void bashNCash_ScoreShow(void);
void bashNCash_ScoreHide(void);

// Runs the phases of the minigame.
void bashNCash_Main(void) {
    ResultWork *work;
    s32 se;
    s32 i;

    bashNCash_Dummy();
    MgPlayStatUpdate();
    switch (mgPlayStat) {
        case 0:
            if (WipeStatGet() == 0) {
                if (bashNCash_StartMesF == 0) {
                    if (bashNCash_StartTime == 120) {
                        PlaySound(0x255);
                    }
                    if (bashNCash_StartTime-- == 0) {
                        GMesCreate(0);
                        bashNCash_StartMesF = 1;
                    } else {
                        return;
                    }
                }
                if (GMesStatAllGet() == 0) {
                    bashNCash_ScoreShow();
                    GMesCreate(8, 30, 160, 24);
                    MgPlayStatGameSet();
                }
            }
            GMesTimerValueSet(bashNCash_TimeLeft / 30);
            break;
        case 1:
            GMesTimerValueSet(bashNCash_TimeLeft / 30);
            if (--bashNCash_TimeLeft < 29) {
                bashNCash_FinishReqF = 1;
            }
            if (bashNCash_NoCoinF != 0 && bashNCash_CoinGoneCheck() != 0) {
                bashNCash_FinishReqF = 1;
            }
            if (bashNCash_FinishReqF != 0) {
                if (bashNCash_FadeMusicF == 0) {
                    bashNCash_FadeMusicF = 1;
                    HuAudSeqFadeOut(0x28);
                    bashNCash_FinishWait = 210;
                }
                for (i = 0; i < MgPlayerNum; i++) {
                    if ((u8) bashNCash_PlayerStandCheck((u16) i) == 0) {
                        break;
                    }
                }
                if (i >= MgPlayerNum || bashNCash_FinishWait-- == 0) {
                    MgPlayStatFinishSet();
                }
            }
            break;
        case 2:
            if (bashNCash_FinishF == 0) {
                bashNCash_ScoreObj->work[1] = 0;
                work = MgPlayerObjs[bashNCash_KoopaPlayerNo]->data;
                if (_CheckFlag(FLAG_ISLAND) == 0) {
                    i = GwPlayer[work->playerNo].coins - bashNCash_KoopaCoin;
                } else {
                    i = -bashNCash_KoopaCoin;
                }
                GwPlayer[work->playerNo].coins_mg -= i;
                MgSeStopAll();
                bashNCash_FinishF = 1;
                bashNCash_CoinKillAll();
                if (GwPlayer[work->playerNo].coins_mg >= 0) {
                    bashNCash_KoopaWinF = 1;
                } else {
                    bashNCash_KoopaWinF = 0;
                }
                GMesCreate(2);
            }
            if (GMesStatAllGet() == 0) {
                bashNCash_HammerThrowNum = 3;
                work = MgPlayerObjs[bashNCash_KoopaPlayerNo]->data;
                if (_CheckFlag(FLAG_ISLAND) == 0) {
                    work->angle = 0.0f;
                    HuMtxRotXYZF(HmfModelData[MgPlayerObjs[bashNCash_KoopaPlayerNo]->model[0]].mtx[0], work->angle, work->angle, work->angle);
                    if (bashNCash_KoopaWinF != 0) {
                        MgPlayerMotionSet(MgPlayerObjs[bashNCash_KoopaPlayerNo], 13);
                        PlayMusic(0x35);
                    } else {
                        MgPlayerMotionSet(MgPlayerObjs[bashNCash_KoopaPlayerNo], 14);
                        PlayMusic(0x34);
                    }
                }
                bashNCash_ScoreHide();
                GMesTimerEnd();
                MgPlayStatExitSet();
            }
            break;
        case 3:
            switch (bashNCash_ExitState) {
                case 0:
                    if (bashNCash_KoopaWinF == 0 && _CheckFlag(FLAG_ISLAND) == 0) {
                        if (bashNCash_ExitTime++ < 19) {
                            break;
                        }
                        se = GwPlayer[bashNCash_KoopaPlayerNo].character + 0x44A;
                        PlaySound((s16) se);
                        bashNCash_ExitTime = 0;
                    }
                    bashNCash_ExitState = 1;
                    break;
                case 1:
                    if (_CheckFlag(FLAG_ISLAND) == 0) {
                        if (bashNCash_KoopaWinF != 0) {
                            if (bashNCash_ExitTime++ < 90) {
                                break;
                            }
                        } else {
                            if (bashNCash_ExitTime++ < 77) {
                                break;
                            }
                        }
                    } else {
                        if (bashNCash_ExitTime++ < 20) {
                            break;
                        }
                    }
                    if (_CheckFlag(FLAG_ISLAND) == 0 || GMesWait() != 1) {
                        InitFadeOut(0, 20);
                        bashNCash_ExitState = 2;
                    }
                    break;
                case 2:
                    if (WipeStatGet() == 0) {
                        Hu3DBGColorSet(0, 0, 0);
                        omOvlReturnEx(1);
                    }
                    break;
            }
            break;
    }
}

typedef struct {
    /* 0x00 */ char pad_00[4];
    /* 0x04 */ s8 state;
    /* 0x05 */ s8 floorNo;
} FloorWork;
typedef struct {
    /* 0x00 */ s16 stage;
    /* 0x02 */ u16 back;
} StageModels;

// Loads the models of the stage.
void bashNCash_StageInit(omObjData *obj) {
    FloorWork *work;

    ((StageModels *) obj->model)->stage = ModelRead(0x220000, 0x29D);
    ((StageModels *) obj->model)->back = ModelRead(0x190000, 0x299);
    obj->trans.y = obj->trans.z = 0.0f;
    obj->trans.x = 0.0f;
    Hu3DModelPosSet((s16) ((StageModels *) obj->model)->back, 0.0f, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = bashNCash_Main;
    work->state = 1;
    MgFloorSlowdownSet(obj, 0.5f);
    work->floorNo = 0;
}

// Loads three more models of the stage.
void bashNCash_StageObjInit(omObjData *obj) {
    void *work = obj->data = HuMemAllocTag(0xE8, 0x7918);

    memset(work, 0, 0xE8);
    obj->model[0] = LoadFormFile(0x190003, 0xA99);
    obj->model[1] = LoadFormFile(0x190004, 0xA99);
    obj->model[2] = LoadFormFile(0x220001, 0xA99);
    obj->func_ptr = NULL;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
}

typedef struct { char pad_00[0x24]; u8 flashSpr; char pad_25[0xF]; f32 height; f32 fallSpeed; f32 angle; f32 speed; f32 unk_44; f32 radius; f32 unk_4C; s16 flags; s8 kind; char pad_53; s8 activeF; char pad_55[3]; f32 unk_58; s32 motionFlags; s32 unk_60; char pad_64[8]; } CoinInitWork;
void MgObjSpriteModelSet(omObjData *obj, s32 dataNum, s32 sprArg, s32 sprAttr);
extern f32 MgSpeedRun;

// Loads a coin or a coin bag. fileNo is the picture, kind the way it moves.
void bashNCash_CoinInit(omObjData *obj, s32 fileNo, s32 kind, Vec *pos, s32 no) {
    CoinData *coin = &bashNCash_CoinTbl[no];
    CoinInitWork *work;

    obj->data = HuMemAllocTag(0x6C, 0x7918);
    memset(obj->data, 0, 0x6C);
    obj->func_ptr = bashNCash_CoinMain;
    work = obj->data;
    MgObjSpriteModelSet(obj, fileNo, 0x1A8D, 8);
    obj->model[1] = ModelRead2(6, 0xA9D);
    MgObjSpriteModelAdd(obj, 3, 0x2A, 0xA8D, 8);
    HmfSprColorSet(work->flashSpr, 0xFF, 0xFF, 0xBE);
    obj->work[2] = 0;
    obj->trans.x = pos->x;
    obj->trans.y = pos->y;
    obj->trans.z = pos->z;
    obj->scale.x = obj->scale.y = obj->scale.z = 2.0f;
    bashNCash_ShadowSet(obj, 0.8f, 0.0f, 1);
    work->unk_44 = 0.1f;
    work->radius = 30.0f;
    work->height = 30.0f;
    work->motionFlags = 0;
    work->angle = 60.0f;
    work->speed = MgSpeedRun;
    work->fallSpeed = 1000.0f;
    work->kind = kind;
    work->unk_60 = 0;
    work->unk_4C = 0.5f;
    work->flags = 0;
    work->activeF = 0;
    work->unk_58 = 0.5f;
    obj->work[0] = no;
    coin->obj = obj;
    coin->unk_08 = 0;
}

void bashNCash_Coin0Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 0.0f, 0.0f, 0.0f);
    bashNCash_CoinInit(obj, 0x21, 3, posPtr, 0);
}

void bashNCash_Coin1Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 0.0f, 0.0f, 0.0f);
    bashNCash_CoinInit(obj, 0x21, 3, posPtr, 1);
}

void bashNCash_Coin2Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 0.0f, 0.0f, 0.0f);
    bashNCash_CoinInit(obj, 0x21, 3, posPtr, 2);
}

void bashNCash_Coin3Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 0.0f, 0.0f, 0.0f);
    bashNCash_CoinInit(obj, 0x21, 3, posPtr, 3);
}

// Numbers 4 to 7 are bags of coins.
void bashNCash_Coin4Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 0.0f, 0.0f, 0.0f);
    bashNCash_CoinInit(obj, 0x37, 6, posPtr, 4);
}

void bashNCash_Coin5Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 0.0f, 0.0f, 0.0f);
    bashNCash_CoinInit(obj, 0x37, 6, posPtr, 5);
}

void bashNCash_Coin6Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 0.0f, 0.0f, 0.0f);
    bashNCash_CoinInit(obj, 0x37, 6, posPtr, 6);
}

void bashNCash_Coin7Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;

    HuVecCopyXYZ(posPtr, 0.0f, 0.0f, 0.0f);
    bashNCash_CoinInit(obj, 0x37, 6, posPtr, 7);
}

s32 bashNCash_KoopaHitFunc(void) {
    return 1;
}

typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; char pad_40[0x12]; s8 unk_52; char pad_53[3]; u8 padNo; char pad_57[0x4D]; f32 unk_A4; char pad_A8[0x34]; void *hitFunc; } KoopaInitWork;
typedef struct { char *names[6]; } HeadNames;
extern s16 MgPlayerSeTbl[][14];
extern f32 MgJumpSpeed;
void MgPlayerHeightSet(omObjData *arg0, f32 arg1);
void MgPlayerHitFlagSet(omObjData *obj, u8 index, s8 value);
void Hu3DModelObjLink(s16 srcModelId, const char *name1, s16 dstModelId, const char *name2);

// Creates the player in the suit. The real head of the character is put into the suit.
void bashNCash_KoopaInit(omObjData *obj, s32 dir, s32 lowFile, u16 playerNo, Vec *pos, u16 charNo) {
    HeadNames headName = { { "atama_2", "Luigi1-atama_2", "C002_000b-bmerge10_1", "c003_000-head_1", "Luigi1-atama_1", "c005_000-bmerge1" } };
    KoopaInitWork *work;
    s32 group;

    MgPlayerCreate(obj, 0x220000, 3, playerNo, 0xA99, 0xA99);
    obj->model[3] = LoadFormFile(0x19, 0xA8D);
    obj->model[4] = LoadFormFile(0x1A, 0xA8D);
    obj->model[7] = LoadFormFile(0x1E, 0xA8D);
    obj->model[6] = LoadFormFile(0x1B, 0xA8D);
    work = obj->data;
    MgPlayerMotionRegister(obj, 0, 0x220004, 1, 0);
    MgPlayerMotionRegister(obj, 1, 0x220005, 1, 0);
    MgPlayerMotionRegister(obj, 2, 0x220005, 1, 0);
    MgPlayerMotionRegister(obj, 6, 0x220006, 1, 14);
    MgPlayerMotionRegister(obj, 21, 0x220007, 0, 0);
    MgPlayerMotionRegister(obj, 13, 0x220008, 1, 0);
    MgPlayerMotionRegister(obj, 14, 0x220009, 1, 60);
    MgPlayerHitFlagSet(obj, 0, 2);
    obj->work[0] = playerNo;
    obj->work[1] = 0;
    obj->work[2] = 0;
    obj->work[3] = 0;
    bashNCash_ComInit(obj);
    obj->trans.x = pos->x;
    obj->trans.y = pos->y;
    obj->trans.z = pos->z;
    work->angle = HuAngleWrap(atan2df(-obj->trans.x, -obj->trans.z));
    bashNCash_ShadowSet(obj, 1.0f, 0.0f, 1);
    obj->func_ptr = bashNCash_KoopaMain;
    work->unk_52 = 0;
    work->fallSpeed = 1000.0f;
    work->unk_A4 = 0.8f;
    work->padNo = GwPlayer[playerNo].port;
    if (_CheckFlag(FLAG_BOWSER_GAME) != 0) {
        work->hitFunc = bashNCash_KoopaHitFunc;
    }
    MgJumpSpeed = 1.6f;
    MgPlayerSeTbl[playerNo][0] = 0x24C;
    MgPlayerSeTbl[playerNo][1] = 0x24C;
    group = charNo + 1;
    MgPlayerSeTbl[playerNo][2] = group + 0x120;
    MgPlayerSeTbl[playerNo][3] = 0x251;
    MgPlayerSeTbl[playerNo][4] = group + 0x12E;
    MgPlayerSeTbl[playerNo][5] = group + 0x135;
    MgPlayerSeTbl[playerNo][6] = group + 0x13C;
    MgPlayerSeTbl[playerNo][7] = 0x144;
    MgPlayerSeTbl[playerNo][8] = 0x145;
    MgPlayerSeTbl[playerNo][9] = 0x146;
    MgPlayerSeTbl[playerNo][10] = group + 0x147;
    MgPlayerSeTbl[playerNo][11] = group + 0x14E;
    MgPlayerSeTbl[playerNo][12] = 0x160;
    MgPlayerSeTbl[playerNo][13] = 0x162;
    MgPlayerRadiusSet(obj, 120.0f);
    MgPlayerHeightSet(obj, 300.0f);
    bashNCash_KoopaWork.obj = obj;
    bashNCash_KoopaWork.jumpWait = 0;
    bashNCash_KoopaWork.hitWait = 0;
    obj->model[10] = LoadFormFile(dir | 0x9E, 0xA9D);
    Hu3DModelObjLink(obj->model[10], headName.names[charNo], obj->model[0], "21_kimoti_1b-atama_3");
}

typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; char pad_40[0x12]; s8 unk_52; char pad_53; s8 hitPlayer; char pad_55; u8 padNo; char pad_57[0x4D]; f32 unk_A4; } HammerInitWork;
void MgPlayerPunchReachSet(omObjData *arg0, f32 arg1);
void Hu3DModelHookSet(s16 modelId, s16 parentId, const char *name);

// Loads one of the three players and the hammer.
void bashNCash_HammerPlayerInit(omObjData *obj, s32 dir, s32 lowFile, u16 playerNo, Vec *pos) {
    Vec delta;
    HammerInitWork *work;
    s32 difficulty;

    MgPlayerCreate(obj, dir, lowFile, playerNo, 0xA99, 0xA99);
    obj->model[3] = LoadFormFile(0x19, 0xA8D);
    obj->model[4] = LoadFormFile(0x1A, 0xA8D);
    work = obj->data;
    MgObjSpriteModelAdd(obj, 11, 38, 0x1A8D, 8);
    MgPlayerMotionRegister(obj, 0, dir, 1, 0);
    MgPlayerMotionRegister(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegister(obj, 2, dir | 3, 1, 0);
    if (rand8() & 1) {
        MgPlayerMotionRegisterData(obj, 13, dir | 0xF, 1, 120);
        MgPlayerMotionRegisterData(obj, 14, dir | 0x10, 1, 120);
    } else {
        MgPlayerMotionRegisterData(obj, 13, dir | 0x38, 1, 120);
        MgPlayerMotionRegisterData(obj, 14, dir | 0x3C, 1, 120);
    }
    MgPlayerHitFlagSet(obj, 0, 2);
    obj->work[0] = playerNo;
    bashNCash_ComInit(obj);
    obj->trans.x = pos->x;
    obj->trans.y = pos->y;
    obj->trans.z = pos->z;
    HuVecCopyXYZ(&delta, 256.0f, 0.0f, -189.0f);
    delta.x -= obj->trans.x;
    delta.y -= 0.0f;
    delta.z -= obj->trans.z;
    work->angle = HuAngleWrap(atan2df(delta.x, delta.z));
    bashNCash_ShadowSet(obj, 1.0f, 0.0f, 1);
    obj->func_ptr = bashNCash_HammerPlayerMain;
    work->unk_52 = 0;
    work->fallSpeed = 1000.0f;
    work->unk_A4 = 1.0f;
    work->hitPlayer = -1;
    work->padNo = GwPlayer[playerNo].port;
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet(obj, 150.0f);
    MgPlayerPunchReachSet(obj, 20.0f);
    bashNCash_HammerTbl[obj->work[0]].obj = (s32) obj;
    bashNCash_HammerTbl[obj->work[0]].attackTime = 0;
    bashNCash_HammerTbl[obj->work[0]].waitTime = 0;
    bashNCash_HammerTbl[obj->work[0]].unk_0A = 0;
    bashNCash_HammerTbl[obj->work[0]].unk_0C = 0;
    bashNCash_HammerTbl[obj->work[0]].unk_10 = 0;
    difficulty = GwPlayer[obj->work[0]].cpu_difficulty;
    if (difficulty >= 0) {
        if (difficulty < 2) {
            bashNCash_HammerTbl[obj->work[0]].comType = 1;
        } else if (difficulty < 4) {
            bashNCash_HammerTbl[obj->work[0]].comType = 0;
        }
    }
    obj->model[10] = LoadFormFile(0x220002, 0xA99);
    Hu3DModelHookSet(obj->model[10], obj->model[0], "item_hook");
    Hu3DModelAttrChange(obj->model[10], 0x4000, 0x4000);
    MgPlayerMotionRegister(obj, 35, dir | 0x41, 1, 70);
    MgPlayerMotionRegister(obj, 36, dir | 0x44, 0, 60);
    Hu3DMotionOverlaySet(obj->model[0], HmfModelData[obj->motion[35]].motionNo, 1);
    bashNCash_HammerModel[bashNCash_HammerNum] = obj->model[10];
    bashNCash_HammerObj[bashNCash_HammerNum++] = obj;
    obj->work[1] = 0;
}

void bashNCash_ScoreSet(s32 playerNo, s32 coin) {
    s32 score;

    score = (coin >= 0) ? coin : 0;
    if (score > 999) {
        score = 999;
    }
    bashNCash_ScoreTbl[playerNo] = score;
}

extern u16 bashNCash_FaceSpr[];
extern u16 bashNCash_CoinSpr[];
// Digits: ones, tens, hundreds.
extern u16 bashNCash_ScoreSpr[][3];

void bashNCash_ScoreShow(void) {
    s32 i;

    bashNCash_ScoreObj->work[1] = 1;
    for (i = 0; i < 4; i++) {
        ShowBasicSprite(bashNCash_FaceSpr[i]);
        ShowBasicSprite(bashNCash_CoinSpr[i]);
        ShowBasicSprite(bashNCash_ScoreSpr[i][0]);
        ShowBasicSprite(bashNCash_ScoreSpr[i][1]);
        ShowBasicSprite(bashNCash_ScoreSpr[i][2]);
    }
}

void bashNCash_ScoreHide(void) {
    s32 i;

    bashNCash_ScoreObj->work[1] = 0;
    for (i = 0; i < 4; i++) {
        espDispOff(bashNCash_FaceSpr[i]);
        espDispOff(bashNCash_CoinSpr[i]);
        espDispOff(bashNCash_ScoreSpr[i][0]);
        espDispOff(bashNCash_ScoreSpr[i][1]);
        espDispOff(bashNCash_ScoreSpr[i][2]);
    }
}

void espImageSet(u16 spriteId, s16 image);

// Shows the coins of the four players at the top.
void bashNCash_ScoreMain(omObjData *obj) {
    s32 i;
    s32 score;
    s32 digit;
    s32 x;

    switch (obj->work[1]) {
        case 0:
            break;
        case 1:
            for (i = 0; i < 4; i++) {
                score = bashNCash_ScoreTbl[i];
                if (score >= 1000) {
                    score = 999;
                }
                ShowBasicSprite(bashNCash_ScoreSpr[i][2]);
                x = 0;
                digit = score / 100;
                if (digit == 0) {
                    espDispOff(bashNCash_ScoreSpr[i][2]);
                }
                espImageSet(bashNCash_ScoreSpr[i][2], digit);
                SetBasicSpritePos(bashNCash_ScoreSpr[i][2], bashNCash_ScorePosTbl[i].x + x, bashNCash_ScorePosTbl[i].y);
                if (digit != 0) {
                    x += 12;
                }
                ShowBasicSprite(bashNCash_ScoreSpr[i][1]);
                digit = score % 100 / 10;
                if (digit == 0 && score / 100 == 0) {
                    espDispOff(bashNCash_ScoreSpr[i][1]);
                }
                espImageSet(bashNCash_ScoreSpr[i][1], digit);
                SetBasicSpritePos(bashNCash_ScoreSpr[i][1], bashNCash_ScorePosTbl[i].x + x, bashNCash_ScorePosTbl[i].y);
                if (digit != 0 || score / 100 != 0) {
                    x += 12;
                }
                espImageSet(bashNCash_ScoreSpr[i][0], score % 10);
                SetBasicSpritePos(bashNCash_ScoreSpr[i][0], bashNCash_ScorePosTbl[i].x + x, bashNCash_ScorePosTbl[i].y);
            }
            break;
    }
}

// Creates the sprites for the coins of the four players.
void bashNCash_ScoreInit(omObjData *obj) {
    ScorePos facePos[4] = { { 56, 24 }, { 264, 24 }, { 56, 202 }, { 264, 202 } };
    ScorePos coinPos[4] = { { 39, 38 }, { 247, 38 }, { 39, 216 }, { 247, 216 } };
    s16 animNo;
    s16 i;

    for (i = 0; i < 4; i++) {
        animNo = InitSprite(GwPlayer[i].character + 0x6E);
        SetBasicSpritePos(bashNCash_FaceSpr[i] = InitEspriteSlot(animNo, 0, 1), facePos[i].x, facePos[i].y);
    }
    animNo = InitSprite(0x74);
    for (i = 0; i < 4; i++) {
        SetBasicSpritePos(bashNCash_CoinSpr[i] = InitEspriteSlot(animNo, 0, 1), coinPos[i].x, coinPos[i].y);
    }
    animNo = InitSprite(0x87);
    for (i = 0; i < 4; i++) {
        bashNCash_ScoreSpr[i][0] = InitEspriteSlot(animNo, 0, 1);
        SetBasicSpritePos(bashNCash_ScoreSpr[i][0], bashNCash_ScorePosTbl[i].x, bashNCash_ScorePosTbl[i].y);
        bashNCash_ScoreSpr[i][1] = InitEspriteSlot(animNo, 0, 1);
        SetBasicSpritePos(bashNCash_ScoreSpr[i][1], bashNCash_ScorePosTbl[i].x + 12, bashNCash_ScorePosTbl[i].y);
        bashNCash_ScoreSpr[i][2] = InitEspriteSlot(animNo, 0, 1);
        SetBasicSpritePos(bashNCash_ScoreSpr[i][2], bashNCash_ScorePosTbl[i].x + 24, bashNCash_ScorePosTbl[i].y);
    }
    bashNCash_ScoreObj = obj;
    obj->work[1] = 0;
    obj->func_ptr = bashNCash_ScoreMain;
    bashNCash_ScoreHide();
}

u16 bashNCash_StartPlaceGet(void) {
    s32 no;

    if (bashNCash_PlayerOrder[bashNCash_StartPlaceNo] == 0) {
        bashNCash_StartPlaceNo += 1;
    }
    no = bashNCash_StartPlaceNo;
    bashNCash_StartPlaceNo = no + 1;
    return bashNCash_PlayerOrder[no];
}


// Loads player 0 as Bowser or as one of the three with a hammer.
void bashNCash_Player0Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;
    s16 place;
    s32 charNo;

    if (bashNCash_KoopaPlayerNo == 0) {
        place = 0;
    } else {
        place = bashNCash_StartPlaceGet();
    }
    posPtr->x = bashNCash_StartPosTbl[place].x;
    posPtr->y = bashNCash_StartPosTbl[place].y;
    posPtr->z = bashNCash_StartPosTbl[place].z;
    charNo = GwPlayer[0].character;
    if (bashNCash_KoopaPlayerNo == 0) {
        bashNCash_KoopaInit(obj, CharFileNoTbl[charNo].motionDir, CharFileNoTbl[charNo].model[0], 0, posPtr, charNo);
    } else {
        bashNCash_HammerPlayerInit(obj, CharFileNoTbl[charNo].motionDir, CharFileNoTbl[charNo].model[0], 0, posPtr);
    }
}

// Loads player 1 as Bowser or as one of the three with a hammer.
void bashNCash_Player1Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;
    s16 place;
    s32 charNo;

    if (bashNCash_KoopaPlayerNo == 1) {
        place = 0;
    } else {
        place = bashNCash_StartPlaceGet();
    }
    posPtr->x = bashNCash_StartPosTbl[place].x;
    posPtr->y = bashNCash_StartPosTbl[place].y;
    posPtr->z = bashNCash_StartPosTbl[place].z;
    charNo = GwPlayer[1].character;
    if (bashNCash_KoopaPlayerNo == 1) {
        bashNCash_KoopaInit(obj, CharFileNoTbl[charNo].motionDir, CharFileNoTbl[charNo].model[0], 1, posPtr, charNo);
    } else {
        bashNCash_HammerPlayerInit(obj, CharFileNoTbl[charNo].motionDir, CharFileNoTbl[charNo].model[0], 1, posPtr);
    }
}

// Loads player 2 as Bowser or as one of the three with a hammer.
void bashNCash_Player2Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;
    s16 place;
    s32 charNo;

    if (bashNCash_KoopaPlayerNo == 2) {
        place = 0;
    } else {
        place = bashNCash_StartPlaceGet();
    }
    posPtr->x = bashNCash_StartPosTbl[place].x;
    posPtr->y = bashNCash_StartPosTbl[place].y;
    posPtr->z = bashNCash_StartPosTbl[place].z;
    charNo = GwPlayer[2].character;
    if (bashNCash_KoopaPlayerNo == 2) {
        bashNCash_KoopaInit(obj, CharFileNoTbl[charNo].motionDir, CharFileNoTbl[charNo].model[0], 2, posPtr, charNo);
    } else {
        bashNCash_HammerPlayerInit(obj, CharFileNoTbl[charNo].motionDir, CharFileNoTbl[charNo].model[0], 2, posPtr);
    }
}

// Loads player 3 as Bowser or as one of the three with a hammer.
void bashNCash_Player3Init(omObjData *obj) {
    Vec pos;
    Vec *posPtr = &pos;
    s16 place;
    s32 charNo;

    if (bashNCash_KoopaPlayerNo == 3) {
        place = 0;
    } else {
        place = bashNCash_StartPlaceGet();
    }
    posPtr->x = bashNCash_StartPosTbl[place].x;
    posPtr->y = bashNCash_StartPosTbl[place].y;
    posPtr->z = bashNCash_StartPosTbl[place].z;
    charNo = GwPlayer[3].character;
    if (bashNCash_KoopaPlayerNo == 3) {
        bashNCash_KoopaInit(obj, CharFileNoTbl[charNo].motionDir, CharFileNoTbl[charNo].model[0], 3, posPtr, charNo);
    } else {
        bashNCash_HammerPlayerInit(obj, CharFileNoTbl[charNo].motionDir, CharFileNoTbl[charNo].model[0], 3, posPtr);
    }
}
