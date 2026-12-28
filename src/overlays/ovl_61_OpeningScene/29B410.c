// The opening movie. The friends argue about who is the Super Star, until Toad sends them through the Warp Pipe
// into the adventure.

#include "common.h"
#include "29B410.h"
#include "engine/process.h"

s32 openingScene_MarioMotTbl[] = { 9, 0x10001, 0xE0008, 0xE0009, 0xE000A, 0xE000B, 0xE000C, 0xE000F, 0xE0010, 0xE0011 };
s32 openingScene_MarioRunMotTbl[] = { 3, 0x10003, 0xE000D, 0xE000E };
s32 openingScene_LuigiMotTbl[] = { 9, 0x20001, 0xE0013, 0xE001B, 0xE0015, 0xE0017, 0xE0018, 0xE0019, 0xE0014, 0xE001A };
s32 openingScene_LuigiRunMotTbl[] = { 5, 0x20003, 0xE0013, 0xE0016, 0x20001, 0xE001A };
s32 openingScene_PeachMotTbl[] = { 6, 0x60001, 0x60097, 0xE001D, 0xE001E, 0xE0020, 0xE0021 };
s32 openingScene_PeachRunMotTbl[] = { 2, 0x60003, 0xE001F };
s32 openingScene_YoshiMotTbl[] = { 9, 0x30001, 0xE0024, 0xE0025, 0xE0026, 0xE0027, 0xE0029, 0xE002A, 0xE002B, 0xE002C };
s32 openingScene_YoshiRunMotTbl[] = { 2, 0x30003, 0xE0028 };
s32 openingScene_WarioMotTbl[] = { 8, 0xE002D, 0xE002E, 0xE002F, 0xE0030, 0xE0031, 0xE0032, 0xE0033, 0x40001 };
s32 openingScene_WarioRunMotTbl[] = { 3, 0x40003, 0xE0034, 0xE0035 };
s32 openingScene_DonkeyMotTbl[] = { 7, 0xE0038, 0xE0039, 0xE003A, 0xE003D, 0xE003B, 0x50001, 0xE003E };
s32 openingScene_DonkeyRunMotTbl[] = { 2, 0x50003, 0xE003C };
s32 openingScene_KinopioMotTbl[] = { 6, 0xE0040, 0xE0041, 0xE0042, 0xE0043, 0xE003F, 0xE0044 };
s32 D_800FD050_OpeningScene = 0;

VillageModelData openingScene_VillageModelTbl[] = {
    { 0x90019, { 0.0f, 0.0f, 0.0f }, 0.0f, 1 },
    { 0x90000, { 0.0f, 378.0f, 0.0f }, 0.0f, 1 },
    { 0x9001B, { -900.0f, 95.0f, 50.0f }, 45.0f, 1 },
    { 0x9001C, { 1325.0f, 67.5f, 450.0f }, 0.0f, 0 },
    { 0x9001E, { 190.0f, 315.0f, -1350.0f }, 0.0f, 1 },
    { 0x9001D, { -400.0f, 35.0f, 985.0f }, 75.0f, 1 },
    { -1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0 }
};

OpeningCharData openingScene_TalkCharTbl[] = {
    { 25, (s32) openingScene_PeachMotTbl, { 0.0f, 0.0f, 0.0f }, 1 },
    { 26, (s32) openingScene_YoshiMotTbl, { 0.0f, 0.0f, 0.0f }, 1 },
    { 23, (s32) openingScene_MarioMotTbl, { 0.0f, 0.0f, 0.0f }, 1 },
    { 28, (s32) openingScene_DonkeyMotTbl, { 0.0f, 0.0f, 0.0f }, 1 },
    { 24, (s32) openingScene_LuigiMotTbl, { 0.0f, 0.0f, 0.0f }, 1 },
    { 27, (s32) openingScene_WarioMotTbl, { 0.0f, 0.0f, 0.0f }, 1 },
    { 7, (s32) openingScene_KinopioMotTbl, { 50.0f, 0.0f, 900.0f }, 1 },
    { -1, 0, { 0.0f, 0.0f, 0.0f }, 0 }
};

OpeningModelData openingScene_TalkModelTbl[] = {
    { 0xE0000, { 0.0f, 0.0f, 0.0f }, 0.0f, 0, 1 },
    { -1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0, 0 }
};

OpeningModelData openingScene_DepartModelTbl[] = {
    { 0xE0000, { 0.0f, 0.0f, 0.0f }, 0.0f, 0, 1 },
    { -1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0, 0 }
};

OpeningCharData openingScene_DepartCharTbl[] = {
    { 24, (s32) openingScene_LuigiRunMotTbl, { 0.0f, 0.0f, 180.0f }, 1 },
    { 27, (s32) openingScene_WarioRunMotTbl, { -150.0f, 0.0f, 180.0f }, 1 },
    { 28, (s32) openingScene_DonkeyRunMotTbl, { -300.0f, 0.0f, 180.0f }, 1 },
    { 23, (s32) openingScene_MarioRunMotTbl, { -450.0f, 0.0f, 180.0f }, 1 },
    { 25, (s32) openingScene_PeachRunMotTbl, { -600.0f, 0.0f, 180.0f }, 1 },
    { 26, (s32) openingScene_YoshiRunMotTbl, { -750.0f, 0.0f, 180.0f }, 1 },
    { 7, (s32) openingScene_KinopioMotTbl, { -375.0f, 0.0f, -600.0f }, 1 },
    { -1, 0, { 0.0f, 0.0f, 0.0f }, 0 }
};

// The place, and two models whose points are the paths of the camera and of its target.
OpeningModelData openingScene_RunModelTbl[] = {
    { 0xE0001, { 0.0f, 0.0f, 0.0f }, 0.0f, 0, 1 },
    { 0xE0002, { 0.0f, 0.0f, 0.0f }, 0.0f, 0, 0 },
    { 0xE0003, { 0.0f, 0.0f, 0.0f }, 0.0f, 0, 0 },
    { -1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0, 0 }
};

OpeningCharData openingScene_RunCharTbl[] = {
    { 24, (s32) openingScene_LuigiRunMotTbl, { -30.0f, 0.0f, 5014.5f }, 1 },
    { 27, (s32) openingScene_WarioRunMotTbl, { -0.7f, 0.0f, 3539.0f }, 1 },
    { 28, (s32) openingScene_DonkeyRunMotTbl, { 72.15f, 0.0f, 6164.0f }, 1 },
    { 25, (s32) openingScene_PeachRunMotTbl, { -23.85f, 0.0f, 8162.5f }, 1 },
    { 26, (s32) openingScene_YoshiRunMotTbl, { -93.25f, 0.0f, 7336.5f }, 1 },
    { -1, 0, { 0.0f, 0.0f, 0.0f }, 0 },
    { 23, (s32) openingScene_MarioRunMotTbl, { -0.0f, 0.0f, 0.0f }, 1 },
    { 7, (s32) openingScene_KinopioMotTbl, { 0.0f, 0.0f, 20600.0f }, 1 }
};

s32 openingScene_MarioFinalMotTbl[] = { 1, 0x10005 };
s32 openingScene_LuigiFinalMotTbl[] = { 1, 0x2000D };
s32 openingScene_PeachFinalMotTbl[] = { 1, 0x60005 };
s32 openingScene_YoshiFinalMotTbl[] = { 1, 0x3000D };
s32 openingScene_WarioFinalMotTbl[] = { 1, 0x4000D };
s32 openingScene_DonkeyFinalMotTbl[] = { 1, 0x5000D };
s32 openingScene_KinopioFinalMotTbl[] = { 1, 0x70001 };

void *openingScene_FinalMotTbl[7] = {
    openingScene_MarioFinalMotTbl, openingScene_LuigiFinalMotTbl, openingScene_YoshiFinalMotTbl,
    openingScene_PeachFinalMotTbl, openingScene_WarioFinalMotTbl, openingScene_DonkeyFinalMotTbl,
    openingScene_KinopioFinalMotTbl
};

Gfx openingScene_FadeDispList[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsDPSetRenderMode(G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2),
    gsDPSetPrimColor(0, 0, 0, 0, 0, 192),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureFilter(G_TF_POINT),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsSPEndDisplayList(),
};

Vec3s openingScene_StartCameraRot = { 0x43AA8000, 0x41E00000, 0 };
Vec3s openingScene_StartCameraTarget = { 0x42480000, 0, 0x44610000 };
TalkCameraPosData openingScene_TalkCameraPos = { 0x44075148, 0x44FF01EC, 0x45297971 };
TalkCameraGoalData openingScene_TalkCameraGoal = { 0x446C57AE, 0x43E7C7AE, 0x4204F5C3 };

typedef struct CameraPosArg {
/* 0x00 */ f32 x;
/* 0x04 */ f32 y;
/* 0x08 */ f32 z;
} CameraPosArg;

typedef struct CameraTargetArg {
/* 0x00 */ f32 x;
/* 0x04 */ f32 y;
/* 0x08 */ f32 z;
} CameraTargetArg;

typedef struct CameraUpArg {
/* 0x00 */ f32 x;
/* 0x04 */ f32 y;
/* 0x08 */ f32 z;
} CameraUpArg;

typedef struct ModelKillWork {
/* 0x00 */ s16 model;
/* 0x02 */ char pad_02[0x6];
/* 0x08 */ s16 shadow;
/* 0x0A */ char pad_0A[0x2];
/* 0x0C */ s32 shadowP;
} ModelKillWork;

typedef struct OpeningSprite {
    s16 group;
    s16 anim;
} OpeningSprite;

typedef struct ModelHideWork {
/* 0x00 */ s16 model;
/* 0x02 */ char pad_02[0x6];
/* 0x08 */ s16 shadow;
/* 0x0A */ char pad_0A[0x2];
/* 0x0C */ s32 shadowP;
} ModelHideWork;

typedef struct ModelPosWork {
/* 0x00 */ s16 model;
/* 0x02 */ char pad_02[0x6];
/* 0x08 */ s16 shadow;
} ModelPosWork;

typedef struct ModelPosArg {
/* 0x00 */ f32 x;
/* 0x04 */ f32 y;
/* 0x08 */ f32 z;
} ModelPosArg;

typedef struct ModelScaleWork {
/* 0x00 */ s16 model;
/* 0x02 */ char pad_02[0x6];
/* 0x08 */ s16 shadow;
} ModelScaleWork;

typedef struct ModelScaleArg {
/* 0x00 */ f32 x;
/* 0x04 */ f32 y;
/* 0x08 */ f32 z;
} ModelScaleArg;

typedef struct ModelRotArg {
/* 0x00 */ f32 x;
/* 0x04 */ f32 y;
/* 0x08 */ f32 z;
} ModelRotArg;

extern s32 openingScene_CameraUp;
// Lower half of MesWin.
extern s16 openingScene_MesWinNo;

typedef struct OpeningColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} OpeningColor;

extern OpeningColor openingScene_FadeColor;

