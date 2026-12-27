// Piranha's Pursuit: one player on a skateboard runs away from a Piranha Plant. The three others jump on a cloud, and
// the rain from it makes the plant bigger and faster. The single player wins 15 coins, or loses up to 15.

#include "common.h"

// 0 = opening, 1 and 2 = start, 3 = game, 4 = goal, 5 = goal reached, 6 = camera goes to the player, 7 = caught, 8 =
// result, 9 = end.
s32 piranhasPursuit_GameState = 0;
// A player has landed on the cloud with a hip drop.
s16 piranhasPursuit_StompF = 0;
s32 piranhasPursuit_ClearF = 0;
f32 piranhasPursuit_CameraX = -16000.0f;
f32 piranhasPursuit_CloudX = 0.0f;
f32 piranhasPursuit_CloudOldX = 0.0f;
// Counted up, but nothing depends on it.
f32 piranhasPursuit_UnusedSpeed = 0.0f;
s32 piranhasPursuit_RunnerNo = -1;
s32 piranhasPursuit_CoinNum = 0;
s32 piranhasPursuit_ResultTime = 0;
f32 piranhasPursuit_ZoomRate = 0.0f;
// Played for Minigame Island.
s32 piranhasPursuit_IslandF = 0;
f32 piranhasPursuit_CloudAngle = 0.0f;
s32 piranhasPursuit_CameraWait = 42;

void MgPlayerEffectRewind(omObjData *obj);
s32 MgPlayerStateGet(omObjData *obj);
void MgPlayerHitFlagSet(omObjData *obj, u8 index, s8 value);

extern u16 MgObjNum;
extern omObjData *MgFloorObjs[];
extern f32 MgStickSpeedDiv;
extern f32 MgAccelDiv;
extern f32 MgJumpSpeed;
extern f32 MgGravity;
extern f32 MgFriction;
extern f32 MgSpeedMax;
extern f32 MgSpeedRun;
extern f32 MgSpeedWalk;
extern f32 MgAirStickDiv;
extern f32 MgTurnDiv;
extern f32 MgFallTimeMax;
extern f32 piranhasPursuit_OldStickDiv;
extern f32 piranhasPursuit_OldAccelDiv;
extern f32 piranhasPursuit_OldJumpSpeed;
extern f32 piranhasPursuit_OldGravity;
extern f32 piranhasPursuit_OldFriction;
extern f32 piranhasPursuit_OldSpeedMax;
extern f32 piranhasPursuit_OldSpeedRun;
extern f32 piranhasPursuit_OldSpeedWalk;
extern f32 piranhasPursuit_OldAirStickDiv;
extern f32 piranhasPursuit_OldTurnDiv;
extern f32 piranhasPursuit_OldFallTimeMax;
extern s16 piranhasPursuit_ExitF;
extern omObjData *piranhasPursuit_GameObj;
void piranhasPursuit_GameInit(omObjData *obj);
void piranhasPursuit_CloudFloorInit(omObjData *obj);
void piranhasPursuit_CameraMain(omObjData *arg0);
void piranhasPursuit_Player0Init(omObjData *obj);
void piranhasPursuit_Player1Init(omObjData *obj);
void piranhasPursuit_Player2Init(omObjData *obj);
void piranhasPursuit_Player3Init(omObjData *obj);
void piranhasPursuit_RandInit(void);
void piranhasPursuit_StageMgrCreate(void);

// Starts the overlay: sets up the systems and creates the objects.
void piranhasPursuit_OvlEntry(void) {
    u8 cameraNo;
    s16 i;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    omInitObjMan(50, 0);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    omCameraInit(1);
    cameraNo = omCameraViewAdd();
    ScissorSet(cameraNo, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cameraNo, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 8000.0f);
    piranhasPursuit_ExitF = 0;
    mgPlayStat = 0;
    piranhasPursuit_IslandF = _CheckFlag(FLAG_ISLAND);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    piranhasPursuit_GameObj = omAddObj(4, 0, 0, -1, piranhasPursuit_GameInit);
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(2, 0, 0, -1, piranhasPursuit_CloudFloorInit);
    omAddObj(2, 0, 0, -1, piranhasPursuit_CameraMain);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 60, -1, piranhasPursuit_Player0Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 60, -1, piranhasPursuit_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 60, -1, piranhasPursuit_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 60, -1, piranhasPursuit_Player3Init);
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            piranhasPursuit_RunnerNo = i;
            break;
        }
    }
    piranhasPursuit_RandInit();
    piranhasPursuit_StageMgrCreate();
    piranhasPursuit_OldStickDiv = MgStickSpeedDiv;
    piranhasPursuit_OldAccelDiv = MgAccelDiv;
    piranhasPursuit_OldJumpSpeed = MgJumpSpeed;
    piranhasPursuit_OldGravity = MgGravity;
    piranhasPursuit_OldFriction = MgFriction;
    piranhasPursuit_OldSpeedMax = MgSpeedMax;
    piranhasPursuit_OldSpeedRun = MgSpeedRun;
    piranhasPursuit_OldSpeedWalk = MgSpeedWalk;
    piranhasPursuit_OldAirStickDiv = MgAirStickDiv;
    piranhasPursuit_OldTurnDiv = MgTurnDiv;
    piranhasPursuit_OldFallTimeMax = MgFallTimeMax;
    MgStickSpeedDiv = 3.3333333f;
    MgAccelDiv = 15.0f;
    MgFriction = 0.5f;
    MgAirStickDiv = 7.0f;
    MgTurnDiv = 30.0f;
    MgSpeedRun = 13.5f;
    MgSpeedWalk = 9.0f;
    MgJumpSpeed = 1.47f;
    MgGravity = 0.2f;
    MgSpeedMax = 32.0f;
    MgFallTimeMax = 1.85f;
    SetFadeInTypeAndTime(0, 16);
}

typedef struct { u8 unk_00[3]; char pad_03[4]; u8 unk_07[3]; char pad_0A; s8 unk_0B; s8 unk_0C; s8 unk_0D; } S_800EE9A2;
extern S_800EE9A2 D_800EE9A2;
extern s32 piranhasPursuit_CloudModel;
void piranhasPursuit_GameMain(omObjData *arg0);

// Sets the light and loads the letters of the messages and the cloud.
void piranhasPursuit_GameInit(omObjData *obj) {
    obj->func_ptr = piranhasPursuit_GameMain;
    HmfLightMaxSet(1);
    D_800EE9A2.unk_00[0] = D_800EE9A2.unk_00[1] = D_800EE9A2.unk_00[2] = 0x80;
    D_800EE9A2.unk_07[0] = D_800EE9A2.unk_07[1] = D_800EE9A2.unk_07[2] = 0x80;
    D_800EE9A2.unk_0B = -2;
    D_800EE9A2.unk_0C = 1;
    D_800EE9A2.unk_0D = 0x60;
    GMesPreload("\x82\x65\x82\x6D\x82\x68\x82\x72\x82\x67", 1); // "ＦＮＩＳＨ"
    piranhasPursuit_CloudModel = (u16) ModelRead(0x450009, 0x459);
    Hu3DMotionAttrChange(piranhasPursuit_CloudModel, 2, 2);
    Hu3DModelScaleSet(piranhasPursuit_CloudModel, 1.4f, 0.8f, 1.0f);
}

void piranhasPursuit_KillAll(void);
void piranhasPursuit_CameraMoveMain(omObjData *arg0);

// Leaves the overlay when the fade is over.
void piranhasPursuit_ExitWait(omObjData *obj) {
    piranhasPursuit_CameraMoveMain(obj);
    if (WipeStatGet() == 0) {
        piranhasPursuit_KillAll();
        omOvlReturnEx(1);
    }
}

