// Knock Block Tower: course of the game, and the loading of the stage, the blocks, the chest and the player.
#include "common.h"
#include "KnockBlockTower.h"

s32 knockBlockTower_IsStarted = 0;
u32 knockBlockTower_TimeLeft = 329;
s32 knockBlockTower_IsResultSet = 0;
s32 knockBlockTower_IsResultMusic = 0;
u32 knockBlockTower_VoiceTimer = 0;
u32 knockBlockTower_LoseTimer = 0;
s32 knockBlockTower_EndStep = 0;
u32 knockBlockTower_EndTimer = 0;
s32 knockBlockTower_IsTimeUpScene = 0;

// Runs the start, the time, the result and the end.
void knockBlockTower_GameMain(omObjData *self) {
    omObjData *obj;
    f32 *work;
    s32 n;

    obj = *MgPlayerObjs;
    work = obj->data;
    MgPlayStatUpdate();
    switch (mgPlayStat) {
    case 0:
        if (WipeStatGet() == 0) {
            if (knockBlockTower_IsStarted == 0) {
                knockBlockTower_IsStarted = 1;
                PlayMusic(0x1E);
                GMesCreate(0);
            }
            if (GMesStatAllGet() == 0) {
                GMesCreate(8, 0x1E, 0xA0, 0x18);
                MgPlayStatGameSet();
            }
        }
        GMesTimerValueSet(knockBlockTower_TimeLeft / 30);
        break;
    case 1:
        if (knockBlockTower_TimeLeft != 0) {
            GMesTimerValueSet(knockBlockTower_TimeLeft / 30);
            knockBlockTower_TimeLeft--;
            break;
        }
        if (knockBlockTower_IsTimeUp == 0) {
            knockBlockTower_IsTimeUp = 1;
            HuAudSeqFadeOut(0x28);
        }
        if ((knockBlockTower_TowerRestCheck() != 0) && (knockBlockTower_IsTimeUpScene == 0)) {
            knockBlockTower_IsTimeUpScene = 1;
            GMesCreate(_CheckFlag(FLAG_ISLAND) ? 2 : 0x10);
            GMesTimerEnd();
            PlaySound(0x2B6);
            knockBlockTower_IsChestTaken = 1;
            knockBlockTower_ThiefObj->func_ptr = knockBlockTower_ThiefMain;
        }
        break;
    case 2:
        if (knockBlockTower_IsResultReady == 0) {
            break;
        }
        if (knockBlockTower_Result == 1) {
            obj = *MgPlayerObjs;
            if (obj->trans.y >= 0.0f) {
                if (work[0xE] != 1000.0f) {
                    break;
                }
            }
        }
        if (knockBlockTower_IsResultSet == 0) {
            knockBlockTower_IsResultSet = 1;
            switch (knockBlockTower_Result) {
            case 0:
                GwPlayer[((s8 *) work)[0x58]].coins_mg += 10;
                break;
            case 1:
                GwPlayer[((s8 *) work)[0x58]].coins_mg -= 5;
                break;
            case 2:
                GwPlayer[((s8 *) work)[0x58]].coins_mg -= 5;
                if (_CheckFlag(FLAG_ISLAND)) {
                    GMesCreate(2);
                } else {
                    GMesCreate(0xE);
                }
                GMesTimerEnd();
                break;
            }
        }
        if ((GMesStatAllGet() == 0) || (GMesStatAllGet() & 2)) {
            if (knockBlockTower_IsResultMusic == 0) {
                knockBlockTower_IsResultMusic = 1;
                if (_CheckFlag(FLAG_ISLAND) == 0) {
                    n = knockBlockTower_Result;
                    if (n < 3) {
                        if (n != 0) {
                            PlayMusic(0x34);
                        }
                    }
                }
            }
            if ((knockBlockTower_LoseTimer < 3) && (knockBlockTower_Result == 1)) {
                if (knockBlockTower_LoseTimer++ < 2) {
                    break;
                }
                work = obj->data;
                if (_CheckFlag(FLAG_ISLAND) == 0) {
                    MgPlayerMotionSet(obj, 0xE);
                    omAddObj(0xA, 0, 0, -1, knockBlockTower_WinCameraInit);
                    work[0xF] = CRot.y;
                    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx[0], 0.0f, work[0xF], 0.0f);
                }
            }
            if (_CheckFlag(FLAG_ISLAND) == 0) {
                switch (knockBlockTower_Result) {
                case 0:
                    if (knockBlockTower_VoiceTimer++ < 0x24) {
                        return;
                    }
                    HuAudFXPlayPlayerChecked(GwPlayer[knockBlockTower_PlayerNo].character + 0x451, 0);
                    break;
                case 1:
                    if (knockBlockTower_VoiceTimer++ < 0x12) {
                        return;
                    }
                    HuAudFXPlayPlayerChecked(GwPlayer[knockBlockTower_PlayerNo].character + 0x44A, 0);
                    break;
                case 2:
                    break;
                }
            }
            MgPlayStatExitSet();
        }
        break;
    case 3:
        switch (knockBlockTower_EndStep) {
        case 0:
            if (_CheckFlag(FLAG_ISLAND) == 0) {
                switch (knockBlockTower_Result) {
                case 0:
                    if (knockBlockTower_EndTimer++ < 0x39) {
                        return;
                    }
                    break;
                case 1:
                    if (knockBlockTower_EndTimer++ < 0x48) {
                        return;
                    }
                    break;
                case 2:
                    if (knockBlockTower_EndTimer++ < 0x5A) {
                        return;
                    }
                    break;
                }
            } else if (knockBlockTower_EndTimer++ < 0x14) {
                return;
            }
            if ((_CheckFlag(FLAG_ISLAND) == 0) || (GMesWait() != 1)) {
                InitFadeOut(0, 0x14);
                knockBlockTower_EndStep = 1;
            }
            break;
        case 1:
            if (WipeStatGet() == 0) {
                Hu3DBGColorSet(0, 0, 0);
                knockBlockTower_SkyKill();
                omOvlReturnEx(1);
            }
            break;
        }
        break;
    }
}