f32 HuCurveInterp(f32 *, f32 *, f32);
void openingScene_KinopioSwayMain(omObjData *arg0);
s32 HuGetPadInserted(s16);
void openingScene_CameraPosSet(f32, f32, f32);
void openingScene_CameraTargetSet(f32, f32, f32);
void openingScene_CameraUpSet(f32, f32, f32);
void openingScene_CharMove(Object *arg0, Vec3f *arg1, f32 arg2);
s16 openingScene_ModelCreate(ModelCreateWork *arg0, s32 arg1, s32 arg2, ModelPosArg *arg3, s32 arg4);
Object *openingScene_CharCreate(s32 arg0, void *arg1);
void openingScene_ModelRotSet(s16 *arg0, ModelRotArg *arg1);
void openingScene_ModelHide(ModelHideWork *arg0);
void openingScene_SpriteCreate(SpriteCreateWork *arg0, s32 arg1, u16 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void openingScene_SpriteShow(s16 *arg0);
void openingScene_PathPosGet(s16 arg0, f32 arg1, f32 arg2, Vec3f *arg3);
omObjData *openingScene_FadeInCreate(s32 arg0);
s32 openingScene_ModelKill(ModelKillWork *arg0);
void openingScene_SpriteKill(OpeningSprite *sprite);
void openingScene_SlotKillAll(void);
void SLInitMesDispOff(void);
void guNormalize(f32 *x, f32 *y, f32 *z);
void guRotateF(f32 mf[4][4], f32 a, f32 x, f32 y, f32 z);
void guMtxXFMF(f32 mf[4][4], f32 x, f32 y, f32 z, f32 *ox, f32 *oy, f32 *oz);
void openingScene_VecLerp(Vec3f *arg0, Vec3f *arg1, f32 time, Vec3f *arg3);
omObjData *openingScene_FadeOutCreate(s32 frames);
void openingScene_MesShow(void *arg0, s32 arg1);
omObjData *openingScene_KinopioSwayStart(void);
void openingScene_SpriteHide(s16 *arg0);
void openingScene_MesExec(s32 mes, s32 wait);
void openingScene_MesCloseWait(void);
void openingScene_JumpScene(void);
void openingScene_LandScene(void);
void openingScene_KinopioScene(void);
void openingScene_CourageScene(void);
SpriteAnimWork *HuSprGet(s16 group, s16 member);
s32 openingScene_SlotInit(void);

// Starts the overlay: sets up the systems and creates the objects.
void openingScene_OvlEntry(void) {
    Vec3s rot;
    Vec3s target;
    omObjData* obj;

    pfWinCloseAll();
    omdispinfo = 0;
    omDbgWinNo = -1;
    omSysPauseEnableFlag = 1;
    InitCameras(1);
    Hu3DAnimInit(1);
    HmfSprInit(25);
    omInitObjMan(50, 20);
    omSysObjInit();
    HuWinInit();
    SLInitMesCreate();
    
    rot = openingScene_StartCameraRot;
    target = openingScene_StartCameraTarget;

    openingScene_CameraAngleSet(&rot, &target, 1200.0f);
    openingScene_CameraPerspectiveSet(20.0f, 80.0f, 8000.0f);
    obj = omAddObj(0x7FDA, 0, 0, -1, openingScene_CameraMain);
    omSetStatBit(obj, 0xA0);
    openingScene_CameraMain(obj);
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, 50.0f, 50.0f, 100.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightColorSet(3, 0, 0, 0);
    openingScene_Proc[1] = omAddPrcObj(&openingScene_Main, 0x300, 0x2000, 0);
}

// Turns Toad to the next character every 80 frames.
void openingScene_KinopioLookMain(omObjData* obj) {
    if (obj->work[1] != 0) {
        obj->work[1]--;
        return;
    }
    
    obj->work[0]++;
    
    if (obj->work[0] >= 7) {
        obj->work[0] = 0;
    }
    
    obj->work[1] = 0x50;
    
    openingScene_CharTurn(openingScene_CharObj[6], &openingScene_CharObj[obj->work[0]]->coords, 40.0f);
}

omObjData* openingScene_KinopioLookStart(unkGlobalStruct_00* kinopio) {
    omObjData* obj;

    obj = omAddObj(0x1000, 0, 0, -1, &openingScene_KinopioLookMain);
    omSetRot(obj, 0, 0, 0);
    omSetSca(obj, kinopio->unk_18 + kinopio->unk_0C, kinopio->unk_1C + kinopio->unk_10, kinopio->unk_20.floatingPoint + kinopio->unk_14);
    omSetTra(obj, D_80110450_OpeningScene->unk_0C, D_80110450_OpeningScene->unk_10, D_80110450_OpeningScene->unk_14);
    obj->work[0] = 2;
    obj->work[1] = 48;
    obj->data = kinopio;
    return obj;
}

// Turns Toad up to 45 degrees to the left and right.
void openingScene_KinopioSwayMain(omObjData *obj) {
    f32 time = obj->rot.x;
    f32 angle;

    time = (time > 1.0f) ? time - 1.0f : time;
    angle = sindf(time * 360.0f) * 45.0f;
    openingScene_KinopioObj[0]->rot.x = cosdf(angle) * obj->trans.x + sindf(angle) * obj->trans.z;
    openingScene_KinopioObj[0]->rot.y = openingScene_KinopioObj[0]->coords.y;
    openingScene_KinopioObj[0]->rot.z = -obj->trans.x * sindf(angle) + cosdf(angle) * obj->trans.z;
    time += 0.05f;
    obj->rot.x = time;
}

omObjData *openingScene_KinopioSwayStart(void) {
    omObjData *obj = omAddObj(0x1000, 0, 0, -1, openingScene_KinopioSwayMain);

    HuVecSubtract(&openingScene_KinopioObj[0]->rot, &openingScene_CameraPos, &openingScene_KinopioObj[0]->coords);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, openingScene_KinopioObj[0]->coords.x, openingScene_KinopioObj[0]->coords.y, openingScene_KinopioObj[0]->coords.z);
    omSetTra(obj, openingScene_KinopioObj[0]->rot.x, openingScene_KinopioObj[0]->rot.y, openingScene_KinopioObj[0]->rot.z);
    obj->work[0] = 6;
    obj->data = openingScene_KinopioObj[0];
    return obj;
}

