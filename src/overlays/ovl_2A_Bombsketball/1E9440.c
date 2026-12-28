// Bombsketball: a 2-on-2 game. A Bob-omb is the ball, and the team that throws it into the basket within 60 seconds
// wins.

#include "common.h"
void bombsketball_BallMove(omObjData *arg0);
void bombsketball_BallInit(void);
void bombsketball_OpeningCameraInit(void);
void bombsketball_TimerInit(void);
void bombsketball_ValueInit(void);
s32 MgPlayerMotionForce(omObjData *obj, u16 motion);
void* DataReadTemp(s32 dirAndFile);
s32 MgPlayerGrab(omObjData *obj, omObjData *other);
void DataCloseTemp(void *file);

extern s32 bombsketball_AttackNum;
extern s32 bombsketball_DefendNum;
void bombsketball_CameraInit(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
void bombsketball_SeqInit(void);

void bombsketball_ExitWatch(void);
void bombsketball_FloorInit(omObjData *arg0);
void bombsketball_WallInit(omObjData *arg0);
void bombsketball_StandInit(omObjData *arg0);
void bombsketball_BasketInit(omObjData *arg0);
void bombsketball_Player0Init(s32 winId);
void bombsketball_Player1Init(omObjData *obj);
void bombsketball_Player2Init(omObjData *obj);
void bombsketball_Player3Init(omObjData *obj);
// Starts the overlay: sets up the systems and creates the objects.
void bombsketball_OvlEntry(void) {
    bombsketball_ValueInit();
    Hu3DAnimInit(5);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    MgPhysicsInit();
    HmfSprInit(0x3C);
    omInitObjMan(0x1E, 0);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    bombsketball_CameraInit(2130.0f, 339.0f, 0.0f, 0.0f, 0.0f, 0.0f, -560.0f);
    omMakeGroup(4, 4);
    omAddObj(0xA, 0, 0, -1, bombsketball_ExitWatch);
    omAddObj(2, 3, 0, -1, bombsketball_FloorInit);
    omAddObj(2, 3, 0, -1, bombsketball_WallInit);
    omAddObj(2, 1, 0, -1, bombsketball_StandInit);
    omAddObj(2, 1, 0, -1, bombsketball_BasketInit);
    bombsketball_AttackNum = 0;
    bombsketball_DefendNum = 0;
    omAddObj(4, 0xA, 0x32, -1, bombsketball_Player0Init);
    omAddObj(4, 0xA, 0x32, -1, bombsketball_Player1Init);
    omAddObj(4, 0xA, 0x32, -1, bombsketball_Player2Init);
    omAddObj(4, 0xA, 0x32, -1, bombsketball_Player3Init);
    bombsketball_SeqInit();
    bombsketball_BallInit();
    bombsketball_OpeningCameraInit();
    GMesPreload("\x82\x60\x82\x61\x82\x62", 1); // "ＡＢＣ"
    SetFadeInTypeAndTime(0, 0x10);
}

extern s32 bombsketball_AttackIdx;
extern s32 bombsketball_DefendIdx;
extern s32 bombsketball_GoalSpotUsed[];
// Played for Minigame Island.
extern f32 bombsketball_IslandF;
// Set, but never read.
extern s32 bombsketball_UnusedValue;

extern s16 MgObjNum;
void bombsketball_ValueInit(void) {
    MgFloorObjNum = 0;
    MgPlayerNum = 0;
    MgObjNum = 0;
    bombsketball_UnusedValue = 0;
    bombsketball_AttackIdx = 0;
    bombsketball_DefendIdx = 0;
    bombsketball_GoalSpotUsed[0] = 0;
    bombsketball_GoalSpotUsed[1] = 0;
    bombsketball_IslandF = _CheckFlag(FLAG_ISLAND);
}

extern omObjData *bombsketball_SeqObj;

void bombsketball_SeqMain(omObjData *arg0);
extern u32 bombsketball_SeqNo;
void bombsketball_SeqInit(void) {
    omObjData *obj;

    obj = omAddObj(0, 0, 0, -1, bombsketball_SeqMain);
    bombsketball_SeqObj = obj;
    obj->data = HuMemAllocTag(4, 0x7918);
    bombsketball_SeqNo = 0;
}

void bombsketball_SeqOpening(void);
void bombsketball_SeqStartMes(void);
void bombsketball_SeqFinishMes(void);
void bombsketball_SeqGame(void);
void bombsketball_SeqWinMotWait(omObjData *arg0);
void bombsketball_SeqWinMes(void);
void bombsketball_SeqDraw(void);
void bombsketball_SeqSideChange(void);
void bombsketball_Explode(omObjData *arg0);
void bombsketball_WinnerObjStart(void);
void bombsketball_FlagSet(s32 *flags, s32 mask, s32 set);
// Set, but never read.
extern s32 bombsketball_SeqFlags;
extern omObjData *bombsketball_BallObj;

// Runs the current part of the game.
void bombsketball_SeqMain(omObjData *obj) {
    switch (bombsketball_SeqNo) {
    case 0:
        bombsketball_SeqOpening();
        mgPlayStat = 0;
        return;
    case 1:
        bombsketball_SeqStartMes();
        return;
    case 2:
        bombsketball_SeqGame();
        return;
    case 3:
        bombsketball_Explode(bombsketball_BallObj);
        return;
    case 6:
        bombsketball_SeqWinMotWait(obj);
        return;
    case 4:
        bombsketball_SeqFinishMes();
        return;
    case 5:
        bombsketball_SeqWinMes();
        return;
    case 7:
        bombsketball_SeqSideChange();
        return;
    case 8:
        bombsketball_FlagSet(&bombsketball_SeqFlags, 2, 1);
        return;
    case 9:
        bombsketball_WinnerObjStart();
        return;
    case 10:
        bombsketball_SeqDraw();
        /* fallthrough */
    default:
        return;
    }
}

void bombsketball_OpeningWait(omObjData *arg0);

void bombsketball_SeqOpening(void) {
    omObjData *obj;
    s32 *timer;

    obj = omAddObj(0x10, 0, 0, -1, &bombsketball_OpeningWait);
    timer = HuMemAllocTag(4, 0x7918);
    obj->data = timer;
    *timer = 1;
    bombsketball_SeqNo = -1;
}

// 1 = shows the winners, 2 = opening.
extern s32 bombsketball_CameraFlags;
void bombsketball_WinnerObjInit(void);
s32 bombsketball_FlagCheck(s32 arg0, s32 arg1);

void bombsketball_OpeningWait(omObjData *obj) {
    s32 *timer = obj->data;

    if (--*timer == 0) {
        bombsketball_WinnerObjInit();
    }
    if (bombsketball_FlagCheck(bombsketball_CameraFlags, 2) == 0) {
        bombsketball_SeqNo = 1;
        omDelObj(obj);
    }
}

void bombsketball_StartMesWait(omObjData *arg0);

void bombsketball_SeqStartMes(void) {
    omObjData *obj;

    GMesCreate(0);
    obj = omAddObj(0x10, 0, 0, -1, bombsketball_StartMesWait);
    obj->data = HuMemAllocTag(4, 0x7918);
    bombsketball_SeqNo = -1;
    *(s32 *) obj->data = 0x14;
}

// Starts the timer when the start message is gone.
void bombsketball_StartMesWait(omObjData *obj) {
    s32 time;
    s32 *timer;

    timer = obj->data;
    if ((GMesStatAllGet() == 0) || (GMesStatAllGet() & 2)) {
        time = *timer - 1;
        *timer = time;
        if (time == 0) {
            bombsketball_SeqNo = 2;
            mgPlayStat = 1;
            omDelObj(obj);
            bombsketball_TimerInit();
        }
    }
}

void bombsketball_FinishMesWait(omObjData *arg0);

extern s32 bombsketball_GoalF;
// 1 = in the attacking team, 2 = stopped, 0x20 = pleased or sad motion is over, 0x40 = shoots, 0x100 = second motion,
// 0x200 = pleased or sad motion plays, 0x400 = has won, 0x800 = throw is counted, 0x1000 = has lost, 0x4000 = has the
// ball, 0x8000 = needs new motions, 0x20000 = walks to its place after the goal, 0x40000 = is there.
extern s32 bombsketball_PlayerFlags[];
// Shows the message at the end of the game and gives the coins: 10 for each winner, -10 for each loser.
void bombsketball_SeqFinishMes(void) {
    s32 i;

    if (bombsketball_IslandF == 0.0f && bombsketball_FlagCheck(bombsketball_GoalF, 1) == 0) {
        GMesCreate(0x11);
    } else {
        GMesCreate(2);
        GMesTimerEnd();
        if (bombsketball_FlagCheck(bombsketball_GoalF, 1) != 0) {
            for (i = 0; i < 4; i++) {
                if (bombsketball_FlagCheck(bombsketball_PlayerFlags[i], 1) != 0) {
                    GwPlayer[i].coins_mg += 10;
                } else {
                    GwPlayer[i].coins_mg -= 10;
                }
            }
        }
    }
    omAddObj(0x10, 0, 0, -1, bombsketball_FinishMesWait);
    bombsketball_SeqNo = -1;
}

extern u16 bombsketball_TimeLeft;
// Chooses what comes after the finish message.
void bombsketball_FinishMesWait(omObjData *obj) {
    s32 *timer = bombsketball_SeqObj->data;

    if (GMesStatAllGet() == 0 || (GMesStatAllGet() & 2)) {
        if (bombsketball_TimeLeft == 0 && bombsketball_IslandF == 0.0f) {
            bombsketball_SeqNo = 10;
        } else {
            if (bombsketball_IslandF == 0.0f) {
                bombsketball_SeqNo = 6;
                PlayMusic(0x36);
            } else {
                bombsketball_SeqNo = 5;
            }
            *timer = 60;
        }
        omDelObj(obj);
    }
}

extern u16 bombsketball_TimeFrame;

void bombsketball_TimerInit(void) {
    bombsketball_TimeLeft = 0x3C;
    bombsketball_TimeFrame = 0x1E;
    GMesCreate(8, 0x3C, 0xA0, 0x20);
}

void bombsketball_SeqGame(void) {
    bombsketball_TimeFrame -= 1;
    if (bombsketball_TimeFrame == 0) {
        bombsketball_TimeFrame = 0x1E;
        bombsketball_TimeLeft -= 1;
    }
    GMesTimerValueSet((s16) bombsketball_TimeLeft);
    if (bombsketball_TimeLeft == 0) {
        bombsketball_SeqNo = 3;
        GMesTimerEnd();
    }
}

// Last player who had the ball.
extern s32 bombsketball_BallPlayerNo;

void bombsketball_SeqWinMotWait(omObjData *obj) {
    s32 *timer;

    timer = obj->data;
    *timer = (s32) (*timer - 1);
    if ((bombsketball_FlagCheck(bombsketball_PlayerFlags[bombsketball_BallPlayerNo], 0x20) != 0) || (*timer == 0)) {
        bombsketball_SeqNo = 5;
    }
}

typedef struct { char pad_00[0x48]; f32 goalX; } WinnerSpot;
typedef struct { char pad_00[0xE4]; WinnerSpot *extra; } WinnerWork;
extern omObjData *bombsketball_PlayerObj[];

void bombsketball_WinMesWait(omObjData *obj);
// Shows who has won.
void bombsketball_SeqWinMes(void) {
    s32 names[2];
    s32 i;

    omAddObj(0x10, 0, 0, -1, bombsketball_WinMesWait);
    if (bombsketball_IslandF == 0.0f && bombsketball_FlagCheck(bombsketball_GoalF, 1) != 0) {
        for (i = 0; i < 4; i++) {
            if (bombsketball_FlagCheck(bombsketball_PlayerFlags[i], 1) != 0) {
                if (((WinnerWork *) bombsketball_PlayerObj[i]->data)->extra->goalX == -78.0f) {
                    names[0] = GwPlayer[i].character;
                } else {
                    names[1] = GwPlayer[i].character;
                }
            }
        }
        // Original quirk: a name has no value when the winners all stand on the same side.
        GMesCreate(0xF, names[0], names[1]);
    }
    bombsketball_SeqNo = -1;
}

void bombsketball_FadeOutWait(omObjData *obj);

void bombsketball_WinMesWait(omObjData *obj) {
    if (GMesStatAllGet() == 0 || (GMesStatAllGet() & 2)) {
        if (GMesWait() == 0) {
            InitFadeOut(0, 20);
            obj->func_ptr = bombsketball_FadeOutWait;
        }
    }
}

extern void bombsketball_DrawWait(omObjData *arg0);

// The game ends without a winner.
void bombsketball_SeqDraw(void) {
    omObjData *obj;
    s32 *timer;
    s32 i;

    obj = omAddObj(0x10, 0, 0, -1, bombsketball_DrawWait);
    timer = obj->data = HuMemAllocTag(4, 0x7918);
    for (i = 0; i < 4; i++) {
        bombsketball_FlagSet(&bombsketball_PlayerFlags[i], 0x1000, 1);
    }
    PlayMusic(0x34);
    bombsketball_SeqNo = -1;
    *timer = 0x5A;
}

void bombsketball_DrawWait(omObjData *obj) {
    s32 time;
    s32 *timer;

    timer = obj->data;
    time = *timer - 1;
    *timer = time;
    if (time == 0) {
        InitFadeOut(0, 0x14);
        obj->func_ptr = bombsketball_FadeOutWait;
    }
}

// Leaves the overlay when the fade is over.
void bombsketball_FadeOutWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
        HuAudSeqFadeOut(0x28);
        omDelObj(obj);
    }
}

void bombsketball_ReadyWait(omObjData *arg0);

