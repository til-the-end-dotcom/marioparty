// Memory Match, a minigame for one player: the panels, the timer, the camera and the end.
// Nine panels lie face down. The player turns them over with a Hip Drop and looks for pairs; the panel with Bowser makes the player dizzy.
#include "common.h"
#include "MemoryMatch.h"
#include "PR/os.h"
#include "PR/gu.h"

extern s16 memoryMatch_PlayerMotionNo;
extern u8 memoryMatch_EndTimer;
extern s16 memoryMatch_IslandEndStep;
extern s16 memoryMatch_MusicVolume;
extern u16 memoryMatch_PanelPictures[];
extern omObjData* memoryMatch_StageObj;
extern s16 memoryMatch_OpenPictures[];
extern s16 memoryMatch_OpenPanels[];

void memoryMatch_PanelShuffle(void);

u32 memoryMatch_RandSeed = 0x19971204;
Vec3f memoryMatch_PanelDist = { 296.0f, 0.0f, 296.0f };

Vec3f memoryMatch_PanelPos[] = {
    { -1.0f, 0.0f, -1.0f },
    { -1.0f, 0.0f, 0.0f },
    { -1.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, -1.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f },
    { 1.0f, 0.0f, -1.0f },
    { 1.0f, 0.0f, 0.0f },
    { 1.0f, 0.0f, 1.0f },
};

u16 memoryMatch_PanelPictures[] = { 1, 2, 3, 4, 5, 1, 2, 3, 4 }; // 1 to 4: the pairs, 5: Bowser
u8 memoryMatch_EndTimer = 0;
s16 memoryMatch_EndStepTimer = 0;
s16 memoryMatch_EndStep = 0;
s16 memoryMatch_CameraTimer = 0;
s16 memoryMatch_IsCameraMoving = 0;
s16 memoryMatch_IslandEndStep = 0;
u16 memoryMatch_IsLightUpNew = 1;
u16 memoryMatch_LightUpTimer = 0;
s16 D_800FD87E_MemoryMatch = 0;
s16 memoryMatch_DizzyTimer = 0;
s16 memoryMatch_LookTimer = 0;
s16 memoryMatch_LandTimer = 0;
s16 memoryMatch_ComMemory[] = { 9, 9, 9, 9, 9, 9, 9, 9, 9 }; // the pictures the computer remembers; 9: not seen, -1: gone
s16 memoryMatch_ComPanel = 9; // 9: none
s16 memoryMatch_ComPicture = 0;
s16 memoryMatch_ComJumpTimer = 0;
s16 memoryMatch_ComJumpTime = 4;
f32 memoryMatch_ComJumpDist = 80.0f;
f32 memoryMatch_PlayerAngle = 0.0f;
s32 D_800FD8AC_MemoryMatch = 0;
s32 memoryMatch_CoinFiles[] = { 33, 34, 35, 0x120012 };

// Sets up the minigame.
void memoryMatch_OvlEntry(void) {
    f64 temp_f22;
    s32 view;
    HuCamera* temp_s0_2;

    Hu3DAnimInit(50);
    omInitObjMan(50, 0);
    omSysObjInit();
    HmfSprInit(64);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, &omOutView), 0xA0);
    HmfLightMaxSet(2);
    HmfLightColorSet(0, 0xA0, 0xA0, 0xA0);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, -96.0f, 100.0f, 26.0f);
    omCameraInit(1);
    view = omCameraViewAdd();
    ScissorSet(view, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(view, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 4000.0f);
    memoryMatch_CameraInit();
    temp_s0_2 = gCameraList;
    temp_s0_2->fov = 40.0f;
    temp_f22 = 2.0;
    memoryMatch_CameraTan = sindf(20.0f) / cosdf(temp_s0_2->fov / temp_f22);
    guMtxL2F(memoryMatch_CameraMtx, &temp_s0_2->mtxs[0].lookAtMtx);
    MgFloorObjNum = 0;
    MgPlayerNum = 0;
    memoryMatch_GameObj = omAddObj(0x20, 0, 0, -1, &memoryMatch_GameInit);
    memoryMatch_RandSeedSet(rand8());
    memoryMatch_SoundQueueInit();
    memoryMatch_GameState = -1;
    memoryMatch_GameTimer = 0;
    mgPlayStat = 0;
    memoryMatch_IsTimeUp = 0;
    memoryMatch_IsFlyerHidden = 0;
    memoryMatch_IsIsland = 0;
    GMesPreload(memoryMatch_StartText, 1);
    GMesPreload(memoryMatch_FinishText, 1);
    GMesPreload(memoryMatch_TimeUpText, 1);
    PlaySound(0x1A2);
}

// Adds the player, the stage and the effects.
void memoryMatch_GameInit(omObjData* obj) {
    obj->func_ptr = &memoryMatch_IntroMain;
    memoryMatch_GameState = 0;
    memoryMatch_GameTimer = 0;
    memoryMatch_PillarInit();
    memoryMatch_StageCreate();
    memoryMatch_PlayerAdd();
    memoryMatch_EffectInit();
    memoryMatch_StarInit();
    memoryMatch_EffectCreate();
    if (_CheckFlag(FLAG_ISLAND) != 0) {
        memoryMatch_IsIsland = 1;
    }
}

