// Limbo Dance: the player dances under limbo bars to the goal. Every press of A is a step that also bends the player
// further back. This file has the main functions, the player and the bars.

#include "common.h"

u32 limboDance_RandSeed = 0x19971204;
s16 limboDance_OpeningState = 0;
s16 limboDance_OpeningTime = 0;
s16 limboDance_FogStart = 930;
s16 limboDance_FogEnd = 970;
u16 limboDance_PlayState = 0;
s16 limboDance_ResultState = 0;
s16 limboDance_ResultTime = 0;
s16 limboDance_ZoomF = 0;
s16 limboDance_ZoomTime = 0;
s16 limboDance_IslandResultState = 0;
u16 limboDance_BarHitF = 0;
// The next motion must be started.
u16 limboDance_MotionStartF = 0;
// 0 = dances, 1 to 3 = goes back to standing, 4 and 5 = starts to dance.
u16 limboDance_StandState = 3;
// Place in PlayerWork.danceF.
u16 limboDance_DanceNo = 0;
// Place in PlayerWork.step.
s16 limboDance_StepNo = 0;
s16 limboDance_StepInitF = 1;
// A computer player makes a step only at this place, so once in ten frames.
s16 limboDance_ComStepNo = 9;
f32 limboDance_PlayerXOld = 0.0f;
f32 limboDance_BendOld = 0.0f;
// Display list of this frame, 0 to 2.
s32 limboDance_BufNo = 0;
f32 limboDance_ScrollX = 0.0f;
f32 limboDance_FlameSwing = 8.0f;
f32 limboDance_FlameAngle = 0.0f;

Vtx limboDance_GlowVtx[] = {
    { { { -8, 8, 0 }, 0, { 0, 0 }, { 255, 255, 255, 255 } } },
    { { { -8, 0, 0 }, 0, { 0, 512 }, { 255, 255, 255, 255 } } },
    { { { 8, 0, 0 }, 0, { 1024, 512 }, { 255, 255, 255, 255 } } },
    { { { 8, 8, 0 }, 0, { 1024, 0 }, { 255, 255, 255, 255 } } }
};

s32 limboDance_StageFileNo[] = { 0, 1, 2, 3, -1, -1, 10, 11 };
s16 limboDance_FilterTbl[] = { 0, 12288, 8192, 0 };

Vtx limboDance_FlameVtx[] = {
    { { { -20, 64, 0 }, 0, { 0, 0 }, { 255, 255, 255, 0 } } },
    { { { 20, 64, 0 }, 0, { 2048, 0 }, { 255, 255, 255, 0 } } },
    { { { 16, 0, 0 }, 0, { 2048, 4096 }, { 255, 255, 255, 16 } } },
    { { { -16, 0, 0 }, 0, { 0, 4096 }, { 255, 255, 255, 16 } } },
    { { { 0, 16, 0 }, 0, { 1024, 3072 }, { 255, 255, 255, 200 } } },
    { { { -16, 24, 8 }, 0, { 0, 0 }, { 0, 0, 0, 255 } } },
    { { { 16, 24, 8 }, 0, { 4096, 0 }, { 0, 0, 0, 255 } } },
    { { { 16, 8, 8 }, 0, { 4096, 2048 }, { 0, 0, 0, 255 } } },
    { { { -16, 8, 8 }, 0, { 0, 2048 }, { 0, 0, 0, 255 } } }
};

void limboDance_CameraPlaySet(void);
void limboDance_ExitReqCheck(omObjData *obj);

extern u16 MgObjNum;
// 0 = waits, 2 = game, 3 = falls over, 4 = lies on the ground, 6 = in the goal, 7 = jumps into the goal, 8 = lose
// motion, 9 = win motion, 10 = time over. 5 (gets up) is never set.
extern s16 limboDance_PlayerState;
extern u32 limboDance_PlayerTime;
extern u32 limboDance_TimeLeft;
extern s16 limboDance_ComLevel;
extern s16 limboDance_FinishF;
extern s16 limboDance_WinF;
extern s16 limboDance_BarTouchF;
extern s16 limboDance_ResultMotionF;
// Played for Minigame Island.
extern s16 limboDance_IslandF;
extern omObjData *limboDance_MainObj;
void limboDance_MainInit(omObjData *obj);
void limboDance_CameraOpeningSet(void);
void limboDance_RandInit(s32 arg0);

// Starts the overlay: sets up the systems and creates the objects.
void limboDance_OvlEntry(void) {
    u8 cameraNo;
    u8 hi;
    u8 lo;
    s32 seed;

    Hu3DAnimInit(50);
    omInitObjMan(50, 0);
    omSysObjInit();
    HmfSprInit(0x40);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    HmfLightColorSet(0, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, -96.0f, 100.0f, 26.0f);
    omCameraInit(1);
    cameraNo = omCameraViewAdd();
    ScissorSet(cameraNo, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cameraNo, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 8000.0f);
    limboDance_CameraOpeningSet();
    hi = rand8();
    lo = rand8();
    seed = hi << 8;
    limboDance_RandInit(lo | seed);
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgObjNum = 0;
    limboDance_PlayerState = 0;
    limboDance_PlayerTime = 0;
    limboDance_TimeLeft = 0;
    limboDance_ComLevel = 0;
    limboDance_WinF = 0;
    limboDance_BarTouchF = 0;
    limboDance_ResultMotionF = 0;
    limboDance_FinishF = 0;
    limboDance_IslandF = 0;
    limboDance_MainObj = omAddObj(32, 0, 0, -1, limboDance_MainInit);
}

void limboDance_OpeningMain(omObjData *arg0);
void limboDance_SeWaitInit(void);
void limboDance_PlayerCreate(void);
void limboDance_BarCreate(void);
void limboDance_StageCreate(void);

void limboDance_MainInit(omObjData *obj) {
    obj->func_ptr = limboDance_OpeningMain;
    limboDance_StageCreate();
    Hu3DFogSet(0xFA, 0x3CA, 0, 0, (u8) 2);
    limboDance_PlayerCreate();
    limboDance_BarCreate();
    limboDance_SeWaitInit();
    if (_CheckFlag(FLAG_ISLAND) != 0) {
        limboDance_IslandF = 1;
    }
}

void limboDance_PlayMain(omObjData *arg0);
void limboDance_CameraOpeningMove(f32 arg0);
void limboDance_SeWaitMain(void);