// Unused in the game: SeqNo is never 7. Waits until both teams have changed sides.
void bombsketball_SeqSideChange(void) {
    omObjData *obj;
    s32 *timer;
    s32 i;
    s32 count;

    count = 0;
    i = 0;
    do {
        count += bombsketball_FlagCheck(bombsketball_PlayerFlags[i], 0x80);
        i += 1;
    } while (i < 4);
    if (count == 0) {
        bombsketball_SeqNo = -1;
        obj = omAddObj(0x10, 0, 0, -1, bombsketball_ReadyWait);
        timer = HuMemAllocTag(4, 0x7918);
        obj->data = timer;
        *timer = 0x1E;
        mgPlayStat = 0;
    }
}

// Shows READY! as debug text.
void bombsketball_ReadyWait(omObjData *obj) {
    s32 time;
    s32 *timer;

    timer = obj->data;
    fontcolor = 0xE;
    sprintf(pfStrBuf, "READY!");
    print8(0x88, 0x70, (s32) pfStrBuf);
    time = *timer - 1;
    *timer = time;
    if (time == 0) {
        bombsketball_SeqNo = 2;
        mgPlayStat = 1;
        omDelObj(obj);
    }
}

// Leaves the overlay at the end, or when the system asks for it.
void bombsketball_ExitWatch(void) {
    if (omSysExitReq != 0) {
        HuAudSeqFadeOut(0x28);
        omOvlReturnEx(1);
    }
}

// Set, but never read.
extern f32 bombsketball_CameraFov;
extern f32 bombsketball_CameraY;
extern f32 bombsketball_CameraX;
extern f32 bombsketball_CameraRotX;
extern f32 bombsketball_CameraZ;
void bombsketball_CameraMain(omObjData *arg0);

// Sets up the camera.
void bombsketball_CameraInit(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    omCameraInit(1);
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
    bombsketball_CameraX = x;
    bombsketball_CameraY = y;
    bombsketball_CameraZ = z;
    bombsketball_CameraRotX = rotX;
    bombsketball_CameraFov = 45.0f;
    omAddObj(0xE, 0, 0, -1, bombsketball_CameraMain);
}

extern omObjData *bombsketball_BasketObj;
// 1 = walks by itself, 2 = lies still, 4 = has exploded, 8 = flies at the basket.
extern s32 bombsketball_BallFlags;

// Zooms so that all players and the ball are in the picture. A shot at the basket is shown from close up.
void bombsketball_CameraMain(omObjData *obj) {
    s32 i;
    f32 best;
    f32 dist;
    f32 x;
    f32 z;
    f32 baseX;
    f32 baseZ;
    f32 zoom;
    f32 angle;

    if (bombsketball_FlagCheck(bombsketball_CameraFlags, 1) != 0) {
        omDelObj(obj);
        return;
    }
    if (bombsketball_FlagCheck(bombsketball_CameraFlags, 2) != 0) {
        return;
    }
    if (bombsketball_FlagCheck(bombsketball_BallFlags, 8) != 0 && bombsketball_FlagCheck(bombsketball_GoalF, 1) == 0) {
        Center.x = bombsketball_BasketObj->trans.x + 0.0f;
        Center.y = bombsketball_BasketObj->trans.y + 350.0f + 100.0f;
        Center.z = bombsketball_BasketObj->trans.z + -560.0f;
        CZoom = 400.0f;
        return;
    }
    best = 0.0f;
    baseX = 650.0f;
    baseZ = -650.0f;
    for (i = 0; i < 4; i++) {
        x = bombsketball_PlayerObj[i]->trans.x;
        z = bombsketball_PlayerObj[i]->trans.z;
        dist = sqrtf((x - baseX) * (x - baseX) + (z - baseZ) * (z - baseZ));
        if (best < dist) {
            best = dist;
        }
    }
    x = bombsketball_BallObj->trans.x;
    z = bombsketball_BallObj->trans.z;
    dist = sqrtf((x - baseX) * (x - baseX) + (z - baseZ) * (z - baseZ));
    if (best < dist) {
        best = dist;
    }
    zoom = best * 1.03f + 657.0f;
    if (zoom > 2105.0f) {
        zoom = 2105.0f;
    }
    if (zoom < 1480.0f) {
        zoom = 1480.0f;
    }
    angle = best * -0.051 + 72.93000030517578;
    if (angle < 0.0f) {
        angle = 0.0f;
    }
    if (angle > 32.0f) {
        angle = 32.0f;
    }
    CZoom = zoom;
    CRot.y = angle;
    CRot.x = bombsketball_CameraRotX;
    Center.x = bombsketball_CameraX;
    Center.y = bombsketball_CameraY;
    Center.z = bombsketball_CameraZ;
}

typedef struct { s32 turnNum; f32 zoomSpeed; f32 rotXSpeed; f32 rotYSpeed; s32 rotZSpeed; } WinCameraInitWork;
typedef struct { char pad_00[0x3C]; f32 angle; } PlayerAngleWork;
void bombsketball_AngleGet(Vec *from, Vec *to, Vec *out);
void bombsketball_WinCameraMain(omObjData *);

// Turns the player to the camera and moves the camera close.
void bombsketball_WinCameraInit(s32 playerNo) {
    Vec from;
    Vec to;
    Vec result;
    omObjData *obj;
    WinCameraInitWork *work;

    obj = omAddObj(0xE, 0, 0, -1, bombsketball_WinCameraMain);
    work = HuMemAllocTag(0x20, 0x7918);
    obj->data = work;
    work->turnNum = 0;
    Center.x = 0.0f;
    Center.y = 60.0f;
    Center.z = -300.0f;
    bombsketball_FlagSet(&bombsketball_CameraFlags, 1, 1);
    from.x = bombsketball_PlayerObj[playerNo]->trans.x;
    from.y = bombsketball_PlayerObj[playerNo]->trans.y;
    from.z = bombsketball_PlayerObj[playerNo]->trans.z;
    to.x = sindf(CRot.y) * cosdf(CRot.x) * CZoom + Center.x;
    to.y = from.y;
    to.z = cosdf(CRot.y) * cosdf(CRot.x) * CZoom + Center.z;
    bombsketball_AngleGet(&from, &to, &result);
    bombsketball_PlayerObj[playerNo]->rot.y = result.z;
    ((PlayerAngleWork *) bombsketball_PlayerObj[playerNo]->data)->angle = 0.0f;
    to.x = sindf(CRot.y) * cosdf(CRot.x) * CZoom + Center.x;
    to.y = -sindf(CRot.x) * CZoom + Center.y;
    to.z = cosdf(CRot.y) * cosdf(CRot.x) * CZoom + Center.z;
    bombsketball_AngleGet(&from, &to, &result);
    work->zoomSpeed = -result.x / 15.0f;
    work->rotXSpeed = (360.0f - CRot.x) / 25.0f;
    work->rotYSpeed = -CRot.y / 25.0f;
    work->rotZSpeed = 0;
}

typedef struct { s32 turnNum; f32 zoomSpeed; f32 rotXSpeed; f32 rotYSpeed; f32 rotZSpeed; } WinCameraWork;

// Moves in and out until the picture has turned five times.
void bombsketball_WinCameraMain(omObjData *obj) {
    WinCameraWork *work = obj->data;
    f32 zoom = 400.0f;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (bombsketball_FlagCheck(bombsketball_PlayerFlags[i], 1) != 0 && GwPlayer[i].character == 5) {
            zoom = 470.0f;
        }
    }
    CZoom += work->zoomSpeed;
    CRot.y += work->rotYSpeed;
    CRot.z += work->rotZSpeed;
    if (CZoom < zoom) {
        if (!(work->turnNum & 1)) {
            if (work->turnNum == 0) {
                work->zoomSpeed = -126.3f;
            }
            work->turnNum++;
            work->zoomSpeed = -work->zoomSpeed;
        }
    }
    if (zoom + 252.6f - 1.0f < CZoom) {
        if (work->turnNum & 1) {
            work->turnNum++;
            work->zoomSpeed = -work->zoomSpeed;
        }
    }
    if (work->turnNum == 5) {
        bombsketball_SeqNo = 4;
        for (i = 0; i < 4; i++) {
            if (bombsketball_FlagCheck(bombsketball_PlayerFlags[i], 1) != 0) {
                bombsketball_FlagSet(&bombsketball_PlayerFlags[i], 0x400, 1);
            } else {
                bombsketball_FlagSet(&bombsketball_PlayerFlags[i], 0x1000, 1);
            }
        }
        omDelObj(obj);
    }
}

typedef struct { s32 time; char pad_04[0x10]; s32 state; f32 zoomSpeed; s32 zoomAccel; } OpeningCameraInitWork;
void bombsketball_OpeningCameraMain(omObjData *arg0);

void bombsketball_OpeningCameraInit(void) {
    omObjData *obj = omAddObj(0xE, 0, 0, -1, bombsketball_OpeningCameraMain);
    OpeningCameraInitWork *work;

    obj->data = work = HuMemAllocTag(0x20, 0x7918);
    work->time = 1;
    work->state = 0;
    work->zoomSpeed = 1.0f;
    work->zoomAccel = 0;
    bombsketball_FlagSet(&bombsketball_CameraFlags, 2, 1);
}

typedef struct { f32 values[6]; } CharValue;
typedef struct { s32 time; char pad_04[0x10]; u32 state; f32 zoomSpeed; f32 zoomAccel; } OpeningCameraWork;
extern u8 bombsketball_CharNo;

extern s16 bombsketball_BombSe;
// Starts close to player 1, then moves back to show the whole court.
void bombsketball_OpeningCameraMain(omObjData *obj) {
    CharValue x = { { 35.0f, 35.0f, 35.0f, 35.0f, 35.0f, 35.0f } };
    CharValue y = { { 78.0f, 85.0f, 80.0f, 79.0f, 83.0f, 80.0f } };
    CharValue z = { { -20.0f, -20.0f, -20.0f, -20.0f, -20.0f, -20.0f } };
    CharValue zoom = { { 200.0f, 220.0f, 220.0f, 200.0f, 230.0f, 230.0f } };
    OpeningCameraWork *work = obj->data;

    switch (work->state) {
        case 0:
            if (--work->time == 0) {
                bombsketball_CharNo = GwPlayer[0].character;
                work->state++;
                work->time = 22;
                Center.x = x.values[bombsketball_CharNo] + -200.0f;
                Center.y = y.values[bombsketball_CharNo];
                Center.z = z.values[bombsketball_CharNo] + 500.0f;
                CRot.x = 360.0f;
                CRot.y = 180.0f;
                CZoom = zoom.values[bombsketball_CharNo];
            }
            break;
        case 1:
            if (--work->time == 0) {
                bombsketball_BombSe = PlaySound(0x30B);
                work->state++;
                work->time = 8;
            }
            break;
        case 2:
            if (--work->time == 0) {
                PlayMusic(31);
                work->state++;
                work->time = 60;
            }
            break;
        case 3:
            if (--work->time == 0) {
                work->state++;
                work->time = 75;
            }
            break;
        case 4:
            CRot.y += 2.4f;
            if (CRot.y > 360.0f) {
                CRot.y = 0.0f;
            }
            CRot.x -= 0.28f;
            if (CRot.x < 339.0f) {
                CRot.x = 339.0f;
            }
            if (CZoom < 2130.0f) {
                CZoom += work->zoomSpeed;
                work->zoomSpeed += work->zoomAccel;
                work->zoomAccel += 0.03f;
                if (CZoom > 2130.0f) {
                    CZoom = 2130.0f;
                }
            }
            Center.x += (0.0f - (x.values[bombsketball_CharNo] + -200.0f)) / 75.0f;
            if (Center.x > 0.0f) {
                Center.x = 0.0f;
            }
            Center.y += (0.0f - y.values[bombsketball_CharNo]) / 75.0f;
            if (Center.y < 0.0f) {
                Center.y = 0.0f;
            }
            Center.z += (z.values[bombsketball_CharNo] + -1060.0f) / 75.0f;
            if (Center.z < -560.0f) {
                Center.z = -560.0f;
            }
            if (--work->time == 0) {
                CZoom = 2130.0f;
                CRot.x = 339.0f;
                CRot.y = 0.0f;
                CRot.z = 0.0f;
                Center.x = 0.0f;
                Center.y = 0.0f;
                Center.z = -560.0f;
                bombsketball_FlagSet(&bombsketball_CameraFlags, 2, 0);
                omDelObj(obj);
            }
            break;
    }
}

typedef struct { char pad_00[4]; s8 state; s8 floorNo; char pad_06[0x26]; } FloorWork;
extern omObjData *bombsketball_FloorObj;
void bombsketball_Dummy(void);
void bombsketball_TeamMarkInit(omObjData *arg0);

extern omObjData *MgFloorObjs[];
// Loads the floor and its textures.
void bombsketball_FloorInit(omObjData *obj) {
    FloorWork *work;
    void *data;

    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    obj->data = HuMemAllocTag(sizeof(FloorWork), 0x7918);
    bombsketball_FloorObj = obj;
    work = obj->data;
    obj->model[0] = ModelRead(0x3E0000, 0x699);
    obj->model[1] = ModelRead(0x3E0008, 0x689);
    data = DataReadTemp(0x27);
    HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, "00mt001s_IA44");
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    DataCloseTemp(data);
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = obj;
    memset(obj->data, 0, sizeof(FloorWork));
    work->state = 1;
    work->floorNo = 0;
    bombsketball_TeamMarkInit(obj);
    MgObjNoBounceSet(obj);
    obj->func_ptr = bombsketball_Dummy;
}

typedef struct {
    /* 0x00 */ s16 wall;
    /* 0x02 */ u16 brokenWall;
    /* 0x04 */ u16 pieces;
} WallModel;
void bombsketball_WallMain(omObjData *arg0);

