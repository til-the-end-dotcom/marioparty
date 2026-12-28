// Minigame instructions: more characters for single minigames, and the players of a minigame on Minigame Island.

#include "common.h"
#include "MinigameInstructions.h"

s32 minigameInstructions_CarFileTbl[] = { 0x390000, 0x390001, 0x390002, 0x390003, 0x390004, 0x390005 };

void minigameInstructions_EffectCreate(s32 arg0);
s16 HuAudFXStopId(s16 seId);
void HuAudFXVolSet(s16 channel, s8 vol);
void GWMgUnlockSet(s16 arg0);
void Hu3DModelHookSet(s16 modelId, s16 parentId, const char *name);
void Hu3DMotionOverlaySet(s16 modelId, s16 motion, s16 attr);
void Hu3DModelTexReplace(s16 modelId, const char *oldName, const char *newName);

s32 minigameInstructions_SePlay(s16 arg0);

void Hu3DCamScreenTo3D(s16 index, f32 arg1, Vec3f* arg2, Vec3f* arg3);

extern s16 minigameInstructions_CharDirTbl[];
// Group 0 has the key.
void minigameInstructions_DemoKeyPaWayInit(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s32 character = GwPlayer[actor->player].character;

    actor->group = GwPlayer[actor->player].group;
    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x299);
    actor->motion[0] = Hu3DModelLink(actor->model);
    Hu3DModelAttrChange(actor->motion[0], 4, 4);
    actor->motion[1] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
    actor->motion[2] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 1, 0x1D);
    actor->motion[3] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 5, 0x1D);
    if (actor->group == 0) {
        actor->motion[4] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x65, 0x1D);
        actor->motion[6] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x5F, 0x1D);
        Hu3DMotionOverlaySet(actor->model, Hu3DModelMotionGet(actor->motion[4]), 0);
        actor->extraModel[0] = LoadFormFile(0x400000, 0x299);
        Hu3DModelPosSet(actor->extraModel[0], -10000.0f, -10000.0f, 0.0f);
        Hu3DModelHookSet(actor->extraModel[0], actor->model, "item_hook");
        Hu3DModelAttrChange(actor->extraModel[0], 0x4000, 0x4000);
    }
    actor->pos.z = actor->player * 35 + 25;
    Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 150.0f;
    pos.z = 0.0f;
    Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
}

f32 Hu3DMotionTimeGet(s16 modelId);
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);
void minigameInstructions_MotionEndWait(s16 arg0);
void minigameInstructions_RunSePlay(void *arg0, s16 arg1);
void minigameInstructions_WalkSePlay(void *arg0, s16 arg1);
// moveF is for DemoMain: 1 walk, 2 run, 4 jump, 8 ground pound, 0x10 punch, 0x20 kick in the air, 0x40 punch in the
// air. -1 where it is not used.
typedef struct {
    void (*init)();
    void (*enter)();
    void (*main)();
    void (*leave)();
    s32 moveF;
} DemoFunc;
extern DemoFunc minigameInstructions_DemoFuncTbl[];
void minigameInstructions_DemoMain(InstrActor *arg0);
void minigameInstructions_VoicePlay(s16 arg0, void *arg1);
void Hu3DMotionCopy(s16 modelId, s16 srcId);

extern s8 ContStkY[4];
extern u16 minigameInstructions_MgNo;
extern u16 ContBtn[4];
// Key Pa Way: the actor shows what to do.
void minigameInstructions_DemoKeyPaWayMain(InstrActor *actor) {
    s16 port;
    f32 stickX;
    f32 stickY;
    f32 dist;
    s32 flags;
    s16 motion = 0;
    s16 lastState;
    s16 frame;
    u8 kickF;
    f32 angle;
    f32 step;
    f32 power;
    f32 height;

    if (actor->group != 0) {
        minigameInstructions_DemoMain(actor);
    }
    port = GwPlayer[actor->player].port;
    stickX = (s8) (ContStkX[port] / 10);
    stickY = (s8) (ContStkY[port] / 10);
    dist = stickX * stickX + stickY * stickY;
    flags = minigameInstructions_DemoFuncTbl[(s16) minigameInstructions_MgNo].moveF;
    if (dist != 0.0f && (flags & 3)) {
        Hu3DModelRotSet(actor->model, 0.0f, atan2df(stickX, -stickY), 0.0f);
    }
    lastState = actor->state;
    if ((ContBtnTrg[port] & 0x8000) && (flags & 4)) {
        actor->state = 3;
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[3]), 0, 8, 0);
        minigameInstructions_VoicePlay(0x127, actor);
        if (actor->group == 0) {
            Hu3DModelAttrChange(actor->extraModel[0], 0x4000, 0x4000);
        }
        angle = 0.0f;
        step = 10.0f;
        power = 100.0f;
        height = sindf(angle) * power;
        kickF = 0;
        do {
            angle += step;
            if (angle == 40.0f && !(ContBtn[port] & 0x8000)) {
                angle = 90.0f;
                power = height;
            }
            if ((((ContBtnTrg[port] & 0x4000) != 0) & (kickF == 0)) && actor->group == 0) {
                minigameInstructions_VoicePlay(0x13C, actor);
                if (flags & 0x20) {
                    Hu3DMotionCopy(actor->model, actor->motion[7]);
                } else {
                    Hu3DMotionCopy(actor->model, actor->motion[6]);
                }
                if (actor->group == 0) {
                    while (1) {
                        HuPrcVSleep();
                        frame = Hu3DMotionTimeGet(actor->model);
                        if (frame == 28) {
                            Hu3DModelAttrChange(actor->extraModel[0], 0x4000, 0);
                        }
                        if (frame == Hu3DModelMotionMaxTimeGet(actor->model)) {
                            break;
                        }
                    }
                } else {
                    minigameInstructions_MotionEndWait(actor->model);
                }
                step = 20.0f;
                angle = 90.0f;
                power = height;
                kickF = 1;
            }
            if (angle > 180.0f) {
                angle = 180.0f;
            }
            height = sindf(angle) * power;
            Hu3DModelPosSet(actor->model, actor->scenePos.x, height + actor->scenePos.y, actor->scenePos.z);
            HuPrcVSleep();
        } while (angle < 180.0f);
        minigameInstructions_VoicePlay(0x12E, actor);
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[0]), 0, 8, 2);
        dist = 0.0f;
    }
    if (dist == 0.0f) {
        actor->state = 0;
        motion = Hu3DModelMotionGet(actor->motion[0]);
    } else if (dist <= 16.0f && (flags & 1)) {
        actor->state = 1;
        motion = Hu3DModelMotionGet(actor->motion[2]);
        minigameInstructions_WalkSePlay(actor, motion);
    } else if (dist > 16.0f && (flags & 2)) {
        actor->state = 2;
        motion = Hu3DModelMotionGet(actor->motion[1]);
        minigameInstructions_RunSePlay(actor, motion);
    }
    if ((ContBtnTrg[port] & 0x4000) && actor->group == 0) {
        minigameInstructions_VoicePlay(0x135, actor);
        Hu3DMotionCopy(actor->model, actor->motion[6]);
        HmfModelData[actor->model].nextMotionNo = -1;
        if (actor->group == 0) {
            Hu3DModelAttrChange(actor->extraModel[0], 0x4000, 0x4000);
            while (1) {
                HuPrcVSleep();
                frame = Hu3DMotionTimeGet(actor->model);
                if (frame == 28) {
                    Hu3DModelAttrChange(actor->extraModel[0], 0x4000, 0);
                }
                if (frame == Hu3DModelMotionMaxTimeGet(actor->model)) {
                    break;
                }
            }
        } else {
            minigameInstructions_MotionEndWait(actor->model);
        }
        lastState = -1;
        actor->state = 0;
        motion = Hu3DModelMotionGet(actor->motion[0]);
        if (actor->group == 0) {
            Hu3DMotionShiftSet(actor->model, motion, 0, 8, 2);
            HuPrcSleep(8);
            Hu3DModelAttrChange(actor->extraModel[0], 0x4000, 0x4000);
        }
    }
    if (lastState != actor->state) {
        Hu3DMotionShiftSet(actor->model, motion, 0, 8, 2);
    }
    if (HmfModelData[actor->model].nextMotionNo == -1 && actor->group == 0) {
        Hu3DModelAttrChange(actor->extraModel[0], 0x4000, 0x4000);
    }
}

// Running Of The Bulb: loads what the actor needs.
void minigameInstructions_DemoRunningOfTheBulbInit(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s32 character = GwPlayer[actor->player].character;

    actor->group = GwPlayer[actor->player].group;
    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x299);
    actor->motion[0] = Hu3DModelLink(actor->model);
    Hu3DModelAttrChange(actor->motion[0], 4, 4);
    actor->motion[1] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
    actor->motion[2] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 1, 0x1D);
    actor->motion[3] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 5, 0x1D);
    if (actor->group == 0) {
        actor->motion[4] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x24, 0x1D);
        Hu3DMotionOverlaySet(actor->model, Hu3DModelMotionGet(actor->motion[4]), 0);
        actor->extraModel[0] = LoadFormFile(0x410003, 0x299);
        Hu3DMotionAttrChange(actor->extraModel[0], 1, 1);
        Hu3DModelHookSet(actor->extraModel[0], actor->model, "item_hook");
        Hu3DModelAttrChange(actor->extraModel[0], 0x4000, 0x4000);
        actor->motion[6] = actor->motion[7] = -1;
    } else {
        actor->motion[6] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 4, 0x1D);
        actor->motion[7] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 6, 0x1D);
    }
    actor->pos.z = actor->player * 35 + 25;
    Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 150.0f;
    pos.z = 0.0f;
    Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
}

extern void *minigameInstructions_EffectPool;
// Group 0 walks the tightrope, the others have cannons.
void minigameInstructions_DemoTightropeInit(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s32 character = GwPlayer[actor->player].character;

    actor->group = GwPlayer[actor->player].group;
    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x299);
    actor->motion[0] = Hu3DModelLink(actor->model);
    Hu3DModelAttrChange(actor->motion[0], 4, 4);
    actor->motion[1] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
    actor->motion[2] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 1, 0x1D);
    actor->pos.z = actor->player * 35 + 25;
    Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 150.0f;
    pos.z = 0.0f;
    actor->scenePos.z = -180.0f;
    Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
    if (actor->group == 0) {
        actor->motion[3] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x79, 0x1D);
        actor->motion[4] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x4D, 0x1D);
        minigameInstructions_EffectCreate(0x26);
        HuEffPoolColorSet(minigameInstructions_EffectPool, 0xA0, 0xA0, 0xC0);
    } else {
        Hu3DModelScaleSet(actor->model, 0.32000002f, 0.32000002f, 0.32000002f);
        actor->extraModel[0] = LoadFormFile(0x320001, 0x299);
        Hu3DModelScaleSet(actor->extraModel[0], 0.0f, 0.0f, 0.0f);
        screen.x = actor->pos.z;
        screen.y = actor->fwork1 = actor->pos.y;
        pos.z = 0.0f;
        actor->scenePos.z = -230.0f;
        Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
        Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, actor->scenePos.z);
    }
}

// Tightrope: the actor comes into the picture.
void minigameInstructions_DemoTightropeEnter(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    f32 scale;
    s16 i;

    Hu3DModelAttrChange(actor->model, 4, 0);
    Hu3DMotionCopy(actor->model, actor->motion[1]);
    Hu3DMotionAttrChange(actor->model, 2, 2);
    Hu3DModelRotSet(actor->model, 0.0f, 90.0f, 0.0f);
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x < actor->pos.z) {
        screen.x = actor->pos.x += 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
        if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(0x119, actor);
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x = actor->pos.z;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
    for (i = 90; i >= 0; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        if ((actor->timer++ & 7) == 0) {
            minigameInstructions_VoicePlay(0x112, actor);
        }
        HuPrcVSleep();
    }
    if (actor->group == 0) {
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[3]), 0, 8, 2);
        HuPrcSleep(8);
        actor->state = 0;
        actor->scenePos.x = pos.x;
        actor->scenePos.y = pos.y;
        actor->scenePos.z = -180.0f;
    } else {
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[0]), 0, 8, 2);
        actor->rot.y = actor->fwork1 = 0.0f;
        Hu3DModelRotSet(actor->extraModel[0], 0.0f, 0.0f, 0.0f);
        for (i = 0; i < 10; i++) {
            HuPrcVSleep();
            scale = i / 10.0f * 0.32000002f;
            Hu3DModelScaleSet(actor->extraModel[0], scale, scale, scale);
            actor->pos.y -= 1.0f;
            screen.x = actor->pos.x;
            screen.y = actor->pos.y;
            Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
            Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
        }
        actor->scenePos.x = pos.x;
        actor->scenePos.y = pos.y;
        actor->work1 = 0;
    }
}

// Tightrope: the actor leaves the picture.
void minigameInstructions_DemoTightropeLeave(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;
    f32 scale;

    if (actor->group == 0) {
        if ((s16) Hu3DModelMotionGet(actor->model) != (s16) Hu3DModelMotionGet(actor->motion[1])) {
            Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[1]), 0, 8, 2);
        }
        HuPrcSleep(8);
    } else {
        if ((s16) Hu3DModelMotionGet(actor->model) != (s16) Hu3DModelMotionGet(actor->motion[1])) {
            Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[1]), 0, 8, 2);
        }
        for (i = 0; i < 11; i++) {
            HuPrcVSleep();
            scale = (1.0f - i / 10.0f) * (0.4f * 0.8f);
            Hu3DModelScaleSet(actor->extraModel[0], scale, scale, scale);
            actor->pos.y += 1.0f;
            screen.x = actor->pos.x;
            screen.y = actor->pos.y;
            Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
            Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
        }
    }
    for (i = 0; i >= -90; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        if ((actor->timer++ & 7) == 0) {
            minigameInstructions_VoicePlay(0x112, actor);
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x > -50.0f) {
        screen.x = actor->pos.x -= 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
        if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(0x119, actor);
        }
        HuPrcVSleep();
    }
}

s16 HuEffPoolStart(s32, s32, f32, f32, f32, s16);

