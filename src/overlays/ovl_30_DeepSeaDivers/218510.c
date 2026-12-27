// Deep Sea Divers: two teams of two. One player on the boat pulls the rope, the other dives and brings treasure chests
// to the surface. Every chest has coins for both players of the team.

#include "common.h"

typedef struct {
    f32 x;
    f32 y;
} SwimRot;

s32 deepSeaDivers_StageFile[] = { 0x440002, 0x440004 };
s16 deepSeaDivers_BoatPosX[] = { -500, 500 };
u32 deepSeaDivers_BoatFile[] = { 0x440000, 0x440001 };

// Rotation of a diver for 0, 90, 180 and 270 degrees.
SwimRot deepSeaDivers_SwimRotTbl[] = {
    { -90.0f, 0.0f },
    { 0.0f, -90.0f },
    { 90.0f, 0.0f },
    { 0.0f, 90.0f }
};

// Where each character holds a chest.
Vec deepSeaDivers_TreasureOfsTbl[] = {
    { 0.0f, -7.5f, 30.0f },
    { 0.0f, -7.5f, 40.0f },
    { 0.0f, -20.0f, -5.0f },
    { 0.0f, -7.5f, 10.0f },
    { 0.0f, -15.0f, 20.0f },
    { 0.0f, -30.0f, -10.0f }
};

// Never used.
s32 deepSeaDivers_UnusedValue = 0;

// Rock0 to Rock8: outlines of the rocks, in units of 5.
Vec deepSeaDivers_Rock0[] = {
    { -559.536f, -134.881f, 0.0f },
    { -559.536f, 38.971f, 0.0f },
    { -264.166f, 39.872f, 0.0f },
    { -251.559f, 3.84f, 0.0f },
    { -327.202f, -28.588f, 0.0f },
    { -420.856f, -85.338f, 0.0f }
};

Vec deepSeaDivers_Rock1[] = {
    { -558.029f, -315.97f, 0.0f },
    { -558.029f, -181.818f, 0.0f },
    { -320.54f, -180.42f, 0.0f },
    { -306.57f, -239.112f, 0.0f },
    { -345.686f, -275.445f, 0.0f },
    { -475.606f, -306.188f, 0.0f }
};

Vec deepSeaDivers_Rock2[] = {
    { -182.892f, -107.76f, 0.0f },
    { -197.146f, -61.775f, 0.0f },
    { -117.115f, -60.705f, 0.0f },
    { -121.24f, -83.876f, 0.0f },
    { -142.266f, -117.741f, 0.0f },
    { -162.222f, -116.671f, 0.0f }
};

Vec deepSeaDivers_Rock3[] = {
    { 119.526f, -88.393f, 0.0f },
    { 119.203f, -59.94f, 0.0f },
    { 198.608f, -59.94f, 0.0f },
    { 197.102f, -88.716f, 0.0f },
    { 185.466f, -117.17f, 0.0f },
    { 161.546f, -129.456f, 0.0f },
    { 140.859f, -130.426f, 0.0f }
};

Vec deepSeaDivers_Rock4[] = {
    { 261.844f, -33.523f, 0.0f },
    { 279.358f, 38.741f, 0.0f },
    { 559.571f, 38.741f, 0.0f },
    { 559.571f, -121.116f, 0.0f },
    { 464.342f, -90.458f, 0.0f },
    { 312.195f, -68.56f, 0.0f }
};

Vec deepSeaDivers_Rock5[] = {
    { 307.227f, -214.576f, 0.0f },
    { 323.399f, -182.222f, 0.0f },
    { 559.51f, -183.84f, 0.0f },
    { 561.127f, -345.608f, 0.0f },
    { 460.861f, -324.578f, 0.0f },
    { 367.063f, -290.607f, 0.0f }
};

Vec deepSeaDivers_Rock6[] = {
    { -24.375f, -227.03f, 0.0f },
    { -38.93f, -179.26f, 0.0f },
    { 41.704f, -178.805f, 0.0f },
    { 37.935f, -201.553f, 0.0f },
    { 16.559f, -237.494f, 0.0f },
    { -3.453f, -234.765f, 0.0f }
};

Vec deepSeaDivers_Rock7[] = {
    { -203.906f, -269.248f, 0.0f },
    { -205.205f, -239.351f, 0.0f },
    { -122.601f, -239.351f, 0.0f },
    { -125.07f, -268.382f, 0.0f },
    { -137.199f, -298.712f, 0.0f },
    { -160.59f, -309.111f, 0.0f },
    { -182.681f, -311.278f, 0.0f }
};

Vec deepSeaDivers_Rock8[] = {
    { 137.201f, -288.858f, 0.0f },
    { 122.158f, -239.702f, 0.0f },
    { 204.653f, -239.2f, 0.0f },
    { 200.884f, -264.28f, 0.0f },
    { 179.824f, -299.391f, 0.0f },
    { 157.76f, -297.385f, 0.0f }
};

Vec *deepSeaDivers_RockPoints[] = {
    deepSeaDivers_Rock0, deepSeaDivers_Rock1, deepSeaDivers_Rock2,
    deepSeaDivers_Rock3, deepSeaDivers_Rock4, deepSeaDivers_Rock5,
    deepSeaDivers_Rock6, deepSeaDivers_Rock7, deepSeaDivers_Rock8
};

s16 deepSeaDivers_RockPointNum[] = { 6, 6, 6, 7, 6, 6, 6, 7, 6, 0, 0, 0, 0, 0 };

Gfx deepSeaDivers_RopeRdpDl[] = {
    gsSPSegment(0, 0),
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPPipelineMode(G_PM_1PRIMITIVE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTileSize(0, 0, 0, 0, 0),
    gsDPSetTileSize(1, 0, 0, 0, 0),
    gsDPSetTile(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
    gsDPSetTile(0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetCombineMode(G_CC_SHADE, G_CC_SHADE),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetDepthSource(G_ZS_PIXEL),
    gsDPSetRenderMode(G_RM_OPA_SURF, G_RM_OPA_SURF2),
    gsDPNoOp(),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPPipeSync(),
    gsSPEndDisplayList(),
};

Gfx deepSeaDivers_RopeRspDl[] = {
    gsSPClearGeometryMode(0xFFFFFFFF),
    gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_OFF),
    gsSPSetGeometryMode(G_SHADE | G_SHADING_SMOOTH),
    gsSPClipRatio(FRUSTRATIO_2),
    gsSPEndDisplayList(),
};

Gfx deepSeaDivers_RopeResetDl[] = {
    gsSPDisplayList(deepSeaDivers_RopeRspDl),
    gsSPDisplayList(deepSeaDivers_RopeRdpDl),
    gsSPEndDisplayList(),
};

Gfx deepSeaDivers_RopeInitDl[] = {
    gsDPPipeSync(),
    gsSPDisplayList(deepSeaDivers_RopeResetDl),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPSetGeometryMode(G_ZBUFFER | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH),
    gsDPSetBlendColor(0, 0, 0, 0),
    gsDPSetPrimColor(0, 0, 0, 0, 0, 255),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsSPEndDisplayList(),
};

Gfx deepSeaDivers_RopeLineDl[] = {
    gsDPPipeSync(),
    gsDPSetScissor(G_SC_NON_INTERLACE, 0, 0, 319, 239),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_SHADE | G_CULL_BOTH | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_LINE, G_RM_NOOP2),
    gsDPSetCombineMode(G_CC_SHADE, G_CC_SHADE),
    gsDPSetPrimColor(0, 0, 255, 255, 255, 255),
    gsDPPipeSync(),
    gsSPEndDisplayList(),
};

s32 deepSeaDivers_FishAngle[3] = { 0, 100, 220 };
s32 deepSeaDivers_FishSpread[3] = { 30, 30, 30 };

void deepSeaDivers_WaterInit(omObjData *obj);
void Hu3DMotionCopy(s16 modelId, s16 srcId);
s32 Hu3DDisplayListModelCreate(s32 attr, void *dl, s32 mode);
s32 HuSndMusStateGet(void);

u8 HuSprAnmFlagsGet(s16 group, s16 member);
typedef struct { s16 stopF; s16 unk_02; } CameraStat;
typedef struct { s16 boat; s16 diver; } TeamPlayer;
typedef struct { omObjData *boat; omObjData *diver; } TeamObj;
typedef struct DiverObjWork {
    s16 unk_00;
    u16 flags;
    char unk_04[0xC];
    Vec pos;
} DiverObjWork;
// 0 to 2 = start, 3 = game, 4 and 5 = end, 6 and 7 = end on Minigame Island.
extern s16 deepSeaDivers_GameState;
extern s16 deepSeaDivers_StateTime;
// The players can't move.
extern s16 deepSeaDivers_WaitF;
// 1 = all chests are taken, -1 = leaves the overlay.
extern s16 deepSeaDivers_EndF;
extern s16 deepSeaDivers_Timer;
// Set, but never read.
extern s16 deepSeaDivers_UnusedValue3;
// Played for Minigame Island.
extern s16 deepSeaDivers_IslandF;
// Set, but never read.
extern s16 deepSeaDivers_UnusedValue4;
extern s16 deepSeaDivers_TreasureNo;
// Set, but never read.
extern s16 deepSeaDivers_UnusedValue5;
extern omObjData *deepSeaDivers_TimerObj;
extern s16 deepSeaDivers_CountAnim;
extern TeamPlayer deepSeaDivers_TeamPlayer[];
extern CameraStat deepSeaDivers_CameraStat;
extern s16 deepSeaDivers_BoatNum[];
extern TeamObj deepSeaDivers_TeamObj[];
extern f32 deepSeaDivers_CameraRate;
extern s16 deepSeaDivers_TreasureNum;
extern DiverObjWork *deepSeaDivers_Work[];
extern omObjData *deepSeaDivers_TreasureObj[];
extern omObjData *deepSeaDivers_GameObj;
extern s16 deepSeaDivers_WorkNum;
extern omObjData *MgFloorObjs[];
s16 GMesSprLoad(s16 arg0);
void deepSeaDivers_GameInit(omObjData *obj);
void deepSeaDivers_TimerInit(omObjData *obj);
void deepSeaDivers_StageInit(omObjData *arg0);
void deepSeaDivers_FishInit(omObjData *obj);
void deepSeaDivers_BoatInit(omObjData *arg0);
void deepSeaDivers_DiverInit(omObjData *arg0);
void deepSeaDivers_TreasureInit(omObjData *arg0);
void deepSeaDivers_CameraInit(void);
void deepSeaDivers_CameraWorkInit(void);
void deepSeaDivers_CameraWorkSet(void);
void deepSeaDivers_EffectInit(void);
void deepSeaDivers_RopeInit(void);

// Starts the overlay: sets up the systems and creates the objects.
void deepSeaDivers_OvlEntry(void) {
    omObjData *obj;
    u8 cameraNo;
    s16 count;
    s16 group;
    s16 i;

    Hu3DAnimInit(0x32);
    HmfSprInit(0x20);
    omInitObjMan(0x32, 0);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    omCameraInit(1);
    cameraNo = omCameraViewAdd();
    ScissorSet(cameraNo, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cameraNo, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 10.0f, 2000.0f, 32000.0f);
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    deepSeaDivers_GameState = 0;
    deepSeaDivers_StateTime = 45;
    deepSeaDivers_EndF = 0;
    deepSeaDivers_WaitF = 1;
    deepSeaDivers_Timer = 2700;
    deepSeaDivers_IslandF = _CheckFlag(FLAG_ISLAND);
    for (i = 0; i < 256; i++) {
        deepSeaDivers_Work[i] = NULL;
    }
    deepSeaDivers_UnusedValue5 = 0;
    deepSeaDivers_TreasureNo = 0;
    deepSeaDivers_UnusedValue4 = 0;
    deepSeaDivers_UnusedValue3 = -1;
    deepSeaDivers_WorkNum = 0;
    deepSeaDivers_TreasureNum = 0;
    DataClose(DataRead(0x160014));
    deepSeaDivers_CameraInit();
    deepSeaDivers_EffectInit();
    deepSeaDivers_CountAnim = GMesSprLoad(0x7C);
    deepSeaDivers_GameObj = omAddObj(10, 0, 0, -1, deepSeaDivers_GameInit);
    MgFloorObjs[MgFloorObjNum++] = obj = omAddObj(0, 9, 0, -1, deepSeaDivers_StageInit);
    omSetStatBit(obj, 0xA0);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 6, 0, -1, deepSeaDivers_FishInit);
    deepSeaDivers_BoatNum[1] = deepSeaDivers_BoatNum[0] = 0;
    count = 0;
    for (group = 0; group < 4; group++) {
        for (i = 0; i < 4; i++) {
            if (GwPlayer[i].group == group) {
                ((s16 *) deepSeaDivers_TeamPlayer)[count++] = i;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        MgPlayerObjs[MgPlayerNum++] = deepSeaDivers_TeamObj[i].boat = omAddObj(2, 3, 0x32, -1, deepSeaDivers_BoatInit);
        MgPlayerObjs[MgPlayerNum++] = deepSeaDivers_TeamObj[i].diver = omAddObj(3, 1, 0x32, -1, deepSeaDivers_DiverInit);
    }
    for (i = 0; i < 8; i++) {
        deepSeaDivers_TreasureObj[deepSeaDivers_TreasureNum++] = omAddObj(4, 2, 0, -1, deepSeaDivers_TreasureInit);
    }
    deepSeaDivers_TimerObj = omAddObj(0, 0, 0, -1, deepSeaDivers_TimerInit);
    deepSeaDivers_CameraWorkInit();
    deepSeaDivers_CameraWorkSet();
    HmfLightColorSet(0, 0x80, 0x80, 0x80);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, 0.0f, 128.0f, 128.0f);
    deepSeaDivers_CameraStat.stopF = deepSeaDivers_CameraStat.unk_02 = 0;
    deepSeaDivers_CameraRate = 0.075f;
    deepSeaDivers_RopeInit();
}

void deepSeaDivers_GameMain(omObjData *obj);

void deepSeaDivers_GameInit(omObjData *obj) {
    obj->func_ptr = deepSeaDivers_GameMain;
    SetFadeInTypeAndTime(0, 16);
}

extern s16 deepSeaDivers_RopeNo[];
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    char pad_0C[12];
} RopePoint;
extern RopePoint deepSeaDivers_RopeStart[];
extern RopePoint deepSeaDivers_RopeEnd[];
void deepSeaDivers_RopeMain(s16 arg0, Vec *arg1, Vec *arg2);

