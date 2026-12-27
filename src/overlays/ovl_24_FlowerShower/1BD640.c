// Coin Shower Flower, a minigame for one against three: one player stands on a flower that tilts and catches the coins that fall from the sky.
// The three others move in the water around it and collect the coins that slide off.
#include "common.h"
#include "FlowerShower.h"

extern u16 MgObjNum;
extern omObjData *MgFloorObjs[];
extern omObjData *MgObjs[];
extern u8 omAllPauseF;
extern f32 flowerShower_WaterScroll;
typedef struct M201TexSize {
               u16 w;
               u16 h;
} M201TexSize;
extern M201TexSize flowerShower_WaterTexSize;

s32 flowerShower_IsSoloLanded = 0;
u32 flowerShower_StartTime = 0;
s32 flowerShower_TimeLeft = 1860; // 60 for each second
s32 flowerShower_FinishTime = 0;
s32 flowerShower_ExitTime = 0;
// 1: solo player with all coins, 2: solo player with more coins, 3: the others have more coins, 4 and 5: the solo player fell
s32 flowerShower_Result = 0;
s32 flowerShower_ResultTime = 0;
s32 flowerShower_SwimmerNo = 0; // the player in the water who is created
f32 flowerShower_SwimmerAngles[] = { 30.0f, 120.0f, -60.0f };
s32 flowerShower_IntroTime = 0;
s32 flowerShower_SoloPlayer = 0;
s32 flowerShower_IsSoloFallen = 0;
s32 flowerShower_LostCoins = 0; // coins that slid off the flower
CoinSlope flowerShower_CoinSlopes[8] = { 0 }; // the slope below each coin in the last frame
f32 flowerShower_WaterScroll = 0.0f;

// Starts the minigame and adds its objects.
void flowerShower_OvlEntry(void) {
    u8 viewport;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();
    omCameraInit(1);
    viewport = omCameraViewAdd();
    ScissorSet(viewport, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(viewport, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 25.0f, 80.0f, 8000.0f);
    MgPhysicsInit();
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgStageObjSet(0);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, flowerShower_StageInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, flowerShower_WaterInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, flowerShower_FlowerInit);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 9, 50, -1, flowerShower_Player0Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 9, 50, -1, flowerShower_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 9, 50, -1, flowerShower_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 9, 50, -1, flowerShower_Player3Init);
    MgObjs[MgObjNum++] = omAddObj(3, 5, 0, -1, flowerShower_Coin0Init);
    MgObjs[MgObjNum++] = omAddObj(3, 5, 0, -1, flowerShower_Coin1Init);
    MgObjs[MgObjNum++] = omAddObj(3, 5, 0, -1, flowerShower_Coin2Init);
    MgObjs[MgObjNum++] = omAddObj(3, 5, 0, -1, flowerShower_Coin3Init);
    MgObjs[MgObjNum++] = omAddObj(3, 5, 0, -1, flowerShower_Coin4Init);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    GMesPreload("\x82\x72\x82\x73\x82\x60\x82\x71\x82\x73\x82\x6C\x82\x68\x82\x65\x82\x68\x82\x6D\x82\x67\x81\x49", 1); // "ＳＴＡＲＴＭＩＦＩＮＨ！"
    PlaySound(447);
}

// Leaves the overlay after the fade out.
void flowerShower_ExitWait(void) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}

// The part of PlayerWork that GameMain uses.
typedef struct PlayerWork3 {
    /* 0x00 */ char unk_00[0x38];
    /* 0x38 */ f32 speedY;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
} PlayerWork3;

// Runs the parts of the game: start, coins, result, end.
void flowerShower_GameMain(omObjData *obj) {
    omObjData *coin;
    u8 *coinWork;
    omObjData *solo;
    PlayerWork3 *work;
    s16 modelNo;
    u8 sprite;
    s32 i;

    MgPlayStatUpdate();
    switch (mgPlayStat) {
    case 0:
        if (WipeStatGet() != 0) {
            return;
        }
        if (flowerShower_StartTime > 0x78) {
            flowerShower_TimerCreate();
            MgPlayStatGameSet();
        }
        flowerShower_MesMain(obj, mgPlayStat, flowerShower_StartTime);
        flowerShower_StartTime += 2;
        break;
    case 1:
        if (flowerShower_TimeLeft == 0) {
            MgPlayStatFinishSet();
        }
        flowerShower_MesMain(obj, mgPlayStat, flowerShower_TimeLeft);
        flowerShower_TimeLeft -= 2;
        break;
    case 2:
        if (flowerShower_FinishTime == 0) {
            HuAudSeqFadeOut(0x28);
            for (i = 0; i < MgObjNum; i++) {
                coin = MgObjs[i];
                coinWork = coin->data;
                if (coinWork[0x54] != 0) {
                    sprite = coinWork[0x24];
                    modelNo = (u8) coin->model[3];
                    Hu3DModelAttrChange(modelNo, 4, 0);
                    HmfSprFrameSet(sprite, 0);
                    HmfSprAttrChange(sprite, 4, 4);
                    Hu3DModelPosSet(modelNo, coin->trans.x, coin->trans.y, coin->trans.z);
                    Hu3DModelScaleSet(modelNo, 5.0f, 5.0f, 5.0f);
                    coinWork[0x54] = 0;
                    MgPlayerModelDispSet(coin, 0, 0);
                    MgPlayerModelDispSet(coin, 1, 0);
                }
            }
        }
        solo = MgPlayerObjs[flowerShower_SoloPlayer];
        work = solo->data;
        if ((work->speedY == 1000.0f) && (flowerShower_IsSoloLanded == 0)) {
            work->speed = MgSpeedStop;
            flowerShower_IsSoloLanded = 1;
        }
        flowerShower_MesMain(obj, mgPlayStat, flowerShower_FinishTime);
        if (flowerShower_Result == 0) {
            if ((GMesStatAllGet() == 0) || (GMesStatAllGet() & 2)) {
                if (_CheckFlag(FLAG_ISLAND) != 0) {
                    work->angle *= 0.9f;
                    if (flowerShower_ResultTime >= 60) {
                        MgPlayStatExitSet();
                    }
                    flowerShower_ResultTime += 2;
                } else if (flowerShower_IsSoloFallen == 0) {
                    work->angle = 0.0f;
                    if (flowerShower_LostCoins == 0) {
                        PlayMusic(0x37);
                        flowerShower_Result = 1;
                        MgPlayerMotionSet(solo, 13);
                    } else if (flowerShower_LostCoins < GwPlayer[flowerShower_SoloPlayer].coins_mg) {
                        PlayMusic(0x33);
                        flowerShower_Result = 2;
                        MgPlayerMotionSet(solo, 13);
                    } else {
                        PlayMusic(0x35);
                        flowerShower_Result = 3;
                    }
                } else if (flowerShower_LostCoins < GwPlayer[flowerShower_SoloPlayer].coins_mg) {
                    PlayMusic(0x35);
                    flowerShower_Result = 4;
                } else {
                    PlayMusic(0x34);
                    flowerShower_Result = 5;
                }
            }
        } else {
            switch (flowerShower_Result) {
            case 1:
                if (flowerShower_ResultTime == 96) {
                    CharFXPlayPlayer(0x451, flowerShower_SoloPlayer);
                } else if (flowerShower_ResultTime == 140) {
                    MgPlayStatExitSet();
                }
                break;
            case 2:
                if (flowerShower_ResultTime == 72) {
                    CharFXPlayPlayer(0x451, flowerShower_SoloPlayer);
                } else if (flowerShower_ResultTime == 114) {
                    MgPlayStatExitSet();
                }
                break;
            case 3:
            default:
                if (flowerShower_ResultTime == 180) {
                    MgPlayStatExitSet();
                }
                break;
            }
            flowerShower_ResultTime += 2;
        }
        flowerShower_FinishTime += 2;
        break;
    case 3:
        if (GMesWait() != 1) {
            InitFadeOut(0, 0x14);
            obj->func_ptr = flowerShower_ExitWait;
        }
        flowerShower_MesMain(obj, mgPlayStat, flowerShower_FinishTime);
        flowerShower_ExitTime += 2;
        break;
    }
    if (omSysExitReq == 1) {
        omOvlReturnEx(1);
        HuAudSeqFadeOut(0x28);
    }
}

