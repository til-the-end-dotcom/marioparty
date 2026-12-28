// Game settings: while Koopa Troopa falls down a pipe, the players choose how many play, the characters, the computer
// levels, a handicap, the board and the number of turns. It also has the way into the rules and into a saved game.
// Most processes and objects here are state machines: work[1] is the state, and other objects set it to start
// something.

#include "AdventureModeSetup.h"

// Next number of players for up, down, left and right.
s32 adventureModeSetup_PanelMoveTbl[][4] = { { 2, 2, 1, 1 }, { 3, 3, 0, 0 }, { 0, 0, 3, 3 }, { 1, 1, 2, 2 } };

// Next character for the eight directions of the Control Stick.
s32 adventureModeSetup_CharMoveTbl[][8] = {
    { 3, 4, 1, 4, 3, 5, 2, 5 },
    { 4, 5, 2, 5, 4, 3, 0, 3 },
    { 5, 3, 0, 3, 5, 4, 1, 4 },
    { 0, 1, 4, 1, 0, 2, 5, 2 },
    { 1, 2, 5, 2, 1, 0, 3, 0 },
    { 2, 0, 3, 0, 2, 1, 4, 1 }
};

// x, start height, height in the group and z.
f32 adventureModeSetup_CharPosTbl[][4] = {
    { -70.0f, -200.0f, 75.0f, 500.0f },
    { 20.0f, -270.0f, 70.0f, 500.0f },
    { 120.0f, -350.0f, 65.0f, 500.0f },
    { -80.0f, -330.0f, -50.0f, 500.0f },
    { 10.0f, -500.0f, -25.0f, 500.0f },
    { 100.0f, -400.0f, -45.0f, 500.0f }
};

// Places of the chosen characters at the right side.
f32 adventureModeSetup_CharGoalTbl[][2] = {
    { 250.0f, 140.0f },
    { 250.0f, 70.0f },
    { 250.0f, 0.0f },
    { 250.0f, -70.0f }
};

f32 adventureModeSetup_PanelPosTbl[][2] = {
    { -100.0f, 60.0f },
    { -300.0f, 60.0f },
    { -100.0f, 130.0f },
    { -300.0f, 130.0f }
};

// Character that the cursor of each controller is on.
s32 adventureModeSetup_CharCursor[] = { 0, 1, 2, 3 };
f32 adventureModeSetup_CharEnterX[] = { -170.0f, 130.0f, -150.0f, 160.0f };
f32 adventureModeSetup_CharEnterZ[] = { -160.0f, -160.0f, 130.0f, 170.0f };
s32 adventureModeSetup_CharInitNum = 0;
s32 adventureModeSetup_PanelScaleF[] = { 0, 0, 0, 0 };
f32 adventureModeSetup_PanelRotY[] = { 0.0f, 0.0f, 0.0f, 0.0f };
s32 adventureModeSetup_PanelModel = 128;
s32 adventureModeSetup_PanelInitNum = 0;
s32 adventureModeSetup_MapNo = -1;

void adventureModeSetup_VarInit(void);
void adventureModeSetup_HandicapCreate(void);

void adventureModeSetup_NewGameEntry(void) {
    adventureModeSetup_Mode = 0;
    adventureModeSetup_Init();
}

void adventureModeSetup_RuleEntry(void) {
    adventureModeSetup_Mode = 1;
    adventureModeSetup_Init();
}

void adventureModeSetup_SaveGameEntry(void) {
    adventureModeSetup_Mode = 2;
    adventureModeSetup_Init();
}

void adventureModeSetup_StadiumEntry(void) {
    adventureModeSetup_Mode = 3;
    SetBoardFeatureFlag(FLAG_STADIUM);
    adventureModeSetup_Init();
}

// Sets up the systems and creates the objects.
void adventureModeSetup_Init(void) {
    s16 camera;
    s8 viewNo;
    s32 i;

    adventureModeSetup_VarInit();
    Hu3DAnimInit(0x32);
    HmfSprInit(0x20);
    omInitObjMan(0x3C, 0x3C);
    omSysObjInit();
    HuWinInit();
    omSysPauseEnableFlag = 1;
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, adventureModeSetup_CameraUpdate), 0xA0);
    omCameraInit(1);
    camera = omCameraViewAdd();
    viewNo = (u8) camera;
    ScissorSet(viewNo, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(viewNo, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(camera, 45.0f, 80.0f, 8000.0f);
    Hu3DCamSetPositionOrientation(0, &adventureModeSetup_CameraPos, &adventureModeSetup_CameraTarget, &adventureModeSetup_CameraUp);
    Hu3DCamUpdateMtx(0);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 8000.0f);
    adventureModeSetup_MainObj = omAddObj(1, 0, 0, -1, adventureModeSetup_MainInit);
    adventureModeSetup_PipeCreate();
    adventureModeSetup_CharCreate();
    adventureModeSetup_PlayerNumCreate();
    adventureModeSetup_MapCreate();
    adventureModeSetup_DialCreate();
    adventureModeSetup_CursorCreate();
    adventureModeSetup_ComLevelCreate();
    adventureModeSetup_HandicapCreate();
    omAddPrcObj(adventureModeSetup_MesMain, 0x1002, 0x800, 0);
    omAddPrcObj(adventureModeSetup_TurnMesMain, 0x1002, 0x800, 0);
    if (adventureModeSetup_Mode == 1) {
        MBModelInit();
        adventureModeSetup_StarObj = omAddObj(0x1E, 0, 0, -1, adventureModeSetup_StarInit);
    }
    if (adventureModeSetup_Mode == 2) {
        i = 0;
        MBSprSetInit();
        adventureModeSetup_SaveInfoSpr = MBPauseTurnNumCreate(1);
        do {
            if (adventureModeSetup_SaveInfoSpr->model[i] != -1) {
                SprAttrSet(adventureModeSetup_SaveInfoSpr->spriteGroup, i, 0x8000);
            }
            i += 1;
        } while (i < 7);
    }
}

// Puts an object in front of the camera: x to the side, y up, z away from it.
void adventureModeSetup_PosCalc(omObjData* obj, Vec3f* pos) {
    Vec3f vec;
    Vec3f* vecptr;
    f32 angle;

    vecptr = &vec;
    obj->trans.x = obj->trans.z = obj->trans.y = 0.0f;
    HuVecCopyXYZ(vecptr, adventureModeSetup_CameraPos.x, 0.0f, adventureModeSetup_CameraPos.z);

    vec.x -= adventureModeSetup_CameraTarget.x;
    vec.y -= 0.0f;
    vec.z -= adventureModeSetup_CameraTarget.z;
    if ((vec.x != 0.0f) || (vec.z != 0.0f)) {
        angle = HuAngleWrap(atan2df(vecptr->x, vecptr->z));
        obj->trans.x = adventureModeSetup_CameraPos.x - (sindf(angle) * pos->z);
        obj->trans.z = adventureModeSetup_CameraPos.z - (cosdf(angle) * pos->z);
    }
    HuVecCopyXYZ(vecptr, adventureModeSetup_CameraPos.x, 0.0f, adventureModeSetup_CameraPos.z);
    obj->trans.x = (cosdf(HuAngleWrap(atan2df(vecptr->x, vecptr->z))) * pos->x) + obj->trans.x;
    HuVecCopyXYZ(vecptr, 0.0f, adventureModeSetup_CameraPos.y, -adventureModeSetup_CameraPos.z);

    vecptr->x -= 0.0f;
    vecptr->y -= adventureModeSetup_CameraTargetY.x;
    vecptr->z += adventureModeSetup_CameraTargetY.y;
    if ((vecptr->z != 0.0f) || (vecptr->y != 0.0f)) {
        obj->trans.y = adventureModeSetup_CameraPosY.x - (cosdf(HuAngleWrap(atan2df(vecptr->z, vecptr->y))) * pos->z);
    }
    HuVecCopyXYZ(vecptr, 0.0f, -adventureModeSetup_CameraPosY.x, -adventureModeSetup_CameraPosY.y);
    obj->trans.y = (cosdf(HuAngleWrap(atan2df(vecptr->z, vecptr->y))) * pos->y) + obj->trans.y;
}

// The pipe slows down, stops and moves the other way: back to the village.
void adventureModeSetup_PipeUpMain(omObjData* obj) {
    if ((omPauseChk() + omAllPauseF) == 0) {
        adventureModeSetup_PipeScrollY += adventureModeSetup_PipeScrollSpeed;
        if (adventureModeSetup_Mode != 3) {
            adventureModeSetup_PipeScrollSpeed -= 0.7f;
            if (adventureModeSetup_PipeScrollSpeed < -3.0f) {
                adventureModeSetup_PipeScrollSpeed = -4.2f;
            }
        } else {
            adventureModeSetup_PipeScrollSpeed -= 0.5f;
            if (adventureModeSetup_PipeScrollSpeed < -3.0f) {
                adventureModeSetup_PipeScrollSpeed = -3.0f;
            }
        }
    }

    Hu3DModelTexScrollSet(*obj->model, adventureModeSetup_PipeScrollX, adventureModeSetup_PipeScrollY, adventureModeSetup_PipeTexSize[0], adventureModeSetup_PipeTexSize[1]);
}

// Moves the texture of the pipe, which looks like falling.
void adventureModeSetup_PipeMain(omObjData* obj) {
    if (adventureModeSetup_Mode != 3) {
        if ((omPauseChk() + omAllPauseF) == 0) {
            adventureModeSetup_PipeScrollY += 4.2f;
        }
    } else if ((omPauseChk() + omAllPauseF) == 0) {
        adventureModeSetup_PipeScrollY += 3.0f;
    }
    adventureModeSetup_PipeScrollY = adventureModeSetup_PipeScrollY;

    if (adventureModeSetup_PipeTexHeight < adventureModeSetup_PipeScrollY) {
        adventureModeSetup_PipeScrollY -= adventureModeSetup_PipeTexHeight;
    }

    Hu3DModelTexScrollSet(*obj->model, adventureModeSetup_PipeScrollX, adventureModeSetup_PipeScrollY, adventureModeSetup_PipeTexSize[0], adventureModeSetup_PipeTexSize[1]);
}

void adventureModeSetup_PipeInit(omObjData* obj) {
    *obj->model = ModelRead(adventureModeSetup_Mode != 3 ? 0x9000B : 0x9008A, 0x299);

    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->func_ptr = adventureModeSetup_PipeMain;

    Hu3DModelVtxBufferCopy(*obj->model);
    HuTexSizeGet(adventureModeSetup_Mode != 3 ? "12tt000_DEF" : "tsubo_DEF", adventureModeSetup_PipeTexSize);

    adventureModeSetup_PipeScrollX = adventureModeSetup_PipeScrollY = 0.0f;
    adventureModeSetup_PipeScrollSpeed = 3.0f;
}

void adventureModeSetup_PipeCreate(void) {
    adventureModeSetup_PipeObj = omAddObj(0xA, 1U, 0U, -1, adventureModeSetup_PipeInit);
    omSetStatBit(adventureModeSetup_PipeObj, 0xA0);
}

typedef struct {
    s16 unk_00;
    s16 unk_02;
} MotionInitWork;
typedef struct {
    char pad_00[0x4C];
    f32 unk_4C;
    char pad_50[2];
    s8 unk_52;
    char pad_53[3];
    s8 unk_56;
    char pad_57[9];
    s32 unk_60;
    char pad_64[0x2C];
    Vec unk_90;
    char pad_9C[8];
    f32 unk_A4;
    char pad_A8[9];
    s8 unk_B1;
    char pad_B2[0xA];
    f32 unk_BC;
    u16 unk_C0;
    char pad_C2[0x16];
    MotionInitWork *motionWork;
    char pad_DC[0xC];
} PlayerInitWork;
void MgPlayerFallSpeedSet(omObjData *arg0, f32 arg1);
void MgPlayerHeightSet(omObjData *arg0, f32 arg1);
void MgPlayerPunchReachSet(omObjData *arg0, f32 arg1);
void MgPlayerHitReachSet(omObjData *arg0, f32 arg1);

// Gives an object the work that the player functions of the minigames need.
void adventureModeSetup_PlayerWorkInit(omObjData *obj) {
    PlayerInitWork *work;
    s32 i;

    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    obj->data = HuMemAllocTag(sizeof(PlayerInitWork), 31000);
    memset(obj->data, 0, sizeof(PlayerInitWork));
    work = obj->data;
    work->motionWork = HuMemAllocTag(obj->mtncnt * sizeof(MotionInitWork), 31000);
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = -1;
    }
    for (i = 0; i < obj->mtncnt; i++) {
        work->motionWork[i].unk_00 = 0;
        work->motionWork[i].unk_02 = 0;
    }
    work->unk_56 = -1;
    work->unk_52 = 0;
    work->unk_A4 = 1.0f;
    work->unk_C0 = 0xFFFF;
    work->unk_4C = 0.5f;
    work->unk_BC = 1.0f;
    work->unk_60 = 0;
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet(obj, 150.0f);
    MgPlayerPunchReachSet(obj, 20.0f);
    MgPlayerHitReachSet(obj, 30.0f);
    MgPlayerFallSpeedSet(obj, 1000.0f);
    work->unk_90.x = work->unk_90.y = work->unk_90.z = 0.0f;
    work->unk_B1 = -1;
}

// 0 while Koopa Troopa falls or jumps.
s32 adventureModeSetup_GuideSwingCheck(s32 state) {
    if (state < 7) {
        if (state >= 1) {
            return 0;
        }
    }
    return 1;
}

// Process that opens and closes the message window and shows MesNext.
void adventureModeSetup_MesMain(void) {
    while (TRUE) {
        if (adventureModeSetup_MesOpenReq != 0) {
            adventureModeSetup_MesOpenReq = 0;
            HuWinStyledOpen(adventureModeSetup_MesWin, 1);
        }

        if (adventureModeSetup_MesNext != -1) {
            LoadStringIntoWindow(adventureModeSetup_MesWin, (void*) adventureModeSetup_MesNext, -1, -1);
            adventureModeSetup_MesNext = -1;
        }

        if (adventureModeSetup_MesCloseReq != 0) {
            while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                HuPrcVSleep();
            }
            HuWinStyledClose(adventureModeSetup_MesWin, 1);

            while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                HuPrcVSleep();
            }
            adventureModeSetup_MesCloseReq = 0;
        }
        HuPrcVSleep();
    }
}

// Process that shows TurnMesNext with the number of turns.
void adventureModeSetup_TurnMesMain(void) {
    while (TRUE) {
        if (adventureModeSetup_TurnMesNext != -1) {
            LoadStringIntoWindow(adventureModeSetup_MesWin, (void*) adventureModeSetup_TurnMesNext, -1, -1);
            HuWinInsertMesSet(adventureModeSetup_MesWin, adventureModeSetup_TurnMesNum, 0);

            while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                HuPrcVSleep();
            }
            adventureModeSetup_TurnMesNext = -1;

            if (adventureModeSetup_TurnMesOpenF == 0) {
                adventureModeSetup_TurnMesReadyF = 0;
                HuWinStyledOpen(adventureModeSetup_MesWin, 1);

                while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                    HuPrcVSleep();
                }
                adventureModeSetup_TurnMesOpenF = 1;
            }
            adventureModeSetup_TurnMesReadyF = 1;
        }
        HuPrcVSleep();
    }
}

#define ABS(x) ((x) < 0 ? -(x) : (x))
typedef struct {
    char pad_00[0x3C];
    f32 fallSpeed;
    f32 gravity;
    char pad_44[0x14];
    s32 fallTime;
    char pad_5C[0x10];
} GuideWork;
s32 MBSaveWinPadSet(s16);
void HuWinStyledTPLvlSet(s32 win, s32 alpha);
void adventureModeSetup_CameraDownInit(omObjData *);
void adventureModeSetup_CameraUpInit(omObjData *);
void adventureModeSetup_ExitMain(void);
extern f32 adventureModeSetup_CameraAngleY;
extern f32 adventureModeSetup_CameraAngleX;
extern f32 adventureModeSetup_CameraRiseAngle;
extern f32 adventureModeSetup_CameraTargetZ;