// The camera moves to the player while the fog goes away.
void limboDance_OpeningMain(omObjData *obj) {
    f32 time;

    switch ((u16) limboDance_OpeningState) {
        case 0:
            Hu3DFogSet(250, 970, 0, 0, 2);
            SetFadeInTypeAndTime(0, 0x10);
            limboDance_OpeningState++;
            break;
        case 1:
            if (WipeStatGet() == 0) {
                limboDance_OpeningState++;
            }
            PlayMusic(0x22);
            break;
        case 2:
            limboDance_OpeningTime++;
            time = (f32) limboDance_OpeningTime / 60.0;
            limboDance_CameraOpeningMove(time);
            limboDance_FogStart = time * 680.0f + 250.0f + sindf(time * 180.0) * 200.0;
            if (limboDance_OpeningTime < 30) {
                limboDance_FogStart += sindf((f32) limboDance_OpeningTime / 30.0 * 180.0) * 100.0f;
            }
            Hu3DFogSet(limboDance_FogStart, limboDance_FogEnd, 0, 0, 2);
            if (limboDance_OpeningTime > 60) {
                limboDance_OpeningState++;
            }
            break;
        case 3:
            obj->func_ptr = limboDance_PlayMain;
            Hu3DFogSet(930, 970, 0, 0, 2);
            limboDance_CameraPlaySet();
            break;
    }
    limboDance_SeWaitMain();
    limboDance_ExitReqCheck(obj);
}

void limboDance_ResultMain(omObjData *arg0);
void limboDance_IslandResultMain(omObjData *arg0);

// Start message and time limit.
void limboDance_PlayMain(omObjData *obj) {
    switch (limboDance_PlayState) {
        case 1:
            if (WipeStatGet() != 0) {
                break;
            }
        case 0:
            limboDance_PlayState++;
            break;
        case 2:
            GMesCreate(0);
            limboDance_PlayState++;
            break;
        case 3:
            if (GMesStatAllGet() == 0) {
                limboDance_PlayerState = 2;
                limboDance_TimeLeft = 929;
                GMesCreate(8, 0xA, 0xA0, 0x20);
                GMesTimerValueSet(limboDance_TimeLeft / 30);
                limboDance_PlayState++;
            }
            break;
        default:
            if (limboDance_TimeLeft >= 29 && limboDance_FinishF == 0) {
                limboDance_TimeLeft--;
            } else {
                if (limboDance_TimeLeft < 29) {
                    limboDance_TimeLeft = 0;
                    HuAudSeqFadeOut(40);
                }
                GMesTimerEnd();
                if (limboDance_IslandF == 0) {
                    obj->func_ptr = limboDance_ResultMain;
                } else {
                    obj->func_ptr = limboDance_IslandResultMain;
                }
            }
            GMesTimerValueSet(limboDance_TimeLeft / 30);
            break;
    }
    limboDance_SeWaitMain();
    limboDance_ExitReqCheck(obj);
}

void limboDance_OvlExit(void);
void limboDance_CameraZoomSet(f32 arg0);

extern s16 limboDance_PlayerNo;
extern s16 limboDance_CharNo;
// Shows the result and fades out.
void limboDance_ResultMain(omObjData *obj) {
    s16 winSe[6] = {0x451, 0x452, 0x453, 0x454, 0x455, 0x456};
    s16 loseSe[6] = {0x44A, 0x44B, 0x44C, 0x44D, 0x44E, 0x44F};
    f32 rate;
    s16 finished;

    if (limboDance_ZoomF != 0) {
        if (limboDance_WinF != 0) {
            rate = (f32) limboDance_ZoomTime / 30.0;
        } else {
            rate = (f32) limboDance_ZoomTime / 45.0;
        }
        if (rate > 1.0) {
            rate = 1.0f;
            limboDance_ZoomF = 0;
        }
        limboDance_CameraZoomSet(rate);
        limboDance_ZoomTime++;
    }
    switch (limboDance_ResultState) {
        case 0:
            if (limboDance_ResultTime == 0) {
                limboDance_ResultTime++;
            } else if (limboDance_ResultTime < 0) {
                limboDance_ResultTime++;
            } else {
                if (limboDance_WinF != 0) {
                    GMesCreate(2);
                    GwPlayer[limboDance_PlayerNo].coins_mg += 10;
                } else {
                    if (limboDance_TimeLeft != 0) {
                        GMesCreate(14);
                    } else {
                        GMesCreate(16);
                    }
                    GwPlayer[limboDance_PlayerNo].coins_mg -= 5;
                }
                limboDance_ResultTime = 0;
                limboDance_ResultState = 1;
            }
            break;
        case 1:
            if (++limboDance_ResultTime >= 0 && GMesStatAllGet() == 2) {
                if (limboDance_WinF != 0) {
                    PlayMusic(51);
                } else {
                    PlayMusic(52);
                }
                limboDance_ZoomF = 1;
                limboDance_ResultTime = 0;
                limboDance_ResultState = 2;
            }
            break;
        case 2:
            if (++limboDance_ResultTime >= 0) {
                limboDance_ResultMotionF = 1;
                limboDance_ResultTime = 0;
                limboDance_ResultState = 3;
            }
            break;
        case 3:
            limboDance_ResultTime++;
            if (limboDance_WinF != 0) {
                finished = limboDance_ResultTime >= 36;
            } else {
                finished = limboDance_ResultTime >= 18;
            }
            if (finished) {
                if (limboDance_WinF != 0) {
                    PlaySound(winSe[limboDance_CharNo]);
                } else {
                    PlaySound(loseSe[limboDance_CharNo]);
                }
                limboDance_ResultTime = 0;
                limboDance_ResultState = 4;
            }
            break;
        case 4:
            limboDance_ResultTime++;
            if (limboDance_WinF != 0) {
                finished = limboDance_ResultTime >= 57;
            } else {
                finished = limboDance_ResultTime >= 72;
            }
            if (finished) {
                if (GMesWait() == 0) {
                    InitFadeOut(0, 20);
                    HuAudSeqFadeOut(40);
                    limboDance_ResultTime = 0;
                    limboDance_ResultState = 5;
                }
            }
            break;
        case 5:
            if (WipeStatGet() == 0) {
                obj->func_ptr = limboDance_OvlExit;
            }
            break;
    }
    limboDance_SeWaitMain();
    limboDance_ExitReqCheck(obj);
}