// Loads the stage and sets the camera.
void flowerShower_StageInit(omObjData *obj) {
    StageWork *work;

    obj->model[0] = ModelRead(0x380001, 0x99);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], 0.0f, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = NULL;
    work->unk_04 = 1;
    Center.x = 8.0f;
    Center.y = 310.0f;
    Center.z = 23.0f;
    CRot.x = 322.9f;
    CRot.z = CRot.y = 0.0f;
    CZoom = 1000.0f;
    MgFloorSlowdownSet(obj, 2.0f);
    MgFloorTiltScaleSet(obj, 20.0f);
    work->floorNo = 0;
    SetFadeInTypeAndTime(0, 0x10);
}

// Loads the water.
void flowerShower_WaterInit(omObjData *obj) {
    WaterWork *work;

    obj->model[0] = ModelRead(0x380002, 0x499);
    obj->model[1] = ModelRead(0x380003, 0x499);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], 0.0f, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = flowerShower_WaterMain;
    work->unk_04 = 2;
    MgFloorSlowdownSet(obj, 0.5f);
    MgObjFlagSet(obj, 2, 0.0f);
    work->floorNo = 1;
    omSetStatBit(obj, 0xA0);
    HuTexSizeGet((s8 *) "47mt003_DEF", &flowerShower_WaterTexSize);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    Hu3DModelPosSet(obj->model[1], 0.0f, -5.0f, 0.0f);
}

// Loads the flower.
void flowerShower_FlowerInit(omObjData *obj) {
    FlowerWork *work;

    obj->model[0] = ModelRead(0x380000, 0x99);
    obj->trans.x = 0.0f;
    obj->trans.y = 80.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = flowerShower_FlowerMain;
    work->unk_04 = 1;
    MgObjFlagSet(obj, 4, 0.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    work->floorNo = 2;
}

// Loads the player on the flower.
void flowerShower_SoloInit(omObjData *obj, s32 dir, s32 file, u16 playerNo) {
    PlayerWork *work;
    s32 motionNo;
    s32 a;
    s32 b;

    a = 0x699;
    b = 0x289;
    MgPlayerCreate(obj, dir, file, playerNo, a, b);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    motionNo = 0x38;
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF((f32 (*)[4]) HmfModelData[obj->model[1]].mtx[0], 0.0f, 15.0f, 0.0f);
    MgObjSpriteModelAdd(obj, 2, 0x25, 0x289, 0);
    obj->model[3] = LoadFormFile(0x19, 0x289);
    obj->model[4] = LoadFormFile(0x1A, 0x289);
    if ((rand8()) >= 0x80) {
        motionNo = 0xF;
    }
    MgPlayerMotionRegister(obj, 0, dir, 1, 0);
    MgPlayerMotionRegister(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegister(obj, 2, dir | 3, 1, 0);
    MgPlayerMotionRegister(obj, 6, dir | 5, 1, 0x13);
    MgPlayerMotionRegister(obj, 0x10, dir | 0x17, 1, 0);
    MgPlayerMotionRegister(obj, 0x11, dir | 0x18, 0, 0);
    MgPlayerMotionRegister(obj, 0x15, dir | 0x62, 0, 0);
    MgPlayerMotionRegister(obj, 3, dir | 0x60, 1, 0);
    MgPlayerMotionRegister(obj, 4, dir | 0x61, 1, 0);
    MgPlayerMotionRegister(obj, 0x20, dir | 0x67, 0, 0);
    MgPlayerMotionRegister(obj, 0xD, dir | motionNo, 1, 0x78);
    obj->func_ptr = flowerShower_IntroMain;
    MgObjTransSet((s32) obj, 80.0f, 640.0f, 5.0f);
    MgPlayerHitFlagSet((s32) obj, 0, 2);
    MgPlayerHitFlagSet((s32) obj, 1, 2);
    MgPlayerHitFlagSet((s32) obj, 2, 2);
    work = obj->data;
    work->flags |= 0x8000;
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    flowerShower_SoloPlayer = playerNo;
    HmfSprAlphaSet(work->sprite, 0xFF);
    HmfSprColorSet(work->sprite, 0xFF, 0xFF, 0xFF);
}

// Loads a player in the water. The size of the shadow depends on the character.
void flowerShower_SwimmerInit(omObjData *obj, s32 dir, s32 file, u16 playerNo, f32 x, f32 y, f32 z) {
    PlayerWork *work;
    PlayerWork *work2;
    f32 scale;
    s16 modelId;
    u16 i;
    u16 shiftTime;

    scale = 1.0f;
    obj->data = HuMemAllocTag(0xE8, 0x7918);
    memset(obj->data, 0, 0xE8);
    work = obj->data;
    work->motions = HuMemAllocTag(obj->mtncnt * 0xE8, 0x7918);
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = -1;
        work->motions[i].unk_00 = 0;
        work->motions[i].unk_02 = 0;
    }
    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    obj->model[0] = LoadFormFile(dir | file, 0x699);
    obj->model[1] = ModelRead2(7, 0x699);
    MgModelVtxBufCopy(obj->model[1]);
    MgPlayerMotionRegisterData(obj, 0, dir | 0x99, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 0x2D, 2, 0);
    work2 = obj->data;
    work2->port = GwPlayer[playerNo].port;
    obj->func_ptr = NULL;
    MgObjTransSet((s32) obj, x, y, z);
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet((s32) obj, 150.0f);
    MgPlayerFallSpeedSet((s32) obj, 1000.0f);
    MgPlayerPunchReachSet((s32) obj, 50.0f);
    MgPlayerHitFlagSet((s32) obj, 0, 6);
    MgPlayerHitFlagSet((s32) obj, 1, 1);
    MgPlayerHitFlagSet((s32) obj, 2, 2);
    work2->playerNo = playerNo;
    switch ((u32) dir >> 0x10) {
    case 1:
        work2->unk_A0 = 1.0f;
        scale = 0.56f;
        break;
    case 2:
        work2->unk_A0 = 1.0f;
        scale = 0.54f;
        break;
    case 6:
        work2->unk_A0 = 1.0f;
        scale = 0.6f;
        break;
    case 4:
        work2->unk_A0 = 0.8f;
        scale = 0.7f;
        break;
    case 3:
        work2->unk_A0 = 0.9f;
        scale = 0.45f;
        break;
    case 5:
        work2->unk_A0 = 0.7f;
        scale = 0.8f;
        break;
    }
    Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
    modelId = obj->motion[0] & 0x3FFF;
    shiftTime = Hu3DMotionMaxTimeGet(modelId) / 5.0f;
    Hu3DMotionShiftSet(obj->model[0], modelId, 0, shiftTime, 2);
    work2->flags |= 0x8000;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, obj->rot.y, 0.0f);
}

