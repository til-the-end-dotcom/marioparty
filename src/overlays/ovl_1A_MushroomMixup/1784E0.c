// Mushroom Mix-Up, a minigame for four players: the start, Toad's flags, the mushrooms, the players and the computer players.
// Toad raises a flag, and the players run to the mushroom of the same color; the other six sink. It gets faster each round. The last player gets 10
// coins.
#include "MushroomMixup.h"

extern u16 MgObjNum;

extern omObjData *MgFloorObjs[];
void mushroomMixup_Fish1Init(omObjData *obj);
void mushroomMixup_Fish2Init(omObjData *obj);
void mushroomMixup_CameraInit(omObjData *obj);
void mushroomMixup_ExitMain(void);

s8 mushroomMixup_FlagStep = 0; // 0: left flag up, 1: left down, 2: right up, 3: right down
s8 mushroomMixup_IsNextColorSet = 0;
s8 mushroomMixup_IsStepStarted = 0;
s8 mushroomMixup_Unused = 0; // only set
s16 mushroomMixup_StepTimer = 0;
s16 mushroomMixup_SoundTimer = 0;
s16 mushroomMixup_RoundNum = 0; // how often the mushrooms have sunk
s32 mushroomMixup_OverCount = 0; // the last player must stand for three frames
s32 mushroomMixup_VibrateTimers[4] = { 0 };

// Starts the minigame and adds its objects.
void mushroomMixup_OvlEntry(void) {
    u8 viewport;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(&MgHitList, 0x40);
    HmfSprInit(32);
    omInitObjMan(50, 0);
    omSysObjInit();
    MgPlayStatInitSet();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    omCameraInit(1);
    viewport = omCameraViewAdd();
    ScissorSet(viewport, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(viewport, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 16.0f, 100.0f, 5000.0f);
    MgObjNum = 0;
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    mushroomMixup_GameInit();
    omAddObj(10, 0, 0, -1, mushroomMixup_GameMain);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, mushroomMixup_StandInit);
    MgStageObjSet(MgFloorObjNum);
    omSetStatBit(MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, mushroomMixup_WaterInit), 0xA0);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, mushroomMixup_Mushroom1Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, mushroomMixup_Mushroom2Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, mushroomMixup_Mushroom3Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, mushroomMixup_Mushroom4Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, mushroomMixup_Mushroom5Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, mushroomMixup_Mushroom6Init);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(1, 1, 0, -1, mushroomMixup_Mushroom7Init);
    mushroomMixup_OrderShuffle();
    MgPhysicsInit();
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 9, 50, -1, mushroomMixup_Player1Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 9, 50, -1, mushroomMixup_Player2Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 9, 50, -1, mushroomMixup_Player3Init);
    MgPlayerObjs[MgPlayerNum++] = omAddObj(2, 9, 50, -1, mushroomMixup_Player4Init);
    omAddObj(3, 2, 0, -1, mushroomMixup_ToadInit);
    omAddObj(4, 0, 0, -1, mushroomMixup_FishCall);
    omSetStatBit(omAddObj(4, 6, 0, -1, mushroomMixup_Fish1Init), 0xA0);
    omSetStatBit(omAddObj(4, 6, 0, -1, mushroomMixup_Fish2Init), 0xA0);
    omAddObj(1, 1, 0, -1, mushroomMixup_Ripple1Init);
    omAddObj(1, 1, 0, -1, mushroomMixup_Ripple2Init);
    omAddObj(1, 1, 0, -1, mushroomMixup_Ripple3Init);
    omAddObj(1, 1, 0, -1, mushroomMixup_Ripple4Init);
    omAddObj(1, 1, 0, -1, mushroomMixup_Ripple5Init);
    omAddObj(1, 1, 0, -1, mushroomMixup_Ripple6Init);
    omAddObj(1, 1, 0, -1, mushroomMixup_Ripple7Init);
    omAddObj(10, 0, 0, -1, mushroomMixup_CameraInit);
    omAddObj(1, 0, 0, -1, mushroomMixup_ExitMain);
    Hu3DBGColorSet(32, 160, 80);
    SetFadeInTypeAndTime(0, 16);
}

// Leaves the minigame when the system asks for it.
void mushroomMixup_ExitMain(void) {
    switch((omSysExitReq ^ 1) < 1) {
        case 0:
            break;
        default:
            HuAudSeqFadeOut(0x28);
            Hu3DBGColorSet(0, 0, 0);
            omOvlReturnEx(1);
            break;
    }
}

// Shuffles four numbers. The game never uses them.
void mushroomMixup_OrderShuffle(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 n;

    for (i = 0; i < 4; i++) {
        n = (rand8()) % (4 - i);
        for (j = 0; j < 4; j++) {
            for (k = i; k != 0; k--) {
                if ((&mushroomMixup_FishesBusy)[k] == j) {
                    break;
                }
            }
            if (k == 0) {
                if (n == 0) {
                    break;
                }
                n--;
            }
        }
        if (j >= 4) {
            j = i;
        }
        (&mushroomMixup_FishesBusy)[i + 1] = j;
    }
}

