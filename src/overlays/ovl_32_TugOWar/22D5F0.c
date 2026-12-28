// Tug o' War: the players, the rope and the falls.

#include "common.h"
#include "TugOWar.h"

s16 tugOWar_TeamMotNo = -1;
s16 tugOWar_SoloMotNo = -1;
s16 tugOWar_TeamMotAttr = -1;
s16 tugOWar_SoloMotAttr = -1;
// Single player and team. A side at the edge loses strength.
f32 tugOWar_PullRate[] = { 1.0f, 1.0f };
s32 tugOWar_PullAngle = 0;
s8 tugOWar_StopF = 0;
s8 tugOWar_FallEndF = 0;
// 0 = the single player, 1 = the team, 2 = nobody.
s8 tugOWar_Winner = -1;
s8 tugOWar_RopeSeF = 0;
s8 tugOWar_TeamDustF = 0;
s8 tugOWar_SoloDustF = 0;
f32 tugOWar_SoloPull = 0.0f;
f32 tugOWar_TeamPull = 0.0f;
f32 tugOWar_RopeSway = 0.0f;
s32 tugOWar_MotWait = 1000;
s8 tugOWar_PullStartF = 0;
// A side that is far ahead pulls with full strength for 40 frames: 1 = the single player, 2 = the team.
s8 tugOWar_BurstSide = 0;
s32 tugOWar_BurstTime = 0;
s32 tugOWar_PullSumTime = 0;
s8 tugOWar_TeamFallEndF[] = { 0, 0, 0 };
s8 tugOWar_TeamFallInitF = 0;
s8 tugOWar_SoloRopeEndF = 0;
s8 tugOWar_SoloWalkF = 0;
s8 tugOWar_SoloWinMotEndF = 0;
s8 tugOWar_SoloWinMotF = 0;
s8 tugOWar_SoloWinLoopF = 0;
// Shapes of the rope when the team lets go.
u8 tugOWar_SoloRopeModel[] = { 0, 2, 3, 4, 5, 6, 0, 0 };
u8 tugOWar_SoloRopeModel2[] = { 6, 12, 14, 15, 16, 17, 18, 19, 20, 21 };
s16 tugOWar_SoloRopeNo2 = 0;
f32 tugOWar_SoloRopeRate = 0.0f;
f32 tugOWar_SoloRopeRate2 = 0.0f;
u16 tugOWar_SoloRopeNo = 0;
s16 tugOWar_WalkSeTime = 0;
s8 tugOWar_WalkSe = 0;
s8 tugOWar_SoloFallEndF = 0;
s8 tugOWar_SoloFallInitF = 0;
s8 tugOWar_TeamRopeEndF = 0;
s8 tugOWar_TeamWinMotF = 0;
s32 tugOWar_TeamWinWait = 0;
f32 tugOWar_TeamTurnAngle = 0.0f;
// Shapes of the rope when the single player lets go.
u8 tugOWar_TeamRopeModel[] = { 0, 7, 8, 9, 10, 11, 0, 0 };
u8 tugOWar_TeamRopeModel2[] = { 11, 13, 22, 23, 24, 25, 26, 27, 28, 29 };
s16 tugOWar_TeamRopeNo2 = 0;
f32 tugOWar_TeamRopeRate = 0.0f;
f32 tugOWar_TeamRopeRate2 = 0.0f;
u16 tugOWar_TeamRopeNo = 0;
// 0 = the team falls, 1 = the single player falls, 2 = nobody.
s32 tugOWar_FallSide = 2;
f32 tugOWar_SoloComAngle = 0.0f;

int guRandom(void);
void Hu3DModelColorSet(s16 modelId, u8 r, u8 g, u8 b, u8 a);
void Hu3DModelObjLink(s16 srcModelId, const char *name1, s16 dstModelId, const char *name2);
void MgPlayerHitFlagSet(omObjData *obj, u8 index, s8 value);

extern s8 tugOWar_GameEndF[];

// Changes the motion of the three players together.
s16 tugOWar_TeamMotSet(s16 motNo, s16 attr) {
    s8 i;

    s16 changed = tugOWar_TeamMotNo != motNo;

    if (changed == 0 && tugOWar_TeamMotAttr != attr) {
        changed = 1;
    }
    if (changed == 1) {
        for (i = 1; i < 4; i++) {
            Hu3DMotionShiftSet(MgPlayerObjs[i]->model[0], Hu3DModelMotionGet(MgPlayerObjs[i]->motion[motNo]), 0, 50, attr);
        }
        tugOWar_TeamMotAttr = attr;
        tugOWar_TeamMotNo = motNo;
    }
    return tugOWar_TeamMotNo;
}

// Changes the motion of the single player.
s16 tugOWar_SoloMotSet(s16 motNo, s16 attr) {

    s16 changed = tugOWar_SoloMotNo != motNo;

    if (changed == 0 && tugOWar_SoloMotAttr != attr) {
        changed = 1;
    }
    if (changed == 1) {
        Hu3DMotionShiftSet(MgPlayerObjs[0]->model[0], Hu3DModelMotionGet(MgPlayerObjs[0]->motion[motNo]), 0, 50, attr);
        tugOWar_SoloMotAttr = attr;
        tugOWar_SoloMotNo = motNo;
    }
    return tugOWar_SoloMotNo;
}

// Dust at the feet of the team when it is pulled.
void tugOWar_TeamDustStart(void) {
    s16 model;
    s8 i;

    if (tugOWar_TeamDustF == 0) {
        for (i = 1; i < 4; i++) {
            model = MgPlayerObjs[i]->model[4];
            if (HmfModelData[model].hmf->colorMotion != NULL) {
                HmfModelData[model].hmf->colorMotion->time = 0.0f;
            }
            Hu3DMotionTimeSet(model, 0.0f);
            Hu3DModelAttrChange(model, 4, 0);
            Hu3DModelPosSet(model, MgPlayerObjs[i]->trans.x - 50.0f, MgPlayerObjs[i]->trans.y - 20.0f, MgPlayerObjs[i]->trans.z);
        }
        tugOWar_TeamDustF = 1;
    }
}

typedef struct {
    /* 0x00 */ char pad_00[8];
    /* 0x08 */ s16 dust;
} SoloModel;

// The same for the single player.
void tugOWar_SoloDustStart(void) {
    s16 dust;
    HmfColorMotion *colorMot;

    if (tugOWar_SoloDustF == 0) {
        dust = ((SoloModel *) (*MgPlayerObjs)->model)->dust;
        colorMot = HmfModelData[dust].hmf->colorMotion;
        if (colorMot != NULL) {
            colorMot->time = 0.0f;
        }
        Hu3DMotionTimeSet(dust, 0.0f);
        Hu3DModelScaleSet(dust, 1.5f, 1.5f, 1.5f);
        Hu3DModelAttrChange(dust, 4, 0);
        Hu3DModelPosSet(dust, (*MgPlayerObjs)->trans.x + 100.0f, (*MgPlayerObjs)->trans.y - 20.0f, (*MgPlayerObjs)->trans.z);
        tugOWar_SoloDustF = 1;
    }
}

