// Desert Dash, a race for two teams of two: both players of a team stand on one pair of long skis and have to push the stick in the same direction at
// the same time.
// On the way there are crushers that fall on the track. The winners get 10 coins and the losers pay 10.
#include "common.h"
#include "DesertDash.h"

extern omObjData *desertDash_ViewObj;
extern s16 D_800FC3B2_DesertDash;
extern s32 D_800FC308_DesertDash[4];
extern u16 MgObjNum;
extern omObjData *desertDash_GameObj;
extern omObjData *MgFloorObjs[];
extern s32 desertDash_PlayerPlaces[4]; // team * 2 + place on the skis
extern s16 desertDash_CameraTimes[4];
extern s16 desertDash_CameraTimers[4];
extern f32 desertDash_CameraStartZoom[4];
extern Vec desertDash_CameraStartPos[4];
extern Vec desertDash_CameraStartRot[4];
extern f32 desertDash_CameraGoalZoom[4];
extern Vec desertDash_CameraGoalPos[4];
extern Vec desertDash_CameraGoalRot[4];

void omOutViewMulti(omObjData *object);
void omCameraInitMulti(s32 count);
void desertDash_GameInit(omObjData *obj);
void desertDash_TeamInit(omObjData *obj);
void desertDash_Player0Init(omObjData *obj);
void desertDash_Player1Init(omObjData *obj);
void desertDash_Player2Init(omObjData *obj);
void desertDash_Player3Init(omObjData *obj);

// 0: camera flight, 1: split of the screen, 2: start, 3: race, 4: time is up, 5: goal, 6: camera to the winners, 7: wait, 8: end
s32 desertDash_GameStep = 0;
s32 desertDash_CrusherNum = 1;
s32 desertDash_StepTimer = 0;
s32 desertDash_CameraMoveNo = 1;
s32 D_800FC010_DesertDash = 0;
s32 desertDash_ResultTime = 210;
s32 desertDash_TimeLeft = 9000;
s32 desertDash_IsSkipped = 0;
u8 desertDash_GoalFlags = 0; // one bit for each team that has reached the goal

