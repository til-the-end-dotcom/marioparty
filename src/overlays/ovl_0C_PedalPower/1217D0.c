// Pedal Power: one player rotates the stick to pedal and lights a bulb, before the big Boo gets there. This file has
// the main function and the Boo.

#include "PedalPower.h"

// Never read.
s32 pedalPower_UnusedTime = 0;
u32 pedalPower_StartTime = 0;
u32 pedalPower_PlayTime = 0;
u32 pedalPower_FinishTime = 0;
s32 pedalPower_ExitTime = 0;
s32 pedalPower_ResultTime = 0;
s8 pedalPower_ResultMusicF = 0;
u8 pedalPower_TeresaTiltDir = 0;
u8 pedalPower_TeresaLaughF = 0;
s32 pedalPower_TeresaTime = 0;
s32 pedalPower_TeresaScareTime = 0;
s32 pedalPower_TeresaVanishTime = 0;
// Changes every eight frames: 0 = Boo wobbles in x, 1 = in y.
s32 pedalPower_TeresaVanishDir = 0;
// Byte 1 is the state of the attack (2 = Boo flies away), byte 2 = the sound of the attack was played.
u8 pedalPower_TeresaVanishSeF = 0;
f32 pedalPower_TeresaAttackSize = 0.7f;
// Never read.
s32 pedalPower_UnusedTbl[] = { 0, 0, 0 };
u8 pedalPower_PillarNum = 0;
u8 pedalPower_BulbAlpha = 255;
s32 pedalPower_LightTime = 0;
u8 pedalPower_MachineSeF = 0;
s32 pedalPower_GlowLevel = 0;
s32 pedalPower_GlowTime = 0;
u8 pedalPower_LightSeF = 0;
f32 pedalPower_PillarPosX[] = { -480.0f, -300.0f, -120.0f, 0.0f, 0.0f, 0.0f };
// Set, but never read.
u16 pedalPower_GroupPlayerNo = 0;
u8 pedalPower_CoinF = 0;
// Turns of the pedals in this half second.
u16 pedalPower_TurnNum = 0;
u16 pedalPower_PedalTime = 0;
u16 pedalPower_CheerF = 0;
u16 pedalPower_SlowNum = 0;
// Light power at the last cheer.
u16 pedalPower_CheerPower = 0;
// 1 = a good computer player, -1 = a slow one.
s8 pedalPower_ComType = 0;

void omVibrate(s16 player, s16 duration, s16 off, s16 on);
s16 HuAudFXStopId(s16 seId);
void HuAudFXStopAll(void);

// Starts the overlay: sets up the systems and creates the objects.
void pedalPower_OvlEntry(void) {
    Hu3DAnimInit(0x20);
    Hu3DGridHitListInit(&MgHitList, 64);
    HmfSprInit(32);
    omInitObjMan(32, 0);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 160);
    MgPlayStatInitSet();
    Center.x = 50.0f;
    Center.y = 200.0f;
    Center.z = -100.0f;
    CRot.x = CRot.y = CRot.z = 0.0f;
    CZoom = 1750.0f;
    pedalPower_CameraInit();
    pedalPower_MesCheck();
    pedalPower_PedalSpeed = 0;
    pedalPower_LightPower = 0;
    pedalPower_Result = 0;
    pedalPower_PlayerCreate();
    pedalPower_StageCreate();
    pedalPower_TeresaCreate();
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 16, 16, 16);
    HmfLightDirSet(1, -43.0f, -18.0f, -110.0f);
    HmfLightColorSet(1, 0, 0, 0);
    HmfLightDirSet(2, 9.0f, -17.0f, 118.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightDirSet(3, -43.0f, -18.0f, -110.0f);
    HmfLightColorSet(3, 0, 0, 0);
    Hu3DBGColorSet(0, 15, 0);
    SetFadeInTypeAndTime(0, 16);
}

