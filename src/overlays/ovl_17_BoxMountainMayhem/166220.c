// Box Mountain Mayhem, a minigame for four players: start, clock and end.
// The players break a mountain of boxes and collect the coins in them. Some boxes are Whomp Blocks, which throw the player back; a few of these hold
// coin bags too. It ends after 30 seconds, or when the boxes and coins are gone.
#include "common.h"
#include "BoxMountainMayhem.h"

u16 boxMountainMayhem_IsLeaving = 0;

// Starts the minigame and adds its objects.
void boxMountainMayhem_OvlEntry(void) {
    boxMountainMayhem_TimerMes = -1;
    Hu3DAnimInit(4);
    HmfSprInit(0x40);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgPhysicsInit();
    omInitObjMan(0x30, 0);
    omSysObjInit();
    boxMountainMayhem_CameraInit(1859.0f, -10.0f, -45.0f, 0.0f, -245.0f, 500.0f, 245.0f);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 25.0f, 80.0f, 8000.0f);
    Hu3DBackClearSet(0);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    omAddObj(0, 0, 0, -1, boxMountainMayhem_GameInit);
    boxMountainMayhem_StageCreate();
    boxMountainMayhem_CoinCreate();
    boxMountainMayhem_WhompCreate();
    boxMountainMayhem_PlayerCreate();
    omAddObj(0x2710, 0, 0, -1, boxMountainMayhem_ExitMain);
    SetFadeInTypeAndTime(0, 0x10);
    boxMountainMayhem_IntroStep = 3;
}

// Clears the state of the game.
void boxMountainMayhem_GameInit(omObjData *obj) {
    boxMountainMayhem_Phase = 0;
    boxMountainMayhem_TimeLeft = 0x1E;
    boxMountainMayhem_SecondTimer = 0x1E;
    mgPlayStat = 0;
    obj->func_ptr = boxMountainMayhem_GameMain;
}

// The rules: start, 30 seconds of play, end.
void boxMountainMayhem_GameMain(omObjData *obj) {
    if (omOvlChangeF != 1) {
        switch (boxMountainMayhem_Phase) {
        case 0:
            boxMountainMayhem_IntroMain();
            return;
        case 1:
            boxMountainMayhem_SecondTimer--;
            if (boxMountainMayhem_SecondTimer == 0) {
                if (boxMountainMayhem_TimeLeft != 0) {
                    boxMountainMayhem_TimeLeft--;
                    GMesTimerValueSet(boxMountainMayhem_TimeLeft);
                }
                boxMountainMayhem_SecondTimer = 0x1E;
            }
            if ((boxMountainMayhem_TimeLeft == 0) || ((boxMountainMayhem_BoxNumGet() == 0) && (boxMountainMayhem_CoinLeftGet() == 0))) {
                boxMountainMayhem_Phase = 2;
                boxMountainMayhem_EndStep = 1;
            }
            boxMountainMayhem_CameraMain();
            break;
        case 2:
            boxMountainMayhem_EndMain();
            boxMountainMayhem_CameraMain();
            break;
        }
    }
}

// Shows the start message and the clock.
void boxMountainMayhem_IntroMain(void) {
    s32 mesStat;

    switch (boxMountainMayhem_IntroStep) {
    case 3:
    case 1:
        if (WipeStatGet() == 0) {
            boxMountainMayhem_IntroStep = 4;
            GMesCreate(0);
            return;
        }
        return;
    case 4:
        mesStat = GMesStatAllGet();
        if (mesStat == 0) {
            boxMountainMayhem_Phase = 1;
            mgPlayStat = 1;
            return;
        }
        if ((mesStat & 2) && (boxMountainMayhem_TimerMes < 0)) {
            boxMountainMayhem_TimerMes = GMesCreate(8, boxMountainMayhem_TimeLeft, 0xA0, 0x1C);
            PlayMusic(0x1B);
        }
        break;
    }
}

