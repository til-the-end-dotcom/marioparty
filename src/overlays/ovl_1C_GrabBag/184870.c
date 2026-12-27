// Grab Bag, the players: the scene before the start, grabbing, stealing, the computer players, the camera, and the counters on the screen.
#include "common.h"
#include "GrabBag.h"

s16 grabBag_CreateNo = 0; // player that is created
s32 grabBag_PlayerOrder[] = { 0, 1, 2, 3 };

u8 grabBag_StartSpots[][4] = { // start places of the players for each plan
    { 0, 1, 2, 3 },
    { 1, 2, 3, 0 },
    { 2, 3, 0, 1 },
    { 3, 0, 1, 2 },
};

s16 grabBag_ScorePos[][2] = {
    { 56, 38 },
    { 264, 38 },
    { 56, 216 },
    { 264, 216 },
};

s32 grabBag_Scores[4] = { 0 };
s8 grabBag_IsFalling = 0;
s8 grabBag_IsLanded = 0;
s8 grabBag_IsStepSoundOn[4] = { 0 };
u16 grabBag_LastButtons[10] = { 0 };

// Adds the objects of the players.
void grabBag_PlayerCreate(void) {
    s32 i;

    grabBag_SpotPlan = rand8() & 3;
    MgPhysicsInit();
    MgFriction = 0.2f;
    MgPlayerNum = 0;
    for (i = 0; i < 4; i++) {
        MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 11, 50, -1, grabBag_PlayerObjInit);
        omSetStatBit(MgPlayerObjs[i], OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    }
    omAddObj(2, 0, 0, -1, grabBag_ScoreInit);
}

// Loads a player, the bag and the motions. The bag hangs on the back of the model.
void grabBag_PlayerObjInit(omObjData *obj) {
    s32 character;
    s32 dir;
    s32 file;
    s32 attr;

    obj->trans.x = grabBag_StartSpots[0][grabBag_SpotPlan * 4 + grabBag_CreateNo] * 256.0f + 450.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = -450.0f - grabBag_StartSpots[0][grabBag_SpotPlan * 4 + grabBag_CreateNo] * 256.0f;
    character = (s8) GwPlayer[grabBag_PlayerOrder[grabBag_CreateNo]].character;
    dir = CharFileNoTbl[character].motionDir;
    file = CharFileNoTbl[character].model[0];
    grabBag_PlayerInit(obj, dir, file, grabBag_PlayerOrder[grabBag_CreateNo], 0x2D9);
    obj->model[3] = LoadFormFile(0x19, 0x2CD);
    obj->model[4] = LoadFormFile(0x1A, 0x2CD);
    obj->model[6] = LoadFormFile(0x1B, 0x2CD);
    obj->model[5] = LoadFormFile(0x1C, 0x2CD);
    obj->model[7] = LoadFormFile(0x1E, 0x2CD);
    obj->model[8] = LoadFormFile(0x1D, 0x2CD);
    attr = 0x2D9;
    switch ((u32) dir >> 16) {
    case 1:
        obj->model[9] = LoadFormFile(0x2F0000, (u16) attr);
        obj->model[10] = LoadFormFile(0x2F0001, attr | 4);
        break;
    case 2:
        obj->model[9] = LoadFormFile(0x2F0002, (u16) attr);
        obj->model[10] = LoadFormFile(0x2F0003, attr | 4);
        break;
    case 6:
        obj->model[9] = LoadFormFile(0x2F0004, (u16) attr);
        obj->model[10] = LoadFormFile(0x2F0005, attr | 4);
        break;
    case 3:
        obj->model[9] = LoadFormFile(0x2F0006, (u16) attr);
        obj->model[10] = LoadFormFile(0x2F0007, attr | 4);
        break;
    case 4:
        obj->model[9] = LoadFormFile(0x2F0008, (u16) attr);
        obj->model[10] = LoadFormFile(0x2F0009, attr | 4);
        break;
    case 5:
        obj->model[9] = LoadFormFile(0x2F000A, (u16) attr);
        obj->model[10] = LoadFormFile(0x2F000B, attr | 4);
        break;
    }
    Hu3DModelVtxBufferCopy(obj->model[9]);
    Hu3DModelAttrChange(obj->model[9], 0x4000, 0x4000);
    Hu3DModelAttrChange(obj->model[10], 0x4000, 0x4000);
    switch ((u32) dir >> 16) {
    case 1:
        Hu3DModelHookSet(obj->model[9], obj->model[0], (s32) "karada_2_1_1_1");
        Hu3DModelHookSet(obj->model[10], obj->model[0], (s32) "karada_2_1_1_1");
        break;
    case 2:
        Hu3DModelHookSet(obj->model[9], obj->model[0], (s32) "Luigi1-karada_1_2_1");
        Hu3DModelHookSet(obj->model[10], obj->model[0], (s32) "Luigi1-karada_1_2_1");
        break;
    case 6:
        Hu3DModelHookSet(obj->model[9], obj->model[0], (s32) "C002_000b-cone7_1_1_1_1");
        Hu3DModelHookSet(obj->model[10], obj->model[0], (s32) "C002_000b-cone7_1_1_1_1");
        break;
    case 3:
        Hu3DModelHookSet(obj->model[9], obj->model[0], (s32) "c003_000-yoshi_body_2");
        Hu3DModelHookSet(obj->model[10], obj->model[0], (s32) "c003_000-yoshi_body_2");
        break;
    case 4:
        Hu3DModelHookSet(obj->model[9], obj->model[0], (s32) "Luigi1-karada_2_1_1");
        Hu3DModelHookSet(obj->model[10], obj->model[0], (s32) "Luigi1-karada_2_1_1");
        break;
    case 5:
        Hu3DModelHookSet(obj->model[9], obj->model[0], (s32) "c005_000-cyl1_1_3");
        Hu3DModelHookSet(obj->model[10], obj->model[0], (s32) "c005_000-cyl1_1_3");
        break;
    }
    obj->func_ptr = grabBag_PlayerMain;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    MgPlayerHitFlagSet((s32) obj, 0, 2);
    MgPlayerHitFlagSet((s32) obj, 1, 2);
    MgPlayerMotionRegisterData(obj, 0, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, dir | 3, 1, 0);
    MgPlayerMotionRegisterData(obj, 5, dir | 4, 0, 0);
    MgPlayerMotionRegisterData(obj, 6, dir | 5, 1, 0x13);
    MgPlayerMotionRegisterData(obj, 0x11, dir | 0x18, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x15, dir | 0x62, 0, 0);
    MgPlayerMotionRegister(obj, 3, dir | 0x60, 1, 0);
    MgPlayerMotionRegister(obj, 4, dir | 0x61, 1, 0);
    MgPlayerMotionRegister(obj, 0x1E, dir | 0x63, 0, 0);
    MgPlayerMotionRegister(obj, 0x1F, dir | 0x64, 0, 0);
    MgPlayerMotionRegister(obj, 0x20, dir | 0x67, 0, 0);
    if (rand8() >> 7 == 0) {
        MgPlayerMotionRegisterData(obj, 0xD, dir | 0xF, 1, 0x78);
    } else {
        MgPlayerMotionRegisterData(obj, 0xD, dir | 0x38, 1, 0x78);
    }
    MgPlayerMotionRegisterData(obj, 0xE, dir | 0x10, 1, 0x78);
    switch ((u32) dir >> 16) {
    case 1:
        MgPlayerMotionRegisterData(obj, 9, dir | 0x32, 0, 0);
        MgPlayerMotionRegisterData(obj, 0xC, dir | 0x3E, 0, 0);
        break;
    case 2:
        MgPlayerMotionRegisterData(obj, 9, dir | 0x3B, 0, 0);
        MgPlayerMotionRegisterData(obj, 0xC, dir | 0x3F, 0, 0);
        break;
    case 6:
        MgPlayerMotionRegisterData(obj, 9, dir | 0x32, 0, 0);
        MgPlayerMotionRegisterData(obj, 0xC, dir | 0x3E, 0, 0);
        break;
    case 3:
        MgPlayerMotionRegisterData(obj, 9, dir | 0x3A, 0, 0);
        MgPlayerMotionRegisterData(obj, 0xC, dir | 0x3E, 0, 0);
        break;
    case 4:
    case 5:
        MgPlayerMotionRegisterData(obj, 9, dir | 0x32, 0, 0);
        MgPlayerMotionRegisterData(obj, 0xC, dir | 0x3F, 0, 0);
        break;
    }
    MgPlayerMotionRegisterData(obj, 0x17, dir | 0x78, 1, 0);
    MgPlayerMotionRegisterData(obj, 0x1D, dir | 0x55, 1, 0);
    MgPlayerMotionSet(obj, 0);
    grabBag_CreateNo++;
}