f32 Hu3DMotionTimeGet(s16 modelId);
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);

// Dust at the feet while somebody pulls.
void tugOWar_DustMain(void) {
    s16 model;
    s8 i;
    s8 j;

    if (tugOWar_SoloDustF == 1) {
        model = MgPlayerObjs[0]->model[4];
        if (Hu3DMotionTimeGet(model) >= Hu3DModelMotionMaxTimeGet(model)) {
            Hu3DModelAttrChange(model, 4, 4);
            tugOWar_SoloDustF = 0;
        } else {
            Hu3DModelPosSet(model, MgPlayerObjs[0]->trans.x + 100.0f, MgPlayerObjs[0]->trans.y - 20.0f, MgPlayerObjs[0]->trans.z);
        }
    }
    // The do { } while (0) does nothing; the compiler gives other registers without it.
    do {
        if (tugOWar_TeamDustF == 1) {
            model = MgPlayerObjs[1]->model[4];
            if (Hu3DMotionTimeGet(model) >= Hu3DModelMotionMaxTimeGet(model)) {
                for (i = 1; i < 4; i++) {
                    Hu3DModelAttrChange(MgPlayerObjs[i]->model[4], 4, 4);
                }
                tugOWar_TeamDustF = 0;
            } else {
                for (j = 1; j < 4; j++) {
                    Hu3DModelPosSet(MgPlayerObjs[j]->model[4], MgPlayerObjs[j]->trans.x - 50.0f, MgPlayerObjs[j]->trans.y - 20.0f, MgPlayerObjs[j]->trans.z);
                }
            }
        }
    } while (0);
}

// edgeTime = frames that the side can still stand at the edge.
typedef struct {
    char pad_00[4];
    f32 posX;
    char pad_08[8];
    f32 ofsX;
    char pad_14[0xC];
    f32 pull;
    s16 edgeTime;
} PullWork;
typedef struct {
    char pad_00[0xE4];
    PullWork *pullWork;
} PlayerPullWork;
typedef struct {
    PullWork *work[4];
    f32 pull[4];
} PullPlayers;
extern u8 omAllPauseF;
extern f32 tugOWar_SoloPullSum;
extern f32 tugOWar_TeamPullSum;
extern s16 tugOWar_RopeSe;
extern s8 tugOWar_PlayerNo[];
// PlayerNo[1] to PlayerNo[3].
extern s8 tugOWar_TeamPlayerNo[];
extern s16 tugOWar_WeakSide;
void tugOWar_ModelBlend(s16 arg0, s16 arg1, s16 arg2, f32 arg3);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);