// The end on Minigame Island: 10 coins for a win, 5 coins less for a loss.
void limboDance_IslandResultMain(omObjData *obj) {
    switch (limboDance_IslandResultState) {
        case 0:
            GMesCreate(2);
            if (limboDance_WinF != 0) {
                GwPlayer[limboDance_PlayerNo].coins_mg += 10;
            } else {
                GwPlayer[limboDance_PlayerNo].coins_mg -= 5;
            }
            limboDance_IslandResultState++;
            break;
        case 1:
            if (GMesStatAllGet() == 2) {
                limboDance_IslandResultState++;
            }
            break;
        case 2:
            if (GMesWait() == 0) {
                InitFadeOut(0, 0x14);
                HuAudFXAllFadeOut(0x28);
                limboDance_IslandResultState++;
            }
            break;
        default:
            if (WipeStatGet() == 0) {
                obj->func_ptr = limboDance_OvlExit;
            }
            break;
    }
    limboDance_SeWaitMain();
    limboDance_ExitReqCheck(obj);
}

void limboDance_StageKill(void);

void limboDance_OvlExit(void) {
    limboDance_StageKill();
    HuAudSeqStop();
    omOvlReturnEx(1);
}

void limboDance_ExitReqCheck(omObjData *obj) {
    if (omSysExitReq == 1) {
        obj->func_ptr = limboDance_OvlExit;
    }
}

void limboDance_CameraPlaySet(void) {
    CRot.x = -10.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 150.0f;
    Center.z = 0.0f;
    CZoom = 900.0f;
}

void limboDance_CameraOpeningSet(void) {
    CRot.x = -3.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 350.0f;
    Center.y = 25.0f;
    Center.z = -1050.0f;
    CZoom = 900.0f;
}

// From the place of CameraOpeningSet to the place of CameraPlaySet.
void limboDance_CameraOpeningMove(f32 rate) {
    f32 rot;
    f32 t;
    f64 t64;
    f64 zero;

    t = rate;
    if ((f64) t > 1.0) {
        t = 1.0f;
    }
    t64 = (f64) t;
    CRot.x = (f32) ((t64 * -7.0) + -3.0);
    zero = t64 * 0.0;
    rot = (f32) (zero + 0.0);
    CRot.y = rot;
    CRot.z = rot;
    Center.x = (f32) ((t64 * -350.0) + 350.0);
    Center.y = (f32) ((t64 * 125.0) + 25.0);
    Center.z = (f32) ((t64 * 1050.0) + -1050.0);
    CZoom = (f32) (zero + 900.0);
}

void limboDance_CameraZoomSet(f32 rate) {
    f64 rate64;
    f64 fogMove;

    rate64 = (f64) rate;
    CZoom = (f32) ((rate64 * -300.0) + 900.0);
    fogMove = rate64 * 15.0;
    Hu3DFogSet((s32) (s16) (s32) (930.0 - fogMove), (s32) (s16) (s32) (970.0 - fogMove), 0, 0, (u8) 2);
}

typedef struct { s16 seNo; s16 time; } SeWait;
extern SeWait limboDance_SeWaitTbl[];

void limboDance_SeWaitInit(void) {
    s16 i;

    for (i = 0; i < 10; i++) {
        limboDance_SeWaitTbl[i].seNo = -1;
        limboDance_SeWaitTbl[i].time = 0;
    }
}

// Plays a sound a few frames later.
void limboDance_SeWaitSet(s16 seNo, s16 time) {
    s16 i;

    for (i = 0; i < 10; i++) {
        if (limboDance_SeWaitTbl[i].seNo == -1) {
            limboDance_SeWaitTbl[i].seNo = seNo;
            limboDance_SeWaitTbl[i].time = time;
            return;
        }
    }
}

// Plays the sounds whose waiting time is over.
void limboDance_SeWaitMain(void) {
    s16 i;

    for (i = 0; i < 10; i++) {
        if (limboDance_SeWaitTbl[i].seNo != -1) {
            limboDance_SeWaitTbl[i].time = limboDance_SeWaitTbl[i].time - 1;
            if (limboDance_SeWaitTbl[i].time <= 0) {
                PlaySound(limboDance_SeWaitTbl[i].seNo);
                limboDance_SeWaitTbl[i].seNo = -1;
                limboDance_SeWaitTbl[i].time = 0;
            }
        }
    }
}

// Random number from 0 to range - 1, or any 16-bit number if range is 0.
u16 limboDance_RandGet(u16 range) {
    limboDance_RandSeed = (limboDance_RandSeed * 0x19971204 + 0x19760831) >> 16;
    if (range == 0) {
        return limboDance_RandSeed;
    }
    return limboDance_RandSeed % range;
}

void limboDance_RandInit(s32 seed) {
    s32 value;

    value = seed & 0xFFFF;
    limboDance_RandSeed = value + (value * limboDance_RandSeed);
}

double fmod(double x, double y);

// Angle to add to current so that it turns to target the short way, at most speed.
f32 limboDance_AngleStepGet(f32 target, f32 current, f32 speed) {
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

typedef struct { char pad_00[4]; s16 motion[21][2]; } MotionTblWork;
// comSkill: a higher number means that the computer bends less than needed more often.
typedef struct { s16 initF; s16 padNo; char pad_04[0x1C]; f32 bend; s16 comSkill; s16 comErrorF; u16 comErrorDir; char pad_2A[2]; f32 jumpSpeed; s16 step[10]; s16 danceF[10]; } PlayerInputWork;
typedef struct { s16 initF; s16 padNo; char pad_04[0x10]; char idleMotion[0x44]; } PlayerInitWork;
extern PlayerInitWork limboDance_PlayerTbl[];
s16 MotionModelRead(s32 arg0);
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);

void limboDance_MotionRead(omObjData *obj, u16 no, s32 fileNo) {
    MotionTblWork *work = &limboDance_PlayerTbl[obj->work[0]];

    obj->motion[no] = MotionModelRead(fileNo);
    work->motion[no][0] = Hu3DModelMotionGet(obj->motion[no]);
    work->motion[no][1] = Hu3DModelMotionMaxTimeGet(obj->motion[no]);
}

typedef struct { s16 no; s16 maxTime; } MotionData;