typedef struct { char pad_00[4]; s8 unk_04; s8 unk_05; char pad_06[0x26]; } CloudBoxWork;

// Makes the cloud a floor that the three players stand on.
void piranhasPursuit_CloudFloorInit(omObjData *obj) {
    CloudBoxWork *work;

    obj->func_ptr = NULL;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.0f;
    work = obj->data = HuMemAllocTag(sizeof(CloudBoxWork), 0x7918);
    memset(work, 0, sizeof(CloudBoxWork));
    work->unk_04 = 1;
    work->unk_05 = 0;
    MgObjBoxSet(obj, 650.0f, -175.0f, -175.0f, 175.0f, 175.0f);
    MgObjNoBounceSet(obj);
    MgFloorTiltScaleSet(obj, 10.0f);
    MgFloorSlowdownSet(obj, 20.0f);
}

void piranhasPursuit_CameraPosXSet(f32 x) {
    piranhasPursuit_CameraX = x;
}

double fmod(double x, double y);
void piranhasPursuit_BackMoveSet(u16 arg0);
void piranhasPursuit_CameraSet(f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ);
void piranhasPursuit_CameraMoveSet(f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, s16 time);

// Also moves the cloud with the camera.
void piranhasPursuit_CameraMain(omObjData *obj) {
    omObjData *playerObj;

    switch (piranhasPursuit_GameState) {
        case 0:
            piranhasPursuit_CameraSet(320.0f, piranhasPursuit_CameraX + -700.0, 50.0f, 0.0f, -6.25f, 0.0f, 0.0f);
            if (WipeStatGet() == 0 && --piranhasPursuit_CameraWait == 0) {
                piranhasPursuit_CameraWait = 42;
                piranhasPursuit_CameraMoveSet(1280.0f, piranhasPursuit_CameraX - 300.0, 375.0f, 0.0f, -6.25f, 0.0f, 0.0f, piranhasPursuit_CameraWait);
                piranhasPursuit_BackMoveSet(piranhasPursuit_CameraWait);
            }
            break;
        case 1:
            if (piranhasPursuit_CameraWait != 0) {
                piranhasPursuit_CameraWait--;
            }
            break;
        case 2:
            piranhasPursuit_CameraWait = 128;
            break;
        case 4:
        case 5:
            if (piranhasPursuit_CameraWait != 0) {
                piranhasPursuit_CameraWait--;
            }
        case 3:
            if (piranhasPursuit_GameState == 3) {
                piranhasPursuit_CloudAngle = fmod(piranhasPursuit_CloudAngle + 2.0, 360.0);
            }
            if (piranhasPursuit_UnusedSpeed < MgSpeedMax * 0.8) {
                piranhasPursuit_UnusedSpeed = piranhasPursuit_UnusedSpeed + 0.5;
            } else {
                piranhasPursuit_UnusedSpeed = MgSpeedMax * 0.8;
            }
            if (piranhasPursuit_CameraWait == 0 && piranhasPursuit_GameState == 5) {
                playerObj = MgPlayerObjs[piranhasPursuit_RunnerNo];
                if (piranhasPursuit_IslandF == 0) {
                    piranhasPursuit_GameState = 6;
                    piranhasPursuit_CameraWait = 27;
                    piranhasPursuit_CameraMoveSet(640.0f, playerObj->trans.x, 100.0f, 0.0f, -6.25f, 0.0f, 0.0f, piranhasPursuit_CameraWait);
                    piranhasPursuit_BackMoveSet(piranhasPursuit_CameraWait);
                } else {
                    piranhasPursuit_GameState = 9;
                }
                piranhasPursuit_ResultTime++;
            } else {
                if (piranhasPursuit_ZoomRate > 1.0) {
                    piranhasPursuit_ZoomRate = 1.0f;
                }
                piranhasPursuit_CameraSet((piranhasPursuit_ZoomRate * 0.2 + 0.8) * 1600.0, piranhasPursuit_CameraX - (1.0f - piranhasPursuit_ZoomRate) * 300.0, 375.0f, 0.0f, -6.25f, 0.0f, 0.0f);
            }
            break;
        case 6:
            if (piranhasPursuit_CameraWait != 0) {
                piranhasPursuit_CameraWait--;
            } else {
                piranhasPursuit_GameState = 8;
            }
            break;
    }
    piranhasPursuit_CloudOldX = piranhasPursuit_CloudX;
    piranhasPursuit_CloudX = piranhasPursuit_CameraX - (sindf(piranhasPursuit_CloudAngle) * 1.25 + 3.0) * 100.0;
    piranhasPursuit_CameraMoveMain(obj);
}

extern s32 piranhasPursuit_Player0Work[];
extern s16 piranhasPursuit_Player0Tilt;
void piranhasPursuit_WorkPtrSet(omObjData* arg0, u32 arg1);
void MgObjTransSet(omObjData *obj, f32 x, f32 y, f32 z);
void piranhasPursuit_JumperCreate(omObjData *arg0, s32 arg1);
void piranhasPursuit_RunnerCreate(omObjData *arg0, s32 arg1);

void piranhasPursuit_Player0Init(omObjData *obj) {
    piranhasPursuit_WorkPtrSet(obj, (u32) piranhasPursuit_Player0Work);
    if (GwPlayer[0].group != 0) {
        MgObjTransSet(obj, -100.0f, 650.0f, 0.0f);
        piranhasPursuit_JumperCreate(obj, 0);
    } else {
        MgObjTransSet(obj, -16000.0f, 0.0f, 0.0f);
        piranhasPursuit_RunnerCreate(obj, 0);
    }
    piranhasPursuit_Player0Tilt = 0;
}

extern s32 piranhasPursuit_Player1Work;
extern s16 piranhasPursuit_Player1Tilt;

// Loads player 1 on the skateboard, or on the cloud when in the group of three.
void piranhasPursuit_Player1Init(omObjData *obj) {
    piranhasPursuit_WorkPtrSet(obj, &piranhasPursuit_Player1Work);
    if (GwPlayer[1].group != 0) {
        if (piranhasPursuit_RunnerNo == 0) {
            MgObjTransSet(obj, -100.0f, 650.0f, 0.0f);
        } else {
            MgObjTransSet(obj, 0.0f, 650.0f, 0.0f);
        }
        piranhasPursuit_JumperCreate(obj, 1);
    } else {
        MgObjTransSet(obj, -16000.0f, 0.0f, 0.0f);
        piranhasPursuit_RunnerCreate(obj, 1);
    }
    piranhasPursuit_Player1Tilt = 0;
}

extern s32 piranhasPursuit_Player2Work;
extern s16 piranhasPursuit_Player2Tilt;

// Loads player 2 on the skateboard, or on the cloud when in the group of three.
void piranhasPursuit_Player2Init(omObjData *obj) {
    piranhasPursuit_WorkPtrSet(obj, &piranhasPursuit_Player2Work);
    if (GwPlayer[2].group != 0) {
        if (piranhasPursuit_RunnerNo == 3) {
            MgObjTransSet(obj, 100.0f, 650.0f, 0.0f);
        } else {
            MgObjTransSet(obj, 0.0f, 650.0f, 0.0f);
        }
        piranhasPursuit_JumperCreate(obj, 2);
    } else {
        MgObjTransSet(obj, -16000.0f, 0.0f, 0.0f);
        piranhasPursuit_RunnerCreate(obj, 2);
    }
    piranhasPursuit_Player2Tilt = 0;
}

extern s32 piranhasPursuit_Player3Work;
extern s16 piranhasPursuit_Player3Tilt;

