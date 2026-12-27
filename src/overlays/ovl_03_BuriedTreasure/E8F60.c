// Buried Treasure, a minigame for four players: the course of the game, the players and the computer players.
// The players dig through the ground, seen from the side, and the first one to reach the treasure gets 10 coins. Arrows in the ground point to it.
#include "common.h"
#include "BuriedTreasure.h"

#define U32_MAX 0xFFFFFFFF

s16 buriedTreasure_IsMesEnd = 0;
s16 buriedTreasure_MesEndTimer = 60;
s16 buriedTreasure_PlayerOrder[] = { 0, 1, 2, 3 };

DigPlayerPos buriedTreasure_PlayerPosTbl[] = {
    { -120, -128, -200 },
    { 168, -88, -200 },
    { -168, 88, -200 },
    { 120, 128, -200 },
};

f32 buriedTreasure_PlayerRotTbl[] = { 0.0f, 270.0f, 90.0f, 180.0f };
f32 D_800FBAA4_BuriedTreasure[3] = { 0 };

Gfx buriedTreasure_UnusedDl[] = { // not used by the game
    gsSPEndDisplayList(),
};

u16 buriedTreasure_RimMask[] = { // 24 x 24 points of 4 bits: the rim of the hole that a player digs
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x000F, 0x00FF, 0x0000, 0x00FF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x000F,
    0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00F0, 0x0000, 0x0000, 0x0000, 0x0000, 0x00FF, 0x00FF,
    0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x0000, 0x0000, 0x0000, 0x000F, 0x00FF, 0x00FF, 0x00FF,
    0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00F0, 0x0000, 0x0000, 0x000F, 0x00FF, 0x00FF, 0x00FF, 0x00FF,
    0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x0000, 0x0000, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF,
    0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00F0, 0x0000, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF,
    0x00FF, 0x00FF, 0x00FF, 0x00F0, 0x000F, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF,
    0x00FF, 0x00FF, 0x00FF, 0x000F, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF,
    0x00FF, 0x00FF, 0x0000, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF,
    0x00FF, 0x000F, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00F0,
    0x000F, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x000F,
    0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x000F, 0x00FF,
    0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00F0, 0x0000, 0x00FF, 0x00FF,
    0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00F0, 0x0000, 0x00FF, 0x00FF, 0x00FF,
    0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00F0, 0x0000, 0x000F, 0x00FF, 0x00FF, 0x00FF,
    0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x0000, 0x0000, 0x000F, 0x00FF, 0x00FF, 0x00FF, 0x00FF,
    0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00F0, 0x0000, 0x0000, 0x0000, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF,
    0x00FF, 0x00FF, 0x00FF, 0x0000, 0x0000, 0x0000, 0x0000, 0x000F, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF,
    0x00FF, 0x00F0, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x000F, 0x00FF, 0x00FF, 0x00FF, 0x00FF, 0x00FF,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x000F, 0x00F0, 0x00FF, 0x00F0, 0x0000, 0x0000,
    0x0000, 0x0000, 0xDF00, 0x0000, 0x0000, 0x0000,
};

u8 buriedTreasure_HoleMask[] = { // 24 x 24 points of 4 bits: 0 inside the hole
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF0, 0x00,
    0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x0F, 0xFF, 0xFF, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF,
    0xFF, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F,
    0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F,
    0xFF, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xF0, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xFF,
    0xFF, 0xFF, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF0, 0x00, 0x00,
    0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF0, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF,
};

