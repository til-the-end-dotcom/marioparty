// Shell Game, a minigame for one player: everything but the player.
// Koopa Troopas show their chests, hide in their shells and change places. The player has ten seconds to choose the shell with the coins: ten coins
// for the right one, and five are lost for a wrong one.
#include "common.h"
#include "ShellGame.h"

u32 shellGame_RandSeed = 0x19971204;
s16 shellGame_IsPlaying = 1; // until the player has chosen or the time is up
s16 shellGame_IsChoosing = 0;
s16 shellGame_IsKoopaJumping = 0; // after a ground pound
f32 shellGame_KoopaVelY = 0.0f;
s16 shellGame_EndStep = 0;
s16 shellGame_EndTimer = 0;
s16 shellGame_IsCameraMoving = 0;
s16 shellGame_CameraTimer = 0;
s16 shellGame_IslandEndStep = 0;
u16 shellGame_IsDizzyNew = 1;
u16 shellGame_BgBufNo = 0;
s16 shellGame_ShuffleNo = 0;
s16 shellGame_SwapCount = 0;
s16 shellGame_SpinSound = 0;
u32 shellGame_SpinTime = 0;
f32 shellGame_SpinAccel = 0.0f;
f32 shellGame_SpinSpeed = 0.0f;
omObjData *shellGame_TouchObj = NULL;
omObjData *shellGame_HitObj = NULL;
s16 shellGame_IsComChoiceNew = 1;
s16 shellGame_ComChoice = 0;
f32 shellGame_WalkAngle = 0.0f;
f32 shellGame_WalkSpeed = 0.0f;
u16 shellGame_WalkTimer = 0;
f32 shellGame_PlayerAngle = 0.0f;
s16 shellGame_BounceStep = 0;

// Sets up the minigame.
void shellGame_OvlEntry(void) {
    u8 camIndex;
    HuCamera *camera;

    Hu3DAnimInit(50);
    omInitObjMan(50, 0);
    omSysObjInit();
    HmfSprInit(0x40);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    HmfLightColorSet(0, 160, 120, 120);
    HmfLightColorSet(1, 255, 168, 168);
    HmfLightDirSet(1, -96.0f, 100.0f, 26.0f);
    omCameraInit(1);
    camIndex = omCameraViewAdd();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 4000.0f);
    shellGame_CameraInit();
    shellGame_RandSeedSet(rand8());
    shellGame_EffectInit();
    shellGame_SpillCoinInit();
    shellGame_FlyCoinInit();
    camera = gCameraList;
    shellGame_CameraTan = sindf(camera->fov / 2.0) / cosdf(camera->fov / 2.0);
    guMtxL2F(&shellGame_CameraMtx, (Mtx *)((u8 *)camera + 0x138));
    Hu3DFogSet(933, 1026, 255, 200, 200);
    MgPlayerNum = 0;
    MgFloorObjNum = 0;
    MgObjNum = 0;
    shellGame_GameObj = omAddObj(32, 0, 0, -1, shellGame_GameInit);
    shellGame_PlayerState = 0;
    shellGame_PlayerDemoKind = 0;
    shellGame_TimeLeft = 330;
    shellGame_IsPlaying = 1;
    shellGame_IsTimeUp = 0;
    shellGame_IsTimerEnded = 0;
    shellGame_IsChoosing = 0;
    shellGame_IsKoopaJumping = 0;
    shellGame_KoopaVelY = 0;
    shellGame_IsIsland = 0;
    GMesPreload("\x82\x72\x82\x73\x82\x60\x82\x71\x82\x73", 1);
    GMesPreload("\x82\x65\x82\x68\x82\x6D\x82\x68\x82\x72\x82\x67", 1);
    GMesPreload("\x82\x73\x82\x68\x82\x6C\x82\x64\x82\x74\x82\x6F", 1);
}

// Adds the player, the Koopas and the stage.
void shellGame_GameInit(omObjData* obj) {
    obj->func_ptr = &shellGame_GameMain;
    shellGame_PlayerAdd();
    shellGame_KoopaCreate();
    shellGame_StageCreate();
    if (_CheckFlag(FLAG_ISLAND) != 0) {
        shellGame_IsIsland = 1;
    }
}
// Runs the game until the player has chosen or the time is up.
void shellGame_GameMain(omObjData* obj) {
    shellGame_EffectMain();
    shellGame_SpillCoinMain();
    shellGame_FlyCoinMain();
    shellGame_EffectFlyMain();
    shellGame_ExitCheck(obj);

    if (shellGame_IsChoosing == 1) {
        if (mgPlayStat == shellGame_IsChoosing) {
            if ((shellGame_TimerMain()) == 0) {
                if (MgPlayerObjs[0]->trans.y == 0.0f) {
                    shellGame_TimeLeft = 0;
                    shellGame_PlayerDemoKind = 0;
                    shellGame_IsChoosing = 0;
                    shellGame_IsPlaying = 0;
                    if (shellGame_IsIsland == 0) {
                        shellGame_GameObj->func_ptr = &shellGame_EndMain;
                    } else {
                        HuAudSeqFadeOut(0x28);
                        shellGame_GameObj->func_ptr = &shellGame_IslandEndMain;
                    }
                    shellGame_Result = 5;
                    mgPlayStat = 0;
                    shellGame_IsTimeUp = 1;
                    mgPlayStat = 0;
                }
            }
        }
    }
}

// Frees the memory and leaves.
void shellGame_GameExit(void) {
    u16 i;

    shellGame_SpillCoinFree();
    shellGame_FlyCoinFree();
    HuAudSeqStop();

    for (i = 0; i < Hu3DBufNum; i++) {
        HuMemDirectFree(shellGame_BgGfx[i]);
    }

    omOvlReturnEx(1);
}

// Leaves early when the system asks for it.
void shellGame_ExitCheck(omObjData* obj) {
    if (omSysExitReq == 1) {
        obj->func_ptr = &shellGame_GameExit;
    }
}

// The end: text, coins, music, camera and fade.
void shellGame_EndMain(omObjData *obj) {
    s16 winVoices[6] = { 1105, 1106, 1107, 1108, 1109, 1110 };
    s16 loseVoices[6] = { 1098, 1099, 1100, 1101, 1102, 1103 };
    f32 rate;
    s16 done;

    shellGame_EffectMain();
    shellGame_SpillCoinMain();
    shellGame_FlyCoinMain();
    shellGame_EffectFlyMain();
    shellGame_ExitCheck(obj);
    if (shellGame_IsCameraMoving != 0) {
        if (shellGame_Result == 5) {
            rate = shellGame_CameraTimer / 45.0;
        } else {
            rate = shellGame_CameraTimer / 30.0;
        }
        if (rate > 1.0) {
            rate = 1.0f;
            shellGame_IsCameraMoving = 0;
        }
        shellGame_CameraMove(rate);
        shellGame_CameraTimer++;
    }
    switch (shellGame_EndStep) {
    case 0:
        if (++shellGame_EndTimer >= 0) {
            if (shellGame_IsTimeUp == 0) {
                if (shellGame_Result != 5) {
                    GMesCreate(2);
                } else {
                    GMesCreate(14);
                    GwPlayer[shellGame_PlayerNo].coins_mg -= 5;
                }
            } else {
                GMesCreate(16);
                GwPlayer[shellGame_PlayerNo].coins_mg -= 5;
            }
            shellGame_EndTimer = 0;
            shellGame_EndStep = 1;
        }
        break;
    case 1:
        if ((++shellGame_EndTimer >= 0) && (GMesStatAllGet() == 2)) {
            PlayMusic((shellGame_Result != 5) ? 0x33 : 0x34);
            shellGame_EndTimer = 0;
            shellGame_EndStep = 2;
            shellGame_IsCameraMoving = 1;
        }
        break;
    case 2:
        if (++shellGame_EndTimer >= 0) {
            if (shellGame_Result != 5) {
                shellGame_PlayerDemoKind = 0x309;
            } else {
                shellGame_PlayerDemoKind = 0x14D;
            }
            shellGame_PlayerState = 4;
            shellGame_EndTimer = 0;
            shellGame_EndStep = 3;
        }
        break;
    case 3:
        shellGame_EndTimer++;
        if (shellGame_Result != 5) {
            done = shellGame_EndTimer > 35;
        } else {
            done = shellGame_EndTimer >= 18;
        }
        if (done) {
            if (shellGame_Result != 5) {
                PlaySound(winVoices[shellGame_Character]);
            } else {
                PlaySound(loseVoices[shellGame_Character]);
            }
            shellGame_EndTimer = 0;
            shellGame_EndStep = 4;
        }
        break;
    case 4:
        shellGame_EndTimer++;
        if (shellGame_Result != 5) {
            done = shellGame_EndTimer > 56;
        } else {
            done = shellGame_EndTimer >= 72;
        }
        if (done && (GMesWait() != 1)) {
            InitFadeOut(0, 20);
            HuAudSeqFadeOut(40);
            obj->func_ptr = shellGame_FadeWait;
            shellGame_EndTimer = 0;
            shellGame_EndStep = 5;
        }
        break;
    }
}

// The end in the Minigame Island.
void shellGame_IslandEndMain(omObjData *obj) {
    shellGame_EffectMain();
    shellGame_SpillCoinMain();
    shellGame_FlyCoinMain();
    shellGame_EffectFlyMain();
    shellGame_ExitCheck(obj);
    switch (shellGame_IslandEndStep) {
    case 0:
        GMesCreate(2);
        if ((shellGame_IsTimeUp != 0) || (shellGame_Result == 5)) {
            GwPlayer[shellGame_PlayerNo].coins_mg -= 5;
        }
        shellGame_IslandEndStep++;
        return;
    case 1:
        if (GMesStatAllGet() == 2) {
            shellGame_IslandEndStep++;
            return;
        }
        return;
    default:
        if (GMesWait() == 0) {
            InitFadeOut(0, 0x14);
            HuAudFXAllFadeOut(0x28);
            obj->func_ptr = shellGame_FadeWait;
        }
        break;
    }
}