void piranhasPursuit_Player3Init(omObjData *obj) {
    piranhasPursuit_WorkPtrSet(obj, &piranhasPursuit_Player3Work);
    if (GwPlayer[3].group != 0) {
        MgObjTransSet(obj, 100.0f, 650.0f, 0.0f);
        piranhasPursuit_JumperCreate(obj, 3);
    } else {
        MgObjTransSet(obj, -16000.0f, 0.0f, 0.0f);
        piranhasPursuit_RunnerCreate(obj, 3);
    }
    piranhasPursuit_Player3Tilt = 0;
}

char *piranhasPursuit_BoardTexName[] = { "27mt003_DEF", "27mt004_DEF", "27mt005_DEF", "27mt006_DEF", "27mt007_DEF", "27mt008_DEF" };
s32 piranhasPursuit_StateTime = 42;
// Counted up, but never read.
s32 piranhasPursuit_UnusedAngle = 0;
s32 piranhasPursuit_MesF = 0;
f32 piranhasPursuit_CloudPress = 0.0f;
u32 piranhasPursuit_RandSeed = 0x41C64E6D;
// Never used.
s32 piranhasPursuit_UnusedTbl[] = { 0, 0, 0 };
u32 piranhasPursuit_RandSeed2 = 0x19971204;

Gfx piranhasPursuit_RainRdpDl[] = {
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

Gfx piranhasPursuit_RainRspDl[] = {
    gsSPClearGeometryMode(0xFFFFFFFF),
    gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_OFF),
    gsSPSetGeometryMode(G_SHADE | G_SHADING_SMOOTH),
    gsSPEndDisplayList(),
};

Gfx piranhasPursuit_RainResetDl[] = {
    gsSPDisplayList(piranhasPursuit_RainRspDl),
    gsSPDisplayList(piranhasPursuit_RainRdpDl),
    gsSPEndDisplayList(),
};

Gfx piranhasPursuit_RainInitDl[] = {
    gsDPPipeSync(),
    gsSPDisplayList(piranhasPursuit_RainResetDl),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPSetGeometryMode(G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH),
    gsDPSetBlendColor(0, 0, 0, 0),
    gsDPSetPrimColor(0, 0, 0, 0, 0, 255),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsSPEndDisplayList(),
};

Gfx piranhasPursuit_RainLineDl[] = {
    gsDPPipeSync(),
    gsDPSetScissor(G_SC_NON_INTERLACE, 0, 0, 319, 239),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_SHADE | G_CULL_BOTH | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_SHADE | G_SHADING_SMOOTH),
    gsDPSetRenderMode(G_RM_AA_XLU_LINE, G_RM_AA_XLU_LINE2),
    gsDPSetCombineMode(G_CC_SHADE, G_CC_SHADE),
    gsDPSetPrimColor(0, 0, 255, 255, 255, 255),
    gsDPPipeSync(),
    gsSPEndDisplayList(),
};

s32 piranhasPursuit_ShakeTime = 0;
f32 piranhasPursuit_ShakeAngle = 0.0f;
f32 piranhasPursuit_ShakePower = 0.72f;
s16 piranhasPursuit_BackTime = 0;
s16 piranhasPursuit_RopeAngle = 0;
f32 piranhasPursuit_RopeSwing = 0.0f;
u16 piranhasPursuit_RainBufNo = 0;
f32 piranhasPursuit_PourScroll = 0.0f;
s16 piranhasPursuit_PlayerBackF = 0;
s16 piranhasPursuit_CaughtMotF = 0;
s16 piranhasPursuit_LandVibF = 0;
s16 piranhasPursuit_GrowNum = 0;
s16 piranhasPursuit_GrowStep = 0;
s16 piranhasPursuit_GrowTime = 0;

typedef struct { char pad_00[0x58]; s8 playerNo; char pad_59[0x83]; s32 hitFunc; } PlayerInitWork;
typedef struct { s16 spr; s16 state; s16 time; s16 se; f32 speedY; f32 speedX; Vec pos; char pad_1C[0xC]; } CoinWork;
extern CoinWork piranhasPursuit_CoinData[];
// [0] = coin, [3] = flash. The same table as ParticleAnim, from its second entry on.
extern s16 piranhasPursuit_CoinAnim[];
void piranhasPursuit_RunnerMain(omObjData *arg0);
void Hu3DModelTexReplace(s16 modelId, const char *oldName, const char *newName);

// Loads the single player and the skateboard. Saves the shared movement values, because this game changes them.
void piranhasPursuit_RunnerCreate(omObjData *obj, s32 playerNo) {
    s32 winFile[5] = { 0xF, 0x38, 0x39, 0x3A, 0x3B };
    s32 loseFile[5] = { 0x10, 0x3C, 0x3D, 0x3E, 0x3F };
    s32 texNo = 0;
    u32 dir = CharFileNoTbl[GwPlayer[playerNo].character].motionDir;
    s32 modelFile = CharFileNoTbl[GwPlayer[playerNo].character].model[0];
    PlayerInitWork *work;
    void *data;
    s32 motNo;
    s32 coinAnim;
    s32 flashAnim;
    s32 spr;
    s16 i;

    MgShadowTypeSet(0);
    MgPlayerCreate(obj, dir, modelFile, playerNo, 0xD9, 0xD9);
    obj->func_ptr = piranhasPursuit_RunnerMain;
    work = obj->data;
    work->hitFunc = 0;
    work->playerNo = playerNo;
    obj->model[3] = LoadFormFile(0x19, 0x68D);
    obj->model[4] = LoadFormFile(0x1A, 0x68D);
    obj->model[6] = LoadFormFile(0x1B, 0x68D);
    obj->model[7] = LoadFormFile(0x1E, 0x68D);
    obj->model[8] = LoadFormFile(0x1D, 0x68D);
    obj->model[9] = LoadFormFile(0x280003, 0x689);
    LoadFormFile(0x280006, 0xA8D);
    switch (dir >> 16) {
        case 1:
            texNo = 0;
            break;
        case 2:
            texNo = 1;
            break;
        case 6:
            texNo = 2;
            break;
        case 3:
            texNo = 3;
            break;
        case 4:
            texNo = 4;
            break;
        case 5:
            texNo = 5;
            break;
    }
    Hu3DModelTexReplace(obj->model[9], piranhasPursuit_BoardTexName[0], piranhasPursuit_BoardTexName[texNo]);
    Hu3DModelRemakeStatic(obj->model[9]);
    Hu3DModelAttrChange(obj->model[9], 0x10, 0x10);
    MgPlayerMotionRegisterData(obj, 0, dir | 0x4A, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, dir | 0x4B, 2, 0);
    MgPlayerMotionRegisterData(obj, 6, dir | 0x4C, 1, 0x18);
    MgPlayerMotionRegisterData(obj, 0xA, dir | 0x1E, 1, 0x27);
    MgPlayerMotionRegisterData(obj, 0x15, dir | 0x6E, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x23, dir | 0x56, 1, 0x13);
    motNo = rand8() & 1;
    MgPlayerMotionRegisterData(obj, 0xD, dir | winFile[motNo], 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0xE, dir | loseFile[motNo], 1, 0x78);
    omSetRot(obj, 0.0f, 90.0f, 0.0f);
    MgPlayerMotionSet(obj, 0);
    MgPlayerMotionUpdate(obj);
    MgPlayerHitFlagSet(obj, 0, 2);
    data = DataRead(0x21);
    piranhasPursuit_CoinAnim[0] = coinAnim = SprAnimRead(data);
    DataClose(data);
    data = DataRead(0x2A);
    piranhasPursuit_CoinAnim[3] = flashAnim = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 15; i++) {
        piranhasPursuit_CoinData[i].spr = spr = SprCreate(2, 0);
        SprAnimSet(spr, 0, coinAnim, 0);
        SprAttrSet(spr, 0, 0x9000);
        HuSprAnmModeSet(spr, 0, 1);
        SprScaleSet(spr, 0, 0.8f, 0.8f);
        SprAnimSet(spr, 1, flashAnim, 0);
        SprAttrSet(spr, 1, 0x900C);
        HuSprAnmModeSet(spr, 1, 0);
        HuSprColorSet(spr, 1, 255, 255, 190);
        SprScaleSet(spr, 1, 1.5f, 1.5f);
        piranhasPursuit_CoinData[i].state = 0;
        piranhasPursuit_CoinData[i].time = 0;
    }
}