void bombsketball_WallInit(omObjData *obj) {
    ((WallModel *) obj->model)->wall = LoadFormFile(0x3E0002, 0x299);
    ((WallModel *) obj->model)->brokenWall = LoadFormFile(0x3E0003, 0x29D);
    ((WallModel *) obj->model)->pieces = LoadFormFile(0x3E0007, 0x29D);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet((s16) ((WallModel *) obj->model)->brokenWall, 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet((s16) ((WallModel *) obj->model)->pieces, 0.0f, 0.0f, 0.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    obj->func_ptr = bombsketball_WallMain;
}

typedef struct {
    /* 0x00 */ s16 wall;
    /* 0x02 */ s16 brokenWall;
    /* 0x04 */ s16 pieces;
} WallMainModel;

// Shows the broken wall after a goal.
void bombsketball_WallMain(omObjData *obj) {
    if (bombsketball_FlagCheck(bombsketball_GoalF, 1) != 0) {
        Hu3DModelAttrChange(((WallMainModel *) obj->model)->wall, 4, 4);
        Hu3DModelAttrChange(((WallMainModel *) obj->model)->brokenWall, 4, 0);
        Hu3DModelAttrChange(((WallMainModel *) obj->model)->pieces, 4, 0);
        omDelObj(obj);
    }
}

void bombsketball_StandInit(omObjData *obj) {
    obj->data = HuMemAllocTag(0x6C, 0x7918);
    *obj->model = LoadFormFile(0x3E0004, 0x699);
    obj->func_ptr = NULL;
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    obj->func_ptr = bombsketball_Dummy;
}

void bombsketball_BasketMain(omObjData *arg0);

void bombsketball_BasketInit(omObjData *obj) {
    bombsketball_BasketObj = obj;
    obj->data = HuMemAllocTag(0x6C, 0x7918);
    *obj->model = LoadFormFile(0x3E0005, 0x699);
    obj->func_ptr = NULL;
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    bombsketball_GoalF = 0;
    obj->func_ptr = bombsketball_BasketMain;
}

typedef struct { char pad_00[0x40]; f32 speedY; char pad_44[4]; s32 holder; } BallGoalWork;
typedef struct { char pad_00[0x68]; BallGoalWork *ball; } BallGoalPtr;
// Never set, so it is model 0.
extern s16 bombsketball_UnusedModel;
// Lower half of BallPlayerNo.
extern s16 bombsketball_BallPlayerNoLow;
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
void bombsketball_GoalPosSet(void);

void bombsketball_ExplodeInit(omObjData *arg0);
// A ball that comes from above is a goal. From below it bounces off.
void bombsketball_BasketMain(omObjData *obj) {
    BallGoalWork *child;
    f32 dx;
    f32 dy;
    f32 dz;

    if (bombsketball_FlagCheck(bombsketball_BallFlags, 4) != 0) {
        return;
    }
    child = ((BallGoalPtr *) bombsketball_BallObj->data)->ball;
    if (child->holder != -1) {
        return;
    }
    dx = obj->trans.x + 0.0f - bombsketball_BallObj->trans.x;
    dy = obj->trans.y + 350.0f - bombsketball_BallObj->trans.y;
    dz = obj->trans.z + -560.0f - bombsketball_BallObj->trans.z;
    if (kmc_sqrtf(dx * dx + dy * dy + dz * dz) < 115.0 && bombsketball_FlagCheck(bombsketball_GoalF, 1) == 0) {
        if (dy <= -10.0f) {
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            bombsketball_FlagSet(&bombsketball_GoalF, 1, 1);
            Hu3DModelAttrChange(bombsketball_UnusedModel, 4, 0);
            ((void (*)(omObjData *)) bombsketball_ExplodeInit)(bombsketball_BallObj);
            if (bombsketball_FlagCheck(bombsketball_BallFlags, 8) != 0) {
                omVibrate(bombsketball_BallPlayerNoLow, 0xA, 0, 0xA);
            }
            bombsketball_GoalPosSet();
        } else if (child->speedY >= 0.0f) {
            child->speedY = -child->speedY;
        }
    }
}

typedef struct {
    /* 0x00 */ s16 mark1;
    /* 0x02 */ s16 mark2;
} TeamMarkModel;
extern omObjData *bombsketball_TeamMarkObj;
void bombsketball_TeamMarkMain(omObjData *arg0);

void bombsketball_TeamMarkInit(omObjData *obj) {
    omObjData *markObj;

    markObj = omAddObj(0xF, 2, 0, -1, bombsketball_TeamMarkMain);
    ((TeamMarkModel *) markObj->model)->mark1 = LoadFormFile(0x210001, 0x699);
    ((TeamMarkModel *) markObj->model)->mark2 = Hu3DModelLink(((TeamMarkModel *) markObj->model)->mark1);
    bombsketball_TeamMarkObj = markObj;
    Hu3DModelPosSet(((TeamMarkModel *) markObj->model)->mark1, 0.0f, 4.0f, 0.0f);
    Hu3DModelPosSet(((TeamMarkModel *) markObj->model)->mark2, 0.0f, 4.0f, 0.0f);
}

// Keeps the marks under the two players of the attacking team.
void bombsketball_TeamMarkMain(omObjData *obj) {
    s32 players[2];
    s32 count;
    s32 i;

    if (bombsketball_FlagCheck(bombsketball_BallFlags, 4) != 0) {
        Hu3DModelKill(obj->model[0]);
        omDelObj(obj);
        return;
    }
    count = 0;
    for (i = 0; i < 4; i++) {
        if (bombsketball_FlagCheck(bombsketball_PlayerFlags[i], 1) != 0) {
            players[count] = i;
            count++;
        }
    }
    omSetTra(obj, bombsketball_PlayerObj[players[0]]->trans.x, 4.0f, bombsketball_PlayerObj[players[0]]->trans.z);
    Hu3DModelPosSet(obj->model[1], bombsketball_PlayerObj[players[1]]->trans.x, 4.0f, bombsketball_PlayerObj[players[1]]->trans.z);
}

typedef struct {
    char pad_00[0xC];
    s32 oldX;
    s32 oldY;
    s32 oldZ;
    char pad_18[0x14];
    s32 playerNo;
    char pad_30[4];
    f32 heading;
    char pad_38[4];
    s32 timer;
    char pad_40[4];
    f32 fallSpeedOld;
    char pad_48[8];
    s32 padNo;
    char pad_54[4];
    s32 fallSpeedLog[30];
    f32 headingOld;
    s32 comTime;
    s32 comLevel;
    s32 comFlags;
    s32 comAngle;
    s32 teamIdx;
} PlayerExtraInit;
typedef struct {
    char pad_00[0x38];
    f32 fallSpeed;
    f32 angle;
    char pad_40[8];
    f32 radius;
    char pad_4C[4];
    s16 flags;
    char pad_52[4];
    s8 padNo;
    char pad_57[9];
    s32 cameraAngle;
    char pad_64[0x4D];
    s8 throwTo;
    char pad_B2[0x32];
    PlayerExtraInit *extra;
} PlayerInitWork;
void MgPlayerPunchReachSet(omObjData *arg0, f32 arg1);
void bombsketball_PlayerMain(omObjData *arg0);
void bombsketball_ComModeInit();
void bombsketball_ComTargetRandSet(omObjData *arg0);
void MgPlayerHitFlagSet(omObjData *obj, u8 index, s8 value);

extern s8 ContStkY[4];
extern u16 ContBtn[4];
// Loads the character with the motions and sets the start values.
void bombsketball_PlayerCreate(omObjData *obj, s32 playerNo) {
    f32 posX[4] = {-200.0f, 200.0f, -200.0f, 200.0f};
    f32 posZ[4] = {500.0f, 500.0f, 200.0f, 200.0f};
    f32 rotY[4] = {180.0f, 180.0f, 0.0f, 0.0f};
    PlayerInitWork *work;
    PlayerExtraInit *extra;
    u32 file;
    s32 lowFile;
    s32 slot;
    s32 i;

    bombsketball_CharNo = GwPlayer[playerNo].character;
    bombsketball_PlayerFlags[playerNo] = 0;
    if (GwPlayer[playerNo].group == 0) {
        bombsketball_FlagSet(&bombsketball_PlayerFlags[playerNo], 1, 1);
    }
    file = CharFileNoTbl[bombsketball_CharNo].motionDir;
    lowFile = CharFileNoTbl[bombsketball_CharNo].model[1];
    MgPlayerCreate(obj, file, lowFile, playerNo, 0x699, 0x699);
    slot = 0;
    if (bombsketball_FlagCheck(bombsketball_PlayerFlags[playerNo], 1) != 0) {
        slot = bombsketball_AttackNum;
    } else {
        slot += 2;
        slot += bombsketball_DefendNum;
    }
    omSetTra(obj, posX[slot], 0.0f, posZ[slot]);
    if (bombsketball_FlagCheck(bombsketball_PlayerFlags[playerNo], 1) != 0) {
        bombsketball_AttackNum++;
    } else {
        bombsketball_DefendNum++;
    }
    work = obj->data;
    extra = work->extra = HuMemAllocTag(sizeof(PlayerExtraInit), 31000);
    extra->padNo = work->padNo;
    obj->model[3] = LoadFormFile(0x19, 0x68D);
    obj->model[4] = LoadFormFile(0x1A, 0x68D);
    MgPlayerMotionRegisterData(obj, 0, file, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, file | 1, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, file | 3, 1, 0);
    MgPlayerMotionRegisterData(obj, 6, file | 5, 1, 19);
    if (rand8() & 1) {
        MgPlayerMotionRegisterData(obj, 13, file | 0xF, 1, 120);
    } else {
        MgPlayerMotionRegisterData(obj, 13, file | 0x38, 1, 120);
    }
    if (rand8() & 1) {
        MgPlayerMotionRegisterData(obj, 14, file | 0x10, 1, 120);
    } else {
        MgPlayerMotionRegisterData(obj, 14, file | 0x3C, 1, 120);
    }
    MgPlayerMotionRegisterData(obj, 5, file | 4, 0, 0);
    MgPlayerMotionRegisterData(obj, 21, file | 0x62, 0, 0);
    MgPlayerMotionRegisterData(obj, 20, file | 0x5F, 2, 0);
    MgPlayerMotionRegisterData(obj, 30, file | 0x63, 0, 0);
    MgPlayerMotionRegisterData(obj, 31, file | 0x64, 0, 0);
    MgPlayerMotionRegisterData(obj, 35, file | 0x4F, 1, 0);
    MgPlayerMotionRegisterData(obj, 36, file | 0x72, 1, 0);
    MgPlayerMotionRegisterData(obj, 37, file | 0x73, 1, 0);
    MgPlayerMotionRegisterData(obj, 38, file | 0x24, 2, 0);
    MgPlayerMotionRegisterData(obj, 40, file | 0x50, 2, 0);
    MgPlayerMotionRegisterData(obj, 41, file | 0x51, 2, 0);
    work->radius = 60.0f;
    work->fallSpeed = 1000.0f;
    work->flags = 0;
    work->cameraAngle = 0;
    work->throwTo = -1;
    work->angle = rotY[slot];
    MgPlayerPunchReachSet(obj, 20.0f);
    extra->playerNo = playerNo;
    extra->fallSpeedOld = 1000.0f;
    extra->timer = 0;
    extra->oldX = 0;
    extra->oldY = 0;
    extra->oldZ = 0;
    extra->comTime = 0;
    extra->comFlags = 0;
    extra->comAngle = 0;
    extra->heading = 0.0f;
    extra->headingOld = extra->heading;
    if (bombsketball_FlagCheck(bombsketball_PlayerFlags[playerNo], 1) != 0) {
        extra->teamIdx = bombsketball_AttackIdx;
        bombsketball_AttackIdx++;
    } else {
        extra->teamIdx = bombsketball_DefendIdx;
        bombsketball_DefendIdx++;
    }
    if (!(GwPlayer[playerNo].flags & 1)) {
        extra->comLevel = 1;
    } else {
        switch (GwPlayer[playerNo].cpu_difficulty) {
            case 0:
                extra->comLevel = 0;
                break;
            case 1:
                extra->comLevel = 1;
                break;
            case 2:
                extra->comLevel = 2;
                break;
            case 3:
                extra->comLevel = 3;
                break;
        }
    }
    bombsketball_ComModeInit(extra, 0);
    bombsketball_ComTargetRandSet(extra);
    bombsketball_PlayerObj[playerNo] = obj;
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerObjs[MgPlayerNum++] = obj;
    MgPlayerMotionSet(obj, 0);
    ContStkX[work->padNo] = ContStkY[work->padNo] = 0;
    ContBtn[work->padNo] &= 0x7FFF;
    ContBtnTrg[work->padNo] &= 0x7FFF;
    switch (GwPlayer[playerNo].cpu_difficulty) {
        case 0:
            extra->comLevel = 0;
            break;
        case 1:
            extra->comLevel = 1;
            break;
        case 2:
            extra->comLevel = 2;
            break;
        case 3:
            extra->comLevel = 3;
            break;
    }
    mgPlayStat = 0;
    obj->func_ptr = bombsketball_PlayerMain;
    for (i = 0; i < 30; i++) {
        extra->fallSpeedLog[i] = 0;
    }
}

typedef struct {
    char pad_00[0x98];
    u16 unk_98;
} MotData;
// holder = number of the player who has the ball, or -1.
typedef struct {
    char pad_00[0x48];
    s32 holder;
} BallHolderWork;
// comFlags: 1 = throws the ball, 2 = keeps on running, 4 = shoots at the basket.
typedef struct {
    char pad_00[0xC];
    Vec posOld;
    char pad_18[0x14];
    s32 playerNo;
    char pad_30[4];
    f32 heading;
    f32 fallSpeed;
    char pad_3C[8];
    f32 fallSpeedOld;
    char pad_48[0x88];
    f32 headingOld;
    char pad_D4[8];
    s32 comFlags;
} PlayerExtra;
// fallSpeed is 1000 while the player stands on the ground.
typedef struct {
    char pad_00[0x38];
    f32 fallSpeed;
    f32 angle;
    f32 speed;
    char pad_44[4];
    f32 radius;
    char pad_4C[0xA];
    s8 padNo;
    char pad_57[9];
    f32 cameraAngle;
    char pad_64[4];
    BallHolderWork *ball;
    char pad_6C[0x6C];
    MotData *motData;
    char pad_DC[8];
    PlayerExtra *extra;
} PlayerWork;
extern f32 MgSpeedStop;
extern s16 bombsketball_BallSe;
void MgPlayerGrabEnd(omObjData *obj);
f32 Hu3DMotionTimeGet(s16 modelId);
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);
void Hu3DMotionOverlaySet(s16 modelId, s16 motion, s16 attr);
void Hu3DMotionOverlayClear(s16 modelId);
void bombsketball_PassStart(omObjData *arg0);
void bombsketball_ShootStart(omObjData *arg0);
void bombsketball_TeamSwap(void);
void bombsketball_PostHitCheck(omObjData *arg0);
void bombsketball_ComMain(omObjData *arg0);
f32 bombsketball_BasketDistGet(omObjData *arg0);
f32 bombsketball_RunAngleGet(omObjData *arg0);
typedef struct { char pad_00[0x38]; f32 fallSpeed; char pad_3C[0x1C]; f32 log[31]; } FallSpeedLogWork;
void bombsketball_FallSpeedLogAdd(FallSpeedLogWork *arg0);
void bombsketball_GoalPosMove(omObjData *arg0);
void bombsketball_BallCatch(omObjData *arg0, s32 arg1);
s32 MgPlayerStateGet(omObjData *obj);

// Runs one player in every frame.
void bombsketball_PlayerMain(omObjData *obj) {
    Vec from;
    Vec to;
    Vec result;
    PlayerWork *work = obj->data;
    PlayerExtra *extra = work->extra;
    BallHolderWork *ball;
    s32 motionFlags;
    u16 state;
    s16 motion;
    f32 angle;
    f32 power;
    f32 heading;
    f32 x;
    f32 y;
    f32 z;

    extra->fallSpeed = work->fallSpeed;
    MgPlayerStateGet(obj);
    ball = NULL;
    if (bombsketball_FlagCheck(bombsketball_BallFlags, 4) == 0) {
        ball = ((PlayerWork *) bombsketball_BallObj->data)->ball;
    }
    work->cameraAngle = CRot.y;
    from.x = obj->trans.x;
    from.y = obj->trans.y;
    from.z = obj->trans.z;
    to.x = Center.x + sindf(CRot.y) * cosdf(CRot.x) * CZoom;
    to.y = -sindf(CRot.x) * CZoom + Center.y;
    to.z = cosdf(CRot.y) * cosdf(CRot.x) * CZoom + Center.z;
    bombsketball_AngleGet(&from, &to, &result);
    if (result.x < work->radius * 3.0f) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
    } else {
        Hu3DModelAttrChange(obj->model[0], 4, 0);
    }
    if (bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 2) == 0) {
        if (GwPlayer[extra->playerNo].flags & 1) {
            ContStkX[work->padNo] = 0;
            ContStkY[work->padNo] = 0;
            ContBtn[work->padNo] = 0;
            ContBtnTrg[work->padNo] = 0;
            if (bombsketball_FlagCheck(bombsketball_BallFlags, 4) == 0) {
                bombsketball_ComMain(obj);
            }
        }
        if (bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 0x20000) != 0) {
            ContStkX[work->padNo] = 0;
            ContStkY[work->padNo] = 0;
            ContBtn[work->padNo] = 0;
            ContBtnTrg[work->padNo] = 0;
            bombsketball_GoalPosMove(obj);
        }
        if (bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 0x40000) != 0) {
            ContStkX[work->padNo] = 0;
            ContStkY[work->padNo] = 0;
            ContBtn[work->padNo] = 0;
            ContBtnTrg[work->padNo] = 0;
        }
        MgPlayerMain(obj);
        if (work->angle >= 360.0f) {
            angle = work->angle - 360.0f;
        } else {
            angle = work->angle;
            if (angle < 0.0f) {
                angle += 360.0f;
            }
        }
        work->angle = angle;
        if (bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 1) != 0 && bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 0x200) == 0) {
            obj->trans.y += 3.0f;
        }
        motionFlags = MgPlayerStateGet(obj);
        state = motionFlags;
        if (bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 0x4000) != 0) {
            if (bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 0x8000) != 0) {
                MgPlayerMotionSwap(obj, 0, 35);
                MgPlayerMotionSwap(obj, 1, 36);
                MgPlayerMotionSwap(obj, 2, 37);
                bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 0x8000, 0);
                if (state & 2) {
                    MgPlayerMotionForce(obj, 0);
                }
                if (state & 4) {
                    MgPlayerMotionForce(obj, 2);
                }
            }
            if (work->fallSpeed != 1000.0f && extra->fallSpeedOld == 1000.0f) {
                if (work->motData->unk_98 & 4) {
                    motion = obj->motion[38] & 0x3FFF;
                } else {
                    motion = Hu3DModelMotionGet(obj->motion[38] & 0x3FFF);
                }
                Hu3DMotionOverlaySet(obj->model[0], motion, 2);
                bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 0x100, 1);
                MgPlayerMotionSwap(obj, 20, 40);
            }
            if ((state & 6) && (Hu3DMotionTimeGet(obj->model[0]) == 12.0f || Hu3DMotionTimeGet(obj->model[0]) == 34.0f || Hu3DMotionTimeGet(obj->model[0]) == 56.0f)) {
                bombsketball_BallSe = PlaySound(780);
            }
        } else if (bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 0x8000) != 0) {
            MgPlayerMotionSwap(obj, 0, 35);
            MgPlayerMotionSwap(obj, 1, 36);
            MgPlayerMotionSwap(obj, 2, 37);
            bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 0x8000, 0);
            if (state & 2) {
                MgPlayerMotionForce(obj, 0);
            }
        } else if (mgPlayStat == 0 || (mgPlayStat == 1 && bombsketball_SeqNo == 2 && bombsketball_FlagCheck(bombsketball_BallFlags, 4) == 0)) {
            x = obj->trans.x - bombsketball_BallObj->trans.x;
            y = obj->trans.y - bombsketball_BallObj->trans.y;
            z = obj->trans.z - bombsketball_BallObj->trans.z;
            if (kmc_sqrtf(x * x + y * y + z * z) < 90.0 && ball->holder == -1) {
                bombsketball_BallCatch(bombsketball_BallObj, extra->playerNo);
                if (bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 1) == 0) {
                    bombsketball_TeamSwap();
                }
            }
        }
        if (work->fallSpeed != 1000.0f && bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 0x4000) != 0 && (ContBtnTrg[work->padNo] & 0x4000) && bombsketball_FlagCheck(bombsketball_BallFlags, 4) == 0 && bombsketball_BasketDistGet(obj) < 150.0f) {
            MgPlayerMotionSwap(obj, 20, 41);
            bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 0x40, 1);
            bombsketball_FlagSet(&bombsketball_BallFlags, 8, 1);
        }
        if (work->fallSpeed == 1000.0f && extra->fallSpeedOld != 1000.0f) {
            Hu3DMotionOverlayClear(obj->model[0]);
            bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 0x100, 0);
            bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 0x40, 0);
            MgPlayerMotionSwap(obj, 20, 40);
        }
        if (work->fallSpeed == 1000.0f || bombsketball_SeqNo == 4) {
            if (bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 0x200) != 0) {
                if (Hu3DMotionTimeGet(obj->model[0]) >= Hu3DModelMotionMaxTimeGet(obj->model[0])) {
                    bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 0x200, 0);
                    bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 0x20, 1);
                    bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 2, 1);
                }
            } else {
                if (bombsketball_IslandF == 0.0f && bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 0x400) != 0) {
                    work->speed = MgSpeedStop;
                    if (bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 0x8000) != 0) {
                        MgPlayerMotionSwap(obj, 0, 35);
                        MgPlayerMotionSwap(obj, 1, 36);
                        MgPlayerMotionSwap(obj, 2, 37);
                    }
                    MgPlayerGrabEnd(obj);
                    MgPlayerMotionForce(obj, 13);
                    bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 0x200, 1);
                    bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 0x4000, 0);
                    bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 0x400, 0);
                    work->angle = 0.0f;
                }
                if (bombsketball_IslandF == 0.0f && bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 0x1000) != 0) {
                    work->speed = MgSpeedStop;
                    if (bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 0x8000) != 0) {
                        MgPlayerMotionSwap(obj, 0, 35);
                        MgPlayerMotionSwap(obj, 1, 36);
                        MgPlayerMotionSwap(obj, 2, 37);
                    }
                    MgPlayerGrabEnd(obj);
                    MgPlayerMotionForce(obj, 14);
                    bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 0x200, 1);
                    bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 0x4000, 0);
                    bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 0x1000, 0);
                }
            }
        } else if (bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 0x400) != 0 || bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 0x1000) != 0) {
            heading = bombsketball_RunAngleGet(obj);
            extra->heading = heading;
            power = 60.0f;
            ContStkX[work->padNo] = sindf(heading) * power;
            ContStkY[work->padNo] = cosdf(heading) * -power;
        }
        if (state & 0x80) {
            if (bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 0x800) == 0) {
                if (work->fallSpeed != 1000.0f) {
                    bombsketball_ShootStart(obj);
                } else {
                    bombsketball_PassStart(obj);
                }
                bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 0x800, 1);
                bombsketball_FlagSet(&extra->comFlags, 1, 1);
            }
        } else {
            bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 0x800, 0);
        }
        if (bombsketball_FlagCheck(bombsketball_GoalF, 1) == 0) {
            bombsketball_PostHitCheck(obj);
        }
        extra->fallSpeedOld = work->fallSpeed;
        extra->posOld.x = obj->trans.x;
        extra->posOld.y = obj->trans.y;
        extra->posOld.z = obj->trans.z;
        bombsketball_FallSpeedLogAdd(extra);
        extra->headingOld = extra->heading;
    }
}

