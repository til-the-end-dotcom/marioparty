// Balloon Burst, a minigame for four players: each one works a pump, up with B or Z and down with A, to blow air into a balloon with the face of
// Bowser.
// The first balloon that reaches 100 bursts, and its owner gets 10 coins. The last player gets more air for each stroke, the first one less.
// Mario Party 2 has it as ovl_1B_BalloonBurst, written anew for two against two.
#include "common.h"
#include "BalloonBurst.h"

const char balloonBurst_FaceTexD[] = "24mt01d_DEF";

const char balloonBurst_TeethTexD[] = "24mt02d_DEF";

const char balloonBurst_FaceTexC[] = "24mt01c_DEF";

const char balloonBurst_TeethTexC[] = "24mt02c_DEF";

const char balloonBurst_FaceTexB[] = "24mt01b_DEF";

const char balloonBurst_TeethTexB[] = "24mt02b_DEF";

const char balloonBurst_FaceTexA[] = "24mt01a_DEF";

const char balloonBurst_TeethTexA[] = "24mt02a_DEF";

const char balloonBurst_TexNone[] = "";

extern const char balloonBurst_FaceTexD[];
extern const char balloonBurst_TeethTexD[];
extern const char balloonBurst_FaceTexC[];
extern const char balloonBurst_TeethTexC[];
extern const char balloonBurst_FaceTexB[];
extern const char balloonBurst_TeethTexB[];
extern const char balloonBurst_FaceTexA[];
extern const char balloonBurst_TeethTexA[];
extern const char balloonBurst_TexNone[];

s32 balloonBurst_FaceTexNames[] = { // the textures of the teeth and the face, for each of the five faces
    (s32) balloonBurst_TexNone, (s32) balloonBurst_TexNone, (s32) balloonBurst_TeethTexA,
    (s32) balloonBurst_FaceTexA, (s32) balloonBurst_TeethTexB, (s32) balloonBurst_FaceTexB,
    (s32) balloonBurst_TeethTexC, (s32) balloonBurst_FaceTexC, (s32) balloonBurst_TeethTexD,
    (s32) balloonBurst_FaceTexD,
};

s16 balloonBurst_FaceAnimNos[] = { 1, 2, 3 }; // faces shortly before the balloon bursts
s16 balloonBurst_BurstFaceNo = 4;
s16 balloonBurst_UnusedTbl[] = { 3, 2, 1, 0 }; // not used by the game
u16 balloonBurst_FaceAnimTimes[] = { 1, 1, 1, 3, 1, 1, 1, 65535 }; // frames for each of these faces

BurstSpr balloonBurst_BurstSprs[] = { // the smoke of the burst
    {
        0, { 0 }, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.5f, 1.5f, 1.125f, 0.625f, 3.5714285f, 163, 0,
        { 0 },
    },
    {
        0, { 0 }, 1.0f, 90.0f, 7.0f, 16.0f, -16.0f, 4.0f, -2.5f, 1.0f, 1.0f, 1.0625f, 0.6875f, 4.0f, 183, 0,
        { 0 },
    },
    {
        0, { 0 }, 1.0f, 180.0f, 7.0f, -16.0f, 16.0f, -4.0f, 2.5f, 1.0f, 1.0f, 1.0625f, 0.6875f, 4.0f, 153, 0,
        { 0 },
    },
    {
        0, { 0 }, 1.0f, 270.0f, 9.0f, 16.0f, 16.0f, 4.0f, 2.5f, 1.0f, 1.0f, 1.0625f, 0.6875f, 4.0f, 153, 0,
        { 0 },
    },
    {
        0, { 0 }, 1.0f, 0.0f, 9.0f, -16.0f, -16.0f, -4.0f, -2.5f, 1.0f, 1.0f, 1.0625f, 0.6875f, 4.0f, 153, 0,
        { 0 },
    },
    {
        0, { 0 }, 1.0f, 45.0f, 9.0f, 16.0f, -16.0f, 4.0f, -2.5f, 1.0f, 1.0f, 1.0625f, 0.6875f, 4.0f, 153, 0,
        { 0 },
    },
    {
        0, { 0 }, 1.0f, 135.0f, 9.0f, -16.0f, 16.0f, -4.0f, 2.5f, 1.0f, 1.0f, 1.0625f, 0.6875f, 4.0f, 153, 0,
        { 0 },
    },
    {
        0, { 0 }, 1.0f, 225.0f, 9.0f, 16.0f, 16.0f, 4.0f, 2.5f, 1.0f, 1.0f, 1.0625f, 0.6875f, 4.0f, 153, 0,
        { 0 },
    },
    {
        0, { 0 }, 1.0f, 315.0f, 9.0f, -16.0f, -16.0f, -4.0f, -2.5f, 1.0f, 1.0f, 1.0625f, 0.6875f, 4.0f, 153, 0,
        { 0 },
    },
};

Vec3f balloonBurst_PlayerPos[] = {
    { -450.0f, 0.0f, 825.0f },
    { -150.0f, 0.0f, 787.5f },
    { 150.0f, 0.0f, 750.0f },
    { 450.0f, 0.0f, 712.5f },
};

s16 balloonBurst_SoundPans[] = { 32, 48, 80, 96 }; // left and right place of the sounds of each player

CharPumpData balloonBurst_CharPumpTbl[] = { // distance to the pump and the balloon for each character
    { 1, 159, 35.0f, -250.0f },
    { 2, 159, 40.0f, -250.0f },
    { 6, 159, 40.0f, -250.0f },
    { 3, 159, 50.0f, -250.0f },
    { 4, 159, 65.0f, -250.0f },
    { 5, 159, 100.0f, -250.0f },
};

s16 balloonBurst_GaugeFrames[] = { 3, 2, 1, 0, 7, 6, 5, 4, 8 }; // pictures of the gauge on the pump
s16 balloonBurst_Winners[4] = { 0 };
u16 balloonBurst_WinnerNum = 0;
u16 balloonBurst_BurstEndTimer = 1;
u16 balloonBurst_BurstWaitTimer = 10;