// Loads a coin. interval is the time until it falls again.
CoinWork *flowerShower_CoinInit(omObjData *obj, s32 file, f32 scale, f32 angle, s32 timer, s32 interval, s32 kind, s32 turnSpeed) {
    CoinWork *work;

    obj->data = HuMemAllocTag(0x6C, 0x7918);
    memset(obj->data, 0, 0x6C);
    obj->func_ptr = NULL;
    work = obj->data;
    work->coinNo = HuMemAllocTag(4, 0x7918);
    MgObjSpriteModelSet((s32) obj, file, 0x689, 8);
    obj->model[1] = ModelRead2(0x20, 0x299);
    MgObjSpriteModelAdd(obj, 2, 0x25, 0x289, 8);
    MgObjSpriteModelAdd(obj, 3, 0x2A, 0x689, 8);
    HmfSprAlphaSet(work->sprite2, 0xF0);
    HmfSprColorSet(work->sprite2, 0xFF, 0xFF, 0x86);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    work->unk_44 = 0.1f;
    work->unk_48 = 20.0f;
    work->unk_34 = 50.0f;
    work->angle = angle;
    work->timer = timer;
    work->kind = kind;
    work->interval = interval;
    work->turnSpeed = turnSpeed;
    MgObjScaleSet(obj, scale, scale, scale);
    return work;
}

// Loads the first player, on the flower or in the water.
void flowerShower_Player0Init(omObjData *obj) {
    f32 angle;
    s32 dir;
    s32 file;

    file = CharFileNoTbl[GwPlayer[0].character].model[0];
    dir = CharFileNoTbl[GwPlayer[0].character].motionDir;
    if (GwPlayer[0].group == 0) {
        flowerShower_SoloInit(obj, dir, file, 0);
        return;
    }
    angle = flowerShower_SwimmerAngles[flowerShower_SwimmerNo];
    flowerShower_SwimmerInit(obj, dir, file, 0, sindf(angle) * 550.0f, 0.0f, cosdf(angle) * 550.0f);
    flowerShower_SwimmerNo++;
}

// Loads the second player.
void flowerShower_Player1Init(omObjData *obj) {
    f32 angle;
    s32 dir;
    s32 file;

    file = CharFileNoTbl[GwPlayer[1].character].model[0];
    dir = CharFileNoTbl[GwPlayer[1].character].motionDir;
    if (GwPlayer[1].group == 0) {
        flowerShower_SoloInit(obj, dir, file, 1);
        return;
    }
    angle = flowerShower_SwimmerAngles[flowerShower_SwimmerNo];
    flowerShower_SwimmerInit(obj, dir, file, 1, sindf(angle) * 550.0f, 0.0f, cosdf(angle) * 550.0f);
    flowerShower_SwimmerNo++;
}

// Loads the third player.
void flowerShower_Player2Init(omObjData *obj) {
    f32 angle;
    s32 dir;
    s32 file;

    file = CharFileNoTbl[GwPlayer[2].character].model[0];
    dir = CharFileNoTbl[GwPlayer[2].character].motionDir;
    if (GwPlayer[2].group == 0) {
        flowerShower_SoloInit(obj, dir, file, 2);
        return;
    }
    angle = flowerShower_SwimmerAngles[flowerShower_SwimmerNo];
    flowerShower_SwimmerInit(obj, dir, file, 2, sindf(angle) * 550.0f, 0.0f, cosdf(angle) * 550.0f);
    flowerShower_SwimmerNo++;
}

// Loads the fourth player.
void flowerShower_Player3Init(omObjData *obj) {
    f32 angle;
    s32 dir;
    s32 file;

    file = CharFileNoTbl[GwPlayer[3].character].model[0];
    dir = CharFileNoTbl[GwPlayer[3].character].motionDir;
    if (GwPlayer[3].group == 0) {
        flowerShower_SoloInit(obj, dir, file, 3);
        return;
    }
    angle = flowerShower_SwimmerAngles[flowerShower_SwimmerNo];
    flowerShower_SwimmerInit(obj, dir, file, 3, sindf(angle) * 550.0f, 0.0f, cosdf(angle) * 550.0f);
    flowerShower_SwimmerNo++;
}

// Loads the first coin.
void flowerShower_Coin0Init(omObjData *obj) {
    *flowerShower_CoinInit(obj, 0x21, 2.0f, 0.0f, 0, 0x3C, 3, 1)->coinNo = 0;
}

