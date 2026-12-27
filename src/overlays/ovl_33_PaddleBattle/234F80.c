// Paddle Battle: the boat, the players, the river and its hit check.

#include "common.h"
void guMtxCatF(float mf[4][4], float nf[4][4], float res[4][4]);
s16 Hu3DModelLinkLayer(s16 linkMdlId, s8 typeBits);

void *SprAnimGet(s16);
extern s8 paddleBattle_PlayerOrder[];
extern s16 paddleBattle_PlayerInitNum;
extern s16 paddleBattle_BankEnemyInitNum;
// 1 = the right bank was hit, 2 = the left bank, 0 = the enemy there has seen it.
extern s16 paddleBattle_BankHit;
extern s16 paddleBattle_PaddleHideF;
extern s16 paddleBattle_RockHitWait;
typedef struct { omObjData *obj; char pad_04[0x44]; f32 groundY; char pad_4C[4]; f32 pos; f32 speed; f32 side; f32 turn; char pad_60[4]; f32 rotY; f32 rate[4]; u16 strokeNum[5]; s16 hitSide; char pad_84[2]; s16 hitState; char pad_88[8]; } BoatInitWork;
extern BoatInitWork paddleBattle_Boat;
typedef struct { omObjData *obj; char pad_04[0x60]; } PlayerObjPtr;
extern PlayerObjPtr paddleBattle_PlayerData[];
void paddleBattle_BoatInit(omObjData *arg0);
void paddleBattle_PlayerInit(omObjData *arg0);
void paddleBattle_PaddleInit(omObjData *arg0);
void paddleBattle_EffInit(void);

void paddleBattle_BankEnemyInit(omObjData *arg0);
// Creates the boat, the players, the paddles and the figures on the bank.
void paddleBattle_ObjInit(void) {
    s32 i;

    memset(&paddleBattle_Boat, 0, 0x90);
    memset(paddleBattle_PlayerData, 0, 0x190);
    for (i = 0; i < 4; i++) {
        paddleBattle_PlayerOrder[i] = -1;
    }
    paddleBattle_BankHit = 0;
    paddleBattle_PaddleHideF = 0;
    paddleBattle_Boat.obj = omAddObj(6, 1, 0, -1, paddleBattle_BoatInit);
    paddleBattle_RockHitWait = 0;
    paddleBattle_PlayerInitNum = 0;
    for (i = 0; i < 4; i++) {
        omAddObj(i + 8, 9, 4, -1, paddleBattle_PlayerInit);
    }
    for (i = 0; i < 4; i++) {
        omAddObj(i + 0x10, 1, 1, -1, paddleBattle_PaddleInit);
    }
    paddleBattle_BankEnemyInitNum = 0;
    omAddObj(0x14, 1, 2, -1, paddleBattle_BankEnemyInit);
    omAddObj(0x14, 1, 2, -1, paddleBattle_BankEnemyInit);
    paddleBattle_EffInit();
}

extern Vec paddleBattle_BoatPointTbl[];
// Seat of the player who cries out at a hit, or -1.
extern s16 paddleBattle_VoiceSeat;
extern f32 paddleBattle_BoatPos;
extern f32 paddleBattle_BoatSpeed;
extern f32 paddleBattle_BoatSide;
extern s32 paddleBattle_BoatTurn;
extern s16 paddleBattle_BoatState;
void paddleBattle_BoatMain(omObjData *arg0);
void paddleBattle_RiverPosGet(f32 arg0, f32 arg1, Vec *arg2);
void paddleBattle_RiverDirGet(f32 arg0, f32 arg1, Vec *arg2);

// Loads the boat and puts it at the start of the river.
void paddleBattle_BoatInit(omObjData *obj) {
    Vec dir;
    BoatInitWork *boat = &paddleBattle_Boat;
    Vec *point;
    s32 i;

    obj->func_ptr = paddleBattle_BoatMain;
    obj->model[0] = LoadFormFile(0x470008, 0x99);
    paddleBattle_BoatPos = 40.0f;
    paddleBattle_BoatSpeed = 0.2f;
    paddleBattle_BoatSide = 0.5f;
    paddleBattle_BoatTurn = 0;
    paddleBattle_BoatState = 1;
    for (point = paddleBattle_BoatPointTbl, i = 0; i < 6; i++, point++) {
        point->x = point->y = point->z = 0.0f;
    }
    paddleBattle_RiverPosGet(boat->pos, boat->side, (Vec *) &obj->trans);
    boat->groundY = obj->trans.y;
    paddleBattle_RiverDirGet(boat->pos, 0.5f, &dir);
    boat->rotY = atan2df(dir.x, dir.z) + boat->turn * 30.0;
    paddleBattle_VoiceSeat = -1;
    Center.x = obj->trans.x + (boat->side - 0.5) * 100.0;
    Center.y = obj->trans.y + 300.0;
    Center.z = obj->trans.z;
    CRot.x = -30.0f;
    CRot.y = 0.0f;
    CZoom = 1000.0f;
}

// side: 0 = right bank, 1 = left bank. state: 1 = drives, 2 = has touched a bank, 3 = end of the game.
typedef struct {
    omObjData *obj;
    s8 order[4];
    Matrix4f mtx;
    f32 groundY;
    f32 drift;
    f32 pos;
    f32 speed;
    f32 side;
    f32 turn;
    f32 rotX;
    f32 rotY;
    f32 rate[4];
    s16 strokeNum[4];
    s16 rateTime;
    s16 hitSide;
    s16 state;
    s16 hitState;
    s16 hitF;
    s16 shakeTime;
    s16 slowTime;
    s16 backTime;
} BoatWork;
typedef struct {
    f32 power;
    char pad_04[0x60];
} PlayerPowerWork;
extern PlayerPowerWork paddleBattle_PlayerPower[];
void guRotateF(float mf[4][4], float a, float x, float y, float z);
void guTranslateF(float mf[4][4], float x, float y, float z);
typedef struct { s16 start; s16 end; } SafeRange;
typedef struct { Vec pos; Vec target; } BoatPoint;
extern SafeRange paddleBattle_SafeRangeTbl[];
extern s16 paddleBattle_IslandF;
extern s16 paddleBattle_GameData;
extern s16 paddleBattle_BoatHitState;
extern s16 paddleBattle_BoatHitF;
double fmod(double x, double y);
f32 paddleBattle_RiverWidthGet(f32 arg0);
s32 paddleBattle_BoatTiltGet(BoatPoint *arg0, Vec *arg1, f32 arg2, f32 (*arg3)[4]);
f32 paddleBattle_RockHitCheck(f32 arg0, f32 arg1, Vec *arg2);
f32 paddleBattle_AngleMove(f32 arg0, f32 arg1, f32 arg2);
s32 paddleBattle_HitLineCheck(f32 *arg0, f32 arg1, f32 arg2, f32 arg3, s16 arg4);

// Steers by the difference between both sides, moves the boat along the river, and sets the camera.
void paddleBattle_BoatMain(omObjData *obj) {
    Vec pos;
    Vec dir;
    Matrix4f mtx;
    Matrix4f tilt;
    BoatWork *boat = (BoatWork *) &paddleBattle_Boat;
    s32 i;
    s32 sum;
    f32 a;
    f32 b;
    f32 rate;
    f32 turn;

    paddleBattle_BoatHitState = 0;
    if (paddleBattle_BoatHitF != 0) {
        paddleBattle_BoatHitState = 2;
    }
    boat->hitF = 0;
    if (boat->state == 1) {
        boat->hitSide = boat->side > 0.5;
        if (boat->rateTime == 0) {
            boat->rate[0] = boat->rate[1] = boat->rate[2] = boat->rate[3] = 1.0f;
            boat->strokeNum[0] = boat->strokeNum[1] = boat->strokeNum[2] = boat->strokeNum[3] = 0;
        } else if (boat->rateTime == 40) {
            sum = boat->strokeNum[1] + boat->strokeNum[2] + boat->strokeNum[3];
            // The side with fewer strokes gets a bonus for some time.
            if (sum < boat->strokeNum[0] * 3) {
                a = 1.5f;
                b = 1.0f;
            } else {
                a = 1.0f;
                b = 1.5f;
            }
            boat->rate[0] = a;
            boat->rate[1] = boat->rate[2] = boat->rate[3] = b;
        } else if (boat->rateTime == 120) {
            boat->rateTime = 0;
        }
        boat->rateTime++;
        a = paddleBattle_PlayerPower[boat->order[0]].power * boat->rate[0];
        b = 0.0f;
        for (i = 1; i < 4; i++) {
            b += paddleBattle_PlayerPower[boat->order[i]].power * boat->rate[i];
        }
        boat->turn = b - a * 3.0f;
        boat->pos += boat->speed;
        if (paddleBattle_GameData == 1) {
            boat->speed += 0.05;
            if (boat->speed > 2.0) {
                boat->speed = 2.0f;
            }
        }
        paddleBattle_RiverDirGet(boat->pos, 0.5f, &dir);
        paddleBattle_RiverDirGet(boat->pos - 40.0, 0.5f, &pos);
        a = pos.x * dir.z + -dir.x * pos.z;
        boat->drift += (a * boat->speed * 0.005 - boat->drift) * 0.2;
        b = paddleBattle_RiverWidthGet(boat->pos) / paddleBattle_RiverWidthGet(boat->pos + 10.0);
        paddleBattle_RiverDirGet(boat->pos, boat->side, &dir);
        paddleBattle_RiverDirGet(boat->pos + 10.0f, boat->side, &pos);
        b *= -dir.z * pos.x + pos.z * dir.x;
        boat->side += b * boat->speed * 0.005;
        sum = 1;
        for (i = 0; i < 4; i++) {
            if (boat->pos > paddleBattle_SafeRangeTbl[i].start && boat->pos < paddleBattle_SafeRangeTbl[i].end) {
                sum = 0;
                break;
            }
        }
        if (paddleBattle_GameData != 1) {
            sum = 0;
        }
        b = 250.0 / paddleBattle_RiverWidthGet(boat->pos);
        a = boat->side - 0.5;
        if ((a < 0.0f ? -a : a) > 0.5 - b) {
            if (sum != 0) {
                boat->state++;
                boat->hitState = 1;
                boat->slowTime = 0;
                boat->backTime = 0;
                boat->drift = 0.0f;
                if (a >= 0.0) {
                    paddleBattle_BankHit = 2;
                } else {
                    paddleBattle_BankHit = 1;
                }
            } else {
                boat->side = boat->side > 0.5 ? (f32) (1.0 - b) : b;
            }
        }
        if (paddleBattle_GameData >= 2) {
            boat->state = 3;
            boat->slowTime = 0;
        }
    } else if (boat->state == 2) {
        if (boat->hitState != 0) {
            boat->backTime = 1;
            boat->shakeTime = 20;
            paddleBattle_VoiceSeat = boat->hitSide != 0 ? 0 : ((rand8() << 8) | rand8()) * 90 / 0x10000 / 30 + 1;
            if (paddleBattle_VoiceSeat >= 4) {
                paddleBattle_VoiceSeat = 1;
            }
        }
        if (boat->backTime != 0) {
            boat->backTime++;
            a = boat->side - 0.5 >= 0.0 ? -2.0f : 2.0f;
            b = boat->backTime;
            turn = b >= 30.0f ? 1.0f : (f32) (b / 30.0);
            boat->turn = a * turn;
            b = boat->backTime + 5;
            if (b < 0.0) {
                b = 0.0f;
            }
            rate = b >= 30.0f ? 1.0f : (f32) (b / 30.0);
            boat->pos += rate * boat->speed;
            if (boat->backTime >= 31) {
                boat->state = 1;
            }
        } else {
            b = 250.0 / paddleBattle_RiverWidthGet(boat->pos);
            if (boat->hitSide != 0) {
                b = 1.0 - b;
            }
            boat->side += (b - boat->side) * 0.2;
            boat->turn *= 0.8;
            if (++boat->slowTime < 30) {
                b = 30 - boat->slowTime;
                rate = b < 0.0f ? 0.0f : (f32) (b / 30.0);
                boat->pos += rate * boat->speed;
            }
        }
        boat->rateTime = 0;
    } else if (boat->state == 3) {
        boat->slowTime++;
        paddleBattle_RiverDirGet(boat->pos, 0.5f, &pos);
        obj->trans.x += pos.x * 0.1 * 100.0;
        obj->trans.y += pos.y * 0.1 * 100.0;
        obj->trans.z += pos.z * 0.1 * 100.0;
        if (boat->slowTime == 30 && paddleBattle_IslandF == 0) {
            boat->side = 0.5f;
            boat->rotY = CRot.y - 30.0;
            CRot.x = -30.0f;
            Center.y = obj->trans.y + 200.0;
            Center.x = obj->trans.x;
            Center.z = obj->trans.z;
            CZoom = 800.0f;
            HmfLightDirSet(2, 0.0f, 50.0f, 50.0f);
            paddleBattle_PaddleHideF = 1;
        }
    }
    if (boat->turn > 1.0) {
        boat->turn = 1.0f;
    }
    if (boat->turn < -1.0) {
        boat->turn = -1.0f;
    }
    boat->side += boat->turn * 0.01;
    boat->side += boat->drift;
    if (boat->side > 1.0) {
        boat->side = 1.0f;
    }
    if (boat->side < 0.0) {
        boat->side = 0.0f;
    }
    if (boat->pos > 2000.0) {
        boat->pos = 2000.0f;
    }
    if (boat->pos < 0.0) {
        boat->pos = 0.0f;
    }
    if (boat->state < 3) {
        paddleBattle_RiverPosGet(boat->pos, boat->side, &pos);
        boat->side = paddleBattle_RockHitCheck(boat->pos, boat->side, &pos);
        paddleBattle_RiverPosGet(boat->pos, boat->side, &pos);
        obj->trans.x = pos.x;
        obj->trans.z = pos.z;
        paddleBattle_RiverDirGet(boat->pos, 0.5f, &pos);
        boat->rotY = paddleBattle_AngleMove(atan2df(pos.x, pos.z) + boat->turn * 30.0, boat->rotY, 0.05f);
    }
    pos.x = obj->trans.x;
    pos.y = obj->trans.y + 300.0;
    pos.z = obj->trans.z;
    if (paddleBattle_HitLineCheck(&pos.x, 0.0f, -1000.0f, 0.0f, -1) != 0) {
        boat->groundY = pos.y;
    }
    obj->trans.y += (boat->groundY - obj->trans.y) * 0.2;
    if ((s16) paddleBattle_BoatTiltGet((BoatPoint *) paddleBattle_BoatPointTbl, (Vec *) &obj->trans, boat->rotY, mtx) != 0) {
        if (boat->shakeTime != 0) {
            a = boat->shakeTime / 20.0;
            b = fmod(boat->shakeTime * 20.0, 360.0);
            guRotateF(tilt, a * 10.0, sindf(b), 0.0f, cosdf(b));
            guMtxCatF(tilt, mtx, mtx);
            boat->shakeTime--;
        }
        guTranslateF(boat->mtx, obj->trans.x, obj->trans.y, obj->trans.z);
        MtxRotate(mtx, boat->rotX, boat->rotY, 0.0f);
        guMtxCatF(mtx, boat->mtx, boat->mtx);
        Hu3DMtxCopy(HmfModelData[obj->model[0]].mtx, mtx);
    }
    Center.x += (obj->trans.x + (boat->side - 0.5) * 100.0 - Center.x) * 0.2;
    Center.z += (obj->trans.z - Center.z) * 0.2;
    if (boat->state < 3) {
        Center.y += (obj->trans.y + 300.0 - Center.y) * 0.2;
        a = boat->pos - 60.0f;
        if (a < 0.0) {
            a = 0.0f;
        }
        paddleBattle_RiverPosGet(a, boat->side, &pos);
        if (a <= 20.0) {
            pos.z += 500.0;
        }
        pos.x += (obj->trans.x - pos.x) * 0.3;
        pos.y += 200.0;
        pos.z += 200.0;
        pos.x -= obj->trans.x;
        pos.y -= obj->trans.y;
        pos.z -= obj->trans.z;
        CRot.y = paddleBattle_AngleMove(atan2df(pos.x, pos.z), CRot.y, 0.2f);
        CRot.x = paddleBattle_AngleMove(-atan2df(pos.y, sqrtf(pos.x * pos.x + pos.z * pos.z)), CRot.x, 0.2f);
        CZoom = 1000.0f;
    }
}