// The start: four pairs of pictures move away to the sides while the camera comes closer.
void memoryMatch_IntroMain(omObjData *obj) {
    f32 rate;
    s16 time;
    u16 i;
    u16 j;

    memoryMatch_ExitCheck(obj);
    time = memoryMatch_GameTimer;
    if (time == 0) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 2; j++) {
                memoryMatch_IntroSprX[j].x[i] = 160.0f;
                if ((i == 0) & (j == 1)) {
                    memoryMatch_IntroSprY[j].y[i] = 100.0f;
                } else if ((i == 1) & (j == 0)) {
                    memoryMatch_IntroSprY[j].y[i] = 100.0f;
                } else if ((i == 2) & (j == 0)) {
                    memoryMatch_IntroSprY[j].y[i] = 140.0f;
                } else if ((i == 3) & (j == 1)) {
                    memoryMatch_IntroSprY[j].y[i] = 140.0f;
                } else {
                    memoryMatch_IntroSprY[j].y[i] = 120.0f;
                }
                memoryMatch_IntroSprs[j].no[i] = SprCreate(1, 0);
                SprAttrReset(memoryMatch_IntroSprs[j].no[i], 0, -1);
                SprScaleSet(memoryMatch_IntroSprs[j].no[i], 0, 1.0f, 1.0f);
                SprAnimSet(memoryMatch_IntroSprs[j].no[i], 0, ((s16 *) &memoryMatch_Anims)[i + 2], 0);
                SprBankSet(memoryMatch_IntroSprs[j].no[i], 0, 0);
                if (j & 1) {
                    SprAttrSet(memoryMatch_IntroSprs[j].no[i], 0, 0x140C);
                } else {
                    SprAttrSet(memoryMatch_IntroSprs[j].no[i], 0, 0x140D);
                }
                SprPosSet(memoryMatch_IntroSprs[j].no[i], 0, memoryMatch_IntroSprX[j].x[i], memoryMatch_IntroSprY[j].y[i]);
                HuSprAnmModeSet(memoryMatch_IntroSprs[j].no[i], 0, 0);
                SprPrioSet(memoryMatch_IntroSprs[j].no[i], 0, i - 16);
            }
        }
    } else {
    if (time == 0x46) {
        GMesCreate(0);
    }
    if (time < 0x5A) {
        rate = (f32) time / 90.0;
        CZoom = (rate * -7.5 + 78.32) * 20.0;
    }
    if (time < 0x28) {
        rate = (f32) time / 40.0;
        memoryMatch_IntroSprX[0].x[0] = 160.0 - rate * 320.0;
        memoryMatch_IntroSprX[1].x[0] = rate * 320.0 + 140.0;
        memoryMatch_IntroSprY[0].y[0] = 120.0 - rate * 120.0;
        memoryMatch_IntroSprY[1].y[0] = 100.0 - rate * 120.0;
        for (i = 0; i < 2; i++) {
            SprPosSet(memoryMatch_IntroSprs[i].no[0], 0, memoryMatch_IntroSprX[i].x[0], memoryMatch_IntroSprY[i].y[0]);
        }
        memoryMatch_IntroSprX[0].x[2] = 180.0 - rate * 320.0;
        memoryMatch_IntroSprX[1].x[2] = rate * 320.0 + 160.0;
        memoryMatch_IntroSprY[0].y[2] = rate * 120.0 + 140.0;
        memoryMatch_IntroSprY[1].y[2] = rate * 120.0 + 120.0;
        for (i = 0; i < 2; i++) {
            SprPosSet(memoryMatch_IntroSprs[i].no[2], 0, memoryMatch_IntroSprX[i].x[2], memoryMatch_IntroSprY[i].y[2]);
        }
        if (time == 0x27) {
            PlayMusic(0x1A);
        }
    }
    if (time < 0x78) {
        rate = (f32) time / 120.0;
        memoryMatch_IntroSprX[0].x[1] = 140.0 - rate * 320.0;
        memoryMatch_IntroSprX[1].x[1] = rate * 320.0 + 160.0;
        memoryMatch_IntroSprY[0].y[1] = 100.0 - rate * 120.0;
        memoryMatch_IntroSprY[1].y[1] = 120.0 - rate * 120.0;
        for (i = 0; i < 2; i++) {
            SprPosSet(memoryMatch_IntroSprs[i].no[1], 0, memoryMatch_IntroSprX[i].x[1], memoryMatch_IntroSprY[i].y[1]);
        }
        memoryMatch_IntroSprX[0].x[3] = 160.0 - rate * 320.0;
        memoryMatch_IntroSprX[1].x[3] = rate * 320.0 + 180.0;
        memoryMatch_IntroSprY[0].y[3] = rate * 120.0 + 120.0;
        memoryMatch_IntroSprY[1].y[3] = rate * 120.0 + 140.0;
        for (i = 0; i < 2; i++) {
            SprPosSet(memoryMatch_IntroSprs[i].no[3], 0, memoryMatch_IntroSprX[i].x[3], memoryMatch_IntroSprY[i].y[3]);
        }
    } else if (time == 0x78) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 2; j++) {
                HuSprGrpMemberKill(memoryMatch_IntroSprs[j].no[i], 0, 1);
            }
        }
        if (WipeStatGet() == 0) {
            obj->func_ptr = memoryMatch_StartWait;
            memoryMatch_GameTimer = 0;
            return;
        }
    }
    }
    memoryMatch_GameTimer++;
}

// Waits until the start text is gone, then starts the game.
void memoryMatch_StartWait(omObjData* obj) {
    memoryMatch_StarMain();
    memoryMatch_ExitCheck(obj);
    if (GMesStatAllGet() == 0) {
        memoryMatch_GameTimer = 0;
        memoryMatch_GameState = 1;
        obj->func_ptr = &memoryMatch_GameMain;
        memoryMatch_TimerStart();
        memoryMatch_MusicVolume = HuSndMusTempoGet();
        mgPlayStat = 1;
    }
}

// Runs the game until all pairs are found or the time is up.
void memoryMatch_GameMain(omObjData* obj) {
    memoryMatch_EffectMain();
    memoryMatch_StarMain();
    memoryMatch_SoundQueueMain();
    memoryMatch_ExitCheck(obj);

    if (memoryMatch_TimerMain() == 0) {
        memoryMatch_IsTimeUp = 1;
    }

    if (memoryMatch_PanelsLeft < 2) {
        if (memoryMatch_EndTimer++ >= 0x1F) {
            memoryMatch_GameState = 2;
            mgPlayStat = 0;
            memoryMatch_GameTimer = 0;
            if (memoryMatch_IsIsland == 0) {
                obj->func_ptr = &memoryMatch_EndMain;
            } else {
                obj->func_ptr = &memoryMatch_IslandEndMain;
            }
            GMesTimerEnd();
            MgSeStopAll();
            HuAudSeqFadeOut(0x28);
            return;
        }
    } else if ((memoryMatch_IsTimeUp != 0) && memoryMatch_PlayerIsStill(MgPlayerObjs[0]) != 0) {
        memoryMatch_GameState = 2;
        mgPlayStat = 0;
        memoryMatch_GameTimer = 0;
        if (memoryMatch_IsIsland == 0) {
            obj->func_ptr = &memoryMatch_EndMain;
        } else {
            obj->func_ptr = &memoryMatch_IslandEndMain;
        }

        MgSeStopAll();
        HuAudSeqFadeOut(0x28);
    }
}

