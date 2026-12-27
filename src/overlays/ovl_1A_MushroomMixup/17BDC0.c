// Mushroom Mix-Up: the steps of the game, and loading the stage, the players, the ripples and the fish.
#include "common.h"
#include "MushroomMixup.h"

u32 mushroomMixup_IntroStep = 0;
s32 mushroomMixup_IntroTimer = 75;
s32 mushroomMixup_IsFinishShown = 0;
u32 mushroomMixup_ExitStep = 0;
s32 mushroomMixup_ExitTimer = 0;
s32 mushroomMixup_RippleModel = 128; // 128: not loaded yet
s32 mushroomMixup_FishModel1 = 128; // 128: not loaded yet

// The steps of the game: start, play, end and result.
void mushroomMixup_GameMain(void) {
    s16 message;
    s32 soundTime;
    s32 winTime;
    s32 drawTime;
    s32 exitTime;
    s32 music;
    s16 isWaiting;
    s16 no;

    MgPlayStatUpdate();
    switch (mgPlayStat) {
    case 0:
        if (WipeStatGet() != 0) {
            return;
        }
        if (mushroomMixup_IntroStep < 2) {
            if (mushroomMixup_IntroStep == 0) {
                mushroomMixup_IntroStep = 1;
            }
            if (mushroomMixup_IntroTimer == 0x30) {
                PlayMusic(0x27);
            }
            if (mushroomMixup_IntroTimer-- != 0) {
                break;
            }
            GMesCreate(0);
            mushroomMixup_IntroStep = 2;
        }
        if (GMesStatAllGet() == 0) {
            MgPlayStatGameSet();
            return;
        }
        break;
    case 1:
        if (((mushroomMixup_Winner = (s8) mushroomMixup_WinnerGet()) != -1) && (mushroomMixup_PlayerStandCheck(mushroomMixup_Winner) & 0xFF)) {
            MgPlayStatFinishSet();
            return;
        }
        break;
    case 2:
        if (mushroomMixup_IsFinishShown == 0) {
            no = mushroomMixup_Winner;
            if (((u16) no < 4) && (((u16 *) MgPlayerObjs[no]->data)[0x28] & 7)) {
                break;
            }
            mushroomMixup_IsFinishShown = 1;
            HuAudSeqFadeOut(0x28);
            no = mushroomMixup_Winner;
            if ((u16) no < 4) {
                GwPlayer[(((s8 *) MgPlayerObjs[no]->data)[0x58])].coins_mg += 0xA;
                message = 2;
            } else {
                if (_CheckFlag(FLAG_ISLAND) != 0) {
                    message = 2;
                } else {
                    message = 0x11;
                }
            }
            GMesCreate(message);
        }
        if ((GMesStatAllGet() == 0) || (GMesStatAllGet() & 2)) {
            if (mushroomMixup_Winner != 4) {
                if (_CheckFlag(FLAG_ISLAND) == 0) {
                    omAddObj(0xA, 0, 0, -1, mushroomMixup_WinnerCameraInit);
                    MgPlayerMotionSet(mushroomMixup_PlayerObjs[mushroomMixup_Winner], 0xD);
                    MgPlayerMotionUpdate(mushroomMixup_PlayerObjs[mushroomMixup_Winner]);
                    music = 0x32;
                    PlayMusic(music);
                }
            } else {
                music = 0x34;
                if (_CheckFlag(FLAG_ISLAND) == 0) {
                    PlayMusic(music);
                }
            }
            MgPlayStatExitSet();
            return;
        }
        break;
    case 3:
        switch (mushroomMixup_ExitStep) {
        case 0:
            if ((mushroomMixup_Winner != 4) && (_CheckFlag(FLAG_ISLAND) == 0)) {
                soundTime = mushroomMixup_ExitTimer;
                mushroomMixup_ExitTimer = soundTime + 1;
                if ((u32) soundTime < 0x16) {
                    break;
                }
                CharFXPlayPlayer(0x451, mushroomMixup_Winner);
                mushroomMixup_ExitTimer = 0;
            }
            mushroomMixup_ExitStep = 1;
            return;
        case 1:
            if (_CheckFlag(FLAG_ISLAND) == 0) {
                if (mushroomMixup_Winner != 4) {
                    winTime = mushroomMixup_ExitTimer;
                    mushroomMixup_ExitTimer = winTime + 1;
                    isWaiting = (u32) winTime < 0x54;
                } else {
                    drawTime = mushroomMixup_ExitTimer;
                    mushroomMixup_ExitTimer = drawTime + 1;
                    isWaiting = (u32) drawTime < 0x5A;
                }
            } else {
                exitTime = mushroomMixup_ExitTimer;
                mushroomMixup_ExitTimer = exitTime + 1;
                isWaiting = (u32) exitTime < 0x1E;
            }
            if ((isWaiting == 0) && ((_CheckFlag(FLAG_ISLAND) == 0) || (GMesWait() != 1))) {
                InitFadeOut(0, 0x14);
                mushroomMixup_ExitStep = 2;
                return;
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

// Loads the place where Toad stands.
void mushroomMixup_StandInit(omObjData *obj) {
    StandWork *work;

    obj->model[0] = ModelRead(0x2C0002, 0x899);
    obj->trans.x = 500.0f;
    obj->trans.y = 100.0f;
    obj->trans.z = -250.0f;
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = NULL;
    work->type = 2;
    work->no = 0;
}

typedef struct TexSize {
    u16 w;
    u16 h;
} TexSize;
extern TexSize mushroomMixup_WaterTexSize;

// Moves the texture of the water.
void mushroomMixup_WaterMain(omObjData *obj) {
    if ((u16)omPauseChk() + omAllPauseF == 0) {
        mushroomMixup_WaterScrollX += 0.1f;
    }
    Hu3DModelTexScrollSet(obj->model[0], mushroomMixup_WaterScrollX, mushroomMixup_WaterScrollY, mushroomMixup_WaterTexSize.w, mushroomMixup_WaterTexSize.h);
}

// Loads the water.
void mushroomMixup_WaterInit(omObjData *obj) {
    WaterWork *work;

    obj->model[0] = ModelRead(0x2C0003, 0x1899);
    obj->trans.x = 0.0f;
    obj->trans.y = 150.0f;
    obj->trans.z = -300.0f;
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = mushroomMixup_WaterMain;
    work->type = 2;
    work->no = 1;
    MgObjFlagSet(obj, 2, 70.0f);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    HuTexSizeGet((s8 *) "05mt001_DEF", &mushroomMixup_WaterTexSize);
    mushroomMixup_WaterScrollX = mushroomMixup_WaterScrollY = 0.0f;
}

// Loads a mushroom.
void mushroomMixup_MushroomInit(omObjData *obj, Mushroom *mushroom, s32 file, s16 no, s32 pos) {
    MushroomWork *work;

    obj->model[0] = ModelRead(file, 0x889);
    mushroom->model = obj->model[0];
    obj->trans.x = *(f32 *) pos;
    obj->trans.y = ((f32 *) pos)[1];
    obj->trans.z = ((f32 *) pos)[2];
    obj->scale.z = 0.95f;
    obj->scale.x = 0.95f;
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    obj->func_ptr = mushroomMixup_MushroomMain;
    obj->work[0] = no;
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorTiltScaleSet(obj, 0.0f);
    work->type = 1;
    work->no = no + 2;
    mushroom->floorNo = work->no;
    MgObjFlagSet(obj, 4, 0.0f);
    mushroomMixup_MushroomTexSet(obj->model[0], mushroom->color & 7);
    Hu3DModelDynamicFree(obj->model[0]);
}

// Loads a player, the effects and the motions.
void mushroomMixup_PlayerInit(omObjData *obj, s32 dir, s32 file, u16 no, f32 angle, s32 partner) {
    Vec vec;
    PlayerWork *work;
    omObjData *partnerObj;
    s32 playerNo;

    MgShadowTypeSet(1);
    MgPlayerCreate(obj, dir, file, no, 0xA99, 0xA89);
    work = obj->data;
    MgObjSpriteModelAdd(obj, 2, 0x25, 0x1689, 0);
    obj->model[3] = LoadFormFile(0x19, 0xA8D);
    obj->model[4] = LoadFormFile(0x1A, 0xA8D);
    obj->model[7] = LoadFormFile(0x1E, 0xA8D);
    obj->model[8] = LoadFormFile(0x1D, 0xA8D);
    MgPlayerMotionRegisterData(obj, 0, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, dir | 3, 1, 0);
    MgPlayerMotionRegisterData(obj, 5, dir | 4, 0, 0);
    MgPlayerMotionRegisterData(obj, 6, dir | 5, 1, 0x13);
    MgPlayerMotionRegisterData(obj, 8, dir | 9, 1, 0x1D);
    if (rand8() & 1) {
        MgPlayerMotionRegisterData(obj, 0xD, dir | 0xF, 1, 0x78);
    } else {
        MgPlayerMotionRegisterData(obj, 0xD, dir | 0x38, 1, 0x78);
    }
    MgPlayerMotionRegisterData(obj, 0xF, dir | 0x11, 1, 0);
    MgPlayerMotionRegisterData(obj, 0x10, dir | 0x17, 1, 0);
    MgPlayerMotionRegisterData(obj, 0x11, dir | 0x18, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x12, dir | 0x1C, 2, 0);
    MgPlayerMotionRegisterData(obj, 0x15, dir | 0x62, 0, 0);
    MgPlayerMotionRegisterData(obj, 3, dir | 0x60, 1, 0);
    MgPlayerMotionRegisterData(obj, 4, dir | 0x61, 1, 0);
    MgPlayerMotionRegisterData(obj, 0x1E, dir | 0x63, 0, 0);
    obj->work[0] = no;
    obj->work[1] = 0;
    obj->work[2] = 0;
    obj->work[3] = partner;
    playerNo = no;
    mushroomMixup_PlayerWorks[playerNo] = obj->data;
    mushroomMixup_PlayerObjs[playerNo] = obj;
    mushroomMixup_ComInit(obj);
    obj->trans.x = sindf(angle) * 100.0f;
    obj->trans.y = 499.0f;
    obj->trans.z = cosdf(angle) * 100.0f;
    partnerObj = MgPlayerObjs[partner];
    HuVecCopyXYZ(&vec, partnerObj->trans.x, 0.0f, partnerObj->trans.z);
    vec.x -= obj->trans.x;
    vec.y -= 0.0f;
    vec.z -= obj->trans.z;
    work->angle = 0.0f;
    mushroomMixup_ModelPosSet(obj, 1);
    obj->func_ptr = mushroomMixup_PlayerMain;
    work->motionLockF = 0;
    work->velY = 1000.0f;
    work->speedScale = 1.0f;
    work->playerNo = no;
    work->padNo = GwPlayer[playerNo].port;
    MgPlayerRadiusSet(obj, 35.5f);
    MgPlayerHeightSet((s32) obj, 150.0f);
    MgPlayerPunchReachSet((s32) obj, 50.0f);
    MgPlayerHitFlagSet((s32) obj, 0, 1);
    MgPlayerHitFlagSet((s32) obj, 1, 1);
    MgPlayerHitFlagSet((s32) obj, 2, 2);
    MgPlayerHitFlagSet((s32) obj, 3, 2);
    MgPlayerHitFlagSet((s32) obj, 4, 2);
    MgPlayerHitFlagSet((s32) obj, 5, 2);
    MgPlayerHitFlagSet((s32) obj, 6, 2);
    MgPlayerHitFlagSet((s32) obj, 7, 2);
    MgPlayerHitFlagSet((s32) obj, 8, 2);
}

// Loads Toad with the flags.
void mushroomMixup_ToadInit(omObjData *obj) {
    obj->model[0] = LoadFormFile(0x5A, 0xA99);
    obj->model[1] = ModelRead2(6, 0xA89);
    HmfModelObjAttrSet(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF((f32 (*)[4]) HmfModelData[obj->model[1]].mtx[0], 0.0f, 15.0f, 0.0f);
    obj->func_ptr = mushroomMixup_ToadMain;
    obj->trans.x = 500.0f;
    obj->trans.y = 600.0f;
    obj->trans.z = -210.0f;
    mushroomMixup_ModelPosSet(obj, 1);
    mushroomMixup_ToadModelInit(obj->model[0]);
}

// Ripples around a mushroom when it goes through the water.
void mushroomMixup_RippleMain(omObjData *obj) {
    omObjData *mushroom;
    HmfData *hmf;
    s32 i;
    u16 isStart;

    mushroom = (omObjData *) mushroomMixup_Mushrooms[obj->work[0]].obj;
    if (obj->work[1] != 0) {
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        obj->scale.x += 0.03f;
        obj->scale.z += 0.03f;
        hmf = HmfModelData[obj->model[0]].hmf;
        for (i = 0; i < hmf->objNum; i++) {
            hmf->objs[i].tpLvl = (1.0f - sindf(obj->work[2])) * 255.0f;
        }
        obj->work[2] += 2.6999998f;
        if (obj->scale.x > 2.0f) {
            obj->work[1] = 0;
            Hu3DModelAttrChange(obj->model[0], 4, 4);
        }
    } else {
        isStart = 0;
        if (mushroomMixup_Mushrooms[obj->work[0]].speed < 0.0f) {
            if (mushroom->trans.y > -250.0f) {
                obj->work[3] = 0;
            }
            if ((mushroom->trans.y <= -250.0f) && (obj->work[3] == 0)) {
                if (mushroomMixup_IsWaterSoundDone == 0) {
                    mushroomMixup_IsWaterSoundDone = 1;
                    mushroomMixup_SoundPlay(0x290);
                }
                isStart = 1;
            }
        } else {
            if (mushroom->trans.y < -360.0f) {
                obj->work[3] = 0;
            }
            if ((mushroom->trans.y >= -360.0f) && (obj->work[3] == 0)) {
                if (mushroomMixup_IsWaterSoundDone == 0) {
                    mushroomMixup_IsWaterSoundDone = 1;
                    mushroomMixup_SoundPlay(0x291);
                }
                isStart = 1;
            }
        }
        if (isStart != 0) {
            obj->work[1] = 1;
            obj->work[3] = 1;
            obj->scale.x = 1.0f;
            obj->scale.z = 1.0f;
            obj->work[2] = 0;
            hmf = HmfModelData[obj->model[0]].hmf;
            for (i = 0; i < hmf->matNum; i++) {
                hmf->materials[i].tpLvl = 0xFF;
            }
        }
    }
}

// Loads the ripples of a mushroom.
void mushroomMixup_RippleInit(omObjData *obj, Vec3f *pos, s32 no) {
    s32 i;
    HmfData *hmf;

    obj->data = HuMemAllocTag(0xE8, 0x7918);
    memset(obj->data, 0, 0xE8);
    if (mushroomMixup_RippleModel == 0x80) {
        obj->model[0] = LoadFormFile(0x1F, 0x1A8D);
        mushroomMixup_RippleModel = obj->model[0];
    } else {
        obj->model[0] = Hu3DModelLink(mushroomMixup_RippleModel);
    }
    obj->func_ptr = mushroomMixup_RippleMain;
    obj->work[0] = no;
    obj->work[1] = 0;
    obj->work[2] = 0;
    obj->work[3] = 0;
    obj->trans.x = pos->x;
    obj->trans.y = pos->y;
    obj->trans.z = pos->z;
    HmfModelObjAttrSet(obj->model[0], 0x10000, 0x10000);
    hmf = HmfModelData[obj->model[0]].hmf;
    for (i = 0; i < hmf->matNum; i++) {
        (&hmf->materials[i])->attr = (&hmf->materials[i])->attr | 5;
        hmf->materials[i].tpLvl = 0xFF;
    }
    Hu3DModelRemakeStatic(obj->model[0]);
}

// Frees memory of the ripple model that is not needed any more.
void mushroomMixup_RippleDataFree(omObjData* obj) {
    Hu3DModelDynamicFree(obj->model[0]);
}

// Sends a free fish to a player in the water.
void mushroomMixup_FishCall(void) {
    s32 playerNo;
    s32 fishNo;
    s32 bit;

    if (mushroomMixup_FishCalls == 0) {
        return;
    }
    for (playerNo = 0, bit = 1; playerNo < 4; playerNo++, bit <<= 1) {
        if (bit & mushroomMixup_FishCalls) {
            break;
        }
    }
    if (playerNo < 4) {
        for (fishNo = 0, bit = 1; fishNo < 2; fishNo++, bit <<= 1) {
            if (!(bit & mushroomMixup_FishesBusy)) {
                break;
            }
        }
        if (fishNo < 2) {
            if ((u16) mushroomMixup_Mushrooms->state == 2 && ((omObjData *) mushroomMixup_Mushrooms->obj)->trans.y >= -620.0f) {
                return;
            }
            if ((u16) mushroomMixup_Mushroom2->state == 2 && ((omObjData *) mushroomMixup_Mushroom2->obj)->trans.y >= -620.0f) {
                return;
            }
            mushroomMixup_FishObjs[fishNo]->work[1] = playerNo;
            mushroomMixup_FishesBusy = bit | mushroomMixup_FishesBusy;
        }
    }
}

typedef struct FishPlayerWork {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ f32 angle;
} FishPlayerWork;

// A fish comes from the side, bites the player and carries the player away.
void mushroomMixup_FishMain(omObjData *obj) {
    FishData *fish;
    u8 no;
    omObjData *player;
    FishPlayerWork *work;
    f32 rate;
    f32 x;
    u16 isAway;

    no = obj->work[1];
    fish = &mushroomMixup_Fishes[obj->work[0]];
    if ((mushroomMixup_FishesBusy >> obj->work[0]) & 1) {
        mushroomMixup_FishCalls &= ~(1 << obj->work[1]);
        switch (obj->work[2]) {
        case 0:
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            if (mushroomMixup_PlayerObjs[no]->trans.x > 0.0f) {
                fish->speed = -30.0f;
                obj->trans.x = 1000.0f;
            } else {
                fish->speed = 30.0f;
                obj->trans.x = -1000.0f;
            }
            obj->trans.z = mushroomMixup_PlayerObjs[no]->trans.z;
            obj->work[2] = 1;
            fish->mouthAngle = 0.0f;
            fish->swimAngle = 0.0f;
            fish->mouthStep = 0;
            fish->waveAngle = 0.0f;
        case 1:
            if (fish->mouthStep != 2) {
                if (((omPauseChk()) + omAllPauseF) == 0) {
                    fish->mouthAngle += 10.0f;
                }
                if (fish->mouthAngle > 360.0f) {
                    fish->mouthAngle -= 360.0f;
                }
                rate = 1.0f - cosdf(fish->mouthAngle);
                if (rate == 1.0f && fish->mouthStep == 1) {
                    fish->mouthStep = 2;
                }
            } else {
                rate = 1.0f;
            }
            Hu3DModelVtxBlend(obj->model[0], obj->model[1], rate);
            if (((omPauseChk()) + omAllPauseF) != 0) {
                break;
            }
            fish->swimAngle += 5.0f;
            if (fish->swimAngle > 180.0f) {
                fish->swimAngle -= 180.0f;
            }
            obj->trans.x += sindf(fish->swimAngle) * fish->speed;
            if (fish->speed < 0.0f) {
                if (obj->trans.x < mushroomMixup_PlayerObjs[no]->trans.x + 80.0f + 200.0f) {
                    fish->mouthStep = 1;
                }
                x = mushroomMixup_PlayerObjs[no]->trans.x + 80.0f;
                if (obj->trans.x <= x) {
                    obj->trans.x = x;
                    if (rate == 1.0f) {
                        obj->work[2] = 2;
                    }
                }
            } else {
                if (obj->trans.x > mushroomMixup_PlayerObjs[no]->trans.x - 80.0f - 200.0f) {
                    fish->mouthStep = 1;
                }
                x = mushroomMixup_PlayerObjs[no]->trans.x - 80.0f;
                if (obj->trans.x >= x) {
                    obj->trans.x = x;
                    if (rate == 1.0f) {
                        obj->work[2] = 2;
                    }
                }
            }
            break;
        case 2:
            rate = 1.0f - cosdf(fish->mouthAngle);
            if (((omPauseChk()) + omAllPauseF) == 0) {
                fish->mouthAngle += 30.0f;
            }
            if (fish->mouthAngle > 360.0f) {
                fish->mouthAngle -= 360.0f;
            }
            if (fish->speed < 0.0f) {
                Hu3DModelVtxBlend(obj->model[0], obj->model[4], rate);
            } else {
                Hu3DModelVtxBlend(obj->model[0], obj->model[2], rate);
            }
            if (rate == 0.0f) {
                obj->work[2] = 3;
                fish->waveAngle = 0.0f;
                MgPlayerMotionSet(mushroomMixup_PlayerObjs[no], 0xF);
                MgPlayerMotionUpdate(mushroomMixup_PlayerObjs[no]);
                player = mushroomMixup_PlayerObjs[no];
                work = player->data;
                if (fish->speed < 0.0f) {
                    work->angle = 270.0f;
                } else {
                    work->angle = 90.0f;
                }
                HuMtxRotXYZF(HmfModelData[player->model[0]].mtx[0], 0.0f, work->angle, 0.0f);
            }
            break;
        case 3:
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            if (fish->speed < 0.0f) {
                Hu3DModelAttrChange(obj->model[4], 4, 0);
            } else {
                Hu3DModelAttrChange(obj->model[2], 4, 0);
            }
            if (((omPauseChk()) + omAllPauseF) == 0) {
                fish->swimAngle += 5.0f;
                if (fish->swimAngle > 180.0f) {
                    fish->swimAngle -= 180.0f;
                }
                obj->trans.x -= sindf(fish->swimAngle) * fish->speed;
                obj->trans.y += sindf(fish->waveAngle) * 5.0f;
                fish->waveAngle += 10.0f;
                if (fish->waveAngle > 360.0f) {
                    fish->waveAngle -= 360.0f;
                }
                if (fish->speed < 0.0f) {
                    Hu3DModelPosSet(obj->model[4], obj->trans.x, obj->trans.y + 50.0f, obj->trans.z);
                } else {
                    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
                }
                isAway = 0;
                if (fish->speed < 0.0f) {
                    mushroomMixup_PlayerObjs[no]->trans.x = obj->trans.x - 80.0f;
                    if (obj->trans.x >= 1000.0f) {
                        isAway = 1;
                    }
                } else {
                    mushroomMixup_PlayerObjs[no]->trans.x = obj->trans.x + 80.0f;
                    if (obj->trans.x <= -1000.0f) {
                        isAway = 1;
                    }
                }
                if (isAway) {
                    Hu3DModelAttrChange(mushroomMixup_PlayerObjs[no]->model[0], 4, 4);
                    Hu3DModelAttrChange(mushroomMixup_PlayerObjs[no]->model[1], 4, 4);
                    if (fish->speed < 0.0f) {
                        Hu3DModelAttrChange(obj->model[4], 4, 4);
                    } else {
                        Hu3DModelAttrChange(obj->model[2], 4, 4);
                    }
                    mushroomMixup_PlayersInWater &= ~(1 << no);
                    mushroomMixup_FishesBusy &= ~(1 << obj->work[0]);
                    obj->work[2] = 0;
                }
            }
            rate = 1.0f - cosdf(fish->mouthAngle);
            if (((omPauseChk()) + omAllPauseF) == 0) {
                fish->mouthAngle += 10.0f;
            }
            if (fish->mouthAngle > 360.0f) {
                fish->mouthAngle -= 360.0f;
            }
            if (fish->speed < 0.0f) {
                Hu3DModelVtxBlend(obj->model[4], obj->model[5], rate);
            } else {
                Hu3DModelVtxBlend(obj->model[2], obj->model[3], rate);
            }
            break;
        }
    }
}

// Loads a fish.
void mushroomMixup_FishInit(omObjData *obj, u16 no) {
    obj->data = HuMemAllocTag(0xE8, 0x7918);
    memset(obj->data, 0, 0xE8);
    if (mushroomMixup_FishModel1 == 0x80) {
        obj->model[0] = LoadFormFile(0x38, 0xA9D);
        obj->model[1] = LoadFormFile(0x39, 0xA9D);
        obj->model[2] = LoadFormFile(0x3A, 0xA9D);
        obj->model[3] = LoadFormFile(0x3B, 0xA9D);
        obj->model[4] = LoadFormFile(0x3C, 0xA9D);
        obj->model[5] = LoadFormFile(0x3D, 0xA9D);
        mushroomMixup_FishModel1 = obj->model[0];
        mushroomMixup_FishModel2 = obj->model[1];
        mushroomMixup_FishModel3 = obj->model[2];
        mushroomMixup_FishModel4 = obj->model[3];
        mushroomMixup_FishModel5 = obj->model[4];
        mushroomMixup_FishModel6 = obj->model[5];
    } else {
        obj->model[0] = Hu3DModelLink(mushroomMixup_FishModel1);
        obj->model[1] = Hu3DModelLink(mushroomMixup_FishModel2);
        obj->model[2] = Hu3DModelLink(mushroomMixup_FishModel3);
        obj->model[3] = Hu3DModelLink(mushroomMixup_FishModel4);
        obj->model[4] = Hu3DModelLink(mushroomMixup_FishModel5);
        obj->model[5] = Hu3DModelLink(mushroomMixup_FishModel6);
    }
    Hu3DModelVtxBufferCopy(obj->model[0]);
    Hu3DModelVtxBufferCopy(obj->model[2]);
    Hu3DModelVtxBufferCopy(obj->model[4]);
    obj->func_ptr = mushroomMixup_FishMain;
    obj->work[0] = no;
    obj->work[2] = 0;
    obj->trans.x = 1000.0f;
    obj->trans.y = -50.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[4], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->scale.x = 0.8f;
    obj->scale.y = 0.8f;
    obj->scale.z = 0.8f;
    Hu3DModelScaleSet(obj->model[2], obj->scale.x, obj->scale.y, 0.8f);
    Hu3DModelScaleSet(obj->model[4], obj->scale.x, obj->scale.y, obj->scale.z);
    obj->rot.y = 0.0f;
    mushroomMixup_FishObjs[no] = obj;
}

// Makes the first player.
void mushroomMixup_Player1Init(omObjData *obj) {
    mushroomMixup_PlayerInit(obj, CharFileNoTbl[GwPlayer->character].motionDir, CharFileNoTbl[GwPlayer->character].model[0], 0, 45.0f, 1);
}

// Makes the second player.
void mushroomMixup_Player2Init(omObjData *obj) {
    mushroomMixup_PlayerInit(obj, CharFileNoTbl[GwPlayer[1].character].motionDir, CharFileNoTbl[GwPlayer[1].character].model[0], 1, 135.0f, 0);
}

// Makes the third player.
void mushroomMixup_Player3Init(omObjData *obj) {
    mushroomMixup_PlayerInit(obj, CharFileNoTbl[GwPlayer[2].character].motionDir, CharFileNoTbl[GwPlayer[2].character].model[0], 2, 225.0f, 3);
}

// Makes the fourth player.
void mushroomMixup_Player4Init(omObjData *obj) {
    mushroomMixup_PlayerInit(obj, CharFileNoTbl[GwPlayer[3].character].motionDir, CharFileNoTbl[GwPlayer[3].character].model[0], 3, 315.0f, 2);
}

// Makes the mushroom in the middle.
void mushroomMixup_Mushroom1Init(omObjData *obj) {
    Vec vec;
    Vec *pos = &vec;
    Mushroom *mushroom = mushroomMixup_Mushrooms;
    f32 vel;
    f32 zero;

    mushroomMixup_MushroomExtraSpeed = 0.0f;
    mushroom->obj = (s32) obj;
    mushroom->color = 6;
    vel = -5.0f;
    zero = 0.0f;
    mushroom->speed = vel;
    pos->z = mushroom->z = pos->y = mushroom->y = pos->x = mushroom->x = mushroom->topY = mushroom->state = zero;
    mushroomMixup_MushroomTexLoad();
    mushroomMixup_MushroomInit(obj, mushroom, 0x2C0000, 0, (s32) pos);
}

// Makes the second mushroom.
void mushroomMixup_Mushroom2Init(omObjData *obj) {
    Vec vec;
    s32 pos;

    pos = (s32) &vec;
    mushroomMixup_Mushroom2->obj = (s32) obj;
    mushroomMixup_Mushroom2->color = 2;
    mushroomMixup_Mushroom2->speed = -5.0f - mushroomMixup_MushroomExtraSpeed;
    mushroomMixup_Mushroom2->state = 0;
    mushroomMixup_Mushroom2->topY = 0.0f;
    mushroomMixup_Mushroom2->x = 333.4375f;
    vec.x = 333.4375f;
    vec.y = mushroomMixup_Mushroom2->y = 0.0f;
    mushroomMixup_Mushroom2->z = 4.21876f;
    vec.z = 4.21876f;
    mushroomMixup_MushroomInit(obj, mushroomMixup_Mushroom2, 0x2C0000, 1, pos);
}

// Makes the third mushroom.
void mushroomMixup_Mushroom3Init(omObjData *obj) {
    Vec vec;
    s32 pos;

    pos = (s32) &vec;
    mushroomMixup_Mushroom3->obj = (s32) obj;
    mushroomMixup_Mushroom3->color = 5;
    mushroomMixup_Mushroom3->speed = -5.0f - mushroomMixup_MushroomExtraSpeed;
    mushroomMixup_Mushroom3->state = 0;
    mushroomMixup_Mushroom3->topY = 0.0f;
    mushroomMixup_Mushroom3->x = 167.5f;
    vec.x = 167.5f;
    vec.y = mushroomMixup_Mushroom3->y = 0.0f;
    mushroomMixup_Mushroom3->z = 291.875f;
    vec.z = 291.875f;
    mushroomMixup_MushroomInit(obj, mushroomMixup_Mushroom3, 0x2C0000, 2, pos);
}

// Makes the fourth mushroom.
void mushroomMixup_Mushroom4Init(omObjData *obj) {
    Vec vec;
    s32 pos;

    pos = (s32) &vec;
    mushroomMixup_Mushroom4->obj = (s32) obj;
    mushroomMixup_Mushroom4->color = 1;
    mushroomMixup_Mushroom4->speed = -5.0f - mushroomMixup_MushroomExtraSpeed;
    mushroomMixup_Mushroom4->state = 0;
    mushroomMixup_Mushroom4->topY = 0.0f;
    mushroomMixup_Mushroom4->x = -161.96877f;
    vec.x = -161.96877f;
    vec.y = mushroomMixup_Mushroom4->y = 0.0f;
    mushroomMixup_Mushroom4->z = 293.375f;
    vec.z = 293.375f;
    mushroomMixup_MushroomInit(obj, mushroomMixup_Mushroom4, 0x2C0000, 3, pos);
}

// Makes the fifth mushroom.
void mushroomMixup_Mushroom5Init(omObjData *obj) {
    Vec vec;
    s32 pos;

    pos = (s32) &vec;
    mushroomMixup_Mushroom5->obj = (s32) obj;
    mushroomMixup_Mushroom5->color = 4;
    mushroomMixup_Mushroom5->speed = -5.0f - mushroomMixup_MushroomExtraSpeed;
    mushroomMixup_Mushroom5->state = 0;
    mushroomMixup_Mushroom5->topY = 0.0f;
    mushroomMixup_Mushroom5->x = -330.9375f;
    vec.x = -330.9375f;
    vec.y = mushroomMixup_Mushroom5->y = 0.0f;
    mushroomMixup_Mushroom5->z = 0.46876f;
    vec.z = 0.46876f;
    mushroomMixup_MushroomInit(obj, mushroomMixup_Mushroom5, 0x2C0000, 4, pos);
}

// Makes the sixth mushroom.
void mushroomMixup_Mushroom6Init(omObjData *obj) {
    Vec vec;
    s32 pos;

    pos = (s32) &vec;
    mushroomMixup_Mushroom6->obj = (s32) obj;
    mushroomMixup_Mushroom6->color = 3;
    mushroomMixup_Mushroom6->speed = -5.0f - mushroomMixup_MushroomExtraSpeed;
    mushroomMixup_Mushroom6->state = 0;
    mushroomMixup_Mushroom6->topY = 0.0f;
    mushroomMixup_Mushroom6->x = -156.09377f;
    vec.x = -156.09377f;
    vec.y = mushroomMixup_Mushroom6->y = 0.0f;
    mushroomMixup_Mushroom6->z = -284.0625f;
    vec.z = -284.0625f;
    mushroomMixup_MushroomInit(obj, mushroomMixup_Mushroom6, 0x2C0000, 5, pos);
}

// Makes the seventh mushroom.
void mushroomMixup_Mushroom7Init(omObjData *obj) {
    Vec vec;
    s32 pos;

    pos = (s32) &vec;
    mushroomMixup_Mushroom7->obj = (s32) obj;
    mushroomMixup_Mushroom7->color = 0;
    mushroomMixup_Mushroom7->speed = -5.0f - mushroomMixup_MushroomExtraSpeed;
    mushroomMixup_Mushroom7->state = 0;
    mushroomMixup_Mushroom7->topY = 0.0f;
    mushroomMixup_Mushroom7->x = 166.40627f;
    vec.x = 166.40627f;
    vec.y = mushroomMixup_Mushroom7->y = 0.0f;
    mushroomMixup_Mushroom7->z = -282.65625f;
    vec.z = -282.65625f;
    mushroomMixup_MushroomInit(obj, mushroomMixup_Mushroom7, 0x2C0000, 6, pos);
}

// Makes the ripples of the mushroom in the middle.
void mushroomMixup_Ripple1Init(omObjData *obj) {
    Vec vec;

    vec.x = 0.0f;
    vec.y = 160.0f;
    vec.z = 0.0f;
    mushroomMixup_RippleInit(obj, &vec, 0);
}

// Makes the ripples of the second mushroom.
void mushroomMixup_Ripple2Init(omObjData *obj) {
    Vec vec;

    vec.x = 333.4375f;
    vec.y = 160.0f;
    vec.z = 4.21876f;
    mushroomMixup_RippleInit(obj, &vec, 1);
}

// Makes the ripples of the third mushroom.
void mushroomMixup_Ripple3Init(omObjData *obj) {
    Vec vec;

    vec.x = 167.5f;
    vec.y = 160.0f;
    vec.z = 291.875f;
    mushroomMixup_RippleInit(obj, &vec, 2);
}

// Makes the ripples of the fourth mushroom.
void mushroomMixup_Ripple4Init(omObjData *obj) {
    Vec vec;

    vec.x = -161.96877f;
    vec.y = 160.0f;
    vec.z = 293.375f;
    mushroomMixup_RippleInit(obj, &vec, 3);
}

// Makes the ripples of the fifth mushroom.
void mushroomMixup_Ripple5Init(omObjData *obj) {
    Vec vec;

    vec.x = -330.9375f;
    vec.y = 160.0f;
    vec.z = 0.46876f;
    mushroomMixup_RippleInit(obj, &vec, 4);
}

// Makes the ripples of the sixth mushroom.
void mushroomMixup_Ripple6Init(omObjData *obj) {
    Vec vec;

    vec.x = -156.09377f;
    vec.y = 160.0f;
    vec.z = -284.0625f;
    mushroomMixup_RippleInit(obj, &vec, 5);
}

// Makes the ripples of the seventh mushroom.
void mushroomMixup_Ripple7Init(omObjData *obj) {
    Vec vec;

    vec.x = 166.40627f;
    vec.y = 160.0f;
    vec.z = -282.65625f;
    mushroomMixup_RippleInit(obj, &vec, 6);
    mushroomMixup_RippleDataFree(obj);
}

// Makes the first fish.
void mushroomMixup_Fish1Init(omObjData *obj) {
    mushroomMixup_FishInit(obj, 0);
}

// Makes the second fish.
void mushroomMixup_Fish2Init(omObjData *obj) {
    mushroomMixup_FishInit(obj, 1);
}