void paddleBattle_MotSpeedSet(s16 modelNo, f32 speed) {
    HmfModelData[modelNo].motionSpeed = speed;
}

typedef struct { s32 id[5]; } Motions_800F86D0;
typedef struct { omObjData *obj; s16 seatNo; char pad_06[0x5E]; } PlayerInitWork;
typedef struct { char pad_00[0xC0]; u16 unk_C0; char pad_C2[0x16]; void *motData; char pad_DC[0xC]; } MotWork;
void paddleBattle_PlayerMain(omObjData *arg0);

// Loads the character with the motions and sets the start values.
void paddleBattle_PlayerInit(omObjData *obj) {
    Motions_800F86D0 motionA = { { 15, 56, 57, 58, 59 } };
    Motions_800F86D0 motionB = { { 16, 60, 61, 62, 63 } };
    MotWork *work;
    PlayerInitWork *playerData;
    s32 dir;
    s32 i;
    s32 random;
    s16 playerNo;

    obj->func_ptr = paddleBattle_PlayerMain;
    playerNo = obj->work[0] = paddleBattle_PlayerInitNum++;
    obj->data = HuMemAllocTag(0xE8, 31000);
    memset(obj->data, 0, 0xE8);
    work = obj->data;
    work->motData = HuMemAllocTag(obj->mtncnt * 0xE8, 31000);
    memset(work->motData, 0, obj->mtncnt * 0xE8);
    work->unk_C0 = 0xFFFF;
    playerData = &((PlayerInitWork *) paddleBattle_PlayerData)[obj->work[0]];
    playerData->obj = obj;
    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    dir = CharFileNoTbl[GwPlayer[playerNo].character].motionDir;
    obj->model[0] = LoadFormFile(dir | CharFileNoTbl[GwPlayer[playerNo].character].model[1], 0x99);
    obj->model[5] = LoadFormFile(0x1C, 0x68D);
    for (i = GwPlayer[playerNo].group != 0; i < 4; i++) {
        if (paddleBattle_PlayerOrder[i] < 0) {
            break;
        }
    }
    paddleBattle_PlayerOrder[i] = playerNo;
    obj->work[1] = playerData->seatNo = i;
    obj->work[2] = 15;
    obj->work[3] = 0;
    MgPlayerMotionRegisterData(obj, 0, dir | 0x7C, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 0x7D, 1, 0x20);
    random = ((rand8() & 0xFF) << 8 | (rand8() & 0xFF)) / 32768;
    if (random >= 2) {
        random = 0;
    }
    MgPlayerMotionRegisterData(obj, 2, dir | motionA.id[random], 1, 0x78);
    MgPlayerMotionRegisterData(obj, 3, dir | motionB.id[random], 1, 0x78);
    MgPlayerMotionSet(obj, 0);
}

extern u8 paddleBattle_StickOrderTbl[2][10];

// Looks if the last directions of the stick go round: 1 = one way, 2 = the other way, 0 = no.
s32 paddleBattle_StickTurnCheck(u8 *log, u8 logPos, u8 dir, u8 num) {
    u8 value;
    u8 *sequence;
    s16 i;
    s16 count;
    s16 pos;

    sequence = paddleBattle_StickOrderTbl[0] + 4 - dir;
    pos = logPos;
    count = num;
    for (i = 0; i < num * 8; i++) {
        pos = (pos + 1) & 0x3F;
        value = log[pos];
        if (value != 0) {
            if (value != *sequence++) {
                break;
            }
            if (--count == 0) {
                return 1;
            }
        }
    }
    sequence = paddleBattle_StickOrderTbl[1] + dir;
    pos = logPos;
    count = num;
    for (i = 0; i < num * 8; i++) {
        pos = (pos + 1) & 0x3F;
        value = log[pos];
        if (value != 0) {
            if (value != *sequence++) {
                break;
            }
            if (--count == 0) {
                return 2;
            }
        }
    }
    return 0;
}

// state: 0 = paddles, 1 = was hit, 2 = pleased or sad. stickDir: 1 to 4, or 0 in the middle.
typedef struct { omObjData *obj; s16 seatNo; s16 state; s16 timer; char pad_0A[2]; s16 hitF; s16 weakTime; f32 powerGoal; f32 power; f32 seDist; s16 strokeTime; u8 strokeF; char pad_1F; u8 stickDir; u8 logPos; u8 log[0x42]; } PlayerWork;
#define RAND_100() (((rand8() & 0xFF) << 8 | (rand8() & 0xFF)) * 100 / 65536)
#define FABS(x) ((x) < 0.0f ? -(x) : (x))
extern f32 paddleBattle_BoatMtx[4][4];
extern Vec paddleBattle_SeatPosTbl[];
s16 paddleBattle_PlayerCoinAdd(s16 arg0, s16 arg1);
void paddleBattle_CoinGive(f32 arg0, f32 arg1, f32 arg2, s16 arg3);
double kmc_floor(double x);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
void MgPlayerEffectRewind(omObjData *);
void MgPlayerEffectPlay(omObjData *obj, u8 index, f32 x, f32 y, f32 z, f32 rotX, f32 rotY);