void bombsketball_Player0Init(s32 winId) {
    bombsketball_PlayerCreate(winId, 0);
}

void bombsketball_Player1Init(omObjData *obj) {
    bombsketball_PlayerCreate(obj, 1);
}

void bombsketball_Player2Init(omObjData *obj) {
    bombsketball_PlayerCreate(obj, 2);
}

void bombsketball_Player3Init(omObjData *obj) {
    bombsketball_PlayerCreate(obj, 3);
}

extern s32 bombsketball_PartnerNo;

// Another player of the attacking team, or -1.
s32 bombsketball_PartnerGet(s32 playerNo) {
    s32 i;

    bombsketball_PartnerNo = -1;
    for (i = 0; i < 4; i++) {
        if ((i != playerNo) && (bombsketball_FlagCheck(bombsketball_PlayerFlags[i], 1) != 0)) {
            bombsketball_PartnerNo = i;
            break;
        }
    }
    return bombsketball_PartnerNo;
}

typedef struct { char pad_00[0x2C]; s32 playerNo; char pad_30[0xB0]; f32 comAngle; } PassExtra;
typedef struct { char pad_00[0x3C]; f32 angle; char pad_40[0xA4]; PassExtra *extra; } PassWork;
extern f32 bombsketball_ThrowSpeed;

// Aims at the partner if that player is about in front.
void bombsketball_PassStart(omObjData *obj) {
    PassWork *work = obj->data;
    PassExtra *extra = work->extra;
    Vec from;
    Vec to;
    Vec result;
    s32 target = bombsketball_PartnerGet(extra->playerNo);

    from.x = obj->trans.x;
    from.y = obj->trans.y;
    from.z = obj->trans.z;
    to.x = bombsketball_PlayerObj[target]->trans.x;
    to.y = bombsketball_PlayerObj[target]->trans.y;
    to.z = bombsketball_PlayerObj[target]->trans.z;
    bombsketball_AngleGet(&from, &to, &result);
    if (GwPlayer[extra->playerNo].flags & 1) {
        work->angle = extra->comAngle;
    }
    bombsketball_ThrowSpeed = 27.0f;
    if (result.z - work->angle >= -20.0f && result.z - work->angle < 20.0f) {
        work->angle = result.z;
        extra->comAngle = result.z;
        if (result.x <= 647.0f) {
            bombsketball_ThrowSpeed = result.x / 23.96f;
        }
    }
}

typedef struct {
    /* 0x00 */ char pad_00[60];
    /* 0x3C */ f32 angle;
} ShootWork;

// Turns the player to the basket for a throw.
void bombsketball_ShootStart(omObjData *obj) {
    Vec from;
    Vec to;
    Vec result;
    ShootWork *work;

    work = obj->data;
    from.x = obj->trans.x;
    from.y = obj->trans.y;
    from.z = obj->trans.z;
    to.x = bombsketball_BasketObj->trans.x + 0.0f;
    to.y = obj->trans.y;
    to.z = bombsketball_BasketObj->trans.z + -560.0f;
    bombsketball_AngleGet(&from, &to, &result);
    work->angle = result.z;
    bombsketball_ThrowSpeed = 12.0f;
}

// Changes which team attacks.
void bombsketball_TeamSwap(void) {
    s32 unused[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        if (bombsketball_FlagCheck(bombsketball_PlayerFlags[i], 1) != 0) {
            bombsketball_FlagSet(&bombsketball_PlayerFlags[i], 1, 0);
        } else {
            bombsketball_FlagSet(&bombsketball_PlayerFlags[i], 1, 1);
        }
        bombsketball_FlagSet(&bombsketball_PlayerFlags[i], 0x80, 1);
        unused[i] = 0;
    }
}