// Clears the state, chooses the first two colors and sets the camera.
void mushroomMixup_GameInit(void) {
    ComData *com;
    Vec vec;
    Vec b;
    Vec c;
    s32 i;
    u8 color;

    mushroomMixup_MushroomsStopped = -1;
    *(s16 *) &*(s16 *) &mushroomMixup_FishesBusy = 0;
    mushroomMixup_FishCalls = 0;
    mushroomMixup_PlayersInWater = 0;
    mushroomMixup_FlagTime = 0x3C;
    mushroomMixup_MushroomExtraSpeed = 0.0f;
    mushroomMixup_IsTurned = 1;
    mushroomMixup_IsWaterSoundDone = 0;
    mushroomMixup_IsRising = 1;
    mushroomMixup_IsMoveSoundDone = 0;
    color = rand8() % 6;
    mushroomMixup_ShownColor = mushroomMixup_SafeColor = mushroomMixup_FlagColor = color;
    color = rand8() % 7;
    mushroomMixup_NextColor = color;
    if (mushroomMixup_NextColor == mushroomMixup_FlagColor) {
        mushroomMixup_NextColor++;
    }
    if (mushroomMixup_NextColor >= 7) {
        mushroomMixup_NextColor = 0;
    }
    com = mushroomMixup_Coms;
    i = 0;
    do {
        mushroomMixup_SinkTimes[i] = 0;
        com->flags = 0;
        com->state = i % 2;
        com->color = 6;
        com->waitTimer = 0;
        com->stickX = 0;
        com->stickY = 0;
        com->buttonTrg = 0;
        com->mushroomNo = 0;
        com->unk_20 = 10000.0f;
        com->unk_24 = 10000.0f;
        i++;
        com++;
    } while (i < 4);
    ((s16 *) mushroomMixup_MushroomBase)[0xC] = 0;
    CZoom = 2766.0f;
    CRot.x = 309.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 4.0f;
    Center.y = 188.0f;
    Center.z = -219.0f;
    vec.x = 48.0f;
    vec.y = 4002.0f;
    vec.z = 5932.0f;
    b.x = 48.0f;
    b.y = 376.0f;
    b.z = -348.0f;
    c.x = 0.0f;
    c.y = -1.0f;
    c.z = 0.0f;
}

// Gets the model of Toad ready for the flags.
void mushroomMixup_ToadModelInit(u16 modelId) {
    Hu3DMotionAttrChange(modelId, 1, 1);
    Hu3DModelVtxBufferCopy(modelId);
}

// Loads the textures of the mushrooms.
void mushroomMixup_MushroomTexLoad(void) {
    LoadFormBinary(DataRead(0x2C0001), 0x20D);
}

// Gives a mushroom its color.
void mushroomMixup_MushroomTexSet(u16 modelId, s32 color) {
    char *names[7] = { "32mt001_DEF", "32mt002_DEF", "32mt004_DEF", "32mt003_DEF", "32mt005_DEF", "32mt006_DEF", "32mt009_DEF" };

    if ((u32) color < 7) {
        Hu3DModelTexReplace(modelId, (s32) names[0], (s32) names[color]);
        Hu3DModelRemakeStatic(modelId);
    }
}

// Plays a sound.
void mushroomMixup_SoundPlay(s16 sound) {
    PlaySound(sound);
}

// Sets the colors of the two flags and moves Toad. Returns 0 when the motion of this step is over.
s32 mushroomMixup_FlagMotion(u8 modelId, u8 step, u8 isRestart, u8 leftColor, u8 rightColor) {
    s16 colors[7][3] = { { 164, 12, 12 }, { 44, 33, 188 }, { 90, 204, 29 }, { 220, 190, 18 }, { 136, 183, 226 }, { 220, 110, 128 }, { 5, 5, 5 } };
    HmfModel *model;

    model = &HmfModelData[modelId];
    Hu3DModelObjVtxColorSet(modelId, (s32) "c100_001-hata_L", (u8) colors[leftColor][0], (u8) colors[leftColor][1], (u8) colors[leftColor][2], 1);
    Hu3DModelObjVtxColorSet(modelId, (s32) "c100_001-hata_R", (u8) colors[rightColor][0], (u8) colors[rightColor][1], (u8) colors[rightColor][2], 0);
    if (isRestart == 0) {
        switch (step) {
        case 0:
            model->motionSpeed = 1.5f;
            if (model->motionTime > Hu3DMotionData[model->motionNo].endTime / 4) {
                return 0;
            }
            break;
        case 1:
            if (model->motionTime > Hu3DMotionData[model->motionNo].endTime / 2) {
                return 0;
            }
            break;
        case 2:
            model->motionSpeed = 1.5f;
            if (model->motionTime > (Hu3DMotionData[model->motionNo].endTime / 4) * 3) {
                return 0;
            }
            break;
        case 3:
            if (model->motionTime >= Hu3DMotionData[model->motionNo].endTime) {
                return 0;
            }
            break;
        }
    } else if (step != 0) {
        model->motionTime = model->motionStart;
    }
    model->motionAttr &= 0xFFFE;
    model->motionTime = Hu3DMotionTimeNext((s32) &Hu3DMotionData[model->motionNo], model->motionAttr, model->motionTime, model->motionStart, model->motionSpeed);
    Hu3DMotionAttrChange(modelId, 1, 1);
    return 1;
}

// Returns 1 if all mushrooms have stopped.
s32 mushroomMixup_MushroomStopCheck(void) {
    s32 index;
    s32 flags;

    index = 0; // goes from 0 -> 6

    // check if all flags are 1(?)
    flags = mushroomMixup_MushroomsStopped; // is mushroomMixup_MushroomsStopped a 1-byte array of length 6?
    for (; index < NUM_OF_MUSHROOMS; index++) {
        if (!((flags >> index) & 1)) {
            return FALSE;
        }
    }
    return TRUE;
}