extern s8 ContStkY[4];
// Runs one player in every frame.
void paddleBattle_PlayerMain(omObjData *obj) {
    f32 mtx[4][4];
    s32 playerNo = obj->work[0];
    s32 seatNo = obj->work[1];
    PlayerWork *player = &((PlayerWork *) paddleBattle_PlayerData)[playerNo];
    s32 strokeF;
    s32 dir;
    s32 i;
    f32 x;
    f32 y;
    f32 speed;

    player->hitF = 0;
    if (player->strokeTime != 0) {
        player->strokeTime--;
    }
    if (player->weakTime != 0) {
        player->weakTime--;
    }
    strokeF = 0;
    if (!(GwPlayer[obj->work[0]].flags & 1)) {
        x = ContStkX[GwPlayer[obj->work[0]].port];
        y = ContStkY[GwPlayer[obj->work[0]].port];
        if (FABS(x) > 4.0f || FABS(y) > 4.0f) {
            dir = ((s32) kmc_floor((atan2df(x, y) + 45.0) / 90.0) & 3) + 1;
        } else {
            dir = 0;
        }
        dir = player->stickDir != dir ? dir : 0;
        player->logPos = (player->logPos - 1) & 0x3F;
        player->log[player->logPos] = dir;
        if (dir != 0) {
            strokeF = (s16) paddleBattle_StickTurnCheck(player->log, player->logPos, dir, 3);
            player->stickDir = dir;
        }
    } else {
        if (player->seatNo != 0) {
            s32 slot;

            for (slot = 1; slot < 4; slot++) {
                if (!(GwPlayer[paddleBattle_PlayerOrder[slot]].flags & 1)) {
                    strokeF = slot;
                }
            }
        }
        if (strokeF != 0) {
            // Computer players on the left side mostly paddle together with a human player there.
            strokeF = RAND_100() < 80 ? strokeF : 0;
        }
        if (strokeF != 0) {
            strokeF = ((PlayerWork *) paddleBattle_PlayerData)[paddleBattle_PlayerOrder[strokeF]].strokeF;
        } else {
            strokeF = RAND_100() < GwPlayer[playerNo].cpu_difficulty * 6 + 10;
        }
        if (player->weakTime != 0 && RAND_100() < 30) {
            strokeF = 1;
        }
    }
    strokeF = paddleBattle_GameData == 1 ? strokeF : 0;
    if (strokeF != 0) {
        player->strokeTime = 3;
        player->strokeF = 1;
        paddleBattle_Boat.strokeNum[player->seatNo]++;
    } else {
        player->strokeF = 0;
    }
    if (player->strokeTime != 0) {
        player->powerGoal += 0.2;
        if (player->powerGoal > 1.0) {
            player->powerGoal = 1.0f;
        }
    } else {
        player->powerGoal -= 0.1;
        if (player->powerGoal < 0.0) {
            player->powerGoal = 0.0f;
        }
    }
    player->power += (player->powerGoal - player->power) * 0.2;
    switch (player->state) {
        case 0:
            speed = paddleBattle_GameData == 1 ? (f32) (player->power * 1.8 + 0.2) : 1.0f;
            paddleBattle_MotSpeedSet(obj->model[0], speed * paddleBattle_Boat.rate[player->seatNo]);
            if (paddleBattle_GameData == 1) {
                if ((player->seDist += speed) > 40.0f) {
                    HuAudFXPlayPlayerChecked(0x361, playerNo);
                    player->seDist -= 40.0f;
                }
            }
            strokeF = player->seatNo == 0;
            if (paddleBattle_Boat.hitState == 2 && paddleBattle_Boat.hitSide == strokeF) {
                player->state++;
                player->hitF = 1;
                player->timer = 18;
                MgPlayerMotionSet(obj, 1);
                if (paddleBattle_VoiceSeat == player->seatNo) {
                    CharFXPlay(1119, GwPlayer[playerNo].character);
                    MgPlayerEffectPlay(obj, 5, obj->trans.x, obj->trans.y + 50.0, obj->trans.z, 0.0f, player->seatNo != 0 ? 90.0f : -90.0f);
                    paddleBattle_VoiceSeat = -1;
                }
                if (paddleBattle_Boat.hitState == 2) {
                    omVibrate(playerNo, 2, 2, 20);
                } else {
                    omVibrate(playerNo, 20, 0, 20);
                }
                if (paddleBattle_Boat.hitState == 2) {
                    if (player->seatNo != 0) {
                        for (i = 0; i < 1; i++) {
                            if (paddleBattle_PlayerCoinAdd(playerNo, -1) >= 0) {
                                paddleBattle_CoinGive(obj->trans.x, obj->trans.y, obj->trans.z, paddleBattle_PlayerOrder[0]);
                            }
                        }
                    } else {
                        for (i = 0; i < 1; i++) {
                            if (paddleBattle_PlayerCoinAdd(playerNo, -3) >= 0) {
                                paddleBattle_CoinGive(obj->trans.x, obj->trans.y, obj->trans.z, paddleBattle_PlayerOrder[1]);
                                paddleBattle_CoinGive(obj->trans.x, obj->trans.y, obj->trans.z, paddleBattle_PlayerOrder[2]);
                                paddleBattle_CoinGive(obj->trans.x, obj->trans.y, obj->trans.z, paddleBattle_PlayerOrder[3]);
                            }
                        }
                    }
                }
            }
            if (paddleBattle_GameData == 3) {
                player->state = 2;
            }
            break;
        case 1:
            paddleBattle_MotSpeedSet(obj->model[0], 1.0f);
            if (--player->timer == 0) {
                player->state = 0;
                MgPlayerMotionSet(obj, 0);
                obj->work[2] = 8;
                player->weakTime = 50;
            }
            break;
        case 2:
            paddleBattle_MotSpeedSet(obj->model[0], 1.0f);
            if (paddleBattle_IslandF == 0) {
                MgPlayerMotionSet(obj, obj->work[3] == 0 ? 3 : 2);
            }
            break;
    }
    if (paddleBattle_RockHitWait < 0) {
        omVibrate(playerNo, 10, 0, 10);
    }
    guTranslateF(mtx, paddleBattle_SeatPosTbl[seatNo].x, paddleBattle_SeatPosTbl[seatNo].y, paddleBattle_SeatPosTbl[seatNo].z);
    guMtxCatF(mtx, paddleBattle_BoatMtx, mtx);
    obj->trans.x = mtx[3][0];
    obj->trans.y = mtx[3][1];
    obj->trans.z = mtx[3][2];
    mtx[3][0] = mtx[3][1] = mtx[3][2] = 0.0f;
    Hu3DMtxCopy(HmfModelData[obj->model[0]].mtx, mtx);
    if (obj->work[2] != 0) {
        obj->work[2]--;
        paddleBattle_MotSpeedSet(obj->model[0], 1.0f);
    }
    MgPlayerMotionUpdate(obj);
    MgPlayerEffectRewind(obj);
}

typedef struct { u8 seatNo; char pad_01[0x63]; } PlayerSeat;
extern u16 paddleBattle_PaddleInitNum;
extern PlayerSeat paddleBattle_PlayerSeatData[];
void paddleBattle_PaddleMain(omObjData *arg0);

// Loads the paddle with its motions.
void paddleBattle_PaddleInit(omObjData *obj) {
    MotWork *work;

    obj->func_ptr = paddleBattle_PaddleMain;
    obj->data = HuMemAllocTag(sizeof(MotWork), 0x7918);
    memset(obj->data, 0, sizeof(MotWork));
    work = obj->data;
    work->motData = HuMemAllocTag(obj->mtncnt * 0xE8, 0x7918);
    memset(work->motData, 0, obj->mtncnt * 0xE8);
    work->unk_C0 = -1;
    obj->work[0] = (u8) paddleBattle_PaddleInitNum;
    obj->work[1] = paddleBattle_PlayerSeatData[obj->work[0]].seatNo;
    obj->work[2] = 0;
    if (obj->work[1] == 0) {
        obj->model[0] = LoadFormFile(0x470009, 0x99);
        MgPlayerMotionRegisterData(obj, 0, 0x47000A, 1, 0);
    } else {
        obj->model[0] = LoadFormFile(0x47000B, 0x99);
        MgPlayerMotionRegisterData(obj, 0, 0x47000C, 1, 0);
    }
    MgPlayerMotionSet(obj, 0);
    paddleBattle_PaddleInitNum++;
}

typedef struct { omObjData *obj; s16 seatNo; char pad_06[6]; s16 hitF; char pad_0E[6]; f32 power; char pad_18[0x4C]; } PaddleOwnerWork;
typedef struct { f32 rate[7]; s16 unk_1C; s16 hitState; } BoatRate;
extern BoatRate paddleBattle_BoatPaddleRate;
s32 MgPlayerMotionForce(omObjData *obj, u16 motion);

// The paddle moves with its player and flies up at a hit.
void paddleBattle_PaddleMain(omObjData *obj) {
    PaddleOwnerWork *player = &((PaddleOwnerWork *) paddleBattle_PlayerData)[obj->work[0]];
    omObjData *playerObj = player->obj;
    HmfModel *model = &HmfModelData[obj->model[0]];
    f32 scale;

    if (obj->work[2] == 0) {
        switch (paddleBattle_GameData) {
            case 1:
                scale = player->power * 1.8 + 0.2;
                break;
            case 0:
            case 2:
            default:
                scale = 1.0f;
                break;
        }
        paddleBattle_MotSpeedSet(obj->model[0], scale * paddleBattle_BoatPaddleRate.rate[player->seatNo]);
        if (player->hitF != 0 && paddleBattle_BoatPaddleRate.hitState == 2) {
            obj->work[2] = 18;
            paddleBattle_MotSpeedSet(obj->model[0], 0.0f);
            Hu3DMotionAttrChange(obj->model[0], 1, 1);
        }
    } else {
        obj->work[2]--;
        if (obj->work[2] == 0) {
            Hu3DMotionAttrChange(obj->model[0], 1, 0);
            MgPlayerMotionForce(obj, 0);
        }
    }
    if (paddleBattle_GameData == 2 && paddleBattle_PaddleHideF != 0 && paddleBattle_IslandF == 0) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
    }
    Hu3DMtxCopy(model->mtx, paddleBattle_BoatMtx);
    obj->trans.x = playerObj->trans.x;
    obj->trans.y = playerObj->trans.y;
    obj->trans.z = playerObj->trans.z;
    model->mtx[3][0] = model->mtx[3][1] = model->mtx[3][2] = 0.0f;
    if (obj->work[2] != 0) {
        obj->trans.y += 2.0 * sindf(obj->work[2] / 18.0 * 180.0) * 100.0;
    }
    if (playerObj->work[3] != 0) {
        paddleBattle_MotSpeedSet(obj->model[0], 1.0f);
    }
    MgPlayerMotionUpdate(obj);
}

extern s16 paddleBattle_BankEnemyModel;
void paddleBattle_BankEnemyMain(omObjData *arg0);

// Loads one of the figures that dance on the bank.
void paddleBattle_BankEnemyInit(omObjData *obj) {
    MotWork *work;

    obj->func_ptr = paddleBattle_BankEnemyMain;
    obj->work[0] = paddleBattle_BankEnemyInitNum++;
    obj->data = HuMemAllocTag(sizeof(MotWork), 0x7918);
    memset(obj->data, 0, sizeof(MotWork));
    work = obj->data;
    work->motData = HuMemAllocTag(obj->mtncnt * 0xE8, 0x7918);
    memset(work->motData, 0, obj->mtncnt * 0xE8);
    work->unk_C0 = -1;
    if (paddleBattle_BankEnemyModel < 0) {
        obj->model[0] = paddleBattle_BankEnemyModel = LoadFormFile(0x47000D, 0x9D);
    } else {
        obj->model[0] = Hu3DModelLink(paddleBattle_BankEnemyModel);
    }
    MgPlayerMotionRegisterData(obj, 0, 0x47000E, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, 0x47000F, 1, 0);
    MgPlayerMotionSet(obj, 0);
    obj->work[1] = 1;
    obj->work[3] = 0;
}

extern s16 paddleBattle_BankEnemySeTbl[];