// Loads the model and motions of a player.
void grabBag_PlayerInit(omObjData *obj, u32 dir, s32 file, u16 playerNo, u16 attr) {
    BagPlayer *player;
    s32 i;

    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    obj->data = HuMemAllocTag(sizeof(BagPlayer), OM_OBJ_TAG);
    memset(obj->data, 0, sizeof(BagPlayer));
    player = obj->data;
    player->base.motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerMotion), OM_OBJ_TAG);
    memset(player->base.motions, 0, obj->mtncnt * sizeof(MgPlayerMotion));
    obj->model[0] = LoadFormFile(dir | file, attr);
    obj->model[1] = ModelRead2(6, attr);
    MgModelVtxBufCopy(obj->model[1]);
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = -1;
    }
    for (i = 0; i < obj->mtncnt; i++) {
        player->base.motions[i].attr = player->base.motions[i].loopStart = 0;
    }
    player->base.padNo = GwPlayer[grabBag_PlayerOrder[grabBag_CreateNo]].port;
    if (GwPlayer[grabBag_PlayerOrder[grabBag_CreateNo]].flags & PLAYER_IS_CPU) {
        player->control = -1;
    } else if (!(GwPlayer[grabBag_PlayerOrder[grabBag_CreateNo]].flags & PLAYER_IS_CPU)) {
        player->control = 1;
    }
    player->base.motionLockF = 0;
    player->base.speedScale = 1.0f;
    player->base.loopCount = 0xFFFF;
    player->base.airSpeedScale = 0.5f;
    player->base.throwScale = 1.0f;
    player->base.tiltX = player->base.tiltY = player->base.tiltZ = 0.0f;
    player->base.playerNo = playerNo;
    player->base.angle = 0.0f;
    player->presses = 0;
    player->unk165 = 0;
    player->role = BAG_ROLE_NONE;
    player->partner = -1;
    player->idleTime = 0;
    MgPlayerRadiusSet(obj, 40.0f);
    MgPlayerHeightSet(obj, 150.0f);
    MgPlayerPunchReachSet(obj, 20.0f);
    MgPlayerFallSpeedSet(obj, 1000.0f);
    if (_CheckFlag(FLAG_ISLAND) != 0 && player->base.playerNo == 0) {
        player->startMushrooms = player->mushrooms = 0;
    } else {
        player->startMushrooms = player->mushrooms = GwPlayer[grabBag_PlayerOrder[grabBag_CreateNo]].coins;
    }
    player->startScore = player->score = player->mushrooms + player->golden + player->bonus;
    grabBag_ScoreSet(player->base.playerNo, player->mushrooms);
    player->grabTime = 0;
    player->unk166 = 0;
    player->grabbing = 0;
    player->isStealing = 0;
    player->unk160 = 0;
    switch (dir >> 16) {
        case 5:
            player->base.squashScale = 0.7f;
            break;
        case 3:
            player->base.squashScale = 0.9f;
            break;
        case 4:
            player->base.squashScale = 0.8f;
            break;
        default:
            player->base.squashScale = 1.0f;
            break;
    }
    i = dir >> 16;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_WALK] = i + 0x112;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_RUN] = i + 0x119;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_BRAKE] = i + 0x120;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_JUMP] = i + 0x127;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_LAND] = i + 0x12E;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_PUNCH] = i + 0x135;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_AIR_ATTACK] = i + 0x13C;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_BUMP] = 0x144;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_HIT] = 0x145;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_STOMP] = 0x146;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_HIPDROP] = i + 0x147;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_HIPDROP_LAND] = i + 0x14E;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_THROW] = 0x160;
    MgPlayerSeTbl[player->base.playerNo][MG_SE_FALL] = 0x162;
}