// Pushes a player away from the basket and from the four posts.
void bombsketball_PostHitCheck(omObjData *obj) {
    f32 x;
    f32 y;
    f32 z;

    {
        f32 z;
        x = bombsketball_BasketObj->trans.x + 0.0f - obj->trans.x;
        y = bombsketball_BasketObj->trans.y + 250.0f - obj->trans.y;
        z = bombsketball_BasketObj->trans.z + -560.0f - obj->trans.z;
        if (kmc_sqrtf((x * x) + (y * y) + (z * z)) < 125.0f) {
            if (x >= 0.0f) {
                obj->trans.x -= 30.0f;
            } else {
                obj->trans.x += 30.0f;
            }
            if (z >= 0.0f) {
                obj->trans.z -= 30.0f;
            } else {
                obj->trans.z += 30.0f;
            }
        }
    }
    x = -430.0f - obj->trans.x;
    y = 170.0f - obj->trans.y;
    z = -560.0f - obj->trans.z;
    if (kmc_sqrtf((x * x) + (y * y) + (z * z)) < 90.0f) {
        if (x >= 0.0f) {
            obj->trans.x -= 30.0f;
        } else {
            obj->trans.x += 30.0f;
        }
        obj->trans.z += 30.0f;
    }
    x = 430.0f - obj->trans.x;
    y = 170.0f - obj->trans.y;
    z = -560.0f - obj->trans.z;
    if (kmc_sqrtf((x * x) + (y * y) + (z * z)) < 90.0f) {
        if (x >= 0.0f) {
            obj->trans.x -= 30.0f;
        } else {
            obj->trans.x += 30.0f;
        }
        obj->trans.z += 30.0f;
    }
    x = -610.0f - obj->trans.x;
    y = 170.0f - obj->trans.y;
    z = 50.0f - obj->trans.z;
    if (kmc_sqrtf((x * x) + (y * y) + (z * z)) < 90.0f) {
        obj->trans.x += 30.0f;
        if (z >= 0.0f) {
            obj->trans.z -= 30.0f;
        } else {
            obj->trans.z += 30.0f;
        }
    }
    x = 610.0f - obj->trans.x;
    y = 170.0f - obj->trans.y;
    z = 50.0f - obj->trans.z;
    if (kmc_sqrtf((x * x) + (y * y) + (z * z)) < 90.0f) {
        obj->trans.x -= 30.0f;
        if (z >= 0.0f) {
            obj->trans.z -= 30.0f;
        } else {
            obj->trans.z += 30.0f;
        }
    }
}

typedef struct { char pad_00[0x24]; f32 targetX; f32 targetZ; s32 playerNo; char pad_30[0xA4]; s32 comTime; s32 comLevel; s32 comFlags; f32 comAngle; } ComExtra;
typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; char pad_40[0xA4]; ComExtra *extra; } ComWork;
typedef struct { char pad_00[0x68]; BallHolderWork *ball; } BallPtrWork;
int abs(int);
void bombsketball_ComStickSet(omObjData *arg0);
void bombsketball_ComPushB(omObjData *obj);
void bombsketball_ComDefend(omObjData *arg0);
void bombsketball_ComAttack(omObjData *arg0);

// Chooses the direction and the buttons of a computer player.
void bombsketball_ComMain(omObjData *obj) {
    Vec from;
    Vec to;
    Vec result;
    ComWork *work;
    ComExtra *extra;
    BallHolderWork *ball;
    omObjData **target;
    s32 partnerNo;
    omObjData **table;

    if (bombsketball_FlagCheck(bombsketball_BallFlags, 4) != 0 || mgPlayStat == 0) {
        return;
    }
    work = obj->data;
    extra = work->extra;
    ball = ((BallPtrWork *) bombsketball_BallObj->data)->ball;
    if (bombsketball_FlagCheck(extra->comFlags, 2) != 0) {
        work->angle = extra->comAngle;
        bombsketball_ComStickSet(obj);
        if (--extra->comTime == 0) {
            bombsketball_FlagSet(&extra->comFlags, 2, 0);
        }
    } else if (bombsketball_FlagCheck(extra->comFlags, 1) != 0) {
        work->angle = extra->comAngle;
        bombsketball_ComPushB(obj);
    } else if (bombsketball_FlagCheck(extra->comFlags, 4) != 0) {
        work->angle = extra->comAngle;
        if (--extra->comTime == 0) {
            bombsketball_ComPushB(obj);
            bombsketball_FlagSet(&extra->comFlags, 4, 0);
        }
    } else if (ball->holder == extra->playerNo) {
        bombsketball_ComAttack(obj);
    } else {
        partnerNo = bombsketball_PartnerGet(extra->playerNo);
        if (bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 1) != 0 && ball->holder == partnerNo) {
            table = bombsketball_PlayerObj;
            target = &table[ball->holder];
            if (bombsketball_FlagCheck(((ComWork *) (*target)->data)->extra->comFlags, 1) == 0) {
                extra->targetX = -(*target)->trans.x;
                extra->targetZ = -abs((s32) (*target)->trans.z);
                from.x = obj->trans.x;
                from.y = 0.0f;
                from.z = obj->trans.z;
                to.x = extra->targetX;
                to.y = 0.0f;
                to.z = extra->targetZ;
                bombsketball_AngleGet(&from, &to, &result);
                work->angle = result.z;
                bombsketball_ComStickSet(obj);
            }
        } else if (ball->holder == -1) {
            extra->targetX = bombsketball_BallObj->trans.x;
            extra->targetZ = bombsketball_BallObj->trans.z;
            from.x = obj->trans.x;
            from.y = 0.0f;
            from.z = obj->trans.z;
            to.x = extra->targetX;
            to.y = 0.0f;
            to.z = extra->targetZ;
            bombsketball_AngleGet(&from, &to, &result);
            if (work->fallSpeed == 1000.0f) {
                work->angle = result.z;
                bombsketball_ComStickSet(obj);
            }
        } else {
            bombsketball_ComDefend(obj);
        }
    }
}

typedef struct {
    char pad_00[0x2C];
    s32 playerNo;
    char pad_30[0xA4];
    s32 comTime;
    s32 comLevel;
    s32 comFlags;
    f32 comAngle;
} ComAttackExtra;
typedef struct {
    char pad_00[0x38];
    f32 fallSpeed;
    f32 angle;
    char pad_40[0xA4];
    ComAttackExtra *extra;
} ComAttackWork;
f32 bombsketball_PlayerDistGet(omObjData *a, omObjData *b);
void bombsketball_ComPushA(omObjData *arg0);
f32 bombsketball_BasketDistSqGet(omObjData *arg0);

// A computer player with the ball: shoots, passes, or runs away from the other team.
void bombsketball_ComAttack(omObjData *obj) {
    Vec from;
    Vec to;
    Vec result;
    s32 nearNo[4];
    f32 ranges[4] = { 400.0f, 300.0f, 200.0f, 100.0f };
    s32 chances[4][2] = { { 3, 5 }, { 3, 7 }, { 2, 7 }, { 2, 9 } };
    ComAttackWork *work;
    ComAttackExtra *extra;
    u16 state;
    s32 target;
    s32 count;
    s32 rnd;
    s32 i;

    work = obj->data;
    state = MgPlayerStateGet(obj);
    extra = work->extra;
    from.x = obj->trans.x;
    from.y = 0.0f;
    from.z = obj->trans.z;
    to.x = bombsketball_BasketObj->trans.x + 0.0f;
    to.y = 0.0f;
    to.z = bombsketball_BasketObj->trans.z + -560.0f;
    bombsketball_AngleGet(&from, &to, &result);
    if (result.x < ranges[extra->comLevel]) {
        if (work->fallSpeed == 1000.0f) {
            work->angle = result.z;
            bombsketball_ComPushA(obj);
            bombsketball_FlagSet(&extra->comFlags, 4, 1);
            extra->comTime = 3;
            extra->comAngle = result.z;
            bombsketball_UnusedValue = 0;
        } else if (--extra->comTime == 0) {
            bombsketball_ComPushB(obj);
        }
    } else {
        count = 0;
        for (i = 0; i < 4; i++) {
            if (bombsketball_FlagCheck(bombsketball_PlayerFlags[i], 1) == 0 && bombsketball_PlayerDistGet(obj, bombsketball_PlayerObj[i]) < 200.0f) {
                nearNo[count++] = i;
            }
        }
        if (count == 2) {
            target = bombsketball_PartnerGet(extra->playerNo);
            to.x = bombsketball_PlayerObj[target]->trans.x;
            to.y = 0.0f;
            to.z = bombsketball_PlayerObj[target]->trans.z;
            bombsketball_AngleGet(&from, &to, &result);
            if (work->fallSpeed == 1000.0f && !(state & 0x80)) {
                work->angle = result.z;
                bombsketball_FlagSet(&extra->comFlags, 1, 1);
                target = bombsketball_PartnerGet(extra->playerNo);
                to.x = bombsketball_PlayerObj[target]->trans.x;
                to.y = 0.0f;
                to.z = bombsketball_PlayerObj[target]->trans.z;
                bombsketball_AngleGet(&from, &to, &result);
                work->angle = result.z;
                extra->comTime = 0;
                extra->comAngle = result.z;
            }
        } else if (count == 1) {
            to.x = bombsketball_PlayerObj[nearNo[0]]->trans.x;
            to.y = 0.0f;
            to.z = bombsketball_PlayerObj[nearNo[0]]->trans.z;
            bombsketball_AngleGet(&from, &to, &result);
            if (result.z - work->angle >= -45.0f && result.z - work->angle < 45.0f) {
                bombsketball_ComPushA(obj);
                work->angle = result.z;
                bombsketball_ComStickSet(obj);
            } else if (work->fallSpeed == 1000.0f) {
                rnd = rand8() & 0xF;
                if (rnd < chances[extra->comLevel][0]) {
                    work->angle = result.z + 180.0f >= 360.0f ? result.z + 180.0f - 360.0f : (result.z + 180.0f < 0.0f ? result.z + 180.0f + 360.0f : result.z + 180.0f);
                    bombsketball_ComStickSet(obj);
                    bombsketball_FlagSet(&extra->comFlags, 2, 1);
                    extra->comAngle = result.z;
                    extra->comTime = 30;
                } else if (rnd < chances[extra->comLevel][1]) {
                    target = bombsketball_PartnerGet(extra->playerNo);
                    if (bombsketball_BasketDistSqGet(bombsketball_PlayerObj[target]) < bombsketball_BasketDistSqGet(obj)) {
                        to.x = bombsketball_PlayerObj[target]->trans.x;
                        to.y = 0.0f;
                        to.z = bombsketball_PlayerObj[target]->trans.z;
                        bombsketball_AngleGet(&from, &to, &result);
                        bombsketball_FlagSet(&extra->comFlags, 1, 1);
                        extra->comAngle = result.z;
                    }
                } else {
                    to.x = bombsketball_BasketObj->trans.x + 0.0f;
                    to.y = 0.0f;
                    to.z = bombsketball_BasketObj->trans.z + -560.0f;
                    bombsketball_AngleGet(&from, &to, &result);
                    work->angle = result.z;
                    bombsketball_ComStickSet(obj);
                    bombsketball_FlagSet(&extra->comFlags, 2, 1);
                    extra->comAngle = result.z;
                    extra->comTime = 30;
                }
            }
        } else if (work->fallSpeed == 1000.0f) {
            work->angle = result.z;
            bombsketball_ComStickSet(obj);
        }
    }
}

// comMode: 0 = runs at the player with the ball, 1 = runs between that player and the basket.
typedef struct { char pad_00[0x24]; f32 targetX; f32 targetZ; char pad_2C[0x10]; s32 timer; char pad_40[0x14]; s32 comMode; char pad_58[0x80]; s32 comLevel; } ComDefendExtra;
typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; char pad_40[0xA4]; ComDefendExtra *extra; } ComDefendWork;
typedef struct { char pad_00[0x68]; BallHolderWork *ball; } ComBallPtrWork;

// A computer player goes after the player with the ball.
void bombsketball_ComDefend(omObjData *obj) {
    Vec from;
    Vec to;
    Vec result;
    ComDefendWork *work = obj->data;
    ComDefendExtra *extra = work->extra;
    BallHolderWork *ball = ((ComBallPtrWork *) bombsketball_BallObj->data)->ball;
    f32 x;
    f32 z;
    f32 dist;

    from.x = obj->trans.x;
    from.y = 0.0f;
    from.z = obj->trans.z;
    to.x = bombsketball_PlayerObj[ball->holder]->trans.x;
    to.y = 0.0f;
    to.z = bombsketball_PlayerObj[ball->holder]->trans.z;
    bombsketball_AngleGet(&from, &to, &result);
    if (result.x < 200.0) {
        work->angle = result.z;
        bombsketball_ComPushB(obj);
        return;
    }
    if (--extra->timer == 0) {
        if (extra->comMode == 1) {
            extra->timer = 30;
            extra->comMode = 0;
        } else {
            extra->timer = 90;
            extra->comMode = 1;
        }
        return;
    }
    if (extra->comMode == 0) {
        x = rand8() % (extra->comLevel + 1) * 30 - (extra->comLevel + 1) * 15;
        z = rand8() % (extra->comLevel + 1) * 30 - (extra->comLevel + 1) * 15;
        extra->targetX = x += bombsketball_PlayerObj[ball->holder]->trans.x;
        extra->targetZ = z += bombsketball_PlayerObj[ball->holder]->trans.z;
    } else {
        from.x = bombsketball_PlayerObj[ball->holder]->trans.x;
        from.y = 0.0f;
        from.z = bombsketball_PlayerObj[ball->holder]->trans.z;
        to.x = bombsketball_BasketObj->trans.x + 0.0f;
        to.y = 0.0f;
        to.z = bombsketball_BasketObj->trans.z + -560.0f;
        bombsketball_AngleGet(&from, &to, &result);
        dist = result.x;
        dist *= 0.4f;
        extra->targetX = bombsketball_PlayerObj[ball->holder]->trans.x + dist * sindf(result.z);
        extra->targetZ = bombsketball_PlayerObj[ball->holder]->trans.z + dist * cosdf(result.z);
    }
    from.x = obj->trans.x;
    from.y = 0.0f;
    from.z = obj->trans.z;
    to.x = extra->targetX;
    to.y = 0.0f;
    to.z = extra->targetZ;
    bombsketball_AngleGet(&from, &to, &result);
    if (work->fallSpeed == 1000.0f) {
        work->angle = result.z;
        bombsketball_ComStickSet(obj);
    }
}

