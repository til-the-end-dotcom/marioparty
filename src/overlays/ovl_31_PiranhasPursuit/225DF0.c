// Piranha's Pursuit: the way with its obstacles, the Piranha Plant, the rain and the earth particles.

#include "common.h"
void piranhasPursuit_PiranhaCreate(void);
void piranhasPursuit_RainCreate(void);
void piranhasPursuit_StageCreate(void);
void piranhasPursuit_ObjPosInit(omObjData *obj);
s32 Hu3DDisplayListModelCreate(s32 attr, void *dl, s32 mode);

extern omObjData *piranhasPursuit_StageMgrObj;
extern s16 piranhasPursuit_PiranhaOutF;
extern s16 piranhasPursuit_PiranhaMoveF;
s32 piranhasPursuit_AnimLoad(s32 arg0);

void piranhasPursuit_StageMgrInit(omObjData *arg0);
// 1 = the plant has caught the player, 2 = the scene after that is over.
extern s16 piranhasPursuit_CaughtF;
extern u16 piranhasPursuit_BackState;
extern s16 piranhasPursuit_ParticleF;
extern s16 piranhasPursuit_GoalF;
extern omObjData *piranhasPursuit_RunnerObj;
extern s16 piranhasPursuit_ParticleAnim[];
// Clears the values of the stage and loads the pictures of the particles.
void piranhasPursuit_StageMgrCreate(void) {
    piranhasPursuit_StageMgrObj = omAddObj(1, 0, 0, -1, piranhasPursuit_StageMgrInit);
    piranhasPursuit_CaughtF = 0;
    piranhasPursuit_PiranhaOutF = 0;
    piranhasPursuit_BackState = 0;
    piranhasPursuit_ParticleF = 1;
    piranhasPursuit_PiranhaMoveF = 1;
    piranhasPursuit_GoalF = 0;
    piranhasPursuit_RunnerObj = NULL;
    piranhasPursuit_ParticleAnim[0] = piranhasPursuit_AnimLoad(0x450011);
    piranhasPursuit_ParticleAnim[2] = piranhasPursuit_AnimLoad(0x450012);
    piranhasPursuit_ParticleAnim[3] = piranhasPursuit_AnimLoad(0x450013);
}

void piranhasPursuit_ParticleInit(void);

void piranhasPursuit_StageMgrMain(void);
void piranhasPursuit_StageMgrInit(omObjData *obj) {
    obj->func_ptr = piranhasPursuit_StageMgrMain;
    piranhasPursuit_PiranhaCreate();
    piranhasPursuit_StageCreate();
    piranhasPursuit_RainCreate();
    piranhasPursuit_ParticleInit();
    piranhasPursuit_ObjPosInit(obj);
}

void piranhasPursuit_ParticleMain(void);

void piranhasPursuit_StageMgrMain(void) {
    if (piranhasPursuit_ParticleF != 0) {
        piranhasPursuit_ParticleMain();
    }
}

void piranhasPursuit_StageDataKill(void);
void piranhasPursuit_RainKill(void);
void piranhasPursuit_MouthPosKill(void);
void piranhasPursuit_ParticleKill(void);

void piranhasPursuit_StageKill(void) {
    piranhasPursuit_StageDataKill();
    piranhasPursuit_RainKill();
    piranhasPursuit_ParticleKill();
    piranhasPursuit_MouthPosKill();
}

extern u32 piranhasPursuit_RandSeed2;

// Random number below range, or any 16-bit number with 0.
u16 piranhasPursuit_Rand2(u16 range) {
    piranhasPursuit_RandSeed2 = (piranhasPursuit_RandSeed2 * 0x19971204 + 0x19760831) >> 16;
    if (range == 0) {
        return piranhasPursuit_RandSeed2;
    }
    return piranhasPursuit_RandSeed2 % range;
}

double fmod(double x, double y);

// Turns an angle by at most the given step, on the shorter way.
f32 piranhasPursuit_AngleStepGet(f32 target, f32 current, f32 speed) {
    f32 diff;

    if (target >= 360.0) {
        target -= 360.0;
    } else if (target < 0.0) {
        target += 360.0;
    }
    if (current >= 360.0) {
        current -= 360.0;
    } else if (current < 0.0) {
        current += 360.0;
    }
    diff = fmod(target - current + 360.0, 360.0);
    if (diff < 180.0) {
        return (diff <= speed) ? diff : speed;
    }
    return !(360.0 - diff <= speed) ? -speed : -(360.0 - diff);
}

void piranhasPursuit_ModelPosSet(s16 model, omObjData *obj) {
    if (!(HmfModelData[model].attr & 4)) {
        Hu3DModelPosSet(model, obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelRotSet(model, obj->rot.x, obj->rot.y, obj->rot.z);
        Hu3DModelScaleSet(model, obj->scale.x, obj->scale.y, obj->scale.z);
    }
}

void piranhasPursuit_ObjPosCopy(omObjData *dst, omObjData *src) {
    dst->trans.x = src->trans.x;
    dst->trans.y = src->trans.y;
    dst->trans.z = src->trans.z;
    dst->rot.x = src->rot.x;
    dst->rot.y = src->rot.y;
    dst->rot.z = src->rot.z;
    dst->scale.x = src->scale.x;
    dst->scale.y = src->scale.y;
    dst->scale.z = src->scale.z;
}

void piranhasPursuit_ObjPosInit(omObjData *obj) {
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
}

typedef struct { char pad_00[0x148]; s16 mot[8][3]; } PiranhaMotTbl;
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);

void piranhasPursuit_PiranhaMotInit(s16 modelNo, s16 no, PiranhaMotTbl *tbl, s16 loopTime) {
    tbl->mot[no][0] = Hu3DModelMotionGet(modelNo);
    tbl->mot[no][1] = Hu3DModelMotionMaxTimeGet(modelNo);
    if (loopTime != -1) {
        tbl->mot[no][2] = loopTime;
    } else {
        tbl->mot[no][2] = tbl->mot[no][1];
    }
}

typedef struct { s16 motNo; s16 timeMax; s16 loopTime; } PiranhaMot;

// Plays a motion once, backwards when way is below 0.
void piranhasPursuit_PiranhaMotPlay(s16 modelNo, PiranhaMot *mot, s16 way) {
    HmfModelData[modelNo].motionNo = mot->motNo;
    HmfModelData[modelNo].motionSpeed = 1.0f;
    if (way >= 0) {
        HmfModelData[modelNo].motionAttr = 0;
        HmfModelData[modelNo].motionTime = 0;
        HmfModelData[modelNo].motionStart = mot->timeMax;
    } else {
        HmfModelData[modelNo].motionAttr = 4;
        HmfModelData[modelNo].motionTime = mot->timeMax;
        HmfModelData[modelNo].motionStart = 0;
    }
}

// Repeats a motion, backwards when way is below 0.
void piranhasPursuit_PiranhaMotLoop(s16 modelNo, PiranhaMot *mot, s16 way) {
    HmfModelData[modelNo].motionNo = mot->motNo;
    HmfModelData[modelNo].motionSpeed = 1.0f;
    if (way >= 0) {
        HmfModelData[modelNo].motionAttr = 2;
        HmfModelData[modelNo].motionTime = 0;
        HmfModelData[modelNo].motionStart = mot->loopTime;
    } else {
        HmfModelData[modelNo].motionAttr = 6;
        HmfModelData[modelNo].motionTime = mot->timeMax;
        HmfModelData[modelNo].motionStart = mot->loopTime;
    }
}

void piranhasPursuit_PiranhaMotLoopMain(s16 modelNo) {
    HmfModel *model;

    model = &HmfModelData[modelNo];
    if (((u16) model->motionAttr & 2) && !(model->attr & 4) && (Hu3DModelMotionMaxTimeGet(modelNo) <= model->motionTime)) {
        model->motionTime = model->motionStart;
    }
}

extern s16 piranhasPursuit_BackTimeMax;

void piranhasPursuit_BackMoveSet(u16 time) {
    piranhasPursuit_BackTimeMax = time;
    piranhasPursuit_BackState += 1;
}

// Does nothing. Unused in the game.
void piranhasPursuit_Dummy(void) {
}

extern omObjData *piranhasPursuit_StageObj;
extern f32 piranhasPursuit_StageX;
extern f32 piranhasPursuit_ScrollX;
extern f32 piranhasPursuit_PiranhaSpeed;
extern f32 piranhasPursuit_PiranhaSpeedMax;
extern f32 piranhasPursuit_RainSpeedX;
void piranhasPursuit_StageInit(omObjData *arg0);

void piranhasPursuit_StageCreate(void) {
    omObjData *obj;

    piranhasPursuit_StageX = -16000.0f;
    piranhasPursuit_ScrollX = -16500.0f;
    piranhasPursuit_PiranhaSpeedMax = 20.1f;
    piranhasPursuit_PiranhaSpeed = 0.0f;
    piranhasPursuit_RainSpeedX = 0.0f;
    obj = omAddObj(1, 0xF, 0, -1, piranhasPursuit_StageInit);
    piranhasPursuit_StageObj = obj;
    omSetStatBit(obj, 0xA0);
}

typedef struct { char pad_00[0x14]; f32 scaleX; f32 scaleY; char pad_1C[0x26]; u16 y; } ParticleSpr;
ParticleSpr *HuSprGet(s16, s16);
void piranhasPursuit_ObstacleInit(void *arg);
extern s16 piranhasPursuit_BackSpr[];
void piranhasPursuit_StageMain(omObjData *arg0);
typedef struct { s16 stat; s16 kind; char pad_04[0xC]; Vec pos; Vec rot; Vec scale; char pad_34[8]; } TreeWork;
typedef struct { char pad_00[8]; s16 unk_08; s16 unk_0A; } BackAnim;
typedef struct { char pad_00[0x4C]; BackAnim **unk_4C; } BackSprData;
extern void *piranhasPursuit_TreeTbl;
extern void *piranhasPursuit_ObstacleModel;