// Loads the second coin.
void flowerShower_Coin1Init(omObjData *obj) {
    *flowerShower_CoinInit(obj, 0x21, 2.0f, 120.0f, 0x14, 0x3C, 3, 2)->coinNo = 1;
}

// Loads the third coin.
void flowerShower_Coin2Init(omObjData *obj) {
    *flowerShower_CoinInit(obj, 0x21, 2.0f, 240.0f, 0x28, 0x3C, 3, 3)->coinNo = 2;
}

// Loads the fourth coin.
void flowerShower_Coin3Init(omObjData *obj) {
    *flowerShower_CoinInit(obj, 0x21, 2.0f, 90.0f, 0x1E, 0x3C, 3, 4)->coinNo = 3;
}

// Loads the fifth coin.
void flowerShower_Coin4Init(omObjData *obj) {
    *flowerShower_CoinInit(obj, 0x21, 2.0f, 270.0f, 0x3B, 0x3C, 3, 5)->coinNo = 4;
}

// Unused in the game: loads a sixth coin.
void flowerShower_Coin5Init(omObjData *obj) {
    *flowerShower_CoinInit(obj, 0x21, 2.0f, 180.0f, 0xA, 0x3C, 3, 6)->coinNo = 5;
}

// Unused in the game: loads a coin of another kind.
void flowerShower_Coin6Init(omObjData *obj) {
    *flowerShower_CoinInit(obj, 0x22, 3.0f, 90.0f, 0, 0xB4, 4, 7)->coinNo = 6;
}

// Unused in the game: loads a coin of another kind.
void flowerShower_Coin7Init(omObjData *obj) {
    *flowerShower_CoinInit(obj, 0x23, 2.0f, 180.0f, 0, 0xB4, 5, 8)->coinNo = 7;
}

// The start: the camera moves away while the solo player jumps to the flower. The pad is replaced by fixed values.
void flowerShower_IntroMain(omObjData *solo) {
    s8 *work;
    omObjData *obj;
    s32 port;
    s16 stickX;
    s16 stickY;
    u16 btn;
    u16 trg;
    s32 i;

    work = solo->data;
    port = work[0x56];
    stickX = ContStkX[port];
    stickY = ContStkY[port];
    btn = ContBtn[port];
    trg = ContBtnTrg[port];
    if (flowerShower_IntroTime < 90) {
        Center.y *= 0.97f;
        if (Center.y < 110.0f) {
            Center.y = 110.0f;
        }
        CZoom *= 1.02f;
        if (CZoom > 2256.0f) {
            CZoom = 2256.0f;
        }
    } else if (flowerShower_IntroTime == 90) {
        mgPlayStat = 1;
    } else if (flowerShower_IntroTime > 90) {
        ContBtn[port] = 0;
        ContStkY[port] = 0;
        ContStkX[port] = 0;
        ContBtnTrg[port] &= 0x1000;
        if (flowerShower_IntroTime > 170) {
            if (flowerShower_IntroTime > 270) {
                if (flowerShower_IntroTime > 310) {
                    ContStkX[port] = 0x1E;
                    ContStkY[port] = -0x12;
                } else {
                    if (flowerShower_IntroTime <= 290) {
                        ContStkX[port] = 0x2E;
                    } else {
                        ContStkX[port] = 0x24;
                    }
                }
            } else {
                ContStkX[port] = -0x30;
            }
            if (flowerShower_IntroTime == 240) {
                PlayMusic(0x1D);
            }
        }
        MgPlayerMain(solo);
        if (flowerShower_IntroTime == 320) {
            obj = *MgFloorObjs;
            obj->func_ptr = flowerShower_GameMain;
            solo->func_ptr = flowerShower_SoloMain;
            solo->rot.y = 0.0f;
            ((f32 *) work)[0xF] = 0.0f;
            MgStickSmoothReset(solo);
            for (i = 0; i < MgObjNum; i++) {
                obj = MgObjs[i];
                obj->func_ptr = flowerShower_CoinMain;
            }
            for (i = 0; i < MgPlayerNum; i++) {
                obj = MgPlayerObjs[i];
                work = obj->data;
                if (GwPlayer[work[0x58]].group != 0) {
                    obj->func_ptr = flowerShower_SwimmerMain;
                }
            }
            MgPlayStatInitSet();
        }
    }
    flowerShower_IntroTime += 2;
    if (omSysExitReq == 1) {
        omOvlReturnEx(1);
        HuAudSeqFadeOut(0x28);
    }
    ContStkX[port] = stickX;
    ContStkY[port] = stickY;
    ContBtn[port] = btn;
    ContBtnTrg[port] = trg;
}

// Shows the time, 30 seconds.
void flowerShower_TimerCreate(void) {
    GMesCreate(8, 0x1E, 0xA0, 0x18);
}

// Shows the start message, the time and the end message.
void flowerShower_MesMain(omObjData *obj, u8 stat, s32 time) {
    s32 statNo;

    statNo = stat;
    switch (statNo) {
    case 0:
        if (time == 0) {
            GMesCreate(0, statNo);
            return;
        }
        return;
    case 1:
        GMesTimerValueSet((u32) time / 60);
        return;
    case 2:
        if (time == 0) {
            if ((_CheckFlag(FLAG_ISLAND) == 0) && (flowerShower_IsSoloFallen != 0)) {
                GMesCreate(0xE);
            } else {
                GMesCreate(2);
            }
            GMesTimerEnd();
        }
        break;
    }
}

// Moves a point by the position and rotation of an object.
void flowerShower_ObjPosGet(f32 (*mtx)[4], Vec *pos, omObjData *obj) {
    f32 rx = obj->rot.x;
    f32 ry = obj->rot.y;
    f32 rz = obj->rot.z;
    f32 tx = obj->trans.x;
    f32 ty = obj->trans.y;
    f32 tz = obj->trans.z;
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;

    if (tx != 0.0f || ty != 0.0f || tz != 0.0f) {
        HuMtxTransF(mtx, tx, ty, tz);
    } else {
        HuMtxIdentF(mtx);
    }
    if (rx != 0.0f || ry != 0.0f || rz != 0.0f) {
        MtxRotate(mtx, rx, ry, rz);
    }
    pos->x = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0] + mtx[3][0];
    pos->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1] + mtx[3][1];
    pos->z = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2] + mtx[3][2];
}

