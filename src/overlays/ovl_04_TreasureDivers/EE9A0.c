// Treasure Divers, a minigame for four players: the start, the steps of the game, the divers, the treasure chests, the effects and the computer
// players.
// The players swim down, take chests from the bottom and bring them to the surface. A chest has 1, 3 or 5 coins. A diver who stays under water for
// too long runs out of air. Mario Party 2 has a similar minigame, Deep Sea Salvage.
#include "common.h"
#include "TreasureDivers.h"

extern omObjData* MgFloorObjs[];
extern s16 treasureDivers_HazardCount; // only counted
extern omObjData* treasureDivers_TimerObj;
extern s16 treasureDivers_HazardObjNum;
extern omObjData* treasureDivers_GameObj;
extern omObjData* treasureDivers_HazardObjs[];

s16 GMesSprLoad(s16);
void guMtxL2F(Matrix4f, Mtx*);

// rodata (treasureDivers_OvlEntry)

s16 treasureDivers_StageFiles[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 0 };
s16 treasureDivers_PlayerOrder[] = { 0, 1, 2, 3 };

DiverPos treasureDivers_StartPos[] = {
    { -112, -32, -400 },
    { -56, -32, -400 },
    { 56, -32, -400 },
    { 112, -32, -400 },
};

SwimAngle treasureDivers_SwimAngles[] = { // for swimming up, left, down and right
    { -90.0f, 0.0f },
    { 0.0f, -90.0f },
    { 90.0f, 0.0f },
    { 0.0f, 90.0f },
};

Vec3f treasureDivers_HoldPos[] = { // where each character holds a chest
    { 0.0f, 3.0f, 12.0f },
    { 0.0f, 3.0f, 12.0f },
    { 0.0f, 8.0f, -2.0f },
    { 0.0f, 3.0f, 4.0f },
    { 0.0f, 6.0f, 8.0f },
    { 0.0f, 12.0f, 0.0f },
};

s32 D_800FE42C_TreasureDivers = 0;
s32 treasureDivers_FloaterAngle = 0;
s32 treasureDivers_BigFishAngle = 0;
u32 treasureDivers_RandomSeed = 0x19971204;
s32 treasureDivers_BlendAngle = 0;
s32 treasureDivers_TrailNo = 0; // newest entry of SchoolTrail
s32 treasureDivers_SchoolAngles[] = { 0, 100, 220 };
s32 treasureDivers_SchoolSpread[] = { 30, 30, 30 }; // follows the speed
f32 treasureDivers_WaterAngle = 0.0f;
f32 treasureDivers_WaterUnused = 9.0f; // only set
f32 treasureDivers_WaterScroll = 0.0f;

// Starts the minigame and adds its objects.
void treasureDivers_OvlEntry(void) {
    omObjData* outViewObj;
    omObjData* obj;
    HuCamera* camera;
    void* rockFile;
    u8 view;
    s16 i;

    Hu3DAnimInit(50);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();

    outViewObj = omAddObj(32730, 0, 0, -1, omOutView);
    omSetStatBit(outViewObj, 160);

    omCameraInit(1);

    view = omCameraViewAdd();
    ScissorSet(view, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(view, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 8000.0f);

    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    treasureDivers_Phase = 0;
    treasureDivers_PhaseTime = 45;
    treasureDivers_IsEnd = 0;
    treasureDivers_IsWaiting = 1;
    treasureDivers_Timer = 2700;
    treasureDivers_IsIsland = _CheckFlag(FLAG_ISLAND);

    for (i = 0; i < ARRAY_COUNT(treasureDivers_Works); i++) {
        treasureDivers_Works[i] = 0;
    }

    treasureDivers_HazardCount = 0;
    treasureDivers_ChestCount = 0;
    treasureDivers_DiverCount = 0;
    treasureDivers_ChestResult = -1;
    treasureDivers_WorkCount = 0;
    treasureDivers_ChestNum = 0;
    treasureDivers_HazardObjNum = 0;

    rockFile = DataRead(0x160014);
    treasureDivers_RockInit(rockFile);
    DataClose(rockFile);
    treasureDivers_CameraInit();
    omOutView(outViewObj);

    camera = gCameraList;
    treasureDivers_ViewTan = sindf(camera->fov / 2.0) / cosdf(camera->fov / 2.0);

    guMtxL2F(treasureDivers_ViewMtx, &camera->mtxs[0].lookAtMtx);
    guMtxL2F(treasureDivers_ViewMtxInv, &camera->mtxs[0].lookAtMtx);
    treasureDivers_MtxInvert(treasureDivers_ViewMtxInv);
    treasureDivers_EffectInit();

    treasureDivers_CountdownAnim = GMesSprLoad(124);
    treasureDivers_GameObj = omAddObj(10, 0, 0, -1, &treasureDivers_GameInit);

    MgFloorObjs[MgFloorObjNum++] = obj = omAddObj(2, 9, 0, -1, &treasureDivers_StageInit);
    omSetStatBit(obj, 160);

    MgFloorObjs[MgFloorObjNum++] = omAddObj(2, 6, 0, -1, &treasureDivers_SchoolLoad);

    for (i = 0; i < 4; i++) {
        MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 1, 50, -1, &treasureDivers_DiverInit);
    }

    for (i = 0; i < 10; i++) {
        treasureDivers_ChestObjs[treasureDivers_ChestNum++] = omAddObj(4, 1, 0, -1, &treasureDivers_ChestInit);
    }

    treasureDivers_HazardObjs[treasureDivers_HazardObjNum++] = obj = omAddObj(5, 3, 0, -1, &treasureDivers_FloaterLoad);
    omSetStatBit(obj, 160);

    treasureDivers_HazardObjs[treasureDivers_HazardObjNum++] = obj = omAddObj(5, 2, 0, -1, &treasureDivers_BigFishLoad);
    omSetStatBit(obj, 160);

    treasureDivers_TimerObj = omAddObj(0, 0, 0, -1, &treasureDivers_TimerInit);

    HmfLightColorSet(0, 128, 128, 128);
    HmfLightColorSet(1, 255, 255, 255);
    HmfLightDirSet(1, 0.0f, 128.0f, 128.0f);
}