// Leaves after the fade.
void memoryMatch_FadeWait(omObjData* obj) {
    if (WipeStatGet() == 0) {
        obj->func_ptr = &memoryMatch_GameExit;
    }
}

// Stops the sound and leaves.
void memoryMatch_GameExit(void) {
    gCameraList->fov = 45.0f;
    osViBlack(NULL);
    HuAudSeqStop();
    memoryMatch_StarFree();
    memoryMatch_StageFree();
    omOvlReturnEx(1);
}

// The end: text, music, camera and fade.
void memoryMatch_EndMain(omObjData *obj) {
    s16 winVoices[6] = { 0x451, 0x452, 0x453, 0x454, 0x455, 0x456 };
    s16 loseVoices[6] = { 0x44A, 0x44B, 0x44C, 0x44D, 0x44E, 0x44F };
    f32 rate;
    s16 done;

    memoryMatch_ExitCheck(obj);
    if (memoryMatch_IsCameraMoving != 0) {
        if (memoryMatch_PanelsLeft >= 8) {
            rate = (f32) memoryMatch_CameraTimer / 45.0;
        } else {
            rate = (f32) memoryMatch_CameraTimer / 30.0;
        }
        if (rate > 1.0) {
            rate = 1.0f;
            memoryMatch_IsCameraMoving = 0;
        }
        memoryMatch_CameraMove(rate);
        memoryMatch_IsFlyerHidden = 1;
        memoryMatch_CameraTimer++;
    }
    switch (memoryMatch_EndStep) {
    case 0:
        memoryMatch_EndStepTimer++;
        if (memoryMatch_PanelsLeft < 2) {
            if (memoryMatch_EndStepTimer >= 15) {
                GMesCreate(2);
                memoryMatch_EndStepTimer = 0;
                memoryMatch_EndStep = 1;
            }
        } else {
            GMesCreate(0x10);
            memoryMatch_EndStepTimer = 0;
            memoryMatch_EndStep = 1;
        }
        break;
    case 1:
        memoryMatch_EndStepTimer++;
        if (memoryMatch_PanelsLeft < 2) {
            done = memoryMatch_EndStepTimer > 20;
        } else {
            done = memoryMatch_EndStepTimer >= 18;
        }
        if (done) {
            if (memoryMatch_PanelsLeft < 2) {
                PlayMusic(0x33);
            } else if (memoryMatch_PanelsLeft < 8) {
                PlayMusic(0x33);
            } else {
                PlayMusic(0x34);
                memoryMatch_GameState = 5;
            }
            memoryMatch_IsCameraMoving = 1;
            if (memoryMatch_PanelsLeft < 2) {
                GwPlayer[memoryMatch_PlayerNo].coins_mg += 2;
            }
            memoryMatch_EndStepTimer = 0;
            memoryMatch_EndStep = 2;
        }
        break;
    case 2:
        memoryMatch_EndStepTimer++;
        if (memoryMatch_PanelsLeft < 2) {
            done = memoryMatch_EndStepTimer > 1;
        } else {
            done = (memoryMatch_PanelsLeft < 8) ? (memoryMatch_EndStepTimer >= 16) : (memoryMatch_EndStepTimer >= 18);
        }
        if (done) {
            if (memoryMatch_PanelsLeft >= 8) {
                PlaySound(loseVoices[memoryMatch_Character]);
            }
            memoryMatch_GameState = 5;
            memoryMatch_EndStepTimer = 0;
            if (memoryMatch_PanelsLeft < 2) {
                memoryMatch_EndStep = 3;
            } else {
                memoryMatch_EndStep = 4;
            }
        }
        break;
    case 3:
        memoryMatch_EndStepTimer++;
        if (memoryMatch_EndStepTimer >= 31) {
            if (memoryMatch_PanelsLeft < 2) {
                PlaySound(winVoices[memoryMatch_Character]);
            }
            memoryMatch_EndStepTimer = 0;
            memoryMatch_EndStep = 4;
        }
        break;
    case 4:
        memoryMatch_EndStepTimer++;
        if (memoryMatch_PanelsLeft < 2) {
            done = memoryMatch_EndStepTimer > 56;
        } else {
            done = (memoryMatch_PanelsLeft < 8) ? (memoryMatch_EndStepTimer >= 75) : (memoryMatch_EndStepTimer >= 72);
        }
        if (done) {
            if (GMesWait() != 1) {
                InitFadeOut(0, 0x14);
                HuAudSeqFadeOut(0x28);
                obj->func_ptr = memoryMatch_FadeWait;
                memoryMatch_EndStepTimer = 0;
                memoryMatch_EndStep = 5;
            }
        }
        break;
    }
    memoryMatch_StarMain();
}

// The end in the Minigame Island.
void memoryMatch_IslandEndMain(omObjData* obj) {
    memoryMatch_ExitCheck(obj);
    memoryMatch_StarMain();
    switch (memoryMatch_IslandEndStep) {
    case 0:
        GMesCreate(2);
        if (memoryMatch_PanelsLeft < 2) {
            GwPlayer[memoryMatch_PlayerNo].coins_mg += 2;
        }
        memoryMatch_IslandEndStep++;
        break;
    case 1:
        if (GMesStatAllGet() != 2) {
            return;
        }
        memoryMatch_IslandEndStep++;
        break;
    default:
        if (GMesWait() == 0) {
            InitFadeOut(0, 20);
            HuAudFXAllFadeOut(40);
            obj->func_ptr = &memoryMatch_FadeWait;
            memoryMatch_IslandEndStep++;
            break;
        }
        break;
    }
}