// Runs a player every frame.
void grabBag_PlayerMain(omObjData *obj) {
    PlayerWork *work;

    work = obj->data;
    grabBag_BagScaleSet(obj);
    if (((omPauseChk()) + omAllPauseF) == 0) {
        if (mgPlayStat == 0) {
            grabBag_ScoreHide();
            grabBag_PlayerIntro(obj);
            return;
        }
        if ((u32) (mgPlayStat - 2) < 2) {
            grabBag_ScoreHide();
            grabBag_ResultCheck();
            if ((GMesStatAllGet() == 0) || (GMesStatAllGet() & 2)) {
                grabBag_PlayerResult(obj);
            }
            work->speed = 0.0f;
            MgPlayerMain(obj);
            return;
        }
        if (mgPlayStat == 1) {
            grabBag_ScoreSet(work->playerNo, work->mushrooms);
            grabBag_ScoreShow();
            grabBag_PlayerGrabCheck(obj);
            if (work->padNo == 3) {
                grabBag_CameraUpdate();
            }
        }
    }
}

// Before the start the players run in a circle, and are thrown back when the thing falls down. role holds the step here.
void grabBag_PlayerIntro(omObjData *obj) {
    PlayerWork *work;
    f32 angle;
    s8 playerNo;
    HmfModel *model;

    model = &HmfModelData[obj->model[0]];
    work = obj->data;
    playerNo = work->playerNo;
    if (grabBag_IsStepSoundOn[playerNo] == 0) {
        HuAudFXPlayPlayerChecked(MgPlayerSeTbl[playerNo][1], playerNo);
        grabBag_IsStepSoundOn[work->playerNo] = 1;
    }
    if ((grabBag_StepTimer == ((grabBag_StepTimer / 15) * 0xF)) && !(work->role & 8)) {
        grabBag_IsStepSoundOn[work->playerNo] = 0;
    }
    grabBag_StepTimer++;
    if (grabBag_IsLanded == 1) {
        obj->trans.y = 0.0f;
        model->motionSpeed = 1.0f;
        return;
    }
    if ((obj->trans.x <= 150.0f) && (obj->trans.z >= -150.0f)) {
        work->role |= 4;
    }
    if (work->role & 4) {
        angle = atan2df(-obj->trans.x, -obj->trans.z) + 90.0f;
    } else {
        angle = atan2df(-obj->trans.x, -obj->trans.z);
    }
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    work->angle = angle;
    if ((grabBag_IsThrownBack == 1) && !(work->role & 8)) {
        work->role |= 8;
        work->angle = atan2df(-obj->trans.x, -obj->trans.z);
        model->motionSpeed = 0.5f;
        MgPlayerMotionSet(obj, 0x1E);
        MgPlayerMotionUpdate(obj);
    } else if (!(work->role & 8)) {
        obj->trans.x += sindf(work->angle) * 20.0f;
        obj->trans.z += cosdf(work->angle) * 20.0f;
        MgPlayerMotionSet(obj, 2);
        MgPlayerMotionUpdate(obj);
    } else {
        obj->trans.x -= sindf(work->angle) * 32.0f;
        obj->trans.z -= cosdf(work->angle) * 32.0f;
        if (grabBag_IsFalling == 1) {
            obj->trans.y -= 32.0f;
            if (obj->trans.y < 0.0f) {
                grabBag_IsLanded = 1;
            }
        } else {
            obj->trans.y += 32.0f;
            if (obj->trans.y > 128.0f) {
                grabBag_IsFalling = 1;
            }
        }
    }
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx[0], 0.0f, work->angle, 0.0f);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
}

typedef struct PlayerCount {
    /* 0x00 */ char unk_00[0xF2];
    /* 0xF2 */ s16 mushrooms;
    /* 0xF4 */ char unk_F4[0x6];
    /* 0xFA */ s16 startMushrooms;
} PlayerCount;

// Finds out how many players have more mushrooms than at the start.
void grabBag_ResultCheck(void) {
    s32 i;
    s32 winNum;
    s32 sameNum;
    PlayerCount *player;

    i = 0;
    winNum = 0;
    sameNum = 0;
    do {
        player = MgPlayerObjs[i]->data;
        if ((player->mushrooms - (player->startMushrooms)) > 0) {
            winNum++;
        } else {
            sameNum += player->mushrooms == player->startMushrooms;
        }
        i++;
    } while (i < 4);
    if (winNum == 1) {
        grabBag_Result = 0;
        return;
    }
    if (sameNum == 4) {
        grabBag_Result = 2;
    } else {
        grabBag_Result = 1;
    }
}