// Fades in and starts the music.
void treasureDivers_GameInit(omObjData *obj) {
    obj->func_ptr = treasureDivers_GameMain;
    SetFadeInTypeAndTime(0, 16);
    PlayMusic(25);
}

// The steps of the game: start, play, end and result. The game ends early when no chest is left.
void treasureDivers_GameMain(void) {

    switch (treasureDivers_Phase) {
    case 0:
        treasureDivers_PhaseTime--;
        if (treasureDivers_PhaseTime == 0) {
            treasureDivers_Phase++;
            treasureDivers_PhaseTime = 0x3C;
            GMesCreate(0);
        }
        break;
    case 1:
        treasureDivers_PhaseTime--;
        if (treasureDivers_PhaseTime == 0) {
            treasureDivers_Phase++;
            treasureDivers_IsWaiting = 0;
        }
        break;
    case 2:
        if (treasureDivers_IsEnd == 0) {
            if ((treasureDivers_FreeChestNum | treasureDivers_HolderNum) == 0) {
                treasureDivers_IsEnd = 1;
                treasureDivers_IsWaiting = 1;
                treasureDivers_EndDelay = 0xA;
            }
            if ((treasureDivers_IsEnd == 0) && (treasureDivers_Timer != 0)) {
                treasureDivers_Timer--;
            }
        }
        if ((treasureDivers_Timer == 0) || (treasureDivers_IsEnd != 0)) {
            if (treasureDivers_EndDelay == 0) {
                treasureDivers_IsWaiting = 1;
                if (treasureDivers_IsIsland == 0) {
                    treasureDivers_Phase++;
                    if (treasureDivers_IsEnd == 0) {
                        GMesCreate(0x10);
                    } else {
                        GMesCreate(2);
                    }
                } else {
                    treasureDivers_Phase = 5;
                    GMesCreate(2);
                }
                HuAudSeqFadeOut(0x28);
            } else {
                treasureDivers_EndDelay--;
            }
        }
        break;
    case 3:
        if (GMesStatAllGet() == 2) {
            treasureDivers_Phase++;
            if (treasureDivers_IsEnd != 0) {
                PlayMusic(0x36);
            } else if (treasureDivers_ChestResult >= 0) {
                PlayMusic(0x3C);
            } else {
                PlayMusic(0x34);
            }
        }
        break;
    case 4:
        if ((HuSndMusStateGet() != 0x200) && (HuSndMusStateGet() != 1)) {
            treasureDivers_Phase = -1;
            treasureDivers_IsEnd = -1;
            HuAudSeqFadeOut(0x28);
            InitFadeOut(0, 0x14);
        }
        break;
    case 5:
        if (GMesStatAllGet() == 2) {
            treasureDivers_Phase++;
            treasureDivers_PhaseTime = 0x3C;
        }
        break;
    case 6:
        treasureDivers_PhaseTime--;
        if (treasureDivers_PhaseTime == 0) {
            treasureDivers_Phase = -1;
            treasureDivers_IsEnd = -1;
            HuAudFXAllFadeOut(0x28);
            InitFadeOut(0, 0x14);
        }
        break;
    }
    treasureDivers_ChestListUpdate();
    treasureDivers_EffectMain();
    if (omSysExitReq != 0) {
        treasureDivers_IsEnd = -1;
    }
    ((void (*)(void)) treasureDivers_ExitWait)();
}

// Frees everything and leaves the minigame when the fade is over.
void treasureDivers_ExitWait(omObjData *obj) {
    if (treasureDivers_IsEnd < 0 && WipeStatGet() == 0) {
        treasureDivers_WorkFree();
        treasureDivers_RockFree();
        treasureDivers_WaterFree();
        HuAudSeqStop();
        omOvlReturnEx(1);
    }
}

// Shows the clock.
void treasureDivers_TimerInit(omObjData *obj) {
    obj->work[0] = GMesCreate(8, treasureDivers_Timer / 30, 160, 24);
    obj->func_ptr = treasureDivers_TimerMain;
}

// Updates the timer.
void treasureDivers_TimerMain(omObjData *obj) {
    GMesTimerValueSet((treasureDivers_Timer + 29) / 30);
    if (treasureDivers_Timer == 0 || treasureDivers_IsEnd != 0) {
        obj->func_ptr = NULL;
        GMesTimerEnd();
    }
}