u8 buriedTreasure_PointMasks[] = { 240, 15, 0, 0 }; // one byte has two points
s8 buriedTreasure_PointMasks2[] = { -16, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

DigOffset buriedTreasure_CheckOffsets[] = { // the 9 points of the treasure that are checked
    { 0, 0 },
    { 0, 1 },
    { 0, -1 },
    { 1, 0 },
    { 1, 1 },
    { 1, -1 },
    { -1, 0 },
    { -1, 1 },
    { -1, -1 },
};

u32 buriedTreasure_RandSeed = 0x19971204;
s16 buriedTreasure_PlaceNum = 0;

// Starts the minigame and adds its objects.
void buriedTreasure_OvlEntry(void) {
    u8 view;
    HuCamera* temp_s0_2;
    omObjData* temp_s1;
    s16 i;

    Hu3DAnimInit(0x32);
    HmfSprInit(0x20);
    omInitObjMan(0x32, 0);
    omSysObjInit();

    temp_s1 = omAddObj(0x7FDA, 0, 0, -1, omOutView);
    omSetStatBit(temp_s1, 0xA0);
    omCameraInit(1);

    view = omCameraViewAdd();
    ScissorSet(view, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(view, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 5.0f, 80.0f, 4000.0f);

    MgPlayerNum = 0;
    buriedTreasure_GameStep = 0;
    buriedTreasure_GameTimer = 0x5A;
    buriedTreasure_EndState = 0;
    buriedTreasure_IsPadStopped = 1;
    buriedTreasure_TimeLeft = 0x708;
    buriedTreasure_IsIsland = _CheckFlag(FLAG_ISLAND);

    for (i = 0; i < ARRAY_COUNT(buriedTreasure_PlayerWorks); i++) {
        buriedTreasure_PlayerWorks[i] = NULL;
    }

    buriedTreasure_PlayerNo = 0;
    buriedTreasure_Winner = -1;
    buriedTreasure_PlayerWorkNum = 0;

    for (i = 0; i < ARRAY_COUNT(buriedTreasure_DigCounts); i++) {
        buriedTreasure_DigCounts[i] = 0;
    }

    buriedTreasure_CameraInit();
    omOutView(temp_s1);

    temp_s0_2 = gCameraList;
    buriedTreasure_FovTan = sindf(temp_s0_2->fov / 2.0) / cosdf(temp_s0_2->fov / 2.0);

    guMtxL2F(buriedTreasure_ViewMtx, &temp_s0_2->mtxs[0].lookAtMtx);
    guMtxL2F(buriedTreasure_ViewMtxInv, &temp_s0_2->mtxs[0].lookAtMtx);

    buriedTreasure_MtxInverse(buriedTreasure_ViewMtxInv);
    buriedTreasure_SpriteInit();

    buriedTreasure_GameObj = omAddObj(0xA, 0, 0, -1, &buriedTreasure_GameInit);

    for (i = 0; i < 4; i++) {
        MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 1, 2, -1, &buriedTreasure_PlayerInit);
    }

    buriedTreasure_TimerObj = omAddObj(0, 0, 0, -1, &buriedTreasure_TimerInit);
    buriedTreasure_TreasureCreate();
}

// Starts the fade in.
void buriedTreasure_GameInit(omObjData* obj) {
    obj->func_ptr = &buriedTreasure_GameMain;
    SetFadeInTypeAndTime(0, 16);
}

// Runs the parts of the game one after another: start, digging, message, end.
void buriedTreasure_GameMain(void) {

    switch (buriedTreasure_GameStep) {
    case 0:
        buriedTreasure_GameTimer--;
        if (buriedTreasure_GameTimer == 0) {
            buriedTreasure_GameStep++;
            buriedTreasure_GameTimer = 0x3C;
            GMesCreate(0);
        }
        if (buriedTreasure_GameTimer == 0x18) {
            PlayMusic(0x1D);
        }
        break;
    case 1:
        buriedTreasure_GameTimer--;
        if (buriedTreasure_GameTimer == 0) {
            buriedTreasure_GameStep++;
            buriedTreasure_IsPadStopped = 0;
        }
        break;
    case 2:
        if (buriedTreasure_EndState == 0) {
            if (buriedTreasure_Finder >= 0) {
                buriedTreasure_EndState = 1;
                buriedTreasure_IsPadStopped = 1;
                buriedTreasure_Winner = buriedTreasure_Finder;
            }
            if ((buriedTreasure_EndState == 0) && (buriedTreasure_TimeLeft != 0)) {
                buriedTreasure_TimeLeft--;
            }
        }
        if ((buriedTreasure_TimeLeft == 0) || (buriedTreasure_EndState != 0)) {
            if ((buriedTreasure_Winner < 0) || (buriedTreasure_Treasures->state == 0)) {
                buriedTreasure_EndState++;
                buriedTreasure_IsPadStopped = 1;
                if (buriedTreasure_IsIsland == 0) {
                    buriedTreasure_GameStep++;
                    if (buriedTreasure_Winner < 0) {
                        GMesCreate(0x10);
                    } else {
                        GMesCreate(2);
                    }
                } else {
                    buriedTreasure_GameStep = 6;
                    GMesCreate(2);
                }
                HuAudSeqFadeOut(0x28);
            }
        }
        break;
    case 3:
        if (GMesStatAllGet() == 2) {
            buriedTreasure_GameStep++;
            if (buriedTreasure_Winner >= 0) {
                PlayMusic(0x32);
                buriedTreasure_GameTimer = 0x12;
            } else {
                PlayMusic(0x34);
                buriedTreasure_GameTimer = 0x15;
            }
        }
        break;
    case 4:
        buriedTreasure_GameTimer--;
        if (buriedTreasure_GameTimer == 0) {
            buriedTreasure_GameStep++;
            if (buriedTreasure_Winner >= 0) {
                GMesCreate(4, GwPlayer[buriedTreasure_Winner].character);
                buriedTreasure_GameTimer = 0x54;
            } else {
                GMesCreate(0x11);
                buriedTreasure_GameTimer = 0x4D;
            }
        }
        break;
    case 5:
        if (buriedTreasure_GameTimer != 0) {
            buriedTreasure_GameTimer--;
        }
        if (buriedTreasure_MesEndTimer != 0) {
            buriedTreasure_MesEndTimer--;
        }
        if (GMesWait() == 0) {
            buriedTreasure_IsMesEnd = 1;
        }
        if ((buriedTreasure_GameTimer == 0) || ((buriedTreasure_IsMesEnd != 0) && (buriedTreasure_MesEndTimer == 0))) {
            buriedTreasure_GameStep = -1;
            buriedTreasure_EndState = -1;
            if (buriedTreasure_IsIsland != 0) {
                HuAudFXAllFadeOut(0x28);
            }
            InitFadeOut(0, 0x14);
        }
        break;
    case 6:
        if (GMesStatAllGet() == 2) {
            buriedTreasure_GameStep = 5;
            buriedTreasure_GameTimer = 0x3C;
            buriedTreasure_MesEndTimer = 0;
        }
        break;
    }
    buriedTreasure_SpriteMain();
    if (omSysExitReq != 0) {
        buriedTreasure_EndState = -1;
    }
    buriedTreasure_ExitCheck();
}

// Leaves the overlay after the fade out.
void buriedTreasure_ExitCheck(void) {
    if (buriedTreasure_EndState < 0 && WipeStatGet() == 0) {
        buriedTreasure_PlayerWorkKill();
        HuMemDirectFree(buriedTreasure_GroundDl);
        buriedTreasure_TreasureKill();
        HuAudSeqStop();
        omOvlReturnEx(1);
    }
}

// Shows the time.
void buriedTreasure_TimerInit(omObjData* obj) {
    obj->work[0] = GMesCreate(8, buriedTreasure_TimeLeft / 30, 160, 24);
    obj->func_ptr = &buriedTreasure_TimerMain;
}

// Shows the seconds that are left and removes the timer at the end.
void buriedTreasure_TimerMain(omObjData* obj) {
    GMesTimerValueSet((buriedTreasure_TimeLeft + 29) / 30);
    if (buriedTreasure_TimeLeft == 0 || buriedTreasure_EndState == 2) {
        obj->func_ptr = NULL;
        GMesTimerEnd();
    }
}

// Loads the model and motions of a player.
void buriedTreasure_PlayerInit(omObjData* obj) {
    unkGlobalStruct_00* player;
    s32 dir;
    s16 charNo;

    charNo = GwPlayer[buriedTreasure_PlayerOrder[buriedTreasure_PlayerNo]].character;
    dir = CharFileNoTbl[charNo].motionDir;

    obj->model[0] = LoadFormFile(dir | CharFileNoTbl[charNo].model[0], 0x69D);
    obj->func_ptr = &buriedTreasure_PlayerMain;
    obj->trans.x = buriedTreasure_PlayerPosTbl[buriedTreasure_PlayerNo].x;
    obj->trans.y = buriedTreasure_PlayerPosTbl[buriedTreasure_PlayerNo].y;
    obj->trans.z = buriedTreasure_PlayerPosTbl[buriedTreasure_PlayerNo].z;
    obj->rot.x = 90.0f;
    obj->rot.z = buriedTreasure_PlayerRotTbl[buriedTreasure_PlayerNo];
    obj->scale.z = 0.14f;
    obj->scale.y = 0.14f;
    obj->scale.x = 0.14f;

    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);

    obj->data = HuMemAllocTag(sizeof(unkGlobalStruct_00), 31000);
    memset(obj->data, 0, sizeof(unkGlobalStruct_00));

    player = obj->data;
    player->unk_3C = obj->rot.z + 180.0f;

    player->unk_D8 = HuMemAllocTag(obj->mtncnt * sizeof(unkGlobalStruct_00), 31000);
    memset(player->unk_D8, 0, obj->mtncnt * sizeof(unkGlobalStruct_00));

    player->unk_50 = 0;
    player->unk_52 = 0;
    player->unk_56 = GwPlayer[buriedTreasure_PlayerNo].port;
    player->unk_C0 = 65535;

    MgPlayerMotionRegister(obj, 0, dir | 0x40, 1, 0);
    MgPlayerMotionRegister(obj, 1, dir | 0x17, 1, 0x13);

    buriedTreasure_PlayerWorkCreate(obj)->playerNo = buriedTreasure_PlayerNo++;
}