// A player at the end: the coins, and a glad or sad motion.
void grabBag_PlayerResult(omObjData *obj) {
    PlayerWork *player;
    s16 coins;

    player = obj->data;
    Hu3DModelAttrChange(MgObjs[grabBag_StolenItem]->model[0], 4, 4);
    Hu3DModelAttrChange(MgObjs[grabBag_StolenItem]->model[1], 4, 4);
    if (player->unk_F1 == 0) {
        coins = player->mushrooms - player->startMushrooms;
        GwPlayer[player->playerNo].coins_mg = coins;
        player->unk_F1 = 1;
    }
    if (obj->trans.y <= 3.0f) {
        if (grabBag_Result == 2) {
            player->angle = 0.0f;
            if (_CheckFlag(FLAG_ISLAND) == 0) {
                MgPlayerMotionSet(obj, 0xE);
            } else {
                MgPlayerMotionSet(obj, 0);
            }
        } else if (player->score < ((s16 *) player)[0x7C]) {
            player->angle = 0.0f;
            if (_CheckFlag(FLAG_ISLAND) == 0) {
                MgPlayerMotionSet(obj, 0xD);
            } else {
                MgPlayerMotionSet(obj, 0);
            }
        } else if (player->score > ((s16 *) player)[0x7C]) {
            player->angle = 0.0f;
            if (_CheckFlag(FLAG_ISLAND) == 0) {
                MgPlayerMotionSet(obj, 0xE);
            } else {
                MgPlayerMotionSet(obj, 0);
            }
        } else {
            player->angle = 0.0f;
            MgPlayerMotionSet(obj, 0);
        }
        MgPlayerMotionUpdate(obj);
    } else {
        obj->trans.y -= 25.0f;
        if (obj->trans.y < 3.0f) {
            obj->trans.y = 3.0f;
        }
    }
}

// Keeps all players in view.
void grabBag_CameraUpdate(void) {
    Vec pos;
    Vec2f screenPos;
    Vec2f sum;
    s32 i;
    s32 zoomDir;

    sum.x = sum.y = 0.0f;
    for (i = 0; i < 4; i++) {
        pos.x = MgPlayerObjs[i]->trans.x;
        pos.y = MgPlayerObjs[i]->trans.y;
        pos.z = MgPlayerObjs[i]->trans.z;
        Convert3DTo2D(0, &pos, &screenPos);
        sum.x += screenPos.x;
        sum.y += screenPos.y;
    }
    for (i = 0; i < 4; i++) {
        pos.x = MgPlayerObjs[i]->trans.x;
        pos.y = MgPlayerObjs[i]->trans.y;
        pos.z = MgPlayerObjs[i]->trans.z;
        Convert3DTo2D(0, &pos, &screenPos);
        if (screenPos.x > 250.0f || screenPos.x < 70.0f || screenPos.y > 170.0f || screenPos.y < 70.0f) {
            zoomDir = 0;
            break;
        } else if (screenPos.x > 245.0f || screenPos.x < 75.0f || screenPos.y > 165.0f || screenPos.y < 75.0f) {
            zoomDir = 2;
            break;
        } else {
            zoomDir = 1;
        }
    }
    if (zoomDir == 1) {
        CZoom -= 20.0f;
        if (CZoom < 1000.0f) {
            CZoom = 1000.0f;
        }
    } else if (zoomDir == 0) {
        CZoom += 20.0f;
        if (CZoom > 1820.0f) {
            CZoom = 1820.0f;
        }
    }
    sum.x /= 4.0f;
    sum.y /= 4.0f;
    if (sum.y < 115.0f) {
        Center.z -= 5.0f;
    } else if (sum.y > 125.0f) {
        Center.z += 5.0f;
    }
    if (Center.z < -105.0f) {
        Center.z = -105.0f;
    } else if (Center.z > -24.0f) {
        Center.z = -24.0f;
    }
    if (sum.x < 155.0f) {
        Center.x -= 5.0f;
    } else if (sum.x > 165.0f) {
        Center.x += 5.0f;
    }
    if (Center.x < -20.0f) {
        Center.x = -20.0f;
    } else if (Center.x > 0.0f) {
        Center.x = 0.0f;
    }
}