// The friends stand in a circle and talk about who is the Super Star. Then all argue.
void openingScene_TalkScene(void) {
    Vec3f rot;
    OpeningModel models[16];
    OpeningSprite sprite[80];
    Vec3f camera;
    Vec3f look;
    Vec3f up;
    Vec3f center;
    Vec3f from;
    Vec3f to;
    Vec3f point;
    Vec3f offset;
    Vec3f turned;
    f32 mtx[4][4];
    Vec3f start;
    Vec3f end;
    Vec3f goal;
    Vec3f turned2;
    Vec3f point2;
    Vec3f center2;
    f32 mtx2[4][4];
    Vec3f place;
    Vec3f goal2;
    Vec3f dir;
    Vec3f place3;
    Vec3f goal3;
    Vec3f dir3;
    Vec3f place4;
    Vec3f goal4;
    Vec3f dir4;
    f32 radius;
    f32 time;
    f32 ratio;
    s32 i;
    s32 j;
    s32 k;

    D_800FD704_OpeningScene = 1;
    openingScene_ViewSet(0);
    openingScene_CameraPerspectiveSet(45.0f, 200.0f, 10000.0f);
    D_800FD050_OpeningScene = 1;
    for (i = 0; openingScene_TalkCharTbl[i].model != -1; i++) {
        openingScene_CharObj[i] = openingScene_CharCreate((u8) openingScene_TalkCharTbl[i].model, (void *) openingScene_TalkCharTbl[i].motTbl);
        HuVecCopy3F(&openingScene_CharObj[i]->coords, &openingScene_TalkCharTbl[i].pos);
        Hu3DMotionAttrChange(*openingScene_CharObj[i]->omObj1->model, -1, 2);
    }
    openingScene_ModelCreate(&models[0], openingScene_TalkModelTbl[0].file, 0, &openingScene_TalkModelTbl[0].pos, openingScene_TalkModelTbl[0].flags);
    HuVecCopyXYZ(&rot, 0.0f, openingScene_TalkModelTbl[0].rotY, 0.0f);
    openingScene_ModelRotSet((s16 *) &models[0], (void *) &rot);
    openingScene_SpriteCreate(sprite, 0xE0004, 0x47F4, 0, 50, 320, 120);
    camera = *(Vec3f *) &openingScene_TalkCameraPos;
    look = *(Vec3f *) &openingScene_TalkCameraGoal;
    up = (Vec3f) {0.0f, 1.0f, 0.0f};
    center = (Vec3f) {0.0f, 0.0f, 0.0f};
    radius = 175.0f;
    for (j = 0; j < 6; j++) {
        HuVecCopyXYZ(&offset, 0.0f, 0.0f, radius);
        guRotateF(mtx, j * 360.0f / 6.0f, 0.0f, 1.0f, 0.0f);
        guMtxXFMF(mtx, offset.x, offset.y, offset.z, &turned.x, &turned.y, &turned.z);
        HuVecCopyXYZ(&point, turned.x, turned.y, turned.z);
        HuVecCopy3F(&openingScene_CharObj[j]->coords, &point);
        HuVecSubtract(&openingScene_CharObj[j]->rot, &center, &openingScene_CharObj[j]->coords);
    }
    HuVecCopy3F(&openingScene_CharObj[6]->coords, &center);
    MBMotionSet(openingScene_CharObj[2], 1, 2);
    MBMotionSet(openingScene_CharObj[4], 1, 2);
    MBMotionSet(openingScene_CharObj[0], 2, 2);
    MBMotionSet(openingScene_CharObj[1], 1, 2);
    MBMotionSet(openingScene_CharObj[5], 1, 2);
    MBMotionSet(openingScene_CharObj[3], 0, 0);
    MBMotionSet(openingScene_CharObj[6], 0, 2);
    openingScene_KinopioTaskObj[0] = openingScene_KinopioLookStart((unkGlobalStruct_00 *) openingScene_CharObj[6]);
    HuVecCopy3F(&openingScene_CameraPos, &camera);
    HuVecCopy3F(&openingScene_CameraPos + 1, &center);
    ((f32 *) &openingScene_CameraPos)[4] = 60.0f;
    HuVecCopy3F(&openingScene_CameraPos + 2, &up);
    PlayMusic(6);
    SetFadeInTypeAndTime(0, 16);
    HuVecCopy3F(&from, &camera);
    HuVecCopy3F(&to, &look);
    for (j = 0; j <= 800; j++) {
        time = j * 0.00125f;
        openingScene_VecLerp(&from, &to, time, &openingScene_CameraPos);
        openingScene_CameraPos.y = kmc_sqrtf(time) * (to.y - from.y) + from.y;
        switch (j) {
            case 80:
                openingScene_MesShow((void *) 0x433, 0);
                break;
            case 200:
                openingScene_MesClose();
                break;
            case 280:
                openingScene_MesShow((void *) 0x434, 0);
                break;
            case 400:
                openingScene_MesClose();
                break;
            case 480:
                openingScene_MesShow((void *) 0x435, 0);
                break;
            case 600:
                openingScene_MesClose();
                break;
            case 680:
                HuVecCopy3F(&start, &openingScene_CharObj[5]->coords);
                HuVecCopy3F(&end, &openingScene_CharObj[6]->coords);
                HuVecCopyXYZ(&goal, (end.x - start.x) * 0.5 + start.x, (end.y - start.y) * 0.6 + start.y, (end.z - start.z) * 0.5 + start.z);
                MBMotionShiftSet(openingScene_CharObj[5], 7, 0, 20, 2);
                MBMotionShiftSet(openingScene_CharObj[6], -1, 0, 20, 2);
                openingScene_MesShow((void *) 0x436, 0);
                openingScene_CharMove(openingScene_CharObj[5], &goal, 20.0f);
                break;
            case 710:
                openingScene_CharTurn(openingScene_CharObj[6], &openingScene_CharObj[5]->coords, 30.0f);
                MBMotionShiftSet(openingScene_CharObj[5], 1, 0, 20, 2);
                break;
        }
        if (j == 80 || j == 180 || j == 380 || j == 580) {
            MBMotionShiftSet(openingScene_CharObj[3], 0, 0, 20, 0);
        } else if (MBMotionCheck(openingScene_CharObj[3]) & 1) {
            MBMotionShiftSet(openingScene_CharObj[3], -1, 0, 20, 2);
        }
        HuPrcSleep(0);
    }
    openingScene_MesClose();
    omDelObj(openingScene_KinopioTaskObj[0]);
    openingScene_KinopioTaskObj[0] = NULL;
    start = (Vec3f) {0.0f, 100.0f, 0.0f};
    center2 = (Vec3f) {0.0f, 0.0f, 0.0f};
    radius = 600.0f;
    for (j = 0; j < 6; j++) {
        HuVecCopyXYZ(&end, 0.0f, 0.0f, radius);
        guRotateF(mtx2, j * 120.0f / 6.0f, 0.0f, 1.0f, 0.0f);
        guMtxXFMF(mtx2, end.x, end.y, end.z, &turned2.x, &turned2.y, &turned2.z);
        HuVecCopyXYZ(&point2, turned2.x, turned2.y, turned2.z);
        HuVecCopy3F(&openingScene_CharObj[j]->coords, &point2);
        HuVecSubtract(&openingScene_CharObj[j]->rot, &center2, &openingScene_CharObj[j]->coords);
    }
    MBModelDispOff(openingScene_CharObj[6]);
    MBMotionSet(openingScene_CharObj[2], -1, 2);
    MBMotionSet(openingScene_CharObj[4], -1, 2);
    MBMotionSet(openingScene_CharObj[0], -1, 2);
    MBMotionSet(openingScene_CharObj[1], -1, 2);
    MBMotionSet(openingScene_CharObj[5], 3, 0);
    MBMotionSet(openingScene_CharObj[3], -1, 2);
    MBMotionSet(openingScene_CharObj[6], -1, 2);
    HuVecCopy3F(&openingScene_CameraPos, &start);
    HuVecCopy3F(&openingScene_CameraPos + 1, &openingScene_CharObj[4]->coords);
    ((f32 *) &openingScene_CameraPos)[4] = 100.0f;
    MBMotionShiftSet(openingScene_CharObj[4], 5, 0, 20, 2);
    MBMotionShiftSet(openingScene_CharObj[3], 6, 0, 20, 2);
    HuPrcSleep(20);
    MBModelMotionWait(openingScene_CharObj[5]);
    MBMotionShiftSet(openingScene_CharObj[5], 3, 0, 8, 0);
    HuPrcSleep(8);
    MBModelMotionWait(openingScene_CharObj[5]);
    MBMotionShiftSet(openingScene_CharObj[5], -1, 0, 20, 2);
    HuPrcSleep(30);
    openingScene_MesShow((void *) 0x437, 0);
    HuPrcSleep(80);
    openingScene_MesClose();
    MBMotionShiftSet(openingScene_CharObj[3], 1, 0, 20, 0);
    MBModelMotionWait(openingScene_CharObj[3]);
    MBMotionShiftSet(openingScene_CharObj[3], -1, 0, 30, 2);
    HuPrcSleep(20);
    MBMotionShiftSet(openingScene_CharObj[4], 6, 0, 8, 2);
    MBMotionShiftSet(openingScene_CharObj[5], 7, 0, 16, 0);
    openingScene_CharTurn(openingScene_CharObj[5], &openingScene_CharObj[3]->coords, 8.0f);
    HuPrcSleep(8);
    MBMotionShiftSet(openingScene_CharObj[5], -1, 0, 10, 2);
    HuPrcSleep(14);
    HuPrcSleep(10);
    MBMotionShiftSet(openingScene_CharObj[5], 7, 0, 8, 2);
    HuPrcSleep(8);
    HuPrcSleep(2);
    HuVecSubtract(&dir, &openingScene_CharObj[4]->coords, &openingScene_CharObj[5]->coords);
    HuVecCopy3F(&place, &openingScene_CharObj[5]->coords);
    HuVecCopyXYZ(&goal2, dir.x * 0.36f + place.x, dir.y * 0.36f + place.y, dir.z * 0.36f + place.z);
    MBMotionShiftSet(openingScene_CharObj[3], 5, 0, 10, 2);
    openingScene_CharTurn(openingScene_CharObj[3], &openingScene_CharObj[5]->coords, 20.0f);
    openingScene_CharMove(openingScene_CharObj[5], &goal2, 16.0f);
    HuPrcSleep(12);
    MBMotionShiftSet(openingScene_CharObj[3], -1, 0, 10, 2);
    MBMotionShiftSet(openingScene_CharObj[5], -1, 0, 10, 2);
    HuPrcSleep(38);
    MBMotionShiftSet(openingScene_CharObj[5], 4, 0, 20, 0);
    MBMotionShiftSet(openingScene_CharObj[4], 5, 0, 20, 2);
    HuPrcSleep(20);
    MBModelMotionWait(openingScene_CharObj[5]);
    MBMotionShiftSet(openingScene_CharObj[5], -1, 0, 30, 2);
    HuPrcSleep(30);
    openingScene_CharTurn(openingScene_CharObj[3], &openingScene_CharObj[5]->coords, 10.0f);
    MBMotionShiftSet(openingScene_CharObj[3], 5, 0, 10, 2);
    HuPrcSleep(10);
    HuVecSubtract(&dir3, &openingScene_CharObj[4]->coords, &openingScene_CharObj[3]->coords);
    HuVecCopy3F(&place3, &openingScene_CharObj[3]->coords);
    HuVecCopyXYZ(&goal3, dir3.x * 0.36f + place3.x, dir3.y * 0.36f + place3.y, dir3.z * 0.36f + place3.z);
    openingScene_CharMove(openingScene_CharObj[3], &goal3, 30.0f);
    MBMotionShiftSet(openingScene_CharObj[4], 6, 0, 20, 2);
    HuPrcSleep(30);
    MBMotionShiftSet(openingScene_CharObj[3], -1, 0, 10, 2);
    HuPrcSleep(20);
    MBMotionShiftSet(openingScene_CharObj[3], 2, 0, 20, 0);
    MBModelMotionWait(openingScene_CharObj[3]);
    MBMotionShiftSet(openingScene_CharObj[3], -1, 0, 20, 2);
    HuPrcSleep(30);
    MBMotionShiftSet(openingScene_CharObj[5], 7, 0, 8, 2);
    openingScene_CharTurn(openingScene_CharObj[5], &openingScene_CameraPos, 20.0f);
    HuVecSubtract(&dir4, &openingScene_CharObj[4]->coords, &openingScene_CharObj[5]->coords);
    HuVecCopy3F(&place4, &openingScene_CharObj[5]->coords);
    HuVecCopyXYZ(&goal4, dir4.x * 0.3f + place4.x, dir4.y * 0.3f + place4.y, dir4.z * 0.3f + place4.z);
    openingScene_CharMove(openingScene_CharObj[5], &goal4, 20.0f);
    HuPrcSleep(20);
    MBMotionShiftSet(openingScene_CharObj[5], 5, 0, 20, 0);
    MBMotionShiftSet(openingScene_CharObj[4], 7, 0, 10, 0);
    MBModelMotionWait(openingScene_CharObj[4]);
    MBMotionShiftSet(openingScene_CharObj[4], -1, 0, 10, 2);
    MBModelMotionWait(openingScene_CharObj[5]);
    openingScene_CharTurn(openingScene_CharObj[5], &openingScene_CharObj[4]->coords, 20.0f);
    MBMotionShiftSet(openingScene_CharObj[5], -1, 0, 20, 2);
    MBMotionShiftSet(openingScene_CharObj[3], 5, 0, 8, 2);
    openingScene_CharTurn(openingScene_CharObj[3], &openingScene_CameraPos, 20.0f);
    HuVecSubtract(&dir4, &openingScene_CharObj[4]->coords, &openingScene_CharObj[3]->coords);
    HuVecCopy3F(&place4, &openingScene_CharObj[3]->coords);
    HuVecCopyXYZ(&goal4, dir4.x * 0.3f + place4.x, dir4.y * 0.3f + place4.y, dir4.z * 0.3f + place4.z);
    openingScene_CharMove(openingScene_CharObj[3], &goal4, 20.0f);
    HuPrcSleep(20);
    MBMotionShiftSet(openingScene_CharObj[3], 3, 0, 20, 0);
    MBMotionShiftSet(openingScene_CharObj[4], 8, 0, 10, 0);
    MBModelMotionWait(openingScene_CharObj[4]);
    MBMotionShiftSet(openingScene_CharObj[4], -1, 0, 20, 2);
    MBModelMotionWait(openingScene_CharObj[3]);
    MBMotionShiftSet(openingScene_CharObj[3], -1, 0, 10, 2);
    HuPrcSleep(10);
    openingScene_CharTurn(openingScene_CharObj[5], &openingScene_CameraPos, 20.0f);
    openingScene_CharTurn(openingScene_CharObj[3], &openingScene_CameraPos, 20.0f);
    MBMotionShiftSet(openingScene_CharObj[5], 5, 0, 20, 2);
    MBMotionShiftSet(openingScene_CharObj[3], 3, 0, 20, 2);
    MBMotionShiftSet(openingScene_CharObj[4], 2, 0, 10, 2);
    HuPrcSleep(100);
    openingScene_MesShow((void *) 0x438, 0);
    HuPrcSleep(80);
    HuVecCopy3F(&dir3, &openingScene_CameraPos + 1);
    dir3.y = 100.0f;
    HuVecCopy3F(&place, &openingScene_CharObj[1]->coords);
    place.y = 60.0f;
    MBMotionSet(openingScene_CharObj[2], 7, 2);
    MBMotionSet(openingScene_CharObj[0], 4, 2);
    MBMotionSet(openingScene_CharObj[1], 6, 2);
    for (k = 0; k <= 20; k++) {
        ratio = k * 0.05f;
        openingScene_VecLerp(&dir3, &place, ratio * ratio, &openingScene_CameraPos + 1);
        ((f32 *) &openingScene_CameraPos)[4] = 100.0f;
        HuPrcSleep(0);
    }
    HuPrcSleep(10);
    openingScene_MesCloseWait();
    HuPrcSleep(15);
    MBMotionShiftSet(openingScene_CharObj[2], 2, 0, 30, 0);
    MBModelMotionWait(openingScene_CharObj[2]);
    MBMotionShiftSet(openingScene_CharObj[2], 8, 0, 30, 2);
    HuPrcSleep(40);
    openingScene_MesShow((void *) 0x439, 70);
    MBMotionShiftSet(openingScene_CharObj[0], 1, 0, 20, 0);
    MBModelMotionWait(openingScene_CharObj[0]);
    MBMotionShiftSet(openingScene_CharObj[0], -1, 0, 40, 2);
    HuPrcSleep(20);
    MBMotionShiftSet(openingScene_CharObj[2], 3, 0, 8, 0);
    MBMotionShiftSet(openingScene_CharObj[1], 5, 0, 20, 2);
    openingScene_MesCloseWait();
    HuPrcSleep(30);
    MBMotionShiftSet(openingScene_CharObj[1], -1, 0, 20, 2);
    HuPrcSleep(30);
    MBMotionShiftSet(openingScene_CharObj[1], 2, 0, 20, 0);
    HuPrcSleep(30);
    MBModelMotionWait(openingScene_CharObj[1]);
    MBMotionShiftSet(openingScene_CharObj[1], 7, 0, 8, 2);
    MBMotionShiftSet(openingScene_CharObj[0], 4, 0, 20, 2);
    MBMotionShiftSet(openingScene_CharObj[2], 6, 0, 20, 2);
    HuPrcSleep(20);
    openingScene_MesExec(0x43A, 90);
    openingScene_MesShow((void *) 0x43B, 0);
    HuPrcSleep(60);
    MBMotionShiftSet(openingScene_CharObj[2], -1, 0, 20, 2);
    HuPrcSleep(30);
    openingScene_MesClose();
    openingScene_FadeObj[0] = openingScene_FadeOutCreate(40);
    HuPrcSleep(40);
    omDelObj(openingScene_FadeObj[0]);
    Hu3DModelKill(openingScene_FadeModel);
    openingScene_SpriteShow((s16 *) sprite);
    openingScene_JumpScene();
    openingScene_SpriteHide((s16 *) sprite);
    openingScene_LandScene();
    openingScene_KinopioScene();
    openingScene_CourageScene();
    openingScene_SlotKillAll();
    openingScene_ModelKill((void *) &models[0]);
    openingScene_SpriteKill(sprite);
    HuPrcSleep(4);
}

void openingScene_CameraSet(CameraPosArg *arg0, CameraTargetArg *arg1, CameraUpArg *arg2);