// Runs a player every frame: moves, turns, digs and cannot walk through the ground.
void buriedTreasure_PlayerMain(omObjData *obj) {
    Vec3f pos;
    s16 snd;
    DigPlayerWork *player;
    DigPlayer *work;
    f32 angle;
    f32 goalAngle;
    f32 len;
    f32 dx;
    f32 dy;
    u16 btn;
    u32 stick;
    s16 sx;
    s16 sy;
    s16 hit;
    s16 i;
    s8 port;

    player = obj->data;
    work = buriedTreasure_PlayerWorkGet(obj);
    if (work->state >= 0) {
        work->state |= 0x80C0;
        work->flags = 1;
        work->radiusX = work->radiusY = 14;
        work->x = HmfModelData[obj->model[0]].posX;
        work->y = HmfModelData[obj->model[0]].posY;
        work->z = HmfModelData[obj->model[0]].posZ;
        work->startTimer = 0x40;
        work->goalAngle = obj->rot.z + 180.0f;
        work->goalX = 0;
        work->goalY = 0;
        work->comTimer = 0;
        work->digTimer = 0;
        work->hitTimer = 0;
        work->digPower = 2;
        work->vibrateTimer = 0;
        HmfModelData[obj->model[0]].attr &= ~4;
    }
    MgPlayerMotionSet(obj, 0);
    angle = player->angle;
    port = player->port;
    MgPlayerStateGet(obj);
    work->oldX = work->x;
    work->oldY = work->y;
    if (buriedTreasure_IsPadStopped == 0) {
        if (!(GwPlayer[work->playerNo].flags & 1)) {
            stick = MgStickSmooth(obj, ContStkX[port], ContStkY[port]);
            sx = stick >> 16;
            sy = stick;
            btn = ContBtn[port] & ~work->lastBtn;
            work->lastBtn = ContBtn[port];
        } else {
            sx = sy = 32;
            btn = buriedTreasure_ComMain(obj);
        }
    } else if (work->step == 0) {
        sx = sy = 32;
        btn = ((work->startTimer & 3) == 0) << 15;
    } else {
        sx = sy = 0;
        btn = 0;
    }
    if (work->vibrateTimer != 0) {
        work->vibrateTimer--;
    }
    if ((btn & 0x8000) && work->digTimer == 0) {
        work->digTimer = 8;
    }
    player->speed = sqrtf(sx * sx + sy * sy) / 6.0;
    if (player->speed > 16.0) {
        player->speed = 16.0f;
    }
    if (work->flags & 2) {
        player->speed *= 1.5;
    }
    if (work->digTimer == 0) {
        HmfModelData[obj->model[0]].motionSpeed = player->speed / 8.0;
    } else {
        if (work->flags & 2) {
            HmfModelData[obj->model[0]].motionSpeed = 6.0f;
        } else {
            HmfModelData[obj->model[0]].motionSpeed = 2.0f;
        }
        work->digTimer--;
    }
    if (player->speed != 0.0) {
        if (!(GwPlayer[work->playerNo].flags & 1) && work->step != 0) {
            goalAngle = atan2df(sx, -sy) + 180.0;
        } else {
            goalAngle = work->goalAngle;
        }
        if (goalAngle >= 360.0) {
            goalAngle -= 360.0;
        }
        if (goalAngle != angle) {
            if ((goalAngle - angle < -180.0f && goalAngle - angle < 0.0f) || (goalAngle - angle < 180.0f && goalAngle - angle > 0.0f)) {
                angle += 20.0f;
                if ((goalAngle - angle > -180.0f && goalAngle - angle < 0.0f) || (goalAngle - angle > 180.0f && goalAngle - angle > 0.0f)) {
                    angle = goalAngle;
                }
                if (angle > 360.0) {
                    angle -= 360.0;
                }
            } else {
                angle -= 20.0f;
                if ((goalAngle - angle < -180.0f && goalAngle - angle < 0.0f) || (goalAngle - angle < 180.0f && goalAngle - angle > 0.0f)) {
                    angle = goalAngle;
                }
                if (angle < 0.0) {
                    angle += 360.0;
                }
            }
        }
        player->angle = angle;
        obj->rot.z = angle - 180.0;
        work->x -= sindf(goalAngle) * player->speed / 10.0;
        work->y -= cosdf(goalAngle) * player->speed / 10.0;
    }
    if (btn & 0x8000) {
        dx = work->x - work->oldX;
        dy = work->y - work->oldY;
        len = sqrtf(dx * dx + dy * dy);
        if (len != 0.0) {
            dx /= len;
            dy /= len;
            if (work->flags & 2) {
                goalAngle = 2.0f;
            } else {
                goalAngle = 1.0f;
            }
            hit = buriedTreasure_GroundDig(dx * goalAngle + work->oldX, dy * goalAngle + work->oldY, work->digPower, &work->dirtColor, &snd);
            if (hit != 0) {
                if (work->vibrateTimer == 0 && buriedTreasure_IsPadStopped == 0) {
                    omVibrate(work->playerNo, 5, 0, 5);
                    work->vibrateTimer = 16;
                }
                snd = -1;
                if (work->flags & 2) {
                    snd = HuAudFXPlayPlayerChecked(0x1DF, work->playerNo);
                } else if (hit == 1) {
                    snd = HuAudFXPlayPlayerChecked(0x1DD, work->playerNo);
                } else {
                    snd = HuAudFXPlayPlayerChecked(0x1DE, work->playerNo);
                }
                if (snd >= 0) {
                    HuAudFXPitchSet(snd, ((buriedTreasure_RandGet() * 600) >> 16) - 300);
                }
                i = ((s16) work->x + 160) / 80 + ((s16) work->y + 120) / 60 * 4;
                if (i >= 0 && i < 16) {
                    buriedTreasure_DigCounts[i] += snd;
                }
                work->dirtAngle = obj->rot.z + 180.0;
                buriedTreasure_SpriteCreate(1, work->x, work->y, work->no);
            }
        }
    }
    if (work->step != 0) {
        buriedTreasure_PlayerCollide(work);
        buriedTreasure_GroundCollide(&work->x, &work->y, work->radiusX - 4);
        buriedTreasure_PosLimit(0, &work->x, &work->y, &work->z);
    } else if (--work->startTimer == 0) {
        work->step++;
    }
    buriedTreasure_WorldPosGet(work->x, work->y, work->z, &pos);
    obj->trans.x = pos.x;
    obj->trans.y = pos.y;
    obj->trans.z = pos.z;
    if (work->hitTimer != 0) {
        HmfModelData[obj->model[0]].attr ^= 4;
        if (--work->hitTimer == 0) {
            work->flags &= 0xFFFD;
            HmfModelData[obj->model[0]].attr &= ~4;
            work->digPower = 2;
        }
        if (buriedTreasure_IsPadStopped == 0 && !(work->hitTimer & 1)) {
            buriedTreasure_SpriteCreate(4, ((buriedTreasure_RandGet() * 16) >> 16) + work->x - 8.0f, ((buriedTreasure_RandGet() * 16) >> 16) + work->y - 8.0f, 0);
        }
    }
    MgPlayerMotionUpdate(obj);
}