typedef struct { char pad_00[0x1C]; Vec pos; } JumperInitExtra;
void piranhasPursuit_JumperMain(omObjData *arg0);
void *piranhasPursuit_WorkPtrGet(omObjData *);

// Loads one of the three players on the cloud.
void piranhasPursuit_JumperCreate(omObjData *obj, s32 playerNo) {
    s32 winFile[5] = { 0xF, 0x38, 0x39, 0x3A, 0x3B };
    PlayerInitWork *work;
    s32 dir = CharFileNoTbl[GwPlayer[playerNo].character].motionDir;
    s32 modelFile = CharFileNoTbl[GwPlayer[playerNo].character].model[0];
    JumperInitExtra *extra;

    MgShadowTypeSet(1);
    MgPlayerCreate(obj, dir, modelFile, playerNo, 0xD9, 0xD9);
    obj->func_ptr = piranhasPursuit_JumperMain;
    work = obj->data;
    work->hitFunc = 0;
    work->playerNo = playerNo;
    obj->model[7] = LoadFormFile(0x1E, 0x60D);
    Hu3DModelScaleSet(obj->model[7], 0.75f, 0.75f, 0.25f);
    MgPlayerMotionRegister(obj, 0, dir, 1, 0);
    MgPlayerMotionRegister(obj, 1, dir | 1, 1, 0);
    MgPlayerMotionRegister(obj, 2, dir | 3, 1, 0);
    MgPlayerMotionRegister(obj, 6, dir | 5, 1, 0x13);
    MgPlayerMotionRegisterData(obj, 8, dir | 9, 1, 0x1D);
    MgPlayerMotionRegister(obj, 0x11, dir | 0x18, 0, 0);
    MgPlayerMotionRegisterData(obj, 0x12, dir | 0x1C, 2, 0);
    MgPlayerMotionRegister(obj, 0x15, dir | 0x62, 0, 0);
    MgPlayerMotionRegisterData(obj, 0xD, dir | winFile[rand8() & 1], 1, 0x78);
    MgPlayerHitFlagSet(obj, 0, 2);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    extra = piranhasPursuit_WorkPtrGet(obj);
    extra->pos.x = obj->trans.x;
    extra->pos.y = obj->trans.y;
    extra->pos.z = obj->trans.z;
    MgPlayerMotionSet(obj, 0);
    MgPlayerMotionUpdate(obj);
}

// Counted, but never read.
extern s32 piranhasPursuit_UnusedCount;
void piranhasPursuit_StagePosXSet(f32 arg0);
void piranhasPursuit_PourSet(f32 arg0, f32 arg1);

// Runs the phases of the minigame.
void piranhasPursuit_GameMain(omObjData *obj) {
    s32 i;

    piranhasPursuit_UnusedCount = (piranhasPursuit_UnusedCount + 1) % 3;
    if (omSysExitReq == 1) {
        piranhasPursuit_ExitF = -1;
        HuAudSeqFadeOut(60);
        obj->func_ptr = piranhasPursuit_ExitWait;
    }
    switch (piranhasPursuit_GameState) {
        case 0:
            if (WipeStatGet() == 0) {
                if (--piranhasPursuit_StateTime == 0) {
                    piranhasPursuit_GameState = 1;
                    PlayMusic(33);
                    piranhasPursuit_StateTime = 42;
                }
            }
            break;
        case 1:
            if (--piranhasPursuit_StateTime == 0) {
                piranhasPursuit_GameState = 2;
                piranhasPursuit_StateTime = 16;
            }
            break;
        case 2:
            if (piranhasPursuit_MesF != 0) {
                if (GMesStatAllGet() == 0) {
                    piranhasPursuit_GameState = 3;
                    piranhasPursuit_MesF = 0;
                    piranhasPursuit_StateTime = 0;
                }
            } else {
                GMesCreate(0);
                piranhasPursuit_MesF = 1;
            }
            break;
        case 3:
            if (piranhasPursuit_StompF != 0) {
                piranhasPursuit_PourSet(piranhasPursuit_CloudX, 600.0f);
                piranhasPursuit_StompF = 0;
                piranhasPursuit_CloudPress = 0.2f;
            }
            break;
        case 4:
        case 5:
            if (piranhasPursuit_MesF == 0) {
                GMesCreate(2);
                HuAudSeqFadeOut(90);
                for (i = 0; i < 4; i++) {
                    if (i == piranhasPursuit_RunnerNo) {
                        GwPlayer[i].coins_mg += 15;
                    } else if (GwPlayer[i].coins >= 5) {
                        GwPlayer[i].coins_mg -= 5;
                    } else {
                        GwPlayer[i].coins_mg -= GwPlayer[i].coins;
                    }
                }
                piranhasPursuit_MesF = 1;
            }
        case 7:
            if (piranhasPursuit_MesF == 0) {
                if (++piranhasPursuit_StateTime == 96) {
                    if (piranhasPursuit_IslandF == 0) {
                        GMesCreate(14);
                    } else {
                        GMesCreate(2);
                    }
                    HuAudSeqFadeOut(90);
                    piranhasPursuit_MesF = 1;
                    for (i = 0; i < 4; i++) {
                        if (i == piranhasPursuit_RunnerNo) {
                            if (GwPlayer[i].coins >= 15) {
                                GwPlayer[i].coins_mg -= 15;
                            } else {
                                GwPlayer[piranhasPursuit_RunnerNo].coins_mg -= GwPlayer[piranhasPursuit_RunnerNo].coins;
                            }
                        } else {
                            GwPlayer[i].coins_mg += 5;
                        }
                    }
                }
            }
        case 6:
        case 8:
            if (piranhasPursuit_ResultTime != 0) {
                piranhasPursuit_ResultTime++;
            }
            if (piranhasPursuit_ClearF != 0) {
                if (piranhasPursuit_ResultTime == 2) {
                    PlayMusic(51);
                } else if (piranhasPursuit_ResultTime == 36) {
                    CharFXPlay(0x450, GwPlayer[piranhasPursuit_RunnerNo].character + 1);
                } else if (piranhasPursuit_ResultTime == 93) {
                    piranhasPursuit_GameState = 9;
                }
            } else if (piranhasPursuit_ResultTime == 2) {
                if (piranhasPursuit_IslandF == 0) {
                    PlayMusic(52);
                }
            } else if (piranhasPursuit_ResultTime == 20) {
                if (piranhasPursuit_IslandF == 0) {
                    CharFXPlay(0x449, GwPlayer[piranhasPursuit_RunnerNo].character + 1);
                }
            } else if (piranhasPursuit_ResultTime == 60) {
                if (piranhasPursuit_IslandF != 0) {
                    piranhasPursuit_GameState = 9;
                }
            } else if (piranhasPursuit_ResultTime == 92) {
                piranhasPursuit_GameState = 9;
            }
            break;
        case 9:
            piranhasPursuit_MesF = 0;
            piranhasPursuit_ExitF = -1;
            if (piranhasPursuit_IslandF != 0) {
                HuAudFXAllFadeOut(40);
            }
            InitFadeOut(0, 20);
            obj->func_ptr = piranhasPursuit_ExitWait;
            break;
    }
    piranhasPursuit_StagePosXSet(piranhasPursuit_CameraX);
    piranhasPursuit_UnusedAngle = (piranhasPursuit_UnusedAngle + 20) % 360;
    if (piranhasPursuit_CloudPress >= 0.0) {
        piranhasPursuit_CloudPress = piranhasPursuit_CloudPress - 0.01;
    }
    Hu3DModelPosSet(piranhasPursuit_CloudModel, piranhasPursuit_CloudX, 650.0 - (piranhasPursuit_CloudPress * 2.0f + 0.35) * 100.0, 300.0f);
    Hu3DModelScaleSet(piranhasPursuit_CloudModel, 1.0f, 1.0 - piranhasPursuit_CloudPress, 0.75f);
}

