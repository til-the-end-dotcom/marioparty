// Pedal Power: the stage, the machine with the bulb, the light and the glow.

#include "common.h"
#include "PedalPower.h"

extern omObjData *MgFloorObjs[];
void pedalPower_GlowInit(omObjData *arg0);

void pedalPower_StageInit(omObjData* arg0);
void pedalPower_MachineInit(omObjData* arg0);
void pedalPower_PillarInit(omObjData* arg0);
void pedalPower_FloorModelInit(omObjData* arg0);
// Creates the stage, the machine, the pillars and the floor models.
void pedalPower_StageCreate(void) {
    omObjData *stageObj;
    omObjData *pillarObj;
    s32 i;
    u16 no;
    u16 pillarNo;

    MgFloorObjNum = 0;
    MgStageObjSet(0);
    stageObj = omAddObj(1, 4, 0, -1, pedalPower_StageInit);
    no = MgFloorObjNum;
    MgFloorObjNum = no + 1;
    MgFloorObjs[no] = (s32) stageObj;
    omAddObj(1, 6, 0, -1, pedalPower_MachineInit);
    omAddObj(1, 1, 0, -1, pedalPower_GlowInit);
    for (i = 0; i < 3; i++) {
        pillarObj = omAddObj(1, 1, 0, -1, pedalPower_PillarInit);
        pillarNo = MgFloorObjNum;
        MgFloorObjNum = pillarNo + 1;
        MgFloorObjs[pillarNo] = (s32) pillarObj;
    }
    omAddObj(1, 1, 0, -1, pedalPower_FloorModelInit);
}

// Loads the models of the stage.
void pedalPower_StageInit(omObjData* obj) {
    unkGlobalStruct_02* work;

    obj->model[0] = ModelRead(0x1E0002, 0x99);
    obj->model[1] = ModelRead(0x1E0003, 0x99);
    obj->model[2] = ModelRead(0x14, 0x99);
    obj->model[3] = ModelRead(0x1E0008, 0x99);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->rot.x = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, obj->trans.y - 25.0f, obj->trans.z);
    work = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    obj->data = work;
    memset(work, 0, sizeof(unkGlobalStruct_02));
    work->unk_04 = 1;
    work->unk_05 = 0;
    obj->func_ptr = &pedalPower_Main;
}

// Loads the machine that the player drives. Its vertices and textures move later.
void pedalPower_MachineInit(omObjData* obj) {
    unkGlobalStruct_02* work;

    pedalPower_BeltModel = obj->model[3] = ModelRead(0x1E0004, 0x99);
    pedalPower_BikeModel = obj->model[2] = ModelRead(0x1E0006, 0x99);
    pedalPower_MachineModel = obj->model[0] = ModelRead(0x1E0000, 0x99);
    pedalPower_BulbModel = obj->model[1] = ModelRead(0x1E0001, 0x699);
    obj->model[4] = ModelRead(0x1E0009, 0x99);
    obj->model[5] = ModelRead(0x1E000A, 0x99);
    Hu3DMotionTimeSet(pedalPower_BikeModel, pedalPower_PedalMotTime);
    Hu3DMotionAttrChange(pedalPower_MachineModel, 2, 1);
    Hu3DMotionAttrChange(pedalPower_BikeModel, 2, 1);
    Hu3DModelVtxBufferCopy(pedalPower_BeltModel);
    HuTexSizeGet("15mt001_DEF", pedalPower_BeltTexSize);
    pedalPower_BeltScroll = 0.0f;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->rot.x = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[5], obj->trans.x, obj->trans.y, obj->trans.z + 100.0f);
    work = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    obj->data = work;
    memset(work, 0, sizeof(unkGlobalStruct_02));
    work->unk_04 = 1;
    work->unk_05 = 0;
    obj->func_ptr = &pedalPower_MachineMain;
}