extern f32 bombsketball_PlayerDist;

f32 bombsketball_PlayerDistGet(omObjData *a, omObjData *b) {
    return bombsketball_PlayerDist = sqrtf((a->trans.x - b->trans.x) * (a->trans.x - b->trans.x) + (a->trans.z - b->trans.z) * (a->trans.z - b->trans.z));
}

typedef struct { s32 values[32]; } UnusedTbl;
typedef struct { char pad_00[0x3C]; s32 timer; char pad_40[0x14]; s32 comMode; } ComModeWork;

// Clears the state of a computer player.
void bombsketball_ComModeInit(ComModeWork *extra) {
    // Never used. Only the size of the stack frame in the ROM asks for it.
    s32 unused[4];
    UnusedTbl table = { {
        0, 1, 2, 3, 2, 3, 2, 0,
        0, 1, 2, 3, 0, 1, 2, 3,
        0, 1, 2, 3, 0, 1, 0, 2,
        0, 1, 2, 3, 0, 1, 0, 2
    } };

    extra->comMode = 0;
    extra->timer = 1;
}

// Gets the player's extra data, not an object: rot.x and rot.y are targetX and targetZ.
void bombsketball_ComTargetRandSet(omObjData *extra) {
    extra->rot.x = (f32) ((((rand8() & 0xFF) * 4) % 1000) - 0x1F4);
    extra->rot.y = (f32) ((((rand8() & 0xFF) * 4) % 1000) - 0x1F4);
}

typedef struct { char pad_00[0x2C]; s32 playerNo; char pad_30[0xA8]; s32 comLevel; } ComStickExtra;
typedef struct { char pad_00[0x3C]; f32 angle; char pad_40[0x16]; s8 padNo; char pad_57[0x8D]; ComStickExtra *extra; } ComStickWork;

// Holds the stick in the player's direction. How far depends on the level.
void bombsketball_ComStickSet(omObjData *obj) {
    ComStickWork *work = obj->data;
    ComStickExtra *extra = work->extra;
    f32 angle = work->angle;
    f32 power;

    if (bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 1) != 0) {
        switch (extra->comLevel) {
            case 1:
                power = (u8) (rand8() % 10) * 5 + 20;
                break;
            case 2:
                power = (u8) (rand8() % 6) * 5 + 40;
                break;
            default:
                power = (rand8() & 1) * 5 + 60;
                break;
            case 0:
                power = (u8) (rand8() % 14) * 5;
                break;
        }
    } else {
        switch (extra->comLevel) {
            case 0:
                power = (rand8() & 1) * 5 + 60;
                break;
            case 1:
                power = (u8) (rand8() % 6) * 5 + 40;
                break;
            case 2:
                power = (u8) (rand8() % 10) * 5 + 20;
                break;
            default:
                power = (u8) (rand8() % 14) * 5;
                break;
        }
    }
    ContStkX[work->padNo] = power * sindf(angle);
    ContStkY[work->padNo] = -power * cosdf(angle);
}

typedef struct { char pad_00[0x56]; s8 padNo; } PadNoWork;

void bombsketball_ComPushA(omObjData *obj) {
    PadNoWork *work = obj->data;

    ContBtnTrg[work->padNo] |= 0x8000;
    ContBtn[work->padNo] |= 0x8000;
}

void bombsketball_ComPushB(omObjData *obj) {
    unkGlobalStruct_00 *work = obj->data;

    ContBtnTrg[work->unk_56] |= 0x4000;
}

extern f32 bombsketball_BasketDist;

// Distance to the basket.
f32 bombsketball_BasketDistGet(omObjData *obj) {
    Vec from;
    Vec to;
    Vec result;

    from.x = obj->trans.x;
    from.y = obj->trans.y;
    from.z = obj->trans.z;
    to.x = bombsketball_BasketObj->trans.x + 0.0f;
    to.y = obj->trans.y;
    to.z = bombsketball_BasketObj->trans.z + -560.0f;
    bombsketball_AngleGet(&from, &to, &result);
    return bombsketball_BasketDist = result.x;
}

// fallSpeedLast = the oldest entry of fallSpeedLog.
typedef struct {
    /* 0x00 */ char pad_00[60];
    /* 0x3C */ s32 timer;
    /* 0x40 */ char pad_40[140];
    /* 0xCC */ f32 fallSpeedLast;
    /* 0xD0 */ f32 headingOld;
} HeadingExtra;
typedef struct {
    /* 0x00 */ char pad_00[56];
    /* 0x38 */ f32 fallSpeed;
    /* 0x3C */ char pad_3C[168];
    /* 0xE4 */ void *extra;
} HeadingWork;
extern f32 bombsketball_RunAngle;

// Direction for running around at the end, which changes by 30 degrees at times.
f32 bombsketball_RunAngleGet(omObjData *obj) {
    f32 angle;
    f32 newAngle;
    s32 time;
    HeadingWork *work;
    HeadingExtra *extra;

    work = obj->data;
    extra = work->extra;
    time = extra->timer - 1;
    extra->timer = time;
    if ((time == 0) && (extra->fallSpeedLast != 1000.0f)) {
        angle = extra->headingOld + 30.0f;
        if (angle >= 360.0f) {
            newAngle = angle - 360.0f;
        } else {
            newAngle = extra->headingOld + 30.0f;
            if (newAngle < 0.0f) {
                newAngle += 360.0f;
            }
        }
        extra->headingOld = newAngle;
        extra->timer = 0x1E;
        work->fallSpeed = 300.0f;
    }
    return bombsketball_RunAngle = extra->headingOld;
}

void bombsketball_FallSpeedLogAdd(FallSpeedLogWork *work) {
    s32 i;

    for (i = 0; i < 30; i++) {
        work->log[30 - i] = work->log[29 - i];
    }
    work->log[0] = work->fallSpeed;
}

typedef struct { char pad_00[0x2C]; s32 playerNo; char pad_30[0x18]; f32 goalX; f32 goalZ; } GoalPosExtra;
typedef struct { char pad_00[0x38]; f32 fallSpeed; f32 angle; char pad_40[0x10]; u16 flags; char pad_52[4]; s8 padNo; char pad_57[0x8D]; GoalPosExtra *extra; } GoalPosWork;
void bombsketball_GoalPosWait(omObjData *arg0);

// Gives each winner a place in front of the basket.
void bombsketball_GoalPosSet(void) {
    f32 x[2];
    f32 z[2];
    Vec from;
    Vec to;
    Vec result;
    GoalPosExtra *extra;
    omObjData *obj;
    s32 *timer;
    f32 dist;
    s32 i;

    x[0] = -78.0f;
    x[1] = 78.0f;
    z[0] = -300.0f;
    z[1] = -300.0f;
    for (i = 0; i < 4; i++) {
        extra = ((GoalPosWork *) bombsketball_PlayerObj[i]->data)->extra;
        if (bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 1) != 0) {
            from.x = bombsketball_PlayerObj[i]->trans.x;
            from.y = 0.0f;
            from.z = bombsketball_PlayerObj[i]->trans.z;
            to.x = x[0];
            to.y = 0.0f;
            to.z = z[0];
            bombsketball_AngleGet(&from, &to, &result);
            dist = result.x;
            to.x = x[1];
            to.y = 0.0f;
            to.z = z[1];
            bombsketball_AngleGet(&from, &to, &result);
            if (dist < result.x) {
                if (bombsketball_GoalSpotUsed[0] == 0) {
                    extra->goalX = x[0];
                    extra->goalZ = z[0];
                    bombsketball_GoalSpotUsed[0]++;
                } else {
                    extra->goalX = x[1];
                    extra->goalZ = z[1];
                    bombsketball_GoalSpotUsed[1]++;
                }
            } else {
                if (bombsketball_GoalSpotUsed[1] == 0) {
                    extra->goalX = x[1];
                    extra->goalZ = z[1];
                    bombsketball_GoalSpotUsed[1]++;
                } else {
                    extra->goalX = x[0];
                    extra->goalZ = z[0];
                    bombsketball_GoalSpotUsed[0]++;
                }
            }
            if (bombsketball_GoalSpotUsed[0] == 2) {
                extra->goalX = x[1];
                extra->goalZ = z[1];
            }
            if (bombsketball_GoalSpotUsed[1] == 2) {
                extra->goalX = x[0];
                extra->goalZ = z[0];
            }
        } else {
            extra->goalX = 0.0f;
            extra->goalZ = -300.0f;
        }
        bombsketball_FlagSet(&bombsketball_PlayerFlags[i], 0x20000, 1);
    }
    obj = omAddObj(16, 0, 0, -1, bombsketball_GoalPosWait);
    timer = obj->data = HuMemAllocTag(4, 31000);
    *timer = 120;
}

// Winners walk to their places and losers walk away.
void bombsketball_GoalPosMove(omObjData *playerObj) {
    Vec from;
    Vec to;
    Vec result;
    GoalPosWork *work = playerObj->data;
    GoalPosExtra *extra = work->extra;
    omObjData *obj;
    f32 speed;
    f32 dist;
    f32 min;
    s32 nearest = 0;
    s32 i;

    if (bombsketball_FlagCheck(bombsketball_PlayerFlags[extra->playerNo], 1) != 0) {
        from.x = playerObj->trans.x;
        from.y = playerObj->trans.y;
        from.z = playerObj->trans.z;
        to.x = extra->goalX;
        to.y = 0.0f;
        to.z = extra->goalZ;
        bombsketball_AngleGet(&from, &to, &result);
        speed = result.x >= 180.0f ? 60.0f : 36.0f;
        ContStkX[work->padNo] = speed * sindf(result.z);
        ContStkY[work->padNo] = -speed * cosdf(result.z);
        min = 1000.0f;
        for (i = 0; i < 4; i++) {
            obj = bombsketball_PlayerObj[i];
            if (playerObj != obj) {
                f32 x0 = playerObj->trans.x;
                f32 x1 = obj->trans.x;
                f32 z0 = playerObj->trans.z;
                f32 z1 = obj->trans.z;

                dist = sqrtf((x1 - x0) * (x1 - x0) + (z1 - z0) * (z1 - z0));
                if (dist < min) {
                    min = dist;
                    nearest = i;
                }
            }
        }
        if (min < 135.0f && ((GoalPosWork *) bombsketball_PlayerObj[nearest]->data)->fallSpeed == 1000.0f) {
            ContBtnTrg[work->padNo] |= 0x8000;
            ContBtn[work->padNo] |= 0x8000;
        }
        if (result.x <= 30.0f) {
            bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 0x20000, 0);
            bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 0x40000, 1);
            ContStkX[work->padNo] = 0;
            ContStkY[work->padNo] = 0;
            MgStickSmoothReset(playerObj);
            work->flags &= 0xFDFF;
            work->angle = 0.0f;
        }
    } else {
        from.x = playerObj->trans.x;
        from.y = playerObj->trans.y;
        from.z = playerObj->trans.z;
        to.x = extra->goalX;
        to.y = 0.0f;
        to.z = extra->goalZ;
        bombsketball_AngleGet(&from, &to, &result);
        result.z = result.z + 180.0f >= 360.0f ? result.z + 180.0f - 360.0f : (result.z + 180.0f < 0.0f ? result.z + 180.0f + 360.0f : result.z + 180.0f);
        speed = 60.0f;
        ContStkX[work->padNo] = sindf(result.z) * speed;
        ContStkY[work->padNo] = cosdf(result.z) * -speed;
        if (result.x >= 500.0f) {
            bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 0x20000, 0);
            bombsketball_FlagSet(&bombsketball_PlayerFlags[extra->playerNo], 0x40000, 1);
            ContStkX[work->padNo] = 0;
            ContStkY[work->padNo] = 0;
            MgStickSmoothReset(playerObj);
            work->flags &= 0xFDFF;
        }
    }
}

// Waits until the players are at their places, or until the time is over.
void bombsketball_GoalPosWait(omObjData *obj) {
    s32 *timer = obj->data;
    s32 count = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (bombsketball_FlagCheck(bombsketball_PlayerFlags[i], 1) != 0) {
            count += bombsketball_FlagCheck(bombsketball_PlayerFlags[i], 0x20000);
        }
    }
    --*timer;
    if (count == 0 || *timer == 0) {
        bombsketball_SeqNo = 9;
        mgPlayStat = 2;
        omDelObj(obj);
    }
}

typedef struct { s32 unk_00; s32 unk_04; s32 unk_08; s32 unk_0C; s32 unk_10; s32 unk_14; Vec unk_18; char pad_24[0xC]; f32 targetX; f32 targetZ; char pad_38[8]; s32 speedY; f32 walkSpeed; s32 holder; s32 holderOld; f32 gravity; char pad_54[4]; s32 restTime; s32 oldX; s32 oldY; s32 oldZ; } BallInitWork;
typedef struct { char pad_00[0x34]; f32 height; f32 fallSpeed; f32 angle; f32 speed; char pad_44[4]; f32 radius; f32 unk_4C; s16 flags; char pad_52[6]; f32 unk_58; char pad_5C[0xC]; BallInitWork *ball; } BallObjInitWork;
void MgPlayerUnk44Set(omObjData *, f32);
void bombsketball_BallMain(omObjData *arg0);
void MgHitEffInit(void);
void MgModelVtxBufCopy(s16 model);
void bombsketball_BallWalkStart(omObjData *arg0);