// Leaves after the fade.
void shellGame_FadeWait(omObjData* obj) {
    if (WipeStatGet() == 0) {
        obj->func_ptr = &shellGame_GameExit;
    }
}

// Sets the camera.
void shellGame_CameraInit(void) {
    CRot.x = -34.26f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = -5.5f;
    Center.y = -81.0f;
    Center.z = 0.0f;
    CZoom = 1328.0f;
}

// Moves the camera to the player.
void shellGame_CameraMove(f32 rate) {
    omObjData* player;

    if (rate == 0.0) {
        player = MgPlayerObjs[0];
        shellGame_CameraStart.x = Center.x;
        shellGame_CameraStart.y = Center.y;
        shellGame_CameraStart.z = Center.z;
        shellGame_CameraGoal.x = player->trans.x;
        shellGame_CameraGoal.y = player->trans.y;
        shellGame_CameraGoal.z = player->trans.z;
        return;
    }
    Center.x = shellGame_CameraStart.x + (rate * (shellGame_CameraGoal.x - shellGame_CameraStart.x));
    Center.y = shellGame_CameraStart.y + (rate * (shellGame_CameraGoal.y - shellGame_CameraStart.y));
    Center.z = shellGame_CameraStart.z + (rate * (shellGame_CameraGoal.z - shellGame_CameraStart.z));
    CZoom = 1328.0 - (rate * 664.0);
}

// Returns a random number below the limit, or any number for 0.
u16 shellGame_RandGet(u16 limit) { //shared overlay function
    shellGame_RandSeed *= 0x19971204;
    shellGame_RandSeed = (shellGame_RandSeed + 0x19760831) >> 0x10;
    if (limit == 0) {
        return shellGame_RandSeed;
    } else {
        return (shellGame_RandSeed % limit);
    }
}

// Changes the seed of the random numbers.
void shellGame_RandSeedSet(u8 value) { //shared overlay function
    shellGame_RandSeed = value + (value * shellGame_RandSeed);
}

// Returns how far to turn from the second angle to the first, at most the given step.
f32 shellGame_AngleStepGet(f32 goal, f32 angle, f32 maxStep) {
    f32 diff;

    if (goal >= 360.0) {
        goal -= 360.0;
    } else {
        if (goal < 0.0) {
            goal += 360.0;
        }
    }
    if (angle >= 360.0) {
        angle -= 360.0;
    } else {
        if (angle < 0.0) {
            angle += 360.0;
        }
    }

    diff = fmod((goal - angle) + 360.0, 360.0);

    if (diff < 180.0) {
        if (diff <= maxStep) {
            return diff;
        }
        return maxStep;
    }
    if ((360.0 - diff) <= maxStep) {
        return -(360.0 - diff);
    }
    return -maxStep;
}

// Returns the angle of a direction, from 0 to 360.
f32 shellGame_AngleGet(f32 x, f32 z) {
    f32 angle;
    f64 angle2;
    f64 full;
    f64 angle3;

    angle = atan2df(x, z);
    angle2 = angle;
    full = 360.0;
    if (full < angle2) {
        angle = angle2 - full;
    } else {
        angle3 = angle;
        if (angle3 < 0.0) {
            angle = angle3 + 360.0;
        }
    }
    return angle;
}

// A point of a curve through three points, one axis.
f32 shellGame_CurveGet(f32 t, f32 a, f32 b, f32 c) {
    f32 inv = 1.0 - t;

    return inv * inv * a + 2.0 * (inv * t * b) + t * t * c;
}

// A point of a curve through three points.
void shellGame_CurvePosGet(f32 t, f32 *p0, f32 *p1, f32 *p2, f32 *out) {
    s32 i;

    for (i = 0; i < 3; i++) {
        *out++ = shellGame_CurveGet(t, *p0++, *p1++, *p2++);
    }
}

// Loads a sprite animation.
s32 shellGame_AnimLoad(s32 file) {
    s16 anim;
    void *data;

    data = DataRead(file);
    anim = SprAnimRead(data);
    DataClose(data);
    return anim & 0xFFFF;
}

// Loads the pictures of the effects and gets 32 sprites for them.
void shellGame_EffectInit(void) {
    Effect *effect;
    u16 i;

    shellGame_EffectAnims1.unk_00 = shellGame_AnimLoad(0x170007);
    shellGame_EffectAnims1.unk_02 = shellGame_AnimLoad(0x21);
    shellGame_EffectAnims1.unk_04 = shellGame_AnimLoad(0x22);
    shellGame_EffectAnims1.unk_06 = shellGame_AnimLoad(0x23);
    shellGame_EffectAnims1.unk_08 = shellGame_AnimLoad(0x270006);
    shellGame_EffectAnims1.unk_0A = shellGame_AnimLoad(0x170008);
    shellGame_EffectAnims1.unk_0C = shellGame_AnimLoad(0x34);
    shellGame_EffectAnims1.unk_0E = shellGame_AnimLoad(0x75);
    effect = shellGame_Effects;
    i = 0;
    do {
        effect->sprNo = SprCreate(1, 0);
        SprAttrReset(effect->sprNo, 0, -1);
        SprAttrSet(effect->sprNo, 0, 0x8000);
        HuSprAnmModeSet(effect->sprNo, 0, 0);
        SprPrioSet(effect->sprNo, 0, i + 0xFF00);
        effect->isActive = 0;
        effect->attr = 0;
        effect->animNo = 0;
        effect->time = 0;
        effect->scale = 1.0f;
        effect->unk_24 = effect->unk_26 = effect->unk_28 = effect->unk_2A = effect->isFlying = effect->angle = effect->unk_20 = effect->unk_22 = effect->x = effect->y = effect->z = 0.0f;
        i++;
        effect++;
    } while (i < 0x20);
}

// Draws the effects and ends those whose time is over.
void shellGame_EffectMain(void) {
    Effect *effect;
    f32 scale;
    s16 time;
    s32 i;

    effect = shellGame_Effects;
    i = 0;
    do {
        if (effect->isActive != 0) {
            if ((effect->attr & 8) && (time = effect->time - 1, effect->time = time, (time & 0xFFFF) == 0xFFFF)) {
                effect->isActive = 0;
                effect->attr = 0;
                SprAttrSet(effect->sprNo, 0, 0x8000);
                HuSprAnmModeSet(effect->sprNo, 0, 0);
                effect->unk_22 = 0;
                effect->unk_20 = 0;
                effect->angle = 0;
                effect->isFlying = 0;
                effect->unk_2A = 0;
                effect->unk_28 = 0;
                effect->unk_26 = 0;
                effect->unk_24 = 0;
            } else if (effect->attr & 2) {
                scale = (f32) ((effect->z / 2000.0) + 1.0) * effect->scale;
                SprScaleSet(effect->sprNo, 0, scale, scale);
                SprPos3DSet(effect->sprNo, 0, 0, effect->x, effect->y, effect->z);
                effect++;
            } else {
                SprPosSet(effect->sprNo, 0, effect->x, effect->y);
                effect++;
            }
        } else {
            effect++;
        }
        i++;
    } while ((u32) (i & 0xFFFF) < 0x20);
}

// Starts an effect and returns its number, or -1.
s32 shellGame_EffectAdd(u16 animNo, f32 x, f32 y, f32 z, u16 attr) {
    Effect *effect;
    u16 i;

    effect = shellGame_Effects;
    for (i = 0; i < 32; i++, effect++) {
        if ((effect->sprNo >= 0) && ((effect->isActive == 0) & (animNo < 12))) {
            SprAttrReset(effect->sprNo, 0, 0xFFFF);
            SprAttrSet(effect->sprNo, 0, 0x1000);
            SprScaleSet(effect->sprNo, 0, 1.0f, 1.0f);
            SprAnimSet(effect->sprNo, 0, shellGame_EffectAnims[animNo], 0);
            SprBankSet(effect->sprNo, 0, 0);
            HuSprAnmSpeedSet(effect->sprNo, 0, 0.3f);
            if (attr & 4) {
                HuSprAnmModeSet(effect->sprNo, 0, 2);
            } else {
                HuSprAnmModeSet(effect->sprNo, 0, 0);
            }
            effect->isActive = 1;
            effect->attr = attr;
            effect->animNo = animNo;
            effect->scale = 1.0f;
            effect->time = 0;
            effect->x = x;
            effect->y = y;
            effect->z = z;
            effect->isFlying = effect->angle = effect->unk_20 = effect->unk_22 = 0;
            effect->unk_24 = effect->unk_26 = effect->unk_28 = effect->unk_2A = 0;
            return (s16) i;
        }
    }
    return -1;
}

// Adds dust at an object, by chance.
void shellGame_DustAdd(omObjData *obj, u16 chance) {
    s16 no;

    if (!(shellGame_RandGet(chance))) {
        no = shellGame_EffectAdd(6, obj->trans.x, obj->trans.y, obj->trans.z, 0xE);
        if (no >= 0) {
            HuSprColorSet(shellGame_Effects[no].sprNo, 0, 0xFF, 0xFF, 0xFF);
            HuSprAnmSpeedSet(shellGame_Effects[no].sprNo, 0, 1.0f);
            SprPos3DSet(shellGame_Effects[no].sprNo, 0, 0, obj->trans.x, obj->trans.y, obj->trans.z);
            shellGame_Effects[no].time = 8;
        }
    }
}