// Everybody runs to the middle, and Toad jumps up and calls for a halt.
void openingScene_JumpScene(void) {
    Vec3f center;
    Vec3f front;
    Vec3f pos;
    Vec3f offset;
    Vec3f turned;
    Vec3f dir;
    Mtx mtx;
    Vec3f camera = {0.0f, 51.2f, 0.0f};
    Vec3f look = {0.0f, 101.1f, 1.0f};
    Vec3f up = {0.0f, 1.0f, 0.0f};
    Vec3f scale = {1.0f, 1.0f, 1.0f};
    Vec3f from;
    Vec3f to;
    Vec3f point;
    Vec3f eye;
    Vec3f start[16];
    Vec3f face;
    Vec3f oldCamera;
    Vec3f oldLook;
    Vec3f goal;
    Object *obj;
    f32 time;
    f32 radius;
    s32 i;
    s32 j;

    radius = 175.0f;
    openingScene_CameraSet((void *) &camera, (void *) &look, (void *) &up);
    MBModelDispOn(openingScene_CharObj[5]);
    MBModelDispOn(openingScene_CharObj[4]);
    MBModelDispOn(openingScene_CharObj[3]);
    HuVecCopy3F((Vec3f *) &openingScene_CharObj[4]->xScale, &scale);
    HuVecCopy3F(&center, &camera);
    center.y = 0.0f;
    HuVecCopy3F(&openingScene_CharObj[6]->coords, &center);
    for (i = 0; i < 6; i++) {
        HuVecCopy3F(&center, &camera);
        center.y = 0.0f;
        HuVecCopy3F(&front, &look);
        front.y = 0.0f;
        HuVecCopyXYZ(&dir, front.x - center.x, 0.0f, front.z - center.z);
        guNormalize(&dir.x, &dir.y, &dir.z);
        HuVecCopyXYZ(&offset, radius * dir.x, radius * dir.y, radius * dir.z);
        guRotateF((f32 (*)[4]) &mtx, i * 360.0f / 6.0f, 0.0f, 1.0f, 0.0f);
        guMtxXFMF((f32 (*)[4]) &mtx, offset.x, offset.y, offset.z, &turned.x, &turned.y, &turned.z);
        HuVecCopyXYZ(&pos, turned.x + center.x, turned.y + center.y, turned.z + center.z);
        HuVecCopy3F(&openingScene_CharObj[i]->coords, &pos);
        HuVecSubtract(&openingScene_CharObj[i]->rot, &openingScene_CameraPos, &openingScene_CharObj[i]->coords);
    }
    face = (Vec3f) {-417.48f, 420.94f, 890.64f};
    openingScene_CameraPerspectiveSet(30.0f, 200.0f, 10000.0f);
    openingScene_CameraPosSet(face.x, face.y, face.z);
    obj = openingScene_CharObj[6];
    obj->coords.y = 0.0f;
    openingScene_CameraTargetSet(obj->coords.x, 100.0f, obj->coords.z);
    MBModelDispOn(openingScene_CharObj[6]);
    HuVecSubtract(&openingScene_CharObj[6]->rot, &face, &openingScene_CharObj[6]->coords);
    goal = (Vec3f) {-401.29f, 4578.61f, 856.1f};
    MBMotionShiftSet(openingScene_CharObj[2], 4, 0, 8, 2);
    MBMotionShiftSet(openingScene_CharObj[4], 3, 0, 8, 2);
    MBMotionShiftSet(openingScene_CharObj[0], 3, 0, 8, 2);
    MBMotionSet(openingScene_CharObj[1], 3, 2);
    MBMotionShiftSet(openingScene_CharObj[5], 6, 0, 8, 2);
    MBMotionShiftSet(openingScene_CharObj[3], 5, 0, 8, 2);
    MBMotionShiftSet(openingScene_CharObj[6], 0, 0, 8, 2);
    openingScene_FadeObj[0] = openingScene_FadeInCreate(16);
    HuPrcSleep(8);
    for (i = 0; i < 6; i++) {
        HuVecCopy3F(&start[i], &openingScene_CharObj[i]->coords);
    }
    HuVecCopy3F(&start[6], &openingScene_CharObj[6]->coords);
    for (i = 0; i <= 80; i++) {
        time = i * 0.0125f;
        for (j = 0; j < 6; j++) {
            HuVecCopy3F(&from, &start[j]);
            HuVecCopy3F(&to, &start[6]);
            HuVecCopyXYZ(&point, time * (to.x - from.x) + from.x, time * (to.y - from.y) + from.y, time * (to.z - from.z) + from.z);
            HuVecCopy3F(&openingScene_CharObj[j]->coords, &point);
        }
        if (time > 0.6f) {
            break;
        }
        HuPrcSleep(0);
    }
    HuPrcSleep(40);
    omDelObj(openingScene_FadeObj[0]);
    Hu3DModelKill(openingScene_FadeModel);
    HuVecCopy3F(&oldCamera, &openingScene_CameraPos);
    HuVecCopy3F(&oldLook, (Vec3f *) &openingScene_CameraTarget);
    MBMotionShiftSet(openingScene_CharObj[6], 1, 0, 8, 2);
    for (i = 0; i < 6; i++) {
        MBMotionShiftSet(openingScene_CharObj[i], -1, 0, 8, 2);
    }
    openingScene_MesShow((void *) 0x43C, 1);
    for (i = 0; i < 40; i++) {
        time = i * 0.025f;
        openingScene_CharObj[6]->height = time * goal.y;
        HuVecCopy3F(&to, &openingScene_CharObj[6]->coords);
        for (j = 0; j < 6; j++) {
            HuVecCopy3F(&from, &start[j]);
            HuVecCopyXYZ(&point, (0.6f - time * 0.3f) * (to.x - from.x) + from.x, from.y, (0.6f - time * 0.3f) * (to.z - from.z) + from.z);
            HuVecCopy3F(&openingScene_CharObj[j]->coords, &point);
        }
        HuVecCopy3F(&from, &openingScene_CharObj[6]->coords);
        from.y += 30.0f;
        HuVecCopy3F(&to, &from);
        to.y += openingScene_CharObj[6]->height;
        HuVecCopyXYZ(&openingScene_CameraTarget, to.x, to.y + 50.0f, to.z);
        openingScene_VecLerp(&oldCamera, &goal, time, &eye);
        HuVecCopyXYZ(&openingScene_CameraPos, eye.x, eye.y, eye.z);
        HuPrcSleep(0);
    }
    openingScene_KinopioTaskObj[0] = openingScene_KinopioSwayStart();
    HuPrcSleep(100);
    omDelObj(openingScene_KinopioTaskObj[0]);
    openingScene_KinopioTaskObj[0] = NULL;
    for (i = 0; i < 6; i++) {
        MBMotionSet(openingScene_CharObj[i], -1, 2);
    }
    MBMotionSet(openingScene_CharObj[6], -1, 2);
}

// Toad lands in front of the others and asks if they all want to be a Super Star.
void openingScene_LandScene(void) {
    Vec3f from;
    Vec3f to;
    Vec3f pos;
    Vec3f dist;
    Vec3f turned;
    Vec3f dir;
    Vec3f center;
    f32 mtx[4][4];
    Vec3f camera;
    Vec3f target;
    f32 radius;
    f32 time;
    s32 i;

    center = (Vec3f) {0.0f, 0.0f, 0.0f};
    radius = 200.0f;
    camera = (Vec3f) {0.0f, 150.0f, 580.0f};
    target = (Vec3f) {0.0f, 100.0f, 0.0f};
    openingScene_CameraPosSet(camera.x, camera.y, camera.z);
    openingScene_CameraTargetSet(target.x, target.y, target.z);
    openingScene_CameraUpSet(0.0f, 1.0f, 0.0f);
    openingScene_CameraPerspectiveSet(45.0f, 10.0f, 8000.0f);
    HuVecCopy3F(&openingScene_CharObj[6]->coords, &center);
    HuVecCopyXYZ(&pos, -openingScene_CameraPos.x, openingScene_CameraPos.y, -openingScene_CameraPos.z);
    HuVecSubtract(&openingScene_CharObj[6]->rot, &pos, &openingScene_CharObj[6]->coords);
    for (i = 0; i < 6; i++) {
        HuVecCopy3F(&from, &center);
        from.y = 0.0f;
        HuVecCopy3F(&to, &openingScene_CameraPos);
        to.y = 0.0f;
        HuVecCopyXYZ(&dir, to.x - from.x, 0.0f, to.z - from.z);
        guNormalize(&dir.x, &dir.y, &dir.z);
        HuVecCopyXYZ(&dist, radius * dir.x, radius * dir.y, radius * dir.z);
        guRotateF(mtx, i * 180.0f / 6.0f + 90.0f + 22.5f, 0.0f, 1.0f, 0.0f);
        guMtxXFMF(mtx, dist.x, dist.y, dist.z, &turned.x, &turned.y, &turned.z);
        HuVecCopyXYZ(&pos, turned.x + from.x, turned.y + from.y, turned.z + from.z);
        HuVecCopy3F(&openingScene_CharObj[i]->coords, &pos);
        HuVecSubtract(&openingScene_CharObj[i]->rot, &openingScene_CharObj[6]->coords, &openingScene_CharObj[i]->coords);
    }
    for (i = 0; i < 6; i++) {
        if (i != 2 && i != 3) {
            HuVecCopy3F(&pos, &openingScene_CharObj[2]->coords);
            HuVecSubtract(&openingScene_CharObj[i]->rot, &pos, &openingScene_CharObj[i]->coords);
        }
    }
    HuVecSubtract(&openingScene_CharObj[2]->rot, &openingScene_CharObj[5]->coords, &openingScene_CharObj[2]->coords);
    HuVecSubtract(&openingScene_CharObj[3]->rot, &openingScene_CharObj[0]->coords, &openingScene_CharObj[3]->coords);
    HuVecCopyXYZ(&openingScene_CharObj[6]->coords, 0.0f, 0.0f, 300.0f);
    MBMotionShiftSet(openingScene_CharObj[6], 4, 20, 0, 0);
    for (i = 15; i < 31; i++) {
        time = i / 30.0f;
        time = 1.0f - time * time;
        openingScene_CharObj[6]->coords.y = 0.0f;
        openingScene_CharObj[6]->height = time * 80.0f * 5.0f;
        HuPrcSleep(0);
    }
    openingScene_CharObj[6]->coords.y = -13.333334f;
    openingScene_MesClose();
    MBMotionShiftSet(openingScene_CharObj[6], -1, 20, 0, 2);
    for (i = 0; i < 6; i++) {
        openingScene_CharTurn(openingScene_CharObj[i], &openingScene_CharObj[6]->coords, 10.0f);
    }
    MBMotionShiftSet(openingScene_CharObj[2], 0, 0, 10, 2);
    MBMotionShiftSet(openingScene_CharObj[4], 0, 0, 10, 2);
    MBMotionShiftSet(openingScene_CharObj[0], 0, 0, 10, 2);
    MBMotionShiftSet(openingScene_CharObj[1], 0, 0, 10, 2);
    MBMotionShiftSet(openingScene_CharObj[3], 5, 0, 10, 2);
    MBMotionShiftSet(openingScene_CharObj[5], 7, 0, 10, 2);
    HuPrcSleep(1);
    openingScene_CharObj[6]->coords.y = 0.0f;
    HuPrcSleep(1);
    MBModelVelYZSet(openingScene_CharObj[6], 4.0f, -1.2f);
    HuPrcSleep(8);
    MBMotionShiftSet(openingScene_CharObj[2], -1, 0, 20, 2);
    MBMotionShiftSet(openingScene_CharObj[4], -1, 0, 20, 2);
    MBMotionShiftSet(openingScene_CharObj[0], -1, 0, 20, 2);
    MBMotionShiftSet(openingScene_CharObj[1], -1, 0, 20, 2);
    MBMotionShiftSet(openingScene_CharObj[3], -1, 0, 20, 2);
    MBMotionShiftSet(openingScene_CharObj[5], -1, 0, 20, 2);
    HuPrcSleep(40);
    openingScene_MesExec(0x43D, 120);
}

// Toad walks up and down and talks about what it takes.
void openingScene_KinopioScene(void) {
    Vec3f cameraPos = {680.75f, 60.31f, 655.42f};
    Vec3f cameraAt = {-13.46f, 51.22f, 920.31f};
    Vec3f up = {0.0f, 1.0f, 0.0f};
    Vec3f start = {-13.46f, 0.0f, 920.31f};
    Vec3f pos;
    Vec3f side;
    Vec3f origin;
    f32 dist;
    s32 i;

    openingScene_CameraPosSet(cameraPos.x, cameraPos.y, cameraPos.z);
    openingScene_CameraTargetSet(cameraAt.x, cameraAt.y, cameraAt.z);
    openingScene_CameraUpSet(0.0f, 1.0f, 0.0f);
    openingScene_CameraPerspectiveSet(30.0f, 10.0f, 8000.0f);
    for (i = 0; i < 6; i++) {
        MBModelDispOff(openingScene_CharObj[i]);
    }
    HuVecCopy3F(&openingScene_KinopioObj[0]->coords, &start);
    HuVecSubtract(&openingScene_KinopioObj[0]->rot, &openingScene_CameraPos, &openingScene_KinopioObj[0]->coords);
    HuVecCopy3F(&origin, &openingScene_KinopioObj[0]->coords);
    HuVecCopyXYZ(&pos, openingScene_KinopioObj[0]->coords.x - openingScene_CameraPos.x, 0.0f, openingScene_KinopioObj[0]->coords.z - openingScene_CameraPos.z);
    HuVecCross(&side, &pos, &up);
    guNormalize(&side.x, &side.y, &side.z);
    MBMotionShiftSet(openingScene_KinopioObj[0], -1, 0, 8, 2);
    HuPrcSleep(8);
    HuVecCopy3F(&pos, &openingScene_CameraPos);
    openingScene_CharTurn(openingScene_KinopioObj[0], &pos, 20.0f);
    HuPrcSleep(30);
    dist = 50.0f;
    HuVecCopyXYZ(&pos, side.x * dist + origin.x, side.y * dist + origin.y, side.z * dist + origin.z);
    openingScene_CharTurn(openingScene_KinopioObj[0], &pos, 20.0f);
    HuPrcSleep(20);
    MBMotionShiftSet(openingScene_KinopioObj[0], 2, 0, 8, 2);
    openingScene_CharMove(openingScene_KinopioObj[0], &pos, 50.0f);
    HuPrcSleep(10);
    openingScene_MesShow((void *) 0x43E, 0);
    HuPrcSleep(40);
    dist = -50.0f;
    HuVecCopyXYZ(&pos, side.x * dist + origin.x, side.y * dist + origin.y, side.z * dist + origin.z);
    openingScene_CharTurn(openingScene_KinopioObj[0], &pos, 20.0f);
    HuPrcSleep(20);
    MBMotionShiftSet(openingScene_KinopioObj[0], 2, 0, 8, 2);
    openingScene_CharMove(openingScene_KinopioObj[0], &pos, 100.0f);
    HuPrcSleep(40);
    openingScene_MesClose();
    HuPrcSleep(60);
    openingScene_MesShow((void *) 0x43F, 0);
    dist = 0.0f;
    HuVecCopyXYZ(&pos, side.x * dist + origin.x, side.y * dist + origin.y, side.z * dist + origin.z);
    openingScene_CharTurn(openingScene_KinopioObj[0], &pos, 20.0f);
    HuPrcSleep(20);
    MBMotionShiftSet(openingScene_KinopioObj[0], 2, 0, 8, 2);
    openingScene_CharMove(openingScene_KinopioObj[0], &pos, 50.0f);
    HuPrcSleep(50);
    MBMotionSet(openingScene_KinopioObj[0], -1, 2);
}