// Toad raises and lowers the flags in turn: left up, left down, right up, right down. When a flag goes down, the mushrooms sink.
void mushroomMixup_ToadMain(omObjData *obj) {
    u16 model;
    u16 i;

    if (mgPlayStat != 1) {
        return;
    }
    model = obj->model[0];
    if (mushroomMixup_FlagStep == 0) {
        if ((u16) mushroomMixup_MushroomStopCheck() == 0) {
            return;
        }
        if (mushroomMixup_IsStepStarted == 0) {
            mushroomMixup_IsWaterSoundDone = 0;
            mushroomMixup_IsTurned = 0;
            mushroomMixup_SoundTimer = 0;
            mushroomMixup_IsStepStarted = 1;
            mushroomMixup_Unused = 0;
        }
        if (mushroomMixup_SoundTimer++ == 5) {
            mushroomMixup_SoundPlay(0x28D);
        }
        if ((u16) mushroomMixup_FlagMotion(model, mushroomMixup_FlagStep, 0, mushroomMixup_FlagColor, mushroomMixup_NextColor) != 0) {
            return;
        }
        if (mushroomMixup_Unused == 0 && mushroomMixup_RoundNum != 0) {
            mushroomMixup_Unused = 1;
        }
        if (mushroomMixup_StepTimer <= 0) {
            mushroomMixup_StepTimer++;
            return;
        }
        mushroomMixup_ShownColor = mushroomMixup_FlagColor;
        for (i = 0; i < 4; i++) {
            mushroomMixup_Coms[i].color = mushroomMixup_ShownColor;
            mushroomMixup_Coms[i].flags &= 0xFFF9;
            switch (mushroomMixup_Coms[i].level) {
            case 0:
                mushroomMixup_Coms[i].waitTimer = 40;
                break;
            case 1:
                mushroomMixup_Coms[i].waitTimer = 25;
                break;
            case 2:
                mushroomMixup_Coms[i].waitTimer = 10;
                break;
            case 3:
                mushroomMixup_Coms[i].waitTimer = 0;
                break;
            }
        }
        mushroomMixup_IsStepStarted = 0;
        mushroomMixup_StepTimer = 0;
        if (mushroomMixup_FlagTime > 0) {
            mushroomMixup_MushroomExtraSpeed += 0.0f;
        } else {
            mushroomMixup_MushroomExtraSpeed += 1.5f;
        }
        if (mushroomMixup_MushroomExtraSpeed > 50.0f) {
            mushroomMixup_MushroomExtraSpeed = 50.0f;
        }
        for (i = 0; i < 7; i++) {
            (mushroomMixup_Mushrooms + i)->speed = -5.0f - mushroomMixup_MushroomExtraSpeed;
        }
        mushroomMixup_FlagStep++;
    }
    if (mushroomMixup_FlagStep == 1) {
        if (mushroomMixup_StepTimer < mushroomMixup_FlagTime) {
            mushroomMixup_StepTimer++;
            return;
        }
        if (mushroomMixup_IsStepStarted == 0) {
            mushroomMixup_IsMoveSoundDone = 0;
            mushroomMixup_IsStepStarted = 1;
        }
        mushroomMixup_SafeColor = mushroomMixup_FlagColor;
        mushroomMixup_MushroomsStopped = 0;
        if ((u16) mushroomMixup_FlagMotion(model, mushroomMixup_FlagStep, 0, mushroomMixup_FlagColor, mushroomMixup_NextColor) != 0) {
            return;
        }
        if (mushroomMixup_IsNextColorSet == 0) {
            mushroomMixup_FlagColor = mushroomMixup_NextColor;
            mushroomMixup_NextColor = rand8() % 7;
            if (mushroomMixup_NextColor == mushroomMixup_FlagColor) {
                mushroomMixup_NextColor++;
            }
            if (mushroomMixup_NextColor >= 7) {
                mushroomMixup_NextColor = 0;
            }
            mushroomMixup_IsNextColorSet = 1;
        }
        if (mushroomMixup_FlagTime > 0) {
            mushroomMixup_FlagTime -= 12;
        }
        mushroomMixup_IsStepStarted = 0;
        mushroomMixup_StepTimer = 0;
        mushroomMixup_IsNextColorSet = 0;
        mushroomMixup_RoundNum++;
        mushroomMixup_FlagStep++;
    }
    if (mushroomMixup_FlagStep == 2) {
        if ((u16) mushroomMixup_MushroomStopCheck() == 0) {
            return;
        }
        if (mushroomMixup_IsStepStarted == 0) {
            mushroomMixup_IsWaterSoundDone = 0;
            mushroomMixup_IsTurned = 0;
            mushroomMixup_SoundTimer = 0;
            mushroomMixup_IsStepStarted = 1;
            mushroomMixup_Unused = 0;
        }
        if (mushroomMixup_SoundTimer++ == 5) {
            mushroomMixup_SoundPlay(0x28D);
        }
        if ((u16) mushroomMixup_FlagMotion(model, mushroomMixup_FlagStep, 0, mushroomMixup_NextColor, mushroomMixup_FlagColor) != 0) {
            return;
        }
        if (mushroomMixup_Unused == 0) {
            mushroomMixup_Unused = 1;
        }
        if (mushroomMixup_StepTimer <= 0) {
            mushroomMixup_StepTimer++;
            return;
        }
        mushroomMixup_ShownColor = mushroomMixup_FlagColor;
        for (i = 0; i < 4; i++) {
            mushroomMixup_Coms[i].color = mushroomMixup_ShownColor;
            mushroomMixup_Coms[i].flags &= 0xFFF9;
            switch (mushroomMixup_Coms[i].level) {
            case 0:
                mushroomMixup_Coms[i].waitTimer = 40;
                break;
            case 1:
                mushroomMixup_Coms[i].waitTimer = 25;
                break;
            case 2:
                mushroomMixup_Coms[i].waitTimer = 10;
                break;
            case 3:
                mushroomMixup_Coms[i].waitTimer = 0;
                break;
            }
        }
        mushroomMixup_IsStepStarted = 0;
        mushroomMixup_StepTimer = 0;
        if (mushroomMixup_FlagTime > 0) {
            mushroomMixup_MushroomExtraSpeed += 0.0f;
        } else {
            mushroomMixup_MushroomExtraSpeed += 1.5f;
        }
        if (mushroomMixup_MushroomExtraSpeed > 50.0f) {
            mushroomMixup_MushroomExtraSpeed = 50.0f;
        }
        for (i = 0; i < 7; i++) {
            (mushroomMixup_Mushrooms + i)->speed = -5.0f - mushroomMixup_MushroomExtraSpeed;
        }
        mushroomMixup_FlagStep++;
    }
    if (mushroomMixup_FlagStep == 3) {
        if (mushroomMixup_StepTimer < mushroomMixup_FlagTime) {
            mushroomMixup_StepTimer++;
            return;
        }
        if (mushroomMixup_IsStepStarted == 0) {
            mushroomMixup_IsMoveSoundDone = 0;
            mushroomMixup_IsStepStarted = 1;
        }
        mushroomMixup_SafeColor = mushroomMixup_FlagColor;
        mushroomMixup_MushroomsStopped = 0;
        if ((u16) mushroomMixup_FlagMotion(model, mushroomMixup_FlagStep, 0, mushroomMixup_NextColor, mushroomMixup_FlagColor) != 0) {
            return;
        }
        if (mushroomMixup_IsNextColorSet == 0) {
            mushroomMixup_FlagColor = mushroomMixup_NextColor;
            mushroomMixup_NextColor = rand8() % 7;
            if (mushroomMixup_NextColor == mushroomMixup_FlagColor) {
                mushroomMixup_NextColor++;
            }
            if (mushroomMixup_NextColor >= 7) {
                mushroomMixup_NextColor = 0;
            }
            mushroomMixup_IsNextColorSet = 1;
        }
        mushroomMixup_FlagMotion(model, mushroomMixup_FlagStep, 1, mushroomMixup_FlagColor, mushroomMixup_NextColor);
        if (mushroomMixup_FlagTime > 0) {
            mushroomMixup_FlagTime -= 12;
        }
        mushroomMixup_IsStepStarted = 0;
        mushroomMixup_IsNextColorSet = 0;
        mushroomMixup_StepTimer = 0;
        mushroomMixup_RoundNum++;
        mushroomMixup_FlagStep = 0;
    }
}