// Tightrope: the actor shows what to do.
void minigameInstructions_DemoTightropeMain(InstrActor *actor) {
    s16 port = GwPlayer[actor->player].port;
    f32 stickX = (s8) (ContStkX[port] / 10);
    f32 stickY = (s8) (ContStkY[port] / 10);
    f32 dist = stickX * stickX + stickY * stickY;
    s16 lastState;
    s16 motion;
    s16 angle;

    if (actor->group == 0) {
        if (dist != 0.0f) {
            Hu3DModelRotSet(actor->model, 0.0f, atan2df(stickX, -stickY), 0.0f);
        }
        lastState = actor->state;
        if (dist == 0.0f) {
            actor->state = 0;
            motion = Hu3DModelMotionGet(actor->motion[3]);
        } else {
            actor->state = 1;
            motion = Hu3DModelMotionGet(actor->motion[4]);
        }
        if (lastState != actor->state) {
            Hu3DMotionShiftSet(actor->model, motion, 0, 8, 2);
        }
    } else {
        if (dist != 0.0f) {
            angle = atan2df(stickX, -stickY) / 10.0f;
            angle *= 10;
            if (angle < 0) {
                angle += 360;
            }
            actor->fwork1 = angle;
        }
        angle = actor->fwork1;
        if (angle != actor->rot.y) {
            if (actor->rot.y < 180.0f) {
                if (actor->rot.y < actor->fwork1 && angle < actor->rot.y + 180.0f) {
                    actor->rot.y += 10.0f;
                } else {
                    actor->rot.y -= 10.0f;
                }
            } else {
                if (actor->rot.y - 180.0f < actor->fwork1 && angle < actor->rot.y) {
                    actor->rot.y -= 10.0f;
                } else {
                    actor->rot.y += 10.0f;
                }
            }
            if (actor->rot.y > 360.0f) {
                actor->rot.y -= 360.0f;
            }
            if (actor->rot.y < 0.0f) {
                actor->rot.y += 360.0f;
            }
        }
        Hu3DModelRotSet(actor->model, 0.0f, actor->rot.y, 0.0f);
        Hu3DModelRotSet(actor->extraModel[0], 0.0f, actor->rot.y, 0.0f);
        if ((actor->work1 == 0 || --actor->work1 == 0) && (ContBtnTrg[port] & 0x8000)) {
            minigameInstructions_SePlay(0x2AA);
            HuEffPoolStart(minigameInstructions_EffectPool, 0, sindf(actor->rot.y) * 40.0f + actor->scenePos.x, actor->scenePos.y + 10.0f, cosdf(actor->rot.y) * 40.0f + actor->scenePos.z, 4);
            actor->work1 = 45;
        }
    }
}

// Group 0 is an ordinary character, the others hop along in a flower.
void minigameInstructions_DemoFlowerShowerInit(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    f32 scale;
    f32 flowerScale;
    s16 character;

    character = GwPlayer[actor->player].character;
    actor->group = GwPlayer[actor->player].group;
    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x299);
    actor->motion[0] = Hu3DModelLink(actor->model);
    Hu3DModelAttrChange(actor->motion[0], 4, 4);
    actor->motion[1] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
    actor->motion[2] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 1, 0x1D);
    actor->motion[3] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 5, 0x1D);
    actor->pos.z = actor->player * 35 + 25;
    Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 150.0f;
    pos.z = 0.0f;
    actor->scenePos.z = -180.0f;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
    if (actor->group != 0) {
        switch (character) {
            case 0:
                scale = 1.0f;
                flowerScale = 0.56f;
                break;
            case 1:
                scale = 1.0f;
                flowerScale = 0.54f;
                break;
            case 2:
                scale = 1.0f;
                flowerScale = 0.6f;
                break;
            case 4:
                scale = 0.8f;
                flowerScale = 0.7f;
                break;
            case 3:
                scale = 0.9f;
                flowerScale = 0.45f;
                break;
            case 5:
                scale = 0.7f;
                flowerScale = 0.8f;
                break;
            default:
                scale = flowerScale = 1.0f;
                break;
        }
        actor->motion[4] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x2D, 0x1D);
        actor->motion[5] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x99, 0x1D);
        Hu3DModelScaleSet(actor->model, scale * 0.4f, scale * 0.4f, scale * 0.4f);
        actor->extraModel[0] = LoadFormFile(7, 0x299);
        Hu3DModelScaleSet(actor->extraModel[0], flowerScale * 0.4f, flowerScale * 0.4f, flowerScale * 0.4f);
        Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, actor->scenePos.z);
    }
}

// Flower Shower: the actor comes into the picture.
void minigameInstructions_DemoFlowerShowerEnter(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    if (actor->group == 0) {
        Hu3DMotionCopy(actor->model, actor->motion[1]);
    } else {
        Hu3DMotionCopy(actor->model, actor->motion[4]);
    }
    Hu3DMotionAttrChange(actor->model, 2, 2);
    Hu3DModelRotSet(actor->model, 0.0f, 90.0f, 0.0f);
    if (actor->group != 0) {
        Hu3DModelRotSet(actor->extraModel[0], 0.0f, 90.0f, 0.0f);
    }
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x < actor->pos.z) {
        screen.x = actor->pos.x += 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
        if (actor->group != 0) {
            Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, actor->scenePos.z);
            if (Hu3DMotionTimeGet(actor->model) == 30.0f) {
                minigameInstructions_SePlay(0x178);
            }
            HuPrcVSleep();
        } else {
            if ((actor->timer++ & 3) == 0) {
                minigameInstructions_VoicePlay(0x119, actor);
            }
            HuPrcVSleep();
        }
    }
    screen.x = actor->pos.x = actor->pos.z;
    Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
    for (i = 90; i >= 0; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        if (actor->group != 0) {
            Hu3DModelRotSet(actor->extraModel[0], 0.0f, i, 0.0f);
            if (Hu3DMotionTimeGet(actor->model) == 30.0f) {
                minigameInstructions_SePlay(0x178);
            }
        } else if ((actor->timer++ & 7) == 0) {
            minigameInstructions_VoicePlay(0x112, actor);
        }
        HuPrcVSleep();
    }
    if (actor->group == 0) {
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[0]), 0, 8, 2);
    } else {
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[5]), 0, 8, 2);
    }
    HuPrcSleep(8);
    actor->state = 0;
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    actor->scenePos.z = -180.0f;
}

// Flower Shower: the actor leaves the picture.
void minigameInstructions_DemoFlowerShowerLeave(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    if (actor->group == 0) {
        if (Hu3DModelMotionGet(actor->model) != Hu3DModelMotionGet(actor->motion[1])) {
            Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[1]), 0, 8, 2);
        }
        HuPrcSleep(8);
    } else {
        if (Hu3DModelMotionGet(actor->model) != Hu3DModelMotionGet(actor->motion[4])) {
            Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[4]), 0, 8, 2);
        }
    }
    HuPrcSleep(8);
    for (i = 0; i >= -90; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        if (actor->group != 0) {
            Hu3DModelRotSet(actor->extraModel[0], 0.0f, i, 0.0f);
            if (Hu3DMotionTimeGet(actor->model) == 30.0f) {
                minigameInstructions_SePlay(376);
            }
        } else if ((actor->timer++ & 7) == 0) {
            minigameInstructions_VoicePlay(274, actor);
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x > -50.0f) {
        screen.x = actor->pos.x -= 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
        if (actor->group != 0) {
            Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, actor->scenePos.z);
            if (Hu3DMotionTimeGet(actor->model) == 30.0f) {
                minigameInstructions_SePlay(376);
            }
            HuPrcVSleep();
        } else {
            if ((actor->timer++ & 3) == 0) {
                minigameInstructions_VoicePlay(281, actor);
            }
            HuPrcVSleep();
        }
    }
}

s16 minigameInstructions_PlayerSePlay(s16 arg0, void *arg1);

// Flower Shower: the actor shows what to do.
void minigameInstructions_DemoFlowerShowerMain(InstrActor *actor) {
    s16 motion;
    s16 lastState;
    s32 port;
    f32 stickX;
    f32 stickY;
    f32 dist;
    f32 angle;

    if (actor->group == 0) {
        minigameInstructions_DemoMain(actor);
        return;
    }
    port = GwPlayer[actor->player].port;
    stickX = (s8) (ContStkX[port] / 10);
    stickY = (s8) (ContStkY[port] / 10);
    dist = stickX * stickX + stickY * stickY;
    if (dist != 0.0f) {
        angle = atan2df(stickX, -stickY);
        Hu3DModelRotSet(actor->model, 0.0f, angle, 0.0f);
        Hu3DModelRotSet(actor->extraModel[0], 0.0f, angle, 0.0f);
    }
    lastState = actor->state;
    if (dist == 0.0f) {
        actor->state = 0;
        motion = Hu3DModelMotionGet(actor->motion[5]);
    } else {
        actor->state = 1;
        motion = Hu3DModelMotionGet(actor->motion[4]);
        if (motion == Hu3DModelMotionGet(actor->model)) {
            if (Hu3DMotionTimeGet(actor->model) == 10.0f) {
                HuAudFXVolSet(minigameInstructions_PlayerSePlay(0x2D1, actor), 0x6F);
            }
        }
    }
    if (lastState != actor->state) {
        Hu3DMotionShiftSet(actor->model, motion, 0, 8, 2);
    }
}

typedef struct { Vec pos; Vec scenePos; char pad_18[0x20]; s16 player; char pad_3A[4]; s16 group; char pad_40[0xE]; s16 model; s16 motion0; char pad_52[0x1E]; s16 extraModel; } DemoSlotCarInitWork;
void Hu3DModelObjLink(s16 srcModelId, const char *name1, s16 dstModelId, const char *name2);

// On the island the fourth car belongs to Koopa Troopa.
void minigameInstructions_DemoSlotCarInit(DemoSlotCarInitWork *actor) {
    Vec2f screen;
    Vec pos;
    u8 character = GwPlayer[actor->player].character;

    actor->group = GwPlayer[actor->player].group;
    if (_CheckFlag(FLAG_ISLAND_GOAL) != 0 && actor->player == 3) {
        actor->model = LoadFormFile(0x390006, 0x299);
        actor->extraModel = LoadFormFile(0x70000, 0x29D);
        Hu3DModelObjLink(actor->extraModel, "c100_1-atama", actor->model, "head");
    } else {
        actor->model = LoadFormFile(minigameInstructions_CarFileTbl[character], 0x299);
    }
    actor->motion0 = Hu3DModelLink(actor->model);
    Hu3DModelAttrChange(actor->motion0, 4, 4);
    actor->pos.z = actor->player * 35 + 25;
    Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 135.0f;
    pos.z = 0.0f;
    actor->scenePos.z = -180.0f;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
}

typedef struct { Vec pos; Vec scenePos; char pad_18[8]; f32 rotX; f32 rotY; char pad_28[0x1C]; s16 sound; char pad_46[8]; s16 model; } DemoSlotCarEnterWork;
void minigameInstructions_SeStop(s16 arg0);

// Slot Car: the actor comes into the picture.
void minigameInstructions_DemoSlotCarEnter(DemoSlotCarEnterWork *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    Hu3DMotionAttrChange(actor->model, 2, 2);
    Hu3DModelRotSet(actor->model, 0.0f, 90.0f, 0.0f);
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    actor->sound = minigameInstructions_PlayerSePlay(0x2D8, actor);
    while (actor->pos.x < actor->pos.z) {
        screen.x = actor->pos.x += 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
        HuPrcVSleep();
    }
    i = 90;
    minigameInstructions_SeStop(actor->sound);
    screen.x = actor->pos.x = actor->pos.z;
    Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
    minigameInstructions_Vibrate(2, actor);
    HuAudFXVolSet(minigameInstructions_PlayerSePlay(0x2D6, actor), 0x6F);
    do {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        HuPrcVSleep();
        i -= 30;
    } while (i >= 0);
    actor->rotY = actor->rotX = 0.0f;
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    actor->scenePos.z = -180.0f;
}

typedef struct { Vec pos; Vec scenePos; char pad_18[0x2C]; s16 sound; char pad_46[8]; s16 model; } DemoSlotCarLeaveWork;

// Slot Car: the actor leaves the picture.
void minigameInstructions_DemoSlotCarLeave(DemoSlotCarLeaveWork *actor) {
    Vec2f screen;
    Vec pos;
    s16 angle;

    HuPrcSleep(8);
    minigameInstructions_PlayerSePlay(0x2D9, actor);
    for (angle = 0; angle >= -90; angle -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, angle, 0.0f);
        HuPrcVSleep();
    }
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    actor->sound = minigameInstructions_PlayerSePlay(0x2D8, actor);
    while (actor->pos.x > -50.0f) {
        screen.x = actor->pos.x -= 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
        HuPrcVSleep();
    }
    minigameInstructions_SeStop(actor->sound);
}

// The car skids in a circle as far as the stick is pushed.
void minigameInstructions_DemoSlotCarMain(InstrActor *actor) {
    s32 port = GwPlayer[actor->player].port;
    f32 stickX = (s8) (ContStkX[port] / 10);
    f32 stickY = (s8) (ContStkY[port] / 10);
    f32 dist = stickX * stickX + stickY * stickY;
    f32 tilt;
    f32 x;
    f32 z;

    if (dist != 0.0f) {
        actor->work1 = dist / 2.0f;
        tilt = actor->work1 > 30 ? 30.0f : actor->work1;
    } else {
        if (actor->work1 != 0) {
            actor->work1 /= 2;
            if (actor->work1 < 0.5f) {
                actor->work1 = 0;
            }
        }
        tilt = actor->work1;
    }
    actor->rot.x = -tilt;
    actor->rot.y += 1.0f;
    x = sindf(actor->rot.y) * actor->work1 / 2.0f + actor->scenePos.x;
    z = cosdf(actor->rot.y) * actor->work1 / 2.0f + actor->scenePos.z;
    Hu3DModelPosSet(actor->model, x, sindf(tilt) * 20.0f + actor->scenePos.y, z);
    Hu3DModelRotSet(actor->model, actor->rot.x, actor->rot.y, 0.0f);
}

extern s8 *minigameInstructions_HeadObjTbl[][2];

// Group 0 wears the Bowser suit.
void minigameInstructions_DemoTugOWarInit(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 character = GwPlayer[actor->player].character;

    actor->group = GwPlayer[actor->player].group;
    if (actor->group == 0) {
        actor->model = LoadFormFile(0x220003, 0x299);
        actor->motion[0] = LoadFormFile(0x220004, 0x1D);
        actor->motion[1] = LoadFormFile(0x220005, 0x1D);
        actor->motion[2] = LoadFormFile(0x460025, 0x1D);
        actor->extraModel[0] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x299);
        Hu3DModelObjLink(actor->extraModel[0], minigameInstructions_HeadObjTbl[character][0], actor->model, "21_kimoti_1b-atama_3");
        Hu3DModelScaleSet(actor->model, 0.28f, 0.28f, 0.28f);
        Hu3DModelPosSet(actor->extraModel[0], -1000.0f, 0.0f, 0.0f);
        actor->pos.z = actor->player * 30 + 40;
        screen.x = actor->pos.x = -50.0f;
        screen.y = actor->pos.y = 150.0f;
        actor->scenePos.z = -180.0f;
    } else {
        actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x299);
        actor->motion[0] = Hu3DModelLink(actor->model);
        Hu3DModelAttrChange(actor->motion[0], 4, 4);
        actor->motion[1] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
        actor->motion[2] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x7E, 0x1D);
        Hu3DModelScaleSet(actor->model, 0.28f, 0.28f, 0.28f);
        actor->pos.z = actor->player * 30 + 40;
        screen.x = actor->pos.x = -50.0f;
        screen.y = actor->pos.y = 150.0f;
        actor->scenePos.z = -180.0f;
    }
    Hu3DCamScreenTo3D(0, CZoom - -180.0f, &screen, &pos);
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
    Hu3DModelRotSet(actor->model, 0.0f, 0.0f, 0.0f);
    actor->work0 = 0;
}