// Process of the guide, which leads through all settings: 1 to 6 falling, 7 to 10 number of players, 11 to 20
// characters, computer levels and handicap, 21 to 25 board, 26 to 28 turns, 32 and 33 rules, 34 saved game, 35 to 37 on
// to the board, 38 and 39 back to the village.
void adventureModeSetup_GuideMain(void) {
    Vec direction;
    s32 port;
    s32 starF = 0;
    omObjData *self = adventureModeSetup_GuideObj;
    GuideWork *actor = &((GuideWork *) &adventureModeSetup_CharWorkTbl)[self->work[0]];
    Vec *dirP = &direction;
    GW_PLAYER *player;
    f32 target;
    f32 step;
    f32 diff;
    s32 openF;
    s32 i;
    s32 j;

    while (1) {
        switch (self->work[1]) {
            case 0:
                break;
            case 1:
                if (adventureModeSetup_Mode != 2) {
                    adventureModeSetup_MesWin = HuWinStyledCreate(72, 188, 5);
                } else {
                    adventureModeSetup_MesWin = HuWinStyledCreate(72, 192, 3);
                }
                adventureModeSetup_FirstPad.first = port = MBSaveWinPadSet(adventureModeSetup_MesWin);
                HuWinMesColSet(adventureModeSetup_MesWin, 1);
                HuWinStyledTPLvlSet(adventureModeSetup_MesWin, 220);
                if (adventureModeSetup_Mode != 3) {
                    PlaySound(60);
                }
                actor->gravity = 4.0f;
                actor->fallSpeed = 40.0f;
                actor->fallTime = 0;
                adventureModeSetup_CameraAngleY = 0.0f;
                adventureModeSetup_CameraAngleX = 90.0f;
                adventureModeSetup_CameraRiseAngle = 0.0f;
                if (adventureModeSetup_Mode != 3) {
                    MgPlayerMotionSet(self, 3);
                }
                self->work[1] = 2;
            case 2:
                actor->fallSpeed += actor->gravity;
                if (actor->fallSpeed > 40.0f) {
                    actor->fallSpeed = 40.0f;
                    actor->fallTime++;
                }
                self->trans.y -= actor->fallSpeed;
                if (self->trans.y < -4654.0f) {
                    self->work[1] = 3;
                }
                adventureModeSetup_CameraPos.x = self->trans.x;
                adventureModeSetup_CameraPos.y = self->trans.y - sindf(adventureModeSetup_CameraAngleX) * 500.0f + sindf(adventureModeSetup_CameraRiseAngle) * 170.0f;
                adventureModeSetup_CameraPos.z = self->trans.z + 400.0f;
                adventureModeSetup_CameraTarget.x = sindf(adventureModeSetup_CameraAngleY) * 400.0f + self->trans.x;
                adventureModeSetup_CameraTargetY.x = self->trans.y - sindf(adventureModeSetup_CameraAngleX) * 200.0f + sindf(adventureModeSetup_CameraRiseAngle) * 170.0f;
                adventureModeSetup_CameraTargetZ = self->trans.z + 400.0f - cosdf(adventureModeSetup_CameraAngleY) * 400.0f;
                adventureModeSetup_CameraAngleY += 0.4f;
                if (adventureModeSetup_CameraAngleY > 20.0f) {
                    adventureModeSetup_CameraAngleY = 20.0f;
                }
                adventureModeSetup_CameraAngleX -= 6.0f;
                if (adventureModeSetup_CameraAngleX < 0.0f) {
                    adventureModeSetup_CameraAngleX = 0.0f;
                }
                if (adventureModeSetup_CameraAngleX == 0.0f) {
                    adventureModeSetup_CameraRiseAngle += 1.0f;
                    if (adventureModeSetup_CameraRiseAngle > 90.0f) {
                        adventureModeSetup_CameraRiseAngle = 90.0f;
                    }
                }
                break;
            case 3:
                self->work[1] = 4;
            case 4:
                actor->fallSpeed = 0.0f;
                if (adventureModeSetup_Mode != 3) {
                    MgPlayerMotionSet(self, 0);
                }
                switch (adventureModeSetup_Mode) {
                    case 1:
                        self->work[1] = 32;
                        break;
                    case 2:
                        self->work[1] = 34;
                        break;
                    case 0:
                    case 3:
                        self->work[1] = 7;
                        break;
                }
                break;
            case 5:
                actor->gravity = 2.0f;
                actor->fallSpeed = -25.0f;
                if (adventureModeSetup_Mode != 3) {
                    MgPlayerMotionSet(self, 1);
                }
                self->work[1] = 6;
            case 6:
                actor->fallSpeed += actor->gravity;
                if (actor->fallSpeed > 0.0f) {
                    actor->fallSpeed = 0.0f;
                    if (adventureModeSetup_Mode != 3) {
                        MgPlayerMotionSet(self, 0);
                    }
                    self->work[1] = 7;
                }
                self->trans.y -= actor->fallSpeed;
                break;
            case 7:
                if (adventureModeSetup_Mode != 3) {
                    LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (0x284), -1, -1);
                } else {
                    LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (0x26C), -1, -1);
                }
                HuWinStyledOpen(adventureModeSetup_MesWin, 1);
                // Original quirk: j is read below before it has a value when B is not pressed.
                while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                    HuPrcVSleep();
                }
                self->work[1] = 8;
                break;
            case 8:
                if (adventureModeSetup_Mode != 3) {
                    LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) 0x285, -1, -1);
                } else {
                    LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) 0x26D, -1, -1);
                    while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                        HuPrcVSleep();
                    }
                    LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) 0x26E, -1, -1);
                }
                while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                    HuPrcVSleep();
                }
                HuWinStyledClose(adventureModeSetup_MesWin, 1);
                self->work[1] = 9;
                break;
            case 9:
                adventureModeSetup_PlayerNumObj->work[1] = 1;
                self->work[1] = 10;
                break;
            case 10:
                if (adventureModeSetup_PlayerNumObj->work[1] == 0) {
                    if (adventureModeSetup_PlayerNum != -1) {
                        self->work[1] = 11;
                    } else {
                        self->work[1] = 38;
                    }
                }
                break;
            case 11:
                if (adventureModeSetup_Mode != 3) {
                    LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (0x286), -1, -1);
                } else {
                    LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (0x273), -1, -1);
                }
                HuWinStyledOpen(adventureModeSetup_MesWin, 1);
                while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                    HuPrcVSleep();
                }
                HuWinStyledClose(adventureModeSetup_MesWin, 1);
                self->work[1] = 12;
                break;
            case 12:
                adventureModeSetup_CharSelectObj->work[1] = 1;
                self->work[1] = 13;
                break;
            case 13:
                if (adventureModeSetup_CharSelectObj->work[1] == 0) {
                    if (adventureModeSetup_PlayerNum != 4) {
                        if (adventureModeSetup_PlayerNum != -1) {
                            self->work[1] = 14;
                        } else {
                            adventureModeSetup_PlayerNumObj->work[1] = 12;
                            self->work[1] = 29;
                        }
                    } else {
                        self->work[1] = 16;
                    }
                }
                break;
            case 14:
                if (adventureModeSetup_PlayerNum != 4) {
                    i = 0;
                    for (j = 0; j < 4; j++) {
                        i += (adventureModeSetup_PlayerChar[j] != -1);
                    }
                    if (i >= adventureModeSetup_PlayerNum) {
                        if (adventureModeSetup_Mode != 3) {
                            LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (adventureModeSetup_PlayerNum + 0x286), -1, -1);
                        } else {
                            LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (adventureModeSetup_PlayerNum + 0x273), -1, -1);
                        }
                        HuWinStyledOpen(adventureModeSetup_MesWin, 1);
                        while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                            HuPrcVSleep();
                        }
                    }
                }
                self->work[1] = 15;
                break;
            case 15:
                adventureModeSetup_CharSelectObj->work[1] = 6;
                self->work[1] = 16;
                break;
            case 16:
                if (adventureModeSetup_CharSelectObj->work[1] == 0) {
                    self->work[1] = 17;
                }
                break;
            case 17:
                adventureModeSetup_CharSelectObj->work[1] = 8;
                if (adventureModeSetup_Mode != 3) {
                    self->work[1] = 19;
                } else {
                    self->work[1] = 20;
                }
                break;
            case 19:
                if (adventureModeSetup_CharSelectObj->work[1] == 0) {
                    if (adventureModeSetup_PlayerNum < 4) {
                        for (j = adventureModeSetup_PlayerNum; j < 4; j++) {
                            adventureModeSetup_ComLevelObj[j]->work[1] = 1;
                        }
                        adventureModeSetup_CharSelectObj->work[1] = 19;
                    }
                    self->work[1] = 18;
                }
                break;
            case 20:
                if (adventureModeSetup_CharSelectObj->work[1] == 0) {
                    adventureModeSetup_CharSelectObj->work[1] = 21;
                    self->work[1] = 19;
                }
                break;
            case 18:
                if (adventureModeSetup_CharSelectObj->work[1] == 0) {
                    if (adventureModeSetup_Mode != 3) {
                        self->work[1] = 21;
                    } else {
                        self->work[1] = 26;
                    }
                }
                break;
            case 21:
                LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) 0x28A, -1, -1);
                HuWinStyledOpen(adventureModeSetup_MesWin, 1);
                while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                    HuPrcVSleep();
                }
                HuWinStyledClose(adventureModeSetup_MesWin, 1);
                self->work[1] = 22;
                break;
            case 22:
                adventureModeSetup_MapObj->work[1] = 1;
                self->work[1] = 23;
                break;
            case 23:
                if (adventureModeSetup_MapObj->work[1] == 0) {
                    self->work[1] = 24;
                }
                break;
            case 24:
                adventureModeSetup_MapObj->work[1] = 3;
                self->work[1] = 25;
                break;
            case 25:
                if (adventureModeSetup_MapObj->work[1] == 0) {
                    if (adventureModeSetup_BoardNo.first != -1) {
                        self->work[1] = 26;
                    } else if (adventureModeSetup_PlayerNum == 4) {
                        adventureModeSetup_CharSelectObj->work[1] = 12;
                        self->work[1] = 30;
                    } else {
                        self->work[1] = 19;
                    }
                }
                break;
            case 26:
                if (adventureModeSetup_Mode != 3) {
                    LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) 0x295, -1, -1);
                    HuWinStyledOpen(adventureModeSetup_MesWin, 1);
                } else {
                    LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) 0x27C, -1, -1);
                }
                while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                    HuPrcVSleep();
                }
                HuWinStyledClose(adventureModeSetup_MesWin, 1);
                self->work[1] = 27;
                break;
            case 27:
                adventureModeSetup_DialObj->work[1] = 1;
                self->work[1] = 28;
                break;
            case 28:
                if (adventureModeSetup_DialObj->work[1] == 0) {
                    if ((s32) adventureModeSetup_TurnType == -1) {
                        adventureModeSetup_MapObj->work[1] = 15;
                        self->work[1] = 31;
                    } else if ((s32) adventureModeSetup_TurnType == 1000) {
                        for (i = 0; i < 4; i++) {
                            adventureModeSetup_PlayerChar[i] = -1;
                        }
                        adventureModeSetup_CharSelectObj->work[1] = 17;
                        adventureModeSetup_Result.playerNum = -1;
                        adventureModeSetup_PlayerNumObj->work[1] = 13;
                        adventureModeSetup_Result.board = -1;
                        if (adventureModeSetup_Mode != 3) {
                            adventureModeSetup_MapObj->work[1] = 19;
                        }
                        adventureModeSetup_TurnType = (void *) -1;
                        adventureModeSetup_DialObj->work[1] = 6;
                        self->work[1] = 8;
                    } else {
                        self->work[1] = 37;
                    }
                }
                break;
            case 29:
                if (adventureModeSetup_PlayerNumObj->work[1] == 0) {
                    self->work[1] = 10;
                }
                break;
            case 30:
                if (adventureModeSetup_CharSelectObj->work[1] == 0) {
                    adventureModeSetup_CharSelectObj->work[1] = 4;
                    self->work[1] = 13;
                }
                break;
            case 31:
                if (adventureModeSetup_MapObj->work[1] == 0) {
                    if (adventureModeSetup_Mode != 3) {
                        adventureModeSetup_MapObj->work[1] = 3;
                        self->work[1] = 25;
                    } else if (adventureModeSetup_PlayerNum == 4) {
                        self->work[1] = 20;
                    } else {
                        self->work[1] = 19;
                    }
                }
                break;
            case 32:
                self->work[1] = 33;
                break;
            case 33:
                i = 0;
                openF = 0;
                do {
                    if ((i == 3) & (starF == 0)) {
                        starF = 1;
                        adventureModeSetup_StarObj->work[1] = 1;
                    }
                    LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (i + 0x29A), -1, -1);
                    if (openF == 0) {
                        openF = 1;
                        HuWinStyledOpen(adventureModeSetup_MesWin, 1);
                    }
                    while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                        if (ContDStkTrg[port] & 0x4000) {
                            LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) 0x2A6, -1, -1);
                            HuPrcVSleep();
                            j = HuWinChoiceWait(adventureModeSetup_MesWin, 1, 0);
                            if (j == 0) {
                                self->work[1] = 38;
                            } else {
                                i--;
                            }
                        }
                        if (j == 0) {
                            break;
                        }
                        HuPrcVSleep();
                    }
                    if (j == 0) {
                        break;
                    }
                    i++;
                    j = 1;
                } while (i < 6);
                HuWinStyledClose(adventureModeSetup_MesWin, 1);
                if (j != 0) {
                    adventureModeSetup_StarObj->work[1] = 3;
                    self->work[1] = 35;
                }
                break;
            case 34:
                for (i = 0; i < 7; i++) {
                    if (adventureModeSetup_SaveInfoSpr->model[i] != -1) {
                        SprAttrReset(adventureModeSetup_SaveInfoSpr->spriteGroup, i, 0x8000);
                    }
                }
                openF = 0;
                do {
                    LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) 0x2A7, -1, -1);
                    if (openF == 0) {
                        openF = 1;
                        HuWinStyledOpen(adventureModeSetup_MesWin, 1);
                    }
                    HuPrcVSleep();
                    i = HuWinChoiceWait(adventureModeSetup_MesWin, 0, 0);
                    if (i == 0) {
                        self->work[1] = 35;
                    } else {
                        LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) 0x2A6, -1, -1);
                        HuPrcVSleep();
                        j = HuWinChoiceWait(adventureModeSetup_MesWin, 1, 0);
                        if (j == 0) {
                            self->work[1] = 38;
                        }
                    }
                } while (((i == 0) | (j == 0)) == 0);
                HuWinStyledClose(adventureModeSetup_MesWin, 1);
                for (i = 0; i < 7; i++) {
                    if (adventureModeSetup_SaveInfoSpr->model[i] != -1) {
                        SprAttrSet(adventureModeSetup_SaveInfoSpr->spriteGroup, i, 0x8000);
                    }
                }
                break;
            case 35:
                omAddObj(100, 0, 0, -1, adventureModeSetup_CameraDownInit);
                if (adventureModeSetup_Mode != 3) {
                    MgPlayerMotionSet(self, 2);
                }
                for (i = 0; i < 6; i++) {
                    adventureModeSetup_CharObj[i]->work[3] &= ~8;
                }
                HuPrcVSleep();
                PlaySound(3);
                self->work[1] = 36;
                break;
            case 36:
                self->trans.y -= 20.0f;
                if (adventureModeSetup_Mode != 3) {
                    HuVecCopyXYZ(dirP, 0.0f, -adventureModeSetup_CameraPosY.x, adventureModeSetup_CameraPosY.y);
                    dirP->x -= 0.0f;
                    dirP->y += self->trans.y;
                    dirP->z -= self->trans.z;
                    target = HuAngleWrap(atan2df(dirP->y, dirP->z));
                    self->rot.x = HuAngleWrap(self->rot.x);
                    step = 5.0f;
                    if (self->rot.x < target) {
                        if (target - self->rot.x > 180.0f) {
                            step = -step;
                        }
                    } else {
                        if (self->rot.x - target < 180.0f) {
                            step = -step;
                        }
                    }
                    diff = target - self->rot.x;
                    if (diff < 0.0f) {
                        diff = -diff;
                    }
                    if (ABS(step) < diff) {
                        self->rot.x = HuAngleWrap(step + self->rot.x);
                    } else {
                        self->rot.x = target;
                    }
                }
                // At the end of the pipe. The rules and a saved game do not ask for settings, so they are filled in
                // here.
                if (self->trans.y < -5500.0f) {
                    switch (adventureModeSetup_Mode) {
                        case 0:
                        case 3:
                            break;
                        case 1:
                            adventureModeSetup_Result.playerNum = 1;
                            adventureModeSetup_Result.board = 8;
                            adventureModeSetup_Result.padF[0] = 0;
                            adventureModeSetup_Result.padF[1] = 0;
                            adventureModeSetup_Result.padF[2] = 0;
                            adventureModeSetup_Result.padF[3] = 0;
                            adventureModeSetup_Result.padF[adventureModeSetup_FirstPad.first] = 1;
                            adventureModeSetup_Result.turnType = 0;
                            adventureModeSetup_Result.charNo[0] = 0;
                            adventureModeSetup_Result.charNo[1] = 0;
                            adventureModeSetup_Result.charNo[2] = 0;
                            adventureModeSetup_Result.charNo[3] = 0;
                            SetBoardFeatureFlag(FLAG_RULES_HEARD);
                            break;
                        case 2:
                            adventureModeSetup_Result.playerNum = 0;
                            for (i = 0; i < 4; i++) {
                                player = &GwPlayer[i];
                                j = player->port;
                                if (player->flags &= 1) {
                                    adventureModeSetup_Result.padF[j] = 0;
                                } else {
                                    adventureModeSetup_Result.padF[j] = 1;
                                    adventureModeSetup_Result.playerNum++;
                                }
                            }
                            adventureModeSetup_Result.board = 8;
                            adventureModeSetup_Result.turnType = 0;
                            adventureModeSetup_Result.charNo[0] = 0;
                            adventureModeSetup_Result.charNo[1] = 0;
                            adventureModeSetup_Result.charNo[2] = 0;
                            adventureModeSetup_Result.charNo[3] = 0;
                            break;
                        default:
                            osSyncPrintf("how!! enter");
                            while (1) {
                                HuPrcVSleep();
                            }
                    }
                    if (adventureModeSetup_ExitF == 0) {
                        adventureModeSetup_ExitF = 1;
                        omAddPrcObj(adventureModeSetup_ExitMain, 0x1002, 0x800, 0);
                    }
                }
                break;
            case 37:
                adventureModeSetup_CharSelectObj->work[1] = 18;
                adventureModeSetup_PlayerNumObj->work[1] = 13;
                if (adventureModeSetup_Mode != 3) {
                    adventureModeSetup_MapObj->work[1] = 19;
                }
                adventureModeSetup_DialObj->work[1] = 6;
                self->work[1] = 35;
                break;
            case 38:
                omAddObj(100, 0, 0, -1, adventureModeSetup_CameraUpInit);
                adventureModeSetup_PipeObj->func_ptr = adventureModeSetup_PipeUpMain;
                HuPrcVSleep();
                PlaySound(3);
                self->work[1] = 39;
                break;
            case 39:
                self->trans.y += 20.0f;
                if (self->trans.y > -3500.0f && adventureModeSetup_ExitF == 0) {
                    adventureModeSetup_ExitF = 1;
                    adventureModeSetup_ExitBackF = 1;
                    omAddPrcObj(adventureModeSetup_ExitMain, 0x1002, 0x800, 0);
                }
                break;
        }
        MgPlayerMotionUpdate(self);
        HuPrcVSleep();
    }
}

// Follows the guide to the next place.
void adventureModeSetup_CameraMain(omObjData *obj) {
    omObjData *target = adventureModeSetup_GuideObj;

    switch (obj->work[1]) {
        case 0:
            adventureModeSetup_CameraTime = 40;
            adventureModeSetup_CameraSpeedY = -15.0f;
            obj->work[1] = 2;
            break;
        case 1:
            adventureModeSetup_CameraTime = 80;
            adventureModeSetup_CameraSpeedY = 15.0f;
            obj->work[1] = 2;
            break;
    }
    switch (obj->work[1]) {
        case 2:
            adventureModeSetup_CameraOfs.x = target->trans.x;
            adventureModeSetup_CameraOfs.y = target->trans.y;
            adventureModeSetup_CameraOfs.z = target->trans.z;
            adventureModeSetup_CameraOfsStep.x = (adventureModeSetup_CameraOfs.x - adventureModeSetup_CameraTarget.x) / adventureModeSetup_CameraTime;
            adventureModeSetup_CameraOfsStep.y = (adventureModeSetup_CameraOfs.y - adventureModeSetup_CameraTarget.y) / adventureModeSetup_CameraTime;
            adventureModeSetup_CameraOfsStep.z = (adventureModeSetup_CameraOfs.z - adventureModeSetup_CameraTarget.z) / adventureModeSetup_CameraTime;
            adventureModeSetup_CameraOfs.x = adventureModeSetup_CameraTarget.x - adventureModeSetup_CameraOfs.x;
            adventureModeSetup_CameraOfs.y = adventureModeSetup_CameraTarget.y - adventureModeSetup_CameraOfs.y;
            adventureModeSetup_CameraOfs.z = adventureModeSetup_CameraTarget.z - adventureModeSetup_CameraOfs.z;
            obj->work[1] = 3;
        case 3:
            if (--adventureModeSetup_CameraTime == -1) {
                obj->work[1] = 4;
                break;
            }
            adventureModeSetup_CameraPosY.x += adventureModeSetup_CameraSpeedY;
            adventureModeSetup_CameraTarget.x = target->trans.x + adventureModeSetup_CameraOfs.x;
            adventureModeSetup_CameraTarget.y = target->trans.y + adventureModeSetup_CameraOfs.y;
            adventureModeSetup_CameraTarget.z = target->trans.z + adventureModeSetup_CameraOfs.z;
            adventureModeSetup_CameraOfs.x += adventureModeSetup_CameraOfsStep.x;
            adventureModeSetup_CameraOfs.y += adventureModeSetup_CameraOfsStep.y;
            adventureModeSetup_CameraOfs.z += adventureModeSetup_CameraOfsStep.z;
            break;
        case 4:
            break;
    }
}

void adventureModeSetup_CameraDownInit(omObjData *obj) {
    obj->work[1] = 0;
    obj->func_ptr = adventureModeSetup_CameraMain;
}

void adventureModeSetup_CameraUpInit(omObjData* obj) {
    obj->work[1] = 1;
    obj->func_ptr = adventureModeSetup_CameraMain;
}

typedef struct { char pad_00[0x44]; f32 swing; char pad_48[0x24]; } CharSwingWork;

// Turns the guide to the camera and lets it float up and down.
void adventureModeSetup_GuideObjMain(omObjData *obj) {
    Vec vec;
    CharSwingWork *work = &((CharSwingWork *) &adventureModeSetup_CharWorkTbl)[obj->work[0]];
    Vec *vecptr = &vec;

    HuVecCopyXYZ(vecptr, adventureModeSetup_CameraPos.x, 0.0f, adventureModeSetup_CameraPos.z);
    vec.x -= obj->trans.x;
    vec.y -= 0.0f;
    vec.z -= obj->trans.z;
    obj->rot.y = HuAngleWrap(atan2df(vec.x, vec.z));
    if (obj->work[2] != 0) {
        HuVecCopyXYZ(vecptr, 0.0f, -adventureModeSetup_CameraPos.y, adventureModeSetup_CameraPos.z);
        vec.x -= 0.0f;
        vec.y += obj->trans.y;
        vec.z -= obj->trans.z;
        obj->rot.x = HuAngleWrap(atan2df(vec.y, vec.z));
    }
    if (adventureModeSetup_GuideSwingCheck(obj->work[1]) != 0) {
        work->swing += 5.0f;
        if (work->swing >= 360.0f) {
            work->swing -= 360.0f;
        }
    } else if (work->swing != 0.0f || work->swing != 180.0f) {
        work->swing += 5.0f;
        if (work->swing >= 360.0f) {
            work->swing -= 360.0f;
        }
        if (work->swing > 0.0f && work->swing < 5.0f) {
            work->swing = 0.0f;
        }
        if (work->swing > 180.0f && work->swing < 185.0f) {
            work->swing = 180.0f;
        }
    }
    HuMtxTransF(HmfModelData[obj->model[0]].mtx, 0.0f, sindf(work->swing) * 10.0f, 0.0f);
}

// Loads the guide who explains.
void adventureModeSetup_GuideInit(omObjData* obj) {
    adventureModeSetup_PlayerWorkInit(obj);
    if (adventureModeSetup_Mode != 3) {
        *obj->model = ModelRead(0x70000, 0xAB9);
    } else {
        *obj->model = ModelRead(0x6D, 0xAB9);
        Hu3DMotionAttrChange(*obj->model, 2, 2);
        HmfModelObjAttrSet(*obj->model, 0x70000000, 0);
    }

    obj->trans.x = 0.0f;
    obj->trans.y = -2400.0f;
    obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.5f;

    if (adventureModeSetup_Mode != 3) {
        MgPlayerMotionRegister(obj, 0, 0x70001, 1, 0);
        MgPlayerMotionRegister(obj, 1, 0x70003, 1, 0);
        MgPlayerMotionRegister(obj, 2, 0x70004, 1, 0);
        MgPlayerMotionRegister(obj, 3, 0x70005, 1, 0);
        MgPlayerMotionRegister(obj, 4, 0x70006, 1, 0);
        MgPlayerMotionRegister(obj, 5, 0x70007, 1, 0);
    }

    obj->func_ptr = adventureModeSetup_GuideObjMain;
    omAddPrcObj(adventureModeSetup_GuideMain, 0x1002U, 0x800, 0);
    obj->work[0] = 6;
    obj->work[1] = 0;

    if (adventureModeSetup_Mode != 3) {
        obj->work[2] = 0;
    } else {
        obj->work[2] = 1;
    }

    *(&adventureModeSetup_CharSwing + (obj->work[0] * 0x1B)) = 0;
    MgPlayerMotionUpdate(obj);
}

