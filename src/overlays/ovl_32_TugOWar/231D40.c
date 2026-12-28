// Tug o' War: the ground with the round things that roll over it (probably tumbleweeds), the Piranha Plant and the
// coins.

#include "common.h"

f32 tugOWar_WaveSprScale = 2.5f;
s8 tugOWar_EatEndF = 0;
s8 tugOWar_OpeningEndF = 0;
s8 tugOWar_CoinEndF = 0;
s8 tugOWar_RollStartF = 0;
s8 tugOWar_RollF = 0;
s32 tugOWar_RollWait = 0;
s8 tugOWar_SideRollInitF[] = { 0, 0, 0, 0 };
s8 tugOWar_SideRollF[] = { 0, 0, 0, 0 };
s8 tugOWar_SideRollEndF[] = { 0, 0, 0, 0 };
s32 tugOWar_SideRollWait[] = { 0, 0 };
s8 tugOWar_CameraEndF = 0;
s8 tugOWar_MusicF = 0;
f32 tugOWar_WavePos = 0.0f;
f32 tugOWar_OpeningRollRot = 0.0f;
f32 tugOWar_OpeningRollTime = 0.0f;
f32 tugOWar_OpeningRollFallY = 0.0f;
f32 tugOWar_OpeningRollSpeed = 14.0f;
f32 tugOWar_OpeningRollFallSpeed = 16.0f;
f32 tugOWar_OpeningRollBounce = 0.0f;
s8 tugOWar_CoinNum = 0;
s8 tugOWar_CoinShowNum = 0;
s8 tugOWar_EatStartF = 0;
s8 tugOWar_CoinStartF = 0;
s32 tugOWar_CoinTime = 0;

s32 tugOWar_AnimLoad(s32 arg0);
s32 Hu3DDisplayListModelCreate(s32 attr, void *dl, s32 mode);
u16 HmfSprModelLink(s16 index, s32 arg1);

// 1 = to the left.
extern s8 tugOWar_RollDir;
extern f32 tugOWar_RollRot;
extern f32 tugOWar_RollTime;
extern f32 tugOWar_RollFallY;
extern f32 tugOWar_RollSpeed;
extern f32 tugOWar_RollFallSpeed;
extern f32 tugOWar_RollBounce;
int guRandom(void);

// Every 211 frames something rolls in from one side and falls over the edge.
void tugOWar_RollMain(omObjData *obj, u8 no) {
    if (++tugOWar_RollWait >= 211 && tugOWar_RollF != 1) {
        tugOWar_RollStartF = 1;
    }
    if (tugOWar_RollStartF == 1) {
        tugOWar_RollStartF = 0;
        tugOWar_RollF = 1;
        tugOWar_RollDir = guRandom() & 1;
        tugOWar_RollRot = 0.0f;
        tugOWar_RollTime = 0.0f;
        tugOWar_RollFallY = 0.0f;
        tugOWar_RollSpeed = 14.0f;
        tugOWar_RollFallSpeed = 16.0f;
        tugOWar_RollBounce = 0.0f;
        if (tugOWar_RollDir == 1) {
            Hu3DModelPosSet(obj->model[no + 2], 900.0f, 450.0f, 130.0f);
        } else {
            Hu3DModelPosSet(obj->model[no + 2], -900.0f, 450.0f, 130.0f);
        }
        Hu3DModelAttrChange(obj->model[no + 2], 4, 0);
        Hu3DModelAttrChange(obj->model[no + 5], 4, 0);
    }
    if (tugOWar_RollF == 1) {
        if (tugOWar_RollDir == 1) {
            Hu3DModelRotSet(obj->model[no + 2], 0.0f, 0.0f, tugOWar_RollRot += 12.2);
            HmfModelData[obj->model[no + 2]].posX -= tugOWar_RollSpeed;
            if (tugOWar_RollBounce >= 0.0f) {
                HmfModelData[obj->model[no + 2]].posY = tugOWar_RollFallY + tugOWar_RollBounce + 450.0f;
            } else {
                HmfModelData[obj->model[no + 2]].posY = tugOWar_RollFallY - tugOWar_RollBounce + 450.0f;
            }
            if (HmfModelData[obj->model[no + 2]].posX < 230.0f) {
                Hu3DModelAttrChange(obj->model[no + 5], 4, 4);
                tugOWar_RollSpeed *= 0.94f;
                tugOWar_RollFallY -= tugOWar_RollFallSpeed;
                tugOWar_RollFallSpeed += 1.2f;
            } else {
                tugOWar_RollBounce = sindf(tugOWar_RollTime / 100.0f * 360.0f) * 25.0f;
                tugOWar_RollTime += 4.0f;
            }
        } else {
            Hu3DModelRotSet(obj->model[no + 2], 0.0f, 0.0f, tugOWar_RollRot -= 12.2);
            HmfModelData[obj->model[no + 2]].posX += tugOWar_RollSpeed;
            if (tugOWar_RollBounce >= 0.0f) {
                HmfModelData[obj->model[no + 2]].posY = tugOWar_RollFallY + tugOWar_RollBounce + 450.0f;
            } else {
                HmfModelData[obj->model[no + 2]].posY = tugOWar_RollFallY - tugOWar_RollBounce + 450.0f;
            }
            if (HmfModelData[obj->model[no + 2]].posX > -230.0f) {
                Hu3DModelAttrChange(obj->model[no + 5], 4, 4);
                tugOWar_RollSpeed *= 0.94f;
                tugOWar_RollFallY -= tugOWar_RollFallSpeed;
                tugOWar_RollFallSpeed += 1.2f;
            } else {
                tugOWar_RollBounce = sindf(tugOWar_RollTime / 100.0f * 360.0f) * 25.0f;
                tugOWar_RollTime += 4.0f;
            }
        }
        if (HmfModelData[obj->model[no + 2]].posY < 0.0f) {
            Hu3DModelAttrChange(obj->model[no + 2], 4, 4);
            tugOWar_RollF = 0;
            tugOWar_RollWait = 0;
        }
        Hu3DModelPosSet(obj->model[no + 5], HmfModelData[obj->model[no + 2]].posX, 400.0f, HmfModelData[obj->model[no + 2]].posZ);
    }
}