// Loads the stage.
void knockBlockTower_StageInit(omObjData *obj) {
    StageFloorData *floor;

    obj->model[0] = ModelRead(0x330001, 0x69D);
    obj->model[1] = ModelRead(0x170000, 0x699);
    obj->model[2] = ModelRead(0x170006, 0x699);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    floor = HuMemAllocTag(0x2C, 0x7918);
    obj->data = floor;
    memset(floor, 0, 0x2C);
    obj->func_ptr = knockBlockTower_GameMain;
    floor->kind = 1;
    MgFloorSlowdownSet(obj, 0.5f);
    floor->hitNo = 0;
}

// Loads the second part of the ground.
void knockBlockTower_FloorInit(omObjData *obj) {
    StageFloorData2 *floor;

    obj->model[0] = ModelRead(0x330002, 0x69D);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    floor = HuMemAllocTag(0x2C, 0x7918);
    obj->data = floor;
    memset(floor, 0, 0x2C);
    obj->func_ptr = NULL;
    floor->kind = 1;
    MgFloorSlowdownSet(obj, 0.5f);
    MgObjNoBounceSet(obj);
    floor->hitNo = 1;
}

// Loads a wood block.
void knockBlockTower_WoodInit(omObjData *obj) {
    BlockFloorData *floor;
    Block *block;
    s32 i;

    obj->model[0] = ModelRead(0x330000, 0xA99);
    floor = obj->data = HuMemAllocTag(0x2C, 0x7918);
    memset(floor, 0, 0x2C);
    obj->func_ptr = knockBlockTower_BlockMain;
    block = knockBlockTower_Blocks->next;
    i = 0;
    while (block->next != NULL) {
        if (block->obj == obj) {
            break;
        }
        block = block->next;
        i++;
    }
    if (*(s16 *) &block->kind == -1) {
        while (1) {
        }
    }
    obj->work[0] = i;
    obj->trans.x = obj->trans.z = 0.0f;
    obj->trans.y = block->baseY = i * 150.0f;
    floor->kind = 1;
    MgFloorSlowdownSet(obj, 0.5f);
    MgObjBoxWallSet(obj, 150.0f, 150.0f, -75.0f, -75.0f, 75.0f, 75.0f);
    MgObjNoBounceSet(obj);
    block->hitNo = i + 2;
    floor->hitNo = i + 2;
}