// The Star that is shown with the rules.
void adventureModeSetup_StarMain(omObjData *obj) {
    Vec dir;
    Vec *dirPtr = &dir;
    omObjData *guide = adventureModeSetup_GuideObj;

    switch (obj->work[1]) {
        case 0:
            break;
        case 1:
            adventureModeSetup_StarAngle = 0.0f;
            HuVecCopyXYZ(&adventureModeSetup_StarModel->coords, guide->trans.x + 150.0f, guide->trans.y - 150.0f, guide->trans.z);
            obj->work[1] = 2;
            break;
        case 2:
            adventureModeSetup_StarModel->coords.y += 20.0f;
            if (adventureModeSetup_StarModel->coords.y > guide->trans.y + 150.0f) {
                adventureModeSetup_StarPosY = adventureModeSetup_StarModel->coords.y;
                obj->work[1] = 4;
            }
            break;
        case 3:
            adventureModeSetup_StarModel->coords.y += 20.0f;
            if (adventureModeSetup_StarModel->coords.y > guide->trans.y + 500.0f) {
                obj->work[1] = 0;
            }
            break;
    }
    HuVecCopyXYZ(dirPtr, adventureModeSetup_CameraPos.x, adventureModeSetup_CameraPos.y, adventureModeSetup_CameraPos.z);
    dirPtr->x -= adventureModeSetup_StarModel->coords.x;
    dirPtr->y -= adventureModeSetup_StarModel->coords.y;
    dirPtr->z -= adventureModeSetup_StarModel->coords.z;
    HuVecNormalize(dirPtr);
    HuVecCopy3F(&adventureModeSetup_StarModel->rot, dirPtr);
    if (obj->work[1] == 4) {
        adventureModeSetup_StarAngle += 5.0f;
        if (adventureModeSetup_StarAngle >= 360.0f) {
            adventureModeSetup_StarAngle -= 360.0f;
        }
        adventureModeSetup_StarModel->coords.y = adventureModeSetup_StarPosY + sindf(adventureModeSetup_StarAngle) * 20.0f;
    }
}

void adventureModeSetup_StarInit(omObjData* obj) {
    Object *model;

    model = MBModelCreate(0x40U, NULL);
    adventureModeSetup_StarModel = model;
    adventureModeSetup_StarTrail = MBTrailCreate(model, 0);
    obj->func_ptr = adventureModeSetup_StarMain;
    obj->work[1] = 0;
}

typedef struct { s32 index; u16 sprites[4]; } ComLevelWork;
extern ComLevelWork adventureModeSetup_ComLevelWorkTbl[];
typedef struct { s32 index; u16 sprites[6]; } HandicapWork;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 time;
    f32 stepX;
    f32 stepY;
    f32 stepZ;
} CursorGoal;
extern CursorGoal adventureModeSetup_CursorWorkTbl[];
// workAll is work[0] to work[3] of the object in one word.
typedef struct { char pad_00[0x4C]; s32 workAll; } CharState;

// Next character in a direction that is free, -1 = none.
s32 adventureModeSetup_CharNextGet(s32 dir, s32 charNo) {
    s32 next = charNo;

    do {
        next = adventureModeSetup_CharMoveTbl[next][dir];
        if ((((CharState *) adventureModeSetup_CharObj[next])->workAll & 0xFFFF00) == 0) {
            return next;
        }
    } while (next != charNo);
    return -1;
}

typedef struct {
    char pad_00[0xC];
    Vec pos;
    Vec target;
    char pad_24[0x48];
} CharPosWork;
#define CAMERA_STEP_SET(frames) \
    do { \
        adventureModeSetup_CameraStepTime = (frames); \
        adventureModeSetup_CameraStepNo = 0; \
        adventureModeSetup_CameraStepX = adventureModeSetup_CameraTarget.x / (f32) (frames); \
        adventureModeSetup_CameraStepZ = adventureModeSetup_CameraTarget.y; \
        adventureModeSetup_CameraStepZ = adventureModeSetup_CameraTarget.z / (f32) (frames); \
    } while (0)
void MBPlayerComLevelSet(s32 index, u8 b);
// This and the next three are set, but never read.
extern s32 adventureModeSetup_CameraStepTime;
extern s32 adventureModeSetup_CameraStepNo;
extern s32 adventureModeSetup_BackF;
extern s32 adventureModeSetup_MesOpenF;
extern f32 adventureModeSetup_CameraStepX;
extern f32 adventureModeSetup_CameraStepZ;

// Process that lets the players choose characters: 1 to 4 they come in, 5 all players choose at the same time, 6 and 7
// player 1 chooses for the computer, 19 and 20 computer levels, 21 and 22 handicap.
void adventureModeSetup_CharSelectMain(void) {
    s32 charPrev[4];
    omObjData *self;
    omObjData *cursor;
    omObjData *panel;
    CharPosWork *work;
    CursorGoal *goal;
    s32 direction;
    s32 count;
    s32 i;
    s32 j;
    s32 k;
    s32 n;

    while (1) {
        self = adventureModeSetup_CharSelectObj;
        switch (self->work[1]) {
            case 0:
                break;
            case 1:
                for (i = 0; i < 6; i++) {
                    cursor = adventureModeSetup_CharObj[i];
                    Hu3DModelAttrChange(cursor->model[0], 4, 0);
                    work = &((CharPosWork *) &adventureModeSetup_CharWorkTbl)[i];
                    work->pos.x = adventureModeSetup_CharPosTbl[i][0];
                    work->pos.y = adventureModeSetup_CharPosTbl[i][1];
                    work->target.y = adventureModeSetup_CharPosTbl[i][2];
                    work->pos.z = adventureModeSetup_CharPosTbl[i][3];
                }
            case 2:
                for (i = 0; i < 6; i++) {
                    cursor = adventureModeSetup_CharObj[i];
                    cursor->work[1] = 1;
                }
                for (i = 0; i < 6; i++) {
                    adventureModeSetup_CharObj[i]->work[2] = 1;
                }
                self->work[1] = 3;
                break;
            case 3:
                for (i = 0; i < 6; i++) {
                    if (adventureModeSetup_CharObj[i]->work[1] != 0) {
                        break;
                    }
                }
                if (i == 6) {
                    self->work[1] = 4;
                }
                break;
            case 4:
                for (i = 0; i < 6; i++) {
                    adventureModeSetup_CharObj[i]->work[2] = 1;
                }
                for (i = 0, j = 0; j < adventureModeSetup_Result.playerNum; i++) {
                    if (adventureModeSetup_Result.padF[i] != 0) {
                        adventureModeSetup_CharCursor[i] = j;
                        adventureModeSetup_CharObj[j]->work[2] = 2;
                        j++;
                    }
                }
                for (i = adventureModeSetup_FirstPad.first, j = 0; j < adventureModeSetup_FirstPad.second; i++) {
                    if (adventureModeSetup_Result.padF[i] != 0) {
                        j++;
                        cursor = adventureModeSetup_CursorObj[i];
                        panel = adventureModeSetup_CharObj[adventureModeSetup_CharCursor[i]];
                        cursor->work[1] = 2;
                        cursor->trans.x = panel->trans.x;
                        cursor->trans.y = panel->trans.y;
                        cursor->trans.z = panel->trans.z;
                    }
                }
                self->work[1] = 5;
                break;
            case 5:
                if (adventureModeSetup_Result.playerNum < 4) {
                    adventureModeSetup_MesOpenF = 1;
                } else {
                    adventureModeSetup_MesOpenF = 0;
                }
                for (j = 0, i = 0; j < 4; j++) {
                    if (adventureModeSetup_Result.charNo[j] != -1) {
                        i += (adventureModeSetup_CharObj[adventureModeSetup_Result.charNo[j]]->work[1] == 0 && (adventureModeSetup_CharObj[adventureModeSetup_Result.charNo[j]]->work[3] & 4));
                    }
                }
                if (i >= adventureModeSetup_Result.playerNum) {
                    if (adventureModeSetup_MesCloseReq == 0) {
                        self->work[1] = 0;
                    }
                    break;
                }
                for (i = 0; i < 6; i++) {
                    if (adventureModeSetup_CharObj[i]->work[3] & 2) {
                        panel = adventureModeSetup_CharObj[i];
                        for (j = 0; j < 4; j++) {
                            if (adventureModeSetup_Result.charNo[j] == i) {
                                break;
                            }
                        }
                        if (j < 4) {
                            for (k = 0, n = j; k < 5; k++) {
                                if (adventureModeSetup_Result.padF[k] != 0) {
                                    if (n == 0) {
                                        break;
                                    }
                                    n--;
                                }
                            }
                            cursor = adventureModeSetup_CursorObj[k];
                            cursor->work[1] = 2;
                            cursor->trans.x = panel->trans.x;
                            cursor->trans.y = panel->trans.y;
                            cursor->trans.z = panel->trans.z;
                            adventureModeSetup_CharCursor[k] = i;
                        }
                        panel->work[2] = 2;
                        panel->work[3] &= ~3;
                        adventureModeSetup_Result.charNo[j] = -1;
                    }
                }
                for (i = adventureModeSetup_FirstPad.first, count = 0; count < adventureModeSetup_FirstPad.second; i++) {
                    if (adventureModeSetup_Result.padF[i] != 0) {
                        cursor = adventureModeSetup_CharObj[adventureModeSetup_CharCursor[i]];
                        count++;
                        if (cursor->work[1] == 0) {
                            if (cursor->work[3] & 1) {
                                cursor->work[3] &= ~1;
                                n = 0;
                                for (k = 0; k < i; k++) {
                                    n += (adventureModeSetup_Result.padF[k] != 0);
                                }
                                adventureModeSetup_Result.charNo[n] = -1;
                                if (adventureModeSetup_CursorObj[i]->work[1] == 0) {
                                    adventureModeSetup_CursorObj[i]->work[1] = 2;
                                }
                            }
                            if (ContDStkTrg[i] & 0x4000) {
                                for (j = 0; j < 4; j++) {
                                    if (adventureModeSetup_Result.charNo[j] != -1) {
                                        break;
                                    }
                                }
                                if (j >= 4) {
                                    for (j = 0; j < 6; j++) {
                                        if (adventureModeSetup_CharObj[j]->work[1] != 0) {
                                            break;
                                        }
                                    }
                                    if (j >= 6) {
                                        for (j = 0; j < 6; j++) {
                                            cursor = adventureModeSetup_CharObj[j];
                                            cursor->work[1] = 11;
                                        }
                                        for (j = 0; j < 4; j++) {
                                            adventureModeSetup_CursorObj[j]->work[1] = 1;
                                        }
                                        adventureModeSetup_Result.playerNum = -1;
                                        self->work[1] = 0;
                                    }
                                }
                                n = 0;
                                for (k = 0; k < i; k++) {
                                    n += (adventureModeSetup_Result.padF[k] != 0);
                                }
                                if (adventureModeSetup_Result.charNo[n] != -1) {
                                    adventureModeSetup_CharObj[adventureModeSetup_CharCursor[i]]->work[2] = 2;
                                    adventureModeSetup_CharObj[adventureModeSetup_CharCursor[i]]->work[3] |= 1;
                                    adventureModeSetup_CharObj[adventureModeSetup_CharCursor[i]]->work[1] = 8;
                                }
                            }
                            if (adventureModeSetup_CursorObj[i]->work[1] == 5) {
                                direction = -1;
                                if (ContDStkTrg[i] & 0x800) {
                                    direction = 0;
                                }
                                if (ContDStkTrg[i] & 0x100) {
                                    direction = 2;
                                }
                                if (ContDStkTrg[i] & 0x400) {
                                    direction = 4;
                                }
                                if (ContDStkTrg[i] & 0x200) {
                                    direction = 6;
                                }
                                if ((ContDStkTrg[i] & 0x800) && (ContDStkTrg[i] & 0x100)) {
                                    direction = 1;
                                }
                                if ((ContDStkTrg[i] & 0x400) && (ContDStkTrg[i] & 0x100)) {
                                    direction = 3;
                                }
                                if ((ContDStkTrg[i] & 0x400) && (ContDStkTrg[i] & 0x200)) {
                                    direction = 5;
                                }
                                if ((ContDStkTrg[i] & 0x800) && (ContDStkTrg[i] & 0x200)) {
                                    direction = 7;
                                }
                                if (ContDStkTrg[i] & 0x8000) {
                                    HuAudFXPlayPlayerChecked(adventureModeSetup_CharCursor[i] + 1105, i);
                                    RepeatVibrator(i, 2, 3, 10);
                                    adventureModeSetup_Result.charNo[count - 1] = adventureModeSetup_CharCursor[i];
                                    adventureModeSetup_CursorObj[i]->work[1] = 1;
                                    for (k = 0, n = 0; k <= i; k++) {
                                        n += (adventureModeSetup_Result.padF[k] != 0);
                                    }
                                    adventureModeSetup_CharObj[adventureModeSetup_CharCursor[i]]->work[1] = n + 2;
                                    break;
                                }
                                if (direction != -1) {
                                    charPrev[i] = adventureModeSetup_CharCursor[i];
                                    adventureModeSetup_CharCursor[i] = adventureModeSetup_CharNextGet(direction, adventureModeSetup_CharCursor[i]);
                                    if (adventureModeSetup_CharCursor[i] == -1) {
                                        adventureModeSetup_CharCursor[i] = charPrev[i];
                                        n = direction + 2;
                                        if (n >= 4) {
                                            n = direction - 2;
                                        }
                                        adventureModeSetup_CharCursor[i] = adventureModeSetup_CharNextGet(n, adventureModeSetup_CharMoveTbl[adventureModeSetup_CharCursor[i]][direction]);
                                        if (adventureModeSetup_CharCursor[i] == -1) {
                                            adventureModeSetup_CharCursor[i] = charPrev[i];
                                        }
                                    }
                                    if (charPrev[i] != adventureModeSetup_CharCursor[i]) {
                                        cursor = adventureModeSetup_CharObj[charPrev[i]];
                                        cursor->work[2] = 1;
                                        cursor = adventureModeSetup_CharObj[adventureModeSetup_CharCursor[i]];
                                        cursor->work[2] = 2;
                                        panel = adventureModeSetup_CursorObj[i];
                                        panel->work[1] = 3;
                                        goal = &adventureModeSetup_CursorWorkTbl[i];
                                        goal->x = cursor->trans.x;
                                        goal->y = cursor->trans.y;
                                        goal->z = cursor->trans.z;
                                    }
                                }
                            }
                        }
                    }
                }
                break;
            case 6:
                for (i = 0; i < 6; i++) {
                    if (adventureModeSetup_CharObj[i]->work[2] == 0) {
                        cursor = adventureModeSetup_CursorObj[adventureModeSetup_FirstPad.first];
                        cursor->work[1] = 2;
                        panel = adventureModeSetup_CharObj[i];
                        cursor->trans.x = panel->trans.x;
                        cursor->trans.y = panel->trans.y;
                        cursor->trans.z = panel->trans.z;
                        panel->work[2] = 2;
                        adventureModeSetup_CharCursor[adventureModeSetup_FirstPad.first] = i;
                        break;
                    }
                }
                if (adventureModeSetup_Mode != 3) {
                    LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (0x2A8), -1, -1);
                } else {
                    LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (0x281), -1, -1);
                }
                while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                    HuPrcVSleep();
                }
                self->work[1] = 7;
            case 7:
                if (adventureModeSetup_CharObj[adventureModeSetup_CharCursor[adventureModeSetup_FirstPad.first]]->work[1] != 0) {
                    break;
                }
                for (i = 0; i < 4; i++) {
                    if (adventureModeSetup_Result.charNo[i] == -1) {
                        break;
                    }
                }
                if (i < 1 || i > 3) {
                    while (1) {
                    }
                }
                if (adventureModeSetup_CharObj[adventureModeSetup_Result.charNo[i - 1]]->work[3] & 2) {
                    adventureModeSetup_CharObj[adventureModeSetup_Result.charNo[i - 1]]->work[2] = 1;
                    adventureModeSetup_CharObj[adventureModeSetup_Result.charNo[i - 1]]->work[3] &= ~3;
                    adventureModeSetup_Result.charNo[i - 1] = -1;
                }
                if (adventureModeSetup_CursorObj[adventureModeSetup_FirstPad.first]->work[1] != 5) {
                    break;
                }
                if (ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x4000) {
                    for (i = 0; i < 6; i++) {
                        if (adventureModeSetup_CharObj[i]->work[1] != 0) {
                            break;
                        }
                    }
                    if (i >= 6) {
                        for (i = 0; i < 4; i++) {
                            if (adventureModeSetup_Result.charNo[i] == -1) {
                                break;
                            }
                        }
                        if (adventureModeSetup_Result.playerNum >= i) {
                            for (j = i - 1; j >= 0; j--) {
                                adventureModeSetup_CursorObj[adventureModeSetup_FirstPad.first]->work[1] = 1;
                                adventureModeSetup_CharObj[adventureModeSetup_Result.charNo[j]]->work[3] |= 2;
                                adventureModeSetup_CharObj[adventureModeSetup_Result.charNo[j]]->work[1] = 8;
                            }
                            HuWinStyledClose(adventureModeSetup_MesWin, 1);
                            adventureModeSetup_CharObj[adventureModeSetup_CharCursor[adventureModeSetup_FirstPad.first]]->work[2] = 1;
                            adventureModeSetup_GuideObj->work[1] = 13;
                            self->work[1] = 16;
                        } else {
                            if (adventureModeSetup_Mode != 3) {
                                s32 first = adventureModeSetup_Result.playerNum - 0x2A8;

                                LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (i - first - 1), -1, -1);
                            } else {
                                s32 first = adventureModeSetup_Result.playerNum - 0x281;

                                LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (i - first - 1), -1, -1);
                            }
                            while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                                HuPrcVSleep();
                            }
                            adventureModeSetup_CharObj[adventureModeSetup_Result.charNo[i - 1]]->work[3] |= 2;
                            adventureModeSetup_CharObj[adventureModeSetup_Result.charNo[i - 1]]->work[1] = 8;
                        }
                        break;
                    }
                }
                direction = -1;
                if (ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x800) {
                    direction = 0;
                }
                if (ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x100) {
                    direction = 2;
                }
                if (ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x400) {
                    direction = 4;
                }
                if (ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x200) {
                    direction = 6;
                }
                if ((ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x800) && (ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x100)) {
                    direction = 1;
                }
                if ((ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x400) && (ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x100)) {
                    direction = 3;
                }
                if ((ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x400) && (ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x200)) {
                    direction = 5;
                }
                if ((ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x800) && (ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x200)) {
                    direction = 7;
                }
                if (ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x8000) {
                    for (i = 0; i < 4; i++) {
                        if (adventureModeSetup_Result.charNo[i] == -1) {
                            break;
                        }
                    }
                    if (i < 4) {
                        adventureModeSetup_Result.charNo[i] = adventureModeSetup_CharCursor[adventureModeSetup_FirstPad.first];
                    }
                    for (i = 0; i < 4; i++) {
                        if (adventureModeSetup_Result.charNo[i] == -1) {
                            break;
                        }
                    }
                    if (i >= 4) {
                        adventureModeSetup_CursorObj[adventureModeSetup_FirstPad.first]->work[1] = 1;
                        self->work[1] = 0;
                    } else {
                        if (adventureModeSetup_Mode != 3) {
                            s32 first = adventureModeSetup_Result.playerNum - 0x2A8;

                            LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (i - first), -1, -1);
                        } else {
                            s32 first = adventureModeSetup_Result.playerNum - 0x281;

                            LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (i - first), -1, -1);
                        }
                        while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                            HuPrcVSleep();
                        }
                    }
                    HuAudFXPlayPlayerChecked(adventureModeSetup_CharCursor[adventureModeSetup_FirstPad.first] + 1105, i - 1);
                    adventureModeSetup_CharObj[adventureModeSetup_CharCursor[adventureModeSetup_FirstPad.first]]->work[1] = i + 2;
                    if (i < 4) {
                        for (i = 0; i < 6; i++) {
                            if (adventureModeSetup_CharObj[i]->work[1] == 0 && adventureModeSetup_CharObj[i]->work[2] == 0) {
                                panel = adventureModeSetup_CharObj[i];
                                cursor = adventureModeSetup_CursorObj[adventureModeSetup_FirstPad.first];
                                cursor->work[1] = 2;
                                cursor->trans.x = panel->trans.x;
                                cursor->trans.y = panel->trans.y;
                                cursor->trans.z = panel->trans.z;
                                panel->work[2] = 2;
                                adventureModeSetup_CharCursor[adventureModeSetup_FirstPad.first] = i;
                                break;
                            }
                        }
                    }
                } else if (direction != -1) {
                    charPrev[adventureModeSetup_FirstPad.first] = adventureModeSetup_CharCursor[adventureModeSetup_FirstPad.first];
                    adventureModeSetup_CharCursor[adventureModeSetup_FirstPad.first] = adventureModeSetup_CharNextGet(direction, adventureModeSetup_CharCursor[adventureModeSetup_FirstPad.first]);
                    if (adventureModeSetup_CharCursor[adventureModeSetup_FirstPad.first] == -1) {
                        adventureModeSetup_CharCursor[adventureModeSetup_FirstPad.first] = charPrev[adventureModeSetup_FirstPad.first];
                        n = direction + 2;
                        if (n >= 4) {
                            n = direction - 2;
                        }
                        adventureModeSetup_CharCursor[adventureModeSetup_FirstPad.first] = adventureModeSetup_CharNextGet(n, adventureModeSetup_CharMoveTbl[adventureModeSetup_CharCursor[adventureModeSetup_FirstPad.first]][direction]);
                        if (adventureModeSetup_CharCursor[adventureModeSetup_FirstPad.first] == -1) {
                            adventureModeSetup_CharCursor[adventureModeSetup_FirstPad.first] = charPrev[adventureModeSetup_FirstPad.first];
                        }
                    }
                    if (charPrev[adventureModeSetup_FirstPad.first] != adventureModeSetup_CharCursor[adventureModeSetup_FirstPad.first]) {
                        cursor = adventureModeSetup_CharObj[charPrev[adventureModeSetup_FirstPad.first]];
                        cursor->work[2] = 1;
                        cursor = adventureModeSetup_CharObj[adventureModeSetup_CharCursor[adventureModeSetup_FirstPad.first]];
                        cursor->work[2] = 2;
                        panel = adventureModeSetup_CursorObj[adventureModeSetup_FirstPad.first];
                        panel->work[1] = 3;
                        goal = &adventureModeSetup_CursorWorkTbl[adventureModeSetup_FirstPad.first];
                        goal->x = cursor->trans.x;
                        goal->y = cursor->trans.y;
                        goal->z = cursor->trans.z;
                    }
                }
                break;
            case 8:
                for (i = 0; i < 6; i++) {
                    if (adventureModeSetup_CharObj[i]->work[1] != 0) {
                        break;
                    }
                }
                if (i >= 6) {
                    for (i = 0; i < 6; i++) {
                        if (adventureModeSetup_CharObj[i]->work[2] == 0) {
                            adventureModeSetup_CharObj[i]->work[1] = 10;
                        }
                    }
                    self->work[1] = 9;
                }
                break;
            case 9:
                CAMERA_STEP_SET(10);
                self->work[1] = 10;
            case 10:
                self->work[1] = 11;
                break;
            case 12:
                for (i = 0; i < 6; i++) {
                    if (adventureModeSetup_CharObj[i]->work[2] == 0) {
                        work = &((CharPosWork *) &adventureModeSetup_CharWorkTbl)[i];
                        work->pos.x = adventureModeSetup_CharPosTbl[i][0];
                        work->pos.y = adventureModeSetup_CharPosTbl[i][1];
                        work->target.y = adventureModeSetup_CharPosTbl[i][2];
                        work->pos.z = adventureModeSetup_CharPosTbl[i][3];
                        adventureModeSetup_CharObj[i]->work[1] = 1;
                    }
                }
                self->work[1] = 13;
                break;
            case 13:
                for (i = 0; i < 6; i++) {
                    if (adventureModeSetup_CharObj[i]->work[1] != 0) {
                        self->work[1] = 14;
                    }
                }
                break;
            case 14:
                for (i = 0; i < 6; i++) {
                    if (adventureModeSetup_CharObj[i]->work[2] == 3) {
                        adventureModeSetup_CharObj[i]->work[3] |= 1;
                        adventureModeSetup_CharObj[i]->work[1] = 8;
                    }
                }
                self->work[1] = 15;
                break;
            case 15:
                for (i = 0; i < 6; i++) {
                    if (adventureModeSetup_CharObj[i]->work[1] != 0) {
                        for (j = 0; j < adventureModeSetup_Result.playerNum; j++) {
                            adventureModeSetup_CharObj[j]->work[2] = 2;
                        }
                        for (; j < 6; j++) {
                            adventureModeSetup_CharObj[j]->work[2] = 1;
                        }
                        for (j = 0; j < 4; j++) {
                            adventureModeSetup_Result.charNo[j] = -1;
                        }
                        break;
                    }
                }
                if (i >= 6) {
                    self->work[1] = 0;
                }
                break;
            case 16:
                for (i = 0; i < 6; i++) {
                    if (adventureModeSetup_CharObj[i]->work[1] != 0) {
                        break;
                    }
                }
                if (i >= 6) {
                    self->work[1] = 5;
                }
                break;
            case 17:
                for (i = 0; i < 6; i++) {
                    adventureModeSetup_CharObj[i]->work[1] = 13;
                }
                for (j = adventureModeSetup_Result.playerNum; j < 4; j++) {
                    adventureModeSetup_ComLevelObj[j]->work[1] = 1;
                }
                for (j = 0; j < 4; j++) {
                    adventureModeSetup_HandicapObj[j]->work[1] = 1;
                }
                self->work[1] = 0;
                break;
            case 18:
                for (j = adventureModeSetup_Result.playerNum; j < 4; j++) {
                    adventureModeSetup_ComLevelObj[j]->work[1] = 1;
                }
                for (j = 0; j < 4; j++) {
                    adventureModeSetup_HandicapObj[j]->work[1] = 1;
                }
                i = 0;
                HuPrcVSleep();
                HuPrcVSleep();
                for (; i < 6; i++) {
                    adventureModeSetup_CharObj[i]->work[1] = 14;
                }
                self->work[1] = 0;
                break;
            case 19:
                if (adventureModeSetup_Result.playerNum < 3) {
                    for (count = adventureModeSetup_Result.playerNum; count < 4; count++) {
                        MgPlayerMotionSet(adventureModeSetup_CharObj[adventureModeSetup_Result.charNo[count]], 2);
                    }
                    if (adventureModeSetup_Mode != 3) {
                        LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (0x2A5), -1, -1);
                    } else {
                        LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (0x27B), -1, -1);
                    }
                    if (adventureModeSetup_MesOpenF == 0) {
                        adventureModeSetup_MesOpenF = 1;
                        HuWinStyledOpen(adventureModeSetup_MesWin, 1);
                    }
                    while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                        HuPrcVSleep();
                    }
                    i = HuWinChoiceWait(adventureModeSetup_MesWin, 2, 0);
                    switch (i) {
                        case 0:
                            for (j = adventureModeSetup_Result.playerNum; j < 4; j++) {
                                MBPlayerComLevelSet(j, 0);
                                adventureModeSetup_ComLevelWorkTbl[j].index = 1;
                                adventureModeSetup_ComLevelObj[j]->work[1] = 3;
                                adventureModeSetup_ComLevelObj[j]->work[3] = adventureModeSetup_Result.charNo[j];
                            }
                            break;
                        case 1:
                            adventureModeSetup_BackF = 0;
                            self->work[1] = 20;
                            break;
                        case 2:
                            for (j = adventureModeSetup_Result.playerNum; j < 4; j++) {
                                MBPlayerComLevelSet(j, 1);
                                adventureModeSetup_ComLevelWorkTbl[j].index = 2;
                                adventureModeSetup_ComLevelObj[j]->work[1] = 3;
                                adventureModeSetup_ComLevelObj[j]->work[3] = adventureModeSetup_Result.charNo[j];
                            }
                            break;
                        case 3:
                            for (j = adventureModeSetup_Result.playerNum; j < 4; j++) {
                                MBPlayerComLevelSet(j, 2);
                                adventureModeSetup_ComLevelWorkTbl[j].index = 0;
                                adventureModeSetup_ComLevelObj[j]->work[1] = 3;
                                adventureModeSetup_ComLevelObj[j]->work[3] = adventureModeSetup_Result.charNo[j];
                            }
                            break;
                        default:
                            for (j = adventureModeSetup_Result.playerNum; j < 4; j++) {
                                adventureModeSetup_ComLevelObj[j]->work[1] = 1;
                            }
                            if (adventureModeSetup_Mode != 3) {
                                adventureModeSetup_GuideObj->work[1] = 30;
                                self->work[1] = 12;
                            } else {
                                adventureModeSetup_GuideObj->work[1] = 20;
                                self->work[1] = 0;
                            }
                            break;
                    }
                    for (count = adventureModeSetup_Result.playerNum + 1; count < 4; count++) {
                        MgPlayerMotionSet(adventureModeSetup_CharObj[adventureModeSetup_Result.charNo[count]], 0);
                    }
                    if (i != 1) {
                        MgPlayerMotionSet(adventureModeSetup_CharObj[adventureModeSetup_Result.charNo[adventureModeSetup_Result.playerNum]], 0);
                        if (adventureModeSetup_Mode != 3) {
                            HuWinStyledClose(adventureModeSetup_MesWin, 1);
                        }
                        if (i != -1) {
                            adventureModeSetup_MesOpenF = 0;
                            self->work[1] = 0;
                        }
                    }
                } else {
                    self->work[1] = 20;
                }
                break;
            case 20:
                for (j = adventureModeSetup_Result.playerNum; j < 4; j++) {
                    adventureModeSetup_BackF = 0;
                    count = j;
                    adventureModeSetup_ComLevelObj[j]->work[1] = 1;
                    MgPlayerMotionSet(adventureModeSetup_CharObj[adventureModeSetup_Result.charNo[j]], 2);
                    if (adventureModeSetup_Mode != 3) {
                        LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (0x2A4), -1, -1);
                    } else {
                        LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (0x27A), -1, -1);
                    }
                    HuWinInsertMesSet(adventureModeSetup_MesWin, (void *) (adventureModeSetup_Result.charNo[j] + 0x2C), 0);
                    if (adventureModeSetup_MesOpenF == 0) {
                        adventureModeSetup_MesOpenF = 1;
                        HuWinStyledOpen(adventureModeSetup_MesWin, 1);
                    }
                    while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                        HuPrcVSleep();
                    }
                    i = HuWinChoiceWait(adventureModeSetup_MesWin, 1, 0);
                    switch (i) {
                        case 0:
                            MBPlayerComLevelSet(j, 0);
                            adventureModeSetup_ComLevelWorkTbl[j].index = 1;
                            adventureModeSetup_ComLevelObj[j]->work[1] = 3;
                            adventureModeSetup_ComLevelObj[j]->work[3] = adventureModeSetup_Result.charNo[j];
                            break;
                        case 1:
                            MBPlayerComLevelSet(j, 1);
                            adventureModeSetup_ComLevelWorkTbl[j].index = 2;
                            adventureModeSetup_ComLevelObj[j]->work[1] = 3;
                            adventureModeSetup_ComLevelObj[j]->work[3] = adventureModeSetup_Result.charNo[j];
                            break;
                        case 2:
                            MBPlayerComLevelSet(j, 2);
                            adventureModeSetup_ComLevelWorkTbl[j].index = 0;
                            adventureModeSetup_ComLevelObj[j]->work[1] = 3;
                            adventureModeSetup_ComLevelObj[j]->work[3] = adventureModeSetup_Result.charNo[j];
                            break;
                        default:
                            j -= 2;
                            if (j < adventureModeSetup_Result.playerNum - 1) {
                                adventureModeSetup_BackF = 1;
                                j = 100;
                                if (adventureModeSetup_Result.playerNum == 3) {
                                    if (adventureModeSetup_Mode != 3) {
                                        HuWinStyledClose(adventureModeSetup_MesWin, 1);
                                        adventureModeSetup_MesOpenF = 0;
                                        adventureModeSetup_GuideObj->work[1] = 30;
                                        self->work[1] = 12;
                                    } else {
                                        adventureModeSetup_GuideObj->work[1] = 20;
                                        self->work[1] = 0;
                                    }
                                } else {
                                    self->work[1] = 19;
                                }
                            }
                            break;
                    }
                    if (adventureModeSetup_BackF == 0) {
                        MgPlayerMotionSet(adventureModeSetup_CharObj[adventureModeSetup_Result.charNo[count]], 0);
                    }
                }
                if (adventureModeSetup_BackF == 0) {
                    adventureModeSetup_MesOpenF = 0;
                    self->work[1] = 0;
                }
                break;
            case 21:
                LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) 0x277, -1, -1);
                if (adventureModeSetup_MesOpenF == 0) {
                    adventureModeSetup_MesOpenF = 1;
                    HuWinStyledOpen(adventureModeSetup_MesWin, 1);
                }
                while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                    HuPrcVSleep();
                }
                i = HuWinChoiceWait(adventureModeSetup_MesWin, 1, 0);
                switch (i) {
                    case 0:
                        self->work[1] = 22;
                        break;
                    case 1:
                        for (j = 0; j < 4; j++) {
                            adventureModeSetup_Result.handicap[j] = 0;
                            adventureModeSetup_HandicapObj[j]->work[1] = 1;
                        }
                        if (adventureModeSetup_Result.playerNum == 4) {
                            adventureModeSetup_MesOpenF = 0;
                        }
                        self->work[1] = 0;
                        break;
                    default:
                        for (j = 0; j < 4; j++) {
                            adventureModeSetup_Result.handicap[j] = 0;
                            adventureModeSetup_HandicapObj[j]->work[1] = 1;
                        }
                        adventureModeSetup_GuideObj->work[1] = 30;
                        HuWinStyledClose(adventureModeSetup_MesWin, 1);
                        self->work[1] = 12;
                        break;
                }
                break;
            case 22:
                for (j = 0; j < 4; j++) {
                    count = j;
                    adventureModeSetup_BackF = 0;
                    adventureModeSetup_HandicapObj[j]->work[1] = 1;
                    adventureModeSetup_Result.handicap[j] = 0;
                    MgPlayerMotionSet(adventureModeSetup_CharObj[adventureModeSetup_Result.charNo[j]], 2);
                    if (j < adventureModeSetup_Result.playerNum) {
                        LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) 0x278, -1, -1);
                    } else {
                        LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) 0x279, -1, -1);
                    }
                    HuWinInsertMesSet(adventureModeSetup_MesWin, (void *) (adventureModeSetup_Result.charNo[count] + 0x2C), 0);
                    if (adventureModeSetup_MesOpenF == 0) {
                        adventureModeSetup_MesOpenF = 1;
                        HuWinStyledOpen(adventureModeSetup_MesWin, 1);
                    }
                    while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                        HuPrcVSleep();
                    }
                    i = HuWinChoiceWait(adventureModeSetup_MesWin, 0, 0);
                    k = 0;
                    switch (i) {
                        case 5:
                            k++;
                        case 3:
                            k++;
                        case 1:
                            k++;
                        case 4:
                            k++;
                        case 2:
                            adventureModeSetup_Result.handicap[count] = (k + 1) * 10;
                            ((HandicapWork *) &adventureModeSetup_HandicapWorkTbl)[j].index = k;
                            adventureModeSetup_HandicapObj[j]->work[1] = 3;
                            adventureModeSetup_HandicapObj[j]->work[3] = adventureModeSetup_Result.charNo[count];
                            break;
                        case 0:
                            break;
                        default:
                            adventureModeSetup_Result.handicap[count] = 0;
                            if (j != 0) {
                                j -= 2;
                            } else {
                                adventureModeSetup_BackF = 1;
                                self->work[1] = 21;
                            }
                            break;
                    }
                    MgPlayerMotionSet(adventureModeSetup_CharObj[adventureModeSetup_Result.charNo[count]], 0);
                    if (adventureModeSetup_BackF != 0) {
                        break;
                    }
                }
                if (adventureModeSetup_BackF != 0) {
                    break;
                }
                if (adventureModeSetup_Result.playerNum == 4) {
                    adventureModeSetup_MesOpenF = 0;
                }
            case 11:
                self->work[1] = 0;
        }
        HuPrcVSleep();
    }
}

