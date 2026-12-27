// Grab Bag, the stage: its models and the thing that falls down before the start.
#include "common.h"
#include "GrabBag.h"

u8 grabBag_IsThrownBack = 0;
s16 grabBag_ShakeSide = 0;

// Adds the objects of the stage.
void grabBag_StageCreate(void) {
    MgFloorObjNum = 0;
    MgStageObjSet(0);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 3, 0, -1, grabBag_StageInit);
    omAddObj(1, 2, 0, -1, grabBag_FallInit);
}

// Unused in the game: sets up a floor without a model.
void grabBag_FloorInit(omObjData *obj) {
    FloorWork *work;

    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    work->unk_04 = 1;
    work->unk_05 = 1;
    obj->model[0] = -1;
    obj->func_ptr = NULL;
    MgObjBoxSet(obj, 0.0f, -475.0f, -2000.0f, 475.0f, 2000.0f);
}

// Loads the models of the stage.
void grabBag_StageInit(omObjData *obj) {
    StageWork *work;

    obj->model[0] = ModelRead(0x2F000C, 0x299);
    obj->model[1] = ModelRead(0x190004, 0x299);
    obj->model[2] = ModelRead(0x190003, 0x299);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], 0.0f, obj->trans.y, obj->trans.z);
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    work->unk_04 = 1;
    work->unk_05 = 0;
    MgFloorSlowdownSet(obj, 0.5f);
    obj->func_ptr = grabBag_Main;
}

// Loads the thing that falls down before the start. What it shows is not known.
void grabBag_FallInit(omObjData *obj) {
    FallWork *work;

    obj->model[0] = ModelRead(0x220001, 0x299);
    obj->model[1] = LoadFormFile(0x1E, 0x2CD);
    obj->trans.x = obj->trans.z = 0.0f;
    obj->trans.y = 190.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, 190.0f, obj->trans.z);
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    work->unk_04 = 1;
    work->unk_05 = 0;
    obj->func_ptr = grabBag_FallMain;
}

// It falls down, the picture shakes, and the players are thrown back.
void grabBag_FallMain(omObjData *obj) {
    if (mgPlayStat == 0) {
        if (grabBag_FallTimer >= 0x3D) {
            obj->trans.y -= 10.0f;
            if (obj->trans.y < 0.0f) {
                obj->trans.y = 0.0f;
            }
            if (grabBag_FallTimer == 0x50) {
                MgPlayerEffectPlay(obj, 1, 450.0f, 0.0f, -350.0f, 0.0f, 0);
                PlaySound(0x1A0);
                PlayMusic(0x1B);
            } else if (grabBag_FallTimer == 0x5A) {
                grabBag_IsThrownBack = 1;
            }
            if ((u32) (grabBag_FallTimer - 0x56) < 0xB) {
                if (*(u16 *) &grabBag_ShakeSide != 0) {
                    Center.y = -32.0f;
                } else {
                    Center.y = 32.0f;
                }
                grabBag_ShakeSide = *(u16 *) &grabBag_ShakeSide ^ 1;
            }
        }
        grabBag_FallTimer++;
    }
}