// Leaves early when the system asks for it.
void memoryMatch_ExitCheck(omObjData* obj) {
    if (omSysExitReq == 1) {
        obj->func_ptr = &memoryMatch_FadeWait;
    }
}

// The step from one angle to another, at most speed degrees.
f32 memoryMatch_AngleStep(f32 target, f32 current, f32 speed) {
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

// Returns a random number below the limit, or any number for 0.
u16 memoryMatch_RandGet(u16 limit) {
    memoryMatch_RandSeed *= 0x19971204;
    memoryMatch_RandSeed = (memoryMatch_RandSeed + 0x19760831) >> 0x10;
    if (limit == 0) {
        return memoryMatch_RandSeed;
    } else {
        return (memoryMatch_RandSeed % limit);
    }
}

// Changes the seed of the random numbers.
void memoryMatch_RandSeedSet(u16 value) {
    memoryMatch_RandSeed *= value;
    memoryMatch_RandSeed += value;
}

// Returns the angle of a direction, from 0 to 360.
f32 memoryMatch_AngleGet(f32 x, f32 z) {
    f32 angle = atan2df(x, z);

    if (360.0 < angle) {
        angle -= 360.0;
    } else {
        if (angle < 0.0) {
            angle += 360.0;
        }
    }
    return angle;
}

// Sets the camera.
void memoryMatch_CameraInit(void) {
    CRot.x = -41.39f;
    CRot.y = 0.0f;
    CRot.z = 0;
    Center.x = -5.0f;
    Center.y = -30.0f;
    Center.z = 0;
    CZoom = 1556.0f;
}

// Moves the camera to the player.
void memoryMatch_CameraMove(f32 rate) {
    omObjData* player;

    if (rate == 0.0) {
        player = MgPlayerObjs[0];
        memoryMatch_CameraStart.x = Center.x;
        memoryMatch_CameraStart.y = Center.y;
        memoryMatch_CameraStart.z = Center.z;
        memoryMatch_CameraGoal.x = player->trans.x;
        memoryMatch_CameraGoal.y = player->trans.y;
        memoryMatch_CameraGoal.z = player->trans.z;
        return;
    }

    Center.x = memoryMatch_CameraStart.x + (rate * (memoryMatch_CameraGoal.x - memoryMatch_CameraStart.x));
    Center.y = memoryMatch_CameraStart.y + (rate * (memoryMatch_CameraGoal.y - memoryMatch_CameraStart.y));
    Center.z = memoryMatch_CameraStart.z + (rate * (memoryMatch_CameraGoal.z - memoryMatch_CameraStart.z));
    CZoom = 1416.3999999999999 - (rate * 840.0);
}

// Clears the list of sounds that wait.
void memoryMatch_SoundQueueInit(void) {
    s16 i;

    for (i = 0; i < 10; i++) {
        memoryMatch_SoundQueue[i][0] = -1;
        memoryMatch_SoundQueue[i][1] = -1;
    }
}

// Plays a sound after some frames.
void memoryMatch_SoundQueueAdd(s16 soundNo, s16 wait) {
    s16 i;
    for (i = 0; i < 0x0A; i++) {
        if (memoryMatch_SoundQueue[i][0] == -1) {
            memoryMatch_SoundQueue[i][0] = soundNo;
            memoryMatch_SoundQueue[i][1] = wait;
            return;
        }
    }
}

// Plays the sounds whose time has come.
void memoryMatch_SoundQueueMain(void) {
    s16 i;

    for (i = 0; i < 10; i++) {
        if (memoryMatch_SoundQueue[i][0] != -1) {
            memoryMatch_SoundQueue[i][1] -= 1;
            if (memoryMatch_SoundQueue[i][1] <= 0) {
                PlaySound(memoryMatch_SoundQueue[i][0]);
                memoryMatch_SoundQueue[i][0] = -1;
                memoryMatch_SoundQueue[i][1] = -1;
            }
        }
    }
}

// Adds the floor, the stage and the nine panels.
void memoryMatch_StageCreate(void) {
    omObjData* obj;
    Vec3f pos = {0.0f, 0.0f, 0.0f};
    Vec2f size;
    u16 i;

    size.x = 0;
    size.y = 0;

    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(0, 1, 0, -1, *memoryMatch_FloorInit);
    memoryMatch_StageObj = omAddObj(1, 3, 0, -1, *memoryMatch_LightUpMain);

    obj = memoryMatch_StageObj;
    obj->model[0] = LoadFormFile(0x120000, 0x99);
    obj->model[1] = LoadFormFile(0x12000A, 0xB9);
    obj->model[2] = LoadFormFile(0x12000B, 0xB9);

    pos.x = -540.0f;
    pos.y = 0.0f;
    pos.z = -280.0f;
    size.x = 160.0f;
    size.y = 200.0f;

    memoryMatch_PillarAdd(&pos, &size);
    for (i = 0; i < 9; i++) {
        obj = memoryMatch_PanelObjs[i] = omAddObj(0, 1, 0, -1, *memoryMatch_PanelInit);
        obj->work[0] = i;
        obj->work[1] = memoryMatch_PanelPictures[i];
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        memoryMatch_PanelsLeft++;
    }

    memoryMatch_OpenNum = 0;
    memoryMatch_OpenPanels[0] = -1;
    memoryMatch_OpenPanels[1] = -1;
    memoryMatch_OpenPictures[0] = 0;
    memoryMatch_OpenPictures[1] = 0;
    memoryMatch_PanelShuffle();
    SetFadeInTypeAndTime(0, 0x10);
}

// Lets the dark stage become bright at the start.
void memoryMatch_LightUpMain(StageObjView *arg0) {
    f32 x;

    if (memoryMatch_IsLightUpNew == 1) {
        memoryMatch_DarkAnim[0] = memoryMatch_AnimLoad(0x120011);
        memoryMatch_DarkSpr = SprCreate(1, 0);
        SprAttrReset(memoryMatch_DarkSpr, 0, -1);
        SprScaleSet(memoryMatch_DarkSpr, 0, 160.0f, 120.0f);
        SprAnimSet(memoryMatch_DarkSpr, 0, memoryMatch_DarkAnim[0], 0);
        SprAttrSet(memoryMatch_DarkSpr, 0, 0x140C);
        SprPosSet(memoryMatch_DarkSpr, 0, 0xA0, 0x78);
        HuSprAlphaSet(memoryMatch_DarkSpr, 0, 0xB4);
        memoryMatch_IsLightUpNew = 0;
        memoryMatch_LightUpTimer = 0;
        return;
    }
    if (memoryMatch_LightUpTimer < 0x2D) {
        x = 1.0 - (f32) ((f32) memoryMatch_LightUpTimer / 45.0);
        HuSprAlphaSet(memoryMatch_DarkSpr, 0, x * 180.0);
        memoryMatch_LightUpTimer++;
    } else {
        if (memoryMatch_LightUpTimer == 0x2D) {
            SprAttrSet(memoryMatch_DarkSpr, 0, 0x8000);
            arg0->func = 0;
            memoryMatch_LightUpTimer++;
        }
    }
}

// Does nothing.
void memoryMatch_StageFree(void) {
}

// Mixes the places of the panels.
void memoryMatch_PanelShuffle(void) {
    Vec3f pos;
    s16 no1;
    s16 no2;
    u16 num = memoryMatch_RandGet(512);
    u16 i;

    for (i = 0; i < num; i++) {
        no1 = memoryMatch_RandGet(NUM_OF_TILES);

        if (no1 >= NUM_OF_TILES) {
            no1 = 0;
        }

        if (memoryMatch_RandGet(0) & 1) {
            no2 = no1 + 1;
        } else {
            no2 = no1 - 1;
        }

        if (no2 >= NUM_OF_TILES) {
            no2 = 0;
        } else if (no2 < 0) {
            no2 = 8;
        }

        pos.x = memoryMatch_PanelPos[no2].x;
        pos.y = memoryMatch_PanelPos[no2].y;
        pos.z = memoryMatch_PanelPos[no2].z;
        memoryMatch_PanelPos[no2].x = memoryMatch_PanelPos[no1].x;
        memoryMatch_PanelPos[no2].y = memoryMatch_PanelPos[no1].y;
        memoryMatch_PanelPos[no2].z = memoryMatch_PanelPos[no1].z;
        memoryMatch_PanelPos[no1].x = pos.x;
        memoryMatch_PanelPos[no1].y = pos.y;
        memoryMatch_PanelPos[no1].z = pos.z;
    }
}

// Turns a panel over and returns its picture, or -1.
s32 memoryMatch_PanelOpen(s16 no) {
    u16 i;

    if (no >= 9) {
        return -1;
    }
    if (no < 0) {
        return -1;
    }
    for (i = 0; i < 9; i++) {
        if (memoryMatch_PanelObjs[i]->work[2] == 2) {
            return -1;
        }
        if (memoryMatch_PanelObjs[i]->work[2] == 3) {
            return -1;
        }
        if (memoryMatch_PanelObjs[i]->work[2] == 4) {
            return -1;
        }
    }
    if (memoryMatch_PanelObjs[no]->work[2] == 0) {
        memoryMatch_PanelObjs[no]->work[2] = 2;
        memoryMatch_OpenPanels[memoryMatch_OpenNum] = no;
        memoryMatch_OpenPictures[memoryMatch_OpenNum] = memoryMatch_PanelObjs[no]->work[1];
        memoryMatch_OpenNum++;
        PlaySound(0x1C2);
        if (memoryMatch_OpenNum == 2) {
            if (memoryMatch_OpenPictures[0] == memoryMatch_OpenPictures[1]) {
                memoryMatch_PairCoinAdd(memoryMatch_OpenPictures[0]);
                memoryMatch_PanelsLeft -= 2;
            }
        }
    }
    if ((memoryMatch_PanelObjs[no]->work[1] == 5) && (memoryMatch_PanelObjs[no]->work[2] == 1)) {
        return -1;
    }
    return memoryMatch_PanelObjs[no]->work[1];
}

// Turns the panels back when they do not match and the player has left them.
void memoryMatch_PanelCloseCheck(void) {
    omObjData *obj;

    if (memoryMatch_PlayerWorkPanels[MgPlayerObjs[0]->work[0]].panelNo == -1) {
        if ((memoryMatch_OpenNum >= 2) && (memoryMatch_OpenPictures[0] != memoryMatch_OpenPictures[1])) {
            if ((memoryMatch_PanelObjs[memoryMatch_OpenPanels[0]]->work[2] == 1) && (memoryMatch_PanelObjs[memoryMatch_OpenPanels[1]]->work[2] == 1)) {
                if (memoryMatch_PanelObjs[memoryMatch_OpenPanels[0]]->work[1] == 5 || memoryMatch_PanelObjs[memoryMatch_OpenPanels[1]]->work[1] == 5) {
                    memoryMatch_PanelObjs[memoryMatch_OpenPanels[0]]->work[2] = 3;
                    memoryMatch_PanelObjs[memoryMatch_OpenPanels[1]]->work[2] = 3;
                } else {
                    memoryMatch_PanelObjs[memoryMatch_OpenPanels[0]]->work[2] = 3;
                    memoryMatch_PanelObjs[memoryMatch_OpenPanels[1]]->work[2] = 3;
                }
                memoryMatch_OpenNum = 0;
                memoryMatch_OpenPanels[0] = memoryMatch_OpenPanels[1] = -1;
                memoryMatch_OpenPictures[0] = memoryMatch_OpenPictures[1] = 0;
                return;
            }
        }
        if (memoryMatch_OpenNum == 1) {
            obj = memoryMatch_PanelObjs[memoryMatch_OpenPanels[0]];
            if (obj->work[1] == 5 && obj->work[2] == 1) {
                obj->work[2] = 3;
                memoryMatch_OpenNum = 0;
                memoryMatch_OpenPanels[0] = -1;
                memoryMatch_OpenPictures[0] = 0;
            }
        }
    }
}

// Loads a panel. The last four share the models of the first four.
void memoryMatch_PanelInit(omObjData *obj) {
    u16 no;

    no = obj->work[0];
    obj->func_ptr = memoryMatch_PanelMain;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    switch (no) {
    case 0:
        obj->model[0] = LoadFormFile(0x120001, 0xB9);
        break;
    case 1:
        obj->model[0] = LoadFormFile(0x120002, 0xB9);
        break;
    case 2:
        obj->model[0] = LoadFormFile(0x120003, 0xB9);
        break;
    case 3:
        obj->model[0] = LoadFormFile(0x120004, 0xB9);
        break;
    case 4:
        obj->model[0] = LoadFormFile(0x120005, 0xB9);
        break;
    }
    switch (no) {
    case 5:
        obj->model[0] = Hu3DModelLink(memoryMatch_PanelObjs[0]->model[0]);
        break;
    case 6:
        obj->model[0] = Hu3DModelLink(memoryMatch_PanelObjs[1]->model[0]);
        break;
    case 7:
        obj->model[0] = Hu3DModelLink(memoryMatch_PanelObjs[2]->model[0]);
        break;
    case 8:
        obj->model[0] = Hu3DModelLink(memoryMatch_PanelObjs[3]->model[0]);
        break;
    }
    obj->trans.x = memoryMatch_PanelPos[no].x * memoryMatch_PanelDist.x;
    obj->trans.y = memoryMatch_PanelPos[no].y * memoryMatch_PanelDist.y;
    obj->trans.z = memoryMatch_PanelPos[no].z * memoryMatch_PanelDist.z;
    HmfModelData[obj->model[0]].motionSpeed = 0.0f;
    obj->work[2] = 0;
    obj->work[3] = 0;
}

// Turns a panel over or back, and checks the pair.
void memoryMatch_PanelMain(omObjData *obj) {
    f32 rotX;

    switch (obj->work[2]) {
    case 2:
        rotX = obj->rot.x;
        if (rotX < 180.0f) {
            obj->rot.x = rotX + 20.0f;
        }
        if ((obj->rot.x >= 180.0f) && (obj->rot.x = 180.0f, obj->work[2] = 1, (memoryMatch_OpenNum < 2) == 0)) {
            if (memoryMatch_OpenPictures[0] == memoryMatch_OpenPictures[1]) {
                memoryMatch_PanelObjs[memoryMatch_OpenPanels[0]]->work[2] = 5;
                memoryMatch_PanelObjs[memoryMatch_OpenPanels[1]]->work[2] = 5;
                memoryMatch_PairCoinStart(memoryMatch_PanelObjs[memoryMatch_OpenPanels[0]], memoryMatch_PanelObjs[memoryMatch_OpenPanels[1]]);
                memoryMatch_SoundQueueAdd(0x1C4, 9);
    memoryMatch_OpenPanels[0] = memoryMatch_OpenPanels[1] = -1;
memoryMatch_OpenPictures[0] = memoryMatch_OpenPictures[1] = 0;
memoryMatch_OpenNum = 0;
                return;
            }
            if (memoryMatch_OpenPictures[1] != 5) {
                memoryMatch_SoundQueueAdd(0x1C7, 9);
                return;
            }
        } else {
            default:
            case 0:
            case 1:
            case 5:
                return;
        }
        break;
    case 3:
        if (obj->rot.x < 360.0f) {
            obj->rot.x += 20.0f;
        }
        if (obj->rot.x >= 360.0f) {
            obj->rot.x = 0.0f;
            obj->work[2] = 0;
        }
        break;
    case 4:
        if (obj->rot.x < 360.0f) {
            obj->rot.x += 5.0f;
        }
        if (obj->rot.x >= 360.0f) {
            obj->rot.x = 0.0f;
            obj->work[2] = 0;
        }
        break;
    }
}

// Two coins for a pair.
void memoryMatch_PairCoinAdd(s16 picture) {
    switch (picture) {
    case 1:
        GwPlayer[memoryMatch_PlayerNo].coins_mg += 2;
        break;
    case 2:
        GwPlayer[memoryMatch_PlayerNo].coins_mg += 2;
        break;
    case 3:
        GwPlayer[memoryMatch_PlayerNo].coins_mg += 2;
        break;
    case 4:
        GwPlayer[memoryMatch_PlayerNo].coins_mg += 2;
        break;
    }
}

// Clears the round places that push the player out.
void memoryMatch_PillarInit(void) {
    Pillar* pillar = memoryMatch_Pillars;
    u16 i = 0;

    for (i = 0; i < 8; i++) {
        pillar->isActive = 0;
        pillar->unk_02 = 0;
        pillar->radius = 0;
        pillar->height = 0;
        pillar->x = pillar->y = pillar->z = 0;
        pillar++;
    }
}

// Pushes the player out of the round places.
void memoryMatch_PillarPushOut(omObjData *obj) {
    f32 angle;
    f32 x;
    f32 z;
    f32 y;
    u16 i;
    Pillar *pillar;

    pillar = memoryMatch_Pillars;
    for (i = 0; i < 8; i++) {
        if (pillar->isActive != 0) {
            x = obj->trans.x - pillar->x;
            y = obj->trans.y - pillar->y;
            z = obj->trans.z - pillar->z;
            if (((x * x) + (z * z)) < (pillar->radius * pillar->radius)) {
                if (y < *(f32 *) &pillar->height) {
                    angle = memoryMatch_AngleGet(x, z);
                    obj->trans.x = (sindf(angle) * pillar->radius) + pillar->x;
                    obj->trans.z = (cosdf(angle) * pillar->radius) + pillar->z;
                    return;
                }
            }
        }
        pillar++;
    }
}

// Adds a round place that pushes the player out.
s16 memoryMatch_PillarAdd(Vec3f *pos, PillarSize *size) {
    Pillar *pillar;
    u16 i;

    pillar = memoryMatch_Pillars;
    for (i = 0; i < 8; i++, pillar++) {
        if (pillar->isActive == 0) {
            pillar->isActive = 1;
            pillar->x = pos->x;
            pillar->y = pos->y;
            pillar->z = pos->z;
            pillar->radius = size->radius;
            *(f32 *) &pillar->height = size->height;
            return i;
        }
    }
    return -1;
}

// Loads a sprite animation.
u16 memoryMatch_AnimLoad(u32 file) {
    void* fsData;
    s16 anim;

    fsData = DataRead(file);
    anim = SprAnimRead(fsData);
    DataClose(fsData);
    return anim;
}

// Loads the pictures and gets sprites for effects.
void memoryMatch_EffectInit(void) {
    Effect* effect;
    u16 i;

    memoryMatch_Anims.star = memoryMatch_AnimLoad(0x12000F);
    memoryMatch_Anims.unk_02 = memoryMatch_AnimLoad(0x75);
    memoryMatch_Anims.unk_04 = memoryMatch_AnimLoad(0x120013);
    memoryMatch_Anims.unk_06 = memoryMatch_AnimLoad(0x120014);
    memoryMatch_Anims.unk_08 = memoryMatch_AnimLoad(0x120015);
    memoryMatch_Anims.unk_0A = memoryMatch_AnimLoad(0x120016);
    effect = &memoryMatch_Effects[0];
    for (i = 0; i < 0x10; i++) {
        effect->sprNo = SprCreate(1, 0);
        SprAttrReset(effect->sprNo, 0, -1);
        SprAttrSet(effect->sprNo, 0, 0x8000);
        HuSprAnmModeSet(effect->sprNo, 0, 0);
        effect->isActive = 0;
        effect->unk_02 = 0;
        effect->unk_06 = 0;
        effect->x = 0;
        effect->y = 0;
        effect->unk_10 = effect->unk_12 = effect->unk_14 = effect->unk_16 = 0;
        effect->unk_18 = effect->unk_1A = effect->unk_1C = effect->unk_1E = 0;
        effect++;
    }
}

// Places the effects. Nothing in the game starts one.
void memoryMatch_EffectMain(void) {
    s32 i;
    Effect *effect;

    effect = memoryMatch_Effects;
    i = 0;
    do {
        if ((effect->unk_02 != 0) && (effect->isActive != 0)) {
            SprPosSet(effect->sprNo, 0, *(f32 *) &effect->x, *(f32 *) &effect->y);
        }
        i++;
        effect++;
    } while ((u32) (i & 0xFFFF) < 0x10);
}

// Shows the timer with 45 seconds.
void memoryMatch_TimerStart(void) {
    GMesCreate(8, 0x2D, 0xA0, 0x20);
    memoryMatch_GameTimer = 0;
}

// Counts the time down; returns 0 when it is over.
u16 memoryMatch_TimerMain(void) {
    u16 second;

    second = 0x2D - (memoryMatch_GameTimer / 30);
    GMesTimerValueSet(second);
    if (memoryMatch_GameState == 1) {
        if (memoryMatch_IsTimeUp == 0) {
            memoryMatch_GameTimer++;
        }
    }
    if (second == 0) {
        if (memoryMatch_IsTimeUp == 0) {
            GMesTimerEnd();
        }
        return 0;
    }
    return 1;
}

// Loads the stars for the dizzy player.
void memoryMatch_StarInit(void) {
    Star *star;
    s32 i;

    star = memoryMatch_Stars;
    i = 0;
    do {
        star->sprModel = memoryMatch_SprModelLoad(0x12000F, 0x289, 8);
        if (star->sprModel >= 0) {
            star->model = HmfSprData[star->sprModel].model;
            Hu3DModelAttrChange(star->model, 4, 4);
            HmfSprFrameSet(star->sprModel, 0);
            star++;
        }
        i++;
    } while ((u32) (i & 0xFFFF) < 0x10);
}

// Turns the stars around the head of the player.
void memoryMatch_StarMain(void) {
    Star *star;
    f32 rate;
    u16 i;

    for (i = 0; i < 16; i++) {
        star = &memoryMatch_Stars[i];
        if (memoryMatch_GameState != 1) {
            Hu3DModelAttrChange(star->model, 4, 4);
        }
        switch (star->kind) {
        case 1:
            rate = star->time / 8.0f;
            star->x += cosdf(star->angle) * star->timer;
            star->y += (f32) (sindf(rate * 90.0f) * 1.5 * 20.0);
            star->z += sindf(star->angle) * star->timer;
            Hu3DModelPosSet(star->model, star->x, star->y, star->z);
            Hu3DModelScaleSet(star->model, 2.0f, 2.0f, 2.0f);
            if (rate > 0.5) {
                HmfSprAlphaSet(star->sprModel, 0xFF);
            } else {
                HmfSprAlphaSet(star->sprModel, 128.0f - (rate * 128.0f));
            }
            if (star->time-- <= 0) {
                Hu3DModelAttrChange(star->model, 4, 4);
                star->angle = star->timer = star->time = star->kind = star->unk_12 = star->unk_14 = 0;
            }
            break;
        case 2:
            star->angle += 20;
            if (star->angle >= 360) {
                star->angle -= 360;
            }
            rate = star->angle;
            Hu3DModelPosSet(star->model, (star->x + (cosdf(rate) * 40.0 * 1.5)), star->y, star->z + (sindf(rate) * 40.0 * 1.5));
            Hu3DModelScaleSet(star->model, 2.0f, 2.0f, 2.0f);
            HmfSprAlphaSet(star->sprModel, 0xFF);
            if (star->timer-- <= 0) {
                Hu3DModelAttrChange(star->model, 4, 4);
                star->angle = star->timer = star->time = star->kind = star->unk_12 = star->unk_14 = 0;
            }
            break;
        }
    }
}

// Does nothing.
void memoryMatch_StarFree(void) {
}

// Loads a sprite as a model.
s16 memoryMatch_SprModelLoad(s32 file, s32 attr, s32 layer) {
    s16 sprModel;

    sprModel = ReadImgPackand(file, attr, layer);
    HmfModelObjAttrSet(HmfSprData[sprModel].model, 0x70000000, 0x70000000);
    return sprModel;
}

// Starts three stars around the head of the player.
void memoryMatch_StarStart(f32 x, f32 y, f32 z) {
    Star *star;
    s32 i;
    u16 angle;

    if (memoryMatch_GameState == 1) {
        angle = memoryMatch_RandGet(0x168);
        star = memoryMatch_Stars;
        i = 0;
        do {
            Hu3DModelAttrChange(star->model, 4, 0);
            angle += 0x78;
            if (angle >= 0x168) {
                angle -= 0x168;
            }
            star->angle = angle;
            star->timer = 0x2D;
            star->kind = 2;
            star->x = x;
            star->y = y;
            star->z = z;
            Hu3DModelPosSet(star->model, x, y, z);
            star++;
            i++;
        } while ((u32) (i & 0xFFFF) < 3);
    }
}

// Adds the player.
void memoryMatch_PlayerAdd(void) {
    omObjData *obj;

    obj = omAddObj(1, 9, 0x3C, -1, memoryMatch_PlayerInit);
    obj->work[0] = MgPlayerNum;
    MgPlayerObjs[MgPlayerNum] = obj;
    MgPlayerNum++;
}

// Returns the height of the ground at a place: panels are 30 high.
f32 memoryMatch_PanelHeightGet(f32 posX, f32 posZ) {
    omObjData *obj;
    f32 dx;
    f32 dz;
    f32 x;
    f32 z;
    f32 rate;
    u16 i;

    for (i = 0; i < 9; i++) {
        obj = memoryMatch_PanelObjs[i];
        x = obj->trans.x;
        z = obj->trans.z;
        dx = fabsf(x - posX);
        dz = fabsf(z - posZ);
        if ((dx < 80.0) && (dz < 80.0)) {
            return 30.0f;
        }
        if ((dx < 90.0) && (dz < 90.0)) {
            if (dx < 80.0) {
                rate = (dz - 80.0) / 10.0;
                return (1.0 - rate) * 30.0;
            }
            rate = (dx - 80.0) / 10.0;
            return (1.0 - rate) * 30.0;
        }
    }
    return 0.0f;
}

// Finds the panel under the player, with the height and the tilt of the shadow.
void memoryMatch_PlayerPanelCheck(omObjData *playerObj) {
    PlayerPanel *work;
    omObjData *obj;
    f32 ox;
    f32 oz;
    f32 dx;
    f32 dz;
    f32 rate;
    f32 tilt;
    u16 i;

    work = &(&memoryMatch_PlayerWorks)[playerObj->work[0]];
    work->height = 0.0f;
    work->panelNo = -1;
    work->tiltX = work->tiltZ = work->tiltHeight = 0.0f;
    if (playerObj->trans.x > 450.0) {
        playerObj->trans.x = 450.0f;
    } else if (playerObj->trans.x < -450.0) {
        // Both arms are the same, but the registers differ without the if. ox has no value yet here.
        if (ox) {
            playerObj->trans.x = -450.0f;
        } else {
            playerObj->trans.x = -450.0f;
        }
    }
    if (playerObj->trans.z > 400.0) {
        playerObj->trans.z = 400.0f;
    } else if (playerObj->trans.z < -400.0) {
        playerObj->trans.z = -400.0f;
    }
    for (i = 0; i < 9; i++) {
        obj = memoryMatch_PanelObjs[i];
        ox = obj->trans.x;
        oz = obj->trans.z;
        dx = fabsf(ox - playerObj->trans.x);
        dz = fabsf(oz - playerObj->trans.z);
        if (dx < 120.0 && dz < 120.0) {
            if (dx < dz) {
                rate = (dz - 80.0) / 40.0;
                if (oz < playerObj->trans.z) {
                    tilt = fabs(rate - 0.5);
                } else {
                    tilt = -fabs(rate - 0.5);
                }
                work->tiltX = tilt * 70.0f;
                work->tiltHeight = (1.0 - rate) * 36.0;
            } else {
                rate = (dx - 80.0) / 40.0;
                if (ox < playerObj->trans.x) {
                    tilt = -fabs(rate - 0.5);
                } else {
                    tilt = fabs(rate - 0.5);
                }
                work->tiltZ = tilt * 70.0f;
                work->tiltHeight = (1.0 - rate) * 33.0;
            }
        }
        if (dx < 120.0 && dz < 120.0) {
            // Both arms are the same, but the registers differ without the if.
            if (dx) {
                work->panelNo = i;
            } else {
                work->panelNo = i;
            }
        }
        if (dx < 80.0 && dz < 80.0) {
            work->height = 30.0f;
            work->tiltHeight = 30.0f;
            work->tiltX = work->tiltZ = 0.0f;
            return;
        }
        if (dx < 90.0 && dz < 90.0) {
            if (dx < 80.0) {
                rate = (dz - 80.0) / 10.0;
                work->height = (1.0 - rate) * 30.0;
                return;
            }
            rate = (dx - 80.0) / 10.0;
            work->height = (1.0 - rate) * 30.0;
            return;
        }
    }
}

// Returns 1 when the player stands still on the ground.
s16 memoryMatch_PlayerIsStill(omObjData *obj) {
    PlayerAction *playerWork;
    PlayerPanel *work;
    HmfModel *model;

    playerWork = obj->data;
    work = &(&memoryMatch_PlayerWorks)[obj->work[0]];
    model = &HmfModelData[obj->model[0]];
    if ((playerWork->actionFlags == 0x20) || (model->nextMotionNo != -1) || (work->height != obj->trans.y)) {
        return 0;
    }
    return 1;
}