void adventureModeSetup_CharSelectInit(omObjData* obj) {
    obj->work[1] = 0;
    obj->func_ptr = 0;
    omAddPrcObj(adventureModeSetup_CharSelectMain, 0x1002U, 0x800, 0);
}

// saved is the place in the group, end the end of a jump.
typedef struct {
    char pad_00[0xC];
    Vec pos;
    Vec target;
    Vec saved;
    Vec end;
    f32 fallSpeed;
    f32 gravity;
    f32 swing;
    f32 arcAngle;
    f32 arcBase;
    f32 arcStep;
    f32 arcHeight;
    char pad_58[0x14];
} CharWork;
// State of a character after its jump.
extern u8 adventureModeSetup_CharNextState[];
extern s32 adventureModeSetup_CharJumpTime[];
extern f32 adventureModeSetup_CharSpeedX[];
extern f32 adventureModeSetup_CharSpeedY[];
extern f32 adventureModeSetup_CharSpeedZ[];

// One character: 1 and 2 comes in from below, 3 to 6 jumps to place 1 to 4 at the side, 8 jumps back to the group, 9 in
// the air, 10 to 13 leaves, 14 and 15 falls down the pipe with the others.
void adventureModeSetup_CharMain(omObjData *obj) {
    Vec vec;
    s32 no = obj->work[0];
    CharWork *work = &((CharWork *) &adventureModeSetup_CharWorkTbl)[no];
    Vec *vecP = &vec;
    s32 place;
    s32 i;

    switch (obj->work[1]) {
        case 0:
            break;
        case 1:
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            obj->work[3] |= 8;
            HuVecCopyXYZ(vecP, adventureModeSetup_CameraPos.x, 0.0f, adventureModeSetup_CameraPos.z);
            vecP->x -= obj->trans.x;
            vecP->y -= 0.0f;
            vecP->z -= obj->trans.z;
            obj->rot.y = atan2df(vecP->x, vecP->z);
            obj->work[1] = 2;
        case 2:
            work->pos.y += 20.0f;
            if (work->pos.y > work->target.y) {
                work->pos.y = work->target.y;
                work->saved.x = work->pos.x;
                work->saved.y = work->pos.y;
                work->saved.z = work->pos.z;
                obj->work[1] = 0;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            adventureModeSetup_CharJumpTime[no] = 20;
            place = obj->work[1] - 3;
            adventureModeSetup_CharSpeedX[no] = (adventureModeSetup_CharGoalTbl[place][0] - work->pos.x) / adventureModeSetup_CharJumpTime[no];
            adventureModeSetup_CharSpeedY[no] = (adventureModeSetup_CharGoalTbl[place][1] - work->pos.y) / adventureModeSetup_CharJumpTime[no];
            work->arcAngle = 0.0f;
            work->arcBase = work->pos.z;
            work->arcStep = 180.0f / adventureModeSetup_CharJumpTime[no];
            work->arcHeight = 200.0f;
            work->end.x = adventureModeSetup_CharGoalTbl[place][0];
            work->end.y = adventureModeSetup_CharGoalTbl[place][1];
            work->end.z = work->pos.z;
            adventureModeSetup_CharNextState[no] = 7;
            obj->work[3] |= 4;
            obj->work[1] = 9;
            break;
        case 7:
            MgPlayerMotionSet(obj, 0);
            obj->work[1] = 0;
            break;
        case 8:
            adventureModeSetup_CharJumpTime[no] = 20;
            adventureModeSetup_CharSpeedX[no] = (work->saved.x - work->pos.x) / adventureModeSetup_CharJumpTime[no];
            adventureModeSetup_CharSpeedY[no] = (work->saved.y - work->pos.y) / adventureModeSetup_CharJumpTime[no];
            work->arcAngle = 0.0f;
            work->arcBase = work->pos.z;
            work->arcStep = 180.0f / adventureModeSetup_CharJumpTime[no];
            work->arcHeight = 200.0f;
            work->end.x = work->saved.x;
            work->end.y = work->saved.y;
            work->end.z = work->pos.z;
            adventureModeSetup_CharNextState[no] = 0;
            obj->work[3] &= ~4;
            obj->work[1] = 9;
            break;
        case 9:
            if (adventureModeSetup_CharJumpTime[no] != 0) {
                adventureModeSetup_CharJumpTime[no]--;
                work->pos.x += adventureModeSetup_CharSpeedX[no];
                work->pos.y += adventureModeSetup_CharSpeedY[no];
                work->pos.z = sindf(work->arcAngle) * work->arcHeight + work->arcBase;
                work->arcAngle += work->arcStep;
            } else {
                work->pos.x = work->end.x;
                work->pos.y = work->end.y;
                work->pos.z = work->end.z;
                obj->work[1] = adventureModeSetup_CharNextState[no];
            }
            break;
        case 10:
            work->pos.y += 20.0f;
            if (work->pos.y > 500.0f) {
                work->pos.y = 500.0f;
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                obj->work[1] = 0;
            }
            break;
        case 11:
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            obj->work[1] = 12;
        case 12:
            work->pos.y -= 20.0f;
            if (work->pos.y < -330.0f) {
                work->pos.y = -330.0f;
                work->saved.x = work->pos.x;
                work->saved.y = work->pos.y;
                work->saved.z = work->pos.z;
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                obj->work[1] = 0;
            }
            break;
        case 13:
            work->pos.x += 20.0f;
            if (work->pos.x > 400.0f) {
                work->pos.x = 400.0f;
                obj->work[1] = 0;
            }
            break;
        case 14:
            for (i = 0; i < 4; i++) {
                if (adventureModeSetup_PlayerChar[i] == no) {
                    break;
                }
            }
            if (i >= 4) {
                obj->work[1] = 0;
            } else {
                adventureModeSetup_CharJumpTime[i] = 30;
                adventureModeSetup_CharSpeedX[i] = (adventureModeSetup_GuideObj->trans.x - adventureModeSetup_CharEnterX[i] - obj->trans.x) / adventureModeSetup_CharJumpTime[i];
                adventureModeSetup_CharSpeedZ[i] = (adventureModeSetup_GuideObj->trans.z - adventureModeSetup_CharEnterZ[i] - obj->trans.z) / adventureModeSetup_CharJumpTime[i];
                work->fallSpeed = 0.0f;
                work->gravity = -2.0f;
                obj->work[1] = 15;
            }
        case 15:
            for (i = 0; i < 4; i++) {
                if (adventureModeSetup_PlayerChar[i] == no) {
                    break;
                }
            }
            if (adventureModeSetup_CharJumpTime[i] != 0) {
                adventureModeSetup_CharJumpTime[i]--;
                obj->trans.x += adventureModeSetup_CharSpeedX[i];
                obj->trans.z += adventureModeSetup_CharSpeedZ[i];
            }
            obj->trans.y += work->fallSpeed;
            work->fallSpeed += work->gravity;
            if (work->fallSpeed < -20.0f) {
                work->fallSpeed = -20.0f;
            }
            break;
    }
    switch (obj->work[2]) {
        case 0:
            break;
        case 1:
            MgPlayerMotionSet(obj, 0);
            obj->work[2] = 0;
            break;
        case 2:
            MgPlayerMotionSet(obj, 2);
            obj->work[2] = 3;
            break;
    }
    HuVecCopyXYZ(vecP, adventureModeSetup_CameraPos.x, 0.0f, adventureModeSetup_CameraPos.z);
    vecP->x -= obj->trans.x;
    vecP->y -= 0.0f;
    vecP->z -= obj->trans.z;
    obj->rot.y = HuAngleWrap(atan2df(vecP->x, vecP->z));
    if (obj->work[3] & 8) {
        adventureModeSetup_PosCalc(obj, &work->pos);
    }
    if (obj->work[1] == 0) {
        work->swing += 5.0f;
        if (work->swing >= 360.0f) {
            work->swing -= 360.0f;
        }
    } else if (work->swing != 0.0f || work->swing != 180.0f) {
        work->swing += 5.0f;
        if (work->swing >= 360.0f) {
            work->swing -= 360.0f;
        }
        if (work->swing > 0.0f && work->swing < 5.0f) {
            work->swing = 0.0f;
        }
        if (work->swing > 180.0f && work->swing < 185.0f) {
            work->swing = 180.0f;
        }
    }
    HuMtxTransF(HmfModelData[obj->model[0]].mtx[0], 0.0f, sindf(work->swing) * 15.0f, 0.0f);
    MgPlayerMotionUpdate(obj);
}

// Loads the character of a player.
void adventureModeSetup_CharInit(omObjData *obj) {
    s32 dataDir;
    u8 no;

    adventureModeSetup_PlayerWorkInit(obj);
    dataDir = CharFileNoTbl[adventureModeSetup_CharInitNum].motionDir;
    obj->model[0] = ModelRead(dataDir | CharFileNoTbl[adventureModeSetup_CharInitNum].model[0], 0x69D);
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.z = 0.4f;
    obj->scale.y = 0.4f;
    obj->scale.x = 0.4f;
    MgPlayerMotionRegister(obj, 0, dataDir | 0x82, 1, 0);
    MgPlayerMotionRegister(obj, 2, dataDir | 3, 1, 0);
    MgPlayerMotionRegister(obj, 1, dataDir | 0x17, 1, 0);
    MgPlayerMotionRegister(obj, 3, dataDir | 0xF, 2, 0x18);
    MgPlayerMotionRegister(obj, 4, dataDir | 0x10, 2, 0x18);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    obj->func_ptr = adventureModeSetup_CharMain;
    obj->work[0] = (u8) adventureModeSetup_CharInitNum;
    obj->work[1] = 0;
    obj->work[2] = 0;
    obj->work[3] = 0;
    no = obj->work[0];
    *(f32 *) ((u8 *) &adventureModeSetup_CharSwing + no * 0x6C) = no * 60;
    MgPlayerMotionUpdate(obj);
    adventureModeSetup_CharInitNum++;
}

void adventureModeSetup_CharCreate(void) {
    adventureModeSetup_CharSelectObj = omAddObj(0x1E, 0U, 0U, -1, adventureModeSetup_CharSelectInit);
    adventureModeSetup_CharObj[0] = omAddObj(0x28, 1U, 8U, -1, adventureModeSetup_CharInit);
    adventureModeSetup_CharObj[1] = omAddObj(0x28, 1U, 8U, -1, adventureModeSetup_CharInit);
    adventureModeSetup_CharObj[2] = omAddObj(0x28, 1U, 8U, -1, adventureModeSetup_CharInit);
    adventureModeSetup_CharObj[3] = omAddObj(0x28, 1U, 8U, -1, adventureModeSetup_CharInit);
    adventureModeSetup_CharObj[4] = omAddObj(0x28, 1U, 8U, -1, adventureModeSetup_CharInit);
    adventureModeSetup_CharObj[5] = omAddObj(0x28, 1U, 8U, -1, adventureModeSetup_CharInit);
    adventureModeSetup_CharObj[6] = omAddObj(0x14, 1U, 8U, -1, adventureModeSetup_GuideInit);
}

typedef struct {
    char pad_00[4];
    f32 baseY;
    char pad_08[0x1C];
    Vec pos;
    f32 bounce;
    f32 swing;
    char pad_38[4];
} PanelWork;
extern s32 adventureModeSetup_PanelJumpTime;
extern f32 adventureModeSetup_PanelSpeedX;
extern f32 adventureModeSetup_PanelSpeedY;
extern f32 adventureModeSetup_PanelJumpZ;
extern f32 adventureModeSetup_PanelJumpDepth;
extern f32 adventureModeSetup_PanelJumpAngle;
extern f32 adventureModeSetup_PanelJumpAngleStep;
extern PanelWork adventureModeSetup_PanelWorkTbl[];

// A cloud with a number of players: 1 and 2 comes in, 3 turns its back, 4 and 5 jumps to the guide, 6 to 8 leaves, 9
// jumps back.
void adventureModeSetup_PanelMain(omObjData *obj) {
    Vec vec;
    s32 no = obj->work[0];
    PanelWork *panel = &adventureModeSetup_PanelWorkTbl[no];
    Vec *vecP = &vec;
    omObjData *target;
    s32 bigF;
    s32 smallF;

    switch (obj->work[1]) {
        case 0:
            break;
        case 1:
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            Hu3DModelAttrChange(obj->model[1], 4, 0);
            HuVecCopyXYZ(vecP, adventureModeSetup_CameraPos.x, 0.0f, adventureModeSetup_CameraPos.z);
            vecP->x -= obj->trans.x;
            vecP->y -= 0.0f;
            vecP->z -= obj->trans.z;
            obj->rot.y = atan2df(vecP->x, vecP->z);
            adventureModeSetup_PanelRotY[no] = 180.0f;
            HuVecCopyXYZ(vecP, 0.0f, -adventureModeSetup_CameraPos.y, adventureModeSetup_CameraPos.z);
            vecP->x -= 0.0f;
            vecP->y += obj->trans.y;
            vecP->z -= obj->trans.z;
            obj->rot.x = HuAngleWrap(atan2df(vecP->y, vecP->z));
            Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, 0.0f);
            panel->bounce = 45.0f;
            obj->work[1] = 2;
        case 2:
            panel->pos.y += 20.0f;
            if (panel->pos.y > panel->baseY + 250.0f) {
                panel->pos.y = panel->baseY + 250.0f;
                obj->work[1] = 0;
            }
            break;
        case 3:
            adventureModeSetup_PanelRotY[no] -= 10.0f;
            if (adventureModeSetup_PanelRotY[no] <= 0.0f) {
                adventureModeSetup_PanelRotY[no] = 0.0f;
                obj->work[1] = 0;
            }
            break;
        case 4:
            target = adventureModeSetup_GuideObj;
            adventureModeSetup_PanelJumpTime = 20;
            adventureModeSetup_PanelSpeedX = (target->trans.x + 10.0f - panel->pos.x) / 20.0f;
            adventureModeSetup_PanelSpeedY = (target->trans.y + 200.0f - panel->pos.y) / 20.0f;
            adventureModeSetup_PanelJumpAngle = 0.0f;
            adventureModeSetup_PanelJumpZ = panel->pos.z;
            adventureModeSetup_PanelJumpAngleStep = 9.0f;
            adventureModeSetup_PanelJumpDepth = 200.0f;
            obj->work[1] = 5;
        case 5:
            if (adventureModeSetup_PanelJumpTime != 0) {
                adventureModeSetup_PanelJumpTime--;
                panel->pos.x += adventureModeSetup_PanelSpeedX;
                panel->pos.y += adventureModeSetup_PanelSpeedY;
                adventureModeSetup_PanelJumpAngle += adventureModeSetup_PanelJumpAngleStep;
                panel->pos.z = adventureModeSetup_PanelJumpZ - sindf(adventureModeSetup_PanelJumpAngle) * adventureModeSetup_PanelJumpDepth;
            } else {
                obj->work[1] = 0;
            }
            break;
        case 6:
            panel->pos.y += 20.0f;
            if (panel->pos.y > -4300.0f) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
                obj->work[1] = 0;
            }
            break;
        case 7:
            panel->pos.y -= 20.0f;
            if (panel->pos.y < -4800.0f) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
                obj->work[1] = 0;
            }
            break;
        case 8:
            panel->pos.x -= 20.0f;
            target = adventureModeSetup_GuideObj;
            if (panel->pos.x < target->trans.x - 500.0f) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
                panel->pos.x = target->trans.x - 500.0f;
                obj->work[1] = 0;
            }
            break;
        case 9:
            target = adventureModeSetup_GuideObj;
            adventureModeSetup_PanelJumpTime = 20;
            adventureModeSetup_PanelSpeedX = (target->trans.x - adventureModeSetup_PanelPosTbl[no][0] - panel->pos.x) / 20.0f;
            adventureModeSetup_PanelSpeedY = (target->trans.y - adventureModeSetup_PanelPosTbl[no][1] + 250.0f - panel->pos.y) / 20.0f;
            adventureModeSetup_PanelJumpAngle = 0.0f;
            adventureModeSetup_PanelJumpZ = panel->pos.z;
            adventureModeSetup_PanelJumpAngleStep = 9.0f;
            adventureModeSetup_PanelJumpDepth = 200.0f;
            obj->work[1] = 5;
            break;
    }
    if (obj->work[2] != 0) {
        adventureModeSetup_PanelScaleF[no] = 1;
    }
    if (adventureModeSetup_PanelScaleF[no] != 0) {
        bigF = smallF = 0;
        if (obj->scale.x > 0.35f) {
            bigF = 1;
        }
        if (obj->scale.x < 0.35f) {
            smallF = 1;
        }
        obj->scale.x = obj->scale.y = sindf(panel->bounce) * 0.2 + 0.35f - 0.1f;
        obj->scale.z = 0.35f;
        if (obj->scale.x < 0.35f && bigF) {
            adventureModeSetup_PanelScaleF[no] = 0;
        }
        if (obj->scale.x > 0.35f && smallF) {
            adventureModeSetup_PanelScaleF[no] = 0;
        }
        if (obj->scale.x == 0.35f) {
            adventureModeSetup_PanelScaleF[no] = 0;
        }
        if (adventureModeSetup_PanelScaleF[no] == 0) {
            obj->scale.x = obj->scale.y = 0.35f;
        }
        Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
        panel->bounce += 10.0f;
        if (panel->bounce > 180.0f) {
            panel->bounce -= 180.0f;
        }
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    if (obj->work[1] == 0) {
        panel->swing += 5.0f;
        if (panel->swing >= 360.0f) {
            panel->swing -= 360.0f;
        }
    } else if (panel->swing != 0.0f || panel->swing != 180.0f) {
        panel->swing += 5.0f;
        if (panel->swing >= 360.0f) {
            panel->swing -= 360.0f;
        }
        if (panel->swing > 0.0f && panel->swing < 5.0f) {
            panel->swing = 0.0f;
        }
        if (panel->swing > 180.0f && panel->swing < 185.0f) {
            panel->swing = 180.0f;
        }
    }
    obj->trans.x = panel->pos.x;
    obj->trans.y = sindf(panel->swing) * 5.0f + panel->pos.y;
    obj->trans.z = panel->pos.z;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    HuVecCopyXYZ(vecP, adventureModeSetup_CameraPos.x, 0.0f, adventureModeSetup_CameraPos.z);
    vecP->x -= obj->trans.x;
    vecP->y -= 0.0f;
    vecP->z -= obj->trans.z;
    obj->rot.y = HuAngleWrap(atan2df(vecP->x, vecP->z));
    HuVecCopyXYZ(vecP, 0.0f, -adventureModeSetup_CameraPos.y, adventureModeSetup_CameraPos.z);
    vecP->x -= 0.0f;
    vecP->y += obj->trans.y;
    vecP->z -= obj->trans.z;
    obj->rot.x = HuAngleWrap(atan2df(vecP->y, vecP->z));
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, 0.0f);
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx[0], 0.0f, adventureModeSetup_PanelRotY[no], 0.0f);
    HuMtxRotXYZF(HmfModelData[obj->model[1]].mtx[0], 0.0f, adventureModeSetup_PanelRotY[no], 0.0f);
    MgPlayerMotionUpdate(obj);
}