// The camera passes the six characters while the text lists courage, wisdom and kindness.
void openingScene_CourageScene(void) {
    CameraPosMove from;
    CameraTargetMove to;
    Vec3f up;
    Vec3f zero;
    f32 time;
    s32 i;
    s32 start;
    s32 end;

    HuVecCopyXYZ(&openingScene_CharObj[2]->coords, 75.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&openingScene_CharObj[4]->coords, -375.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&openingScene_CharObj[0]->coords, 225.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&openingScene_CharObj[1]->coords, 375.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&openingScene_CharObj[5]->coords, -225.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&openingScene_CharObj[3]->coords, -75.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&openingScene_CharObj[6]->coords, 0.0f, 0.0f, -600.0f);
    MBModelDispOff(openingScene_CharObj[6]);
    for (i = 0; i < 6; i++) {
        MBModelDispOn(openingScene_CharObj[i]);
    }
    from = (CameraPosMove) {{-300.0f, 131.73f, 1200.0f}, {450.0f, 131.73f, 1200.0f}};
    to = (CameraTargetMove) {{-300.0f, 131.73f, 0.0f}, {450.0f, 131.73f, 0.0f}};
    up = (Vec3f) {0.0f, 1.0f, 0.0f};
    openingScene_CameraSet((void *) &from, (void *) &to, (void *) &up);
    D_800FD050_OpeningScene = 1;
    for (i = 0; i < 6; i++) {
        HuVecCopyXYZ(&zero, 0.0f, 0.0f, 0.0f);
        HuVecCopyXYZ(&openingScene_CharObj[i]->rot, 0.0f, 0.0f, 1.0f);
    }
    MBMotionSet(openingScene_CharObj[4], 4, 2);
    MBMotionSet(openingScene_CharObj[5], 5, 2);
    MBMotionSet(openingScene_CharObj[3], 3, 2);
    MBMotionSet(openingScene_CharObj[1], -1, 2);
    end = 120;
    for (i = 0; i < end; i++) {
        time = i * (1.0f / 720.0f);
        HuPrcSleep(0);
        openingScene_VecLerp(&from.start, &from.end, time, &openingScene_CameraPos);
        openingScene_VecLerp(&to.start, &to.end, time, &openingScene_CameraPos + 1);
        if (i == 100) {
            MBMotionShiftSet(openingScene_CharObj[4], -1, 0, 20, 2);
        }
    }
    start = end;
    end = 240;
    for (i = start; i < end; i++) {
        time = i * (1.0f / 720.0f);
        HuPrcSleep(0);
        openingScene_VecLerp(&from.start, &from.end, time, &openingScene_CameraPos);
        openingScene_VecLerp(&to.start, &to.end, time, &openingScene_CameraPos + 1);
        if (i == end - 4) {
            openingScene_MesClose();
        }
    }
    openingScene_MesShow((void *) 0x440, 0);
    start = end;
    end = 360;
    for (i = start; i < end; i++) {
        time = i * (1.0f / 720.0f);
        HuPrcSleep(0);
        openingScene_VecLerp(&from.start, &from.end, time, &openingScene_CameraPos);
        openingScene_VecLerp(&to.start, &to.end, time, &openingScene_CameraPos + 1);
        if (i == start + 70) {
            MBMotionShiftSet(openingScene_CharObj[2], 5, 0, 8, 2);
            MBMotionShiftSet(openingScene_CharObj[1], 6, 0, 8, 2);
        }
        if (i == end - 4) {
            openingScene_MesClose();
        }
    }
    openingScene_MesShow((void *) 0x441, 0);
    MBMotionShiftSet(openingScene_CharObj[2], -1, 0, 20, 2);
    MBMotionShiftSet(openingScene_CharObj[1], -1, 0, 16, 2);
    start = end;
    end = 600;
    for (i = start; i < end; i++) {
        time = i * (1.0f / 720.0f);
        HuPrcSleep(0);
        openingScene_VecLerp(&from.start, &from.end, time, &openingScene_CameraPos);
        openingScene_VecLerp(&to.start, &to.end, time, &openingScene_CameraPos + 1);
        if (i == start + 40) {
            openingScene_MesClose();
            MBMotionShiftSet(openingScene_CharObj[0], 5, 0, 8, 2);
            MBMotionShiftSet(openingScene_CharObj[1], 6, 0, 20, 2);
        }
        if (i == start + 110) {
            MBMotionShiftSet(openingScene_CharObj[0], -1, 0, 40, 2);
            MBMotionShiftSet(openingScene_CharObj[1], -1, 0, 16, 2);
        }
        if (i == start + 170) {
            MBMotionShiftSet(openingScene_CharObj[1], 8, 0, 20, 2);
        }
        if (i == end - 16) {
            MBMotionShiftSet(openingScene_CharObj[1], -1, 0, 16, 2);
        }
    }
    HuPrcSleep(25);
    HuPrcSleep(15);
    openingScene_MesShow((void *) 0x443, 0);
    HuPrcSleep(40);
    openingScene_MesClose();
    MBMotionShiftSet(openingScene_CharObj[1], 4, 0, 8, 2);
    HuPrcSleep(60);
    openingScene_FadeObj[0] = openingScene_FadeOutCreate(40);
    HuPrcSleep(40);
    omDelObj(openingScene_FadeObj[0]);
    Hu3DModelKill(openingScene_FadeModel);
}

void openingScene_VillageCreate(void);
void openingScene_VillageKill(void);

// A view of the village, while Toad explains the idea of the adventure.
void openingScene_VillageScene(void) {
    openingScene_VillageCreate();
    openingScene_FadeObj[0] = openingScene_FadeInCreate(0x10);
    HuPrcSleep(0x10);
    omDelObj(openingScene_FadeObj[0]);
    Hu3DModelKill(openingScene_FadeModel);
    openingScene_MesExec(0x444, 0xBE);
    openingScene_MesExec(0x445, 0xBE);
    openingScene_MesExec(0x446, 0xBE);
    openingScene_FadeObj[0] = openingScene_FadeOutCreate(0x28);
    HuPrcSleep(0x28);
    omDelObj(openingScene_FadeObj[0]);
    Hu3DModelKill(openingScene_FadeModel);
    openingScene_VillageKill();
    HuPrcSleep(3);
}

void openingScene_CharMoveKill(void);