// Loads a Thwomp.
void knockBlockTower_ThwompInit(omObjData *obj) {
    BlockFloorData *floor;
    Block *block;
    s32 hitNo;
    s32 i;

    obj->model[0] = ModelRead(0x4F, 0xA99);
    obj->model[1] = ModelRead(0x10, 0xA99);
    floor = obj->data = HuMemAllocTag(0x2C, 0x7918);
    memset(floor, 0, 0x2C);
    obj->func_ptr = knockBlockTower_BlockMain;
    block = knockBlockTower_Blocks->next;
    i = 0;
    while (block->next != NULL) {
        if (block->obj == obj) {
            break;
        }
        block = block->next;
        i++;
    }
    if (block->kind == -1) {
        while (1) {
        }
    } else {
        obj->work[0] = i;
        obj->trans.x = obj->trans.z = 0.0f;
        block->baseY = i * 150.0f;
        obj->trans.y = block->baseY;
        MgObjBoxWallSet(obj, 150.0f, 150.0f, -75.0f, -75.0f, 75.0f, 75.0f);
        MgObjNoBounceSet(obj);
        floor->kind = 1;
        MgFloorSlowdownSet(obj, 0.5f);
        hitNo = i + 2;
        block->hitNo = hitNo;
        floor->hitNo = hitNo;
        return;
    }
}

// Puts the chest on the tower.
void knockBlockTower_ChestInit(omObjData *obj) {
    ChestData *work2;

    obj->data = HuMemAllocTag(0x6C, 0x7918);
    memset(obj->data, 0, 0x6C);
    work2 = obj->data;
    ((void (*)(s32, f32, f32, f32)) MgModelObjPosSet)((s32) knockBlockTower_ChestObj, 0.0f, knockBlockTower_TowerTopGet(), 0.0f);
    MgModelObjFloorSet((s32) knockBlockTower_ChestObj, knockBlockTower_TowerTopGet());
    work2->angle = 0;
    work2->speed = MgSpeedStop;
    work2->jumpTime = 0.0f;
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->func_ptr = knockBlockTower_ChestMain;
}

typedef struct HitPlayerData {
    /* 0x00 */ char unk_00[0x38];
    /* 0x38 */ f32 jumpTime;
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk_44[0x4];
    /* 0x48 */ f32 radius;
} HitPlayerData;

// When the time is over, something flies in from the right, takes the chest and throws the player away.
void knockBlockTower_ThiefMain(omObjData *obj) {
    Vec3f vec;
    f32 height;
    f32 goalX;
    f32 floorY;
    f32 scale;
    omObjData *chest;
    omObjData *player;
    HitPlayerData *work2;
    Vec3f *dir;

    dir = &vec;
    chest = knockBlockTower_ChestObj;
    player = *MgPlayerObjs;
    work2 = player->data;
    switch (obj->work[0]) {
    case 0:
        Hu3DModelAttrChange(obj->model[0], 4, 0);
        Hu3DModelAttrChange(obj->model[1], 4, 0);
        obj->trans.x = chest->trans.x + 920.0f + 50.0f;
        obj->trans.y = chest->trans.y + 0.0f;
        obj->trans.z = chest->trans.z;
        obj->work[0] = 1;
    case 1:
        obj->trans.x -= 40.0f;
        goalX = chest->trans.x + 50.0f;
        if (obj->trans.x <= goalX) {
            obj->trans.x = goalX;
            knockBlockTower_ThiefY = obj->trans.y;
            obj->work[0] = 2;
        }
        break;
    case 2:
        if (obj->trans.x < -900.0f) {
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            Hu3DModelAttrChange(obj->model[1], 4, 4);
            knockBlockTower_ObjBurstAll();
            knockBlockTower_IsResultReady = 1;
            knockBlockTower_Result = 1;
            MgPlayStatFinishSet();
            obj->func_ptr = NULL;
        } else {
            obj->trans.x -= 40.0f;
            obj->trans.y = (knockBlockTower_ThiefY + ((1.0 - cosdf(obj->work[1])) * 500.0));
            obj->work[1] += 8;
            chest->trans.x = obj->trans.x - 50.0f;
            chest->trans.y = obj->trans.y;
            chest->trans.z = obj->trans.z;
            Hu3DModelPosSet(chest->model[0], chest->trans.x, chest->trans.y, chest->trans.z);
        }
        break;
    }
    HuVecCopyXYZ(dir, obj->trans.x, obj->trans.y, obj->trans.z);
    dir->x -= player->trans.x;
    dir->y -= player->trans.y;
    dir->z -= player->trans.z;
    if (HuVecGetLength3F(dir) < (work2->radius + 40.0f)) {
        MgPlayerMotionSet(player, 0x1E);
        work2->angle = atan2df(dir->x, dir->z);
        work2->speed = -35.0f;
        work2->jumpTime = -1.6f;
    }
    floorY = 0.0f;
    if ((ABS(obj->trans.x) < 75.0f) && (ABS(obj->trans.z) < 75.0f)) {
        floorY = knockBlockTower_TowerTopGet();
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, floorY + 1.0f, obj->trans.z);
    height = obj->trans.y - floorY;
    if (height > 200.0f) {
        scale = 0.6f;
    } else {
        scale = 0.8f - (height / 2000.0001f);
    }
    Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
}