// 1 = to the left.
extern s8 tugOWar_SideRollDir[];
extern s8 tugOWar_SideRollSwayDir[];
extern s32 tugOWar_SideRollWaitMax[];
extern f32 tugOWar_SideRollRot[];
extern f32 tugOWar_SideRollTime[];
extern f32 tugOWar_SideRollFallY[];
extern f32 tugOWar_SideRollSpeed[];
extern f32 tugOWar_SideRollFallSpeed[];
extern f32 tugOWar_SideRollBounce[];

// The same for one that first rocks on its place for some time.
void tugOWar_SideRollMain(omObjData *obj, f32 x, f32 z, s16 waitMax, u8 dir, u8 no) {
    if (tugOWar_SideRollInitF[no] == 0) {
        tugOWar_SideRollInitF[no] = 1;
        tugOWar_SideRollDir[no] = dir;
        tugOWar_SideRollSwayDir[no] = 0;
        tugOWar_SideRollRot[no] = guRandom() % 40 - 20;
        tugOWar_SideRollTime[no] = 0.0f;
        tugOWar_SideRollFallY[no] = 0.0f;
        tugOWar_SideRollSpeed[no] = 14.0f;
        tugOWar_SideRollFallSpeed[no] = 16.0f;
        tugOWar_SideRollBounce[no] = 0.0f;
        tugOWar_SideRollWaitMax[no] = waitMax;
        Hu3DModelPosSet(obj->model[no + 3], x, 450.0f, z);
        Hu3DModelAttrChange(obj->model[no + 3], 4, 0);
        Hu3DModelAttrChange(obj->model[no + 6], 4, 0);
    }
    if (tugOWar_SideRollEndF[no] == 0) {
        if (++tugOWar_SideRollWait[no] > tugOWar_SideRollWaitMax[no] && tugOWar_SideRollF[no] != 1) {
            tugOWar_SideRollF[no] = 1;
        }
        if (tugOWar_SideRollSwayDir[no] == 0) {
            if ((tugOWar_SideRollRot[no] += 0.4f) > 2.0f) {
                tugOWar_SideRollSwayDir[no] = 1;
            }
        } else {
            if ((tugOWar_SideRollRot[no] -= 0.4f) < -2.0f) {
                tugOWar_SideRollSwayDir[no] = 0;
            }
        }
        Hu3DModelRotSet(obj->model[no + 3], 0.0f, 0.0f, tugOWar_SideRollRot[no]);
    }
    if (tugOWar_SideRollF[no] == 1) {
        if (tugOWar_SideRollDir[no] == 1) {
            Hu3DModelRotSet(obj->model[no + 3], 0.0f, 0.0f, tugOWar_SideRollRot[no] += 12.2);
            HmfModelData[obj->model[no + 3]].posX -= tugOWar_SideRollSpeed[no];
            if (tugOWar_SideRollBounce[no] >= 0.0f) {
                HmfModelData[obj->model[no + 3]].posY = tugOWar_SideRollFallY[no] + tugOWar_SideRollBounce[no] + 450.0f;
            } else {
                HmfModelData[obj->model[no + 3]].posY = tugOWar_SideRollFallY[no] - tugOWar_SideRollBounce[no] + 450.0f;
            }
            if (HmfModelData[obj->model[no + 3]].posX < 230.0f) {
                Hu3DModelAttrChange(obj->model[no + 6], 4, 4);
                tugOWar_SideRollSpeed[no] *= 0.94f;
                tugOWar_SideRollFallY[no] -= tugOWar_SideRollFallSpeed[no];
                tugOWar_SideRollFallSpeed[no] += 1.2f;
            } else {
                tugOWar_SideRollBounce[no] = sindf(tugOWar_SideRollTime[no] / 100.0f * 360.0f) * 25.0f;
                tugOWar_SideRollTime[no] += 4.0f;
            }
        } else {
            Hu3DModelRotSet(obj->model[no + 3], 0.0f, 0.0f, tugOWar_SideRollRot[no] -= 12.2);
            HmfModelData[obj->model[no + 3]].posX += tugOWar_SideRollSpeed[no];
            if (tugOWar_SideRollBounce[no] >= 0.0f) {
                HmfModelData[obj->model[no + 3]].posY = tugOWar_SideRollFallY[no] + tugOWar_SideRollBounce[no] + 450.0f;
            } else {
                HmfModelData[obj->model[no + 3]].posY = tugOWar_SideRollFallY[no] - tugOWar_SideRollBounce[no] + 450.0f;
            }
            if (HmfModelData[obj->model[no + 3]].posX > -230.0f) {
                Hu3DModelAttrChange(obj->model[no + 6], 4, 4);
                tugOWar_SideRollSpeed[no] *= 0.94f;
                tugOWar_SideRollFallY[no] -= tugOWar_SideRollFallSpeed[no];
                tugOWar_SideRollFallSpeed[no] += 1.2f;
            } else {
                tugOWar_SideRollBounce[no] = sindf(tugOWar_SideRollTime[no] / 100.0f * 360.0f) * 25.0f;
                tugOWar_SideRollTime[no] += 4.0f;
            }
        }
        if (HmfModelData[obj->model[no + 3]].posY < 0.0f) {
            Hu3DModelAttrChange(obj->model[no + 3], 4, 4);
            tugOWar_SideRollF[no] = 0;
            tugOWar_SideRollEndF[no] = 1;
            tugOWar_SideRollWait[no] = 0;
        }
        Hu3DModelPosSet(obj->model[no + 6], HmfModelData[obj->model[no + 3]].posX, 400.0f, HmfModelData[obj->model[no + 3]].posZ);
    }
}

