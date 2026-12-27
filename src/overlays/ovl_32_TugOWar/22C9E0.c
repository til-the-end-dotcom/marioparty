// Tug o' War: one player in the Bowser suit pulls a rope against the three others by turning the stick. The side that
// is
// pulled over the edge falls to a Piranha Plant.

#include "common.h"

s8 tugOWar_GameEndF = 0;
s8 tugOWar_FallF = 0;
s8 tugOWar_ResultMusicF = 0;
s32 tugOWar_TimeLeft = 929;
s32 tugOWar_EndWait = 0;
s8 tugOWar_ExitMesF = 0;
s8 tugOWar_StartMesF = 0;
s8 tugOWar_TimeUpF = 0;
s8 tugOWar_WinMesF = 0;
s8 tugOWar_FadeF = 0;
s8 tugOWar_ZoomEndF = 0;
s8 tugOWar_ZoomStartF = 0;
s16 tugOWar_ZoomTime = 0;
s8 tugOWar_ExitTimerF = 0;
f32 tugOWar_ExitTimer = 0.0f;
f32 tugOWar_ExitTime = 0.0f;

int guRandom(void);
void tugOWar_StageInit(void);
void tugOWar_PlayerInit(void);
void GMesSprClose(void);

// Without human players: 0 = the single player is weaker, 1 = the team is weaker. Else 2.
extern s16 tugOWar_WeakSide;
// System flag 0x45.
extern s8 tugOWar_BowserGameF;
// The single player comes first, then the team.
extern s8 tugOWar_PlayerNo[];
void tugOWar_GameMain(void);
void tugOWar_ExitWatch(omObjData *obj);
void tugOWar_CameraSet(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);

extern u8 omCameraNum;
extern u8 omCameraViewNum;
extern s16 MgObjNum;
// Starts the overlay: sets up the systems and creates the objects.
void tugOWar_OvlEntry(void) {
    s16 i;
    s16 next;
    s8 humanF;

    tugOWar_BowserGameF = _CheckFlag(FLAG_BOWSER_GAME);
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    switch (i) {
    case 1:
        tugOWar_PlayerNo[0] = 1;
        break;
    case 2:
        tugOWar_PlayerNo[0] = 2;
        break;
    case 3:
        tugOWar_PlayerNo[0] = 3;
        break;
    case 0:
    default:
        tugOWar_PlayerNo[0] = 0;
        break;
    }
    for (i = 1, next = 0; i < 4; i++, next++) {
        if (tugOWar_PlayerNo[0] == next) {
            next++;
        }
        tugOWar_PlayerNo[i] = next;
    }
    Hu3DAnimInit(20);
    Hu3DGridHitListInit(&MgHitList, 64);
    HmfSprInit(32);
    omInitObjMan(30, 0);
    omSysObjInit();
    omCameraNum = 1;
    InitCameras(1);
    gCameraList->fov = 53.0f;
    omCameraViewNum = 0;
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    ScissorSet(0, 0.0f, 0.0f, 319.0f, 239.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 53.0f, 80.0f, 8000.0f);
    tugOWar_CameraSet(225.0f, 349.5f, 0.0f, 0.0f, 0.0f, 625.0f, -730.0f);
    MgPlayStatInitSet();
    MgPlayStatUpdate();
    MgPhysicsInit();
    MgShadowTypeSet(0);
    GMesPreload("\x82\x72\x82\x73\x82\x60\x82\x71\x82\x73", 1); // "ＳＴＡＲＴ"
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    tugOWar_StageInit();
    tugOWar_PlayerInit();
    omAddObj(50, 0, 0, -1, tugOWar_GameMain);
    omAddObj(0, 0, 0, -1, tugOWar_ExitWatch);
    if (tugOWar_BowserGameF == 0) {
        SetFadeInTypeAndTime(0, 16);
    } else {
        SetFadeInTypeAndTime(3, 16);
    }
    if (guRandom() & 1) {
        tugOWar_WeakSide = 0;
    } else {
        tugOWar_WeakSide = 1;
    }
    humanF = 0;
    for (i = 0; i < 4; i++) {
        if (!(GwPlayer[i].flags & 1)) {
            humanF = 1;
        }
    }
    if (humanF) {
        tugOWar_WeakSide = 2;
    }
}

extern s32 tugOWar_PullAngle;
extern s8 tugOWar_Winner;
extern f32 tugOWar_WaveSprScale;
extern s8 tugOWar_OpeningEndF;
extern f32 tugOWar_ZoomStep[];
void HuAudFXStopAll(void);
typedef struct { char pad_00[0xE4]; s32 pullWork; } PullPtrWork;