// Runs the grabs of a player with each of the others, and presses the buttons of a computer player.
void grabBag_PlayerGrabCheck(omObjData *self) {
    PlayerWork *player;
    BagPlayer *other;
    PlayerWork *thief;
    BagPlayer *victim;
    omObjData *obj;
    f32 dist;
    f32 diff;
    f32 angle;
    s32 i;
    s32 isStart;

    player = self->data;
    for (i = 0; i < 4; i++) {
        obj = MgPlayerObjs[i];
        other = obj->data;
        if (player == (PlayerWork *) other) {
            continue;
        }
        if (player->control == -1) {
            ContBtnTrg[player->padNo] &= 0x7FFF;
            ContBtnTrg[player->padNo] &= 0xFFDF;
            dist = grabBag_GrabDistGet(self, obj);
            diff = player->angle - other->base.angle;
            if (dist < other->base.radius + other->base.punchReach + 25.0f && self->trans.y <= 3.0f && obj->trans.y <= 3.0f && ((diff < 0.0f) ? (-diff < 150.0f) : (diff < 150.0f))) {
                ContBtnTrg[player->padNo] |= 0x4000;
            } else {
                ContBtnTrg[player->padNo] &= 0xBFFF;
            }
        }
        grabBag_PlayerGrab(self, obj);
        if (player->grabbing == 1) {
            ContBtnTrg[player->padNo] &= 0x7FFF;
        }
        if (other->grabbing == 1) {
            ContBtnTrg[other->base.padNo] &= 0x7FFF;
        }
        if (player->role == 1 && other->role == 2) {
            thief = player;
            victim = other;
            if (other->grabTime < 60 || player->grabTime < 60) {
                grabBag_PlayerComMain(self);
                grabBag_PlayerComMain(obj);
            }
        } else if (player->role == 2 && other->role == 1) {
            if (player->grabbing == 1 && other->grabbing == 1 && (player->grabTime < 60 || other->grabTime < 60)) {
                grabBag_PlayerComMain(self);
                grabBag_PlayerComMain(obj);
            }
            continue;
        } else {
            if (player->control == -1 && player->role == 0 && other->role == 0) {
                if (player->idleTime > 60) {
                    angle = grabBag_ComFleeDirGet(self);
                } else {
                    angle = grabBag_ComRichestDirGet(self);
                }
                if (grabBag_GrabDistGet(self, obj) > 256.0f) {
                    ContStkX[player->padNo] = sindf(angle) * 60.0f;
                    ContStkY[player->padNo] = -cosdf(angle) * 60.0f;
                } else {
                    ContStkX[player->padNo] = sindf(angle) * 32.0f;
                    ContStkY[player->padNo] = -cosdf(angle) * 32.0f;
                }
            }
            continue;
        }
        if (player->grabTime == other->grabTime && player->grabbing == 1 && other->grabbing == 1 && player->partner == other->base.playerNo) {
            if (victim->grabTime < 60 || thief->grabTime < 60) {
                grabBag_PlayerComMain(self);
                grabBag_PlayerComMain(obj);
            }
            if ((thief->grabTime < 30 || victim->grabTime < 30) && thief->grabTime % 10 == 0) {
                if (thief == player) {
                    omVibrate(player->playerNo, 2, 3, 10);
                } else if (thief == (PlayerWork *) other) {
                    omVibrate(other->base.playerNo, 2, 3, 10);
                }
            }
            isStart = player->grabTime == 1;
            if (isStart) {
                if (thief == player) {
                    player->speed = 0.0f;
                    Hu3DModelPosSet(self->model[0], self->trans.x, 3.0f, self->trans.z);
                    Hu3DModelPosSet(self->model[1], self->trans.x, self->trans.y, self->trans.z);
                    MgPlayerMotionSet(self, 0x17);
                    MgPlayerMotionUpdate(self);
                }
                if (victim == other) {
                    other->base.speed = 0.0f;
                    Hu3DModelPosSet(self->model[0], self->trans.x, 3.0f, self->trans.z);
                    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
                    MgPlayerMotionSet(obj, 0x1D);
                    MgPlayerMotionUpdate(obj);
                }
                MgPlayerEffectPlay(self, 7, (self->trans.x + obj->trans.x) / 2.0f, self->trans.y, (self->trans.z + obj->trans.z) / 2.0f, 0.0f, 0.0f);
                HuAudFXVolSet(PlaySound(0x297), 0x7F);
            }
            if (player->grabTime != 0 && other->grabTime != 0) {
                if (player->grabTime < 30) {
                    grabBag_GrabPosSet(self, obj);
                }
                if (victim->grabTime == 30) {
                    grabBag_GrabEnd(self, obj);
                } else {
                    grabBag_ButtonPressCount((BagPlayer *) thief, 0x4000);
                    grabBag_ButtonPressCount(victim, 0x4000);
                }
            }
            if (victim->grabTime >= 75 || thief->grabTime >= 75) {
                victim->grabTime = 0;
                thief->grabTime = 0;
                victim->grabbing = 0;
                thief->grabbing = 0;
                victim->unk160 = 0;
                thief->unk_EB = 0;
                victim->isStealing = 0;
                thief->isStealing = 0;
                other->partner = -1;
                player->partner = -1;
                player->stateFlags &= 0xFDFF;
                other->base.stateFlags &= 0xFDFF;
            } else {
                player->grabTime++;
                other->grabTime++;
            }
        }
    }
    MgPlayerMain(self);
    if (self->trans.y < 3.0f) {
        self->trans.y = 3.0f;
    }
}

// Counts how often B was pressed.
void grabBag_ButtonPressCount(BagPlayer *player, s32 buttons) {
    grabBag_PressedButtons[player->base.padNo] = ContBtn[player->base.padNo] & ~grabBag_LastButtons[player->base.padNo];
    grabBag_LastButtons[player->base.padNo] = ContBtn[player->base.padNo];
    if (grabBag_PressedButtons[player->base.padNo] & buttons) {
        player->presses++;
    }
}

// Distance from the hands of a player to another player.
f32 grabBag_GrabDistGet(omObjData *obj, omObjData *otherObj) {
    PlayerWork *player = obj->data;
    f32 reach;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;

    reach = player->radius + player->punchReach;
    x = (sindf(player->angle) * reach) + obj->trans.x;
    y = obj->trans.y;
    z = (cosdf(player->angle) * reach) + obj->trans.z;
    dx = otherObj->trans.x - x;
    dy = otherObj->trans.y - y;
    dz = otherObj->trans.z - z;
    return kmc_sqrtf((dx * dx) + (dy * dy) + (dz * dz));
}

// Computer: direction to the back of the player with the highest score. The last test looks at the last player and not at the chosen one.
f32 grabBag_ComRichestDirGet(omObjData *obj) {
    PlayerWork *work;
    f32 x;
    f32 z;
    f32 angle;
    f32 diff;
    s32 i;
    u8 max;
    omObjData *otherObj;
    PlayerWork *other;

    x = z = 0.0f;
    work = obj->data;
    max = 0;
    for (i = 0; i < 4; i++) {
        otherObj = MgPlayerObjs[i];
        other = otherObj->data;
        if ((obj != otherObj) && (other->role == 0) && (max < ((s16 *) other)[0x7C])) {
            max = ((s16 *) other)[0x7C];
            x = otherObj->trans.x - (sindf(other->angle) * 60.0f);
            z = otherObj->trans.z - (cosdf(other->angle) * 60.0f);
        }
    }
    angle = grabBag_AngleStep(work->angle, x - obj->trans.x, z - obj->trans.z, 15.0f);
    diff = angle - other->angle;
    if (diff > 150.0f) {
        if (diff < 210.0f) {
            angle += 45.0f;
        }
    }
    return angle;
}