typedef struct { char pad_00[0x38]; s16 player; char pad_3A[2]; s16 state; char pad_3E[6]; s16 sound; char pad_46[8]; s16 model; char pad_50[4]; s16 motion2; } DemoTugOWarMainWork;
s16 MgStickRotateGet();

// Tug OWar: the actor shows what to do.
void minigameInstructions_DemoTugOWarMain(DemoTugOWarMainWork *actor) {
    s16 port = GwPlayer[actor->player].port;

    if (MgStickRotateGet(port, 0x12, ContStkX[port], ContStkY[port]) != 0) {
        if (actor->state == 0) {
            Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion2), 0, 4, 2);
            Hu3DMotionTimeSet(actor->model, 0.0f);
            Hu3DMotionAttrChange(actor->model, 1, 0);
        }
        actor->state = 5;
        Hu3DMotionAttrChange(actor->model, 2, 2);
        if (Hu3DMotionTimeGet(actor->model) == 4.0f) {
            actor->sound = minigameInstructions_PlayerSePlay(0x35F, actor);
        }
    } else if (actor->state != 0) {
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion2), 0, 4, 1);
        actor->state = 0;
    }
}

// partnerGroup is -1 if nobody helps the player.
typedef struct { u8 group; s8 partnerGroup; u8 partnerCom; u8 comLevel; } IslandMgInfo;

char *minigameInstructions_SkateboardTexTbl[] = { "27mt003_DEF", "27mt004_DEF", "27mt005_DEF", "27mt006_DEF", "27mt007_DEF", "27mt008_DEF" };

// For each character the model on the sled, and the first of four motions.
s32 minigameInstructions_BobsledFileTbl[] = {
    0x30000C, 0x300012, 0x30000D, 0x300017, 0x30000E, 0x30001C, 0x30000F, 0x300021, 0x300010,
    0x300026, 0x300011, 0x30002B
};

u16 minigameInstructions_BobsledPosX[] = { 40, 60, 110, 125 };
s32 minigameInstructions_InstrumentFileTbl[] = { 0x3A000B, 0x3A0002, 0x3A000A, 0x3A0005 };
u16 minigameInstructions_HandcarPosX[] = { 16, 68, 86, 138 };
u8 minigameInstructions_HandcarLoadF = 0;
s8 D_8010EF61_MinigameInstructions = 0;
s16 D_8010EF62_MinigameInstructions = 0;
s32 D_8010EF64_MinigameInstructions = 0;
s32 D_8010EF68_MinigameInstructions = 0;
s32 D_8010EF6C_MinigameInstructions = 0;

IslandMgInfo minigameInstructions_IslandMgTbl[] = {
    { 0, -1, 255, 0 },
    { 255, -1, 255, 0 },
    { 0, -1, 255, 0 },
    { 0, -1, 255, 3 },
    { 0, -1, 255, 1 },
    { 0, -1, 255, 0 },
    { 0, -1, 255, 0 },
    { 0, -1, 255, 3 },
    { 0, -1, 255, 0 },
    { 0, -1, 255, 1 },
    { 0, -1, 255, 0 },
    { 0, -1, 255, 0 },
    { 0, -1, 255, 0 },
    { 0, -1, 255, 1 },
    { 0, -1, 255, 2 },
    { 0, -1, 255, 0 },
    { 0, -1, 255, 0 },
    { 0, -1, 255, 1 },
    { 0, -1, 255, 0 },
    { 0, -1, 255, 2 },
    { 0, -1, 255, 0 },
    { 0, -1, 255, 0 },
    { 0, -1, 255, 1 },
    { 0, -1, 255, 1 },
    { 0, -1, 255, 0 },
    { 0, -1, 255, 3 },
    { 0, -1, 255, 3 },
    { 0, -1, 255, 0 },
    { 0, -1, 255, 1 },
    { 0, 0, 3, 3 },
    { 0, -1, 255, 3 },
    { 0, -1, 255, 1 },
    { 0, -1, 255, 0 },
    { 0, -1, 255, 2 },
    { 0, -1, 255, 3 },
    { 0, -1, 255, 3 },
    { 0, -1, 255, 0 },
    { 0, -1, 255, 3 },
    { 0, -1, 255, 1 },
    { 0, 0, 2, 3 },
    { 0, -1, 255, 3 },
    { 0, -1, 255, 0 },
    { 0, 0, 2, 2 },
    { 0, -1, 255, 1 },
    { 0, 1, 1, 0 },
    { 0, 1, 1, 0 },
    { 0, -1, 255, 3 },
    { 0, 0, 1, 1 },
    { 0, -1, 255, 0 },
    { 0, 1, 1, 1 },
    { 0, -1, 255, 1 },
    { 0, -1, 255, 0 },
    { 0, -1, 255, 1 },
    { 0, -1, 255, 0 },
    { 0, -1, 255, 1 },
    { 0, -1, 255, 1 }
};

// Skateboard: loads what the actor needs.
void minigameInstructions_DemoSkateboardInit(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s32 character = GwPlayer[actor->player].character;

    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x29D);
    actor->motion[0] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x4A, 0x1D);
    actor->motion[1] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x4B, 0x1D);
    actor->motion[2] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x4C, 0x1D);
    actor->motion[3] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x6E, 0x1D);
    Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
    actor->extraModel[0] = LoadFormFile(0x280003, 0x289);
    actor->extraModel[1] = LoadFormFile(0x280006, 0x29D);
    Hu3DModelTexReplace(actor->extraModel[0], "27mt003_DEF", minigameInstructions_SkateboardTexTbl[character]);
    Hu3DModelRemakeStatic(actor->extraModel[0]);
    Hu3DModelDynamicFree(actor->extraModel[0]);
    Hu3DModelScaleSet(actor->extraModel[0], 0.4f, 0.4f, 0.4f);
    actor->pos.z = actor->player * 35 + 25;
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 150.0f;
    actor->scenePos.z = -180.0f;
    Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, &screen, &pos);
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    Hu3DModelPosSet(actor->model, pos.x, pos.y + 0.0f, actor->scenePos.z);
    Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, actor->scenePos.z);
}

// Skateboard: the actor comes into the picture.
void minigameInstructions_DemoSkateboardEnter(omObjData *obj) {
    InstrActor *actor = (InstrActor *) obj;
    Vec2f screen;
    Vec pos;
    s16 i;

    Hu3DModelAttrChange(actor->model, 4, 0);
    Hu3DMotionCopy(actor->model, actor->motion[1]);
    Hu3DMotionAttrChange(actor->model, 2, 2);
    Hu3DModelRotSet(actor->model, 0.0f, 90.0f, 0.0f);
    Hu3DModelRotSet(actor->extraModel[0], 0.0f, 90.0f, 0.0f);
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    minigameInstructions_VoicePlay(0x273, actor);
    while (actor->pos.x < actor->pos.z) {
        screen.x = actor->pos.x += 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y + 0.0f, actor->scenePos.z);
        Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, actor->scenePos.z);
        HuPrcVSleep();
    }
    screen.x = actor->pos.x = actor->pos.z;
    Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y + 0.0f, actor->scenePos.z);
    Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, actor->scenePos.z);
    for (i = 90; i >= 0; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        Hu3DModelRotSet(actor->extraModel[0], 0.0f, i, 0.0f);
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[0]), 0, 8, 2);
    actor->state = 0;
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    actor->scenePos.z = -180.0f;
    actor->rot.x = 0.0f;
    actor->rot.y = 90.0f;
    actor->rot.z = 0.0f;
    actor->work1 = 0;
    actor->rot.y = 0.0f;
    HuPrcSleep(8);
}

typedef struct { Vec pos; Vec scenePos; char pad_18[0x36]; s16 model; s16 motion0; s16 motion1; char pad_54[0x1C]; s16 extraModel; } DemoSkateboardLeaveWork;

// Skateboard: the actor leaves the picture.
void minigameInstructions_DemoSkateboardLeave(DemoSkateboardLeaveWork *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    if (Hu3DModelMotionGet(actor->model) != Hu3DModelMotionGet(actor->motion1)) {
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion1), 0, 8, 2);
    }
    HuPrcSleep(8);
    for (i = 0; i >= -90; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        Hu3DModelRotSet(actor->extraModel, 0.0f, i, 0.0f);
        HuPrcVSleep();
    }
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    minigameInstructions_VoicePlay(0x273, actor);
    while (actor->pos.x > -50.0f) {
        screen.x = actor->pos.x -= 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y + 0.0f, actor->scenePos.z);
        Hu3DModelPosSet(actor->extraModel, pos.x, pos.y, actor->scenePos.z);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(actor->model, 4, 4);
}

// B pushes off, A jumps.
void minigameInstructions_DemoSkateboardMain(InstrActor *actor) {
    s32 port = GwPlayer[actor->player].port;
    s16 lastState = actor->state;
    s16 motion = 0;
    f32 angle;
    f32 tilt;
    f32 height;
    f32 step;
    f32 power;

    if (Hu3DModelMotionGet(actor->model) == Hu3DModelMotionGet(actor->motion[1]) && Hu3DMotionTimeGet(actor->model) == 22.0f) {
        minigameInstructions_VoicePlay(0x273, actor);
    }
    if (ContBtnTrg[port] & 0x4000) {
        actor->state = 2;
        actor->work1 = 0;
        motion = Hu3DModelMotionGet(actor->motion[1]);
    } else if (actor->state != 2 || ++actor->work1 >= 16) {
        actor->state = 0;
        motion = Hu3DModelMotionGet(actor->motion[0]);
    }
    if (ContBtnTrg[port] & 0x8000) {
        actor->state = 3;
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[2]), 0, 4, 0);
        minigameInstructions_VoicePlay(0x127, actor);
        angle = 0.0f;
        step = 10.0f;
        power = 100.0f;
        tilt = 0.0f;
        sindf(angle);
        do {
            angle += step;
            height = sindf(angle) * power;
            Hu3DModelPosSet(actor->model, actor->scenePos.x, height + actor->scenePos.y, actor->scenePos.z);
            Hu3DModelPosSet(actor->extraModel[0], actor->scenePos.x, height + actor->scenePos.y, actor->scenePos.z);
            tilt -= 3.5f;
            if (tilt > 45.0f) {
                tilt = 45.0f;
            }
            Hu3DModelRotSet(actor->model, 0.0f, actor->rot.y, 0.0f);
            Hu3DModelRotSet(actor->extraModel[0], tilt, actor->rot.y, 0.0f);
            HuPrcVSleep();
        } while (angle < 150.0f);
        Hu3DMotionCopy(actor->model, actor->motion[3]);
        while (angle < 180.0f) {
            angle += step;
            if (angle > 180.0f) {
                angle = 180.0f;
            }
            height = sindf(angle) * power;
            Hu3DModelPosSet(actor->model, actor->scenePos.x, height + actor->scenePos.y, actor->scenePos.z);
            Hu3DModelPosSet(actor->extraModel[0], actor->scenePos.x, height + actor->scenePos.y, actor->scenePos.z);
            tilt *= 0.7f;
            Hu3DModelRotSet(actor->model, 0.0f, actor->rot.y, 0.0f);
            Hu3DModelRotSet(actor->extraModel[0], tilt, actor->rot.y, 0.0f);
            HuPrcVSleep();
        }
        minigameInstructions_VoicePlay(0x12E, actor);
        Hu3DModelRotSet(actor->extraModel[0], 0.0f, actor->rot.y, 0.0f);
        lastState = -1;
        motion = Hu3DModelMotionGet(actor->motion[0]);
    }
    if (lastState != actor->state) {
        Hu3DMotionShiftSet(actor->model, motion, 0, 8, 2);
    }
    Hu3DModelRotSet(actor->model, 0.0f, actor->rot.y, 0.0f);
    Hu3DModelRotSet(actor->extraModel[0], 0.0f, actor->rot.y, 0.0f);
    actor->rot.y += 1.0f;
    if (actor->rot.y >= 360.0f) {
        actor->rot.y = 0.0f;
    }
}

typedef struct { char pad_00[0x38]; s16 player; char pad_3A[4]; s16 group; } DemoPiranhaInitWork;
void minigameInstructions_DemoInit(void *arg0);

// Group 0 rides the skateboard, the others have the standard controls.
void minigameInstructions_DemoPiranhaInit(DemoPiranhaInitWork *actor) {
    actor->group = GwPlayer[actor->player].group;
    if (actor->group == 0) {
        minigameInstructions_DemoSkateboardInit(actor);
    } else {
        minigameInstructions_DemoInit(actor);
    }
}

void minigameInstructions_DemoEnter(omObjData *);

// Piranha: the actor comes into the picture.
void minigameInstructions_DemoPiranhaEnter(InstrActor *actor) {
    if (actor->group == 0) {
        minigameInstructions_DemoSkateboardEnter(actor);
    } else {
        minigameInstructions_DemoEnter(actor);
    }
}

void minigameInstructions_DemoLeave(InstrActor *arg0);

// Piranha: the actor leaves the picture.
void minigameInstructions_DemoPiranhaLeave(InstrActor *actor) {
    if (actor->group == 0) {
        minigameInstructions_DemoSkateboardLeave(actor);
    } else {
        minigameInstructions_DemoLeave(actor);
    }
}

// Piranha: the actor shows what to do.
void minigameInstructions_DemoPiranhaMain(InstrActor *actor) {
    if (actor->group == 0) {
        minigameInstructions_DemoSkateboardMain(actor);
    } else {
        minigameInstructions_DemoMain(actor);
    }
}

