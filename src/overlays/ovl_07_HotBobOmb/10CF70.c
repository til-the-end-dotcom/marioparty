// Hot Bob-omb: the stage, the players, the bomb and the camera flight at the start.
#include "common.h"
#include "HotBobOmb.h"

// The parts of the stage do nothing.
void hotBobOmb_StageMain(void) {
}

// Adds the parts of the stage.
void hotBobOmb_StageCreate(void) {
    omAddObj(1, 1, 0, -1, hotBobOmb_Stage0Init);
    omAddObj(1, 1, 0, -1, hotBobOmb_Stage1Init);
    omAddObj(1, 1, 0, -1, hotBobOmb_Stage2Init);
    omAddObj(1, 1, 0, -1, hotBobOmb_Stage3Init);
    omAddObj(1, 1, 0, -1, hotBobOmb_Stage4Init);
    omAddObj(1, 1, 0, -1, hotBobOmb_Stage5Init);
    omAddObj(1, 1, 0, -1, hotBobOmb_Stage6Init);
}

// Adds the four players and the bomb.
void hotBobOmb_PlayerCreate(void) {
    *hotBobOmb_PlayerObjs = omAddObj(2, 5, 7, -1, hotBobOmb_Player0Init);
    hotBobOmb_PlayerObjs[1] = omAddObj(2, 5, 7, -1, hotBobOmb_Player1Init);
    hotBobOmb_PlayerObjs[2] = omAddObj(2, 5, 7, -1, hotBobOmb_Player2Init);
    hotBobOmb_PlayerObjs[3] = omAddObj(2, 5, 7, -1, hotBobOmb_Player3Init);
    omAddObj(2, 6, 0xA, -1, hotBobOmb_BombInit);
}

// Loads a part of the stage and sets the area of the screen.
void hotBobOmb_Stage0Init(omObjData *obj) {
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = -100.0f;
    obj->scale.x = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.z = 1.0f;
    obj->model[0] = ModelRead(0x190000, 0x99);
    obj->func_ptr = hotBobOmb_StageMain;
}

// Loads a part of the stage.
void hotBobOmb_Stage1Init(omObjData *obj) {
    obj->model[0] = LoadFormFile(0x190001, 0x99);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = -100.0f;
    obj->scale.x = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.z = 1.0f;
    obj->func_ptr = hotBobOmb_StageMain;
}

// Loads a part of the stage. The next two use the same file at other places.
void hotBobOmb_Stage2Init(omObjData *obj) {
    obj->model[0] = LoadFormFile(0x190002, 0x99);
    obj->trans.x = -50.0f;
    obj->trans.z = -50.0f;
    obj->func_ptr = hotBobOmb_StageMain;
}

// Loads a part of the stage.
void hotBobOmb_Stage3Init(omObjData *obj) {
    obj->model[0] = LoadFormFile(0x190002, 0x99);
    obj->trans.x = 50.0f;
    obj->trans.z = -200.0f;
    obj->func_ptr = hotBobOmb_StageMain;
}

// Loads a part of the stage.
void hotBobOmb_Stage4Init(omObjData *obj) {
    obj->model[0] = LoadFormFile(0x190002, 0x99);
    obj->trans.x = -900.0f;
    obj->trans.z = 0.0f;
    obj->func_ptr = hotBobOmb_StageMain;
}

// Loads a part of the stage.
void hotBobOmb_Stage5Init(omObjData *obj) {
    obj->model[0] = LoadFormFile(0x190003, 0x99);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = -100.0f;
    obj->scale.x = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.z = 1.0f;
    obj->func_ptr = hotBobOmb_StageMain;
}

// Loads a part of the stage.
void hotBobOmb_Stage6Init(omObjData *obj) {
    obj->model[0] = LoadFormFile(0x190004, 0x99);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = -100.0f;
    obj->scale.x = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.z = 1.0f;
    obj->func_ptr = hotBobOmb_StageMain;
}

// Calls PlayerInit for the first player.
void hotBobOmb_Player0Init(omObjData *obj) {
    hotBobOmb_PlayerInit(obj, 0);
}

// Calls PlayerInit for the second player.
void hotBobOmb_Player1Init(omObjData *obj) {
    hotBobOmb_PlayerInit(obj, 1);
}