// Compares the strength of both sides and moves the rope. Returns 0 = the team falls, 1 = the single player falls, 2 =
// nobody.
s8 tugOWar_PullMain(omObjData *obj) {
    PullPlayers players;
    PlayerPullWork *work;
    s16 i;
    s8 teamPulledF = 0;
    s8 soloPulledF = 0;
    f32 distance;
    f32 diff;
    f32 speed;
    f32 frame;

    if (mgPlayStat == 1) {
        if (tugOWar_PullStartF == 0) {
            tugOWar_SoloMotSet(0, 1);
            tugOWar_TeamMotSet(0, 1);
            tugOWar_TeamMotAttr = 0;
            tugOWar_SoloMotAttr = 0;
            tugOWar_PullStartF = 1;
        }
        if ((omPauseChk() & 0xFFFF) + omAllPauseF == 0) {
            tugOWar_StopF = 0;
        } else {
            tugOWar_StopF = 1;
        }
    } else {
        tugOWar_StopF = 1;
    }
    if (tugOWar_GameEndF[0] == 1) {
        tugOWar_StopF = 1;
    }
    for (i = 0; i < 4; i++) {
        work = MgPlayerObjs[i]->data;
        players.work[i] = work->pullWork;
        players.pull[i] = players.work[i]->pull;
    }
    if (tugOWar_StopF != 1) {
        distance = players.work[1]->posX - players.work[0]->posX;
        tugOWar_TeamPull = 0.0f;
        for (i = 1; i < 4; i++) {
            tugOWar_TeamPull += players.pull[i];
        }
        tugOWar_SoloPull = players.pull[0] * 3.0f;
        tugOWar_SoloPull *= tugOWar_PullRate[0];
        tugOWar_TeamPull *= tugOWar_PullRate[1];
        if (tugOWar_WeakSide == 1) {
            tugOWar_TeamPull *= 0.75;
        }
        if (tugOWar_WeakSide == 0) {
            tugOWar_SoloPull *= 0.75;
        }
        if (tugOWar_BurstSide == 0) {
            if (tugOWar_PullSumTime < 30) {
                tugOWar_SoloPullSum += tugOWar_SoloPull;
                tugOWar_TeamPullSum += tugOWar_TeamPull;
            } else {
                tugOWar_SoloPullSum = tugOWar_TeamPullSum = 0.0f;
                tugOWar_PullSumTime = 0;
            }
            tugOWar_PullSumTime++;
            if (tugOWar_TeamPullSum + 720.0f < tugOWar_SoloPullSum) {
                tugOWar_BurstSide = 1;
                tugOWar_BurstTime = 0;
            } else if (tugOWar_SoloPullSum + 720.0f < tugOWar_TeamPullSum) {
                tugOWar_BurstSide = 2;
                tugOWar_BurstTime = 0;
            }
        } else if (tugOWar_BurstTime < 40) {
            switch (tugOWar_BurstSide) {
                case 2:
                    tugOWar_SoloPull = 0.0f;
                    tugOWar_TeamPull = 200.0f;
                    omVibrate(tugOWar_PlayerNo[0], 20, 0, 20);
                    break;
                case 1:
                    tugOWar_SoloPull = 200.0f;
                    tugOWar_TeamPull = 0.0f;
                    omVibrate(tugOWar_TeamPlayerNo[0], 20, 0, 20);
                    omVibrate(tugOWar_TeamPlayerNo[1], 20, 0, 20);
                    omVibrate(tugOWar_TeamPlayerNo[2], 20, 0, 20);
                    break;
            }
            tugOWar_BurstTime++;
        } else {
            tugOWar_BurstSide = 0;
            tugOWar_SoloPullSum = tugOWar_TeamPullSum = 0.0f;
        }
        if (tugOWar_SoloPull != tugOWar_TeamPull) {
            if (tugOWar_SoloPull < tugOWar_TeamPull) {
                diff = tugOWar_TeamPull - tugOWar_SoloPull;
                if (diff > 500.0f) {
                    diff = 500.0f;
                }
                for (i = 1; i < 4; i++) {
                    players.work[i]->posX += diff / 100.0f;
                }
                obj->trans.x += diff / 100.0f;
                if (distance >= 600.0f) {
                    if (diff / 100.0f > 1.0) {
                        soloPulledF = 1;
                    }
                    players.work[0]->posX += diff / 100.0f;
                    if (tugOWar_MotWait > 20) {
                        tugOWar_TeamMotSet(0, 2);
                        if (tugOWar_BurstSide == 0) {
                            tugOWar_SoloMotSet(35, 2);
                        } else {
                            tugOWar_SoloMotSet(2, 2);
                        }
                        tugOWar_MotWait = 0;
                    }
                } else if (tugOWar_MotWait > 20) {
                    tugOWar_TeamMotSet(0, 2);
                    tugOWar_MotWait = 0;
                }
            } else {
                diff = tugOWar_SoloPull - tugOWar_TeamPull;
                if (diff > 500.0f) {
                    diff = 500.0f;
                }
                players.work[0]->posX -= diff / 100.0f;
                obj->trans.x -= diff / 100.0f;
                if (distance >= 600.0f) {
                    if (diff / 100.0f > 1.0) {
                        teamPulledF = 1;
                    }
                    for (i = 0; i < 3; i++) {
                        players.work[i + 1]->posX -= diff / 100.0f;
                    }
                    if (tugOWar_MotWait > 20) {
                        if (tugOWar_BurstSide == 0) {
                            tugOWar_TeamMotSet(35, 2);
                        } else {
                            tugOWar_TeamMotSet(14, 2);
                        }
                        tugOWar_SoloMotSet(0, 2);
                        tugOWar_MotWait = 0;
                    }
                } else if (tugOWar_MotWait > 20) {
                    tugOWar_SoloMotSet(0, 2);
                    tugOWar_MotWait = 0;
                }
            }
        } else {
            if (distance < 600.0f) {
                players.work[0]->posX -= tugOWar_SoloPull / 100.0f;
                for (i = 0; i < 3; i++) {
                    players.work[i + 1]->posX += tugOWar_TeamPull / 100.0f;
                }
            }
            if (tugOWar_SoloPull == 0.0f) {
                tugOWar_SoloMotSet(0, 0);
                players.work[0]->edgeTime = 60;
            }
            if (tugOWar_TeamPull == 0.0f) {
                tugOWar_TeamMotSet(0, 0);
                for (i = 1; i < 4; i++) {
                    players.work[i]->edgeTime = 60;
                }
            }
        }
        tugOWar_MotWait++;
    }
    if (tugOWar_TeamPull != tugOWar_SoloPull) {
        if (tugOWar_RopeSeF == 0) {
            tugOWar_RopeSe = PlaySound(860);
            tugOWar_RopeSeF = 1;
        }
    } else if (tugOWar_RopeSeF == 1) {
        HuAudFXStop(tugOWar_RopeSe);
        tugOWar_RopeSeF = 0;
    }
    distance = players.work[1]->posX - players.work[0]->posX;
    if (distance > 600.0f) {
        players.work[0]->posX += (distance - 600.0f) / 2.0f;
        for (i = 1; i < 4; i++) {
            players.work[i]->posX -= (distance - 600.0f) / 2.0f;
        }
    }
    distance = players.work[1]->posX - players.work[0]->posX;
    speed = 0.8 - (600.0f - distance) / 20.0f * 0.8;
    frame = Hu3DMotionTimeGet(MgPlayerObjs[1]->model[0]);
    if (tugOWar_StopF == 0) {
        if (frame < 19.0f) {
            tugOWar_RopeSway = frame / 19.0f * 0.2;
        } else {
            tugOWar_RopeSway = (1.0f - (frame - 19.0f) / 19.0f) * 0.2;
        }
    }
    tugOWar_ModelBlend(obj->model[0], obj->model[0], obj->model[1], speed + tugOWar_RopeSway);
    tugOWar_DustMain();
    if (tugOWar_StopF == 0) {
        if (players.work[0]->posX >= -210.0f) {
            obj->trans.x -= players.work[0]->posX + 210.0f;
            players.work[0]->posX = -210.0f;
            players.work[0]->ofsX = 0.0f;
            for (i = 0; i < 3; i++) {
                players.work[i + 1]->edgeTime = 60;
            }
            if (players.work[0]->edgeTime-- <= 0) {
                return 1;
            }
            for (i = 0; i < 3; i++) {
                players.work[i + 1]->posX = players.work[0]->posX + 600.0f + i * 90.0f;
            }
            tugOWar_PullRate[0] -= 0.01;
            if (tugOWar_PullRate[0] < 0.5f) {
                tugOWar_PullRate[0] = 0.5f;
            }
        } else if (players.work[1]->posX <= 210.0f) {
            obj->trans.x += 210.0f - players.work[1]->posX;
            players.work[1]->posX = 210.0f;
            players.work[2]->posX = 300.0f;
            players.work[3]->posX = 390.0f;
            players.work[1]->ofsX = 0.0f;
            players.work[2]->ofsX = 0.0f;
            players.work[3]->ofsX = 0.0f;
            players.work[0]->edgeTime = 60;
            if (players.work[1]->edgeTime-- <= 0) {
                return 0;
            }
            players.work[0]->posX = players.work[1]->posX - 600.0f;
            tugOWar_PullRate[1] -= 0.01f;
            if (tugOWar_PullRate[1] < 0.5f) {
                tugOWar_PullRate[1] = 0.5f;
            }
            return 2;
        } else {
            for (i = 0; i < 4; i++) {
                players.work[i]->edgeTime = 60;
            }
            if (teamPulledF == 1) {
                tugOWar_TeamDustStart();
            }
            if (soloPulledF == 1) {
                tugOWar_SoloDustStart();
            }
        }
    }
    return 2;
}

typedef struct { s32 unk_00; Vec pos; } FallPos;
typedef struct { char pad_00[0xE4]; FallPos *fallPos; } TeamFallWork;
typedef struct { TeamFallWork *work[4]; FallPos *fallPos[4]; } FallPlayers;
void Hu3DMotionCopy(s16 modelId, s16 srcId);
extern s8 tugOWar_ResultMusicF;
extern s8 tugOWar_EatEndF;
extern s8 tugOWar_CoinEndF;
// 0 = the team, 1 = the single player.
extern s8 tugOWar_EatenSide;