// Toad warns them of the danger, and the characters run off.
void openingScene_DepartScene(void) {
    OpeningModel models[16];
    Vec3f rot;
    Vec3f from;
    Vec3f to;
    Vec3f up;
    Vec3f zero;
    Vec3f pos;
    Vec3f camera;
    Vec3f look;
    Vec3f up2;
    Vec3f goal;
    Vec3f dir;
    Vec3f up3;
    Vec3f place;
    Vec3f eye;
    Vec3f far;
    Vec3f toEye;
    RunOrder order;
    Vec3f place2;
    Vec3f eye2;
    Vec3f far2;
    Vec3f toEye2;
    f32 time;
    f32 dist;
    Vec3f *out;
    f32 dist5;
    f32 dist4;
    s32 i;
    s32 j;

    openingScene_ViewSet(0);
    i = 0;
    openingScene_ModelCreate(&models[i], openingScene_DepartModelTbl[i].file, 0, &openingScene_DepartModelTbl[i].pos, openingScene_DepartModelTbl[i].flags);
    HuVecCopyXYZ(&rot, 0.0f, openingScene_DepartModelTbl[i].rotY, 0.0f);
    openingScene_ModelRotSet((s16 *) &models[i], (void *) &rot);
    for (; i < 7; i++) {
        if (openingScene_DepartCharTbl[i].model == -1) {
            break;
        }
        openingScene_CharObj[i] = openingScene_CharCreate((u8) openingScene_DepartCharTbl[i].model, (void *) openingScene_DepartCharTbl[i].motTbl);
        HuVecCopy3F(&openingScene_CharObj[i]->coords, &openingScene_DepartCharTbl[i].pos);
        Hu3DModelCameraSet(*openingScene_CharObj[i]->omObj1->model, 1);
        Hu3DMotionAttrChange(*openingScene_CharObj[i]->omObj1->model, 0, 2);
    }
    from = (Vec3f) {-375.02f, 60.5f, 195.0f};
    to = (Vec3f) {-375.02f, 60.5f, 194.0f};
    up = (Vec3f) {0.0f, 1.0f, 0.0f};
    openingScene_CameraSet((void *) &from, (void *) &to, (void *) &up);
    openingScene_CameraPerspectiveSet(30.0f, 200.0f, 8000.0f);
    D_800FD050_OpeningScene = 1;
    for (j = 0; j < 6; j++) {
        if (openingScene_DepartCharTbl[j].model == -1) {
            break;
        }
        HuVecCopyXYZ(&zero, 0.0f, 0.0f, 0.0f);
        HuVecCopyXYZ(&openingScene_CharObj[j]->rot, 0.0f, 0.0f, -1.0f);
    }
    MBModelDispOn(openingScene_KinopioObj[0]);
    MBVecDirGet(&openingScene_KinopioObj[0]->coords, &openingScene_CameraPos, &openingScene_KinopioObj[0]->rot);
    openingScene_FadeObj[0] = openingScene_FadeInCreate(16);
    HuPrcSleep(36);
    omDelObj(openingScene_FadeObj[0]);
    Hu3DModelKill(openingScene_FadeModel);
    HuVecCopyXYZ(&pos, -(openingScene_CameraPos.x - openingScene_KinopioObj[0]->coords.x) + openingScene_KinopioObj[0]->coords.x, -(openingScene_CameraPos.y - openingScene_KinopioObj[0]->coords.y) + openingScene_KinopioObj[0]->coords.y, -(openingScene_CameraPos.z - openingScene_KinopioObj[0]->coords.z) + openingScene_KinopioObj[0]->coords.z);
    openingScene_MesExec(0x447, 30);
    HuVecCopyXYZ(&pos, -(openingScene_CameraPos.x - openingScene_KinopioObj[0]->coords.x) + openingScene_KinopioObj[0]->coords.x, -(openingScene_CameraPos.y - openingScene_KinopioObj[0]->coords.y) + openingScene_KinopioObj[0]->coords.y, -(openingScene_CameraPos.z - openingScene_KinopioObj[0]->coords.z) + openingScene_KinopioObj[0]->coords.z);
    openingScene_CharTurn(openingScene_KinopioObj[0], &pos, 8.0f);
    MBMotionShiftSet(openingScene_KinopioObj[0], 5, 0, 8, 2);
    HuPrcSleep(48);
    openingScene_MesExec(0x448, 170);
    MBMotionShiftSet(openingScene_KinopioObj[0], -1, 0, 8, 2);
    openingScene_CharTurn(openingScene_KinopioObj[0], &openingScene_CameraPos, 8.0f);
    HuPrcSleep(18);
    openingScene_MesExec(0x449, 100);
    MBModelDispOff(openingScene_KinopioObj[0]);
    camera = (Vec3f) {-448.55f, 133.7f, -1232.47f};
    look = (Vec3f) {-448.51f, 133.7f, -1231.48f};
    up2 = (Vec3f) {0.0f, 1.0f, 0.0f};
    for (j = 0; j < 6; j++) {
        MBVecDirGet(&openingScene_CharObj[j]->coords, &openingScene_CharObj[6]->coords, &openingScene_CharObj[j]->rot);
    }
    openingScene_CameraSet((void *) &camera, (void *) &look, (void *) &up2);
    openingScene_CameraPerspectiveSet(30.0f, 10.0f, 8000.0f);
    HuPrcSleep(30);
    HuVecCopy3F(&dir, &openingScene_CharObj[0]->rot);
    guNormalize(&dir.x, &dir.y, &dir.z);
    MBMotionShiftSet(openingScene_CharObj[0], 2, 0, 20, 0);
    HuPrcSleep(20);
    MBModelMotionWait(openingScene_CharObj[0]);
    MBMotionShiftSet(openingScene_CharObj[0], 3, 0, 10, 2);
    HuPrcSleep(10);
    HuVecCopyXYZ(&goal, (dir.x * 35.0f + dir.z * 10.0f) * 5.0f + openingScene_CharObj[0]->coords.x, dir.y * 35.0f * 5.0f + openingScene_CharObj[0]->coords.y, (dir.z * 35.0f - dir.x * 10.0f) * 5.0f + openingScene_CharObj[0]->coords.z);
    openingScene_CharMove(openingScene_CharObj[0], &goal, 60.0f);
    HuPrcSleep(60);
    MBMotionShiftSet(openingScene_CharObj[0], -1, 0, 8, 2);
    HuPrcSleep(8);
    MBMotionShiftSet(openingScene_CharObj[1], 1, 0, 20, 0);
    MBMotionShiftSet(openingScene_CharObj[3], 1, 0, 20, 2);
    MBMotionShiftSet(openingScene_CharObj[2], 1, 0, 20, 2);
    MBMotionShiftSet(openingScene_CharObj[4], 1, 0, 20, 2);
    MBMotionShiftSet(openingScene_CharObj[5], 1, 0, 20, 2);
    MBModelMotionWait(openingScene_CharObj[1]);
    MBMotionShiftSet(openingScene_CharObj[1], -1, 0, 8, 0);
    HuPrcSleep(20);
    HuVecCopyXYZ(&goal, dir.x * 150.0f + openingScene_CharObj[1]->coords.x, dir.y * 150.0f + openingScene_CharObj[1]->coords.y, dir.z * 150.0f + openingScene_CharObj[1]->coords.z);
    openingScene_CharTurn(openingScene_CharObj[1], &goal, 16.0f);
    HuPrcSleep(8);
    MBMotionShiftSet(openingScene_CharObj[1], 2, 0, 8, 0);
    HuPrcSleep(8);
    openingScene_CharMove(openingScene_CharObj[1], &goal, 20.0f);
    HuPrcSleep(10);
    MBMotionShiftSet(openingScene_CharObj[0], 4, 0, 16, 0);
    HuVecCopyXYZ(&goal, dir.x * 900.0f + openingScene_CharObj[1]->coords.x, dir.y * 900.0f + openingScene_CharObj[1]->coords.y, dir.z * 900.0f + openingScene_CharObj[1]->coords.z);
    MBModelMotionWait(openingScene_CharObj[1]);
    MBMotionShiftSet(openingScene_CharObj[1], 0, 0, 15, 2);
    openingScene_CharMove(openingScene_CharObj[1], &goal, 60.0f);
    MBModelMotionWait(openingScene_CharObj[0]);
    MBMotionShiftSet(openingScene_CharObj[0], 0, 0, 8, 2);
    HuPrcSleep(8);
    HuVecCopyXYZ(&goal, dir.x * 800.0f + openingScene_CharObj[0]->coords.x, dir.y * 800.0f + openingScene_CharObj[0]->coords.y, dir.z * 800.0f + openingScene_CharObj[0]->coords.z);
    openingScene_CharMove(openingScene_CharObj[0], &goal, 50.0f);
    MBMotionShiftSet(openingScene_CharObj[3], -1, 0, 30, 2);
    MBMotionShiftSet(openingScene_CharObj[4], -1, 0, 30, 2);
    MBMotionShiftSet(openingScene_CharObj[5], -1, 0, 30, 2);
    MBMotionShiftSet(openingScene_CharObj[2], -1, 0, 30, 2);
    HuPrcSleep(30);
    HuPrcSleep(8);
    openingScene_CharTurn(openingScene_CharObj[2], &openingScene_CharObj[1]->coords, 16.0f);
    openingScene_CharTurn(openingScene_CharObj[4], &openingScene_CharObj[1]->coords, 16.0f);
    openingScene_CharMoveKill();
    camera = (Vec3f) {-1570.0f, 370.0f, -2860.0f};
    look = (Vec3f) {-1046.71f, 218.79f, -1800.42f};
    up3 = (Vec3f) {0.0f, 1.0f, 0.0f};
    HuVecCopy3F(&look, &openingScene_CharObj[2]->coords);
    look.y = 100.0f;
    openingScene_CameraSet((void *) &camera, (void *) &look, (void *) &up3);
    openingScene_CameraPerspectiveSet(30.0f, 1000.0f, 20000.0f);
    MBModelDispOn(openingScene_CharObj[6]);
    HuVecCopy3F(&eye, &openingScene_CameraPos);
    HuVecCopy3F(&place, &openingScene_CharObj[1]->coords);
    HuVecCopyXYZ(&toEye, eye.x - place.x, eye.y - place.y, eye.z - place.z);
    toEye.y = 0.0f;
    guNormalize(&toEye.x, &toEye.y, &toEye.z);
    out = &far;
    dist = 840.0f;
    HuVecCopyXYZ(out, toEye.x * dist + place.x, 0.0f, toEye.z * dist + place.z);
    HuVecCopy3F(&openingScene_CharObj[1]->coords, out);
    HuVecCopyXYZ(&openingScene_CharObj[0]->coords, far.x - toEye.x * 200.0f, 0.0f, far.z - toEye.z * 200.0f);
    HuVecCopy3F(&place, &openingScene_CharObj[2]->coords);
    HuVecCopyXYZ(&toEye, eye.x - place.x, eye.y - place.y, eye.z - place.z);
    guNormalize(&toEye.x, &toEye.y, &toEye.z);
    HuVecCopyXYZ(out, toEye.x * dist + place.x, 0.0f, toEye.z * dist + place.z);
    HuVecCopy3F(&openingScene_CharObj[2]->coords, out);
    HuVecCopy3F(&place, &openingScene_CharObj[5]->coords);
    HuVecCopyXYZ(&toEye, eye.x - place.x, eye.y - place.y, eye.z - place.z);
    guNormalize(&toEye.x, &toEye.y, &toEye.z);
    dist5 = 480.0f;
    HuVecCopyXYZ(out, toEye.x * dist5 + place.x, 0.0f, toEye.z * dist5 + place.z);
    HuVecCopy3F(&openingScene_CharObj[5]->coords, out);
    HuVecCopy3F(&place, &openingScene_CharObj[4]->coords);
    HuVecCopyXYZ(&toEye, eye.x - place.x, eye.y - place.y, eye.z - place.z);
    guNormalize(&toEye.x, &toEye.y, &toEye.z);
    dist4 = 240.0f;
    HuVecCopyXYZ(out, toEye.x * dist4 + place.x, 0.0f, toEye.z * dist4 + place.z);
    HuVecCopy3F(&openingScene_CharObj[4]->coords, out);
    MBMotionSet(openingScene_CharObj[3], -1, 2);
    MBMotionSet(openingScene_CharObj[1], 0, 2);
    MBMotionSet(openingScene_CharObj[0], 0, 2);
    MBMotionSet(openingScene_CharObj[2], 0, 2);
    MBMotionSet(openingScene_CharObj[4], 0, 2);
    MBMotionSet(openingScene_CharObj[5], 0, 2);
    for (j = 0; j < 6; j++) {
        MBVecDirGet(&openingScene_CharObj[j]->coords, &openingScene_CameraPos, &openingScene_CharObj[j]->rot);
    }
    MBVecDirGet(&openingScene_KinopioObj[0]->coords, &openingScene_CameraPos, &openingScene_KinopioObj[0]->rot);
    order = (RunOrder) {{1, 0, 4, 5, 2}};
    time = 120.0f;
    HuVecCopy3F(&eye2, &openingScene_CameraPos);
    for (i = 0; i < sizeof(order.index) / sizeof(order.index[0]); i++) {
        HuVecCopy3F(&place2, &openingScene_CharObj[order.index[i]]->coords);
        HuVecCopyXYZ(&toEye2, eye2.x - place2.x, eye2.y - place2.y, eye2.z - place2.z);
        toEye2.y = 0.0f;
        guNormalize(&toEye2.x, &toEye2.y, &toEye2.z);
        HuVecCopyXYZ(&far2, toEye2.x * 2400.0f + place2.x, 0.0f, toEye2.z * 2400.0f + place2.z);
        openingScene_CharMove(openingScene_CharObj[order.index[i]], &far2, time + 20.0f);
    }
    HuPrcSleep(15);
    MBMotionSet(openingScene_CharObj[3], 2, 0);
    MBModelMotionWait(openingScene_CharObj[3]);
    MBMotionShiftSet(openingScene_CharObj[3], 0, 0, 20, 2);
    HuPrcSleep(20);
    HuVecCopy3F(&place2, &openingScene_CharObj[3]->coords);
    HuVecCopyXYZ(&toEye2, eye2.x - place2.x, eye2.y - place2.y, eye2.z - place2.z);
    toEye2.y = 0.0f;
    guNormalize(&toEye2.x, &toEye2.y, &toEye2.z);
    HuVecCopyXYZ(&far2, toEye2.x * 600.0f + place2.x, 0.0f, toEye2.z * 600.0f + place2.z);
    openingScene_CharMove(openingScene_CharObj[3], &far2, 60.0f);
    openingScene_FadeObj[0] = openingScene_FadeOutCreate(40);
    HuPrcSleep(40);
    omDelObj(openingScene_FadeObj[0]);
    Hu3DModelKill(openingScene_FadeModel);
    openingScene_ModelKill((void *) &models[0]);
    openingScene_SlotKillAll();
    HuPrcSleep(3);
}

// The characters run, and the camera follows two paths until the picture gets white.
void openingScene_RunScene(void) {
    OpeningModel models[16];
    OpeningSprite sprite[80];
    Vec3f rot;
    Vec3f from;
    Vec3f to;
    Vec3f up;
    Vec3f offset;
    Vec3f look;
    Vec3f pos;
    Vec3f target;
    s32 i;

    for (i = 0; i < 3; i++) {
        openingScene_ModelCreate(&models[i], openingScene_RunModelTbl[i].file, 0, &openingScene_RunModelTbl[i].pos, openingScene_RunModelTbl[i].flags);
        HuVecCopyXYZ(&rot, 0.0f, openingScene_RunModelTbl[i].rotY, 0.0f);
        openingScene_ModelRotSet((s16 *) &models[i], (void *) &rot);
    }
    openingScene_ModelHide((void *) &models[1]);
    openingScene_ModelHide((void *) &models[2]);
    for (i = 0; i < 5; i++) {
        if (openingScene_RunCharTbl[i].model == -1) {
            break;
        }
        openingScene_CharObj[i] = openingScene_CharCreate((u8) openingScene_RunCharTbl[i].model, (void *) openingScene_RunCharTbl[i].motTbl);
        HuVecCopy3F(&openingScene_CharObj[i]->coords, &openingScene_RunCharTbl[i].pos);
        Hu3DModelCameraSet(*openingScene_CharObj[i]->omObj1->model, 1);
        Hu3DMotionAttrChange(*openingScene_CharObj[i]->omObj1->model, 0, 2);
    }
    openingScene_SpriteCreate(sprite, 0xE0004, 0x47F4, 0, 50, 320, 120);
    openingScene_SpriteShow((s16 *) sprite);
    openingScene_ViewSet(0);
    from = (Vec3f) {0.0f, 100.0f, 1000.0f};
    to = (Vec3f) {0.0f, 0.0f, 0.0f};
    up = (Vec3f) {0.0f, 1.0f, 0.0f};
    look = (Vec3f) {0.0f, 5.0f, 0.0f};
    openingScene_CameraPerspectiveSet(45.0f, 80.0f, 13800.0f);
    openingScene_PathPosGet(models[1].model, 300.0f, 0.0f, &from);
    openingScene_PathPosGet(models[2].model, 300.0f, 0.0f, &to);
    openingScene_CameraSet((void *) &from, (void *) &to, (void *) &up);
    D_800FD050_OpeningScene = 1;
    HuVecCopyXYZ(&offset, 0.0f, 50.0f, 0.0f);
    for (i = 0; i < 5; i++) {
        if (openingScene_RunCharTbl[i].model == -1) {
            break;
        }
        MBMotionShiftSet(openingScene_CharObj[i], 0, 0, 8, 2);
        MBVecDirGet(&openingScene_CharObj[i]->coords, &look, &openingScene_CharObj[i]->rot);
    }
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 100.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightColorSet(3, 0, 0, 0);
    openingScene_FadeObj[0] = openingScene_FadeInCreate(2);
    HuPrcSleep(2);
    omDelObj(openingScene_FadeObj[0]);
    Hu3DModelKill(openingScene_FadeModel);
    target = (Vec3f) {0.0f, 520.0f, -10.0f};
    for (i = 0; i < 296; i++) {
        if (i == 284) {
            InitFadeOut(0, 15);
            SLInitMesDispOff();
        }
        openingScene_PathPosGet(models[1].model, 300.0f, i, &pos);
        HuVecCopy3F(&openingScene_CameraPos, &pos);
        if (pos.y >= target.y + 200.0f) {
            target.y -= 5.0f;
        }
        openingScene_PathPosGet(models[2].model, 300.0f, i, &pos);
        HuVecCopy3F((Vec3f *) &openingScene_CameraTarget, &target);
        HuPrcSleep(0);
    }
    HuPrcSleep(20);
    openingScene_ModelKill((void *) &models[0]);
    openingScene_ModelKill((void *) &models[1]);
    openingScene_ModelKill((void *) &models[2]);
    openingScene_SpriteKill(sprite);
    openingScene_SlotKillAll();
    HuPrcSleep(3);
    WipeColorSet(255, 255, 255);
    InitFadeOut(0, 40);
    HuPrcSleep(40);
    Hu3DBGColorSet(255, 255, 255);
}