// Calls PlayerInit for the third player.
void hotBobOmb_Player2Init(omObjData *obj) {
    hotBobOmb_PlayerInit(obj, 2);
}

// Calls PlayerInit for the fourth player.
void hotBobOmb_Player3Init(omObjData *obj) {
    hotBobOmb_PlayerInit(obj, 3);
}

// Loads the model and motions of a player. The place depends on the character, so that the bomb fits the hands.
void hotBobOmb_PlayerInit(omObjData *obj, s32 playerNo) {
    typedef struct { s32 word[9]; } Rec;
    s32 file;

    file = CharFileNoTbl[(s8) GwPlayer[playerNo].character].motionDir;
    obj->model[0] = LoadFormFile(file | CharFileNoTbl[(s8) GwPlayer[playerNo].character].model[0], 0x699);
    obj->model[1] = ModelRead2(6, 0x699);
    MotionRead(obj, 1, file | 0x46);
    MotionRead(obj, 2, file | 0x6D);
    MotionRead(obj, 3, file | 0x5E);
    MotionRead(obj, 4, file);
    MotionRead(obj, 0, file | 0x2F);
    if (!(rand8() & 1)) {
        MotionRead(obj, 5, file | 0xF);
        MotionRead(obj, 7, file | 0x10);
    } else {
        MotionRead(obj, 5, file | 0x38);
        MotionRead(obj, 7, file | 0x3C);
    }
    switch ((u32) file >> 16) {
    case 5:
        ((Rec *) hotBobOmb_PlayerPlaces)[playerNo] = ((Rec *) hotBobOmb_PlacesDK)[playerNo];
        break;
    case 3:
        ((Rec *) hotBobOmb_PlayerPlaces)[playerNo] = ((Rec *) hotBobOmb_PlacesYoshi)[playerNo];
        break;
    case 4:
        ((Rec *) hotBobOmb_PlayerPlaces)[playerNo] = ((Rec *) hotBobOmb_PlacesWario)[playerNo];
        break;
    case 2:
        ((Rec *) hotBobOmb_PlayerPlaces)[playerNo] = ((Rec *) hotBobOmb_PlacesLuigi)[playerNo];
        break;
    case 1:
        ((Rec *) hotBobOmb_PlayerPlaces)[playerNo] = ((Rec *) hotBobOmb_PlacesMario)[playerNo];
        break;
    case 6:
        ((Rec *) hotBobOmb_PlayerPlaces)[playerNo] = ((Rec *) hotBobOmb_PlacesPeach)[playerNo];
        break;
    }
    obj->scale.x = hotBobOmb_PlayerPlaces[playerNo].scale;
    obj->scale.y = hotBobOmb_PlayerPlaces[playerNo].scale;
    obj->scale.z = hotBobOmb_PlayerPlaces[playerNo].scale;
    obj->trans.x = hotBobOmb_PlayerPlaces[playerNo].posX;
    obj->trans.y = 0.0f;
    obj->trans.z = hotBobOmb_PlayerPlaces[playerNo].posZ;
    obj->rot.y = hotBobOmb_PlayerPlaces[playerNo].rotY;
    obj->data = &hotBobOmb_PlayerPlaces[playerNo];
    hotBobOmb_PlayerWork[playerNo].obj = (s32) obj;
    hotBobOmb_PlayerWork[playerNo].isOut = 0;
    hotBobOmb_PlayerWork[playerNo].motionTime = 0.0f;
    Hu3DMotionCopy(obj->model[0], obj->motion[2]);
    Hu3DMotionTimeSet(obj->model[0], 16.0f);
    Hu3DMotionAttrChange(obj->model[0], 1, 1);
    obj->func_ptr = hotBobOmb_PlayerMain;
}

