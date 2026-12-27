// The models on the board, with their shadows and motions.
// Mario Party 2: the MBModel and MBMotion functions.

#include "common.h"
#include "game/hmfman.h"
#include "game/object.h"

static void sMBMotionUseInit(void);
extern s16 mbMotionUseTbl[128];

static s16 MBMotionLock(s16 motion);

s16 MBMotionFileCreate(s32 dataNum);
s32 Hu3DMotionCreate(void *data, s32 flags);

void MBMotionKill(s16 index);
void Hu3DMotionKill(s16 motion);

static s16 sMBMotionLink(s16 motion);

extern Object* mbModelHead;
extern u16 mbModelNum;
extern s16 mbMapFullStat;

void MBModelAttrSetDispOn(Object *object);

s32 MBModelCheck(Object* object);

f32 Hu3DMotionTimeGet(s16 modelId);
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);

void MBModelKill(Object* object);
void Hu3DMotionSet(s16 modelId, s16 motion);

void MBMotionShiftSet(Object* object, s16 motionNo, s32 start, s32 blendTime, u16 attr);

typedef struct MBModelWork {
    /* 0x00 */ Object *object;
    /* 0x04 */ f32 scale;
} MBModelWork;

void sMBModelMain(omObjData *omObj);
extern u8 omAllPauseF;

void sMBModelShadowMain(omObjData *obj);

void MBMotionSet(Object *object, s16 motionNo, u16 attr);

void MBModelClose(void);

typedef struct MBModelDef {
    s32 file;
    s32 shadowFile;
    f32 scale;
    f32 shadowScale;
} MBModelDef;

static Object *sMBModelAlloc(void);