// The characters and Toad fly apart on a white picture.
void openingScene_FinalScene(void) {
    Vec3f camera = {0.0f, 0.0f, 1000.0f};
    Vec3f look = {0.0f, 0.0f, 0.0f};
    Vec3f up = {0.0f, 1.0f, 0.0f};
    FinalPos places = {{
        {175.0f, 125.0f, 400.0f},
        {250.0f, 0.0f, 500.0f},
        {175.0f, -175.0f, 600.0f},
        {-175.0f, 125.0f, 400.0f},
        {-250.0f, 0.0f, 500.0f},
        {-175.0f, -175.0f, 600.0f},
        {0.0f, -250.0f, 600.0f},
    }};
    FinalChar characters = {{23, 24, 26, 25, 27, 28}};
    Vec3f zero;
    Vec3f dir;
    s32 i;
    s32 j;
    f32 time;
    f32 scale;

    openingScene_ViewSet(1);
    openingScene_SlotInit();
    openingScene_CameraSet((void *) &camera, (void *) &look, (void *) &up);
    openingScene_CameraPerspectiveSet(60.0f, 80.0f, 8000.0f);
    for (i = 0; i < 6U; i++) {
        openingScene_CharObj[i] = openingScene_CharCreate((u8) characters.character[i], openingScene_FinalMotTbl[i]);
        HuVecCopyXYZ(&openingScene_CharObj[i]->coords, places.pos[i].x, places.pos[i].y, places.pos[i].z);
        HuVecCopyXYZ(&openingScene_CharObj[i]->rot, 0.0f, 0.0f, 1.0f);
        MBModelDispOff(openingScene_CharObj[i]);
        MBMotionSet(openingScene_CharObj[i], 0, 0);
    }
    openingScene_CharObj[i] = openingScene_CharCreate(7, openingScene_FinalMotTbl[i]);
    Hu3DMotionAttrChange(*openingScene_CharObj[i]->omObj1->model, 0, 0);
    HuVecCopyXYZ(&openingScene_CharObj[i]->coords, places.pos[i].x, places.pos[i].y, places.pos[i].z);
    HuVecCopyXYZ(&openingScene_CharObj[i]->xScale, 1.0f, 1.0f, 1.0f);
    HuVecCopyXYZ(&openingScene_CharObj[i]->rot, 0.0f, 0.0f, 1.0f);
    MBModelDispOff(openingScene_CharObj[i]);
    MBMotionSet(openingScene_CharObj[i], 0, 0);
    Hu3DBGColorSet(255, 255, 255);
    for (i = 0; i < 7; i++) {
        MBModelDispOn(openingScene_CharObj[i]);
        openingScene_CharObj[i]->flags |= 1;
    }
    WipeColorSet(255, 255, 255);
    InitFadeOut(0, 24);
    for (i = 50; i < 100; i += 2) {
        time = i * 0.01f;
        for (j = 0; j < 7; j++) {
            scale = 2.0f * time * time;
            HuVecCopyXYZ(&zero, 0.0f, 0.0f, 0.0f);
            HuVecCopy3F(&dir, &places.pos[j]);
            HuVecCopyXYZ(&openingScene_CharObj[j]->rot, dir.x - zero.x, dir.y - zero.y, dir.z - zero.z);
            HuVecCopyXYZ(&openingScene_CharObj[j]->coords, scale * openingScene_CharObj[j]->rot.x, scale * openingScene_CharObj[j]->rot.y, scale * openingScene_CharObj[j]->rot.z);
        }
        HuPrcSleep(0);
    }
    openingScene_SlotKillAll();
    openingScene_EndF = 1;
    while (TRUE) {
        HuPrcSleep(0);
    }
}

// Process: a model whose texture moves.
void openingScene_VillageScrollProc(void) {
    f32 x;
    f32 y;

    openingScene_VillageScrollModel = LoadFormFile(0x9001A, 0x299);
    Hu3DModelVtxBufferCopy(openingScene_VillageScrollModel);
    Hu3DModelCameraSet(openingScene_VillageScrollModel, 1);
    x = y = 0.0f;
    while (TRUE) {
        HuPrcSleep(0);
        Hu3DModelTexScrollSet(openingScene_VillageScrollModel, x, y, 0x20, 0x20);
        y += 0.5f;
    }
}

// Loads the village and sets its camera.
void openingScene_VillageCreate(void) {
    Vec3f eye = { 349.0f, 29.25f, 0.0f };
    Vec3f at = { 519.83f, 269.23f, 685.19f };
    void *data;
    s32 i;

    openingScene_CameraAngleSet(&eye, &at, 6407.0f);
    openingScene_CameraPerspectiveSet(20.0f, 80.0f, 13000.0f);
    for (i = 0; i < 6; i++) {
        openingScene_VillageModel[i] = LoadFormFile(openingScene_VillageModelTbl[i].file, 0x289);
        Hu3DMotionAttrChange(openingScene_VillageModel[i], 0, 1);
        Hu3DModelCameraSet(openingScene_VillageModel[i], 1);
        Hu3DModelPosSet(openingScene_VillageModel[i], openingScene_VillageModelTbl[i].pos.x, openingScene_VillageModelTbl[i].pos.y, openingScene_VillageModelTbl[i].pos.z);
        Hu3DModelRotSet(openingScene_VillageModel[i], 0.0f, openingScene_VillageModelTbl[i].rot, 0.0f);
        Hu3DModelScaleSet(openingScene_VillageModel[i], 1.0f, 1.0f, 1.0f);
    }
    data = DataRead(0x90021);
    HmfAnimCreate(HmfModelData[openingScene_VillageModel[3]].hmf, data, 0, "02tt004a_DEF");
    DataClose(data);
    Hu3DModelRemakeStatic(openingScene_VillageModel[3]);
    Hu3DModelDynamicFree(openingScene_VillageModel[3]);
    openingScene_Proc[0] = omAddPrcObj(openingScene_VillageScrollProc, 0x3F00, 0x800, 0);
}

void openingScene_VillageKill(void) {
    s32 i;

    EndProcess(openingScene_Proc[0]);
    Hu3DModelKill(openingScene_VillageScrollModel);
    for (i = 0; i < 6; i++) {
        Hu3DModelKill(openingScene_VillageModel[i]);
    }
}

// Sets the camera by angle, target and distance.
void openingScene_CameraAngleSet(Vec3f *rot, Vec3f *target, f32 dist) {
    openingScene_CameraPosSet(sindf(rot->y) * cosdf(rot->z) * dist + target->x, -sindf(rot->x) * dist + target->y, cosdf(rot->y) * cosdf(rot->x) * dist + target->z);
    openingScene_CameraTargetSet(target->x, target->y, target->z);
    openingScene_CameraUpSet(sindf(rot->y) * sindf(rot->x), cosdf(rot->x), cosdf(rot->y) * sindf(rot->x));
}

void openingScene_CameraSet(CameraPosArg *pos, CameraTargetArg *target, CameraUpArg *up) {
    openingScene_CameraPosSet(pos->x, pos->y, pos->z);
    openingScene_CameraTargetSet(target->x, target->y, target->z);
    openingScene_CameraUpSet(up->x, up->y, up->z);
}

void openingScene_CameraPerspectiveSet(f32 angle, f32 near, f32 far) {
    openingScene_CameraPerspective.x = angle;
    openingScene_CameraPerspective.y = near;
    openingScene_CameraPerspective.z = far;
}

void openingScene_CameraMain(omObjData *obj) {
    Hu3DCamSetPerspective(0, openingScene_CameraPerspective.x, openingScene_CameraPerspective.y, openingScene_CameraPerspective.z);
    Hu3DCamSetPositionOrientation(0, ((u8 *) &openingScene_CameraPerspective - 0x24), ((u8 *) &openingScene_CameraPerspective - 0x18), ((u8 *) &openingScene_CameraPerspective - 0xC));
    Hu3DCamUpdateMtx(0);
}

// Does nothing. Called when the main process ends.
void openingScene_MainEnd(void) {
}

void HuPrcDestructorSet(process_func destructor);
void openingScene_ExitWatch(omObjData *arg0);

s32 openingScene_BackInit(void);

// Plays the scenes one after another.
void openingScene_Main(void) {
    openingScene_EndF = 0;
    openingScene_SlotInit();
    openingScene_BackInit();
    HuPrcSleep(3);
    omAddObj(0x1000, 0, 0, -1, openingScene_ExitWatch);
    rand8();
    rand8();
    HuPrcDestructorSet(openingScene_MainEnd);
    openingScene_TalkScene();
    openingScene_VillageScene();
    openingScene_DepartScene();
    openingScene_RunScene();
    openingScene_FinalScene();
    openingScene_EndF = 1;
    while (1) {
        HuPrcSleep(0);
    }
}

void openingScene_BackKill(void);

// Frees everything and goes on when the fade is over.
void openingScene_ExitMain(void) {
    if (WipeStatGet() == 0) {
        HuWinAllKill();
        openingScene_SlotKillAll();
        openingScene_BackKill();
        openingScene_ViewSet(1);
        omSysExitReq = 1;
        omOvlGotoEx(0x67, 1, 0x91);
    }
}

// Start on the first controller that is plugged in ends the movie early.
void openingScene_ExitWatch(omObjData *obj) {
    s32 skip = 0;
    s32 i;

    if (WipeStatGet() == 0) {
        if (slInitF == 0) {
            obj->rot.x -= 1.0f;
            for (i = 0; i < 4; i++) {
                if (HuGetPadInserted(i) != 0) {
                    if (ContBtnTrg[i] & 0x1000) {
                        openingScene_EndF = 1;
                        skip = 1;
                    }
                    break;
                }
            }
        }
        if (openingScene_EndF != 0) {
            if (skip == 0) {
                WipeColorSet(0xFF, 0xFF, 0xFF);
            } else {
                WipeColorSet(0, 0, 0);
                HuAudSeqFadeOut(0x50);
                InitFadeOut(0, 0x28);
            }
            openingScene_MainProc->unk_1E &= 0xFFFE;
            EndProcess((Process *) openingScene_MainProc);
            obj->func_ptr = openingScene_ExitMain;
        }
    }
}

s32 openingScene_BackInit(void) {
    omCameraInit(1);
    openingScene_ViewSet(0);
    LoadBackgroundData(FE2310_ROM_START);
    MBBackScaleProcKill();
    return 1;
}

void MBTexAnimSlotInit(void);

void MBTweenInit(void);

void MBSprSlotInit(void);

// Sets up the systems for models and sprites.
s32 openingScene_SlotInit(void) {
    s32 i;

    MBModelInit();
    MBTexAnimSlotInit();
    MBTweenInit();
    MBMotionEndShiftInit();
    MBSprSlotInit();
    for (i = 0; i < 16; i++) {
        D_801102B8[i] = -1;
        D_80110300[i] = NULL;
        openingScene_CharObj[i] = NULL;
        D_80110400[i] = NULL;
    }
    return 16;
}

// Frees all models and objects.
void openingScene_SlotKillAll(void) {
    s32 i;

    openingScene_CharMoveKill();
    for (i = 0; i < 16; i++) {
        if (D_801102B8[i] != -1) {
            Hu3DModelKill(D_801102B8[i]);
            D_801102B8[i] = -1;
        }
        if (D_80110300[i] != NULL) {
            omDelObj(D_80110300[i]);
            D_80110300[i] = NULL;
        }
        if (openingScene_CharObj[i] != NULL) {
            MBModelKill(openingScene_CharObj[i]);
            openingScene_CharObj[i] = NULL;
        }
        if (D_80110400[i] != NULL) {
            MBTrailStop(D_80110400[i]);
            D_80110400[i] = NULL;
        }
    }
}

void openingScene_BackKill(void) {
    MBBackKill();
    MBBackClose();
}

Object* openingScene_CharCreate(s32 model, void* motTbl) {
    Object* obj;

    obj = MBModelCreate(model, motTbl);
    Hu3DModelTaskModeSet(*obj->omObj1->model, 0x800);
    Hu3DModelTaskModeSet(*obj->omObj2->model, 0x400);
    return obj;
}