// Start message, time, result and exit.
void tugOWar_GameMain(void) {
    PullPtrWork *work[4];
    s32 values[4];
    s16 i;

    for (i = 0; i < 4; i++) {
        work[i] = MgPlayerObjs[i]->data;
        values[i] = work[i]->pullWork;
    }
    MgPlayStatUpdate();
    switch (mgPlayStat) {
        case 0:
            if (tugOWar_OpeningEndF == 1 && tugOWar_StartMesF == 0) {
                GMesCreate(0);
                tugOWar_StartMesF = 1;
            }
            if (tugOWar_StartMesF == 1) {
                if (GMesStatAllGet() == 0 || (GMesStatAllGet() & 2)) {
                    GMesCreate(8, 60, 160, 24);
                    GMesTimerValueSet(30);
                    MgPlayStatGameSet();
                }
            }
            break;
        case 1:
            if (tugOWar_GameEndF != 1 && tugOWar_FallF != 1) {
                GMesTimerValueSet(tugOWar_TimeLeft / 30);
                if (--tugOWar_TimeLeft == 0) {
                    tugOWar_GameEndF = 1;
                    tugOWar_Winner = 2;
                }
            }
            if (tugOWar_GameEndF == 1) {
                if (tugOWar_Winner == 2 && tugOWar_TimeUpF == 0) {
                    for (i = 0; i < 4; i++) {
                        Hu3DMotionAttrChange(MgPlayerObjs[i]->model[0], 2, 0);
                        Hu3DMotionShiftSet(MgPlayerObjs[i]->model[0], Hu3DModelMotionGet(MgPlayerObjs[i]->motion[0]), 0, 10, 1);
                    }
                    tugOWar_EndWait = 13;
                    tugOWar_TimeUpF = 1;
                }
                if (tugOWar_EndWait++ >= 13) {
                    HuAudFXStopAll();
                    switch (tugOWar_Winner) {
                        case 2:
                            if (_CheckFlag(FLAG_ISLAND) == 0) {
                                GMesCreate(17);
                                tugOWar_ExitTime = 90.0f;
                                break;
                            }
                        case 0:
                        case 1:
                            GMesCreate(2);
                            tugOWar_ExitTime = 105.0f;
                            break;
                    }
                    GMesTimerEnd();
                    tugOWar_ExitTimerF = 1;
                    MgPlayStatFinishSet();
                }
            }
            break;
        case 2:
            if (_CheckFlag(FLAG_ISLAND) == 0) {
                if (GMesStatAllGet() == 0 || (GMesStatAllGet() & 2)) {
                    if (tugOWar_ResultMusicF == 0) {
                        switch (tugOWar_Winner) {
                            case 0:
                                PlayMusic(50);
                                break;
                            case 2:
                                PlayMusic(53);
                                break;
                            case 1:
                                PlayMusic(54);
                                break;
                        }
                        tugOWar_ResultMusicF = 1;
                    }
                    if (tugOWar_ZoomEndF == 0) {
                        if (tugOWar_Winner != 2) {
                            if (tugOWar_ZoomStartF == 0) {
                                tugOWar_ZoomTime = 0;
                                tugOWar_ZoomStep[0] = Center.z - 256.0f;
                                tugOWar_ZoomStep[1] = Center.y - 595.0f;
                                if (tugOWar_Winner == 0) {
                                    tugOWar_ZoomStep[2] = Center.x - -290.0f;
                                } else {
                                    tugOWar_ZoomStep[2] = Center.x - 640.0f;
                                }
                                for (i = 0; i < 3; i++) {
                                    tugOWar_ZoomStep[i] /= 27.0f;
                                }
                                tugOWar_ZoomStartF = 1;
                            }
                            Center.z -= tugOWar_ZoomStep[0];
                            Center.y -= tugOWar_ZoomStep[1];
                            Center.x -= tugOWar_ZoomStep[2];
                            tugOWar_WaveSprScale += 0.01;
                            if (++tugOWar_ZoomTime > 27.0f) {
                                tugOWar_ZoomEndF = 1;
                            }
                        } else if (GMesWait() == 0) {
                            MgPlayStatExitSet();
                        }
                    }
                    if (tugOWar_ZoomEndF == 1 && GMesWait() == 0) {
                        if (tugOWar_WinMesF == 0) {
                            switch (tugOWar_Winner) {
                                case 0:
                                    GMesCreate(4, GwPlayer[tugOWar_PlayerNo[0]].character);
                                    break;
                                case 1:
                                    GMesCreate(19, GwPlayer[tugOWar_PlayerNo[1]].character, GwPlayer[tugOWar_PlayerNo[2]].character, GwPlayer[tugOWar_PlayerNo[3]].character);
                                    break;
                                case 2:
                                    GMesCreate(16);
                                    break;
                            }
                            tugOWar_WinMesF = 1;
                        }
                        MgPlayStatExitSet();
                    }
                }
            } else if (GMesWait() == 0) {
                MgPlayStatExitSet();
            }
            break;
        case 3:
            if (tugOWar_ExitMesF == 0) {
                if (GMesWait() == 0) {
                    tugOWar_ExitMesF = 1;
                }
            } else if (tugOWar_FadeF == 0) {
                if (tugOWar_ExitTimer > tugOWar_ExitTime) {
                    if (tugOWar_BowserGameF == 0) {
                        InitFadeOut(0, 20);
                    } else {
                        InitFadeOut(3, 20);
                    }
                    HuAudSeqFadeOut(40);
                    tugOWar_FadeF = 1;
                }
            } else if (WipeStatGet() == 0) {
                GMesSprClose();
                omOvlReturnEx(1);
            }
            break;
    }
    if (tugOWar_ExitTimerF == 1) {
        tugOWar_ExitTimer += 1.0f;
    }
    if ((tugOWar_PullAngle += 4) > 360) {
        tugOWar_PullAngle -= 360;
    }
}