// Sets up the camera and the light and adds the objects of the minigame.
void balloonBurst_OvlEntry(void) {
    s32 i;
    s16 character;

    HmfSprInit(0x18);
    omInitObjMan(0x1E, 0);
    omSysObjInit();
    balloonBurst_CameraSet(2200.0725f, 343.0f, 0.0f, 0.0f, 0.0f, 0.0f, -235.0f);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0x5E, 0x5E, 0x5E);
    HmfLightColorSet(1, 0xFA, 0xFA, 0xFF);
    HmfLightDirSet(1, 100.0f, 100.0f, 100.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightDirSet(2, 100.0f, 100.0f, 100.0f);
    HmfLightColorSet(3, 0, 0, 0);
    HmfLightDirSet(3, 100.0f, 100.0f, 100.0f);
    omMakeGroup(0, 1);
    omMakeGroup(1, 4);
    omAddObj(4, 0, 0, -1, balloonBurst_ExitCheck);
    omSetStatBit(omAddObj(1, 1, 0, -1, balloonBurst_SkyInit), 0xA0);
    omAddObj(0, 0, 0, 0, balloonBurst_GameInit);
    omAddObj(2, 3, 0x32, 1, balloonBurst_Player0Init);
    omAddObj(2, 3, 0x32, 1, balloonBurst_Player1Init);
    omAddObj(2, 3, 0x32, 1, balloonBurst_Player2Init);
    omAddObj(2, 3, 0x32, 1, balloonBurst_Player3Init);
    character = (s8) GwPlayer[0].character;
    balloonBurst_PumpInit(0, 1, balloonBurst_PlayerPos[0].x, balloonBurst_PlayerPos[0].y, balloonBurst_PlayerPos[0].z + balloonBurst_CharPumpTbl[character].pumpZ, balloonBurst_PlayerPos[0].x - 50.0f, 0.0f, balloonBurst_PlayerPos[0].z + balloonBurst_CharPumpTbl[character].balloonZ);
    character = (s8) GwPlayer[1].character;
    balloonBurst_PumpInit(1, 2, balloonBurst_PlayerPos[1].x, balloonBurst_PlayerPos[1].y, balloonBurst_PlayerPos[1].z + balloonBurst_CharPumpTbl[character].pumpZ, balloonBurst_PlayerPos[1].x - 50.0f, 0.0f, balloonBurst_PlayerPos[1].z + balloonBurst_CharPumpTbl[character].balloonZ);
    character = (s8) GwPlayer[2].character;
    balloonBurst_PumpInit(2, 4, balloonBurst_PlayerPos[2].x, balloonBurst_PlayerPos[2].y, balloonBurst_PlayerPos[2].z + balloonBurst_CharPumpTbl[character].pumpZ, balloonBurst_PlayerPos[2].x - 50.0f, 0.0f, balloonBurst_PlayerPos[2].z + balloonBurst_CharPumpTbl[character].balloonZ);
    character = (s8) GwPlayer[3].character;
    balloonBurst_PumpInit(3, 8, balloonBurst_PlayerPos[3].x, balloonBurst_PlayerPos[3].y, balloonBurst_PlayerPos[3].z + balloonBurst_CharPumpTbl[character].pumpZ, balloonBurst_PlayerPos[3].x - 50.0f, 0.0f, balloonBurst_PlayerPos[3].z + balloonBurst_CharPumpTbl[character].balloonZ);
    balloonBurst_PreloadModels.unk_00 = LoadFormFile(0x250004, 0x2069D);
    balloonBurst_PreloadModels.unk_02 = LoadFormFile(0x250005, 0x2069D);
    balloonBurst_PreloadModels.unk_04 = LoadFormFile(0x250006, 0x2069D);
    balloonBurst_PreloadModels.unk_06 = LoadFormFile(0x250007, 0x2069D);
    *balloonBurst_FaceModels = *(u16 *) &balloonBurst_Pumps[0].balloonModel;
    *balloonBurst_FaceDls = (s32) HmfModelData[*(u16 *) &balloonBurst_Pumps[0].balloonModel].hmf->dispList;
    for (i = 1; i < 5; i++) {
        balloonBurst_FaceModels[i] = LoadFormFile(0x250001, 0x2068D);
        Hu3DModelTexReplace(balloonBurst_FaceModels[i], (s32) "kuppa-ha_DEF", balloonBurst_FaceTexNames[i * 2]);
        Hu3DModelTexReplace(balloonBurst_FaceModels[i], (s32) "kuppa-kao_DEF", balloonBurst_FaceTexNames[i * 2 + 1]);
        Hu3DModelRemakeStatic(balloonBurst_FaceModels[i]);
        balloonBurst_FaceDls[i] = (s32) HmfModelData[balloonBurst_FaceModels[i]].hmf->dispList;
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelKill(((s16 *) &balloonBurst_PreloadModels)[i]);
    }
    balloonBurst_PlayerObjs = omGetGroupMemberList(1);
    SetFadeInTypeAndTime(0, 0x10);
    balloonBurst_IsWinMesOff = _CheckFlag(FLAG_BOWSER_GAME);
    balloonBurst_IsIsland = _CheckFlag(FLAG_ISLAND);
}

// Sets the camera.
void balloonBurst_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 centerX, f32 centerY, f32 centerZ) {
    omCameraInit(1);
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = centerX;
    Center.y = centerY;
    Center.z = centerZ;
}

// Sets the area of the screen and loads the sky.
void balloonBurst_SkyInit(omObjData *obj) {
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    obj->model[0] = LoadFormFile(0x250000, 0x299);
    HuTexSizeGet("sora1_DEF", &balloonBurst_SkyTexSize);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    obj->func_ptr = balloonBurst_SkyMain;
}

// Moves the texture of the sky, but not during a pause.
void balloonBurst_SkyMain(omObjData *obj) {
    if ((u16)omPauseChk() + omAllPauseF == 0) {
        balloonBurst_SkyScrollX -= 0.1f;
    }
    Hu3DModelObjTexScrollSet(obj->model[0], balloonBurst_SkyScrollX, balloonBurst_SkyScrollY, balloonBurst_SkyTexSize.w, balloonBurst_SkyTexSize.h, "24m_000A-grid2", 1);
}

// Loads a player and sets how a computer player works the pump.
void balloonBurst_PlayerInit(omObjData *obj, s32 playerNo, u16 pumpNo) {
    PumpPlayer *work;
    s16 *models;
    s32 file;
    s32 dir;
    s32 pumpNo2;
    s8 charNo;

    charNo = GwPlayer[playerNo].character;
    dir = CharFileNoTbl[charNo].motionDir;
    file = dir | CharFileNoTbl[charNo].model[0];
    obj->model[0] = LoadFormFile(file, 0x20699);
    obj->model[1] = ModelRead2(6, 0x699);
    obj->model[2] = LoadFormFile(file, 0x20699);
    models = obj->model;
    Hu3DModelLodSet(*models, models[2], 600.0f);
    MgModelVtxBufCopy(obj->model[1]);
    MotionRead(obj, 0x2E, dir | 0x2E);
    if (rand8() & 1) {
        MotionRead(obj, 0xF, dir | 0xF);
    } else {
        MotionRead(obj, 0xF, dir | 0x38);
    }
    MotionRead(obj, 0x27, dir | 0x27);
    MotionRead(obj, 0x2F, dir | 0x2F);
    omSetTra(obj, balloonBurst_PlayerPos[playerNo].x, balloonBurst_PlayerPos[playerNo].y, balloonBurst_PlayerPos[playerNo].z);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = obj->data = HuMemAllocTag(0x28, 0x7918);
    work->playerNo = playerNo;
    work->port = GwPlayer[playerNo].port;
    work->isStarted = 0;
    work->comWaitTimer = 0;
    work->comCount = 0;
    work->comNum = 0;
    work->comFlags = 0;
    switch (GwPlayer[playerNo].cpu_difficulty) {
    case 0:
        work->comNumMin = 1;
        work->comNumRange = 8;
        work->comWaitRange = ((rand8()) % 6) + 2;
        work->isBlink = 0;
        break;
    case 1:
        work->comNumMin = 3;
        work->comNumRange = 5;
        work->comWaitRange = 2;
        work->isBlink = 0;
        break;
    case 2:
        work->comNumMin = 4;
        work->comNumRange = 8;
        work->comWaitRange = 1;
        work->isBlink = 0;
        break;
    case 3:
        work->comNumMin = 4;
        work->comNumRange = 7;
        work->comWaitRange = 1;
        work->isBlink = 0;
        break;
    default:
        work->isBlink = 0;
        break;
    }
    work->sound = -1;
    Hu3DMotionCopy(obj->model[0], obj->motion[46]);
    work->unk_08 = 0;
    balloonBurst_PumpPlayerSet(obj, pumpNo);
    Hu3DMotionTimeSet(obj->model[0], work->motionTime);
    pumpNo2 = pumpNo;
    Hu3DMotionTimeSet(balloonBurst_Pumps[pumpNo2].modelNo, balloonBurst_Pumps[pumpNo2].motionTime);
    obj->func_ptr = balloonBurst_PlayerMain;
}

// Sets up the first player.
void balloonBurst_Player0Init(omObjData *obj) {
    balloonBurst_PlayerInit(obj, 0, 0);
}

// Sets up the second player.
void balloonBurst_Player1Init(omObjData *obj) {
    balloonBurst_PlayerInit(obj, 1, 1);
}

// Sets up the third player.
void balloonBurst_Player2Init(omObjData *obj) {
    balloonBurst_PlayerInit(obj, 2, 2);
}

// Sets up the fourth player.
void balloonBurst_Player3Init(omObjData *obj) {
    balloonBurst_PlayerInit(obj, 3, 3);
}