extern u8 omAllPauseF;
extern void *tugOWar_WaveSprDL;
extern u16 tugOWar_WaveSprAnim;
void tugOWar_WaveSprDraw(Gfx *dl, u16 group, s32 no, s32 x, s32 y, s32 offset, s32 step, f32 amplitude, s32 speed, s32 parts, f32 scale);

// Opening: the camera moves back, then the first one rolls over the ground.
void tugOWar_GroundMain(omObjData *obj) {
    if (omPauseChk() + omAllPauseF == 0) {
        tugOWar_WavePos += 0.25f;
        if (tugOWar_OpeningEndF == 0) {
            if (tugOWar_CameraEndF == 0) {
                Center.z += 24.466f;
                tugOWar_WaveSprScale -= 0.016666211f;
                if (Center.z > 636.0f) {
                    Center.z = 636.0f;
                    tugOWar_CameraEndF = 1;
                }
            }
            if (tugOWar_CameraEndF == 1) {
                if (tugOWar_MusicF == 0) {
                    PlayMusic(34);
                    tugOWar_MusicF = 1;
                }
                Hu3DModelRotSet(obj->model[2], 0.0f, 0.0f, tugOWar_OpeningRollRot += 16.2);
                HmfModelData[obj->model[2]].posX -= tugOWar_OpeningRollSpeed;
                if (tugOWar_OpeningRollBounce >= 0.0f) {
                    HmfModelData[obj->model[2]].posY = tugOWar_OpeningRollFallY + tugOWar_OpeningRollBounce + 450.0f;
                } else {
                    HmfModelData[obj->model[2]].posY = tugOWar_OpeningRollFallY - tugOWar_OpeningRollBounce + 450.0f;
                }
                if (HmfModelData[obj->model[2]].posX < 230.0f) {
                    Hu3DModelAttrChange(obj->model[5], 4, 4);
                    tugOWar_OpeningRollSpeed *= 0.94f;
                    tugOWar_OpeningRollFallY -= tugOWar_OpeningRollFallSpeed;
                    tugOWar_OpeningRollFallSpeed += 1.2f;
                } else {
                    tugOWar_OpeningRollBounce = sindf(tugOWar_OpeningRollTime / 100.0f * 360.0f) * 25.0f;
                    tugOWar_OpeningRollTime += 4.0f;
                }
                if (HmfModelData[obj->model[2]].posY < 0.0f) {
                    Hu3DModelAttrChange(obj->model[2], 4, 4);
                    tugOWar_OpeningEndF = 1;
                }
                Hu3DModelPosSet(obj->model[5], HmfModelData[obj->model[2]].posX, 400.0f, HmfModelData[obj->model[2]].posZ);
            }
        } else {
            tugOWar_RollMain(obj, 0);
        }
        tugOWar_SideRollMain(obj, 420.0f, -120.0f, 420, 1, 0);
        tugOWar_SideRollMain(obj, -360.0f, 135.0f, 630, 0, 1);
    }
    tugOWar_WaveSprDraw(tugOWar_WaveSprDL, tugOWar_WaveSprAnim, 0, 160, 75, tugOWar_WavePos, 1, 0.75f, 40, 1, tugOWar_WaveSprScale);
}