// The figure in a grass skirt runs along the bank and hits the boat when it comes too close.
void paddleBattle_BankEnemyMain(omObjData *obj) {
    Vec dir;
    Vec diff;
    Vec pos;
    omObjData *boatObj = paddleBattle_Boat.obj;
    omObjData *partner;
    s32 hit = 0;
    f32 maxSpeed;
    f32 dist;
    f32 speed;
    f32 angle;
    f32 target;

    if (obj->work[1] == 2 && paddleBattle_BankHit != 0 && obj->work[0] == paddleBattle_Boat.hitSide) {
        paddleBattle_BankHit = 0;
        hit = 1;
    }
    maxSpeed = 50.0f;
    dist = paddleBattle_BoatPos;
    if (obj->work[3] != 0) {
        f32 limit = paddleBattle_SafeRangeTbl[obj->work[3] - 1].end;
        if (dist < limit) {
            dist = limit;
            maxSpeed = 40.0f;
        }
    }
    speed = obj->work[0] != 0 ? 1.0f : 0.0f;
    paddleBattle_RiverPosGet(dist, speed, &pos);
    paddleBattle_RiverDirGet(dist, speed, &dir);
    if (obj->work[0] != 0) {
        diff.x = dir.z;
        diff.z = -dir.x;
        partner = paddleBattle_PlayerData[paddleBattle_PlayerOrder[2]].obj;
    } else {
        diff.x = -dir.z;
        diff.z = dir.x;
        partner = paddleBattle_PlayerData[paddleBattle_PlayerOrder[0]].obj;
    }
    diff.y = dir.y;
    pos.x = pos.x + 2.0 * diff.x * 100.0;
    pos.y = pos.y + 100.0;
    pos.z = pos.z + 2.0 * diff.z * 100.0;
    diff.x = pos.x - obj->trans.x;
    diff.y = pos.y - obj->trans.y;
    diff.z = pos.z - obj->trans.z;
    angle = atan2df(diff.x, diff.z);
    switch (obj->work[1]) {
        case 1:
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            obj->trans.x = pos.x + (obj->work[0] != 0 ? -800.0 : 800.0);
            obj->trans.y = pos.y;
            obj->trans.z = pos.z;
            angle += 90.0;
            obj->rot.y = angle;
            obj->work[1]++;
        case 2:
            speed = sqrtf(diff.x * diff.x + diff.z * diff.z) * 0.5;
            if (speed > maxSpeed) {
                speed = maxSpeed;
            }
            obj->trans.x += sindf(angle) * speed;
            obj->trans.z += cosdf(angle) * speed;
            obj->trans.y += diff.y;
            speed /= maxSpeed;
            if (speed > 1.0) {
                speed = 1.0f;
            }
            target = atan2df(boatObj->trans.x - obj->trans.x, boatObj->trans.z - obj->trans.z) + 90.0;
            if (target >= 360.0) {
                target -= 360.0;
            }
            angle = paddleBattle_AngleMove(angle + 90.0, target, speed);
            if (hit != 0) {
                obj->work[1]++;
                obj->work[2] = 16;
                MgPlayerMotionSet(obj, 1);
                paddleBattle_MotSpeedSet(obj->model[0], 2.0f);
                PlaySound(paddleBattle_BankEnemySeTbl[obj->work[0]]);
            } else if (paddleBattle_SafeRangeTbl[obj->work[3]].start < paddleBattle_BoatPos) {
                obj->work[1] = 4;
                obj->work[2] = 48;
                obj->work[3]++;
            }
            break;
        case 3:
            speed = sqrtf(diff.x * diff.x + diff.z * diff.z) * 0.5;
            if (speed > maxSpeed) {
                speed = maxSpeed;
            }
            obj->trans.x += sindf(angle) * speed;
            obj->trans.z += cosdf(angle) * speed;
            obj->trans.y += diff.y;
            angle = atan2df(partner->trans.x - obj->trans.x, partner->trans.z - obj->trans.z) + 180.0;
            if (obj->work[2] == 8) {
                paddleBattle_BoatHitF = 1;
                PlaySound(868);
            }
            if (--obj->work[2] == 0) {
                MgPlayerMotionSet(obj, 0);
                paddleBattle_MotSpeedSet(obj->model[0], 1.0f);
                obj->work[1] = 2;
                obj->work[2] = 48;
            }
            break;
        case 4:
            diff.x = obj->work[0] != 0 ? -1.0f : 1.0f;
            diff.y = 0.0f;
            diff.z = 0.0f;
            angle = atan2df(diff.x, diff.y);
            obj->trans.x = obj->trans.x + sindf(angle) * 0.15 * 100.0;
            obj->trans.z = obj->trans.z + cosdf(angle) * 0.15 * 100.0;
            angle += 90.0;
            if (--obj->work[2] == 0) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                obj->work[1] = 1;
            }
            break;
    }
    obj->rot.y = paddleBattle_AngleMove(angle, obj->rot.y, 0.2f);
    MgPlayerMotionUpdate(obj);
}

void paddleBattle_EffMainInit(omObjData *arg0);
s16 paddleBattle_AnimLoad(s32 arg0);
extern s16 paddleBattle_CoinSeF;
extern s16 paddleBattle_EffAnim[];
extern s16 paddleBattle_EffSpr;
extern u16 paddleBattle_EffAnimNum;

// flags: 0x80 = in use, 1 = shown, 2 = the position is on the screen. kind: 0 = coin, 1 = flash.
typedef struct { s16 flags; s16 playerNo; s16 kind; char pad_06[2]; f32 x; f32 y; f32 z; f32 speedX; f32 speedY; f32 speedZ; f32 oldX; f32 oldY; f32 oldZ; f32 scale; s16 animNo; s16 bank; s16 step; s16 time; s16 turnNo; } EffWork;
extern EffWork paddleBattle_Eff[];
// Creates the sprites of the effects.
void paddleBattle_EffInit(void) {
    s16 slot;
    s16 animNo;
    s32 i;

    paddleBattle_EffAnimNum = 0;
    animNo = paddleBattle_AnimLoad(0x21);
    slot = paddleBattle_EffAnimNum++;
    paddleBattle_EffAnim[slot] = animNo;
    animNo = paddleBattle_AnimLoad(0x2A);
    slot = paddleBattle_EffAnimNum++;
    paddleBattle_EffAnim[slot] = animNo;
    paddleBattle_EffSpr = SprCreate(0x20, 0);
    for (i = 0; i < 0x20; i++) {
        SprAnimSet(paddleBattle_EffSpr, i, paddleBattle_EffAnim[0], 0);
        SprScaleSet(paddleBattle_EffSpr, i, 1.0f, 1.0f);
        HuSprAlphaSet(paddleBattle_EffSpr, i, 0x100);
        SprAttrSet(paddleBattle_EffSpr, i, 0x9000);
        HuSprAnmModeSet(paddleBattle_EffSpr, i, 0);
    }
    paddleBattle_CoinSeF = 1;
    memset(paddleBattle_Eff, 0, 0x780);
    omAddObj(0x14, 0, 0, -1, paddleBattle_EffMainInit);
}

void paddleBattle_EffMain(void);

void paddleBattle_EffMainInit(omObjData *obj) {
    obj->func_ptr = paddleBattle_EffMain;
}

void paddleBattle_EffCreate(s16 arg0, Vec *arg1, s16 arg2);

// Gives a coin to a player. It flies there from the given place.
void paddleBattle_CoinGive(f32 x, f32 y, f32 z, s16 playerNo) {
    Vec pos;

    paddleBattle_PlayerCoinAdd(playerNo, 1);
    pos.x = x;
    pos.y = y;
    pos.z = z;
    paddleBattle_EffCreate(0, &pos, playerNo);
}

typedef struct { s16 animNo; s16 bank; s16 scale; s16 time; s16 flags; s16 unk_0A; } EffInfo;
extern EffInfo paddleBattle_EffInfoTbl[];

// Starts an effect of this kind in a free sprite.
void paddleBattle_EffCreate(s16 kind, Vec *pos, s16 playerNo) {
    s32 i;
    EffWork *eff;
    omObjData *obj;

    for (i = 0; i < 32; i++) {
        if (paddleBattle_Eff[i].flags == 0) {
            break;
        }
    }
    if (i < 32) {
        eff = &paddleBattle_Eff[i];
        memset(eff, 0, sizeof(EffWork));
        eff->flags = paddleBattle_EffInfoTbl[kind].flags | 0x80;
        eff->animNo = paddleBattle_EffInfoTbl[kind].animNo;
        eff->bank = paddleBattle_EffInfoTbl[kind].bank;
        eff->scale = paddleBattle_EffInfoTbl[kind].scale * 0.01;
        eff->time = paddleBattle_EffInfoTbl[kind].time;
        eff->kind = kind;
        eff->playerNo = playerNo;
        eff->x = pos->x;
        eff->y = pos->y;
        eff->z = pos->z;
        SprAnimSet(paddleBattle_EffSpr, i, paddleBattle_EffAnim[eff->animNo], 0);
        HuSprAnmModeSet(paddleBattle_EffSpr, i, 0);
        obj = paddleBattle_PlayerData[playerNo].obj;
        eff->oldX = obj->trans.x;
        eff->oldY = obj->trans.y;
        eff->oldZ = obj->trans.z;
        switch (kind) {
        case 0:
            eff->time = ((rand8() << 8) | rand8()) * 10 / 0x10000 + 1;
            eff->step = 2;
            eff->turnNo = ((rand8() << 8) | rand8()) * 6 / 0x10000;
            break;
        case 1:
            eff->x = eff->oldX;
            eff->y = eff->oldY + 100.0;
            eff->z = eff->oldZ;
            eff->speedY = 5.0f;
            HuSprColorSet(paddleBattle_EffSpr, i, 0xFF, 0xFF, 0xBE);
            break;
        }
    }
}

extern u8 paddleBattle_CoinTurnTbl[];
void paddleBattle_ScreenPosGet(s16 camNo, Vec *pos, f32 *screenPos);

// Moves and draws all effects.
void paddleBattle_EffMain(void) {
    f32 screen[3];
    EffWork *eff;
    omObjData *obj;
    s32 i;
    f32 gravity;
    f32 time;
    f32 x;
    f32 z;

    paddleBattle_CoinSeF = 1;
    for (eff = paddleBattle_Eff, i = 0; i < 32; i++, eff++) {
        if (eff->flags & 0x80) {
            obj = paddleBattle_PlayerData[eff->playerNo].obj;
            switch (eff->kind) {
                case 0:
                    gravity = -3.0f;
                    eff->speedY += gravity;
                    if (eff->time == 1) {
                        eff->flags |= 1;
                        if (eff->step != 0) {
                            if (eff->step == 2) {
                                time = 20.0f;
                                x = (((rand8() & 0xFF) << 8) | (rand8() & 0xFF)) * 100.0 / 65536.0 - 50.0;
                                z = (((rand8() & 0xFF) << 8) | (rand8() & 0xFF)) * 100.0 / 65536.0 - 50.0;
                            } else {
                                time = 15.0f;
                                z = x = 0.0f;
                                if (paddleBattle_CoinSeF != 0) {
                                    PlaySound(0x108);
                                }
                                paddleBattle_CoinSeF = 0;
                            }
                            eff->step--;
                            eff->time = time;
                            eff->speedX = (x + obj->trans.x - eff->x) / time;
                            eff->speedZ = (z + obj->trans.z - eff->z) / time;
                            eff->speedY = (obj->trans.y - eff->y) / time - gravity * time * 0.5;
                        } else {
                            PlaySound(0xFC);
                            paddleBattle_EffCreate(1, (Vec *) &eff->x, eff->playerNo);
                        }
                    }
                    x = obj->trans.x - eff->oldX;
                    eff->oldX = obj->trans.x;
                    eff->x += x;
                    x = obj->trans.y - eff->oldY;
                    eff->oldY = obj->trans.y;
                    eff->y += x;
                    x = obj->trans.z - eff->oldZ;
                    eff->oldZ = obj->trans.z;
                    eff->z += x;
                    if (++eff->turnNo >= 7) {
                        eff->turnNo = 0;
                    }
                    eff->bank = (u8) (paddleBattle_CoinTurnTbl[eff->turnNo] & 0xF);
                    if (paddleBattle_CoinTurnTbl[eff->turnNo] & 0x80) {
                        SprAttrSet(paddleBattle_EffSpr, i, 1);
                    } else {
                        SprAttrReset(paddleBattle_EffSpr, i, 1);
                    }
                    break;
                case 1:
                    eff->bank++;
                    x = obj->trans.x - eff->oldX;
                    eff->oldX = obj->trans.x;
                    eff->x += x;
                    x = obj->trans.y - eff->oldY;
                    eff->oldY = obj->trans.y;
                    eff->y += x;
                    x = obj->trans.z - eff->oldZ;
                    eff->oldZ = obj->trans.z;
                    eff->z += x;
                    break;
            }
            eff->x += eff->speedX;
            eff->y += eff->speedY;
            eff->z += eff->speedZ;
            if (eff->time != 0) {
                if (--eff->time == 0) {
                    eff->flags = 0;
                }
            }
        }
    }
    for (eff = paddleBattle_Eff, i = 0; i < 32; i++, eff++) {
        if (eff->flags & 1) {
            SprAttrReset(paddleBattle_EffSpr, i, 0x8000);
            if (eff->flags & 2) {
                SprPosSet(paddleBattle_EffSpr, i, eff->x, eff->y);
                SprScaleSet(paddleBattle_EffSpr, i, eff->scale, eff->scale);
            } else {
                paddleBattle_ScreenPosGet(0, (Vec *) &eff->x, screen);
                SprPosSet(paddleBattle_EffSpr, i, screen[0] + 160.0f, screen[1] + 120.0f);
                x = screen[2] * eff->scale;
                SprScaleSet(paddleBattle_EffSpr, i, x, x);
            }
            SprBankSet(paddleBattle_EffSpr, i, eff->bank);
        } else {
            SprAttrSet(paddleBattle_EffSpr, i, 0x8000);
        }
    }
}