// A mushroom sinks and comes up again. The one with the color of the flag stays.
void mushroomMixup_MushroomMain(omObjData *obj) {
    Mushroom *mushroom;
    u8 no;
    s32 bit;

    if (mgPlayStat == 2) {
        Hu3DModelAttrChange(obj->model[0], 0x1C00, 0x400);
        HmfModelData[obj->model[0]].hmf->sortNo = 1;
    } else if (mgPlayStat == 1) {
        mushroom = &mushroomMixup_Mushrooms[obj->work[0]];
        if (((mushroomMixup_PlayersInWater == 0) || ((u16) mushroom->state == 2)) && (no = obj->work[0], ((mushroomMixup_MushroomsStopped >> no) & 1) == 0)) {
            if ((mushroom->color & 7) == mushroomMixup_SafeColor) {
                bit = 1;
                bit <<= no;
                mushroomMixup_MushroomsStopped |= bit;
                return;
            }
            if (obj->trans.y < -620.0f) {
                if (mushroomMixup_IsTurned == 0) {
                    mushroomMixup_IsTurned = 1;
                    *(s32 *) ((s32) mushroomMixup_MushroomBase + 0x12) = 0;
                    mushroomMixup_IsRising = 0;
                }
                mushroom->speed = mushroomMixup_MushroomExtraSpeed + 10.0f;
            }
            if ((mushroomMixup_PlayersInWater == 0) || ((u16) mushroom->state == 2)) {
                if ((mushroomMixup_IsRising == 0) && (obj->trans.y > -520.0f)) {
                    mushroomMixup_IsRising = 1;
                }
                if ((mushroomMixup_IsMoveSoundDone == 0) && (mushroomMixup_MushroomsStopped == 0)) {
                    mushroomMixup_IsMoveSoundDone = 1;
                    mushroomMixup_SoundPlay(0x28F);
                }
                obj->trans.y += mushroom->speed;
                mushroom->state = 2;
                if (mushroom->speed > 0.0f) {
                    if (obj->trans.y < -400.0f) {
                        mushroom->state = 1;
                    }
                }
                if (obj->trans.y > mushroom->topY) {
                    bit = 1;
                    bit <<= obj->work[0];
                    mushroomMixup_MushroomsStopped |= bit;
                    obj->trans.y = mushroom->topY;
                    mushroom->state = 0;
                }
            }
        }
    }
}

// Returns 1 if a player has fallen into the water.
u8 mushroomMixup_PlayerOutCheck(omObjData* obj) {
    s32 isOut;

    isOut = 0;
    if ((obj->trans.y < 50.0f) && (obj->work[2] != 1)) {
        obj->work[2] = 1;
    }
    if (obj->work[2] != 0) {
        isOut = 1;
    }
    return isOut;
}