// Adds dust at a position.
void shellGame_DustAddPos(f32 x, f32 y, f32 z) {
    s16 no;

    no = shellGame_EffectAdd(6, x, y, z, 0xE);
    if (no >= 0) {
        HuSprColorSet(shellGame_Effects[no].sprNo, 0, 0xFF, 0xFF, 0xFF);
        HuSprAnmSpeedSet(shellGame_Effects[no].sprNo, 0, 1.0f);
        SprPos3DSet(shellGame_Effects[no].sprNo, 0, 0, x, y, z);
        shellGame_Effects[no].time = 8;
    }
}

// Moves the effects that fly away.
void shellGame_EffectFlyMain(void) {
    Effect *effect;
    f32 alpha;
    u16 i;

    effect = shellGame_Effects;
    for (i = 0; i < 0x20; i++, effect++) {
        if ((effect->isActive != 0) && (effect->isFlying == 1)) {
            alpha = ((f32) effect->time / 5.0) * 255.0;
            if (alpha > 255.0) {
                alpha = 255.0f;
            }
            effect->x += sindf(effect->angle) * 40.0;
            effect->y += 20.0;
            effect->z += cosdf(effect->angle) * 40.0;
            SprPos3DSet(effect->sprNo, 0, 0, effect->x, effect->y, effect->z);
            HuSprAlphaSet(effect->sprNo, 0, alpha);
        }
    }
}

extern u16 shellGame_IsDizzyNew;
extern s16 shellGame_DizzySprs[4];
extern f32 shellGame_DizzyAngles[4];

// Turns three small pictures around the head of the dizzy player.
void shellGame_DizzyMain(omObjData *obj, s16 isOn) {
    u16 i;

    if (shellGame_IsDizzyNew == 1) {
        for (i = 0; i < 3; i++) {
            shellGame_DizzySprs[i] = shellGame_EffectAdd(1, 0.0f, 0.0f, 0.0f, 6);
            SprAttrSet(shellGame_Effects[shellGame_DizzySprs[i]].sprNo, 0, 0x8000);
            shellGame_Effects[shellGame_DizzySprs[i]].scale = 0.6f;
            shellGame_DizzyAngles[i] = i * 120.0;
        }
        shellGame_IsDizzyNew = 0;
        return;
    }
    if (shellGame_IsPlaying == 0) {
        isOn = 0;
    }
    for (i = 0; i < 3; i++) {
        if (isOn == 0) {
            SprAttrSet(shellGame_Effects[shellGame_DizzySprs[i]].sprNo, 0, 0x8000);
        } else {
            shellGame_DizzyAngles[i] += 20.0;
            if (shellGame_DizzyAngles[i] > 360.0) {
                shellGame_DizzyAngles[i] -= 360.0;
            }
            // Both arms are the same, but the registers differ without the if.
            if (obj) {
                if (shellGame_Effects[shellGame_DizzySprs[i]].isActive != 1) {
                    shellGame_Effects[shellGame_DizzySprs[i]].isActive = 1;
                }
                shellGame_Effects[shellGame_DizzySprs[i]].x = cosdf(shellGame_DizzyAngles[i]) * 3.0 * 20.0 + obj->trans.x;
                shellGame_Effects[shellGame_DizzySprs[i]].y = obj->trans.y + 160.0;
                shellGame_Effects[shellGame_DizzySprs[i]].z = sindf(shellGame_DizzyAngles[i]) * 3.0 * 20.0 + obj->trans.z;
                SprAttrReset(shellGame_Effects[shellGame_DizzySprs[i]].sprNo, 0, 0x8000);
            } else {
                if (shellGame_Effects[shellGame_DizzySprs[i]].isActive != 1) {
                    shellGame_Effects[shellGame_DizzySprs[i]].isActive = 1;
                }
                shellGame_Effects[shellGame_DizzySprs[i]].x = cosdf(shellGame_DizzyAngles[i]) * 3.0 * 20.0 + obj->trans.x;
                shellGame_Effects[shellGame_DizzySprs[i]].y = obj->trans.y + 160.0;
                shellGame_Effects[shellGame_DizzySprs[i]].z = sindf(shellGame_DizzyAngles[i]) * 3.0 * 20.0 + obj->trans.z;
                SprAttrReset(shellGame_Effects[shellGame_DizzySprs[i]].sprNo, 0, 0x8000);
            }
        }
    }
}

// Counts the ten seconds down; returns 0 when they are over.
s16 shellGame_TimerMain(void) {
    u16 second;
    u16 tenSecond;

    second = shellGame_TimeLeft / 30;
    tenSecond = second / 10;
    if (tenSecond == 0) {
        tenSecond = 10;
    }
    if (shellGame_TimeLeft == 0x14A) {
        GMesCreate(8, 0xA, 0xA0, 0x20);
    } else {
        GMesTimerValueSet(second);
    }
    if (second != 0) {
        shellGame_TimeLeft--;
        return 1;
    }
    if (shellGame_IsTimerEnded == 0) {
        shellGame_IsTimerEnded = 1;
        GMesTimerEnd();
    }
    shellGame_IsPlaying = 0;
    return 0;
}

// Loads a sprite as a model.
s32 shellGame_SprModelLoad(s32 file, s32 attr, s32 layer) {
    s16 sprModel;

    sprModel = ReadImgPackand(file, attr, layer);
    HmfModelObjAttrSet(HmfSprData[sprModel].model, 0x70000000, 0x70000000);
    return sprModel;
}

// Loads the ten coins that jump out of a chest.
void shellGame_SpillCoinInit(void) {
    SpillCoin *coin;
    s16 i;

    coin = shellGame_SpillCoins = HuMemDirectMalloc(0x2A8);
    for (i = 0; i < 0xA; i++, coin++) {
        coin->sprModel = shellGame_SprModelLoad(0x21, 0x289, 8);
        if (coin->sprModel != -1) {
            coin->model = HmfSprData[coin->sprModel].model;
            coin->isActive = 0;
            coin->unk_08 = 0;
            coin->y = coin->z = 0.0f;
            coin->x = 0.0f;
            coin->scaleX = coin->scaleY = coin->scaleZ = 3.0f;
            coin->wait = coin->unk_26 = coin->unk_28 = coin->unk_2A = coin->unk_2C = 0;
            coin->angle = coin->speed = coin->velY = coin->unk_3C = coin->unk_40 = 0.0f;
            Hu3DModelAttrChange(coin->model, 4, 4);
            HmfSprFrameSet(coin->sprModel, 0);
        } else {
            coin->isActive = -1;
        }
    }
}

// Lets the coins jump out of a chest, away from the player.
void shellGame_SpillCoinStart(f32 x, f32 y, f32 z) {
    SpillCoin *coin;
    f32 dir;
    f32 angle;
    s16 i;

    dir = shellGame_AngleGet((*MgPlayerObjs)->trans.x - x, (*MgPlayerObjs)->trans.z - z);
    coin = (SpillCoin *) shellGame_SpillCoins;
    for (i = 0; i < 0xA; i++, coin++) {
        angle = shellGame_RandGet(0x168);
        if (shellGame_AngleStepGet(dir, angle, 20.0f) < 20.0) {
            angle += 180.0;
        }
        if (angle >= 360.0) {
            angle -= 360.0;
        }
        coin->isActive = 1;
        coin->wait = shellGame_RandGet(0xF);
        coin->angle = angle;
        coin->speed = shellGame_RandGet(0xA) + 10.0;
        coin->velY = shellGame_RandGet(0x28) + 40.0;
        coin->x = x;
        coin->y = y;
        coin->z = z;
        coin->scaleX = coin->scaleY = coin->scaleZ = 2.0f;
        Hu3DModelPosSet(coin->model, coin->x, coin->y, coin->z);
        Hu3DModelScaleSet(coin->model, coin->scaleX, coin->scaleY, coin->scaleZ);
        Hu3DModelAttrChange(coin->model, 4, 0);
    }
}

// Moves the coins that jumped out: they bounce and fall off the edge.
void shellGame_SpillCoinMain(void) {
    SpillCoin *coin;
    s16 i;

    coin = (SpillCoin *) shellGame_SpillCoins;
    for (i = 0; i < 0xA; coin++, i++) {
        if (coin->isActive != -1) if (coin->isActive != 0) {
            if (coin->wait <= 0) {
                coin->x += sindf(coin->angle) * coin->speed;
                coin->z += cosdf(coin->angle) * coin->speed;
                coin->y += coin->velY;
                if (sqrtf((coin->x * coin->x) + (coin->z * coin->z)) < 432.0) {
                    if (coin->y < 0.0) {
                        PlaySound(0x108);
                        coin->y = 0.0f;
                        coin->velY = shellGame_RandGet(0x28) + 20.0;
                    } else {
                        coin->velY -= 6.0;
                    }
                } else {
                    if (coin->y < -2000.0) {
                        coin->isActive = 0;
                        Hu3DModelAttrChange(coin->model, 4, 4);
                    }
                    coin->velY -= 20.0;
                }
                Hu3DModelPosSet(coin->model, coin->x, coin->y, coin->z);
            } else {
                coin->wait--;
            }
        }
    }
}

// Frees the memory.
void shellGame_SpillCoinFree(void)
{
    HuMemDirectFree(shellGame_SpillCoins);
}

// Loads the ten coins that fly over the screen.
void shellGame_FlyCoinInit(void) {
    FlyCoin *coin;
    s16 i;

    coin = shellGame_FlyCoins = HuMemDirectMalloc(0x1B8);
    for (i = 0; i < 0xA; i++, coin++) {
        coin->sprNo = SprCreate(1, 0);
        SprAttrReset(coin->sprNo, 0, -1);
        SprAttrSet(coin->sprNo, 0, 0x8000);
        SprAnimSet(coin->sprNo, 0, shellGame_EffectAnims1.unk_02, 0);
        SprBankSet(coin->sprNo, 0, 0);
        HuSprAnmModeSet(coin->sprNo, 0, 2);
        coin->time = 0;
        coin->unk_06 = 0;
        coin->unk_04 = 0;
        coin->kind = 0;
        coin->scale = 1.0f;
        coin->wait = coin->angle = coin->unk_28 = coin->isGain = coin->endX = coin->endY = coin->dist = coin->maxTime = coin->x = coin->y = coin->unk_18 = 0.0f;
    }
}