extern s16 paddleBattle_RiverPointNum[];

s16 paddleBattle_RiverPointGet(f32 pos, f32 *rate) {
    f32 place = pos * (paddleBattle_RiverPointNum[0] - 2) / 2000.0;
    s16 index = kmc_floor(place);

    place -= index;
    if (index >= paddleBattle_RiverPointNum[0] - 2) {
        index = paddleBattle_RiverPointNum[0] - 3;
        place = 1.0f;
    }
    *rate = place;
    return index;
}

extern Vec paddleBattle_RiverRightTbl[];
extern Vec paddleBattle_RiverLeftTbl[];
// Position on the river. side: 0 = right bank, 1 = left bank.
void paddleBattle_RiverPosGet(f32 riverPos, f32 side, Vec *out) {
    Vec pos;
    f32 t;
    s32 index = paddleBattle_RiverPointGet(riverPos, &t);
    f32 w0 = (1.0 - t) * (1.0 - t) * 0.5;
    f32 w1 = (1.0 - t) * t + 0.5;
    f32 w2 = t * t * 0.5;
    Vec *point = &paddleBattle_RiverRightTbl[index];

    pos.x = w0 * point[0].x + w1 * point[1].x + w2 * point[2].x;
    pos.y = w0 * point[0].y + w1 * point[1].y + w2 * point[2].y;
    pos.z = w0 * point[0].z + w1 * point[1].z + w2 * point[2].z;
    point = &paddleBattle_RiverLeftTbl[index];
    out->x = w0 * point[0].x + w1 * point[1].x + w2 * point[2].x;
    out->y = w0 * point[0].y + w1 * point[1].y + w2 * point[2].y;
    out->z = w0 * point[0].z + w1 * point[1].z + w2 * point[2].z;
    out->x = (out->x - pos.x) * side + pos.x;
    out->y = (out->y - pos.y) * side + pos.y;
    out->z = (out->z - pos.z) * side + pos.z + 10000.0f;
}

// Width of the river at this place.
f32 paddleBattle_RiverWidthGet(f32 riverPos) {
    Vec pos;
    f32 t;
    s32 index = paddleBattle_RiverPointGet(riverPos, &t);
    f32 w0 = (1.0 - t) * (1.0 - t) * 0.5;
    f32 w1 = (1.0 - t) * t + 0.5;
    f32 w2 = t * t * 0.5;
    Vec *point = &paddleBattle_RiverRightTbl[index];

    pos.x = w0 * point[0].x + w1 * point[1].x + w2 * point[2].x;
    pos.y = w0 * point[0].y + w1 * point[1].y + w2 * point[2].y;
    pos.z = w0 * point[0].z + w1 * point[1].z + w2 * point[2].z;
    point = &paddleBattle_RiverLeftTbl[index];
    pos.x -= w0 * point[0].x + w1 * point[1].x + w2 * point[2].x;
    pos.y -= w0 * point[0].y + w1 * point[1].y + w2 * point[2].y;
    pos.z -= w0 * point[0].z + w1 * point[1].z + w2 * point[2].z;
    return sqrtf(pos.x * pos.x + pos.y * pos.y + pos.z * pos.z);
}

// Direction of the river at this place.
void paddleBattle_RiverDirGet(f32 riverPos, f32 side, Vec *out) {
    Vec pos;
    Vec end;
    f32 t;
    s32 index = paddleBattle_RiverPointGet(riverPos, &t);
    f32 w0 = t - 1.0;
    f32 w1 = 1.0 - 2.0 * t;
    f32 w2 = t;
    Vec *point = &paddleBattle_RiverRightTbl[index];

    pos.x = w0 * point[0].x + w1 * point[1].x + w2 * point[2].x;
    pos.y = w0 * point[0].y + w1 * point[1].y + w2 * point[2].y;
    pos.z = w0 * point[0].z + w1 * point[1].z + w2 * point[2].z;
    point = &paddleBattle_RiverLeftTbl[index];
    end.x = w0 * point[0].x + w1 * point[1].x + w2 * point[2].x;
    end.y = w0 * point[0].y + w1 * point[1].y + w2 * point[2].y;
    end.z = w0 * point[0].z + w1 * point[1].z + w2 * point[2].z;
    pos.x = (end.x - pos.x) * side + pos.x;
    pos.y = (end.y - pos.y) * side + pos.y;
    pos.z = (end.z - pos.z) * side + pos.z;
    w0 = 1.0 / sqrtf(pos.x * pos.x + pos.y * pos.y + pos.z * pos.z);
    out->x = w0 * pos.x;
    out->y = w0 * pos.y;
    out->z = w0 * pos.z;
}

extern s16 paddleBattle_BoatPointAngle[];

// Tilts the boat by the height of the water at three points.
s32 paddleBattle_BoatTiltGet(BoatPoint *boatPoint, Vec *pos, f32 rotY, f32 (*mtx)[4]) {
    Vec points[3];
    Vec *point;
    f32 length;
    f32 angle;
    f32 scale;
    s32 i;

    for (i = 0; i < 3; i++) {
        BoatPoint *node;
        Vec *target;

        point = &points[i];
        point->x = pos->x + sindf(rotY + paddleBattle_BoatPointAngle[i]) * 1.5 * 100.0;
        point->z = pos->z + cosdf(rotY + paddleBattle_BoatPointAngle[i]) * 1.5 * 100.0;
        point->y = pos->y + 300.0;
        node = &boatPoint[i];
        target = &node->target;
        if (paddleBattle_HitLineCheck((f32 *) point, 0.0f, -1000.0f, 0.0f, -1) != 0) {
            node->target.x = point->x;
            node->target.y = point->y;
            node->target.z = point->z;
        }
        point->x = node->pos.x = node->pos.x + (target->x - node->pos.x) * 0.1;
        point->y = node->pos.y = node->pos.y + (target->y - node->pos.y) * 0.1;
        point->z = node->pos.z = node->pos.z + (target->z - node->pos.z) * 0.1;
    }
    point = &points[2];
    points[0].x -= points[2].x;
    points[0].y -= points[2].y;
    points[0].z -= points[2].z;
    points[1].x -= points[2].x;
    points[1].y -= points[2].y;
    points[1].z -= points[2].z;
    points[2].x = points[0].y * points[1].z - points[0].z * points[1].y;
    points[2].y = points[0].z * points[1].x - points[0].x * points[1].z;
    points[2].z = points[0].x * points[1].y - points[0].y * points[1].x;
    points[2].y = -points[2].y;
    length = sqrtf(points[2].x * points[2].x + points[2].z * points[2].z);
    if (length >= 0.1) {
        angle = atan2df(length, point->y);
        scale = 1.0 / length;
        guRotateF(mtx, angle, -point->z * scale, 0.0f, scale * point->x);
    } else {
        guMtxIdentF(mtx);
    }
    return 1;
}

#define ABS_F(x) (((x) < 0.0f) ? -(x) : (x))
typedef struct { f32 x; f32 z; } RockPos;
extern RockPos paddleBattle_RockPosTbl[];

// Pushes the boat away from the four rocks and returns its new side.
f32 paddleBattle_RockHitCheck(f32 riverPos, f32 side, Vec *pos) {
    f32 radius = 400.0f;
    f32 dx;
    f32 dz;
    f32 depth;
    s32 i;

    if (paddleBattle_RockHitWait < 0) {
        paddleBattle_RockHitWait = 8;
    } else if (paddleBattle_RockHitWait != 0) {
        paddleBattle_RockHitWait--;
    }
    for (i = 0; i < 4; i++) {
        dz = paddleBattle_RockPosTbl[i].z - pos->z;
        if (ABS_F(dz) < radius) {
            break;
        }
    }
    if (i < 4) {
        dx = paddleBattle_RockPosTbl[i].x - pos->x;
        if (dz * dz + dx * dx < radius * radius) {
            depth = sqrtf(radius * radius - dz * dz);
            depth -= ABS_F(dx);
            if (dx < 0.0) {
                depth = -depth;
            }
            side += depth / 1500.0;
            if (paddleBattle_RockHitWait == 0) {
                paddleBattle_RockHitWait = -1;
            } else {
                paddleBattle_RockHitWait = 8;
            }
        }
    }
    return side;
}

s16 paddleBattle_AnimLoad(s32 file) {
    s16 animNo;
    void *data;

    data = DataRead(file);
    animNo = SprAnimRead(data);
    DataClose(data);
    return animNo;
}

// Turns an angle to the goal on the shorter way, by the given part.
f32 paddleBattle_AngleMove(f32 goal, f32 now, f32 rate) {
    if (goal >= 360.0f) {
        goal -= 360.0f;
    } else if (goal < 0.0) {
        goal += 360.0f;
    }
    goal -= now;
    if (goal < -180.0) {
        goal += 360.0;
    } else if (goal >= 180.0) {
        goal -= 360.0;
    }
    goal = now + goal * rate;
    if (goal >= 360.0f) {
        goal -= 360.0f;
    } else if (goal < 0.0) {
        goal += 360.0f;
    }
    return goal;
}