// Bombsketball: loads what the actor needs.
void minigameInstructions_DemoBombsketballInit(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s32 character = GwPlayer[actor->player].character;

    actor->group = GwPlayer[actor->player].group;
    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x299);
    if (actor->group == 0) {
        actor->motion[0] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x4F, 0x1D);
        actor->motion[1] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x73, 0x1D);
        actor->motion[2] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x72, 0x1D);
        actor->motion[3] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x50, 0x1D);
        actor->motion[6] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x5F, 0x1D);
        actor->extraModel[0] = LoadFormFile(0x3E0009, 0x299);
        Hu3DModelScaleSet(actor->extraModel[0], 0.4f, 0.4f, 0.4f);
        Hu3DModelPosSet(actor->extraModel[0], -10000.0f, -10000.0f, 0.0f);
        Hu3DModelHookSet(actor->extraModel[0], actor->model, "item_hook");
        Hu3DModelAttrChange(actor->extraModel[0], 0x4000, 0x4000);
    } else {
        actor->motion[0] = Hu3DModelLink(actor->model);
        Hu3DModelAttrChange(actor->motion[0], 4, 4);
        actor->motion[1] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
        actor->motion[2] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 1, 0x1D);
        actor->motion[3] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 5, 0x1D);
        actor->motion[6] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 4, 0x1D);
    }
    actor->pos.z = actor->player * 35 + 25;
    Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 150.0f;
    pos.z = 0.0f;
    Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
}

// Bombsketball: the actor comes into the picture.
void minigameInstructions_DemoBombsketballEnter(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    Hu3DModelAttrChange(actor->model, 4, 0);
    Hu3DMotionCopy(actor->model, actor->motion[1]);
    Hu3DMotionAttrChange(actor->model, 2, 2);
    Hu3DModelRotSet(actor->model, 0.0f, 90.0f, 0.0f);
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x < actor->pos.z) {
        screen.x = actor->pos.x += 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(0x119, actor);
        }
        if ((actor->timer & 7) == 0 && actor->group == 0) {
            minigameInstructions_PlayerSePlay(0x30C, actor);
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x = actor->pos.z;
    Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
    for (i = 90; i >= 0; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        HuPrcVSleep();
        if ((actor->timer++ & 7) == 0) {
            minigameInstructions_VoicePlay(0x112, actor);
        }
        if ((actor->timer & 7) == 0 && actor->group == 0) {
            minigameInstructions_PlayerSePlay(0x30C, actor);
        }
    }
    Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[0]), 0, 8, 2);
    actor->state = 0;
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    actor->scenePos.z = -180.0f;
    actor->rot.x = 0.0f;
    actor->rot.y = 90.0f;
    actor->rot.z = 0.0f;
    HuPrcSleep(8);
}

// Bombsketball: the actor leaves the picture.
void minigameInstructions_DemoBombsketballLeave(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    if (Hu3DModelMotionGet(actor->model) != Hu3DModelMotionGet(actor->motion[1])) {
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[1]), 0, 8, 2);
    }
    HuPrcSleep(8);
    for (i = 0; i >= -90; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        if ((actor->timer++ & 7) == 0) {
            minigameInstructions_VoicePlay(0x119, actor);
        }
        if ((actor->timer & 7) == 0 && actor->group == 0) {
            minigameInstructions_PlayerSePlay(0x30C, actor);
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x > -50.0f) {
        screen.x = actor->pos.x -= 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(0x112, actor);
        }
        if ((actor->timer & 7) == 0 && actor->group == 0) {
            minigameInstructions_PlayerSePlay(0x30C, actor);
        }
        HuPrcVSleep();
    }
}

// Bombsketball: the actor shows what to do.
void minigameInstructions_DemoBombsketballMain(InstrActor *actor) {
    s16 port = GwPlayer[actor->player].port;
    f32 stickX = (s8) (ContStkX[port] / 10);
    f32 stickY = (s8) (ContStkY[port] / 10);
    f32 dist = stickX * stickX + stickY * stickY;
    s32 flags = minigameInstructions_DemoFuncTbl[(s16) minigameInstructions_MgNo].moveF;
    s16 motion = 0;
    s16 lastState;
    s16 frame;
    u8 kickF;
    f32 angle;
    f32 step;
    f32 power;
    f32 height;

    if (dist != 0.0f && (flags & 3)) {
        Hu3DModelRotSet(actor->model, 0.0f, atan2df(stickX, -stickY), 0.0f);
    }
    lastState = actor->state;
    if ((ContBtnTrg[port] & 0x8000) && (flags & 4)) {
        actor->state = 3;
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[3]), 0, 8, 0);
        minigameInstructions_VoicePlay(0x127, actor);
        if (actor->group == 0) {
            Hu3DModelAttrChange(actor->extraModel[0], 0x4000, 0x4000);
        }
        angle = 0.0f;
        step = 10.0f;
        power = 100.0f;
        height = sindf(angle) * power;
        kickF = 0;
        do {
            angle += step;
            if (angle == 40.0f && !(ContBtn[port] & 0x8000)) {
                angle = 90.0f;
                power = height;
            }
            if ((((ContBtnTrg[port] & 0x4000) != 0) & (kickF == 0)) && actor->group == 0) {
                minigameInstructions_VoicePlay(0x13C, actor);
                if (flags & 0x20) {
                    Hu3DMotionCopy(actor->model, actor->motion[7]);
                } else {
                    Hu3DMotionCopy(actor->model, actor->motion[6]);
                }
                if (actor->group == 0) {
                    while (1) {
                        HuPrcVSleep();
                        frame = Hu3DMotionTimeGet(actor->model);
                        if (frame == 28) {
                            Hu3DModelAttrChange(actor->extraModel[0], 0x4000, 0);
                        }
                        if (frame == Hu3DModelMotionMaxTimeGet(actor->model)) {
                            break;
                        }
                    }
                } else {
                    minigameInstructions_MotionEndWait(actor->model);
                }
                step = 20.0f;
                angle = 90.0f;
                power = height;
                kickF = 1;
            }
            if (angle > 180.0f) {
                angle = 180.0f;
            }
            height = sindf(angle) * power;
            Hu3DModelPosSet(actor->model, actor->scenePos.x, height + actor->scenePos.y, actor->scenePos.z);
            HuPrcVSleep();
        } while (angle < 180.0f);
        minigameInstructions_VoicePlay(0x12E, actor);
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[0]), 0, 8, 2);
        dist = 0.0f;
    }
    if (dist == 0.0f) {
        actor->state = 0;
        motion = Hu3DModelMotionGet(actor->motion[0]);
        if (actor->group == 0) {
            frame = Hu3DMotionTimeGet(actor->model);
            if (((frame == 12) | (frame == 34)) || frame == 56) {
                minigameInstructions_PlayerSePlay(0x30C, actor);
            }
        }
    } else if (dist <= 16.0f && (flags & 1)) {
        actor->state = 1;
        motion = Hu3DModelMotionGet(actor->motion[2]);
        minigameInstructions_WalkSePlay(actor, motion);
        if (actor->group == 0) {
            frame = Hu3DMotionTimeGet(actor->model);
            if ((frame == 12) | (frame == 45)) {
                minigameInstructions_PlayerSePlay(0x30C, actor);
            }
        }
    } else if (dist > 16.0f && (flags & 2)) {
        actor->state = 2;
        motion = Hu3DModelMotionGet(actor->motion[1]);
        minigameInstructions_RunSePlay(actor, motion);
        if (actor->group == 0) {
            frame = Hu3DMotionTimeGet(actor->model);
            if (frame == 12) {
                minigameInstructions_PlayerSePlay(0x30C, actor);
            }
        }
    }
    if (ContBtnTrg[port] & 0x4000) {
        minigameInstructions_VoicePlay(0x135, actor);
        Hu3DMotionCopy(actor->model, actor->motion[6]);
        HmfModelData[actor->model].nextMotionNo = -1;
        if (actor->group == 0) {
            Hu3DModelAttrChange(actor->extraModel[0], 0x4000, 0x4000);
            while (1) {
                HuPrcVSleep();
                frame = Hu3DMotionTimeGet(actor->model);
                if (frame == 28) {
                    Hu3DModelAttrChange(actor->extraModel[0], 0x4000, 0);
                }
                if (frame == Hu3DModelMotionMaxTimeGet(actor->model)) {
                    break;
                }
            }
        } else {
            minigameInstructions_MotionEndWait(actor->model);
        }
        lastState = -1;
        actor->state = 0;
        motion = Hu3DModelMotionGet(actor->motion[0]);
        if (actor->group == 0) {
            Hu3DMotionShiftSet(actor->model, motion, 0, 8, 2);
            HuPrcSleep(8);
            Hu3DModelAttrChange(actor->extraModel[0], 0x4000, 0x4000);
        }
    }
    if (lastState != actor->state) {
        Hu3DMotionShiftSet(actor->model, motion, 0, 8, 2);
    }
    if (HmfModelData[actor->model].nextMotionNo == -1 && actor->group == 0) {
        Hu3DModelAttrChange(actor->extraModel[0], 0x4000, 0x4000);
    }
}

typedef struct { Vec pos; char pad_0C[0x2C]; s16 player; char pad_3A[4]; s16 group; char pad_40[0xE]; s16 model; s16 motion0; s16 motion1; s16 motion2; s16 motion3; s16 motion4; s16 motion5; } DemoLimboDanceInitWork;

// Limbo Dance: loads what the actor needs.
void minigameInstructions_DemoLimboDanceInit(DemoLimboDanceInitWork *actor) {
    Vec2f screen;
    Vec pos;
    s32 character = GwPlayer[actor->player].character;

    actor->group = GwPlayer[actor->player].group;
    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x299);
    actor->motion0 = Hu3DModelLink(actor->model);
    Hu3DModelAttrChange(actor->motion0, 4, 4);
    actor->motion1 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
    actor->motion2 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 1, 0x1D);
    actor->motion3 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x70, 0x1D);
    actor->motion4 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x6F, 0x1D);
    actor->motion5 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x71, 0x1D);
    actor->pos.z = 78.0f;
    Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 150.0f;
    pos.z = 0.0f;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
}

typedef struct { Vec pos; Vec scenePos; char pad_18[8]; s32 rotX; s32 rotY; s32 rotZ; char pad_2C[0x10]; s16 state; char pad_3E[0x10]; s16 model; s16 motion0; s16 motion1; char pad_54[0x62]; s16 work1; } DemoLimboDanceEnterWork;

// Limbo Dance: the actor comes into the picture.
void minigameInstructions_DemoLimboDanceEnter(DemoLimboDanceEnterWork *actor) {
    Vec2f screen;
    Vec pos;

    Hu3DModelAttrChange(actor->model, 4, 0);
    Hu3DMotionCopy(actor->model, actor->motion1);
    Hu3DMotionAttrChange(actor->model, 2, 2);
    Hu3DModelRotSet(actor->model, 0.0f, 90.0f, 0.0f);
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x < actor->pos.z) {
        screen.x = actor->pos.x += 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        HuPrcVSleep();
    }
    screen.x = actor->pos.x = actor->pos.z;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
    Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion0), 0, 8, 2);
    actor->state = 0;
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    actor->scenePos.z = -180.0f;
    actor->work1 = 0;
    actor->rotX = 0;
    actor->rotY = 0;
    actor->rotZ = 0;
    HuPrcSleep(8);
}

typedef struct { Vec pos; char pad_0C[0x42]; s16 model; s16 motion0; s16 motion1; } DemoLimboDanceLeaveWork;

// Limbo Dance: the actor leaves the picture.
void minigameInstructions_DemoLimboDanceLeave(DemoLimboDanceLeaveWork *actor) {
    Vec2f screen;
    Vec pos;
    s16 angle;

    HmfModelData[actor->model].nextMotionNo = -1;
    Hu3DMotionCopy(actor->model, actor->motion1);
    for (angle = 90; angle < 270; angle += 30) {
        Hu3DModelRotSet(actor->model, 0.0f, angle, 0.0f);
        HuPrcVSleep();
    }
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x > -50.0f) {
        screen.x = actor->pos.x -= 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        HuPrcVSleep();
    }
}

typedef struct { char pad_00[0xC]; Vec pos; char pad_18[0x20]; s16 player; char pad_3A[0x14]; s16 model; s16 motion0; char pad_52[4]; s16 motion3; s16 motion4; s16 motion5; char pad_5C[0x5A]; s16 work1; } DemoLimboDanceMainWork;

// Each press of A bends the character further back. Too far, and it falls over.
void minigameInstructions_DemoLimboDanceMain(DemoLimboDanceMainWork *actor) {
    s16 angle;

    if (ContBtnTrg[GwPlayer[actor->player].port] & 0x8000) {
        minigameInstructions_VoicePlay(0x2FE, actor);
        if (actor->work1 + 15 >= 70) {
            HmfModelData[actor->model].nextMotionNo = -1;
            PlaySound(0x306);
            minigameInstructions_Vibrate(2, actor);
            Hu3DMotionCopy(actor->model, actor->motion5);
            Hu3DMotionAttrChange(actor->model, 2, 2);
            HuPrcSleep(30);
            Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion0), 0, 8, 2);
            HuPrcSleep(8);
            actor->work1 = 0;
            return;
        }
        HmfModelData[actor->model].nextMotionNo = -1;
        Hu3DMotionCopy(actor->model, actor->motion3);
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion4), 0, 0x48, 0);
        actor->work1 += 15;
        for (angle = 0; angle <= 180; angle += 30) {
            Hu3DModelPosSet(actor->model, actor->pos.x, sindf(angle) * 10.0f + actor->pos.y, actor->pos.z);
            HmfModelData[actor->model].blendTime = actor->work1;
            HuPrcVSleep();
        }
    } else if (actor->work1 != 0) {
        actor->work1--;
    }
    HmfModelData[actor->model].blendTime = actor->work1;
}

// Set, but never read.
extern s16 minigameInstructions_BobsledPartner;
extern s16 minigameInstructions_BobsledModel[];
// 0 = pushing, 1 = jumping on, 2 = steering, for each player.
extern s16 minigameInstructions_BobsledState[];