// Leaves the overlay when the game asks for it.
void balloonBurst_ExitCheck(void) {
    s32 i;

    for (i = 0; i < gNumOfControllers; i++) {
        if (omSysExitReq == 1) {
            omSysExitReq = 0;
            HuAudSeqFadeOut(0x28);
            omOvlReturnEx(1);
        }
    }
}

// Sets up the game. It takes at most 30 seconds.
void balloonBurst_GameInit(omObjData *obj) {
    balloonBurst_GameStep = 0;
    balloonBurst_StartStep = 0;
    balloonBurst_CameraZoomStep = 0;
    balloonBurst_CameraZoomGoal = 2200.0725f;
    balloonBurst_TimeLeft = 0x1E;
    balloonBurst_SecondTimer = 0x1E;
    balloonBurst_SkyScrollX = balloonBurst_SkyScrollY = 0.0f;
    balloonBurst_IsPumpHidden = 0;
    balloonBurst_IsTimeUp = 0;
    balloonBurst_Winner = -1;
    balloonBurst_EndObj = NULL;
    balloonBurst_StartObj = NULL;
    balloonBurst_BurstSprGroup = InitSprite(0x25000A);
    obj->func_ptr = balloonBurst_GameMain;
}

// Runs the parts of the game, counts the time and finds the first, the last and the winner.
void balloonBurst_GameMain(omObjData *obj, s32 arg1, s32 arg2, s32 arg3) {
    BalloonBurst_Seg *balloon;
    BalloonBurst_Seg *leader;
    BalloonBurst_Seg *last;
    s32 i;
    u16 sameNum;

    sameNum = 0;
    GMesTimerValueSet(balloonBurst_TimeLeft);
    for (i = 0; i < 4; i++) {
        balloonBurst_Pumps[i].hitBalloon = 0;
        balloonBurst_Pumps[i].hitFlags = 0;
    }
    switch (balloonBurst_GameStep) {
    case 0:
        if (balloonBurst_StartObj == NULL) {
            balloonBurst_StartObj = omAddObj(1, 0, 0, -1, balloonBurst_StartMain);
        }
        break;
    case 1:
        balloonBurst_SecondTimer--;
        if (balloonBurst_SecondTimer == 0) {
            balloonBurst_TimeLeft--;
            balloonBurst_SecondTimer = 30;
        }
        balloonBurst_LeaderObj = balloonBurst_LastObj = balloonBurst_PlayerObjs[0];
        last = leader = (BalloonBurst_Seg *) &balloonBurst_Pumps[0].balloonX;
        for (i = 1; i < 4; i++) {
            balloon = (BalloonBurst_Seg *) &balloonBurst_Pumps[i].balloonX;
            if (balloon->air == balloonBurst_Pumps[i - 1].balloonAir) {
                sameNum++;
            }
            if (balloon->air < last->air) {
                last = balloon;
                balloonBurst_LastObj = balloonBurst_PlayerObjs[i];
            } else if (balloon->air > leader->air) {
                leader = balloon;
                balloonBurst_LeaderObj = balloonBurst_PlayerObjs[i];
            }
        }
        if (sameNum == 3) {
            balloonBurst_LastObj = NULL;
            balloonBurst_LeaderObj = NULL;
        }
        if (obj->signals & 0xF) {
            balloonBurst_GameStep = 2;
            balloonBurst_EndStep = 0;
            for (i = 0; i < 4; i++) {
                if ((1 << i) & obj->signals) {
                    balloonBurst_Winners[balloonBurst_WinnerNum++] = i;
                }
            }
            if (balloonBurst_WinnerNum == 1) {
                balloonBurst_Winner = balloonBurst_Winners[0];
            } else {
                // When two burst in the same frame, one of them wins by chance
                balloonBurst_Winner = balloonBurst_Winners[(rand8()) % balloonBurst_WinnerNum];
            }
            GwPlayer[balloonBurst_Winner].coins_mg += 10;
            balloonBurst_BalloonFaceSet(balloonBurst_Pumps[balloonBurst_Winner].balloonModel, balloonBurst_BurstFaceNo);
            for (i = 0; i < 4; i++) {
                if (balloonBurst_Pumps[i].handle >= 5.0f) {
                    ((void (*)(s16, u8)) HmfAnimFrameSet)(balloonBurst_Pumps[i].gaugeAnim, balloonBurst_GaugeFrames[3]);
                }
            }
        } else if (balloonBurst_TimeLeft == 0) {
            balloonBurst_GameStep = 2;
            balloonBurst_EndStep = 11;
            balloonBurst_IsTimeUp = 1;
            balloonBurst_Winner = -1;
            HuAudSeqFadeOut(0x28);
            GMesTimerEnd();
            for (i = 0; i < 4; i++) {
                if (balloonBurst_Pumps[i].handle >= 5.0f) {
                    ((void (*)(s16, u8)) HmfAnimFrameSet)(balloonBurst_Pumps[i].gaugeAnim, balloonBurst_GaugeFrames[3]);
                }
            }
        }
        break;
    case 2:
        if (balloonBurst_EndObj == NULL) {
            balloonBurst_EndObj = omAddObj(1, 0, 0, -1, balloonBurst_EndMain);
            omSetStatBit(balloonBurst_EndObj, 0xA0);
        }
        break;
    }
}

// Loads the pump, the hose and the balloon of a player.
void balloonBurst_PumpInit(u8 pumpNo, s16 signal, f32 x, f32 y, f32 z, f32 balloonX, f32 balloonY, f32 balloonZ) {
    PumpData *pump;
    omObjData *obj;
    void *data;
    s32 i;
    u16 mdl;
    s16 anim;

    for (i = 0; i < 7; i++) {
        pump = (PumpData *) &((BalloonBurst_Pump *) balloonBurst_Pumps)[pumpNo].seg[i];
        pump->posX = pump->posY = pump->posZ = pump->rotX = pump->rotY = pump->rotZ = 0.0f;
        pump->scaleX = pump->scaleY = pump->scaleZ = 1.0f;
        pump->motionTime = 0.0f;
        pump->motionMax = 0.0f;
        pump->strokeTime = pump->handle = 0.0f;
        pump->air = 0.0f;
        pump->swayAngle = 0.0f;
        pump->swaySpeed = 0.5f;
        pump->floatAngle = 0.0f;
        pump->floatSpeed = 0.5f;
        pump->faceStep = -1;
        pump->faceTimer = -1;
        pump->flags = 0;
        pump->gaugeAnim = -1;
        pump->airSpeed = 0.0f;
        pump->unk_74 = pump->unk_78 = pump->unk_7C = pump->unk_80 = 0.0f;
        pump->unk_84 = 0.0f;
        pump->unk_80 = 0.0f;
    }
    pump = &balloonBurst_Pumps[pumpNo];
    obj = omAddObj(3, 1, 0, -1, balloonBurst_PumpMain);
    obj->work[0] = pumpNo;
    obj->model[0] = pump->modelNo = mdl = LoadFormFile(0x250002, 0x689);
    pump->posX = x;
    pump->posY = y;
    pump->posZ = z;
    HmfModelData[mdl].motionAttr |= 3;
    pump->motionTime = pump->motionMax = Hu3DMotionData[HmfModelData[mdl].motionNo].length - 1.0f;
    Hu3DModelPosSet(mdl, x, y, z);
    omSetTra(obj, x, y, z);
    data = DataRead(0x250009);
    anim = HmfAnimCreate(HmfModelData[mdl].hmf, data, 0, (s8 *) "pump0_DEF");
    pump->gaugeAnim = anim;
    Hu3DModelRemakeStatic(mdl);
    Hu3DModelDynamicFree(mdl);
    HmfAnimFlagSet(anim, 1, 1);
    ((void (*)(s16, s32)) HmfAnimFrameSet)(anim, 4);
    HuMemDirectFree(data);
    for (i = 1; i < 6; i++) {
        if (pumpNo == 0 && i == 1) {
            ((BalloonBurst_Seg *) pump)[i].modelNo = LoadFormFile(0x250003, 0x699);
        } else {
            ((BalloonBurst_Seg *) pump)[i].modelNo = Hu3DModelLink(balloonBurst_Pumps[0].hoseModel);
        }
    }
    pump->hoseX = x - 50.0f;
    pump->hoseY = y;
    pump->hoseZ = z;
    Hu3DModelPosSet(balloonBurst_Pumps[pumpNo].hoseModel, x - 50.0f, y, z);
    pump->balloonAir = 0;
    mdl = LoadFormFile(0x250001, 0x20689);
    pump->balloonModel = mdl;
    pump->balloonStartX = pump->balloonX = balloonX;
    pump->balloonStartY = pump->balloonY = balloonY;
    pump->balloonStartZ = pump->balloonZ = balloonZ;
    HmfModelData[mdl].motionAttr |= 3;
    Hu3DModelPosSet(mdl, balloonX, balloonY, balloonZ);
    pump->unk_464 = (HmfModelData[mdl].hmf->objs->minX + HmfModelData[mdl].hmf->objs->maxX) / 2.0f;
    pump->unk_468 = (HmfModelData[mdl].hmf->objs->minY + HmfModelData[mdl].hmf->objs->maxY) / 2.0f;
    pump->unk_46C = (HmfModelData[mdl].hmf->objs->minZ + HmfModelData[mdl].hmf->objs->maxZ) / 2.0f;
    pump->unk_464 = 10.0f;
    pump->unk_468 = 10.0f;
    pump->unk_46C = 10.0f;
    pump->unk_470 = 190.0f;
    if (pumpNo == 0) {
        mdl = LoadFormFile(0x250001, 0x2068D);
        pump->burstModel = mdl;
        HmfModelObjAttrSet(mdl, 0x22000, 0x20000);
        Hu3DModelRemakeStatic(mdl);
        Hu3DModelVtxBufferCopy(mdl);
        Hu3DModelDynamicFree(mdl);
    } else {
        mdl = Hu3DModelLink(balloonBurst_Pumps[0].burstModel);
        pump->burstModel = mdl;
    }
    HmfModelData[mdl].motionAttr |= 3;
    MgModelVtxBufCopy(pump->balloonShadow = ModelRead2(6, 0x699));
    pump->balloonSignal = signal;
}

