// Pedal Power: the player on the bike.

#include "common.h"

extern u16 pedalPower_GroupPlayerNo;
extern s32 pedalPower_PlayerNo;
void pedalPower_PlayerInit(omObjData *arg0);

// Creates the objects of the players.
void pedalPower_PlayerCreate(void) {
    s32 i;

    MgPlayerNum = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            pedalPower_PlayerNo = i;
            MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 2, 50, -1, pedalPower_PlayerInit);
            break;
        }
        pedalPower_GroupPlayerNo++;
    }
}

typedef struct {
    /* 0x00 */ char pad_00[86];
    /* 0x56 */ u8 padNo;
    /* 0x57 */ char pad_57[129];
    /* 0xD8 */ void *motData;
    /* 0xDC */ char pad_DC[12];
    /* 0xE8 */ s8 humanF;
} PlayerWork;
typedef struct {
    /* 0x00 */ s16 model;
    /* 0x02 */ u16 shadow;
} PlayerModels;
extern u16 pedalPower_CharDir;
void MgPlayerHitFlagSet(omObjData *obj, u8 index, s8 value);
void pedalPower_PlayerMain(omObjData *arg0);

// Loads the character with the motions and sets the start values.
void pedalPower_PlayerInit(omObjData *obj) {
    s32 dir;
    s8 charNo;
    PlayerWork *work;
    void *data;
    void *motData;

    data = HuMemAllocTag(0xEC, 0x7918);
    obj->data = data;
    memset(data, 0, 0xEC);
    work = obj->data;
    motData = HuMemAllocTag(obj->mtncnt * 4, 0x7918);
    work->motData = motData;
    memset(motData, 0, obj->mtncnt * 4);
    charNo = GwPlayer[pedalPower_PlayerNo].character;
    dir = CharFileNoTbl[charNo].motionDir;
    pedalPower_CharDir = ((u32) dir >> 0x10);
    ((PlayerModels *) obj->model)->model = LoadFormFile(dir | CharFileNoTbl[charNo].model[0], 0xD9);
    ((PlayerModels *) obj->model)->shadow = ModelRead2(6, 0xD9);
    obj->trans.x = -180.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 500.0f;
    obj->scale.z = 1.2f;
    obj->scale.y = 1.2f;
    obj->scale.x = 1.2f;
    obj->rot.y = -90.0f;
    Hu3DModelPosSet(((PlayerModels *) obj->model)->model, obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(((PlayerModels *) obj->model)->model, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(((PlayerModels *) obj->model)->model, obj->scale.x, obj->scale.y, obj->scale.z);
    work->padNo = (u8) GwPlayer[pedalPower_PlayerNo].port;
    if (GwPlayer[pedalPower_PlayerNo].flags & 1) {
        work->humanF = 0;
    } else {
        work->humanF = 1;
    }
    obj->func_ptr = pedalPower_PlayerMain;
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerMotionRegister(obj, 0x16, dir | 0x66, 0, 0);
    MgPlayerMotionRegister(obj, 0x23, dir | 0x53, 0, 0);
    MgPlayerMotionRegister(obj, 0x25, dir | 0x76, 0, 0);
    MgPlayerMotionRegister(obj, 0x26, dir | 0x77, 1, 0);
}

extern u8 pedalPower_CoinF;
extern Vec3f pedalPower_PlayerPos;
// Boo has the player: 1 = x reached, 2 = y reached.
extern u8 pedalPower_GrabFlag;
f32 Hu3DMotionOverlayMaxTimeGet(s16 modelId);
void pedalPower_PlayerPedal(omObjData *arg0);
f32 Hu3DMotionOverlayTimeGet(s16 model);
void Hu3DMotionAttrSetMulti(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void MgPlayerGrabEnd(omObjData *obj);
void Hu3DMotionOverlaySet(s16 modelId, s16 motion, s16 attr);

extern f32 pedalPower_PedalMotTime;
extern s8 pedalPower_Result;
extern Vec3f pedalPower_TeresaPos;
// During the result the player cheers, or hangs on the Boo that flies away.
void pedalPower_PlayerMain(omObjData *obj) {
    HmfModel *model = &HmfModelData[obj->model[0]];

    pedalPower_PlayerPos.x = obj->trans.x;
    pedalPower_PlayerPos.y = obj->trans.y;
    switch (mgPlayStat) {
        case 0:
            model->motionSpeed = 0.0f;
            MgPlayerMotionSet(obj, 35);
            Hu3DMotionTimeSet(obj->model[0], pedalPower_PedalMotTime);
            break;
        case 1:
            Hu3DMotionTimeSet(obj->model[0], pedalPower_PedalMotTime);
            pedalPower_PlayerPedal(obj);
            return;
        case 2:
        case 3:
            if (pedalPower_Result == 1) {
                if (pedalPower_CoinF == 0) {
                    GwPlayer[pedalPower_PlayerNo].coins_mg += 10;
                    pedalPower_CoinF = 1;
                }
                Hu3DMotionTimeSet(obj->model[0], pedalPower_PedalMotTime);
                MgPlayerMotionSet(obj, 35);
            } else if (pedalPower_Result == 2) {
                if (pedalPower_CoinF == 0) {
                    GwPlayer[pedalPower_PlayerNo].coins_mg -= 5;
                    pedalPower_CoinF = 1;
                }
            }
            model->motionSpeed = 1.0f;
            if (pedalPower_Result == 1) {
                if (_CheckFlag(FLAG_ISLAND) == 0) {
                    if (Hu3DMotionOverlayTimeGet(obj->model[0]) >= Hu3DMotionOverlayMaxTimeGet(obj->model[0])) {
                        Hu3DMotionAttrSetMulti(obj->model[0], 1, 1, 0);
                        MgPlayerGrabEnd(obj);
                        HmfModelData[obj->model[0]].layerMotionTime = 0.0f;
                    }
                    if (Hu3DMotionOverlayTimeGet(obj->model[0]) == 0.0f) {
                        Hu3DMotionOverlaySet(obj->model[0], Hu3DModelMotionGet(obj->motion[37] & 0x3FFF), 0);
                        Hu3DMotionAttrSetMulti(obj->model[0], 1, 1, 0);
                        Hu3DMotionAttrSetMulti(obj->model[0], 4, 1, 0);
                    }
                    Hu3DMotionTimeSet(obj->model[0], pedalPower_PedalMotTime);
                    MgPlayerMotionSet(obj, 35);
                }
            } else {
                MgPlayerGrabEnd(obj);
                MgPlayerMotionSet(obj, 38);
                if ((pedalPower_GrabFlag & 1) && (pedalPower_GrabFlag & 2)) {
                    if (pedalPower_CharDir == 1) {
                        obj->trans.x = pedalPower_TeresaPos.x - 10.0f;
                        obj->trans.y = pedalPower_TeresaPos.y - 130.0f;
                    } else {
                        obj->trans.x = pedalPower_TeresaPos.x + 20.0f;
                        obj->trans.y = pedalPower_TeresaPos.y - 120.0f;
                    }
                    obj->trans.z = pedalPower_TeresaPos.z;
                } else if (pedalPower_CharDir == 1) {
                    if (obj->trans.x < pedalPower_TeresaPos.x - 10.0f) {
                        obj->trans.x += 2.0f;
                    } else {
                        pedalPower_GrabFlag |= 1;
                    }
                    if (obj->trans.y < pedalPower_TeresaPos.y - 130.0f) {
                        obj->trans.y += 2.0f;
                    } else {
                        pedalPower_GrabFlag |= 2;
                    }
                } else {
                    if (obj->trans.x < pedalPower_TeresaPos.x + 20.0f) {
                        obj->trans.x += 2.0f;
                    } else {
                        pedalPower_GrabFlag |= 1;
                    }
                    if (obj->trans.y < pedalPower_TeresaPos.y - 120.0f) {
                        obj->trans.y += 2.0f;
                    } else {
                        pedalPower_GrabFlag |= 2;
                    }
                }
            }
            break;
        default:
            return;
    }
    MgPlayerMotionUpdate(obj);
}

s16 MgStickRotateGet(s16 index, s16 limit, s8 x, s8 y);
typedef struct { char pad_00[0xE8]; u8 humanF; } PedalWork;
extern s16 pedalPower_PlayerNoLow;
extern u16 pedalPower_TurnNum;
extern u16 pedalPower_PedalTime;
extern u16 pedalPower_CheerF;
extern u16 pedalPower_SlowNum;
extern u16 pedalPower_CheerPower;
extern s8 pedalPower_ComType;

extern s8 pedalPower_LightPower;
extern s8 ContStkY[4];
extern s8 pedalPower_PedalSpeed;
// Counts the turns of the stick, or random turns of a computer player, and sets the speed.
void pedalPower_PlayerPedal(omObjData *obj) {
    PedalWork *work = obj->data;
    HmfModel *model = &HmfModelData[obj->model[0]];
    s16 turn = 0;
    f32 frame;
    u8 padNo;

    if (work->humanF == 0) {
        if (pedalPower_ComType == 0) {
            if (GwPlayer[pedalPower_PlayerNo].cpu_difficulty == 0) {
                if (rand8() >> 6 == 0) {
                    pedalPower_ComType = 1;
                } else {
                    pedalPower_ComType = -1;
                }
            } else if (GwPlayer[pedalPower_PlayerNo].cpu_difficulty == 1) {
                if (rand8() >> 7 == 0) {
                    pedalPower_ComType = 1;
                } else {
                    pedalPower_ComType = -1;
                }
            } else if (GwPlayer[pedalPower_PlayerNo].cpu_difficulty == 2) {
                if (rand8() * 10 >> 8 < 8) {
                    pedalPower_ComType = 1;
                } else {
                    pedalPower_ComType = -1;
                }
            } else if (GwPlayer[pedalPower_PlayerNo].cpu_difficulty == 3) {
                if (rand8() * 0xFF >> 8 < 0xFE) {
                    pedalPower_ComType = 1;
                } else {
                    pedalPower_ComType = -1;
                }
            }
        }
        if (pedalPower_ComType == 1) {
            if (rand8() * 7 >> 8 == 1) {
                pedalPower_TurnNum++;
                pedalPower_LightPower++;
            }
        } else if (pedalPower_ComType == -1) {
            if (rand8() * 10 >> 8 == 1) {
                pedalPower_TurnNum++;
                pedalPower_LightPower++;
            }
        }
    } else {
        padNo = GwPlayer[pedalPower_PlayerNo].port;
        turn = MgStickRotateGet(pedalPower_PlayerNoLow, 0x20, ContStkX[padNo], ContStkY[padNo]);
        if (turn == -2 || turn == 2) {
            pedalPower_TurnNum++;
            pedalPower_LightPower++;
        }
    }
    if (pedalPower_SlowNum >= 5 && pedalPower_LightPower > 0) {
        pedalPower_LightPower--;
        if (pedalPower_LightPower < 0) {
            pedalPower_LightPower = 0;
        }
        pedalPower_SlowNum = 0;
    }
    if (pedalPower_PedalTime % 30 == 0 || pedalPower_PedalSpeed == 0) {
        if ((pedalPower_TurnNum == 0) & (turn != 0)) {
            model->motionSpeed = 0.5f;
            pedalPower_PedalSpeed = 1;
            pedalPower_SlowNum++;
        } else if (pedalPower_TurnNum == 0) {
            model->motionSpeed = 0.0f;
            pedalPower_PedalSpeed = 0;
            pedalPower_SlowNum++;
        } else if (pedalPower_TurnNum < 2) {
            model->motionSpeed = 1.0f;
            pedalPower_PedalSpeed = 2;
        } else {
            model->motionSpeed = 2.0f;
            pedalPower_PedalSpeed = 3;
        }
        if (pedalPower_PedalTime % 30 == 0) {
            pedalPower_TurnNum = 0;
        }
    }
    if (pedalPower_LightPower % 10 == 0 && pedalPower_LightPower > 0 && pedalPower_LightPower < 70 && pedalPower_CheerPower < pedalPower_LightPower) {
        pedalPower_CheerF = 1;
        pedalPower_CheerPower = pedalPower_LightPower;
    }
    if (pedalPower_PedalTime == 899) {
        if (pedalPower_LightPower >= 70) {
            pedalPower_Result = 1;
        } else {
            pedalPower_Result = 2;
        }
    }
    if (pedalPower_CheerF != 0) {
        model->motionSpeed = 1.0f;
        frame = Hu3DMotionOverlayTimeGet(obj->model[0]);
        if (frame >= 40.0f) {
            Hu3DMotionAttrSetMulti(obj->model[0], 1, 1, 0);
            MgPlayerGrabEnd(obj);
            pedalPower_CheerF = 0;
            HmfModelData[obj->model[0]].layerMotionTime = 0.0f;
        } else if (frame == 0.0f) {
            Hu3DMotionOverlaySet(obj->model[0], Hu3DModelMotionGet(obj->motion[22] & 0x3FFF), 0);
            if (pedalPower_PedalSpeed == 0.0f) {
                Hu3DMotionAttrSetMulti(obj->model[0], 1, 1, 1);
            } else {
                Hu3DMotionAttrSetMulti(obj->model[0], 1, 1, 0);
            }
            Hu3DMotionAttrSetMulti(obj->model[0], 4, 1, 0);
        }
    }
    MgPlayerMotionSet(obj, 0x23);
    MgPlayerMotionUpdate(obj);
    if (pedalPower_LightPower >= 70) {
        pedalPower_Result = 1;
        MgPlayStatFinishSet();
    }
    if (pedalPower_Result == 2) {
        MgPlayStatFinishSet();
    }
    pedalPower_PedalTime++;
}