extern s16 minigameInstructions_GroupNum[];
// Bobsled Run: loads what the actor needs.
void minigameInstructions_DemoBobsledRunInit(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s32 *files;
    s32 *table;
    s16 *folder;
    s16 i;
    s16 player;
    s16 model;
    s16 character;
    s16 group;

    player = actor->player;
    character = GwPlayer[player].character;
    group = GwPlayer[player].group;

    actor->group = group;
    if (character != 1) {
        actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 16) | 0x9F, 0x299);
    } else {
        actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 16) | 0x9E, 0x299);
    }
    table = &minigameInstructions_BobsledFileTbl[1];
    files = &table[character + character];
    actor->motion[0] = LoadFormFile(*files, 0x1D);
    folder = &minigameInstructions_CharDirTbl[character];
    actor->motion[1] = LoadFormFile((*folder << 16) | 3, 0x1D);
    actor->motion[2] = LoadFormFile((*folder << 16) | 1, 0x1D);
    actor->motion[3] = LoadFormFile(*files + 1, 0x1D);
    actor->motion[4] = LoadFormFile(*files + 2, 0x1D);
    actor->motion[5] = LoadFormFile(*files + 3, 0x1D);
    actor->extraModel[0] = LoadFormFile(minigameInstructions_BobsledFileTbl[character + character], 0x299);
    Hu3DModelScaleSet(actor->extraModel[0], 0.28f, 0.28f, 0.28f);
    Hu3DModelAttrChange(actor->extraModel[0], 4, 4);
    actor->pos.z = minigameInstructions_BobsledPosX[(s16) (minigameInstructions_GroupNum[group] + group * 2)];
    Hu3DModelScaleSet(actor->model, 0.28f, 0.28f, 0.28f);
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 150.0f;
    pos.z = 0.0f;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
    minigameInstructions_BobsledState[actor->player] = 0;
    if (group == 0) {
        if (minigameInstructions_GroupNum[0] == 0) {
            // Shares the loading code of the other case.
            goto load;
        }
        minigameInstructions_BobsledPartner = actor->player;
    }
    if (minigameInstructions_GroupNum[group] == 0) {
load:
        if (group == 0) {
            model = minigameInstructions_BobsledModel[0] = LoadFormFile(0x300007, 0x299);
        } else {
            model = minigameInstructions_BobsledModel[1] = LoadFormFile(0x300008, 0x299);
        }
        Hu3DModelScaleSet(model, 0.28f, 0.28f, 0.28f);
        Hu3DModelRotSet(model, 0.0f, 270.0f, 0.0f);
        screen.x = group * 70 + 42;
        screen.y = -20.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(model, pos.x, pos.y, -180.0f);
    }
    actor->fwork0 = HmfModelData[actor->model].posX - HmfModelData[minigameInstructions_BobsledModel[group]].posX;
    actor->fwork1 = HmfModelData[actor->model].posZ - HmfModelData[minigameInstructions_BobsledModel[group]].posZ;
    for (i = 0; i < 4; i++) {
        if (actor->player != i && group == GwPlayer[i].group) {
            break;
        }
    }
    actor->work1 = i;
    minigameInstructions_GroupNum[group]++;
}

extern s16 minigameInstructions_BobsledPushNum[];
extern f32 minigameInstructions_BobsledRotY[];

// Bobsled Run: the actor comes into the picture.
void minigameInstructions_DemoBobsledRunEnter(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    Hu3DModelAttrChange(actor->model, 4, 0);
    Hu3DMotionCopy(actor->model, actor->motion[1]);
    Hu3DMotionAttrChange(actor->model, 2, 2);
    Hu3DModelRotSet(actor->model, 0.0f, 90.0f, 0.0f);
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x < actor->pos.z) {
        screen.x = actor->pos.x += 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(281, actor);
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x = actor->pos.z;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
    for (i = 90; i < 270; i += 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        if ((actor->timer++ & 7) == 0) {
            minigameInstructions_VoicePlay(274, actor);
        }
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[3]), 0, 8, 2);
    actor->state = 0;
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    actor->scenePos.z = -180.0f;
    Hu3DModelRotSet(actor->extraModel[0], 0.0f, 270.0f, 0.0f);
    Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, -180.0f);
    actor->rot.x = 0.0f;
    actor->rot.y = 90.0f;
    actor->rot.z = 0.0f;
    actor->work2 = actor->work3 = 0;
    minigameInstructions_BobsledState[actor->player] = 0;
    minigameInstructions_BobsledPushNum[actor->group] = 0;
    if (actor->player < actor->work1) {
        minigameInstructions_BobsledRotY[actor->group] = 270.0f;
        Hu3DModelRotSet(minigameInstructions_BobsledModel[actor->group], 0.0f, 270.0f, 0.0f);
    }
    HuPrcSleep(8);
    if (actor->player == 3) {
        Hu3DModelRotSet(minigameInstructions_BobsledModel[0], 0.0f, 270.0f, 0.0f);
        Hu3DModelRotSet(minigameInstructions_BobsledModel[1], 0.0f, 270.0f, 0.0f);
        for (i = -20; i < 150; i += 30) {
            screen.y = i;
            screen.x = 42.0f;
            Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
            Hu3DModelPosSet(minigameInstructions_BobsledModel[0], pos.x, pos.y, -180.0f);
            screen.x = 112.0f;
            Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
            Hu3DModelPosSet(minigameInstructions_BobsledModel[1], pos.x, pos.y, -180.0f);
            HuPrcVSleep();
        }
        PlaySound(0x29C);
        screen.y = 150.0f;
        screen.x = 42.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(minigameInstructions_BobsledModel[0], pos.x, pos.y, -180.0f);
        screen.x = 112.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(minigameInstructions_BobsledModel[1], pos.x, pos.y, -180.0f);
    }
    actor->fwork0 = HmfModelData[actor->model].posX - HmfModelData[minigameInstructions_BobsledModel[actor->group]].posX;
    actor->fwork1 = HmfModelData[actor->model].posZ - HmfModelData[minigameInstructions_BobsledModel[actor->group]].posZ;
}

extern InstrActor *minigameInstructions_ActorTbl[];

// A team that sits on the sled drives away into the distance.
void minigameInstructions_DemoBobsledRunLeave(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    InstrActor *rider;
    s16 i;
    f32 scale;
    f32 x;
    f32 z;

    if (minigameInstructions_BobsledState[actor->player] == 0) {
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[1]), 0, 8, 2);
        if (actor->player < actor->work1) {
            screen.x = actor->group * 70 + 42;
            for (i = 0; i < 8; i++) {
                screen.y = 150 - i * 20;
                Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
                Hu3DModelPosSet(minigameInstructions_BobsledModel[actor->group], pos.x, pos.y, -180.0f);
                if ((actor->timer++ & 7) == 0) {
                    minigameInstructions_VoicePlay(274, actor);
                }
                HuPrcVSleep();
            }
            screen.y = -20.0f;
            Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
            Hu3DModelPosSet(minigameInstructions_BobsledModel[actor->group], pos.x, pos.y, -180.0f);
        } else {
            HuPrcSleep(8);
        }
        screen.x = actor->pos.x;
        screen.y = actor->pos.y;
        pos.z = 0.0f;
        while (actor->pos.x > -50.0f) {
            screen.x = actor->pos.x -= 12.0f;
            Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
            Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
            if ((actor->timer++ & 3) == 0) {
                minigameInstructions_VoicePlay(281, actor);
            }
            HuPrcVSleep();
        }
    } else if (actor->player <= actor->work1) {
        for (scale = 0.28f; scale > 0.0f; scale -= 0.028f) {
            if (actor->player < actor->work1) {
                HmfModelData[minigameInstructions_BobsledModel[actor->group]].posZ += 10.0f;
                Hu3DModelScaleSet(minigameInstructions_BobsledModel[actor->group], scale, scale, scale);
            }
            rider = actor;
            for (i = 0; i < 2; i++) {
                x = (cosdf(90.0f) * rider->fwork0 - sindf(90.0f) * rider->fwork1);
                z = (sindf(90.0f) * rider->fwork0 + cosdf(90.0f) * rider->fwork1);
                x *= scale;
                z *= scale;
                Hu3DModelPosSet(rider->extraModel[0], x + HmfModelData[minigameInstructions_BobsledModel[rider->group]].posX, rider->scenePos.y, z + HmfModelData[minigameInstructions_BobsledModel[rider->group]].posZ);
                Hu3DModelRotSet(rider->extraModel[0], 0.0f, i, 0.0f);
                Hu3DModelScaleSet(rider->extraModel[0], scale, scale, scale);
                rider = minigameInstructions_ActorTbl[actor->work1];
            }
            HuPrcVSleep();
        }
        HuAudFXStopId(0x299);
        Hu3DModelScaleSet(minigameInstructions_BobsledModel[actor->group], 0.28f, 0.28f, 0.28f);
        screen.x = actor->group * 70 + 42;
        screen.y = -20.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(minigameInstructions_BobsledModel[actor->group], pos.x, pos.y, -180.0f);
        rider = actor;
        for (i = 0; i < 2; i++) {
            Hu3DModelScaleSet(rider->extraModel[0], 0.28f, 0.28f, 0.28f);
            Hu3DModelAttrChange(rider->extraModel[0], 4, 4);
            screen.x = rider->pos.x = -50.0f;
            screen.y = rider->pos.y = 150.0f;
            Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
            Hu3DModelPosSet(rider->model, pos.x, pos.y, -180.0f);
            rider = minigameInstructions_ActorTbl[actor->work1];
        }
    }
}

// Pressing A pushes the sled. After 30 times both jump on, and the stick steers.
void minigameInstructions_DemoBobsledRunMain(InstrActor *actor) {
    s16 port = GwPlayer[actor->player].port;
    s16 angle;
    f32 x;
    f32 z;

    if (minigameInstructions_BobsledState[actor->player] == 0) {
        if (ContBtnTrg[port] & 0x8000) {
            minigameInstructions_RunSePlay(actor, Hu3DModelMotionGet(actor->motion[4]));
            minigameInstructions_BobsledPushNum[actor->group]++;
            if (minigameInstructions_BobsledPushNum[actor->group] > 30) {
                minigameInstructions_BobsledState[actor->player] = 1;
                minigameInstructions_BobsledState[actor->work1] = 1;
                return;
            }
            if (actor->work3 <= 0) {
                Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[4]), 0, 4, 2);
            }
            actor->work3 = 8;
        } else if (actor->work3 != 0) {
            if (--actor->work3 == 0) {
                Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[3]), 0, 4, 2);
            }
        }
    } else if (minigameInstructions_BobsledState[actor->player] == 1) {
        Hu3DMotionCopy(actor->model, actor->motion[5]);
        minigameInstructions_MotionEndWait(actor->model);
        PlaySound(0x2A1);
        Hu3DModelAttrChange(actor->model, 4, 4);
        Hu3DModelAttrChange(actor->extraModel[0], 4, 0);
        minigameInstructions_BobsledState[actor->player] = 2;
        for (angle = 270; angle >= 180; angle -= 15) {
            if (actor->player < actor->work1) {
                minigameInstructions_BobsledRotY[actor->group] = angle;
                Hu3DModelRotSet(minigameInstructions_BobsledModel[actor->group], 0.0f, angle, 0.0f);
            }
            x = cosdf(270 - angle) * actor->fwork0 - sindf(270 - angle) * actor->fwork1;
            z = sindf(270 - angle) * actor->fwork0 + cosdf(270 - angle) * actor->fwork1;
            Hu3DModelPosSet(actor->extraModel[0], x + HmfModelData[minigameInstructions_BobsledModel[actor->group]].posX, actor->scenePos.y, z + HmfModelData[minigameInstructions_BobsledModel[actor->group]].posZ);
            Hu3DModelRotSet(actor->extraModel[0], 0.0f, angle, 0.0f);
            HuPrcVSleep();
        }
        PlaySound(0x299);
    } else if (minigameInstructions_BobsledState[actor->player] == 2) {
        f32 stick = (s8) (ContStkX[port] / 10);

        minigameInstructions_BobsledRotY[actor->group] -= stick * 0.1f;
        if (minigameInstructions_BobsledRotY[actor->group] > 210.0f) {
            minigameInstructions_BobsledRotY[actor->group] = 210.0f;
        }
        if (minigameInstructions_BobsledRotY[actor->group] < 150.0f) {
            minigameInstructions_BobsledRotY[actor->group] = 150.0f;
        }
        if (actor->player < actor->work1) {
            Hu3DModelRotSet(minigameInstructions_BobsledModel[actor->group], 0.0f, minigameInstructions_BobsledRotY[actor->group], 0.0f);
        }
        angle = minigameInstructions_BobsledRotY[actor->group];
        x = cosdf(270 - angle) * actor->fwork0 - sindf(270 - angle) * actor->fwork1;
        z = sindf(270 - angle) * actor->fwork0 + cosdf(270 - angle) * actor->fwork1;
        Hu3DModelPosSet(actor->extraModel[0], x + HmfModelData[minigameInstructions_BobsledModel[actor->group]].posX, actor->scenePos.y, z + HmfModelData[minigameInstructions_BobsledModel[actor->group]].posZ);
        Hu3DModelRotSet(actor->extraModel[0], 0.0f, angle, 0.0f);
    }
}

// Only group 0, with the treasure chest.
void minigameInstructions_DemoPipeMazeInit(InstrActor *actor) {
    Vec2f screen;
    Vec pos;

    actor->group = GwPlayer[actor->player].group;
    if (actor->group == 0) {
        actor->model = LoadFormFile(0x35, 0x299);
        actor->extraModel[0] = LoadFormFile(0xB000C, 0x299);
        actor->pos.z = 48.0f;
        Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
        screen.x = actor->pos.x = -50.0f;
        screen.y = actor->pos.y = 85.0f;
        actor->scenePos.z = -230.0f;
        pos.z = 0.0f;
        Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
        Hu3DModelScaleSet(actor->extraModel[0], 0.2f, 0.2f, 0.2f);
        screen.x = actor->fwork0 = 10.0f;
        screen.y = actor->fwork1 = 248.0f;
        actor->fwork2 = -180.0f;
        Hu3DCamScreenTo3D(0, CZoom - actor->fwork2, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, actor->fwork2);
        Hu3DModelAttrChange(actor->extraModel[0], 4, 4);
        Hu3DMotionAttrChange(actor->model, 1, 1);
    }
}

// Pipe Maze: the actor comes into the picture.
void minigameInstructions_DemoPipeMazeEnter(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    f32 height;

    if (actor->group == 0) {
        Hu3DModelAttrChange(actor->extraModel[0], 4, 0);
        pos.z = 0.0f;
        height = pos.z;
        while (actor->pos.x < actor->pos.z) {
            screen.x = actor->pos.x;
            screen.y = actor->pos.y;
            Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, (Vec *) &screen, &pos);
            Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
            height += 8.0f;
            if (height > 60.0f) {
                height = 60.0f;
            }
            screen.x = actor->fwork0;
            screen.y = actor->fwork1 - height;
            Hu3DCamScreenTo3D(0, CZoom - actor->fwork2, (Vec *) &screen, &pos);
            Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, actor->fwork2);
            actor->pos.x += 12.0f;
            HuPrcVSleep();
        }
        screen.x = actor->pos.x = actor->pos.z;
        screen.y = actor->pos.y;
        Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
        actor->work1 = 0;
    }
}

typedef struct { Vec pos; Vec scenePos; char pad_18[0x14]; Vec extraPos; char pad_38[6]; s16 group; char pad_40[0xE]; s16 model; char pad_50[0x20]; s16 extraModel; } DemoPipeMazeLeaveWork;