// Hides the pump, the hose and the balloon of a player.
void balloonBurst_PumpHide(u16 pumpNo) {
    PumpData *pump;
    s32 i;

    pump = &balloonBurst_Pumps[pumpNo];
    for (i = 0; i < 7; i++) {
        Hu3DModelAttrChange(*(s16 *) ((s32) pump + (i * 0x80) + (i * 0x20) + (i * 8) + 0x3E), 4, 4);
    }
    Hu3DModelAttrChange(pump->balloonShadow, 4, 4);
}

// Connects a player with a pump and pushes the handle down.
void balloonBurst_PumpPlayerSet(omObjData *obj, u8 pumpNo) {
    PumpPlayer *work;
    PumpData *pump;
    HmfModel *model;

    work = obj->data;
    work->pumpNo = pumpNo;
    model = &HmfModelData[obj->model[0]];
    model->motionAttr |= 3;
    work->motionMax = Hu3DMotionData[model->motionNo].length - 1.0f;
    work->motionTime = work->motionMax;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 0.5f, 0.5f, 0.5f);
    pump = &balloonBurst_Pumps[pumpNo];
    pump->handle = 5.0f;
    work->motionTime = 0.0f;
    pump->motionTime = 0.0f;
    ((void (*)()) HmfAnimFrameSet)(pump->gaugeAnim, (u8) balloonBurst_GaugeFrames[(s32) (pump->handle / 1.6666666f)]);
}

// Runs a player every frame: moves the handle and sends the air into the hose.
void balloonBurst_PlayerMain(omObjData *obj, s32 arg1, s32 arg2, s32 arg3) {
    u16 btn;
    u16 trg;
    PumpPlayer *work;
    PumpData *pump;
    s8 port;
    u16 pumpNo;

    if (omOvlChangeF != 1) {
        work = obj->data;
        port = work->port;
        pumpNo = work->pumpNo;
        pump = &balloonBurst_Pumps[pumpNo];
        if (!(GwPlayer[work->playerNo].flags & 1)) {
            btn = ContBtn[port];
            trg = ContBtnTrg[port];
        } else {
            balloonBurst_ComMain(obj, (void *) &btn, (void *) &trg);
        }
        if (balloonBurst_GameStep == 1) {
            if (btn & 0x6000) {
                work->isStarted = 1;
                if (!(pump->flags & 1)) {
                    if (!(pump->flags & 2)) {
                        pump->flags |= 2;
                        if (pump->handle < 5.0f) {
                        work->sound = HuAudFXPlayPlayerChecked(0x26B, pumpNo);
                        HuAudFXPitchSet(work->sound, ((rand8() * 4 + rand8()) % 1001) - 0x258);
                        ((void (*)(s16, s16)) HuAudFXPanSet)(work->sound, balloonBurst_SoundPans[work->playerNo]);
                        }
                    }
                    if (pump->handle < 5.0f) {
                        pump->handle += 1.0f;
                        work->motionTime -= work->motionMax / 5.0f;
                        pump->motionTime -= pump->motionMax / 5.0f;
                        ((void (*)(s16, u8)) HmfAnimFrameSet)(pump->gaugeAnim, balloonBurst_GaugeFrames[(s32) (pump->handle / 1.6666666f)]);
                        if (work->motionTime < 0.0f) {
                            work->motionTime = 0.0f;
                        }
                        if (pump->motionTime < 0.0f) {
                            pump->motionTime = 0.0f;
                        }
                    }
                }
            }
            if ((pump->handle >= 5.0f) && (work->isStarted == 1)) {
                work->isBlink ^= 1;
                if (work->isBlink != 0) {
                    ((void (*)(s16, u8)) HmfAnimFrameSet)(pump->gaugeAnim, balloonBurst_GaugeFrames[3]);
                } else {
                    ((void (*)(s16, u8)) HmfAnimFrameSet)(pump->gaugeAnim, balloonBurst_GaugeFrames[8]);
                }
            }
            if (btn & 0x8000) {
                work->isStarted = 1;
                if (!((u16) pump->flags & 2)) {
                    if (!(pump->flags & 1)) {
                        if (pump->handle != 0.0f) {
                        work->sound = HuAudFXPlayPlayerChecked(0x26C, pumpNo);
                        HuAudFXPitchSet(work->sound, ((rand8() * 4 + rand8()) % 1001) - 0x258);
                        ((void (*)(s16, s16)) HuAudFXPanSet)(work->sound, balloonBurst_SoundPans[work->playerNo]);
                        }
                        work->isBlink = 0;
                    }
                    pump->flags |= 1;
                    if (pump->handle > 0.0f) {
                        pump->strokeTime += 1.0f;
                        if (pump->strokeTime > 5.0f) {
                            pump->strokeTime = 5.0f;
                        }
                        // More air when the button is held for a longer stroke
                        pump->hoseAir = ((kmc_sqrtf((pump->strokeTime * pump->strokeTime) + 25.0f) * 0.2f) - 1.0f) * 6.5f;
                        pump->handle -= 1.0f;
                        if (pump->handle < 0.0f) {
                            pump->handle = 0.0f;
                        }
                        work->motionTime += work->motionMax / 5.0f;
                        pump->motionTime += pump->motionMax / 5.0f;
                        ((void (*)(s16, u8)) HmfAnimFrameSet)(pump->gaugeAnim, balloonBurst_GaugeFrames[7 - (s32) ((pump->handle * 1.25f) / 1.6666666f)]);
                        if (work->motionTime > work->motionMax) {
                            work->motionTime = work->motionMax;
                        }
                        if (pump->motionTime > pump->motionMax) {
                            pump->motionTime = pump->motionMax;
                        }
                        if (pump->handle == 0.0f) {
                            pump->hoseFlags |= 0xC;
                            pump->hoseAirSpeed = pump->hoseAir / 3.0f;
                            work->motionTime = work->motionMax;
                            pump->motionTime = pump->motionMax;
                            pump->strokeTime = 0.0f;
                        }
                    }
                }
            }
            if (((u16) pump->flags & 2) && !(btn & 0x6000)) {
                pump->flags &= 0xFFFD;
            }
            if ((pump->flags & 1) && !(btn & 0x8000)) {
                pump->flags &= 0xFFFE;
                pump->hoseFlags |= 0xC;
                pump->hoseAirSpeed = pump->hoseAir / 3.0f;
                pump->strokeTime = 0.0f;
            }
        } else if ((balloonBurst_GameStep == 2) && (pump->hoseAir != 0.0f)) {
            pump->hoseFlags |= 0xC;
            pump->hoseAirSpeed = pump->hoseAir / 3.0f;
        }
        if (balloonBurst_GameStep == 1) {
            Hu3DMotionTimeSet(obj->model[0], work->motionTime);
            Hu3DMotionTimeSet(pump->modelNo, pump->motionTime);
        }
    }
}