// Loads the ball, which is a Bob-omb.
void bombsketball_BallInit(void) {
    omObjData *obj;
    BallObjInitWork *work;
    BallInitWork *ball;
    s32 i;

    bombsketball_BallObj = obj = omAddObj(5, 2, 2, -1, bombsketball_BallMain);
    obj->data = HuMemAllocTag(0x6C, 0x7918);
    for (i = 0; i < 4; i++) {
        if (bombsketball_FlagCheck(bombsketball_PlayerFlags[i], 1) != 0) {
            break;
        }
    }
    obj->trans.x = -200.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 500.0f;
    obj->rot.x = 0.0f;
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    obj->scale.x = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.z = 1.0f;
    work = obj->data;
    work->ball = ball = HuMemAllocTag(0x68, 0x7918);
    obj->model[0] = LoadFormFile(0x3E0009, 0x699);
    work->flags = 0x40;
    work->radius = 40.0f;
    work->height = 40.0f;
    work->fallSpeed = 1000.0f;
    work->angle = 180.0f;
    work->unk_58 = 0.8f;
    work->unk_4C = 0.5f;
    work->speed = 0.0f;
    ball->unk_00 = 0;
    ball->unk_04 = 0;
    ball->unk_08 = 0;
    ball->unk_0C = 0;
    ball->unk_10 = 0;
    ball->unk_14 = 0;
    ball->unk_18.x = 1.0f;
    ball->unk_18.y = 1.0f;
    ball->unk_18.z = 1.0f;
    ball->walkSpeed = 2.0f;
    ball->holder = -1;
    ball->gravity = 4.9f;
    ball->speedY = 0;
    ball->restTime = 0;
    ball->holderOld = -1;
    ball->oldX = 0;
    ball->oldY = 0;
    ball->oldZ = 0;
    bombsketball_BallPlayerNo = -1;
    omSetTra(obj, obj->trans.x, obj->trans.y, obj->trans.z);
    obj->model[1] = LoadFormFile(6, 0x699);
    MgModelVtxBufCopy(obj->model[1]);
    Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
    bombsketball_BallFlags = 0;
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, 1, 2);
    MgPlayerUnk44Set(obj, 0.5f);
    MotionRead(obj, 0, 0x3E000A);
    MotionRead(obj, 1, 0x3E000B);
    bombsketball_BallWalkStart(obj);
    ball->targetX = -200.0f;
    ball->targetZ = 500.0f;
    MgHitEffInit();
}

typedef struct { char pad_00[0x48]; s32 holder; s32 holderOld; char pad_50[0xC]; f32 oldX; f32 oldY; f32 oldZ; } BallMainWork;
typedef struct { char pad_00[0x3C]; f32 angle; f32 speed; char pad_44[4]; f32 radius; char pad_4C[0x1C]; BallMainWork *ball; char pad_6C[0x45]; s8 throwTo; } BallObjMainWork;
typedef struct { Vec pos; f32 radius; } HitSphere;
extern f32 MgFloorPushX;
extern f32 MgFloorPushZ;
void MgPlayerWallCheck(omObjData *, HitSphere *, f32);
void bombsketball_BallWalkMain(omObjData *arg0);

// The ball bounces off the walls and moves by itself or by a throw.
void bombsketball_BallMain(omObjData *obj) {
    HitSphere hit;
    BallObjMainWork *work;
    BallMainWork *ball;
    BallObjMainWork *player;
    s32 i;
    s32 bounced;
    f32 x;
    f32 y;
    f32 z;

    if (bombsketball_FlagCheck(bombsketball_BallFlags, 4) != 0) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
        Hu3DModelAttrChange(obj->model[1], 4, 4);
        omDelObj(obj);
        return;
    }
    work = obj->data;
    ball = work->ball;
    omSetTra(obj, obj->trans.x, obj->trans.y, obj->trans.z);
    omSetRot(obj, obj->rot.x, obj->rot.y, obj->rot.z);
    x = obj->trans.x;
    y = obj->trans.y;
    z = obj->trans.z;
    MgFloorPushX = 0.0f;
    MgFloorPushZ = 0.0f;
    hit.pos.x = x;
    hit.pos.y = y;
    hit.pos.z = z;
    hit.radius = work->radius;
    MgPlayerWallCheck(obj, &hit, 0.0f);
    bounced = 0;
    if (MgFloorPushZ >= 0.00001f || MgFloorPushZ <= -0.00001f) {
        work->angle = -(work->angle - 180.0f) >= 360.0f ? -(work->angle - 180.0f) - 360.0f : (-(work->angle - 180.0f) < 0.0f ? -(work->angle - 180.0f) + 360.0f : -(work->angle - 180.0f));
        bounced = 1;
    }
    if (MgFloorPushX >= 0.00001f || MgFloorPushX <= -0.00001f) {
        work->angle = -work->angle >= 360.0f ? -work->angle - 360.0f : (-work->angle < 0.0f ? -work->angle + 360.0f : -work->angle);
        bounced = 1;
    }
    if (bounced != 0 && bombsketball_ThrowSpeed * 0.5f <= work->speed && ball->holder == -1) {
        work->speed *= 0.5f;
        obj->trans.x = ball->oldX;
        obj->trans.y = ball->oldY;
        obj->trans.z = ball->oldZ;
        bombsketball_BallSe = PlaySound(0x30C);
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 4.0f, obj->trans.z);
    ball->oldX = obj->trans.x;
    ball->oldY = obj->trans.y;
    ball->oldZ = obj->trans.z;
    if (bombsketball_SeqNo >= 2) if (bombsketball_SeqNo != -1) {
        if (bombsketball_FlagCheck(bombsketball_BallFlags, 1) != 0) {
            bombsketball_BallWalkMain(obj);
        } else {
            bombsketball_BallMove(obj);
        }
    }
    ball->holderOld = ball->holder;
    for (i = 0; i < 4; i++) {
        player = bombsketball_PlayerObj[i]->data;
        if (player->throwTo != -1) {
            player->throwTo = -1;
        }
    }
}

typedef struct { char pad_00[0x68]; omObjData *target; } BallTargetPtr;
void Hu3DMotionCopy(s16 modelId, s16 srcId);
void bombsketball_BallTargetRandSet(omObjData *arg0);

void bombsketball_BallWalkStart(omObjData *obj) {
    omObjData *target = ((BallTargetPtr *) obj->data)->target;

    obj->rot.x = 0.0f;
    obj->rot.z = 0.0f;
    bombsketball_BallTargetRandSet(target);
    bombsketball_FlagSet(&bombsketball_BallFlags, 1, 1);
    bombsketball_FlagSet(&bombsketball_BallFlags, 2, 0);
    Hu3DModelAttrChange(obj->model[0], 0x4000, 0);
    Hu3DMotionCopy(obj->model[0], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
}

typedef struct { char pad_00[0x3C]; f32 angle; char pad_40[0x28]; omObjData *ball; } BallWalkWork;
typedef struct { char pad_00[0x30]; f32 targetX; f32 targetZ; char pad_38[0xC]; f32 walkSpeed; } BallWalk;
void bombsketball_BallTargetAngleGet(omObjData *arg0, Vec *arg1);

// The Bob-omb walks around on its own until a player takes it.
void bombsketball_BallWalkMain(omObjData *obj) {
    s16 pos[4];
    s16 targetPos[4];
    Vec result;
    BallWalkWork *work = obj->data;
    BallWalk *ball = (BallWalk *) work->ball;

    bombsketball_BallTargetAngleGet(obj, &result);
    obj->rot.y = work->angle = result.z;
    obj->trans.x += sindf(work->angle) * ball->walkSpeed;
    obj->trans.z += cosdf(work->angle) * ball->walkSpeed;
    pos[0] = (s32) obj->trans.x / 32;
    pos[1] = (s32) obj->trans.z / 32;
    targetPos[0] = (s32) ball->targetX / 32;
    targetPos[1] = (s32) ball->targetZ / 32;
    if (result.x < ball->walkSpeed) {
        bombsketball_BallTargetRandSet((omObjData *) ball);
    }
}

// Gets the ball's extra data, not an object: scale.x and scale.y are targetX and targetZ.
void bombsketball_BallTargetRandSet(omObjData *target) {
    target->scale.x = (f32) ((((rand8() & 0xFF) * 4) % 1000) - 0x1F4);
    target->scale.y = (f32) ((((rand8() & 0xFF) * 4) % 1000) - 0x1F4);
}

typedef struct { char pad_00[0x30]; f32 targetX; f32 targetZ; } BallTarget;
typedef struct { char pad_00[0x68]; BallTarget *target; } BallTargetWork;

// Direction from the ball to its next goal.
void bombsketball_BallTargetAngleGet(omObjData *obj, Vec *result) {
    Vec from;
    Vec to;
    BallTarget *target = ((BallTargetWork *) obj->data)->target;

    from.x = obj->trans.x;
    from.y = obj->trans.y;
    from.z = obj->trans.z;
    to.x = target->targetX;
    to.y = obj->trans.y;
    to.z = target->targetZ;
    bombsketball_AngleGet(&from, &to, result);
}

typedef struct { char pad_00[0x48]; f32 radius; char pad_4C[4]; u16 flags; char pad_52[0x16]; BallHolderWork *ball; char pad_6C[0x38]; f32 unk_A4; } CatchWork;

// A player takes the ball.
void bombsketball_BallCatch(omObjData *obj, s32 playerNo) {
    CatchWork *work = obj->data;
    BallHolderWork *ball = work->ball;
    CatchWork *player = bombsketball_PlayerObj[playerNo]->data;
    s32 *flags;

    bombsketball_FlagSet(&bombsketball_BallFlags, 8, 0);
    bombsketball_FlagSet(&bombsketball_BallFlags, 1, 0);
    flags = &bombsketball_PlayerFlags[playerNo];
    bombsketball_FlagSet(flags, 0x4000, 1);
    bombsketball_FlagSet(flags, 0x8000, 1);
    MgPlayerGrab(bombsketball_PlayerObj[playerNo], obj);
    player->flags &= ~0x100;
    player->unk_A4 = 0.8f;
    ball->holder = playerNo;
    bombsketball_BallPlayerNo = playerNo;
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 2, 0);
    obj->trans.y += work->radius;
    Hu3DModelAttrChange(bombsketball_TeamMarkObj->model[0], 4, 0);
    Hu3DModelAttrChange(bombsketball_TeamMarkObj->model[1], 4, 0);
}

typedef struct {
    char pad_00[0xDC];
    s32 comFlags;
} ComFlagsExtra;
// throwTo = player that the thrown ball has reached, or -1.
typedef struct {
    char pad_00[0xB1];
    s8 throwTo;
    char pad_B2[0x32];
    ComFlagsExtra *extra;
} ThrowWork;
typedef struct {
    char pad_00[0x40];
    f32 speedY;
    char pad_44[4];
    s32 holder;
    s32 holderOld;
    f32 gravity;
    f32 bounceSpeed;
    s32 restTime;
} BallWork;
typedef struct {
    char pad_00[0x38];
    f32 fallSpeed;
    f32 angle;
    f32 speed;
    f32 brake;
    f32 radius;
    char pad_4C[4];
    u16 flags;
    char pad_52[0x16];
    BallWork *ball;
} BallObjWork;