typedef struct PlayerDir {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ f32 angle;
    /* 0x40 */ char unk_40[0xA9];
    /* 0xE9 */ s8 role;
} PlayerDir;

// An object, of which only the place is used.
typedef struct ObjPos {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ f32 x;
    /* 0x1C */ char unk_1C[0x4];
    /* 0x20 */ f32 z;
} ObjPos;

// Computer: direction away from the nearest player. Never used in the game, because idleTime stays 0.
f32 grabBag_ComFleeDirGet(omObjData *obj) {
    PlayerWork *work;
    f32 dz;
    f32 minDist;
    f32 targetX;
    f32 targetZ;
    s32 i;
    f32 dx;
    f32 dist;
    ObjPos *otherObj;
    PlayerDir *other;

    targetZ = 0.0f;
    targetX = 0.0f;
    work = obj->data;
    minDist = 128000.0f;
    for (i = 0; i < 4; i++) {
        otherObj = MgPlayerObjs[i];
        other = ((void **) otherObj)[0x14];
        if ((obj != otherObj) && (other->role == 0)) {
            dx = obj->trans.x - otherObj->x;
            dz = obj->trans.z - otherObj->z;
            dist = (dx * dx) + (dz * dz);
            if (dist < minDist) {
                minDist = dist;
                targetX = otherObj->x - (sindf(other->angle) * 60.0f);
                targetZ = otherObj->z - (cosdf(other->angle) * 60.0f);
            }
        }
    }
    dist = grabBag_AngleStep(work->angle, targetX - obj->trans.x, targetZ - obj->trans.z, 15.0f);
    dz = other->angle;
    dx = dist - dz;
    if (dx > 150.0f) {
        if (dx < 210.0f) {
            dist += 45.0f;
        }
    }
    return -dist;
}

// Starts a grab when B is pressed behind another player.
void grabBag_PlayerGrab(omObjData *obj, omObjData *otherObj) {
    BagPlayer *player = obj->data;
    BagPlayer *other = otherObj->data;
    f32 dot;
    f32 dist;

    if (player->grabbing == 1 || other->grabbing == 1) {
        player->base.stateFlags |= MG_PLAYER_STEADY;
        other->base.stateFlags |= MG_PLAYER_STEADY;
        return;
    }
    dot = MgDirDot(sindf(player->base.angle), cosdf(player->base.angle), sindf(other->base.angle), cosdf(other->base.angle));
    dist = grabBag_GrabDistGet(obj, otherObj);
    if (dist < player->base.radius + player->base.punchReach + 25.0f && dot > -0.75f && !(player->base.actionFlags & MG_STATE_JUMP) && !(other->base.actionFlags & MG_STATE_JUMP) && player->partner == -1 && other->partner == -1) {
        if (player->grabTime == 0 && other->grabTime == 0 && (ContBtnTrg[player->base.padNo] & B_BUTTON) && !(ContBtnTrg[player->base.padNo] & A_BUTTON)) {
            player->grabbing = other->grabbing = 1;
            player->partner = other->base.playerNo;
            other->partner = player->base.playerNo;
            player->grabTime++;
            other->grabTime++;
            player->role = BAG_ROLE_THIEF;
            other->role = BAG_ROLE_VICTIM;
            player->idleTime = other->idleTime = 0;
        }
    } else {
        player->role = other->role = BAG_ROLE_NONE;
        player->partner = other->partner = -1;
        player->grabTime = other->grabTime = 0;
    }
}

// Pulls the victim along with the thief.
void grabBag_GrabPosSet(omObjData *obj, omObjData *otherObj) {
    BagPlayer *player = obj->data;
    BagPlayer *other = otherObj->data;
    f32 dx;
    f32 dz;
    f32 z;

    sindf(other->base.angle);
    cosdf(other->base.angle);
    z = obj->trans.z;
    dx = otherObj->trans.x - obj->trans.x;
    dz = otherObj->trans.z - z;
    if (dx * dx + dz * dz > MgSpeedRun * MgSpeedRun) {
        other->base.angle = atan2df(dx, dz);
        other->base.speed = -MgSpeedRun;
    }
    player->base.velY = other->base.velY = VEL_Y_GROUNDED;
    Hu3DModelPosSet(otherObj->model[0], otherObj->trans.x, 3.0f, otherObj->trans.z);
}