// A player in the water: splash, then sinks slowly.
void mushroomMixup_PlayerSink(omObjData *obj) {
    PlayerWork *work;
    f32 y;
    s16 time;
    u8 no;

    work = obj->data;
    no = obj->work[0];
    time = *(&mushroomMixup_SinkTimes[no]) + 1;
    *(&mushroomMixup_SinkTimes[no]) = time;
    if (time == 1) {
        mushroomMixup_PlayersInWater |= time << no;
        mushroomMixup_FishCalls |= time << no;
        mushroomMixup_SoundPlay(0x292);
        omVibrate(work->playerNo, 0x14, 0, 0x14);
        Hu3DModelAttrChange(obj->model[2], 4, 0);
        HmfSprFrameSet(work->splash, 0);
        HmfSprAlphaSet(work->splash, 0xC8);
        HmfSprAttrChange(work->splash, 4, 4);
        Hu3DModelPosSet(obj->model[2], obj->trans.x, obj->trans.y + 100.0f, obj->trans.z + 180.0f);
        Hu3DModelScaleSet(obj->model[2], 6.0f, 6.0f, 6.0f);
        work->speed = MgSpeedStop;
        Hu3DModelAttrChange(obj->model[1], 4, 4);
    }
    if (obj->work[1] == 0) {
        obj->work[1] = 1;
        MgPlayerMotionForce((s32) obj, 0x10);
        MgPlayerMotionUpdate(obj);
    }
    y = obj->trans.y;
    if (y > 50.0f) {
        obj->trans.y = y - 1.5f;
        MgObjTransSet((s32) obj, obj->trans.x, obj->trans.y, obj->trans.z);
    }
}

// Returns 1 if a player stands on the ground, or if the number is 4.
s32 mushroomMixup_PlayerStandCheck(u16 no) {
    PlayerWork *work;
    s32 index;
    s32 state;
    s32 isStanding;

    if (no == 4) {
        return 1;
    }
    index = no;
    work = mushroomMixup_PlayerWorks[index];
    state = MgPlayerStateGet((s32) mushroomMixup_PlayerObjs[index]);
    isStanding = 0;
    if (work->velY == 1000.0f) {
        isStanding = (state & 6) != 0;
    }
    return isStanding;
}

// Returns the number of the last player, 4 if nobody is left, or -1 if the game goes on.
s32 mushroomMixup_WinnerGet(void) {
    omObjData *obj;
    PlayerWork *work;
    u16 i;
    u16 num;
    s8 isOver;
    s8 winner;

    winner = -1;
    isOver = 1;
    for (i = 0, num = 0; i < 4; i++) {
        obj = mushroomMixup_PlayerObjs[i];
        if (obj->work[2] == 0) {
            num++;
        }
    }
    if (num < 2) {
        for (i = 0; i < 4; i++) {
            obj = mushroomMixup_PlayerObjs[i];
            work = mushroomMixup_PlayerWorks[i];
            if (obj->work[2] == 0) {
                break;
            }
        }
        if ((i < 4) && ((u32) ((u8) work->floorNo - 2) < 7) && !(u16) mushroomMixup_MushroomStopCheck()) {
            if ((*(u16 *) ((s32) mushroomMixup_MushroomBase + (work->floorNo * 0x24)) & 7) != mushroomMixup_SafeColor) {
                isOver = 0;
            }
        }
        if ((isOver != 0) & (num == 1)) {
            mushroomMixup_IsControlOff = 1;
        }
        if ((u8) mushroomMixup_PlayerStandCheck(i) == 0) {
            isOver = 0;
        }
        if (isOver != 0) {
            if (i == 4) {
                if (((u16) mushroomMixup_Mushrooms[0].state == 2) && (((omObjData *) mushroomMixup_Mushrooms[0].obj)->trans.y >= -620.0f)) {
                    i = -1;
                }
                if (((u16) mushroomMixup_Mushroom2[0].state == 2) && (((omObjData *) mushroomMixup_Mushroom2[0].obj)->trans.y >= -620.0f)) {
                    i = -1;
                }
                winner = i;
            } else {
                work = mushroomMixup_PlayerWorks[i];
                MgFloorSlowdownSet(obj, 0.0f);
                work->speed = 0.0f;
                if (mushroomMixup_OverCount < 3) {
                    mushroomMixup_OverCount++;
                    i = -1;
                }
                winner = i;
            }
        } else {
            mushroomMixup_OverCount = 0;
        }
    }
    if ((_CheckFlag(FLAG_ISLAND) != 0) && (winner == -1)) {
        obj = mushroomMixup_PlayerObjs[0];
        if (obj->work[2] != 0) {
            mushroomMixup_IsControlOff = 1;
            i = 0;
            if (((u16) mushroomMixup_Mushrooms[0].state == 2) && (((omObjData *) mushroomMixup_Mushrooms[0].obj)->trans.y >= -620.0f)) {
                i = 1;
            }
            if (((u16) mushroomMixup_Mushroom2[0].state == 2) && (((omObjData *) mushroomMixup_Mushroom2[0].obj)->trans.y >= -620.0f)) {
                i = 1;
            }
            if (i == 0) {
                winner = 4;
            }
        }
    }
    return winner;
}

// Unused in the game: has no code in it.
void mushroomMixup_DoNothing(void) {
}

// Notes whether a player is a computer player, and how strong.
void mushroomMixup_ComInit(omObjData *obj) {
    ComData *com;
    u8 playerNo;

    playerNo = obj->work[0];
    com = &mushroomMixup_Coms[playerNo];
    if (GwPlayer[playerNo].flags & 1) {
        com->flags |= 1;
        com->level = GwPlayer[playerNo].cpu_difficulty;
    }
}