void deepSeaDivers_RopeMainAll(void) {
    s16 i;

    for (i = 0; i < 2; i++) {
        deepSeaDivers_RopeMain(deepSeaDivers_RopeNo[i], &deepSeaDivers_RopeStart[i], &deepSeaDivers_RopeEnd[i]);
    }
}

// Set, but never read.
extern s16 deepSeaDivers_UnusedValue2;
void deepSeaDivers_ExitWatch(void);
s32 deepSeaDivers_TreasureCount(void);
void deepSeaDivers_CameraMain(void);
void deepSeaDivers_EffectMain(void);

extern s16 deepSeaDivers_FreeNum;
extern s16 deepSeaDivers_CarryNum;
// Runs the phases of the minigame.
void deepSeaDivers_GameMain(omObjData *obj) {
    switch (deepSeaDivers_GameState) {
    case 0:
        if (--deepSeaDivers_StateTime == 0) {
            deepSeaDivers_GameState++;
            deepSeaDivers_StateTime = 45;
            PlayMusic(25);
        }
        break;
    case 1:
        if (--deepSeaDivers_StateTime == 0) {
            deepSeaDivers_GameState++;
            deepSeaDivers_StateTime = 60;
            GMesCreate(0);
        }
        break;
    case 2:
        if (--deepSeaDivers_StateTime == 0) {
            deepSeaDivers_GameState++;
            deepSeaDivers_WaitF = 0;
            deepSeaDivers_CameraRate = 0.5f;
        }
        break;
    case 3:
        if (deepSeaDivers_EndF == 0) {
            if ((deepSeaDivers_FreeNum | deepSeaDivers_CarryNum) == 0) {
                deepSeaDivers_EndF = 1;
                deepSeaDivers_WaitF = 1;
                deepSeaDivers_UnusedValue2 = 10;
            }
            if (deepSeaDivers_EndF == 0 && deepSeaDivers_Timer != 0) {
                deepSeaDivers_Timer--;
            }
        }
        if (deepSeaDivers_Timer == 0 || deepSeaDivers_EndF != 0) {
            deepSeaDivers_WaitF = 1;
            if (deepSeaDivers_IslandF == 0) {
                deepSeaDivers_GameState++;
                if (deepSeaDivers_Timer == 0) {
                    GMesCreate(16);
                } else {
                    GMesCreate(2);
                }
            } else {
                deepSeaDivers_GameState = 6;
                GMesCreate(2);
            }
            HuAudSeqFadeOut(40);
        }
        break;
    case 4:
        if (GMesStatAllGet() == 2) {
            deepSeaDivers_GameState++;
            if (deepSeaDivers_EndF != 0) {
                PlayMusic(54);
            } else {
                PlayMusic(60);
            }
        }
        break;
    case 5:
        if (HuSndMusStateGet() != 0x200 && HuSndMusStateGet() != 1) {
            deepSeaDivers_GameState = -1;
            deepSeaDivers_EndF = -1;
            InitFadeOut(0, 20);
        }
        break;
    case 6:
        if (GMesStatAllGet() == 2) {
            deepSeaDivers_GameState++;
            deepSeaDivers_StateTime = 60;
        }
        break;
    case 7:
        if (--deepSeaDivers_StateTime == 0) {
            deepSeaDivers_GameState = -1;
            deepSeaDivers_EndF = -1;
            HuAudFXAllFadeOut(40);
            InitFadeOut(0, 20);
        }
        break;
    }
    deepSeaDivers_TreasureCount();
    if (omSysExitReq != 0) {
        deepSeaDivers_EndF = -1;
    }
    if (deepSeaDivers_CameraStat.stopF == 0 && deepSeaDivers_GameState != 0) {
        deepSeaDivers_CameraMain();
    }
    deepSeaDivers_RopeMainAll();
    deepSeaDivers_EffectMain();
    deepSeaDivers_ExitWatch();
}

extern void *deepSeaDivers_BackDl;
void deepSeaDivers_RopeKill(s16 arg0);
void deepSeaDivers_WorkFree(void);

extern Vtx *deepSeaDivers_BackVtx;
void deepSeaDivers_ExitWatch(void) {
    if (deepSeaDivers_EndF < 0 && WipeStatGet() == 0) {
        HuMemDirectFree(deepSeaDivers_BackVtx);
        HuMemDirectFree(deepSeaDivers_BackDl);
        deepSeaDivers_RopeKill(deepSeaDivers_RopeNo[0]);
        deepSeaDivers_RopeKill(deepSeaDivers_RopeNo[1]);
        deepSeaDivers_WorkFree();
        HuAudSeqStop();
        omOvlReturnEx(1);
    }
}

void deepSeaDivers_TimerMain(omObjData* arg0);

void deepSeaDivers_TimerInit(omObjData *obj) {
    GMesCreate(8, deepSeaDivers_Timer / 30, 160, 24);
    obj->func_ptr = deepSeaDivers_TimerMain;
}

void deepSeaDivers_TimerMain(omObjData* obj) {
    GMesTimerValueSet((deepSeaDivers_Timer + 29) / 30);
    if ((deepSeaDivers_Timer == 0) || (deepSeaDivers_EndF != 0)) {
        obj->func_ptr = NULL;
        GMesTimerEnd();
    }
}

void deepSeaDivers_BackVtxMake(void);
void deepSeaDivers_BackDlMake(Gfx *gfx, s16 arg1);