// Pipe Maze: the actor leaves the picture.
void minigameInstructions_DemoPipeMazeLeave(DemoPipeMazeLeaveWork *actor) {
    Vec2f screen;
    Vec pos;
    f32 height;

    if (actor->group != 0) {
        return;
    }
    pos.z = 0.0f;
    height = 60.0f;
    while (actor->pos.x > -50.0f) {
        screen.x = actor->pos.x -= 12.0f;
        screen.y = actor->pos.y;
        Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
        height -= 8.0f;
        if (height < 0.0f) {
            height = 0.0f;
        }
        screen.x = actor->extraPos.x;
        screen.y = actor->extraPos.y - height;
        Hu3DCamScreenTo3D(0, CZoom - actor->extraPos.z, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->extraModel, pos.x, pos.y, actor->extraPos.z);
        HuPrcVSleep();
    }
}

// The stick moves the chest to one of two places, A drops it.
void minigameInstructions_DemoPipeMazeMain(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    f32 t;
    f32 dir;
    s16 stick;

    if (actor->group != 0) {
        return;
    }
    stick = (s8) (ContStkX[GwPlayer[actor->player].port] / 10);
    if (ContBtnTrg[GwPlayer[actor->player].port] & 0x8000) {
        screen.x = actor->pos.x;
        for (t = 0.0f; t <= 90.0f; t += 10.0f) {
            screen.y = 80.0f - cosdf(t) * 80.0f + actor->pos.y;
            Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, (Vec *) &screen, &pos);
            Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
            HuPrcVSleep();
        }
        HuPrcSleep(15);
        for (t = 0.0f; t <= 90.0f; t += 10.0f) {
            screen.y = actor->pos.y - cosdf(t) * 120.0f;
            Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, (Vec *) &screen, &pos);
            Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
            HuPrcVSleep();
        }
    } else if (stick != 0) {
        dir = 0.0f;
        if (stick > 0 && actor->work1 == 0) {
            dir = 1.0f;
        } else if (stick < 0 && actor->work1 != 0) {
            dir = -1.0f;
        }
        if (dir != 0.0f) {
            minigameInstructions_SePlay(0x21B);
            screen.y = actor->pos.y;
            for (t = 0.0f; t < 76.0f; t += 20.0f) {
                screen.x = dir * t + actor->pos.x;
                Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, (Vec *) &screen, &pos);
                Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
                HuPrcVSleep();
            }
            screen.x = actor->pos.x = dir * 76.0f + actor->pos.x;
            Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, (Vec *) &screen, &pos);
            Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
            actor->work1 += dir;
            HuPrcSleep(2);
        }
    }
}

typedef struct { Vec pos; char pad_0C[0x2C]; s16 player; char pad_3A[4]; s16 group; char pad_40[0xE]; s16 model; s16 motion0; s16 motion1; s16 motion2; s16 motion3; s16 motion4; } DemoDesertDashInitWork;

// Desert Dash: loads what the actor needs.
void minigameInstructions_DemoDesertDashInit(DemoDesertDashInitWork *actor) {
    Vec2f screen;
    Vec pos;
    s32 character = GwPlayer[actor->player].character;

    actor->group = GwPlayer[actor->player].group;
    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x299);
    actor->motion0 = Hu3DModelLink(actor->model);
    Hu3DModelAttrChange(actor->motion0, 4, 4);
    actor->motion1 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
    actor->motion2 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 1, 0x1D);
    actor->motion3 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x5A, 0x1D);
    actor->motion4 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x5B, 0x1D);
    actor->pos.z = actor->player * 35 + 25;
    Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 150.0f;
    pos.z = 0.0f;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
}

typedef struct { char pad_00[0x38]; s16 player; char pad_3A[0x14]; s16 model; char pad_50[6]; s16 motion3; s16 motion4; char pad_5A[0x58]; s16 calledF; char pad_B4[4]; s16 work2; } DemoDesertDashMainWork;

// Left and right have to take turns.
void minigameInstructions_DemoDesertDashMain(DemoDesertDashMainWork *actor) {
    s16 stick = ContStkX[GwPlayer[actor->player].port] / 50;

    if (actor->calledF == 0) {
        actor->work2 = -1;
    }
    if (stick > 0 && (actor->work2 == 0 || actor->work2 == -1)) {
        minigameInstructions_PlayerSePlay(0x2F1, actor);
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion3), 0, 4, 0);
        actor->work2 = 1;
    } else if (stick < 0 && (actor->work2 == 1 || actor->work2 == -1)) {
        minigameInstructions_PlayerSePlay(0x2F2, actor);
        Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion4), 0, 4, 0);
        actor->work2 = 0;
    } else {
        return;
    }
    do {
        HuPrcVSleep();
    } while (HmfModelData[actor->model].nextMotionNo != -1);
    minigameInstructions_MotionEndWait(actor->model);
}

typedef struct { Vec pos; char pad_0C[0x2C]; s16 player; char pad_3A[4]; s16 group; char pad_40[0xE]; s16 model; s16 motion0; s16 motion1; s16 motion2; s16 motion3; char pad_58[0x18]; s16 extraModel; } DemoDeepSeaDiversInitWork;

// Two divers and two who turn a reel.
void minigameInstructions_DemoDeepSeaDiversInit(DemoDeepSeaDiversInitWork *actor) {
    Vec2f screen;
    Vec pos;
    s32 character = GwPlayer[actor->player].character;

    actor->group = GwPlayer[actor->player].group;
    if (actor->group & 1) {
        minigameInstructions_DemoTreasureDiversInit(actor);
        return;
    }
    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x299);
    actor->motion0 = Hu3DModelLink(actor->model);
    Hu3DModelAttrChange(actor->motion0, 4, 4);
    actor->motion1 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
    actor->motion2 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 1, 0x1D);
    actor->motion3 = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x31, 0x1D);
    actor->extraModel = LoadFormFile(0x3F0003, 0x289);
    Hu3DModelPosSet(actor->extraModel, -10000.0f, 0.0f, 0.0f);
    Hu3DModelHookSet(actor->extraModel, actor->model, "item_hook");
    actor->pos.z = actor->player * 35 + 25;
    Hu3DModelScaleSet(actor->model, 0.4f, 0.4f, 0.4f);
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 150.0f;
    pos.z = 0.0f;
    Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
}

// Deep Sea Divers: the actor comes into the picture.
void minigameInstructions_DemoDeepSeaDiversEnter(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    if (actor->group & 1) {
        minigameInstructions_DemoEnter(actor);
        return;
    }
    Hu3DModelAttrChange(actor->model, 4, 0);
    Hu3DModelAttrChange(actor->extraModel[0], 0x4000, 0x4000);
    Hu3DMotionCopy(actor->model, actor->motion[1]);
    Hu3DMotionAttrChange(actor->model, 2, 2);
    Hu3DModelRotSet(actor->model, 0.0f, 90.0f, 0.0f);
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x < actor->pos.z) {
        screen.x = actor->pos.x += 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(0x119, actor);
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x = actor->pos.z;
    Hu3DCamScreenTo3D(0, CZoom, &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
    for (i = 90; i >= 0; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        if ((actor->timer++ & 7) == 0) {
            minigameInstructions_VoicePlay(0x112, actor);
        }
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[3]), 0, 8, 1);
    actor->state = 0;
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    actor->scenePos.z = -180.0f;
    actor->work1 = 0;
    actor->rot.x = 0.0f;
    actor->rot.y = 0.0f;
    actor->rot.z = 0.0f;
    actor->sound = -1;
    HuPrcSleep(8);
}

// Deep Sea Divers: the actor leaves the picture.
void minigameInstructions_DemoDeepSeaDiversLeave(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 i;

    if (actor->group & 1) {
        minigameInstructions_DemoLeave(actor);
        return;
    }
    Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[1]), 0, 8, 2);
    HuPrcSleep(8);
    for (i = 0; i >= -90; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        if ((actor->timer++ & 7) == 0) {
            minigameInstructions_VoicePlay(274, actor);
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x > -50.0f) {
        screen.x = actor->pos.x -= 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(281, actor);
        }
        HuPrcVSleep();
    }
}

typedef struct { char pad_00[0x38]; s16 player; char pad_3A[4]; u16 group; char pad_40[4]; s16 sound; char pad_46[8]; s16 model; char pad_50[6]; s16 motion3; char pad_58[0x5C]; s16 work0; } DemoDeepSeaDiversMainWork;
void minigameInstructions_DemoTreasureDiversMain(InstrActor *arg0);

// Deep Sea Divers: the actor shows what to do.
void minigameInstructions_DemoDeepSeaDiversMain(DemoDeepSeaDiversMainWork *actor) {
    s16 port;

    if (actor->group & 1) {
        minigameInstructions_DemoTreasureDiversMain(actor);
        return;
    }
    port = GwPlayer[actor->player].port;
    if (MgStickRotateGet(port, 0x10, ContStkX[port], ContStkY[port]) != 0) {
        if (actor->work0 == 0) {
            Hu3DMotionCopy(actor->model, actor->motion3);
            actor->sound = minigameInstructions_PlayerSePlay(0x342, actor);
        }
        Hu3DMotionTimeSet(actor->model, actor->work0);
        actor->work0 += 2;
        if (Hu3DModelMotionMaxTimeGet(actor->model) <= actor->work0) {
            actor->work0 = 0;
        }
    } else {
        Hu3DMotionAttrChange(actor->model, 1, 1);
        if (actor->sound != -1) {
            minigameInstructions_SeStop(actor->sound);
            actor->sound = -1;
        }
    }
}

// group is the part in the band: 0 the conductor, 1 the drum, 2 the violin, 3 the horn.
void minigameInstructions_DemoBandstandInit(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    u8 character = GwPlayer[actor->player].character;
    s16 group = GwPlayer[actor->player].group;
    s16 model;
    f32 scale;

    actor->group = group;
    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x299);
    actor->motion[0] = Hu3DModelLink(actor->model);
    Hu3DModelAttrChange(actor->motion[0], 4, 4);
    actor->motion[1] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
    actor->motion[2] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 1, 0x1D);
    actor->scale = scale = 1.0f;
    switch (group) {
        case 0:
            actor->motion[3] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x83, 0x1D);
            actor->motion[4] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x84, 0x1D);
            actor->motion[5] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x85, 0x1D);
            actor->motion[6] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x86, 0x1D);
            actor->motion[7] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9D, 0x1D);
            break;
        case 1:
            actor->motion[3] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x8B, 0x1D);
            actor->motion[4] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x91, 0x1D);
            actor->motion[7] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x8C, 0x1D);
            break;
        case 2:
            actor->motion[3] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x88, 0x1D);
            actor->motion[7] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x89, 0x1D);
            break;
        case 3:
            actor->motion[3] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x8E, 0x1D);
            actor->motion[7] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x8F, 0x1D);
            break;
    }
    actor->pos.z = actor->player * 35 + 25;
    Hu3DModelScaleSet(actor->model, scale * 0.4f, scale * 0.4f, scale * 0.4f);
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 150.0f;
    pos.z = 0.0f;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
    screen.x = actor->pos.z;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    pos.z = -180.0f;
    model = LoadFormFile(minigameInstructions_InstrumentFileTbl[group], 0x299);
    actor->extraModel[0] = model;
    Hu3DModelPosSet(model, pos.x, pos.y, pos.z);
    Hu3DModelScaleSet(model, 0.0f, 0.0f, 0.0f);
    actor->extraModel[1] = actor->extraModel[2] = actor->extraModel[3] = -1;
    switch (group) {
        case 1:
            Hu3DModelPosSet(model, pos.x, pos.y, scale * 28.0f + pos.z);
            model = LoadFormFile(0x3A0007, 0x299);
            actor->extraModel[1] = model;
            Hu3DModelScaleSet(model, 0.0f, 0.0f, 0.0f);
            Hu3DModelPosSet(model, pos.x, pos.y, pos.z);
            model = actor->extraModel[2] = Hu3DModelLink(model);
            Hu3DModelScaleSet(model, 0.0f, 0.0f, 0.0f);
            Hu3DModelHookSet(model, actor->model, "item_hook");
            Hu3DModelAttrChange(model, 0x4000, 0x4000);
            actor->motion[8] = LoadFormFile(0x3A0008, 0x1D);
            actor->motion[9] = LoadFormFile(0x3A0009, 0x1D);
            Hu3DMotionCopy(actor->extraModel[1], actor->motion[8]);
            break;
        case 2:
            Hu3DModelHookSet(model, actor->model, "item_hook");
            Hu3DModelAttrChange(model, 0x4000, 0x4000);
            model = LoadFormFile(0x3A0004, 0x299);
            actor->extraModel[1] = model;
            Hu3DMotionAttrChange(model, 2, 2);
            Hu3DModelPosSet(model, pos.x, pos.y, pos.z);
            Hu3DModelScaleSet(model, 0.0f, 0.0f, 0.0f);
            break;
        case 0:
        case 3:
            Hu3DModelHookSet(model, actor->model, "item_hook");
            Hu3DModelAttrChange(model, 0x4000, 0x4000);
            break;
    }
}

// Bandstand: the actor comes into the picture.
void minigameInstructions_DemoBandstandEnter(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    f32 scale;
    s16 i;

    Hu3DMotionCopy(actor->model, actor->motion[1]);
    Hu3DMotionAttrChange(actor->model, 2, 2);
    Hu3DModelRotSet(actor->model, 0.0f, 90.0f, 0.0f);
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x < actor->pos.z) {
        screen.x = actor->pos.x += 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(0x119, actor);
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x = actor->pos.z;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
    if (actor->group == 0) {
        for (i = 90; i <= 180; i += 30) {
            Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
            if ((actor->timer++ & 7) == 0) {
                minigameInstructions_VoicePlay(0x112, actor);
            }
            HuPrcVSleep();
        }
    } else {
        for (i = 90; i >= 0; i -= 30) {
            Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
            if ((actor->timer++ & 7) == 0) {
                minigameInstructions_VoicePlay(0x112, actor);
            }
            HuPrcVSleep();
        }
    }
    Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[7]), 0, 8, 2);
    actor->state = 0;
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    actor->scenePos.z = -180.0f;
    actor->work1 = 0;
    actor->rot.x = 0.0f;
    actor->rot.y = 0.0f;
    actor->rot.z = 0.0f;
    actor->work1 = -1;
    for (i = 0; i < 9; i++) {
        HuPrcVSleep();
        scale = i / 8.0f * actor->scale * 0.4f;
        if (actor->extraModel[0] != -1) {
            Hu3DModelScaleSet(actor->extraModel[0], scale, scale, scale);
        }
        if (actor->extraModel[1] != -1) {
            Hu3DModelScaleSet(actor->extraModel[1], scale, scale, scale);
        }
        if (actor->extraModel[2] != -1) {
            Hu3DModelScaleSet(actor->extraModel[2], scale, scale, scale);
        }
        if (actor->extraModel[3] != -1) {
            Hu3DModelScaleSet(actor->extraModel[3], scale, scale, scale);
        }
    }
}