// Position and state of the skateboard. flags: 1 = rolls, 2 = holds a rope, 4 and 8 = the board is not under the
// player.
typedef struct {
    s16 coinF;
    s16 flags;
    char pad_04[0x18];
    Vec pos;
    char pad_28[0xC];
    Vec rot;
    s16 tilt;
    s16 back;
    s16 time;
    s16 unk_46;
} RunnerExtra;
typedef struct {
    char pad_00[0x38];
    f32 fallSpeed;
    char pad_3C[4];
    f32 speed;
    char pad_44[0x12];
    u8 padNo;
    char pad_57;
    s8 playerNo;
} RunnerWork;
typedef struct {
    s16 stat;
    s16 kind;
    f32 radius;
    s16 angle;
    char pad_0A[0x2A];
    f32 hitX;
    f32 hitY;
} ObstacleHit;
extern f32 MgSpeedStop;
extern ObstacleHit *piranhasPursuit_HeldRope;
extern f32 piranhasPursuit_HeldRopeX;
extern s32 piranhasPursuit_ComJumpF;
s32 MgPlayerMotionForce(omObjData *obj, u16 motion);
ObstacleHit *piranhasPursuit_ObstacleNearGet(f32 x, f32 y);
s32 piranhasPursuit_CaughtCheck(omObjData *arg0);
void MgPlayerEffectPlay(omObjData *obj, u8 index, f32 x, f32 y, f32 z, f32 rotX, f32 rotY);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
void SprPos3DSet(s16 group, s16 member, s16 cam, f32 x, f32 y, f32 z);
void HuSprAnmSpeedSet(s16 group, s16 member, f32 speed);
u8 HuSprAnmFlagsGet(s16 group, s16 member);
s32 piranhasPursuit_Rand(void);