void openingScene_CharMove(Object* obj, Vec3f* goal, f32 frames) {
    MBTweenMoveCreate(0, goal, frames, obj);
}

void openingScene_CharTurn(Object* obj, Vec3f* target, f32 frames) {
    MBTweenTurnCreate(0, target, frames, obj);
}

void openingScene_CharMoveKill(void) {
    MBTweenStoppedKill();
}

void openingScene_ModelPosSet(ModelPosWork *arg0, ModelPosArg *arg1);

void openingScene_ModelScaleSet(ModelScaleWork *arg0, ModelScaleArg *arg1);

// Flag 1 frees the data that is only needed for motions, flag 2 adds a shadow.
s16 openingScene_ModelCreate(ModelCreateWork *model, s32 file, s32 unused, ModelPosArg *pos, s32 flagsArg) {
    u16 flags = flagsArg;
    Vec3f color = {1.0f, 1.0f, 1.0f};
    Vec3f scale = {0.0f, 0.0f, 0.0f};

    model->model = LoadFormFile(file, 0x2A9);
    model->modelP = model;
    if (flagsArg & 2) {
        Hu3DModelTaskModeSet(model->shadow, 0x800);
        model->shadow = LoadFormFile(0x20, 0x629);
        model->shadowP = &model->shadow;
    } else {
        model->shadow = -1;
        model->shadowP = 0;
    }
    openingScene_ModelPosSet(model, pos);
    openingScene_ModelScaleSet(model, &color);
    openingScene_ModelRotSet(model, &scale);
    if (flags & 1) {
        Hu3DModelDynamicFree(model->model);
    }
    return model->model;
}

s32 openingScene_ModelKill(ModelKillWork *model) {
    Hu3DModelKill(model->model);
    if (model->shadowP != 0) {
        Hu3DModelKill(model->shadow);
    }
    return 0;
}

// Stretches the picture to the given size.
void openingScene_SpriteCreate(SpriteCreateWork *sprite, s32 file, u16 prio, s32 left, s32 top, s32 w, s32 h) {
    f32 x = left + w / 2;
    f32 y = top + h / 2;
    void *data;
    SpriteAnimWork *member;
    f32 xScale;
    f32 yScale;

    sprite->group = SprCreate(1, 5);
    data = DataRead(file);
    sprite->anim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(sprite->group, 0, sprite->anim, 0);
    SprPrioSet(sprite->group, 0, prio);
    SprAttrSet(sprite->group, 0, 0xD000);
    SprPosSet(sprite->group, 0, x, y);
    sprite->x = left;
    sprite->y = top;
    member = HuSprGet(sprite->group, 0);
    xScale = (f32) w / member->anim->w;
    yScale = (f32) h / member->anim->h;
    SprScaleSet(sprite->group, 0, xScale, yScale);
}

void openingScene_SpriteKill(OpeningSprite *sprite) {
    SprKill(sprite->group);
    SprAnimKill(sprite->anim);
}

void openingScene_SpriteHide(s16 *group) {
    SprAttrSet(*group, 0, 0x8000);
}

void openingScene_SpriteShow(s16 *group) {
    SprAttrReset(*group, 0, 0x8000);
}

void openingScene_ModelHide(ModelHideWork *model) {
    Hu3DModelAttrChange(model->model, 4, 4);
    if (model->shadowP != 0) {
        Hu3DModelAttrChange(model->shadow, 4, 4);
    }
}

void openingScene_ModelPosSet(ModelPosWork *model, ModelPosArg *pos) {
    s16 shadow;

    Hu3DModelPosSet(model->model, pos->x, pos->y, pos->z);
    HuVecCopyXYZ((u8 *) model + 0x10, pos->x, pos->y, pos->z);
    shadow = model->shadow;
    if (shadow != -1) {
        Hu3DModelPosSet(shadow, pos->x, pos->y, pos->z);
    }
}

void openingScene_ModelScaleSet(ModelScaleWork *model, ModelScaleArg *scale) {
    s16 shadow;

    Hu3DModelScaleSet(model->model, scale->x, scale->y, scale->z);
    HuVecCopyXYZ((u8 *) model + 0x28, scale->x, scale->y, scale->z);
    shadow = model->shadow;
    if (shadow != -1) {
        Hu3DModelScaleSet(shadow, scale->x, scale->y, scale->z);
    }
}

void openingScene_ModelRotSet(s16 *model, ModelRotArg *rot) {
    Hu3DModelRotSet(*model, rot->x, rot->y, rot->z);
    HuVecCopyXYZ(model + 14, rot->x, rot->y, rot->z);
}

// Point between two points, time from 0 to 1.
void openingScene_VecLerp(Vec3f *from, Vec3f *to, f32 time, Vec3f *out) {
    Vec3f dist;

    if (time > 1.0f) {
        time = 1.0f;
    }
    HuVecCopyXYZ(&dist, to->x - from->x, to->y - from->y, to->z - from->z);
    HuVecCopyXYZ(out, time * dist.x + from->x, time * dist.y + from->y, time * dist.z + from->z);
}

// 0 = black bars above and below, 1 = whole screen.
void openingScene_ViewSet(s32 mode) {
    switch (mode) {
        case 0:
            ScissorSet(0, 0.0f, 50.0f, 320.0f, 170.0f);
            ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 432.0f, 511.0f);
            break;
        case 1:
            ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
            ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
            break;
        default:
            ScissorSet(0, 0.0f, 24.0f, 320.0f, 196.0f);
            ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 432.0f, 511.0f);
            break;
    }
}

void openingScene_CameraPosSet(f32 x, f32 y, f32 z) {
    HuVecCopyXYZ(&openingScene_CameraPos, x, y, z);
}

void openingScene_CameraTargetSet(f32 x, f32 y, f32 z) {
    HuVecCopyXYZ(&openingScene_CameraTarget, x, y, z);
}

void openingScene_CameraUpSet(f32 x, f32 y, f32 z) {
    HuVecCopyXYZ(&openingScene_CameraUp, x, y, z);
}

s32 openingScene_WinCreate(s16 x, s16 y, s32 w, s32 h) {
    s16 win = HuWinCreate(x, y, w * 11 + 8, h * 14 + 6, 0, 0);
    s32 id = win;

    HuWinMesSpeedSet(id, 0);
    HuWinBGTPLvlSet(id, 200);
    HuWinColorTblSet(id);
    return win;
}

// Waits for the given frames, or for the end of the text with -1.
void openingScene_MesShow(void *mes, s32 wait) {
    openingScene_MesWin = openingScene_WinCreate(0x18, 0xB4, 0x18, 2);
    HuWinMesPalFirstSet(openingScene_MesWin, 0, 0, 0);
    HuWinBGColSet(openingScene_MesWin, 0xFF, 0xFF, 0xFF);
    HuWinBGTPLvlSet(openingScene_MesWin, 0);
    HuWinMesColSet(openingScene_MesWin, 7);
    LoadStringIntoWindow(openingScene_MesWin, mes, -1, -1);
    if (wait == -1) {
        while ((HuWinStatGet(openingScene_MesWin)) != 0) {
            HuPrcVSleep();
        }
    } else if (wait > 0) {
        HuPrcSleep(wait);
    }
}

void openingScene_MesExec(s32 mes, s32 wait) {
    openingScene_MesShow(mes, 0);
    if (wait == 0) {
        while (HuWinStatGet(openingScene_MesWinNo) != 0) {
            HuPrcVSleep();
        }
    } else {
        HuPrcSleep(wait);
    }
    openingScene_MesCloseWait();
}

void openingScene_MesClose(void) {
    s16 *win = &openingScene_MesWinNo;

    HuWinMesClear(*win);
    HuWinKill(*win);
}

void openingScene_MesCloseWait(void) {
    openingScene_MesClose();
    HuPrcSleep(2);
}

// Position on a curve through the points at this time.
void openingScene_CurvePosGet(Vec3f *pos, f32 *times, f32 time, Vec3f *out) {
    f32 points[4][4];
    s32 i;

    for (i = 0; i < 4; i++) {
        points[0][i] = pos[i].x;
        points[1][i] = pos[i].y;
        points[2][i] = pos[i].z;
        points[3][i] = times[i];
    }
    out->x = HuCurveInterp(points[0], points[3], time);
    out->y = HuCurveInterp(points[1], points[3], time);
    out->z = HuCurveInterp(points[2], points[3], time);
}

// Point on the path that the points of a model make.
void openingScene_PathPosGet(s16 model, f32 length, f32 time, Vec3f *out) {
    Vec3f pos[4];
    f32 times[4];
    HmfData *data = HmfModelData[model].hmf;
    HmfSrcVtx *points = &data->srcVtx[1];
    f32 step = length / (data->srcVtxNum - 3);
    s32 i = time / step;

    if (i + 1 >= data->srcVtxNum - 3) {
        i = data->srcVtxNum - 4;
    } else if (i < 0) {
        i = -1;
    }
    HuVecCopyXYZ(&pos[0], points[i - 1].x, points[i - 1].y, points[i - 1].z);
    times[0] = step * (i - 1);
    HuVecCopyXYZ(&pos[1], points[i].x, points[i].y, points[i].z);
    times[1] = step * i;
    HuVecCopyXYZ(&pos[2], points[i + 1].x, points[i + 1].y, points[i + 1].z);
    times[2] = step * (i + 1);
    HuVecCopyXYZ(&pos[3], points[i + 2].x, points[i + 2].y, points[i + 2].z);
    times[3] = step * (i + 2);
    openingScene_CurvePosGet(pos, times, time, out);
}

void openingScene_FadeColorSet(u8 r, u8 g, u8 b, u8 a);

// Makes the picture brighter in every frame.
void openingScene_FadeInMain(omObjData *obj) {
    f32 time = obj->rot.x;
    f32 ratio = time / obj->rot.y;

    if (ratio < 0.0f) {
        ratio = 0.0f;
    }
    openingScene_FadeColorSet(0, 0, 0, ratio * 255.0f);
    time -= 1.0f;
    if (time < 0.0f) {
        time = 0.0f;
    }
    obj->rot.x = time;
}

s16 openingScene_FadeHookCreate(void);

// Starts a fade in over this number of frames.
omObjData *openingScene_FadeInCreate(s32 frames) {
    f32 time;
    omObjData *obj;
    s16 model;

    model = openingScene_FadeHookCreate();
    openingScene_FadeColorSet(0, 0, 0, 0xFF);
    obj = omAddObj(0x1000, 0, 0, -1, &openingScene_FadeInMain);
    time = frames;
    omSetRot(obj, time, time, 0.0f);
    openingScene_FadeModel = model;
    return obj;
}

// Makes the picture darker in every frame.
void openingScene_FadeOutMain(omObjData *obj) {
    f32 time = obj->rot.x;
    f32 limit = obj->rot.y;
    f32 ratio = time / limit;

    if (ratio > limit) {
        ratio = limit;
    }
    openingScene_FadeColorSet(0, 0, 0, ratio * 255.0f);
    time += 1.0f;
    if (time > limit) {
        time = limit;
    }
    obj->rot.x = time;
}

void openingScene_FadeValueSet(f32);

omObjData *openingScene_FadeOutCreate(s32 frames) {
    s16 model = openingScene_FadeHookCreate();
    omObjData *obj;

    openingScene_FadeColorSet(0, 0, 0, 255);
    openingScene_FadeValueSet(0.0f);
    obj = omAddObj(0x1000, 0, 0, -1, openingScene_FadeOutMain);
    omSetRot(obj, 0.0f, frames, 0.0f);
    openingScene_FadeModel = model;
    return obj;
}

void openingScene_FadeDraw(Gfx **dl, s32 unused1, s32 unused2) {
    gSPDisplayList((*dl)++, openingScene_FadeDispList);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombineMode((*dl)++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetPrimColor((*dl)++, 0, 0, openingScene_FadeColor.r, openingScene_FadeColor.g, openingScene_FadeColor.b, openingScene_FadeColor.a);
    gDPFillRectangle((*dl)++, 0, 0, 320, 240);
}

s32 Hu3DHookFuncCreate(s32 attr, void (*hook)(Gfx **, s32, s32), u8 mode);

s16 openingScene_FadeHookCreate(void) {
    return Hu3DHookFuncCreate(0, &openingScene_FadeDraw, 2);
}

void openingScene_FadeColorSet(u8 r, u8 g, u8 b, u8 a) {
    openingScene_FadeColor.r = r;
    openingScene_FadeColor.g = g;
    openingScene_FadeColor.b = b;
    openingScene_FadeColor.a = a;
}

void openingScene_FadeValueSet(f32 value) {
    openingScene_FadeValue = value;
}