// Moves the air through the five parts of the hose into the balloon, and lets the balloon shake and grow.
void balloonBurst_PumpMain(PumpObjView *obj) {
    BalloonBurst_Seg *pump;
    f32 scale;
    f32 air;
    f32 nextAir;
    f32 posY;
    f32 posZ;
    f32 angle;
    f32 x;
    f32 z;
    f32 shake;
    s16 model;
    s32 i;
    u8 pumpNo;

    if (omOvlChangeF == 1) {
        return;
    }
    pumpNo = obj->pumpNo;
    pump = ((BalloonBurst_Pump *) balloonBurst_Pumps)[pumpNo].seg;
    for (i = 1; i < 6; i++) {
        scale = ((pump + i)->air / 5.0f) + 1.0f;
        Hu3DModelScaleSet((pump + i)->modelNo, scale, scale, scale);
    }
    for (i = 1; i < 6; i++) {
        if ((pump + i)->flags & 4) {
            if ((pump + i)->air > 0.0f) {
                air = (pump + i)->airSpeed;
                if (((pump + i)->air - air) < 0.0f) {
                    air = (pump + i)->air;
                }
                if (obj == (void *) balloonBurst_LastObj) {
                    nextAir = air + 9.0f;
                } else if (obj == (void *) balloonBurst_LeaderObj) {
                    nextAir = air * 0.6f;
                } else {
                    nextAir = air;
                }
                if ((pump + i)->flags & 8) {
                    if (i == 5) {
                        pump[6].shakeMax = (pump + i)->airSpeed * 3.0f * 0.6f;
                        pump[6].shake = 0.0f;
                        pump[6].shakeTime = 5;
                        pump[6].shakeSpeed = pump[6].shakeMax / 1.25f;
                        pump[6].flags |= 0x10;
                        if (pump[6].faceTimer == -1) {
                            pump[6].faceStep = -1;
                            pump[6].faceTimer = 1;
                        }
                    }
                    (pump + i)->flags &= ~8;
                }
                (pump + i + 1)->air += nextAir;
                (pump + i)->air -= air;
                if ((pump + i)->air == 0.0f) {
                    (pump + i + 1)->flags |= 0xC;
                    (pump + i)->flags &= ~4;
                    (pump + i + 1)->airSpeed = (pump + i + 1)->air / 3.0f;
                    (pump + i)->airSpeed = 0.0f;
                }
            }
        }
    }
    if ((balloonBurst_GameStep != 2) || ((balloonBurst_IsTimeUp == 1) && (omOvlChangeF == 0))) {
        if (pump[6].flags & 0x10) {
            pump[6].flags = (pump[6].flags | 0x20) & ~0x10;
        }
        model = ((BalloonBurst_Pump *) balloonBurst_Pumps)[pumpNo].seg[6].modelNo;
        HmfModelData[model].motionTime = pump[6].air;
        if (((balloonBurst_CameraZoomStep == 0) && (pump[6].air >= 33.0f)) || ((balloonBurst_CameraZoomStep == 1) && (pump[6].air >= 66.0f))) {
            balloonBurst_CameraZoomGoal += 217.5f;
            balloonBurst_CameraZoomStep++;
        }
        if (CZoom < balloonBurst_CameraZoomGoal) {
            CZoom += 5.0f;
        }
        if (pump[6].air >= 80.0f) {
            if (pump[6].faceTimer >= 0) {
                pump[6].faceTimer--;
                if (pump[6].faceTimer == 0) {
                    pump[6].faceStep++;
                    balloonBurst_BalloonFaceSet(pump[6].modelNo, balloonBurst_FaceAnimNos[pump[6].faceStep]);
                    pump[6].faceTimer = balloonBurst_FaceAnimTimes[pump[6].faceStep];
                }
            }
        }
        Hu3DMotionTimeSet(model, pump[6].air);
        pump[6].startPos = pump[6].pos;
        posY = sindf(pump[6].air) * 300.0f;
        posZ = (-cosdf(pump[6].air) * 400.0f) + 850.0f;
        if (pump[6].air >= 5.0f) {
            if (pump[6].flags & 0x20) {
                angle = pump[6].swayAngle;
                angle += pump[6].shakeTime * pump[6].swaySpeed;
                if (angle >= 360.0f) {
                    angle -= 360.0f;
                }
                z = sindf(angle) * 10.0f;
                x = cosdf(angle) * 10.0f;
                shake = pump[6].shake;
                shake += pump[6].shakeSpeed;
                if (fabs(shake) >= pump[6].shakeMax) {
                    pump[6].shakeSpeed = -pump[6].shakeSpeed;
                }
                if (--pump[6].shakeTime == 0) {
                    pump[6].flags &= ~0x20;
                }
                pump[6].shake = shake;
                z += shake;
            } else {
                angle = pump[6].swayAngle;
                angle += pump[6].swaySpeed;
                if (angle >= 360.0f) {
                    angle -= 360.0f;
                }
                z = sindf(angle) * 10.0f;
                x = cosdf(angle) * 10.0f;
            }
            pump[6].swayAngle = angle;
            Hu3DModelRotSet(pump[6].modelNo, x, 0.0f, z);
        }
        if (pump[6].air >= 100.0f) {
            omSetGroupFlagBit(0, pump[6].signal);
            pump[6].flags &= ~4;
        }
        pump[6].pos.y = posY;
        pump[6].pos.z = posZ;
        balloonBurst_BalloonUpdate(pumpNo, posY / 90.0f);
    }
}