extern u8 omAllPauseF;
extern u8 pedalPower_BulbAlpha;
extern s32 pedalPower_LightTime;
extern u8 pedalPower_MachineSeF;
extern s8 pedalPower_LightSeVol;
extern s8 pedalPower_PedalSeVol;
extern s16 pedalPower_LightSe;
extern s16 pedalPower_PedalSe;
extern HmfTexEntry *HuTexTbl;
f32 Hu3DMotionTimeGet(s16 modelId);
void Hu3DModelObjTexScrollSet(s16 arg0, f32 arg1, f32 arg2, u16 arg3, u16 arg4, char* arg5, u8 arg6);
void HuAudFXVolSet(s16 channel, s8 vol);
void HuAudFXPitchSet(s32 channel, s32 pitch);
s16 HuAudFXStopId(s16 seId);

// Speed of the machine and its sounds, the scrolling belt, and the light of the bulb.
void pedalPower_MachineMain(omObjData *obj) {
    HmfModel *machine = &HmfModelData[(s16) pedalPower_MachineModel];
    HmfModel *bike = &HmfModelData[(s16) pedalPower_BikeModel];
    HmfData *data;
    HmfTexEntry *entry;
    u32 *pixel;
    s32 i;
    s32 j;
    f32 x;
    f32 y;
    u8 color;

    pedalPower_PedalMotTime = Hu3DMotionTimeGet(pedalPower_BikeModel);
    switch (mgPlayStat) {
    case 0:
        Hu3DMotionAttrChange(pedalPower_BikeModel, 1, 1);
        Hu3DMotionAttrChange(pedalPower_MachineModel, 1, 1);
        Hu3DModelObjTexScrollSet(pedalPower_BeltModel, 0.0f, 0.0f, pedalPower_BeltTexSize[0], pedalPower_BeltTexSize[1], "15m_002b-1", 0);
        Hu3DModelObjTexScrollSet(pedalPower_BeltModel, 0.0f, 0.0f, pedalPower_BeltTexSize[0], pedalPower_BeltTexSize[1], "15m_002b-1_1", 0);
        Hu3DModelObjTexScrollSet(pedalPower_BeltModel, 0.0f, 0.0f, pedalPower_BeltTexSize[0], pedalPower_BeltTexSize[1], "15m_002b-1_2", 0);
        Hu3DModelObjTexScrollSet(pedalPower_BeltModel, 0.0f, 0.0f, pedalPower_BeltTexSize[0], pedalPower_BeltTexSize[1], "15m_002b-1_3", 0);
        break;
    case 1:
        Hu3DMotionAttrChange(pedalPower_BikeModel, 3, 2);
        Hu3DMotionAttrChange(pedalPower_MachineModel, 3, 2);
        if (pedalPower_MachineSeF == 0) {
            pedalPower_LightSe = PlaySound(558);
            pedalPower_PedalSe = PlaySound(556);
            pedalPower_MachineSeF = 1;
        }
        if (pedalPower_LightPower == 0 || omPauseChk() + omAllPauseF != 0) {
            pedalPower_LightSeVol = 0;
        } else {
            pedalPower_LightSeVol = pedalPower_LightPower * 120 / 70 + 32;
            if (pedalPower_LightSeVol > 120) {
                pedalPower_LightSeVol = 120;
            }
        }
        HuAudFXVolSet(pedalPower_LightSe, pedalPower_LightSeVol);
        switch (pedalPower_PedalSpeed) {
        case 0:
            pedalPower_BeltScroll = machine->motionSpeed = bike->motionSpeed = 0.0f;
            if (omPauseChk() + omAllPauseF == 0) {
                pedalPower_PedalSeVol -= 10;
            }
            if (pedalPower_PedalSeVol < 10) {
                pedalPower_PedalSeVol = 0;
            }
            if (omPauseChk() + omAllPauseF == 0) {
                HuAudFXVolSet(pedalPower_PedalSe, pedalPower_PedalSeVol);
            } else {
                HuAudFXVolSet(pedalPower_PedalSe, 0);
            }
            HuAudFXPitchSet(pedalPower_PedalSe, 0);
            break;
        case 1:
            machine->motionSpeed = bike->motionSpeed = 0.5f;
            pedalPower_BeltScroll += 1.0f;
            if (omPauseChk() + omAllPauseF == 0) {
                pedalPower_PedalSeVol += 10;
            }
            if (pedalPower_PedalSeVol > 100) {
                pedalPower_PedalSeVol = 100;
            }
            if (omPauseChk() + omAllPauseF == 0) {
                HuAudFXVolSet(pedalPower_PedalSe, pedalPower_PedalSeVol);
            } else {
                HuAudFXVolSet(pedalPower_PedalSe, 0);
            }
            HuAudFXPitchSet(pedalPower_PedalSe, 200);
            break;
        case 2:
            machine->motionSpeed = bike->motionSpeed = 1.0f;
            pedalPower_BeltScroll += 2.0f;
            if (omPauseChk() + omAllPauseF == 0) {
                pedalPower_PedalSeVol += 10;
            }
            if (pedalPower_PedalSeVol > 120) {
                pedalPower_PedalSeVol = 120;
            }
            if (omPauseChk() + omAllPauseF == 0) {
                HuAudFXVolSet(pedalPower_PedalSe, pedalPower_PedalSeVol);
            } else {
                HuAudFXVolSet(pedalPower_PedalSe, 0);
            }
            HuAudFXPitchSet(pedalPower_PedalSe, 400);
            break;
        case 3:
            machine->motionSpeed = bike->motionSpeed = 2.0f;
            pedalPower_BeltScroll += 4.0f;
            pedalPower_PedalSeVol = 127;
            if (omPauseChk() + omAllPauseF == 0) {
                HuAudFXVolSet(pedalPower_PedalSe, pedalPower_PedalSeVol);
            } else {
                HuAudFXVolSet(pedalPower_PedalSe, 0);
            }
            HuAudFXPitchSet(pedalPower_PedalSe, 600);
            break;
        }
        y = pedalPower_LightPower * 138.0f / 70.0f + -18.0f;
        x = 0.0f;
        HmfLightDirSet(3, x, y, x);
        Hu3DMotionAttrChange(pedalPower_BikeModel, 2, 2);
        Hu3DMotionAttrChange(pedalPower_MachineModel, 2, 2);
        omSetStatBit(obj, 0x20);
        if (omPauseChk() + omAllPauseF != 0) {
            pedalPower_BeltScroll = 0.0f;
        }
        Hu3DModelObjTexScrollSet(pedalPower_BeltModel, pedalPower_BeltScroll, 0.0f, pedalPower_BeltTexSize[0], pedalPower_BeltTexSize[1], "15m_002b-1", 0);
        Hu3DModelObjTexScrollSet(pedalPower_BeltModel, pedalPower_BeltScroll, 0.0f, pedalPower_BeltTexSize[0], pedalPower_BeltTexSize[1], "15m_002b-1_1", 0);
        Hu3DModelObjTexScrollSet(pedalPower_BeltModel, -pedalPower_BeltScroll, 0.0f, pedalPower_BeltTexSize[0], pedalPower_BeltTexSize[1], "15m_002b-1_2", 0);
        Hu3DModelObjTexScrollSet(pedalPower_BeltModel, -pedalPower_BeltScroll, 0.0f, pedalPower_BeltTexSize[0], pedalPower_BeltTexSize[1], "15m_002b-1_3", 0);
        break;
    case 2:
    case 3:
        if (pedalPower_Result == 1) {
            bike->motionSpeed = 1.0f;
            machine->motionSpeed = 1.0f;
            pedalPower_BeltScroll += 2.0f;
            omSetStatBit(obj, 0x20);
            if (omPauseChk() + omAllPauseF != 0) {
                pedalPower_BeltScroll = 0.0f;
            }
        } else {
            if (!(pedalPower_LightTime & 3) && pedalPower_LightPower > 0) {
                pedalPower_LightPower--;
            }
            y = pedalPower_LightPower * 138.0f / 70.0f + -18.0f;
            x = 0.0f;
            HmfLightDirSet(3, x, y, x);
            HuAudFXStopId(556);
            Hu3DMotionAttrChange(pedalPower_BikeModel, 2, 1);
            Hu3DMotionAttrChange(pedalPower_MachineModel, 2, 1);
            pedalPower_BeltScroll = 0.0f;
        }
        Hu3DModelObjTexScrollSet(pedalPower_BeltModel, pedalPower_BeltScroll, 0.0f, pedalPower_BeltTexSize[0], pedalPower_BeltTexSize[1], "15m_002b-1", 0);
        Hu3DModelObjTexScrollSet(pedalPower_BeltModel, pedalPower_BeltScroll, 0.0f, pedalPower_BeltTexSize[0], pedalPower_BeltTexSize[1], "15m_002b-1_1", 0);
        Hu3DModelObjTexScrollSet(pedalPower_BeltModel, -pedalPower_BeltScroll, 0.0f, pedalPower_BeltTexSize[0], pedalPower_BeltTexSize[1], "15m_002b-1_2", 0);
        Hu3DModelObjTexScrollSet(pedalPower_BeltModel, -pedalPower_BeltScroll, 0.0f, pedalPower_BeltTexSize[0], pedalPower_BeltTexSize[1], "15m_002b-1_3", 0);
        break;
    }
    data = HmfModelData[(s16) pedalPower_BulbModel].hmf;
    for (i = 0; i != 128; i++) {
        if (HuTexTbl[i].file == data) {
            entry = &HuTexTbl[i];
            pixel = (u32 *) entry->img;
            if (pedalPower_Result == 2) {
                if (pedalPower_BulbAlpha != 0) {
                    pedalPower_BulbAlpha--;
                }
            } else if (pedalPower_LightPower < 70) {
                pedalPower_BulbAlpha = pedalPower_LightPower * 3 + 45;
            } else {
                pedalPower_BulbAlpha = 255;
            }
            for (j = 0; j < entry->width * entry->height; j++) {
                *pixel = (*pixel >> 8 << 8) | pedalPower_BulbAlpha;
                pixel++;
            }
        }
    }
    color = pedalPower_LightPower * 255 / 70;
    HmfLightColorSet(2, color, color, color);
    HmfLightColorSet(3, color, color, color);
    color >>= 1;
    if (color < 240) {
        color += 16;
    } else {
        color = 128;
    }
    HmfLightColorSet(0, color, color, color);
    pedalPower_LightTime++;
}