// Computer: turns by 45 degrees if another player is in the way.
f32 mushroomMixup_ComAvoidAngleGet(omObjData *obj, f32 x, f32 z) {
    PlayerWork *work = obj->data;
    Vec vec;
    f32 otherAngle;
    f32 angle;
    f32 result;
    f32 diff;
    f32 turn;
    omObjData *other;
    s8 otherNo;
    Vec *loc_p;

    loc_p = &vec;
    result = 0.0f;
    otherNo = work->hitObjNo;
    if (otherNo != -1) {
        other = MgPlayerObjs[otherNo];
        HuVecCopyXYZ(loc_p, x, 0.0f, z);
        vec.x -= obj->trans.x;
        vec.y -= 0.0f;
        vec.z -= obj->trans.z;
        angle = HuAngleWrap(atan2df(vec.x, vec.z));
        HuVecCopyXYZ(loc_p, other->trans.x, 0.0f, other->trans.z);
        vec.x -= obj->trans.x;
        vec.y -= 0.0f;
        vec.z -= obj->trans.z;
        otherAngle = HuAngleWrap(atan2df(vec.x, vec.z));
        if (ABS(angle - otherAngle) > 180.0f) {
            turn = -45.0f;
            diff = angle - otherAngle;
        } else {
            turn = 45.0f;
            diff = angle - otherAngle;
        }
        if (diff < 0.0f) {
            turn = -turn;
        }
        result += turn;
    }
    return result;
}

// Computer: runs and jumps to the mushroom with the color of the flag.
// The goto is used because both ways of choosing a mushroom end in the same steps.
void mushroomMixup_ComMain(omObjData *self) {
    Vec3f vec2;
    Vec3f *dir;
    PlayerWork *work;
    ComData *com;
    omObjData *obj;
    f32 angle;
    u16 no;
    u16 mushroomNo;
    u16 color;
    u16 hit;
    u16 i;

    work = self->data;
    MgPlayerStateGet((s32) self);
    no = self->work[0];
    com = &mushroomMixup_Coms[no];
    dir = &vec2;
    if (com->flags & 1) {
        mushroomNo = com->mushroomNo;
        ContBtn[GwPlayer[no].port] = 0;
        ContBtnTrg[GwPlayer[no].port] = 0;
        ContStkX[GwPlayer[no].port] = 0;
        ContStkY[GwPlayer[no].port] = 0;
        if (mushroomMixup_PlayersInWater != 0 && (com->flags & 2)) {
            com->flags &= ~2;
            com->state = 0;
            for (i = 0; i < 7; i++) {
                if ((mushroomMixup_Mushrooms[i].color & 7) == mushroomMixup_SafeColor) {
                    break;
                }
            }
            com->mushroomNo = i;
            mushroomNo = i;
            com->color = mushroomMixup_Mushrooms[i].color & 7;
        }
        switch (com->state) {
        case 0:
            if (com->waitTimer != 0) {
                com->waitTimer--;
                com->stickX = 0;
                com->stickY = 0;
                break;
            }
            dir->x = mushroomMixup_Mushrooms[mushroomNo].x;
            dir->y = 0.0f;
            dir->z = mushroomMixup_Mushrooms[mushroomNo].z;
            dir->x -= self->trans.x;
            dir->z -= self->trans.z;
            for (i = 0; i < 7; i++) {
                if (mushroomMixup_Mushrooms[i].floorNo == work->floorNo) {
                    break;
                }
            }
            color = mushroomMixup_Mushrooms[i].color & 7;
            if (i >= 7 || com->color == color) {
                if (mushroomMixup_IsRising != 0 && mushroomMixup_Mushrooms[0].speed > 0.0f && !(com->flags & 2) && mushroomMixup_PlayersInWater == 0 && (com->level == 2 || com->level == 3)) {
                    com->flags |= 2;
                    com->mushroomNo = 0;
                    mushroomNo = 0;
                    com->color = mushroomMixup_Mushrooms[0].color & 7;
                    goto jump;
                } else {
                    if (!(HuVecGetLength3F(dir) > 50.0f)) {
                        return;
                    }
                    if (com->flags & 4) {
                        return;
                    }
                    if (work->hitObjNo != -1) {
                        com->flags |= 4;
                    }
                    angle = atan2df(dir->x, dir->z);
                    angle += mushroomMixup_ComAvoidAngleGet(self, mushroomMixup_Mushrooms[mushroomNo].x, mushroomMixup_Mushrooms[mushroomNo].z);
                    com->stickX = sindf(angle) * 60.0f;
                    com->stickY = cosdf(angle) * 60.0f;
                }
            } else {
                for (i = 0; i < 7; i++) {
                    if ((mushroomMixup_Mushrooms[i].color & 7) == com->color) {
                        break;
                    }
                }
                com->mushroomNo = i;
                mushroomNo = i;
jump:
                angle = atan2df(dir->x, dir->z);
                angle += mushroomMixup_ComAvoidAngleGet(self, mushroomMixup_Mushrooms[mushroomNo].x, mushroomMixup_Mushrooms[mushroomNo].z);
                com->stickX = sindf(angle) * 60.0f;
                com->stickY = cosdf(angle) * 60.0f;
                com->state = 1;
            }
            break;
        case 1:
            if (com->waitTimer != 0) {
                com->waitTimer--;
                com->stickX = 0;
                com->stickY = 0;
                break;
            }
            dir->y = 0.0f;
            dir->x = mushroomMixup_Mushrooms[com->mushroomNo].x;
            dir->z = mushroomMixup_Mushrooms[com->mushroomNo].z;
            dir->x -= self->trans.x;
            dir->z -= self->trans.z;
            angle = atan2df(dir->x, dir->z);
            if (HuVecGetLength3F(dir) < 300.0f && self->trans.y < ((omObjData *) mushroomMixup_Mushrooms[com->mushroomNo].obj)->trans.y + 490.0f) {
                com->buttonTrg |= 0x8000;
                com->button = (u16) com->button | 0x8000;
                com->timer = 10;
                com->jumpX = self->trans.x;
                com->jumpZ = self->trans.z;
                com->state = 2;
            } else {
                angle += mushroomMixup_ComAvoidAngleGet(self, mushroomMixup_Mushrooms[com->mushroomNo].x, mushroomMixup_Mushrooms[com->mushroomNo].z);
                com->state = 0;
            }
            com->stickX = sindf(angle) * 60.0f;
            com->stickY = cosdf(angle) * 60.0f;
            break;
        case 2:
            dir->y = 0.0f;
            for (i = 0, hit = 100; i < 4; i++) {
                if (i != no) {
                    obj = mushroomMixup_PlayerObjs[i];
                    dir->x = obj->trans.x;
                    dir->z = obj->trans.z;
                    dir->x -= self->trans.x;
                    dir->z -= self->trans.z;
                    if (HuVecGetLength3F(dir) <= work->radius + mushroomMixup_PlayerWorks[i]->radius && hit == 100) {
                        hit = i;
                        angle = atan2df(dir->x, dir->z);
                        com->stickX = -(sindf(angle) * 60.0f);
                        com->stickY = -(cosdf(angle) * 60.0f);
                    }
                }
            }
            HuVecCopyXYZ(dir, self->trans.x, 0.0f, self->trans.z);
            dir->x -= ((omObjData *) mushroomMixup_Mushrooms[com->mushroomNo].obj)->trans.x;
            dir->y -= 0.0f;
            dir->z -= ((omObjData *) mushroomMixup_Mushrooms[com->mushroomNo].obj)->trans.z;
            if (HuVecGetLength3F(dir) < 100.0f) {
                com->buttonTrg |= 0x2000;
                com->state = 0;
                break;
            }
            com->jumpX = self->trans.x;
            com->jumpZ = self->trans.z;
            com->buttonTrg = 0;
            if (com->timer == 0) {
                com->button = 0;
                if (work->floorNo != -1) {
                    com->stickX = 0;
                    com->stickY = 0;
                    com->state = 0;
                }
            } else {
                com->timer--;
            }
            break;
        case 4:
            com->state = 0;
            break;
        }
        ContBtn[GwPlayer[no].port] = com->button;
        ContBtnTrg[GwPlayer[no].port] = com->buttonTrg;
        ContStkX[GwPlayer[no].port] = com->stickX;
        ContStkY[GwPlayer[no].port] = -com->stickY;
    }
}