// Places the balloon and the hose. A test for balloons that touch each other is prepared but finds none.
void balloonBurst_BalloonUpdate(u8 pumpNo, f32 rate) {
    Vec3f joint[6];
    Vec3f pos;
    Vec offset;
    Vec oldOffset;
    PumpData *pump;
    f32 angle;
    f32 f;
    s16 hitNo;
    s32 i;

    f = 0.0f;
    pump = &balloonBurst_Pumps[pumpNo];
    pump->hitNum = 0;
    offset.x = offset.y = offset.z = f;
    if (balloonBurst_GameStep != 2 || balloonBurst_IsTimeUp == 1) {
        if (pump->balloonAir >= 5.0f) {
            angle = pump->balloonFloatAngle;
            angle += pump->balloonFloatSpeed;
            if (angle >= 360.0f) {
                angle -= 360.0f;
            }
            if (angle < 0.0f) {
                angle += 360.0f;
            }
            pump->balloonFloatAngle = angle;
            balloonBurst_FloatPosGet(angle, &offset);
        }
        oldOffset = offset;
        joint[0] = *(Vec3f *) &pump->hoseX;
        while (TRUE) {
            if (pump->hitBalloon == -1) {
                break;
            }
            pos.x = pump->balloonX + offset.x;
            pos.y = pump->balloonY - offset.y;
            pos.z = pump->balloonZ + offset.z;
            if ((pump->hitFlags & 0xC) == 0xC) {
                pump->hitFlags |= 1;
            }
            balloonBurst_HoseCalc(55.0f, pos, 6, rate, joint);
            if (pump->balloonAir >= 5.0f) {
                hitNo = -1;
                if ((pump->hitFlags & 0xD) == 0xD) {
                    *(Vec3f *) &pump->balloonX = *(Vec3f *) &pump->balloonStartX;
                    pos.x = pump->balloonX + oldOffset.x;
                    pos.y = pump->balloonY - oldOffset.y;
                    pos.z = pump->balloonZ + oldOffset.z;
                    balloonBurst_HoseCalc(55.0f, pos, 6, rate, joint);
                }
                if (hitNo == -1) {
                    break;
                }
                pump->hitBalloon = hitNo;
                if (hitNo < pumpNo) {
                    pump->hitFlags |= 4;
                    balloonBurst_Pumps[hitNo].hitFlags |= 8;
                } else {
                    pump->hitFlags |= 8;
                    balloonBurst_Pumps[hitNo].hitFlags |= 4;
                }
                pump->hitNum++;
                if (pump->hitFlags & 8) {
                    pump->balloonFloatSpeed = fabsf(pump->balloonFloatSpeed);
                }
                if (pump->hitFlags & 4) {
                    pump->balloonFloatSpeed = -fabs(pump->balloonFloatSpeed);
                }
                if (balloonBurst_Pumps[hitNo].hitFlags & 8) {
                    balloonBurst_Pumps[hitNo].balloonFloatSpeed = fabsf(balloonBurst_Pumps[hitNo].balloonFloatSpeed);
                }
                if (balloonBurst_Pumps[hitNo].hitFlags & 4) {
                    balloonBurst_Pumps[hitNo].balloonFloatSpeed = -fabs(balloonBurst_Pumps[hitNo].balloonFloatSpeed);
                }
                angle += pump->balloonFloatSpeed;
                if (angle >= 360.0f) {
                    angle -= 360.0f;
                }
                if (angle < 0.0f) {
                    angle += 360.0f;
                }
                balloonBurst_FloatPosGet(angle, &offset);
            } else {
                hitNo = -1;
            }
            if (hitNo == -1) {
                goto end;
            }
        }
    } else {
        joint[0] = *(Vec3f *) &pump->hoseX;
        pos.x = pump->balloonX;
        pos.y = pump->balloonY;
        pos.z = pump->balloonZ;
        balloonBurst_HoseCalc(55.0f, pos, 6, rate, joint);
    }
end:
    for (i = 2; i < 6; i++) {
        Hu3DModelPosSet(((BalloonBurst_Seg *) pump)[i].modelNo, joint[i - 1].x, joint[i - 1].y, joint[i - 1].z);
        ((BalloonBurst_Seg *) pump)[i].pos.x = joint[i].x;
        ((BalloonBurst_Seg *) pump)[i].pos.y = joint[i].y;
        ((BalloonBurst_Seg *) pump)[i].pos.z = joint[i].z;
    }
    pump->balloonNowX = joint[5].x;
    pump->balloonNowY = joint[5].y;
    pump->balloonNowZ = joint[5].z + 50.0f;
    Hu3DModelPosSet(pump->balloonModel, joint[5].x, joint[5].y, joint[5].z + 50.0f);
    Hu3DModelPosSet(pump->balloonShadow, joint[5].x, 1.0f, joint[5].z + 50.0f);
}

// Calculates the joints of the hose between the pump and the balloon.
void balloonBurst_HoseCalc(f32 length, Vec3f goal, s16 num, f32 rate, Vec3f *joints) {
    f32 dx;
    f32 dy;
    f32 stepY;
    f32 dist;
    s16 i;

    dy = (goal.y - joints->y) / num;
    dx = (joints->x - goal.x) / num;
    for (i = 1; i < num; i++) {
        stepY = dy * rate * i;
        dist = kmc_sqrtf(dx * dx + stepY * stepY + length * length);
        joints[i].x = dx / dist * length + joints[i - 1].x;
        joints[i].y = stepY / dist * length + joints[i - 1].y;
        joints[i].z = joints[i - 1].z - length / dist * length;
    }
}

// Changes the face of a balloon.
void balloonBurst_BalloonFaceSet(s16 modelId, s32 faceNo) {
    HmfModelData[modelId].hmf->dispList = balloonBurst_FaceDls[(s16) faceNo];
}

// The start of the game: fade in, music and start message.
void balloonBurst_StartMain(s32 obj) {
    switch (balloonBurst_StartStep) {
    case 0:
        if (WipeStatGet() == 0) {
            balloonBurst_StartStep = 1;
            PlayMusic(0x26);
            return;
        }
        return;
    case 1:
        balloonBurst_StartStep = 2;
        GMesCreate(0);
        return;
    case 2:
        if (GMesStatAllGet() == 0) {
            balloonBurst_GameStep = 1;
            omDelObj((void *) obj);
            GMesCreate(8, balloonBurst_TimeLeft, 0xA0, 0x20);
        }
        break;
    }
}