typedef struct { s32 unk_00; s8 unk_04; s8 floorNo; char pad_06[0x26]; } GlowWork;
// Copy of the full glow texture.
extern u8 pedalPower_GlowTexture[];
void pedalPower_GlowMain(omObjData *arg0);

// Keeps a copy of the glow texture, which starts empty and is filled in GlowMain.
void pedalPower_GlowInit(omObjData *obj) {
    GlowWork *work;
    HmfData *hmf;
    HmfTexEntry *texture;
    u32 i;
    s32 j;

    obj->func_ptr = pedalPower_GlowMain;
    obj->model[0] = ModelRead(0x1E0005, 0x689);
    obj->trans.x = -405.0f;
    obj->trans.y = -350.0f;
    obj->trans.z = 125.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 2.0f;
    work = obj->data = HuMemAllocTag(0x2C, 0x7918);
    memset(work, 0, 0x2C);
    work->unk_04 = 1;
    work->floorNo = 0;
    hmf = HmfModelData[obj->model[0]].hmf;
    for (i = 0; i != 0x80; i++) {
        if (HuTexTbl[i].file == hmf) {
            texture = &HuTexTbl[i];
            for (j = 0; j < texture->width * texture->height * 2; j++) {
                pedalPower_GlowTexture[j] = texture->img[j];
            }
        }
    }
}