// Unused in the game: a sprite that stays for 60 frames. No sprite of this type is created.
void buriedTreasure_IconSprMain(s16 no) {
    if (buriedTreasure_Sprites[no].state >= 0) {
        buriedTreasure_Sprites[no].state |= 0x8000;
        buriedTreasure_Sprites[no].timer = 60;
        SprAnimSet(buriedTreasure_Sprites[no].spr, 0, buriedTreasure_Anims[0], 0);
        HuSprAnmModeSet(buriedTreasure_Sprites[no].spr, 0, 0);
        SprBankSet(buriedTreasure_Sprites[no].spr, 0, buriedTreasure_Sprites[no].param);
    } else if (--buriedTreasure_Sprites[no].timer == 0) {
        buriedTreasure_SpriteKill(no);
    }
}

// The dirt that flies up, in the color of the ground there.
void buriedTreasure_DirtSprMain(s16 no) {
    DigPlayer* work;
    u8 r;
    u8 g;
    u8 b;

    if (buriedTreasure_Sprites[no].state >= 0) {
        buriedTreasure_Sprites[no].state |= 0x8000;
        buriedTreasure_Sprites[no].timer = 0;

        SprAnimSet(buriedTreasure_Sprites[no].spr, 0, buriedTreasure_Anims[4], 0);
        HuSprAnmModeSet(buriedTreasure_Sprites[no].spr, 0, 0);
        SprBankSet(buriedTreasure_Sprites[no].spr, 0, 0);

        work = buriedTreasure_PlayerWorks[buriedTreasure_Sprites[no].param];
        r = (f32) ((work->dirtColor & 0xF800) >> 8) * 0.75;
        g = (f32) ((work->dirtColor & 0x7C0) >> 3) * 0.75;
        b = (f32) ((work->dirtColor & 0x3E) << 2) * 0.75;

        HuSprColorAlphaSet(buriedTreasure_Sprites[no].spr, 0, r, g, b, 256);
        SprRotSet(buriedTreasure_Sprites[no].spr, 0, work->dirtAngle);
        SprPrioSet(buriedTreasure_Sprites[no].spr, 0, 0x9000);

        if (work->flags & 2) {
            SprScaleSet(buriedTreasure_Sprites[no].spr, 0, 1.5f, 1.5f);
        }
    } else if (++buriedTreasure_Sprites[no].timer >= 16) {
        buriedTreasure_SpriteKill(no);
    } else {
        SprBankSet(buriedTreasure_Sprites[no].spr, 0, buriedTreasure_Sprites[no].timer);
    }
}