// The team falls. The single player then steps back from the edge and is pleased.
void tugOWar_TeamFallMain(omObjData *obj) {
    FallPlayers players;
    s8 i;

    for (i = 0; i < 4; i++) {
        players.work[i] = MgPlayerObjs[i]->data;
        players.fallPos[i] = players.work[i]->fallPos;
    }
    if (tugOWar_TeamFallInitF == 0) {
        tugOWar_TeamFallInitF = 1;
        tugOWar_SoloRopeNo = 0;
        tugOWar_SoloRopeRate = 0.0f;
        tugOWar_TeamMotSet(10, 0);
        for (i = 1; i < 4; i++) {
            Hu3DModelAttrChange(MgPlayerObjs[i]->model[1], 4, 4);
        }
        tugOWar_SoloMotSet(0, 2);
        if (tugOWar_RopeSeF == 1) {
            HuAudFXStop(tugOWar_RopeSe);
            tugOWar_RopeSeF = 0;
        }
        tugOWar_Winner = 0;
        HuAudSeqFadeOut(0x28);
        CharFXPlayPlayer(0x45F, tugOWar_TeamPlayerNo[0]);
        CharFXPlayPlayer(0x45F, tugOWar_TeamPlayerNo[1]);
        CharFXPlayPlayer(0x45F, tugOWar_TeamPlayerNo[2]);
    }
    if (omPauseChk() + omAllPauseF != 0) {
        if (tugOWar_SoloRopeEndF == 0) {
            tugOWar_ModelBlend(obj->model[0], obj->model[tugOWar_SoloRopeModel[tugOWar_SoloRopeNo + 1]], obj->model[tugOWar_SoloRopeModel[tugOWar_SoloRopeNo]], tugOWar_SoloRopeRate);
        } else if (tugOWar_EatEndF == 0) {
            tugOWar_ModelBlend(obj->model[0], obj->model[6], obj->model[5], 1.0f);
        } else {
            tugOWar_ModelBlend(obj->model[0], obj->model[tugOWar_SoloRopeModel2[tugOWar_SoloRopeNo2 + 1]], obj->model[tugOWar_SoloRopeModel2[tugOWar_SoloRopeNo2]], tugOWar_SoloRopeRate2);
        }
        return;
    }
    if (tugOWar_SoloRopeEndF == 0) {
        obj->trans.x -= 8.0f;
        players.fallPos[0]->pos.x -= 8.0f;
        tugOWar_ModelBlend(obj->model[0], obj->model[tugOWar_SoloRopeModel[tugOWar_SoloRopeNo + 1]], obj->model[tugOWar_SoloRopeModel[tugOWar_SoloRopeNo]], tugOWar_SoloRopeRate);
        tugOWar_SoloRopeRate += 0.2;
        if (tugOWar_SoloRopeRate >= 1.0) {
            tugOWar_SoloRopeRate = 0.0f;
            tugOWar_SoloRopeNo++;
            if (tugOWar_SoloRopeNo >= 5) {
                tugOWar_SoloRopeEndF = 1;
            }
        }
    } else if (tugOWar_EatEndF == 0) {
        tugOWar_ModelBlend(obj->model[0], obj->model[6], obj->model[5], 1.0f);
        Hu3DMotionShiftSet(MgPlayerObjs[0]->model[0], Hu3DModelMotionGet(MgPlayerObjs[0]->motion[0]), 0, 30, 1);
    } else {
        tugOWar_ModelBlend(obj->model[0], obj->model[tugOWar_SoloRopeModel2[tugOWar_SoloRopeNo2 + 1]], obj->model[tugOWar_SoloRopeModel2[tugOWar_SoloRopeNo2]], tugOWar_SoloRopeRate2);
        tugOWar_SoloRopeRate2 += 0.1;
        if (tugOWar_SoloRopeRate2 >= 1.0) {
            tugOWar_SoloRopeRate2 = 1.0f;
            if (tugOWar_SoloRopeNo2 >= 8) {
                tugOWar_SoloRopeNo2 = 8;
            } else {
                tugOWar_SoloRopeNo2++;
                tugOWar_SoloRopeRate2 = 0.0f;
            }
        }
        tugOWar_GameEndF[0] = 1;
        tugOWar_Winner = 0;
        if (tugOWar_ResultMusicF == 1 && tugOWar_CoinEndF == 1) {
            if (players.fallPos[0]->pos.x < -290.0f) {
                if (tugOWar_WalkSeTime == 0) {
                    tugOWar_WalkSe = PlaySound(0x35E);
                }
                if (++tugOWar_WalkSeTime >= 18) {
                    tugOWar_WalkSeTime = 0;
                }
                players.fallPos[0]->pos.x += 5.0f;
                if (tugOWar_SoloWalkF == 0) {
                    tugOWar_SoloMotSet(1, 2);
                    tugOWar_SoloWalkF = 1;
                }
            } else if (tugOWar_SoloWinMotF == 0) {
                Hu3DMotionCopy(MgPlayerObjs[0]->model[0], MgPlayerObjs[0]->motion[13]);
                Hu3DMotionAttrChange(MgPlayerObjs[0]->model[0], 2, 0);
                HuAudFXStop(tugOWar_WalkSe);
                tugOWar_SoloWinMotF = 1;
            } else if (tugOWar_SoloWinMotEndF == 0) {
                if (Hu3DMotionTimeGet(MgPlayerObjs[0]->model[0]) >= Hu3DModelMotionMaxTimeGet(MgPlayerObjs[0]->model[0])) {
                    tugOWar_SoloWinMotEndF = 1;
                }
            } else if (tugOWar_SoloWinLoopF == 0) {
                Hu3DMotionCopy(MgPlayerObjs[0]->model[0], MgPlayerObjs[0]->motion[14]);
                Hu3DMotionAttrChange(MgPlayerObjs[0]->model[0], 2, 2);
                tugOWar_GameEndF[0] = 1;
                tugOWar_Winner = 0;
                tugOWar_SoloWinLoopF = 1;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (tugOWar_TeamFallEndF[i] == 0) {
            players.fallPos[i + 1]->pos.z /= 5.0f;
            players.fallPos[i + 1]->pos.x -= 25.5f;
            if (players.fallPos[i + 1]->pos.x < 50.0f) {
                players.fallPos[i + 1]->pos.x = 50.0f;
            }
            if (players.fallPos[i + 1]->pos.x <= 100.0f) {
                players.fallPos[i + 1]->pos.y -= 20.0f;
                if (players.fallPos[i + 1]->pos.y > 100.0f) {
                    MgPlayerObjs[i + 1]->rot.z += 5.0f;
                } else {
                    players.fallPos[i + 1]->pos.y = 100.0f;
                    tugOWar_TeamFallEndF[i] = 1;
                }
            }
        }
    }
    if (tugOWar_TeamFallEndF[0] == 1 && tugOWar_TeamFallEndF[1] == 1 && tugOWar_TeamFallEndF[2] == 1) {
        tugOWar_FallEndF = 1;
        tugOWar_EatenSide = 0;
    }
}

typedef struct { s32 unk_00; f32 x; f32 y; f32 z; } SoloFallPos;
typedef struct { char pad_00[0xE4]; SoloFallPos *fallPos; } SoloFallWork;
void MgObjRotSet(omObjData *, f32, f32, f32);

// The single player falls. The team then turns to the camera and is pleased.
void tugOWar_SoloFallMain(omObjData *obj) {
    SoloFallWork *work[4];
    SoloFallPos *fallPos[4];
    s8 i;

    for (i = 0; i < 4; i++) {
        work[i] = MgPlayerObjs[i]->data;
        fallPos[i] = work[i]->fallPos;
    }
    if (tugOWar_SoloFallInitF == 0) {
        tugOWar_SoloFallInitF = 1;
        tugOWar_TeamRopeNo = 0;
        tugOWar_TeamRopeRate = 0.0f;
        tugOWar_SoloMotSet(10, 0);
        Hu3DModelAttrChange(MgPlayerObjs[0]->model[1], 4, 4);
        tugOWar_TeamMotSet(0, 2);
        if (tugOWar_RopeSeF == 1) {
            HuAudFXStop(tugOWar_RopeSe);
            tugOWar_RopeSeF = 0;
        }
        tugOWar_Winner = 1;
        HuAudSeqFadeOut(40);
        CharFXPlayPlayer(1119, tugOWar_PlayerNo[0]);
    }
    if (omPauseChk() + omAllPauseF != 0) {
        if (tugOWar_TeamRopeEndF == 0) {
            tugOWar_ModelBlend(obj->model[0], obj->model[tugOWar_TeamRopeModel[tugOWar_TeamRopeNo + 1]], obj->model[tugOWar_TeamRopeModel[tugOWar_TeamRopeNo]], tugOWar_TeamRopeRate);
        } else if (tugOWar_EatEndF == 0) {
            tugOWar_ModelBlend(obj->model[0], obj->model[tugOWar_TeamRopeModel[5]], obj->model[tugOWar_TeamRopeModel[4]], 1.0f);
        } else {
            tugOWar_ModelBlend(obj->model[0], obj->model[tugOWar_TeamRopeModel2[tugOWar_TeamRopeNo2 + 1]], obj->model[tugOWar_TeamRopeModel2[tugOWar_TeamRopeNo2]], tugOWar_TeamRopeRate2);
        }
        return;
    }
    if (tugOWar_TeamRopeEndF == 0) {
        obj->trans.x += 8.0f;
        for (i = 0; i < 3; i++) {
            fallPos[i + 1]->x += 8.0f;
        }
        tugOWar_ModelBlend(obj->model[0], obj->model[tugOWar_TeamRopeModel[tugOWar_TeamRopeNo + 1]], obj->model[tugOWar_TeamRopeModel[tugOWar_TeamRopeNo]], tugOWar_TeamRopeRate);
        if ((tugOWar_TeamRopeRate += 0.2) >= 1.0) {
            tugOWar_TeamRopeRate = 0.0f;
            tugOWar_TeamRopeNo++;
            if (tugOWar_TeamRopeNo >= 5) {
                tugOWar_TeamRopeEndF = 1;
            }
        }
    } else if (tugOWar_EatEndF == 0) {
        tugOWar_ModelBlend(obj->model[0], obj->model[tugOWar_TeamRopeModel[5]], obj->model[tugOWar_TeamRopeModel[4]], 1.0f);
        for (i = 1; i < 4; i++) {
            Hu3DMotionShiftSet(MgPlayerObjs[i]->model[0], Hu3DModelMotionGet(MgPlayerObjs[i]->motion[0]), 0, 30, 1);
        }
    } else {
        tugOWar_ModelBlend(obj->model[0], obj->model[tugOWar_TeamRopeModel2[tugOWar_TeamRopeNo2 + 1]], obj->model[tugOWar_TeamRopeModel2[tugOWar_TeamRopeNo2]], tugOWar_TeamRopeRate2);
        if ((tugOWar_TeamRopeRate2 += 0.1) >= 1.0) {
            tugOWar_TeamRopeRate2 = 1.0f;
            if (tugOWar_TeamRopeNo2 >= 8) {
                tugOWar_TeamRopeNo2 = 8;
            } else {
                tugOWar_TeamRopeNo2++;
                tugOWar_TeamRopeRate2 = 0.0f;
            }
        }
        if (tugOWar_TeamWinWait++ >= 6) {
            tugOWar_GameEndF[0] = 1;
            tugOWar_Winner = 1;
            if (tugOWar_ResultMusicF == 1 && tugOWar_CoinEndF == 1) {
                if (tugOWar_TeamTurnAngle < 90.0f) {
                    if ((tugOWar_TeamTurnAngle += 10.0f) > 90.0f) {
                        tugOWar_TeamTurnAngle = 90.0f;
                    }
                    for (i = 1; i < 4; i++) {
                        MgObjRotSet(MgPlayerObjs[i], 0.0f, tugOWar_TeamTurnAngle + -90.0f, 0.0f);
                    }
                } else if (tugOWar_TeamWinMotF == 0) {
                    for (i = 1; i < 4; i++) {
                        Hu3DMotionCopy(MgPlayerObjs[i]->model[0], MgPlayerObjs[i]->motion[13]);
                        Hu3DMotionAttrChange(MgPlayerObjs[i]->model[0], 2, 0);
                    }
                    tugOWar_TeamWinMotF = 1;
                } else if (Hu3DMotionTimeGet(MgPlayerObjs[1]->model[0]) >= Hu3DModelMotionMaxTimeGet(MgPlayerObjs[1]->model[0])) {
                    tugOWar_GameEndF[0] = 1;
                    tugOWar_Winner = 1;
                }
            }
        }
    }
    if (tugOWar_SoloFallEndF == 0) {
        fallPos[0]->z /= 5.0f;
        fallPos[0]->x += 25.5f;
        if (fallPos[0]->x >= -80.0f) {
            fallPos[0]->x = -80.0f;
        }
        if (fallPos[0]->x >= -100.0f) {
            fallPos[0]->y -= 20.0f;
            if (fallPos[0]->y > 100.0f) {
                MgPlayerObjs[0]->rot.z -= 5.0f;
            } else {
                fallPos[0]->y = 100.0f;
                tugOWar_SoloFallEndF = 1;
            }
        }
    }
    if (tugOWar_SoloFallEndF == 1) {
        tugOWar_FallEndF = 1;
        tugOWar_EatenSide = 1;
    }
}

// Runs the rope: first the pulling, then the fall of the side that lost.
void tugOWar_RopeMain(omObjData* obj) {
    if (tugOWar_FallSide == 2) {
        tugOWar_FallSide = tugOWar_PullMain(obj);
    }
    // GameEndF[1] is FallF, which comes after it.
    switch (tugOWar_FallSide) {
    case 0:
        tugOWar_GameEndF[1] = 1;
        tugOWar_TeamFallMain(obj);
        break;
    case 1:
        tugOWar_GameEndF[1] = 1;
        tugOWar_SoloFallMain(obj);
        break;
    }
    if (mgPlayStat == 1) {
        Center.x = obj->trans.x;
    }
}

typedef struct { char pad_00[0x52]; s8 unk_52; char pad_53[0x19]; } RopeWork;

// Loads the 30 models of the rope. Only the first one is visible at the start.
void tugOWar_RopeInit(omObjData *obj) {
    RopeWork *work = HuMemAllocTag(sizeof(RopeWork), 31000);
    s16 i;

    obj->data = work;
    memset(work, 0, sizeof(RopeWork));
    work->unk_52 = 1;
    obj->model[0] = ModelRead2(0x460001, 0x688);
    obj->model[1] = ModelRead2(0x460002, 0x688);
    obj->model[2] = ModelRead2(0x460003, 0x688);
    obj->model[3] = ModelRead2(0x460004, 0x688);
    obj->model[4] = ModelRead2(0x460005, 0x688);
    obj->model[5] = ModelRead2(0x460006, 0x688);
    obj->model[6] = ModelRead2(0x460007, 0x688);
    obj->model[7] = ModelRead2(0x460008, 0x688);
    obj->model[8] = ModelRead2(0x460009, 0x688);
    obj->model[9] = ModelRead2(0x46000A, 0x688);
    obj->model[10] = ModelRead2(0x46000B, 0x688);
    obj->model[11] = ModelRead2(0x46000C, 0x688);
    obj->model[12] = ModelRead2(0x460010, 0x688);
    obj->model[13] = ModelRead2(0x46000F, 0x688);
    obj->model[14] = ModelRead2(0x460011, 0x688);
    obj->model[15] = ModelRead2(0x460012, 0x688);
    obj->model[16] = ModelRead2(0x460013, 0x688);
    obj->model[17] = ModelRead2(0x460014, 0x688);
    obj->model[18] = ModelRead2(0x460015, 0x688);
    obj->model[19] = ModelRead2(0x460016, 0x688);
    obj->model[20] = ModelRead2(0x460017, 0x688);
    obj->model[21] = ModelRead2(0x460018, 0x688);
    obj->model[22] = ModelRead2(0x460019, 0x688);
    obj->model[23] = ModelRead2(0x46001A, 0x688);
    obj->model[24] = ModelRead2(0x46001B, 0x688);
    obj->model[25] = ModelRead2(0x46001C, 0x688);
    obj->model[26] = ModelRead2(0x46001D, 0x688);
    obj->model[27] = ModelRead2(0x46001E, 0x688);
    obj->model[28] = ModelRead2(0x46001F, 0x688);
    obj->model[29] = ModelRead2(0x460020, 0x688);
    for (i = 0; i < 30; i++) {
        HmfModelObjAttrSet(obj->model[i], 0x20000, 0x20000);
        Hu3DModelRemakeStatic(obj->model[i]);
        Hu3DModelDynamicFree(obj->model[i]);
    }
    Hu3DModelVtxBufferCopy(obj->model[0]);
    for (i = 1; i < 30; i++) {
        Hu3DModelAttrChange(obj->model[i], 4, 4);
    }
    obj->trans.z = -80.0f;
    obj->trans.x = 0.0f;
    obj->trans.y = -5.0f;
    obj->func_ptr = tugOWar_RopeMain;
}

typedef struct { s32 unk_00; f32 x; f32 y; f32 z; f32 ofsX; f32 ofsY; f32 ofsZ; f32 angleOld; f32 pull; s16 edgeTime; } PlayerPull;
typedef struct { char pad_00[0x38]; f32 fallSpeed; char pad_3C[0x14]; s16 flags; s8 unk_52; char pad_53[3]; s8 padNo; char pad_57; s8 playerNo; char pad_59[0x4B]; f32 unk_A4; char pad_A8[0x18]; u16 unk_C0; char pad_C2[0x16]; void *motData; char pad_DC[8]; PlayerPull *pullWork; } PlayerWork;
extern f32 tugOWar_SoloAngle;
extern f32 tugOWar_SoloTurn;
f32 tugOWar_StickAngleGet(s8 arg0);

// The strength is the angle by which the stick has turned.
void tugOWar_SoloMain(omObjData *obj) {
    PlayerWork *work = obj->data;
    PlayerPull *pullWork = work->pullWork;
    f32 sway;
    f64 diff;

    if (mgPlayStat == 1) {
        if (!(GwPlayer[work->playerNo].flags & 1)) {
            tugOWar_SoloAngle = tugOWar_StickAngleGet(work->padNo);
        } else {
            tugOWar_SoloComAngle = (guRandom() % 14 + 48) + tugOWar_SoloComAngle;
            tugOWar_SoloAngle = tugOWar_SoloComAngle * 1.23;
            switch (GwPlayer[work->playerNo].cpu_difficulty) {
            case 0:
                tugOWar_SoloAngle = tugOWar_SoloAngle * 0.85;
                break;
            case 1:
                tugOWar_SoloAngle = tugOWar_SoloAngle * 0.9;
                break;
            case 2:
                tugOWar_SoloAngle = tugOWar_SoloAngle * 0.95;
                break;
            }
        }
        if (tugOWar_SoloAngle >= 0.0f) {
            tugOWar_SoloTurn = tugOWar_SoloAngle - pullWork->angleOld;
            if ((tugOWar_SoloTurn < 0.0f ? -tugOWar_SoloTurn : tugOWar_SoloTurn) >= 180.0f) {
                tugOWar_SoloTurn = tugOWar_SoloTurn <= 0.0f ? tugOWar_SoloTurn + 360.0f : tugOWar_SoloTurn - 360.0f;
            }
        } else {
            tugOWar_SoloTurn = 0.0f;
        }
        pullWork->pull = tugOWar_SoloTurn < 0.0f ? -tugOWar_SoloTurn : tugOWar_SoloTurn;
        sway = cosdf(tugOWar_PullAngle);
        diff = tugOWar_SoloTurn < 0.0f ? -tugOWar_SoloTurn : tugOWar_SoloTurn;
        pullWork->pull = sway / 5.0f * diff + diff;
        pullWork->angleOld = tugOWar_SoloAngle;
    }
    obj->trans.x = pullWork->x + pullWork->ofsX;
    obj->trans.y = pullWork->y + pullWork->ofsY;
    obj->trans.z = pullWork->z + pullWork->ofsZ;
    Hu3DModelScaleSet(obj->model[1], 1.6f, 1.6f, 3.0f);
    Hu3DModelPosSet(obj->model[1], obj->trans.x + 20.0f, obj->trans.y, obj->trans.z + 30.0f);
}

// Name of the head in each character's model.
char *tugOWar_HeadName[] = {
    "atama_2", "Luigi1-atama_2", "C002_000b-bmerge10_1", "c003_000-head_1", "Luigi1-atama_1",
    "c005_000-bmerge1"
};

f32 tugOWar_TeamComAngle[] = { 0.0f, 0.0f, 0.0f, 0.0f };

void MgObjTransSet(omObjData *, f32, f32, f32);
void MgPlayerHeightSet(omObjData *arg0, f32 arg1);
void MgPlayerPunchReachSet(omObjData *arg0, f32 arg1);

// Creates the single player: the character's head on a body in the Bowser suit.
void tugOWar_SoloCreate(omObjData *obj, s32 dir, s32 file, u16 playerNo, f32 x, f32 y, f32 z) {
    PlayerWork *work;
    PlayerPull *pullWork;

    obj->data = HuMemAllocTag(0xE8, 31000);
    memset(obj->data, 0, 0xE8);
    work = obj->data;
    work->motData = HuMemAllocTag(obj->mtncnt * 4, 31000);
    work->padNo = GwPlayer[playerNo].port;
    work->pullWork = HuMemAllocTag(0x28, 31000);
    memset(work->pullWork, 0, 0x28);
    pullWork = work->pullWork;
    obj->model[0] = LoadFormFile(0x46002B, 0x689);
    obj->model[1] = ModelRead2(6, 0x699);
    obj->model[10] = LoadFormFile(dir | file, 0x689);
    obj->model[3] = LoadFormFile(0x19, 0x699);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    obj->model[4] = LoadFormFile(0x1A, 0x689);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    Hu3DModelColorSet(obj->model[4], 0x3F, 0x1F, 0, 0x3F);
    Hu3DModelObjLink(obj->model[10], tugOWar_HeadName[GwPlayer[playerNo].character], obj->model[0], "21_kimoti_1b-atama_3");
    Hu3DModelAttrChange(obj->model[10], 4, 4);
    Hu3DModelDynamicFree(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[10]);
    Hu3DModelDynamicFree(obj->model[4]);
    MotionRead(obj, 0, 0x460025);
    MotionRead(obj, 35, 0x460026);
    MotionRead(obj, 1, 0x220005);
    MotionRead(obj, 2, 0x46002A);
    MotionRead(obj, 10, 0x460027);
    MotionRead(obj, 13, 0x460028);
    MotionRead(obj, 14, 0x460029);
    MgObjTransSet(obj, x, y, z);
    Hu3DModelPosSet(obj->model[0], x, y, z);
    MgObjRotSet(obj, 0.0f, 90.0f, 0.0f);
    work->playerNo = playerNo;
    work->unk_52 = 0;
    work->unk_A4 = 1.0f;
    work->unk_C0 = 0xFFFF;
    work->fallSpeed = 1000.0f;
    work->flags = 0;
    pullWork->unk_00 = 0;
    pullWork->angleOld = 0.0f;
    pullWork->pull = 0.0f;
    pullWork->x = obj->trans.x;
    pullWork->y = obj->trans.y;
    pullWork->z = obj->trans.z;
    pullWork->ofsX = 0.0f;
    pullWork->ofsY = 0.0f;
    pullWork->ofsZ = 0.0f;
    pullWork->edgeTime = 60;
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet(obj, 150.0f);
    MgPlayerPunchReachSet(obj, 20.0f);
    MgPlayerHitFlagSet(obj, 0, 1);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 1, 1);
    obj->func_ptr = tugOWar_SoloMain;
}

void tugOWar_SoloInit(omObjData *obj) {
    u8 charNo = GwPlayer[tugOWar_PlayerNo[0]].character;
    s32 dir = CharFileNoTbl[charNo].motionDir;
    s32 file = CharFileNoTbl[charNo].model[0];

    tugOWar_SoloCreate(obj, dir, file, tugOWar_PlayerNo[0], -340.0f, 400.0f, -80.0f);
}

#define ABS(x) ((x) < 0 ? -(x) : (x))
typedef struct { s32 unk_00; Vec pos; Vec ofs; f32 angleOld; f32 pull; } TeamPull;
typedef struct { char pad_00[0x56]; s8 padNo; char pad_57; s8 playerNo; char pad_59[0x8B]; TeamPull *pullWork; } TeamPlayerWork;
extern f32 tugOWar_TeamAngle[];
extern f32 tugOWar_TeamTurn[];

// Runs one of the three players: the turning of the stick is the strength.
void tugOWar_TeamMain(omObjData *obj) {
    TeamPlayerWork *work = obj->data;
    TeamPull *pullWork = work->pullWork;
    f32 wave;
    f64 diff;

    if (mgPlayStat == 1) {
        if (!(GwPlayer[work->playerNo].flags & 1)) {
            tugOWar_TeamAngle[work->playerNo] = tugOWar_StickAngleGet(work->padNo);
        } else {
            tugOWar_TeamComAngle[work->playerNo] += guRandom() % 14 + 48;
            tugOWar_TeamAngle[work->playerNo] = tugOWar_TeamComAngle[work->playerNo] * 1.23;
            switch (GwPlayer[work->playerNo].cpu_difficulty) {
                case 0:
                    tugOWar_TeamAngle[work->playerNo] = tugOWar_TeamAngle[work->playerNo] * 0.85;
                    break;
                case 1:
                    tugOWar_TeamAngle[work->playerNo] = tugOWar_TeamAngle[work->playerNo] * 0.9;
                    break;
                case 2:
                    tugOWar_TeamAngle[work->playerNo] = tugOWar_TeamAngle[work->playerNo] * 0.95;
                    break;
                case 3:
                    tugOWar_TeamAngle[work->playerNo] = tugOWar_TeamAngle[work->playerNo] * 1.0f;
                    break;
            }
        }
        if (tugOWar_TeamAngle[work->playerNo] >= 0.0f) {
            tugOWar_TeamTurn[work->playerNo] = tugOWar_TeamAngle[work->playerNo] - pullWork->angleOld;
            if (ABS(tugOWar_TeamTurn[work->playerNo]) >= 180.0f) {
                tugOWar_TeamTurn[work->playerNo] = tugOWar_TeamTurn[work->playerNo] <= 0.0f ? tugOWar_TeamTurn[work->playerNo] + 360.0f : tugOWar_TeamTurn[work->playerNo] - 360.0f;
            }
        } else {
            tugOWar_TeamTurn[work->playerNo] = 0.0f;
        }
        wave = sindf(tugOWar_PullAngle);
        diff = ABS(tugOWar_TeamTurn[work->playerNo]);
        pullWork->pull = wave / 5.0f * diff + diff;
        pullWork->angleOld = tugOWar_TeamAngle[work->playerNo];
    }
    obj->trans.x = pullWork->pos.x + pullWork->ofs.x;
    obj->trans.y = pullWork->pos.y + pullWork->ofs.y;
    obj->trans.z = pullWork->pos.z + pullWork->ofs.z;
    Hu3DModelScaleSet(obj->model[1], 1.1f, 1.1f, 2.5f);
    Hu3DModelPosSet(obj->model[1], obj->trans.x - 20.0f, obj->trans.y, obj->trans.z + 30.0f);
}

// Loads one of the three players.
void tugOWar_TeamCreate(omObjData *obj, s32 dir, s32 file, u16 playerNo, f32 x, f32 y, f32 z) {
    PlayerWork *work;
    PlayerPull *pullWork;

    obj->data = HuMemAllocTag(0xE8, 31000);
    memset(obj->data, 0, 0xE8);
    work = obj->data;
    work->motData = HuMemAllocTag(obj->mtncnt * 4, 31000);
    work->padNo = GwPlayer[playerNo].port;
    work->pullWork = HuMemAllocTag(0x28, 31000);
    memset(work->pullWork, 0, 0x28);
    pullWork = work->pullWork;
    obj->model[0] = LoadFormFile(dir | file, 0x699);
    obj->model[1] = ModelRead2(6, 0x699);
    obj->model[3] = LoadFormFile(0x19, 0x699);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    obj->model[4] = LoadFormFile(0x1A, 0x689);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    Hu3DModelColorSet(obj->model[4], 0x3F, 0x1F, 0, 0x3F);
    Hu3DModelDynamicFree(obj->model[4]);
    MotionRead(obj, 0, dir | 0x7E);
    MotionRead(obj, 1, dir | 1);
    MotionRead(obj, 2, dir | 3);
    MotionRead(obj, 35, dir | 0x7F);
    MotionRead(obj, 10, dir | 0x1E);
    MotionRead(obj, 14, dir | 0x98);
    MotionRead(obj, 13, dir | 0x39);
    MgObjTransSet(obj, x, y, z);
    Hu3DModelPosSet(obj->model[0], x, y, z);
    MgObjRotSet(obj, 0.0f, -90.0f, 0.0f);
    Hu3DModelPosSet(obj->model[1], x, y, z);
    Hu3DModelPosSet(obj->model[3], x, y, z);
    Hu3DModelPosSet(obj->model[4], x, y, z);
    work->playerNo = playerNo;
    work->unk_52 = 0;
    work->unk_A4 = 1.0f;
    work->unk_C0 = 0xFFFF;
    work->fallSpeed = 1000.0f;
    work->flags = 0;
    pullWork->unk_00 = 0;
    pullWork->angleOld = 0.0f;
    pullWork->pull = 0.0f;
    pullWork->x = obj->trans.x;
    pullWork->y = obj->trans.y;
    pullWork->z = obj->trans.z;
    pullWork->ofsX = 0.0f;
    pullWork->ofsY = 0.0f;
    pullWork->ofsZ = 0.0f;
    pullWork->edgeTime = 60;
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet(obj, 150.0f);
    MgPlayerPunchReachSet(obj, 20.0f);
    MgPlayerHitFlagSet(obj, 0, 1);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 1, 1);
    obj->func_ptr = tugOWar_TeamMain;
}