// Bandstand: the actor leaves the picture.
void minigameInstructions_DemoBandstandLeave(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    f32 scale;
    s16 i;

    Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[1]), 0, 8, 2);
    for (i = 0; i < 9; i++) {
        HuPrcVSleep();
        scale = (1.0f - i / 8.0f) * actor->scale * 0.4f;
        if (actor->extraModel[0] != -1) {
            Hu3DModelScaleSet(actor->extraModel[0], scale, scale, scale);
        }
        if (actor->extraModel[1] != -1) {
            Hu3DModelScaleSet(actor->extraModel[1], scale, scale, scale);
        }
        if (actor->extraModel[2] != -1) {
            Hu3DModelScaleSet(actor->extraModel[2], scale, scale, scale);
        }
        if (actor->extraModel[3] != -1) {
            Hu3DModelScaleSet(actor->extraModel[3], scale, scale, scale);
        }
    }
    if (actor->group == 0) {
        for (i = 180; i <= 270; i += 30) {
            Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
            if ((actor->timer++ & 7) == 0) {
                minigameInstructions_VoicePlay(0x112, actor);
            }
            HuPrcVSleep();
        }
    } else {
        for (i = 0; i >= -90; i -= 30) {
            Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
            if ((actor->timer++ & 7) == 0) {
                minigameInstructions_VoicePlay(0x112, actor);
            }
            HuPrcVSleep();
        }
    }
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x > -50.0f) {
        screen.x = actor->pos.x -= 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(0x119, actor);
        }
        HuPrcVSleep();
    }
}

// Bandstand: the actor shows what to do.
void minigameInstructions_DemoBandstandMain(InstrActor *actor) {
    s32 port = GwPlayer[actor->player].port;
    s16 x;
    s16 y;
    f32 angle;

    switch (actor->group) {
        case 0:
            x = (s8) (ContStkX[port] / 20);
            y = (s8) (ContStkY[port] / 20);
            if ((f32) (x * x + y * y) == 0.0f) {
                return;
            }
            angle = atan2df(x, -y);
            if ((angle >= -45.0f) & (angle <= 45.0f)) {
                if (actor->work1 == 0) {
                    return;
                }
                actor->work1 = 0;
                Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[5]), 0, 8, 2);
            } else if ((angle >= -135.0f) & (angle <= -45.0f)) {
                if (actor->work1 == 1) {
                    return;
                }
                actor->work1 = 1;
                Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[4]), 0, 8, 2);
            } else if ((angle >= 45.0f) & (angle <= 135.0f)) {
                if (actor->work1 == 2) {
                    return;
                }
                actor->work1 = 2;
                Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[6]), 0, 8, 2);
            } else {
                if (actor->work1 == 3) {
                    return;
                }
                actor->work1 = 3;
                Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[3]), 0, 8, 2);
            }
            minigameInstructions_PlayerSePlay(0x2E4, actor);
            while (1) {
                HuPrcVSleep();
                if (HmfModelData[actor->model].nextMotionNo == -1) {
                    break;
                }
            }
            break;
        case 1:
            if (ContBtnTrg[port] & 0x8000) {
                if (actor->work1 & 1) {
                    minigameInstructions_PlayerSePlay(0x2E3, actor);
                    Hu3DMotionCopy(actor->model, actor->motion[3]);
                    Hu3DMotionCopy(actor->extraModel[1], actor->motion[9]);
                } else {
                    minigameInstructions_PlayerSePlay(0x2E3, actor);
                    Hu3DMotionCopy(actor->model, actor->motion[4]);
                    Hu3DMotionCopy(actor->extraModel[1], actor->motion[8]);
                }
                actor->work1++;
                minigameInstructions_MotionEndWait(actor->model);
                Hu3DMotionCopy(actor->model, actor->motion[7]);
                Hu3DMotionAttrChange(actor->model, 2, 2);
            }
            break;
        case 2:
            if (ContBtnTrg[port] & 0x8000) {
                minigameInstructions_PlayerSePlay(0x2E2, actor);
                Hu3DMotionCopy(actor->model, actor->motion[3]);
                minigameInstructions_MotionEndWait(actor->model);
                Hu3DMotionCopy(actor->model, actor->motion[7]);
                Hu3DMotionAttrChange(actor->model, 2, 2);
            }
            break;
        case 3:
            if (ContBtnTrg[port] & 0x8000) {
                minigameInstructions_PlayerSePlay(0x2E1, actor);
                Hu3DMotionCopy(actor->model, actor->motion[3]);
                minigameInstructions_MotionEndWait(actor->model);
                Hu3DMotionCopy(actor->model, actor->motion[7]);
                Hu3DMotionAttrChange(actor->model, 2, 2);
            }
            break;
    }
}

// Two models for each team.
extern s16 minigameInstructions_HandcarModel[];
extern f32 minigameInstructions_HandcarSpeed[];
extern f32 minigameInstructions_HandcarTime[];
extern f32 minigameInstructions_HandcarDir[];
extern f32 minigameInstructions_HandcarTimeMax;
extern f32 minigameInstructions_HandcarTilt[];
extern s32 minigameInstructions_HandcarStickY[];

// Handcar Havoc: loads what the actor needs.
void minigameInstructions_DemoHandcarHavocInit(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    u8 character = GwPlayer[actor->player].character;
    s16 group = GwPlayer[actor->player].group;
    s16 base;
    s16 car;
    s16 i;

    actor->group = group;
    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x299);
    actor->motion[0] = Hu3DModelLink(actor->model);
    Hu3DModelAttrChange(actor->motion[0], 4, 4);
    actor->motion[1] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
    actor->motion[2] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 1, 0x1D);
    actor->motion[3] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x2E, 0x1D);
    i = minigameInstructions_GroupNum[group] + group * 2;
    actor->pos.z = minigameInstructions_HandcarPosX[i];
    Hu3DModelScaleSet(actor->model, 0.28f, 0.28f, 0.28f);
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 150.0f;
    pos.z = 0.0f;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
    if (minigameInstructions_GroupNum[group] == 0) {
        if (minigameInstructions_HandcarLoadF == 0) {
            base = minigameInstructions_HandcarModel[group * 2] = LoadFormFile(0x430003, 0x299);
            car = minigameInstructions_HandcarModel[group * 2 + 1] = LoadFormFile(0x430004, 0x299);
            minigameInstructions_HandcarLoadF = 1;
        } else {
            base = minigameInstructions_HandcarModel[group * 2] = Hu3DModelLink(minigameInstructions_HandcarModel[(group ^ 1) * 2]);
            car = minigameInstructions_HandcarModel[group * 2 + 1] = Hu3DModelLink(minigameInstructions_HandcarModel[(group ^ 1) * 2 + 1]);
        }
        Hu3DModelScaleSet(base, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(car, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(base, 0.0f, 270.0f, 0.0f);
        Hu3DModelRotSet(car, 0.0f, 270.0f, 0.0f);
        screen.x = group * 70 + 42;
        screen.y = actor->pos.y = 150.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(base, pos.x, pos.y, -180.0f);
        Hu3DModelPosSet(car, pos.x, pos.y, -180.0f);
        minigameInstructions_HandcarDir[group] = 1.0f;
        minigameInstructions_HandcarTilt[group] = 0.0f;
        minigameInstructions_HandcarTimeMax = Hu3DModelMotionMaxTimeGet(minigameInstructions_HandcarModel[group * 2 + 1]);
    }
    actor->fwork0 = HmfModelData[actor->model].posX - HmfModelData[minigameInstructions_HandcarModel[group]].posX;
    actor->fwork1 = HmfModelData[actor->model].posZ - HmfModelData[minigameInstructions_HandcarModel[group]].posZ;
    for (i = 0; i < 4; i++) {
        if (actor->player != i && group == GwPlayer[i].group) {
            break;
        }
    }
    actor->work1 = i;
    minigameInstructions_GroupNum[group]++;
}

// Handcar Havoc: the actor comes into the picture.
void minigameInstructions_DemoHandcarHavocEnter(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    InstrActor *other;
    f32 t;
    s16 i;
    s16 group;

    Hu3DModelAttrChange(actor->model, 4, 0);
    Hu3DMotionCopy(actor->model, actor->motion[1]);
    Hu3DMotionAttrChange(actor->model, 2, 2);
    Hu3DModelRotSet(actor->model, 0.0f, 90.0f, 0.0f);
    HuMtxIdentF(HmfModelData[actor->model].mtx);
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x < actor->pos.z) {
        screen.x = actor->pos.x += 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        actor->scenePos.x = pos.x;
        actor->scenePos.y = pos.y;
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(281, actor);
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x = actor->pos.z;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
    if (actor->player > actor->work1) {
        group = actor->group;
        minigameInstructions_HandcarSpeed[group] = 0.0f;
        Hu3DMotionTimeSet(minigameInstructions_HandcarModel[actor->group * 2 + 1], minigameInstructions_HandcarSpeed[group]);
        for (i = 90; i < 270; i += 30) {
            Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
            if ((actor->timer++ & 7) == 0) {
                minigameInstructions_VoicePlay(274, actor);
            }
            HuPrcVSleep();
        }
    }
    i = 0;
    if (actor->player < actor->work1) {
        actor->work2 = 0;
        actor->work0 = 0;
    } else {
        actor->work2 = 1;
        actor->work0 = i = Hu3DModelMotionMaxTimeGet(actor->motion[3]);
    }
    Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[3]), i, 8, 0);
    HmfModelData[minigameInstructions_HandcarModel[actor->group * 2 + 1]].motionSpeed = 0.0f;
    HmfModelData[actor->model].nextMotionSpeed = 0.0f;
    Hu3DMotionAttrChange(minigameInstructions_HandcarModel[actor->group * 2 + 1], 1, 0);
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    actor->scenePos.z = -180.0f;
    actor->rot.x = 0.0f;
    actor->rot.y = 0.0f;
    actor->rot.z = 0.0f;
    other = minigameInstructions_ActorTbl[actor->work1];
    actor->work3 = 0;
    screen.x = actor->pos.z;
    actor->sound = -1;
    if (actor->player > actor->work1) {
        HuMtxIdentF(HmfModelData[minigameInstructions_HandcarModel[actor->group * 2 + 1]].mtx);
        minigameInstructions_HandcarTilt[actor->group] = 0.0f;
        for (i = 0; i < 9; i++) {
            HuPrcVSleep();
            t = i / 8.0f;
            screen.y = actor->pos.y - t * 32.0f;
            Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
            Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
            Hu3DModelPosSet(other->model, other->scenePos.x, pos.y, other->scenePos.z);
            t *= 0.28f;
            Hu3DModelScaleSet(minigameInstructions_HandcarModel[actor->group * 2], 0.28f, t, 0.28f);
            Hu3DModelScaleSet(minigameInstructions_HandcarModel[actor->group * 2 + 1], 0.28f, t, 0.28f);
        }
        other->work3 = 1;
    } else {
        while (actor->work3 == 0) {
            HuPrcVSleep();
        }
    }
    actor->work4 = 0;
}

// Handcar Havoc: the actor leaves the picture.
void minigameInstructions_DemoHandcarHavocLeave(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    InstrActor *other;
    f32 t;
    s16 i;

    HuMtxIdentF(HmfModelData[actor->model].mtx);
    Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[1]), 0, 8, 2);
    other = minigameInstructions_ActorTbl[actor->work1];
    actor->work3 = 0;
    screen.x = actor->pos.z;
    if (actor->player > actor->work1) {
        for (i = 0; i < 9; i++) {
            HuPrcVSleep();
            t = 1.0f - i / 8.0f;
            screen.y = actor->pos.y - t * 32.0f;
            Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
            Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
            Hu3DModelPosSet(other->model, other->scenePos.x, pos.y, other->scenePos.z);
            t *= 0.28f;
            Hu3DModelScaleSet(minigameInstructions_HandcarModel[actor->group * 2], 0.28f, t, 0.28f);
            Hu3DModelScaleSet(minigameInstructions_HandcarModel[actor->group * 2 + 1], 0.28f, t, 0.28f);
        }
        Hu3DModelScaleSet(minigameInstructions_HandcarModel[actor->group * 2], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(minigameInstructions_HandcarModel[actor->group * 2 + 1], 0.0f, 0.0f, 0.0f);
        other->work3 = 1;
    } else {
        while (actor->work3 == 0) {
            HuPrcVSleep();
        }
    }
    for (i = 0; i >= -90; i -= 15) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        if ((actor->timer++ & 7) == 0) {
            minigameInstructions_VoicePlay(0x112, actor);
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x > -50.0f) {
        screen.x = actor->pos.x -= 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, -180.0f);
        if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(0x119, actor);
        }
        HuPrcVSleep();
    }
}

void minigameInstructions_SePitchSet(s16 arg0, s16 arg1);

// A pumps, the stick of both players tilts the handcar.
void minigameInstructions_DemoHandcarHavocMain(InstrActor *actor) {
    s16 port = GwPlayer[actor->player].port;
    InstrActor *partner = minigameInstructions_ActorTbl[actor->work1];
    s16 group = actor->group;
    s16 car;
    s16 tilt;

    if (ContBtnTrg[port] & 0x8000) {
        minigameInstructions_HandcarSpeed[group] += 0.3f;
        if (minigameInstructions_HandcarSpeed[actor->group] > 5.0f) {
            minigameInstructions_HandcarSpeed[actor->group] = 5.0f;
        }
    }
    minigameInstructions_HandcarStickY[actor->player] = (s8) (ContStkY[port] / 10);
    if (actor->player > actor->work1) {
        tilt = minigameInstructions_HandcarStickY[actor->player] + minigameInstructions_HandcarStickY[actor->work1];
        if (tilt != 0) {
            minigameInstructions_HandcarTilt[group] = tilt / 15.0f * 15.0f;
            if (minigameInstructions_HandcarTilt[group] > 15.0f) {
                minigameInstructions_HandcarTilt[group] = 15.0f;
            }
            if (minigameInstructions_HandcarTilt[group] < -15.0f) {
                minigameInstructions_HandcarTilt[group] = -15.0f;
            }
        } else {
            minigameInstructions_HandcarTilt[group] /= 2.0f;
            if (minigameInstructions_HandcarTilt[group] < 0.1f && minigameInstructions_HandcarTilt[group] > -0.1f) {
                minigameInstructions_HandcarTilt[group] = 0.0f;
            }
        }
        car = minigameInstructions_HandcarModel[actor->group * 2 + 1];
        minigameInstructions_HandcarTime[group] += minigameInstructions_HandcarSpeed[group] * minigameInstructions_HandcarDir[group];
        if (minigameInstructions_HandcarTime[group] > minigameInstructions_HandcarTimeMax) {
            minigameInstructions_HandcarDir[group] = -minigameInstructions_HandcarDir[group];
            minigameInstructions_HandcarTime[group] = minigameInstructions_HandcarTimeMax;
        } else if (minigameInstructions_HandcarTime[group] < 0.0f) {
            minigameInstructions_HandcarTime[group] = 0.0f;
            minigameInstructions_HandcarDir[group] = -minigameInstructions_HandcarDir[group];
        }
        HmfModelData[car].motionTime = minigameInstructions_HandcarTime[group];
        HmfModelData[actor->model].motionTime = minigameInstructions_HandcarTime[group];
        HmfModelData[partner->model].motionTime = minigameInstructions_HandcarTimeMax - minigameInstructions_HandcarTime[group];
        HuMtxRotXYZF(HmfModelData[actor->model].mtx[0], 0.0f, 0.0f, minigameInstructions_HandcarTilt[group]);
        HuMtxRotXYZF(HmfModelData[partner->model].mtx[0], 0.0f, 0.0f, -minigameInstructions_HandcarTilt[group]);
        HuMtxRotXYZF(HmfModelData[car].mtx[0], 0.0f, 0.0f, minigameInstructions_HandcarTilt[group]);
        minigameInstructions_HandcarSpeed[actor->group] -= 0.06f;
        if (minigameInstructions_HandcarSpeed[actor->group] < 0.0f) {
            minigameInstructions_HandcarSpeed[actor->group] = 0.0f;
        }
        if (minigameInstructions_HandcarSpeed[group] > 0.5f) {
            if (actor->sound == -1) {
                actor->sound = minigameInstructions_SePlay(0x33C);
            }
            minigameInstructions_SePitchSet(actor->sound, (minigameInstructions_HandcarSpeed[group] - 0.5f) * 0.6666667f * 100.0f);
            actor->work4 = 10;
        } else if (actor->work4 == 0 || --actor->work4 == 0) {
            if (actor->sound != -1) {
                minigameInstructions_SeStop(actor->sound);
            }
            actor->sound = -1;
        }
    }
}