typedef struct { char pad_00[4]; s8 state; s8 floorNo; char pad_06[0x26]; } GroundWork;
extern s16 tugOWar_WaveSprModel;

// Loads the ground and the things around it.
void tugOWar_GroundInit(omObjData *obj) {
    GroundWork *work;
    void *data;
    s16 i;
    s16 animNo;
    s16 sprNo;
    s8 loaded;

    obj->data = work = HuMemAllocTag(0x2C, 31000);
    memset(work, 0, 0x2C);
    work->state = 1;
    work->floorNo = 0;
    obj->model[0] = -1;
    obj->model[0] = ModelRead(0x460000, 0x299);
    obj->model[1] = ModelRead(0x46000D, 0x299);
    loaded = 0;
    for (i = 0; i < 3; i++) {
        if (loaded == 0) {
            obj->model[2] = ModelRead(0x46000E, 0x689);
            loaded = 1;
        } else {
            obj->model[i + 2] = Hu3DModelLink(obj->model[2]);
        }
        Hu3DModelColorChangeInit(obj->model[i + 2]);
        Hu3DModelTPLvlSet(obj->model[i + 2], 0x40);
        Hu3DModelDynamicFree(obj->model[i + 2]);
    }
    loaded = 0;
    for (i = 0; i < 3; i++) {
        if (loaded == 0) {
            obj->model[5] = ModelRead2(6, 0x699);
            loaded = 1;
        } else {
            obj->model[i + 5] = Hu3DModelLink(obj->model[5]);
        }
    }
    obj->trans.x = obj->trans.y = 0.0f;
    obj->trans.z = -100.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[2], 600.0f, 450.0f, 130.0f);
    data = DataRead(0x460024);
    if (data != NULL) {
        animNo = SprAnimRead(data);
        if (animNo != -1) {
            sprNo = SprCreate(1, 0);
            SprAnimSet(sprNo, 0, animNo, 0);
            SprAttrSet(sprNo, 0, 0x4000);
            SprPosSet(sprNo, 0, 160, 120);
            SprScaleSet(sprNo, 0, 2.0f, 2.0f);
            SprAttrSet(sprNo, 0, 0x503C);
        }
        DataClose(data);
    }
    tugOWar_WaveSprAnim = tugOWar_AnimLoad(0x3B000E);
    tugOWar_WaveSprDL = HuMemAllocTag(0x1000, 31000);
    if (tugOWar_WaveSprDL != NULL) {
        memset(tugOWar_WaveSprDL, 0, 0x1000);
        tugOWar_WaveSprModel = Hu3DDisplayListModelCreate(160, tugOWar_WaveSprDL, 0);
        tugOWar_WaveSprDraw(tugOWar_WaveSprDL, tugOWar_WaveSprAnim, 0, 160, 75, 0, 1, 0.75f, 40, 1, tugOWar_WaveSprScale);
    }
    obj->func_ptr = tugOWar_GroundMain;
}