// dir below 0 = plays backwards.
void limboDance_MotionSet(s16 modelNo, MotionData *motion, s16 dir) {
    HmfModelData[modelNo].motionNo = motion->no;
    HmfModelData[modelNo].motionSpeed = 1.0f;
    if (dir >= 0) {
        HmfModelData[modelNo].motionAttr = 0;
        HmfModelData[modelNo].motionTime = 0;
        HmfModelData[modelNo].motionStart = motion->maxTime;
    } else {
        HmfModelData[modelNo].motionAttr = 4;
        HmfModelData[modelNo].motionTime = motion->maxTime;
        HmfModelData[modelNo].motionStart = 0;
    }
}

void limboDance_PlayerInit(omObjData *arg0);

// Creates the objects of the players.
void limboDance_PlayerCreate(void) {
    omObjData *obj;
    s16 i;
    s32 player;

    MgPlayerObjs[MgPlayerNum] = obj = omAddObj(1, 0xA, 0xA, -1, limboDance_PlayerInit);
    obj->work[0] = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    switch (i) {
        case 0:
            player = 0;
            break;
        case 1:
            player = 1;
            break;
        case 2:
            player = 2;
            break;
        case 3:
            player = 3;
            break;
        default:
            player = 0;
            break;
    }
    switch (GwPlayer[player].cpu_difficulty) {
        case 0:
            limboDance_ComLevel = 0;
            break;
        case 1:
            limboDance_ComLevel = 1;
            break;
        case 2:
            limboDance_ComLevel = 2;
            break;
        case 3:
            limboDance_ComLevel = 3;
            break;
        default:
            limboDance_ComLevel = 1;
            break;
    }
    limboDance_CharNo = GwPlayer[player].character;
    MgPlayerNum++;
}

void limboDance_PlayerMain(omObjData *arg0);
void limboDance_PlayerWorkInit(omObjData *arg0);

// Loads the character with the motions and sets the start values.
void limboDance_PlayerInit(omObjData *obj) {
    s16 winMot[2] = { 0xF, 0x38 };
    s16 loseMot[2] = { 0x10, 0x3C };
    PlayerInitWork *work;
    u16 i;
    u16 player;
    s32 dir;

    obj->func_ptr = limboDance_PlayerMain;
    work = &limboDance_PlayerTbl[obj->work[0]];
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    switch (i) {
    case 0:
        player = 0;
        break;
    case 1:
        player = 1;
        break;
    case 2:
        player = 2;
        break;
    case 3:
        player = 3;
        break;
    default:
        player = 0;
        break;
    }
    limboDance_PlayerNo = player;
    dir = CharFileNoTbl[(u8) GwPlayer[player].character].motionDir;
    obj->model[0] = LoadFormFile(dir | 0x9E, 0x299);
    obj->model[1] = LoadFormFile(6, 0x299);
    obj->model[3] = LoadFormFile(0x19, 0x2BD);
    obj->model[4] = LoadFormFile(0x1A, 0x2BD);
    obj->model[6] = LoadFormFile(0x1B, 0x2BD);
    obj->model[5] = LoadFormFile(0x1C, 0x2BD);
    obj->model[7] = LoadFormFile(0x1E, 0x2BD);
    obj->model[8] = LoadFormFile(0x1D, 0x2BD);
    limboDance_PlayerWorkInit(obj);
    work->padNo = GwPlayer[player].port;
    if (GwPlayer[player].flags & 1) {
        work->padNo = -1;
    }
    limboDance_MotionRead(obj, 0, dir | 0x6F);
    limboDance_MotionRead(obj, 1, dir | 0x70);
    limboDance_MotionRead(obj, 2, dir | 0x71);
    limboDance_MotionRead(obj, 3, dir | 0x92);
    limboDance_MotionRead(obj, 4, dir);
    limboDance_MotionRead(obj, 5, dir | winMot[limboDance_RandGet(2)]);
    limboDance_MotionRead(obj, 6, dir | loseMot[limboDance_RandGet(2)]);
    limboDance_MotionSet(obj->model[0], work->idleMotion, 1);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->rot.y = 90.0f;
    HmfModelData[obj->model[0]].motionSpeed = 1.0f;
}

// motion: 0 = bend back, 1 = dance, 2 = lie on the ground, 3 = lose balance, 4 = stand, 5 = win, 6 = lose. bend: 0 =
// upright, 60 = falls over. step and danceF are the last ten frames.
typedef struct {
    s16 initF;
    s16 padNo;
    MotionData motion[7];
    f32 bend;
    char pad_24[8];
    f32 jumpSpeed;
    s16 step[10];
    s16 danceF[10];
} PlayerWork;
void MgPlayerEffectPlay(omObjData *obj, u8 index, f32 x, f32 y, f32 z, f32 rotX, f32 rotY);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
s32 limboDance_PlayerStepGet(omObjData *arg0);
s32 limboDance_BarStandCheck(void);
s32 limboDance_GoalCheck(f32 arg0);
s32 limboDance_BarHitCheck(f32 arg0, f32 arg1);

