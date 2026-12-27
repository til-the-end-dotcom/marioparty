// Chance Time: the ground.
#include "ChanceTime.h"

// Lets the player leave the place under the wheels when all of them were hit.
void chanceTime_StageMain(omObjData* obj) {
    if (chanceTime_IsStageSet == 0) {
        if ((obj->trans.x > -180.0f) && (obj->trans.x < 180.0f) && (chanceTime_IsPadLocked == 1)) {
            MgObjBoxSet(obj, 0.0f, -2000.0f, -2000.0f, 2000.0f, 2000.0f);
            MgObjNoBounceSet(obj);
            chanceTime_IsStageSet = 1;
        }
    }
}

// Object function: the ground that the player can not leave.
void chanceTime_StageInit(omObjData* obj) {
    unkGlobalStruct_02* work;

    work = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    obj->data = work;
    memset(work, 0, sizeof(unkGlobalStruct_02));
    work->unk_04 = 1;
    work->unk_05 = 0;
    MgObjBoxSet(obj, 0.0f, -250.0f, 1320.0f, 250.0f, 1480.0f);
    MgObjNoBounceSet(obj);
    obj->func_ptr = &chanceTime_StageMain;
}

// Unused in the game: keeps the head of the player under the wheels.
void chanceTime_PlayerCeilingFix(void) {
    unkGlobalStruct_00 *player;
    omObjData** playerObj;

    player = MgPlayerObjs[0]->data;
    if (((MgPlayerObjs[0]->trans.y + player->unk_34) - 230.0f) >= (-40.0f)) {
        player->unk_38 += 0.4f;
        playerObj = &MgPlayerObjs[0];
        (*playerObj)->trans.y = 190.0f - player->unk_34;
    }
}

// Object function: the ground around it.
void chanceTime_GroundInit(omObjData* obj) {
    unkGlobalStruct_02* work;

    work = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    obj->data = work;
    memset(work, 0, sizeof(unkGlobalStruct_02));
    work->unk_04 = 1;
    work->unk_05 = 1;
    MgObjBoxSet(obj, 0.0f, -2000.0f, -2000.0f, 2000.0f, 2000.0f);
    MgObjNoBounceSet(obj);
    obj->func_ptr = NULL;
}

// Object function: creates the shadows under the wheels.
void chanceTime_WheelShadowInit(omObjData* obj) {
    obj->model[0] = ModelRead2(0x130000, 0x299);
    Hu3DModelPosSet(obj->model[0], -140.0f, 0.0f, 1400.0f);
    Hu3DModelScaleSet(obj->model[0], 0.53f, 1.0f, 0.53f);
    obj->trans.x = -140.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 1400.0f;
    obj->scale.x = 0.53f;
    obj->scale.y = 1.0f;
    obj->scale.z = 0.53f;
    obj->model[1] = Hu3DModelLink(obj->model[0]);
    Hu3DModelPosSet(obj->model[1], 0.0f, 0.0f, 1400.0f);
    Hu3DModelScaleSet(obj->model[1], 0.53f, 1.0f, 0.53f);
    obj->model[2] = Hu3DModelLink(obj->model[0]);
    Hu3DModelPosSet(obj->model[2], 140.0f, 0.0f, 1400.0f);
    Hu3DModelScaleSet(obj->model[2], 0.53f, 1.0f, 0.53f);
    obj->func_ptr = NULL;
}