MBModelDef mbModelDefTbl[] = {
    { 0x1009F, 32, 1.0f, 0.9f },
    { 0x2009F, 32, 1.0f, 0.9f },
    { 0x6009F, 32, 1.0f, 1.2f },
    { 0x3009F, 32, 1.0f, 1.1f },
    { 0x4009F, 32, 1.0f, 1.1f },
    { 0x5009F, 32, 1.0f, 1.5f },
    { 0xA0068, 32, 1.0f, 2.0f },
    { 0x70000, 32, 0.7f, 0.7f },
    { 0xA0072, 32, 1.0f, 1.3f },
    { 0x1E0007, 32, 1.0f, 1.2f },
    { 105, 0xA00BA, 0.5f, 2.0f },
    { 0xA009E, 32, 1.0f, 1.0f },
    { 73, 32, 1.0f, 1.4f },
    { 79, 0xA00BA, 1.0f, 2.0f },
    { 0xA00CA, 32, 1.0f, 0.9f },
    { 0xA00C9, 32, 1.0f, 0.9f },
    { 106, 32, 1.0f, 0.9f },
    { 0xA00CF, 32, 1.0f, 0.9f },
    { 0xA00D4, 32, 1.0f, 0.0f },
    { 0xA00D7, 32, 1.0f, 0.9f },
    { 0xA00D5, 32, 1.0f, 0.0f },
    { 0xA00D6, 32, 1.0f, 0.0f },
    { 0xA0061, 32, 1.0f, 0.0f },
    { 0x1009E, 32, 1.0f, 0.9f },
    { 0x2009E, 32, 1.0f, 0.9f },
    { 0x6009E, 32, 1.0f, 1.2f },
    { 0x3009E, 32, 1.0f, 1.1f },
    { 0x4009E, 32, 1.0f, 1.1f },
    { 0x5009E, 32, 1.0f, 1.5f },
    { 0xA009F, 32, 1.0f, 0.0f },
    { 0xA00A0, 32, 1.0f, 0.0f },
    { 0xA00A1, 32, 1.0f, 0.0f },
    { 0xA00A2, 32, 1.0f, 0.0f },
    { 0xA00A3, 32, 1.0f, 0.0f },
    { 0xA00A4, 32, 1.0f, 0.0f },
    { 0xA00A6, 32, 1.0f, 0.0f },
    { 0xA0077, 32, 1.0f, 0.0f },
    { 0xA0089, 32, 1.0f, 0.0f },
    { 0xA0097, 32, 1.0f, 3.0f },
    { 0xA0098, 32, 1.0f, 1.0f },
    { 0xA009A, 32, 1.0f, 1.0f },
    { 0xA009B, 32, 1.0f, 0.0f },
    { 0xA009C, 32, 1.0f, 0.0f },
    { 0xA00AC, 32, 1.0f, 0.0f },
    { 0xA00AD, 32, 1.0f, 0.0f },
    { 0xA00AE, 32, 1.0f, 0.0f },
    { 0xA00BD, 32, 1.0f, 0.0f },
    { 0xA00BF, 32, 1.0f, 0.0f },
    { 0xA00C3, 32, 1.0f, 1.0f },
    { 0xA00C5, 32, 1.0f, 1.0f },
    { 0xA00C7, 32, 1.0f, 1.0f },
    { 0xA00CB, 32, 1.0f, 0.0f },
    { 0xA00D1, 32, 1.0f, 0.0f },
    { 0xA00DC, 32, 1.0f, 0.0f },
    { 0xA00DE, 32, 1.0f, 0.0f },
    { 0xA00DF, 32, 1.0f, 0.0f },
    { 0xA00C1, 32, 1.0f, 0.0f },
    { 0xA0075, 32, 1.0f, 1.3f },
    { 0xA0078, 32, 1.0f, 0.7f },
    { 0xA0070, 32, 1.0f, 2.0f },
    { 0xA00CE, 32, 1.0f, 0.0f },
    { 107, 32, 0.15f, 0.0f },
    { 0xA0099, 32, 1.0f, 1.0f },
    { 0xA009D, 32, 1.0f, 0.0f },
    { 0xA008A, 32, 1.0f, 0.0f },
    { 0xA00E5, 32, 1.0f, 0.0f },
    { 0xA00CD, 32, 1.0f, 0.0f },
    { 0xA00BE, 32, 1.0f, 0.0f },
    { 0xA00C0, 32, 1.0f, 0.0f },
    { 0xA0062, 32, 1.0f, 0.0f },
    { 0xA0063, 32, 1.0f, 0.0f },
    { 0xA0064, 32, 1.0f, 0.0f },
    { 0xA0065, 32, 1.0f, 0.0f },
    { 0xA0066, 32, 1.0f, 0.0f },
    { 0xA0067, 32, 1.0f, 0.0f },
    { 0xA00C2, 32, 1.0f, 0.0f },
    { 0xA015F, 32, 1.0f, 0.0f },
    { 0xA0139, 32, 1.0f, 0.0f },
    { 0xA013B, 32, 1.0f, 0.0f },
    { 0xA015E, 32, 1.0f, 0.0f },
    { 0xA007B, 32, 1.0f, 0.0f },
    { 0xA007C, 32, 1.0f, 0.0f },
    { 0xA007D, 32, 1.0f, 0.0f },
    { 0xA007E, 32, 1.0f, 0.0f },
    { 0xA007F, 32, 1.0f, 0.0f },
    { 0xA0080, 32, 1.0f, 0.0f },
    { 0xA015D, 32, 1.0f, 0.0f },
    { 0xA0159, 32, 1.0f, 0.0f },
    { 0xA013E, 32, 1.0f, 0.0f },
    { 0x90027, 32, 1.0f, 0.0f },
    { 0x90028, 32, 1.0f, 0.0f },
    { 0x9002E, 32, 1.0f, 0.0f },
    { 0xA00AF, 0xA00B2, 1.0f, 1.0f },
    { 0x70000, 32, 1.0f, 0.0f },
    { 0xA0081, 32, 1.0f, 0.8f },
    { 0xA0082, 32, 1.0f, 0.8f },
    { 0xA0083, 32, 1.0f, 0.8f },
    { 0xA0084, 32, 1.0f, 0.8f },
    { 0xA0085, 32, 1.0f, 0.8f },
    { 0xA0086, 32, 1.0f, 0.8f },
    { 0xA0137, 32, 1.0f, 0.0f },
    { 0xA00BB, 32, 1.0f, 1.1f },
    { 0xA00BC, 32, 1.0f, 1.1f },
    { 0xA0150, 32, 1.0f, 0.0f },
    { 0xA00E0, 32, 1.0f, 0.0f },
    { 0xA00E1, 32, 1.0f, 0.0f },
    { 0xA0087, 32, 1.0f, 1.2f },
    { 0xA0138, 32, 1.0f, 0.0f },
    { 0xA0068, 32, 1.0f, 1.4f },
    { 0xA0088, 32, 1.0f, 1.2f },
    { 0xA00B3, 32, 1.0f, 1.0f },
    { 0xA00B5, 32, 1.0f, 1.0f },
    { 0xA00B4, 32, 1.0f, 1.0f },
    { 0xA00B0, 32, 1.0f, 0.0f },
    { 0xA00B9, 32, 1.0f, 1.0f },
    { 0xA00B7, 32, 1.0f, 1.0f },
    { 0xA00B8, 32, 1.0f, 1.0f },
    { 0xA0143, 32, 1.0f, 0.0f },
    { 0xA00DD, 32, 1.0f, 0.0f },
    { 0xA00CC, 32, 1.0f, 0.0f },
    { 0xA00E6, 32, 0.7f, 0.7f },
    { 0xA00EA, 32, 1.0f, 0.7f },
    { 0xA00EB, 32, 0.7f, 0.7f },
    { 0xA00E6, 32, 1.0f, 0.0f },
    { 0xA013F, 32, 1.0f, 0.0f },
    { 0xA0140, 32, 1.0f, 0.0f },
    { 0xA0141, 32, 1.0f, 0.0f },
    { 0xA0142, 32, 1.0f, 0.0f },
    { 0xA00AB, 32, 1.0f, 1.0f },
    { 0xA00AA, 32, 1.0f, 0.0f },
    { 0xA00A8, 32, 1.0f, 0.0f },
    { 0xA00F4, 32, 1.0f, 1.3f },
    { 0xA00F3, 32, 1.0f, 0.0f },
    { 0x90006, 32, 1.0f, 0.0f },
    { 0xA00F5, 32, 1.0f, 1.0f },
    { 108, 32, 1.0f, 1.0f },
    { 109, 32, 1.0f, 0.0f },
    { 0xA00FF, 32, 1.0f, 1.3f },
    { 0xA00F6, 32, 1.0f, 0.0f },
    { 0xA00FE, 32, 1.0f, 0.0f },
    { 93, 32, 1.0f, 0.0f },
    { 0xA00F7, 0xA00F8, 1.0f, 3.0f }
};