typedef struct {
    /* 0x00 */ s16 cloud;
    /* 0x02 */ u16 number;
} PanelModels;
typedef struct {
    f32 swing;
    char pad_04[56];
} PanelSwingWork;
// Field swing of the first entry in PanelWorkTbl.
extern PanelSwingWork adventureModeSetup_PanelSwing[];

// Loads one of the clouds with a number on it.
void adventureModeSetup_PanelInit(omObjData *obj) {
    s32 initNo;
    u8 no;

    adventureModeSetup_PlayerWorkInit(obj);
    if (adventureModeSetup_PanelModel == 0x80) {
        ((PanelModels *) obj->model)->cloud = ModelRead(0x90006, 0x69D);
        adventureModeSetup_PanelModel = (s32) ((PanelModels *) obj->model)->cloud;
    } else {
        ((PanelModels *) obj->model)->cloud = Hu3DModelLink((s16) adventureModeSetup_PanelModel);
    }
    ((PanelModels *) obj->model)->number = ModelRead((adventureModeSetup_PanelInitNum + 2) | 0x90000, 0x69D);
    obj->scale.z = 0.35f;
    obj->scale.y = 0.35f;
    obj->scale.x = 0.35f;
    Hu3DModelScaleSet((s16) ((PanelModels *) obj->model)->number, 0.35f, obj->scale.y, obj->scale.z);
    Hu3DMotionAttrChange(((PanelModels *) obj->model)->cloud, 2, 2);
    initNo = adventureModeSetup_PanelInitNum;
    adventureModeSetup_PanelInitNum = initNo + 1;
    obj->work[0] = (u8) initNo;
    obj->work[1] = 0;
    obj->work[2] = 0;
    no = obj->work[0];
    adventureModeSetup_PanelSwing[no].swing = (f32) (no * 0x5A);
    obj->func_ptr = adventureModeSetup_PanelMain;
    MgPlayerMotionUpdate(obj);
}

// Next number of players in a direction, -1 = none. There are only as many as controllers.
s32 adventureModeSetup_PanelNextGet(s32 dir, s32 no, s32 num) {
    s32 next = no;

    do {
        next = adventureModeSetup_PanelMoveTbl[next][dir];
        if (next < num) {
            return next;
        }
    } while (next != no);
    return -1;
}

s32 HuGetPadInserted(s16 arg0);
extern s32 adventureModeSetup_PadNum;

// Process that lets player 1 choose the number of players.
void adventureModeSetup_PlayerNumMain(void) {
    s32 selected = 0;
    omObjData *self = adventureModeSetup_PlayerNumObj;
    omObjData *base;
    omObjData *child;
    CursorGoal *goal;
    PanelWork *panel;
    PanelWork *cursorPanel;
    s32 other;
    s32 selectedPrev;
    s32 direction;
    s32 count;
    s32 i;

    while (1) {
        switch (self->work[1]) {
            case 0:
                break;
            case 1:
                i = 0;
                adventureModeSetup_PadNum = 0;
                for (; i < 4; i++) {
                    if (HuGetPadInserted(i) == 1) {
                        if (adventureModeSetup_FirstPad.first == -1) {
                            adventureModeSetup_FirstPad.first = i;
                        }
                        adventureModeSetup_Result.padF[i] = 1;
                        adventureModeSetup_PadNum++;
                    } else {
                        adventureModeSetup_Result.padF[i] = 0;
                    }
                }
                if (adventureModeSetup_PadNum == 0) {
                    adventureModeSetup_FirstPad.first = 0;
                    adventureModeSetup_PadNum = 1;
                }
                base = adventureModeSetup_GuideObj;
                for (i = 0; i < adventureModeSetup_PadNum; i++) {
                    child = adventureModeSetup_PanelObj[i];
                    child->trans.x = base->trans.x - adventureModeSetup_PanelPosTbl[i][0];
                    child->trans.y = base->trans.y - adventureModeSetup_PanelPosTbl[i][1];
                    child->trans.z = base->trans.z;
                    panel = &adventureModeSetup_PanelWorkTbl[i];
                    panel->baseY = child->trans.y;
                    panel->pos.x = child->trans.x;
                    panel->pos.y = child->trans.y;
                    panel->pos.z = child->trans.z;
                }
            case 2:
                for (i = 0; i < adventureModeSetup_PadNum; i++) {
                    base = adventureModeSetup_PanelObj[i];
                    base->work[1] = 1;
                }
                selected = 0;
                self->work[1] = 3;
                break;
            case 3:
                for (i = 0; i < adventureModeSetup_PadNum; i++) {
                    if (adventureModeSetup_PanelObj[i]->work[1] != 0) {
                        break;
                    }
                }
                if (i == adventureModeSetup_PadNum) {
                    adventureModeSetup_PanelObj[selected]->work[2] = 1;
                    self->work[1] = 4;
                }
                break;
            case 4:
                adventureModeSetup_CursorObj[adventureModeSetup_FirstPad.first]->work[1] = 2;
                base = adventureModeSetup_CursorObj[adventureModeSetup_FirstPad.first];
                cursorPanel = &adventureModeSetup_PanelWorkTbl[selected];
                base->trans.x = cursorPanel->pos.x;
                base->trans.y = cursorPanel->pos.y;
                base->trans.z = cursorPanel->pos.z;
                if (adventureModeSetup_Mode != 3) {
                    LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (selected + 0x2A0), -1, -1);
                } else {
                    LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (selected + 0x26F), -1, -1);
                }
                HuWinStyledOpen(adventureModeSetup_MesWin, 1);
                self->work[1] = 5;
                break;
            case 5:
                if (adventureModeSetup_CursorObj[adventureModeSetup_FirstPad.first]->work[1] != 5) {
                    break;
                }
                direction = -1;
                if (ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x800) {
                    direction = 0;
                }
                if (ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x400) {
                    direction = 1;
                }
                if (ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x200) {
                    direction = 2;
                }
                if (ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x100) {
                    direction = 3;
                }
                if ((ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x4000) && adventureModeSetup_CursorObj[adventureModeSetup_FirstPad.first]->work[1] == 5) {
                    for (i = 0; i < adventureModeSetup_PadNum; i++) {
                        adventureModeSetup_PanelObj[i]->work[1] = 7;
                    }
                    adventureModeSetup_CursorObj[adventureModeSetup_FirstPad.first]->work[1] = 1;
                    adventureModeSetup_MesCloseReq = 1;
                    adventureModeSetup_PlayerNum = -1;
                    self->work[1] = 0;
                } else if ((ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x8000) && adventureModeSetup_CursorObj[adventureModeSetup_FirstPad.first]->work[1] == 5) {
                    PlaySound(83);
                    i = adventureModeSetup_FirstPad.first;
                    count = 0;
                    while (count < selected + 1) {
                        if (adventureModeSetup_Result.padF[i] != 0) {
                            count++;
                            RepeatVibrator(i, 2, 3, 10);
                        }
                        i++;
                    }
                    self->work[1] = 6;
                } else if (direction != -1) {
                    selectedPrev = selected;
                    selected = adventureModeSetup_PanelNextGet(direction, selected, adventureModeSetup_PadNum);
                    if (selected == -1) {
                        other = direction + 2;
                        if (other >= 4) {
                            other = direction - 2;
                        }
                        selected = adventureModeSetup_PanelNextGet(other, adventureModeSetup_PanelMoveTbl[selectedPrev][direction], adventureModeSetup_PadNum);
                        if (selected == -1) {
                            selected = selectedPrev;
                        }
                    }
                    if (selected != selectedPrev) {
                        base = adventureModeSetup_PanelObj[selectedPrev];
                        base->work[2] = 0;
                        base = adventureModeSetup_PanelObj[selected];
                        base->work[2] = 1;
                        panel = &adventureModeSetup_PanelWorkTbl[selected];
                        adventureModeSetup_CursorObj[adventureModeSetup_FirstPad.first]->work[1] = 3;
                        goal = &adventureModeSetup_CursorWorkTbl[adventureModeSetup_FirstPad.first];
                        goal->x = panel->pos.x;
                        goal->y = panel->pos.y;
                        goal->z = panel->pos.z;
                        if (adventureModeSetup_Mode != 3) {
                            adventureModeSetup_MesNext = selected + 0x2A0;
                        } else {
                            adventureModeSetup_MesNext = selected + 0x26F;
                        }
                    }
                }
                break;
            case 6:
                adventureModeSetup_MesCloseReq = 1;
                adventureModeSetup_PanelObj[selected]->work[2] = 0;
                adventureModeSetup_CursorObj[adventureModeSetup_FirstPad.first]->work[1] = 1;
                for (i = 0; i < adventureModeSetup_PadNum; i++) {
                    if (i == selected) {
                        adventureModeSetup_PanelObj[i]->work[1] = 4;
                    } else {
                        adventureModeSetup_PanelObj[i]->work[1] = 3;
                    }
                }
                adventureModeSetup_PlayerNum = selected + 1;
                self->work[1] = 7;
            case 7:
                for (i = 0; i < adventureModeSetup_PadNum; i++) {
                    if (adventureModeSetup_PanelObj[i]->work[1] != 0) {
                        break;
                    }
                }
                if (i == adventureModeSetup_PadNum) {
                    self->work[1] = 8;
                }
                break;
            case 8:
                for (i = 0; i < adventureModeSetup_PadNum; i++) {
                    if (i != selected) {
                        adventureModeSetup_PanelObj[i]->work[1] = 6;
                    }
                }
                if (i == adventureModeSetup_PadNum) {
                    self->work[1] = 9;
                }
                break;
            case 9:
                self->work[1] = 10;
            case 10:
                self->work[1] = 11;
                break;
            case 12:
                base = adventureModeSetup_GuideObj;
                for (i = 0; i < adventureModeSetup_PadNum; i++) {
                    if (i == selected) {
                        adventureModeSetup_PanelObj[i]->work[1] = 9;
                    } else {
                        child = adventureModeSetup_PanelObj[i];
                        child->trans.x = base->trans.x - adventureModeSetup_PanelPosTbl[i][0];
                        child->trans.y = base->trans.y - adventureModeSetup_PanelPosTbl[i][1];
                        child->trans.z = base->trans.z;
                        panel = &adventureModeSetup_PanelWorkTbl[i];
                        panel->baseY = child->trans.y;
                        panel->pos.x = child->trans.x;
                        panel->pos.y = child->trans.y;
                        panel->pos.z = child->trans.z;
                        child->work[1] = 1;
                    }
                }
                self->work[1] = 3;
                break;
            case 13:
                for (i = 0; i < adventureModeSetup_PadNum; i++) {
                    if (i == selected) {
                        adventureModeSetup_PanelObj[i]->work[1] = 8;
                    }
                }
            case 11:
                self->work[1] = 0;
                break;
        }
        HuPrcVSleep();
    }
}