// The sprite around a player who was hit. That never happens in the game.
void buriedTreasure_HitSprMain(s16 no) {
    if (buriedTreasure_Sprites[no].state >= 0) {
        buriedTreasure_Sprites[no].state |= 0x8000;
        SprAnimSet(buriedTreasure_Sprites[no].spr, 0, buriedTreasure_Anims[5], 0);
        HuSprAnmModeSet(buriedTreasure_Sprites[no].spr, 0, 1);
        SprScaleSet(buriedTreasure_Sprites[no].spr, 0, 0.2f, 0.2f);
        HuSprAnmSpeedSet(buriedTreasure_Sprites[no].spr, 0, 2.0f);
        SprPrioSet(buriedTreasure_Sprites[no].spr, 0, 0x9000);
    } else if (HuSprAnmFlagsGet(buriedTreasure_Sprites[no].spr, 0) & 2) {
        buriedTreasure_SpriteKill(no);
    }
}

// Returns the least dug one of the 16 areas of the ground, one by chance when there are more.
s16 buriedTreasure_AreaGet(void) {
    s16 areas[ARRAY_COUNT(buriedTreasure_DigCounts)];
    s16 num = 0;
    u32 min = U32_MAX;
    s16 i;

    for (i = 0; i < ARRAY_COUNT(buriedTreasure_DigCounts); i++) {
        if (buriedTreasure_DigCounts[i] < min) {
            num = 0;
            min = buriedTreasure_DigCounts[i];
        }
        if (buriedTreasure_DigCounts[i] == min) {
            areas[num++] = i;
        }
    }

    return areas[buriedTreasure_RandGet() * num >> 16];
}