// Height of the floor below a point, -10000 when there is none.
f32 flowerShower_FloorHeightGet(omObjData *obj, f32 x, f32 y, f32 z, s32 normal) {
    f32 pos[4];
    f32 height;
    f32 ret;

    ret = -10000.0f;
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    pos[3] = 10.0f;
    height = MgFloorHeightGet((s32) obj, x, y, z, normal);
    if (height > -10000.0f) {
        ret = height;
    }
    return ret;
}

// The part of CoinWork that SoloComMain uses.
typedef struct CoinWork3 {
    /* 0x00 */ char unk_00[0x38];
    /* 0x38 */ f32 speedY;
    /* 0x3C */ char unk_3C[0x18];
    /* 0x54 */ u8 isActive;
} CoinWork3;

// Controls the solo player for the computer: goes to the nearest coin, and to the middle when the flower tilts too much.
void flowerShower_SoloComMain(omObjData *obj) {
    Vec pos;
    s8 port;
    FloorObjView *floor;
    PlayerWork *work;
    omObjData *coin;
    omObjData *goal;
    omObjData *foe;
    CoinWork3 *coinWork;
    f32 rate;
    f32 best;
    f32 far;
    f32 dist;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 angle;
    s32 i;
    s32 isTilted;

    isTilted = 0;
    work = obj->data;
    best = far = 10000.0f;
    port = work->port;
    ContStkY[port] = 0;
    ContStkX[port] = 0;
    floor = D_800F2B00;
    pos.y = 0.0f;
    goal = NULL;
    foe = NULL;
    switch (GwPlayer[work->playerNo].cpu_difficulty) {
    case 0:
        rate = 0.55f;
        break;
    case 1:
        rate = 0.7f;
        break;
    case 2:
        rate = 0.8f;
        break;
    default:
        rate = 1.0f;
        break;
    }
    if (mgPlayStat != 1) {
        return;
    }
    for (i = 0; i < MgObjNum; i++) {
        coin = MgObjs[i];
        coinWork = coin->data;
        if (coinWork->isActive == 0) {
            continue;
        }
        dx = obj->trans.x - coin->trans.x;
        dy = obj->trans.y - coin->trans.y;
        dz = obj->trans.z - coin->trans.z;
        dist = kmc_sqrtf(dx * dx + dy * dy + dz * dz);
        if (work->speedY != 1000.0f) {
            ContBtn[port] = 0x8000;
            angle = work->angle;
            pos.x = sindf(angle);
            pos.z = cosdf(angle);
            pos.x *= 60.0f;
            pos.z *= 60.0f;
            ContStkX[port] = pos.x;
            ContStkY[port] = -pos.z;
            continue;
        }
        if (fabs(floor->rotX) >= 19.0 || fabs(floor->rotZ) >= 19.0) {
            if (MgDirDot(sindf(work->angle), cosdf(work->angle), obj->trans.x, obj->trans.z) < 0.0f && !(work->unk_5C & 0x6000)) {
                ContBtnTrg[port] = 0x8000;
            } else {
                pos.x = -obj->trans.x;
                pos.z = -obj->trans.z;
                HuVecNormalizeCheck((s32) &pos);
                pos.x *= 36.0f;
                pos.z *= 36.0f;
                ContStkX[port] = pos.x;
                ContStkY[port] = -pos.z;
            }
            isTilted = 1;
            break;
        }
        if (dist < best && coinWork->speedY == 1000.0f) {
            goal = coin;
            best = dist;
            far = kmc_sqrtf(goal->trans.x * goal->trans.x + goal->trans.z * goal->trans.z);
        }
    }
    // foe is never set, so this part never runs
    if (foe != NULL) {
        angle = atan2df(obj->trans.x, obj->trans.z) - 90.0f;
        angle = MgDirDot(sindf(angle), cosdf(angle), foe->trans.x, foe->trans.z);
        angle = atan2df(obj->trans.x, obj->trans.z) + angle * 15.0f;
        pos.x = sindf(angle) * 220.0f - obj->trans.x;
        pos.z = cosdf(angle) * 220.0f - obj->trans.z;
        HuVecNormalizeCheck((s32) &pos);
        pos.x *= rate * 45.0f;
        pos.z *= rate * 45.0f;
        ContStkX[port] = pos.x;
        ContStkY[port] = -pos.z;
    } else if ((isTilted == 0) & (goal != NULL)) {
        if (best < rate * 750.0f && far < rate * 260.0f) {
            pos.x = goal->trans.x - obj->trans.x;
            pos.z = goal->trans.z - obj->trans.z;
            pos.y = 0.0f;
            HuVecNormalizeCheck((s32) &pos);
            pos.x *= 60.0f;
            pos.z *= 60.0f;
            ContStkX[port] = pos.x;
            ContStkY[port] = -pos.z;
        } else {
            pos.x = -obj->trans.x;
            pos.z = -obj->trans.z;
            HuVecNormalizeCheck((s32) &pos);
            pos.x *= 30.0f;
            pos.z *= 30.0f;
            ContStkX[port] = pos.x;
            ContStkY[port] = -pos.z;
        }
    } else {
        angle = atan2df(obj->trans.x, obj->trans.z) + 15.0f;
        pos.x = sindf(angle) * 150.0f - obj->trans.x;
        pos.z = cosdf(angle) * 150.0f - obj->trans.z;
        HuVecNormalizeCheck((s32) &pos);
        pos.x *= rate * 48.0f;
        pos.z *= rate * 48.0f;
        ContStkX[port] = pos.x;
        ContStkY[port] = -pos.z;
    }
}

// Runs the solo player every frame.
void flowerShower_SoloMain(omObjData *obj) {
    PlayerWork *work;
    s16 *btnPtr;
    s32 port;
    s8 floorNo;
    s32 stickY;
    s32 stickX;
    u16 btnTrg;
    u16 btn;

    work = obj->data;
    port = work->port;
    btnTrg = *(&ContBtnTrg[port]);
    btnPtr = &ContBtn[port];
    btn = *btnPtr;
    stickX = ContStkX[port];
    stickY = ContStkY[port];
    if (GwPlayer[work->playerNo].flags & 1) {
        ContStkY[port] = 0;
        ContStkX[port] = 0;
        *btnPtr = 0;
        *(&ContBtnTrg[port]) = 0;
        flowerShower_SoloComMain(obj);
    }
    MgPlayerMain(obj);
    ContBtnTrg[port] = btnTrg;
    ContBtn[port] = btn;
    ContStkX[port] = stickX;
    ContStkY[port] = stickY;
    floorNo = work->floorNo;
    if (floorNo == 1) {
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        if (flowerShower_IsSoloFallen == 0) {
            HuAudFXPlayPlayerChecked(0x2CD, work->playerNo);
            flowerShower_IsSoloFallen = floorNo;
            omVibrate(work->playerNo, 0x14, 0, 0x14);
        }
    }
}