// Flight and bounce of the ball, or it stays with the player who has it.
void bombsketball_BallMove(omObjData *obj) {
    Vec from;
    Vec to;
    Vec result;
    BallObjWork *work;
    BallWork *ball;
    ThrowWork *player;
    s32 *flags;
    f32 frames;
    f32 height;
    f32 speed;
    f32 gravity;

    if (bombsketball_FlagCheck(bombsketball_BallFlags, 4) == 0) {
        work = obj->data;
        ball = work->ball;
        if (!(work->flags & 0x20)) {
            if (ball->holder == -1) {
                obj->trans.x += sindf(work->angle) * work->speed;
                obj->trans.y += ball->speedY;
                if (obj->trans.y < work->radius) {
                    obj->trans.y = work->radius;
                    bombsketball_FlagSet(&bombsketball_BallFlags, 8, 0);
                    if (ball->bounceSpeed > 10.0f) {
                        bombsketball_BallSe = PlaySound(0x30C);
                    }
                    ball->bounceSpeed *= 0.6f;
                    if (ball->bounceSpeed < 0.1f) {
                        ball->bounceSpeed = 0.0f;
                    }
                    ball->speedY = ball->bounceSpeed;
                }
                ball->speedY -= ball->gravity;
                obj->trans.z += cosdf(work->angle) * work->speed;
                if (obj->trans.y == work->radius) {
                    work->speed -= work->brake;
                    if (work->speed < 0.0f) {
                        work->speed = 0.0f;
                    }
                    if (work->speed == 0.0f) {
                        if (bombsketball_FlagCheck(bombsketball_BallFlags, 2) == 0) {
                            bombsketball_FlagSet(&bombsketball_BallFlags, 2, 1);
                            ball->restTime = 30;
                        } else if (--ball->restTime == 0) {
                            bombsketball_BallWalkStart(obj);
                        }
                    }
                    obj->rot.x += cosdf(work->angle) * work->speed;
                    obj->rot.x = obj->rot.x >= 360.0f ? obj->rot.x - 360.0f : (obj->rot.x < 0.0f ? obj->rot.x + 360.0f : obj->rot.x);
                    obj->rot.z -= sindf(work->angle) * work->speed;
                    obj->rot.z = obj->rot.z >= 360.0f ? obj->rot.z - 360.0f : (obj->rot.z < 0.0f ? obj->rot.z + 360.0f : obj->rot.z);
                }
            } else {
                player = bombsketball_PlayerObj[ball->holder]->data;
                bombsketball_FlagSet(&bombsketball_PlayerFlags[ball->holder], 0x4000, 0);
                bombsketball_FlagSet(&bombsketball_PlayerFlags[ball->holder], 0x8000, 1);
                ball->holder = -1;
                ball->speedY = ball->bounceSpeed = 50.0f;
                if (player->throwTo != -1) {
                    obj->trans.x = bombsketball_PlayerObj[player->throwTo]->trans.x;
                    obj->trans.y = bombsketball_PlayerObj[player->throwTo]->trans.y;
                    obj->trans.z = bombsketball_PlayerObj[player->throwTo]->trans.z;
                    bombsketball_FlagSet(&bombsketball_BallFlags, 8, 0);
                    work->speed = 0.0f;
                    work->fallSpeed = 0.0f;
                    player->throwTo = -1;
                } else {
                    work->speed = bombsketball_ThrowSpeed;
                    if (bombsketball_FlagCheck(bombsketball_PlayerFlags[bombsketball_BallPlayerNo], 0x40) != 0) {
                        ball->speedY = ball->bounceSpeed = 10.0f;
                        frames = 0.0f;
                        height = obj->trans.y;
                        speed = ball->speedY;
                        gravity = ball->gravity;
                        while (height >= bombsketball_BasketObj->trans.y + 350.0f || speed > 0.0f) {
                            height += speed;
                            speed -= gravity;
                            frames += 1.0f;
                        }
                        from.x = obj->trans.x;
                        from.y = obj->trans.y;
                        from.z = obj->trans.z;
                        to.x = bombsketball_BasketObj->trans.x + 0.0f;
                        to.y = from.y;
                        to.z = bombsketball_BasketObj->trans.z + -560.0f;
                        bombsketball_AngleGet(&from, &to, &result);
                        work->speed = result.x / frames;
                    }
                    Hu3DModelAttrChange(bombsketball_TeamMarkObj->model[0], 4, 4);
                    Hu3DModelAttrChange(bombsketball_TeamMarkObj->model[1], 4, 4);
                }
                obj->rot.x = 0.0f;
                obj->rot.y = 0.0f;
                obj->rot.z = 0.0f;
                flags = &player->extra->comFlags;
                bombsketball_FlagSet(flags, 1, 0);
                bombsketball_FlagSet(flags, 2, 0);
                bombsketball_FlagSet(flags, 4, 0);
            }
        } else {
            if (ball->holder != -1) {
                obj->trans.x = bombsketball_PlayerObj[ball->holder]->trans.x;
                obj->trans.y = bombsketball_PlayerObj[ball->holder]->trans.y;
                obj->trans.z = bombsketball_PlayerObj[ball->holder]->trans.z;
            }
            if (ball->holderOld != -1 && ball->holderOld != ball->holder) {
                bombsketball_FlagSet(&bombsketball_PlayerFlags[ball->holderOld], 0x4000, 0);
                bombsketball_FlagSet(&bombsketball_PlayerFlags[ball->holderOld], 0x8000, 1);
            }
        }
    }
}

void bombsketball_ExplodeWait(omObjData *obj);

void bombsketball_ExplodeInit(omObjData *obj) {
    omObjData *waitObj;
    s32 *timer;

    waitObj = omAddObj(5, 0, 0, -1, &bombsketball_ExplodeWait);
    timer = HuMemAllocTag(0x68, 0x7918);
    waitObj->data = timer;
    *timer = 1;
}

void bombsketball_ExplodeWait(omObjData *obj) {
    s32 *timer = obj->data;

    if (--*timer == 0) {
        bombsketball_Explode(bombsketball_BallObj);
        omDelObj(obj);
    }
}

void MgHitEffStart(s16 type, f32 x, f32 y, f32 z);
void MgPlayerThrow(omObjData *, f32);

// The ball explodes after a goal or when the time is over.
void bombsketball_Explode(omObjData *obj) {
    BallHolderWork *ball = ((BallPtrWork *) obj->data)->ball;
    f32 dx;
    f32 dz;

    Hu3DModelAttrChange(bombsketball_TeamMarkObj->model[0], 4, 4);
    Hu3DModelAttrChange(bombsketball_TeamMarkObj->model[1], 4, 4);
    dz = 0.0f;
    dx = 0.0f;
    if (ball->holder != -1) {
        dx = -50.0f;
    } else {
        dz = 100.0f;
    }
    if (bombsketball_SeqNo == 3) {
        MgHitEffStart(2, dx + bombsketball_BallObj->trans.x, bombsketball_BallObj->trans.y + 50.0f, dz + bombsketball_BallObj->trans.z);
    } else {
        MgHitEffStart(2, 0.0f, 300.0f, -500.0f);
    }
    bombsketball_SeqNo = -1;
    bombsketball_FlagSet(&bombsketball_BallFlags, 4, 1);
    bombsketball_FlagSet(&bombsketball_BallFlags, 8, 0);
    if (bombsketball_FlagCheck(bombsketball_GoalF, 1) != 0) {
        bombsketball_BombSe = PlaySound(0x308);
    } else {
        bombsketball_BombSe = PlaySound(0x30E);
    }
    MgSeStopAll();
    if (ball->holder != -1) {
        MgPlayerThrow(bombsketball_PlayerObj[ball->holder], 0.0f);
    }
    if (bombsketball_TimeLeft == 0) {
        bombsketball_SeqNo = 4;
        bombsketball_FlagSet(&bombsketball_PlayerFlags[ball->holder], 0x4000, 0);
        bombsketball_FlagSet(&bombsketball_PlayerFlags[ball->holder], 0x8000, 1);
    }
    HuAudSeqFadeOut(40);
}

void MgModelObjPosSet(omObjData *, f32, f32, f32);
void MgModelObjRotSet(omObjData *, f32, f32, f32);
void MgModelObjFloorSet(omObjData *, s32);
extern omObjData *bombsketball_WinnerObj2;
extern omObjData *bombsketball_WinnerObj1;
void MgModelObjScaleSet(omObjData *obj, f32 x, f32 y, f32 z);
void MgModelObjModeSet(omObjData *obj, u16 mode);

// Loads two model objects for the winners.
void bombsketball_WinnerObjInit(void) {
    omObjData *obj;

    MgModelObjDataInit();
    obj = (omObjData *) MgModelObjCreate(0xC, 0x6D9, 0x699, 0x289, 1);
    MgModelObjPosSet(obj, 0.0f, 50.0f, -805.0f);
    MgModelObjRotSet(obj, 0.0f, 0.0f, 0.0f);
    MgModelObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    MgModelObjFloorSet(obj, 0);
    MgModelObjModeSet(obj, 0);
    bombsketball_WinnerObj1 = obj;
    obj = (omObjData *) MgModelObjCreate(0xC, 0x6D9, 0x699, 0x289, 1);
    MgModelObjPosSet(obj, 0.0f, 50.0f, -805.0f);
    MgModelObjRotSet(obj, 0.0f, 0.0f, 0.0f);
    MgModelObjScaleSet(obj, 1.0f, 1.0f, 1.0f);
    MgModelObjFloorSet(obj, 0);
    MgModelObjModeSet(obj, 4);
    bombsketball_WinnerObj2 = obj;
}

void MgModelObjTargetSet(omObjData *, f32, f32, f32);
void MgModelObjStateSet(omObjData *, s32);

void bombsketball_WinnerObjMain(omObjData *arg0);
// Sends the two objects to the winners.
void bombsketball_WinnerObjStart(void) {
    s32 players[2];
    omObjData *obj;
    s32 count = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (bombsketball_FlagCheck(bombsketball_PlayerFlags[i], 1) != 0) {
            players[count] = i;
            count++;
        }
    }
    obj = (omObjData *) bombsketball_PlayerObj[players[0]];
    MgModelObjTargetSet(bombsketball_WinnerObj1, obj->trans.x, 0.0f, obj->trans.z);
    obj = (omObjData *) bombsketball_PlayerObj[players[1]];
    MgModelObjTargetSet(bombsketball_WinnerObj2, obj->trans.x, 0.0f, obj->trans.z);
    MgModelObjStateSet(bombsketball_WinnerObj1, 1);
    MgModelObjStateSet(bombsketball_WinnerObj2, 1);
    omAddObj(0xC, 0, 0, -1, bombsketball_WinnerObjMain);
    bombsketball_SeqNo = -1;
}

typedef struct { char pad_00[0x3C]; s32 timer; char pad_40[0x90]; f32 headingOld; } WinnerExtra;
typedef struct { char pad_00[0x3C]; f32 angle; char pad_40[0x10]; u16 flags; char pad_52[0x92]; WinnerExtra *extra; } WinnerMotWork;
s32 MgModelObjStateGet(omObjData *);

// Sends the two WinnerObj to the winners, then the camera goes to the winner.
void bombsketball_WinnerObjMain(omObjData *obj) {
    s32 players[2];
    WinnerMotWork *work;
    WinnerExtra *extra;
    s32 count;
    s32 i;

    for (count = 0, i = 0; i < 4; i++) {
        if (bombsketball_FlagCheck(bombsketball_PlayerFlags[i], 1) != 0) {
            players[count] = i;
            count++;
        }
    }
    MgModelObjTargetSet(bombsketball_WinnerObj1, bombsketball_PlayerObj[players[0]]->trans.x, bombsketball_PlayerObj[players[0]]->trans.y, bombsketball_PlayerObj[players[0]]->trans.z);
    MgModelObjTargetSet(bombsketball_WinnerObj2, bombsketball_PlayerObj[players[1]]->trans.x, bombsketball_PlayerObj[players[1]]->trans.y, bombsketball_PlayerObj[players[1]]->trans.z);
    if (MgModelObjStateGet(bombsketball_WinnerObj1) == 0 && MgModelObjStateGet(bombsketball_WinnerObj2) == 0) {
        for (i = 0; i < 4; i++) {
            work = bombsketball_PlayerObj[i]->data;
            extra = work->extra;
            work->flags = (work->flags | 0x200) & ~7;
            extra->timer = 15;
            extra->headingOld = work->angle;
        }
        bombsketball_WinCameraInit(bombsketball_BallPlayerNo);
        omDelObj(obj);
    }
}

extern f32 bombsketball_BasketDistSq;

f32 bombsketball_BasketDistSqGet(omObjData *obj) {
    f32 x = bombsketball_BasketObj->trans.x + 0.0f;
    f32 y = bombsketball_BasketObj->trans.y + 350.0f;
    f32 z = bombsketball_BasketObj->trans.z + -560.0f;
    f32 x2 = obj->trans.x;
    f32 y2 = obj->trans.y;
    f32 z2 = obj->trans.z;

    return bombsketball_BasketDistSq = (x - x2) * (x - x2) + (y - y2) * (y - y2) + (z - z2) * (z - z2);
}

s32 bombsketball_FlagCheck(s32 flags, s32 mask) {
    return (flags & mask) != 0;
}

void bombsketball_FlagSet(s32 *flags, s32 mask, s32 set) {
    if (set != 0) {
        *flags |= mask;
    } else {
        *flags &= ~mask;
    }
}

f32 bombsketball_AtanGet(f32 x);

// out->x is the distance and out->z the direction from one point to the other.
void bombsketball_AngleGet(Vec *from, Vec *to, Vec *out) {
    Vec d;
    Vec a;
    Vec b;
    f32 len;
    f32 yaw;
    f32 pitch;

    a.x = from->x;
    a.y = from->y;
    a.z = from->z;
    b.x = to->x;
    b.y = to->y;
    b.z = to->z;
    d.x = b.x - a.x;
    d.y = b.y - a.y;
    d.z = b.z - a.z;
    len = sqrtf(d.x * d.x + d.z * d.z);
    if ((((len) <= 0.002f) & ((len) >= -0.002f))) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) { pitch = 0.0f; } else { pitch = 180.0f; }
    } else {
        if (d.x != 0.0f && d.z != 0.0f) {
            yaw = bombsketball_AtanGet(d.x / d.z) * 57.29577951308232;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f && d.y != 0.0f) {
            pitch = bombsketball_AtanGet(d.y / len) * 57.29577951308232;
        } else {
            pitch = 0.0f;
        }
        yaw = ((yaw) >= 360.0f ? (yaw) - 360.0f : ((yaw) < 0.0f ? (yaw) + 360.0f : (yaw)));
        pitch = ((pitch + 90.0f) >= 360.0f ? (pitch + 90.0f) - 360.0f : ((pitch + 90.0f) < 0.0f ? (pitch + 90.0f) + 360.0f : (pitch + 90.0f)));
    }
    if ((((pitch) <= 0.002f) & ((pitch) >= -0.002f))) {
        pitch = 0.0f;
    }
    len = sqrtf(d.y * d.y + len * len);
    out->z = yaw;
    out->x = len;
}

// Arc tangent as a series.
f32 bombsketball_AtanGet(f32 x) {
    s32 region;
    s32 n;
    f32 t;

    if (x > 1.0f) {
        region = 1;
        x = 1.0f / x;
    } else if (x < -1.0f) {
        region = -1;
        x = 1.0f / x;
    } else {
        region = 0;
    }
    t = 0.0f;
    for (n = 6; n > 0; n--) {
        t = n * n * x * x / (n * 2 + 1 + t);
    }
    if (t != -1.0f) {
        if (region > 0) {
            return 1.5707963267948966 - x / (t + 1.0f);
        }
        if (region < 0) {
            return -1.5707963267948966 - x / (t + 1.0f);
        }
        return x / (t + 1.0f);
    }
    return 0.0f;
}

// Does nothing.
void bombsketball_Dummy(void) {

}