// Sets up two cameras, one for each team, adds the objects and gives every player a place on the skis.
void desertDash_OvlEntry(void) {
    s16 i;
    s16 j;
    s32 slot;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(0x20);
    omInitObjMan(50, 0);
    omSysObjInit();
    desertDash_ViewObj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    omSetStatBit(desertDash_ViewObj, 0x20 | 0x80);
    desertDash_ViewObj->work[0] = 2;
    omCameraInitMulti(2);
    omCameraViewAddMulti(2);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    ScissorSet(1, 320.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 960.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 8000.0f);
    Hu3DCamSetPerspective(1, 45.0f, 80.0f, 8000.0f);
    D_800FC3B0_DesertDash = 0;
    D_800FC3B2_DesertDash = 3600;
    mgPlayStat = 1;
    desertDash_IsIsland = _CheckFlag(FLAG_ISLAND);
    desertDash_StepCount = 0;
    for (i = 0; i < 4; i++) {
        D_800FC308_DesertDash[i] = 0;
    }
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgStageObjSet(0);
    desertDash_GameObj = omAddObj(1, 0, 0, -1, desertDash_GameInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(2, 0, 0, -1, desertDash_StageInit);
    omAddObj(2, 0, 0, -1, desertDash_TeamInit);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 60, -1, desertDash_Player0Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 60, -1, desertDash_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 60, -1, desertDash_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(3, 10, 60, -1, desertDash_Player3Init);
    for (i = 0; i < 4; i++) {
        desertDash_PlayerPlaces[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        slot = GwPlayer[i].group * 2 + (rand8() & 1);
        for (j = 0; j < 4; j++) {
            if (desertDash_PlayerPlaces[j] == slot) {
                slot ^= 1;
            }
        }
        desertDash_PlayerPlaces[i] = slot;
    }
    SetFadeInTypeAndTime(0, 16);
}

void desertDash_CameraSet(s32 camera, f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ);

// Sets the cameras for the view of the track before the start.
void desertDash_GameInit(omObjData *obj) {
    obj->func_ptr = desertDash_GameMain;
    desertDash_CameraSet(0, 415.0f, 0.0f, 500.0f, -6900.0f, 17.25f, 0.0f, 0.0f);
    desertDash_CameraSet(1, 415.0f, 0.0f, 500.0f, -6900.0f, 17.25f, 0.0f, 0.0f);
}

typedef struct DashTeam {
               omObjData *obj[2];
               s8 ready;
               u8 player[2];
               u8 character[2];
               s16 footModel[2];
               s16 shadowModel;
               u16 state;
               u16 floor;
               s16 stateTime;
               s16 time;
               s16 slip;
               s16 delay;
               Vec pos;
               Vec speed;
               char unk38[0x14];
} DashTeam;
extern DashTeam desertDash_Teams[2];

// Loads the skis, the shadow and the sprites of both teams.
void desertDash_TeamInit(omObjData *obj) {
    u8 footFiles[2] = { 7, 8 };
    s32 stickAnim;
    s32 slipAnim;
    void *data;
    DashTeam *team;
    s32 i;

    obj->func_ptr = desertDash_TeamMain;
    data = DataRead(0x3B000D);
    stickAnim = SprAnimRead(data);
    DataClose(data);
    desertDash_ArrowSpr = SprCreate(2, 0);
    data = DataRead(0x3B000F);
    slipAnim = SprAnimRead(data);
    DataClose(data);
    desertDash_SlipSpr = SprCreate(2, 0);
    for (i = 0; i < 2; i++) {
        team = &desertDash_Teams[i];
        team->state = 0;
        team->stateTime = 0;
        team->ready = 0;
        team->footModel[0] = ModelRead(footFiles[i] | 0x3B0000, 0x2D9);
        team->footModel[1] = Hu3DModelLink(team->footModel[0]);
        team->shadowModel = ModelRead2(0x3B0009, 0x2D9);
        SprAnimSet(desertDash_ArrowSpr, i, stickAnim, 0);
        HuSprAnmModeSet(desertDash_ArrowSpr, i, 0);
        SprAttrSet(desertDash_ArrowSpr, i, 0x800 | 0x1000 | 0x8000);
        SprAnimSet(desertDash_SlipSpr, i, slipAnim, 0);
        HuSprAnmModeSet(desertDash_SlipSpr, i, 0);
        SprAttrSet(desertDash_SlipSpr, i, 0x1000 | 0x8000);
        HuSprColorAlphaSet(desertDash_SlipSpr, (s16)i, 200, 0, 0, 0x100);
        SprScaleSet(desertDash_SlipSpr, i, 1.2f, 1.2f);
    }
    Hu3DModelPosSet(desertDash_Teams[0].footModel[0], -75.0f, 0.0f, 75.0f);
    Hu3DModelPosSet(desertDash_Teams[0].footModel[1], -125.0f, 0.0f, 75.0f);
    Hu3DModelPosSet(desertDash_Teams[1].footModel[0], 125.0f, 0.0f, 75.0f);
    Hu3DModelPosSet(desertDash_Teams[1].footModel[1], 75.0f, 0.0f, 75.0f);
    Hu3DModelPosSet(desertDash_Teams[0].shadowModel, -100.0f, 16.0f, 0.0f);
    Hu3DModelRotSet(desertDash_Teams[0].shadowModel, 0.0f, 180.0f, 0.0f);
    Hu3DModelPosSet(desertDash_Teams[1].shadowModel, 100.0f, 16.0f, 0.0f);
    Hu3DModelRotSet(desertDash_Teams[1].shadowModel, 0.0f, 180.0f, 0.0f);
}

void desertDash_StageKill();

// Waits for the fade and leaves the overlay.
void desertDash_ExitMain(void) {
    if (WipeStatGet() == 0) {
        desertDash_StageKill();
        omOvlReturnEx(1);
    }
}

void desertDash_PlayerPlaceSet(omObjData *obj, s32 player);

// Sets up the first player.
void desertDash_Player0Init(omObjData *obj) {
    desertDash_PlayerPlaceSet(obj, 0);
    desertDash_PlayerLoad(obj, 0);
}

// Sets up the second player.
void desertDash_Player1Init(omObjData *obj) {
    desertDash_PlayerPlaceSet(obj, 1);
    desertDash_PlayerLoad(obj, 1);
}

// Sets up the third player.
void desertDash_Player2Init(omObjData *obj) {
    desertDash_PlayerPlaceSet(obj, 2);
    desertDash_PlayerLoad(obj, 2);
}

// Sets up the fourth player.
void desertDash_Player3Init(omObjData *obj) {
    desertDash_PlayerPlaceSet(obj, 3);
    desertDash_PlayerLoad(obj, 3);
}

void MgObjTransSet(omObjData *obj, f32 x, f32 y, f32 z);
void desertDash_TeamPtrSet(omObjData* obj, u32 team);

// Puts a player on the skis of the team.
void desertDash_PlayerPlaceSet(omObjData *obj, s32 player) {
    s32 slot = desertDash_PlayerPlaces[player];
    s32 teamNo = slot >> 1;
    s32 side = slot & 1;
    DashTeam *team = &desertDash_Teams[teamNo];

    desertDash_TeamPtrSet(obj, team);
    team->obj[side] = obj;
    desertDash_Teams[teamNo].player[side] = player;
    desertDash_Teams[teamNo].character[side] = (u8) CharFileNoTbl[GwPlayer[player].character].charNo;
    switch (desertDash_PlayerPlaces[player]) {
    case 0:
        MgObjTransSet(obj, -100.0f, 0.0f, 0.0f);
        break;
    case 1:
        MgObjTransSet(obj, -100.0f, 0.0f, 150.0f);
        break;
    case 2:
        MgObjTransSet(obj, 100.0f, 0.0f, 0.0f);
        break;
    case 3:
        MgObjTransSet(obj, 100.0f, 0.0f, 150.0f);
        break;
    }
}

// Loads the model and motions of a player.
void desertDash_PlayerLoad(omObjData *obj, s32 playerNo) {
    s32 sp18[5] = { 15, 56, 57, 58, 59 };
    s32 sp30[5] = { 16, 60, 61, 62, 63 };
    DashPlayer *work;
    s32 dir;
    s32 file;
    s32 file2;
    u8 charNo;
    charNo = GwPlayer[playerNo].character;
    dir = CharFileNoTbl[charNo].motionDir;
    file = CharFileNoTbl[charNo].model[0];
    file2 = CharFileNoTbl[charNo].model[1];
    obj->model[0] = LoadFormFile(dir | file, 0x2D9);
    Hu3DModelCameraSet(obj->model[0], 1);
    obj->func_ptr = desertDash_PlayerMain;
    obj->rot.x = 0.0f;
    obj->rot.y = 180.0f;
    obj->rot.z = 0.0f;
    obj->scale.z = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.x = 1.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    obj->data = HuMemAllocTag(0xE8, 0x7918);
    memset(obj->data, 0, 0xE8);
    work = obj->data;
    work->motionWork = HuMemAllocTag(obj->mtncnt * 0xE8, 0x7918);
    memset(work->motionWork, 0, obj->mtncnt * 0xE8);
    work->port = GwPlayer[playerNo].port;
    work->playerNo = playerNo;
    *(u16 *) &work->unk_C0 = 0xFFFF;
    obj->model[3] = LoadFormFile(0x19, 0x68D);
    obj->model[4] = LoadFormFile(0x1A, 0x68D);
    obj->model[7] = LoadFormFile(0x1E, 0x68D);
    obj->model[8] = LoadFormFile(0x1D, 0x68D);
    Hu3DModelScaleSet(obj->model[8], 1.0f, 1.0f, 2.0f);
    MgPlayerMotionRegister(obj, 0, dir, 1, 0);
    MgPlayerMotionRegister(obj, 1, dir | 0x5A, 0, 0);
    MgPlayerMotionRegister(obj, 2, dir | 0x5B, 0, 0);
    MgPlayerMotionRegister(obj, 5, dir | 0xA, 1, 0x27);
    MgPlayerMotionRegister(obj, 6, dir | 0x1E, 1, 0x27);
    MgPlayerMotionRegister(obj, 7, dir | 0x68, 2, 0);
    MgPlayerMotionRegister(obj, 8, dir | 0x69, 2, 0);
    MgPlayerMotionRegister(obj, 3, dir | sp18[rand8() & 1], 1, 0x78);
    MgPlayerMotionRegister(obj, 4, dir | sp30[0], 1, 0x78);
    ((void (*)(s32, s32, s32, s32, f32)) MgPlayerSubModelCreate)((s32) obj, 9, dir | file2, 0x2D9, 623.33f);
    MgPlayerMotionSet(obj, 0);
}

// Runs the parts of the game: camera flight, split of the screen, start, race, result, end.
void desertDash_GameMain(omObjData *obj) {
    typedef struct { char unk_00[9]; u8 unk_09; u8 unk_0A; char unk_0B[9]; u16 unk_14; char unk_16[0x36]; } Pair;
    Pair *team;
    s32 i;
    s32 width;

    desertDash_FrameCount = (desertDash_FrameCount + 1) % 3;
    if (omSysExitReq == 1) {
        obj->func_ptr = desertDash_ExitMain;
        HuAudSeqStop();
    }
    switch (desertDash_GameStep) {
    case 0:
        desertDash_TeamPosSet(0, CenterM[0].z);
        desertDash_TeamPosSet(1, CenterM[1].z);
        desertDash_SplitSet(0x140);
        if (WipeStatGet() != 0) {
            return;
        }
        if (desertDash_StepTimer == 20) {
            PlayMusic(0x22);
        }
        if (desertDash_StepTimer == 0) {
            desertDash_CameraMoveSet(0, 415.0f, 0.0f, 300.0f, -2250.0f, 0.0f, 0.0f, 0.0f, 60);
            desertDash_CameraMoveSet(1, 415.0f, 0.0f, 300.0f, -2250.0f, 0.0f, 0.0f, 0.0f, 60);
        } else if (desertDash_StepTimer == 59) {
            desertDash_CameraMoveSet(0, 830.0f, -100.0f, 280.0f, 0.0f, -17.25f, 0.0f, 0.0f, 20);
            desertDash_CameraMoveSet(1, 830.0f, 100.0f, 280.0f, 0.0f, -17.25f, 0.0f, 0.0f, 20);
            desertDash_GameStep = 1;
            desertDash_StepTimer = 19;
            for (i = 0; i < MgPlayerNum; i++) {
                Hu3DModelCameraSet(MgPlayerObjs[i]->model[0], 3);
            }
        }
        desertDash_StepTimer++;
        break;
    case 1:
        desertDash_TeamPosSet(0, CenterM[0].z);
        desertDash_TeamPosSet(1, CenterM[1].z);
        if (desertDash_StepTimer == 0) {
            desertDash_GameStep = 2;
        } else {
            width = (((desertDash_StepTimer - 1) * 160.0) / 20.0) + 160.0;
            ScissorSet(0, 0.0f, 0.0f, width, 240.0f);
            ViewportSet(0, 640.0f, 480.0f, 511.0f, width * 2, 480.0f, 511.0f);
            ScissorSet(1, width, 0.0f, 320.0f, 240.0f);
            desertDash_SplitSet(width);
            desertDash_StepTimer--;
        }
        break;
    case 2:
        if (desertDash_StepTimer == 0) {
            GMesCreate(0);
            desertDash_StepTimer = -1;
        } else if (GMesStatAllGet() == 0) {
            desertDash_GameStep = 3;
        }
        break;
    case 3:
        if (--desertDash_TimeLeft == 0) {
            desertDash_GameStep = 4;
        }
        break;
    case 4:
        if (desertDash_StepCount == 0) {
            HuAudSeqFadeOut(0x3C);
            GMesCreate(0x11);
            desertDash_StepCount++;
            desertDash_ResultTime = 90;
        } else if (GMesStatAllGet() & 2) {
            desertDash_GameStep = 7;
            PlayMusic(0x34);
        }
        break;
    case 5:
        if (desertDash_StepCount == 0) {
            HuAudSeqFadeOut(0x3C);
            if (desertDash_IsIsland == 0) {
                GMesCreate(0x12);
            } else {
                GMesCreate(2);
            }
            for (i = 0; i < 2; i++) {
                team = &((Pair *) desertDash_Teams)[i];
                if (team->unk_14 == 11) {
                    GwPlayer[team->unk_09].coins_mg += 10;
                    GwPlayer[team->unk_0A].coins_mg += 10;
                } else {
                    if (GwPlayer[team->unk_09].coins >= 10) {
                        GwPlayer[team->unk_09].coins_mg -= 10;
                    } else {
                        GwPlayer[team->unk_09].coins_mg -= GwPlayer[team->unk_09].coins;
                    }
                    if (GwPlayer[team->unk_0A].coins >= 10) {
                        GwPlayer[team->unk_0A].coins_mg -= 10;
                    } else {
                        GwPlayer[team->unk_0A].coins_mg -= GwPlayer[team->unk_0A].coins;
                    }
                }
            }
            desertDash_StepCount++;
            desertDash_ResultTime = 105;
        } else if (GMesStatAllGet() & 2) {
            if (desertDash_IsIsland == 0) {
                desertDash_GameStep = 6;
                PlayMusic(0x36);
            }
        }
        if (desertDash_IsIsland != 0) {
            if (++desertDash_StepCount >= 60) {
                desertDash_GameStep = 8;
            }
        }
        break;
    case 6:
        if (desertDash_StepCount == 8) {
            desertDash_GameStep = 7;
        }
        desertDash_StepCount++;
        break;
    case 7:
        for (i = 0; i < 4; i++) {
            if (ContBtnTrg[GwPlayer[i].port] & 0x9000) {
                desertDash_IsSkipped = 1;
            }
        }
        if (desertDash_IsSkipped != 0) {
            desertDash_ResultTime = 60;
        }
        if (++desertDash_StepCount >= desertDash_ResultTime) {
            desertDash_GameStep = 8;
        }
        break;
    case 8:
        InitFadeOut(0, 0x14);
        if (desertDash_IsIsland != 0) {
            HuAudFXAllFadeOut(0x28);
        } else {
            HuAudFXAllFadeOut(0x5A);
        }
        D_800FC3B0_DesertDash = -1;
        obj->func_ptr = desertDash_ExitMain;
        break;
    }
    desertDash_CameraMoveNo = desertDash_CameraMain(obj, 2);
}

// Runs both teams every frame: left step, right step, slipping, being flattened, goal. The team behind gets faster.
void desertDash_TeamMain(omObjData *self) {
    DashTeam *team;
    f32 z;
    f32 dist;
    f32 rotY;
    f32 diff;
    s16 *pos;
    s32 old;
    s32 i;

    if (desertDash_GameStep < 3) {
        return;
    }
    for (i = 0; i < 2; i++) {
        team = &desertDash_Teams[i];
        old = team->state;
        z = (team->obj[0]->trans.z + team->obj[1]->trans.z) * 0.5;
        team->pos.z = z;
        switch (team->state) {
        case 0:
            team->state = 1;
            SprAttrReset(desertDash_ArrowSpr, i, 0x8000);
                SprBankSet(desertDash_ArrowSpr, i, 0);
                desertDash_ArrowX[i] = 80;
                if (i != 0) {
                    HuAudFXPlayPlayerChecked(0x2E7, i);
                } else {
                    HuAudFXPlayPlayerChecked(0x2E6, i);
                }
            break;
        case 1:
            if (team->ready == 3) {
                desertDash_MotionSet(team->obj[0], 1, 3.0f);
                desertDash_MotionSet(team->obj[1], 1, 3.0f);
                team->state = 3;
                if (i != 0) {
                    desertDash_StepSounds[i] = HuAudFXPlayPlayerChecked(0x2ED, i);
                } else {
                    desertDash_StepSounds[i] = HuAudFXPlayPlayerChecked(0x2EC, i);
                }
            } else if (team->time >= 9) {
                team->state = 7;
            } else if (team->ready != 0) {
                team->time++;
            }
            break;
        case 3:
            HmfModelData[team->footModel[0]].posZ = z + (0.14 - team->stateTime * 0.03) * 100.0;
            HmfModelData[team->footModel[1]].posZ = z + (team->stateTime * 0.03 + -0.14) * 100.0;
            if (team->time != 0) {
                team->state = 7;
                HuAudFXStop(desertDash_StepSounds[i]);
            } else if (team->ready == 3) {
                team->state = 4;
                SprBankSet(desertDash_ArrowSpr, i, 1);
                desertDash_ArrowX[i] = -80;
                if (i != 0) {
                    HuAudFXPlayPlayerChecked(0x2E7, i);
                } else {
                    HuAudFXPlayPlayerChecked(0x2E6, i);
                }
            }
            break;
        case 4:
            if (team->ready == 3) {
                desertDash_MotionSet(team->obj[0], 2, 3.0f);
                desertDash_MotionSet(team->obj[1], 2, 3.0f);
                team->state = 6;
                if (i != 0) {
                    desertDash_StepSounds[i] = HuAudFXPlayPlayerChecked(0x2F0, i);
                } else {
                    desertDash_StepSounds[i] = HuAudFXPlayPlayerChecked(0x2EF, i);
                }
            } else if (team->time >= 9) {
                team->state = 7;
            } else if (team->ready != 0) {
                team->time++;
            }
            break;
        case 6:
            HmfModelData[team->footModel[0]].posZ = z + (team->stateTime * 0.03 + -0.14) * 100.0;
            HmfModelData[team->footModel[1]].posZ = z + (0.14 - team->stateTime * 0.03) * 100.0;
            if (team->time != 0) {
                team->state = 7;
                HuAudFXStop(desertDash_StepSounds[i]);
            } else if (team->ready == 3) {
                team->state = 1;
                SprBankSet(desertDash_ArrowSpr, i, 0);
                desertDash_ArrowX[i] = 80;
                if (i != 0) {
                    HuAudFXPlayPlayerChecked(0x2E7, i);
                } else {
                    HuAudFXPlayPlayerChecked(0x2E6, i);
                }
            }
            break;
        case 7:
            if (team->stateTime == 0) {
                desertDash_MotionSet(team->obj[0], 6, 2.0f);
                desertDash_MotionSet(team->obj[1], 6, 2.0f);
                HuAudFXPlayPlayerChecked(0x157, i);
                SprAttrReset(desertDash_SlipSpr, i, 0x8000);
                if (i != 0) {
                    HuAudFXPlayPlayerChecked(0x2F5, i);
                } else {
                    HuAudFXPlayPlayerChecked(0x2F4, i);
                }
                HmfModelData[team->footModel[0]].posZ = HmfModelData[team->footModel[1]].posZ = z;
            desertDash_Voices.voice0 = CharFXPlayPlayer(0x45F, team->player[0]);
            desertDash_Voices.voice1 = CharFXPlayPlayer(0x45F, team->player[1]);
            if (i != 0) {
                HuAudFXPanSet(desertDash_Voices.voice0, 0x50);
                HuAudFXPanSet(desertDash_Voices.voice1, 0x60);
            } else {
                HuAudFXPanSet(desertDash_Voices.voice0, 0x20);
                HuAudFXPanSet(desertDash_Voices.voice1, 0x30);
            }
                omVibrate(team->player[0], 0x14, 0, 0x14);
                omVibrate(team->player[1], 0x14, 0, 0x14);
            }
            if (team->stateTime < 8) {
                SprBankSet(desertDash_SlipSpr, i, team->stateTime);
            }
            if (team->ready == 3) {
                SprAttrSet(desertDash_ArrowSpr, i, 0x8000);
                SprAttrSet(desertDash_SlipSpr, i, 0x8000);
                SprBankSet(desertDash_SlipSpr, i, 0);
                team->state = 8;
            }
            break;
        case 8:
            if (team->ready == 3) {
                team->state = 0;
            }
            break;
        case 9:
            HmfModelData[team->footModel[0]].posZ = z;
            HmfModelData[team->footModel[1]].posZ = z;
            if (team->stateTime == 0) {
                MgPlayerMotionSet(team->obj[0], 0);
                MgPlayerMotionSet(team->obj[1], 0);
                SprAttrSet(desertDash_ArrowSpr, i, 0x8000);
                SprAttrSet(desertDash_SlipSpr, i, 0x8000);
                omVibrate(team->player[0], 2, 2, 0x14);
                omVibrate(team->player[1], 2, 2, 0x14);
            desertDash_Voices.voice0 = CharFXPlayPlayer(0x45F, team->player[0]);
            desertDash_Voices.voice1 = CharFXPlayPlayer(0x45F, team->player[1]);
            if (i != 0) {
                HuAudFXPanSet(desertDash_Voices.voice0, 0x50);
                HuAudFXPanSet(desertDash_Voices.voice1, 0x60);
            } else {
                HuAudFXPanSet(desertDash_Voices.voice0, 0x20);
                HuAudFXPanSet(desertDash_Voices.voice1, 0x30);
            }
            } else if (team->stateTime > 66) {
                team->state = 10;
                if (i != 0) {
                    HuAudFXPlayPlayerChecked(0x2F8, i);
                } else {
                    HuAudFXPlayPlayerChecked(0x2F7, i);
                }
            }
            HmfModelData[team->obj[0]->model[0]].motionSpeed = 0.0f;
            HmfModelData[team->obj[1]->model[0]].motionSpeed = 0.0f;
            break;
        case 10:
            team->time += 2;
            if (team->ready == 3) {
                HmfModelData[team->obj[0]->model[0]].motionSpeed = 1.0f;
                HmfModelData[team->obj[1]->model[0]].motionSpeed = 1.0f;
                team->state = 0;
            }
            break;
        case 11:
            switch (desertDash_GameStep) {
            case 6:
                if (team->stateTime == 0) {
                    desertDash_CameraMoveSet(i, 622.5f, (i * 2 - 1) * 100.0, 177.5f, z, -27.6f, 0.0f, 0.0f, 6);
                    desertDash_SunMoveSet(i, 6.0f);
                } else if (team->stateTime == 6) {
                    desertDash_CameraMoveSet(i, 415.0f, (i * 2 - 1) * 100.0, 75.0f, z, -27.6f, (i * 2 - 1) * 210.0, 0.0f, 20);
                }
                team->stateTime++;
                break;
            case 7:
                team->obj[0]->rot.y = rotY = -((i * 2 - 1) * 150);
                team->obj[1]->rot.y = rotY;
                break;
            }
        case 12:
            SprAttrSet(desertDash_ArrowSpr, i, 0x8000);
            SprAttrSet(desertDash_SlipSpr, i, 0x8000);
            break;
        }
        if (desertDash_GameStep >= 5 && team->state != 11 && team->state != 9 && team->state != 10) {
            team->state = 12;
        }
        if (desertDash_GameStep == 3) {
            team->stateTime++;
            if ((s16) desertDash_TeamPosSet((u16) i, team->obj[0]->trans.z) != 0) {
                team->state = 11;
                desertDash_GoalFlags |= 1 << i;
            }
            if (desertDash_GameStep == 4) {
                team->state = 12;
            }
            team->floor = desertDash_CrusherCheck(team->obj[0]->trans.z);
            if (team->floor == 3) {
                team->state = 9;
            }
            Hu3DModelPosSet(team->shadowModel, team->obj[0]->trans.x, 16.0f, team->obj[0]->trans.z);
            if (old != team->state) {
                team->ready = 0;
                team->time = 0;
                team->stateTime = 0;
                team->slip = (rand8() & 7) + 4;
            }
            desertDash_CameraMoveSet(i, 830.0f, (i * 2 - 1) * 100.0, 280.0f, team->obj[0]->trans.z, -17.25f, 0.0f, 0.0f, 1);
            SprPos3DSet((s16) desertDash_ArrowSpr, (s16) i, i, team->obj[0]->trans.x + desertDash_ArrowX[i], team->obj[0]->trans.y + 160.0, team->obj[0]->trans.z);
            pos = (s16 *) HuSprGet((s16) desertDash_ArrowSpr, (s16) i);
            SprPosSet(desertDash_SlipSpr, i, pos[2], pos[3]);
        }
    }
    diff = desertDash_Teams[0].pos.z - desertDash_Teams[1].pos.z;
    dist = fabsf(diff);
    if (dist < 300.0) {
        desertDash_Teams[0].speed.z = 1.0f;
        desertDash_Teams[1].speed.z = 1.0f;
    } else if (dist < 800.0) {
        if (desertDash_Teams[0].pos.z - desertDash_Teams[1].pos.z > 0.0f) {
            desertDash_Teams[0].speed.z = dist / 100.0 * 0.1 + 0.8;
            desertDash_Teams[1].speed.z = 1.0f;
        } else {
            desertDash_Teams[0].speed.z = 1.0f;
            desertDash_Teams[1].speed.z = dist / 100.0 * 0.1 + 0.8;
        }
    } else {
        if (desertDash_Teams[0].pos.z - desertDash_Teams[1].pos.z > 0.0f) {
            desertDash_Teams[0].speed.z = 1.6f;
            desertDash_Teams[1].speed.z = 1.0f;
        } else {
            desertDash_Teams[0].speed.z = 1.0f;
            desertDash_Teams[1].speed.z = 1.6f;
        }
    }
    if (desertDash_GoalFlags != 0) {
        if (desertDash_GoalFlags == 3) {
            desertDash_Teams[rand8() & 1].state = 12;
        }
        desertDash_GameStep = 5;
        desertDash_GoalFlags = 0;
    }
}

// Checks the nearest crusher for a team. Returns 0: none is near, 1: one is near, 2: the way is blocked, 3: it falls on the team.
u16 desertDash_CrusherCheck(f32 z) {
    s32 i;
    DashCrusher *crusher = NULL;

    for (i = 0; i < desertDash_CrusherNum; i++) {
        crusher = &desertDash_Crushers[i];
        if (crusher->z - z >= -290.0 && crusher->z - z <= 200.0) {
            break;
        }
    }
    if (i == desertDash_CrusherNum) {
        return 0;
    }
    switch (crusher->state) {
    case 0:
        if (crusher->y >= 150.0) {
            return 1;
        }
        if (crusher->z - z >= -135.0 && crusher->z - z <= 0.0) {
            return 2;
        }
        return 1;
    case 1:
        if (crusher->z - z >= -114.99999999999999) {
            if (crusher->y >= 150.0) {
                return 1;
            }
            return 3;
        }
        return 1;
    case 2:
        if (crusher->z - z >= -135.0 && crusher->z - z <= 0.0) {
            return 2;
        }
        return 1;
    case 3:
        return 1;
    default:
        return -1;
    }
}

// Runs a player every frame: reads the stick for the team and moves the player.
void desertDash_PlayerMain(omObjData *obj) {
    Vec pos;
    s16 stickX;
    s16 stickY;
    DashPlayer *work;
    DashTeam *team;
    f32 x;
    f32 y;
    f32 z;
    f32 time;
    s32 side;
    s8 port;
    s32 absY;

    stickX = 0;
    stickY = 0;
    work = obj->data;
    team = desertDash_TeamPtrGet(obj);
    side = 0;
    if (((omObjData **) team)[0] != obj) {
        side = ((omObjData **) team)[1] == obj;
    }
    port = work->port;
    if (desertDash_GameStep == 3) {
        stickX = ContStkX[port];
        stickY = ContStkY[port];
        if (GwPlayer[work->playerNo].flags & 1) {
            desertDash_ComMain(obj, &stickX, &stickY);
        }
    } else {
        stickX = 0;
        stickY = 0;
    }
    MgPlayerMotionGet((s32) obj);
    x = obj->trans.x;
    pos.x = x;
    y = obj->trans.y;
    pos.y = y;
    z = obj->trans.z;
    pos.z = z;
    switch (team->state) {
    case 0:
        break;
    case 1:
        if (stickX < 30) {
            absY = stickY;
            if (absY < 0) {
                absY = -absY;
            }
            if (absY >= 50) {
                team->time += 9;
            }
        } else {
            team->ready |= 1 << side;
        }
        break;
    case 4:
        if (stickX >= -29) {
            absY = stickY;
            if (absY < 0) {
                absY = -absY;
            }
            if (absY >= 50) {
                team->time += 9;
            }
        } else {
            team->ready |= 1 << side;
        }
        break;
    case 3:
    case 6:
        if (team->floor != 2 && desertDash_GameStep == 3) {
            z -= team->speed.z * 16.0;
        }
        if (work->unk_C0 == 0xFFFF) {
            team->ready |= 1 << side;
        }
        break;
    case 7:
        if (team->stateTime == 10) {
            if (side == 0) {
                MgPlayerEffectPlay((s32) obj, 8, x, y, z + 75.0, 0, 0);
            }
        } else if (team->stateTime >= 30) {
            Hu3DModelAttrChange(obj->model[8], 4, 4);
            desertDash_MotionSet(obj, 8, 2.0f);
            team->ready |= 1 << side;
        }
        break;
    case 8:
        if (work->unk_C0 == 0xFFFF) {
            desertDash_MotionSet(obj, 0, 1.0f);
            team->ready |= 1 << side;
        }
        break;
    case 9:
        if (team->floor != 0) {
            z -= 5.0;
        }
        obj->scale.y = 0.2f;
        obj->scale.x = obj->scale.z = 1.6f;
        break;
    case 10:
        if (team->time < 11) {
            time = team->time;
            obj->scale.y = time * 0.05f + 0.2;
            obj->scale.z = obj->scale.x = 1.8 - time * 0.08f;
        } else if (team->time < 21) {
            time = team->time - 10;
            obj->scale.y = 0.9 - time * 0.05f;
            obj->scale.z = obj->scale.x = time * 0.05f + 1.0;
        } else if (team->time < 31) {
            time = team->time - 20;
            obj->scale.y = time * 0.05f + 0.7;
            obj->scale.z = obj->scale.x = 1.4 - time * 0.04f;
        } else if (team->time < 39) {
            time = team->time - 30;
            obj->scale.y = 1.3 - time * 0.1f;
            obj->scale.z = obj->scale.x = time * 0.02f + 1.0;
        } else if (team->time < 47) {
            time = team->time - 38;
            obj->scale.y = time * 0.1f + 0.3;
            obj->scale.z = obj->scale.x = 1.1 - time * 0.01f;
        } else {
            desertDash_MotionSet(obj, 0, 1.0f);
            team->ready |= 1 << side;
        }
        break;
    case 11:
        if (desertDash_GameStep == 6) {
            desertDash_MotionSet(obj, 3, 1.0f);
        } else if (desertDash_GameStep < 6) {
            desertDash_MotionSet(obj, 0, 1.0f);
        }
        break;
    case 12:
        if (desertDash_GameStep == 6) {
            desertDash_MotionSet(obj, 4, 1.0f);
        } else if (desertDash_GameStep < 6) {
            desertDash_MotionSet(obj, 0, 1.0f);
        }
        break;
    }
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    MgPlayerMotionUpdate(obj);
}

s32 MgPlayerStateGet(omObjData *obj);

// Moves the stick of a computer player. With a person as partner it waits until the partner has pushed.
void desertDash_ComMain(omObjData *obj, s16 *stickX, s16 *stickY) {
    u16 stick = 0;
    s32 side = 0;
    u16 push = 0;
    s32 difficulty;
    DashTeam *team = desertDash_TeamPtrGet(obj);

    if (team->obj[0] == obj) {
        side = 0;
    } else if (team->obj[1] == obj) {
        side = 1;
    }
    difficulty = GwPlayer[team->player[side]].cpu_difficulty;
    MgPlayerStateGet(obj);
    if (team->state == 1) {
        push = 60;
    } else if (team->state == 4) {
        push = -60;
    }
    switch (team->floor) {
    case 0:
        if (GwPlayer[team->player[side ^ 1]].flags & 1) {
            if (rand8() % (6 - difficulty) == 0) {
                stick = push;
            }
        } else if (team->ready != 0) {
            stick = push;
        }
        break;
    case 1:
        if (GwPlayer[team->player[side ^ 1]].flags & 1) {
            if ((team->stateTime & 1) && rand8() % (4 - difficulty) == 0) {
                stick = push;
            }
        } else if (team->ready != 0) {
            stick = push;
        }
        break;
    case 2:
        if (!(GwPlayer[team->player[side ^ 1]].flags & 1)) {
            if (team->ready != 0) {
                stick = push;
            }
        }
        break;
    }
    *stickX = stick;
    *stickY = 0;
}

void desertDash_SunKill();

// Frees the memory of the stage.
void desertDash_StageKill(void) {
    desertDash_SunKill();
}

// Keeps the address of the team in the four work bytes of an object.
void desertDash_TeamPtrSet(omObjData* obj, u32 team) {
    obj->work[0] = team >> 24;
    obj->work[1] = team >> 16;
    obj->work[2] = team >> 8;
    obj->work[3] = team;
}

// Returns the team of an object.
void* desertDash_TeamPtrGet(omObjData* obj) {
    return (void* ) ((obj->work[0] << 0x18) | (obj->work[1] << 0x10) | (obj->work[2] << 8) | obj->work[3]);
}

// Starts a motion with a speed.
void desertDash_MotionSet(omObjData *obj, s32 motion, f32 speed) {
    HmfModel *model;

    MgPlayerMotionSet(obj, motion);
    model = &HmfModelData[obj->model[0]];
    model->motionSpeed = speed;
}

extern f32 CZoomM[];
extern Vec CenterM[];
extern Vec CRotM[];

// Places a camera at once.
void desertDash_CameraSet(s32 camera, f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ) {
    desertDash_CameraTimers[camera] = desertDash_CameraTimes[camera] = 0;
    CZoomM[camera] = zoom;
    CenterM[camera].x = x;
    CenterM[camera].y = y;
    CenterM[camera].z = z;
    CRotM[camera].x = rotX;
    CRotM[camera].y = rotY;
    CRotM[camera].z = rotZ;
    desertDash_CameraStartZoom[camera] = zoom;
    desertDash_CameraStartPos[camera].x = x;
    desertDash_CameraStartPos[camera].y = y;
    desertDash_CameraStartPos[camera].z = z;
    desertDash_CameraStartRot[camera].x = rotX;
    desertDash_CameraStartRot[camera].y = rotY;
    desertDash_CameraStartRot[camera].z = rotZ;
}

void desertDash_CameraStartSet(s32 camera);

// Lets a camera move to a place in the given number of frames.
void desertDash_CameraMoveSet(s32 camera, f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, u16 time) {
    desertDash_CameraGoalZoom[camera] = zoom;
    desertDash_CameraGoalPos[camera].x = x;
    desertDash_CameraGoalPos[camera].y = y;
    desertDash_CameraGoalPos[camera].z = z;
    desertDash_CameraGoalRot[camera].x = rotX;
    desertDash_CameraGoalRot[camera].y = rotY;
    desertDash_CameraGoalRot[camera].z = rotZ;
    if (desertDash_CameraTimers[camera] != 0) {
        desertDash_CameraStartSet(camera);
    }
    desertDash_CameraTimers[camera] = desertDash_CameraTimes[camera] = time;
}

// Makes the end of a movement the start of the next one.
void desertDash_CameraMoveEnd(s32 camera) {
    desertDash_CameraStartZoom[camera] = desertDash_CameraGoalZoom[camera];
    desertDash_CameraStartRot[camera].x = desertDash_CameraGoalRot[camera].x;
    desertDash_CameraStartRot[camera].y = desertDash_CameraGoalRot[camera].y;
    desertDash_CameraStartRot[camera].z = desertDash_CameraGoalRot[camera].z;
    desertDash_CameraStartPos[camera].x = desertDash_CameraGoalPos[camera].x;
    desertDash_CameraStartPos[camera].y = desertDash_CameraGoalPos[camera].y;
    desertDash_CameraStartPos[camera].z = desertDash_CameraGoalPos[camera].z;
}

// Makes the place where a camera is now the start of a movement.
void desertDash_CameraStartSet(s32 camera) {
    desertDash_CameraStartZoom[camera] = CZoomM[camera];
    desertDash_CameraStartRot[camera].x = CRotM[camera].x;
    desertDash_CameraStartRot[camera].y = CRotM[camera].y;
    desertDash_CameraStartRot[camera].z = CRotM[camera].z;
    desertDash_CameraStartPos[camera].x = CenterM[camera].x;
    desertDash_CameraStartPos[camera].y = CenterM[camera].y;
    desertDash_CameraStartPos[camera].z = CenterM[camera].z;
}

void desertDash_CameraMoveEnd(s32 camera);

// Moves the cameras. Returns the number of a camera that is moving.
s32 desertDash_CameraMain(omObjData *obj, s32 cameras) {
    s32 i;
    s32 moving = 0;
    f32 rate;

    for (i = 0; i < cameras; i++) {
        if (desertDash_CameraTimers[i] != 0) {
            desertDash_CameraTimers[i]--;
            moving = i;
            if (desertDash_CameraTimers[i] == 0) {
                desertDash_CameraMoveEnd(moving);
            }
            rate = (f32)(desertDash_CameraTimes[i] - desertDash_CameraTimers[i]) / desertDash_CameraTimes[i];
            CZoomM[i] = (desertDash_CameraGoalZoom[i] - desertDash_CameraStartZoom[i]) * rate + desertDash_CameraStartZoom[i];
            CRotM[i].x = (desertDash_CameraGoalRot[i].x - desertDash_CameraStartRot[i].x) * rate + desertDash_CameraStartRot[i].x;
            CRotM[i].y = (desertDash_CameraGoalRot[i].y - desertDash_CameraStartRot[i].y) * rate + desertDash_CameraStartRot[i].y;
            CRotM[i].z = (desertDash_CameraGoalRot[i].z - desertDash_CameraStartRot[i].z) * rate + desertDash_CameraStartRot[i].z;
            CenterM[i].x = (desertDash_CameraGoalPos[i].x - desertDash_CameraStartPos[i].x) * rate + desertDash_CameraStartPos[i].x;
            CenterM[i].y = (desertDash_CameraGoalPos[i].y - desertDash_CameraStartPos[i].y) * rate + desertDash_CameraStartPos[i].y;
            CenterM[i].z = (desertDash_CameraGoalPos[i].z - desertDash_CameraStartPos[i].z) * rate + desertDash_CameraStartPos[i].z;
        }
    }
    return moving;
}