void adventureModeSetup_PlayerNumInit(omObjData* obj) {
    obj->work[1] = 0;
    obj->func_ptr = 0;
    omAddPrcObj(adventureModeSetup_PlayerNumMain, 0x1002U, 0x800, 0);
}

void adventureModeSetup_PlayerNumCreate(void) {
    adventureModeSetup_PlayerNumObj = omAddObj(0x32, 0U, 0U, -1, adventureModeSetup_PlayerNumInit);
    adventureModeSetup_PanelObj[0] = omAddObj(0x32, 2U, 1U, -1, adventureModeSetup_PanelInit);
    adventureModeSetup_PanelObj[1] = omAddObj(0x32, 2U, 1U, -1, adventureModeSetup_PanelInit);
    adventureModeSetup_PanelObj[2] = omAddObj(0x32, 2U, 1U, -1, adventureModeSetup_PanelInit);
    adventureModeSetup_PanelObj[3] = omAddObj(0x32, 2U, 1U, -1, adventureModeSetup_PanelInit);
}

// The arrows beside the board: 1 and 2 appear, 3 disappear, 4 to 7 the left or right one moves.
void adventureModeSetup_ArrowMain(omObjData* obj) {
    omObjData* map;

    map = adventureModeSetup_MapObj;
    switch (obj->work[1]) {
    case 1:
        Hu3DModelAttrChange(map->model[3], 4, 0);
        Hu3DModelAttrChange(map->model[4], 4, 0);
        adventureModeSetup_ArrowScale = 0.0f;
        obj->work[1] = 2;
        /* fallthrough */
    case 2:
        adventureModeSetup_ArrowScale += 0.1f;
        if (adventureModeSetup_ArrowScale > 0.315f) {
            adventureModeSetup_ArrowScale = 0.315f;
            obj->work[1] = 0;
        }
        Hu3DModelScaleSet(map->model[3], adventureModeSetup_ArrowScale, adventureModeSetup_ArrowScale, adventureModeSetup_ArrowScale);
        Hu3DModelScaleSet(map->model[4], adventureModeSetup_ArrowScale, adventureModeSetup_ArrowScale, adventureModeSetup_ArrowScale);
        return;
    case 3:
        adventureModeSetup_ArrowScale -= 0.1f;
        if (adventureModeSetup_ArrowScale < 0.0f) {
            adventureModeSetup_ArrowScale = 0.0f;
            Hu3DModelAttrChange(map->model[3], 4, 4);
            Hu3DModelAttrChange(map->model[4], 4, 4);
            obj->work[1] = 0;
        }
        Hu3DModelScaleSet(map->model[3], adventureModeSetup_ArrowScale, adventureModeSetup_ArrowScale, adventureModeSetup_ArrowScale);
        Hu3DModelScaleSet(map->model[4], adventureModeSetup_ArrowScale, adventureModeSetup_ArrowScale, adventureModeSetup_ArrowScale);
        return;
    case 4:
        adventureModeSetup_ArrowAngle = 0.0f;
        adventureModeSetup_ArrowAngleStep = 18.0f;
        adventureModeSetup_ArrowPosX = HmfModelData[map->model[3]].posX;
        obj->work[1] = 5;
        /* fallthrough */
    case 5:
        adventureModeSetup_ArrowAngle += adventureModeSetup_ArrowAngleStep;
        if (adventureModeSetup_ArrowAngle > 180.0f) {
            adventureModeSetup_ArrowAngle = 0.0f;
            obj->work[1] = 0;
        }
        HmfModelData[map->model[3]].posX = adventureModeSetup_ArrowPosX - (sindf(adventureModeSetup_ArrowAngle) * 10.0f);
        return;
    case 6:
        adventureModeSetup_ArrowAngle = 0.0f;
        adventureModeSetup_ArrowAngleStep = 18.0f;
        adventureModeSetup_ArrowPosX = HmfModelData[map->model[4]].posX;
        obj->work[1] = 7;
        /* fallthrough */
    case 7:
        adventureModeSetup_ArrowAngle += adventureModeSetup_ArrowAngleStep;
        if (adventureModeSetup_ArrowAngle > 180.0f) {
            adventureModeSetup_ArrowAngle = 0.0f;
            obj->work[1] = 0;
        }
        HmfModelData[map->model[4]].posX = (sindf(adventureModeSetup_ArrowAngle) * 10.0f) + adventureModeSetup_ArrowPosX;
    case 0:
    default:
        return;
    }
}

void adventureModeSetup_ArrowInit(omObjData* obj) {
    obj->work[1] = 0;
    obj->func_ptr = adventureModeSetup_ArrowMain;
}

typedef struct {
    Vec base;
    char pad_0C[0x18];
    Vec pos;
    f32 bounce;
    f32 turn;
    char pad_38[4];
} MapMainWork;
extern s32 adventureModeSetup_MapJumpTime;
extern f32 adventureModeSetup_MapSpeedX;
extern f32 adventureModeSetup_MapSpeedY;
extern f32 adventureModeSetup_MapJumpZ;
extern f32 adventureModeSetup_MapJumpDepth;
extern f32 adventureModeSetup_MapJumpAngle;
extern f32 adventureModeSetup_MapJumpAngleStep;
extern f32 adventureModeSetup_MapScaleStep;
extern f32 adventureModeSetup_MapScaleStepY;
// y at the start of MapWork.
extern f32 adventureModeSetup_MapBaseY;

// Process that lets player 1 choose the board. Magma Mountain and Eternal Star can only be chosen when they were
// unlocked. While Bowser has the Stars, only Eternal Star can be chosen.
void adventureModeSetup_MapSelectMain(void) {
    omObjData *self = adventureModeSetup_MapObj;
    MapMainWork *panel = (MapMainWork *) &adventureModeSetup_MapWork;
    omObjData *base;
    s32 direction;
    s32 i;

    while (1) {
        switch (self->work[1]) {
            case 0:
                break;
            case 1:
                Hu3DModelAttrChange(self->model[0], 4, 0);
                Hu3DModelAttrChange(self->model[2], 4, 0);
                Hu3DModelAttrChange(self->model[5], 4, 4);
                Hu3DModelAttrChange(self->model[6], 4, 4);
                Hu3DModelAttrChange(self->model[7], 4, 4);
                Hu3DModelAttrChange(self->model[8], 4, 4);
                Hu3DModelAttrChange(self->model[9], 4, 4);
                Hu3DModelAttrChange(self->model[10], 4, 4);
                Hu3DModelAttrChange(self->model[11], 4, 4);
                Hu3DModelAttrChange(self->model[12], 4, 4);
                base = adventureModeSetup_GuideObj;
                panel->pos.x = base->trans.x + 150.0f;
                panel->pos.y = base->trans.y - 150.0f;
                panel->pos.z = base->trans.z;
                adventureModeSetup_MapBaseY = panel->pos.y;
                panel->turn = 0.0f;
                self->scale.x = self->scale.z = 0.45f;
                self->scale.y = 0.5f;
                if (_CheckFlag(0x27) != 0 && _CheckFlag(FLAG_MAGMA_CLEAR) != 0 && _CheckFlag(FLAG_STARS_STOLEN) != 0 && _CheckFlag(FLAG_ETERNAL_CLEAR) == 0) {
                    adventureModeSetup_MapNo = 7;
                } else {
                    adventureModeSetup_MapNo = 0;
                }
                Hu3DModelAttrChange(self->model[adventureModeSetup_MapNo + 5], 4, 0);
                self->work[1] = 2;
            case 2:
                panel->pos.y += 20.0f;
                if (panel->pos.y > panel->base.y + 280.0f) {
                    panel->pos.y = panel->base.y + 280.0f;
                    self->work[1] = 0;
                }
                break;
            case 3:
                self->work[1] = 4;
            case 4:
                panel->turn += 10.0f;
                if (panel->turn >= 180.0f) {
                    panel->turn = 180.0f;
                    adventureModeSetup_ArrowObj->work[1] = 1;
                    self->work[1] = 5;
                }
                break;
            case 5:
                LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (adventureModeSetup_MapNo + 0x28C), -1, -1);
                HuWinStyledOpen(adventureModeSetup_MesWin, 1);
                while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                    HuPrcVSleep();
                }
                self->work[1] = 6;
            case 6:
                if (ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x4000) {
                    adventureModeSetup_ArrowObj->work[1] = 3;
                    HuWinStyledClose(adventureModeSetup_MesWin, 1);
                    self->work[1] = 13;
                }
                direction = -1;
                if (ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x200) {
                    direction = 2;
                }
                if (ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x100) {
                    direction = 3;
                }
                if (ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x8000) {
                    PlaySound(83);
                    LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) 0x28B, -1, -1);
                    while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                        HuPrcVSleep();
                    }
                    if (HuWinChoiceWait(adventureModeSetup_MesWin, 0, 0) == 0) {
                        adventureModeSetup_ArrowObj->work[1] = 3;
                        adventureModeSetup_BoardNo.first = adventureModeSetup_MapNo;
                        self->work[1] = 11;
                        HuWinStyledClose(adventureModeSetup_MesWin, 1);
                    } else {
                        LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) (adventureModeSetup_MapNo + 0x28C), -1, -1);
                    }
                } else if (direction != -1) {
                    i = adventureModeSetup_MapNo;
                    if (direction == 2) {
                        adventureModeSetup_MapNo--;
                        adventureModeSetup_ArrowObj->work[1] = 4;
                    }
                    if (direction == 3) {
                        adventureModeSetup_MapNo++;
                        adventureModeSetup_ArrowObj->work[1] = 6;
                    }
                    if (_CheckFlag(0x27) == 0) {
                        if (adventureModeSetup_MapNo < 0) {
                            adventureModeSetup_MapNo = 5;
                        }
                        if (adventureModeSetup_MapNo >= 6) {
                            adventureModeSetup_MapNo = 0;
                        }
                    } else if (_CheckFlag(FLAG_MAGMA_CLEAR) == 0 || _CheckFlag(FLAG_STARS_STOLEN) == 0) {
                        if (adventureModeSetup_MapNo < 0) {
                            adventureModeSetup_MapNo = 6;
                        }
                        if (adventureModeSetup_MapNo >= 7) {
                            adventureModeSetup_MapNo = 0;
                        }
                    } else if (_CheckFlag(FLAG_ETERNAL_CLEAR) == 0) {
                        adventureModeSetup_MapNo = 7;
                    } else {
                        if (adventureModeSetup_MapNo < 0) {
                            adventureModeSetup_MapNo = 7;
                        }
                        if (adventureModeSetup_MapNo >= 8) {
                            adventureModeSetup_MapNo = 0;
                        }
                    }
                    adventureModeSetup_MesNext = adventureModeSetup_MapNo + 0x28C;
                    if (_CheckFlag(FLAG_ETERNAL_CLEAR) != 0 && adventureModeSetup_MapNo == 7) {
                        adventureModeSetup_MesNext = 0x294;
                    }
                    Hu3DModelScaleSet(self->model[1], self->scale.x, self->scale.y, self->scale.z);
                    Hu3DModelAttrChange(self->model[i + 5], 4, 4);
                    Hu3DModelAttrChange(self->model[1], 4, 0);
                    PlaySound(0x10B);
                    HuPrcSleep(10);
                    Hu3DModelAttrChange(self->model[1], 4, 4);
                    Hu3DModelAttrChange(self->model[adventureModeSetup_MapNo + 5], 4, 0);
                }
                break;
            case 7:
                self->work[1] = 8;
            case 8:
                panel->turn -= 10.0f;
                if (panel->turn <= 0.0f) {
                    panel->turn = 0.0f;
                    self->work[1] = 9;
                    panel->bounce = 45.0f;
                }
                break;
            case 9:
                self->scale.x = sindf(panel->bounce) * 0.2 + 0.45f - 0.1f;
                self->scale.y = sindf(panel->bounce) * 0.2 + 0.5f - 0.1f;
                if (panel->bounce > 550.0f) {
                    panel->bounce = 550.0f;
                    panel->base.x = self->trans.x + 20.0f;
                    panel->base.y = self->trans.y;
                    panel->base.z = self->trans.z - 70.0f;
                    HuPrcVSleep();
                    Hu3DModelRotSet(self->model[adventureModeSetup_MapNo + 5], self->rot.x, self->rot.y + 180.0f, self->rot.z);
                    self->work[1] = 10;
                }
                Hu3DModelScaleSet(self->model[1], self->scale.x, self->scale.y, self->scale.z);
                Hu3DModelScaleSet(self->model[adventureModeSetup_MapNo + 5], self->scale.x, self->scale.y, self->scale.z);
                panel->bounce += 15.0f;
                break;
            case 10:
                panel->pos.y += 20.0f;
                if (panel->pos.y > -4000.0f) {
                    Hu3DModelAttrChange(self->model[0], 4, 4);
                    Hu3DModelAttrChange(self->model[2], 4, 4);
                    Hu3DModelAttrChange(self->model[3], 4, 4);
                    Hu3DModelAttrChange(self->model[4], 4, 4);
                    for (i = 0; i < 8; i++) {
                        if (adventureModeSetup_MapNo != i) {
                            Hu3DModelAttrChange(self->model[i + 5], 4, 4);
                        }
                    }
                    self->work[1] = 11;
                }
                break;
            case 11:
                base = adventureModeSetup_GuideObj;
                adventureModeSetup_MapJumpTime = 20;
                adventureModeSetup_MapSpeedX = (base->trans.x + 25.0f - panel->pos.x) / 20.0f;
                adventureModeSetup_MapSpeedY = (base->trans.y + 120.0f - panel->pos.y) / 20.0f;
                adventureModeSetup_MapJumpAngle = 0.0f;
                adventureModeSetup_MapJumpZ = panel->pos.z;
                adventureModeSetup_MapJumpAngleStep = 9.0f;
                adventureModeSetup_MapJumpDepth = 200.0f;
                adventureModeSetup_MapScaleStep = (0.45f - 0.22f) / 20.0f;
                adventureModeSetup_MapScaleStepY = (0.5f - 0.22f) / 20.0f;
                self->work[1] = 12;
            case 12:
                if (adventureModeSetup_MapJumpTime != 0) {
                    adventureModeSetup_MapJumpTime--;
                    panel->pos.x += adventureModeSetup_MapSpeedX;
                    panel->pos.y += adventureModeSetup_MapSpeedY;
                    panel->pos.z = adventureModeSetup_MapJumpZ - sindf(adventureModeSetup_MapJumpAngle) * adventureModeSetup_MapJumpDepth;
                    adventureModeSetup_MapJumpAngle += adventureModeSetup_MapJumpAngleStep;
                    self->scale.x -= adventureModeSetup_MapScaleStep;
                    self->scale.y -= adventureModeSetup_MapScaleStepY;
                    self->scale.z = self->scale.x;
                } else {
                    self->scale.x = self->scale.y = self->scale.z = 0.22f;
                    self->work[1] = 0;
                }
                break;
            case 13:
                panel->turn -= 10.0f;
                if (panel->turn <= 0.0f) {
                    panel->turn = 0.0f;
                    self->work[1] = 14;
                }
                break;
            case 14:
                panel->pos.y -= 20.0f;
                base = adventureModeSetup_GuideObj;
                if (panel->pos.y < base->trans.y - 300.0f) {
                    Hu3DModelAttrChange(self->model[0], 4, 4);
                    Hu3DModelAttrChange(self->model[1], 4, 4);
                    Hu3DModelAttrChange(self->model[2], 4, 4);
                    Hu3DModelAttrChange(self->model[3], 4, 4);
                    Hu3DModelAttrChange(self->model[4], 4, 4);
                    for (i = 0; i < 8; i++) {
                        if (adventureModeSetup_MapNo != i) {
                            Hu3DModelAttrChange(self->model[i + 5], 4, 4);
                        }
                    }
                    adventureModeSetup_BoardNo.first = -1;
                    panel->pos.y = base->trans.y - 300.0f;
                    self->work[1] = 0;
                }
                break;
            case 15:
                base = adventureModeSetup_GuideObj;
                adventureModeSetup_MapJumpTime = 20;
                adventureModeSetup_MapSpeedX = (base->trans.x + 150.0f - panel->pos.x) / 20.0f;
                adventureModeSetup_MapSpeedY = (panel->base.y + 280.0f - panel->pos.y) / 20.0f;
                adventureModeSetup_MapJumpAngle = 0.0f;
                adventureModeSetup_MapJumpZ = base->trans.z;
                adventureModeSetup_MapJumpAngleStep = 9.0f;
                adventureModeSetup_MapJumpDepth = 200.0f;
                adventureModeSetup_MapScaleStep = (0.22f - 0.45f) / 20.0f;
                adventureModeSetup_MapScaleStepY = (0.22f - 0.5f) / 20.0f;
                self->work[1] = 16;
            case 16:
                if (adventureModeSetup_MapJumpTime != 0) {
                    adventureModeSetup_MapJumpTime--;
                    panel->pos.x += adventureModeSetup_MapSpeedX;
                    panel->pos.y += adventureModeSetup_MapSpeedY;
                    adventureModeSetup_MapJumpAngle += adventureModeSetup_MapJumpAngleStep;
                    panel->pos.z = adventureModeSetup_MapJumpZ - sindf(adventureModeSetup_MapJumpAngle) * adventureModeSetup_MapJumpDepth;
                    self->scale.x -= adventureModeSetup_MapScaleStep;
                    self->scale.y -= adventureModeSetup_MapScaleStepY;
                    self->scale.z = self->scale.x;
                } else {
                    self->scale.x = self->scale.z = 0.45f;
                    self->scale.y = 0.5f;
                    self->work[1] = 0;
                }
                break;
            case 19:
                panel->pos.x -= 20.0f;
                base = adventureModeSetup_GuideObj;
                if (panel->pos.x < base->trans.x - 500.0f) {
                    Hu3DModelAttrChange(self->model[0], 4, 4);
                    Hu3DModelAttrChange(self->model[1], 4, 4);
                    Hu3DModelAttrChange(self->model[2], 4, 4);
                    Hu3DModelAttrChange(self->model[3], 4, 4);
                    Hu3DModelAttrChange(self->model[4], 4, 4);
                    for (i = 0; i < 8; i++) {
                        if (adventureModeSetup_MapNo != i) {
                            Hu3DModelAttrChange(self->model[i + 5], 4, 4);
                        }
                    }
                    self->scale.x = self->scale.z = 0.45f;
                    self->scale.y = 0.5f;
                    if (adventureModeSetup_MapNo != -1) {
                        Hu3DModelScaleSet(self->model[adventureModeSetup_MapNo + 5], self->scale.x, self->scale.y, self->scale.z);
                    }
                    panel->pos.x = base->trans.x - 500.0f;
                    self->work[1] = 0;
                }
                break;
        }
        HuPrcVSleep();
    }
}

