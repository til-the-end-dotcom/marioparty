// Ground Pound: posts with a flat top and pointed posts stand in a field, and a butterfly sits on each one. One player
// must pound all flat posts into the ground in 30 seconds. This file has the start and the result.

#include "GroundPound.h"

u16 groundPound_EndF = 0;

// Starts the overlay: sets up the systems and creates the objects.
void groundPound_OvlEntry(void) {
    groundPound_TimerMesNo = -1;
    Hu3DAnimInit(0x18);
    HmfSprInit(0x40);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgPhysicsInit();
    omInitObjMan(32, 0);
    omSysObjInit();
    groundPound_CameraInit(2500.0f, 315.0f, 0.0f, 0.0f, -330.0f, 458.0f, 375.0f);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 20.0f, 80.0f, 8000.0f);
    Hu3DBackClearSet(0);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, &omOutView), 160);
    omAddObj(0, 0, 0, -1, &groundPound_GameInit);
    groundPound_StageCreate();
    groundPound_PlayerObj = omAddObj(8, 0xA, 0x64, -1, &groundPound_PlayerCreate);
    omAddObj(0x2710, 0, 0, -1, &groundPound_ExitWatch);
    SetFadeInTypeAndTime(0, 0x10);
    groundPound_StartState = 3;
    PlaySound(0x1A2);
}

void groundPound_GameInit(omObjData* obj) {
    groundPound_GameState = 0;
    groundPound_TimeLeft = 30;
    groundPound_SecondTimer = 30;
    mgPlayStat = 0;
    obj->func_ptr = &groundPound_GameMain;
}

// Runs the phases of the minigame.
void groundPound_GameMain(void) {
    if (omOvlChangeF != 1) {
        switch (groundPound_GameState) {
        case 0:
            groundPound_StartMain();
            return;
        case 1:
            groundPound_SecondTimer--;
            if (groundPound_SecondTimer == 0) {
                if (groundPound_TimeLeft != 0) {
                    groundPound_TimeLeft--;
                    GMesTimerValueSet(groundPound_TimeLeft);
                }
                groundPound_SecondTimer = 30;
            }
            if (groundPound_TimeLeft == 0 || groundPound_ClearF != 0) {
                groundPound_GameState = 2;
                groundPound_ResultState = 1;
                return;
            }
            break;
        case 2:
            groundPound_ResultMain();
            break;
        }
        
    }
}

extern u16 groundPound_StateTimer;
void groundPound_ButterflyLandStart(void);
s32 groundPound_ButterflyLandCheck(void);

// Waits for the fade, lets the butterflies land and shows the start message.
void groundPound_StartMain(void) {
    s32 mesStat;
    u16 time;

    switch ((u16) groundPound_StartState) {
    case 1:
    case 3:
        if (WipeStatGet() == 0) {
            groundPound_StartState = 4;
            groundPound_StateTimer = 0x2D;
            return;
        }
    default:
        return;
    case 4:
        time = groundPound_StateTimer - 1;
        groundPound_StateTimer = time;
        if (!(time & 0xFFFF)) {
            groundPound_StartState = 5;
            groundPound_ButterflyLandStart();
            groundPound_StateTimer = 0x69;
            return;
        }
        break;
    case 5:
        if (groundPound_StateTimer != 0) {
            groundPound_StateTimer -= 1;
            return;
        }
        if (groundPound_ButterflyLandCheck() != 0) {
            groundPound_StartState = 6;
            GMesCreate(0);
            return;
        }
        break;
    case 6:
        mesStat = GMesStatAllGet();
        if (mesStat == 0) {
            groundPound_GameState = 1;
            mgPlayStat = 1;
            PlayMusic(0x25);
            return;
        }
        if ((mesStat & 2) && (groundPound_TimerMesNo < 0)) {
            groundPound_TimerMesNo = GMesCreate(8, groundPound_TimeLeft, 0xA0, 0x1C);
        }
        break;
    }
}