// Loads the model that takes the chest.
void knockBlockTower_ThiefInit(omObjData *obj) {
    obj->model[0] = LoadFormFile(0x6A, 0xA9D);
    obj->model[1] = ModelRead2(6, 0xA9D);
    knockBlockTower_ThiefObj = obj;
    obj->func_ptr = NULL;
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    obj->trans.x = obj->trans.z = obj->trans.y = 0.0f;
    obj->rot.y = 270.0f;
    obj->work[0] = 0;
    obj->work[1] = 0;
}

// Loads the model and motions of the player.
void knockBlockTower_PlayerLoad(omObjData *obj, s32 dir, s32 file, u16 no, s32 pos) {
    PlayerData *work2;
    s32 motion;
    u16 playerNo;

    MgShadowTypeSet(0);
    playerNo = no;
    MgPlayerCreate(obj, dir, file, playerNo, 0xA99, 0xA99);
    obj->model[3] = LoadFormFile(0x19, 0xA8D);
    obj->model[4] = LoadFormFile(0x1A, 0xA8D);
    obj->model[7] = LoadFormFile(0x1E, 0xA8D);
    obj->model[6] = LoadFormFile(0x1B, 0xA8D);
    MgObjSpriteModelAdd(obj, 0xA, 0x26, 0x1A8D, 8);
    work2 = obj->data;
    MgPlayerMotionRegisterData(obj, 0, dir, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, dir | 3, 1, 0);
    motion = dir | 4;
    MgPlayerMotionRegisterData(obj, 5, motion, 0, 0);
    MgPlayerMotionRegisterData(obj, 7, motion, 1, 0x22);
    MgPlayerMotionRegisterData(obj, 6, dir | 5, 1, 0x13);
    MgPlayerMotionRegisterData(obj, 0xD, dir | 0x38, 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0xE, dir | 0x3C, 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0x11, dir | 0x18, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x15, dir | 0x62, 0, 0);
    MgPlayerMotionRegisterData(obj, 3, dir | 0x60, 1, 0);
    MgPlayerMotionRegisterData(obj, 4, dir | 0x61, 1, 0);
    MgPlayerMotionRegisterData(obj, 0x1E, dir | 0x63, 1, 0);
    MgPlayerMotionRegisterData(obj, 0x20, dir | 0x67, 0, 0);
    MgPlayerHitFlagSet((s32) obj, 0, 2);
    MgPlayerHitFlagSet((s32) obj, 2, 2);
    MgPlayerHitFlagSet((s32) obj, 3, 2);
    MgPlayerHitFlagSet((s32) obj, 4, 2);
    MgPlayerHitFlagSet((s32) obj, 5, 2);
    MgPlayerHitFlagSet((s32) obj, 6, 2);
    MgPlayerHitFlagSet((s32) obj, 7, 2);
    obj->work[0] = no;
    obj->work[1] = 0;
    obj->work[2] = 0;
    knockBlockTower_ComInit(obj);
    obj->trans.x = *(f32 *) pos;
    obj->trans.y = ((f32 *) pos)[1];
    obj->trans.z = ((f32 *) pos)[2];
    knockBlockTower_ShadowSet(obj, 1.0f, 0.0f, 1);
    obj->func_ptr = knockBlockTower_PlayerMain;
    work2->port = GwPlayer[playerNo].port;
    work2->unk_52 = 0;
}

// Sets up the player beside the tower.
void knockBlockTower_PlayerInit(omObjData *obj) {
    Vec vec;
    Vec *pos;
    u8 charNo;

    pos = &vec;
    vec.x = -200.0f;
    vec.y = 0;
    vec.z = 0;
    charNo = GwPlayer[knockBlockTower_PlayerNo].character;
    knockBlockTower_PlayerLoad(obj, CharFileNoTbl[charNo].motionDir, CharFileNoTbl[charNo].model[0], knockBlockTower_PlayerNo, (s32) pos);
}