// Runs the player on the skateboard.
void piranhasPursuit_RunnerMain(omObjData *playerObj) {
    RunnerWork *work = playerObj->data;
    u16 button = 0;
    RunnerExtra *extra = piranhasPursuit_WorkPtrGet(playerObj);
    f32 rotY = playerObj->rot.y;
    s8 padNo = work->padNo;
    s32 stat = MgPlayerStateGet(playerObj);
    Vec pos;
    f32 x;
    f32 y;
    f32 z;
    f32 speed;
    f32 dist;
    f32 fall;
    f32 scale;
    f32 margin;
    s32 i;
    s32 j;
    s32 no;
    s32 hit;
    ObstacleHit *obstacle;
    CoinWork *coin;
    omObjData *obj;

    pos.x = x = playerObj->trans.x;
    pos.y = y = playerObj->trans.y;
    pos.z = z = playerObj->trans.z;
    if (piranhasPursuit_GameState == 3) {
        mgPlayStat = 1;
        if (GwPlayer[work->playerNo].flags & 1) {
            if (work->speed < MgSpeedMax * 0.4) {
                button = ((u32) piranhasPursuit_Rand() % (5 - GwPlayer[work->playerNo].cpu_difficulty) == 0) ? 0x4000 : 0;
            } else if ((u32) piranhasPursuit_Rand() % (7 - GwPlayer[work->playerNo].cpu_difficulty) == 0) {
                button |= 0x4000;
            }
            if (piranhasPursuit_ComJumpF != 0) {
                piranhasPursuit_ComJumpF = 0;
                button |= 0x8000;
            }
        } else {
            button = ContBtnTrg[padNo];
        }
    } else {
        mgPlayStat = 2;
    }
    switch (piranhasPursuit_GameState) {
        case 0:
            extra->unk_46 = 0;
            extra->time = 0;
            extra->back = 0;
            extra->tilt = 0;
            extra->coinF = 0;
            extra->flags = 1;
            extra->rot.y = rotY;
            break;
        case 3:
        case 4:
            if (extra->flags == 2) {
                x = piranhasPursuit_HeldRope->hitX + piranhasPursuit_HeldRopeX;
                y = piranhasPursuit_HeldRope->hitY + 20.0;
                if (piranhasPursuit_HeldRope->angle >= 80) {
                    extra->flags |= 1;
                    work->fallSpeed = -MgJumpSpeed * 0.625;
                    work->speed = MgSpeedMax;
                }
            } else if (stat & 7) {
                if (button & 0x4000) {
                    work->speed += 2.8;
                    if (((s32 (*)(omObjData *, u16)) MgPlayerMotionSet)(playerObj, 1) != 0) {
                        PlaySound(627);
                        MgPlayerEffectPlay(playerObj, 4, x + work->speed, y, z, 0.0f, 0.0f);
                    }
                } else {
                    work->speed += -0.32;
                    if (stat & 1) {
                        MgPlayerMotionSet(playerObj, 0);
                    }
                }
                if (button & 0x8000) {
                    MgPlayerMotionForce(playerObj, 6);
                    work->fallSpeed = -MgJumpSpeed;
                    CharFXPlay(295, GwPlayer[work->playerNo].character);
                }
                speed = work->speed;
                if (speed > MgSpeedMax) {
                    work->speed = MgSpeedMax;
                } else if (speed < MgSpeedStop) {
                    work->speed = MgSpeedStop;
                }
            } else if (stat & 0x820) {
                fall = work->fallSpeed;
                if (fall > MgFallTimeMax) {
                    fall = MgFallTimeMax;
                }
                y += fall * fall * (work->fallSpeed >= 0.0f ? -35.0f : 35.0f);
                work->fallSpeed += MgGravity * 0.75;
                if (stat & 0x20) {
                    extra->tilt -= 3.5;
                    if (extra->tilt < -45.0) {
                        extra->tilt = -45;
                    }
                } else {
                    extra->tilt += 9.0;
                    if (extra->tilt > 100.0) {
                        extra->tilt = 100;
                    }
                    extra->back += 7.0;
                    if (extra->back > 85.0) {
                        extra->back = 85;
                    }
                }
                if (y <= 0.0) {
                    y = 0.0f;
                    if (extra->flags & 2) {
                        omVibrate(work->playerNo, 10, 0, 10);
                    }
                    extra->flags = 1;
                    extra->tilt = 0;
                    extra->back = 0;
                    CharFXPlay(302, GwPlayer[work->playerNo].character);
                    MgPlayerEffectPlay(playerObj, 8, x + work->speed, y, z, 0.0f, 0.0f);
                    if (stat & 0x800) {
                        work->speed = MgSpeedMax * 0.25;
                        HmfModelData[playerObj->model[0]].motionSpeed = 1.0f;
                        MgPlayerMotionSet(playerObj, 0);
                    } else {
                        MgPlayerMotionSet(playerObj, 21);
                    }
                }
            }
            speed = work->speed;
            x += speed;
            if (x - piranhasPursuit_CameraX >= 250.0) {
                if (piranhasPursuit_GameState == 3) {
                    x = piranhasPursuit_CameraX + 250.0;
                }
            } else if (x - piranhasPursuit_CameraX <= -800.0) {
                x = piranhasPursuit_CameraX - 800.0;
            }
            if (x - piranhasPursuit_CameraX >= 0.0) {
                piranhasPursuit_ZoomRate = (x - piranhasPursuit_CameraX) / 250.0;
            } else {
                piranhasPursuit_ZoomRate = 0.0f;
            }
            obstacle = piranhasPursuit_ObstacleNearGet(playerObj->trans.x, playerObj->trans.y);
            if ((s16) piranhasPursuit_CaughtCheck(playerObj) != 0) {
                piranhasPursuit_GameState = 7;
                extra->flags |= 8;
                piranhasPursuit_ClearF = 0;
                CharFXPlayPlayer(1119, work->playerNo);
                extra->pos.x = x;
                extra->pos.y = 0.0f;
                extra->pos.z = z;
                extra->rot.x = 0.0f;
                extra->rot.y = rotY;
                extra->rot.z = 0.0f;
                extra->back = 0;
                extra->tilt = 0;
            } else {
                dist = sqrtf((obstacle->hitX - playerObj->trans.x) * (obstacle->hitX - playerObj->trans.x) + (obstacle->hitY - playerObj->trans.y) * (obstacle->hitY - playerObj->trans.y));
                if (obstacle->radius + 50.0 >= dist) {
                    // What the player has touched. Kinds 1 and 2 throw the player back, 3 can be jumped on, 4 is a
                    // rope, 5 is the goal.
                    switch (obstacle->kind) {
                        case 2:
                            if (obstacle->stat == 0) {
                                break;
                            }
                        case 1:
                            if (stat & 0x800) {
                                break;
                            }
                            MgPlayerMotionForce(playerObj, 10);
                            work->fallSpeed = -MgJumpSpeed * 0.75;
                            work->speed = MgSpeedMax * 0.5;
                            CharFXPlay(295, GwPlayer[work->playerNo].character);
                            MgPlayerEffectPlay(playerObj, 7, x, y, 0.0f, 70.0f, 270.0f);
                            HuAudFXPlayPlayerChecked(848, 0);
                            omVibrate(work->playerNo, 20, 0, 20);
                            break;
                        case 3:
                            if (stat & 0x20) {
                                if (work->fallSpeed > 0.0) {
                                    MgPlayerMotionForce(playerObj, 6);
                                    work->fallSpeed = -MgJumpSpeed * 0.75;
                                    work->speed = MgSpeedMax * 0.6;
                                    CharFXPlay(295, GwPlayer[work->playerNo].character);
                                    MgPlayerEffectPlay(playerObj, 6, x, y, 0.0f, 0.0f, 180.0f);
                                }
                            } else {
                                x = pos.x;
                            }
                            break;
                        case 4:
                            if (!(extra->flags & 2)) {
                                extra->flags = 2;
                                piranhasPursuit_HeldRope = obstacle;
                                obstacle->stat = 2;
                                work->speed = 0.0f;
                                if (x >= obstacle->hitX) {
                                    piranhasPursuit_HeldRopeX = x - obstacle->hitX;
                                } else {
                                    piranhasPursuit_HeldRopeX = (x - obstacle->hitX) * 0.5;
                                }
                            }
                            break;
                        case 5:
                            piranhasPursuit_GameState = 4;
                            break;
                    }
                } else if (obstacle->kind == 5) {
                    if (dist >= 400.0 && (stat & 7)) {
                        piranhasPursuit_GameState = 5;
                        piranhasPursuit_ClearF = 1;
                        work->speed = 0.0f;
                        playerObj->rot.z = 20.0f;
                        MgPlayerEffectPlay(playerObj, 4, x + 150.0, y, z, 0.0f, 180.0f);
                    } else {
                        piranhasPursuit_GameState = 4;
                        work->speed = MgSpeedMax * 0.8;
                    }
                } else if (GwPlayer[work->playerNo].flags & 1) {
                    if (obstacle->kind != 5 && obstacle->kind != 6) {
                        margin = 0.8f;
                        speed = margin + ((u32) piranhasPursuit_Rand() % (GwPlayer[work->playerNo].cpu_difficulty * 2 + 6) + speed * 0.075) * 0.1;
                        speed *= 100.0;
                        if (dist <= speed + obstacle->radius) {
                            if (obstacle->hitX - playerObj->trans.x >= 0.0f) {
                                piranhasPursuit_ComJumpF = 1;
                            }
                        }
                    }
                }
            }
            extra->rot.y = rotY;
            break;
        case 5:
        case 6:
            if (rotY > 0.0) {
                rotY -= 18.0f;
                x += 20.0;
                extra->rot.y -= 12.0f;
            } else {
                if (piranhasPursuit_GameState == 6) {
                    y = 20.0f;
                    MgPlayerMotionSet(playerObj, 13);
                    extra->flags |= 4;
                    extra->rot.x = extra->tilt;
                    extra->rot.y = 30.0f;
                    extra->rot.z = 0.0f;
                }
                playerObj->rot.z = 0.0f;
            }
            for (i = 0; i < 15; i++) {
                coin = &piranhasPursuit_CoinData[i];
                switch (coin->state) {
                    case 0:
                        no = i % 3;
                        if (no >= piranhasPursuit_RunnerNo) {
                            no++;
                        }
                        obj = MgPlayerObjs[no];
                        SprPos3DSet(coin->spr, 0, 0, obj->trans.x, obj->trans.y + 100.0, obj->trans.z);
                        SprScaleSet(coin->spr, 0, 0.8f, 0.8f);
                        coin->time = 16;
                        coin->pos.x = obj->trans.x;
                        coin->pos.y = obj->trans.y + 100.0;
                        coin->pos.z = obj->trans.z;
                        coin->speedY = 60.0f;
                        coin->speedX = (playerObj->trans.x + 100.0 - obj->trans.x) / coin->time;
                        coin->state++;
                        break;
                    case 1:
                        if (extra->time >= i * 4 + 24) {
                            SprAttrReset(coin->spr, 0, 0x8000);
                            coin->state++;
                        }
                        break;
                    case 2:
                        coin->speedY -= 12.0f;
                        coin->pos.x += coin->speedX;
                        coin->pos.y += coin->speedY;
                        SprPos3DSet(coin->spr, 0, 0, coin->pos.x, coin->pos.y, coin->pos.z);
                        if (--coin->time == 0) {
                            coin->state++;
                        }
                        break;
                    case 3:
                        SprAttrSet(coin->spr, 0, 0x8000);
                        SprAttrReset(coin->spr, 1, 0x8000);
                        HuSprAnmModeSet(coin->spr, 1, 2);
                        HuSprAnmSpeedSet(coin->spr, 1, 1.0f);
                        HuSprAnmSet(coin->spr, 1, 0, 0);
                        SprPos3DSet(coin->spr, 1, 0, coin->pos.x, coin->pos.y, coin->pos.z);
                        coin->se = HuAudFXPlayPlayerChecked(252, i + 1);
                        coin->se = HuAudFXPlayPlayerChecked(252, i + 1);
                        coin->state++;
                        break;
                    case 4:
                        if (HuSprAnmFlagsGet(coin->spr, 1) & 4) {
                            SprAttrSet(coin->spr, 1, 0x8000);
                            coin->state++;
                        }
                        break;
                }
            }
            extra->time++;
            break;
        case 7:
            hit = (s16) piranhasPursuit_CaughtCheck(playerObj);
            if (extra->coinF != 0) {
                for (i = 0; i < 15; i++) {
                    coin = &piranhasPursuit_CoinData[i];
                    switch (coin->state) {
                        case 0:
                            if (extra->time >= i * 4) {
                                SprAttrReset(coin->spr, 0, 0x8000);
                                coin->state++;
                            }
                            break;
                        case 1:
                            coin->speedY -= 10.0f;
                            coin->pos.x += coin->speedX;
                            coin->pos.y += coin->speedY;
                            SprPos3DSet(coin->spr, 0, 0, coin->pos.x, coin->pos.y, coin->pos.z);
                            if (--coin->time == 0) {
                                coin->state++;
                            }
                            break;
                        case 2:
                            SprAttrSet(coin->spr, 0, 0x8000);
                            SprAttrReset(coin->spr, 1, 0x8000);
                            HuSprAnmModeSet(coin->spr, 1, 2);
                            HuSprAnmSpeedSet(coin->spr, 1, 1.0f);
                            HuSprAnmSet(coin->spr, 1, 0, 0);
                            SprPos3DSet(coin->spr, 1, 0, coin->pos.x, coin->pos.y, coin->pos.z);
                            coin->se = HuAudFXPlayPlayerChecked(252, i + 1);
                            coin->se = HuAudFXPlayPlayerChecked(252, i + 1);
                            coin->state++;
                            break;
                        case 3:
                            if (HuSprAnmFlagsGet(coin->spr, 1) & 4) {
                                if (i == 14) {
                                    piranhasPursuit_GameState = 8;
                                }
                                SprAttrSet(coin->spr, 1, 0x8000);
                                coin->state++;
                            }
                            break;
                    }
                }
                extra->time++;
            } else if (hit == 0) {
                rotY = y = 0.0f;
                MgPlayerMotionSet(playerObj, 14);
                piranhasPursuit_ResultTime++;
                if (piranhasPursuit_IslandF == 0) {
                    piranhasPursuit_CoinNum = 5;
                } else {
                    piranhasPursuit_CoinNum = 0;
                }
                if (piranhasPursuit_CoinNum == 0) {
                    piranhasPursuit_GameState = 8;
                } else {
                    extra->coinF = 1;
                    extra->time = 0;
                }
                for (i = 0, no = 0; i < 4; i++) {
                    if (i != piranhasPursuit_RunnerNo) {
                        obj = MgPlayerObjs[i];
                        for (j = 0; j < 5; j++) {
                            coin = &piranhasPursuit_CoinData[no + j * 3];
                            SprPos3DSet(coin->spr, 0, 0, playerObj->trans.x, playerObj->trans.y, playerObj->trans.z);
                            SprScaleSet(coin->spr, 0, 0.8f, 0.8f);
                            coin->time = 16;
                            coin->pos.x = playerObj->trans.x;
                            coin->pos.y = playerObj->trans.y;
                            coin->pos.z = playerObj->trans.z;
                            coin->speedY = 130.0f;
                            coin->speedX = (obj->trans.x - playerObj->trans.x) / coin->time;
                        }
                        no++;
                    }
                }
            }
        case 8:
            obstacle = piranhasPursuit_ObstacleNearGet(extra->pos.x, 0.0f);
            fall = sqrtf((obstacle->hitX - extra->pos.x) * (obstacle->hitX - extra->pos.x));
            if (obstacle->radius + 150.0 >= fall) {
                switch (obstacle->kind) {
                    case 2:
                        if (obstacle->stat == 0) {
                            break;
                        }
                    case 1:
                    case 3:
                        if (extra->tilt == 0) {
                            extra->tilt = 20;
                            extra->pos.x = obstacle->hitX - obstacle->radius - 75.0;
                        } else if (extra->tilt >= 180) {
                            extra->tilt = 180;
                        } else {
                            extra->tilt += extra->tilt * 0.25;
                            extra->pos.x -= 2.5;
                        }
                        extra->pos.y = extra->rot.x = sindf(extra->tilt) * 30.0f;
                        break;
                    case 4:
                    case 5:
                        extra->pos.x += MgSpeedMax * 0.8;
                        break;
                }
            } else if (extra->flags & 8) {
                extra->pos.x += MgSpeedMax * 0.8;
            }
            break;
        case 9:
            break;
    }
    playerObj->trans.x = x;
    playerObj->trans.y = y;
    playerObj->trans.z = z;
    playerObj->rot.y = rotY;
    if (!(extra->flags & 0xC)) {
        extra->pos.x = x - extra->back;
        extra->pos.y = y;
        extra->pos.z = z;
        extra->rot.x = extra->tilt;
        extra->rot.z = playerObj->rot.z;
    }
    Hu3DModelPosSet(playerObj->model[9], extra->pos.x, extra->pos.y, extra->pos.z);
    Hu3DModelRotSet(playerObj->model[9], extra->rot.x, extra->rot.y, extra->rot.z);
    scale = 1.0 - y / 2000.0;
    Hu3DModelPosSet(playerObj->model[1], x, 0.0f, z);
    Hu3DModelScaleSet(playerObj->model[1], scale, scale, scale);
    MgPlayerMotionUpdate(playerObj);
    MgPlayerEffectRewind(playerObj);
}