typedef struct ScreenCamera {
    Vec pos;
    Vec at;
    Vec up;
    char unk_24[0x1C];
    f32 fov;
    char unk_44[0x14];
    struct {
        s16 vscale[4];
        s16 vtrans[4];
    } viewports[4];
    char unk_98[0x460];
} ScreenCamera;
typedef struct {
               u8 vtxNum;
               s8 normal[3];
               s16 vtxNo[4];
               f32 texS[4];
               f32 texT[4];
               u8 vtxMatNo[4];
               s16 matNo;
               s16 texNo;
} HmfObjFace;
typedef struct {
               s16 matNo;
               s16 tpLvl;
               s16 faceNum;
               s16 unk06;
               s16 nameHash;
               s16 vtxStart;
               s16 vtxNum;
               u16 polyStart;
               u16 polyNum;
               char name[0x1C];
               u8 texNo;
               u8 sortNo;
               char unk30[0x12];
               s16 minX;
               s16 minY;
               s16 minZ;
               s16 maxX;
               s16 maxY;
               s16 maxZ;
               char unk4E[2];
               s32 attr;
               HmfObjFace* faces;
               void *linkHmf;
               s32 firstTex;
               s32 lastTex;
               Gfx *dl;
} LocalHmfObjData;
typedef struct HmfMotionCurve {
               u8 type;
               u8 axis;
               u8 interp;
               u8 attr;
               s16 flags;
               s16 unk06;
               u16 target;
               s16 timeIdx;
               s16 valueIdx;
               s16 count;
} HmfMotionCurve;
typedef struct {
               u8 trackNum;
               char unk01[1];
               s16 length;
               char unk04[4];
               HmfMotionCurve **tracks;
               u8 *trackTypes;
               s16 *times;
               f32 *values;
               s32 hookData;
} Hu3DMotionInfo;
typedef struct {
               s16 materialNo;
               s16 keyNum;
               s16 unk04;
               s16 length;
               u16 *times;
               u8 (*colors)[4];
} LocalHmfColorAnim;
typedef struct {
               s16 count;
               s16 attr;
               s16 length;
               f32 time;
               LocalHmfColorAnim entries[16];
} LocalHmfColorMotion;
typedef struct {
               u8 vtxNum;
               s16 vtxNo[4];
               f32 x;
               f32 y;
               f32 z;
} LocalHmfExplodeGroup;
typedef struct {
               char name[0x1C];
               u8 refCount;
               s16 numColors;
               s16 nameHash;
               struct LocalHmfData *file;
               u16 *img;
} LocalHmfPalette;
typedef struct {
               char name[0x1C];
               u8 fmt;
               u8 siz;
               u8 width;
               u8 height;
               s16 unk20;
               s16 paletteNo;
               u16 nameHash;
               s16 unk26;
               void *img;
               struct LocalHmfData *file;
               LocalHmfPalette *palette;
} LocalHmfTexEntry;
typedef struct {
               s16 childNum;
               Vec basePos;
               Vec baseRot;
               Vec baseScale;
               Vec pos;
               Vec rot;
               Vec scale;
               u8 posDirty;
               u8 rotDirty;
               u8 scaleDirty;
               s16 *children;
               struct LocalHmfData *hmf;
               f32 mtx[4][4];
} LocalHmfNodeData;
typedef struct {
               s16 objNo;
               s16 next;
               s16 child;
               Vec basePos;
               Vec baseRot;
               Vec baseScale;
               Vec pos;
               Vec rot;
               u8 posDirty;
               u8 rotDirty;
               struct LocalHmfData *hmf;
               f32 mtx[4][4];
} LocalHmfHierNode;
typedef struct {
    u8 type;
    u8 wrapS;
    u8 wrapT;
    s8 imgSeg;
    s8 palSeg;
    u8 color[4];
    u8 animNo;
    u8 unkA[2];
    LocalHmfTexEntry *tex;
} LocalHmfTexAttr;
typedef struct {
               u8 no;
               u8 lightR;
               u8 lightG;
               u8 lightB;
               u8 lightA;
               u8 ambR;
               u8 ambG;
               u8 ambB;
               u8 ambA;
               u8 hiliteCol[3];
               u8 attr;
               u8 tpLvl;
} LocalHmfMaterial;
typedef struct {
               s8 r;
               s8 g;
               s8 b;
               s8 stat;
               s8 dirX;
               s8 dirY;
               s8 dirZ;
               char unk07[1];
               Light light[1];
} HmfLightData;
typedef union HmfFloatBits {
    s32 word;
    f32 single;
} HmfFloatBits;
typedef struct {
    char name[0x1C];
    s16 vtxNum;
    s16 nameHash;
    s16 unk20;
    char unk22[2];
    f32 scale;
    s16 *vtxNo;
    s16 *pos;
    u8 *normal;
} HmfDispData;
typedef struct {
    char name[0x1C];
    s16 nameHash;
    char unk1E[2];
    HmfFloatBits x;
    HmfFloatBits y;
    HmfFloatBits z;
} HmfMapData;
typedef struct {
    s16 unk00;
    s16 frameNum;
    s16 *shapeNo;
} HmfMtnData;
typedef struct {
    s16 posNo;
    s16 atNo;
    s16 upNo;
    char unk06[2];
    Vec pos;
    Vec at;
    Vec up;
    s32 fov;
} HmfCameraData;
typedef struct {
               s16 count;
               s16 frame;
               s16 *pos;
               u8 *normal;
               u8 *flags;
} HmfVtxAnimWork;
typedef struct LocalHmfData {
               u8 sortNo;
               s8 layer;
               char primEnvCol[8];
               u8 drawnF;
               u8 linkNum;
               s8 drawNum;
               s16 memTag;
               s16 objNum;
               s16 texAttrNum;
               s16 srcVtxNum;
               s16 nodeNum;
               s16 vtxNum;
               s16 polyNum;
               s16 faceVtxNum;
               s16 matNum;
               s16 shapeNum;
               s16 shapeMtnNum;
               s16 pointNum;
               s16 unk26;
               s16 texAnimNum;
               u8 *file;
               u8 *fileEnd;
               u8 *chunks;
               u8 *gridData;
               Gfx **dispList;
               void* vtx;
               Vtx* vtxBuf[4];
               void* srcVtx;
               void *srcNrm;
               HmfVtxAnimWork *vtxAnmWork;
               s16 *vtxMap;
               LocalHmfObjData* objs;
               s16 hierNum;
               char unk6A[2];
               LocalHmfHierNode* hier;
               char unk70[0x14];
               LocalHmfNodeData* nodes;
               LocalHmfTexAttr* texAttrs;
               LocalHmfMaterial* materials;
               Hu3DMotionInfo* motion;
               Hu3DMotionInfo* nextMotion;
               Hu3DMotionInfo* layerMotion;
               LocalHmfColorMotion* colorMotion;
               void *reflectTex;
               f32 motionTime;
               f32 nextMotionTime;
               f32 blendRate;
               f32 layerMotionTime;
               LocalHmfExplodeGroup *explodeGroups;
               HmfDispData *shapes;
               HmfMtnData *shapeMotions;
               HmfCameraData *camera;
               HmfMapData *points;
               u8 *texAnimNo;
               Gfx ***objDl;
               HmfLightData *light;
               void (*rotApply)(f32 (*)[4], f32, f32, f32);
               void (*rotMake)(f32 (*)[4], f32, f32, f32);
               s32 hookData;
} LocalHmfData;
typedef struct {
               char unk00[4];
               f32 speed;
               f32 scale;
               f32 x;
               f32 y;
               f32 z;
               f32 dirX;
               f32 dirY;
               f32 dirZ;
               f32 velX;
               f32 velY;
               f32 velZ;
} HmfParticleData;
typedef struct {
               s16 objNo;
               s16 unk02;
               u16 flags;
               f32 dist;
               f32 distSpeed;
               f32 spread;
               f32 timer;
               void (*updateFunc)(s16);
               Vec origin;
               Vec verts[4];
               HmfParticleData *parts;
} HmfParticle;
typedef struct LocalHmfModel {
               s8 layer;
               u8 cameraMask;
               u8 motionNo;
               u8 motionAttr;
               u8 nextMotionNo;
               u8 nextMotionAttr;
               u8 layerMotionNo;
               s8 layerMotionAttr;
               u8 vtxAnmNo;
               u8 lodModelNo;
               u8 hookObjNo;
               s16 blendLength;
               s16 blendTime;
               s16 gridNo;
               char unk12[2];
               f32 lodDistance;
               s32 attr;
               Vec pos;
               Vec rot;
               Vec scale;
               f32 motionTime;
               f32 motionSpeed;
               f32 motionStart;
               f32 nextMotionTime;
               f32 nextMotionSpeed;
               f32 nextMotionStart;
               f32 layerMotionTime;
               f32 layerMotionSpeed;
               f32 layerMotionStart;
               LocalHmfData* hmf;
               LocalHmfData* hookHmf;
               LocalHmfData* lodHmf;
               void (*drawHook)(Gfx**, s32, s32);
               f32 mtx[4][4];
               HmfLightData *light;
               void *hookData;
               HmfParticle* particle;
} LocalHmfModel;
typedef void (*Hu3DCamModelHook)(void *view, struct LocalHmfModel *model);
void paddleBattle_MtxVecMul(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out);

// Position on the screen, and in [2] the size for this distance.
void paddleBattle_ScreenPosGet(s16 camNo, Vec *pos, f32 *screenPos) {
    ScreenCamera *camera = &((ScreenCamera *)gCameraList)[camNo];
    f32 view[3];
    f32 mtx[4][4];
    f32 rate;
    f32 depth;

    HuGuLookAtF(mtx, camera->pos.x, camera->pos.y, camera->pos.z, camera->at.x, camera->at.y, camera->at.z, camera->up.x,
                  camera->up.y, camera->up.z);
    paddleBattle_MtxVecMul(mtx, pos->x, pos->y, pos->z, view);
    rate = sindf(camera->fov * 0.5);
    rate /= cosdf(camera->fov * 0.5);
    depth = rate * view[2];
    if (depth < 0.0f) {
        depth = -depth;
    }
    screenPos[0] = camera->viewports[Hu3DCamBufNo].vscale[0] / 4.0 * view[0] / depth * 0.75;
    screenPos[1] = camera->viewports[Hu3DCamBufNo].vscale[1] / 4.0 * -view[1] / depth;
    screenPos[2] = 400.0 / depth;
}

void paddleBattle_MtxVecMul(f32 m[4][4], f32 x, f32 y, f32 z, f32 *out) {
    *out++ = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
    *out++ = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
    *out = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
}

extern s16 paddleBattle_LightObjNum;
extern s16 paddleBattle_LightInitNum;
extern s32 paddleBattle_LightObj[];
void paddleBattle_RiverObjInit(omObjData *arg0);
void paddleBattle_LightInit(omObjData *arg0);
void paddleBattle_MistInit(omObjData *arg0);
void paddleBattle_HitModelInit(void);

extern omObjData *paddleBattle_MistObj;
// Creates the river, the mist and the eight beams of light.
void paddleBattle_RiverInit(void) {
    omObjData *obj;
    s32 i;

    paddleBattle_HitModelInit();
    omAddObj(2, 8, 0, -1, paddleBattle_RiverObjInit);
    paddleBattle_MistObj = omAddObj(4, 0xF, 0, -1, paddleBattle_MistInit);
    paddleBattle_LightInitNum = 0;
    paddleBattle_LightObjNum = 0;
    for (i = 0; i < 8; i++) {
        obj = omAddObj(0x16, 1, 0, -1, paddleBattle_LightInit);
        paddleBattle_LightObj[paddleBattle_LightObjNum] = obj;
        omSetStatBit((omObjData *) obj, 0xA0);
        paddleBattle_LightObjNum = (u16) paddleBattle_LightObjNum + 1;
    }
}

void paddleBattle_MistKill(omObjData *arg0);
void paddleBattle_HitModelKill(void);

void paddleBattle_RiverKill(void) {
    paddleBattle_MistKill(paddleBattle_MistObj);
    paddleBattle_HitModelKill();
}

typedef struct { s32 y; s32 z; } WaterPos;
typedef struct { s32 v[4]; } RiverFiles;
typedef struct { WaterPos v[4]; } WaterPosList;
extern s16 paddleBattle_BackSpr;
extern s16 paddleBattle_BackDispWait;
void paddleBattle_RiverMain(omObjData *arg0);
void paddleBattle_HitModelAdd(s16 modelNo);

// Loads the river and its banks. They are also used for the hit check.
void paddleBattle_RiverObjInit(omObjData *obj) {
    RiverFiles stageFiles = { { 0, 1, 2, 3 } };
    RiverFiles waterFiles = { { 4, 5, 6, 7 } };
    WaterPosList pos = { { { 0, 7500 }, { 0, 2500 }, { 0, -2497 }, { -3, -7485 } } };
    s32 i;
    s32 z;
    s16 animNo;

    obj->func_ptr = paddleBattle_RiverMain;
    z = 7500;
    obj->trans.z = z;
    for (i = 0; i < 4; i++) {
        obj->model[i] = ModelRead(stageFiles.v[i] | 0x470000, 0x2099);
        if (z < 0) {
            z += 5;
        }
        Hu3DModelPosSet(obj->model[i], 0.0f, 0.0f, z);
        z -= 5000;
    }
    for (i = 0; i < 4; i++) {
        obj->model[i + 4] = ModelRead(waterFiles.v[i] | 0x470000, 0x2089);
        Hu3DModelPosSet(obj->model[i + 4], 0.0f, pos.v[i].y, pos.v[i].z);
        Hu3DModelVtxBufferCopy(obj->model[i + 4]);
        paddleBattle_HitModelAdd(obj->model[i + 4]);
        Hu3DModelDynamicFree(obj->model[i + 4]);
    }
    omSetStatBit(obj, 0xA0);
    animNo = paddleBattle_AnimLoad(0x470011);
    paddleBattle_BackSpr = SprCreate(1, 0);
    SprAnimSet(paddleBattle_BackSpr, 0, animNo, 0);
    SprPosSet(paddleBattle_BackSpr, 0, 0xA0, 0x40);
    HuSprAlphaSet(paddleBattle_BackSpr, 0, 0x100);
    SprAttrSet(paddleBattle_BackSpr, 0, 0xC000);
    HuSprAnmModeSet(paddleBattle_BackSpr, 0, 0);
    paddleBattle_BackDispWait = 2;
}

extern f32 paddleBattle_WaterScroll;
extern f32 paddleBattle_WaterScrollSlow;
extern char paddleBattle_WaterObjName[][8];
void Hu3DModelObjTexScrollSet(s16 modelId, f32 du, f32 dv, u16 w, u16 h, const char *name, u8 reset);