void deepSeaDivers_StageMain(omObjData *obj);
// Loads the models of the stage.
void deepSeaDivers_StageInit(omObjData *obj) {
    u16 i;
    s16 model;
    s32 index;

    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    for (i = 0; i < 2; i++) {
        index = (s16) i;
        obj->model[index] = ModelRead(deepSeaDivers_StageFile[index], 0x2D9);
        Hu3DModelPosSet(obj->model[index], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelScaleSet(obj->model[index], obj->scale.x, obj->scale.y, obj->scale.z);
        if (index == 0) {
            Hu3DMotionAttrChange(obj->model[0], 2, 2);
            HmfModelData[obj->model[0]].motionSpeed = 0.5f;
        }
    }
    deepSeaDivers_WaterInit(obj);
    i = ((s16 (*)(s32)) InitSprite)(0x440007);
    deepSeaDivers_BackVtx = HuMemDirectMalloc(0x690);
    deepSeaDivers_BackVtxMake();
    deepSeaDivers_BackDl = HuMemDirectMalloc(0x1000);
    deepSeaDivers_BackDlMake(deepSeaDivers_BackDl, i);
    model = Hu3DDisplayListModelCreate(0xC0, deepSeaDivers_BackDl, 4);
    Hu3DModelScaleSet(model, 2.0f, 2.0f, 2.0f);
    Hu3DModelPosSet(model, 0.0f, 0.0f, -2000.0f);
    obj->func_ptr = deepSeaDivers_StageMain;
}

void deepSeaDivers_WaterMain(omObjData *obj);

void deepSeaDivers_StageMain(omObjData *obj) {
    deepSeaDivers_WaterMain(obj);
}

// Makes the points of the background: 21 rows of 5.
void deepSeaDivers_BackVtxMake(void) {
    s16 row;
    s16 i;

    for (i = 0; i < 21; i++) {
        row = i * 5;
        deepSeaDivers_BackVtx[row + 0].v.ob[0] = -1900;
        deepSeaDivers_BackVtx[row + 1].v.ob[0] = -950;
        deepSeaDivers_BackVtx[row + 2].v.ob[0] = 0;
        deepSeaDivers_BackVtx[row + 3].v.ob[0] = 950;
        deepSeaDivers_BackVtx[row + 4].v.ob[0] = 1900;
        deepSeaDivers_BackVtx[row + 0].v.ob[2] = deepSeaDivers_BackVtx[row + 1].v.ob[2] = deepSeaDivers_BackVtx[row + 2].v.ob[2] = deepSeaDivers_BackVtx[row + 3].v.ob[2] = deepSeaDivers_BackVtx[row + 4].v.ob[2] = -2000;
        deepSeaDivers_BackVtx[row + 0].v.ob[1] = deepSeaDivers_BackVtx[row + 1].v.ob[1] = deepSeaDivers_BackVtx[row + 2].v.ob[1] = deepSeaDivers_BackVtx[row + 3].v.ob[1] = deepSeaDivers_BackVtx[row + 4].v.ob[1] = (140.0 - i * 20) * 5.0;
        deepSeaDivers_BackVtx[row + 0].v.tc[0] = 0;
        deepSeaDivers_BackVtx[row + 1].v.tc[0] = 0xA00;
        deepSeaDivers_BackVtx[row + 2].v.tc[0] = 0x1400;
        deepSeaDivers_BackVtx[row + 3].v.tc[0] = 0x1E00;
        deepSeaDivers_BackVtx[row + 4].v.tc[0] = 0x2800;
        deepSeaDivers_BackVtx[row + 0].v.tc[1] = deepSeaDivers_BackVtx[row + 1].v.tc[1] = deepSeaDivers_BackVtx[row + 2].v.tc[1] = deepSeaDivers_BackVtx[row + 3].v.tc[1] = deepSeaDivers_BackVtx[row + 4].v.tc[1] = i * 0x300;
        // Original quirk: the colour of vertex row + 0 is written twice and red and green of row + 4 are not set.
        deepSeaDivers_BackVtx[row + 0].v.cn[0] = deepSeaDivers_BackVtx[row + 1].v.cn[0] = deepSeaDivers_BackVtx[row + 2].v.cn[0] = deepSeaDivers_BackVtx[row + 3].v.cn[0] = deepSeaDivers_BackVtx[row + 0].v.cn[0] = 0;
        deepSeaDivers_BackVtx[row + 0].v.cn[1] = deepSeaDivers_BackVtx[row + 1].v.cn[1] = deepSeaDivers_BackVtx[row + 2].v.cn[1] = deepSeaDivers_BackVtx[row + 3].v.cn[1] = deepSeaDivers_BackVtx[row + 0].v.cn[1] = 0;
        deepSeaDivers_BackVtx[row + 0].v.cn[2] = deepSeaDivers_BackVtx[row + 1].v.cn[2] = deepSeaDivers_BackVtx[row + 2].v.cn[2] = deepSeaDivers_BackVtx[row + 3].v.cn[2] = deepSeaDivers_BackVtx[row + 4].v.cn[2] = 0;
        deepSeaDivers_BackVtx[row + 0].v.cn[3] = deepSeaDivers_BackVtx[row + 1].v.cn[3] = deepSeaDivers_BackVtx[row + 2].v.cn[3] = deepSeaDivers_BackVtx[row + 3].v.cn[3] = deepSeaDivers_BackVtx[row + 4].v.cn[3] = 0;
    }
}

typedef struct { char pad_00[8]; void *image; void *palette; } Sprite_800F7470;
void *SprAnimGet(s16);

// The background picture, drawn in 20 rows of 12 lines.
void deepSeaDivers_BackDlMake(Gfx *gfx, s16 animNo) {
    Sprite_800F7470 *sprite;
    s16 i;
    s16 cur;
    s16 prev;
    s16 next;

    sprite = SprAnimGet(animNo);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR);
    gSPSetGeometryMode(gfx++, G_CULL_BACK);
    gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gfx++, sprite->palette);
    cur = 0;
    gSPVertex(gfx++, deepSeaDivers_BackVtx, 5, 0);
    for (i = 0; i < 20; i++) {
        gDPLoadTextureTile(gfx++, sprite->image, G_IM_FMT_CI, G_IM_SIZ_8b, 160, 240, 0, i * 12, 159, i * 12 + 11, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        prev = cur;
        next = cur + 5;
        if (next >= 30) {
            next = 0;
        }
        cur = next;
        gSPVertex(gfx++, &deepSeaDivers_BackVtx[(i + 1) * 5], 5, next);
        gSP2Triangles(gfx++, prev, next, prev + 1, 0, prev + 1, next, next + 1, 0);
        gSP2Triangles(gfx++, prev + 1, next + 1, prev + 2, 0, prev + 2, next + 1, next + 2, 0);
        gSP2Triangles(gfx++, prev + 2, next + 2, prev + 3, 0, prev + 3, next + 2, next + 3, 0);
        gSP2Triangles(gfx++, prev + 3, next + 3, prev + 4, 0, prev + 4, next + 3, next + 4, 0);
    }
    gSPEndDisplayList(gfx++);
}

void deepSeaDivers_FishMain(omObjData *obj);
void deepSeaDivers_FishCreate(omObjData *obj);

void deepSeaDivers_FishInit(omObjData *obj) {
    obj->model[0] = LoadFormFile(0x16000E, 0x299);
    deepSeaDivers_FishCreate(obj);
    obj->func_ptr = deepSeaDivers_FishMain;
}

typedef struct { char pad_00[0x50]; s16 flags; s8 unk_52; char pad_53[3]; u8 padNo; char pad_57[0x69]; u16 unk_C0; char pad_C2[0x16]; void *motData; char pad_DC[0xC]; } BoatInitWork;
void deepSeaDivers_BoatMain(omObjData *arg0);
void MgObjTransSet(omObjData *obj, f32 x, f32 y, f32 z);
typedef struct SalvageWork {
               s16 isInit;
               u16 flags;
               s16 unk04[2];
               s16 state;
               s16 workNo;
               s16 team;
    Vec pos;
               Vec unk18;
               Vec unk24;
               char unk30[0xC];
               s16 unk3C[4];
               s16 unk44[4];
               s16 unk4C[4];
               s16 unk54[4];
} SalvageWork;
SalvageWork *deepSeaDivers_WorkInit(omObjData *obj);

// Loads the player on the boat, the reel and the boat.
void deepSeaDivers_BoatInit(omObjData *obj) {
    s16 playerNo = deepSeaDivers_TeamPlayer[deepSeaDivers_BoatNum[0]].boat;
    s32 dir = CharFileNoTbl[GwPlayer[playerNo].character].motionDir;
    BoatInitWork *work;
    SalvageWork *boat;

    obj->model[0] = LoadFormFile(dir | CharFileNoTbl[GwPlayer[playerNo].character].model[0], 0x299);
    HmfModelData[obj->model[0]].motionSpeed = 0.0f;
    MgObjTransSet(obj, deepSeaDivers_BoatPosX[deepSeaDivers_BoatNum[0]], 650.0f, -325.0f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    work = HuMemAllocTag(0xE8, 31000);
    obj->data = work;
    memset(work, 0, 0xE8);
    work->flags = 0;
    work->unk_52 = 0;
    work->padNo = GwPlayer[playerNo].port;
    work->unk_C0 = 0xFFFF;
    work->motData = HuMemAllocTag(obj->mtncnt * 0xE8, 31000);
    memset(work->motData, 0, obj->mtncnt * 0xE8);
    MgPlayerMotionRegister(obj, 0, dir | 0x31, 1, 0);
    MgPlayerMotionSet(obj, 0);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    HmfModelData[obj->model[0]].motionSpeed = 0.0f;
    obj->model[1] = LoadFormFile(0x3F0004, 0x499);
    HmfModelData[obj->model[1]].motionSpeed = 0.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y + 25.0, obj->trans.z + 20.0);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
    obj->model[2] = ModelRead(deepSeaDivers_BoatFile[deepSeaDivers_BoatNum[0]], 0x2D9);
    Hu3DModelScaleSet(obj->model[2], 1.0f, 1.0f, 1.0f);
    obj->func_ptr = deepSeaDivers_BoatMain;
    boat = deepSeaDivers_WorkInit(obj);
    boat->team = deepSeaDivers_BoatNum[0];
    boat->unk3C[2] = playerNo;
    deepSeaDivers_BoatNum[0]++;
}