extern s32 minigameInstructions_BoatModel;

// Paddle Battle: loads what the actor needs.
void minigameInstructions_DemoPaddleBattleInit(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    s16 character;
    s16 group;
    s16 count;

    character = GwPlayer[actor->player].character;
    group = GwPlayer[actor->player].group;
    actor->group = group;
    actor->model = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x9F, 0x299);
    actor->motion[0] = Hu3DModelLink(actor->model);
    Hu3DModelAttrChange(actor->motion[0], 4, 4);
    actor->motion[1] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 3, 0x1D);
    actor->motion[2] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 1, 0x1D);
    actor->motion[3] = LoadFormFile((minigameInstructions_CharDirTbl[character] << 0x10) | 0x7C, 0x1D);
    if (group == 0) {
        actor->extraModel[0] = LoadFormFile(0x470009, 0x299);
        Hu3DModelScaleSet(actor->extraModel[0], 0.0f, 0.0f, 0.0f);
        actor->extraModel[1] = LoadFormFile(0x47000A, 0x1D);
    } else {
        actor->extraModel[0] = LoadFormFile(0x47000B, 0x299);
        Hu3DModelScaleSet(actor->extraModel[0], 0.0f, 0.0f, 0.0f);
        actor->extraModel[1] = LoadFormFile(0x47000C, 0x1D);
    }
    count = minigameInstructions_GroupNum[group];
    if (group == 0) {
        actor->pos.z = 65.0f;
        actor->scenePos.z = -280.0f;
    } else {
        actor->pos.z = 89.0f;
        actor->scenePos.z = (3 - count) * 30 - 310;
    }
    Hu3DModelScaleSet(actor->model, 0.28f, 0.28f, 0.28f);
    screen.x = actor->pos.x = -50.0f;
    screen.y = actor->pos.y = 124.0f;
    pos.z = 0.0f;
    Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
    screen.x = actor->pos.z;
    Hu3DCamScreenTo3D(0, CZoom - actor->scenePos.z, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->extraModel[0], pos.x, pos.y, actor->scenePos.z);
    if (actor->player == 0) {
        minigameInstructions_BoatModel = (u16) LoadFormFile(0x470008, 0x299);
        Hu3DModelScaleSet(minigameInstructions_BoatModel, 0.0f, 0.0f, 0.0f);
        screen.x = 77.0f;
        screen.y = 130.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(minigameInstructions_BoatModel, pos.x, pos.y, -280.0f);
    }
    actor->fwork0 = HmfModelData[actor->model].posX - HmfModelData[minigameInstructions_BoatModel].posX;
    actor->fwork1 = HmfModelData[actor->model].posY - HmfModelData[minigameInstructions_BoatModel].posY;
    actor->fwork2 = HmfModelData[actor->model].posZ - HmfModelData[minigameInstructions_BoatModel].posZ;
    minigameInstructions_GroupNum[group]++;
}

// Low half of BoatModel.
extern s16 minigameInstructions_BoatModelLow[];
extern u8 minigameInstructions_BoatReadyF;

// Paddle Battle: the actor comes into the picture.
void minigameInstructions_DemoPaddleBattleEnter(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    InstrActor *rower;
    s16 i;
    s16 j;
    f32 scale;
    f32 angle;
    f32 y;
    f32 z;

    if (actor->player == 3) {
        minigameInstructions_BoatReadyF = 0;
    }
    Hu3DModelAttrChange(actor->model, 4, 0);
    Hu3DMotionCopy(actor->model, actor->motion[1]);
    Hu3DMotionAttrChange(actor->model, 2, 2);
    Hu3DModelRotSet(actor->model, 0.0f, 90.0f, 0.0f);
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x < actor->pos.z) {
        screen.x = actor->pos.x += 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
        if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(281, actor);
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x = actor->pos.z;
    Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
    Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
    for (i = 90; i < 180; i += 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        if ((actor->timer++ & 7) == 0) {
            minigameInstructions_VoicePlay(274, actor);
        }
        HuPrcVSleep();
    }
    actor->state = 0;
    actor->scenePos.x = pos.x;
    actor->scenePos.y = pos.y;
    actor->scenePos.z = -280.0f;
    actor->rot.x = 0.0f;
    actor->rot.y = 90.0f;
    actor->rot.z = 0.0f;
    if (actor->player == 0) {
        for (i = 0; i < 4; i++) {
            rower = minigameInstructions_ActorTbl[i];
            Hu3DMotionShiftSet(rower->model, Hu3DModelMotionGet(rower->motion[3]), 0, 8, 2);
            HmfModelData[rower->model].motionSpeed = 0.02f;
            HmfModelData[rower->model].nextMotionSpeed = 0.02f;
            Hu3DMotionAttrChange(rower->extraModel[0], 2, 2);
            HmfModelData[rower->extraModel[0]].motionSpeed = 0.02f;
        }
        for (i = 0; i < 9; i++) {
            HuPrcVSleep();
            scale = i / 8.0f * 0.28f;
            angle = i / 8.0f * 30.0f;
            Hu3DModelScaleSet(minigameInstructions_BoatModelLow[0], scale, scale, scale);
            Hu3DModelRotSet(minigameInstructions_BoatModelLow[0], angle, 0.0f, 0.0f);
            for (j = 0; j < 4; j++) {
                rower = minigameInstructions_ActorTbl[j];
                Hu3DModelScaleSet(rower->extraModel[0], scale, scale, scale);
                y = sindf(-angle) * rower->fwork2 + rower->scenePos.y + cosdf(-angle) * rower->fwork1;
                z = cosdf(-angle) * rower->fwork2 + rower->scenePos.z - sindf(-angle) * rower->fwork1;
                Hu3DModelPosSet(rower->model, rower->scenePos.x, y, z);
                Hu3DModelRotSet(rower->model, -angle, 180.0f, 0.0f);
                Hu3DModelPosSet(rower->extraModel[0], rower->scenePos.x, y, z);
                Hu3DModelRotSet(rower->extraModel[0], -angle, 180.0f, 0.0f);
            }
        }
        minigameInstructions_BoatReadyF = 1;
    } else {
        while (minigameInstructions_BoatReadyF == 0) {
            HuPrcVSleep();
        }
    }
    actor->work1 = 2;
}

// Paddle Battle: the actor leaves the picture.
void minigameInstructions_DemoPaddleBattleLeave(InstrActor *actor) {
    Vec2f screen;
    Vec pos;
    InstrActor *rower;
    f32 t;
    f32 scale;
    f32 angle;
    f32 y;
    f32 z;
    s16 i;
    s16 j;

    if (actor->player == 0) {
        minigameInstructions_BoatReadyF = 0;
        for (i = 0; i < 9; i++) {
            HuPrcVSleep();
            t = 1.0f - i / 8.0f;
            scale = t * 0.28f;
            angle = t * 30.0f;
            Hu3DModelScaleSet(minigameInstructions_BoatModel, scale, scale, scale);
            Hu3DModelRotSet(minigameInstructions_BoatModel, angle, 0.0f, 0.0f);
            for (j = 0; j < 4; j++) {
                rower = minigameInstructions_ActorTbl[j];
                Hu3DModelScaleSet(rower->extraModel[0], scale, scale, scale);
                y = sindf(-angle) * rower->fwork2 + rower->scenePos.y + cosdf(-angle) * rower->fwork1;
                z = cosdf(-angle) * rower->fwork2 + rower->scenePos.z - sindf(-angle) * rower->fwork1;
                Hu3DModelPosSet(rower->model, rower->scenePos.x, y, z);
                Hu3DModelRotSet(rower->model, -angle, 180.0f, 0.0f);
                Hu3DModelPosSet(rower->extraModel[0], rower->scenePos.x, y, z);
                Hu3DModelRotSet(rower->extraModel[0], -angle, 180.0f, 0.0f);
            }
        }
        minigameInstructions_BoatReadyF = 1;
    } else {
        while (minigameInstructions_BoatReadyF == 0) {
            HuPrcVSleep();
        }
    }
    HmfModelData[actor->model].motionSpeed = 1.0f;
    Hu3DMotionShiftSet(actor->model, Hu3DModelMotionGet(actor->motion[1]), 0, 8, 2);
    HuPrcSleep(8);
    for (i = 0; i >= -90; i -= 30) {
        Hu3DModelRotSet(actor->model, 0.0f, i, 0.0f);
        if ((actor->timer++ & 7) == 0) {
            minigameInstructions_VoicePlay(0x112, actor);
        }
        HuPrcVSleep();
    }
    screen.x = actor->pos.x;
    screen.y = actor->pos.y;
    pos.z = 0.0f;
    while (actor->pos.x > -50.0f) {
        screen.x = actor->pos.x -= 12.0f;
        Hu3DCamScreenTo3D(0, CZoom, (Vec *) &screen, &pos);
        Hu3DModelPosSet(actor->model, pos.x, pos.y, actor->scenePos.z);
        if ((actor->timer++ & 3) == 0) {
            minigameInstructions_VoicePlay(0x119, actor);
        }
        HuPrcVSleep();
    }
}

typedef struct { char pad_00[0x38]; s16 player; char pad_3A[0x14]; s16 model; char pad_50[0x20]; s16 extraModel; char pad_72[0x44]; s16 work1; } DemoPaddleBattleMainWork;

// Turning the stick rows.
void minigameInstructions_DemoPaddleBattleMain(DemoPaddleBattleMainWork *actor) {
    u8 port = GwPlayer[actor->player].port;

    if (MgStickRotateGet(port, 0xE, ContStkX[port], ContStkY[port]) != 0) {
        actor->work1 += 5;
        if (actor->work1 > 150) {
            actor->work1 = 150;
        }
    } else {
        actor->work1 /= 2;
        if (actor->work1 < 2) {
            actor->work1 = 2;
        }
    }
    HmfModelData[actor->model].motionSpeed = actor->work1 / 100.0f;
    HmfModelData[actor->extraModel].motionSpeed = actor->work1 / 100.0f;
    if (Hu3DMotionTimeGet(actor->model) == 30.0f) {
        minigameInstructions_PlayerSePlay(0x361, actor);
    }
}

extern s16 minigameInstructions_MgType;
// Chooses characters, groups and computer levels for a minigame of the island. The partner may help the player.
void minigameInstructions_IslandGroupSet(s16 mgNo) {
    s16 order[4];
    IslandMgInfo *info;
    s16 i;
    s16 count;
    s16 temp;
    s16 partner;
    s16 a;
    s16 b;

    ClearBoardFeatureFlag(FLAG_ISLAND_MG_WON);
    partner = (s8) GwQuest.charNoTeam;
    info = &minigameInstructions_IslandMgTbl[mgNo];
    GwPlayer[0].group = info->group;
    if (mgNo == 0x25) {
        GWMgUnlockSet(_CheckFlag(FLAG_ISLAND_GOAL) ? 8 : 6);
    }
    for (i = 0; i < 4; i++) {
        GwPlayer[i].cpu_difficulty = info->comLevel;
    }
    count = 0;
    for (i = 0; i < 6; i++) {
        if (((i == GwPlayer[0].character) | (i == partner)) == 0) {
            order[count++] = i;
        }
    }
    for (i = 0; i < 20; i++) {
        a = rand8() & 3;
        b = rand8() & 3;
        temp = order[a];
        order[a] = order[b];
        order[b] = temp;
    }
    for (i = 1; i < 4; i++) {
        GwPlayer[i].flags |= 1;
        GwPlayer[i].coins = 60;
    }
    if (info->partnerGroup == -1) {
        if (minigameInstructions_MgType == 2) {
            GwPlayer[1].group = 0;
            GwPlayer[2].group = GwPlayer[3].group = 1;
        } else if (minigameInstructions_MgType == 3) {
            GwPlayer[1].group = GwPlayer[2].group = GwPlayer[3].group = 1;
        } else {
            for (i = 1; i < 4; i++) {
                GwPlayer[i].group = i;
            }
        }
        for (i = 1; i < 4; i++) {
            GwPlayer[i].character = order[i];
        }
    } else {
        GwPlayer[1].cpu_difficulty = info->partnerCom;
        GwPlayer[1].character = partner;
        if (minigameInstructions_MgType == 2) {
            if (mgNo == 0x31) {
                GwPlayer[0].group = 1;
                GwPlayer[1].group = 0;
                GwPlayer[2].group = 2;
                GwPlayer[3].group = 3;
            } else {
                GwPlayer[1].group = info->partnerGroup;
                GwPlayer[2].group = GwPlayer[3].group = 1;
            }
        } else if (minigameInstructions_MgType == 3) {
            GwPlayer[1].group = GwPlayer[2].group = GwPlayer[3].group = 1;
        } else {
            for (i = 1; i < 4; i++) {
                GwPlayer[i].group = i;
            }
        }
        for (i = 2; i < 4; i++) {
            GwPlayer[i].character = order[i];
        }
    }
}