// The part of CoinWork that SwimmerComMain uses.
typedef struct CoinWork4 {
    /* 0x00 */ char unk_00[0x52];
    /* 0x52 */ u8 kind;
    /* 0x53 */ char unk_53[0x1];
    /* 0x54 */ u8 isActive;
} CoinWork4;

// The position of a coin object.
typedef struct CoinObjView {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ f32 posX;
    /* 0x1C */ f32 posY;
    /* 0x20 */ f32 posZ;
} CoinObjView;

// Controls a player in the water for the computer: goes to the nearest coin in the water, else round the flower.
void flowerShower_SwimmerComMain(omObjData *obj, s16 *stickX, s16 *stickY) {
    Vec vec;
    PlayerWork2 *work;
    f32 dist;
    f32 dz;
    f32 angle;
    f32 dx;
    f32 speed;
    f32 minDist;
    f32 rate;
    s32 i;
    CoinObjView *coin;
    CoinWork4 *coinWork;
    CoinObjView *goal;

    work = obj->data;
    switch (GwPlayer[work->playerNo].cpu_difficulty) {
    case 0:
        rate = 0.75f;
        break;
    case 1:
        rate = 0.8f;
        break;
    case 2:
        rate = 0.9f;
        break;
    default:
        rate = 1.0f;
        break;
    }
    minDist = rate * 500.0f;
    goal = NULL;
    for (i = 0; i < MgObjNum; i++) {
        coin = MgObjs[i];
        coinWork = ((void **) coin)[0x14];
        if (coinWork->kind == 7) {
            continue;
        }
        if (coin->posY < -40.0f) {
            continue;
        }
        if (coinWork->isActive == 0) {
            continue;
        }
        if (kmc_sqrtf((coin->posX * coin->posX) + (coin->posZ * coin->posZ)) > 420.0f) {
            dx = coin->posX - obj->trans.x;
            dz = coin->posZ - obj->trans.z;
            dist = kmc_sqrtf((dx * dx) + (dz * dz));
            if (dist < minDist) {
                goal = coin;
                minDist = dist;
            }
        }
    }
    if (goal != NULL) {
        vec.x = goal->posX - obj->trans.x;
        vec.y = 0;
        vec.z = goal->posZ - obj->trans.z;
        if (kmc_sqrtf((vec.x * vec.x) + (vec.z * vec.z)) < 500.0) {
            HuVecNormalizeCheck((s32) &vec);
            speed = rate * 60.0f;
            *stickX = speed * vec.x;
            *stickY = -(speed * vec.z);
            return;
        }
    }
    if (work->speed < (rate * 10.0f)) {
    angle = atan2df(obj->trans.x, obj->trans.z) - 15.0f;
    vec.x = (sindf(angle) * (rate * 600.0f)) - obj->trans.x;
    vec.z = (cosdf(angle) * (rate * 600.0f)) - obj->trans.z;
    vec.y = 0;
    HuVecNormalizeCheck((s32) &vec);
    *stickX = vec.x * 60.0f * (rate * 0.8f);
    *stickY = -vec.z * 60.0f * (rate * 0.8f);
    } else {
        *stickX = 0;
        *stickY = 0;
    }
}

// Runs a player in the water every frame. They stay 400 to 560 units away from the middle.
void flowerShower_SwimmerMain(omObjData *obj) {
    s16 sx;
    s16 sy;
    s32 btn;
    PlayerWork2 *work;
    f32 angle;
    f32 x;
    f32 y;
    f32 z;
    f32 dist;
    f32 ny;
    s8 port;
    s32 stick;
    s16 dx;
    s16 dy;

    work = obj->data;
    angle = work->angle;
    port = work->port;
    x = obj->trans.x;
    y = obj->trans.y;
    z = obj->trans.z;
    MgFloorPushX = MgFloorPushZ = 0.0f;
    sx = sy = 0;
    btn = 0;
    if (work->unk_AE == 0) {
        if (GwPlayer[work->playerNo].flags & 1) {
            if (mgPlayStat == 1) {
                ((void (*)()) flowerShower_SwimmerComMain)(obj, &sx, &sy, &btn);
            }
        } else if (mgPlayStat == 1) {
            sx = ContStkX[port];
            sy = ContStkY[port];
            if (sx > 60) {
                sx = 60;
            }
            if (sy > 60) {
                sy = 60;
            }
            if (sx < -60) {
                sx = -60;
            }
            if (sy < -60) {
                sy = -60;
            }
            btn = ContBtnTrg[port];
        }
    }
    stick = ((s32 (*)(omObjData *, s16, s16)) MgStickSmooth)(obj, sx, sy);
    dx = stick >> 16;
    dy = stick;
    work->speed += kmc_sqrtf((dx * dx) + (dy * dy)) / 100.0f;
    if (work->speed < 0.0f) {
        work->speed += MgFriction * 0.6f;
    } else {
        work->speed -= MgFriction * 0.6f;
    }
    if (work->speed > 10.0f) {
        work->speed = 10.0f;
    }
    if (work->speed < MgSpeedStop) {
        work->speed = MgSpeedStop;
    }
    if ((abs(dx) > 8) || (abs(dy) > 8)) {
        angle = atan2df(dx, -dy);
    }
    if (work->speed == MgSpeedStop) {
        MgPlayerMotionSet(obj, 0);
    } else if (MgPlayerMotionSet(obj, 1) == 1) {
        HuAudFXPlayPlayerChecked(0x2D0, work->playerNo);
    }
    if (MgPlayerPlayerCollide((s32) obj, x, y, z) != 2) {
        Vec vec2;

        dist = kmc_sqrtf((x * x) + (z * z));
        vec2.x = x;
        vec2.y = y;
        vec2.z = z;
        HuVecNormalizeCheck((s32) &vec2);
        if (dist < 400.0f) {
            x = vec2.x * 400.0f;
            z = vec2.z * 400.0f;
        } else if (dist > 560.0f) {
            x = vec2.x * 560.0f;
            z = vec2.z * 560.0f;
        }
    }
    work->floorNo = 1;
    x += (sindf(angle) * work->speed) + MgFloorPushX;
    z += (cosdf(angle) * work->speed) + MgFloorPushZ;
    ny = HmfModelData[obj->model[1]].posY;
    obj->trans.x = x;
    obj->trans.y = ny;
    obj->trans.z = z;
    Hu3DModelPosSet(obj->model[1], x, ny, z);
    Hu3DModelRotSet(obj->model[1], 0.0f, angle, 0.0f);
    obj->rot.y = work->angle = HuAngleWrap(angle);
    MgPlayerMotionUpdate(obj);
    MgPlayerSquashUpdate((s32) obj);
}