double fmod(double x, double y);
typedef struct { f32 x; f32 y; } StickDir;
typedef struct { StickDir dir[4]; } StickDirTbl;
typedef struct { char pad_00[0x56]; s8 padNo; } BoatPlayerWork;
typedef struct {
    s16 stat; u16 flags; char pad_04[8]; s16 team; char pad_0E[2]; f32 speed; f32 baseY; char pad_18[0x2C];
    s16 playerNo; char pad_46[2]; s16 stickDir; s16 moveWait; s16 turnRest; s16 turnWait; s16 turnWay; s16 waveAngle; s16 comDir; s16 reelSe;
} BoatWork;
typedef struct {
    s32 obj;
    char pad_04[4];
} TeamDiverObj;
// Field diver of TeamObj.
extern TeamDiverObj deepSeaDivers_TeamDiverObj[];
void *deepSeaDivers_WorkGet(omObjData *);
s32 deepSeaDivers_Rand(void);
void deepSeaDivers_CameraPointAdd(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
s32 deepSeaDivers_BoatPush(omObjData *);
s16 deepSeaDivers_RopeCreate(void);
void deepSeaDivers_RopeStartSet(s16 arg0, f32 arg1, void *arg2);

extern s8 ContStkY[4];
// Turning the stick pulls the rope in. Holding it to the left or right moves the boat.
void deepSeaDivers_BoatMain(omObjData *boatObj) {
    f32 speed = 0.0f;
    StickDirTbl comDirTbl = { { { 64.0f, 0.0f }, { 0.0f, 64.0f }, { -64.0f, 0.0f }, { 0.0f, -64.0f } } };
    BoatPlayerWork *player = boatObj->data;
    BoatWork *boat;
    BoatWork *diver;
    omObjData *diverObj;
    s16 stickX;
    s16 stickY;
    s16 dir;
    s16 diff;
    s16 moving;
    f32 angle;

    boat = deepSeaDivers_WorkGet(boatObj);
    diverObj = (omObjData *) deepSeaDivers_TeamDiverObj[boat->team].obj;
    diver = deepSeaDivers_WorkGet(diverObj);
    if (boat->stat == 0) {
        boat->stat = 1;
        deepSeaDivers_RopeNo[boat->team] = deepSeaDivers_RopeCreate();
        deepSeaDivers_RopeStart[boat->team].x = boatObj->trans.x + -15.0;
        deepSeaDivers_RopeStart[boat->team].y = boatObj->trans.y + 165.0;
        deepSeaDivers_RopeStart[boat->team].z = boatObj->trans.z + 150.0;
        deepSeaDivers_RopeStartSet(deepSeaDivers_RopeNo[boat->team], speed, &deepSeaDivers_RopeStart[boat->team]);
        boat->speed = 0.0f;
        boat->baseY = boatObj->trans.y;
        boat->stickDir = -1;
        boat->moveWait = 5;
        boat->turnRest = 4;
        boat->turnWait = 4;
        boat->turnWay = 0;
        boat->waveAngle = 0;
        boat->comDir = 0;
        boat->reelSe = -1;
        return;
    }
    if (deepSeaDivers_WaitF == 0) {
        if (!(GwPlayer[boat->playerNo].flags & 1)) {
            stickX = ContStkX[player->padNo];
            stickY = ContStkY[player->padNo];
        } else if ((diver->flags & 1) && !(diver->flags & 4) && !(diver->flags & 8)) {
            stickY = 0;
            if (fabsf(diverObj->trans.x - boatObj->trans.x) >= 200.0) {
                stickX = boatObj->trans.x < diverObj->trans.x ? 64 : -64;
            } else {
                stickX = 0;
            }
        } else {
            stickX = comDirTbl.dir[boat->comDir].x;
            stickY = comDirTbl.dir[boat->comDir].y;
            if (!(GwPlayer[diver->playerNo].flags & 1)) {
                if ((u32) (deepSeaDivers_Rand() * (GwPlayer[boat->playerNo].cpu_difficulty + 15)) >> 16 != 0) {
                    boat->comDir = (boat->comDir + 1) & 3;
                }
            } else {
                if ((u32) (deepSeaDivers_Rand() * (GwPlayer[boat->playerNo].cpu_difficulty + 15)) >> 16 >= 8) {
                    boat->comDir = (boat->comDir + 1) & 3;
                }
            }
        }
        moving = 0;
        angle = fmod(atan2df(stickX, stickY) + 180.0, 360.0);
        if ((s16) (stickX | stickY) != 0) {
            dir = fmod(angle + 45.0, 360.0) / 90.0;
            if (dir == boat->stickDir) {
                if (boat->moveWait != 0) {
                    boat->moveWait--;
                }
                if (boat->turnWait != 0) {
                    if (--boat->turnWait == 0 && boat->reelSe >= 0) {
                        HuAudFXStop(boat->reelSe);
                        boat->reelSe = -1;
                    }
                } else {
                    boat->turnRest = 4;
                }
                moving = 1;
            } else {
                diff = dir - boat->stickDir;
                if (diff < 0) {
                    diff += 4;
                }
                if (boat->turnWay == 0) {
                    if (diff == 1) {
                        boat->turnWay = 1;
                    }
                    if (diff == 3) {
                        boat->turnWay = 2;
                    }
                }
                if ((boat->turnWay == 1 && diff == 1) || (boat->turnWay == 2 && diff == 3)) {
                    if (boat->turnRest != 0) {
                        boat->turnRest--;
                    }
                    boat->turnWait = 4;
                    if (boat->reelSe < 0) {
                        boat->reelSe = HuAudFXPlayPlayerChecked(0x342, boat->playerNo);
                    }
                } else {
                    boat->turnWay = 0;
                }
                boat->moveWait = 5;
            }
            if (boat->moveWait == 0) {
                if (dir == 1 && boat->speed > -10.0) {
                    boat->speed -= 2.0;
                }
                if (dir == 3 && boat->speed < 10.0) {
                    boat->speed += 2.0;
                }
            }
            boat->stickDir = dir;
        } else {
            boat->stickDir = -1;
            boat->moveWait = 5;
            boat->turnRest = 4;
            boat->turnWait = 4;
            boat->turnWay = 0;
            if (boat->reelSe >= 0) {
                HuAudFXStop(boat->reelSe);
                boat->reelSe = -1;
            }
        }
        if (boat->turnRest == 0) {
            HmfModelData[boatObj->model[0]].motionSpeed = 1.0f;
            speed = 10.0f;
        } else {
            s16 model = boatObj->model[0];

            HmfModelData[model].motionSpeed = 0.0f;
            speed = HmfModelData[model].motionSpeed;
        }
        if (moving == 0 && boat->speed != 0.0) {
            if (boat->speed > 0.0) {
                boat->speed -= 1.0;
                if (boat->speed < 0.0) {
                    boat->speed = 0.0f;
                }
            } else {
                boat->speed += 1.0;
                if (boat->speed > 0.0) {
                    boat->speed = 0.0f;
                }
            }
        }
        boatObj->trans.x += boat->speed;
        boatObj->trans.y = boat->baseY + sindf(fmod(boat->waveAngle, 360.0)) * 5.0;
        boat->waveAngle += 4;
        if ((s16) deepSeaDivers_BoatPush(boatObj) != 0) {
            if (!(boat->stat & 2)) {
                HuAudFXPlayPlayerChecked(0x343, boat->playerNo);
                boat->stat |= 2;
            }
        } else {
            boat->stat &= ~2;
        }
    } else {
        HmfModelData[boatObj->model[0]].motionSpeed = 0.0f;
        if (boat->reelSe >= 0) {
            HuAudFXStop(boat->reelSe);
            boat->reelSe = -1;
        }
    }
    Hu3DModelPosSet(boatObj->model[1], boatObj->trans.x, boatObj->trans.y + 25.0, boatObj->trans.z + 20.0);
    Hu3DModelPosSet(boatObj->model[2], boatObj->trans.x, boatObj->trans.y, boatObj->trans.z);
    deepSeaDivers_RopeStart[boat->team].x = boatObj->trans.x + -15.0;
    deepSeaDivers_RopeStart[boat->team].y = boatObj->trans.y + 165.0;
    deepSeaDivers_RopeStart[boat->team].z = boatObj->trans.z + 150.0;
    deepSeaDivers_RopeStartSet(deepSeaDivers_RopeNo[boat->team], speed, &deepSeaDivers_RopeStart[boat->team]);
    MgPlayerMotionUpdate(boatObj);
    deepSeaDivers_CameraPointAdd(boatObj->trans.x, boatObj->trans.y + 200.0, boatObj->trans.z, 0.0f);
}

typedef struct { char pad_00[0x50]; s16 flags; s8 unk_52; char pad_53[3]; s8 padNo; char pad_57; s8 charNo; char pad_59[0x55]; s16 vibWait; char pad_B0[0x10]; u16 unk_C0; char pad_C2[0x16]; void *motData; char pad_DC[0xC]; } DiverInitWork;
typedef struct { char pad_00[0xC]; s16 team; char pad_0E[0x36]; s16 playerNo; } DiverTeamWork;
extern s16 deepSeaDivers_DiverNum[];
// Second number of each entry of TeamPlayer.
extern s16 deepSeaDivers_TeamDiver[][2];
void deepSeaDivers_DiverMain(omObjData *arg0);

// Loads the diver of a team.
void deepSeaDivers_DiverInit(omObjData *obj) {
    s16 playerNo = deepSeaDivers_TeamDiver[deepSeaDivers_DiverNum[0]][0];
    s32 dir = CharFileNoTbl[GwPlayer[playerNo].character].motionDir;
    DiverInitWork *work;
    DiverTeamWork *diver;

    obj->model[0] = LoadFormFile(dir | CharFileNoTbl[GwPlayer[playerNo].character].model[0], 0x299);
    MgObjTransSet(obj, deepSeaDivers_BoatPosX[deepSeaDivers_DiverNum[0]], 325.0f, -200.0f);
    MgObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    obj->data = work = HuMemAllocTag(0xE8, 0x7918);
    memset(work, 0, 0xE8);
    work->flags = 0;
    work->unk_52 = 0;
    work->padNo = GwPlayer[playerNo].port;
    work->unk_C0 = -1;
    work->charNo = GwPlayer[playerNo].character;
    work->vibWait = 0;
    obj->func_ptr = deepSeaDivers_DiverMain;
    work->motData = HuMemAllocTag(obj->mtncnt * 0xE8, 0x7918);
    memset(work->motData, 0, obj->mtncnt * 0xE8);
    MgPlayerMotionRegister(obj, 0, dir | 0xC, 1, 0);
    MgPlayerMotionRegister(obj, 1, dir | 0x13, 1, 0);
    MgPlayerMotionRegister(obj, 2, dir | 0x14, 1, 0);
    MgPlayerMotionRegister(obj, 3, dir | 0x16, 2, 0);
    MgPlayerMotionRegister(obj, 4, dir | 0x17, 1, 0);
    MgPlayerMotionRegister(obj, 5, dir | 0x24, 2, 0);
    diver = (DiverTeamWork *) deepSeaDivers_WorkInit(obj);
    diver->team = deepSeaDivers_DiverNum[0];
    diver->playerNo = playerNo;
    deepSeaDivers_DiverNum[0]++;
}

// state: 0 = swims, 1 = has a chest, -1 = out of air. flags: 1 = can hold a chest, 2 = at the surface, 4 = chokes, 8 =
// has a chest, 0x10 = goes to a free chest, 0x20 = swims against a rock, 0x40 = swims around a rock.
typedef struct {
    s16 stat;
    s16 flags;
    s16 radiusX;
    s16 radiusY;
    s16 state;
    s16 no;
    s16 team;
    char pad_0E[2];
    f32 posX;
    f32 posY;
    f32 posZ;
    f32 oldX;
    f32 oldY;
    f32 speedGoal;
    f32 rotX;
    f32 rotY;
    char pad_30[0x10];
    s16 comTarget;
    s16 comAngle;
    s16 playerNo;
    s16 comAngleOld;
    s16 unk_48;
    s16 reviveTime;
    s16 bubbleWait;
    u16 airTime;
    s16 chokeTime;
    s16 surfaceTime;
    s16 unk_54;
    s16 aroundTime;
    s16 rockTime;
    u16 oldBtn;
    s16 swimTime;
    s16 treasureNo;
} DiverWork;
typedef struct {
    char pad_00[0x3C];
    f32 angle;
    f32 speed;
    char pad_44[0x12];
    s8 padNo;
    char pad_57[0x57];
    u16 vibWait;
    char pad_B0[0x10];
    u16 unk_C0;
} DiverPlayerWork;
s32 MgStickSmooth(omObjData *obj, s16 x, s16 z);
void Hu3DMotionOverlaySet(s16 modelId, s16 motion, s16 attr);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
void guTranslateF(float mf[4][4], float x, float y, float z);
s16 deepSeaDivers_ComDiverMain(omObjData *arg0);
void deepSeaDivers_LimitPos(s32, f32 *, f32 *, f32 *);
s16 deepSeaDivers_HitRocks(f32 *x, f32 *y, s16 radius, s16 isFloor, f32 *pushX, f32 *pushY);
s16 deepSeaDivers_TreasureFind(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void deepSeaDivers_DiverPush(omObjData *arg0, f32 arg1, f32 arg2);
s16 deepSeaDivers_EffectAdd(s16 type, f32 x, f32 y, f32 z, s16 attr);
void deepSeaDivers_RopePull(s16 arg0, Vec *arg1, Vec *arg2);

extern u16 ContBtn[4];
// A diver sinks slowly and has air for 20 seconds. Then he drops the chest and floats up.
void deepSeaDivers_DiverMain(omObjData *obj) {
    Matrix4f mtx;
    f32 pushX;
    f32 pushY;
    DiverPlayerWork *work = obj->data;
    DiverWork *diver = deepSeaDivers_WorkGet(obj);
    DiverWork *treasure;
    HmfNodeData *node;
    s32 stick;
    s16 stickX;
    s16 stickY;
    u16 pressed;
    s8 padNo;
    s16 index;
    s16 next;
    s16 hit;
    s16 isFloor;
    f64 turned;
    f32 heading;
    f32 angle;
    f32 rate;
    f32 cosine;

    if (diver->stat >= 0) {
        diver->stat |= 0x8000;
        diver->flags = 1;
        diver->radiusX = diver->radiusY = 30;
        diver->comTarget = -1;
        diver->comAngle = 0;
        diver->comAngleOld = 0;
        diver->unk_48 = 0;
        diver->reviveTime = 0;
        diver->bubbleWait = 0;
        diver->airTime = 600;
        diver->chokeTime = 0;
        diver->surfaceTime = 0;
        diver->unk_54 = 0;
        diver->aroundTime = 0;
        diver->rockTime = 0;
        diver->oldBtn = 0;
        diver->treasureNo = -1;
        deepSeaDivers_RopeEnd[diver->team].x = obj->trans.x;
        deepSeaDivers_RopeEnd[diver->team].y = obj->trans.y;
        deepSeaDivers_RopeEnd[diver->team].z = obj->trans.z;
        return;
    }
    heading = work->angle;
    padNo = work->padNo;
    diver->oldX = obj->trans.x;
    diver->oldY = obj->trans.y;
    if (deepSeaDivers_WaitF == 0 && diver->state >= 0) {
        if (!(GwPlayer[diver->playerNo].flags & 1)) {
            stick = MgStickSmooth(obj, ContStkX[padNo], ContStkY[padNo]);
            stickX = stick >> 16;
            stickY = stick;
            pressed = ContBtn[padNo] & ~diver->oldBtn;
            diver->oldBtn = ContBtn[padNo];
        } else {
            stickX = stickY = 0;
            pressed = deepSeaDivers_ComDiverMain(obj);
        }
        if (pressed & 0x8000) {
            diver->speedGoal += 0.4;
            if (diver->speedGoal > 2.0) {
                diver->speedGoal = 2.0f;
            }
            if (diver->bubbleWait == 0) {
                deepSeaDivers_EffectAdd(0, obj->trans.x, obj->trans.y, obj->trans.z, diver->no);
                diver->bubbleWait = 4;
                CharFXPlayPlayer(diver->flags & 2 ? 376 : 355, diver->playerNo);
            } else {
                diver->bubbleWait--;
            }
            diver->swimTime = 16;
            if (work->vibWait == 0) {
                omVibrate(diver->playerNo, 5, 0, 5);
                work->vibWait = 16;
            }
        } else if (diver->swimTime != 0) {
            diver->swimTime--;
        } else {
            diver->speedGoal -= 0.1;
            if (diver->speedGoal < 0.0) {
                diver->speedGoal = 0.0f;
            }
        }
        if (work->vibWait != 0) {
            work->vibWait--;
        }
        if (diver->treasureNo < 0) {
            node = HmfModelData[obj->model[0]].hmf->nodes;
            guTranslateF(mtx, obj->trans.x, obj->trans.y, obj->trans.z);
            MtxRotate(mtx, diver->rotX + node->rot.x - 90.0, diver->rotY + node->rot.y, 0.0f);
            MtxTranslate(mtx, 0.0f, -7.5f, 30.0f);
            diver->treasureNo = deepSeaDivers_TreasureFind(mtx[3][0], mtx[3][1], 40.0f, 40.0f);
            if (diver->treasureNo >= 0) {
                diver->state = 1;
                treasure = deepSeaDivers_WorkGet(deepSeaDivers_TreasureObj[diver->treasureNo]);
                treasure->state = 1;
                treasure->comTarget = 16;
                treasure->treasureNo = diver->team;
                omVibrate(diver->playerNo, 20, 0, 20);
                omVibrate(deepSeaDivers_TeamPlayer[diver->team].boat, 20, 0, 20);
                HuAudFXPlayPlayerChecked(836, diver->playerNo);
            }
        }
    } else {
        if (!(GwPlayer[diver->playerNo].flags & 1)) {
            MgStickSmooth(obj, ContStkX[padNo], ContStkY[padNo]);
        }
        stickX = stickY = 0;
        diver->speedGoal = work->speed = 0.0f;
    }
    if (work->speed != diver->speedGoal) {
        if (work->speed > diver->speedGoal) {
            work->speed -= 0.08;
            if (work->speed < diver->speedGoal) {
                work->speed = diver->speedGoal;
            }
        } else {
            work->speed += 0.08;
            if (work->speed > diver->speedGoal) {
                work->speed = diver->speedGoal;
            }
        }
    }
    if (diver->state >= 0) {
        if (diver->chokeTime != 0) {
            MgPlayerMotionSet(obj, 1);
        } else {
            switch (diver->state) {
                case 0:
                    if (work->speed < 0.2) {
                        MgPlayerMotionSet(obj, 4);
                    } else {
                        MgPlayerMotionSet(obj, 0);
                    }
                    break;
                case 1:
                    MgPlayerMotionSet(obj, 0);
                    break;
            }
        }
    } else if (diver->reviveTime == 0) {
        MgPlayerMotionSet(obj, 2);
        HmfModelData[obj->model[0]].attr ^= 4;
    } else {
        MgPlayerMotionSet(obj, 0);
    }
    if (diver->flags & 8) {
        Hu3DMotionOverlaySet(obj->model[0], HmfModelData[obj->motion[5]].motionNo, 0);
    } else {
        HmfModelData[obj->model[0]].layerMotionNo = -1;
    }
    if (!(GwPlayer[diver->playerNo].flags & 1)) {
        angle = atan2df(stickX, -stickY) + 180.0;
    } else {
        angle = diver->comAngle;
    }
    if (angle >= 360.0) {
        angle -= 360.0;
    }
    if (angle != heading) {
        if ((angle - heading < -180.0f && angle - heading < 0.0f) || (angle - heading < 180.0f && angle - heading > 0.0f)) {
            heading += 10.0f;
            if ((angle - heading > -180.0f && angle - heading < 0.0f) || (angle - heading > 180.0f && angle - heading > 0.0f)) {
                heading = angle;
            }
            if (heading > 360.0) {
                heading -= 360.0;
            }
        } else {
            heading -= 10.0f;
            if ((angle - heading < -180.0f && angle - heading < 0.0f) || (angle - heading < 180.0f && angle - heading > 0.0f)) {
                heading = angle;
            }
            if (heading < 0.0) {
                heading += 360.0;
            }
        }
    }
    work->angle = heading;
    index = heading / 90.0;
    rate = (heading - index * 90.0) / 90.0;
    next = index + 1;
    if (next >= 4) {
        next = 0;
    }
    diver->rotX = deepSeaDivers_SwimRotTbl[index].x + rate * (deepSeaDivers_SwimRotTbl[next].x - deepSeaDivers_SwimRotTbl[index].x);
    diver->rotX *= work->speed / 2.0;
    diver->rotY = rate * (deepSeaDivers_SwimRotTbl[next].y - deepSeaDivers_SwimRotTbl[index].y) + deepSeaDivers_SwimRotTbl[index].y;
    obj->rot.x = diver->rotX;
    obj->rot.y = diver->rotY;
    obj->rot.z = 0.0f;
    obj->trans.x -= sindf(heading) * work->speed * 5.0;
    obj->trans.y += cosdf(heading) * work->speed * 5.0;
    if (diver->unk_54 != 0) {
        if (diver->unk_54 > 0) {
            diver->unk_54--;
        } else {
            diver->unk_54++;
        }
    }
    if (obj->trans.y > 475.0) {
        if (obj->trans.y >= 625.0) {
            diver->surfaceTime++;
            diver->unk_54 = -fabs(sindf(diver->surfaceTime * 4.5) * 4.0);
            if (!(diver->flags & 2)) {
                deepSeaDivers_EffectAdd(1, obj->trans.x, obj->trans.y, obj->trans.z, 0);
                CharFXPlayPlayer(369, diver->playerNo);
            }
            diver->flags |= 2;
            if (diver->surfaceTime % 80 == 0 && deepSeaDivers_WaitF == 0) {
                CharFXPlayPlayer(369, diver->playerNo);
            }
            if (diver->state < 0 && diver->reviveTime == 0) {
                diver->flags = (diver->flags | 1) & ~4;
                HmfModelData[obj->model[0]].attr &= ~4;
                diver->reviveTime = 30;
            }
        } else {
            obj->trans.y += 1.0;
        }
        if (obj->trans.y < 585.0) {
            diver->surfaceTime = 0;
            if (diver->flags & 2) {
                deepSeaDivers_EffectAdd(1, obj->trans.x, obj->trans.y, obj->trans.z, 0);
                CharFXPlayPlayer(362, diver->playerNo);
            }
            diver->flags &= ~2;
        }
        if (obj->trans.y > 485.0) {
            if (diver->chokeTime != 0) {
                diver->flags &= ~4;
                diver->state = 0;
                diver->chokeTime = 0;
            }
            diver->airTime = 600;
        }
    } else if (deepSeaDivers_WaitF == 0) {
        obj->trans.y -= 1.0;
        if (diver->treasureNo >= 0) {
            treasure = deepSeaDivers_WorkGet(deepSeaDivers_TreasureObj[diver->treasureNo]);
            obj->trans.y -= (f32) treasure->surfaceTime / 96.0 * 5.0;
        }
        if (deepSeaDivers_WaitF == 0 && diver->airTime-- == 0) {
            diver->flags |= 4;
            diver->chokeTime = 180;
            deepSeaDivers_EffectAdd(2, 0.0f, 0.0f, 0.0f, diver->no);
        }
    }
    rate = obj->trans.z;
    deepSeaDivers_RopePull(deepSeaDivers_RopeNo[diver->team], (Vec *) &obj->trans, (Vec *) &obj->trans);
    obj->trans.z = rate;
    deepSeaDivers_DiverPush(obj, obj->trans.x - diver->oldX, obj->trans.y - diver->oldY);
    deepSeaDivers_LimitPos(0, &obj->trans.x, &obj->trans.y, &obj->trans.z);
    diver->flags &= ~0x20;
    if (diver->state >= 0) {
        pushX = pushY = 0.0f;
        turned = fmod(work->angle + 90.0f, 360.0);
        isFloor = 0;
        if (turned < 180.0) {
            isFloor = 1;
        }
        hit = deepSeaDivers_HitRocks(&obj->trans.x, &obj->trans.y, 50, isFloor, &pushX, &pushY);
        rate = -sindf(work->angle);
        cosine = cosdf(work->angle);
        if (hit != 0 && rate * pushX + cosine * pushY < -0.75) {
            diver->flags |= 0x20;
            if (diver->rockTime < 16) {
                diver->rockTime++;
            } else if (diver->aroundTime == 0) {
                diver->comAngleOld = diver->comAngle;
                diver->aroundTime = (deepSeaDivers_Rand() & 0x97) | 0x90;
                diver->flags |= 0x40;
            }
        } else {
            diver->rockTime = 0;
        }
    }
    deepSeaDivers_RopeEnd[diver->team].x = obj->trans.x;
    deepSeaDivers_RopeEnd[diver->team].y = obj->trans.y;
    deepSeaDivers_RopeEnd[diver->team].z = obj->trans.z;
    if (diver->reviveTime != 0) {
        if (diver->reviveTime < 9) {
            rate = (f32) diver->reviveTime / 8.0;
        } else {
            rate = 1.0f;
        }
        obj->rot.x = rate * -90.0;
        obj->rot.y = 0.0f;
        diver->reviveTime--;
        if (diver->reviveTime == 0) {
            diver->state = 0;
            diver->airTime = 300;
            if (GwPlayer[diver->playerNo].flags & 1) {
                diver->comAngle = 0;
            }
        } else if (diver->reviveTime == 15) {
            deepSeaDivers_EffectAdd(4, obj->trans.x, obj->trans.y, obj->trans.z, diver->team);
        }
    }
    if (diver->state >= 0 && diver->chokeTime != 0) {
        if (diver->chokeTime % 30 == 0) {
            CharFXPlayPlayer(383, diver->playerNo);
        }
        diver->chokeTime--;
        if (diver->chokeTime == 0) {
            diver->flags &= ~1;
            diver->state = -1;
            work->unk_C0 = -1;
            MgPlayerMotionSet(obj, 2);
            HmfModelData[obj->model[0]].layerMotionNo = -1;
            CharFXPlayPlayer(391, diver->playerNo);
        }
        if (!(diver->chokeTime & 7)) {
            deepSeaDivers_EffectAdd(0, obj->trans.x, obj->trans.y, obj->trans.z, diver->no);
        }
    }
    diver->posX = obj->trans.x;
    diver->posY = obj->trans.y;
    diver->posZ = obj->trans.z;
    deepSeaDivers_CameraPointAdd(obj->trans.x, obj->trans.y, obj->trans.z, 0.0f);
    if (diver->treasureNo < 0) {
        diver->flags &= ~8;
    } else {
        diver->flags |= 8;
    }
    MgPlayerMotionUpdate(obj);
}

typedef struct { s16 size; s16 x; s16 y; u16 coinNum; } TreasurePlace;
typedef struct { TreasurePlace entries[8]; } TreasurePlaceTbl;
typedef struct { char pad_00[0x34]; f32 scale; char pad_38[0x16]; u16 coinNum; } TreasureInitWork;
f32 deepSeaDivers_FloorHeight(f32 arg0, f32 arg1);
void deepSeaDivers_TreasureMain(omObjData *arg0);

// Loads the chests and puts them on the rocks. The one in the deep is bigger.
void deepSeaDivers_TreasureInit(omObjData *obj) {
    TreasurePlaceTbl placeTbl = { {
        { 1, -320, 40, 1 },
        { 1, -150, -40, 2 },
        { 1, -380, -180, 3 },
        { 1, 320, 40, 1 },
        { 1, 150, -40, 2 },
        { 1, 380, -180, 3 },
        { 1, 0, -160, 5 },
        { 2, 0, -2000, 10 }
    } };
    f32 height;
    TreasureInitWork *work;

    obj->func_ptr = deepSeaDivers_TreasureMain;
    height = deepSeaDivers_FloorHeight((f32) placeTbl.entries[deepSeaDivers_TreasureNo].x * 5.0, (f32) placeTbl.entries[deepSeaDivers_TreasureNo].y * 5.0);
    if (deepSeaDivers_TreasureNo == 0) {
        obj->model[0] = LoadFormFile(0x16000F, 0x99);
        obj->model[1] = LoadFormFile(0x440005, 0x99);
    } else {
        obj->model[0] = Hu3DModelLink(deepSeaDivers_TreasureObj[0]->model[0]);
        obj->model[1] = Hu3DModelLink(deepSeaDivers_TreasureObj[0]->model[1]);
    }
    MgObjTransSet(obj, placeTbl.entries[deepSeaDivers_TreasureNo].x * 5.0, height, -300.0f);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    MgObjScaleSet(obj, (f32) placeTbl.entries[deepSeaDivers_TreasureNo].size * 75.0 / 50.0, (f32) placeTbl.entries[deepSeaDivers_TreasureNo].size * 75.0 / 50.0, (f32) placeTbl.entries[deepSeaDivers_TreasureNo].size * 75.0 / 50.0 * 0.5);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    HmfModelData[obj->model[0]].motionSpeed = 0.0f;
    work = (TreasureInitWork *) deepSeaDivers_WorkInit(obj);
    work->coinNum = placeTbl.entries[deepSeaDivers_TreasureNo].coinNum;
    work->scale = obj->scale.x;
    deepSeaDivers_TreasureNo++;
}

// state: 0 = falls or lies, 1 = a diver has it, 2 = at the surface, 3 = opens, -1 = gone. A diver is read with the same
// type.
typedef struct {
    s16 stat;
    u16 flags;
    s16 radiusX;
    s16 radiusY;
    s16 state;
    char pad_0A[6];
    f32 posX;
    f32 posY;
    f32 posZ;
    char pad_1C[4];
    f32 fallSpeed;
    char pad_24[4];
    f32 rotX;
    f32 rotY;
    char pad_30[4];
    f32 scale;
    char pad_38[8];
    s16 time;
    u16 unk_42;
    char pad_44[0xA];
    s16 coinNum;
    s16 fallAccel;
    s16 weight;
    s16 coinRest;
    char pad_56[6];
    s16 swellTime;
    s16 team;
} TreasureWork;
typedef struct { char pad_00[0x58]; s8 charNo; } DiverCharWork;

// Runs one treasure chest.
void deepSeaDivers_TreasureMain(omObjData *treasureObj) {
    Mat4 mtx;
    // Never used. Only the size of the stack frame in the ROM asks for it.
    Vec2f unused;
    TreasureWork *treasure;
    TreasureWork *diver;
    DiverCharWork *player;
    HmfNodeData *node;
    omObjData *diverObj;
    f32 x;
    f32 y;
    f32 value;

    treasure = deepSeaDivers_WorkGet(treasureObj);
    if (treasure->stat >= 0) {
        treasure->stat |= 0x8080;
        treasure->posX = HmfModelData[treasureObj->model[0]].posX;
        treasure->posY = HmfModelData[treasureObj->model[0]].posY;
        treasure->posZ = HmfModelData[treasureObj->model[0]].posZ;
        treasure->unk_42 = ((u32) deepSeaDivers_Rand() * 3) >> 16;
        value = HmfModelData[treasureObj->model[0]].scaleX;
        if (treasure->coinNum < 10) {
            treasure->fallAccel = 4;
            treasure->weight = 224;
        } else {
            treasure->fallAccel = 5;
            treasure->weight = 256;
        }
        treasure->swellTime = 24;
        treasure->team = -1;
        treasure->radiusX = value * 9.0 * 5.0;
        treasure->radiusY = value * 7.5 * 5.0;
        return;
    }
    switch (treasure->state) {
        case 0:
            if (treasure->fallSpeed < (f32) treasure->weight / 32.0) {
                treasure->fallSpeed += (f32) treasure->fallAccel / 128.0;
            }
            value = deepSeaDivers_FloorHeight(treasureObj->trans.x, treasureObj->trans.y);
            if ((treasureObj->trans.y -= treasure->fallSpeed * 5.0) < value) {
                treasureObj->trans.y = value;
            }
            treasureObj->trans.z = -600.0f;
            deepSeaDivers_LimitPos(0, &treasureObj->trans.x, &treasureObj->trans.y, &treasureObj->trans.z);
            treasure->swellTime = 24;
            treasureObj->scale.x = treasureObj->scale.y = treasure->scale;
            if (deepSeaDivers_GameState == 0) {
                if (deepSeaDivers_StateTime & 7) {
                    HmfModelData[treasureObj->model[0]].attr &= ~4;
                    HmfModelData[treasureObj->model[1]].attr |= 4;
                } else {
                    HmfModelData[treasureObj->model[0]].attr |= 4;
                    HmfModelData[treasureObj->model[1]].attr &= ~4;
                }
            }
            break;
        case 1:
            if (treasure->swellTime != 0) {
                treasure->swellTime--;
                value = fabs(sindf(treasure->swellTime * 22.5)) * 0.5 + 1.0;
                treasureObj->scale.x = treasureObj->scale.y = value * treasure->scale;
            }
            diverObj = (omObjData *) deepSeaDivers_TeamDiverObj[treasure->team].obj;
            diver = deepSeaDivers_WorkGet(diverObj);
            if (!(diver->flags & 1)) {
                treasure->state = 0;
                diver->team = treasure->team = -1;
            } else {
                node = HmfModelData[diverObj->model[0]].hmf->nodes;
                player = diverObj->data;
                guTranslateF(mtx, diverObj->trans.x, diverObj->trans.y, diverObj->trans.z);
                MtxRotate(mtx, diver->rotX + node->rot.x - 90.0, diver->rotY + node->rot.y, 0.0f);
                MtxTranslate(mtx, deepSeaDivers_TreasureOfsTbl[player->charNo].x, deepSeaDivers_TreasureOfsTbl[player->charNo].y, deepSeaDivers_TreasureOfsTbl[player->charNo].z);
                x = mtx[3][0];
                y = mtx[3][1];
                if (treasure->time != 0) {
                    value = (f32) (16 - treasure->time) / 16.0;
                    treasureObj->trans.x = value * (x - treasureObj->trans.x) + treasureObj->trans.x;
                    treasureObj->trans.y = value * (y - treasureObj->trans.y) + treasureObj->trans.y;
                    treasureObj->trans.z = value * 108.0 * 5.0 + -600.0;
                    treasure->time--;
                } else {
                    treasureObj->trans.x = x;
                    treasureObj->trans.y = y;
                    treasureObj->trans.z = -60.0f;
                }
            }
            if (diverObj->trans.y >= 585.0) {
                treasure->stat &= ~0x80;
                treasure->state++;
                diver->state = 0;
                diver->team = -1;
            }
            deepSeaDivers_LimitPos(0, &treasureObj->trans.x, &treasureObj->trans.y, &treasureObj->trans.z);
            break;
        case 2:
            if (treasureObj->trans.y < 625.0) {
                treasureObj->trans.y += 5.0;
            } else {
                treasure->state++;
                HmfModelData[treasureObj->model[0]].motionSpeed = 1.0f;
                treasure->time = 80;
                PlaySound(406);
                treasure->coinRest = treasure->coinNum;
                GwPlayer[deepSeaDivers_TeamPlayer[treasure->team].boat].coins_mg += treasure->coinRest;
                GwPlayer[deepSeaDivers_TeamPlayer[treasure->team].diver].coins_mg += treasure->coinRest;
                deepSeaDivers_UnusedValue3 = 1;
            }
            break;
        case 3:
            if (treasure->time-- == 0) {
                treasure->state = -1;
            }
            if (treasure->time < 32 && !(treasure->time & 1) && treasure->coinRest != 0) {
                deepSeaDivers_EffectAdd(3, treasureObj->trans.x, treasureObj->trans.y + treasureObj->scale.x * 8.0 * 5.0, treasureObj->trans.z, (treasure->team << 8) | treasure->unk_42);
                treasure->coinRest--;
            }
            if (treasure->time < 16) {
                HmfModelData[treasureObj->model[0]].attr ^= 4;
            }
            break;
    }
    treasure->posX = treasureObj->trans.x;
    treasure->posY = treasureObj->trans.y;
    treasure->posZ = treasureObj->trans.z;
    if (deepSeaDivers_GameState == 0 && treasure->coinNum == 10) {
        deepSeaDivers_CameraPointAdd(treasureObj->trans.x, treasureObj->trans.y, treasureObj->trans.z, 0.0f);
    }
}

typedef struct SalvageEffect {
               s16 flags;
               s16 type;
               s16 group;
               s16 param;
               Vec pos;
               f32 scaleX;
               f32 scaleY;
               s16 work[8];
} SalvageEffect;
extern SalvageEffect deepSeaDivers_Effect[64];
extern s16 deepSeaDivers_EffectAnim[];
void deepSeaDivers_EffectEnd(s16 no);

// Moves a bubble: it sways, rises and fades.
void deepSeaDivers_EffectBubble(s16 no) {
    if (deepSeaDivers_Effect[no].flags >= 0) {
        deepSeaDivers_Effect[no].flags |= 0x8000;
        SprAttrSet(deepSeaDivers_Effect[no].group, 0, deepSeaDivers_Rand() & 1);
        SprAnimSet(deepSeaDivers_Effect[no].group, 0, deepSeaDivers_EffectAnim[0], 0);
        HuSprAnmModeSet(deepSeaDivers_Effect[no].group, 0, 0);
        SprBankSet(deepSeaDivers_Effect[no].group, 0, (deepSeaDivers_Rand() & 3) + 15);
        deepSeaDivers_Effect[no].work[2] = 32;
    }
    deepSeaDivers_Effect[no].pos.x += sindf(deepSeaDivers_Effect[no].work[0] * 4 % 360) * 5.0;
    deepSeaDivers_Effect[no].pos.y += 5.0;
    deepSeaDivers_Effect[no].scaleY = sindf(deepSeaDivers_Effect[no].work[0] * 32 % 360) * 0.125 + 0.875;
    deepSeaDivers_Effect[no].work[0]++;
    if (deepSeaDivers_Effect[no].work[1] != 0) {
        if (--deepSeaDivers_Effect[no].work[1] == 0) {
            deepSeaDivers_EffectEnd(no);
        }
        HuSprAlphaSet(deepSeaDivers_Effect[no].group, 0, (u16)deepSeaDivers_Effect[no].work[1] * 32);
    } else if (--deepSeaDivers_Effect[no].work[2] == 0 || deepSeaDivers_Effect[no].pos.y >= 465.0) {
        deepSeaDivers_Effect[no].work[1] = 8;
    }
}

void deepSeaDivers_EffectSplash(s16 no) {
    if (deepSeaDivers_Effect[no].flags >= 0) {
        deepSeaDivers_Effect[no].flags |= 0x8000;
        deepSeaDivers_Effect[no].work[0] = 60;
        deepSeaDivers_Effect[no].pos.y = 665.0f;
        SprAnimSet(deepSeaDivers_Effect[no].group, 0, deepSeaDivers_EffectAnim[0], 3);
        deepSeaDivers_Effect[no].scaleX = 0.75f;
        deepSeaDivers_Effect[no].scaleY = 0.5f;
    } else if (HuSprAnmFlagsGet(deepSeaDivers_Effect[no].group, 0) & 2) {
        deepSeaDivers_EffectEnd(no);
    }
}

// Counts down over a diver who has no more air.
void deepSeaDivers_EffectCount(s16 no) {
    DiverObjWork *work;

    if (deepSeaDivers_Effect[no].flags >= 0) {
        deepSeaDivers_Effect[no].flags |= 0x8080;
        deepSeaDivers_Effect[no].work[0] = 180;
        SprScaleSet(deepSeaDivers_Effect[no].group, 0, 0.75f, 0.75f);
        SprAnimSet(deepSeaDivers_Effect[no].group, 0, deepSeaDivers_CountAnim, 0);
    }
    HuSprAnmSet(deepSeaDivers_Effect[no].group, 0, (deepSeaDivers_Effect[no].work[0] - 1) / 30, 0);
    work = deepSeaDivers_Work[deepSeaDivers_Effect[no].param];
    deepSeaDivers_Effect[no].pos.x = work->pos.x;
    deepSeaDivers_Effect[no].pos.y = work->pos.y + 120.0;
    if (--deepSeaDivers_Effect[no].work[0] == 0 || !(work->flags & 4)) {
        deepSeaDivers_EffectEnd(no);
    }
}

extern s16 deepSeaDivers_CoinAnim;

// A coin flies from the chest to the boat of the team.
void deepSeaDivers_EffectCoin(s16 no) {
    f32 rate;
    f32 base;

    if (deepSeaDivers_Effect[no].flags >= 0) {
        deepSeaDivers_Effect[no].flags |= 0x8000;
        SprAnimSet(deepSeaDivers_Effect[no].group, 0, deepSeaDivers_CoinAnim, 0);
        deepSeaDivers_Effect[no].work[0] = 24;
        deepSeaDivers_Effect[no].work[1] = ((deepSeaDivers_Rand() & 7) + 8) * 8;
        deepSeaDivers_Effect[no].work[2] = deepSeaDivers_Effect[no].pos.x;
        deepSeaDivers_Effect[no].work[3] = 2;
        deepSeaDivers_Effect[no].work[4] = deepSeaDivers_Effect[no].work[1];
        deepSeaDivers_Effect[no].work[5] = (deepSeaDivers_Rand() & 0x1F) - 16;
        deepSeaDivers_Effect[no].scaleX = deepSeaDivers_Effect[no].scaleY = 0.75f;
        return;
    }
    rate = (24.0 - (f32) deepSeaDivers_Effect[no].work[0]) / 24.0;
    base = deepSeaDivers_Effect[no].work[2];
    deepSeaDivers_Effect[no].pos.x = base + (deepSeaDivers_TeamObj[(s16) deepSeaDivers_Effect[no].param >> 8].boat->trans.x + deepSeaDivers_Effect[no].work[5] * 5.0 - base) * rate;
    deepSeaDivers_Effect[no].pos.y += (f32) (deepSeaDivers_Effect[no].work[1] / 16.0) * 5.0;
    deepSeaDivers_Effect[no].work[1] -= 8;
    if (deepSeaDivers_Effect[no].work[0] != 0) {
        deepSeaDivers_Effect[no].work[0]--;
    }
    if (deepSeaDivers_Effect[no].work[1] < 0 && deepSeaDivers_Effect[no].pos.y <= 675.0) {
        deepSeaDivers_Effect[no].pos.y = 675.0f;
        if (--deepSeaDivers_Effect[no].work[3] == 0) {
            PlaySound(0xFC);
            deepSeaDivers_EffectEnd(no);
        } else {
            deepSeaDivers_Effect[no].work[4] /= 2;
            deepSeaDivers_Effect[no].work[1] = deepSeaDivers_Effect[no].work[4];
            PlaySound(0x108);
        }
    }
}

typedef struct {
    /* 0x00 */ char pad_00[24];
    /* 0x18 */ f32 x;
} DiverPosWork;
extern s16 deepSeaDivers_ReviveAnim;
typedef struct {
    s16 value;
    char pad_02[42];
} EffectShort;
// Field group of Effect.
extern EffectShort deepSeaDivers_EffectGroup[];
// Field param of Effect.
extern EffectShort deepSeaDivers_EffectParam[];
typedef struct {
    f32 value;
    char pad_04[40];
} EffectFloat;
// Field pos.x of Effect.
extern EffectFloat deepSeaDivers_EffectPosX[];
// Field pos.y of Effect.
extern EffectFloat deepSeaDivers_EffectPosY[];
// Field work[0] of Effect.
extern EffectShort deepSeaDivers_EffectTime[];

// Follows a diver who can swim again.
void deepSeaDivers_EffectRevive(s16 no) {
    s16 flags;

    flags = deepSeaDivers_Effect[no].flags;
    if (flags >= 0) {
        deepSeaDivers_Effect[no].flags = flags | 0x8000;
        deepSeaDivers_EffectTime[no].value = 0x3C;
        deepSeaDivers_EffectPosY[no].value = 725.0f;
        SprAnimSet(deepSeaDivers_EffectGroup[no].value, 0, deepSeaDivers_ReviveAnim, 0);
        return;
    }
    deepSeaDivers_EffectPosX[no].value = ((DiverPosWork *) deepSeaDivers_TeamDiverObj[deepSeaDivers_EffectParam[no].value].obj)->x;
    if (HuSprAnmFlagsGet(deepSeaDivers_EffectGroup[no].value, 0) & 2) {
        deepSeaDivers_EffectEnd(no);
    }
}

typedef struct { char pad_00; s8 stat; char pad_02[6]; s16 state; char pad_0A[0x54]; s16 team; } TreasureListWork;
// Chests that nobody has.
extern TreasureListWork *deepSeaDivers_FreeWork[];
// Divers who have a chest.
extern TreasureListWork *deepSeaDivers_CarryWork[];

// Lists the free chests and the divers who have one.
s32 deepSeaDivers_TreasureCount(void) {
    TreasureListWork *work;
    s16 i;

    deepSeaDivers_FreeNum = 0;
    deepSeaDivers_CarryNum = 0;
    for (i = 0; i < deepSeaDivers_TreasureNum; i++) {
        work = (TreasureListWork *) deepSeaDivers_WorkGet(deepSeaDivers_TreasureObj[i]);
        if (work->state >= 0) {
            if (work->team < 0) {
                deepSeaDivers_FreeWork[deepSeaDivers_FreeNum++] = (TreasureListWork *) deepSeaDivers_WorkGet(deepSeaDivers_TreasureObj[i]);
            } else if (work->stat < 0) {
                deepSeaDivers_CarryWork[deepSeaDivers_CarryNum++] = (TreasureListWork *) deepSeaDivers_WorkGet((omObjData *) deepSeaDivers_TeamDiverObj[work->team].obj);
            }
        }
    }
    if (deepSeaDivers_FreeNum == 0) {
        return -1;
    }
    return 0;
}

int abs(int);
typedef struct { char pad_00[0x3C]; f32 angle; } ComAngleWork;

// 0 when the diver faces the goal direction within 90 degrees.
s32 deepSeaDivers_ComAngleCheck(omObjData *obj) {
    s16 *data = deepSeaDivers_WorkGet(obj);
    s32 diff = (s16) ((ComAngleWork *) obj->data)->angle - data[33];

    diff = abs(diff) % 360;
    if (diff <= 90) {
        return 0;
    }
    return -1;
}

typedef struct {
    s16 stat;
    u16 flags;
    char pad_04[6];
    s16 no;
    s16 team;
    char pad_0E[2];
    f32 posX;
    f32 posY;
    char pad_18[0x28];
    s16 comTarget;
    s16 comAngle;
    s16 playerNo;
    char pad_46[8];
    s16 coinNum;
    char pad_50[6];
    s16 aroundTime;
    char pad_58[6];
    s16 team2;
} ComDiverWork;

// Goes to the chest with the most coins, and brings it to the boat. Returns the buttons.
s16 deepSeaDivers_ComDiverMain(omObjData *obj) {
    s16 result = 0;
    ComDiverWork *diver = deepSeaDivers_WorkGet(obj);
    ComDiverWork *treasure;
    s16 best;
    s16 no;
    s16 i;
    f32 dx;
    f32 dy;

    if (diver->flags & 4) {
        if (diver->comTarget >= 0) {
            diver->comTarget = -1;
        }
        diver->comAngle = 0;
    } else if (diver->flags & 0x40) {
        if (diver->aroundTime & 0x80) {
            switch (((diver->comAngle + 45) % 360) / 90) {
                case 0:
                case 2:
                    if (obj->trans.x >= 0.0f) {
                        if (diver->flags & 8) {
                            diver->comAngle = 45;
                        } else {
                            diver->comAngle = 90;
                        }
                    } else {
                        if (diver->flags & 8) {
                            diver->comAngle = 270;
                        } else {
                            diver->comAngle = 315;
                        }
                    }
                    if (fabs(obj->trans.x) < 250.0) {
                        diver->comAngle = -diver->comAngle;
                        if (diver->comAngle < 0) {
                            diver->comAngle += 360;
                        }
                    }
                    break;
                case 1:
                case 3:
                    if ((diver->comAngle + 90) % 360 < 180) {
                        diver->comAngle = 0;
                    } else {
                        diver->comAngle = 180;
                    }
                    break;
            }
            diver->aroundTime &= 0x7F;
        }
        if (--diver->aroundTime == 0) {
            diver->flags &= ~0x40;
        }
    } else if (diver->flags & 8) {
        if (diver->comTarget >= 0) {
            diver->comTarget = -1;
        }
        diver->comAngle = (s32) atan2df(deepSeaDivers_RopeStart[diver->team].x - obj->trans.x, -(deepSeaDivers_RopeStart[diver->team].y - obj->trans.y)) + 180;
    } else {
        if (diver->comTarget < 0) {
            if (deepSeaDivers_FreeNum != 0) {
                best = 0;
                no = -1;
                for (i = 0; i < deepSeaDivers_FreeNum; i++) {
                    if (((ComDiverWork *) deepSeaDivers_FreeWork[i])->coinNum > best) {
                        best = ((ComDiverWork *) deepSeaDivers_FreeWork[i])->coinNum;
                        no = i;
                    } else if (((ComDiverWork *) deepSeaDivers_FreeWork[i])->coinNum == best && (deepSeaDivers_Rand() & 1)) {
                        best = ((ComDiverWork *) deepSeaDivers_FreeWork[i])->coinNum;
                        no = i;
                    }
                }
                diver->comTarget = ((ComDiverWork *) deepSeaDivers_FreeWork[no])->no;
                diver->flags |= 0x10;
            } else {
                diver->comTarget = ((ComDiverWork *) deepSeaDivers_CarryWork[(deepSeaDivers_Rand() * deepSeaDivers_CarryNum) >> 16])->no;
                diver->flags &= ~0x10;
            }
        }
        treasure = (ComDiverWork *) deepSeaDivers_Work[diver->comTarget];
        if ((diver->flags & 0x10) && treasure->team2 >= 0 && treasure->team2 != diver->team) {
            diver->comTarget = -1;
        } else {
            if (!(diver->flags & 0x10) && deepSeaDivers_FreeNum != 0) {
                diver->comTarget = -1;
            }
            dx = treasure->posX - diver->posX;
            dy = treasure->posY - diver->posY;
            diver->comAngle = (s32) atan2df(dx, -dy) + 180;
            if (sqrtf(dx * dx + dy * dy) < 80.0) {
                result |= 0x4000;
            }
        }
    }
    if ((s16) deepSeaDivers_ComAngleCheck(obj) == 0) {
        if ((deepSeaDivers_Rand() & 0xFF) < (u32) (GwPlayer[diver->playerNo].cpu_difficulty * 4 + 60)) {
            result |= 0x8000;
        }
    }
    return result;
}