// Ends a grab: the mushroom is stolen, or both are pushed apart.
void grabBag_GrabEnd(omObjData *obj, omObjData *otherObj) {
    BagPlayer *player = obj->data;
    BagPlayer *other = otherObj->data;

    MgPlayerEffectPlay(obj, MG_EFFECT_LAND, (obj->trans.x + otherObj->trans.x) / 2.0f, (obj->trans.y + otherObj->trans.y) / 2.0f, (obj->trans.z + otherObj->trans.z) / 2.0f, 0.0f, 0.0f);
    if (grabBag_StealCheck(obj, otherObj) == 1) {
        player->isStealing = other->isStealing = 1;
        other->base.speed = MgSpeedWalk;
        MgPlayerMotionSet(otherObj, 12);
        player->base.speed = -MgSpeedWalk;
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
        MgPlayerMotionSet(obj, MG_MOTION_HURT_FRONT);
        grabBag_StolenItem = grabBag_ItemSteal(obj, otherObj);
        grabBag_ReleasedItem = MgObjs[grabBag_StolenItem]->data;
        grabBag_ReleasedItem->from = player->partner;
        grabBag_ReleasedItem->to = player->base.playerNo;
        if (grabBag_StolenItem % 3 == 0) {
            grabBag_ReleasedItem->type = 0;
        } else if (grabBag_StolenItem / 3 * 3 == grabBag_StolenItem - 1) {
            grabBag_ReleasedItem->type = 1;
            CharFXPlayPlayer(0x45F, other->base.playerNo);
        }
        MgObjs[grabBag_StolenItem]->trans.x = otherObj->trans.x;
        MgObjs[grabBag_StolenItem]->trans.y = otherObj->trans.y;
        MgObjs[grabBag_StolenItem]->trans.z = otherObj->trans.z;
        Hu3DModelAttrChange(MgObjs[grabBag_StolenItem]->model[0], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelAttrChange(MgObjs[grabBag_StolenItem]->model[1], HU3D_ATTR_DISPOFF, 0);
        grabBag_ItemMain(MgObjs[grabBag_StolenItem]);
    } else {
        player->base.speed = -MgSpeedWalk;
        MgPlayerMotionSet(obj, MG_MOTION_HIT_FRONT);
        other->base.speed = MgSpeedWalk;
        MgPlayerMotionSet(otherObj, MG_MOTION_HIT_BACK);
    }
    player->presses = other->presses = 0;
    player->unk160 = other->unk160 = 1;
}

// Checks if a mushroom is stolen: the thief needs at least as many presses as the victim. A computer player succeeds by chance.
s32 grabBag_StealCheck(omObjData *obj, omObjData *otherObj) {
    PlayerWork *work = obj->data;
    PlayerWork *other = otherObj->data;

    if (((s16 *) other)[0x7C] <= 0) {
        return -1;
    }
    if (work->control == -1) {
        if (GwPlayer[work->playerNo].cpu_difficulty == 0) {
            if ((rand8() >> 6) == 0) {
                return 1;
            }
            return -1;
        }
        if (GwPlayer[work->playerNo].cpu_difficulty == 1) {
            if ((rand8() >> 7) == 0) {
                return 1;
            }
            return -1;
        }
        if (GwPlayer[work->playerNo].cpu_difficulty == 2) {
            if ((s32) (rand8() * 5U >> 7) < 8) {
                return 1;
            }
            return -1;
        }
        if (GwPlayer[work->playerNo].cpu_difficulty == 3) {
            if ((rand8() * 0xFF >> 8) < 0xFE) {
                return 1;
            }
            return -1;
        }
    }
    if (work->presses >= other->presses) {
        return 1;
    }
}

// Moves one mushroom to the thief, or often the golden one if the victim has 5 or more. Returns the object that shows it.
s32 grabBag_ItemSteal(omObjData *obj, omObjData *otherObj) {
    PlayerWork *work;
    PlayerWork *other;
    omObjData *itemObj;
    void *item;
    u8 no;
    s32 count;
    s32 *model;

    work = obj->data;
    other = otherObj->data;
    no = 0;
    if (((s16 *) other)[0x7C] >= 5) {
        if (((rand8()) % 10) >= 4) {
            no = 1;
            count = 5;
        } else {
            count = 1;
        }
    } else {
        count = 1;
    }
    work->mushrooms = count + work->mushrooms;
    other->mushrooms -= count;
    ((u16 *) work)[0x7C] = count + ((u16 *) work)[0x7C];
    ((u16 *) other)[0x7C] = ((u16 *) other)[0x7C] - count;
    itemObj = MgObjs[no];
    model = (s32 *) &HmfModelData[itemObj->model[0]];
    item = itemObj->data;
    if (!(model[8] & 4) || (((s32 *) item)[0x17] != 0)) {
        no += 3;
    }
    return no;
}

// Sets how full the bag of a player looks.
void grabBag_BagScaleSet(omObjData *obj) {
    PlayerWork *work;
    s16 *models;
    s8 isStealing;
    u16 score;

    work = obj->data;
    isStealing = work->isStealing;
    if ((isStealing == 1) && (mgPlayStat == isStealing) && (work->grabTime != 0) && ((score = ((u16 *) work)[0x7C], (score < 2) != 0) || ((((s16) score == 4) | ((s16) score == 8)) != 0) || ((((s16) score == 0xC) | ((s16) score == 0x10)) != 0) || ((s16) score == 0x14))) {
        if (((omPauseChk()) + omAllPauseF) == 0) {
            grabBag_BagScale = sindf(work->grabTime * 0xA);
        }
        if (grabBag_BagScale < 0.0f) {
            grabBag_BagScale = -grabBag_BagScale;
        }
    } else {
        if (((s16) ((u16 *) work)[0x7C]) <= 0) {
            grabBag_BagScale = 1.0f;
        } else if (((s16) ((u16 *) work)[0x7C]) >= 0x14) {
            grabBag_BagScale = 0.0f;
        } else {
            if ((s16) ((u16 *) work)[0x7C] >= 0x10) {
                grabBag_BagScale = 0.2f;
            } else if ((s16) ((u16 *) work)[0x7C] >= 0xC) {
                grabBag_BagScale = 0.4f;
            } else if ((s16) ((u16 *) work)[0x7C] >= 8) {
                grabBag_BagScale = 0.6f;
            } else if ((s16) ((u16 *) work)[0x7C] >= 4) {
                grabBag_BagScale = 0.7f;
            } else if ((s16) ((u16 *) work)[0x7C] >= 2) {
                grabBag_BagScale = 0.8f;
            } else if ((s16) ((u16 *) work)[0x7C] == 1) {
                grabBag_BagScale = 0.9f;
            }
        }
    }
    models = obj->model;
    Hu3DModelVtxBlend(models[9], models[0xA], grabBag_BagScale);
}

// Steers a computer player.
void grabBag_PlayerComMain(omObjData *obj) {
    BagPlayer *player = obj->data;
    f32 angle;

    if (player->grabTime < 30) {
        ContStkX[player->base.padNo] = ContStkY[player->base.padNo] = 0;
    } else if (player->control == -1) {
        if (player->idleTime > 60) {
            angle = grabBag_ComFleeDirGet(obj);
        } else {
            angle = grabBag_ComRichestDirGet(obj);
        }
        ContStkX[player->base.padNo] = sindf(angle) * 32.0f;
        ContStkY[player->base.padNo] = -cosdf(angle) * 32.0f;
    }
    ContBtnTrg[player->base.padNo] &= ~A_BUTTON;
    ContBtnTrg[player->base.padNo] &= ~B_BUTTON;
}

// Turns from an angle to the direction of a place, the short way around.
f32 grabBag_AngleStep(f32 from, f32 x, f32 z, f32 step) {
    f32 to = atan2df(x, z);
    f32 diff = to - from;

    if (diff > -step && diff < step) {
        return to;
    } else if (diff <= -180.0f) {
        to = from + step;
    } else if (diff <= 180.0f && diff >= 0.0f) {
        to = from + step;
    } else if (diff > 180.0f) {
        to = from - step;
    } else if (diff > -180.0f && diff < 0.0f) {
        to = from - step;
    }
    return to;
}

// Creates the score display.
void grabBag_ScoreInit(omObjData *obj) {
    s16 facePos[BAG_PLAYER_MAX][2] = { { 56, 24 }, { 264, 24 }, { 56, 202 }, { 264, 202 } };
    s16 countPos[BAG_PLAYER_MAX][2] = { { 39, 38 }, { 247, 38 }, { 39, 216 }, { 247, 216 } };
    s16 anim;
    s16 i;

    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        anim = InitSprite(GwPlayer[i].character + 0x6E);
        grabBag_FaceSprites[i] = InitEspriteSlot(anim, 0, 1);
        SetBasicSpritePos(grabBag_FaceSprites[i], facePos[i][0], facePos[i][1]);
    }
    anim = InitSprite(0x74);
    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        grabBag_CrossSprites[i] = InitEspriteSlot(anim, 0, 1);
        SetBasicSpritePos(grabBag_CrossSprites[i], countPos[i][0], countPos[i][1]);
    }
    anim = InitSprite(0x87);
    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        grabBag_ScoreSprites[i][0] = InitEspriteSlot(anim, 0, 1);
        SetBasicSpritePos(grabBag_ScoreSprites[i][0], grabBag_ScorePos[i][0], grabBag_ScorePos[i][1]);
        grabBag_ScoreSprites[i][1] = InitEspriteSlot(anim, 0, 1);
        SetBasicSpritePos(grabBag_ScoreSprites[i][1], grabBag_ScorePos[i][0] + 12, grabBag_ScorePos[i][1]);
        grabBag_ScoreSprites[i][2] = InitEspriteSlot(anim, 0, 1);
        SetBasicSpritePos(grabBag_ScoreSprites[i][2], grabBag_ScorePos[i][0] + 24, grabBag_ScorePos[i][1]);
    }
    grabBag_ScoreObj = obj;
    obj->work[1] = 0;
    obj->func_ptr = grabBag_ScoreMain;
}