extern s8 tugOWar_FallEndF;
extern s8 tugOWar_Winner;
extern s8 tugOWar_PlayerNo[];
extern s8 tugOWar_EatenSide;
extern s8 tugOWar_BowserGameF;
f32 Hu3DMotionTimeGet(s16 modelId);
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);

typedef struct { s8 dispF; s8 endF; f32 x; f32 y; f32 z; f32 speedY; } CoinWork;
extern CoinWork tugOWar_Coin[];
// The Piranha Plant eats the losers and spits out coins for the winners.
void tugOWar_PlantMain(omObjData *obj) {
    s8 i;
    f32 time;

    if (tugOWar_FallEndF == 1) {
        if (tugOWar_EatStartF == 0) {
            PlaySound(859);
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            Hu3DModelAttrChange(obj->model[1], 4, 0);
            if (tugOWar_EatenSide == 0) {
                for (i = 0; i < 3; i++) {
                    Hu3DModelAttrChange(MgPlayerObjs[i + 1]->model[0], 4, 4);
                }
            } else {
                Hu3DModelAttrChange(MgPlayerObjs[0]->model[0], 4, 4);
            }
            tugOWar_CoinNum = 0;
            switch (tugOWar_Winner) {
                case 0:
                    for (i = 1; i < 4; i++) {
                        if (GwPlayer[tugOWar_PlayerNo[i]].coins >= 5) {
                            GwPlayer[tugOWar_PlayerNo[0]].coins_mg += 5;
                            GwPlayer[tugOWar_PlayerNo[i]].coins_mg -= 5;
                        } else {
                            GwPlayer[tugOWar_PlayerNo[0]].coins_mg += 5;
                            GwPlayer[tugOWar_PlayerNo[i]].coins_mg -= GwPlayer[tugOWar_PlayerNo[i]].coins;
                        }
                    }
                    tugOWar_CoinNum = GwPlayer[tugOWar_PlayerNo[0]].coins_mg;
                    break;
                case 1:
                    if (GwPlayer[tugOWar_PlayerNo[0]].coins >= 15) {
                        GwPlayer[tugOWar_PlayerNo[0]].coins_mg -= 15;
                    } else {
                        GwPlayer[tugOWar_PlayerNo[0]].coins_mg -= GwPlayer[tugOWar_PlayerNo[0]].coins;
                    }
                    for (i = 1; i < 4; i++) {
                        GwPlayer[tugOWar_PlayerNo[i]].coins_mg += 5;
                        tugOWar_CoinNum += GwPlayer[tugOWar_PlayerNo[i]].coins_mg;
                    }
                    break;
            }
            tugOWar_EatStartF = 1;
        }
        if (tugOWar_EatEndF == 0) {
            time = Hu3DMotionTimeGet(obj->model[1]);
            if (time > 130.0f) {
                tugOWar_CoinStartF = 1;
            }
            if (time >= Hu3DModelMotionMaxTimeGet(obj->model[1])) {
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
                tugOWar_EatEndF = 1;
            }
        }
        if (tugOWar_BowserGameF == 0) {
            if (tugOWar_CoinEndF != 1) {
                if (tugOWar_CoinStartF == 1 && tugOWar_CoinShowNum < tugOWar_CoinNum) {
                    if (tugOWar_CoinTime % 3 == 0) {
                        PlaySound(861);
                        tugOWar_Coin[tugOWar_CoinShowNum].dispF = 1;
                        tugOWar_CoinShowNum++;
                    }
                    tugOWar_CoinTime++;
                }
                for (i = 0; i < tugOWar_CoinNum; i++) {
                    if (tugOWar_Coin[i].dispF == 1) {
                        Hu3DModelAttrChange(obj->model[i + 3], 4, 0);
                        Hu3DModelPosSet(obj->model[i + 3], tugOWar_Coin[i].x, tugOWar_Coin[i].y, tugOWar_Coin[i].z);
                        if (tugOWar_EatenSide == 0) {
                            tugOWar_Coin[i].x -= 11.8f;
                        } else {
                            tugOWar_Coin[i].x += (s8) (i % 3) * 1.1 + 12.8f;
                        }
                        if ((tugOWar_Coin[i].z -= 10.0f) < -100.0f) {
                            tugOWar_Coin[i].z = -100.0f;
                        }
                        tugOWar_Coin[i].speedY += -1.4f;
                        tugOWar_Coin[i].y = tugOWar_Coin[i].speedY + 38.0f + tugOWar_Coin[i].y;
                        if (tugOWar_Coin[i].speedY + 38.0f < 0.0f && tugOWar_Coin[i].y < 450.0f) {
                            Hu3DModelAttrChange(obj->model[i + 3], 4, 4);
                            PlaySound(67);
                            tugOWar_Coin[i].dispF = 0;
                            tugOWar_Coin[i].endF = 1;
                        }
                    }
                }
                if (tugOWar_CoinNum == 0) {
                    tugOWar_CoinEndF = 1;
                } else if (tugOWar_Coin[tugOWar_CoinNum - 1].endF == 1) {
                    tugOWar_CoinEndF = 1;
                }
            }
        } else {
            tugOWar_CoinEndF = 1;
        }
    }
}