// Sets up the camera.
void pedalPower_CameraInit(void) {
    s16 cameraNo;
    u8 viewNo;

    omCameraInit(1);
    cameraNo = omCameraViewAdd();
    viewNo = cameraNo;
    ScissorSet(viewNo, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);
    ViewportSet(viewNo, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(cameraNo, 30.0f, 80.0f, 8000.0f);
}

// Reads the state of the messages, but does nothing with it.
void pedalPower_MesCheck(void) {
    if (GMesStatAllGet() != 0) {
        GMesStatAllGet();
    }
}

// Shows the start message and ends the game after 900 frames.
void pedalPower_StateMain(s32 obj, u32 time) {
    u32 limit;
    switch (mgPlayStat) {
    case 0:
        GMesStatAllGet();
        if (time == 0) {
            GMesCreate(0);
            if (GMesStatAllGet() != 0) {
                GMesStatAllGet();
                break;
            }
        } else {
            if (time >= 60) {
                MgPlayStatGameSet();
                break;
            }
        }
        break;
    case 1:
        // The do { } while (0) does nothing; without it the constant is on the other side of the comparison.
        do {
            limit = 900;
        } while (0);
        if (limit == time) {
            MgPlayStatFinishSet();
        }
        break;
    case 2:
        break;
    }
}

// Lower half of PlayerNo.
extern s16 pedalPower_PlayerNoLow;

// Runs the phases of the minigame.
void pedalPower_Main(s32 obj) {
    MgPlayStatUpdate();
    switch (mgPlayStat) {
    case 0:
        if (pedalPower_StartTime >= 61) {
            MgPlayStatGameSet();
        }
        pedalPower_StateMain(obj, pedalPower_StartTime);
        pedalPower_StartTime++;
        break;
    case 1:
        if (pedalPower_PlayTime == 0) {
            PlayMusic(0x20);
        }
        pedalPower_StateMain(obj, pedalPower_PlayTime);
        pedalPower_PlayTime++;
        break;
    case 2:
        HuAudFXStopId(0x22C);
        HuAudFXStopId(0x22E);
        if (pedalPower_ResultTime == 36) {
            if (pedalPower_Result == 2) {
                PlaySound(0x230);
            } else if (_CheckFlag(FLAG_ISLAND) == 0) {
                CharFXPlayPlayer(0x451, pedalPower_PlayerNoLow);
            }
        } else if ((pedalPower_Result == 1 && pedalPower_ResultTime == 100) || (pedalPower_Result == 2 && pedalPower_ResultTime == 72)) {
            if (_CheckFlag(FLAG_ISLAND) == 0) {
                InitFadeOut(0, 0x14);
                MgPlayStatExitSet();
            }
        }
        if (_CheckFlag(FLAG_ISLAND) != 0 && pedalPower_ResultTime == 72 && (pedalPower_Result == 1 || pedalPower_Result == 2)) {
            InitFadeOut(0, 0x14);
            MgPlayStatExitSet();
        }
        if (pedalPower_FinishTime == 0) {
            HuAudSeqFadeOut(0x28);
            if (_CheckFlag(FLAG_ISLAND) == 0 && pedalPower_Result == 2) {
                GMesCreate(0xE);
            } else {
                GMesCreate(2);
            }
        } else if (GMesStatAllGet() == 0 || (GMesStatAllGet() & 2)) {
            if (pedalPower_Result == 1 && pedalPower_ResultMusicF == 0) {
                if (_CheckFlag(FLAG_ISLAND) == 0) {
                    PlayMusic(0x33);
                    pedalPower_ResultMusicF = 1;
                }
            } else if (pedalPower_Result == 2 && pedalPower_ResultMusicF == 0) {
                if (_CheckFlag(FLAG_ISLAND) == 0) {
                    PlayMusic(0x34);
                    pedalPower_ResultMusicF = 1;
                }
            }
            pedalPower_ResultTime++;
        }
        pedalPower_StateMain(obj, pedalPower_FinishTime);
        pedalPower_FinishTime++;
        break;
    case 3:
        if (_CheckFlag(FLAG_ISLAND) == 1 && GMesWait() == 1) {
            InitFadeOut(0, 0x14);
        }
        HuAudFXStopId(0x22D);
        HuAudFXStopId(0x22F);
        HuAudFXStopId(0x230);
        if (WipeStatGet() == 0) {
            HuAudFXStopAll();
            omOvlReturnEx(1);
        }
        pedalPower_ExitTime++;
        break;
    }
}

void pedalPower_TeresaCreate(void) {
    omAddObj(2, 2, 0, -1, &pedalPower_TeresaInit);
}

// Loads the Boo, its light and its see-through parts.
void pedalPower_TeresaInit(omObjData* obj) {
    UnkPedalPowerStruct* work;

    obj->data = HuMemAllocTag(sizeof(UnkPedalPowerStruct), 0x7918);
    memset(obj->data, 0, sizeof(UnkPedalPowerStruct));
    work = obj->data;
    pedalPower_TeresaPos.x = 400.0f;
    pedalPower_TeresaPos.y = 250.0f;
    pedalPower_TeresaPos.z = 600.0f;
    obj->trans.x = 400.0f;
    obj->trans.y = pedalPower_TeresaPos.y;
    obj->trans.z = pedalPower_TeresaPos.z;
    obj->scale.z = 1.2f;
    obj->scale.y = 1.2f;
    obj->scale.x = 1.2f;
    obj->rot.y = -45.0f;
    obj->func_ptr = &pedalPower_TeresaMain;
    obj->model[0] = LoadFormFile(0xA0088, 0x649);
    MgObjSpriteModelAdd(obj, 1, 0x26, 0x64D, 8);
    HmfSprColorSet(work->unk_22, 255, 255, 255);
    HmfSprAlphaSet(work->unk_22, 255);
    Hu3DMotionAttrChange(obj->model[0], 2, 1);
    Hu3DModelColorChangeInit(obj->model[0]);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
}

extern u8 pedalPower_TeresaSeVol;
// Used only for the volume.
extern u8 pedalPower_TeresaSePan;
// y of TeresaPos.
extern f32 pedalPower_TeresaPosY;
void HuAudFXVolSet(s16 channel, s8 vol);
void pedalPower_TeresaVanish(omObjData *arg0);
void pedalPower_TeresaAttack(omObjData *arg0);

// Boo comes closer. When there is enough light, he wobbles.
void pedalPower_TeresaMain(omObjData *obj) {
    s32 handle;
    s32 pan;
    s32 period;
    s32 volume;
    f32 wobble;

    Hu3DModelTPLvlSet(obj->model[0], 0x40);
    if (pedalPower_Result == 1) {
        pedalPower_TeresaVanish(obj);
    }
    if (pedalPower_Result == 2) {
        pedalPower_TeresaAttack(obj);
    }
    if (mgPlayStat == 1) {
        period = rand8() & 3;
        period = period * 30 + 60;
        if (pedalPower_TeresaTime % period == 0) {
            pedalPower_TeresaLaughF = 0;
        }
        if (pedalPower_TeresaLaughF == 0) {
            handle = PlaySound(0x231);
            pan = (obj->trans.x + 150.0f) / 550.0f * 16.0f;
            pedalPower_TeresaSePan = pan;
            volume = 127 - pan;
            pedalPower_TeresaSeVol = volume;
            HuAudFXVolSet(handle, volume);
            pedalPower_TeresaLaughF = 1;
        }
        if (obj->trans.x <= -60.0f) {
            obj->trans.y -= 1.5f;
            if (obj->trans.y < 100.0f) {
                obj->trans.y = 100.0f;
            }
            if (obj->scale.y < 1.2f) {
                obj->scale.y += 0.05f;
            } else if (obj->scale.y > 1.2f) {
                obj->scale.y -= 0.05f;
            }
            obj->rot.y = -45.0f;
            obj->rot.z = 0.0f;
            pedalPower_Result = 2;
        } else {
            obj->trans.y = sindf((u32) pedalPower_TeresaTime) * 64.0f + pedalPower_TeresaPosY;
            if (pedalPower_LightPower >= 35) {
                wobble = sindf((u32) (pedalPower_TeresaScareTime * 5)) * 0.5f;
                obj->scale.x = 1.2f - wobble;
                obj->scale.y = wobble + 1.2f;
                pedalPower_TeresaScareTime++;
            } else {
                if (obj->scale.y < 1.2f - 0.05f) {
                    obj->scale.y += 0.05f;
                } else if (obj->scale.y > 1.2f + 0.05f) {
                    obj->scale.y -= 0.05f;
                } else {
                    obj->scale.y = 1.2f;
                }
                obj->rot.y = -45.0f;
            }
            if (pedalPower_TeresaTiltDir == 1) {
                obj->rot.z += 1.5f;
                if (obj->rot.z > 20.0f) {
                    pedalPower_TeresaTiltDir = 0;
                }
            } else if (pedalPower_TeresaTiltDir == 0) {
                obj->rot.z -= 1.5f;
                if (obj->rot.z < -40.0f) {
                    pedalPower_TeresaTiltDir = 1;
                }
            }
        }
        obj->trans.x -= 0.85f;
        if (obj->trans.x < -150.0f) {
            obj->trans.x = -150.0f;
        }
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
        Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
        pedalPower_TeresaTime++;
    }
}

typedef struct {
    /* 0x00 */ s16 teresa;
    /* 0x02 */ s16 flash;
} TeresaModels;

// The player has won: Boo gets smaller and vanishes.
void pedalPower_TeresaVanish(omObjData *obj) {
    f64 angle;
    f64 angle2;
    s32 time;
    s32 time2;

    obj->scale.x -= 0.04f;
    obj->scale.y -= 0.04f;
    obj->scale.z -= 0.04f;
    if (!(pedalPower_TeresaVanishTime & 7)) {
        pedalPower_TeresaVanishDir ^= 1;
    }
    if (pedalPower_TeresaVanishDir != 0) {
        time = pedalPower_TeresaVanishTime * 0x2D;
        angle = (f64) time;
        if (time < 0) {
            angle += 4294967296.0;
        }
        obj->scale.y += sindf((f32) angle) * 0.5f;
    } else {
        time2 = pedalPower_TeresaVanishTime * 0x2D;
        angle2 = (f64) time2;
        if (time2 < 0) {
            angle2 += 4294967296.0;
        }
        obj->scale.x += sindf((f32) angle2) * 0.5f;
    }
    if (obj->scale.x < 0.0f) {
        obj->scale.x = 0.0f;
    }
    if (obj->scale.y < 0.0f) {
        obj->scale.y = 0.0f;
    }
    if (obj->scale.z < 0.0f) {
        obj->scale.z = 0.0f;
    }
    if (obj->scale.z <= 0.1f) {
        Hu3DModelAttrChange(((TeresaModels *) obj->model)->teresa, 4, 4);
        if (pedalPower_TeresaVanishSeF == 0) {
            PlaySound(0x232);
            pedalPower_TeresaVanishSeF = 1;
        }
        Hu3DModelPosSet(((TeresaModels *) obj->model)->flash, obj->trans.x, obj->trans.y - 100.0f, obj->trans.z);
        Hu3DModelAttrChange(((TeresaModels *) obj->model)->flash, 4, 0);
    }
    pedalPower_TeresaVanishTime += 1;
}

extern f32 pedalPower_TeresaScale;
extern u32 pedalPower_TeresaAttackTime;
// Upper half of the file number of the character. 1 is handled differently from the others.
extern u16 pedalPower_CharDir;
extern f32 pedalPower_PlayerPos;
// y of PlayerPos.
extern f32 pedalPower_PlayerPosY;

// The player has lost: Boo grabs the player and flies away.
void pedalPower_TeresaAttack(omObjData *obj) {
    if ((&pedalPower_TeresaVanishSeF)[1] == 2) {
        obj->trans.x -= 3.0f;
        obj->trans.y += 3.0f;
    } else {
        s16 *player = &pedalPower_PlayerNoLow;

        omVibrate(*player, 0x14, 0, 0x14);
        if ((&pedalPower_TeresaVanishSeF)[2] == 0) {
            if (_CheckFlag(FLAG_ISLAND) == 0) {
                CharFXPlayPlayer(0x45F, *player);
                PlaySound(0x22F);
            }
            (&pedalPower_TeresaVanishSeF)[2] = 1;
        }
        pedalPower_TeresaScale = sindf(pedalPower_TeresaAttackTime * 30) * pedalPower_TeresaAttackSize;
        if (pedalPower_TeresaScale < 0.0f) {
            pedalPower_TeresaScale = -pedalPower_TeresaScale;
        }
        pedalPower_TeresaScale += 1.0f;
        if (pedalPower_TeresaScale < 1.2f) {
            pedalPower_TeresaScale = 1.2f;
        }
        obj->scale.x = obj->scale.y = obj->scale.z = pedalPower_TeresaScale;
        pedalPower_TeresaAttackSize -= 0.02f;
        if (pedalPower_TeresaAttackSize < 0.0f) {
            pedalPower_TeresaAttackSize = 0.0f;
            (&pedalPower_TeresaVanishSeF)[1] = 2;
        }
        pedalPower_TeresaAttackTime++;
        if (pedalPower_CharDir == 1) {
            if (pedalPower_PlayerPos + 10.0f < obj->trans.x) {
                obj->trans.x -= 3.0f;
            } else {
                obj->trans.x = pedalPower_PlayerPos + 10.0f;
            }
            if (pedalPower_PlayerPosY + 130.0f < obj->trans.y) {
                obj->trans.y -= 3.0f;
            } else {
                obj->trans.y = pedalPower_PlayerPosY + 130.0f;
            }
        } else {
            if (pedalPower_PlayerPos - 20.0f < obj->trans.x) {
                obj->trans.x -= 3.0f;
            } else {
                obj->trans.x = pedalPower_PlayerPos - 20.0f;
            }
            if (pedalPower_PlayerPosY + 120.0f < obj->trans.y) {
                obj->trans.y -= 3.0f;
            } else {
                obj->trans.y = pedalPower_PlayerPosY + 120.0f;
            }
        }
    }
    pedalPower_TeresaPos.x = obj->trans.x;
    pedalPower_TeresaPos.y = obj->trans.y;
    pedalPower_TeresaPos.z = obj->trans.z;
}