// Moves a coin: it falls, bounces, slides over the flower and swims in the water.
void flowerShower_CoinMove(omObjData *obj) {
    Vec vec;
    Vec vec2;
    CoinWork2 *work;
    s32 no;
    f32 x;
    f32 y;
    f32 z;
    f32 top;
    f32 speedY;
    f32 angle;
    f32 speed;
    f32 height;
    f32 dist;
    u8 sprite;
    u8 modelNo;

    work = obj->data;
    no = *work->coinNo;
    if (work->isActive != 0) {
        x = obj->trans.x;
        y = obj->trans.y;
        z = obj->trans.z;
        top = -10000.0f;
        speedY = work->speedY;
        angle = work->angle;
        speed = work->speed;
        if (speedY < 1000.0f) {
            if (y > 0.0f) {
                if (speedY > 1.0f) {
                    speedY = 1.0f;
                }
                y += speedY * speedY * ((speedY >= 0.0f) ? -35.0f : 35.0f);
                speedY += 0.04f;
                x += sindf(angle) * speed;
                z += cosdf(angle) * speed;
                height = flowerShower_FloorHeightGet(obj, x, y, z, (s32) &vec);
                if (height != -65536.0f) {
                    top = height;
                    if (y < height) {
                        y = top;
                        if (fabs(speedY) < 0.6) {
                            speedY = 1000.0f;
                        } else {
                            speedY = -speedY * 0.2f;
                        }
                        speed -= work->friction;
                    } else {
                        work->floorNo = -1;
                    }
                    if (work->floorNo == 2) {
                        PlaySound(0x108);
                    }
                } else {
                    work->floorNo = -1;
                }
            } else if (y <= 2.0f) {
                sprite = work->sprite;
                modelNo = obj->model[2];
                if (y == 0.0f) {
                    work->timer = 0;
                    Hu3DModelAttrChange(obj->model[1], 4, 4);
                    work->floorNo = MgPlayerIndexGet(2);
                    Hu3DModelAttrChange(modelNo, 4, 0);
                    HmfSprFrameSet(sprite, 0);
                    HmfSprAttrChange(sprite, 4, 4);
                    Hu3DModelPosSet(modelNo, x, -64.0f, z);
                    Hu3DModelScaleSet(modelNo, 6.0f, 6.0f, 6.0f);
                    y -= 5.0f;
                    PlaySound(0x2CF);
                    work->floorNo = 1;
                } else if (work->timer < 0x2D0) {
                    y = (sindf(work->timer) * 10.0f) - 20.0f;
                    work->timer += 8;
                    work->floorNo = 1;
                    Hu3DModelPosSet(modelNo, x, -64.0f, z);
                } else {
                    y -= 15.0f;
                }
            }
        } else {
            x += (sindf(angle) * speed) + (flowerShower_CoinSlopes[no].x * 30.0f);
            z += (cosdf(angle) * speed) + (flowerShower_CoinSlopes[no].z * 30.0f);
            height = flowerShower_FloorHeightGet(obj, x, y, z, (s32) &vec);
            if (height != -65536.0f) {
                if (y < (height + 35.0f)) {
                    y = height;
                } else {
                    speedY = vec.y * 0.3f;
                    work->floorNo = -1;
                    flowerShower_LostCoins++;
                }
            } else {
                speedY = vec.y * 0.3f;
            }
            top = y;
            speed += vec.y * 0.1f;
            flowerShower_CoinSlopes[no].x = vec.x;
            flowerShower_CoinSlopes[no].z = vec.z;
            angle = HuAngleWrap(atan2df(x, z));
            kmc_sqrtf((x * x) + (z * z));
        }
        if (y < -400.0f) {
            work->isActive = 0;
            MgPlayerModelDispSet((s32) obj, 0, 0);
            MgPlayerModelDispSet((s32) obj, 1, 0);
        }
        dist = kmc_sqrtf((x * x) + (z * z));
        vec2.x = x;
        vec2.y = y;
        vec2.z = z;
        HuVecNormalizeCheck((s32) &vec2);
        if (dist > 600.0f) {
            x = vec2.x * 620.0f;
            z = vec2.z * 620.0f;
        }
        obj->trans.x = x;
        obj->trans.y = y;
        obj->trans.z = z;
        work->speedY = speedY;
        work->angle = angle;
        work->speed = speed;
        if ((obj->model[1] != 0) & (top != -10000.0f)) {
            Hu3DModelPosSet(obj->model[1], x, top + 5.0f, z);
            Hu3DModelScaleSet(obj->model[1], 0.7f, 0.7f, 0.7f);
            Hu3DShadowConform(obj->model[1], (s32) &vec);
        }
    }
}

// Runs a coin every frame. It falls when its time has come.
void flowerShower_CoinMain(omObjData *obj) {
    CoinWork2 *work;

    work = obj->data;
    if (work->isActive == 0) {
        if (mgPlayStat == 1) {
            if (work->timer > work->interval) {
                MgObjTransSet((s32) obj, 0.0f, 1000.0f, 0.0f);
                work->angle = HuAngleWrap(work->angle);
                work->speed = work->turnSpeed;
                if (work->speed > 3.3f) {
                    work->speed = 3.3f;
                }
                work->speedY = 0.0f;
                work->isActive = 1;
                work->timer = 0;
                MgPlayerModelDispSet((s32) obj, 0, 1);
                MgPlayerModelDispSet((s32) obj, 1, 1);
                flowerShower_CoinMove(obj);
                work->interval--;
                if (work->interval < 0xA) {
                    work->interval = 0xA;
                }
            }
            work->timer++;
            work->angle -= work->turnSpeed;
        }
    } else {
        flowerShower_CoinMove(obj);
    }
}

// The part of PlayerWork that FloorTurn uses.
typedef struct PlayerWork4 {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ f32 angle;
    /* 0x40 */ char unk_40[0x13];
    /* 0x53 */ s8 floorNo;
} PlayerWork4;