// Shows the numbers of the score display.
void grabBag_ScoreMain(omObjData *obj) {
    s32 i;
    s32 score;
    s32 digit;
    s32 x;

    switch (obj->work[1]) {
        case 0:
            break;
        case 1:
            for (i = 0; i < 4; i++) {
                score = grabBag_Scores[i];
                if (score >= 1000) {
                    score = 999;
                }
                ShowBasicSprite(grabBag_ScoreSprites[i][2]);
                x = 0;
                digit = score / 100;
                if (digit == 0) {
                    espDispOff(grabBag_ScoreSprites[i][2]);
                }
                espImageSet(grabBag_ScoreSprites[i][2], digit);
                SetBasicSpritePos(grabBag_ScoreSprites[i][2], grabBag_ScorePos[i][0] + x, grabBag_ScorePos[i][1]);
                if (digit != 0) {
                    x += 12;
                }
                ShowBasicSprite(grabBag_ScoreSprites[i][1]);
                digit = score % 100 / 10;
                if (digit == 0 && score / 100 == 0) {
                    espDispOff(grabBag_ScoreSprites[i][1]);
                }
                espImageSet(grabBag_ScoreSprites[i][1], digit);
                SetBasicSpritePos(grabBag_ScoreSprites[i][1], grabBag_ScorePos[i][0] + x, grabBag_ScorePos[i][1]);
                if (digit != 0 || score / 100 != 0) {
                    x += 12;
                }
                espImageSet(grabBag_ScoreSprites[i][0], score % 10);
                SetBasicSpritePos(grabBag_ScoreSprites[i][0], grabBag_ScorePos[i][0] + x, grabBag_ScorePos[i][1]);
            }
            break;
    }
}

// Shows the score display.
void grabBag_ScoreShow(void) {
    s32 i;

    grabBag_ScoreObj->work[1] = 1;
    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        ShowBasicSprite(grabBag_ScoreSprites[i][0]);
        ShowBasicSprite(grabBag_ScoreSprites[i][1]);
        ShowBasicSprite(grabBag_ScoreSprites[i][2]);
        ShowBasicSprite(grabBag_FaceSprites[i]);
        ShowBasicSprite(grabBag_CrossSprites[i]);
    }
}

// Hides the score display.
void grabBag_ScoreHide(void) {
    s32 i;

    grabBag_ScoreObj->work[1] = 0;
    for (i = 0; i < BAG_PLAYER_MAX; i++) {
        espDispOff(grabBag_ScoreSprites[i][0]);
        espDispOff(grabBag_ScoreSprites[i][1]);
        espDispOff(grabBag_ScoreSprites[i][2]);
        espDispOff(grabBag_FaceSprites[i]);
        espDispOff(grabBag_CrossSprites[i]);
    }
}

// Sets a number of the score display.
void grabBag_ScoreSet(s32 no, s32 count) {
    count = count < 0 ? 0 : count;
    if (count > 999) {
        count = 999;
    }
    grabBag_Scores[no] = count;
}