// Loads the models of the stage.
void piranhasPursuit_StageInit(omObjData *obj) {
    TreeWork *tree;
    BackAnim *anim;
    s16 i;

    obj->func_ptr = piranhasPursuit_StageMain;
    obj->model[0] = ModelRead(0x450000, 0x99);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    tree = piranhasPursuit_TreeTbl = HuMemDirectMalloc(14 * sizeof(TreeWork));
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            obj->model[1] = ModelRead(0x450006, 0x99);
        } else {
            obj->model[i + 1] = Hu3DModelLink(obj->model[1]);
        }
        tree->stat = 1;
        tree->kind = 0;
        if (i < 2) {
            tree->pos.x = (i * 8.4 + (f32) piranhasPursuit_Rand2(7) * 0.2 + -10.0) * 100.0 + -16000.0;
            tree->pos.y = 0.0f;
            if (i & 1) {
                tree->pos.z = -350.0f;
            } else {
                tree->pos.z = -400.0f;
            }
            tree->scale.x = (f32) (piranhasPursuit_Rand2(31) + 90.0) * 0.014;
            tree->scale.y = (f32) (piranhasPursuit_Rand2(31) + 100.0) * 0.012;
        } else {
            tree->pos.x = (i * 6.5 + (f32) piranhasPursuit_Rand2(7) * 0.2 + -5.0) * 100.0 + -16000.0;
            tree->pos.y = 0.0f;
            tree->pos.z = -((i + 3) * 100);
            tree->scale.x = (f32) (piranhasPursuit_Rand2(31) + 90.0) * 0.014;
            tree->scale.y = (f32) (piranhasPursuit_Rand2(31) + 110.0) * 0.012;
        }
        tree->scale.z = 1.0f;
        Hu3DModelPosSet(obj->model[i + 1], tree->pos.x, tree->pos.y, tree->pos.z);
        Hu3DModelScaleSet(obj->model[i + 1], tree->scale.x, tree->scale.y, tree->scale.z);
        tree++;
    }
    for (i = 4; i < 14; i++, tree++) {
        if (i == 4) {
            obj->model[5] = ModelRead(0x450003, 0x99);
        } else if (i == 5) {
            obj->model[6] = ModelRead(0x450004, 0x99);
        } else {
            obj->model[i + 1] = Hu3DModelLink((i & 1) ? obj->model[5] : obj->model[6]);
        }
        tree->pos.x = (i * 2.8 + piranhasPursuit_Rand2(7) * 0.2 + -64.0) * 100.0 + -16000.0;
        tree->pos.y = 0.0f;
        tree->pos.z = -(piranhasPursuit_Rand2(3) + 5.0) * 100.0 - (i - 4) * 10.0;
        tree->scale.x = (f32) (piranhasPursuit_Rand2(31) + 90) * 0.01;
        tree->scale.y = (f32) (piranhasPursuit_Rand2(31) + 110) * 0.01;
        tree->scale.z = 1.0f;
    }
    piranhasPursuit_ObstacleInit(piranhasPursuit_ObstacleModel = HuMemDirectMalloc(0x3C));
    for (i = 0; i < 2; i++) {
        piranhasPursuit_BackSpr[i] = SprCreate(1, 0);
        SprAnimSet(piranhasPursuit_BackSpr[i], 0, piranhasPursuit_ParticleAnim[0], 0);
        SprAttrSet(piranhasPursuit_BackSpr[i], 0, 0x503C);
        HuSprAnmModeSet(piranhasPursuit_BackSpr[i], 0, 0);
        SprScaleSet(piranhasPursuit_BackSpr[i], 0, 2.0f, 2.2f);
        anim = *((BackSprData *) HuSprGet(piranhasPursuit_BackSpr[i], 0))->unk_4C;
        anim->unk_08 = anim->unk_0A = 0;
    }
    SprPosSet(piranhasPursuit_BackSpr[0], 0, 0, 0);
    SprPosSet(piranhasPursuit_BackSpr[1], 0, 0x140, 0);
    piranhasPursuit_ObjPosInit(obj);
}

extern s32 piranhasPursuit_ShakeTime;
extern f32 piranhasPursuit_ShakeAngle;
extern f32 piranhasPursuit_ShakePower;
extern s16 piranhasPursuit_BackTime;
// kind: 1 = lies on the way, 2 = falls onto the way, 3 = can be jumped on, 4 = rope, 5 = goal, 6 = start.
typedef struct { s16 stat; s16 kind; s32 radius; s16 time; f32 speed; f32 x; f32 y; f32 z; f32 rotX; f32 rotY; f32 rotZ; f32 scaleX; f32 scaleY; f32 scaleZ; f32 hitPos[2]; } ObstacleWork;
extern ObstacleWork *piranhasPursuit_ObstacleTbl;
void piranhasPursuit_CameraPosXSet(f32 arg0);
typedef struct { s16 source[5]; s16 model[1]; } ObstacleModels;
void piranhasPursuit_ObstacleMain(ObstacleModels *arg0);

extern u8 omAllPauseF;
extern s16 piranhasPursuit_GoalNo;
// Moves the background and the trees with the camera.
void piranhasPursuit_StageMain(omObjData *obj) {
    f32 top = -50.0f;
    f32 middle = -5.0f;
    f32 bottom = -40.0f;
    f32 offset = 0.0f;
    ObstacleWork *tree;
    f32 ratio;
    f32 shake;
    f32 x;
    f32 scroll;
    s16 y;
    s16 i;

    obj->trans.x = piranhasPursuit_StageX;
    ratio = piranhasPursuit_StageX / (obj->scale.x * 24.0);
    Hu3DModelTexScrollSet(obj->model[0], ratio, 0.0f, 64, 64);
    tree = piranhasPursuit_TreeTbl;
    for (i = 0; i < 14; i++, tree++) {
        if (tree->x < obj->trans.x - 1500.0f) {
            tree->x += 3000.0;
            Hu3DModelPosSet(obj->model[i + 1], tree->x, tree->y, tree->z);
            Hu3DModelScaleSet(obj->model[i + 1], tree->scaleX, tree->scaleY, tree->scaleZ);
        }
    }
    piranhasPursuit_ObstacleMain(piranhasPursuit_ObstacleModel);
    if (omPauseChk() + omAllPauseF == 0) {
        switch (piranhasPursuit_BackState) {
            case 0:
                y = top;
                piranhasPursuit_ScrollX = -16000.0f;
                offset = Center.x - piranhasPursuit_ScrollX;
                break;
            case 1:
                if (piranhasPursuit_BackTime < (u16) piranhasPursuit_BackTimeMax) {
                    ratio = (f32) (piranhasPursuit_BackTime + 1) / (f32) (u16) piranhasPursuit_BackTimeMax;
                    y = top + ratio * (middle - top);
                    y = y + sindf(ratio * 180.0) * 8.0;
                    piranhasPursuit_BackTime++;
                } else {
                    piranhasPursuit_BackState++;
                    y = middle;
                    piranhasPursuit_BackTime = 0;
                }
                offset = Center.x - piranhasPursuit_ScrollX;
                break;
            case 2:
                y = middle;
                if (piranhasPursuit_GoalF != 0 && piranhasPursuit_ShakePower >= 0.0) {
                    shake = sindf(piranhasPursuit_ShakeAngle) * piranhasPursuit_ShakePower * 100.0f;
                    piranhasPursuit_ShakePower = piranhasPursuit_ShakePower - 0.06;
                    piranhasPursuit_ShakeTime++;
                    piranhasPursuit_ShakeAngle = fmod(piranhasPursuit_ShakeAngle + 64.0f + sindf(piranhasPursuit_ShakeTime * 15.0) * 96.0f, 360.0);
                    piranhasPursuit_ScrollX = shake + piranhasPursuit_ObstacleTbl[piranhasPursuit_GoalNo].x;
                } else if (piranhasPursuit_ScrollX > piranhasPursuit_ObstacleTbl[piranhasPursuit_GoalNo].x) {
                    piranhasPursuit_ScrollX = piranhasPursuit_ObstacleTbl[piranhasPursuit_GoalNo].x;
                } else {
                    offset = Center.x - piranhasPursuit_ScrollX;
                }
                piranhasPursuit_BackTime = 0;
                break;
            default:
                piranhasPursuit_ScrollX = piranhasPursuit_ObstacleTbl[piranhasPursuit_GoalNo].x;
                if (piranhasPursuit_BackTime < (u16) piranhasPursuit_BackTimeMax - 2) {
                    ratio = (f32) piranhasPursuit_BackTime / (f32) ((u16) piranhasPursuit_BackTimeMax - 2);
                    if (ratio > 1.0) {
                        ratio = 1.0f;
                    }
                    y = middle + ratio * (bottom - middle);
                    piranhasPursuit_BackTime++;
                } else {
                    y = bottom;
                }
                break;
        }
        obj->trans.x = piranhasPursuit_StageX;
        piranhasPursuit_CameraPosXSet(piranhasPursuit_ScrollX);
        x = offset + piranhasPursuit_ScrollX;
        if (x < -16000.0) {
            x = x - -16000.0;
        } else if (x < 0.0) {
            x = x + 16000.0;
        }
        scroll = -fmod(x * 0.12, 320.0);
        if (scroll < -320.0) {
            scroll = -320.0f;
        } else if (scroll > 0.0) {
            scroll = scroll - 320.0;
        }
        SprPosSet(piranhasPursuit_BackSpr[0], 0, scroll, y);
        SprPosSet(piranhasPursuit_BackSpr[1], 0, scroll + 320.0f, y);
    }
}

void piranhasPursuit_StageDataKill(void) {
    HuMemDirectFree(piranhasPursuit_TreeTbl);
    HuMemDirectFree(piranhasPursuit_ObstacleTbl);
    HuMemDirectFree(piranhasPursuit_ObstacleModel);
}

void piranhasPursuit_StagePosXSet(f32 x) {
    piranhasPursuit_StageX = x;
}

typedef struct { s16 stat; s16 kind; f32 radius; char pad_08[8]; Vec pos; Vec rot; Vec scale; f32 hitX; f32 hitY; } ObstacleInitWork;
extern s16 piranhasPursuit_RopeLength;
void piranhasPursuit_ObstacleCreate(ObstacleModels *arg0, ObstacleInitWork *arg1, f32 arg2, s16 arg3, s16 arg4);