// Runs a player every frame and chooses the motion: holds, throws, catches or was hit.
void hotBobOmb_PlayerMain(omObjData *obj) {
    BombPlayerWork *work;
    s32 playerNo;
    HmfModel *model;

    playerNo = ((BombPlayer *) obj->data)->playerNo;
    work = &hotBobOmb_PlayerWork[playerNo];
    if (hotBobOmb_Thrower == playerNo) {
        hotBobOmb_PlayerPad(playerNo);
        if ((hotBobOmb_BombState == 0) && (hotBobOmb_BombY < 680.0f) && (work->motionTime == 0.0f)) {
            work->motionTime = 0.0f;
            Hu3DMotionCopy(obj->model[0], obj->motion[2]);
            Hu3DMotionTimeSet(obj->model[0], 15.0f);
            Hu3DMotionAttrChange(obj->model[0], 4, 4);
        } else if ((hotBobOmb_FuseTimer <= 0) && (hotBobOmb_Thrower == hotBobOmb_Receiver) && (hotBobOmb_BombState == 3)) {
            if (hotBobOmb_PlayerWork[playerNo].isOut == 0) {
                hotBobOmb_PlayerWork[playerNo].isOut = 1;
                work->motionTime = 0.0f;
                Hu3DMotionCopy(obj->model[0], obj->motion[0]);
                Hu3DMotionAttrChange(obj->model[0], 4, 0);
            }
        } else if ((D_800FA8D0_HotBobOmb != 2) && (hotBobOmb_FlyTimer == (18 - hotBobOmb_Level))) {
            hotBobOmb_ThrowSoundPlayer = playerNo;
            hotBobOmb_ThrowSoundTimer = 10;
            if (hotBobOmb_ThrowDir == 0) {
                work->motionTime = 0.0f;
                Hu3DMotionCopy(obj->model[0], obj->motion[1]);
            } else if (hotBobOmb_ThrowDir == 1) {
                work->motionTime = 0.0f;
                Hu3DMotionCopy(obj->model[0], obj->motion[3]);
            } else {
                work->motionTime = 0.0f;
                Hu3DMotionCopy(obj->model[0], obj->motion[2]);
            }
            Hu3DMotionAttrChange(obj->model[0], 4, 0);
        }
    } else if (hotBobOmb_Receiver == playerNo) {
        if (hotBobOmb_FlyTimer == (17 - hotBobOmb_Level)) {
            if (hotBobOmb_ThrowDir == 0) {
                work->motionTime = 0.0f;
                Hu3DMotionCopy(obj->model[0], obj->motion[3]);
            } else if (hotBobOmb_ThrowDir == 1) {
                work->motionTime = 0.0f;
                Hu3DMotionCopy(obj->model[0], obj->motion[1]);
            } else {
                work->motionTime = 0.0f;
                Hu3DMotionCopy(obj->model[0], obj->motion[2]);
            }
            hotBobOmb_ThrowSound = (s16) PlaySound(0x206);
            hotBobOmb_SoundPan = hotBobOmb_SoundPans[playerNo];
            HuSndSePanSet(hotBobOmb_ThrowSound, hotBobOmb_SoundPan);
            HuSndSePanSet(hotBobOmb_FuseSound, hotBobOmb_SoundPan);
            model = &HmfModelData[obj->model[0]];
            Hu3DMotionTimeSet(obj->model[0], Hu3DMotionData[model->motionNo].length - 1);
            Hu3DMotionAttrChange(obj->model[0], 4, 4);
        }
    } else if ((hotBobOmb_FuseTimer <= 0) && (hotBobOmb_Thrower == hotBobOmb_Receiver) && (hotBobOmb_BombState == 3)) {
        if (hotBobOmb_PlayerWork[playerNo].isOut == 0) {
            hotBobOmb_PlayerWork[playerNo].isOut = 1;
            work->motionTime = 0.0f;
        }
    } else if (work->motionTime > 1.0f) {
        Hu3DMotionCopy(obj->model[0], obj->motion[4]);
        work->motionTime = 0.0f;
    }
    if ((hotBobOmb_FuseTimer > 0) || (hotBobOmb_Thrower != hotBobOmb_Receiver)) {
        if (work->motionTime > 1.0f) {
            work->motionTime = 0.0f;
        } else {
            work->motionTime += 0.033333335f;
        }
    }
    if (hotBobOmb_ThrowSoundPlayer == playerNo) {
        if (--hotBobOmb_ThrowSoundTimer == 0) {
            hotBobOmb_ThrowSound = (s16) PlaySound(0x204);
            hotBobOmb_SoundPan = hotBobOmb_SoundPans[playerNo];
            HuSndSePanSet(hotBobOmb_ThrowSound, hotBobOmb_SoundPan);
            HuSndSePanSet(hotBobOmb_FuseSound, hotBobOmb_SoundPan);
            hotBobOmb_ThrowSoundPlayer = -1;
        }
    }
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 1.0f, obj->trans.z);
}