// Runs one player in every frame.
void limboDance_PlayerMain(omObjData *obj) {
    s16 step = 0;
    PlayerWork *work = (PlayerWork *) &limboDance_PlayerTbl[obj->work[0]];
    HmfModel *model = &HmfModelData[obj->model[0]];
    s16 danceF = 0;
    f32 rate;
    s16 i;

    switch (limboDance_PlayerState) {
        case 0:
            model->blendTime = 0;
            if (model->motionTime >= model->motionStart) {
                model->motionTime = 0.0f;
            }
            break;
        case 2:
            if (obj->trans.y == 0.0f && limboDance_WinF == 0 && limboDance_TimeLeft != 0) {
                step = limboDance_PlayerStepGet(obj);
            }
            if (step > 0) {
                MgPlayerEffectPlay(obj, 4, obj->trans.x + 20.0f, 0.0f, obj->trans.z, 0.0f, 0.0f);
                HmfModelData[obj->model[4]].motionSpeed = 2.0f;
            }
            if (work->bend == 0.0) {
                rate = 1.5f;
            } else if (work->bend < 35.0) {
                rate = 1.0f;
            } else if (work->bend < 50.0) {
                rate = 0.8f;
            } else {
                rate = 0.7f;
            }
            switch (step) {
                case 1:
                    work->jumpSpeed = 10.0f;
                    work->bend += rate * 3.0;
                    break;
                case 2:
                    work->jumpSpeed = 10.0f;
                    work->bend += rate * 6.0;
                    break;
                case 3:
                    work->jumpSpeed = 10.0f;
                    work->bend += rate * 10.0;
                    break;
            }
            if (limboDance_BarHitF != 0 && limboDance_WinF == 0) {
                obj->trans.y = work->jumpSpeed = 0.0f;
                work->bend += 20.0;
            } else if (limboDance_TimeLeft == 0 && limboDance_BarTouchF == 0) {
                if (work->bend > 5.0) {
                    work->bend -= 5.0;
                }
                danceF = 0;
                if (limboDance_StandState == 2 || limboDance_StandState == 3) {
                    limboDance_PlayerState = 10;
                }
            }
            if ((s16) limboDance_BarHitCheck(obj->trans.x, work->bend) != 0) {
                limboDance_SeWaitSet(256, 5);
                HuAudFXPlayPlayerChecked(773, 0);
                if (work->padNo != -1) {
                    omVibrate(limboDance_PlayerNo, 20, 0, 20);
                }
                HuAudSeqFadeOut(40);
                limboDance_BarTouchF = 1;
                limboDance_BarHitF = 1;
            }
            if (work->bend < 55.0f) {
                for (i = 0; i < 10; i++) {
                    if (work->step[i] != 0) {
                        danceF = 1;
                    }
                }
                if (limboDance_TimeLeft == 0) {
                    danceF = 0;
                }
                work->danceF[limboDance_DanceNo] = danceF;
                limboDance_DanceNo++;
                if (limboDance_DanceNo >= 10) {
                    limboDance_DanceNo = 0;
                }
                if (limboDance_StandState != 0) {
                    switch (limboDance_StandState) {
                        case 1:
                            limboDance_MotionSet(obj->model[0], &work->motion[1], 1);
                            Hu3DMotionShiftSet(obj->model[0], work->motion[4].no, 0, 5, 0);
                            limboDance_StandState++;
                            break;
                        case 2:
                            if (model->nextMotionNo == -1) {
                                limboDance_MotionSet(obj->model[0], &work->motion[4], 1);
                                limboDance_StandState++;
                            }
                            break;
                        case 3:
                            if (danceF != 0) {
                                limboDance_MotionSet(obj->model[0], &work->motion[4], 1);
                                Hu3DMotionShiftSet(obj->model[0], work->motion[1].no, 0, 5, 0);
                                limboDance_StandState++;
                            }
                            if (model->motionTime >= model->motionStart) {
                                model->motionTime = 0.0f;
                            }
                            break;
                        case 4:
                            if (model->nextMotionNo == -1) {
                                limboDance_StandState++;
                            }
                            break;
                        case 5:
                            limboDance_StandState = 0;
                            limboDance_MotionStartF = 1;
                            break;
                    }
                } else {
                    if (limboDance_MotionStartF == 1 || model->nextMotionNo == -1) {
                        limboDance_MotionSet(obj->model[0], &work->motion[1], 1);
                        Hu3DMotionShiftSet(obj->model[0], work->motion[0].no, 0, 55, 0);
                    }
                    model->blendTime = work->bend;
                    limboDance_MotionStartF = 0;
                    if ((work->bend == 0.0f) & (danceF == 0)) {
                        model->nextMotionNo = -1;
                        limboDance_StandState = 1;
                    }
                }
            } else if (work->bend < 60.0f) {
                model->nextMotionNo = -1;
                if (limboDance_MotionStartF == 0 || model->motionTime >= model->motionStart) {
                    HuAudFXPlayPlayerChecked(775, 0);
                    limboDance_MotionSet(obj->model[0], &work->motion[3], 1);
                }
                limboDance_MotionStartF = 1;
            } else {
                model->nextMotionNo = -1;
                limboDance_MotionSet(obj->model[0], &work->motion[0], 1);
                limboDance_PlayerState = 3;
                limboDance_PlayerTime = 0;
                obj->trans.y = work->jumpSpeed = 0.0f;
            }
            obj->trans.y += work->jumpSpeed;
            if (obj->trans.y > 0.0f) {
                work->jumpSpeed -= 4.0;
                if (limboDance_TimeLeft != 0) {
                    obj->trans.x += 20.0;
                    if ((s16) limboDance_GoalCheck(obj->trans.x) != 0) {
                        limboDance_WinF = 1;
                    }
                } else {
                    obj->trans.y = 0.0f;
                    work->jumpSpeed = 0.0f;
                }
            }
            if (obj->trans.y == 0.0f) {
                if (limboDance_WinF == 0) {
                    if (work->bend > 0.0f) {
                        danceF = 0;
                        for (i = 0; i < 10; i++) {
                            danceF |= work->danceF[i];
                        }
                        if (danceF == 0) {
                            work->bend -= 1.0;
                        } else {
                            work->bend -= 0.5;
                        }
                    }
                    if (work->bend <= 0.0f) {
                        work->bend = 0.0f;
                    }
                } else {
                    if (model->nextMotionNo == -1) {
                        limboDance_MotionSet(obj->model[0], &work->motion[1], 1);
                        Hu3DMotionShiftSet(obj->model[0], work->motion[0].no, 0, 55, 0);
                    }
                    model->blendTime = work->bend;
                    limboDance_PlayerTime = 0;
                    limboDance_PlayerState = 7;
                    HuAudSeqFadeOut(40);
                    work->jumpSpeed = 20.0f;
                }
            } else if (obj->trans.y < 0.0f) {
                obj->trans.y = 0.0f;
                work->jumpSpeed = 0.0f;
            }
            break;
        case 3:
            if (limboDance_PlayerTime == 0) {
                if (limboDance_BarTouchF == 0) {
                    limboDance_SeWaitSet(256, 5);
                    HuAudFXPlayPlayerChecked(774, 0);
                    if (work->padNo != -1) {
                        omVibrate(limboDance_PlayerNo, 10, 0, 10);
                    }
                    HuAudSeqFadeOut(40);
                }
                MgPlayerEffectPlay(obj, 8, obj->trans.x, 0.0f, obj->trans.z, 0.0f, 0.0f);
                limboDance_MotionSet(obj->model[0], &work->motion[0], 1);
                Hu3DMotionShiftSet(obj->model[0], work->motion[2].no, 0, 5, 0);
                limboDance_PlayerTime++;
            } else if (limboDance_PlayerTime >= 6) {
                limboDance_MotionSet(obj->model[0], &work->motion[2], 1);
                limboDance_PlayerState = 4;
                if ((s16) limboDance_BarStandCheck() != 0) {
                    limboDance_FinishF = 1;
                }
            } else {
                limboDance_PlayerTime++;
            }
            break;
        case 4:
            if (model->motionTime >= model->motionStart) {
                model->motionTime = 0.0f;
            }
            break;
        case 5:
            if (limboDance_PlayerTime == 0) {
                Hu3DMotionShiftSet(obj->model[0], work->motion[1].no, 0, 10, 0);
                limboDance_PlayerTime++;
            } else if (limboDance_PlayerTime >= 11) {
                HmfModelData[obj->model[0]].motionSpeed = 0.0f;
                Hu3DMotionShiftSet(obj->model[0], work->motion[0].no, 0, 55, 0);
                limboDance_PlayerState = 2;
                limboDance_BarHitCheck(obj->trans.x, 0.0f);
                work->bend = 0.0f;
            } else {
                limboDance_PlayerTime++;
            }
            break;
        case 6:
            if (limboDance_IslandF == 0) {
                obj->rot.y += limboDance_AngleStepGet(0.0f, obj->rot.y, 10.0f);
            }
            if (limboDance_PlayerTime == 0) {
                limboDance_FinishF = 1;
                if (model->motionTime >= work->motion[4].maxTime) {
                    model->motionTime = 0.0f;
                }
                if (limboDance_ResultMotionF != 0) {
                    Hu3DMotionShiftSet(obj->model[0], work->motion[5].no, 0, 30, 0);
                    limboDance_PlayerTime++;
                }
            } else if (limboDance_PlayerTime == 1 && model->nextMotionNo == -1) {
                limboDance_PlayerTime = 2;
            } else if (limboDance_PlayerTime == 2 && model->nextMotionNo == -1) {
                if (obj->rot.y == 0.0f) {
                    limboDance_PlayerTime = 3;
                }
            } else if (limboDance_PlayerTime == 3) {
                limboDance_PlayerState = 9;
                limboDance_PlayerTime = 0;
            }
            break;
        case 7:
            switch (limboDance_PlayerTime) {
                case 0:
                    obj->trans.y += work->jumpSpeed;
                    work->jumpSpeed -= 4.0;
                    obj->trans.x += 20.0;
                    limboDance_GoalCheck(obj->trans.x);
                    model->blendTime = work->bend;
                    if (obj->trans.y <= 0.0f) {
                        limboDance_PlayerTime = 1;
                    }
                    break;
                case 1:
                    if (model->nextMotionNo == -1) {
                        limboDance_MotionSet(obj->model[0], &work->motion[1], 1);
                        Hu3DMotionShiftSet(obj->model[0], work->motion[0].no, 0, 55, 0);
                    }
                    model->blendTime = work->bend;
                    work->bend -= 3.0;
                    if (work->bend <= 0.0f) {
                        work->bend = 0.0f;
                        limboDance_PlayerTime = 2;
                    }
                    break;
                case 2:
                    model->nextMotionNo = -1;
                    limboDance_MotionSet(obj->model[0], &work->motion[4], 1);
                    obj->trans.y = 0.0f;
                    limboDance_PlayerTime = 0;
                    limboDance_PlayerState = 6;
                    break;
            }
            break;
        case 10:
            if (model->motionTime >= work->motion[4].maxTime) {
                model->motionTime = 0.0f;
            }
            if (limboDance_ResultMotionF != 0) {
                obj->trans.y = 0.0f;
                limboDance_PlayerState = 8;
                Hu3DMotionShiftSet(obj->model[0], work->motion[6].no, 0, 10, 0);
            }
            break;
    }
    Hu3DModelScaleSet(obj->model[4], 0.5f, 0.5f, 0.5f);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, 0.0f);
}