// The end of the game: the balloon bursts, the camera goes to the winner, messages and fade out.
void balloonBurst_EndMain(omObjData *obj) {
    Vec2f pos2;
    Vec pos;
    PumpData *pump;
    f32 *data;
    f32 angle;
    s32 i;
    s32 j;
    s16 no;

    if ((omPauseChk()) + omAllPauseF == 0 || balloonBurst_EndStep == 2) {
        switch (balloonBurst_EndStep) {
        case 0:
            if (--balloonBurst_BurstWaitTimer == 0) {
                balloonBurst_EndStep = 1;
            }
            break;
        case 1:
            balloonBurst_BurstModelSet(balloonBurst_Winner);
            pump = &balloonBurst_Pumps[balloonBurst_Winner];
            Hu3DExplodeSpinAngle = 0.0f;
            pump->burstSpeed = 0.2f;
            pump->burstSpread = 1.0f;
            pump->burstShrink = 0.0f;
            pos.x = balloonBurst_Pumps[balloonBurst_Winner].balloonNowX;
            pos.y = balloonBurst_Pumps[balloonBurst_Winner].balloonNowY;
            pos.z = balloonBurst_Pumps[balloonBurst_Winner].balloonNowZ;
            Convert3DTo2D(0, &pos, &pos2);
            for (i = 0; i < 9; i++) {
                balloonBurst_BurstSprs[i].sprite = InitEspriteSlot(balloonBurst_BurstSprGroup, 1, 0);
                ShowBasicSprite(balloonBurst_BurstSprs[i].sprite);
                balloonBurst_BurstSprs[i].x = pos2.x;
                balloonBurst_BurstSprs[i].y = pos2.y;
                if (i != 0) {
                    balloonBurst_BurstSprs[i].x = cosdf(balloonBurst_BurstSprs[i].angle) * 16.0f + balloonBurst_BurstSprs[i].x;
                    balloonBurst_BurstSprs[i].y = sindf(balloonBurst_BurstSprs[i].angle) * 16.0f + balloonBurst_BurstSprs[i].y;
                }
                balloonBurst_BurstSprs[i].speedX = cosdf(balloonBurst_BurstSprs[i].angle) * balloonBurst_BurstSprs[i].speed;
                balloonBurst_BurstSprs[i].speedY = sindf(balloonBurst_BurstSprs[i].angle) * balloonBurst_BurstSprs[i].speed;
                espColorSet(balloonBurst_BurstSprs[i].sprite, 0xF5, 0xF5, 0xFF);
            }
            PlaySound(0x26D);
            for (i = 0; i < 4; i++) {
                if (i == balloonBurst_Winner) {
                    omVibrate(i, 10, 0, 10);
                } else {
                    omVibrate(i, 2, 2, 20);
                }
            }
            balloonBurst_EndStep = 2;
            HuAudSeqFadeOut(0x28);
            break;
        case 2:
            pump = &balloonBurst_Pumps[balloonBurst_Winner];
            if ((omPauseChk()) + omAllPauseF != 0) {
                Hu3DModelExplodeSet(pump->burstModel, pump->burstShrink, pump->burstSpread, 1);
                break;
            }
            for (i = 0; i < 9; i++) {
                espImageSet(balloonBurst_BurstSprs[i].sprite, balloonBurst_BurstSprs[i].frame);
                SetBasicSpriteSize(balloonBurst_BurstSprs[i].sprite, (s16) balloonBurst_BurstSprs[i].scaleX, (s16) balloonBurst_BurstSprs[i].scaleY);
                SetBasicSpritePos(balloonBurst_BurstSprs[i].sprite, balloonBurst_BurstSprs[i].x, balloonBurst_BurstSprs[i].y);
                espTPLvlSet(balloonBurst_BurstSprs[i].sprite, balloonBurst_BurstSprs[i].alpha);
                if (balloonBurst_BurstSprs[i].frame <= 7.0f) {
                    balloonBurst_BurstSprs[i].scaleX += balloonBurst_BurstSprs[i].scaleSpeedX;
                    balloonBurst_BurstSprs[i].scaleY += balloonBurst_BurstSprs[i].scaleSpeedY;
                } else if (i == 0 && balloonBurst_BurstSprs[0].isPumpHidden == 0) {
                    for (j = 0; j < 4; j++) {
                        balloonBurst_PumpHide(j);
                    }
                    balloonBurst_IsPumpHidden = 1;
                    for (j = 0; j < 4; j++) {
                        no = (j == balloonBurst_Winner) ? 15 : 47;
                        Hu3DMotionCopy(balloonBurst_PlayerObjs[j]->model[0], balloonBurst_PlayerObjs[j]->motion[no]);
                        Hu3DMotionAttrChange(balloonBurst_PlayerObjs[j]->model[0], 2, 2);
                        if (j == balloonBurst_Winner) {
                            Hu3DMotionAttrChange(balloonBurst_PlayerObjs[j]->model[0], 1, 1);
                        }
                    }
                    balloonBurst_BurstSprs[i].isPumpHidden = 1;
                }
                balloonBurst_BurstSprs[i].x += balloonBurst_BurstSprs[i].speedX;
                balloonBurst_BurstSprs[i].y += balloonBurst_BurstSprs[i].speedY;
                balloonBurst_BurstSprs[i].frame = 11.0f / balloonBurst_BurstSprs[i].time + balloonBurst_BurstSprs[i].frame;
                if (balloonBurst_BurstSprs[i].frame >= 11.0f) {
                    balloonBurst_BurstSprs[i].frame = 11.0f;
                    balloonBurst_BurstSprs[i].alpha -= 4;
                    if (balloonBurst_BurstSprs[i].alpha < 0) {
                        balloonBurst_BurstSprs[i].alpha = 0;
                    }
                }
            }
            Hu3DExplodeSpinAngle += 24.0f;
            if (Hu3DExplodeSpinAngle >= 360.0f) {
                Hu3DExplodeSpinAngle -= 360.0f;
            }
            if (pump->burstShrink <= 1.0f) {
                pump->burstShrink += 0.1f;
                pump->burstSpeed -= 0.002f;
                pump->burstSpread += pump->burstSpeed;
                Hu3DModelExplodeSet(pump->burstModel, pump->burstShrink, pump->burstSpread, 2);
                pump->unk_474 += 0.1f;
                if (balloonBurst_IsPumpHidden == 0) {
                    angle = pump->balloonAir - pump->burstShrink * 150.0f;
                    if (angle < 0.0f) {
                        angle = 0.0f;
                    }
                    balloonBurst_BalloonUpdate(balloonBurst_Winner, sindf(angle) * 300.0f / 90.0f);
                }
            } else {
                balloonBurst_EndStep = 4;
            }
            break;
        case 4:
            if (balloonBurst_BurstEndTimer == 1) {
                Hu3DModelKill(balloonBurst_Pumps[balloonBurst_Winner].burstModel);
                for (i = 0; i < 9; i++) {
                    espDispOff(balloonBurst_BurstSprs[i].sprite);
                }
                for (i = 0; i < 5; i++) {
                    Hu3DModelKill(balloonBurst_FaceModels[i]);
                }
            }
            if (--balloonBurst_BurstEndTimer == 0) {
                balloonBurst_EndStep = 3;
            }
            break;
        case 3:
            balloonBurst_CameraRotStart = CRot.x;
            balloonBurst_CameraRotDiff = 359.0f - CRot.x;
            balloonBurst_CameraCurve = 90.0f;
            balloonBurst_CameraGoalX = balloonBurst_Pumps[balloonBurst_Winner].posX;
            balloonBurst_CameraSpeedX = (balloonBurst_CameraGoalX + Center.x) / 15.0f;
            balloonBurst_CameraGoalY = balloonBurst_Pumps[balloonBurst_Winner].posY + 50.0f;
            balloonBurst_CameraSpeedY = 3.3333333f;
            balloonBurst_CameraGoalZ = balloonBurst_Pumps[balloonBurst_Winner].posZ - 2302.5f;
            balloonBurst_CameraSpeedZ = (balloonBurst_CameraGoalZ - Center.z) / 15.0f;
            balloonBurst_CameraUnusedSpeed = 17.0f;
            balloonBurst_CameraUnusedAngle = 0.0f;
            balloonBurst_EndStep = 5;
            break;
        case 5:
            CRot.x = kmc_sqrtf(8100.0f - balloonBurst_CameraCurve * balloonBurst_CameraCurve) * 0.011111111f * balloonBurst_CameraRotDiff + balloonBurst_CameraRotStart;
            if (balloonBurst_CameraCurve > 0.0f) {
                balloonBurst_CameraCurve -= 6.0f;
            } else {
                balloonBurst_CameraCurve = 0.0f;
            }
            if (Center.x != balloonBurst_CameraGoalX) {
                Center.x += balloonBurst_CameraSpeedX;
                if (balloonBurst_CameraSpeedX < 0.0f) {
                    if (Center.x < balloonBurst_CameraGoalX) {
                        Center.x = balloonBurst_CameraGoalX;
                    }
                } else if (Center.x > balloonBurst_CameraGoalX) {
                    Center.x = balloonBurst_CameraGoalX;
                }
            }
            if (Center.y != balloonBurst_CameraGoalY) {
                Center.y += balloonBurst_CameraSpeedY;
                if (balloonBurst_CameraSpeedY < 0.0f) {
                    if (Center.y < balloonBurst_CameraGoalY) {
                        Center.y = balloonBurst_CameraGoalY;
                    }
                } else if (Center.y > balloonBurst_CameraGoalY) {
                    Center.y = balloonBurst_CameraGoalY;
                }
            }
            if (Center.z != balloonBurst_CameraGoalZ) {
                Center.z += balloonBurst_CameraSpeedZ;
                if (balloonBurst_CameraSpeedZ < 0.0f) {
                    if (Center.z < balloonBurst_CameraGoalZ) {
                        Center.z = balloonBurst_CameraGoalZ;
                    }
                } else if (Center.z > balloonBurst_CameraGoalZ) {
                    Center.z = balloonBurst_CameraGoalZ;
                }
            }
            balloonBurst_CameraUnusedAngle += balloonBurst_CameraUnusedSpeed;
            if (Center.x == balloonBurst_CameraGoalX && Center.z == balloonBurst_CameraGoalZ && CRot.x == 359.0f) {
                balloonBurst_EndStep = 7;
                balloonBurst_CameraBounceNum = 5;
                balloonBurst_CameraBounceMin = Center.z + -52.5f;
                balloonBurst_CameraBounceMax = Center.z + 200.0f;
                balloonBurst_CameraBounceEnd = Center.z + 75.0f;
                balloonBurst_CameraBounceSpeed = (balloonBurst_CameraBounceMax - balloonBurst_CameraBounceMin) / 2.0f;
            }
            break;
        case 6:
            balloonBurst_EndStep = 7;
            balloonBurst_CameraBounceNum = 5;
            balloonBurst_CameraBounceMin = Center.z + -52.5f;
            balloonBurst_CameraBounceMax = Center.z + 200.0f;
            balloonBurst_CameraBounceEnd = Center.z + 75.0f;
            balloonBurst_CameraBounceSpeed = (balloonBurst_CameraBounceMax - balloonBurst_CameraBounceMin) / 2.0f;
            PlayMusic(0x33);
            HuAudSeqMasterVolSet(0x7F);
            break;
        case 7:
            if (balloonBurst_CameraBounceSpeed < 0.0f) {
                Center.z += balloonBurst_CameraBounceSpeed;
                if (Center.z <= balloonBurst_CameraBounceMin) {
                    balloonBurst_CameraBounceSpeed = -balloonBurst_CameraBounceSpeed;
                    Center.z = balloonBurst_CameraBounceMin;
                    balloonBurst_CameraBounceNum--;
                }
                if (balloonBurst_CameraBounceNum == 0 && Center.z <= balloonBurst_CameraBounceEnd) {
                    Center.z = balloonBurst_CameraBounceEnd;
                    balloonBurst_EndStep = 8;
                }
            } else {
                Center.z += balloonBurst_CameraBounceSpeed;
                if (Center.z >= balloonBurst_CameraBounceMax) {
                    balloonBurst_CameraBounceSpeed = -balloonBurst_CameraBounceSpeed;
                    Center.z = balloonBurst_CameraBounceMax;
                    balloonBurst_CameraBounceNum--;
                }
                if (balloonBurst_CameraBounceNum == 0 && Center.z >= balloonBurst_CameraBounceEnd) {
                    Center.z = balloonBurst_CameraBounceEnd;
                    balloonBurst_EndStep = 8;
                }
            }
            break;
        case 8:
            GMesCreate(2);
            GMesTimerEnd();
            if (balloonBurst_IsIsland == 0) {
                balloonBurst_EndStep = 9;
            } else {
                balloonBurst_EndStep = 17;
            }
            break;
        case 9:
            if (GMesStatAllGet() & 2) {
                Hu3DMotionAttrChange(balloonBurst_PlayerObjs[balloonBurst_Winner]->model[0], 3, 0);
                balloonBurst_ResultTimer = 36;
                PlayMusic(0x33);
                balloonBurst_EndStep = 10;
            }
            break;
        case 10:
            if (--balloonBurst_ResultTimer == 0) {
                if (balloonBurst_IsWinMesOff == 0) {
                    GMesCreate(4, GwPlayer[balloonBurst_Winner].character);
                }
                balloonBurst_EndStep = 14;
                balloonBurst_ResultTimer = 72;
                CharFXPlayPlayer(0x451, balloonBurst_Winner);
            }
            break;
        case 11:
            if (balloonBurst_IsIsland == 0) {
                GMesCreate(0x10);
                balloonBurst_EndStep = 12;
            } else {
                GMesCreate(2);
                GMesTimerEnd();
                balloonBurst_EndStep = 17;
            }
            break;
        case 12:
            if (GMesStatAllGet() & 2) {
                for (i = 0; i < 4; i++) {
                    data = balloonBurst_PlayerObjs[i]->data;
                    Hu3DMotionCopy(balloonBurst_PlayerObjs[i]->model[0], balloonBurst_PlayerObjs[i]->motion[46]);
                    HmfModelData[balloonBurst_PlayerObjs[i]->model[0]].motionTime = data[3];
                    Hu3DMotionShiftSet(balloonBurst_PlayerObjs[i]->model[0], Hu3DModelMotionGet(balloonBurst_PlayerObjs[i]->motion[39]), 0, 30, 2);
                }
                PlayMusic(0x34);
                balloonBurst_ResultTimer = 18;
                balloonBurst_EndStep = 13;
            }
            break;
        case 13:
            if (--balloonBurst_ResultTimer == 0) {
                if (balloonBurst_IsIsland == 0) {
                    GMesCreate(0x11);
                    balloonBurst_ResultTimer = 77;
                    balloonBurst_EndStep = 14;
                } else {
                    balloonBurst_EndStep = 17;
                }
            }
            break;
        case 14:
            if (--balloonBurst_ResultTimer == 0) {
                balloonBurst_EndStep = 15;
            }
            break;
        case 15:
            InitFadeOut(0, 0x14);
            balloonBurst_EndStep = 16;
            break;
        case 16:
            if (WipeStatGet() == 0) {
                HuAudSeqFadeOut(0x28);
                omDelObj(obj);
                omOvlReturnEx(1);
            }
            break;
        case 17:
            if (GMesWait() != 1) {
                balloonBurst_EndStep = 15;
            }
            break;
        }
    }
}