extern u8 omAllPauseF;
// Moves the textures of the water and hides the far parts of the river.
void paddleBattle_RiverMain(omObjData *obj) {
    Vec pos;
    HmfModel *model;
    s32 tile;
    s32 i;
    s32 reset;
    s32 z;

    if (omPauseChk() + omAllPauseF == 0) {
        paddleBattle_WaterScroll -= 4.0;
        if (paddleBattle_WaterScroll < -32.0) {
            paddleBattle_WaterScroll += 32.0;
        }
        paddleBattle_WaterScrollSlow -= 0.5;
        if (paddleBattle_WaterScrollSlow < -32.0) {
            paddleBattle_WaterScrollSlow += 32.0;
        }
    }
    tile = 3;
    reset = 0;
    for (i = 0; i < 21; i++) {
        if (i % 5 == 0 && i < 20) {
            tile++;
            reset = 1;
        }
        z = (10000 - i * 1000) - Center.z;
        if (z > -3000.0 && z < 2000.0) {
            if (i < 20) {
                Hu3DModelObjTexScrollSet(obj->model[tile], 0.0f, paddleBattle_WaterScroll, 32, 32, paddleBattle_WaterObjName[i], reset);
            } else {
                Hu3DModelObjTexScrollSet(obj->model[tile], 0.0f, paddleBattle_WaterScrollSlow, 32, 32, paddleBattle_WaterObjName[i], reset);
            }
            reset = 0;
        }
    }
    pos.x = Center.x + sindf(CRot.y + 180.0) * 40.0 * 100.0;
    pos.y = Center.y - 200.0 + -500.0;
    pos.z = Center.z + cosdf(CRot.y + 180.0) * 40.0 * 100.0;
    paddleBattle_ScreenPosGet(0, &pos, &pos.x);
    SprPosSet(paddleBattle_BackSpr, 0, 160, pos.y + 112.0f - 16.0f);
    if (paddleBattle_BackDispWait != 0 && --paddleBattle_BackDispWait == 0) {
        SprAttrReset(paddleBattle_BackSpr, 0, 0x8000);
    }
    for (i = 0; i < 8; i++) {
        model = &HmfModelData[obj->model[i]];
        tile = 0;
        if (model->posZ - Center.z < -6000.0) {
            tile |= 0x10;
        }
        if ((i & 3) < 3 && model->posZ - Center.z > 3000.0) {
            tile |= 1;
        }
        if (tile != 0) {
            Hu3DModelAttrChange(obj->model[i], 4, 4);
        } else {
            Hu3DModelAttrChange(obj->model[i], 4, 0);
        }
    }
}

typedef struct { char pad_00[5]; u8 no; char pad_06[2]; f32 width; char pad_0C[8]; f32 height; f32 unk_18; f32 unk_1C; f32 unk_20; f32 unk_24; char pad_28[4]; } LightInitWork;
#define RAND16() ((rand8() << 8) | rand8())
void paddleBattle_LightMain(omObjData *arg0);
extern u16 paddleBattle_LightTexSize[][2];
extern f32 paddleBattle_LightScrollX[];
extern f32 paddleBattle_LightScrollY[];

// Loads one of the beams of light. Each starts at another angle.
void paddleBattle_LightInit(omObjData *obj) {
    LightInitWork *work;

    obj->model[0] = ModelRead(0x120007, 0xDD);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    work = obj->data = HuMemAllocTag(sizeof(LightInitWork), 0x7918);
    memset(work, 0, sizeof(LightInitWork));
    work->no = paddleBattle_LightInitNum;
    obj->func_ptr = paddleBattle_LightMain;
    work->unk_20 = RAND16() * 360.0 / 65536.0;
    work->unk_24 = RAND16() * 360.0 / 65536.0;
    obj->trans.x = Center.x;
    obj->trans.y = Center.y + 800.0;
    obj->trans.z = Center.z;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->scale.y = obj->scale.x = obj->scale.z = 0.5f;
    work->height = RAND16() * 60 / 65536 * 0.01 + 1.0;
    work->width = (f32) (RAND16() * 80 / 65536) * 0.01 + 0.4;
    work->unk_18 = (RAND16() * 300 / 65536 + 100) * 0.002;
    work->unk_1C = (RAND16() * 300 / 65536 + 100) * 0.002;
    obj->work[3] = paddleBattle_LightInitNum < 4 ? paddleBattle_LightInitNum * 16 : RAND16() * 63 / 65536;
    obj->work[1] = 0;
    obj->work[0] = paddleBattle_LightInitNum;
    HuTexSizeGet("sin_dmy_DEF", paddleBattle_LightTexSize[paddleBattle_LightInitNum]);
    paddleBattle_LightScrollX[paddleBattle_LightInitNum] = paddleBattle_LightScrollY[paddleBattle_LightInitNum] = 0.0f;
    paddleBattle_LightInitNum++;
}

typedef struct { char pad_00[5]; u8 no; char pad_06[2]; f32 width; char pad_0C[8]; f32 height; } LightWork;
void MtxRotateY(Mat4 mtx, f32 angle);
void MtxRotateZ(Mat4 mtx, f32 angle);

// Beams of light at the banks.
void paddleBattle_LightMain(omObjData *obj) {
    Matrix4f mtx;
    Vec pos;
    LightWork *work = obj->data;
    s32 side;
    f32 bankSide;
    f32 scale;
    f32 x;

    if (omPauseChk() + omAllPauseF == 0) {
        obj->work[3] = (obj->work[3] + 1) & 0x3F;
        if (obj->work[3] == 0) {
            if (paddleBattle_BoatSide > 0.6) {
                obj->work[0] = 1;
            } else if (paddleBattle_BoatSide < 0.4) {
                obj->work[0] = 0;
            } else {
                obj->work[0] = 0xFF;
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                return;
            }
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            side = obj->work[0] & 1;
            bankSide = side ? 1.0f : 0.0f;
            paddleBattle_RiverPosGet(paddleBattle_BoatPos + 10.0f, bankSide, &pos);
            scale = RAND16() * 800.0 / 65536.0 + 200.0;
            x = pos.x;
            if (side != 0) {
                x -= scale;
            } else {
                x += scale;
            }
            obj->trans.x = x;
            obj->trans.z = pos.z + RAND16() * 200.0 / 65536.0 - 300.0;
            obj->trans.y = pos.y + 900.0;
            work->height = RAND16() * 100 / 65536 * 0.01 + 1.5;
        } else if ((s8) obj->work[0] < 0) {
            return;
        }
        side = obj->work[0] & 1;
        scale = sindf(obj->work[3] * 180 / 64);
        guMtxIdentF(mtx);
        MtxRotateZ(mtx, side ? 40.0f : -40.0f);
        MtxRotateY(mtx, side ? 40.0f : -40.0f);
        MtxScale(mtx, work->width, scale * work->height, work->width);
        Hu3DMtxCopy(HmfModelData[obj->model[0]].mtx, mtx);
        paddleBattle_LightScrollX[work->no] = sindf(obj->work[1] * 1.40625) * 4.0;
        paddleBattle_LightScrollY[work->no] += 0.2f;
        obj->work[1] = (obj->work[1] + 1) & 0x3F;
    }
    Hu3DModelObjTexScrollSet(obj->model[0], paddleBattle_LightScrollX[work->no], paddleBattle_LightScrollY[work->no], paddleBattle_LightTexSize[work->no][0], paddleBattle_LightTexSize[work->no][1], "sin-light1", 1);
}

void HuMemCopy(void *src, void *dst, s32 size);
s32 Hu3DDisplayListModelCreate(s32 attr, void *dl, s32 mode);

// Creates a model for a flat picture, with its own display list.
s32 paddleBattle_MistModelCreate(Vtx_t *vertices, void *anim) {
    Gfx *gfx;
    Gfx *start;
    HmfData *model;
    Vtx_t *vtx;
    Vtx_t *src;
    s32 modelNo;
    s32 size;
    s32 i;
    s32 j;

    start = gfx = HuMemAlloc(0x4000);
    modelNo = Hu3DDisplayListModelCreate(0xC0, start, 4);
    model = HmfModelData[modelNo].hmf;
    model->objs->attr |= 0x01010000;
    model->objs->attr &= ~0x2000;
    HuMemFree(model->dispList);
    model->dispList = HuMemAllocTag(0x20, model->memTag);
    for (i = 0; i < Hu3DBufNum; i++) {
        model->vtxBuf[i] = HuMemAllocTag(0x40, model->memTag);
        vtx = (Vtx_t *) model->vtxBuf[i];
        src = vertices;
        for (j = 0; j < 4; j++) {
            *vtx++ = *src++;
        }
    }
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_LIGHTING | G_CULL_BOTH);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_TEXTURE_GEN_LINEAR);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
    gDPSetBlendColor(gfx++, 1, 1, 1, 1);
    gDPSetPrimColor(gfx++, 0, 0, 0xF0, 0xF8, 0xFF, 0xFF);
    gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0);
    gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    gDPLoadTextureBlock(gfx++, 0x02000000, G_IM_FMT_I, G_IM_SIZ_8b, 128, 32, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gSPVertex(gfx++, 0x01000000, 4, 0);
    gSP2Triangles(gfx++, 0, 1, 2, 0, 0, 2, 3, 0);
    gSPEndDisplayList(gfx++);
    size = (u8 *) gfx - (u8 *) start;
    model->dispList[0] = model->dispList[4] = HuMemAllocTag(size, model->memTag);
    HuMemCopy(start, model->dispList[4], size);
    HuMemFree(start);
    for (i = 0; i < Hu3DBufNum; i++) {
        model->dispList[i + 1] = HuMemAllocTag(0x100, model->memTag);
    }
    return modelNo;
}

typedef struct { Vec scale; Vec rot; Vec pos; } MistData;
extern MistData paddleBattle_MistTbl[];
extern Vtx_t paddleBattle_MistVtx[];
extern s16 paddleBattle_MistAnim;
void paddleBattle_MistMain(omObjData *arg0);

// Loads the mist over the river.
void paddleBattle_MistInit(omObjData *obj) {
    HmfModel *model;
    s32 i;

    obj->func_ptr = paddleBattle_MistMain;
    paddleBattle_MistAnim = paddleBattle_AnimLoad(0x470012);
    obj->model[0] = paddleBattle_MistModelCreate(paddleBattle_MistVtx, SprAnimGet(paddleBattle_MistAnim));
    for (i = 0; i < 15; i++) {
        if (i != 0) {
            obj->model[i] = Hu3DModelLinkLayer(obj->model[0], 5);
        }
        Hu3DModelPosSet(obj->model[i], paddleBattle_MistTbl[i].pos.x, paddleBattle_MistTbl[i].pos.y, paddleBattle_MistTbl[i].pos.z + 10000.0f);
        Hu3DModelRotSet(obj->model[i], paddleBattle_MistTbl[i].rot.x, paddleBattle_MistTbl[i].rot.y, paddleBattle_MistTbl[i].rot.z);
        Hu3DModelScaleSet(obj->model[i], paddleBattle_MistTbl[i].scale.x, paddleBattle_MistTbl[i].scale.y, paddleBattle_MistTbl[i].scale.z);
        if (i == 0) {
            model = &HmfModelData[obj->model[0]];
            omSetTra(obj, model->posX, model->posY, model->posZ);
            omSetRot(obj, model->rotX, model->rotY, model->rotZ);
            omSetSca(obj, model->scaleX, model->scaleY, model->scaleZ);
        }
    }
    obj->work[1] = 0;
}

typedef struct { void *image; char pad_04[8]; } MistFrame;
typedef struct { MistFrame *frames; } MistSpr;