void tugOWar_Team1Init(omObjData *obj) {
    u8 charNo = GwPlayer[tugOWar_TeamPlayerNo[0]].character;
    s32 dir = CharFileNoTbl[charNo].motionDir;
    s32 file = CharFileNoTbl[charNo].model[0];

    tugOWar_TeamCreate(obj, dir, file, tugOWar_TeamPlayerNo[0], 340.0f, 400.0f, -80.0f);
}

extern s8 tugOWar_TeamPlayerNo2;

void tugOWar_Team2Init(omObjData *obj) {
    u8 charNo = GwPlayer[tugOWar_TeamPlayerNo2].character;
    s32 dir = CharFileNoTbl[charNo].motionDir;
    s32 file = CharFileNoTbl[charNo].model[0];

    tugOWar_TeamCreate(obj, dir, file, tugOWar_TeamPlayerNo2, 430.0f, 400.0f, -80.0f);
}

extern s8 tugOWar_TeamPlayerNo3;

void tugOWar_Team3Init(omObjData *obj) {
    u8 charNo = GwPlayer[tugOWar_TeamPlayerNo3].character;
    s32 dir = CharFileNoTbl[charNo].motionDir;
    s32 file = CharFileNoTbl[charNo].model[0];

    tugOWar_TeamCreate(obj, dir, file, tugOWar_TeamPlayerNo3, 520.0f, 400.0f, -80.0f);
}