// Unused in the game: turns a floor with everything on it.
void flowerShower_FloorTurn(omObjData *floor, f32 angle) {
    FloorWork *floorWork;
    omObjData *obj;
    PlayerWork4 *work;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 objAngle;
    s16 i;

    floorWork = floor->data;
    floor->rot.y += angle;
    for (i = 0; i < MgPlayerNum; i++) {
        obj = MgPlayerObjs[i];
        work = obj->data;
        if (work->floorNo == floorWork->floorNo) {
            dx = floor->trans.x - obj->trans.x;
            dz = floor->trans.z - obj->trans.z;
            dist = kmc_sqrtf((dx * dx) + (dz * dz));
            objAngle = atan2df(obj->trans.x, obj->trans.z) + angle;
            if (angle != 0.0f) {
                obj->trans.x = sindf(objAngle) * dist;
                obj->trans.z = cosdf(objAngle) * dist;
                work->angle = angle + work->angle;
            }
        }
    }
    for (i = 0; i < MgObjNum; i++) {
        obj = MgObjs[i];
        work = obj->data;
        if (((u8 *) work)[0x53] == floorWork->floorNo) {
            dx = floor->trans.x - obj->trans.x;
            dz = floor->trans.z - obj->trans.z;
            dist = kmc_sqrtf((dx * dx) + (dz * dz));
            objAngle = atan2df(obj->trans.x, obj->trans.z) + angle;
            if (angle != 0.0f) {
                obj->trans.x = sindf(objAngle) * dist;
                obj->trans.z = cosdf(objAngle) * dist;
                work->angle = angle + work->angle;
            }
        }
    }
}

void Hu3DModelObjTexScrollSet(s16, f32, f32, s32, s32, char *, s32);

// Moves the texture of the water.
void flowerShower_WaterMain(omObjData *obj) {
    if ((u16)omPauseChk() + omAllPauseF == 0) {
        flowerShower_WaterScroll += 0.2f;
    }
    Hu3DModelObjTexScrollSet(obj->model[0], flowerShower_WaterScroll, 0.0f, flowerShower_WaterTexSize.w, flowerShower_WaterTexSize.h, "No47happy-47m_002", 1);
}

// Tilts the flower.
void flowerShower_FlowerTilt(omObjData *obj, f32 rotX, f32 rotZ) {
    obj->rot.x += rotX;
    obj->rot.z += rotZ;
}

// How much the flower tilts forward or back in this frame. The solo player falls off when too far outside.
f32 flowerShower_TiltXGet(omObjData *flower) {
    f32 sp10[4][4];
    Vec vec;
    omObjData *obj;
    PlayerWork2 *work;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 angle;
    f32 rot;
    f32 ret;
    s16 i;
    u8 no;

    ret = 0.0f;
    no = ((FlowerWork *) flower->data)->floorNo;
    rot = flower->rot.x;
    for (i = 0; i < MgPlayerNum; i++) {
        obj = MgPlayerObjs[i];
        work = obj->data;
        if ((s8) work->floorNo != no) {
            continue;
        }
        vec.x = flower->trans.x;
        vec.y = 310.0f;
        vec.z = flower->trans.z;
        flowerShower_ObjPosGet(sp10, &vec, flower);
        dx = vec.x - obj->trans.x;
        dz = vec.z - obj->trans.z;
        dist = kmc_sqrtf((dx * dx) + (dz * dz));
        if (dist == 0.0f) {
            continue;
        }
        angle = atan2df(obj->trans.x, -obj->trans.z);
        if (dist > 360.0f) {
            work->speedY = -MgJumpSpeed * 0.5f;
            work->angle = atan2df(obj->trans.x, obj->trans.z);
            MgPlayerMotionSet(obj, 6);
            work->speed = MgSpeedRun;
            work->flags |= 0x10;
        }
        if ((angle > 120.0f) | (angle < -120.0f)) {
            ret += dist / 400.0f;
            break;
        }
        if ((angle < 60.0f) & (angle > -60.0f)) {
            ret += -dist / 400.0f;
            break;
        }
    }
    if ((fabs(rot) > 20.0) & (ret != 0.0f)) {
        ret = 0.0f;
    } else if ((rot != 0.0f) & (ret == 0.0f)) {
        ret = -rot / 20.0f;
    }
    return ret;
}

// The same to the left or right.
f32 flowerShower_TiltZGet(omObjData *flower) {
    f32 sp10[4][4];
    Vec vec;
    omObjData *obj;
    PlayerWork2 *work;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 angle;
    f32 rot;
    f32 ret;
    s16 i;
    u8 no;

    ret = 0.0f;
    no = ((FlowerWork *) flower->data)->floorNo;
    rot = flower->rot.z;
    for (i = 0; i < MgPlayerNum; i++) {
        obj = MgPlayerObjs[i];
        work = obj->data;
        if ((s8) work->floorNo != no) {
            continue;
        }
        vec.x = flower->trans.x;
        vec.y = 310.0f;
        vec.z = flower->trans.z;
        flowerShower_ObjPosGet(sp10, &vec, flower);
        dx = vec.x - obj->trans.x;
        dz = vec.z - obj->trans.z;
        dist = kmc_sqrtf((dx * dx) + (dz * dz));
        if (dist == 0.0f) {
            continue;
        }
        angle = atan2df(obj->trans.x, -obj->trans.z);
        if (dist > 360.0f) {
            work->speedY = -MgJumpSpeed * 0.5f;
            work->angle = atan2df(obj->trans.x, obj->trans.z);
            MgPlayerMotionSet(obj, 6);
            work->speed = MgSpeedRun;
            work->flags |= 0x10;
        }
        if ((angle < 150.0f) & (angle > 30.0f)) {
            ret += -dist / 400.0f;
            break;
        }
        if ((angle > -150.0f) & (angle < -30.0f)) {
            ret += dist / 400.0f;
            break;
        }
    }
    if ((fabs(rot) > 20.0) & (ret != 0.0f)) {
        ret = 0.0f;
    } else if ((rot != 0.0f) & (ret == 0.0f)) {
        ret = -rot / 20.0f;
    }
    return ret;
}

// Tilts the flower towards the solo player.
void flowerShower_FlowerMain(omObjData *obj) {
    if (mgPlayStat == 1) {
        MgFloorTiltScaleSet(obj, 30.0f);
        flowerShower_TiltX = flowerShower_TiltXGet(obj);
        flowerShower_TiltZ = flowerShower_TiltZGet(obj);
        flowerShower_FlowerTilt(obj, flowerShower_TiltX, flowerShower_TiltZ);
        return;
    }
    MgFloorTiltScaleSet(obj, 0.0f);
}