// Loads the obstacles and puts them on the way.
void piranhasPursuit_ObstacleInit(void *arg) {
    ObstacleModels *models = arg;
    ObstacleWork *obstacle;
    HmfVtx *vtx;
    s16 no = 0;
    s32 absY;
    u16 i;

    obstacle = piranhasPursuit_ObstacleTbl = HuMemDirectMalloc(25 * sizeof(ObstacleWork));
    for (i = 0; i < 25; i++, obstacle++) {
        obstacle->stat = 0;
        obstacle->kind = 0;
        obstacle->radius = 0;
        obstacle->time = 0;
        obstacle->speed = 0;
        obstacle->x = obstacle->y = obstacle->z = 0.0f;
        obstacle->rotX = obstacle->rotY = obstacle->rotZ = 0.0f;
        obstacle->scaleX = obstacle->scaleY = obstacle->scaleZ = 1.0f;
        // Original quirk: unk_34 has two elements; the third write goes into the next entry, and for the last entry behind the memory block.
        obstacle->hitPos[0] = obstacle->hitPos[1] = obstacle->hitPos[2] = 0.0f;
    }
    models->source[0] = ModelRead(0x450001, 0x9D);
    models->source[1] = ModelRead(0x450002, 0x9D);
    models->source[2] = ModelRead(0x450005, 0x9D);
    models->source[3] = ModelRead(0x450007, 0x9D);
    models->source[4] = ModelRead(0x3B0004, 0x9D);
    Hu3DModelVtxBufferCopy(models->source[3]);
    vtx = HmfModelData[models->source[3]].hmf->vtx;
    piranhasPursuit_RopeLength = 0;
    for (i = 0; i < HmfModelData[models->source[3]].hmf->vtxNum; i++, vtx++) {
        absY = vtx->y < 0 ? -vtx->y : vtx->y;
        if (piranhasPursuit_RopeLength < absY) {
            piranhasPursuit_RopeLength = absY;
        }
    }
    obstacle = piranhasPursuit_ObstacleTbl;
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, -15900.0f, 6, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, -14000.0f, 1, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, -12000.0f, 1, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, -10000.0f, 3, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, -9000.0f, 4, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, -8400.0f, 1, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, -6000.0f, 2, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, -4000.0f, 3, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, -3400.0f, 4, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, -3000.0f, 2, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, 0.0f, 1, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, 1000.0f, 4, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, 4000.0f, 4, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, 4100.0f, 1, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, 6000.0f, 3, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, 8000.0f, 2, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, 9000.0f, 4, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, 12000.0f, 4, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, 12100.0f, 1, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, 14000.0f, 3, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, 15000.0f, 4, no++);
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle++, 15600.0f, 1, no++);
    piranhasPursuit_GoalNo = no;
    piranhasPursuit_ObstacleCreate(models, (ObstacleInitWork *) obstacle, 16000.0f, 5, no);
}

// Puts an obstacle of this kind on the way.
void piranhasPursuit_ObstacleCreate(ObstacleModels *models, ObstacleInitWork *obstacle, f32 x, s16 kind, s16 modelNo) {
    obstacle->stat = 1;
    obstacle->pos.x = x;
    obstacle->hitX = x;
    obstacle->kind = kind;
    switch (kind) {
        case 0:
            obstacle->stat = 0;
            break;
        case 1:
            obstacle->radius = 50.0f;
            models->model[modelNo] = Hu3DModelLink(models->source[0]);
            Hu3DModelAttrChange(models->model[modelNo], 4, 0);
            Hu3DModelPosSet(models->model[modelNo], obstacle->pos.x, obstacle->pos.y, obstacle->pos.z);
            break;
        case 2:
            obstacle->stat = 0;
            obstacle->radius = 50.0f;
            obstacle->pos.z = -300.0f;
            models->model[modelNo] = Hu3DModelLink(models->source[1]);
            Hu3DModelAttrChange(models->model[modelNo], 4, 0);
            Hu3DModelPosSet(models->model[modelNo], obstacle->pos.x, obstacle->pos.y, obstacle->pos.z);
            break;
        case 3:
            obstacle->scale.x = 0.9f;
            obstacle->radius = 130.0f;
            obstacle->hitY = 50.0f;
            models->model[modelNo] = Hu3DModelLink(models->source[2]);
            Hu3DModelAttrChange(models->model[modelNo], 4, 0);
            Hu3DModelPosSet(models->model[modelNo], obstacle->pos.x, obstacle->pos.y, obstacle->pos.z);
            break;
        case 4:
            obstacle->radius = 5.0f;
            obstacle->pos.y = 1070.0f;
            obstacle->scale.x = obstacle->scale.y = 1.3f;
            models->model[modelNo] = Hu3DModelLink(models->source[3]);
            Hu3DModelAttrChange(models->model[modelNo], 4, 0);
            Hu3DModelPosSet(models->model[modelNo], obstacle->pos.x, obstacle->pos.y, obstacle->pos.z);
            Hu3DModelScaleSet(models->model[modelNo], obstacle->scale.x, obstacle->scale.y, obstacle->scale.z);
            break;
        case 5:
            obstacle->radius = 0.0f;
        case 6:
            models->model[modelNo] = Hu3DModelLink(models->source[4]);
            Hu3DModelAttrChange(models->model[modelNo], 4, 0);
            obstacle->pos.y = -10.0f;
            obstacle->rot.y = 270.0f;
            obstacle->scale.y = obstacle->scale.x = 0.7f;
            Hu3DModelPosSet(models->model[modelNo], obstacle->pos.x, obstacle->pos.y, obstacle->pos.z);
            Hu3DModelRotSet(models->model[modelNo], obstacle->rot.x, obstacle->rot.y, obstacle->rot.z);
            Hu3DModelScaleSet(models->model[modelNo], obstacle->scale.x, obstacle->scale.y, obstacle->scale.z);
            break;
    }
}

extern s16 piranhasPursuit_RopeAngle;
extern f32 piranhasPursuit_RopeSwing;

int abs(int);

// Moves the ropes and lets obstacles fall.
void piranhasPursuit_ObstacleMain(ObstacleModels *models) {
    s16 shake[8] = { 85, 90, 85, 90, 85, 90, 87, 90 };
    f32 wave[2];
    HmfData *mesh;
    HmfVtx *src;
    HmfVtx *dst;
    ObstacleWork *obstacle;
    f32 angle;
    u16 count;
    u16 i;

    if (piranhasPursuit_RopeSwing > 0.0 && omPauseChk() + omAllPauseF == 0) {
        piranhasPursuit_RopeAngle += 5;
        if (piranhasPursuit_RopeAngle > 360) {
            piranhasPursuit_RopeAngle -= 360;
            piranhasPursuit_RopeSwing -= 5.0;
        }
    }
    angle = piranhasPursuit_RopeAngle;
    i = 0;
    angle = sindf(angle) * piranhasPursuit_RopeSwing;
    mesh = HmfModelData[models->source[3]].hmf;
    src = mesh->vtx;
    dst = mesh->vtxBuf[Hu3DBufNo];
    count = mesh->vtxNum;
    wave[0] = sindf(angle) * piranhasPursuit_RopeLength;
    wave[1] = cosdf(angle) * piranhasPursuit_RopeLength;
    for (; i < count; i++, src++) {
        dst->x = sindf(angle) * abs(src->y) + src->x;
        dst->y = -(cosdf(angle) * abs(src->y));
        dst++;
    }
    if (omPauseChk() + omAllPauseF == 0) {
        for (i = 0, obstacle = piranhasPursuit_ObstacleTbl; i < 25; obstacle++, i++) {
            if (obstacle->kind != 0) {
                if (fabsf(obstacle->x - piranhasPursuit_StageX) > 1300.0f) {
                    Hu3DModelAttrChange(models->model[i], 4, 4);
                } else {
                    Hu3DModelAttrChange(models->model[i], 4, 0);
                }
                switch (obstacle->kind) {
                    case 2:
                        if (piranhasPursuit_RunnerObj != 0 && obstacle->x - 500.0 < piranhasPursuit_RunnerObj->trans.x) {
                            if (obstacle->time == 0) {
                                if (obstacle->rotX == 0.0) {
                                    obstacle->speed += 3.0;
                                    obstacle->rotX += obstacle->speed;
                                    PlaySound(0x345);
                                } else if (obstacle->rotX < 90.0f) {
                                    obstacle->speed += 3.0;
                                    obstacle->rotX += obstacle->speed;
                                    if (obstacle->rotX > 80.0f) {
                                        obstacle->stat = 1;
                                    }
                                } else if (obstacle->rotX >= 90.0f) {
                                    obstacle->time = 1;
                                }
                                Hu3DModelRotSet(models->model[i], obstacle->rotX, obstacle->rotY, obstacle->rotZ);
                            } else if (obstacle->time < 8) {
                                obstacle->rotX = shake[obstacle->time];
                                obstacle->time++;
                                Hu3DModelRotSet(models->model[i], obstacle->rotX, obstacle->rotY, obstacle->rotZ);
                            }
                        }
                        break;
                    case 4:
                        obstacle->hitPos[0] = obstacle->x + wave[0] * obstacle->scaleX * 1.2;
                        obstacle->hitPos[1] = obstacle->y - wave[1] * obstacle->scaleY * 1.2;
                        obstacle->time = piranhasPursuit_RopeAngle;
                        if (obstacle->stat == 2) {
                            piranhasPursuit_RopeSwing = 40.0f;
                            piranhasPursuit_RopeAngle = 0;
                            obstacle->stat = 3;
                        } else if (obstacle->stat == 3) {
                            if (piranhasPursuit_StageX > obstacle->x + 1200.0 && piranhasPursuit_StageX < obstacle->x + 1400.0) {
                                obstacle->stat = 4;
                                piranhasPursuit_RopeSwing = 0.0f;
                                piranhasPursuit_RopeAngle = 0;
                            }
                        }
                        break;
                }
            }
        }
    }
}

// After the goal is reached, always the goal.
ObstacleWork *piranhasPursuit_ObstacleNearGet(f32 x, f32 y) {
    u16 nearest = 0;
    f32 best = 10000.0f;
    ObstacleWork *obstacle = piranhasPursuit_ObstacleTbl;
    f32 dist;
    u16 i;

    for (i = 0; i < 25; i++, obstacle++) {
        dist = fabs(x - obstacle->x) + fabs(y - obstacle->y);
        if (dist < best && obstacle->stat != 0) {
            best = dist;
            nearest = i;
        }
    }
    if (nearest > piranhasPursuit_GoalNo) {
        nearest = piranhasPursuit_GoalNo;
    }
    if (piranhasPursuit_GoalF != 0) {
        nearest = piranhasPursuit_GoalNo;
    }
    return &piranhasPursuit_ObstacleTbl[nearest];
}

s32 piranhasPursuit_ObstacleNextGet(omObjData *obj) {
    ObstacleWork *obstacle = piranhasPursuit_ObstacleTbl;
    u16 i;

    for (i = 0; i < 25; i++, obstacle++) {
        if (obstacle->stat != 0 && obstacle->x > obj->trans.x) {
            return (s16) i;
        }
    }
    return -1;
}