// Loads the models of the sea and the rocks.
void treasureDivers_StageInit(omObjData *obj) {
    s16 i;

    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 2.0f;
    for (i = 0; i < 9; i++) {
        obj->model[i] = ModelRead(treasureDivers_StageFiles[i] | 0x160000, 0x2D9);
        Hu3DModelPosSet(obj->model[i], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelScaleSet(obj->model[i], obj->scale.x, obj->scale.y, obj->scale.z);
        if (i == 8 || i == 6 || i == 7) {
            Hu3DMotionAttrChange(obj->model[i], 2, 2);
            HmfModelData[obj->model[i]].motionSpeed = 0.5f;
        }
    }
    treasureDivers_WaterInit(obj);
    obj->func_ptr = treasureDivers_StageMain;
}

// Loads a diver and the motions.
void treasureDivers_DiverInit(omObjData *obj) {
    DiverNewWork *diver;
    PlayerWork *work;
    s32 dir;
    u16 no;
    u8 charNo;

    charNo = GwPlayer[treasureDivers_PlayerOrder[treasureDivers_DiverCount]].character;
    dir = CharFileNoTbl[charNo].motionDir;
    obj->model[0] = LoadFormFile(dir | CharFileNoTbl[charNo].model[0], 0x299);
    obj->func_ptr = treasureDivers_DiverMain;
    obj->trans.x = treasureDivers_StartPos[treasureDivers_DiverCount].x;
    obj->trans.y = treasureDivers_StartPos[treasureDivers_DiverCount].y;
    obj->trans.z = treasureDivers_StartPos[treasureDivers_DiverCount].z;
    obj->scale.z = 1.6f;
    obj->scale.y = 1.6f;
    obj->scale.x = 1.6f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    obj->data = HuMemAllocTag(0xE8, 0x7918);
    memset(obj->data, 0, 0xE8);
    work = obj->data;
    work->motionWork = HuMemAllocTag(obj->mtncnt * 0xE8, 0x7918);
    memset(work->motionWork, 0, obj->mtncnt * 0xE8);
    work->unk_50 = 0;
    work->motionLockF = 0;
    work->padNo = GwPlayer[treasureDivers_DiverCount].port;
    work->unk_C0 = -1;
    work->characterNo = GwPlayer[treasureDivers_DiverCount].character;
    work->vibrateTimer = 0;
    MgPlayerMotionRegister(obj, 0, dir | 0xC, 1, 0);
    MgPlayerMotionRegister(obj, 1, dir | 0x13, 1, 0);
    MgPlayerMotionRegister(obj, 2, dir | 0x14, 1, 0);
    MgPlayerMotionRegister(obj, 3, dir | 0x16, 2, 0);
    MgPlayerMotionRegister(obj, 4, dir | 0x17, 1, 0x13);
    MgPlayerMotionRegister(obj, 5, dir | 0x24, 2, 0);
    diver = treasureDivers_WorkCreate(obj);
    no = treasureDivers_DiverCount;
    treasureDivers_DiverCount = no + 1;
    diver->unk3C[2] = no;
}

// Loads the two small things that float from side to side and hurt the divers.
void treasureDivers_FloaterLoad(omObjData *obj) {
    obj->model[0] = LoadFormFile(0x16000C, 0x299);
    obj->model[1] = LoadFormFile(0x16000D, 0x299);
    treasureDivers_FloaterInit(obj);
    obj->func_ptr = treasureDivers_FloaterMain;
    treasureDivers_HazardCount++;
}

// Loads the big fish that hurts the divers.
void treasureDivers_BigFishLoad(omObjData *obj) {
    obj->model[0] = LoadFormFile(0x16000A, 0x299);
    obj->model[1] = LoadFormFile(0x16000B, 0x299);
    treasureDivers_BigFishInit(obj);
    obj->func_ptr = treasureDivers_BigFishMain;
    treasureDivers_HazardCount++;
}

// Loads the schools of fish in the background.
void treasureDivers_SchoolLoad(omObjData *obj) {
    obj->model[0] = LoadFormFile(0x16000E, 0x299);
    treasureDivers_SchoolInit(obj);
    obj->func_ptr = treasureDivers_SchoolMain;
}

// Loads a chest and puts it on the bottom. The small chests have 1 coin, the middle ones 3 and the big ones 5.
void treasureDivers_ChestInit(omObjData *obj) {
    s16 pos[10][2] = {
        { 50, -140 }, { 50, -120 }, { 75, -80 }, { 50, -60 }, { 100, -35 },
        { 75, -10 }, { 100, 20 }, { 100, 55 }, { 75, 100 }, { 50, 125 }
    };
    DiverNewWork *chest;
    f32 y;

    obj->func_ptr = treasureDivers_ChestMain;
    y = (s16) treasureDivers_FloorHeightGet(pos[treasureDivers_ChestCount][1]);
    if (treasureDivers_ChestCount == 0) {
        obj->model[0] = LoadFormFile(0x16000F, 0x99);
    } else {
        obj->model[0] = Hu3DModelLink(treasureDivers_ChestObjs[0]->model[0]);
    }
    obj->trans.x = pos[treasureDivers_ChestCount][1];
    obj->trans.y = y;
    obj->trans.z = -200.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->scale.x = 2.0 * ((f32) pos[treasureDivers_ChestCount][0] / 100.0);
    obj->scale.y = 2.0 * ((f32) pos[treasureDivers_ChestCount][0] / 100.0);
    obj->scale.z = 2.0 * ((f32) pos[treasureDivers_ChestCount][0] / 100.0);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    HmfModelData[obj->model[0]].motionSpeed = 0.0f;
    chest = treasureDivers_WorkCreate(obj);
    switch (pos[treasureDivers_ChestCount][0]) {
    case 50:
        chest->unk3C[1] = 1;
        break;
    case 75:
        chest->unk3C[1] = 3;
        break;
    case 100:
        chest->unk3C[1] = 5;
        break;
    }
    chest->scale = obj->scale.x;
    treasureDivers_ChestCount++;
}

// Moves the water.
void treasureDivers_StageMain(omObjData *obj, f32 speed) {
    treasureDivers_WaterMain(obj, speed);
}

// Runs a diver every frame: swims, takes a chest, gets hurt, and runs out of air.
void treasureDivers_DiverMain(omObjData *obj) {
    Vec pos;
    f32 mtx[4][4];
    PlayerWork *work;
    DiverWork *diver;
    DiverWork *chest;
    HmfNodeData *bone;
    f32 rot;
    f32 speed;
    f32 angle;
    f32 t;
    u32 stick;
    s16 sx;
    s16 sy;
    s16 q;
    s16 n;
    s32 r;
    u16 btn;
    s8 pad;

    work = obj->data;
    diver = (DiverWork *) treasureDivers_WorkGet(obj);
    if (diver->attr >= 0) {
        diver->attr |= 0x80C0;
        diver->flags = 3;
        diver->width = diver->height = 10;
        diver->x = HmfModelData[obj->model[0]].posX;
        diver->y = HmfModelData[obj->model[0]].posY;
        diver->z = HmfModelData[obj->model[0]].posZ;
        diver->y = -48.0f;
        diver->target = -1;
        diver->angleOrCoins = 0;
        diver->returnTimer = 0;
        diver->hurtTimer = 0;
        diver->blinkTimer = 0;
        diver->bubbleTimer = 0;
        diver->airTimer = 600;
        diver->drownTimer = 0;
        diver->surfaceTimer = 0;
        diver->shakeY = 0;
        diver->comWaitTimer = 0;
        diver->oldBtn = 0;
        diver->partnerNo = -1;
        return;
    }
    rot = work->angle;
    pad = work->padNo;
    speed = work->speed;
    MgPlayerStateGet((s32) obj);
    switch (diver->mode) {
    case 0:
    case 1:
    case 2:
        diver->velX = diver->x;
        diver->velY = diver->y;
        if (treasureDivers_IsWaiting == 0) {
            sx = sy = 0;
            if (!(GwPlayer[diver->playerNo].flags & 1)) {
                stick = MgStickSmooth(obj, ContStkX[pad], ContStkY[pad]);
                sx = stick >> 16;
                sy = stick;
                btn = ContBtn[pad] & ~diver->oldBtn;
                diver->oldBtn = ContBtn[pad];
            } else {
                btn = treasureDivers_ComMain(obj);
            }
            if (btn & 0x8000) {
                diver->speedGoal += 0.4;
                if (diver->speedGoal > 2.0) {
                    diver->speedGoal = 2.0f;
                }
                if (diver->bubbleTimer == 0) {
                    treasureDivers_EffectAdd(0, diver->x, diver->y, diver->workNo);
                    diver->bubbleTimer = 4;
                    CharFXPlayPlayer((diver->flags & 2) ? 0x178 : 0x163, diver->playerNo);
                } else {
                    diver->bubbleTimer--;
                }
                diver->swimTimer = 16;
                if (work->vibrateTimer == 0) {
                    omVibrate(diver->playerNo, 5, 0, 5);
                    work->vibrateTimer = 16;
                }
            } else if (diver->swimTimer != 0) {
                diver->swimTimer--;
            } else {
                diver->speedGoal -= 0.1;
                if (diver->speedGoal < 0.0) {
                    diver->speedGoal = 0.0f;
                }
            }
            if (work->vibrateTimer != 0) {
                work->vibrateTimer--;
            }
            if (diver->partnerNo < 0) {
                bone = HmfModelData[obj->model[0]].hmf->nodes;
                guTranslateF(mtx, diver->x, diver->y, 0.0f);
                MtxRotate(mtx, -(diver->rotX + bone->rot.x - 90.0), diver->rotY + bone->rot.y, 0.0f);
                MtxTranslate(mtx, 0.0f, 3.0f, 12.0f);
                if ((diver->partnerNo = treasureDivers_ChestFind(mtx[3][0], mtx[3][1], 8.0f, 8.0f)) >= 0) {
                    diver->mode = 1;
                    chest = (DiverWork *) treasureDivers_WorkGet(treasureDivers_ChestObjs[diver->partnerNo]);
                    chest->mode = 1;
                    chest->target = 16;
                    chest->partnerNo = diver->playerNo;
                    omVibrate(diver->playerNo, 20, 0, 20);
                    HuAudFXPlayPlayerChecked(0x344, diver->playerNo);
                }
            }
        } else {
            sx = sy = 0;
            diver->speedGoal = 0.0f;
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
        if (diver->drownTimer != 0) {
            MgPlayerMotionSet(obj, 1);
        } else {
            switch (diver->mode) {
            case 0:
                if (work->speed < 0.2) {
                    MgPlayerMotionSet(obj, 4);
                    break;
                }
            case 1:
                MgPlayerMotionSet(obj, 0);
                break;
            }
        }
        if (diver->flags & 8) {
            Hu3DMotionOverlaySet(obj->model[0], HmfModelData[obj->motion[5]].motionNo, 0);
        } else {
            HmfModelData[obj->model[0]].layerMotionNo = -1;
        }
        if (!(GwPlayer[diver->playerNo].flags & 1)) {
            angle = atan2df(sx, -sy) + 180.0;
        } else {
            angle = diver->angleOrCoins;
        }
        if (angle >= 360.0) {
            angle -= 360.0;
        }
        if (angle != rot) {
            if ((angle - rot < -180.0f && angle - rot < 0.0f) || (angle - rot < 180.0f && angle - rot > 0.0f)) {
                rot += 10.0f;
                if ((angle - rot > -180.0f && angle - rot < 0.0f) || (angle - rot > 180.0f && angle - rot > 0.0f)) {
                    rot = angle;
                }
                if (rot > 360.0) {
                    rot -= 360.0;
                }
            } else {
                rot -= 10.0f;
                if ((angle - rot < -180.0f && angle - rot < 0.0f) || (angle - rot < 180.0f && angle - rot > 0.0f)) {
                    rot = angle;
                }
                if (rot < 0.0) {
                    rot += 360.0;
                }
            }
        }
        work->angle = rot;
        q = rot / 90.0;
        t = (rot - q * 90.0) / 90.0;
        n = q + 1;
        n = (n < 4) ? n : 0;
        diver->rotX = (treasureDivers_SwimAngles[q].rotX + t * (treasureDivers_SwimAngles[n].rotX - treasureDivers_SwimAngles[q].rotX)) * (speed / 2.0);
        diver->rotY = treasureDivers_SwimAngles[q].rotY + t * (treasureDivers_SwimAngles[n].rotY - treasureDivers_SwimAngles[q].rotY);
        obj->rot.x = diver->rotX;
        obj->rot.y = diver->rotY;
        obj->rot.z = 0.0f;
        diver->x -= sindf(rot) * work->speed;
        diver->y -= cosdf(rot) * work->speed;
        if (diver->shakeY != 0) {
            if (diver->shakeY > 0) {
                diver->shakeY--;
            } else {
                diver->shakeY++;
            }
        }
        treasureDivers_DiverPush(diver, diver->x - diver->velX, diver->y - diver->velY);
        treasureDivers_PosLimit(0, &diver->x, &diver->y, &diver->z);
        treasureDivers_RockPush(&diver->x, &diver->y, 12);
        if (treasureDivers_IsWaiting == 0 && ((s8 *) diver)[1] < 0) {
            r = treasureDivers_DiverHurtCheck(diver);
            if ((s16) r >= 0) {
                diver->attr &= ~0xC0;
                if (diver->mode != 1) {
                    diver->savedMode = diver->mode;
                } else {
                    diver->savedMode = 0;
                }
                diver->mode = 3;
                diver->hurtTimer = (r & 0xF00) ? 60 : 30;
                MgPlayerMotionSet(obj, 3);
                HuAudFXPlayPlayerChecked(0x145, diver->playerNo);
                omVibrate(diver->playerNo, 2, 2, 20);
                CharFXPlayPlayer(0x45F, diver->playerNo);
            }
        }
        if (diver->y < -18.0) {
            if (kmc_floor(diver->y) == -48.0) {
                diver->surfaceTimer++;
                diver->shakeY = -fabs(sindf(diver->surfaceTimer * 4.5) * 4.0);
                if (!(diver->flags & 2)) {
                    treasureDivers_EffectAdd(1, diver->x, diver->y, 0);
                    CharFXPlayPlayer(0x171, diver->playerNo);
                }
                diver->flags |= 2;
                if ((diver->surfaceTimer % 80) == 0 && treasureDivers_IsWaiting == 0) {
                    CharFXPlayPlayer(0x171, diver->playerNo);
                }
            } else {
                diver->y += -0.2;
            }
            if (diver->y > -44.0) {
                diver->surfaceTimer = 0;
                if (diver->flags & 2) {
                    treasureDivers_EffectAdd(1, diver->x, diver->y, 0);
                    CharFXPlayPlayer(0x16A, diver->playerNo);
                }
                diver->flags &= ~2;
            }
            if (diver->y < -34.0) {
                if (diver->drownTimer != 0) {
                    diver->flags &= ~4;
                    diver->mode = 0;
                    diver->drownTimer = 0;
                }
                diver->airTimer = 600;
            }
        } else {
            diver->y -= -0.2;
            if (((s8 *) diver)[1] < 0 && diver->partnerNo >= 0) {
                chest = (DiverWork *) treasureDivers_WorkGet(treasureDivers_ChestObjs[diver->partnerNo]);
                diver->y += (f32) chest->surfaceTimer / 96.0;
            }
            if (treasureDivers_IsWaiting == 0 && diver->airTimer-- == 0) {
                diver->flags |= 4;
                diver->drownTimer = 180;
                treasureDivers_EffectAdd(3, 0.0f, 0.0f, diver->workNo);
            }
        }
        if (diver->blinkTimer != 0) {
            HmfModelData[obj->model[0]].attr ^= 4;
            if (--diver->blinkTimer == 0) {
                diver->attr |= 0x80;
                HmfModelData[obj->model[0]].attr &= ~4;
            }
        }
        break;
    case 3:
        if (diver->hurtTimer & 1) {
            diver->shakeY = -2;
        } else {
            diver->shakeY = 2;
        }
        if (diver->hurtTimer-- == 0) {
            diver->attr |= 0x40;
            diver->blinkTimer = 45;
            diver->mode = diver->savedMode;
        }
        break;
    case -1:
        if (diver->returnTimer == 0) {
            MgPlayerMotionSet(obj, 2);
            HmfModelData[obj->model[0]].attr ^= 4;
            if (diver->rotX != 0.0) {
                if (diver->rotX > 180.0) {
                    diver->rotX += 10.0f;
                    if (diver->rotX >= 360.0) {
                        diver->rotX = 0.0f;
                    }
                } else {
                    diver->rotX -= 10.0f;
                    if (diver->rotX < 0.0) {
                        diver->rotX = 0.0f;
                    }
                }
            }
            diver->rotY += 4.0f;
            diver->y -= 0.6;
            if (kmc_floor(diver->y) == -48.0) {
                HmfModelData[obj->model[0]].attr &= ~4;
                diver->returnTimer = 30;
                MgPlayerMotionSet(obj, 0);
            }
        } else {
            if (diver->returnTimer < 9) {
                t = (f32) diver->returnTimer / 8.0;
            } else {
                t = 1.0f;
            }
            diver->rotX = t * -90.0;
            diver->rotY = 0.0f;
            if (--diver->returnTimer == 0) {
                diver->attr |= 0xC0;
                diver->flags = (diver->flags | 1) & ~4;
                diver->mode = 0;
                diver->blinkTimer = 0;
                diver->airTimer = 600;
                diver->drownTimer = 0;
                work->angle = 0.0f;
                if (GwPlayer[diver->playerNo].flags & 1) {
                    diver->angleOrCoins = 0;
                    diver->comWaitTimer = 0;
                }
            } else if (diver->returnTimer == 15) {
                treasureDivers_EffectAdd(5, diver->x, diver->y, diver->playerNo);
            }
        }
        if (!(GwPlayer[diver->playerNo].flags & 1)) {
            MgStickSmooth(obj, ContStkX[pad], ContStkY[pad]);
        }
        obj->rot.x = diver->rotX;
        obj->rot.y = diver->rotY;
        obj->rot.z = 0.0f;
        break;
    }
    if (diver->drownTimer != 0) {
        if ((diver->drownTimer % 30) == 0) {
            CharFXPlayPlayer(0x17F, diver->playerNo);
        }
        if (--diver->drownTimer == 0) {
            diver->attr &= ~0x80;
            diver->flags &= ~1;
            diver->mode = -1;
            work->unk_C0 = -1;
            MgPlayerMotionSet(obj, 2);
            HmfModelData[obj->model[0]].layerMotionNo = -1;
            CharFXPlayPlayer(0x187, diver->playerNo);
        }
        if (!(diver->drownTimer & 7)) {
            treasureDivers_EffectAdd(0, diver->x, diver->y, diver->workNo);
        }
    }
    treasureDivers_WorldPosGet(diver->x, diver->shakeY + diver->y, diver->z, &pos);
    obj->trans.x = pos.x;
    obj->trans.y = pos.y;
    obj->trans.z = pos.z;
    if (diver->partnerNo < 0) {
        diver->flags &= ~8;
    } else {
        diver->flags |= 8;
    }
    MgPlayerMotionUpdate(obj);
}

typedef struct HolderWork {
    /* 0x00 */ char unk_00[0x58];
    /* 0x58 */ s8 characterNo;
} HolderWork;

// Runs a chest: it sinks, follows the diver who holds it, and opens at the surface.
void treasureDivers_ChestMain(omObjData *self) {
    Vec pos;
    f32 mtx[4][4];
    DiverWork *chest;
    DiverWork *diver;
    HmfNodeData *bone;
    HolderWork *holder;
    omObjData *obj;
    f32 r;
    f32 x;
    f32 y;
    f32 ground;

    chest = (DiverWork *) treasureDivers_WorkGet(self);
    if (chest->attr >= 0) {
        chest->attr |= 0x8080;
        chest->x = HmfModelData[self->model[0]].posX;
        chest->y = HmfModelData[self->model[0]].posY;
        chest->z = HmfModelData[self->model[0]].posZ;
        r = HmfModelData[self->model[0]].scaleX / 2.0;
        chest->drownTimer = r * 4.0;
        chest->surfaceTimer = r * r * 64.0;
        chest->swimTimer = 24;
        chest->partnerNo = -1;
        chest->width = r * 12.0;
        chest->height = r * 10.0;
        return;
    }
    switch (chest->mode) {
    case 0:
        y = chest->y;
        if (chest->velY < (f32) chest->surfaceTimer / 32.0) {
            chest->velY += (f32) chest->drownTimer / 128.0;
        }
        chest->x += chest->velX;
        chest->y += chest->velY;
        ground = (s16) treasureDivers_FloorHeightGet(chest->x);
        if (chest->y > ground) {
            chest->y = ground;
        }
        if ((s16) treasureDivers_ChestSlide(chest, chest->y - y) < 0) {
            chest->velX = 0.0f;
        }
        treasureDivers_PosLimit(0, &chest->x, &chest->y, &chest->z);
        chest->swimTimer = 24;
        self->scale.x = self->scale.y = self->scale.z = chest->scale;
        break;
    case 1:
        if (chest->swimTimer != 0) {
            chest->swimTimer--;
            r = fabs(sindf(chest->swimTimer * 22.5)) * 0.5 + 1.0;
            self->scale.x = self->scale.y = self->scale.z = r * chest->scale;
        }
        diver = (DiverWork *) treasureDivers_WorkGet(MgPlayerObjs[chest->partnerNo]);
        if ((u16) diver->mode >= 3) {
            chest->mode = 0;
            chest->partnerNo = -1;
            diver->partnerNo = -1;
        } else {
            obj = MgPlayerObjs[chest->partnerNo];
            bone = HmfModelData[obj->model[0]].hmf->nodes;
            holder = obj->data;
            guTranslateF(mtx, diver->x, diver->y, 0.0f);
            MtxRotate(mtx, -(diver->rotX + bone->rot.x - 90.0), diver->rotY + bone->rot.y, 0.0f);
            MtxTranslate(mtx, treasureDivers_HoldPos[holder->characterNo].x, treasureDivers_HoldPos[holder->characterNo].y, treasureDivers_HoldPos[holder->characterNo].z);
            x = mtx[3][0];
            y = mtx[3][1];
            if (chest->target != 0) {
                r = (f32) (16 - chest->target) / 16.0;
                chest->x += r * (x - chest->x);
                chest->y += r * (y - chest->y);
                chest->target--;
            } else {
                chest->x = x;
                chest->y = y;
            }
        }
        if (diver->y <= -44.0) {
            chest->attr &= ~0x80;
            chest->mode++;
            diver->mode = 0;
            diver->partnerNo = -1;
            self->scale.x = self->scale.y = self->scale.z = chest->scale;
        }
        treasureDivers_PosLimit(0, &chest->x, &chest->y, &chest->z);
        break;
    case 2:
        if (chest->y > -60.0) {
            chest->y -= 1.0;
        } else {
            chest->mode++;
            HmfModelData[self->model[0]].motionSpeed = 1.0f;
            chest->target = 80;
            PlaySound(0x196);
            GwPlayer[chest->partnerNo].coins_mg += chest->angleOrCoins;
            treasureDivers_ChestResult = 1;
        }
        break;
    case 3:
        if (chest->target-- == 0) {
            chest->mode = -1;
        }
        if (chest->target <= 32 && chest->angleOrCoins != 0 && !(chest->target & 1)) {
            treasureDivers_EffectAdd(4, chest->x, chest->y - self->scale.x * 8.0f, 0);
            chest->angleOrCoins--;
        }
        if (chest->target < 16) {
            HmfModelData[self->model[0]].attr ^= 4;
        }
        break;
    }
    chest->oldBtn = chest->mode;
    treasureDivers_WorldPosGet(chest->x, chest->y, chest->z, &pos);
    self->trans.x = pos.x;
    self->trans.y = pos.y;
    self->trans.z = pos.z;
}

// A bubble: it sways, rises and fades.
void treasureDivers_EffectBubble(s16 no) {
    if (treasureDivers_Effects[no].flags >= 0) {
        treasureDivers_Effects[no].flags |= 0x8000;
        SprAttrSet(treasureDivers_Effects[no].group, 0, treasureDivers_Rand16() & 1);
        SprAnimSet(treasureDivers_Effects[no].group, 0, treasureDivers_EffectAnims[0], 0);
        HuSprAnmModeSet(treasureDivers_Effects[no].group, 0, HUSPR_ANM_STOP);
        SprBankSet(treasureDivers_Effects[no].group, 0, (treasureDivers_Rand16() & 3) + 15);
    }
    treasureDivers_Effects[no].pos.x += sindf(treasureDivers_Effects[no].work[0] * 4 % 360);
    treasureDivers_Effects[no].pos.y -= 1.0;
    SprScaleSet(treasureDivers_Effects[no].group, 0, 1.0f, sindf(treasureDivers_Effects[no].work[0] * 32 % 360) * 0.125 + 0.875);
    treasureDivers_Effects[no].work[0]++;
    if (treasureDivers_Effects[no].work[1] != 0) {
        if (--treasureDivers_Effects[no].work[1] == 0) {
            treasureDivers_EffectEnd(no);
        }
        HuSprAlphaSet(treasureDivers_Effects[no].group, 0, (u16)treasureDivers_Effects[no].work[1] * 32);
    } else if (treasureDivers_Effects[no].pos.y <= -32.0) {
        treasureDivers_Effects[no].work[1] = 8;
    }
}

// A splash on the surface.
void treasureDivers_EffectSplash(s16 no) {
    s16 flags;

    flags = treasureDivers_Effects[no].flags;
    if (flags >= 0) {
        treasureDivers_Effects[no].flags = flags | 0x8000;
        treasureDivers_Effects[no].work[0] = 0x3C;
        treasureDivers_Effects[no].pos.y = -57.0f;
        SprAnimSet(treasureDivers_Effects[no].group, 0, treasureDivers_EffectAnims[0], 3);
        SprScaleSet(treasureDivers_Effects[no].group, 0, 0.75f, 0.5f);
        return;
    }
    if (HuSprAnmFlagsGet(treasureDivers_Effects[no].group, 0) & 2) {
        treasureDivers_EffectEnd(no);
    }
}

// Unused in the game: shows one picture for two seconds.
void treasureDivers_EffectPicture(s16 no) {
    if (treasureDivers_Effects[no].flags >= 0) {
        treasureDivers_Effects[no].flags |= 0x8000;
        treasureDivers_Effects[no].work[0] = 0x3C;
        SprAnimSet(treasureDivers_Effects[no].group, 0, treasureDivers_EffectAnims[0], treasureDivers_Effects[no].unk06);
    } else if (--treasureDivers_Effects[no].work[0] == 0) {
        treasureDivers_EffectEnd(no);
    }
}

// The seconds that a diver without air has left, above the diver.
void treasureDivers_EffectCountdown(s16 no) {
    s16 group;
    s16 flags;
    s32 diver;

    flags = treasureDivers_Effects[no].flags;
    if (flags >= 0) {
        treasureDivers_Effects[no].flags = flags | 0x8000;
        treasureDivers_Effects[no].work[0] = 0xB4;
        group = treasureDivers_Effects[no].group;
        if (group >= 0) {
            SprScaleSet(group, 0, 0.8f, 0.8f);
        }
        SprAnimSet(treasureDivers_Effects[no].group, 0, treasureDivers_CountdownAnim, 0);
    }
    HuSprAnmSet(treasureDivers_Effects[no].group, 0, (treasureDivers_Effects[no].work[0] - 1) / 30, 0);
    diver = treasureDivers_Works[treasureDivers_Effects[no].unk06];
    treasureDivers_Effects[no].pos.x = ((f32 *) diver)[3];
    treasureDivers_Effects[no].pos.y = ((f32 *) diver)[4] - 24.0f;
    treasureDivers_Effects[no].work[0] -= 1;
    if ((treasureDivers_Effects[no].work[0] == 0) || !(((u16 *) diver)[1] & 4)) {
        treasureDivers_EffectEnd(no);
    }
}

// A coin from a chest: it flies to the middle of the picture and bounces.
void treasureDivers_EffectCoin(s16 no) {
    s16 flags;
    f32 t;

    flags = treasureDivers_Effects[no].flags;
    if (flags >= 0) {
        treasureDivers_Effects[no].flags = flags | 0x8000;
        SprAnimSet(treasureDivers_Effects[no].group, 0, treasureDivers_CoinAnim, 0);
        SprScaleSet(treasureDivers_Effects[no].group, 0, 0.5f, 0.5f);
        treasureDivers_Effects[no].work[0] = 0x18;
        treasureDivers_Effects[no].work[1] = -(((treasureDivers_Rand16() & 3) + 0xA) * 8);
        treasureDivers_Effects[no].work[2] = treasureDivers_Effects[no].pos.x;
        treasureDivers_Effects[no].work[3] = 2;
        treasureDivers_Effects[no].work[4] = treasureDivers_Effects[no].work[1];
        treasureDivers_Effects[no].work[5] = (treasureDivers_Rand16() & 0x1F) - 0x10;
    } else {
        t = (24.0 - (f32) treasureDivers_Effects[no].work[0]) / 24.0;
        treasureDivers_Effects[no].pos.x = (f32) treasureDivers_Effects[no].work[2] + ((0.0 - (f32) treasureDivers_Effects[no].work[2]) * t);
        treasureDivers_Effects[no].pos.y += (f32) treasureDivers_Effects[no].work[1] / 16.0;
        treasureDivers_Effects[no].work[1] += 8;
        if (treasureDivers_Effects[no].work[0] != 0) {
            treasureDivers_Effects[no].work[0]--;
        }
        if ((treasureDivers_Effects[no].work[1] > 0) && (treasureDivers_Effects[no].pos.y >= -80.0)) {
            if (--treasureDivers_Effects[no].work[3] == 0) {
                PlaySound(0xFC);
                treasureDivers_EffectEnd(no);
            } else {
                treasureDivers_Effects[no].work[4] /= 2;
                treasureDivers_Effects[no].work[1] = treasureDivers_Effects[no].work[4];
                PlaySound(0x108);
            }
        }
    }
}

// Shows a picture above a diver who is back at the surface with new air.
void treasureDivers_EffectRecover(s16 no) {
    s16 flags;

    flags = treasureDivers_Effects[no].flags;
    if (flags >= 0) {
        treasureDivers_Effects[no].flags = flags | 0x8000;
        treasureDivers_Effects[no].work[0] = 0x3C;
        treasureDivers_Effects[no].pos.y = -76.0f;
        SprAnimSet(treasureDivers_Effects[no].group, 0, treasureDivers_RecoverAnim, 0);
        return;
    }
    treasureDivers_Effects[no].pos.x = *(f32 *) &treasureDivers_WorkGet(MgPlayerObjs[*(s16 *) ((s32) treasureDivers_Effects + (no * 0x20) + 6)])->x;
    if (HuSprAnmFlagsGet(treasureDivers_Effects[no].group, 0) & 2) {
        treasureDivers_EffectEnd(no);
    }
}

// Lists the free chests, and the divers who hold one. Returns -1 if no chest is free.
s32 treasureDivers_ChestListUpdate(void) {
    DiverWorkData *chest;
    s16 i;

    treasureDivers_FreeChestNum = 0;
    treasureDivers_HolderNum = 0;
    for (i = 0; i < treasureDivers_ChestNum; i++) {
        chest = treasureDivers_WorkGet(treasureDivers_ChestObjs[i]);
        if (chest->mode >= 0) {
            if (chest->work[3][1] < 0) {
                treasureDivers_FreeChests[treasureDivers_FreeChestNum++] = treasureDivers_WorkGet(treasureDivers_ChestObjs[i]);
            } else if (((s8 *) chest)[1] < 0) {
                treasureDivers_Holders[treasureDivers_HolderNum++] = treasureDivers_WorkGet(MgPlayerObjs[chest->work[3][1]]);
            }
        }
    }
    return (treasureDivers_FreeChestNum == 0) ? -1 : 0;
}

// Computer: returns 0 if the diver looks about where the diver wants to go, else -1.
s32 treasureDivers_ComTurnCheck(omObjData *obj) {
    s32 diff;

    diff = (s16) ((PlayerWork *) obj->data)->angle - ((s16 *) treasureDivers_WorkGet(obj))[0x1F];
    if ((((diff < 0) ? -diff : diff) % 360) > 90) {
        return -1;
    }
    return 0;
}

// Computer: returns how far the nearest dangerous thing in this direction is, or -1.
s32 treasureDivers_ComDangerGet(omObjData *obj, s16 angle) {
    DiverWorkData *diver;
    f32 dx;
    f32 dz;
    s32 maxDiff;
    u16 best;
    u16 dist;
    s16 hazardAngle;
    s16 i;

    best = 0xFFFF;
    diver = treasureDivers_WorkGet(obj);
    for (i = 0; i < 3; i++) {
        dx = treasureDivers_HazardRot[i].screenX - ((f32 *) diver)[3];
        dz = treasureDivers_HazardRot[i].screenY - ((f32 *) diver)[4];
        hazardAngle = (s32) atan2df(dx, dz) + 0xB4;
        dist = sqrtf((dx * dx) + (dz * dz));
        maxDiff = 0xB4 - (dist * 2);
        if (maxDiff >= 0) {
            if (abs(hazardAngle - angle) % 360 < maxDiff) {
                if (dist < best) {
                    best = dist;
                }
            }
        }
    }
    if (best < 0xFFFF) {
        return (s16) best;
    }
    return -1;
}

typedef struct ComTarget {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ char unk_14[0x46];
    /* 0x5A */ s16 partnerNo;
} ComTarget;

// Computer: chooses a chest and a direction, and returns the buttons. Goes up when the diver holds a chest or has no air.
s32 treasureDivers_ComMain(omObjData *obj) {
    DiverWorkData *diver;
    PlayerWork *work;
    f64 wait;
    f64 wait2;
    s16 targetAngle;
    s16 newAngle;
    s16 targetNo;
    s16 newFlags;
    s32 random;
    s32 random2;
    s32 btn;
    s32 targetOffset;
    u32 randomAngle;
    ComTarget *target;

    btn = 0;
    diver = treasureDivers_WorkGet(obj);
    work = obj->data;
    if (diver->flags & 4) {
        if (diver->target >= 0) {
            diver->target = -1;
        }
        diver->angleOrCoins = 0;
        diver->work[2][1] = 0;
    } else if (diver->flags & 8) {
        if (diver->target >= 0) {
            diver->target = -1;
            diver->angleOrCoins = 0;
        } else {
            if ((diver->work[2][1] == 0) && (diver->work[0][3] == 0) && ((u32) (treasureDivers_ComDangerGet(obj, diver->angleOrCoins) & 0xFFFF) < 0x40)) {
                random = treasureDivers_Rand16() & 3;
                wait = random;
                if (random < 0) {
                    wait += 4294967296.0;
                }
                diver->work[2][1] = wait + (work->speed * 4.0);
            }
            if ((treasureDivers_Rand16() & 0xFF) < 4) {
                randomAngle = (treasureDivers_Rand16() * 0x5A) >> 0x10;
                newAngle = randomAngle - 0x2D;
                diver->angleOrCoins = newAngle;
                if (newAngle < 0) {
                    diver->angleOrCoins = randomAngle + 0x13B;
                }
            }
        }
    } else {
        targetNo = diver->target;
        if (targetNo >= 0) {
            targetOffset = targetNo * 4;
        } else {
            if (treasureDivers_FreeChestNum != 0) {
                diver->target = treasureDivers_FreeChests[(s32) (treasureDivers_Rand16() * treasureDivers_FreeChestNum) >> 0x10]->workNo;
                newFlags = diver->flags | 0x10;
            } else {
                diver->target = treasureDivers_Holders[(s32) (treasureDivers_Rand16() * treasureDivers_HolderNum) >> 0x10]->workNo;
                newFlags = diver->flags & 0xFFEF;
            }
            diver->flags = newFlags;
            targetOffset = diver->target * 4;
        }
        target = *(void **) ((s32) treasureDivers_Works + targetOffset);
        if ((diver->flags & 0x10) && (target->partnerNo >= 0) && (target->partnerNo != diver->work[0][0])) {
            diver->target = -1;
        } else {
            if (!(diver->flags & 0x10) && ((target->partnerNo < 0) || (treasureDivers_FreeChestNum != 0))) {
                diver->target = -1;
            }
            if (diver->work[2][1] == 0) {
                targetAngle = (s32) atan2df(target->x - *(f32 *) &diver->x, target->y - diver->pos.x) + 0xB4;
                diver->angleOrCoins = targetAngle;
                if ((diver->work[0][3] == 0) && ((u32) (treasureDivers_ComDangerGet(obj, targetAngle) & 0xFFFF) < 0x40)) {
                    random2 = treasureDivers_Rand16() & 3;
                    wait2 = random2;
                    if (random2 < 0) {
                        wait2 += 4294967296.0;
                    }
                    diver->work[2][1] = wait2 + (work->speed * 4.0);
                }
            }
        }
    }
    if (((treasureDivers_ComTurnCheck(obj) << 0x10) == 0) && ((treasureDivers_Rand16() & 0xFF) < (u32) ((GwPlayer[diver->work[0][0]].cpu_difficulty * 4) + 0x1C))) {
        if (diver->work[2][1] == 0) {
            btn |= 0x8000;
        }
    }
    if (diver->work[2][1] != 0) {
        diver->work[2][1]--;
    }
    return (s16) btn;
}