void HuAudFXPitchSet(s16 channel, s16 pitch);
// bend = how far the player must bend back.
typedef struct { s16 activeF; s16 fallState; f32 fallSpeed; f32 poleX; f32 poleY; f32 barX; f32 barY; f32 bend; } LimboBar;
extern LimboBar limboDance_Bar[];
extern s16 limboDance_BarNum;

// Returns the size of the step for this frame, 0 = no step. A computer player looks for bars that are near and bends as
// far as they need, with some errors.
s32 limboDance_PlayerStepGet(omObjData *obj) {
    f32 goal = 0.0f;
    PlayerInputWork *work = &limboDance_PlayerTbl[obj->work[0]];
    s16 step = 0;
    LimboBar *bar;
    s16 input;
    s16 i;
    s16 seNo;
    f32 pitch;

    if (work->padNo != -1) {
        if (limboDance_StepInitF != 0) {
            for (i = 0; i < 10; i++) {
                work->step[i] = 0;
            }
            limboDance_StepInitF = 0;
        } else {
            if (ContBtnTrg[work->padNo] & 0x8000) {
                input = 21;
                step = 2;
            } else {
                input = 0;
                step = 0;
            }
            work->step[limboDance_StepNo] = input;
            limboDance_StepNo++;
            if (limboDance_StepNo >= 10) {
                limboDance_StepNo = 0;
            }
        }
    } else {
        step = -1;
        if (limboDance_StepNo >= limboDance_ComStepNo) {
            bar = limboDance_Bar;
            for (i = 0; i < limboDance_BarNum; i++, bar++) {
                if (bar->activeF != 0 && obj->trans.x - 100.0f < (pitch = bar->poleX) && pitch < obj->trans.x + 500.0) {
                    if (goal < bar->bend) {
                        goal = bar->bend;
                    }
                }
            }
            goal += limboDance_ComLevel * 2 + 5;
            if (goal > 40.0f) {
                if (work->comErrorF != 0) {
                    if (work->comErrorDir & 1) {
                        goal += 10.0;
                    } else {
                        goal -= 10.0;
                    }
                }
                goal += limboDance_RandGet(5) - limboDance_RandGet(15 - work->comSkill);
            } else {
                goal += limboDance_RandGet(15 - work->comSkill);
            }
            if (work->bend < goal) {
                step = 2;
                if (work->bend < 43.0) {
                    step = 3;
                }
            } else {
                step = 0;
                if (work->bend < 43.0) {
                    step = 1;
                }
            }
            if (step == 0 && (limboDance_RandGet(0) & 7)) {
                step = 1;
            }
        }
        work->step[limboDance_StepNo] = step;
        limboDance_StepNo++;
        if (limboDance_StepNo >= 10) {
            limboDance_StepNo = 0;
        }
    }
    if (step > 0) {
        seNo = HuAudFXPlayPlayerChecked(limboDance_CharNo + 767, 0);
        if (seNo != -1) {
            pitch = work->bend / 60.0 * 500.0;
            HuAudFXPitchSet(seNo, pitch);
        }
    }
    return step;
}