// The end: waits until everybody stands still, turns the players to the camera and shows the result.
void boxMountainMayhem_EndMain(void) {
    omObjData *obj;
    f32 *work;
    s32 i;
    s32 playerNum;
    s32 turnedNum;
    s32 coins;
    s32 no;
    s32 mes;
    s32 isIsland;

    isIsland = _CheckFlag(FLAG_ISLAND);
    switch (boxMountainMayhem_EndStep) {
    case 1:
        HuAudSeqFadeOut(0x28);
        GMesTimerEnd();
        for (i = 0; i < 4; i++) {
            obj = boxMountainMayhem_PlayerObjs[i];
            obj->work[3] = 1;
        }
        boxMountainMayhem_EndStep = 2;
        boxMountainMayhem_WaitTimer = 450;
        break;
    case 2:
        boxMountainMayhem_EndTimer = 0;
        for (i = 0; i < 4; i++) {
            obj = boxMountainMayhem_PlayerObjs[i];
            if (((f32 *) obj->data)[0xE] != 1000.0f) {
                boxMountainMayhem_EndTimer = 1;
            }
            if (MgPlayerMotionCheck((s32) obj, 0) == 0) {
                boxMountainMayhem_EndTimer = 1;
            }
            if (boxMountainMayhem_EndTimer != 0) {
                break;
            }
        }
        for (i = 0; i < 4; i++) {
            obj = boxMountainMayhem_WhompObjs[i];
            if (((u8 *) obj->data)[0x54] != 0) {
                boxMountainMayhem_EndTimer = 1;
                break;
            }
        }
        boxMountainMayhem_WaitTimer--;
        if ((boxMountainMayhem_EndTimer == 0) || (boxMountainMayhem_WaitTimer == 0)) {
            mgPlayStat = 2;
            boxMountainMayhem_EndStep = 3;
            boxMountainMayhem_WaitTimer = 150;
        }
        break;
    case 3:
        playerNum = 0;
        turnedNum = 0;
        for (i = 0; i < 4; i++) {
            obj = boxMountainMayhem_PlayerObjs[i];
            if (obj != NULL) {
                work = obj->data;
                playerNum++;
                (work)[0x10] = 0;
                if (work[0xF] == -45.0f) {
                    turnedNum++;
                } else {
                    if (work[0xF] < -45.0f) {
                        work[0xF] += 20.0f;
                    } else if (work[0xF] > 135.0f) {
                        work[0xF] += 20.0f;
                        if (work[0xF] > 180.0f) {
                            work[0xF] -= 360.0f;
                        }
                    } else {
                        work[0xF] -= 20.0f;
                    }
                    if ((work[0xF] > -65.0f) && (work[0xF] < -25.0f)) {
                        work[0xF] = -45.0f;
                    }
                }
            }
        }
        if (playerNum == turnedNum) {
            if (isIsland != 0) {
                GMesCreate(2);
                boxMountainMayhem_EndStep = 8;
            } else {
                mes = 0x10;
                if (boxMountainMayhem_TimeLeft != 0) {
                    mes = 2;
                }
                GMesCreate(mes);
                boxMountainMayhem_EndStep = 5;
            }
        }
        break;
    case 5:
        i = GMesStatAllGet();
        if ((i == 0) || (i & 2)) {
            playerNum = 0;
            for (i = 0; i < 4; i++) {
                obj = boxMountainMayhem_PlayerObjs[i];
                if (obj != NULL) {
                    work = obj->data;
                    coins = (u16) GwPlayer[((s8 *) work)[0x58]].coins_mg;
                    playerNum += coins;
                    if (coins != 0) {
                        boxMountainMayhem_EndTimer = 105;
                        no = 0xD;
                    } else {
                        no = 0xE;
                        boxMountainMayhem_EndTimer = 120;
                    }
                    if (isIsland == 0) {
                        MgPlayerMotionSet(obj, no);
                        MgPlayerMotionUpdate(obj);
                    }
                }
            }
            if (isIsland == 0) {
                if (boxMountainMayhem_TimeLeft != 0) {
                    PlayMusic(0x36);
                } else if (playerNum != 0) {
                    PlayMusic(0x3C);
                } else {
                    PlayMusic(0x34);
                }
            }
            boxMountainMayhem_EndStep = 8;
        }
        break;
    case 8:
        i = 0;
        if (isIsland != 0) {
            if (GMesWait() == 0) {
                i = 1;
            }
        } else {
            if (--boxMountainMayhem_EndTimer == 0) {
                i++;
            }
        }
        if (i != 0) {
            boxMountainMayhem_EndStep = 9;
            InitFadeOut(0, 0x10);
        }
        break;
    case 9:
        if (WipeStatGet() == 0) {
            boxMountainMayhem_IsLeaving = 1;
        }
        break;
    }
}

// Unused in the game: an older form of the step in EndMain that turns the players and starts their last motion.
void boxMountainMayhem_EndTurnUnused(void) {
    omObjData *obj;
    f32 *work;
    s32 i;
    s32 playerNum;
    s32 turnedNum;
    s32 no;

    boxMountainMayhem_WaitTimer--;
    playerNum = 0;
    turnedNum = 0;
    for (i = 0; i < 4; i++) {
        obj = boxMountainMayhem_PlayerObjs[i];
        if (obj != NULL) {
            work = obj->data;
            (work)[0x10] = 0;
            playerNum++;
            if (work[0xF] == -45.0f) {
                turnedNum++;
            } else {
                if (work[0xF] < -45.0f) {
                    work[0xF] += 20.0f;
                } else if (work[0xF] > 135.0f) {
                    work[0xF] += 20.0f;
                    if (work[0xF] > 180.0f) {
                        work[0xF] -= 360.0f;
                    }
                } else {
                    work[0xF] -= 20.0f;
                }
                if ((work[0xF] > -65.0f) && (work[0xF] < -25.0f)) {
                    work[0xF] = -45.0f;
                }
            }
        }
    }
    if (playerNum == turnedNum) {
        for (i = 0; i < 4; i++) {
            obj = boxMountainMayhem_PlayerObjs[i];
            if (obj != NULL) {
                work = obj->data;
                if (((u16) GwPlayer[((s8 *) work)[0x58]].coins_mg) != 0) {
                    no = 0xD;
                } else {
                    no = 0xE;
                }
                MgPlayerMotionSet(obj, no);
                MgPlayerMotionUpdate(obj);
            }
        }
        if (boxMountainMayhem_TimeLeft != 0) {
            GMesCreate(2);
        } else {
            GMesCreate(0x10);
        }
        boxMountainMayhem_EndStep = 5;
    }
}

// Leaves the minigame.
void boxMountainMayhem_ExitMain(void) {
    if ((omSysExitReq != 0) || (boxMountainMayhem_IsLeaving != 0)) {
        HuAudSeqFadeOut(0xA);
        omOvlReturnEx(1);
    }
}