typedef struct { char pad_00[0x38]; f32 fallSpeed; char pad_3C[0x14]; u16 flags; char pad_52[4]; u8 padNo; char pad_57; s8 playerNo; char pad_59[0x59]; s8 seKind; s8 runSe; } JumperWork;
typedef struct { char pad_00[0x1C]; f32 x; } JumperExtra;
typedef struct { f32 x; char pad_04[0x5C]; } PlayerPos;
// Field pos.x of the player work.
extern PlayerPos piranhasPursuit_PlayerPosX[];

extern s8 ContStkY[4];
extern u16 ContBtn[4];
// The players move relative to the cloud, and their position is changed back for the hit check.
void piranhasPursuit_JumperMain(omObjData *playerObj) {
    JumperWork *work = playerObj->data;
    JumperExtra *extra = piranhasPursuit_WorkPtrGet(playerObj);
    s8 padNo = work->padNo;
    s16 stat = MgPlayerStateGet(playerObj);
    Vec pos;
    s32 i;
    omObjData *obj;

    pos.x = playerObj->trans.x;
    pos.y = playerObj->trans.y;
    pos.z = playerObj->trans.z;
    if (piranhasPursuit_GameState == 3 && (GwPlayer[work->playerNo].flags & 1)) {
        ContStkX[padNo] = 0;
        ContStkY[padNo] = 0;
        ContBtn[padNo] = 0;
        ContBtnTrg[padNo] = 0;
        if ((stat & 0x20) && work->fallSpeed > 0.0) {
            ContBtnTrg[padNo] = 0x2000;
        } else if ((u32) piranhasPursuit_Rand() % (26 - GwPlayer[work->playerNo].cpu_difficulty * 4) == 0) {
            ContBtnTrg[padNo] |= 0x8000;
        }
    }
    for (i = 0; i < 4; i++) {
        if (i != piranhasPursuit_RunnerNo) {
            obj = MgPlayerObjs[i];
            obj->trans.x = piranhasPursuit_PlayerPosX[i].x;
        }
    }
    for (i = 3; i < 9; i++) {
        if (playerObj->model[i] != 0) {
            HmfModelData[playerObj->model[i]].posX -= piranhasPursuit_CloudOldX;
        }
    }
    MgPlayerMain(playerObj);
    if ((stat & 0x200) && (work->flags & 0x80) && playerObj->trans.y <= 660.0) {
        piranhasPursuit_StompF = 1;
    }
    extra->x = playerObj->trans.x;
    if (piranhasPursuit_GameState == 8 && piranhasPursuit_ClearF == 0 && piranhasPursuit_IslandF == 0) {
        MgPlayerMotionSet(playerObj, 13);
    }
    for (i = 0; i < 4; i++) {
        if (i != piranhasPursuit_RunnerNo) {
            obj = MgPlayerObjs[i];
            obj->trans.x += piranhasPursuit_CloudX;
        }
    }
    for (i = 3; i < 9; i++) {
        if (playerObj->model[i] != 0) {
            HmfModelData[playerObj->model[i]].posX += piranhasPursuit_CloudX;
        }
    }
    if (work->seKind == 11) {
        HuAudFXStop(work->runSe);
        work->runSe = CharFXPlayPlayer(0x352, work->playerNo);
        work->seKind = 14;
    }
}