// Clears the work of a player and sets the start values.
void limboDance_PlayerWorkInit(omObjData *obj) {
    PlayerInputWork *work = &limboDance_PlayerTbl[obj->work[0]];
    s16 i;

    memset(work, 0, 0x58);
    work->initF = 1;
    work->padNo = -1;
    work->bend = work->jumpSpeed = 0.0f;
    work->comSkill = limboDance_RandGet(10) + 1;
    work->comSkill -= limboDance_ComLevel * 2;
    if (work->comSkill <= 0) {
        work->comSkill = 1;
    }
    switch (limboDance_ComLevel) {
        case 0:
            if (limboDance_RandGet(100) > 25) {
                work->comErrorF = 1;
            } else {
                work->comErrorF = 0;
            }
            break;
        case 1:
            if (limboDance_RandGet(100) > 50) {
                work->comErrorF = 1;
            } else {
                work->comErrorF = 0;
            }
            break;
        case 2:
            if (limboDance_RandGet(100) > 75) {
                work->comErrorF = 1;
            } else {
                work->comErrorF = 0;
            }
            break;
        case 3:
            if (limboDance_RandGet(100) > 100) {
                work->comErrorF = 1;
            } else {
                work->comErrorF = 0;
            }
            break;
    }
    work->comErrorDir = limboDance_RandGet(0);
    for (i = 0; i < 10; i++) {
        work->step[i] = 0;
        work->danceF[i] = 0;
    }
}

// Set, but never read.
extern s32 limboDance_UnusedValue;
extern omObjData *MgFloorObjs[];
void limboDance_BarInit(omObjData *arg0);

void limboDance_BarCreate(void) {
    MgFloorObjs[MgFloorObjNum] = omAddObj(2, 0x1F, 0, -1, limboDance_BarInit);
    MgFloorObjNum += 1;
    limboDance_BarNum = 0;
    limboDance_UnusedValue = 0;
}

void limboDance_BarMain(omObjData *arg0);
void limboDance_BarSet(s16 arg0, s16 (*arg1)[2], s16 *arg2, f32 arg3, s16 arg4);

extern f32 limboDance_GoalX;
// Places the bars in one of two orders, and the goal behind them.
void limboDance_BarInit(omObjData *obj) {
    LimboBar *bar;
    s16 count;
    f32 x;
    u16 i;

    count = 0;
    obj->func_ptr = limboDance_BarMain;
    obj->model[0] = LoadFormFile(0x3D0004, 0xBD);
    obj->model[1] = LoadFormFile(0x3D0007, 0xBD);
    obj->model[2] = LoadFormFile(0x3D0005, 0xBD);
    obj->model[3] = LoadFormFile(0x3D0008, 0xBD);
    obj->model[4] = LoadFormFile(0x3D0006, 0xBD);
    obj->model[5] = LoadFormFile(0x3D0009, 0xBD);
    bar = limboDance_Bar;
    for (i = 0; i < 12; i++, bar++) {
        bar->activeF = 0;
    }
    x = 50.0f;
    if (rand8() & 1) {
        x += 600.0f;
        limboDance_BarSet(count++, (s16 (*)[2]) &obj->model[6], obj->model, x, 20);
        x += 600.0f;
        limboDance_BarSet(count++, (s16 (*)[2]) &obj->model[6], obj->model, x, 35);
        x += 600.0f;
        limboDance_BarSet(count++, (s16 (*)[2]) &obj->model[6], obj->model, x, 20);
        x += 600.0f;
        limboDance_BarSet(count++, (s16 (*)[2]) &obj->model[6], obj->model, x, 35);
        x += 600.0f;
        limboDance_BarSet(count++, (s16 (*)[2]) &obj->model[6], obj->model, x, 50);
        x += 600.0f;
    } else {
        x += 500.0;
        limboDance_BarSet(count++, (s16 (*)[2]) &obj->model[6], obj->model, x, 20);
        x += 400.0;
        limboDance_BarSet(count++, (s16 (*)[2]) &obj->model[6], obj->model, x, 35);
        x += 400.0;
        limboDance_BarSet(count++, (s16 (*)[2]) &obj->model[6], obj->model, x, 35);
        x += 600.0;
        limboDance_BarSet(count++, (s16 (*)[2]) &obj->model[6], obj->model, x, 50);
        x += 600.0;
        limboDance_BarSet(count++, (s16 (*)[2]) &obj->model[6], obj->model, x, 35);
        x += 400.0;
        limboDance_BarSet(count++, (s16 (*)[2]) &obj->model[6], obj->model, x, 50);
        x += 400.0;
        limboDance_BarSet(count++, (s16 (*)[2]) &obj->model[6], obj->model, x, 50);
        x += 600.0;
        limboDance_BarSet(count++, (s16 (*)[2]) &obj->model[6], obj->model, x, 20);
        x += 200.0;
        limboDance_BarSet(count++, (s16 (*)[2]) &obj->model[6], obj->model, x, 50);
        x += 200.0;
        limboDance_BarSet(count++, (s16 (*)[2]) &obj->model[6], obj->model, x, 50);
        x += 200.0;
        limboDance_BarSet(count++, (s16 (*)[2]) &obj->model[6], obj->model, x, 50);
        x += 200.0;
        limboDance_BarSet(count++, (s16 (*)[2]) &obj->model[6], obj->model, x, 50);
        x += 300.0;
    }
    limboDance_GoalX = x;
    obj->model[30] = LoadFormFile(0x3B0004, 0x99);
    Hu3DModelPosSet(obj->model[30], limboDance_GoalX, -40.0f, 0.0f);
    Hu3DModelRotSet(obj->model[30], 0.0f, 270.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[30], 0.65f, 0.65f, 0.65f);
    obj->trans.x = limboDance_Bar[0].poleX;
    obj->trans.y = limboDance_Bar[0].poleY;
    obj->trans.z = 0.0f;
}