// The obstacle with the smallest distance along the way.
ObstacleWork *piranhasPursuit_ObstacleNearXGet(omObjData *obj) {
    u16 nearest = 0;
    f32 best = 10000.0f;
    ObstacleWork *obstacle = piranhasPursuit_ObstacleTbl;
    f32 dist;
    u16 i;

    for (i = 0; i < 25; i++, obstacle++) {
        dist = fabsf(obj->trans.x - obstacle->x);
        if (dist < best) {
            best = dist;
            nearest = i;
        }
    }
    return &piranhasPursuit_ObstacleTbl[nearest];
}

void piranhasPursuit_PiranhaBiteCheck(omObjData *arg0, omObjData *arg1);

extern omObjData *piranhasPursuit_PiranhaObj;
s32 piranhasPursuit_CaughtCheck(omObjData *obj) {
    piranhasPursuit_RunnerObj = obj;
    if (piranhasPursuit_CaughtF == 0) {
        piranhasPursuit_PiranhaBiteCheck(obj, piranhasPursuit_PiranhaObj);
    }
    return piranhasPursuit_CaughtF == 1;
}

extern omObjData *piranhasPursuit_RainObj;
void piranhasPursuit_RainInit(omObjData *arg0);

void piranhasPursuit_RainCreate(void) {
    omObjData *obj;

    obj = omAddObj(3, 2, 0, -1, &piranhasPursuit_RainInit);
    piranhasPursuit_RainObj = obj;
    omSetStatBit(obj, 0xA0);
}

typedef struct { s16 unk_00; s16 state; char pad_04[0xC]; f32 speedY; f32 baseX; f32 offsetX; f32 offsetGoal; s16 time; s16 count; f32 scaleGoal; f32 scale; s16 motNo; s16 growF; char pad_30[0x118]; PiranhaMot mot[8]; } PiranhaWork;
extern PiranhaWork piranhasPursuit_PiranhaData;

extern void *piranhasPursuit_RainData;
void piranhasPursuit_RainDlMake(Gfx *arg0, Vtx *arg1, u16 arg2);

void piranhasPursuit_RainMain(omObjData *arg0);
extern void *piranhasPursuit_RainDl[];
extern f32 piranhasPursuit_PourPos[];
typedef struct { s16 stat; s16 fallF; f32 x; f32 y; f32 z; f32 width; f32 height; f32 scale; f32 depth; Vtx_tn vtx[3][2]; } RainInitWork;
void piranhasPursuit_RainDataInit(RainInitWork *entry);