// Creates the rope and the players.
void tugOWar_PlayerInit(void) {
    omObjData *soloObj;
    omObjData *teamObj1;
    omObjData *teamObj2;
    omObjData *teamObj3;
    u16 no0;
    u16 no1;
    u16 no2;
    u16 no3;

    omSetStatBit(omAddObj(0x19, 0x28, 0xA, -1, tugOWar_RopeInit), 0xA0);
    soloObj = omAddObj(0x14, 0xA, 0x50, -1, &tugOWar_SoloInit);
    no0 = MgPlayerNum;
    MgPlayerNum = no0 + 1;
    MgPlayerObjs[no0] = soloObj;
    teamObj1 = omAddObj(0x14, 0xA, 0x50, -1, &tugOWar_Team1Init);
    no1 = MgPlayerNum;
    MgPlayerNum = no1 + 1;
    MgPlayerObjs[no1] = teamObj1;
    teamObj2 = omAddObj(0x14, 0xA, 0x50, -1, &tugOWar_Team2Init);
    no2 = MgPlayerNum;
    MgPlayerNum = no2 + 1;
    MgPlayerObjs[no2] = teamObj2;
    teamObj3 = omAddObj(0x14, 0xA, 0x50, -1, &tugOWar_Team3Init);
    no3 = MgPlayerNum;
    MgPlayerNum = no3 + 1;
    MgPlayerObjs[no3] = teamObj3;
}