// Moves the models of the bomb and plays the motion of all but the last. frame is not used.
void hotBobOmb_BombModelsUpdate(omObjData *obj, s32 frame) {
    HmfModel *model;
    s32 i;

    for (i = 0; i < BOMB_MODEL_NUM - 1; i++) {
        model = &HmfModelData[obj->model[i]];
        if (++hotBobOmb_BombMotionTime >= Hu3DMotionData[model->motionNo].length * 2) {
            hotBobOmb_BombMotionTime = 0;
        }
        model->motionTime = hotBobOmb_BombMotionTime / 2;
        Hu3DModelScaleSet(obj->model[i], obj->scale.x, obj->scale.y, obj->scale.z);
        Hu3DModelRotSet(obj->model[i], obj->rot.x, obj->rot.y, obj->rot.z);
        Hu3DModelPosSet(obj->model[i], obj->trans.x, obj->trans.y, obj->trans.z);
    }
    Hu3DModelScaleSet(obj->model[BOMB_MODEL_NUM - 1], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelRotSet(obj->model[BOMB_MODEL_NUM - 1], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[BOMB_MODEL_NUM - 1], obj->trans.x, obj->trans.y, obj->trans.z);
}

// Loads the bomb. It has five models, from black to red, and only one of them is shown.
void hotBobOmb_BombInit(omObjData *obj) {
    void *data;
    u16 modelNo;
    s32 i;

    hotBobOmb_BombModels[0] = obj->model[0] = LoadFormFile(0x190006, 0x68D);
    hotBobOmb_BombModels[1] = obj->model[1] = LoadFormFile(0x190006, 0x68D);
    hotBobOmb_BombModels[2] = obj->model[2] = LoadFormFile(0x190006, 0x68D);
    hotBobOmb_BombModels[3] = obj->model[3] = LoadFormFile(0x190006, 0x68D);
    hotBobOmb_BombModels[4] = obj->model[4] = LoadFormFile(0x190006, 0x28D);
    obj->model[5] = ModelRead2(6, 0x699);
    modelNo = obj->model[0];
    data = DataRead(0x190009);
    hotBobOmb_BombAnims[0] = HmfAnimCreate(HmfModelData[modelNo].hmf, data, 0, (s8 *) "maru_DEF");
    HmfAnimFlagSet(hotBobOmb_BombAnims[0], 1, 1);
    HuMemDirectFree(data);
    Hu3DModelRemakeStatic(modelNo);
    modelNo = obj->model[1];
    data = DataRead(0x19000A);
    hotBobOmb_BombAnims[1] = HmfAnimCreate(HmfModelData[modelNo].hmf, data, 0, (s8 *) "maru_DEF");
    HmfAnimFlagSet(hotBobOmb_BombAnims[1], 1, 1);
    HuMemDirectFree(data);
    Hu3DModelRemakeStatic(modelNo);
    modelNo = obj->model[2];
    data = DataRead(0x19000B);
    hotBobOmb_BombAnims[2] = HmfAnimCreate(HmfModelData[modelNo].hmf, data, 0, (s8 *) "maru_DEF");
    HmfAnimFlagSet(hotBobOmb_BombAnims[2], 1, 1);
    HuMemDirectFree(data);
    Hu3DModelRemakeStatic(modelNo);
    modelNo = obj->model[3];
    data = DataRead(0x19000C);
    hotBobOmb_BombAnims[3] = HmfAnimCreate(HmfModelData[modelNo].hmf, data, 0, (s8 *) "maru_DEF");
    HmfAnimFlagSet(hotBobOmb_BombAnims[3], 1, 1);
    HuMemDirectFree(data);
    Hu3DModelRemakeStatic(modelNo);
    modelNo = obj->model[4];
    data = DataRead(0x19000D);
    hotBobOmb_BombAnims[4] = HmfAnimCreate(HmfModelData[modelNo].hmf, data, 0, (s8 *) "maru_DEF");
    HmfAnimFlagSet(hotBobOmb_BombAnims[4], 1, 1);
    HuMemDirectFree(data);
    Hu3DModelRemakeStatic(modelNo);
    D_800FA89A_HotBobOmb = hotBobOmb_BombAnims[0];
    for (i = 0; i < 5; i++) {
        modelNo = obj->model[i];
        data = DataRead(0x19000E);
        hotBobOmb_SparkAnims[i] = HmfAnimCreate(HmfModelData[modelNo].hmf, data, 0, (s8 *) "spark0_DEF");
        HmfAnimFlagSet(hotBobOmb_SparkAnims[i], 1, 1);
        Hu3DModelRemakeStatic(modelNo);
        Hu3DModelDynamicFree(modelNo);
        HuMemDirectFree(data);
    }
    Hu3DModelAttrChange(hotBobOmb_BombModels[0], 4, 0);
    Hu3DModelAttrChange(hotBobOmb_BombModels[1], 4, 4);
    Hu3DModelAttrChange(hotBobOmb_BombModels[2], 4, 4);
    Hu3DModelAttrChange(hotBobOmb_BombModels[3], 4, 4);
    Hu3DModelAttrChange(hotBobOmb_BombModels[4], 4, 4);
    MotionRead(obj, 7, 0x190007);
    Hu3DMotionCopy(obj->model[0], obj->motion[7]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    Hu3DMotionCopy(obj->model[1], obj->motion[7]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DMotionCopy(obj->model[2], obj->motion[7]);
    Hu3DMotionAttrChange(obj->model[2], 2, 2);
    Hu3DMotionCopy(obj->model[3], obj->motion[7]);
    Hu3DMotionAttrChange(obj->model[3], 2, 2);
    Hu3DMotionCopy(obj->model[4], obj->motion[7]);
    Hu3DMotionAttrChange(obj->model[4], 2, 2);
    hotBobOmb_BombObj = obj;
    obj->func_ptr = hotBobOmb_BombMain;
    MgHitEffInit();
}

// Runs the bomb every frame: it falls to the first player, flies and swells, then explodes.
void hotBobOmb_BombMain(omObjData *obj) {
    f32 tbl[60] = { 1.0f, 1.0f, 0.3f, 0.5f, 0.0f, 0.2f, 0.4f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.2f, 0.4f, 0.6f, 0.8f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
    f32 rate;
    f32 y;
    s32 i;
    s32 j;
    s32 no;
    s32 unused[2];

    rate = (18.0f - hotBobOmb_FlyTimer - 5.0f) / 13.0f;
    switch (hotBobOmb_BombState) {
    case 0:
        for (i = 0; i < 5; i++) {
            HmfAnimFlagSet(hotBobOmb_SparkAnims[i], 1, 0);
        }
        obj->trans.y = hotBobOmb_BombY;
        obj->trans.x = hotBobOmb_PlayerPlaces[hotBobOmb_Thrower].bombX * (1.0f - rate) + rate * hotBobOmb_PlayerPlaces[hotBobOmb_Receiver].bombX;
            obj->trans.z = hotBobOmb_PlayerPlaces[hotBobOmb_Thrower].bombZ * (1.0f - rate) + rate * hotBobOmb_PlayerPlaces[hotBobOmb_Receiver].bombZ;
        if (!(hotBobOmb_BombY > 30.0f)) {
            obj->trans.y = 30.0f;
            hotBobOmb_BombState = 1;
            hotBobOmb_BombY = 30.0f;
        }
        hotBobOmb_SwellAngle += 0.030000001f;
        break;
    case 1:
        for (i = 0; i < 5; i++) {
            HmfAnimFlagSet(hotBobOmb_BombAnims[i], 1, 0);
            HmfAnimFlagSet(hotBobOmb_SparkAnims[i], 1, 0);
        }
        for (j = 0; j < 4; j++) {
            no = hotBobOmb_CatchTimers[j];
            if (no > 0) {
                break;
            }
        }
        if (no > 0 && D_800FA8D0_HotBobOmb == 2) {
            obj->trans.y = sinf(rate * 3.1415f) * 30.0f + (hotBobOmb_PlayerPlaces[hotBobOmb_Thrower].bombY + 30.0f) * tbl[55 - no];
        } else if (rate < 0.0f) {
            obj->trans.y = sinf(rate * 3.1415f) * 30.0f + hotBobOmb_PlayerPlaces[hotBobOmb_Thrower].bombY;
            if (hotBobOmb_SoundPans[hotBobOmb_Thrower] > hotBobOmb_SoundPans[hotBobOmb_Receiver]) {
                hotBobOmb_SoundPanSpeed = -((hotBobOmb_SoundPans[hotBobOmb_Thrower] - hotBobOmb_SoundPans[hotBobOmb_Receiver]) / 30);
            } else {
                hotBobOmb_SoundPanSpeed = (hotBobOmb_SoundPans[hotBobOmb_Thrower] - hotBobOmb_SoundPans[hotBobOmb_Receiver]) / 30;
            }
        } else {
            obj->trans.y = sinf(rate * 3.1415f) * 200.0f * ((5.0f - hotBobOmb_Level) / 5.0f) + 40.0f + hotBobOmb_PlayerPlaces[hotBobOmb_Thrower].bombY;
            obj->trans.x = hotBobOmb_PlayerPlaces[hotBobOmb_Thrower].bombX * (1.0f - rate) + rate * hotBobOmb_PlayerPlaces[hotBobOmb_Receiver].bombX;
            obj->trans.z = hotBobOmb_PlayerPlaces[hotBobOmb_Thrower].bombZ * (1.0f - rate) + rate * hotBobOmb_PlayerPlaces[hotBobOmb_Receiver].bombZ;
            hotBobOmb_SoundPan += hotBobOmb_SoundPanSpeed;
            HuSndSePanSet(hotBobOmb_ThrowSound, hotBobOmb_SoundPan);
            HuSndSePanSet(hotBobOmb_FuseSound, hotBobOmb_SoundPan);
        }
        if (hotBobOmb_FuseTimer <= 0 && hotBobOmb_Thrower == hotBobOmb_Receiver) {
            hotBobOmb_BombState = 2;
        }
        if (hotBobOmb_SwellCount == 0) {
            i = hotBobOmb_ColorTimer++;
            if (i % 3 == 0) {
                i /= 3;
                if ((i != 0) & (i < 5)) {
                    Hu3DModelAttrChange(hotBobOmb_BombModels[i], 4, 0);
                    Hu3DModelAttrChange(hotBobOmb_BombModelsPrev[i], 4, 4);
                }
            }
            i = hotBobOmb_FuseSoundNo;
            while (i < 16 && hotBobOmb_FuseTime - hotBobOmb_FuseTimer > i * hotBobOmb_FuseSoundStep) {
                i++;
            }
            if (hotBobOmb_FuseTimer <= hotBobOmb_FuseSoundStep) {
                i = 15;
            }
            omVibrate(hotBobOmb_Thrower, 5, 0, 5);
            hotBobOmb_FuseSound = (s16) PlaySound((s16) hotBobOmb_FuseSounds[i]);
            hotBobOmb_FuseSoundNo = i + 1;
            if (hotBobOmb_FuseTimer < 450) {
                f32 f = (450 - hotBobOmb_FuseTimer) / 450.0f + 0.1f;

                hotBobOmb_SwellHeight = f;
            } else {
                hotBobOmb_SwellHeight = 0.1f;
            }
            hotBobOmb_SwellCount++;
        }
        y = sinf(2.0 * (hotBobOmb_SwellAngle * 3.1415)) * hotBobOmb_SwellHeight / hotBobOmb_SwellCount;
        if (y < 0.0f) {
            y = -y;
        }
        obj->scale.x = obj->scale.y = obj->scale.z = y + 1.0f;
        hotBobOmb_SwellTimer++;
        if (obj->scale.x > hotBobOmb_LastScale) {
            if (hotBobOmb_SwellDir == -1) {
                hotBobOmb_SwellCount++;
                if (hotBobOmb_SwellState == hotBobOmb_SwellDir) {
                    if (hotBobOmb_SwellTimer > 40) {
                        hotBobOmb_SwellTimer = 0;
                        hotBobOmb_SwellCount = 0;
                        hotBobOmb_SwellState = 0;
                    }
                } else if (hotBobOmb_SwellCount >= 4) {
                    hotBobOmb_SwellTimer = 0;
                    hotBobOmb_SwellCount = 0;
                }
            }
            hotBobOmb_SwellDir = 1;
        } else {
            hotBobOmb_SwellDir = -1;
        }
        hotBobOmb_LastScale = obj->scale.x;
        hotBobOmb_SwellAngle = 0.6f / (20 - hotBobOmb_SwellCount * 2) + hotBobOmb_SwellAngle;
        break;
    case 2:
        for (i = 0; i < 5; i++) {
            HmfAnimFlagSet(hotBobOmb_BombAnims[i], 1, 1);
            HmfAnimFlagSet(hotBobOmb_SparkAnims[i], 1, 1);
        }
        if (obj->scale.x < 3.4 && obj->scale.y < 3.4 && obj->scale.z < 3.4) {
            s32 rx, ry, rz;

            PlaySound(0x208);
            rx = hotBobOmb_RandGet();
            obj->scale.x = obj->scale.x * obj->scale.x / (rx % 2 + 17) + obj->scale.x;
            ry = hotBobOmb_RandGet();
            obj->scale.y = obj->scale.y * obj->scale.y / (ry % 2 + 17) + obj->scale.y;
            rz = hotBobOmb_RandGet();
            obj->scale.z = obj->scale.z * obj->scale.z / (rz % 2 + 17) + obj->scale.z;
        } else {
            PlaySound(0x20A);
            HuAudSeqFadeOut(0x28);
            omVibrate(hotBobOmb_Thrower, 2, 2, 20);
            MgHitEffStart(2, obj->trans.x, obj->trans.y, obj->trans.z);
            hotBobOmb_BombState = 3;
        }
        break;
    case 3:
        if (hotBobOmb_ExplodeTimer < 28) {
            hotBobOmb_ExplodeTimer += 2;
        }
        obj->trans.x = 10000.0f;
        obj->trans.y = 10000.0f;
        obj->trans.z = 10000.0f;
        break;
    }
    Hu3DModelScaleSet(obj->model[5], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelRotSet(obj->model[5], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelPosSet(obj->model[5], obj->trans.x, 1.0f, obj->trans.z);
    obj->rot.x = obj->rot.z = 0.0f;
    hotBobOmb_BombModelsUpdate(obj, hotBobOmb_BombFrame);
    if (++hotBobOmb_BombFrame >= 4) {
        hotBobOmb_BombFrame = 0;
    }
}

// Starts the camera flight. The bomb falls in front of the camera.
void hotBobOmb_CameraPathInit(void) {
    s32 i;

    hotBobOmb_CameraPathTime = 0.0f;
    hotBobOmb_CameraStart = hotBobOmb_CameraPath;
    D_800FA3A4_HotBobOmb = 0;
    i = 0;
    hotBobOmb_CameraPathTime = 0.0f;
    while (hotBobOmb_CameraPath[i].centerY > 0.0f) {
        hotBobOmb_CameraPathTime += hotBobOmb_CameraPath[0].time;
        i++;
    }
    hotBobOmb_BombState = 0;
    hotBobOmb_BombY = hotBobOmb_CameraPath[0].centerY;
}

// Moves the camera and the falling bomb. Returns 1 when the flight has ended.
s32 hotBobOmb_CameraPathMain(void) {
    CameraView view;
    CameraPathStep *step;
    s16 isEnd;
    u8 event;

    hotBobOmb_CameraPathGet(hotBobOmb_CameraRate, hotBobOmb_CameraStep, &view);
    CZoom = view.zoom;
    CRot.x = view.rotX;
    CRot.y = view.rotY;
    CRot.z = view.rotZ;
    Center.x = view.centerX;
    Center.y = view.centerY;
    Center.z = view.centerZ;
    hotBobOmb_BombY = view.centerY - 30.0f;
    hotBobOmb_CameraRate += 1.0f / hotBobOmb_CameraStep->time;
    event = hotBobOmb_CameraStep->event;
    switch (event) {
    case 2:
        break;
    case 1:
        GMesCreate(0);
        hotBobOmb_CameraStep->event++;
        break;
    case 3:
        if (hotBobOmb_StartSoundNo == 0) {
            PlaySound(0x20C);
            hotBobOmb_StartSoundNo++;
        }
        break;
    case 4:
        if (hotBobOmb_StartSoundNo == 1) {
            PlaySound(0x20E);
            HuSndMusPlay(0x1E);
            hotBobOmb_StartSoundNo++;
        }
        break;
    }
    isEnd = 0;
    if (hotBobOmb_CameraRate >= 1.0f) {
        hotBobOmb_CameraRate = 0.0f;
        step = hotBobOmb_CameraStep;
        hotBobOmb_CameraStep = step + 1;
        hotBobOmb_CameraStepNo++;
        if (!(step[2].zoom <= 0.0f)) {
            return 0;
        }
        hotBobOmb_CameraStep = hotBobOmb_CameraPath;
        hotBobOmb_CameraStepNo = 0;
        espKill(((u16 *) &hotBobOmb_BombAnims)[5]);
        isEnd = 1;
        return isEnd;
    } else {
        return isEnd;
    }
}

// Puts the camera at the start of its flight.
void hotBobOmb_CameraInit(void) {
    omCameraInit(1);
    CZoom = hotBobOmb_CameraStart->zoom;
    CRot.x = hotBobOmb_CameraStart->rotX;
    CRot.y = hotBobOmb_CameraStart->rotY;
    CRot.z = hotBobOmb_CameraStart->rotZ;
    Center.x = hotBobOmb_CameraStart->centerX;
    Center.y = hotBobOmb_CameraStart->centerY;
    Center.z = hotBobOmb_CameraStart->centerZ;
    Hu3DCamSetPerspective(0, 33.0f, 80.0f, 4000.0f);
}

// Calculates a point of the camera flight, a curve through three steps. rate runs from 0 to 1.
void hotBobOmb_CameraPathGet(f32 rate, CameraPathStep *step, CameraView *view) {
    f32 weight2;
    f32 weight0;
    f32 weight1;

    weight0 = ((1.0f - rate) * (1.0f - rate)) / 2.0f;
    weight1 = ((1.0f - rate) * rate) + 0.5f;
    weight2 = (rate * rate) / 2.0f;
    if (step[2].zoom < 0.0f) {
        view->zoom = (weight0 * step->zoom) + (weight1 * step[1].zoom) + (weight2 * step[1].zoom);
        view->rotX = (weight0 * step->rotX) + (weight1 * step[1].rotX) + (weight2 * step[1].rotX);
        view->rotY = (weight0 * step->rotY) + (weight1 * step[1].rotY) + (weight2 * step[1].rotY);
        view->rotZ = (weight0 * step->rotZ) + (weight1 * step[1].rotZ) + (weight2 * step[1].rotZ);
        view->centerX = (weight0 * step->centerX) + (weight1 * step[1].centerX) + (weight2 * step[1].centerX);
        view->centerY = (weight0 * step->centerY) + (weight1 * step[1].centerY) + (weight2 * step[1].centerY);
        view->centerZ = (weight0 * step->centerZ) + (weight1 * step[1].centerZ) + (weight2 * step[1].centerZ);
        return;
    }
    view->zoom = (weight0 * step->zoom) + (weight1 * step[1].zoom) + (weight2 * step[2].zoom);
    view->rotX = (weight0 * step->rotX) + (weight1 * step[1].rotX) + (weight2 * step[2].rotX);
    view->rotY = (weight0 * step->rotY) + (weight1 * step[1].rotY) + (weight2 * step[2].rotY);
    view->rotZ = (weight0 * step->rotZ) + (weight1 * step[1].rotZ) + (weight2 * step[2].rotZ);
    view->centerX = (weight0 * step->centerX) + (weight1 * step[1].centerX) + (weight2 * step[2].centerX);
    view->centerY = (weight0 * step->centerY) + (weight1 * step[1].centerY) + (weight2 * step[2].centerY);
    view->centerZ = (weight0 * step->centerZ) + (weight1 * step[1].centerZ) + (weight2 * step[2].centerZ);
}