void piranhasPursuit_StageKill(void);

// Also puts the shared movement values back.
void piranhasPursuit_KillAll(void) {
    piranhasPursuit_StageKill();
    MgStickSpeedDiv = piranhasPursuit_OldStickDiv;
    MgAccelDiv = piranhasPursuit_OldAccelDiv;
    MgFriction = piranhasPursuit_OldFriction;
    MgSpeedRun = piranhasPursuit_OldSpeedRun;
    MgSpeedWalk = piranhasPursuit_OldSpeedWalk;
    MgAirStickDiv = piranhasPursuit_OldAirStickDiv;
    MgTurnDiv = piranhasPursuit_OldTurnDiv;
    MgSpeedMax = piranhasPursuit_OldSpeedMax;
    MgJumpSpeed = piranhasPursuit_OldJumpSpeed;
    MgGravity = piranhasPursuit_OldGravity;
    MgFallTimeMax = piranhasPursuit_OldFallTimeMax;
}

void piranhasPursuit_WorkPtrSet(omObjData* obj, u32 ptr) {
    obj->work[0] = ptr >> 24;
    obj->work[1] = ptr >> 16;
    obj->work[2] = ptr >> 8;
    obj->work[3] = ptr;
}

void* piranhasPursuit_WorkPtrGet(omObjData* obj) {
    return (void* ) ((obj->work[0] << 0x18) | (obj->work[1] << 0x10) | (obj->work[2] << 8) | obj->work[3]);
}

void piranhasPursuit_RandInit(void) {
    piranhasPursuit_RandSeed *= rand8() & 0xFF;
}

s32 piranhasPursuit_Rand(void) {
    u32 seed;

    seed = (piranhasPursuit_RandSeed * 0x41C64E6D) + 0x3039;
    piranhasPursuit_RandSeed = seed;
    return (seed >> 0x10) + ((u32) (seed << 0x10) >> 0x1F);
}

extern s16 piranhasPursuit_CameraTimeMax;
extern s16 piranhasPursuit_CameraTime;
extern f32 piranhasPursuit_CameraZoomOld;
extern Vec3f piranhasPursuit_CameraRotOld;
extern Vec3f piranhasPursuit_CameraPosOld;

// Puts the camera at a place at once.
void piranhasPursuit_CameraSet(f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ) {
    piranhasPursuit_CameraTime = piranhasPursuit_CameraTimeMax = 0;
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
    piranhasPursuit_CameraZoomOld = zoom;
    piranhasPursuit_CameraRotOld.x = rotX;
    piranhasPursuit_CameraRotOld.y = rotY;
    piranhasPursuit_CameraRotOld.z = rotZ;
    piranhasPursuit_CameraPosOld.x = x;
    piranhasPursuit_CameraPosOld.y = y;
    piranhasPursuit_CameraPosOld.z = z;
}

extern f32 piranhasPursuit_CameraZoomNew;
extern Vec3f piranhasPursuit_CameraPosNew;
extern Vec3f piranhasPursuit_CameraRotNew;
void piranhasPursuit_CameraMoveStart(void);

// Sets the goal of the camera and starts the move.
void piranhasPursuit_CameraMoveSet(f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, s16 time) {
    piranhasPursuit_CameraZoomNew = zoom;
    piranhasPursuit_CameraPosNew.x = x;
    piranhasPursuit_CameraPosNew.y = y;
    piranhasPursuit_CameraPosNew.z = z;
    piranhasPursuit_CameraRotNew.x = rotX;
    piranhasPursuit_CameraRotNew.y = rotY;
    piranhasPursuit_CameraRotNew.z = rotZ;
    if (piranhasPursuit_CameraTime != 0) {
        piranhasPursuit_CameraMoveStart();
    }
    piranhasPursuit_CameraTime = piranhasPursuit_CameraTimeMax = time;
}

void piranhasPursuit_CameraMoveEnd(void) {
    piranhasPursuit_CameraZoomOld = piranhasPursuit_CameraZoomNew;
    piranhasPursuit_CameraRotOld.x = piranhasPursuit_CameraRotNew.x;
    piranhasPursuit_CameraRotOld.y = piranhasPursuit_CameraRotNew.y;
    piranhasPursuit_CameraRotOld.z = piranhasPursuit_CameraRotNew.z;
    piranhasPursuit_CameraPosOld.x = piranhasPursuit_CameraPosNew.x;
    piranhasPursuit_CameraPosOld.y = piranhasPursuit_CameraPosNew.y;
    piranhasPursuit_CameraPosOld.z = piranhasPursuit_CameraPosNew.z;
}

// Starts a move of the camera to these values.
void piranhasPursuit_CameraMoveStart(void) {
    piranhasPursuit_CameraZoomOld = CZoom;
    piranhasPursuit_CameraRotOld.x = CRot.x;
    piranhasPursuit_CameraRotOld.y = CRot.y;
    piranhasPursuit_CameraRotOld.z = CRot.z;
    piranhasPursuit_CameraPosOld.x = Center.x;
    piranhasPursuit_CameraPosOld.y = Center.y;
    piranhasPursuit_CameraPosOld.z = Center.z;
}

// Moves the camera from the old to the new values.
void piranhasPursuit_CameraMoveMain(omObjData *obj) {
    f32 rate;

    if (piranhasPursuit_CameraTime != 0) {
        if (--piranhasPursuit_CameraTime == 0) {
            piranhasPursuit_CameraMoveEnd();
        }
        rate = (f32)(piranhasPursuit_CameraTimeMax - piranhasPursuit_CameraTime) / piranhasPursuit_CameraTimeMax;
        CZoom = (piranhasPursuit_CameraZoomNew - piranhasPursuit_CameraZoomOld) * rate + piranhasPursuit_CameraZoomOld;
        CRot.x = piranhasPursuit_CameraRotOld.x + (piranhasPursuit_CameraRotNew.x - piranhasPursuit_CameraRotOld.x) * rate;
        CRot.y = piranhasPursuit_CameraRotOld.y + (piranhasPursuit_CameraRotNew.y - piranhasPursuit_CameraRotOld.y) * rate;
        CRot.z = piranhasPursuit_CameraRotOld.z + (piranhasPursuit_CameraRotNew.z - piranhasPursuit_CameraRotOld.z) * rate;
        Center.x = piranhasPursuit_CameraPosOld.x + (piranhasPursuit_CameraPosNew.x - piranhasPursuit_CameraPosOld.x) * rate;
        Center.y = piranhasPursuit_CameraPosOld.y + (piranhasPursuit_CameraPosNew.y - piranhasPursuit_CameraPosOld.y) * rate;
        Center.z = piranhasPursuit_CameraPosOld.z + (piranhasPursuit_CameraPosNew.z - piranhasPursuit_CameraPosOld.z) * rate;
    }
}