// Gets the memory for the rain and makes its display lists.
void piranhasPursuit_RainInit(omObjData *obj) {
    u16 i;

    obj->func_ptr = piranhasPursuit_RainMain;
    piranhasPursuit_RainData = HuMemDirectMalloc(0x2000);
    for (i = 0; i < Hu3DBufNum; i++) {
        piranhasPursuit_RainDl[i] = HuMemDirectMalloc(0x800);
        piranhasPursuit_RainDataInit(piranhasPursuit_RainData);
        piranhasPursuit_RainDlMake(piranhasPursuit_RainDl[i], piranhasPursuit_RainData, 0);
    }
    piranhasPursuit_RainObj->model[0] = Hu3DDisplayListModelCreate(0x1019, piranhasPursuit_RainDl[0], 4);
    piranhasPursuit_RainObj->model[1] = ModelRead(0x450008, 0x99);
    Hu3DModelVtxBufferCopy(piranhasPursuit_RainObj->model[1]);
    Hu3DModelAttrChange(piranhasPursuit_RainObj->model[1], 4, 4);
    Hu3DModelScaleSet(piranhasPursuit_RainObj->model[1], 1.1f, 1.43f, 1.0f);
    for (i = 0; i < 4; i++) {
        piranhasPursuit_RainObj->work[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        piranhasPursuit_PourPos[i] = 0.0f;
    }
    piranhasPursuit_ObjPosInit(obj);
}

typedef struct {
    /* 0x00 */ s16 line;
    /* 0x02 */ s16 pour;
} RainModel;
extern u16 piranhasPursuit_RainBufNo;
extern f32 piranhasPursuit_PourScroll;
extern f32 piranhasPursuit_PourPosY;
extern f32 piranhasPursuit_PourPosZ;
typedef struct {
    s16 unk_00;
    s16 fallF;
    f32 x;
    f32 y;
    f32 z;
    f32 speedX;
    f32 speedY;
    f32 scale;
    f32 depth;
    Vtx_t vtx[3][2];
} RainWork;
void piranhasPursuit_RainDataMain(RainWork *arg0, u16 arg1);

// Draws the rain and the water that falls from the cloud.
void piranhasPursuit_RainMain(omObjData *obj) {
    s32 dl;

    obj->trans.x = piranhasPursuit_StageX;
    Hu3DModelTexScrollSet(((RainModel *) obj->model)->pour, 0.0f, piranhasPursuit_PourScroll, 0x40, 0x40);
    if (((omPauseChk() & 0xFFFF) + omAllPauseF) == 0) {
        if (piranhasPursuit_RainObj->work[0] != 0) {
            Hu3DModelAttrChange(((RainModel *) obj->model)->pour, 4, 0);
            Hu3DModelPosSet(((RainModel *) obj->model)->pour, *piranhasPursuit_PourPos + obj->trans.x, piranhasPursuit_PourPosY + obj->trans.y, piranhasPursuit_PourPosZ + obj->trans.z);
            piranhasPursuit_PourScroll = (f32) ((f64) piranhasPursuit_PourScroll - 5.0);
            piranhasPursuit_RainObj->work[0] -= 1;
        } else {
            Hu3DModelAttrChange(((RainModel *) obj->model)->pour, 4, 4);
        }
        piranhasPursuit_RainBufNo += 1;
        if ((u16) piranhasPursuit_RainBufNo >= (u8) Hu3DBufNum) {
            piranhasPursuit_RainBufNo = 0;
        }
        dl = piranhasPursuit_RainDl[piranhasPursuit_RainBufNo];
        piranhasPursuit_RainDataMain(piranhasPursuit_RainData, (s32) piranhasPursuit_RainBufNo);
        piranhasPursuit_RainDlMake((void *) dl, (s32) piranhasPursuit_RainData, (s32) piranhasPursuit_RainBufNo);
        *HmfModelData[((RainModel *) obj->model)->line].hmf->dispList = (Gfx *) dl;
    }
}

extern Gfx piranhasPursuit_RainInitDl[];
extern Gfx piranhasPursuit_RainLineDl[];

void piranhasPursuit_RainDlMake(Gfx *gfx, Vtx *vtx, u16 bufNo) {
    s32 i;

    gSPDisplayList(gfx++, osVirtualToPhysical(piranhasPursuit_RainInitDl));
    gSPDisplayList(gfx++, osVirtualToPhysical(piranhasPursuit_RainLineDl));
    for (i = 0; i < 64; i++, vtx += 8) {
        gSPVertex(gfx++, &vtx[bufNo * 2 + 2], 2, 0);
        gSPLine3D(gfx++, 0, 1, 0);
    }
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
}

// Gives every drop a place and speed at random.
void piranhasPursuit_RainDataInit(RainInitWork *rain) {
    Vtx_tn *vtx;
    Vtx_tn *vtx2;
    f32 scale;
    u16 i;
    u16 j;

    for (i = 0; i < 64; i++, rain++) {
        rain->stat = 1;
        rain->fallF = 1;
        rain->x = piranhasPursuit_Rand2(1400) + -600.0;
        rain->y = piranhasPursuit_Rand2(1320) + -0.0;
        rain->z = piranhasPursuit_Rand2(800) + -200.0;
        rain->depth = (rain->z - -200.0) / 800.0;
        if (rain->depth > 1.0) {
            rain->depth = 1.0f;
        } else if (rain->depth < 0.0) {
            rain->depth = 0.0f;
        }
        rain->scale = (f32) piranhasPursuit_Rand2(50) * 0.01 + 1.5;
        scale = (f32) piranhasPursuit_Rand2(40) * 0.01 + 1.0;
        rain->width = scale * 20.0;
        rain->height = scale * 80.0;
        for (j = 0; j < Hu3DBufNum; j++) {
            vtx = &rain->vtx[j][0];
            vtx2 = &rain->vtx[j][1];
            vtx->ob[0] = rain->x;
            vtx->ob[1] = rain->y;
            vtx->ob[2] = rain->z;
            // Original quirk: tc has two elements; tc[2] is the first byte pair of the normal, which is written again below.
            vtx->flag = vtx->tc[0] = vtx->tc[2] = 0;
            vtx->n[0] = -16;
            vtx->n[1] = -16;
            vtx->n[2] = -1;
            vtx->a = rain->depth * 100.0 + 120.0;
            vtx2->ob[0] = vtx->ob[0] + rain->scale * 20.0;
            vtx2->ob[1] = vtx->ob[1] + rain->scale * 80.0;
            vtx2->ob[2] = 0;
            vtx2->flag = vtx2->tc[0] = vtx2->tc[2] = 0;
            vtx2->n[0] = -76;
            vtx2->n[1] = -76;
            vtx2->n[2] = -1;
            vtx2->a = 0;
        }
    }
}

// Drops that reach the ground splash up for a moment and then fall again.
void piranhasPursuit_RainDataMain(RainWork *rain, u16 bufNo) {
    Vtx_t *head;
    Vtx_t *tail;
    f32 scale;
    f32 fade;
    f32 ratio = 1.0f / 660.0f;
    u16 i;

    for (i = 0; i < 64; i++, rain++) {
        if (rain->fallF == 1) {
            rain->x -= rain->speedX + piranhasPursuit_RainSpeedX;
            rain->y -= rain->speedY;
            rain->scale += 0.05;
            if (rain->y <= -80.0) {
                rain->fallF = 0;
                rain->scale = 0.5f;
                rain->y = -0.0f;
            }
        } else {
            rain->x -= rain->speedX + piranhasPursuit_RainSpeedX;
            rain->y += rain->speedY * 1.0;
            if (rain->y >= 160.0) {
                rain->fallF = 1;
                rain->x = piranhasPursuit_Rand2(1400) + -600.0;
                rain->y = piranhasPursuit_Rand2(240) + 660.0;
                rain->z = piranhasPursuit_Rand2(800) + -200.0;
                rain->depth = (rain->z - -200.0) / 800.0;
                if (rain->depth > 1.0) {
                    rain->depth = 1.0f;
                } else if (rain->depth < 0.0) {
                    rain->depth = 0.0f;
                }
                rain->scale = (f32) piranhasPursuit_Rand2(50) * 0.01 + 1.5;
                scale = (f32) piranhasPursuit_Rand2(40) * 0.01 + 1.0;
                rain->speedX = scale * 20.0;
                rain->speedY = scale * 80.0;
            }
        }
        head = rain->vtx[bufNo];
        tail = head + 1;
        if (rain->fallF == 1) {
            head->ob[0] = rain->x;
            head->ob[1] = rain->y;
            head->ob[2] = rain->z;
            head->cn[3] = rain->depth * 100.0 + 120.0;
            fade = ratio * rain->y;
            fade = 1.0 - fade;
            if (fade > 1.0) {
                fade = 1.0f;
            } else if (fade < 0.0) {
                fade = 0.0f;
            }
            head->cn[3] -= (u32) (fade * 100.0);
            tail->ob[0] = head->ob[0] + rain->scale * 20.0;
            tail->ob[1] = head->ob[1] + rain->scale * 80.0;
            tail->ob[2] = head->ob[2];
            tail->cn[3] = 0;
            if (head->ob[0] > tail->ob[0]) {
                tail->ob[0] = tail->ob[0] + 2.0 * (rain->scale * 20.0);
            }
        } else {
            head->ob[0] = rain->x;
            head->ob[1] = rain->y;
            head->ob[2] = rain->z;
            head->cn[3] = rain->depth * 100.0 + 20.0;
            tail->ob[0] = head->ob[0] + rain->scale * 20.0;
            tail->ob[1] = head->ob[1] - rain->scale * 80.0;
            tail->ob[2] = head->ob[2];
            tail->cn[3] = 0;
        }
    }
}

typedef struct { f32 no; } GrowStateWork;
// 0 = nothing, 1 = the rain has hit the plant, 2 = gets bigger.
extern GrowStateWork piranhasPursuit_GrowState;
// Water falls from the cloud. If the plant is under it, it gets bigger.
void piranhasPursuit_PourSet(f32 posX, f32 posY) {
    f32 x = posX - piranhasPursuit_StageX;
    PiranhaWork *piranha;
    omObjData *piranhaObj;
    f32 left;
    f32 width;

    PlaySound(839);
    piranha = &piranhasPursuit_PiranhaData;
    piranhaObj = piranhasPursuit_PiranhaObj;
    if (piranhasPursuit_RainObj->work[0] == 0) {
        piranhasPursuit_RainObj->work[0] = 15;
        piranhasPursuit_PourPos[0] = x;
        piranhasPursuit_PourPosY = posY;
        piranhasPursuit_PourPosZ = 20.0f;
        left = piranhaObj->trans.x;
        left -= piranhasPursuit_StageX;
        width = 3.0 - piranhaObj->scale.x;
        if ((left + width * 200.0 >= x) & (left < x)) {
            if (piranhasPursuit_GrowState.no == 0.0) {
                piranhasPursuit_GrowState.no = 1.0f;
                if (piranha->offsetGoal <= 0.0) {
                    piranha->offsetGoal = 400.0f;
                } else {
                    piranha->offsetGoal += 400.0;
                }
                if (piranha->offsetGoal > 600.0) {
                    piranha->offsetGoal = 600.0f;
                }
            }
        }
    }
}

void piranhasPursuit_RainKill(void) {
    u16 i;

    HuMemDirectFree(piranhasPursuit_RainData);
    for (i = 0; i < Hu3DBufNum; i++) {
        HuMemDirectFree(piranhasPursuit_RainDl[i]);
    }
}

void piranhasPursuit_PiranhaInit(omObjData *arg0);

void piranhasPursuit_PiranhaCreate(void) {
    piranhasPursuit_PiranhaObj = omAddObj(2, 8, 0, -1, &piranhasPursuit_PiranhaInit);
}

s32 Hu3DMotionObjBake(s16, s16, char *);
// Position of the plant's mouth for each frame of the motion.
extern s32 piranhasPursuit_MouthPosBake;
// 0 = comes out of the ground, 1 = runs, 2 = jumps, 3 = the runner has got away, 4 = bites, 5 = eats the player, 6 =
// spits the player out, 7 = end.
extern s16 piranhasPursuit_PiranhaState;
extern s32 piranhasPursuit_PiranhaSpeedY;
extern f32 piranhasPursuit_PiranhaBaseX;
extern f32 piranhasPursuit_PiranhaOffsetX;
extern f32 piranhasPursuit_PiranhaOffsetGoal;
extern s16 piranhasPursuit_PiranhaTime;
extern s16 piranhasPursuit_PiranhaCount;
extern f32 piranhasPursuit_PiranhaScaleGoal;
extern f32 piranhasPursuit_PiranhaScale;
extern s16 piranhasPursuit_PiranhaMotNo;
extern s16 piranhasPursuit_PiranhaGrowF;
void piranhasPursuit_PiranhaMain(omObjData *arg0);
void piranhasPursuit_PiranhaMotSet(omObjData *arg0, s16 arg1, s16 arg2);

// Loads the plant and bakes the position of its mouth.
void piranhasPursuit_PiranhaInit(omObjData *obj) {
    PiranhaMotTbl *motTbl;

    obj->func_ptr = piranhasPursuit_PiranhaMain;
    motTbl = (PiranhaMotTbl *) &piranhasPursuit_PiranhaData;
    obj->model[0] = LoadFormFile(0x45000A, 0x9D);
    obj->model[1] = LoadFormFile(0x45000B, 0x9D);
    obj->model[2] = LoadFormFile(0x45000C, 0x9D);
    obj->model[3] = LoadFormFile(0x45000D, 0x9D);
    obj->model[4] = LoadFormFile(0x45000E, 0x9D);
    obj->model[5] = LoadFormFile(0x45000F, 0x9D);
    obj->model[6] = LoadFormFile(0x450010, 0x9D);
    obj->model[7] = LoadFormFile(6, 0x99);
    piranhasPursuit_PiranhaMotInit(obj->model[0], 0, motTbl, 0);
    piranhasPursuit_PiranhaMotInit(obj->model[1], 1, motTbl, -1);
    piranhasPursuit_PiranhaMotInit(obj->model[2], 2, motTbl, 0x6E);
    piranhasPursuit_PiranhaMotInit(obj->model[3], 3, motTbl, -1);
    piranhasPursuit_PiranhaMotInit(obj->model[4], 4, motTbl, -1);
    piranhasPursuit_PiranhaMotInit(obj->model[5], 5, motTbl, 0);
    piranhasPursuit_PiranhaMotInit(obj->model[6], 6, motTbl, -1);
    piranhasPursuit_PiranhaMotSet(obj, 0, 1);
    HmfModelData[obj->model[0]].motionSpeed = 0.0f;
    piranhasPursuit_PiranhaState = 0;
    piranhasPursuit_MouthPosBake = Hu3DMotionObjBake(obj->model[4], 2, "pa_tst6-item_fook");
    piranhasPursuit_ObjPosInit(obj);
    obj->scale.x = obj->scale.y = obj->scale.z = 0.5f;
    obj->trans.x = -16700.0f;
    obj->trans.y = -80.0f;
    obj->rot.y = 89.0f;
    piranhasPursuit_PiranhaTime = 0;
    piranhasPursuit_PiranhaSpeedY = 0;
    piranhasPursuit_PiranhaCount = 0;
    piranhasPursuit_PiranhaGrowF = 0;
    piranhasPursuit_PiranhaScaleGoal = piranhasPursuit_PiranhaScale = 0.5f;
    piranhasPursuit_PiranhaMotNo = 0;
    piranhasPursuit_PiranhaBaseX = obj->trans.x;
    piranhasPursuit_PiranhaOffsetX = piranhasPursuit_PiranhaOffsetGoal = 0.0f;
}

extern s16 piranhasPursuit_PlayerBackF;
extern s16 piranhasPursuit_CaughtMotF;
extern s16 piranhasPursuit_LandVibF;
typedef struct {
    char pad_00[8];
    Matrix4f *mtx;
} MouthPos;
typedef struct {
    char pad_00[0x58];
    s8 playerNo;
} CaughtWork;
void MtxRotateX(Mat4 mtx, f32 angle);
void MgPlayerEffectPlay(omObjData *obj, u8 index, f32 x, f32 y, f32 z, f32 rotX, f32 rotY);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
void piranhasPursuit_PiranhaJumpCheck(omObjData *arg0);
s32 piranhasPursuit_PlayerObstacleCheck(omObjData *arg0);
void piranhasPursuit_PiranhaGrowMain(omObjData *arg0);
void piranhasPursuit_PiranhaOffsetMain(omObjData *arg0);
s32 piranhasPursuit_ParticleCreate(u16 arg0, f32 arg1, f32 arg2, f32 arg3, u16 arg4);

// Runs the plant.
void piranhasPursuit_PiranhaMain(omObjData *obj) {
    PiranhaWork *piranha = &piranhasPursuit_PiranhaData;
    HmfModel *model;
    HmfModel *mouth;
    CaughtWork *work;
    s16 isMoving = 0;
    s16 i;
    s32 limit;
    omObjData *playerObj;
    f32 frame;
    f32 offset;
    f32 height;

    obj->trans.x = piranhasPursuit_PiranhaBaseX + piranhasPursuit_PiranhaOffsetX;
    switch (piranhasPursuit_PiranhaState) {
        case 0:
            piranha->baseX = obj->trans.x = -16700.0f;
            if (piranha->time < 10) {
                piranha->time++;
            } else if (piranha->time == 10) {
                piranhasPursuit_PiranhaMotSet(obj, 4, 1);
                HmfModelData[obj->model[4]].motionTime = 49.0f;
                piranha->time++;
            } else if (piranha->time < 20) {
                HmfModelData[obj->model[0]].motionSpeed = 1.0f;
                piranha->time++;
                if (piranha->count++ >= 5) {
                    piranha->count = 0;
                }
                obj->rot.y = sindf((f32) piranha->count * 18.0) * 60.0 + 89.0;
                if (piranhasPursuit_PiranhaOutF == 0) {
                    if (piranha->time == 12) {
                        piranhasPursuit_ParticleCreate(2, obj->trans.x - 30.0, -10.0f, obj->trans.z, 8);
                        piranhasPursuit_ParticleCreate(2, obj->trans.x - 24.0, -10.0f, obj->trans.z, 8);
                        PlaySound(857);
                    } else {
                    offset = (f32) piranhasPursuit_Rand2(30) * 0.1 - 1.75;
                    offset *= 20.0f;
                    piranhasPursuit_ParticleCreate(2, obj->trans.x - offset, -10.0f, obj->trans.z, 8);
                    if (piranha->time & 1) {
                    offset = (f32) piranhasPursuit_Rand2(30) * 0.1 - 1.75;
                    offset *= 20.0f;
                    piranhasPursuit_ParticleCreate(2, obj->trans.x - offset, -10.0f, obj->trans.z, 8);
                    }
                    if (piranha->time & 3) {
                    offset = (f32) piranhasPursuit_Rand2(30) * 0.1 - 1.75;
                    offset *= 20.0f;
                    height = (f32) piranhasPursuit_Rand2(30) * 0.1 - 1.75;
                    height *= 20.0f;
                    piranhasPursuit_ParticleCreate(3, offset + obj->trans.x, -height * 0.5, obj->trans.z, 8);
                    }
                    }
                }
            } else if (piranha->time == 20) {
                obj->trans.y += 1.6;
                if (piranha->count++ >= 11) {
                    piranha->count = 0;
                }
                obj->rot.y = sindf((f32) piranha->count * 18.0) * 60.0 + 89.0;
                if (HmfModelData[obj->model[4]].motionTime >= 124.0) {
                    HmfModelData[obj->model[4]].motionTime = 0.0f;
                    piranhasPursuit_PiranhaMotSet(obj, 0, 1);
                    HmfModelData[obj->model[0]].motionSpeed = 0.25f;
                    piranhasPursuit_PiranhaOutF = 1;
                }
                if (obj->trans.y >= -30.0) {
                    obj->trans.y = -30.0f;
                    piranha->count = 0;
                    HmfModelData[obj->model[0]].motionSpeed = 1.0f;
                    piranha->time++;
                }
                if (piranhasPursuit_PiranhaOutF == 0) {
                    offset = (f32) piranhasPursuit_Rand2(30) * 0.1 - 1.75;
                    offset *= 20.0f;
                    piranhasPursuit_ParticleCreate(2, offset + obj->trans.x, -10.0f, obj->trans.z, 8);
                    if (piranha->count & 1) {
                    offset = (f32) piranhasPursuit_Rand2(30) * 0.1 - 1.75;
                    offset *= 20.0f;
                    piranhasPursuit_ParticleCreate(2, obj->trans.x - offset, -10.0f, obj->trans.z, 8);
                    }
                    if (piranha->count & 3) {
                    offset = (f32) piranhasPursuit_Rand2(30) * 0.1 - 1.75;
                    offset *= 20.0f;
                    height = (f32) piranhasPursuit_Rand2(30) * 0.1 - 1.75;
                    height *= 20.0f;
                    piranhasPursuit_ParticleCreate(3, offset + obj->trans.x, -height * 0.5, obj->trans.z, 8);
                    }
                }
            } else {
                piranha->time++;
                if (piranha->time == 22) {
                    if (piranha->count++ < 10) {
                        MgPlayerEffectPlay(MgPlayerObjs[0], 4, obj->trans.x - 80.0, obj->trans.y, obj->trans.z, 0.0f, 0.0f);
                    }
                } else if (piranha->time >= 29) {
                    piranha->time = 21;
                }
                if (piranhasPursuit_RunnerObj != NULL && piranhasPursuit_BackState == 2) {
                    obj->trans.y = -30.0f;
                    obj->rot.y = 89.0f;
                    piranha->time = piranha->count = 0;
                    piranha->state = 1;
                    piranhasPursuit_ParticleF = 0;
                }
            }
            break;
        case 1:
            isMoving = 1;
            obj->trans.y = -30.0f;
            piranha->time++;
            limit = 30;
            if (piranha->count < 4) {
                limit = 60;
            }
            if (piranha->time >= limit) {
                piranhasPursuit_PiranhaMotSet(obj, 3, 0);
                piranha->state = 4;
                piranha->time = 0;
                piranha->count++;
                if (piranha->count >= 4) {
                    piranha->count = 0;
                }
            }
            if (piranhasPursuit_RunnerObj != NULL) {
                if (piranhasPursuit_RunnerObj->trans.x < obj->trans.x) {
                    obj->rot.y = piranhasPursuit_AngleStepGet(271.0f, obj->rot.y, 20.0f) + obj->rot.y;
                    if (obj->rot.y > 360.0) {
                        obj->rot.y -= 360.0;
                    } else if (obj->rot.y < 0.0) {
                        obj->rot.y += 360.0;
                    }
                } else if (obj->rot.y != 89.0) {
                    obj->rot.y = piranhasPursuit_AngleStepGet(89.0f, obj->rot.y, 20.0f) + obj->rot.y;
                    if (obj->rot.y > 360.0) {
                        obj->rot.y -= 360.0;
                    } else if (obj->rot.y < 0.0) {
                        obj->rot.y += 360.0;
                    }
                }
                if (piranhasPursuit_RunnerObj->trans.x < obj->trans.x + 100.0f) {
                piranhasPursuit_PiranhaMotSet(obj, 3, 0);
                piranha->state = 4;
                piranha->time = 0;
                piranha->count++;
                if (piranha->count >= 4) {
                    piranha->count = 0;
                }
                }
            }
            piranhasPursuit_PiranhaJumpCheck(obj);
            break;
        case 2:
            piranha->time++;
            obj->trans.y += piranha->speedY;
            piranha->speedY -= 4.0;
            isMoving = 1;
            if (obj->trans.y < 0.0) {
                obj->trans.y = piranha->speedY = 0.0f;
                piranhasPursuit_PiranhaMotSet(obj, 0, 1);
                piranha->state = 1;
            }
            piranhasPursuit_PiranhaJumpCheck(obj);
            break;
        case 3:
            if (obj->trans.y > 0.0) {
                obj->trans.y -= 20.0;
            } else if (obj->trans.y < 0.0) {
                obj->trans.y = 0.0f;
            }
            break;
        case 4:
            isMoving = 1;
            obj->trans.y = -30.0f;
            model = &HmfModelData[obj->model[3]];
            if (model->motionTime >= model->motionStart) {
                piranhasPursuit_PiranhaMotSet(obj, 0, 1);
                piranha->state = 1;
            }
            playerObj = piranhasPursuit_RunnerObj;
            if (playerObj != NULL) {
                if (piranhasPursuit_RunnerObj->trans.x < obj->trans.x) {
                    obj->rot.y = piranhasPursuit_AngleStepGet(271.0f, obj->rot.y, 20.0f) + obj->rot.y;
                    if (obj->rot.y > 360.0) {
                        obj->rot.y -= 360.0;
                    } else if (obj->rot.y < 0.0) {
                        obj->rot.y += 360.0;
                    }
                } else if (obj->rot.y != 89.0) {
                    obj->rot.y = piranhasPursuit_AngleStepGet(89.0f, obj->rot.y, 20.0f) + obj->rot.y;
                    if (obj->rot.y > 360.0) {
                        obj->rot.y -= 360.0;
                    } else if (obj->rot.y < 0.0) {
                        obj->rot.y += 360.0;
                    }
                }
            }
            if (piranhasPursuit_RunnerObj != NULL) {
                if (piranhasPursuit_CaughtF == 0) {
                    piranhasPursuit_PiranhaJumpCheck(obj);
                    break;
                }
                piranhasPursuit_PiranhaMotSet(obj, 4, 0);
                HmfModelData[obj->model[4]].motionTime = 24.0f;
                piranha->state = 5;
                if (piranhasPursuit_CaughtMotF == 0) {
                    if (((s32 (*)(omObjData *, u16)) MgPlayerMotionSet)(piranhasPursuit_RunnerObj, 35) != 0) {
                        piranhasPursuit_CaughtMotF = 1;
                    }
                }
            }
            if (piranhasPursuit_CaughtF == 0) {
                piranhasPursuit_PiranhaJumpCheck(obj);
            }
            break;
        case 5:
            model = &HmfModelData[piranhasPursuit_RunnerObj->model[0]];
            mouth = &HmfModelData[obj->model[4]];
            work = piranhasPursuit_RunnerObj->data;
            frame = mouth->motionTime;
            offset = (obj->scale.y - 0.5) * 100.0 * 0.3;
            obj->trans.y = -offset;
            obj->rot.y = piranhasPursuit_AngleStepGet(89.0f, obj->rot.y, 20.0f) + obj->rot.y;
            if (obj->rot.y > 360.0) {
                obj->rot.y -= 360.0;
            } else if (obj->rot.y < 0.0) {
                obj->rot.y += 360.0;
            }
            if (piranhasPursuit_CaughtMotF == 0) {
                if (((s32 (*)(omObjData *, u16)) MgPlayerMotionSet)(piranhasPursuit_RunnerObj, 35) != 0) {
                    piranhasPursuit_CaughtMotF = 1;
                }
            }
            if (frame >= 246.0f) {
                piranha->state = 6;
                HuMtxIdentF(model->mtx);
                omSetTra(piranhasPursuit_RunnerObj, obj->trans.x + obj->scale.x * 200.0, obj->trans.y + obj->scale.y * 50.0, 0.0f);
                omSetRot(piranhasPursuit_RunnerObj, 0.0f, 90.0f, 300.0f);
                piranhasPursuit_ModelPosSet(piranhasPursuit_RunnerObj->model[0], piranhasPursuit_RunnerObj);
                piranha->count = 0;
                piranha->speedY = -100.0f;
            } else {
                if ((frame >= 96.0f) & (frame <= 98.0f)) {
                    PlaySound(849);
                }
                piranhasPursuit_ObjPosCopy(piranhasPursuit_RunnerObj, obj);
                omSetSca(piranhasPursuit_RunnerObj, 1.0f, 1.0f, 1.0f);
                Hu3DMtxCopy(model->mtx, ((MouthPos *) piranhasPursuit_MouthPosBake)->mtx[(u16) (frame * 0.5)]);
                switch (GwPlayer[work->playerNo].character) {
                    case 0:
                        MtxRotateX(model->mtx, -45.0f);
                        break;
                    case 1:
                        MtxRotateX(model->mtx, -60.0f);
                        MtxTranslate(model->mtx, 0.0f, 40.0f, 20.0f);
                        break;
                    case 2:
                        MtxRotateX(model->mtx, 270.0f);
                        MtxTranslate(model->mtx, 0.0f, -0.0f, 40.0f);
                        break;
                    case 3:
                        MtxRotateX(model->mtx, -80.0f);
                        break;
                    case 4:
                        MtxRotateX(model->mtx, -90.0f);
                        MtxTranslate(model->mtx, 0.0f, 20.0f, 0.0f);
                        break;
                    case 5:
                        MtxRotateX(model->mtx, 250.0f);
                        MtxTranslate(model->mtx, 0.0f, 0.0f, 20.0f);
                        break;
                }
                model->mtx[3][0] *= obj->scale.x;
                model->mtx[3][1] *= obj->scale.y;
                model->mtx[3][2] *= obj->scale.z;
            }
            break;
        case 6:
            model = &HmfModelData[piranhasPursuit_RunnerObj->model[0]];
            mouth = &HmfModelData[obj->model[4]];
            work = piranhasPursuit_RunnerObj->data;
            frame = mouth->motionTime;
            if (!(mouth->attr & 4) && frame >= piranha->mot[4].timeMax) {
                piranhasPursuit_PiranhaMotSet(obj, 5, 1);
            }
            if (piranhasPursuit_CaughtMotF == 0) {
                if (((s32 (*)(omObjData *, u16)) MgPlayerMotionSet)(piranhasPursuit_RunnerObj, 35) != 0) {
                    piranhasPursuit_CaughtMotF = 1;
                }
            }
            piranhasPursuit_RunnerObj->rot.z = piranhasPursuit_AngleStepGet(0.0f, piranhasPursuit_RunnerObj->rot.z, 10.0f) + piranhasPursuit_RunnerObj->rot.z;
            if (piranhasPursuit_RunnerObj->rot.z > 360.0) {
                piranhasPursuit_RunnerObj->rot.z -= 360.0;
            } else if (piranhasPursuit_RunnerObj->rot.z < 0.0) {
                piranhasPursuit_RunnerObj->rot.z += 360.0;
            }
            if (piranhasPursuit_PlayerBackF != 0) {
                piranhasPursuit_RunnerObj->trans.x -= 10.0;
            } else {
                piranhasPursuit_RunnerObj->trans.x += 10.0;
            }
            piranhasPursuit_RunnerObj->trans.y += piranha->speedY;
            piranha->speedY -= 10.0;
            HuMtxIdentF(model->mtx);
            MtxRotateX(model->mtx, -60.0f);
            if (piranhasPursuit_RunnerObj->trans.y <= 0.0) {
                piranhasPursuit_RunnerObj->trans.y = 0.0f;
                MgPlayerEffectPlay(piranhasPursuit_RunnerObj, 8, piranhasPursuit_RunnerObj->trans.x, piranhasPursuit_RunnerObj->trans.y, piranhasPursuit_RunnerObj->trans.z, 0.0f, 0.0f);
                PlaySound(844);
                if (piranhasPursuit_LandVibF == 0) {
                    omVibrate(work->playerNo, 2, 2, 20);
                    piranhasPursuit_LandVibF = 1;
                }
                HmfModelData[piranhasPursuit_RunnerObj->model[8]].motionTime = 3.0f;
                switch (piranha->count) {
                    case 0:
                        piranha->speedY = 70.0f;
                        piranha->count++;
                        break;
                    case 1:
                        piranha->speedY = 50.0f;
                        piranha->count++;
                        break;
                    default:
                        HuMtxIdentF(model->mtx);
                        piranha->state = 7;
                        piranha->time = 0;
                        break;
                }
            }
            if ((s16) piranhasPursuit_PlayerObstacleCheck(piranhasPursuit_RunnerObj) != 0) {
                piranha->speedY = 30.0f;
                piranha->count = 2;
                piranhasPursuit_PlayerBackF = 1;
                MgPlayerEffectPlay(piranhasPursuit_RunnerObj, 7, piranhasPursuit_RunnerObj->trans.x, piranhasPursuit_RunnerObj->trans.y, piranhasPursuit_RunnerObj->trans.z, 30.0f, 30.0f);
                PlaySound(844);
            }
            piranhasPursuit_ModelPosSet(piranhasPursuit_RunnerObj->model[0], piranhasPursuit_RunnerObj);
            break;
        case 7:
            piranhasPursuit_CaughtF = 2;
            break;
    }
    piranhasPursuit_PiranhaGrowMain(obj);
    for (i = 0; i < 7; i++) {
        piranhasPursuit_ModelPosSet(obj->model[i], obj);
        piranhasPursuit_PiranhaMotLoopMain(obj->model[i]);
    }
    Hu3DModelPosSet(obj->model[7], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[7], obj->scale.x, obj->scale.y, obj->scale.z);
    if (isMoving != 0) {
        if (piranhasPursuit_PiranhaMoveF != 0) {
            piranhasPursuit_PiranhaOffsetMain(obj);
        }
        if (piranhasPursuit_PiranhaSpeed < piranhasPursuit_PiranhaSpeedMax) {
            piranhasPursuit_PiranhaSpeed += 0.25;
        } else {
            piranhasPursuit_PiranhaSpeed = piranhasPursuit_PiranhaSpeedMax;
        }
        piranha->baseX += piranhasPursuit_PiranhaSpeed;
        piranhasPursuit_ScrollX = obj->trans.x + 700.0 - piranha->offsetX;
        piranhasPursuit_RainSpeedX = piranhasPursuit_PiranhaSpeed;
    } else {
        piranhasPursuit_RainSpeedX = 0.0f;
    }
    if (piranhasPursuit_CaughtF != 0 && piranhasPursuit_GoalF != 0) {
        piranhasPursuit_RainSpeedX = 0.0f;
    }
}

// Changes the motion of the plant.
void piranhasPursuit_PiranhaMotSet(omObjData *obj, s16 motNo, s16 loopF) {
    PiranhaWork *piranha = &piranhasPursuit_PiranhaData;
    u16 i;
    s16 index;

    piranhasPursuit_PiranhaMotNo = motNo;
    for (i = 0; i < 7; i++) {
        Hu3DModelAttrChange(obj->model[i], 4, 4);
    }
    index = 0;
    if (motNo == 3 || motNo == 4) {
        index = motNo;
    }
    Hu3DModelAttrChange(obj->model[index], 4, 0);
    if (loopF != 0) {
        piranhasPursuit_PiranhaMotLoop(obj->model[index], &piranha->mot[motNo], 1);
    } else {
        piranhasPursuit_PiranhaMotPlay(obj->model[index], &piranha->mot[motNo], 1);
    }
}

// Jumps before an obstacle, and stops at the goal.
void piranhasPursuit_PiranhaJumpCheck(omObjData *obj) {
    PiranhaWork *piranha = &piranhasPursuit_PiranhaData;
    s16 index = piranhasPursuit_ObstacleNextGet(obj);
    s16 isLast = index == piranhasPursuit_GoalNo - 1;
    ObstacleWork *obstacle;

    if (index != -1) {
        obstacle = &piranhasPursuit_ObstacleTbl[index];
        switch (obstacle->kind) {
            case 1:
            case 2:
                if (obj->trans.y <= 0.0 && obstacle->x - 100.0f < obj->trans.x) {
                    piranha->speedY = 40.0f;
                    if (isLast == 1) {
                        piranhasPursuit_PiranhaMoveF = 0;
                        if (obj->scale.y < 1.0) {
                            piranha->speedY *= 1.2;
                        }
                    }
                    if (piranha->growF == 0) {
                        piranhasPursuit_PiranhaMotSet(obj, 1, 0);
                    }
                    obj->trans.y = 0.0f;
                    piranha->state = 2;
                }
                break;
            case 3:
                if (obj->trans.y <= 0.0 && obstacle->x - 120.0 < obj->trans.x) {
                    piranha->speedY = 40.0f;
                    if (piranha->growF == 0) {
                        piranhasPursuit_PiranhaMotSet(obj, 1, 0);
                    }
                    obj->trans.y = 0.0f;
                    piranha->state = 2;
                }
                break;
            case 5:
                if (obstacle->x - 50.0 < obj->trans.x) {
                    piranhasPursuit_GoalF = 1;
                    piranhasPursuit_ParticleF = 1;
                    piranhasPursuit_PiranhaMotSet(obj, 2, 1);
                    piranha->state = 3;
                    HmfModelData[obj->model[0]].motionTime = 24.0f;
                    PlaySound(0x34D);
                    MgPlayerEffectPlay(piranhasPursuit_RunnerObj, 7, obj->trans.x, 500.0f, obj->trans.z, 0.0f, 60.0f);
                }
                break;
        }
    }
}

typedef struct { s16 stat; s16 kind; f32 radius; char pad_08[0x2C]; f32 hitX; f32 hitY; } ObstacleRadius;

// Returns 1 when the player is on an obstacle, and puts the player on top of it.
s32 piranhasPursuit_PlayerObstacleCheck(omObjData *obj) {
    ObstacleRadius *obstacle = (ObstacleRadius *) piranhasPursuit_ObstacleNearXGet(obj);
    f32 dx;
    f32 dy;

    if (obstacle != NULL && obstacle->kind < 4) {
        if (obstacle->kind > 0 && obstacle->stat != 0) {
            dx = obj->trans.x - obstacle->hitX;
            dy = obj->trans.y - obstacle->hitY;
            if (sqrtf(dx * dx + dy * dy) <= obstacle->radius) {
                obj->trans.y = cosdf(dx / obstacle->radius * 90.0) * obstacle->radius + obstacle->hitY;
                return 1;
            }
        }
    }
    return 0;
}

void Hu3DMotionBakeKill(s32);

void piranhasPursuit_MouthPosKill(void) {
    Hu3DMotionBakeKill(piranhasPursuit_MouthPosBake);
}

// Whether the mouth of the plant reaches the player.
void piranhasPursuit_PiranhaBiteCheck(omObjData *playerObj, omObjData *obj) {
    PiranhaWork *piranha = &piranhasPursuit_PiranhaData;
    Vec2f diff;
    Vec2f playerPos;
    Vec2f target;
    s32 se;
    f32 frame;
    typeof(&HmfModelData[0]) models;

    if (playerObj != NULL && obj != NULL) {
        if (piranhasPursuit_PiranhaState == 4) {
            models = HmfModelData;
            frame = models[obj->model[3]].motionTime;
            if (((frame >= 15.0f) & (frame <= 17.0f)) || ((frame >= 63.0f) & (frame <= 65.0f))) {
                target.x = obj->trans.x + piranha->scale * 200.0;
            } else if ((frame >= 40.0f) & (frame <= 42.0f)) {
                target.x = obj->trans.x + piranha->scale * 250.0;
            } else {
                return;
            }
            PlaySound(0x34F);
            playerPos.x = piranhasPursuit_RunnerObj->trans.x;
            playerPos.y = playerObj->trans.y + 50.0;
            target.y = obj->trans.y + 50.0;
            diff.y = fabsf(target.y - playerPos.y);
            if (playerPos.x < target.x) {
                if (diff.y < piranha->scale * 100.0) {
                    if (piranha->scale <= 0.6) {
                        se = 0x349;
                    } else if (piranha->scale <= 1.3) {
                        se = 0x34A;
                    } else {
                        se = 0x34B;
                    }
                    if (se != -1) {
                        HuAudFXPlayPlayerChecked(se, 0);
                    }
                    piranhasPursuit_CaughtF = 1;
                }
            }
        }
    }
}

typedef struct { Vec2f scale[7]; } GrowScaleTbl;
extern s16 piranhasPursuit_GrowNum;
extern s16 piranhasPursuit_GrowStep;
extern s16 piranhasPursuit_GrowTime;

// Makes the plant bigger in small jumps after the rain.
void piranhasPursuit_PiranhaGrowMain(omObjData *obj) {
    GrowScaleTbl scaleTbl = { { { 0.0f, 0.2f }, { -0.1f, 0.2f }, { -0.2f, 0.3f }, { -0.1f, 0.3f }, { 0.0f, 0.4f }, { 0.1f, 0.4f }, { 0.0f, 0.0f } } };
    f32 rate;
    f32 start;
    f32 end;
    f32 wave;
    PiranhaWork *piranha = &piranhasPursuit_PiranhaData;

    if (piranhasPursuit_GrowState.no != 0.0) {
        if (piranhasPursuit_GrowState.no == 1.0) {
            if ((u16) piranhasPursuit_PiranhaMotNo < 2) {
                piranhasPursuit_PiranhaMotSet(obj, 6, 0);
            }
            if (piranha->scale < 1.5) {
                piranha->growF = 1;
                piranha->scaleGoal = piranha->scale + 0.2;
                piranhasPursuit_GrowState.no += 1.0f;
                piranhasPursuit_GrowNum++;
                if (piranhasPursuit_PiranhaSpeedMax < 24.1f) {
                    wave = sindf(piranhasPursuit_GrowNum * 18);
                    rate = wave * wave;
                    piranhasPursuit_PiranhaSpeedMax = rate * 4.0f + 20.1f;
                } else {
                    piranhasPursuit_PiranhaSpeedMax = 24.1f;
                }
                if (piranhasPursuit_GrowNum >= 5) {
                    piranhasPursuit_GrowNum = 0;
                }
            } else {
                piranha->growF = 1;
                piranha->scaleGoal = piranha->scale;
                piranhasPursuit_GrowState.no += 1.0f;
                piranhasPursuit_GrowNum++;
                if (piranhasPursuit_PiranhaSpeedMax < 25.6f) {
                    wave = sindf(piranhasPursuit_GrowNum * 45);
                    rate = wave * wave;
                    piranhasPursuit_PiranhaSpeedMax = rate * 1.5f + 24.1f;
                } else {
                    piranhasPursuit_PiranhaSpeedMax = 25.6f;
                }
            }
        } else {
            piranhasPursuit_GrowTime++;
            rate = (f32) piranhasPursuit_GrowTime * 0.2;
            if (piranhasPursuit_GrowStep & 1) {
                rate = 1.0 - rate;
            }
            start = piranha->scale + scaleTbl.scale[piranhasPursuit_GrowStep].x;
            end = piranha->scale + scaleTbl.scale[piranhasPursuit_GrowStep].y;
            if (piranhasPursuit_GrowTime >= 5) {
                piranhasPursuit_GrowTime = 0;
                piranhasPursuit_GrowStep++;
                if (piranhasPursuit_GrowStep >= 6) {
                    start = piranha->scale = piranha->scaleGoal;
                    rate = 0.0f;
                    piranhasPursuit_GrowState.no = 0.0f;
                    piranhasPursuit_GrowStep = 0;
                    piranha->growF = 0;
                    if (piranha->state == 1) {
                        piranhasPursuit_PiranhaMotSet(obj, 0, 1);
                    }
                }
            }
            obj->scale.x = obj->scale.y = obj->scale.z = start + rate * (end - start);
        }
    }
}

// Moves the plant to the side as far as PiranhaOffsetGoal, and back to 0 later.
void piranhasPursuit_PiranhaOffsetMain(omObjData *obj) {
    PiranhaWork *piranha = &piranhasPursuit_PiranhaData;

    if (piranhasPursuit_PiranhaOffsetGoal > 0.0) {
        if (piranhasPursuit_PiranhaOffsetX < piranhasPursuit_PiranhaOffsetGoal) {
            piranhasPursuit_PiranhaOffsetX += 13.333333333333334;
        } else {
            piranha->offsetGoal = 0.0f;
        }
    } else {
        if (piranha->offsetX > 0.0) {
            piranha->offsetX -= 13.333333333333334;
        } else {
            piranha->offsetX = 0.0f;
        }
    }
}

s32 piranhasPursuit_AnimLoad(s32 file) {
    s16 animNo;
    void *data;

    data = DataRead(file);
    animNo = SprAnimRead(data);
    DataClose(data);
    return animNo & 0xFFFF;
}

typedef struct { s16 spr; s16 kind; s16 unk_04; char pad_06[2]; f32 x; f32 y; f32 z; u16 time; u16 timeMax; } ParticleInitWork;
typedef struct { s16 spr; s16 kind; s32 unk_04; Vec pos; s16 time; } ParticleWork;
extern ParticleWork *piranhasPursuit_ParticleTbl;

// Creates the sprites of the particles.
void piranhasPursuit_ParticleInit(void) {
    ParticleInitWork *particle;
    u16 i;

    piranhasPursuit_ParticleTbl = HuMemDirectMalloc(0x300);
    particle = piranhasPursuit_ParticleTbl;
    for (i = 0; i < 32; i++, particle++) {
        particle->x = particle->y = particle->z = 0.0f;
        particle->kind = particle->unk_04 = 0;
        particle->time = 0;
        particle->spr = SprCreate(1, 0);
        SprAttrReset(particle->spr, 0, -1);
        SprAttrSet(particle->spr, 0, 0x9838);
        HuSprAnmModeSet(particle->spr, 0, 2);
    }
}

void HuSprAnmSpeedSet(s16 group, s16 member, f32 speed);
void SprPosPerspectiveSet(s16 group, s16 member, s16 cam, f32 x, f32 y, f32 z);

// Starts a particle in a free sprite.
s32 piranhasPursuit_ParticleCreate(u16 kind, f32 x, f32 y, f32 z, u16 time) {
    ParticleInitWork *particle = (ParticleInitWork *) piranhasPursuit_ParticleTbl;
    ParticleSpr *sprData;
    f32 scale;
    u16 i;

    for (i = 0; i < 32; i++, particle++) {
        if (particle->kind == 0) {
            particle->time = time;
            particle->timeMax = time;
            SprAnimSet(particle->spr, 0, piranhasPursuit_ParticleAnim[kind], 0);
            SprBankSet(particle->spr, 0, 0);
            particle->x = x;
            particle->y = y;
            particle->z = z;
            SprPosPerspectiveSet(particle->spr, 0, 0, particle->x, particle->y, particle->z);
            sprData = HuSprGet(particle->spr, 0);
            switch (kind) {
            case 2:
                particle->kind = 2;
                switch (piranhasPursuit_Rand2(3)) {
                case 0:
                    HuSprColorAlphaSet(particle->spr, 0, 232, 134, 51, 255);
                    break;
                case 1:
                    HuSprColorAlphaSet(particle->spr, 0, 182, 104, 37, 255);
                    break;
                default:
                    HuSprColorAlphaSet(particle->spr, 0, 132, 74, 23, 255);
                    break;
                }
                scale = (f32) piranhasPursuit_Rand2(15) * 0.1 + 1.5;
                sprData->scaleX = scale * sprData->scaleX;
                sprData->scaleY = scale * sprData->scaleY;
                sprData->y -= 40;
                HuSprAnmSpeedSet(particle->spr, 0, 1.0f);
                break;
            case 3:
                particle->kind = 3;
                switch (piranhasPursuit_Rand2(3)) {
                case 0:
                    HuSprColorAlphaSet(particle->spr, 0, 252, 174, 91, 200);
                    break;
                case 1:
                    HuSprColorAlphaSet(particle->spr, 0, 192, 124, 52, 200);
                    break;
                default:
                    HuSprColorAlphaSet(particle->spr, 0, 132, 74, 23, 200);
                    break;
                }
                scale = (f32) piranhasPursuit_Rand2(6) * 0.1 + 0.5;
                sprData->scaleX = scale * sprData->scaleX;
                sprData->scaleY = scale * sprData->scaleY;
                HuSprAnmSpeedSet(particle->spr, 0, 0.5f);
                break;
            case 4:
                particle->kind = 4;
                sprData->scaleX = sprData->scaleX * 14.0;
                sprData->scaleY = sprData->scaleY * 14.0;
                HuSprAnmSpeedSet(particle->spr, 0, 2.0f);
                HuSprColorSet(particle->spr, 0, 255, 255, 190);
                HuSprAlphaSet(particle->spr, 0, 255);
            default:
                particle->kind = 1;
                break;
            }
            SprAttrReset(particle->spr, 0, 0x8000);
            break;
        }
    }
    return 1;
}

typedef struct { char pad_00[0x14]; f32 scaleX; f32 scaleY; } ParticleScale;

// Moves the particles and ends the old ones.
void piranhasPursuit_ParticleMain(void) {
    ParticleWork *particle = piranhasPursuit_ParticleTbl;
    ParticleScale *sprData;
    u16 i;

    for (i = 0; i < 32; i++, particle++) {
        if (particle->kind != 0) {
            switch (particle->kind) {
                case 1:
                    SprPosPerspectiveSet(particle->spr, 0, 0, particle->pos.x, particle->pos.y, particle->pos.z);
                case 4:
                    SprPosPerspectiveSet(particle->spr, 0, 0, particle->pos.x, particle->pos.y, particle->pos.z);
                    sprData = HuSprGet(particle->spr, 0);
                    sprData->scaleX *= 14.0;
                    sprData->scaleY *= 14.0;
                default:
                    if (--particle->time <= 0) {
                        particle->kind = 0;
                        SprAttrSet(particle->spr, 0, 0x8000);
                    }
                    break;
            }
        }
    }
}

void piranhasPursuit_ParticleKill(void) {
    HuMemDirectFree(piranhasPursuit_ParticleTbl);
}