// No motion is in use.
static void sMBMotionUseInit(void) {
    s32 i;
    
    for (i = 0; i < ARRAY_COUNT(mbMotionUseTbl); i++) {
        mbMotionUseTbl[i] = 0;
    }
}

// Count one more user of a motion.
static s16 MBMotionLock(s16 motion) {
    mbMotionUseTbl[motion]++;
    return motion;
}

// Read a motion file; it has one user.
s16 MBMotionFileCreate(s32 dataNum) {
    s16 res = Hu3DMotionCreate(DataRead(dataNum), 8);
    mbMotionUseTbl[res]++;
    return res;
}

// One user less. The last one deletes the motion.
void MBMotionKill(s16 index) {
    if (mbMotionUseTbl[index] != 0) {
        if (--mbMotionUseTbl[index] == 0) {
            Hu3DMotionKill(index);
        }
    }
}

// Use a motion that is already loaded. -1 when it is not.
static s16 sMBMotionLink(s16 motion) {
    if (mbMotionUseTbl[motion] != 0){
        mbMotionUseTbl[motion]++;
        return motion;
    }
    return -1;
}

// Start with no models.
void MBModelInit(void) {
    mbModelHead = NULL;
    mbModelNum = 0;
    mbMapFullStat = 1;
    sMBMotionUseInit();
}

// Kills all models of the board
void MBModelClose(void) {
    while (mbModelHead != NULL) {
        MBModelKill(mbModelHead);
    }
}