// Puts the cloud, the picture of the board and the arrows in their places.
void adventureModeSetup_MapMain(omObjData* obj) {
    Vec3f vec;
    Vec3f* vecP;
    f32 angle;
    f32 x;
    f32 x2;
    f32 scale;
    f32 ofsY;
    f32 radius;
    s16 modelId;
    s32 i;
    HuCamera* work;

    work = &adventureModeSetup_MapWork;
    vecP = &vec;
    if (obj->work[1] != 0) {
        adventureModeSetup_MapSwing += 5.0f;
        if (adventureModeSetup_MapSwing >= 360.0f) {
            adventureModeSetup_MapSwing -= 360.0f;
        }
    } else if ((work->screenPos.z != 0.0f) || (work->screenPos.z != 180.0f)) {
        work->screenPos.z += 5.0f;
        if (work->screenPos.z >= 360.0f) {
            work->screenPos.z -= 360.0f;
        }
        if (work->screenPos.z > 0.0f) {
            if (work->screenPos.z < 5.0f) {
                work->screenPos.z = 0.0f;
            }
        }
        if ((work->screenPos.z > 180.0f) && (work->screenPos.z < 185.0f)) {
            work->screenPos.z = 180.0f;
        }
    }

    obj->trans.x = work->screenScale.x;
    obj->trans.y = (sindf(work->screenPos.z) * 5.0f) + work->screenScale.y;
    obj->trans.z = work->screenScale.z;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    HuVecCopyXYZ(vecP, adventureModeSetup_CameraPos.x, 0.0f, adventureModeSetup_CameraPos.z);
    vecP->x -= obj->trans.x;
    vecP->y -= 0.0f;
    vecP->z -= obj->trans.z;
    obj->rot.y = HuAngleWrap(atan2df(vecP->x, vecP->z));
    HuVecCopyXYZ(vecP, 0.0f, -adventureModeSetup_CameraPos.y, adventureModeSetup_CameraPos.z);

    vecP->x -= 0.0f;
    vecP->y += obj->trans.y;
    vecP->z -= obj->trans.z;
    obj->rot.x = HuAngleWrap(atan2df(vecP->y, vecP->z));
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);

    angle = HuAngleWrap(atan2df(50.0f, -30.0f) + work->screenPos.y + obj->rot.y);
    radius = (obj->scale.x / 0.45f) * 92.799995f;
    ofsY = (obj->scale.x / 0.45f) * 40.0f;
    x = (sindf(angle) * radius) + obj->trans.x;
    Hu3DModelPosSet(obj->model[3], x, ofsY + obj->trans.y, (cosdf(angle) * radius) + obj->trans.z);
    angle = HuAngleWrap(atan2df(-50.0f, -30.0f) + work->screenPos.y + obj->rot.y);
    x2 = (sindf(angle) * radius) + obj->trans.x;
    Hu3DModelPosSet(obj->model[4], x2, ofsY + obj->trans.y, (cosdf(angle) * radius) + obj->trans.z);

    for (i = 0; i < 8; i++) {
        modelId = obj->model[i + 5];
        Hu3DModelPosSet(modelId, obj->trans.x, obj->trans.y, obj->trans.z + 5.0f);
    }

    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, 0.0f);
    Hu3DModelRotSet(obj->model[2], obj->rot.x, obj->rot.y, 0.0f);
    Hu3DModelRotSet(obj->model[3], obj->rot.x, obj->rot.y, 0.0f);
    Hu3DModelRotSet(obj->model[4], obj->rot.x, obj->rot.y, 0.0f);
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx[0], 0.0f, work->screenPos.y, 0.0f);
    HuMtxRotXYZF(HmfModelData[obj->model[1]].mtx[0], 0.0f, work->screenPos.y, 0.0f);
    HuMtxRotXYZF(HmfModelData[obj->model[2]].mtx[0], 0.0f, work->screenPos.y, 0.0f);
    HuMtxRotXYZF(HmfModelData[obj->model[3]].mtx[0], 0.0f, work->screenPos.y - 180.0f, 0.0f);
    HuMtxRotXYZF(HmfModelData[obj->model[4]].mtx[0], 0.0f, 180.0f - work->screenPos.y, 180.0f);

    for (i = 0; i < 8; i++) {
        modelId = obj->model[i + 5];
        Hu3DModelRotSet(modelId, obj->rot.x, obj->rot.y, 0.0f);
        HuMtxRotXYZF(HmfModelData[obj->model[i + 5]].mtx[0], 0.0f, work->screenPos.y, 0.0f);
    }

    scale = obj->scale.x * 1.1f;
    Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
    Hu3DModelScaleSet(obj->model[2], scale, scale, scale);
    for (i = 5; i < 0xD; i++) {
        modelId = obj->model[i];
        Hu3DModelScaleSet(modelId, scale, scale, scale);
    }
    MgPlayerMotionUpdate(obj);
}

// Loads the models for the choice of the board.
void adventureModeSetup_MapInit(omObjData* obj) {
    f32 scale;
    s16 modelId;
    s32 i;

    adventureModeSetup_PlayerWorkInit(obj);
    obj->model[0] = ModelRead(0x90007, 0x69D);
    obj->model[1] = ModelRead(0x90008, 0x69D);
    obj->model[2] = ModelRead(0x90009, 0x69D);
    obj->model[3] = ModelRead(0x9000A, 0x69D);
    obj->model[4] = ModelRead(0x9000A, 0x69D);
    obj->model[5] = ModelRead(0x90011, 0x2BD);
    obj->model[6] = ModelRead(0x90014, 0x2BD);
    obj->model[7] = ModelRead(0x90012, 0x2BD);
    obj->model[8] = ModelRead(0x90013, 0x2BD);
    obj->model[9] = ModelRead(0x90015, 0x2BD);
    obj->model[10] = ModelRead(0x90016, 0x2BD);
    obj->model[11] = ModelRead(0x90017, 0x2BD);
    obj->model[12] = ModelRead(0x90018, 0x2BD);

    obj->scale.z = 0.45f;
    obj->scale.x = 0.45f;
    obj->scale.y = 0.5f;
    for (i = 3; i < 5; i++) {
        modelId = obj->model[i];
        Hu3DModelScaleSet(modelId, obj->scale.x * 0.7f, obj->scale.y * 0.7f, obj->scale.z * 0.7f);
    }
    scale = obj->scale.x * 1.1f;
    Hu3DModelScaleSet((s16) obj->model[1], scale, scale, scale);
    Hu3DModelScaleSet((s16) obj->model[2], scale, scale, scale);
    for (i = 5; i < 0xD; i++) {
        modelId = obj->model[i];
        Hu3DModelScaleSet(modelId, scale, scale, scale);
    }

    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    obj->work[1] = 0;
    adventureModeSetup_MapSwing = 0.0f;
    obj->func_ptr = adventureModeSetup_MapMain;
    omAddPrcObj(adventureModeSetup_MapSelectMain, 0x1002U, 0x800, 0);
    adventureModeSetup_ArrowObj = omAddObj(0x3C, 0U, 0U, -1, adventureModeSetup_ArrowInit);
    MgPlayerMotionUpdate(obj);
}

void adventureModeSetup_MapCreate(void) {
    adventureModeSetup_MapObj = omAddObj(0x3C, 0xEU, 1U, -1, adventureModeSetup_MapInit);
}

// Copies the settings to the player data and the game data.
void adventureModeSetup_ResultSet(void) {
    s32 charOld[4];
    s32 i;
    s32 playerNo;
    s32 comNo;
    GW_PLAYER *player;
    GW_SYSTEM *system;
    s16 board;

    for (i = 0; i < 4; i++) {
        charOld[i] = adventureModeSetup_Result.charNo[i];
    }
    for (i = 0; i < 4; i++) {
        adventureModeSetup_Result.charNo[i] = -1;
    }
    for (i = 0, playerNo = 0, comNo = adventureModeSetup_Result.playerNum; i < 4; i++) {
        if (playerNo < adventureModeSetup_Result.playerNum && adventureModeSetup_Result.padF[i] != 0) {
            adventureModeSetup_Result.charNo[i] = charOld[playerNo];
            playerNo++;
        } else {
            adventureModeSetup_Result.charNo[i] = charOld[comNo];
            comNo++;
        }
    }
    for (i = 0, playerNo = 0; i < 4; i++) {
        player = &GwPlayer[i];
        player->port = i;
        player->character = adventureModeSetup_Result.charNo[i];
        if (playerNo < adventureModeSetup_Result.playerNum && adventureModeSetup_Result.padF[i] != 0) {
            playerNo++;
            player->flags = 0;
        } else {
            player->flags = 1;
        }
        if (adventureModeSetup_Mode != 3) {
            player->coins = 0;
        } else {
            player->coins = adventureModeSetup_Result.handicap[i];
        }
    }
    system = &GwSystem;
    system->playType = adventureModeSetup_Result.turnType;
    if (adventureModeSetup_Mode == 3) {
        adventureModeSetup_Result.board = 9;
    }
    switch (adventureModeSetup_Result.board) {
        case 0:
            board = 0;
            break;
        case 1:
            board = 1;
            break;
        case 2:
            board = 2;
            break;
        case 3:
            board = 3;
            break;
        case 4:
            board = 4;
            break;
        case 5:
            board = 5;
            break;
        case 6:
            board = 6;
            break;
        case 7:
            board = 7;
            break;
        case 8:
            board = 8;
            break;
        case 9:
            board = 9;
            break;
        default:
            osSyncPrintf("how!! mapnum");
            while (1) {
                HuPrcVSleep();
            }
    }
    system->curBoardIndex = board;
}

// Numbers of turns for each board. The last row is for Mini-Game Stadium.
char *adventureModeSetup_TurnNumTbl[9][3] = {
    { "20", "35", "50" },
    { "20", "35", "50" },
    { "20", "35", "50" },
    { "20", "35", "50" },
    { "20", "35", "50" },
    { "20", "35", "50" },
    { "20", "35", "50" },
    { "20", "35", "50" },
    { "10", "20", "30" }
};

s32 adventureModeSetup_CursorInitNum = 0;
s32 adventureModeSetup_ComLevelInitNum = 0;
s32 adventureModeSetup_HandicapInitNum = 0;

#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif
typedef struct {
    char pad_00[0x18];
    s32 selected;
    s32 shown;
    char pad_20[4];
    f32 swing;
    f32 height;
    f32 angle;
    char pad_30[4];
    f32 speed;
    f32 accel;
    s32 delay;
} DialProcWork;
extern s32 adventureModeSetup_DialTurnF;
extern f32 adventureModeSetup_DialGoal;
extern f32 adventureModeSetup_DialGoalPrev;

extern s8 ContStkY[4];
// Process that lets player 1 choose the number of turns with a hand that turns on a dial.
void adventureModeSetup_DialMain(void) {
    omObjData *self = adventureModeSetup_DialObj;
    DialProcWork *dial = (DialProcWork *) &adventureModeSetup_DialWork;
    // Never used. Only the size of the stack frame in the ROM asks for it.
    Vec unused;
    omObjData *base;
    f32 stickX;
    f32 stickY;
    f32 step;
    f32 diff;
    s32 index;

    while (1) {
        switch (self->work[1]) {
            case 0:
                break;
            case 1:
                Hu3DModelAttrChange(self->model[0], 4, 0);
                Hu3DModelAttrChange(self->model[1], 4, 0);
                Hu3DModelAttrChange(self->model[2], 4, 0);
                base = adventureModeSetup_GuideObj;
                self->trans.x = base->trans.x;
                dial->height = base->trans.y;
                self->trans.z = base->trans.z - 50.0f;
                self->scale.x = self->scale.y = self->scale.z = 0.2f;
                dial->speed = -19.0f;
                dial->accel = 1.0f;
                dial->delay = 0;
                adventureModeSetup_DialGoalPrev = adventureModeSetup_DialGoal = dial->angle = 65.0f;
                dial->selected = 0;
                dial->swing = 0.0f;
                adventureModeSetup_TurnMesOpenF = 0;
                self->work[1] = 2;
            case 2:
                self->scale.x += 0.05f;
                if (self->scale.x > 0.6f) {
                    self->scale.x = 0.6f;
                }
                self->scale.y = self->scale.z = self->scale.x;
                dial->speed += dial->accel;
                if (dial->speed > 40.0f) {
                    dial->delay++;
                    dial->speed = 40.0f;
                }
                dial->height -= dial->speed;
                self->trans.x += 10.0f;
                base = adventureModeSetup_GuideObj;
                if (self->trans.x > base->trans.x + 170.0f) {
                    adventureModeSetup_DialTurnF = 0;
                    dial->shown = 0;
                    adventureModeSetup_TurnMesReadyF = 0;
                    if (adventureModeSetup_Mode != 3) {
                        adventureModeSetup_TurnMesNext = 0x296;
                        adventureModeSetup_TurnMesNum = adventureModeSetup_TurnNumTbl[adventureModeSetup_BoardNo.first][0];
                    } else {
                        adventureModeSetup_TurnMesNext = 0x27D;
                        adventureModeSetup_TurnMesNum = adventureModeSetup_TurnNumTbl[8][0];
                    }
                    dial->selected = 1;
                    self->work[1] = 3;
                }
                break;
            case 3:
                if ((ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x4000) && adventureModeSetup_TurnMesReadyF != 0 &&
                    (dial->angle == 65.0f || dial->angle == 180.0f || dial->angle == 300.0f)) {
                    self->work[1] = 4;
                    break;
                }
                if ((ContDStkTrg[adventureModeSetup_FirstPad.first] & 0x8000) && dial->selected != 0 && adventureModeSetup_TurnMesReadyF != 0 && adventureModeSetup_TurnMesNext == -1) {
                    PlaySound(83);
                    if (adventureModeSetup_Mode != 3) {
                        LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) 0x299, -1, -1);
                    } else {
                        LoadStringIntoWindow(adventureModeSetup_MesWin, (void *) 0x280, -1, -1);
                    }
                    while (HuWinStatGet(adventureModeSetup_MesWin) != 0) {
                        HuPrcVSleep();
                    }
                    switch (HuWinChoiceWait(adventureModeSetup_MesWin, 0, 0)) {
                        case 0:
                            switch (dial->selected) {
                                case 1:
                                    adventureModeSetup_TurnType = (void *) 0;
                                    break;
                                case 2:
                                    adventureModeSetup_TurnType = (void *) 1;
                                    break;
                                case 3:
                                    adventureModeSetup_TurnType = (void *) 2;
                                    break;
                                default:
                                    osSyncPrintf("how!! clock");
                                    while (1) {
                                        HuPrcVSleep();
                                    }
                            }
                            HuWinStyledClose(adventureModeSetup_MesWin, 1);
                            self->work[1] = 0;
                            break;
                        case 1:
                        default:
                            index = 0;
                            if (adventureModeSetup_DialGoal == 65.0f) {
                                index = 1;
                            }
                            if (adventureModeSetup_DialGoal == 180.0f) {
                                index = 2;
                            }
                            if (adventureModeSetup_DialGoal == 300.0f) {
                                index = 3;
                            }
                            if (index != 0) {
                                if (adventureModeSetup_Mode != 3) {
                                    adventureModeSetup_TurnMesNext = index + 0x295;
                                    adventureModeSetup_TurnMesNum = adventureModeSetup_TurnNumTbl[adventureModeSetup_BoardNo.first][index - 1];
                                } else {
                                    adventureModeSetup_TurnMesNext = index + 0x27C;
                                    adventureModeSetup_TurnMesNum = adventureModeSetup_TurnNumTbl[8][index - 1];
                                }
                            }
                            break;
                        case 2:
                            adventureModeSetup_TurnType = (void *) 1000;
                            self->work[1] = 0;
                            break;
                    }
                    break;
                }
                if (adventureModeSetup_TurnMesReadyF != 0 && adventureModeSetup_TurnMesNext == -1) {
                    stickX = ContStkX[adventureModeSetup_FirstPad.first];
                    stickY = ContStkY[adventureModeSetup_FirstPad.first];
                    if (ContBtnTrg[adventureModeSetup_FirstPad.first] & 0x400) {
                        stickX = 0.0f;
                        stickY = -50.0f;
                    }
                    if (ContBtnTrg[adventureModeSetup_FirstPad.first] & 0x200) {
                        stickX = -50.0f;
                        stickY = 0.0f;
                    }
                    if (ContBtnTrg[adventureModeSetup_FirstPad.first] & 0x100) {
                        stickX = 50.0f;
                        stickY = 0.0f;
                    }
                } else {
                    stickX = stickY = 0.0f;
                }
                if (ABS(stickX) > 30.0f || ABS(stickY) > 30.0f) {
                    if (adventureModeSetup_DialTurnF == 0) {
                        adventureModeSetup_DialGoal = HuAngleWrap(atan2df(stickX, stickY));
                        if (adventureModeSetup_DialGoal >= 0.0f && adventureModeSetup_DialGoal < 120.0f) {
                            if (adventureModeSetup_DialGoalPrev != 65.0f) {
                                adventureModeSetup_DialTurnF = 1;
                            }
                            adventureModeSetup_DialGoalPrev = adventureModeSetup_DialGoal = 65.0f;
                        } else if (adventureModeSetup_DialGoal >= 120.0f && adventureModeSetup_DialGoal < 240.0f) {
                            if (adventureModeSetup_DialGoalPrev != 180.0f) {
                                adventureModeSetup_DialTurnF = 1;
                            }
                            adventureModeSetup_DialGoalPrev = adventureModeSetup_DialGoal = 180.0f;
                        } else if (adventureModeSetup_DialGoal >= 240.0f && adventureModeSetup_DialGoal < 360.0f) {
                            if (adventureModeSetup_DialGoalPrev != 300.0f) {
                                adventureModeSetup_DialTurnF = 1;
                            }
                            adventureModeSetup_DialGoalPrev = adventureModeSetup_DialGoal = 300.0f;
                        } else {
                            while (1) {
                                HuPrcVSleep();
                            }
                        }
                        if (adventureModeSetup_DialTurnF != 0) {
                            index = 0;
                            if (adventureModeSetup_DialGoal == 65.0f) {
                                index = 1;
                            }
                            if (adventureModeSetup_DialGoal == 180.0f) {
                                index = 2;
                            }
                            if (adventureModeSetup_DialGoal == 300.0f) {
                                index = 3;
                            }
                            if (index != 0) {
                                if (adventureModeSetup_Mode != 3) {
                                    adventureModeSetup_TurnMesNext = index + 0x295;
                                    adventureModeSetup_TurnMesNum = adventureModeSetup_TurnNumTbl[adventureModeSetup_BoardNo.first][index - 1];
                                } else {
                                    adventureModeSetup_TurnMesNext = index + 0x27C;
                                    adventureModeSetup_TurnMesNum = adventureModeSetup_TurnNumTbl[8][index - 1];
                                }
                            }
                            PlaySound(74);
                        }
                    }
                }
                if (adventureModeSetup_DialTurnF != 0) {
                    step = 10.0f;
                    if (adventureModeSetup_DialGoal > dial->angle) {
                        if (adventureModeSetup_DialGoal - dial->angle > 180.0f) {
                            step = -step;
                        }
                    } else {
                        if (dial->angle - adventureModeSetup_DialGoal < 180.0f) {
                            step = -step;
                        }
                    }
                    diff = adventureModeSetup_DialGoal - dial->angle;
                    if (diff < 0.0f) {
                        diff = -diff;
                    }
                    if (ABS(step) < diff) {
                        dial->angle = HuAngleWrap(step + dial->angle);
                    } else {
                        PlaySound(75);
                        RepeatVibrator(adventureModeSetup_FirstPad.first, 2, 3, 10);
                        dial->angle = adventureModeSetup_DialGoal;
                        HuMtxRotXYZF(HmfModelData[self->model[1]].mtx[0], 0.0f, 0.0f, 360.0f - adventureModeSetup_DialGoal);
                        HuPrcVSleep();
                        adventureModeSetup_DialTurnF = 0;
                    }
                    dial->selected = 0;
                    if (ABS(dial->angle - 65.0f) < 1.0f) {
                        dial->selected = 1;
                    }
                    if (ABS(dial->angle - 180.0f) < 1.0f) {
                        dial->selected = 2;
                    }
                    if (ABS(dial->angle - 300.0f) < 1.0f) {
                        dial->selected = 3;
                    }
                    if (ABS(dial->angle - adventureModeSetup_DialGoal) > 1.0f) {
                        dial->selected = 0;
                    }
                    dial->shown = dial->selected;
                }
                break;
            case 4:
                if (adventureModeSetup_TurnMesOpenF != 0) {
                    adventureModeSetup_TurnMesOpenF = 0;
                    HuWinStyledClose(adventureModeSetup_MesWin, 1);
                }
                self->work[1] = 5;
            case 5:
                self->scale.x -= 0.05f;
                if (self->scale.x < 0.2f) {
                    self->scale.x = 0.2f;
                }
                self->scale.y = self->scale.z = self->scale.x;
                if (dial->delay == 0) {
                    dial->speed -= dial->accel;
                } else {
                    dial->delay--;
                }
                dial->height += dial->speed;
                self->trans.x -= 10.0f;
                base = adventureModeSetup_GuideObj;
                if (self->trans.x <= base->trans.x) {
                    adventureModeSetup_TurnType = (void *) -1;
                    Hu3DModelAttrChange(self->model[0], 4, 4);
                    Hu3DModelAttrChange(self->model[1], 4, 4);
                    Hu3DModelAttrChange(self->model[2], 4, 4);
                    self->trans.x = base->trans.x;
                    dial->height = base->trans.y;
                    self->trans.z = base->trans.z - 50.0f;
                    self->scale.x = self->scale.y = self->scale.z = 0.2f;
                    dial->swing = 0.0f;
                    self->work[1] = 0;
                }
                break;
            case 6:
                dial->height += 20.0f;
                if (dial->height > -4000.0f) {
                    Hu3DModelAttrChange(self->model[0], 4, 4);
                    Hu3DModelAttrChange(self->model[1], 4, 4);
                    Hu3DModelAttrChange(self->model[2], 4, 4);
                    dial->height = -4000.0f;
                    self->work[1] = 0;
                }
                break;
        }
        HuPrcVSleep();
    }
}