// Lets coins fly: kind 1 from above to a place, 2 in a curve to an object.
void shellGame_FlyCoinStart(CoinStart *startObj, omObjData *obj, s16 time, s16 kind) {
    f32 pos[2];
    f32 pos2[2];
    f32 delta[2];
    FlyCoin *coin;
    f32 dist;
    f32 angle;
    s16 *spr;
    s16 i;

    angle = 0.0f;
    coin = (FlyCoin *) shellGame_FlyCoins;
    SprPos3DSet(coin->sprNo, 0, 0, startObj->x, startObj->y, startObj->z);
    spr = HuSprGet(coin->sprNo, 0);
    pos[0] = spr[0x20];
    pos[1] = spr[0x21];
    switch (kind) {
    case 1:
        dist = pos[1] - 16.0f;
        break;
    case 2:
        SprPos3DSet(coin->sprNo, 0, 0, obj->trans.x, obj->trans.y + 100.0, obj->trans.z);
        spr = HuSprGet(coin->sprNo, 0);
        pos2[0] = spr[0x20];
        pos2[1] = spr[0x21];
        delta[0] = abs(pos2[0] - pos[0]);
        delta[1] = abs(pos2[1] - pos[1]);
        dist = sqrtf((delta[0] * delta[0]) + (delta[1] * delta[1]));
        angle = shellGame_AngleGet(pos[0] - pos2[0], pos[1] - pos2[1]);
        if (angle < 360.0) {
            angle += 360.0;
        }
        break;
    default:
        dist = 0.0f;
        break;
    }
    for (i = 0; i < 0xA; i++, coin++) {
        coin->kind = kind;
        coin->time = time;
        switch (kind) {
        case 1:
            coin->endX = pos[0];
            coin->endY = pos[1];
            coin->dist = dist;
            coin->maxTime = time;
            coin->wait = i * 2;
            coin->x = coin->endX;
            coin->y = coin->endY - coin->dist;
            break;
        case 2:
            coin->endX = pos2[0];
            coin->endY = pos2[1];
            coin->dist = dist;
            coin->maxTime = time;
            coin->wait = i * 2;
            coin->angle = angle;
            coin->x = pos[0];
            coin->y = pos[1];
            break;
        }
        if (time > 0x28) {
            coin->isGain = 0;
        } else {
            coin->isGain = 1;
        }
        SprPosSet(coin->sprNo, 0, coin->x, coin->y);
        SprAnimSet(coin->sprNo, 0, shellGame_EffectAnims1.unk_02, 0);
        SprAttrReset(coin->sprNo, 0, 0x8000);
        SprBankSet(coin->sprNo, 0, 0);
    }
}

// Moves the coins that fly over the screen.
void shellGame_FlyCoinMain(void) {
    FlyCoin *coin;
    f32 rate;
    f32 angle;
    s16 i;

    coin = (FlyCoin *) shellGame_FlyCoins;
    for (i = 0; i < 0xA; i++, coin++) {
        switch (coin->kind) {
        case 0:
            break;
        case 1:
            rate = coin->time / (f32) coin->maxTime;
            coin->x = coin->endX;
            coin->y = coin->endY - (coin->dist * rate);
            if (rate > 0.33) {
                coin->scale = 1.0f;
            } else {
                coin->scale = rate * 3.0;
            }
            SprPosSet(coin->sprNo, 0, coin->x, coin->y);
            SprScaleSet(coin->sprNo, 0, coin->scale, coin->scale);
            if (coin->wait > 0) {
                coin->wait--;
            } else {
                coin->time -= 1.0;
                if (coin->time <= 0.0) {
                    coin->kind = 0;
                    SprAttrSet(coin->sprNo, 0, 0x8000);
                }
            }
            break;
        case 2:
            rate = coin->time / (f32) coin->maxTime;
            angle = coin->angle - (rate * 360.0);
            if (angle < 0.0) {
                angle += 360.0;
            }
            coin->x = coin->endX + (sindf(angle) * coin->dist * rate);
            coin->y = coin->endY + (cosdf(angle) * coin->dist * rate);
            coin->scale = rate;
            SprPosSet(coin->sprNo, 0, coin->x, coin->y);
            SprScaleSet(coin->sprNo, 0, coin->scale, coin->scale);
            if (coin->wait > 0) {
                coin->wait--;
            } else {
                coin->time -= 1.0;
                if (coin->time <= 0.0) {
                    coin->kind = 0;
                    if (coin->isGain != 0) {
                        PlaySound(0xFC);
                        SprAttrSet(coin->sprNo, 0, 0x8000);
                    } else if (i == 0) {
                        PlaySound(0x1EA);
                        SprAttrSet(coin->sprNo, 0, 0x8000);
                    } else {
                        SprAttrSet(coin->sprNo, 0, 0x8000);
                    }
                }
            }
            break;
        }
    }
}

// Frees the memory.
void shellGame_FlyCoinFree(void)
{
    HuMemDirectFree(shellGame_FlyCoins);
}

// Adds the floor and the stage.
void shellGame_StageCreate(void) {
    MgStageObjSet(MgFloorObjNum);
    MgFloorObjs[MgFloorObjNum] = omAddObj(10, 1, 1, -1, shellGame_FloorInit);
    shellGame_StageObj = omAddObj(10, 2, 1, -1, shellGame_StageInit);
}

// Loads the stage and the background.
void shellGame_StageInit(omObjData *obj) {
    StageWork *work;
    u16 i;

    obj->func_ptr = shellGame_StageMain;
    obj->model[0] = LoadFormFile(0x170000, 0x99);
    obj->model[1] = LoadFormFile(0x170006, 0xB9);
    work = HuMemAllocTag(0x2C, 0x7918);
    obj->data = work;
    memset(work, 0, 0x2C);
    work->type = 1;
    work->no = 0;
    shellGame_BgAnims.row = shellGame_AnimLoad(0x17000A);
    for (i = 0; i < Hu3DBufNum; i++) {
        shellGame_BgGfx[i] = HuMemDirectMalloc(0x1900);
    }
    for (i = 0; i < 0xB; i++) {
        shellGame_BgRows[i].speed = i * 4;
        shellGame_BgRows[i].pos = (i * 0xA) - 0x50;
    }
    for (i = 0; i < Hu3DBufNum; i++) {
        shellGame_BgGfxMake(shellGame_BgGfx[i], shellGame_BgAnims.row, 0x14, 0xA0, 0xA, 0xB, 2.0f, 2.0f);
    }
    shellGame_BgModel = Hu3DDisplayListModelCreate(0x99, (s32) *shellGame_BgGfx, 0);
    shellGame_BgAnims.back = shellGame_AnimLoad(0x170009);
    shellGame_BackSpr = SprCreate(1, 0);
    SprAnimSet(shellGame_BackSpr, 0, shellGame_BgAnims.back, 0);
    SprAttrSet(shellGame_BackSpr, 0, 0x02004000);
    SprPosSet(shellGame_BackSpr, 0, 0xA0, 0x78);
    HuSprColorSet(shellGame_BackSpr, 0, 0xED, 0xE6, 0xC1);
    SprScaleSet(shellGame_BackSpr, 0, 160.0f, 120.0f);
    SprPrioSet(shellGame_BackSpr, 0, 0x20);
    SetFadeInTypeAndTime(0, 0x10);
    MgFloorObjNum++;
}

// Moves the background.
void shellGame_StageMain(omObjData *obj) {
    void *gfx;

    shellGame_BgBufNo++;
    if (shellGame_BgBufNo >= Hu3DBufNum) {
        shellGame_BgBufNo = 0;
    }
    gfx = shellGame_BgGfx[shellGame_BgBufNo];
    shellGame_BgGfxMake(gfx, shellGame_BgAnims.row, 0x14, 0xA0, 0xA, 0xB, 2.0f, 2.0f);
    HmfModelData[shellGame_BgModel].hmf->dispList = gfx;
}

// Lets the player touch and hit a Koopa.
void shellGame_KoopaItemInit(omObjData *obj) {
    KoopaItem *work;
    u16 no;

    no = MgObjNum;
    MgObjNum = no + 1;
    MgObjs[no] = obj;
    work = HuMemAllocTag(0x6C, 0x7918);
    obj->data = work;
    work->unk_44 = 0.1f;
    work->radius = 80.0f;
    work->height = 40.0f;
    work->timer = 0;
    work->rotY = 0;
    work->type = 7;
    work->lifeTime = 0;
    work->flags = 0;
    work->active = 1;
}

// Adds the player.
void shellGame_PlayerAdd(void) {
    s16 i;

    MgPlayerObjs[MgPlayerNum] = omAddObj(0xB, 9, 0x3C, -1, shellGame_PlayerInit);
    MgPlayerObjs[MgPlayerNum]->work[0] = 0;
    MgPlayerNum++;
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    switch (i) {
    case 0:
        shellGame_PlayerNo = 0;
        /* fallthrough */
    case 1:
        shellGame_PlayerNo = 1;
        /* fallthrough */
    case 2:
        shellGame_PlayerNo = 2;
        /* fallthrough */
    case 3:
        shellGame_PlayerNo = 3;
        break;
    }
    shellGame_PlayerNo = 0;
}