// Makes the display list with the picture of this frame.
void paddleBattle_MistMain(omObjData *obj) {
    HmfData *model;
    MistSpr *sprite;
    Gfx **dispList;
    Gfx *gfx;

    obj->work[1]++;
    if (obj->work[1] >= 7) {
        obj->work[1] = 0;
    }
    if (obj->model[0] != 0) {
        model = HmfModelData[obj->model[0]].hmf;
        sprite = SprAnimGet(paddleBattle_MistAnim);
        dispList = model->dispList;
        gfx = dispList[Hu3DBufNo + 1];
        dispList[0] = gfx;
        gDPPipeSync(&gfx[0]);
        gSPSegment(&gfx[1], 2, osVirtualToPhysical(sprite->frames[obj->work[1]].image));
        gSPDisplayList(&gfx[2], osVirtualToPhysical(model->dispList[4]));
        gDPPipeSync(&gfx[3]);
        gSPEndDisplayList(&gfx[4]);
    }
}

void paddleBattle_MistKill(omObjData *obj) {
    s32 i;

    if (obj != NULL && obj->model[0] != 0) {
        for (i = 0; i < 15; i++) {
            Hu3DModelKill(obj->model[i]);
            obj->model[i] = 0;
        }
    }
}

extern s16 paddleBattle_HitModelNum;
void paddleBattle_HitModelInit(void) {
    paddleBattle_HitModelNum = 0;
}

typedef struct HitVec {
    s16 x;
    s16 y;
    s16 z;
} HitVec;
typedef struct HitFace {
    f32 normal[3];
    f32 dist;
    s16 vtx[4];
    s16 axis;
} HitFace;
typedef struct HitPart {
    s16 faceNum;
    s16 radius;
    HitFace *face;
} HitPart;
typedef struct HitModel {
    s16 modelNo;
    u8 wait;
    u8 partNum;
    HitPart *part;
    HitVec *vtx;
} HitModel;
extern HitModel paddleBattle_HitModelTbl[64];

// Frees the memory of the hit check.
void paddleBattle_HitModelKill(void) {
    HitPart *part;
    s32 i;
    s32 j;

    if (paddleBattle_HitModelNum != 0) {
        for (i = 0; i < paddleBattle_HitModelNum; i++) {
            part = paddleBattle_HitModelTbl[i].part;
            for (j = 0; j < paddleBattle_HitModelTbl[i].partNum; j++) {
                HuMemDirectFree(part->face);
                part++;
            }
            HuMemDirectFree(paddleBattle_HitModelTbl[i].part);
            HuMemDirectFree(paddleBattle_HitModelTbl[i].vtx);
        }
    }
    paddleBattle_HitModelNum = 0;
}

void paddleBattle_HitModelSet(HitModel *hit, s16 modelNo);

void paddleBattle_HitModelAdd(s16 modelNo) {
    paddleBattle_HitModelSet(&paddleBattle_HitModelTbl[paddleBattle_HitModelNum], modelNo);
    paddleBattle_HitModelNum++;
}

s16 paddleBattle_HitFaceSet(HitVec *vtx, HitFace *face, HmfObjFace *src, s16 faceNum);

// Copies the points and faces of a model for the hit check.
void paddleBattle_HitModelSet(HitModel *hit, s16 modelNo) {
    HmfData *hmf = HmfModelData[modelNo].hmf;
    HmfObjData *node;
    HitPart *part;
    s32 i;

    hit->modelNo = modelNo;
    hit->wait = 4;
    i = hmf->srcVtxNum * sizeof(HitVec);
    hit->vtx = HuMemDirectMalloc(i);
    HuMemCopy(hmf->srcVtx, hit->vtx, i);
    hit->partNum = hmf->objNum;
    i = hit->partNum;
    hit->part = HuMemDirectMalloc(i * sizeof(HitPart));
    for (i = 0; i < hmf->objNum; i++) {
        node = &hmf->objs[i];
        part = &hit->part[i];
        part->radius = sqrtf(node->maxX * node->maxX + node->maxY * node->maxY + node->maxZ * node->maxZ);
        part->faceNum = node->faceNum;
        part->face = HuMemDirectMalloc(part->faceNum * sizeof(HitFace));
        // The do { } while (0) does nothing; without it node and part swap registers, and 5 plain rewrites do not match.
        do {
            part->faceNum = paddleBattle_HitFaceSet(hit->vtx, part->face, node->faces, part->faceNum);
        } while (0);
    }
}

// Works out the plane of each face. Walls are left out.
s16 paddleBattle_HitFaceSet(HitVec *vtx, HitFace *face, HmfObjFace *src, s16 faceNum) {
    Vec pos;
    Vec a;
    Vec b;
    f32 scale[2]; // Only [0] is used; a plain f32 gives a smaller stack frame
    s32 num;
    s32 i;
    s32 j;

    num = 0;
    i = 0;
    for (; i < faceNum; i++) {
        for (j = 0; j < 4; j++) {
            face->vtx[j] = src->vtxNo[j];
        }
        if ((src->vtxNum & 7) < 4) {
            face->vtx[3] = -1;
        }
        pos.x = vtx[face->vtx[1]].x;
        a.x = vtx[face->vtx[0]].x - pos.x;
        b.x = vtx[face->vtx[2]].x - pos.x;
        pos.y = vtx[face->vtx[1]].y;
        a.y = vtx[face->vtx[0]].y - pos.y;
        b.y = vtx[face->vtx[2]].y - pos.y;
        pos.z = vtx[face->vtx[1]].z;
        a.z = vtx[face->vtx[0]].z - pos.z;
        b.z = vtx[face->vtx[2]].z - pos.z;
        face->normal[0] = a.y * b.z - a.z * b.y;
        face->normal[1] = a.z * b.x - a.x * b.z;
        face->normal[2] = a.x * b.y - a.y * b.x;
        scale[0] = 1.0 / sqrtf(face->normal[0] * face->normal[0] + face->normal[1] * face->normal[1] + face->normal[2] * face->normal[2]);
        // The empty do { } while (0) does nothing; without it the first product below keeps scale in a register. 3 plain rewrites do not match.
        do {
        } while (0);
        face->normal[0] = face->normal[0] * scale[0];
        face->normal[1] = face->normal[1] * scale[0];
        face->normal[2] = face->normal[2] * scale[0];
        face->dist = -(pos.x * face->normal[0] + pos.y * face->normal[1] + pos.z * face->normal[2]);
        face->axis = (face->normal[0] < 0 ? -face->normal[0] : face->normal[0]) >= (face->normal[1] < 0 ? -face->normal[1] : face->normal[1]) ? ((face->normal[0] < 0 ? -face->normal[0] : face->normal[0]) >= (face->normal[2] < 0 ? -face->normal[2] : face->normal[2]) ? 0 : 2) : ((face->normal[1] < 0 ? -face->normal[1] : face->normal[1]) >= (face->normal[2] < 0 ? -face->normal[2] : face->normal[2]) ? 1 : 2);
        src++;
        if (!((face->normal[1] < 0 ? -face->normal[1] : face->normal[1]) < 0.1)) {
            face++;
            num++;
        }
    }
    return num;
}

extern HitVec *paddleBattle_HitVtx;
// How far along the line the hit is, from 0 to 1.
extern f32 paddleBattle_HitDist;

typedef struct { f32 normalX; f32 normalY; f32 normalZ; f32 dist; s16 vtx[4]; s16 axis; char pad_1A[2]; } HitFaceData;
void paddleBattle_HitFaceCheck(HitFaceData *arg0, s16 arg1, Vec *arg2, Vec *arg3);

// Moves the position along the line up to the first face. Returns 1 at a hit.
s32 paddleBattle_HitLineCheck(f32 *linePos, f32 dx, f32 dy, f32 dz, s16 skipModelNo) {
    Vec next;
    Vec pos;
    Vec dir;
    HitPart *part;
    HmfModel *model;
    s32 i;
    s32 j;
    s32 result;

    paddleBattle_HitDist = 1.1f;
    next.x = dx + linePos[0];
    next.y = dy + linePos[1];
    next.z = dz + linePos[2];
    dir.x = dx;
    dir.y = dy;
    dir.z = dz;
    for (i = 0; i < paddleBattle_HitModelNum; i++) {
        if (paddleBattle_HitModelTbl[i].modelNo != skipModelNo) {
            model = &HmfModelData[paddleBattle_HitModelTbl[i].modelNo];
            pos.x = linePos[0] - model->posX;
            pos.y = linePos[1] - model->posY;
            pos.z = linePos[2] - model->posZ;
            paddleBattle_HitVtx = paddleBattle_HitModelTbl[i].vtx;
            part = paddleBattle_HitModelTbl[i].part;
            for (j = 0; j < paddleBattle_HitModelTbl[i].partNum; j++, part++) {
                paddleBattle_HitFaceCheck(part->face, part->faceNum, &pos, &dir);
            }
        }
    }
    result = 0;
    if (paddleBattle_HitDist < 0.0 || paddleBattle_HitDist > 1.0) {
        paddleBattle_HitDist = 1.0f;
    } else {
        result = 1;
    }
    linePos[0] += dx * paddleBattle_HitDist;
    linePos[1] += dy * paddleBattle_HitDist;
    linePos[2] += dz * paddleBattle_HitDist;
    return result;
}

// Finds the face that the line from pos in the direction dir meets. HitDist gets the distance.
void paddleBattle_HitFaceCheck(HitFaceData *face, s16 faceNum, Vec *pos, Vec *dir) {
    f32 posX = pos->x;
    f32 posY = pos->y;
    f32 posZ = pos->z;
    f32 dirX = dir->x;
    f32 dirY = dir->y;
    f32 dirZ = dir->z;
    HitVec *vtx1;
    HitVec *vtx2;
    f32 t;
    s16 x;
    s16 y;
    s16 z;
    s32 i;
    s32 j;
    s32 count;
    s32 sign;
    s32 cross;
    s32 total;

    total = faceNum;
    i = 0;
    for (j = 0; j < total; j++, face++) {
        t = dirX * face->normalX + dirY * face->normalY + dirZ * face->normalZ;
        if (t == 0.0) {
            continue;
        }
        t = -(posX * face->normalX + posY * face->normalY + posZ * face->normalZ + face->dist) / t;
        if (t < 0.0) {
            continue;
        }
        if (paddleBattle_HitDist <= t) {
            continue;
        }
        x = posX + t * dirX;
        y = posY + t * dirY;
        z = posZ + t * dirZ;
        if (face->vtx[3] >= 0) {
            vtx2 = &paddleBattle_HitVtx[face->vtx[3]];
            count = 4;
        } else {
            vtx2 = &paddleBattle_HitVtx[face->vtx[2]];
            count = 3;
        }
        switch (face->axis) {
            case 0:
                sign = (face->normalX >= 0.0f) ? 1 : -1;
                for (i = 0; i < count; i++) {
                    vtx1 = vtx2;
                    vtx2 = &paddleBattle_HitVtx[face->vtx[i]];
                    cross = (y - vtx1->y) * (vtx2->z - vtx1->z) - (z - vtx1->z) * (vtx2->y - vtx1->y);
                    if (cross != 0 && (sign ^ cross) < 0) {
                        break;
                    }
                }
                break;
            case 1:
                sign = (face->normalY >= 0.0f) ? 1 : -1;
                for (i = 0; i < count; i++) {
                    vtx1 = vtx2;
                    vtx2 = &paddleBattle_HitVtx[face->vtx[i]];
                    cross = (z - vtx1->z) * (vtx2->x - vtx1->x) - (x - vtx1->x) * (vtx2->z - vtx1->z);
                    if (cross != 0 && (sign ^ cross) < 0) {
                        break;
                    }
                }
                break;
            case 2:
                sign = (face->normalZ >= 0.0f) ? 1 : -1;
                for (i = 0; i < count; i++) {
                    vtx1 = vtx2;
                    vtx2 = &paddleBattle_HitVtx[face->vtx[i]];
                    cross = (x - vtx1->x) * (vtx2->y - vtx1->y) - (y - vtx1->y) * (vtx2->x - vtx1->x);
                    if (cross != 0 && (sign ^ cross) < 0) {
                        break;
                    }
                }
                break;
        }
        if (i >= count) {
            paddleBattle_HitDist = t;
        }
    }
}