// New entry in the list of models, at the origin and with normal size.
static Object *sMBModelAlloc(void) {
    Object *object;

    object = MallocTemp(0x48);
    if (object != NULL) {
        mbModelNum++;
        object->prev = mbModelHead;
        object->next = NULL;
        if (mbModelHead != NULL) {
            mbModelHead->next = object;
        }
        mbModelHead = object;
        object->flags = 8;
        HuVecCopyXYZ(&object->coords, 0.0f, 0.0f, 0.0f);
        HuVecCopyXYZ(&object->rot, 0.0f, 0.0f, 1.0f);
        HuVecCopyXYZ(&object->xScale, 1.0f, 1.0f, 1.0f);
        object->height = 0.0f;
        object->velY = 0.0f;
        object->gravity = 0.0f;
        object->baseMotion = -1;
        object->motion = -1;
    }
    return object;
}

// Make a model of mbModelDefTbl with its shadow. motTbl holds the number of motions and then their files.
Object *MBModelCreate(u8 modelNo, s32 *motTbl) {
    s16 count = 0;
    Object *object;
    omObjData *obj;
    MBModelWork *work;
    s16 model;
    s16 i;

    object = sMBModelAlloc();
    if (object != NULL) {
        *(u8 *) &object->modelNo = modelNo;
        if (motTbl != NULL) {
            count = *motTbl++;
        }
        object->omObj1 = omAddObj(0x4000, 1, count, -1, sMBModelMain);
        obj = object->omObj1;
        model = LoadFormFile(mbModelDefTbl[*(u8 *) &object->modelNo].file, 0x6A9);
        omSetStatBit(obj, 0x80);
        obj->model[0] = model;
        omSetRot(obj, 0.0f, 0.0f, 0.0f);
        Hu3DMotionAttrChange(model, 2, 2);
        Hu3DModelCameraSet(model, 1);
        object->baseMotion = MBMotionLock(Hu3DModelMotionGet(model));
        obj->data = work = MallocTemp(sizeof(MBModelWork));
        work->object = object;
        work->scale = mbModelDefTbl[*(u8 *) &object->modelNo].scale;
        for (i = 0; i < count; i++) {
            obj->motion[i] = MBMotionFileCreate(*motTbl++);
        }
        if (mbModelDefTbl[*(u8 *) &object->modelNo].shadowScale > 0.0f) {
            object->omObj2 = omAddObj(0x4000, 1, 0, -1, sMBModelShadowMain);
        obj = object->omObj2;
            model = LoadFormFile(mbModelDefTbl[*(u8 *) &object->modelNo].shadowFile, 0x229);
            omSetStatBit(obj, 0x80);
            obj->model[0] = model;
            omSetRot(obj, 0.0f, 0.0f, 0.0f);
            Hu3DModelCameraSet(model, 1);
            obj->data = work = MallocTemp(sizeof(MBModelWork));
            work->object = object;
            work->scale = mbModelDefTbl[*(u8 *) &object->modelNo].shadowScale;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

void MBModelAttrSetDispOff(Object* arg0);

// Each frame: jumps and falls, hide it outside the screen, and place the 3D model.
void sMBModelMain(omObjData *omObj) {
    MBModelWork *work = omObj->data;
    Object *obj = work->object;
    Vec2f pos;

    if (omAllPauseF == 0 || (obj->flags & 0x10)) {
        if (obj->gravity != 0.0f) {
            obj->velY += obj->gravity;
            obj->height += obj->velY;
            if (obj->height < 0.0f) {
                obj->height = 0.0f;
                obj->velY = 0.0f;
                obj->gravity = 0.0f;
            }
        }
    }
    if (!(mbMapFullStat & 1) || !(obj->flags & 8)) {
        MBModelAttrSetDispOff(obj);
        return;
    }
    if (obj->flags & 2) {
        MBCamera3Dto2D(&obj->coords, &pos);
        if (pos.x > 370.0f || pos.x < -50.0f || pos.y > 290.0f || pos.y < -20.0f) {
            MBModelAttrSetDispOff(obj);
            return;
        }
    }
    MBModelAttrSetDispOn(obj);
    if (!(obj->flags & 4)) {
        omObj->rot.y = MBVecAngleGet(&obj->rot);
    }
    omObj->trans.x = obj->coords.x;
    omObj->trans.y = obj->coords.y + obj->height;
    omObj->trans.z = obj->coords.z;
    omObj->scale.x = obj->xScale * work->scale;
    omObj->scale.y = obj->yScale * work->scale;
    omObj->scale.z = obj->zScale * work->scale;
}

// Each frame: keep the shadow on the ground. It shrinks when the model is high above it.
void sMBModelShadowMain(omObjData* obj) {
    f32 shrink;
    Object* object;
    MBModelWork* work;

    work = (MBModelWork*)obj->data;
    object = work->object;
    shrink = 1.0f;
    obj->rot.y = MBVecAngleGet(&object->rot);
    if (object->flags & 1) {
        shrink = 0.0f;
    } else {
        if (object->height != 0.0f) {
            shrink = 1.0f - (object->height / 700.0f);
            if (shrink <= 0.0f) {
                shrink = 0.0f;
            }
            if (shrink >= 1.0f) {
                shrink = 1.0f;
            }
        }
    }
    obj->scale.x = shrink * object->xScale * work->scale;
    obj->scale.y = 1.0f;
    obj->scale.z = shrink * object->zScale * work->scale;
    obj->trans.x = object->coords.x;
    obj->trans.y = object->coords.y;
    obj->trans.z = object->coords.z;
}

// Free the memory of model and shadow that is only needed for changes.
void MBModelTempAllocFree(Object* object) {
    Hu3DModelDynamicFree(object->omObj1->model[0]);
    
    if (object->omObj2 != NULL) {
        Hu3DModelDynamicFree(object->omObj2->model[0]);
    }
}

// Put another model in place of this one.
void MBModelIDSet(Object *object, u8 id) {
    s16 model;

    *(u8 *)&object->modelNo = id;
    Hu3DMotionSet(object->omObj1->model[0], -1);
    Hu3DModelKill(object->omObj1->model[0]);
    if (object->baseMotion != -1) {
        MBMotionKill(object->baseMotion);
    }
    model = LoadFormFile(mbModelDefTbl[*(u8 *)&object->modelNo].file, 0x6A9);
    object->omObj1->model[0] = model;
    Hu3DMotionAttrChange(model, 2, 2);
    Hu3DModelCameraSet(model, 1);
    ((MBModelWork *)object->omObj1->data)->scale = mbModelDefTbl[*(u8 *)&object->modelNo].scale;
    object->baseMotion = MBMotionLock(Hu3DModelMotionGet(model));
    if (object->omObj2 != NULL) {
        Hu3DModelKill(object->omObj2->model[0]);
        model = LoadFormFile(mbModelDefTbl[*(u8 *)&object->modelNo].shadowFile, 0x229);
        object->omObj2->model[0] = model;
        Hu3DModelCameraSet(model, 1);
        ((MBModelWork *)object->omObj2->data)->scale = mbModelDefTbl[*(u8 *)&object->modelNo].shadowScale;
    }
}

// Mario Party 2: MBModelLinkCreate
Object *MBModelParamCreate(Object *src) {
    Object *object;
    omObjData *objData;
    MBModelWork *work;
    s16 mdlIdx;
    s16 i;

    object = sMBModelAlloc();
    if (object != NULL) {
        *(u8 *)&object->modelNo = *(u8 *)&src->modelNo;

        objData = object->omObj1 = omAddObj(0x4000, 1, src->omObj1->mtncnt, -1, sMBModelMain);

        mdlIdx = Hu3DModelLink(src->omObj1->model[0]);
        omSetStatBit(objData, OM_STAT_NO_ALL_PAUSE);
        objData->model[0] = mdlIdx;
        omSetRot(objData, 0.0f, 0.0f, 0.0f);
        Hu3DMotionAttrChange(mdlIdx, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        Hu3DModelCameraSet(mdlIdx, 1);
        object->baseMotion = sMBMotionLink(Hu3DModelMotionGet(mdlIdx));

        work = MallocTemp(sizeof(MBModelWork));
        objData->data = work;
        work->object = object;
        work->scale = mbModelDefTbl[*(u8 *)&object->modelNo].scale;

        for (i = 0; i < src->omObj1->mtncnt; i++) {
            objData->motion[i] = sMBMotionLink(src->omObj1->motion[i]);
        }

        if (mbModelDefTbl[*(u8 *)&object->modelNo].shadowScale > 0.0f) {
            objData = object->omObj2= omAddObj(0x4000, 1, 0, -1, sMBModelShadowMain);

            mdlIdx = Hu3DModelLink(src->omObj2->model[0]);
            omSetStatBit(objData, OM_STAT_NO_ALL_PAUSE);
            objData->model[0] = mdlIdx;
            omSetRot(objData, 0.0f, 0.0f, 0.0f);
            Hu3DModelCameraSet(mdlIdx, 1);

            work = MallocTemp(sizeof(MBModelWork));
            objData->data = work;
            work->object = object;
            work->scale = mbModelDefTbl[*(u8 *)&object->modelNo].shadowScale;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

// Show the 3D model and its shadow.
void MBModelAttrSetDispOn(Object* object) {
    Hu3DModelAttrChange(object->omObj1->model[0], HU3D_ATTR_DISPOFF, 0);
    if (object->omObj2 != NULL) {
        Hu3DModelAttrChange(object->omObj2->model[0], HU3D_ATTR_DISPOFF, 0);
    }
}

// Show the model until it is hidden again.
void MBModelDispOn(Object *object) {
    MBModelAttrSetDispOn(object);
    object->flags |= 8;
}

// Hide the 3D model and its shadow.
void MBModelAttrSetDispOff(Object* object) {
    Hu3DModelAttrChange(*object->omObj1->model, 4, 4);
    if (object->omObj2 != NULL) {
        Hu3DModelAttrChange(*object->omObj2->model, 4, 4);
    }
}

// Hide the model until it is shown again.
void MBModelDispOff(Object* object) {
    MBModelAttrSetDispOff(object);
    object->flags &= ~8;
}

// Delete a model with its shadow and motions.
void MBModelKill(Object* object) {
    s32 i;

    if (object->prev != NULL) {
        object->prev->next = object->next;
    }
    if (object->next != NULL) {
        object->next->prev = object->prev;
    } else {
        mbModelHead = object->prev;
    }
    Hu3DMotionSet(object->omObj1->model[0], -1);
    Hu3DModelKill(object->omObj1->model[0]);
    if (object->omObj2 != NULL) {
        Hu3DModelKill(object->omObj2->model[0]);
    }

    for (i = 0; i < object->omObj1->mtncnt; i++) {
        MBMotionKill(object->omObj1->motion[i]);
    }
    
    if (object->baseMotion != -1) {
        MBMotionKill(object->baseMotion);
    }
    
    FreeTemp(object->omObj1->data);
    
    object->omObj1->data = NULL;
    omDelObj(object->omObj1);
    
    if (object->omObj2 != NULL) {
        FreeTemp(object->omObj2->data);
        object->omObj2->data = NULL;
        omDelObj(object->omObj2);
    }
    FreeTemp(object);
    mbModelNum -= 1;
}

// Is this model still in the list?
s32 MBModelCheck(Object* object) {
    Object* cur;

    cur = mbModelHead;
    
    while (cur != NULL) {
        if (cur == object) {
            return 1;
        }
        cur = cur->prev;       
    }
    
    return 0;
}

// Start a motion of the list, -1 is the motion in the model file.
void MBMotionSet(Object *object, s16 motionNo, u16 attr) {
    u16 motion;

    if (motionNo == -1) {
        motion = object->baseMotion;
        object->motion = motionNo;
    } else {
        motion = object->omObj1->motion[motionNo];
        object->motion = motionNo;
    }
    Hu3DMotionSet(object->omObj1->model[0], motion);
    Hu3DMotionAttrChange(object->omObj1->model[0], -1, (s16)attr);
}

// The same, but blend over from the motion before.
void MBMotionShiftSet(Object* object, s16 motionNo, s32 start, s32 blendTime, u16 attr) {
    s16 motion;
    
    if (motionNo == -1) {
        motion = object->baseMotion;
        object->motion = motionNo;
    } else {
        motion = object->omObj1->motion[motionNo];
        object->motion = motionNo;
    }
    Hu3DMotionShiftSet(object->omObj1->model[0], motion, start, blendTime, attr);
}

// Is the motion at its end?
u16 MBMotionCheck(Object *obj) {
    s32 done = FALSE;
    s16 model = obj->omObj1->model[0];

    if (Hu3DMotionTimeGet(model) == Hu3DModelMotionMaxTimeGet(model)) {
        done = TRUE;
    }
    return done;
}