// Moves the camera to the winner.
void mushroomMixup_WinnerCameraMain(omObjData* obj) {
    if (mushroomMixup_CameraTimer != 0) {
        Center.x += mushroomMixup_CameraStepX;
        Center.y += mushroomMixup_CameraStepY;
        Center.z += mushroomMixup_CameraStepZ;
        CZoom += mushroomMixup_CameraStepZoom;
        mushroomMixup_CameraTimer--;
    }
    else {
        obj->func_ptr = NULL;
    }
}

// Turns the winner to the front and sets the way of the camera.
void mushroomMixup_WinnerCameraInit(omObjData *obj) {
    PlayerWork *work;
    omObjData *player;

    player = mushroomMixup_PlayerObjs[mushroomMixup_Winner];
    work = mushroomMixup_PlayerWorks[mushroomMixup_Winner];
    work->speed = 0.0f;
    work->angle = 0.0f;
    HuMtxRotXYZF(HmfModelData[player->model[0]].mtx[0], work->angle, work->angle, work->angle);
    mushroomMixup_CameraTimer = 0x1B;
    mushroomMixup_CameraStepX = (player->trans.x - Center.x) / 27.0f;
    mushroomMixup_CameraStepY = (player->trans.y - Center.y) / 27.0f;
    mushroomMixup_CameraStepZ = (player->trans.z - Center.z) / 27.0f;
    mushroomMixup_CameraStepZoom = (1300.0f - CZoom) / 27.0f;
    obj->func_ptr = mushroomMixup_WinnerCameraMain;
}

// Puts one of the models of an object to its place.
void mushroomMixup_ModelPosSet(omObjData *obj, s32 modelNo) {
    Hu3DModelPosSet(obj->model[modelNo], obj->trans.x, obj->trans.y, obj->trans.z);
}