// Sets the number of Koopas, which of them has the coins and how they change places, and adds them.
void shellGame_KoopaCreate(void) {
    s16 kindRest[3] = { 3, 3, 3 };
    u16 i;

    switch (GwPlayer[shellGame_PlayerNo].cpu_difficulty) {
    case 0:
        shellGame_Rule.comLevel = 1;
        break;
    case 1:
        shellGame_Rule.comLevel = 2;
        break;
    case 2:
        shellGame_Rule.comLevel = 3;
        break;
    case 3:
        shellGame_Rule.comLevel = 4;
        break;
    default:
        shellGame_Rule.comLevel = 2;
        break;
    }
    shellGame_RuleKoopaNum = 4;
    if (shellGame_Rule.koopaNum < 3) {
        shellGame_Rule.koopaNum = 3;
    }
    shellGame_Rule.answer = shellGame_RandGet(shellGame_Rule.koopaNum);
    shellGame_Rule.result = -1;
    shellGame_Rule.turnTimer = 0;
    shellGame_Rule.turnSpeed = 0.0f;
    shellGame_Rule.spinTime = 70;
    shellGame_Rule.spinStartTime = 20;
    shellGame_Rule.swapTime = 7;
    shellGame_Rule.crossTime = 7;
    shellGame_Rule.shuffleNum = 5;
    if (shellGame_RuleCross.shuffleNum < 6) {
        shellGame_RuleCross.shuffleNum = 6;
    }
    for (i = 0; i < shellGame_Rule.koopaNum; i++) {
        shellGame_KoopaObjs[i] = omAddObj(2, 5, 0, -1, shellGame_KoopaInit);
        D_800F3FB4[i] = shellGame_KoopaObjs[i];
        shellGame_KoopaObjs[i]->work[0] = i;
        if (i == shellGame_Rule.answer) {
            shellGame_Koopas[i].content = 2;
        } else {
            shellGame_Koopas[i].content = 5;
        }
    }
    for (i = 0; i < shellGame_Rule.shuffleNum; i++) {
        switch (shellGame_RandGet(3)) {
        case 0:
            if (kindRest[0]-- > 0) {
                shellGame_ShuffleKinds[i] = 0;
                break;
            }
        case 1:
            if (kindRest[1]-- > 0) {
                shellGame_ShuffleKinds[i] = 1;
                break;
            }
        case 2:
            if (kindRest[2]-- > 0) {
                shellGame_ShuffleKinds[i] = 0;
                break;
            }
        default:
            shellGame_ShuffleKinds[i] = shellGame_RandGet(2);
            break;
        }
    }
    shellGame_ShuffleObj = omAddObj(1, 0, 0, -1, shellGame_ShuffleMain);
    shellGame_Shuffle->state = 0;
    shellGame_Shuffle->timer = 0;
}

// Loads a Koopa with the chest and the shell.
void shellGame_KoopaInit(omObjData *obj) {
    obj->func_ptr = shellGame_KoopaMain;
    if (obj->work[0] == 0) {
        obj->model[0] = LoadFormFile(0x170002, 0xB9);
        obj->model[1] = LoadFormFile(0x170003, 0x99);
        obj->model[2] = LoadFormFile(0x170001, 0x99);
        obj->model[3] = LoadFormFile(6, 0x99);
        obj->model[4] = LoadFormFile(0x170005, 0x99);
    } else {
        obj->model[0] = Hu3DModelLink(shellGame_KoopaObjs[0]->model[0]);
        obj->model[1] = Hu3DModelLink(shellGame_KoopaObjs[0]->model[1]);
        obj->model[2] = Hu3DModelLink(shellGame_KoopaObjs[0]->model[2]);
        obj->model[3] = Hu3DModelLink(shellGame_KoopaObjs[0]->model[3]);
        obj->model[4] = Hu3DModelLink(shellGame_KoopaObjs[0]->model[4]);
    }
    HmfModelData[obj->model[1]].motionSpeed = 0.0f;
    HmfModelData[obj->model[2]].motionSpeed = 0.0f;
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    obj->scale.x = obj->scale.y = obj->scale.z = 1.5f;
    switch (shellGame_Rule.koopaNum) {
    case 3:
        obj->trans.x = (obj->work[0] * 10 * 20.0) + -200.0;
        obj->trans.z = -300.0f;
        break;
    case 4:
        obj->trans.x = (obj->work[0] * 10 * 20.0) + -300.0;
        if ((obj->work[0] != 0) & (obj->work[0] != 3)) {
            obj->trans.z = -300.0f;
        } else {
            obj->trans.z = -140.0f;
        }
        break;
    case 5:
        if (obj->work[0] == 0) {
            obj->trans.x = -300.0f;
        } else if (obj->work[0] == 4) {
            obj->trans.x = 300.0f;
        } else {
            obj->trans.x = (obj->work[0] * 8 * 20.0) + -320.0;
        }
        if ((obj->work[0] != 0) & (obj->work[0] != 4)) {
            obj->trans.z = -300.0f;
        } else {
            obj->trans.z = -140.0f;
        }
        break;
    }
    obj->trans.y = 0.0f;
    obj->rot.y = 0.0f;
    shellGame_KoopaWorkInit(obj);
    Hu3DMotionStartSet(obj->model[0], 0);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
}