extern s32 pedalPower_GlowLevel;
extern s32 pedalPower_GlowTime;
extern u8 pedalPower_LightSeF;

// Makes the glow around the bulb stronger or weaker by writing into its texture.
void pedalPower_GlowMain(omObjData *obj) {
    s32 goal;
    s32 i;
    s32 j;
    s32 power;
    u8 base;
    u8 alpha;
    HmfData *hmf;
    HmfTexEntry *texture;

    if (pedalPower_LightPower == 70 && pedalPower_LightSeF == 0) {
        HuAudFXVolSet((s16) PlaySound(0x22D), 0x7F);
        pedalPower_LightSeF = 1;
    }
    power = pedalPower_LightPower;
    if (power >= 31) {
        goal = (power - 31) * 255 / 40;
    } else {
        goal = 0;
    }
    hmf = HmfModelData[obj->model[0]].hmf;
    for (i = 0; i != 128; i++) {
        if (HuTexTbl[i].file == hmf) {
            texture = &HuTexTbl[i];
            for (j = 0; j < texture->width * texture->height * 2; j++) {
                if (j & 1) {
                    alpha = texture->img[j];
                    base = pedalPower_GlowTime != 0 ? alpha : 0;
                    alpha = base;
                    if (pedalPower_LightPower >= 30 && pedalPower_PedalSpeed != 0.0f && alpha < pedalPower_GlowTexture[j] && pedalPower_GlowTexture[j] >= 255 - pedalPower_GlowLevel && alpha < pedalPower_GlowLevel) {
                        alpha = base + 2;
                    }
                    if (pedalPower_PedalSpeed == 0.0f || pedalPower_Result == 2) {
                        if (alpha >= 3) {
                            alpha -= 2;
                        } else {
                            alpha = 0;
                        }
                    }
                    texture->img[j] = alpha;
                }
            }
        }
    }
    if (pedalPower_LightPower > 30) {
        if (pedalPower_PedalSpeed != 0.0f) {
            if (pedalPower_GlowLevel < 254) {
                pedalPower_GlowLevel += 2;
            } else {
                pedalPower_GlowLevel = 255;
            }
        }
        if (goal < pedalPower_GlowLevel) {
            pedalPower_GlowLevel = goal;
        }
    }
    if (pedalPower_PedalSpeed == 0.0f) {
        if (pedalPower_GlowLevel >= 3) {
            pedalPower_GlowLevel -= 2;
        } else {
            pedalPower_GlowLevel = 0;
        }
        if (pedalPower_GlowLevel < goal) {
            pedalPower_GlowLevel = goal;
        }
    }
    pedalPower_GlowTime++;
}

// Loads one of the pillars around the stage.
void pedalPower_PillarInit(omObjData* obj) {
    unkGlobalStruct_02* work;

    obj->model[0]= ModelRead(0x190002, 0x99);
    obj->trans.x = pedalPower_PillarPosX[pedalPower_PillarNum];
    obj->trans.y = 0.0f;
    obj->trans.z = -50.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, -50.0f);
    work = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    obj->data = work;
    memset(work, 0, sizeof(unkGlobalStruct_02));
    work->unk_04 = 1;
    work->unk_05 = 0;
    obj->func_ptr = NULL;
    pedalPower_PillarNum += 1;
}

// Loads one more model of the floor.
void pedalPower_FloorModelInit(omObjData* obj) {
    unkGlobalStruct_02* work;

    obj->model[0]= ModelRead(0x1E000B, 0x99);
    obj->trans.x = -25.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 75.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, 75.0f);
    Hu3DModelScaleSet(obj->model[0], 2.5f, 1.0f, 1.0f);
    work = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    obj->data = work;
    memset(work, 0, sizeof(unkGlobalStruct_02));
    work->unk_04 = 1;
    work->unk_05 = 0;
    obj->func_ptr = NULL;
}