// The height depends on the character, because the characters are not equally tall.
void limboDance_BarSet(s16 no, s16 (*model)[2], s16 *srcModel, f32 x, s16 bend) {
    f32 poleYTbl[6][7] = {
        { -80.0f, -70.0f, -60.0f, -55.0f, -40.0f, -40.0f, -35.0f },
        { -105.0f, -85.0f, -75.0f, -65.0f, -55.0f, -45.0f, -30.0f },
        { -100.0f, -90.0f, -70.0f, -60.0f, -50.0f, -40.0f, -30.0f },
        { -100.0f, -90.0f, -60.0f, -45.0f, -30.0f, -30.0f, -30.0f },
        { -95.0f, -80.0f, -70.0f, -60.0f, -50.0f, -35.0f, -30.0f },
        { -100.0f, -75.0f, -55.0f, -40.0f, -30.0f, -30.0f, -30.0f },
    };
    LimboBar *entry = &limboDance_Bar[no];
    s16 row;
    s32 index;

    entry->activeF = 1;
    entry->bend = bend;
    row = 6 - bend / 10;
    entry->poleX = x - 20.0;
    entry->barX = entry->poleX + 20.0;
    entry->poleY = poleYTbl[limboDance_CharNo][row] / 20.0 * 20.0;
    entry->barY = entry->poleY + 200.0;
    if (bend < 21) {
        index = 0;
    } else if (entry->bend <= 40.0f) {
        index = 2;
    } else {
        index = 4;
    }
    model[limboDance_BarNum][0] = Hu3DModelLink(srcModel[index]);
    model[limboDance_BarNum][1] = Hu3DModelLink(srcModel[index + 1]);
    Hu3DModelAttrChange(model[limboDance_BarNum][0], 4, 0);
    Hu3DModelAttrChange(model[limboDance_BarNum][1], 4, 0);
    Hu3DModelPosSet(model[limboDance_BarNum][0], entry->poleX, entry->poleY, 0.0f);
    Hu3DModelPosSet(model[limboDance_BarNum][1], entry->barX, entry->barY, 0.0f);
    limboDance_BarNum++;
}

// Bars that were hit fall down.
void limboDance_BarMain(omObjData *obj) {
    LimboBar *entry = limboDance_Bar;
    u16 i;

    for (i = 0; i < limboDance_BarNum; i++, entry++) {
        if (entry->activeF != 0) {
            switch (entry->fallState) {
                case 0:
                    break;
                case 1:
                    entry->barX += 10.0;
                    entry->barY += entry->fallSpeed;
                    entry->fallSpeed -= 4.0;
                    if (entry->barY <= 25.0) {
                        entry->barY = 25.0f;
                        entry->fallSpeed = 80.0f;
                        entry->fallState++;
                        limboDance_FinishF = 1;
                    }
                    break;
                case 2:
                    entry->barX += 10.0;
                    entry->barY -= entry->fallSpeed;
                    entry->fallSpeed -= 4.0;
                    if (entry->barY <= 25.0) {
                        entry->barY = 25.0f;
                        entry->fallSpeed = 40.0f;
                        entry->fallState++;
                        entry->activeF = 0;
                    }
                    break;
            }
        }
        Hu3DModelPosSet(obj->model[i * 2 + 6], entry->poleX, entry->poleY, 0.0f);
        Hu3DModelPosSet(obj->model[i * 2 + 7], entry->barX, entry->barY, 0.0f);
    }
    Hu3DModelPosSet(obj->model[30], limboDance_GoalX, -40.0f, 0.0f);
    Hu3DModelRotSet(obj->model[30], 0.0f, 270.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[30], 0.65f, 0.65f, 0.65f);
}

typedef struct { s32 state; char pad_04[0x18]; } LimboBarState;

// 1 = no bar was hit.
s32 limboDance_BarStandCheck(void) {
    LimboBarState *entry = limboDance_Bar;
    u16 i;

    for (i = 0; i < limboDance_BarNum; i++, entry++) {
        if (entry->state != 0x10000) {
            break;
        }
    }
    return i == limboDance_BarNum;
}

void limboDance_ScrollSet(f32 arg0);

// Also moves the stage and the camera to x.
s32 limboDance_GoalCheck(f32 x) {
    limboDance_ScrollSet(x);
    Center.x = x;
    if (limboDance_GoalX < x) {
        return 1;
    }
    return 0;
}

// Checks if the player moved into a bar, or came up below a low one.
s32 limboDance_BarHitCheck(f32 x, f32 bend) {
    LimboBar *bar;
    s16 i;
    s8 same;
    s32 lowF;
    f32 left;

    if (limboDance_BarTouchF != 0) {
        return 0;
    }
    same = 0;
    if (limboDance_PlayerXOld == x) {
        same = 1;
    }
    // Donkey Kong is taller, so his head is further back.
    if (limboDance_CharNo == 5) {
        x = x - (bend / 20.0 + 0.3) * 100.0;
    }
    bar = limboDance_Bar;
    for (i = 0; i < limboDance_BarNum; i++, bar++) {
        if (bar->activeF != 0 && bar->poleX <= x && limboDance_PlayerXOld < bar->poleX) {
            if (limboDance_CharNo == 5) {
                x = x + (bend / 20.0 + 0.3) * 100.0;
            }
            if (!(bar->poleX + 100.0f <= x) && bend < bar->bend) {
                limboDance_PlayerXOld = x;
                limboDance_BendOld = bend;
                bar->fallState = 1;
                bar->fallSpeed = 10.0f;
                return 1;
            }
        }
    }
    bar = limboDance_Bar;
    left = x - 100.0f;
    for (i = 0; i < limboDance_BarNum; i++, bar++) {
        if (bar->activeF != 0) {
            lowF = bar->bend >= 40.0f;
            if ((lowF & same) && bend < limboDance_BendOld && left <= bar->poleX && bar->poleX < x && bend < bar->bend - 10.0f) {
                limboDance_PlayerXOld = x;
                limboDance_BendOld = bend;
                bar->fallState = 1;
                bar->fallSpeed = 20.0f;
                return 1;
            }
        }
    }
    limboDance_PlayerXOld = x;
    limboDance_BendOld = bend;
    return 0;
}