// Turns the dial to the camera.
void adventureModeSetup_DialObjMain(omObjData* obj) {
    Vec3f vec;
    Vec3f* vecP;
    DialMainWork* work;

    work = &adventureModeSetup_DialWork;
    vecP = &vec;
    HuVecCopyXYZ(vecP, adventureModeSetup_CameraPos.x, 0.0f, adventureModeSetup_CameraPos.z);

    vec.x -= obj->trans.x;
    vec.y -= 0.0f;
    vec.z -= obj->trans.z;
    obj->rot.y = HuAngleWrap(atan2df(vec.x, vec.z));
    HuVecCopyXYZ(vecP, 0.0f, -adventureModeSetup_CameraPos.y, adventureModeSetup_CameraPos.z);

    vec.x -= 0.0f;
    vec.y += adventureModeSetup_DialHeight;
    vec.z -= obj->trans.z;
    obj->rot.x = HuAngleWrap(atan2df(vec.y, vec.z));

    adventureModeSetup_DialSwing += 5.0f;
    if (adventureModeSetup_DialSwing >= 360.0f) {
        adventureModeSetup_DialSwing -= 360.0f;
    }
    obj->trans.y = (sindf(work->swing) * 5.0f) + work->height;

    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelRotSet(obj->model[2], obj->rot.x, obj->rot.y, obj->rot.z);
    HuMtxRotXYZF(HmfModelData[obj->model[1]].mtx, 0.0f, 0.0f, 360.0f - work->angle);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[2], obj->scale.x, obj->scale.y, obj->scale.z);
}

// Loads a dial.
void adventureModeSetup_DialInit(omObjData *obj) {
    adventureModeSetup_PlayerWorkInit(obj);
    obj->model[0] = ModelRead(0x9000C, 0x6BD);
    obj->model[1] = ModelRead(0x9000D, 0x6BD);
    if (adventureModeSetup_Mode != 3) {
        obj->model[2] = ModelRead(0x9000E, 0x6BD);
    } else {
        obj->model[2] = ModelRead(0x9000F, 0x6BD);
    }
    HmfModelObjAttrSet(obj->model[0], 0x2000, 0);
    obj->scale.x = obj->scale.y = obj->scale.z = 0.2f;
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    obj->work[1] = 0;
    obj->func_ptr = adventureModeSetup_DialObjMain;
    omAddPrcObj(adventureModeSetup_DialMain, 0x1002, 0x800, 0);
    MgPlayerMotionUpdate(obj);
}

void adventureModeSetup_DialCreate(void) {
    adventureModeSetup_DialObj = omAddObj(0x46, 3U, 1U, -1, adventureModeSetup_DialInit);
}

typedef struct { Vec pos; s32 time; Vec step; } CursorWork;

// Cursor of a player: 1 hides it, 2 shows it, 3 and 4 moves it to a new place, 5 waits.
void adventureModeSetup_CursorMain(omObjData *obj) {
    Vec pos;
    Vec2f screen;
    CursorWork *work = &((CursorWork *) adventureModeSetup_CursorWorkTbl)[obj->work[0]];

    switch (obj->work[1]) {
        case 0:
            break;
        case 1:
            espDispOff(obj->work[2]);
            obj->work[1] = 0;
            break;
        case 2:
            ShowBasicSprite(obj->work[2]);
            obj->work[1] = 5;
            break;
        case 3:
            work->time = 5;
            work->step.x = (obj->trans.x - work->pos.x) / work->time;
            work->step.y = (obj->trans.y - work->pos.y) / work->time;
            work->step.z = (obj->trans.z - work->pos.z) / work->time;
            PlaySound(0x52);
            obj->work[1] = 4;
        case 4:
            if (--work->time != -1) {
                obj->trans.x -= work->step.x;
                obj->trans.y -= work->step.y;
                obj->trans.z -= work->step.z;
            } else {
                obj->trans.x = work->pos.x;
                obj->trans.y = work->pos.y;
                obj->trans.z = work->pos.z;
                obj->work[1] = 5;
            }
            break;
        case 5:
            break;
    }
    pos.x = obj->trans.x + 10.0f;
    pos.y = obj->trans.y + 20.0f;
    pos.z = obj->trans.z;
    Convert3DTo2D(0, &pos, &screen);
    SetBasicSpritePos(obj->work[2], screen.x, screen.y);
}

// Creates the sprites of the cursor.
void adventureModeSetup_CursorInit(omObjData *obj) {
    Vec pos;
    Vec2f screen;
    s32 spriteNo;
    u16 id;

    obj->data = HuMemAllocTag(0x6C, 0x7918);
    memset(obj->data, 0, 0x6C);
    spriteNo = InitEspriteSlot((s16) InitSprite(0x90024), 0, 1);
    id = spriteNo;
    espAnimFrameSet(id, (u16) adventureModeSetup_CursorInitNum, 0);
    espDispOff(id);
    obj->trans.x = pos.x = obj->trans.y = pos.y = obj->trans.z = pos.z = 0.0f;
    obj->model[0] = -1;
    MgObjSpriteModelAdd(obj, 1, 0x34, 0x168D, 8);
    Convert3DTo2D(0, &pos, &screen);
    SetBasicSpritePos(id, screen.x, screen.y);
    espDispOff(id);
    obj->work[0] = adventureModeSetup_CursorInitNum++;
    if ((s16) spriteNo >= 0x100) {
        while (1) {
        }
    }
    obj->work[1] = 0;
    obj->work[2] = spriteNo;
    obj->func_ptr = adventureModeSetup_CursorMain;
}

void adventureModeSetup_CursorCreate(void) {
    adventureModeSetup_CursorObj[0] = omAddObj(0x64, 2U, 0U, -1, adventureModeSetup_CursorInit);
    adventureModeSetup_CursorObj[1] = omAddObj(0x64, 2U, 0U, -1, adventureModeSetup_CursorInit);
    adventureModeSetup_CursorObj[2] = omAddObj(0x64, 2U, 0U, -1, adventureModeSetup_CursorInit);
    adventureModeSetup_CursorObj[3] = omAddObj(0x64, 2U, 0U, -1, adventureModeSetup_CursorInit);
}

extern f32 adventureModeSetup_ComLevelScale[];

// Sign with the computer level beside a character: 1 and 2 disappears, 3 and 4 appears.
void adventureModeSetup_ComLevelMain(omObjData *obj) {
    Vec pos;
    Vec2f screen;
    s32 index = obj->work[0];
    omObjData *charObj = adventureModeSetup_CharObj[obj->work[3]];
    CharSwingWork *charWork = &((CharSwingWork *) &adventureModeSetup_CharWorkTbl)[obj->work[3]];
    ComLevelWork *entry = &adventureModeSetup_ComLevelWorkTbl[index];
    s32 i;

    switch (obj->work[1]) {
        case 0:
            break;
        case 1:
            adventureModeSetup_ComLevelScale[index] = 1.0f;
            obj->work[1] = 2;
        case 2:
            adventureModeSetup_ComLevelScale[index] -= 0.1f;
            if (adventureModeSetup_ComLevelScale[index] < 0.0f) {
                adventureModeSetup_ComLevelScale[index] = 0.0f;
                espDispOff(obj->work[2]);
                obj->work[1] = 0;
            }
            SprScaleSet(obj->work[2], 0, adventureModeSetup_ComLevelScale[index], adventureModeSetup_ComLevelScale[index]);
            break;
        case 3:
            for (i = 0; i < 3; i++) {
                espDispOff(entry->sprites[i]);
            }
            obj->work[2] = entry->sprites[entry->index];
            ShowBasicSprite(obj->work[2]);
            adventureModeSetup_ComLevelScale[index] = 0.0f;
            obj->work[1] = 4;
        case 4:
            adventureModeSetup_ComLevelScale[index] += 0.1f;
            if (adventureModeSetup_ComLevelScale[index] > 1.0f) {
                adventureModeSetup_ComLevelScale[index] = 1.0f;
                obj->work[1] = 0;
            }
            SprScaleSet(obj->work[2], 0, adventureModeSetup_ComLevelScale[index], adventureModeSetup_ComLevelScale[index]);
            break;
    }
    pos.x = charObj->trans.x - 50.0f;
    pos.y = charObj->trans.y + 60.0f;
    pos.z = charObj->trans.z;
    pos.y += sindf(charWork->swing) * 8.0f;
    Convert3DTo2D(0, &pos, &screen);
    SetBasicSpritePos(obj->work[2], screen.x, screen.y);
}

void adventureModeSetup_ComLevelAnimInit(omObjData *obj) {
    s16 i;

    for (i = 0; i < 3; i++) {
        adventureModeSetup_ComLevelAnim[i] = InitSprite((i + 0x86) | 0x90000);
    }
    obj->func_ptr = NULL;
}

// Creates the sprites for the level of the computer players.
void adventureModeSetup_ComLevelInit(omObjData *obj) {
    ComLevelWork *entry;
    s32 i;

    entry = &adventureModeSetup_ComLevelWorkTbl[adventureModeSetup_ComLevelInitNum];
    for (i = 0; i < 3; i++) {
        entry->sprites[i] = InitEspriteSlot((s16) adventureModeSetup_ComLevelAnim[i], 0, 1);
        obj->work[2] = entry->sprites[i];
        espDispOff(entry->sprites[i]);
        SprScaleSet(obj->work[2], 0, 0.0f, 0.0f);
    }
    // Both arms are the same; the compiler merges them after it has chosen the registers, and it chooses others without the if.
    if (i) {
        obj->work[0] = adventureModeSetup_ComLevelInitNum++;
    } else {
        obj->work[0] = adventureModeSetup_ComLevelInitNum++;
    }
    obj->work[1] = 0;
    obj->work[3] = 0;
    obj->func_ptr = adventureModeSetup_ComLevelMain;
}

void adventureModeSetup_ComLevelCreate(void) {
    omAddObj(0xBE, 0U, 0U, -1, adventureModeSetup_ComLevelAnimInit);
    adventureModeSetup_ComLevelObj[0] = omAddObj(0xC8, 0U, 0U, -1, adventureModeSetup_ComLevelInit);
    adventureModeSetup_ComLevelObj[1] = omAddObj(0xC8, 0U, 0U, -1, adventureModeSetup_ComLevelInit);
    adventureModeSetup_ComLevelObj[2] = omAddObj(0xC8, 0U, 0U, -1, adventureModeSetup_ComLevelInit);
    adventureModeSetup_ComLevelObj[3] = omAddObj(0xC8, 0U, 0U, -1, adventureModeSetup_ComLevelInit);
}

// Sign with the handicap below a character: 1 and 2 disappears, 3 and 4 appears.
void adventureModeSetup_HandicapMain(omObjData *obj) {
    Vec pos;
    Vec2f screen;
    s32 index = obj->work[0];
    omObjData *charObj = adventureModeSetup_CharObj[obj->work[3]];
    CharSwingWork *charWork = &((CharSwingWork *) &adventureModeSetup_CharWorkTbl)[obj->work[3]];
    HandicapWork *entry = &((HandicapWork *) &adventureModeSetup_HandicapWorkTbl)[index];
    s32 i;

    switch (obj->work[1]) {
        case 0:
            break;
        case 1:
            adventureModeSetup_HandicapScale[index] = 1.0f;
            obj->work[1] = 2;
        case 2:
            adventureModeSetup_HandicapScale[index] -= 0.1f;
            if (adventureModeSetup_HandicapScale[index] < 0.0f) {
                adventureModeSetup_HandicapScale[index] = 0.0f;
                espDispOff(obj->work[2]);
                obj->work[1] = 0;
            }
            SprScaleSet(obj->work[2], 0, adventureModeSetup_HandicapScale[index], adventureModeSetup_HandicapScale[index]);
            break;
        case 3:
            for (i = 0; i < 5; i++) {
                espDispOff(entry->sprites[i]);
            }
            obj->work[2] = entry->sprites[entry->index];
            ShowBasicSprite(obj->work[2]);
            adventureModeSetup_HandicapScale[index] = 0.0f;
            obj->work[1] = 4;
        case 4:
            adventureModeSetup_HandicapScale[index] += 0.1f;
            if (adventureModeSetup_HandicapScale[index] > 1.0f) {
                adventureModeSetup_HandicapScale[index] = 1.0f;
                obj->work[1] = 0;
            }
            SprScaleSet(obj->work[2], 0, adventureModeSetup_HandicapScale[index], adventureModeSetup_HandicapScale[index]);
            break;
    }
    pos.x = charObj->trans.x + 20.0f;
    pos.y = charObj->trans.y + 15.0f;
    pos.z = charObj->trans.z;
    pos.y += sindf(charWork->swing) * 8.0f;
    Convert3DTo2D(0, &pos, &screen);
    SetBasicSpritePos(obj->work[2], screen.x, screen.y);
}

void adventureModeSetup_HandicapAnimInit(omObjData* obj) {
    s16 i;

    for (i = 0; i < 5; i++) {
        adventureModeSetup_HandicapAnim[i] = InitSprite((i + 0x8B) | 0x90000);
    }
    obj->func_ptr = 0;
}

// Creates the sprites for the handicap.
void adventureModeSetup_HandicapInit(omObjData *obj) {
    HandicapWork *entry;
    s32 i;

    entry = &((HandicapWork *) &adventureModeSetup_HandicapWorkTbl)[adventureModeSetup_HandicapInitNum];
    for (i = 0; i < 5; i++) {
        entry->sprites[i] = InitEspriteSlot((s16) adventureModeSetup_HandicapAnim[i], 0, 1);
        obj->work[2] = entry->sprites[i];
        espDispOff(entry->sprites[i]);
        SprScaleSet(obj->work[2], 0, 0.0f, 0.0f);
        SprPrioSet(obj->work[2], 0, 16000);
    }
    // Both arms are the same; the compiler merges them after it has chosen the registers, and it chooses others without the if.
    if (i) {
        obj->work[0] = adventureModeSetup_HandicapInitNum++;
    } else {
        obj->work[0] = adventureModeSetup_HandicapInitNum++;
    }
    obj->work[1] = 0;
    obj->work[3] = 0;
    obj->func_ptr = adventureModeSetup_HandicapMain;
}

void adventureModeSetup_HandicapCreate(void) {
    omAddObj(0xBE, 0U, 0U, -1, &adventureModeSetup_HandicapAnimInit);
    adventureModeSetup_HandicapObj[0] = omAddObj(0xC8, 0U, 0U, -1, &adventureModeSetup_HandicapInit);
    adventureModeSetup_HandicapObj[1] = omAddObj(0xC8, 0U, 0U, -1, &adventureModeSetup_HandicapInit);
    adventureModeSetup_HandicapObj[2] = omAddObj(0xC8, 0U, 0U, -1, &adventureModeSetup_HandicapInit);
    adventureModeSetup_HandicapObj[3] = omAddObj(0xC8, 0U, 0U, -1, &adventureModeSetup_HandicapInit);
}

void adventureModeSetup_CameraUpdate(void) {
    Hu3DCamSetPositionOrientation(0, &adventureModeSetup_CameraPos, &adventureModeSetup_CameraTarget, &adventureModeSetup_CameraUp);
    Hu3DCamUpdateMtx(0);
}

// Sets the start values of all settings.
void adventureModeSetup_VarInit(void) {
    s32 i;

    adventureModeSetup_CameraPos.x = 0.0f;
    adventureModeSetup_CameraPos.y = -2900.0f;
    adventureModeSetup_CameraPos.z = 400.0f;
    adventureModeSetup_CameraTarget.x = 0.0f;
    adventureModeSetup_CameraTarget.y = -2600.0f;
    adventureModeSetup_CameraTarget.z = 0.0f;
    adventureModeSetup_CameraUp.x = 0.0f;
    adventureModeSetup_CameraUp.y = 1.0f;
    adventureModeSetup_CameraUp.z = 0.0f;

    adventureModeSetup_MesWin = -1;
    adventureModeSetup_ExitF = 0;
    adventureModeSetup_ExitBackF = 0;
    adventureModeSetup_MesCloseReq = 0;
    adventureModeSetup_MesOpenReq = 0;
    adventureModeSetup_TurnMesReadyF = 0;
    adventureModeSetup_MesNext = -1;
    adventureModeSetup_TurnMesNext = -1;

    adventureModeSetup_FirstPad.first = -1;
    adventureModeSetup_FirstPad.second = -1;

    for (i = 0; i < 4; i++) {
        adventureModeSetup_PlayerChar[i] = -1;
        *(&adventureModeSetup_Handicap + i) = 0;
    }

    adventureModeSetup_BoardNo.first = -1;
    adventureModeSetup_BoardNo.second = -1;
}

// Process that takes a random number in each frame, so that the next ones depend on the time.
void adventureModeSetup_RandMain(void) {
    while (TRUE) {
        rand8();
        HuPrcVSleep();
    }
}

void adventureModeSetup_MainInit(omObjData* obj) {
    obj->func_ptr = adventureModeSetup_Main;
    obj->work[1] = 0;
    SetFadeInTypeAndTime(0, 0x10);
    PlayMusic(3);
}

// Runs the steps of the settings screen.
void adventureModeSetup_Main(omObjData* obj) {
    adventureModeSetup_ExitCheck();
    switch (obj->work[1]) {
        case 0:
            omAddPrcObj(adventureModeSetup_RandMain, 0x1002U, 0x800, 0);
            obj->work[1] = 1;
            adventureModeSetup_GuideObj->work[1] = 1;
            break;
        case 1:
            if (adventureModeSetup_GuideObj->work[1] == 0) {
                obj->work[1] = 2;
                adventureModeSetup_GuideObj->work[1] = 8;
            }
            break;
        case 2:
            if (adventureModeSetup_GuideObj->work[1] == 0) {
                obj->work[1] = 3;
                adventureModeSetup_GuideObj->work[1] = 0xB;
            }
            break;
    }
}

// Process that ends the settings and goes on to the board or back to the village.
void adventureModeSetup_ExitMain(void) {
    s32 i;
    s32 count;

    if (adventureModeSetup_ExitBackF == 0 && adventureModeSetup_Mode != 2) {
        adventureModeSetup_ResultSet();
    }
    HuWinStyledKill(adventureModeSetup_MesWin);
    HuWinAllKill();
    WipeColorSet(0xFF, 0xFF, 0xFF);
    InitFadeOut(0, 0x14);
    if (adventureModeSetup_ExitBackF == 0) {
        for (i = adventureModeSetup_FirstPad.first, count = 0; count < adventureModeSetup_FirstPad.second; i++) {
            if (adventureModeSetup_Result.padF[i] != 0) {
                count++;
                RepeatVibrator(i, 2, 0xA, 0x78);
            }
        }
    }
    HuAudSeqFadeOut(0x28);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    if (adventureModeSetup_Mode == 1) {
        MBTrailPieceStop();
        MBModelKill(adventureModeSetup_StarModel);
        MBModelClose();
    }
    if (adventureModeSetup_Mode == 2) {
        sMBPauseTurnNumKill(adventureModeSetup_SaveInfoSpr);
        MBSprSetCloseAll();
    }
    omOvlKill();
    if (adventureModeSetup_ExitBackF != 0) {
        if (_CheckFlag(FLAG_STADIUM) != 0) {
            ClearBoardFeatureFlag(FLAG_STADIUM);
        }
        omOvlReturnEx(1);
    } else {
        omOvlGotoEx(0x35, 0, 0x92);
    }
    while (1) {
        HuPrcVSleep();
    }
}

// Leaves when the whole game asks for it.
void adventureModeSetup_ExitCheck(void) {
    if (omSysExitReq != 0) {
        if (adventureModeSetup_MesWin != -1) {
            HuWinStyledKill(adventureModeSetup_MesWin);
        }
        if (adventureModeSetup_Mode == 1) {
            MBModelClose();
        }
        if (adventureModeSetup_Mode == 2) {
            sMBPauseTurnNumKill(adventureModeSetup_SaveInfoSpr);
            MBSprSetCloseAll();
        }

        HuWinAllKill();
        HuAudSeqFadeOut(0x28);
        omOvlReturnEx(1);
    }
}