// Places the models of a Koopa.
void shellGame_KoopaMain(omObjData *obj) {
    KoopaWork *koopa;
    f32 ofsZ;
    f32 ofsX;
    f32 shadowScale;

    koopa = &shellGame_Koopas[obj->work[0]];
    ofsX = sindf(obj->rot.y) * koopa->chestOfsZ;
    ofsZ = cosdf(obj->rot.y) * koopa->chestOfsZ;
    koopa->chestX = ofsX + obj->trans.x;
    koopa->chestY = obj->trans.y + koopa->chestOfsY;
    koopa->chestZ = ofsZ + obj->trans.z;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[2], koopa->chestX, koopa->chestY, koopa->chestZ);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, 2.0f, obj->trans.z);
    Hu3DModelPosSet(obj->model[4], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelRotSet(obj->model[1], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelRotSet(obj->model[2], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelRotSet(obj->model[4], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[4], obj->scale.x, obj->scale.y, obj->scale.z);
    shadowScale = 1.5 - ((obj->trans.y / 100.0) / 5.0);
    Hu3DModelScaleSet(obj->model[3], shadowScale, 1.0f, shadowScale);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
}

// Calls the function of the state.
void shellGame_ShuffleMain(omObjData *obj) {
    switch (*(s32 *)shellGame_Shuffle) {
        case 0:
            shellGame_ShuffleShow();
            break;
        case 1:
            shellGame_ShuffleGather();
            break;
        case 2:
            shellGame_ShuffleNext();
            break;
        case 3:
            shellGame_ShuffleEnd();
            break;
        case 4:
            shellGame_ShuffleSpin();
            break;
        case 5:
            shellGame_ShuffleSwap();
            break;
        case 6:
            shellGame_ShuffleCross();
            break;
        case 7:
            shellGame_KoopaOpenMain();
            break;
    }
}

// The Koopas open their chests, the coins fly into one, and the Koopas hide in their shells.
void shellGame_ShuffleShow(void) {
    omObjData to;
    omObjData from;
    KoopaWork *koopa;
    omObjData *obj;
    u16 i;

    if (shellGame_Shuffle->timer < 30) {
    } else if (shellGame_Shuffle->timer == 30) {
        PlaySound(0x1E2);
        for (i = 0; i < shellGame_Rule.koopaNum; i++) {
            shellGame_ChestOpenStart(shellGame_KoopaObjs[i]);
        }
    } else if (shellGame_Shuffle->timer < 45) {
    } else if (shellGame_Shuffle->timer == 45) {
        koopa = &shellGame_Koopas[shellGame_RuleAnswer.answer];
        to.trans.x = koopa->chestX;
        to.trans.y = koopa->chestY - 100.0;
        to.trans.z = koopa->chestZ;
        from.trans.x = to.trans.x;
        from.trans.y = 500.0f;
        from.trans.z = to.trans.z;
        shellGame_FlyCoinStart((CoinStart *) &from, &to, 50, 2);
    } else if (shellGame_Shuffle->timer < 135) {
    } else if (shellGame_Shuffle->timer == 135) {
        for (i = 0; i < shellGame_Rule.koopaNum; i++) {
            koopa = &shellGame_Koopas[i];
            SprAttrSet(shellGame_Effects[koopa->effectNo].sprNo, 0, 0x8000);
            shellGame_ChestCloseStart(shellGame_KoopaObjs[i]);
        }
    } else if (shellGame_Shuffle->timer < 165) {
        for (i = 0; i < shellGame_Rule.koopaNum; i++) {
            obj = shellGame_KoopaObjs[i];
            if (Hu3DMotionTimeGet(obj->model[2]) == 0.0) {
                HmfModelData[obj->model[2]].motionSpeed = 0.0f;
            } else if (Hu3DMotionTimeGet(obj->model[2]) == 4.0) {
                PlaySound(0x1E3);
            }
        }
        if (shellGame_Shuffle->timer == 164) {
            PlayMusic(0x1E);
        }
    } else {
        for (i = 0; i < shellGame_Rule.koopaNum; i++) {
            obj = shellGame_KoopaObjs[i];
            koopa = &shellGame_Koopas[i];
            if (koopa->timer == 0) {
                koopa->timer = 1;
            } else if (koopa->timer == 1) {
                obj = shellGame_KoopaObjs[i];
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DModelAttrChange(obj->model[1], 4, 0);
                shellGame_KoopaHideStart(obj);
                koopa->timer++;
            } else if (koopa->timer < 20) {
                if (koopa->chestOfsZ > 0.0f) {
                    koopa->chestOfsZ -= 20.0;
                }
                if (koopa->chestOfsY > 0.0f) {
                    koopa->chestOfsY -= 20.0;
                }
                koopa->timer++;
            } else if (koopa->timer == 20) {
                Hu3DModelAttrChange(obj->model[1], 4, 4);
                Hu3DModelAttrChange(obj->model[4], 4, 0);
                Hu3DModelAttrChange(obj->model[2], 4, 4);
                Hu3DModelScaleSet(obj->model[2], 0.5f, 0.5f, 0.5f);
                koopa->timer = 21;
            }
        }
        for (i = 0; i < shellGame_Rule.koopaNum; i++) {
            if (shellGame_Koopas[i].timer != 21) {
                break;
            }
        }
        if (i == shellGame_Rule.koopaNum) {
            for (i = 0; i < shellGame_Rule.koopaNum; i++) {
                shellGame_Koopas[i].timer = 0;
            }
            shellGame_Shuffle->timer = 0;
            shellGame_Shuffle->state = 1;
            return;
        }
    }
    shellGame_Shuffle->timer++;
}

// The shells jump to their places on a circle.
void shellGame_ShuffleGather(void) {
    KoopaWork *koopa;
    omObjData *obj;
    f32 dx;
    f32 dz;
    u16 i;

    if (shellGame_Shuffle->timer == 0) {
        for (i = 0; i < shellGame_Rule.koopaNum; i++) {
            obj = shellGame_KoopaObjs[i];
            koopa = &shellGame_Koopas[i];
            dx = koopa->goalX - obj->trans.x;
            dz = koopa->goalZ - obj->trans.z;
            koopa->speed = sqrtf((dx * dx) + (dz * dz)) / 20.0;
            koopa->moveAngle = shellGame_AngleGet(dx, dz);
            ((f32 *) koopa)[24] = 60.0f;
        }
        shellGame_PlayerState = 2;
    } else if (shellGame_Shuffle->timer < 21) {
        for (i = 0; i < shellGame_Rule.koopaNum; i++) {
            obj = shellGame_KoopaObjs[i];
            koopa = &shellGame_Koopas[i];
            obj->trans.x += sindf(koopa->moveAngle) * koopa->speed;
            obj->trans.z += cosdf(koopa->moveAngle) * koopa->speed;
            if (koopa->moveAngle != koopa->angle) {
                obj->trans.y += ((f32 *) koopa)[24];
            }
            ((f32 *) koopa)[24] -= 6.0;
        }
    } else if (shellGame_Shuffle->timer == 21) {
        for (i = 0; i < shellGame_Rule.koopaNum; i++) {
            obj = shellGame_KoopaObjs[i];
            koopa = &shellGame_Koopas[i];
            obj->trans.x = koopa->goalX;
            obj->trans.y = 0.0f;
            obj->trans.z = koopa->goalZ;
        }
        shellGame_Shuffle->state = 2;
    }
    shellGame_Shuffle->timer++;
}

// Chooses the next way to change places.
void shellGame_ShuffleNext(void) {
    shellGame_Shuffle->timer = 0;
    switch (shellGame_ShuffleKinds[shellGame_ShuffleNo]) {
    case 0:
        shellGame_Shuffle->state = 4;
        shellGame_ShuffleNo++;
        break;
    case 1:
        shellGame_Shuffle->state = 5;
        if (shellGame_SwapCount++ >= 4) {
            shellGame_SwapCount = 0;
            shellGame_ShuffleNo++;
        }
        break;
    case 2:
        shellGame_Shuffle->state = 6;
        shellGame_ShuffleNo++;
        break;
    }
    if (shellGame_ShuffleNo > shellGame_RuleCross.shuffleNum) {
        shellGame_Shuffle->timer = 0;
        shellGame_Shuffle->state = 3;
        shellGame_PlayerState = 4;
    }
}

// Turns the player around until dizzy, then starts the game.
void shellGame_ShuffleEnd(void) {
    u16 i;

    if ((shellGame_RuleTurn.timer < 2) && (shellGame_Shuffle->timer == 0)) {
        shellGame_Shuffle->timer = 1;
    } else if (shellGame_Shuffle->timer > 0) {
        if (shellGame_Shuffle->timer == 1) {
            shellGame_RuleTurn.timer = 0x1E;
            shellGame_RuleTurn.speed = 20.0f;
            shellGame_Shuffle->timer = 2;
        } else if (shellGame_Shuffle->timer < 0x1E) {
            if (++shellGame_Shuffle->timer == 0x1D) {
                HuAudFXPlayPlayerChecked(0x15E, 0);
            }
        } else if (shellGame_Shuffle->timer < 0x3C) {
            shellGame_PlayerDemoKind = 0x29A;
            shellGame_Shuffle->timer++;
        } else if (shellGame_Shuffle->timer == 0x3C) {
            for (i = 0; i < shellGame_Rule.koopaNum; i++) {
                shellGame_KoopaItemInit(shellGame_KoopaObjs[i]);
            }
            GMesCreate(0);
            HuAudFXStopId(0x15E);
            shellGame_Shuffle->timer++;
            mgPlayStat = 1;
        } else if (shellGame_Shuffle->timer == 0x3D) {
            if (GMesStatAllGet() == 0) {
                shellGame_PlayerDemoKind = 0;
                shellGame_Shuffle->timer++;
            }
        } else if (shellGame_Shuffle->timer >= 0x3E) {
            shellGame_PlayerState = 3;
            shellGame_IsChoosing = 1;
            shellGame_Shuffle->timer = 0;
            shellGame_Shuffle->state = 7;
        }
    }
}

// The shells turn around the middle, faster and slower.
void shellGame_ShuffleSpin(void) {
    omObjData *obj;
    KoopaWork *koopa;
    f32 rate;
    u16 i;

    rate = 1.0f;
    if (shellGame_Shuffle->timer == 0) {
        shellGame_SpinSound = PlaySound(0x1E5);
        shellGame_SpinTime = shellGame_Rule.spinTime + shellGame_RandGet(shellGame_Rule.spinTime / 3);
        if (shellGame_RandGet(0) & 1) {
            shellGame_SpinAccel = 1.0f;
        } else {
            shellGame_SpinAccel = -1.0f;
        }
        shellGame_SpinSpeed = 0.0f;
    } else if (shellGame_Shuffle->timer < shellGame_SpinTime) {
        if (shellGame_Shuffle->timer & 3) {
            if (shellGame_Shuffle->timer < shellGame_Rule.spinStartTime) {
                rate = shellGame_Shuffle->timer / (f32) shellGame_Rule.spinStartTime;
            } else if (shellGame_SpinTime - shellGame_Rule.spinStartTime < shellGame_Shuffle->timer) {
                rate = (shellGame_SpinTime - shellGame_Shuffle->timer) / (f32) shellGame_Rule.spinStartTime;
            }
            rate *= 400.0f;
            HuAudFXPitchSet(shellGame_SpinSound, rate);
        }
        if (shellGame_Shuffle->timer < shellGame_Rule.spinStartTime) {
            shellGame_SpinSpeed += shellGame_SpinAccel;
        } else if (shellGame_SpinTime - shellGame_Rule.spinStartTime < shellGame_Shuffle->timer) {
            shellGame_SpinSpeed -= shellGame_SpinAccel;
        }
        for (i = 0; i < shellGame_Rule.koopaNum; i++) {
            obj = shellGame_KoopaObjs[i];
            koopa = &shellGame_Koopas[i];
            shellGame_DustAdd(obj, 7);
            koopa->angle += shellGame_SpinSpeed;
            if (koopa->angle > 360.0) {
                koopa->angle -= 360.0;
            } else if (koopa->angle < 0.0) {
                koopa->angle += 360.0;
            }
            obj->trans.x = sindf(koopa->angle) * 340.0;
            obj->trans.z = cosdf(koopa->angle) * 340.0;
        }
    } else {
        for (i = 0; i < shellGame_Rule.koopaNum; i++) {
            obj = shellGame_KoopaObjs[i];
            koopa = &shellGame_Koopas[i];
            koopa->goalX = obj->trans.x;
            koopa->goalY = obj->trans.y;
            koopa->goalZ = obj->trans.z;
        }
        shellGame_Shuffle->state = 2;
        HuAudFXStopId(0x1E5);
    }
    shellGame_Shuffle->timer++;
}

// Pairs of shells change places.
void shellGame_ShuffleSwap(void) {
    s16 order[6];

    if (shellGame_Shuffle->timer == 0) {
        PlaySound(0x1E4);
        shellGame_KoopaSort(order);
        shellGame_SwapPairSet(shellGame_SwapPairs, (u16 *) order);
        shellGame_SwapStart(shellGame_SwapPairs);
    } else if (shellGame_Shuffle->timer < (shellGame_RuleSwapTime + 1)) {
    f32 rate;
        rate = shellGame_Shuffle->timer;
        rate /= shellGame_RuleSwapTime;
        shellGame_SwapMove(shellGame_SwapPairs, rate);
    } else if (shellGame_Shuffle->timer == (shellGame_RuleSwapTime + 1)) {
        shellGame_SwapEnd(shellGame_SwapPairs);
        shellGame_Shuffle->state = 2;
    }
    shellGame_Shuffle->timer++;
}

// The shells move through the middle to the other side. No list in the game asks for it.
void shellGame_ShuffleCross(void) {
    omObjData *obj;
    KoopaWork *koopa;
    u16 i;

    if (shellGame_Shuffle->timer == 0) {
        PlaySound(0x1E4);
        for (i = 0; i < shellGame_Rule.koopaNum; i++) {
            obj = shellGame_KoopaObjs[i];
            koopa = &shellGame_Koopas[i];
            koopa->angle += 220.0;
            koopa->speed = 680.0 / (f32) shellGame_Rule.crossTime;
            if (koopa->angle > 360.0) {
                koopa->angle -= 360.0;
            } else if (koopa->angle < 0.0) {
                koopa->angle += 360.0;
            }
            koopa->goalX = sindf(koopa->angle) * 340.0;
            koopa->goalY = 0.0f;
            koopa->goalZ = cosdf(koopa->angle) * 340.0;
            koopa->moveAngle = shellGame_AngleGet(koopa->goalX - obj->trans.x, koopa->goalZ - obj->trans.z);
        }
    } else if (shellGame_Shuffle->timer < shellGame_Rule.crossTime) {
        for (i = 0; i < shellGame_Rule.koopaNum; i++) {
            obj = shellGame_KoopaObjs[i];
            koopa = &shellGame_Koopas[i];
            shellGame_DustAdd(obj, 7);
            obj->trans.x += sindf(koopa->moveAngle) * koopa->speed;
            obj->trans.y = 0.0f;
            obj->trans.z += cosdf(koopa->moveAngle) * koopa->speed;
        }
        if (shellGame_Shuffle->timer == (shellGame_Rule.crossTime >> 1)) {
            shellGame_Rule.turnTimer = 20;
            shellGame_Rule.turnSpeed = 60.0f;
        }
    } else {
        for (i = 0; i < shellGame_Rule.koopaNum; i++) {
            obj = shellGame_KoopaObjs[i];
            koopa = &shellGame_Koopas[i];
            koopa->goalX = obj->trans.x = sindf(koopa->angle) * 340.0;
            koopa->goalY = obj->trans.y = 0.0f;
            koopa->goalZ = obj->trans.z = cosdf(koopa->angle) * 340.0;
        }
        shellGame_Shuffle->state = 2;
    }
    shellGame_Shuffle->timer++;
}

// The chosen Koopa comes out and opens the chest; after a wrong one the right one opens too.
void shellGame_KoopaOpenMain(void) {
    CoinStart start;
    s16 isDown[5];
    omObjData *obj;
    KoopaWork *koopa;
    f32 rate;
    s16 i;
    s16 j;

    for (i = 0; i < shellGame_Rule.koopaNum; i++) {
        obj = shellGame_KoopaObjs[i];
        if (shellGame_IsKoopaJumping != 0) {
            shellGame_KoopaVelY -= 4.0;
            obj->trans.y += shellGame_KoopaVelY;
            isDown[i] = 0;
            if (obj->trans.y <= 0.0) {
                obj->trans.y = 0.0f;
                isDown[i] = 1;
            }
            if (i == shellGame_Rule.koopaNum - 1) {
                for (j = 0; j < shellGame_Rule.koopaNum; j++) {
                    if (isDown[j] != 1) {
                        break;
                    }
                }
                if (j == shellGame_Rule.koopaNum) {
                    for (j = 0; j < shellGame_Rule.koopaNum; j++) {
                        obj = shellGame_KoopaObjs[j];
                        shellGame_DustAddPos(obj->trans.x + 60.0, obj->trans.y, obj->trans.z);
                        shellGame_DustAddPos(obj->trans.x - 60.0, obj->trans.y, obj->trans.z);
                        shellGame_DustAddPos(obj->trans.x, obj->trans.y, obj->trans.z + 60.0);
                    }
                    shellGame_IsKoopaJumping = 0;
                }
            }
        }
    }
    for (i = 0; i < shellGame_Rule.koopaNum; i++) {
        obj = shellGame_KoopaObjs[i];
        koopa = &shellGame_Koopas[i];
        if (koopa->isOpen == 1) {
            if (koopa->timer < 10) {
                rate = koopa->timer / 10.0;
                obj->scale.y = rate * 0.5 + 1.0;
            } else if (koopa->timer == 10) {
                Hu3DModelAttrChange(obj->model[1], 4, 0);
                Hu3DModelAttrChange(obj->model[4], 4, 4);
                obj->scale.y = 1.5f;
                shellGame_KoopaComeOutStart(obj);
                Hu3DModelAttrChange(obj->model[2], 4, 0);
            } else if (koopa->timer < 35) {
                rate = (koopa->timer - 10.0) / 25.0;
                if (rate > 1.0) {
                    rate = 1.0f;
                }
                koopa->chestOfsZ = rate * 140.0;
                koopa->chestOfsY = rate * 60.0;
                Hu3DModelScaleSet(obj->model[2], rate, rate, rate);
            } else if (koopa->timer == 35) {
                obj->scale.y = 1.5f;
                koopa->chestOfsZ = 140.0f;
                koopa->chestOfsY = 60.0f;
                Hu3DModelScaleSet(obj->model[2], 1.0f, 1.0f, 1.0f);
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
            } else if (koopa->timer == 36) {
                if (shellGame_Rule.result == -1) {
                    if (shellGame_Rule.answer == i) {
                        PlaySound(0x1E1);
                    } else {
                        PlaySound(0x1E2);
                    }
                } else {
                    PlaySound(0x1E2);
                }
                shellGame_ChestOpenStart(obj);
                HuAudSeqFadeOut(0x28);
            } else if (koopa->timer == 51) {
                if (shellGame_Rule.result == -1) {
                    if (shellGame_Rule.answer == i) {
                        start.x = koopa->chestX;
                        start.y = koopa->chestY + 4.0;
                        start.z = koopa->chestZ;
                        shellGame_FlyCoinStart(&start, MgPlayerObjs[0], 0x1E, 2);
                    } else {
                        shellGame_KoopaOpenStart(shellGame_Rule.answer);
                    }
                    shellGame_ResultSet(koopa->content);
                } else if (shellGame_Rule.answer == i) {
                    start.x = koopa->chestX;
                    start.y = koopa->chestY + 4.0;
                    start.z = koopa->chestZ;
                    shellGame_SpillCoinStart(koopa->chestX, koopa->chestY + 4.0, koopa->chestZ);
                }
            }
            if (shellGame_Rule.result == 2) {
                if (koopa->timer == 98 && shellGame_Rule.answer == i) {
                        shellGame_IsPlaying = 0;
                        if (shellGame_IsIsland == 0) {
                            shellGame_GameObj->func_ptr = shellGame_EndMain;
                        } else {
                            shellGame_GameObj->func_ptr = shellGame_IslandEndMain;
                        }
                }
            } else if (koopa->timer == 98) {
                    shellGame_IsPlaying = 0;
                    if (shellGame_IsIsland == 0) {
                        shellGame_GameObj->func_ptr = shellGame_EndMain;
                    } else {
                        shellGame_GameObj->func_ptr = shellGame_IslandEndMain;
                    }
            }
            if (koopa->timer < 100) {
                koopa->timer++;
            }
        }
    }
}

// Lets a Koopa open the chest.
void shellGame_KoopaOpenStart(s16 no) {
    KoopaWork *koopa;

    shellGame_IsPlaying = 0;
    if (no < 0) {
        no = 0;
    } else if (no >= shellGame_Rule.koopaNum) {
        no = shellGame_Rule.koopaNum - 1;
    }
    koopa = &shellGame_Koopas[no];
    if (koopa->isOpen != 1) {
        koopa->isOpen = 1;
        koopa->timer = 0;
    }
}

// Clears the data of a Koopa and gives it a place on the circle.
void shellGame_KoopaWorkInit(omObjData *obj) {
    KoopaWork *koopa;

    koopa = &shellGame_Koopas[obj->work[0]];
    koopa->isOpen = 0;
    koopa->unk_02 = 0;
    koopa->timer = 0;
    koopa->angle = (360.0 / shellGame_Rule.koopaNum) * (obj->work[0] - (shellGame_Rule.koopaNum >> 1));
    if (shellGame_Rule.koopaNum & 1) {
        koopa->angle += 180.0;
    } else {
        koopa->angle += 45.0;
    }
    if (koopa->angle < 0.0) {
        koopa->angle += 360.0;
    }
    if (koopa->angle > 360.0) {
        koopa->angle -= 360.0;
    }
    koopa->unk_08 = 0;
    if (shellGame_Rule.koopaNum & 1) {
        koopa->angle = 360.0 - koopa->angle;
    }
    koopa->goalX = sindf(koopa->angle) * 340.0;
    koopa->goalY = 0.0f;
    koopa->goalZ = cosdf(koopa->angle) * 340.0;
    *(f32 *) &koopa->velY = koopa->moveAngle = koopa->speed = koopa->chestX = koopa->chestY = koopa->chestZ = 0.0f;
    koopa->chestOfsZ = 140.0f;
    koopa->chestOfsY = 60.0f;
    koopa->effectNo = -1;
}

// Sorts the Koopas by their angle.
void shellGame_KoopaSort(s16 *order) {
    f32 angles[5];
    f32 angle;
    KoopaWork *koopa;
    s16 no;
    u16 i;
    u16 j;

    koopa = shellGame_Koopas;
    for (i = 0; i < shellGame_Rule.koopaNum; i++, koopa++) {
        angles[i] = koopa->angle;
        order[i] = i;
    }
    for (i = 0; i < shellGame_Rule.koopaNum - 1; i++) {
        for (j = i + 1; j < shellGame_Rule.koopaNum; j++) {
            if (angles[i] > angles[j]) {
                angle = angles[j];
                angles[j] = angles[i];
                angles[i] = angle;
                no = order[j];
                order[j] = order[i];
                order[i] = no;
            }
        }
    }
}

// Chooses the pairs of neighbours that change places.
void shellGame_SwapPairSet(SwapPair *pair, u16 *order) {
    s16 idx1;
    s16 idx2;
    u16 dir;
    u16 i;

    idx2 = 0;
    dir = 0;
    for (i = 0; i < (shellGame_Rule.koopaNum >> 1); i++, pair++) {
        if (i == 0) {
            dir = shellGame_RandGet(0);
            idx1 = shellGame_RandGet(shellGame_Rule.koopaNum);
        } else {
            idx1 = (dir & 1) ? idx2 + 1 : idx2 - 1;
            if (idx1 >= shellGame_Rule.koopaNum) {
                idx1 = 0;
            } else if (idx1 < 0) {
                idx1 = shellGame_Rule.koopaNum - 1;
            }
        }
        idx2 = (dir & 1) ? idx1 + 1 : idx1 - 1;
        if (idx2 >= shellGame_Rule.koopaNum) {
            idx2 = 0;
        } else if (idx2 < 0) {
            idx2 = shellGame_Rule.koopaNum - 1;
        }
        pair->no1 = order[idx1];
        pair->angle1 = shellGame_Koopas[pair->no1].angle;
        pair->no2 = order[idx2];
        pair->angle2 = shellGame_Koopas[pair->no2].angle;
        if (dir & 1) {
            pair->midAngle = pair->angle1 + 360.0 / shellGame_Rule.koopaNum / 2.0;
            if (pair->midAngle > 360.0) {
                pair->midAngle -= 360.0;
            }
        } else {
            pair->midAngle = pair->angle1 - 360.0 / shellGame_Rule.koopaNum / 2.0;
            if (pair->midAngle < 0.0) {
                pair->midAngle += 360.0;
            }
        }
        if (shellGame_RandGet(0) & 1) {
            pair->side = 1;
        } else {
            pair->side = -1;
        }
    }
}

// Sets the curves on which the pairs change places. One goes outside, the other inside.
void shellGame_SwapStart(SwapPair *pairs) {
    SwapPair *pair;
    KoopaWork *koopa1;
    KoopaWork *koopa2;
    f64 midZ;
    omObjData *obj1;
    omObjData *obj2;
    u16 i;
    u16 no1;
    u16 no2;

    pair = pairs;
    for (i = 0; i < (shellGame_Rule.koopaNum >> 1); i++, pair++) {
        no1 = pair->no1;
        koopa1 = &shellGame_Koopas[no1];
        no2 = pair->no2;
        koopa2 = &shellGame_Koopas[no2];
        obj1 = shellGame_KoopaObjs[no1];
        obj2 = shellGame_KoopaObjs[no2];
        koopa1->startX = obj1->trans.x;
        koopa1->startY = obj1->trans.y;
        koopa1->startZ = obj1->trans.z;
        koopa2->startX = obj2->trans.x;
        koopa2->startY = obj2->trans.y;
        koopa2->startZ = obj2->trans.z;
        koopa1->endX = obj2->trans.x;
        koopa1->endY = obj2->trans.y;
        koopa1->endZ = obj2->trans.z;
        koopa2->endX = obj1->trans.x;
        koopa2->endY = obj1->trans.y;
        koopa2->endZ = obj1->trans.z;
        if (pair->side == 1) {
            koopa1->midX = sindf(pair->midAngle) * 360.0 * 1.5;
            koopa1->midY = 0;
            koopa1->midZ = cosdf(pair->midAngle) * 360.0 * 1.5;
            koopa2->midX = sindf(pair->midAngle) * 360.0 * 0.5;
            koopa2->midY = 0;
            midZ = cosdf(pair->midAngle) * 360.0 * 0.5;
        } else {
            koopa1->midX = sindf(pair->midAngle) * 360.0 * 0.5;
            koopa1->midY = 0;
            koopa1->midZ = cosdf(pair->midAngle) * 360.0 * 0.5;
            koopa2->midX = sindf(pair->midAngle) * 360.0 * 1.5;
            koopa2->midY = 0;
            midZ = cosdf(pair->midAngle) * 360.0 * 1.5;
        }
        koopa2->midZ = midZ;
    }
}

// Moves the pairs along their curves.
void shellGame_SwapMove(SwapPair *pair, f32 rate) {
    KoopaWork *koopa1;
    KoopaWork *koopa2;
    omObjData *obj1;
    omObjData *obj2;
    u16 i;
    u16 no2;
    u16 no1;

    i = 0;
    if ((shellGame_Rule.koopaNum >> 1) != 0) {
        do {
            no1 = pair->no1;
            koopa1 = &shellGame_Koopas[no1];
            no2 = pair->no2;
            koopa2 = &shellGame_Koopas[no2];
            obj1 = shellGame_KoopaObjs[no1];
            obj2 = shellGame_KoopaObjs[no2];
            shellGame_CurvePosGet(rate, &koopa1->startX, &koopa1->midX, &koopa1->endX, &koopa1->x);
            shellGame_CurvePosGet(rate, &koopa2->startX, &koopa2->midX, &koopa2->endX, &koopa2->x);
            obj1->trans.x = koopa1->x;
            obj1->trans.y = koopa1->y;
            obj1->trans.z = koopa1->z;
            obj2->trans.x = koopa2->x;
            obj2->trans.y = koopa2->y;
            obj2->trans.z = koopa2->z;
            shellGame_DustAdd(obj1, 7);
            shellGame_DustAdd(obj2, 7);
            i++;
            pair++;
        } while (i < (shellGame_Rule.koopaNum >> 1));
    }
}

// Gives the pairs their new places.
void shellGame_SwapEnd(SwapPair *pairs) {
    SwapPair *pair;
    KoopaWork *koopa1;
    KoopaWork *koopa2;
    omObjData *obj1;
    omObjData *obj2;
    u16 i;
    u16 no2;
    u16 no1;

    pair = pairs;
    for (i = 0; i < (shellGame_Rule.koopaNum >> 1); i++) {
        no1 = pair->no1;
        koopa1 = &shellGame_Koopas[no1];
        no2 = pair->no2;
        koopa2 = &shellGame_Koopas[no2];
        obj1 = shellGame_KoopaObjs[no1];
        obj2 = shellGame_KoopaObjs[no2];
        koopa1->angle = pair->angle2;
        obj1->trans.x = sindf(koopa1->angle) * 340.0;
        koopa1->goalX = obj1->trans.x;
        koopa1->goalY = obj1->trans.y = 0.0f;
        obj1->trans.z = cosdf(koopa1->angle) * 340.0;
        koopa1->goalZ = obj1->trans.z;
        koopa2->angle = pair->angle1;
        obj2->trans.x = sindf(koopa2->angle) * 340.0;
        koopa2->goalX = obj2->trans.x;
        obj2->trans.y = 0.0f;
        koopa2->goalY = 0.0f;
        pair++;
        obj2->trans.z = cosdf(koopa2->angle) * 340.0;
        koopa2->goalZ = obj2->trans.z;
    }
}

// The Koopa goes into the shell.
void shellGame_KoopaHideStart(omObjData *obj) {
    HmfModelData[obj->model[1]].motionSpeed = 1.0f;
}

// The Koopa comes out of the shell.
void shellGame_KoopaComeOutStart(omObjData *obj) {
    HmfModelData[obj->model[1]].motionSpeed = -1.0f;
}

// The chest opens.
void shellGame_ChestOpenStart(omObjData *obj) {
    HmfModelData[obj->model[2]].motionSpeed = 1.0f;
}

// The chest closes.
void shellGame_ChestCloseStart(omObjData *obj) {
    HmfModelData[obj->model[2]].motionSpeed = -1.0f;
}

// Keeps the result; the right chest gives ten coins.
void shellGame_ResultSet(u16 result) {
    shellGame_Result = result;
    if (result == 2) {
        GwPlayer[shellGame_PlayerNo].coins_mg += 0xA;
    }
}

// Makes the drawing commands of the background, rows that move at different speeds.
void shellGame_BgGfxMake(GfxWords *gfxStart, s16 sprite, s16 step, s32 posX, s32 posY, u16 count, f32 scaleX, f32 scaleY) {
    SprImage *image;
    Gfx *gfx;
    s32 i;
    s32 j;
    s32 tileNum;
    s16 width0;
    s16 h;
    s16 width;
    s16 x;
    s16 y;
    s16 shiftX;
    s16 shiftY;
    s32 centerX;
    s32 data;
    s32 tileH;
    s32 height;

    image = *HuSprResTbl[sprite];
    data = image->data;
    gfx = (Gfx *) gfxStart;
    h = image->height;
    width = image->width * scaleX;
    centerX = image->centerX * scaleX;
    y = posY - (s32) (image->centerY * scaleY);
    x = posX - centerX;
    shiftX = scaleX / 2.0f;
    shiftY = scaleY / 2.0f;
    width0 = image->width;
    if (width0 <= 80) {
        tileNum = h / 40;
    } else if (width0 <= 160) {
        tileNum = h / 20;
    } else if (width0 <= 320) {
        tileNum = h / 10;
    } else if (width0 <= 640) {
        tileNum = h / 5;
    } else {
        tileNum = h;
    }
    if (tileNum <= 0) {
        tileNum = 1;
    }
    tileH = h / tileNum;
    height = tileH * scaleY;
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, G_RM_NOOP2);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetColorDither(gfx++, G_CD_MAGICSQ);
    gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0);
    for (i = 0; i < count; i++) {
        switch (i % 3) {
            case 0:
                gDPSetPrimColor(gfx++, 0, 0, 0xD3, 0x98, 0x96, 0xFF);
                break;
            case 1:
                gDPSetPrimColor(gfx++, 0, 0, 0xF7, 0xFF, 0xC9, 0xFF);
                break;
            case 2:
                gDPSetPrimColor(gfx++, 0, 0, 0xDA, 0xBF, 0xBF, 0xFF);
                break;
        }
        for (j = 0; j < tileNum; j++) {
            gDPLoadTextureTile(gfx++, data + width0 * tileH * j, G_IM_FMT_I, G_IM_SIZ_8b, width0, tileH, 0, 0, width0 - 1, tileH - 1, 0, 0, 0, 0, 0, 0, 0);
            gSPScisTextureRectangle(gfx++, x << 2, (y + height * j) << 2, (x + width) << 2, (y + height * (j + 1)) << 2, 0, shellGame_BgRows[i].pos, 0, 0x400 >> shiftX, 0x400 >> shiftY);
        }
        shellGame_BgRows[i].pos -= shellGame_BgRows[i].speed;
        if (shellGame_BgRows[i].pos < -0xA00) {
            shellGame_BgRows[i].pos += 0x1400;
        } else if (shellGame_BgRows[i].pos > 0xA00) {
            shellGame_BgRows[i].pos -= 0x1400;
        }
        y += step;
    }
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
}