// Chooses where a computer player digs. It may find the treasure when a part of it is open. Returns 1 when it goes to the treasure.
s16 buriedTreasure_ComTargetSet(DigPlayer* work) {
    DigTreasure* treasure;
    s16 ret = 0;
    s16 x;
    s16 y;
    s16 openNum;
    s16 i;

    if (!(work->flags & 4)) {
        for (i = 0; i < ARRAY_COUNT(buriedTreasure_Treasures); i++) {
            treasure = &buriedTreasure_Treasures[i];
            openNum = treasure->openNum;
            if ((buriedTreasure_RandGet() & 0xFF) < openNum * 28 + GwPlayer[work->playerNo].cpu_difficulty * 8) {
                work->flags |= 4;
                work->goalX = treasure->x - 160;
                work->goalY = treasure->y - 120;
                work->treasureNo = i;
                break;
            }
        }
        if (i == ARRAY_COUNT(buriedTreasure_Treasures)) {
            i = buriedTreasure_AreaGet();
            work->goalX = (buriedTreasure_RandGet() * 80 >> 16) + (i % 4) * 80 - 160;
            work->goalY = (buriedTreasure_RandGet() * 60 >> 16) + (i / 4) * 60 - 120;
        }
    } else {
        treasure = &buriedTreasure_Treasures[work->treasureNo];
        if (treasure->openNum == 0) {
            work->flags &= 0xFFFB;
            work->goalX = (buriedTreasure_RandGet() * 288 >> 16) - 144;
            work->goalY = (buriedTreasure_RandGet() * 208 >> 16) - 104;
        } else {
            x = treasure->x - 160;
            y = treasure->y - 120;
            work->goalX = x + (buriedTreasure_RandGet() * 32 >> 16) - 16;
            work->goalY = y + (buriedTreasure_RandGet() * 32 >> 16) - 16;
            ret = 1;
        }
    }

    return ret;
}

// Controls a computer player. Returns the buttons.
s32 buriedTreasure_ComMain(omObjData* obj) {
    DigPlayer* work;
    f32 dist;
    s32 angle;
    u16 btn;

    btn = 0;
    work = buriedTreasure_PlayerWorkGet(obj);

    dist = sqrtf(SQ(work->goalX - work->x) + SQ(work->goalY - work->y));

    if (work->comTimer != 0) {
        work->comTimer--;
    }

    if (dist < 4.0 || work->comTimer == 0) {
        if (buriedTreasure_ComTargetSet(work) == 0) {
            work->comTimer = (buriedTreasure_RandGet() & 63) + 64;
        } else {
            work->comTimer = (buriedTreasure_RandGet() & 7) + 8;
        }
    }

    angle = atan2df(work->goalX - work->x, work->goalY - work->y);

    work->goalAngle = angle + 180;
    if (work->goalAngle < 0) {
        work->goalAngle += 360;
    }

    if ((buriedTreasure_RandGet() & 0xFF) < GwPlayer[work->playerNo].cpu_difficulty * 8 + 56) {
        btn |= 0x8000;
    }

    return btn;
}