typedef struct { char pad_00[0x52]; s8 unk_52; char pad_53[0x19]; } PlantWork;
typedef struct { u16 modelNo; char pad_02[0x22]; } SprEntry;

// Loads the plants and their 15 sprites.
void tugOWar_PlantInit(omObjData *obj) {
    PlantWork *work;
    s16 i;
    s16 firstSpr = 0;
    s16 loaded = 0;
    u16 sprNo;

    work = obj->data = HuMemAllocTag(sizeof(PlantWork), 0x7918);
    memset(work, 0, sizeof(PlantWork));
    work->unk_52 = 1;
    obj->model[0] = ModelRead2(0x460021, 0x299);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    obj->model[1] = ModelRead2(0x460022, 0x299);
    Hu3DMotionAttrChange(obj->model[1], 2, 0);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    obj->model[2] = ModelRead2(0x460023, 0x299);
    Hu3DMotionAttrChange(obj->model[2], 2, 2);
    for (i = 0; i < 15; i++) {
        if (loaded == 0) {
            firstSpr = sprNo = ReadImgPackand(0x21, 0x299, 8);
            loaded = 1;
        } else {
            sprNo = HmfSprModelLink(firstSpr, 8);
        }
        obj->model[i + 3] = ((SprEntry *) HmfSprData)[sprNo].modelNo;
        HmfModelObjAttrSet(obj->model[i + 3], 0x70000000, 0x70000000);
        Hu3DModelPosSet(obj->model[i + 3], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[i + 3], 2.0f, 2.0f, 2.0f);
        Hu3DModelAttrChange(obj->model[i + 3], 4, 4);
    }
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    for (i = 0; i < 15; i++) {
        tugOWar_Coin[i].dispF = 0;
        tugOWar_Coin[i].endF = 0;
        tugOWar_Coin[i].x = 0.0f;
        tugOWar_Coin[i].y = 360.0f;
        tugOWar_Coin[i].z = 0.0f;
        tugOWar_Coin[i].speedY = 0.0f;
    }
    obj->func_ptr = tugOWar_PlantMain;
}

extern omObjData *MgFloorObjs[];

void tugOWar_StageInit(void) {
    omObjData *obj;

    obj = omAddObj(0xA, 0xA, 0, -1, tugOWar_GroundInit);
    MgFloorObjs[MgFloorObjNum] = obj;
    omSetStatBit(obj, 0xA0);
    MgFloorObjNum += 1;
    omAddObj(0x14, 0x1E, 0, -1, tugOWar_PlantInit);
}
