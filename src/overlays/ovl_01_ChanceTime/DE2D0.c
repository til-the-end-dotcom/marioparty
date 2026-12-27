#include "ChanceTime.h"

void func_800FF6D0_ChanceTime(omObjData* arg0) {
    if (D_80101360_ChanceTime == 0) {
        if ((arg0->trans.x > -180.0f) && (arg0->trans.x < 180.0f) && (D_801011F8_ChanceTime == 1)) {
            MgObjBoxSet(arg0, 0, -2000.0f, -2000.0f, 2000.0f, 2000.0f);
            MgObjNoBounceSet(arg0);
            D_80101360_ChanceTime = 1;
        }
    }
}

void func_800FF780_ChanceTime(omObjData* arg0) {
    unkGlobalStruct_02* temp_s0;

    temp_s0 = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    arg0->data = temp_s0;
    memset(temp_s0, 0, sizeof(unkGlobalStruct_02));
    temp_s0->unk_04 = 1;
    temp_s0->unk_05 = 0;
    MgObjBoxSet(arg0, 0, -250.0f, 1320.0f, 250.0f, 1480.0f);
    MgObjNoBounceSet(arg0);
    arg0->func_ptr = &func_800FF6D0_ChanceTime;
}

void func_800FF820_ChanceTime(void) { //fake match
    unkGlobalStruct_00 *new_var3;
    omObjData** new_var;
    
    new_var3 = MgPlayerObjs[0]->data;
    if (((MgPlayerObjs[0]->trans.y + new_var3->unk_34) - 230.0f) >= (-40.0f)) {
        new_var3->unk_38 += 0.4f;
        new_var = &MgPlayerObjs[0];
        (*new_var)->trans.y = 190.0f - new_var3->unk_34;
    }
}

void func_800FF8A4_ChanceTime(omObjData* arg0) {
    unkGlobalStruct_02* temp_s0;

    temp_s0 = HuMemAllocTag(sizeof(unkGlobalStruct_02), 0x7918);
    arg0->data = temp_s0;
    memset(temp_s0, 0, sizeof(unkGlobalStruct_02));
    temp_s0->unk_04 = 1;
    temp_s0->unk_05 = 1;
    MgObjBoxSet(arg0, 0, -2000.0f, -2000.0f, 2000.0f, 2000.0f);
    MgObjNoBounceSet(arg0);
    arg0->func_ptr = NULL;
}

void func_800FF930_ChanceTime(omObjData* arg0) {
    arg0->model[0] = ModelRead2(0x130000, 0x299);
    Hu3DModelPosSet(arg0->model[0], -140.0f, 0.0f, 1400.0f);
    Hu3DModelScaleSet(arg0->model[0], 0.53f, 1.0f, 0.53f);
    arg0->trans.x = -140.0f;
    arg0->trans.y = 0.0f;
    arg0->trans.z = 1400.0f;
    arg0->scale.x = 0.53f;
    arg0->scale.y = 1.0f;
    arg0->scale.z = 0.53f;
    arg0->model[1] = Hu3DModelLink(arg0->model[0]);
    Hu3DModelPosSet(arg0->model[1], 0.0f, 0.0f, 1400.0f);
    Hu3DModelScaleSet(arg0->model[1], 0.53f, 1.0f, 0.53f);
    arg0->model[2] = Hu3DModelLink(arg0->model[0]);
    Hu3DModelPosSet(arg0->model[2], 140.0f, 0.0f, 1400.0f);
    Hu3DModelScaleSet(arg0->model[2], 0.53f, 1.0f, 0.53f);
    arg0->func_ptr = NULL;
}