// Shows the model that breaks into pieces in place of the balloon.
void balloonBurst_BurstModelSet(u16 pumpNo) {
    s32 no;
    u16 modelId;
    u16 modelId2;
    HmfModel *model;

    no = pumpNo;
    modelId = balloonBurst_Pumps[no].balloonModel;
    modelId2 = balloonBurst_Pumps[no].burstModel;
    model = &HmfModelData[modelId];
    Hu3DModelAttrChange(modelId, 4, 4);
    Hu3DModelPosSet(modelId2, model->posX, model->posY, model->posZ);
    Hu3DModelRotSet(modelId2, model->rotX, model->rotY, model->rotZ);
    Hu3DModelScaleSet(modelId2, model->scaleX, model->scaleY, model->scaleZ);
    HmfModelData[modelId2].motionTime = model->motionTime;
    Hu3DModelAttrChange(modelId2, 4, 0);
    Hu3DModelScaleSet(modelId2, 1.5f, 1.5f, 1.5f);
}

// Place of a floating balloon, on a path like an eight.
void balloonBurst_FloatPosGet(f32 angle, Vec3f *offset) {
    f32 angle2;

    angle2 = 2.0f * angle;
    if (angle2 >= 360.0f) {
        angle2 -= 360.0f;
    }
    offset->x = sindf(angle) * 160.0f;
    offset->z = cosdf(angle) * 160.0f;
    offset->y = sindf(angle2) * 50.0f;
}

// Presses the buttons of a computer player: some strokes up, a wait, some strokes down.
void balloonBurst_ComMain(omObjData *obj, s16 *btn, s16 *btnTrg) {
    PumpPlayer *work;
    u16 flags;

    work = obj->data;
    *btn = 0;
    *btnTrg = 0;
    if (work->comNum == 0) {
        work->comNum = work->comNumMin + ((rand8()) % work->comNumRange);
    }
    flags = work->comFlags;
    if (flags & 4) {
        if (work->comWaitTimer == 0) {
            work->comFlags = flags & 0xFFFB;
            return;
        }
        work->comWaitTimer--;
        return;
    }
    if ((work->comCount < work->comNum) && !(work->comFlags & 1)) {
        *btn = *btn | 0x2000;
        work->comFlags |= 2;
        work->comCount++;
    } else if ((work->comCount == work->comNum) && (work->comFlags & 2)) {
        work->comFlags = (work->comFlags & 0xFFFD) | 1;
        if (work->comWaitRange >= 2) {
            work->comWaitTimer = (rand8()) % work->comWaitRange;
            work->comFlags |= 4;
        }
    } else if ((work->comCount == 0) && (work->comFlags & 1)) {
        work->comFlags &= 0xFFFE;
        work->comNum = work->comNumMin + ((rand8()) % work->comNumRange);
        if (work->comWaitRange >= 2) {
            work->comWaitTimer = (rand8()) % work->comWaitRange;
            work->comFlags |= 4;
        }
    } else if ((work->comCount != 0) && (work->comFlags & 1)) {
        *btn = *btn | 0x8000;
        work->comCount--;
    }
}