// Moves the camera to the player who has won.
void groundPound_CameraWinMove(omObjData *player) {
    Center.x += ((player->trans.x - Center.x) + 2.0f) / 15.0f;
    Center.z += ((player->trans.z - Center.z) + 300.0f) / 15.0f;
    CZoom -= 30.0f;
}

typedef struct { char pad_00[0x3C]; f32 angle; char pad_40[0x18]; s8 playerNo; } PlayerWork;
f32 groundPound_WalkGoalXGet(omObjData *);
void groundPound_WalkStart(f32 arg0);

// 10 coins for the player who has won, otherwise 5 coins less.
void groundPound_ResultMain(void) {
    s32 islandF = _CheckFlag(FLAG_ISLAND);
    omObjData *obj = groundPound_PlayerObj;
    PlayerWork *work = obj->data;
    s32 motion;
    s32 done;
    s32 mess;
    f32 angle;

    switch ((u16) groundPound_ResultState) {
    case 1:
        HuAudSeqFadeOut(0x28);
        angle = groundPound_WalkGoalXGet(obj);
        groundPound_ResultState = 2;
        groundPound_WalkStart(angle);
        break;
    case 2:
        GMesTimerEnd();
        if (groundPound_ClearF != 0) {
            GwPlayer[work->playerNo].coins_mg += 10;
            mess = 2;
        } else {
            GwPlayer[work->playerNo].coins_mg -= 5;
            mess = 0x10;
            if (islandF != 0) {
                mess = 2;
            }
        }
        GMesCreate(mess);
        groundPound_ResultState = 3;
        break;
    case 3:
        if (mgPlayStat == 2) {
            groundPound_ResultState = 4;
        }
        break;
    case 4:
        if (work->angle != 0.0f) {
            if (work->angle < 0.0f) {
                work->angle += 20.0f;
            } else {
                work->angle -= 20.0f;
            }
            if (work->angle > -20.0f && work->angle < 20.0f) {
                work->angle = 0.0f;
            }
        } else if (islandF == 0) {
            groundPound_ResultState = 5;
        } else {
            groundPound_ResultState = 13;
        }
        break;
    case 5:
        done = GMesStatAllGet();
        if (done == 0 || (done & 2)) {
            if (groundPound_ClearF != 0) {
                if (islandF == 0) {
                    PlayMusic(0x33);
                }
                motion = 13;
                groundPound_StateTimer = 36;
                groundPound_ResultState = 6;
            } else {
                if (islandF == 0) {
                    PlayMusic(0x34);
                }
                motion = 14;
                groundPound_StateTimer = 18;
                groundPound_ResultState = 7;
            }
            if (islandF == 0) {
                MgPlayerMotionSet(obj, motion);
                MgPlayerMotionUpdate(obj);
            }
        }
        break;
    case 6:
        if (--groundPound_StateTimer == 0) {
            groundPound_StateTimer = 1;
            groundPound_ResultState = 7;
        } else {
            groundPound_CameraWinMove(obj);
        }
        break;
    case 7:
        if (--groundPound_StateTimer == 0) {
            if (groundPound_ClearF != 0) {
                CharFXPlayPlayer(0x451, work->playerNo);
                groundPound_StateTimer = 72;
            } else {
                CharFXPlayPlayer(0x44A, work->playerNo);
                groundPound_StateTimer = 77;
            }
            groundPound_ResultState = 13;
        }
        break;
    case 13:
        done = 0;
        if (islandF != 0) {
            done += GMesWait() == 0;
        } else {
            done += --groundPound_StateTimer == 0;
        }
        if (done != 0) {
            groundPound_ResultState = 14;
            InitFadeOut(0, 0x14);
        }
        break;
    case 14:
        if (WipeStatGet() == 0) {
            groundPound_EndF = 1;
        }
        break;
    }
}

extern f32 MgAccelDiv;

// Leaves the overlay at the end, or when the system asks for it.
void groundPound_ExitWatch(void) {
    if ((omSysExitReq != 0) || (groundPound_EndF != 0)) {
        MgAccelDiv = 15.0f;
        HuAudSeqFadeOut(0xA);
        omOvlReturnEx(1);
    }
}