// Runs a player every frame.
void mushroomMixup_PlayerMain(omObjData *obj) {
    s32 no;
    PlayerWork *work;
    ComData *com;
    Mushroom *mushroom;

    no = obj->work[0];
    work = obj->data;
    com = &mushroomMixup_Coms[no];
    com->savedButton = ContBtn[GwPlayer[no].port];
    com->savedButtonTrg = ContBtnTrg[GwPlayer[no].port];
    com->savedStickX = ContStkX[GwPlayer[no].port];
    com->savedStickY = ContStkY[GwPlayer[no].port];
    if ((mushroomMixup_PlayerOutCheck(obj)) == 0) {
        mushroomMixup_ComMain(obj);
        ContBtnTrg[GwPlayer[no].port] &= ~0x4000;
        if (mushroomMixup_IsControlOff != 0) {
            ContBtn[GwPlayer[no].port] = 0;
            ContBtnTrg[GwPlayer[no].port] = 0;
            ContStkX[GwPlayer[no].port] = 0;
            ContStkY[GwPlayer[no].port] = 0;
            work->speed = 0.0f;
        }
        if (work->floorNo >= 2 && work->floorNo < 9) {
            mushroom = &mushroomMixup_Mushrooms[work->floorNo - 2];
            if ((mushroom->color & 7) != mushroomMixup_SafeColor && mushroomMixup_PlayersInWater == 0 && (u16) mushroom->state == 2 && mushroom->speed < 0.0f) {
                if (mushroomMixup_VibrateTimers[obj->work[0]] == 0) {
                    mushroomMixup_VibrateTimers[obj->work[0]] = 12;
                    omVibrate(work->playerNo, 2, 3, 10);
                } else {
                    mushroomMixup_VibrateTimers[obj->work[0]] -= 1;
                }
            }
        }
        MgPlayerMain(obj);
        ContBtn[GwPlayer[no].port] = com->savedButton;
        ContBtnTrg[GwPlayer[no].port] = com->savedButtonTrg;
        ContStkX[GwPlayer[no].port] = com->savedStickX;
        ContStkY[GwPlayer[no].port] = com->savedStickY;
        mushroomMixup_PlayerOutCheck(obj);
    } else {
        mushroomMixup_PlayerSink(obj);
    }
}

// Unused in the game: before the start, a player runs to another one and hits.
void mushroomMixup_PlayerIntroUnused(omObjData *obj) {
    Vec3f d;
    Vec3f *dir;
    PlayerWork *work;
    ComData *com;
    ComData *otherCom;
    f32 *otherWork;
    omObjData *other;
    f32 angle;
    s32 no;

    no = obj->work[0];
    work = obj->data;
    other = MgPlayerObjs[obj->work[3]];
    otherWork = other->data;
    com = &mushroomMixup_Coms[no];
    otherCom = &mushroomMixup_Coms[obj->work[3]];
    com->savedButton = ContBtn[GwPlayer[no].port];
    com->savedButtonTrg = ContBtnTrg[GwPlayer[no].port];
    com->savedStickX = ContStkX[GwPlayer[no].port];
    com->savedStickY = ContStkY[GwPlayer[no].port];
    com->stickX = com->stickY = 0;
    com->buttonTrg = 0;
    dir = &d;
    switch (com->state) {
    case 0:
        HuVecCopyXYZ(dir, other->trans.x, 0.0f, other->trans.z);
        dir->x -= obj->trans.x;
        dir->y -= 0.0f;
        dir->z -= obj->trans.z;
        if (HuVecGetLength3F(dir) > 100.0f) {
            angle = HuAngleWrap(atan2df(dir->x, dir->z));
            com->stickX = sindf(angle) * 60.0f;
            com->stickY = cosdf(angle) * 60.0f;
        } else {
            com->buttonTrg |= 0x4000;
            if (otherCom->state == 1) {
                otherCom->state = 2;
                otherCom->timer = 10;
            }
            com->timer = 10;
            com->state = 3;
        }
        break;
    case 1:
        break;
    case 2:
        if (com->timer != 0) {
            com->timer--;
        }
        if (MgPlayerStateGet(mushroomMixup_PlayerObjs[no]) & 2) {
            if (com->timer == 0) {
                com->state = 0;
            }
        }
        break;
    case 3:
        if (com->timer != 0) {
            com->timer--;
        }
        if (otherWork[0x10] == 0.0f) {
            if (com->timer == 0) {
                com->state = 4;
            }
        }
        break;
    }
    ContBtnTrg[GwPlayer[no].port] = com->buttonTrg;
    ContStkX[GwPlayer[no].port] = com->stickX;
    ContStkY[GwPlayer[no].port] = -com->stickY;
    MgPlayStatGameSet();
    MgPlayStatUpdate();
    MgPlayerMain(obj);
    MgPlayStatInitSet();
    MgPlayStatUpdate();
    ContBtn[GwPlayer[no].port] = com->savedButton;
    ContBtnTrg[GwPlayer[no].port] = com->savedButtonTrg;
    ContStkX[GwPlayer[no].port] = com->savedStickX;
    ContStkY[GwPlayer[no].port] = com->savedStickY;
    if ((com->state == 4) && (otherCom->state == 4)) {
        HuAudFXStop(work->unk_B3);
        obj->func_ptr = mushroomMixup_PlayerMain;
    }
}

// Shows the mushrooms, then moves back so that Toad can be seen too.
void mushroomMixup_CameraMain(omObjData* obj) {
    u8 time;
    u8 moveTime;

    switch (obj->work[0]) {
    case 0:
        time = obj->work[1];
        obj->work[1] = time + 1;
        if (time >= 0x2E) {
            obj->work[0] = 1;
            obj->work[1] = 0;
        }
        CZoom = 2766.0f;
        CRot.x = 309.0f;
        CRot.y = 0.0f;
        CRot.z = 0.0f;
        Center.x = 4.0f;
        Center.y = 188.0f;
        Center.z = -219.0f;
        return;
    case 1:
        moveTime = obj->work[1];
        obj->work[1] = moveTime + 1;
        if (moveTime < 0x1E) {
            CZoom += 36.666668f;
            Center.x += 2.0f;
            return;
        }
        obj->work[0] = 2;
    case 2:
        CZoom = 3866.0f;
        CRot.x = 309.0f;
        CRot.y = 0.0f;
        CRot.z = 0.0f;
        Center.x = 64.0f;
        Center.y = 188.0f;
        Center.z = -214.0f;
        obj->func_ptr = NULL;
        return;
    }
}

// Starts the camera.
void mushroomMixup_CameraInit(omObjData* obj) {
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->func_ptr = &mushroomMixup_CameraMain;
}
